// ==WindhawkMod==
// @id              everything-in-explorer
// @name            Everything in File Explorer
// @description     Replaces File Explorer search with instant Everything results directly in your folder.
// @version         1.0.0
// @author          gilnett
// @github          https://github.com/gilnett
// @donateUrl       https://buymeacoffee.com/gilnett
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lshlwapi -lshell32 -luuid
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Everything in File Explorer

Type in File Explorer's normal search box and get instant results from
[Everything](https://www.voidtools.com/) instead of waiting for Windows Search.

![Everything in File Explorer demo](https://i.imgur.com/SYFKSR3.gif)

## How to install
1. Download and install **Everything** (version 1.4 or 1.5a) from the official
   [voidtools download page](https://www.voidtools.com/downloads/).
2. Make sure Everything is running in the background (system tray or service).
3. Enable this mod in Windhawk.

## Features
- **Instant search in any folder**: Search inside the current folder, only its direct files, or across all indexed drives.
- **Works just like normal files**: Icons, right-click menu, properties, and drag-and-drop work as expected.
- **Automatic fallback**: Unsupported or virtual folders automatically fall back to normal Windows Search.
- **Multiple tabs**: Simultaneous searches across multiple tabs are supported independently.

## Compatibility
- Windows 11 (22H2, 23H2, 24H2 and newer)
- Works on 64-bit (x64) and ARM64 systems

## Settings
- **Search scope**: Search the current folder and subfolders, the current folder only, or all indexed drives.
- **Maximum results**: Maximum number of results to show (`0` for unlimited, or a custom limit).
- **Include folders**: Show matching folders alongside files.
- **Include hidden & system files**: Show hidden and system files in results.
- **Enable debug logging**: Record diagnostic details in Windhawk logs for troubleshooting.

## Support
If you find this mod useful, you can support its development and maintenance:
- [Support on Buy Me a Coffee](https://buymeacoffee.com/gilnett)

## Credits
- Built with the official Windhawk API.
- Search engine powered by [Voidtools Everything](https://www.voidtools.com/).
- Inspired by the original [everything-search-explorer](https://github.com/Alessandro-Vecchio/everything-search-explorer) project by Alessandro Vecchio.
- Thanks to Alpha VectorOP for testing and fixing hidden/system file filtering under Everything 1.5.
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
- maxResults: 0
  $name: Maximum results
  $description: Maximum search results to display (0 for unlimited, or a custom positive number up to 5000000).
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

#include <knownfolders.h>
#include <ocidl.h>
#include <servprov.h>
#include <shellapi.h>
#include <shlguid.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <strsafe.h>
#include <windows.h>

#include <tlhelp32.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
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

// {6CCB7BE0-6807-11D0-B810-00C04FD706EC} (SID_ShellTaskScheduler / IID_IShellTaskScheduler)
inline constexpr GUID kSID_ShellTaskScheduler = {
    0x6ccb7be0, 0x6807, 0x11d0, {0xb8, 0x10, 0x00, 0xc0, 0x4f, 0xd7, 0x06, 0xec}};

// {3E24A11C-15B2-4F71-B81E-008F77998E9F} (IID_IShellTaskScheduler2)
inline constexpr GUID kIID_IShellTaskScheduler2 = {
    0x3e24a11c, 0x15b2, 0x4f71, {0xb8, 0x1e, 0x00, 0x8f, 0x77, 0x99, 0x8e, 0x9f}};

// Explorer Pane Visibility GUIDs (shlguid.h)
inline constexpr GUID kEP_Commands = {
    0xd9745868, 0xca5f, 0x4a76, {0x91, 0xcd, 0xf5, 0xa1, 0x29, 0xfb, 0xb0, 0x7e}};
inline constexpr GUID kEP_Commands_Organize = {
    0x72e81700, 0xe3ec, 0x4660, {0xbf, 0x24, 0x3c, 0x3b, 0x7b, 0x64, 0x88, 0x06}};
inline constexpr GUID kEP_Commands_View = {
    0x21f7c32d, 0xeeaa, 0x439b, {0xbb, 0x51, 0x37, 0xb9, 0x6f, 0xd6, 0xa9, 0x43}};
inline constexpr GUID kEP_Ribbon = {
    0xd27524a8, 0xc9f2, 0x4834, {0xa1, 0x06, 0xdf, 0x88, 0x89, 0xfd, 0x4f, 0x37}};

#ifndef IID_IShellFolderViewCB
inline constexpr GUID IID_IShellFolderViewCB = {
    0x2047E320, 0x2749, 0x11D0, {0xA2, 0x34, 0x00, 0xA0, 0xC9, 0x22, 0x31, 0x96}};
#endif

#ifndef SFVM_DEFVIEWMODE
#define SFVM_DEFVIEWMODE 27
#endif

#ifndef SFVM_VIEWRELEASE
#define SFVM_VIEWRELEASE 12
#endif

#ifndef SFVM_GETEMPTYTEXT
#define SFVM_GETEMPTYTEXT 105
#endif

#ifndef STR_FILE_SYS_BIND_DATA
#define STR_FILE_SYS_BIND_DATA L"File System Bind Data"
#endif

constexpr GUID kPKEY_FMTID_Storage = {0xB725F130, 0x47EF, 0x101A, {0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC}};
constexpr GUID kPKEY_FMTID_ItemPath = {0xE3E0584C, 0xB788, 0x4A5A, {0xBB, 0x20, 0x7F, 0x5A, 0x44, 0xC9, 0xAC, 0xDD}};
constexpr GUID kPKEY_FMTID_ItemFolderPathNarrow = {
    0xDABD30ED, 0x0043, 0x4789, {0xA7, 0xF8, 0xD0, 0x13, 0xA4, 0x73, 0x66, 0x22}};
constexpr GUID kPKEY_FMTID_PropList = {0xC9944A21, 0xA406, 0x48FE, {0x82, 0x25, 0xAE, 0xC7, 0xE2, 0x4C, 0x21, 0x1B}};
constexpr GUID kPKEY_FMTID_StorageProvider = {
    0xE77E90DF, 0x6271, 0x4F5B, {0x83, 0x4F, 0x2D, 0xD1, 0xF2, 0x45, 0xDD, 0xA4}};

constexpr PROPERTYKEY kPKEY_ItemTypeText = {kPKEY_FMTID_Storage, 4};
constexpr PROPERTYKEY kPKEY_ItemNameDisplay = {kPKEY_FMTID_Storage, 10};
constexpr PROPERTYKEY kPKEY_Size = {kPKEY_FMTID_Storage, 12};
constexpr PROPERTYKEY kPKEY_DateModified = {kPKEY_FMTID_Storage, 14};
constexpr PROPERTYKEY kPKEY_DateCreated = {kPKEY_FMTID_Storage, 15};
constexpr PROPERTYKEY kPKEY_ItemFolderPathDisplay = {kPKEY_FMTID_ItemPath, 6};
constexpr PROPERTYKEY kPKEY_ItemPathDisplay = {kPKEY_FMTID_ItemPath, 7};
constexpr PROPERTYKEY kPKEY_ItemFolderPathDisplayNarrow = {kPKEY_FMTID_ItemFolderPathNarrow, 100};
constexpr PROPERTYKEY kPKEY_PropList_ContentViewModeForBrowse = {kPKEY_FMTID_PropList, 13};
constexpr PROPERTYKEY kPKEY_PropList_ContentViewModeForSearch = {kPKEY_FMTID_PropList, 14};
constexpr PROPERTYKEY kPKEY_LayoutPattern_ContentViewModeForBrowse = {kPKEY_FMTID_PropList, 500};
constexpr PROPERTYKEY kPKEY_LayoutPattern_ContentViewModeForSearch = {kPKEY_FMTID_PropList, 501};
constexpr PROPERTYKEY kPKEY_StorageProviderUIStatus = {kPKEY_FMTID_StorageProvider, 2};

constexpr FOLDERTYPEID kFOLDERTYPEID_GenericSearchResults = {
    0x7FDE1A1E, 0x8B31, 0x49A5, {0x93, 0xB8, 0x6B, 0xE1, 0x4C, 0xFA, 0x49, 0x43}};

constexpr GUID kIID_IFolderType = {0x053B4A86, 0x0DC9, 0x40A3, {0xB7, 0xED, 0xBC, 0x6A, 0x2E, 0x95, 0x1F, 0x48}};

MIDL_INTERFACE("053b4a86-0dc9-40a3-b7ed-bc6a2e951f48")
IEverythingFolderType : public IUnknown {
  public:
    virtual HRESULT STDMETHODCALLTYPE GetFolderType(FOLDERTYPEID * pftid) = 0;
};

#define PKEY_ItemNameDisplay kPKEY_ItemNameDisplay
#define PKEY_ItemPathDisplay kPKEY_ItemPathDisplay

inline HRESULT MakeCompareResult(int cmp) {
    return MAKE_HRESULT(SEVERITY_SUCCESS, 0, static_cast<WORD>(static_cast<SHORT>(cmp)));
}

// Global COM living object counters and event-driven unload coordination
static std::atomic<LONG> g_objectCount{0};
static std::atomic<LONG> g_liveFolderCount{0};
static std::atomic<LONG> g_liveEnumCount{0};
static std::atomic<LONG> g_liveFactoryCount{0};
static std::atomic<bool> g_unloading{false};
static std::mutex g_zeroObjectsMutex;
static std::condition_variable g_zeroObjectsCv;

inline void OnComObjectCreated(std::atomic<LONG>& typeCounter) {
    typeCounter.fetch_add(1, std::memory_order_relaxed);
    g_objectCount.fetch_add(1, std::memory_order_acq_rel);
}

inline void OnComObjectDestroyed(std::atomic<LONG>& typeCounter) {
    typeCounter.fetch_sub(1, std::memory_order_relaxed);
    if (g_objectCount.fetch_sub(1, std::memory_order_acq_rel) == 1) {
        {
            std::lock_guard<std::mutex> lock(g_zeroObjectsMutex);
        }
        g_zeroObjectsCv.notify_all();
    }
}

// ============================================================================
// Settings Management
// ============================================================================

enum class SearchScope {
    CurrentFolder,
    CurrentFolderDirect,
    Global,
};

struct Settings {
    SearchScope searchScope = SearchScope::CurrentFolder;
    int32_t maxResults = 0;
    bool includeFolders = true;
    bool includeSystemFiles = false;
    bool enableLogging = false;
} g_settings;

inline DWORD GetEffectiveMaxResults(DWORD totAvailable) {
    if (g_settings.maxResults > 0) {
        const DWORD limit = static_cast<DWORD>(g_settings.maxResults);
        return (totAvailable < limit) ? totAvailable : limit;
    }
    return totAvailable;
}

static std::mutex g_searchViewModeMutex;
static FOLDERVIEWMODE g_searchViewMode = FVM_CONTENT;
static int g_searchIconSize = -1;

inline void LoadSearchViewMode() {
    const int savedMode = Wh_GetIntValue(L"searchViewMode", static_cast<int>(FVM_CONTENT));
    const int savedSize = Wh_GetIntValue(L"searchIconSize", -1);
    const FOLDERVIEWMODE mode =
        (savedMode >= static_cast<int>(FVM_FIRST) && savedMode <= static_cast<int>(FVM_LAST))
            ? static_cast<FOLDERVIEWMODE>(savedMode)
            : FVM_CONTENT;
    std::lock_guard<std::mutex> lock(g_searchViewModeMutex);
    g_searchViewMode = mode;
    g_searchIconSize = savedSize;
}

inline void SaveSearchViewMode(FOLDERVIEWMODE mode, int iconSize) {
    if (mode == FVM_AUTO || g_unloading.load(std::memory_order_acquire)) {
        return;
    }
    bool changed = false;
    {
        std::lock_guard<std::mutex> lock(g_searchViewModeMutex);
        if (g_searchViewMode != mode || g_searchIconSize != iconSize) {
            g_searchViewMode = mode;
            g_searchIconSize = iconSize;
            changed = true;
        }
    }
    if (changed) {
        Wh_SetIntValue(L"searchViewMode", static_cast<int>(mode));
        Wh_SetIntValue(L"searchIconSize", iconSize);
    }
}

inline void GetSearchViewMode(FOLDERVIEWMODE& outMode, int& outIconSize) {
    std::lock_guard<std::mutex> lock(g_searchViewModeMutex);
    outMode = g_searchViewMode;
    outIconSize = g_searchIconSize;
}

inline bool HasNonWhitespaceChar(const std::wstring& query) {
    if (query.empty()) {
        return false;
    }
    std::vector<WORD> charTypes(query.size(), 0);
    if (::GetStringTypeW(CT_CTYPE1, query.data(), static_cast<int>(query.size()), charTypes.data())) {
        for (WORD type : charTypes) {
            if (!(type & C1_SPACE)) {
                return true;
            }
        }
    }
    return false;
}

static std::atomic<bool> g_warnedUipiBlock{false};
static std::atomic<bool> g_warnedIpcNotFound{false};
static std::atomic<bool> g_warnedIpcTimeout{false};
static std::atomic<bool> g_warnedNavFailed{false};
static std::atomic<bool> g_warnedOom{false};

inline void ResetWarningFlags() {
    g_warnedUipiBlock.store(false);
    g_warnedIpcNotFound.store(false);
    g_warnedIpcTimeout.store(false);
    g_warnedNavFailed.store(false);
    g_warnedOom.store(false);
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

[[maybe_unused]] void WarnOnce(std::atomic<bool>& flag, const wchar_t* format, ...) {
    if (flag.exchange(true))
        return;
    wchar_t buffer[1024];
    va_list args;
    va_start(args, format);
    _vsnwprintf_s(buffer, ARRAYSIZE(buffer), _TRUNCATE, format, args);
    va_end(args);
    Wh_Log(L"[WARN] %s", buffer);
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
    return L"This PC";
}

inline bool IsGlobalVirtualFolderPidl(PCIDLIST_ABSOLUTE pidl, const CLSID& folderClsid) {
    static constexpr GUID kClsidMyComputer = {
        0x20D04FE0, 0x3AEA, 0x1069, {0xA2, 0xD8, 0x08, 0x00, 0x2B, 0x30, 0x30, 0x9D}};
    static constexpr GUID kClsidHomeFolder = {
        0xF874310E, 0xB6B7, 0x47DC, {0xBC, 0x84, 0xB9, 0xE6, 0xB3, 0x8F, 0x59, 0x03}};
    static constexpr GUID kClsidQuickAccess = {
        0x679F85CB, 0x0220, 0x4080, {0xB2, 0x9B, 0x55, 0x40, 0xCC, 0x05, 0xAA, 0xB6}};

    if (::IsEqualCLSID(folderClsid, kClsidMyComputer) || ::IsEqualCLSID(folderClsid, kClsidHomeFolder) ||
        ::IsEqualCLSID(folderClsid, kClsidQuickAccess)) {
        return true;
    }

    if (!pidl) {
        return false;
    }

    PIDLIST_ABSOLUTE pidlKnown = nullptr;
    if (SUCCEEDED(::SHGetKnownFolderIDList(FOLDERID_ComputerFolder, 0, nullptr, &pidlKnown)) && pidlKnown) {
        const bool match = ::ILIsEqual(pidl, pidlKnown) != FALSE;
        ::CoTaskMemFree(pidlKnown);
        if (match) {
            return true;
        }
    }

    constexpr const wchar_t* kVirtualShellPaths[] = {
        L"shell:::{f874310e-b6b7-47dc-bc84-b9e6b38f5903}",
        L"shell:::{679f85cb-0220-4080-b29b-5540cc05aab6}",
    };
    for (const wchar_t* shellPath : kVirtualShellPaths) {
        pidlKnown = nullptr;
        if (SUCCEEDED(::SHParseDisplayName(shellPath, nullptr, &pidlKnown, 0, nullptr)) && pidlKnown) {
            const bool match = ::ILIsEqual(pidl, pidlKnown) != FALSE;
            ::CoTaskMemFree(pidlKnown);
            if (match) {
                return true;
            }
        }
    }
    return false;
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
#define EVERYTHING_IPC_COPYDATA_QUERY2W 18
#define EVERYTHING_IPC_FOLDER 0x00000001

#define EVERYTHING_IPC_QUERY2_REQUEST_FULL_PATH_AND_NAME 0x00000004
#define EVERYTHING_IPC_QUERY2_REQUEST_SIZE 0x00000010
#define EVERYTHING_IPC_QUERY2_REQUEST_DATE_MODIFIED 0x00000040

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

#pragma pack(pop)

namespace esx {

enum QueryFlags : uint32_t {
    ScopeToFolder = 1u << 0,
    IncludeFolders = 1u << 1,
    IncludeSubfolders = 1u << 2,
};

struct QueryRequest {
    uint32_t seq = 0;
    uint32_t flags = 0;
    std::wstring folder;
    std::wstring folderDisplayName;
    std::wstring query;
};

struct QueryResultItem {
    std::wstring fullPath;
    uint64_t fileSize = 0;
    FILETIME dateModified{0, 0};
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
    std::deque<esx::QueryResultItem> items;
    size_t baseOffset = 0;
    DWORD totAvailable = 0;
    bool loaded = false;
    std::mutex sessionMutex;
    std::condition_variable batchCv;
    bool isFetchingBatch = false;
    std::atomic<bool> isCancelled{false};
    std::atomic<size_t> lastRequestedIndex{0};
    std::atomic<bool> inPrefetchQueue{false};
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
    uintptr_t tabIdentityKey = 0;
    HWND shellTabHwnd = nullptr;
    mutable std::mutex ctxMutex;
    std::wstring baseFolderPath;
    std::wstring baseFolderDisplayName;
    bool baseFolderIsGlobalVirtual = false;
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

    void SetBaseFolder(const std::wstring& path, const std::wstring& displayName, bool isGlobalVirtual = false) {
        std::lock_guard<std::mutex> lock(ctxMutex);
        baseFolderPath = path;
        baseFolderDisplayName = displayName;
        baseFolderIsGlobalVirtual = isGlobalVirtual;
    }

    void SnapshotSearchContext(std::wstring& outPath, std::wstring& outDisplayName,
                               bool* pOutIsGlobalVirtual = nullptr) const {
        std::lock_guard<std::mutex> lock(ctxMutex);
        outPath = baseFolderPath;
        outDisplayName = baseFolderDisplayName;
        if (pOutIsGlobalVirtual) {
            *pOutIsGlobalVirtual = baseFolderIsGlobalVirtual;
        }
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

            // Cap active tab contexts and prune closed tab windows
            std::erase_if(m_contexts, [](const auto& c) { return c->shellTabHwnd && !::IsWindow(c->shellTabHwnd); });
            std::erase_if(m_tabsByHwnd, [](const auto& entry) { return !::IsWindow(entry.first); });
            std::erase_if(m_tabs, [](const auto& entry) {
                return entry.second->shellTabHwnd && !::IsWindow(entry.second->shellTabHwnd);
            });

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
            ctx->tabIdentityKey = reinterpret_cast<uintptr_t>(tabIdentity);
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

    void RemoveIfWindowClosed(HWND shellTabHwnd) {
        if (!shellTabHwnd || ::IsWindow(shellTabHwnd)) {
            return;
        }
        std::lock_guard<std::mutex> lock(m_mutex);
        auto it = m_tabsByHwnd.find(shellTabHwnd);
        if (it != m_tabsByHwnd.end()) {
            auto ctx = it->second;
            m_tabsByHwnd.erase(it);
            std::erase_if(m_tabs, [&](const auto& entry) { return entry.second == ctx; });
            std::erase_if(m_contexts, [&](const auto& c) { return c == ctx; });
        }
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
// PIDL Management & Adaptive Compact Storage
// ============================================================================
constexpr BYTE kFlagIsFolder = 0x01;
constexpr BYTE kFlagIsUtf8 = 0x02;
constexpr BYTE kFlagInlinePath = 0x04;

#pragma pack(push, 1)
struct ItemPidlData {
    USHORT cb = 0;
    USHORT magic = 0;
    BYTE flags = 0;
    uint32_t dirId = 0;
    uint32_t sortOrder = 0;
    uint64_t fileSize = 0;
    FILETIME dateModified{0, 0};
    char text[1] = {0};
};
#pragma pack(pop)

constexpr USHORT kRootMagic = 0x5345;
constexpr USHORT kItemMagic = 0x4945;
constexpr USHORT kScopeMagic = 0x4353;
constexpr size_t kItemHeaderSize = offsetof(ItemPidlData, text);

inline bool TryEncodeWideToUtf8(std::wstring_view src, std::string& outUtf8) {
    outUtf8.clear();
    if (src.empty()) {
        return true;
    }
    bool allAscii = true;
    for (WCHAR ch : src) {
        if (ch >= 0x80 || ch == L'\0') {
            if (ch == L'\0') {
                return false;
            }
            allAscii = false;
            break;
        }
    }
    if (allAscii) {
        outUtf8.resize(src.size());
        for (size_t i = 0; i < src.size(); ++i) {
            outUtf8[i] = static_cast<char>(src[i]);
        }
        return true;
    }
    const int needed = ::WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, src.data(),
                                             static_cast<int>(src.size()), nullptr, 0, nullptr, nullptr);
    if (needed <= 0) {
        return false;
    }
    outUtf8.resize(static_cast<size_t>(needed));
    const int written = ::WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, src.data(),
                                              static_cast<int>(src.size()), outUtf8.data(), needed, nullptr, nullptr);
    if (written != needed) {
        outUtf8.clear();
        return false;
    }
    return true;
}

inline bool DecodeUtf8BytesToWide(const char* src, size_t len, std::wstring& out) {
    out.clear();
    if (!src || len == 0) {
        return true;
    }
    bool allAscii = true;
    for (size_t i = 0; i < len; ++i) {
        if (static_cast<unsigned char>(src[i]) >= 0x80) {
            allAscii = false;
            break;
        }
    }
    if (allAscii) {
        out.resize(len);
        for (size_t i = 0; i < len; ++i) {
            out[i] = static_cast<WCHAR>(static_cast<unsigned char>(src[i]));
        }
        return true;
    }
    const int needed =
        ::MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, src, static_cast<int>(len), nullptr, 0);
    if (needed <= 0) {
        return false;
    }
    out.resize(static_cast<size_t>(needed));
    const int written =
        ::MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, src, static_cast<int>(len), out.data(), needed);
    if (written != needed) {
        out.clear();
        return false;
    }
    return true;
}

inline bool DecodePidlText(const ItemPidlData* data, std::wstring& out) {
    out.clear();
    if (!data || data->cb < kItemHeaderSize) {
        return false;
    }
    const size_t payloadBytes = data->cb - kItemHeaderSize;
    if (payloadBytes == 0) {
        return false;
    }
    if ((data->flags & kFlagIsUtf8) != 0) {
        const size_t len = ::strnlen(data->text, payloadBytes);
        return DecodeUtf8BytesToWide(data->text, len, out);
    }
    const size_t wcharCount = payloadBytes / sizeof(WCHAR);
    if (wcharCount == 0) {
        return false;
    }
    out.resize(wcharCount);
    std::memcpy(out.data(), data->text, wcharCount * sizeof(WCHAR));
    const size_t nulPos = out.find(L'\0');
    if (nulPos != std::wstring::npos) {
        out.resize(nulPos);
    }
    return true;
}

class DirectoryInternTable {
  public:
    static constexpr size_t kMaxInternedDirs = 500000;

    static DirectoryInternTable& Instance() {
        static DirectoryInternTable instance;
        return instance;
    }

    uint32_t Intern(std::wstring_view dirPath) {
        if (dirPath.empty()) {
            return 0;
        }
        std::string utf8;
        if (!TryEncodeWideToUtf8(dirPath, utf8) || utf8.empty()) {
            return 0;
        }
        {
            std::shared_lock<std::shared_mutex> readLock(m_mutex);
            auto it = m_toId.find(std::string_view(utf8));
            if (it != m_toId.end()) {
                return it->second;
            }
            if (m_dirs.size() >= kMaxInternedDirs) {
                return 0;
            }
        }
        std::unique_lock<std::shared_mutex> writeLock(m_mutex);
        auto it = m_toId.find(std::string_view(utf8));
        if (it != m_toId.end()) {
            return it->second;
        }
        if (m_dirs.size() >= kMaxInternedDirs) {
            return 0;
        }
        m_dirs.push_back(std::move(utf8));
        const uint32_t rawId = static_cast<uint32_t>(m_dirs.size());
        const uint32_t taggedId = (static_cast<uint32_t>(m_generation) << 24) | rawId;
        m_toId.emplace(std::string_view(m_dirs.back()), taggedId);
        return taggedId;
    }

    bool TryGetWide(uint32_t dirId, std::wstring& outDir) const {
        outDir.clear();
        if (dirId == 0) {
            return false;
        }
        const uint8_t gen = static_cast<uint8_t>(dirId >> 24);
        const uint32_t rawId = dirId & 0x00FFFFFFu;
        if (rawId == 0) {
            return false;
        }
        std::string utf8Copy;
        {
            std::shared_lock<std::shared_mutex> readLock(m_mutex);
            if (gen != m_generation) {
                return false;
            }
            const size_t idx = static_cast<size_t>(rawId - 1);
            if (idx >= m_dirs.size()) {
                return false;
            }
            utf8Copy = m_dirs[idx];
        }
        return DecodeUtf8BytesToWide(utf8Copy.data(), utf8Copy.size(), outDir);
    }

    void Clear() {
        std::deque<std::string> oldDirs;
        std::unordered_map<std::string_view, uint32_t> oldMap;
        {
            std::unique_lock<std::shared_mutex> writeLock(m_mutex);
            oldMap.swap(m_toId);
            oldDirs.swap(m_dirs);
            m_generation = (m_generation == 255) ? 1 : static_cast<uint8_t>(m_generation + 1);
        }
    }

  private:
    DirectoryInternTable() = default;
    mutable std::shared_mutex m_mutex;
    uint8_t m_generation = 1;
    std::deque<std::string> m_dirs;
    std::unordered_map<std::string_view, uint32_t> m_toId;
};

PIDLIST_RELATIVE CreateItemPidl(const esx::QueryResultItem& item, uint32_t sortOrder = 0) {
    std::wstring_view textView(item.fullPath);
    uint32_t dirId = 0;
    bool isInline = true;
    const size_t slashPos = item.fullPath.find_last_of(L"\\/");
    if (slashPos != std::wstring::npos && slashPos > 0 && slashPos + 1 < item.fullPath.size()) {
        dirId = DirectoryInternTable::Instance().Intern(std::wstring_view(item.fullPath).substr(0, slashPos));
        if (dirId != 0) {
            textView = std::wstring_view(item.fullPath).substr(slashPos + 1);
            isInline = false;
        }
    }

    std::string textUtf8;
    const size_t utf16Bytes = (textView.size() + 1) * sizeof(WCHAR);
    const bool useUtf8 = TryEncodeWideToUtf8(textView, textUtf8) && ((textUtf8.size() + 1) < utf16Bytes);
    const size_t payloadBytes = useUtf8 ? (textUtf8.size() + 1) : utf16Bytes;
    if (kItemHeaderSize + payloadBytes > 0xFFFF) {
        return nullptr;
    }

    const size_t totalBytes = kItemHeaderSize + payloadBytes + sizeof(USHORT);
    auto* raw = static_cast<BYTE*>(::CoTaskMemAlloc(totalBytes));
    if (!raw)
        return nullptr;

    auto* data = reinterpret_cast<ItemPidlData*>(raw);
    data->cb = static_cast<USHORT>(kItemHeaderSize + payloadBytes);
    data->magic = kItemMagic;
    data->flags = static_cast<BYTE>((item.isFolder ? kFlagIsFolder : 0) |
                                    (useUtf8 ? kFlagIsUtf8 : 0) |
                                    (isInline ? kFlagInlinePath : 0));
    data->dirId = dirId;
    data->sortOrder = sortOrder;
    data->fileSize = item.fileSize;
    data->dateModified = item.dateModified;
    if (useUtf8) {
        std::memcpy(data->text, textUtf8.data(), textUtf8.size());
        data->text[textUtf8.size()] = '\0';
    } else {
        std::memcpy(data->text, textView.data(), textView.size() * sizeof(WCHAR));
        const WCHAR nul = L'\0';
        std::memcpy(data->text + textView.size() * sizeof(WCHAR), &nul, sizeof(WCHAR));
    }

    *reinterpret_cast<USHORT*>(raw + data->cb) = 0;
    return reinterpret_cast<PIDLIST_RELATIVE>(raw);
}

PIDLIST_RELATIVE CreateItemPidl(const std::wstring& path, bool isFolder = false) {
    esx::QueryResultItem item{};
    item.fullPath = path;
    item.isFolder = isFolder;
    return CreateItemPidl(item, 0);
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
    data->flags = kFlagIsFolder;
    data->dirId = 0;
    data->sortOrder = 0;
    data->fileSize = 0;
    data->dateModified = {0, 0};
    *reinterpret_cast<USHORT*>(raw + data->cb) = 0;
    return reinterpret_cast<PIDLIST_ABSOLUTE>(raw);
}

PIDLIST_RELATIVE CreateScopePidl(const std::wstring& scopeDisplayName) {
    std::string labelUtf8;
    const size_t utf16Bytes = (scopeDisplayName.size() + 1) * sizeof(WCHAR);
    const bool useUtf8 = TryEncodeWideToUtf8(scopeDisplayName, labelUtf8) && ((labelUtf8.size() + 1) < utf16Bytes);
    const size_t payloadBytes = useUtf8 ? (labelUtf8.size() + 1) : utf16Bytes;
    if (kItemHeaderSize + payloadBytes > 0xFFFF) {
        return nullptr;
    }

    const size_t totalBytes = kItemHeaderSize + payloadBytes + sizeof(USHORT);
    auto* raw = static_cast<BYTE*>(::CoTaskMemAlloc(totalBytes));
    if (!raw)
        return nullptr;

    auto* data = reinterpret_cast<ItemPidlData*>(raw);
    data->cb = static_cast<USHORT>(kItemHeaderSize + payloadBytes);
    data->magic = kScopeMagic;
    data->flags = static_cast<BYTE>(kFlagIsFolder | kFlagInlinePath | (useUtf8 ? kFlagIsUtf8 : 0));
    data->dirId = 0;
    data->sortOrder = 0;
    data->fileSize = 0;
    data->dateModified = {0, 0};
    if (useUtf8) {
        std::memcpy(data->text, labelUtf8.data(), labelUtf8.size());
        data->text[labelUtf8.size()] = '\0';
    } else {
        std::memcpy(data->text, scopeDisplayName.c_str(), utf16Bytes);
    }
    *reinterpret_cast<USHORT*>(raw + data->cb) = 0;
    return reinterpret_cast<PIDLIST_RELATIVE>(raw);
}

bool GetScopePidlLabel(PCUIDLIST_RELATIVE pidl, std::wstring& outLabel) {
    outLabel.clear();
    if (!pidl || pidl->mkid.cb < kItemHeaderSize)
        return false;
    const auto* data = reinterpret_cast<const ItemPidlData*>(pidl);
    if (data->magic == kRootMagic) {
        pidl = reinterpret_cast<PCUIDLIST_RELATIVE>(reinterpret_cast<const BYTE*>(pidl) + pidl->mkid.cb);
        if (!pidl || pidl->mkid.cb < kItemHeaderSize)
            return false;
        data = reinterpret_cast<const ItemPidlData*>(pidl);
    }
    if (data->magic != kScopeMagic || data->cb < kItemHeaderSize)
        return false;
    return DecodePidlText(data, outLabel) && !outLabel.empty();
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

bool GetPidlName(const ItemPidlData* data, std::wstring& outName) {
    outName.clear();
    if (!DecodePidlText(data, outName) || outName.empty()) {
        return false;
    }
    if ((data->flags & kFlagInlinePath) == 0 && data->dirId != 0) {
        return true;
    }
    const size_t slashPos = outName.find_last_of(L"\\/");
    if (slashPos != std::wstring::npos && slashPos + 1 < outName.size()) {
        outName.erase(0, slashPos + 1);
    }
    return !outName.empty();
}

bool GetPidlPath(PCUIDLIST_ABSOLUTE pidl, std::wstring& path) {
    path.clear();
    const auto* data = GetPidlItemData(pidl);
    if (!data)
        return false;
    std::wstring text;
    if (!DecodePidlText(data, text) || text.empty()) {
        return false;
    }
    if ((data->flags & kFlagInlinePath) == 0 && data->dirId != 0) {
        std::wstring dir;
        if (!DirectoryInternTable::Instance().TryGetWide(data->dirId, dir) || dir.empty()) {
            return false;
        }
        path.reserve(dir.size() + 1 + text.size());
        path = dir;
        if (!path.empty() && path.back() != L'\\') {
            path.push_back(L'\\');
        }
        path += text;
    } else {
        path = std::move(text);
    }
    return esx::IsFileSystemPath(path);
}

bool GetPidlParentDir(PCUIDLIST_ABSOLUTE pidl, std::wstring& outDir) {
    outDir.clear();
    const auto* data = GetPidlItemData(pidl);
    if (!data) {
        return false;
    }
    if ((data->flags & kFlagInlinePath) == 0 && data->dirId != 0) {
        return DirectoryInternTable::Instance().TryGetWide(data->dirId, outDir) && !outDir.empty();
    }
    std::wstring fullPath;
    if (!GetPidlPath(pidl, fullPath)) {
        return false;
    }
    const size_t slashPos = fullPath.find_last_of(L"\\/");
    if (slashPos == std::wstring::npos || slashPos == 0) {
        return false;
    }
    outDir = fullPath.substr(0, slashPos);
    return !outDir.empty();
}

bool GetPidlIsFolder(PCUIDLIST_ABSOLUTE pidl, bool& isFolder) {
    const auto* data = GetPidlItemData(pidl);
    if (!data)
        return false;
    isFolder = ((data->flags & kFlagIsFolder) != 0);
    return true;
}
// ============================================================================
// Concurrent Multiplexed Everything IPC
// ============================================================================
struct IpcSlot {
    HWND hWnd = nullptr;
    HWND expectedSender = nullptr;
    HANDLE hDoneEvent = nullptr;
    std::mutex slotMutex;
    std::vector<esx::QueryResultItem> results;
    DWORD totAvailable = 0;
    DWORD expectedToken = 0;
    bool success = false;
};

class FifoIpcLock {
  public:
    bool Lock() {
        std::unique_lock<std::mutex> lock(m_mutex);
        if (g_unloading.load()) {
            return false;
        }
        const uint64_t myTicket = m_nextTicket++;
        m_cv.wait(lock, [this, myTicket] { return m_servingTicket == myTicket || g_unloading.load(); });
        if (m_servingTicket != myTicket) {
            return false;
        }
        if (g_unloading.load()) {
            ++m_servingTicket;
            m_cv.notify_all();
            return false;
        }
        return true;
    }

    void Unlock() {
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            ++m_servingTicket;
        }
        m_cv.notify_all();
    }

    void NotifyAll() {
        {
            std::lock_guard<std::mutex> lock(m_mutex);
        }
        m_cv.notify_all();
    }

  private:
    std::mutex m_mutex;
    std::condition_variable m_cv;
    uint64_t m_nextTicket = 0;
    uint64_t m_servingTicket = 0;
};

class FifoIpcGuard {
  public:
    explicit FifoIpcGuard(FifoIpcLock& lock) : m_lock(lock), m_acquired(m_lock.Lock()) {}
    ~FifoIpcGuard() {
        if (m_acquired) {
            m_lock.Unlock();
        }
    }
    FifoIpcGuard(const FifoIpcGuard&) = delete;
    FifoIpcGuard& operator=(const FifoIpcGuard&) = delete;

    [[nodiscard]] bool Acquired() const {
        return m_acquired;
    }

  private:
    FifoIpcLock& m_lock;
    bool m_acquired = false;
};

static IpcSlot g_ipcSlot;
static std::mutex g_ipcThreadMutex;
static FifoIpcLock g_everythingIpcLock;
static DWORD g_dwIpcThreadId = 0;
static HANDLE g_hIpcThread = nullptr;
static HANDLE g_hIpcReadyEvent = nullptr;
static std::atomic<uint32_t> g_querySeqCounter{0};
static std::atomic<DWORD> g_replyTokenCounter{0};

struct EverythingEnumState {
    HWND found = nullptr;
    std::wstring className;
};

static BOOL CALLBACK EnumEverythingWindowProc(HWND hWnd, LPARAM lParam) {
    auto* st = reinterpret_cast<EverythingEnumState*>(lParam);
    wchar_t clsBuf[128]{};
    const int len = ::GetClassNameW(hWnd, clsBuf, ARRAYSIZE(clsBuf));
    constexpr wchar_t kPrefix[] = L"EVERYTHING_TASKBAR_NOTIFICATION";
    constexpr size_t kPrefixLen = ARRAYSIZE(kPrefix) - 1;
    if (len >= static_cast<int>(kPrefixLen) && wcsncmp(clsBuf, kPrefix, kPrefixLen) == 0) {
        st->found = hWnd;
        st->className = clsBuf;
        return FALSE;
    }
    return TRUE;
}

static HWND FindEverythingIpcWindow(std::wstring* outClassName = nullptr) {
    constexpr const wchar_t* kKnownClasses[] = {
        L"EVERYTHING_TASKBAR_NOTIFICATION",
        L"EVERYTHING_TASKBAR_NOTIFICATION_(1.5a)",
    };
    for (const wchar_t* cls : kKnownClasses) {
        if (HWND hWnd = ::FindWindowW(cls, nullptr)) {
            if (outClassName) {
                *outClassName = cls;
            }
            return hWnd;
        }
    }

    EverythingEnumState state;
    ::EnumWindows(EnumEverythingWindowProc, reinterpret_cast<LPARAM>(&state));

    if (state.found && outClassName) {
        *outClassName = std::move(state.className);
    }
    return state.found;
}

static bool IsEverythingIpcReachable(HWND hEverything, DWORD* outError = nullptr) {
    if (outError) {
        *outError = ERROR_SUCCESS;
    }
    if (!hEverything || !::IsWindow(hEverything)) {
        if (outError) {
            *outError = ERROR_INVALID_WINDOW_HANDLE;
        }
        return false;
    }

    DWORD_PTR dwResult = 0;
    ::SetLastError(ERROR_SUCCESS);
    const LRESULT lr = ::SendMessageTimeoutW(hEverything, WM_NULL, 0, 0, SMTO_ABORTIFHUNG, 150, &dwResult);
    if (lr == 0) {
        if (outError) {
            *outError = ::GetLastError();
        }
        return false;
    }
    return true;
}

static HANDLE g_hPrefetchEvent = nullptr;
static constexpr UINT WM_EVERYTHING_SHCHANGE = WM_APP + 101;
static constexpr UINT WM_EVERYTHING_UPDATE_SHCHANGE = WM_APP + 102;
static ULONG g_shChangeNotifyId = 0;
static std::atomic<bool> g_pendingShChangeRefresh{false};
static std::mutex g_shChangePathsMutex;
static std::vector<std::wstring> g_shChangePaths;
void EnsurePrefetchThreadInitialized();
static void ProcessPendingShChangeRefresh();
static void NotifyShChangeRegistrationState(bool active);

static void UpdateShChangeNotifyRegistration(HWND hWnd, bool enable) {
    if (!hWnd) {
        return;
    }
    if (enable) {
        if (!g_shChangeNotifyId && !g_unloading.load(std::memory_order_acquire)) {
            PIDLIST_ABSOLUTE pidlDesktop = nullptr;
            if (SUCCEEDED(::SHGetKnownFolderIDList(FOLDERID_Desktop, 0, nullptr, &pidlDesktop)) && pidlDesktop) {
                SHChangeNotifyEntry entry{};
                entry.pidl = pidlDesktop;
                entry.fRecursive = TRUE;
                g_shChangeNotifyId = ::SHChangeNotifyRegister(
                    hWnd, SHCNRF_ShellLevel | SHCNRF_NewDelivery,
                    SHCNE_DELETE | SHCNE_RMDIR | SHCNE_RENAMEITEM | SHCNE_RENAMEFOLDER,
                    WM_EVERYTHING_SHCHANGE, 1, &entry);
                ::CoTaskMemFree(pidlDesktop);
            }
        }
    } else if (g_shChangeNotifyId) {
        ::SHChangeNotifyDeregister(g_shChangeNotifyId);
        g_shChangeNotifyId = 0;
    }
}

static LRESULT CALLBACK EverythingReplyWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_EVERYTHING_UPDATE_SHCHANGE:
        UpdateShChangeNotifyRegistration(hWnd, wParam != 0);
        return 0;

    case WM_EVERYTHING_SHCHANGE: {
        if (g_unloading.load(std::memory_order_relaxed) ||
            g_objectCount.load(std::memory_order_acquire) == 0) {
            return 0;
        }
        PIDLIST_ABSOLUTE* ppidls = nullptr;
        LONG lEvent = 0;
        HANDLE hLock = ::SHChangeNotification_Lock(reinterpret_cast<HANDLE>(wParam),
                                                   static_cast<DWORD>(lParam), &ppidls, &lEvent);
        if (hLock) {
            if (ppidls) {
                for (int idx = 0; idx < 2; ++idx) {
                    if (ppidls[idx]) {
                        WCHAR szPath[MAX_PATH]{};
                        if (::SHGetPathFromIDListW(ppidls[idx], szPath) && szPath[0] != L'\0') {
                            std::lock_guard<std::mutex> lock(g_shChangePathsMutex);
                            if (g_shChangePaths.size() < 64) {
                                g_shChangePaths.emplace_back(szPath);
                            }
                        }
                    }
                }
            }
            ::SHChangeNotification_Unlock(hLock);
        }
        g_pendingShChangeRefresh.store(true, std::memory_order_release);
        EnsurePrefetchThreadInitialized();
        if (g_hPrefetchEvent) {
            ::SetEvent(g_hPrefetchEvent);
        }
        return 0;
    }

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

        if (hWnd != g_ipcSlot.hWnd) {
            return FALSE;
        }

        IpcSlot& slot = g_ipcSlot;
        std::lock_guard<std::mutex> slotLock(slot.slotMutex);

        if (slot.expectedSender && reinterpret_cast<HWND>(wParam) != slot.expectedSender) {
            Log(L"[IPC] WM_COPYDATA sender mismatch (got=%p, expected=%p)", reinterpret_cast<void*>(wParam),
                static_cast<void*>(slot.expectedSender));
            return FALSE;
        }

        if (slot.expectedToken == 0 || pcds->dwData != static_cast<ULONG_PTR>(slot.expectedToken)) {
            Log(L"[IPC] Reply ignored (token mismatch: got=%llu, expected=%lu)",
                static_cast<unsigned long long>(pcds->dwData), slot.expectedToken);
            return FALSE;
        }

        if (pcds->cbData >= sizeof(EVERYTHING_IPC_LIST2)) {
            const auto* plist = reinterpret_cast<const EVERYTHING_IPC_LIST2*>(pcds->lpData);
            const auto* base = reinterpret_cast<const BYTE*>(plist);
            const BYTE* end = base + pcds->cbData;
            const size_t maxItems = (pcds->cbData - sizeof(EVERYTHING_IPC_LIST2)) / sizeof(EVERYTHING_IPC_ITEM2);
            if (plist->numitems > maxItems) {
                Log(L"[IPC] Reply rejected (numitems=%lu > maxItems=%zu)", plist->numitems, maxItems);
                return FALSE;
            }
            const auto* items = reinterpret_cast<const EVERYTHING_IPC_ITEM2*>(plist + 1);

            slot.totAvailable = plist->totitems;
            slot.results.clear();
            slot.results.reserve(plist->numitems);

            for (DWORD i = 0; i < plist->numitems; ++i) {
                if (items[i].data_offset >= pcds->cbData) {
                    continue;
                }
                const BYTE* pData = base + items[i].data_offset;
                esx::QueryResultItem item{};
                item.isFolder = (items[i].flags & EVERYTHING_IPC_FOLDER) != 0;

                if (plist->request_flags & EVERYTHING_IPC_QUERY2_REQUEST_FULL_PATH_AND_NAME) {
                    if (pData + sizeof(DWORD) > end) {
                        continue;
                    }
                    DWORD len = *reinterpret_cast<const DWORD*>(pData);
                    pData += sizeof(DWORD);
                    if (len > 0 && len <= 32768 && (pData + (len + 1) * sizeof(WCHAR) <= end)) {
                        item.fullPath.assign(reinterpret_cast<const WCHAR*>(pData), len);
                        pData += (len + 1) * sizeof(WCHAR);
                    } else {
                        continue;
                    }
                }

                if (plist->request_flags & EVERYTHING_IPC_QUERY2_REQUEST_SIZE) {
                    if (pData + sizeof(LARGE_INTEGER) > end) {
                        continue;
                    }
                    LARGE_INTEGER li = *reinterpret_cast<const LARGE_INTEGER*>(pData);
                    item.fileSize = static_cast<uint64_t>(li.QuadPart);
                    pData += sizeof(LARGE_INTEGER);
                }

                if (plist->request_flags & EVERYTHING_IPC_QUERY2_REQUEST_DATE_MODIFIED) {
                    if (pData + sizeof(FILETIME) > end) {
                        continue;
                    }
                    item.dateModified = *reinterpret_cast<const FILETIME*>(pData);
                    pData += sizeof(FILETIME);
                }

                if (!item.fullPath.empty()) {
                    slot.results.push_back(std::move(item));
                }
            }
            slot.success = true;
            slot.expectedToken = 0;
            if (slot.hDoneEvent) {
                ::SetEvent(slot.hDoneEvent);
            }
            return TRUE;
        }
        break;
    }
    default:
        break;
    }
    return ::DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

static HANDLE g_hStopEvent = nullptr;

static DWORD WINAPI IpcThreadProc(LPVOID) {
    g_dwIpcThreadId = ::GetCurrentThreadId();

    HMODULE hSelf = nullptr;
    ::GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                         reinterpret_cast<LPCWSTR>(&IpcThreadProc), &hSelf);

    constexpr WCHAR kClassName[] = L"WindhawkEverythingPool_symbols";
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = EverythingReplyWndProc;
    wc.hInstance = hSelf ? hSelf : ::GetModuleHandleW(nullptr);
    wc.lpszClassName = kClassName;
    if (!::RegisterClassExW(&wc)) {
        if (g_hIpcReadyEvent) {
            ::SetEvent(g_hIpcReadyEvent);
        }
        return 1;
    }

    g_ipcSlot.hWnd =
        ::CreateWindowExW(0, kClassName, L"EverythingReply", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
    g_ipcSlot.hDoneEvent = ::CreateEventW(nullptr, FALSE, FALSE, nullptr);

    if (g_ipcSlot.hWnd && g_objectCount.load(std::memory_order_acquire) > 0) {
        UpdateShChangeNotifyRegistration(g_ipcSlot.hWnd, true);
    }

    if (g_hIpcReadyEvent) {
        ::SetEvent(g_hIpcReadyEvent);
    }

    MSG msg;
    while (::GetMessageW(&msg, nullptr, 0, 0)) {
        ::TranslateMessage(&msg);
        ::DispatchMessageW(&msg);
    }

    UpdateShChangeNotifyRegistration(g_ipcSlot.hWnd, false);
    if (g_ipcSlot.hWnd) {
        ::DestroyWindow(g_ipcSlot.hWnd);
        g_ipcSlot.hWnd = nullptr;
    }
    if (g_ipcSlot.hDoneEvent) {
        ::CloseHandle(g_ipcSlot.hDoneEvent);
        g_ipcSlot.hDoneEvent = nullptr;
    }
    ::UnregisterClassW(kClassName, wc.hInstance);
    return 0;
}

void EnsureIpcThreadInitialized() {
    if (g_unloading.load()) {
        return;
    }
    std::lock_guard<std::mutex> lock(g_ipcThreadMutex);
    if (g_unloading.load() || g_hIpcThread)
        return;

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

    std::wstring ipcClass;
    HWND hEverything = FindEverythingIpcWindow(&ipcClass);
    if (!hEverything) {
        WarnOnce(g_warnedIpcNotFound, L"[IPC] Everything window not found during query");
        return false;
    }

    FifoIpcGuard ipcGuard(g_everythingIpcLock);
    if (!ipcGuard.Acquired()) {
        return false;
    }

    EnsureIpcThreadInitialized();
    IpcSlot& slot = g_ipcSlot;
    if (!slot.hWnd || !slot.hDoneEvent) {
        Log(L"[IPC] IPC reply window unavailable");
        return false;
    }

    DWORD token = ++g_replyTokenCounter;
    if (token == 0) {
        token = ++g_replyTokenCounter;
    }

    {
        std::lock_guard<std::mutex> slotLock(slot.slotMutex);
        ::ResetEvent(slot.hDoneEvent);
        slot.success = false;
        slot.totAvailable = 0;
        slot.expectedSender = hEverything;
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
                        EVERYTHING_IPC_QUERY2_REQUEST_DATE_MODIFIED;
    q2->sort_type = 1;

    auto* target = reinterpret_cast<WCHAR*>(buf.data() + sizeof(EVERYTHING_IPC_QUERY2));
    ::StringCchCopyW(target, queryLen + 1, query.c_str());

    COPYDATASTRUCT cds{};
    cds.dwData = EVERYTHING_IPC_COPYDATA_QUERY2W;
    cds.cbData = querySize;
    cds.lpData = buf.data();

    const ULONGLONG tStart = ::GetTickCount64();
    DWORD_PTR dwResult = 0;
    const LRESULT lr = ::SendMessageTimeoutW(hEverything, WM_COPYDATA,
                                             reinterpret_cast<WPARAM>(slot.hWnd),
                                             reinterpret_cast<LPARAM>(&cds),
                                             SMTO_ABORTIFHUNG, 3000, &dwResult);
    if (lr == 0) {
        const DWORD err = ::GetLastError();
        if (err == ERROR_ACCESS_DENIED) {
            WarnOnce(g_warnedUipiBlock,
                     L"[IPC] SendMessageTimeoutW blocked by UIPI (err=0x%08X, class='%ls'). Everything may be "
                     L"running as Administrator.",
                     err, ipcClass.c_str());
        } else {
            WarnOnce(g_warnedIpcTimeout, L"[IPC] SendMessageTimeoutW failed (token=%lu, err=0x%08X, class='%ls')",
                     token, err, ipcClass.c_str());
        }
        Log(L"[IPC] SendMessageTimeoutW failed (token=%lu, err=0x%08X)", token, err);
    }

    bool ok = false;
    if (lr != 0) {
        DWORD waitRes = WAIT_TIMEOUT;
        if (g_hStopEvent) {
            HANDLE waits[2] = {slot.hDoneEvent, g_hStopEvent};
            waitRes = ::WaitForMultipleObjects(2, waits, FALSE, 3000);
        } else {
            waitRes = ::WaitForSingleObject(slot.hDoneEvent, 3000);
        }
        const ULONGLONG elapsed = ::GetTickCount64() - tStart;
        if (waitRes == WAIT_OBJECT_0) {
            std::lock_guard<std::mutex> slotLock(slot.slotMutex);
            if (slot.success) {
                outBatch = std::move(slot.results);
                if (pTotAvailable)
                    *pTotAvailable = slot.totAvailable;
                ok = true;
                const bool isFirstBatch = (offset == 0);
                const bool isFinalBatch = (outBatch.empty() || offset + outBatch.size() >= slot.totAvailable);
                const bool isSampledBatch = ((offset / 2500) % 40 == 0);
                const bool isSlowBatch = (elapsed > 200);
                if (isFirstBatch || isFinalBatch || isSampledBatch || isSlowBatch) {
                    Log(L"[IPC] Query ok (%llums, offset=%lu, class='%ls', items=%zu, totAvailable=%lu)", elapsed,
                        offset, ipcClass.c_str(), outBatch.size(), slot.totAvailable);
                }
            }
        } else {
            std::lock_guard<std::mutex> slotLock(slot.slotMutex);
            slot.expectedToken = 0;
            if (!g_unloading.load()) {
                WarnOnce(g_warnedIpcTimeout, L"[IPC] Everything reply timeout (%llums, wait=0x%08X, class='%ls')",
                         elapsed, waitRes, ipcClass.c_str());
                Log(L"[IPC] Wait timeout (%llums, wait=0x%08X, token=%lu)", elapsed, waitRes, token);
            }
        }
    } else {
        std::lock_guard<std::mutex> slotLock(slot.slotMutex);
        slot.expectedToken = 0;
    }

    return ok;
}
// ============================================================================
// Background Prefetch Worker Engine
// ============================================================================
static HANDLE g_hPrefetchThread = nullptr;
static std::mutex g_prefetchMutex;
static std::deque<std::shared_ptr<SearchSession>> g_prefetchQueue;
static std::atomic<bool> g_prefetchThreadRunning{false};

static DWORD WINAPI PrefetchThreadProc(LPVOID) {
    ::SetThreadPriority(::GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    constexpr size_t kPrefetchLookahead = 10000;
    while (g_prefetchThreadRunning.load() && !g_unloading.load()) {
        if (g_pendingShChangeRefresh.exchange(false, std::memory_order_acq_rel) && !g_unloading.load()) {
            if (g_hStopEvent) {
                ::WaitForSingleObject(g_hStopEvent, 250);
            }
            if (!g_unloading.load()) {
                ProcessPendingShChangeRefresh();
            }
            continue;
        }
        std::shared_ptr<SearchSession> session;
        {
            std::lock_guard<std::mutex> lock(g_prefetchMutex);
            if (!g_prefetchQueue.empty()) {
                session = g_prefetchQueue.front();
                g_prefetchQueue.pop_front();
                if (session) {
                    session->inPrefetchQueue.store(false, std::memory_order_release);
                }
            }
        }

        if (!session) {
            if (g_hPrefetchEvent) {
                ::WaitForSingleObject(g_hPrefetchEvent, INFINITE);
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
            const size_t lookaheadLimit =
                session->lastRequestedIndex.load(std::memory_order_relaxed) + kPrefetchLookahead;
            const size_t loadedEnd = session->baseOffset + session->items.size();
            if (loadedEnd >= effectiveLimit || loadedEnd >= lookaheadLimit) {
                continue;
            }

            session->isFetchingBatch = true;
            const DWORD remaining = effectiveLimit - static_cast<DWORD>(loadedEnd);
            batchSize = (remaining < 2500) ? remaining : 2500;
            offset = static_cast<DWORD>(loadedEnd);
            queryToRun = session->effectiveQuery;
        }

        std::vector<esx::QueryResultItem> fetchedBatch;
        DWORD tot = 0;
        const bool ok = QueryPageDirect(queryToRun, offset, batchSize, fetchedBatch, &tot);

        {
            std::lock_guard<std::mutex> lock(session->sessionMutex);
            session->isFetchingBatch = false;
            session->batchCv.notify_all();

            if (!session->isCancelled.load() && session->loaded &&
                (session->baseOffset + session->items.size()) == offset) {
                if (ok && !fetchedBatch.empty()) {
                    try {
                        session->items.insert(session->items.end(),
                                              std::make_move_iterator(fetchedBatch.begin()),
                                              std::make_move_iterator(fetchedBatch.end()));
                        const size_t newLoadedEnd = session->baseOffset + session->items.size();
                        const DWORD maxLimit = GetEffectiveMaxResults(session->totAvailable);
                        const size_t lookaheadLimit =
                            session->lastRequestedIndex.load(std::memory_order_relaxed) + kPrefetchLookahead;
                        if (fetchedBatch.size() == batchSize && newLoadedEnd < maxLimit &&
                            newLoadedEnd < lookaheadLimit) {
                            needMore = true;
                        }
                    } catch (const std::bad_alloc&) {
                        const size_t currentEnd = session->baseOffset + session->items.size();
                        session->totAvailable = static_cast<DWORD>(currentEnd);
                        WarnOnce(g_warnedOom,
                                 L"[SESSION] Memory limit reached during prefetch (items=%zu); capping results",
                                 currentEnd);
                    }
                } else {
                    session->totAvailable = static_cast<DWORD>(session->baseOffset + session->items.size());
                }
            }
        }

        if (needMore && !session->isCancelled.load() && !g_unloading.load()) {
            if (!session->inPrefetchQueue.exchange(true, std::memory_order_acq_rel)) {
                std::lock_guard<std::mutex> lock(g_prefetchMutex);
                g_prefetchQueue.push_back(session);
            }
        }
    }
    return 0;
}

void EnsurePrefetchThreadInitialized() {
    if (g_unloading.load()) {
        return;
    }
    std::lock_guard<std::mutex> lock(g_prefetchMutex);
    if (g_unloading.load() || g_hPrefetchThread)
        return;

    if (!g_hPrefetchEvent) {
        g_hPrefetchEvent = ::CreateEventW(nullptr, FALSE, FALSE, nullptr);
    }
    g_prefetchThreadRunning.store(true);
    g_hPrefetchThread = CreateThread(nullptr, 0, PrefetchThreadProc, nullptr, 0, nullptr);
}

void QueueSessionPrefetch(const std::shared_ptr<SearchSession>& session) {
    if (!session || g_unloading.load())
        return;
    if (session->inPrefetchQueue.exchange(true, std::memory_order_acq_rel)) {
        return;
    }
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
    uintptr_t tabIdentityKey = 0;
    HWND tabHwnd = nullptr;
    std::shared_ptr<SearchSession> session;
};
static std::unordered_map<uintptr_t, PendingNavSession> g_navPending;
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

    const uintptr_t identityKey = reinterpret_cast<uintptr_t>(tabIdentity);
    PendingNavSession replaced;
    size_t pendingCount = 0;
    {
        std::lock_guard<std::mutex> lock(g_navSessionMutex);
        auto& slot = hTab ? g_navPendingByTab[hTab] : g_navPending[identityKey];
        replaced = std::move(slot);
        slot.tabIdentityKey = identityKey;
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
            auto it = g_navPending.find(reinterpret_cast<uintptr_t>(tabIdentity));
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
static std::mutex g_liveFoldersMutex;
static std::unordered_set<CFolder*> g_liveFolders;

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
    std::shared_ptr<SearchSession> m_session;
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
                      public IEverythingFolderType,
                      public IEverythingFolderInternal {
  public:
    static HRESULT Create(REFIID riid, void** ppv);
    CFolder() {
        OnComObjectCreated(g_liveFolderCount);
        bool becameNonEmpty = false;
        {
            std::lock_guard<std::mutex> lock(g_liveFoldersMutex);
            becameNonEmpty = g_liveFolders.empty();
            g_liveFolders.insert(this);
        }
        if (becameNonEmpty) {
            NotifyShChangeRegistrationState(true);
        }
    }
    ~CFolder();

    bool TryAddRef() {
        LONG cur = m_ref;
        while (cur > 0) {
            const LONG prev = ::InterlockedCompareExchange(&m_ref, cur + 1, cur);
            if (prev == cur) {
                return true;
            }
            cur = prev;
        }
        return false;
    }

    uint32_t GetActiveQuerySeq() const {
        return m_activeQuerySeq.load(std::memory_order_acquire);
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

    void SetScopeDisplayName(const std::wstring& label) {
        std::lock_guard<std::mutex> lock(m_folderMutex);
        m_scopeDisplayName = label;
    }

    std::wstring GetScopeDisplayName() const {
        std::lock_guard<std::mutex> lock(m_folderMutex);
        return m_scopeDisplayName;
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
        m_activeQuerySeq.store(session ? seq : 0, std::memory_order_release);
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
    HRESULT STDMETHODCALLTYPE GetFolderType(FOLDERTYPEID* pftid) override;

    enum class PidlFetchResult {
        Created,
        FilteredOut,
        NeedLoad,
        CancelledOrEnd,
    };

    bool EnsureLoaded(size_t index);
    bool IsIncluded(size_t index, DWORD flags) const;
    PidlFetchResult TryCreateItemPidl(const std::shared_ptr<SearchSession>& session, size_t index, DWORD flags,
                                      PITEMID_CHILD* outPidl);
    void ReleaseEnumeratedCache(uint32_t querySeq);

    friend class CEnumIDList;

  private:
    LONG m_ref = 1;
    std::atomic<uint32_t> m_activeQuerySeq{0};
    std::atomic<int> m_initialViewMode{static_cast<int>(FVM_CONTENT)};
    std::atomic<bool> m_appliedIconSize{false};
    mutable std::mutex m_folderMutex;
    HWND m_hTabWnd = nullptr;
    ComPtr<IUnknown> m_tabIdentity;
    ComPtr<IUnknown> m_spSite;
    PIDLIST_ABSOLUTE m_rootPidl = nullptr;
    std::wstring m_scopeDisplayName;
    std::shared_ptr<SearchSession> m_session;

    static constexpr size_t kMaxParentFolderCache = 128;
    mutable std::mutex m_parentCacheMutex;
    std::deque<std::wstring> m_parentCacheOrder;
    std::unordered_map<std::wstring, ComPtr<IShellFolder2>> m_parentCache;

    void EnsureSessionBinding();
    ComPtr<IFolderView2> GetActiveFolderView2() const;
    ComPtr<IShellFolder2> GetOrCacheParentFolder(const std::wstring& dirPath);
    HRESULT DelegateGetDetailsEx(PCUITEMID_CHILD pidl, const SHCOLUMNID* pscid, VARIANT* pv);
};

CFolder::~CFolder() {
    {
        std::unordered_map<std::wstring, ComPtr<IShellFolder2>> oldParentCache;
        std::deque<std::wstring> oldOrder;
        std::lock_guard<std::mutex> lock(m_parentCacheMutex);
        oldParentCache.swap(m_parentCache);
        oldOrder.swap(m_parentCacheOrder);
    }
    bool becameEmpty = false;
    {
        std::lock_guard<std::mutex> lock(g_liveFoldersMutex);
        g_liveFolders.erase(this);
        becameEmpty = g_liveFolders.empty();
    }
    if (becameEmpty) {
        NotifyShChangeRegistrationState(false);
        DirectoryInternTable::Instance().Clear();
    }
    if (m_rootPidl) {
        ::CoTaskMemFree(m_rootPidl);
        m_rootPidl = nullptr;
    }
    OnComObjectDestroyed(g_liveFolderCount);
}

HRESULT CFolder::Create(REFIID riid, void** ppv) {
    if (!ppv)
        return E_POINTER;
    *ppv = nullptr;
    if (g_unloading.load(std::memory_order_acquire)) {
        return CO_E_SERVER_STOPPING;
    }
    auto* folder = new (std::nothrow) CFolder();
    if (!folder)
        return E_OUTOFMEMORY;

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
    } else if (IsEqualIID(riid, kIID_IFolderType)) {
        *ppv = static_cast<IEverythingFolderType*>(this);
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
    const HWND oldTab = GetTabHwnd();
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
        auto oldSession = GetSession();
        if (oldSession && (!oldTab || !::IsWindow(oldTab))) {
            oldSession->isCancelled.store(true, std::memory_order_release);
            oldSession->batchCv.notify_all();
        }
        SetTabIdentity(nullptr);
        TabContextManager::Instance().RemoveIfWindowClosed(oldTab);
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
                                         tabCtx->tabIdentityKey == reinterpret_cast<uintptr_t>(tabIdentity.Get());
            {
                std::lock_guard<std::mutex> lock(session->sessionMutex);
                query = session->query;
                querySeq = session->querySeq;
            }
            std::lock_guard<std::mutex> lock(m_folderMutex);
            if (!m_session) {
                m_session = session;
                m_activeQuerySeq.store(querySeq, std::memory_order_release);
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
                m_activeQuerySeq.store(querySeq, std::memory_order_release);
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

HRESULT STDMETHODCALLTYPE CFolder::EnumObjects(HWND hwndOwner, DWORD grfFlags, IEnumIDList** ppenumIDList) {
    if (!ppenumIDList)
        return E_POINTER;
    *ppenumIDList = nullptr;

    if (!GetTabHwnd() && hwndOwner) {
        HWND tab = AncestorWithClass(hwndOwner, L"ShellTabWindowClass");
        if (IsVerifiedShellTabWindow(tab)) {
            SetTabHwnd(tab);
        }
    }
    EnsureSessionBinding();

    const HWND hTab = GetTabHwnd();
    auto tabIdentity = GetTabIdentity();
    Log(L"[TAB] CFolder::EnumObjects (pid=%lu, tab=%p, identity=%p, seq=%u)", ::GetCurrentProcessId(), hTab,
        tabIdentity.Get(), GetActiveQuerySeq());
    Log(L"[SESSION] CFolder::EnumObjects called (pid=%lu, grfFlags=0x%08X, tab=%p, identity=%p, TID=%lu)",
        ::GetCurrentProcessId(), grfFlags, hTab, tabIdentity.Get(), ::GetCurrentThreadId());

    if (g_unloading.load(std::memory_order_acquire)) {
        return E_FAIL;
    }
    auto* enumList = new (std::nothrow) CEnumIDList(this, nullptr, grfFlags);
    if (!enumList)
        return E_OUTOFMEMORY;

    const HRESULT hr = enumList->QueryInterface(IID_PPV_ARGS(ppenumIDList));
    enumList->Release();
    return hr;
}

HRESULT STDMETHODCALLTYPE CFolder::BindToObject(PCUIDLIST_RELATIVE pidl, IBindCtx*, REFIID riid, void** ppv) {
    if (!ppv)
        return E_POINTER;
    *ppv = nullptr;
    if (g_unloading.load(std::memory_order_acquire)) {
        return E_FAIL;
    }
    std::wstring scopeLabel;
    if (!GetScopePidlLabel(pidl, scopeLabel)) {
        return E_NOTIMPL;
    }
    auto* child = new (std::nothrow) CFolder();
    if (!child)
        return E_OUTOFMEMORY;
    child->SetScopeDisplayName(scopeLabel);
    PIDLIST_ABSOLUTE baseRoot = m_rootPidl ? ::ILCloneFull(m_rootPidl) : CreateRootPidl();
    if (baseRoot) {
        PIDLIST_ABSOLUTE combined = ::ILCombine(baseRoot, reinterpret_cast<PCUIDLIST_RELATIVE>(pidl));
        ::CoTaskMemFree(baseRoot);
        if (combined) {
            child->Initialize(combined);
            ::CoTaskMemFree(combined);
        }
    }
    const HRESULT hr = child->QueryInterface(riid, ppv);
    child->Release();
    return hr;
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
        size_t prev = session->lastRequestedIndex.load(std::memory_order_relaxed);
        while (index > prev && !session->lastRequestedIndex.compare_exchange_weak(prev, index,
                                                                                  std::memory_order_relaxed)) {
        }
    }

    {
        std::unique_lock<std::mutex> lock(session->sessionMutex);

        // 1. Wait if another thread is currently fetching the batch containing or approaching this index
        if (session->isFetchingBatch &&
            (index < session->baseOffset || index >= session->baseOffset + session->items.size())) {
            session->batchCv.wait(lock, [session, index] {
                return !session->isFetchingBatch ||
                       (index >= session->baseOffset && index < session->baseOffset + session->items.size()) ||
                       session->isCancelled.load() || g_unloading.load();
            });
        }

        if (session->isCancelled.load() || g_unloading.load()) {
            return false;
        }

        if (session->loaded && index < session->baseOffset) {
            std::deque<esx::QueryResultItem>().swap(session->items);
            session->baseOffset = 0;
            session->loaded = false;
            session->lastRequestedIndex.store(index, std::memory_order_relaxed);
        }

        const size_t loadedEnd = session->baseOffset + session->items.size();
        if (session->loaded && index >= session->baseOffset && index < loadedEnd) {
            return true;
        }

        if (!session->loaded) {
            if (session->query.empty()) {
                std::deque<esx::QueryResultItem>().swap(session->items);
                session->baseOffset = 0;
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
            if (index >= loadedEnd && loadedEnd < effectiveLimit) {
                session->isFetchingBatch = true;
                const DWORD remaining = effectiveLimit - static_cast<DWORD>(loadedEnd);
                batchSize = (remaining < 2500) ? remaining : 2500;
                offset = static_cast<DWORD>(loadedEnd);
                queryToRun = session->effectiveQuery;
                isInitial = false;
            } else {
                return index >= session->baseOffset && index < loadedEnd;
            }
        }

        queryForLog = session->query;
        querySeq = session->querySeq;
    }

    HWND tabId = GetTabHwnd();
    if (isInitial) {
        Log(L"[SESSION] Initial Everything query (seq=%u, tab=%p, query='%ls', batch=%lu)",
            querySeq, tabId, queryForLog.c_str(), batchSize);
    } else if ((offset / 2500) % 40 == 0) {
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
            session->items.assign(std::make_move_iterator(fetchedBatch.begin()),
                                  std::make_move_iterator(fetchedBatch.end()));
            session->baseOffset = 0;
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
            try {
                session->items.insert(session->items.end(),
                                      std::make_move_iterator(fetchedBatch.begin()),
                                      std::make_move_iterator(fetchedBatch.end()));
                const size_t newLoadedEnd = session->baseOffset + session->items.size();
                const DWORD maxLimit = GetEffectiveMaxResults(session->totAvailable);
                if (fetchedBatch.size() < batchSize || newLoadedEnd >= maxLimit) {
                    session->totAvailable = static_cast<DWORD>(newLoadedEnd);
                } else if (newLoadedEnd < index + 10000) {
                    QueueSessionPrefetch(session);
                }
                if ((offset / 2500) % 40 == 0 || newLoadedEnd >= session->totAvailable) {
                    Log(L"[SESSION] Paging query succeeded (seq=%u, tab=%p, itemsLoaded=%zu, totAvailable=%lu)",
                        session->querySeq, tabId, newLoadedEnd, session->totAvailable);
                }
            } catch (const std::bad_alloc&) {
                const size_t currentEnd = session->baseOffset + session->items.size();
                session->totAvailable = static_cast<DWORD>(currentEnd);
                WarnOnce(g_warnedOom,
                         L"[SESSION] Memory limit reached during paging (items=%zu); capping results",
                         currentEnd);
            }
        } else {
            session->totAvailable = static_cast<DWORD>(session->baseOffset + session->items.size());
        }
    }

    return index >= session->baseOffset && index < session->baseOffset + session->items.size();
}

bool CFolder::IsIncluded(size_t index, DWORD flags) const {
    auto session = GetSession();
    if (!session)
        return false;
    std::lock_guard<std::mutex> lock(session->sessionMutex);
    if (index < session->baseOffset || index >= session->baseOffset + session->items.size())
        return false;
    const bool isFolder = session->items[index - session->baseOffset].isFolder;
    if (isFolder && !(flags & SHCONTF_FOLDERS))
        return false;
    if (!isFolder && !(flags & SHCONTF_NONFOLDERS))
        return false;
    if (isFolder && !g_settings.includeFolders)
        return false;
    return true;
}

void CFolder::ReleaseEnumeratedCache(uint32_t querySeq) {
    auto session = GetSession();
    if (!session)
        return;
    std::lock_guard<std::mutex> lock(session->sessionMutex);
    if (session->querySeq != querySeq || session->isFetchingBatch || session->items.empty()) {
        return;
    }
    session->baseOffset += session->items.size();
    std::deque<esx::QueryResultItem>().swap(session->items);
}

CFolder::PidlFetchResult CFolder::TryCreateItemPidl(const std::shared_ptr<SearchSession>& session, size_t index,
                                                    DWORD flags, PITEMID_CHILD* outPidl) {
    if (!outPidl) {
        return PidlFetchResult::CancelledOrEnd;
    }
    *outPidl = nullptr;
    if (!session || session->isCancelled.load(std::memory_order_relaxed) || g_unloading.load()) {
        return PidlFetchResult::CancelledOrEnd;
    }
    if ((index & 0xFF) == 0) {
        size_t prev = session->lastRequestedIndex.load(std::memory_order_relaxed);
        while (index > prev && !session->lastRequestedIndex.compare_exchange_weak(prev, index,
                                                                                  std::memory_order_relaxed)) {
        }
    }
    bool needPrefetch = false;
    PidlFetchResult result = PidlFetchResult::NeedLoad;
    {
        std::lock_guard<std::mutex> lock(session->sessionMutex);
        const size_t loadedEnd = session->baseOffset + session->items.size();
        if (session->loaded && index >= session->baseOffset && index < loadedEnd) {
            const DWORD maxLimit = GetEffectiveMaxResults(session->totAvailable);
            if (index >= maxLimit) {
                return PidlFetchResult::CancelledOrEnd;
            }
            const size_t localIdx = index - session->baseOffset;
            const esx::QueryResultItem& itm = session->items[localIdx];
            const bool excluded = (itm.isFolder && !(flags & SHCONTF_FOLDERS)) ||
                                  (!itm.isFolder && !(flags & SHCONTF_NONFOLDERS)) ||
                                  (itm.isFolder && !g_settings.includeFolders);
            if (excluded) {
                result = PidlFetchResult::FilteredOut;
            } else {
                *outPidl = CreateItemPidl(itm, static_cast<uint32_t>(index + 1));
                result = (*outPidl != nullptr) ? PidlFetchResult::Created : PidlFetchResult::FilteredOut;
            }
            if (localIdx >= 2500) {
                const size_t dropCount = localIdx + 1;
                session->items.erase(session->items.begin(),
                                     session->items.begin() + static_cast<ptrdiff_t>(dropCount));
                session->baseOffset += dropCount;
            }
            if (!session->isFetchingBatch && loadedEnd < maxLimit && loadedEnd < index + 10000) {
                needPrefetch = true;
            }
        }
    }
    if (needPrefetch) {
        QueueSessionPrefetch(session);
    }
    return result;
}

static int FastCompareLogicalW(const WCHAR* s1, const WCHAR* s2) {
    const WCHAR* p1 = s1;
    const WCHAR* p2 = s2;
    for (; *p1 && *p2; ++p1, ++p2) {
        const WCHAR c1 = *p1;
        const WCHAR c2 = *p2;
        if (c1 >= 0x80 || c2 >= 0x80 || (c1 >= L'0' && c1 <= L'9') || (c2 >= L'0' && c2 <= L'9')) {
            return ::StrCmpLogicalW(p1, p2);
        }
        const WCHAR l1 = (c1 >= L'A' && c1 <= L'Z') ? static_cast<WCHAR>(c1 + (L'a' - L'A')) : c1;
        const WCHAR l2 = (c2 >= L'A' && c2 <= L'Z') ? static_cast<WCHAR>(c2 + (L'a' - L'A')) : c2;
        if (l1 != l2) {
            return (l1 < l2) ? -1 : 1;
        }
    }
    if (*p1 == *p2) {
        return 0;
    }
    return (*p1 == L'\0') ? -1 : 1;
}

static int FastCompareAsciiI(const WCHAR* s1, const WCHAR* s2) {
    const WCHAR* p1 = s1;
    const WCHAR* p2 = s2;
    for (; *p1 && *p2; ++p1, ++p2) {
        const WCHAR c1 = *p1;
        const WCHAR c2 = *p2;
        if (c1 >= 0x80 || c2 >= 0x80) {
            return ::StrCmpIW(p1, p2);
        }
        const WCHAR l1 = (c1 >= L'A' && c1 <= L'Z') ? static_cast<WCHAR>(c1 + (L'a' - L'A')) : c1;
        const WCHAR l2 = (c2 >= L'A' && c2 <= L'Z') ? static_cast<WCHAR>(c2 + (L'a' - L'A')) : c2;
        if (l1 != l2) {
            return (l1 < l2) ? -1 : 1;
        }
    }
    if (*p1 == *p2) {
        return 0;
    }
    return (*p1 == L'\0') ? -1 : 1;
}

HRESULT STDMETHODCALLTYPE CFolder::CompareIDs(LPARAM lParam, PCUIDLIST_RELATIVE pidl1, PCUIDLIST_RELATIVE pidl2) {
    const auto* d1 = GetPidlItemData(pidl1);
    const auto* d2 = GetPidlItemData(pidl2);
    if (!d1 || !d2) {
        std::wstring s1, s2;
        const bool isScope1 = GetScopePidlLabel(pidl1, s1);
        const bool isScope2 = GetScopePidlLabel(pidl2, s2);
        if (isScope1 || isScope2) {
            if (isScope1 && isScope2) {
                return MakeCompareResult(FastCompareAsciiI(s1.c_str(), s2.c_str()));
            }
            return MakeCompareResult(isScope1 ? -1 : 1);
        }
        return E_INVALIDARG;
    }

    if ((lParam & SHCIDS_CANONICALONLY) != 0) {
        std::wstring p1, p2;
        GetPidlPath(pidl1, p1);
        GetPidlPath(pidl2, p2);
        return MakeCompareResult(FastCompareAsciiI(p1.c_str(), p2.c_str()));
    }

    const bool f1 = (d1->flags & kFlagIsFolder) != 0;
    const bool f2 = (d2->flags & kFlagIsFolder) != 0;
    if (f1 != f2) {
        return MakeCompareResult(f1 ? -1 : 1);
    }

    const UINT column = static_cast<UINT>(lParam & SHCIDS_COLUMNMASK);
    if (column == 0 && d1->sortOrder != 0 && d2->sortOrder != 0 && d1->sortOrder != d2->sortOrder) {
        return MakeCompareResult(d1->sortOrder < d2->sortOrder ? -1 : 1);
    }

    int cmp = 0;
    switch (column) {
    case 0: {
        std::wstring n1, n2;
        GetPidlName(d1, n1);
        GetPidlName(d2, n2);
        cmp = FastCompareLogicalW(n1.c_str(), n2.c_str());
        break;
    }
    case 1: {
        std::wstring p1, p2;
        GetPidlPath(pidl1, p1);
        GetPidlPath(pidl2, p2);
        cmp = FastCompareLogicalW(p1.c_str(), p2.c_str());
        break;
    }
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
    default: {
        std::wstring p1, p2;
        GetPidlPath(pidl1, p1);
        GetPidlPath(pidl2, p2);
        cmp = FastCompareLogicalW(p1.c_str(), p2.c_str());
        break;
    }
    }

    if (cmp == 0) {
        if (d1->sortOrder != 0 && d2->sortOrder != 0 && d1->sortOrder != d2->sortOrder) {
            cmp = (d1->sortOrder < d2->sortOrder) ? -1 : 1;
        } else {
            std::wstring p1, p2;
            GetPidlPath(pidl1, p1);
            GetPidlPath(pidl2, p2);
            cmp = FastCompareAsciiI(p1.c_str(), p2.c_str());
        }
    }

    return MakeCompareResult(cmp);
}

HRESULT STDMETHODCALLTYPE CFolder::CreateViewObject(HWND hwndOwner, REFIID riid, void** ppv) {
    if (!ppv)
        return E_POINTER;
    *ppv = nullptr;
    if (g_unloading.load(std::memory_order_acquire)) {
        return E_FAIL;
    }

    if (!GetTabHwnd() && hwndOwner) {
        HWND tab = AncestorWithClass(hwndOwner, L"ShellTabWindowClass");
        if (IsVerifiedShellTabWindow(tab)) {
            SetTabHwnd(tab);
        }
    }

    EnsureSessionBinding();

    if (IsEqualIID(riid, IID_IExplorerPaneVisibility)) {
        return QueryInterface(riid, ppv);
    }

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
    {
        std::wstring scopeLabel;
        if (GetScopePidlLabel(apidl[0], scopeLabel)) {
            *rgfInOut &= (SFGAO_FOLDER | SFGAO_BROWSABLE | SFGAO_HASSUBFOLDER);
            return S_OK;
        }
    }

    bool allFolders = true;
    bool allFiles = true;
    bool anyValid = false;
    for (UINT i = 0; i < cidl; ++i) {
        bool isFolder = false;
        if (GetPidlIsFolder(apidl[i], isFolder)) {
            anyValid = true;
            if (isFolder) {
                allFiles = false;
            } else {
                allFolders = false;
            }
        } else {
            allFolders = false;
            allFiles = false;
        }
    }

    SFGAOF attrs = SFGAO_FILESYSTEM | SFGAO_CANCOPY | SFGAO_CANMOVE | SFGAO_CANLINK | SFGAO_CANDELETE |
                   SFGAO_HASPROPSHEET;
    if (anyValid && allFolders) {
        attrs |= (SFGAO_FOLDER | SFGAO_BROWSABLE | SFGAO_HASSUBFOLDER | SFGAO_STORAGE | SFGAO_STORAGEANCESTOR |
                  SFGAO_FILESYSANCESTOR | SFGAO_DROPTARGET);
    } else if (anyValid && allFiles) {
        attrs |= SFGAO_STREAM;
    }
    *rgfInOut &= attrs;
    return S_OK;
}

class CFileSystemBindData final : public IFileSystemBindData {
  public:
    explicit CFileSystemBindData(const WIN32_FIND_DATAW& fd) noexcept : m_fd(fd) {}

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) {
            return E_POINTER;
        }
        *ppv = nullptr;
        if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IFileSystemBindData)) {
            *ppv = static_cast<IFileSystemBindData*>(this);
            AddRef();
            return S_OK;
        }
        return E_NOINTERFACE;
    }

    ULONG STDMETHODCALLTYPE AddRef() override {
        return static_cast<ULONG>(::InterlockedIncrement(&m_ref));
    }

    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG ref = static_cast<ULONG>(::InterlockedDecrement(&m_ref));
        if (ref == 0) {
            delete this;
        }
        return ref;
    }

    HRESULT STDMETHODCALLTYPE SetFindData(const WIN32_FIND_DATAW* pfd) override {
        if (!pfd) {
            return E_POINTER;
        }
        m_fd = *pfd;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetFindData(WIN32_FIND_DATAW* pfd) override {
        if (!pfd) {
            return E_POINTER;
        }
        *pfd = m_fd;
        return S_OK;
    }

  private:
    LONG m_ref = 1;
    WIN32_FIND_DATAW m_fd{};
};

static const wchar_t* GetUiObjectRiidTag(REFIID riid) noexcept {
    if (IsEqualIID(riid, IID_IContextMenu) || IsEqualIID(riid, IID_IContextMenu2) ||
        IsEqualIID(riid, IID_IContextMenu3)) {
        return L"IContextMenu";
    }
    if (IsEqualIID(riid, IID_IDataObject)) {
        return L"IDataObject";
    }
    if (IsEqualIID(riid, IID_IExtractIconW)) {
        return L"IExtractIconW";
    }
    if (IsEqualIID(riid, IID_IExtractIconA)) {
        return L"IExtractIconA";
    }
    if (IsEqualIID(riid, IID_IQueryInfo)) {
        return L"IQueryInfo";
    }
    if (IsEqualIID(riid, IID_IDropTarget)) {
        return L"IDropTarget";
    }
    if (IsEqualIID(riid, IID_IQueryAssociations)) {
        return L"IQueryAssociations";
    }
    return L"Other";
}

static PIDLIST_ABSOLUTE ParsePathToPidl(const std::wstring& path, bool isFolder = false,
                                        bool allowSimpleFallback = false, HRESULT* outHr = nullptr,
                                        DWORD* outAttrErr = nullptr) {
    if (outHr) {
        *outHr = E_INVALIDARG;
    }
    if (outAttrErr) {
        *outAttrErr = ERROR_SUCCESS;
    }
    if (path.empty()) {
        return nullptr;
    }
    PIDLIST_ABSOLUTE pidl = nullptr;
    const HRESULT hrDirect = ::SHParseDisplayName(path.c_str(), nullptr, &pidl, 0, nullptr);
    if (outHr) {
        *outHr = hrDirect;
    }
    if (SUCCEEDED(hrDirect) && pidl) {
        return pidl;
    }

    const bool isLocalDrivePath = (path.size() >= 3 && path[1] == L':' && path[2] == L'\\');
    const std::wstring extPath = isLocalDrivePath ? (L"\\\\?\\" + path) : path;

    // Fallback 1: resolve 8.3 short path via \\?\ prefix (long paths on 8.3-enabled volumes)
    if (isLocalDrivePath) {
        const DWORD needed = ::GetShortPathNameW(extPath.c_str(), nullptr, 0);
        if (needed > 0 && needed < 32768) {
            std::wstring shortPath(needed, L'\0');
            const DWORD written = ::GetShortPathNameW(extPath.c_str(), shortPath.data(), needed);
            if (written > 0 && written < needed) {
                shortPath.resize(written);
                if (shortPath.rfind(L"\\\\?\\", 0) == 0) {
                    shortPath.erase(0, 4);
                }
                if (shortPath != path &&
                    SUCCEEDED(::SHParseDisplayName(shortPath.c_str(), nullptr, &pidl, 0, nullptr)) && pidl) {
                    if (outHr) {
                        *outHr = S_OK;
                    }
                    return pidl;
                }
            }
        }
    }

    // Fallback 2: IBindCtx + STR_FILE_SYS_BIND_DATA (handles long paths without 8.3,
    // reparse points, and read-only icon/tooltip resolution for stale/offline entries)
    WIN32_FIND_DATAW fd{};
    bool hasFindData = false;
    WIN32_FILE_ATTRIBUTE_DATA fad{};
    if (::GetFileAttributesExW(extPath.c_str(), GetFileExInfoStandard, &fad)) {
        fd.dwFileAttributes = fad.dwFileAttributes;
        fd.ftCreationTime = fad.ftCreationTime;
        fd.ftLastAccessTime = fad.ftLastAccessTime;
        fd.ftLastWriteTime = fad.ftLastWriteTime;
        fd.nFileSizeHigh = fad.nFileSizeHigh;
        fd.nFileSizeLow = fad.nFileSizeLow;
        hasFindData = true;
    } else {
        const DWORD attrErr = ::GetLastError();
        if (outAttrErr) {
            *outAttrErr = attrErr;
        }
        if (allowSimpleFallback) {
            fd.dwFileAttributes = isFolder ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_NORMAL;
            hasFindData = true;
        }
    }

    if (hasFindData) {
        const size_t slashPos = path.find_last_of(L"\\/");
        const std::wstring_view fileName =
            (slashPos != std::wstring::npos && slashPos + 1 < path.size())
                ? std::wstring_view(path).substr(slashPos + 1)
                : std::wstring_view(path);
        const size_t copyLen = std::min(fileName.size(), static_cast<size_t>(MAX_PATH - 1));
        std::memcpy(fd.cFileName, fileName.data(), copyLen * sizeof(wchar_t));
        fd.cFileName[copyLen] = L'\0';

        ComPtr<IBindCtx> spBindCtx;
        if (SUCCEEDED(::CreateBindCtx(0, &spBindCtx)) && spBindCtx) {
            ComPtr<IFileSystemBindData> spBindData;
            *spBindData.Put() = new CFileSystemBindData(fd);
            if (SUCCEEDED(spBindCtx->RegisterObjectParam(const_cast<LPOLESTR>(STR_FILE_SYS_BIND_DATA),
                                                         spBindData.Get()))) {
                const HRESULT hrBind = ::SHParseDisplayName(path.c_str(), spBindCtx.Get(), &pidl, 0, nullptr);
                if (SUCCEEDED(hrBind) && pidl) {
                    if (outHr) {
                        *outHr = S_OK;
                    }
                    return pidl;
                }
            }
        }
    }
    return nullptr;
}

HRESULT STDMETHODCALLTYPE CFolder::GetUIObjectOf(HWND hwndOwner, UINT cidl, PCUITEMID_CHILD_ARRAY apidl, REFIID riid,
                                                 UINT* rgfReserved, void** ppv) {
    if (!ppv)
        return E_POINTER;
    *ppv = nullptr;
    if (cidl == 0 || !apidl)
        return E_INVALIDARG;

    {
        std::wstring scopeLabel;
        if (GetScopePidlLabel(apidl[0], scopeLabel)) {
            return E_NOINTERFACE;
        }
    }

    const bool isExtractIcon = IsEqualIID(riid, IID_IExtractIconW) || IsEqualIID(riid, IID_IExtractIconA);
    const bool isIconOrInfo = isExtractIcon || IsEqualIID(riid, IID_IQueryInfo);

    // Fast path for single-item UI objects: reuse cached parent IShellFolder2
    if (cidl == 1) {
        const auto* itemData = GetPidlItemData(apidl[0]);
        std::wstring dir;
        std::wstring name;
        if (itemData && GetPidlParentDir(apidl[0], dir) && GetPidlName(itemData, name)) {
            ComPtr<IShellFolder2> spParent = GetOrCacheParentFolder(dir);
            if (spParent) {
                PIDLIST_RELATIVE pidlChild = nullptr;
                if (SUCCEEDED(spParent->ParseDisplayName(nullptr, nullptr, const_cast<LPWSTR>(name.c_str()), nullptr,
                                                         &pidlChild, nullptr)) &&
                    pidlChild) {
                    PCUITEMID_CHILD childConst = pidlChild;
                    const HRESULT hrDirect =
                        spParent->GetUIObjectOf(hwndOwner, 1, &childConst, riid, rgfReserved, ppv);
                    ::CoTaskMemFree(pidlChild);
                    if (SUCCEEDED(hrDirect) && *ppv) {
                        return hrDirect;
                    }
                }
            }
        }
    }

    std::vector<PIDLIST_ABSOLUTE> validPidls;
    validPidls.reserve(cidl);
    std::wstring firstFailedPath;
    bool firstFailedIsFolder = false;
    HRESULT firstFailedHr = E_FAIL;
    DWORD firstFailedAttrErr = ERROR_SUCCESS;

    for (UINT i = 0; i < cidl; ++i) {
        std::wstring path;
        bool isFolder = false;
        GetPidlIsFolder(apidl[i], isFolder);
        if (GetPidlPath(apidl[i], path)) {
            HRESULT parseHr = E_FAIL;
            DWORD attrErr = ERROR_SUCCESS;
            if (PIDLIST_ABSOLUTE pidl = ParsePathToPidl(path, isFolder, isIconOrInfo, &parseHr, &attrErr)) {
                validPidls.push_back(pidl);
            } else if (firstFailedPath.empty()) {
                firstFailedPath = std::move(path);
                firstFailedIsFolder = isFolder;
                firstFailedHr = parseHr;
                firstFailedAttrErr = attrErr;
            }
        }
    }

    auto freeValidPidls = [&validPidls]() {
        for (auto* p : validPidls) {
            if (p) {
                ::CoTaskMemFree(p);
            }
        }
        validPidls.clear();
    };

    if (validPidls.empty()) {
        if (cidl == 1 && isExtractIcon && !firstFailedPath.empty()) {
            const DWORD fileAttrs = firstFailedIsFolder ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_NORMAL;
            const HRESULT hrIcon = ::SHCreateFileExtractIconW(firstFailedPath.c_str(), fileAttrs, riid, ppv);
            if (SUCCEEDED(hrIcon) && *ppv) {
                return hrIcon;
            }
        }
        static std::atomic<ULONGLONG> s_lastUiObjFailTick{0};
        static std::atomic<size_t> s_lastUiObjFailLen{0};
        const ULONGLONG now = ::GetTickCount64();
        const ULONGLONG prevTick = s_lastUiObjFailTick.load(std::memory_order_relaxed);
        const size_t prevLen = s_lastUiObjFailLen.load(std::memory_order_relaxed);
        if (firstFailedPath.size() != prevLen || (now - prevTick) >= 5000ULL) {
            s_lastUiObjFailTick.store(now, std::memory_order_relaxed);
            s_lastUiObjFailLen.store(firstFailedPath.size(), std::memory_order_relaxed);
            Log(L"[UIOBJ] GetUIObjectOf failed to resolve PIDL (cidl=%u, pathLen=%zu, hr=0x%08X, attrErr=%lu, riid=%s)",
                cidl, firstFailedPath.size(), firstFailedHr, firstFailedAttrErr, GetUiObjectRiidTag(riid));
        }
        return FAILED(firstFailedHr) ? firstFailedHr : E_FAIL;
    }

    if (validPidls.size() == 1) {
        ComPtr<IShellFolder> spParent;
        PCUITEMID_CHILD pidlChild = nullptr;
        if (SUCCEEDED(::SHBindToParent(validPidls[0], IID_PPV_ARGS(&spParent), &pidlChild)) && spParent && pidlChild) {
            const HRESULT hrDirect = spParent->GetUIObjectOf(hwndOwner, 1, &pidlChild, riid, rgfReserved, ppv);
            if (SUCCEEDED(hrDirect) && *ppv) {
                freeValidPidls();
                return hrDirect;
            }
        }
    }

    ComPtr<IShellItemArray> spItemArray;
    HRESULT hr = ::SHCreateShellItemArrayFromIDLists(static_cast<UINT>(validPidls.size()),
                                                     const_cast<LPCITEMIDLIST*>(validPidls.data()), &spItemArray);
    freeValidPidls();

    if (FAILED(hr) || !spItemArray) {
        Log(L"[UIOBJ] SHCreateShellItemArrayFromIDLists failed (cidl=%u, hr=0x%08X)", cidl, hr);
        return E_FAIL;
    }

    if (IsEqualIID(riid, IID_IContextMenu) || IsEqualIID(riid, IID_IContextMenu2) ||
        IsEqualIID(riid, IID_IContextMenu3)) {
        hr = spItemArray->BindToHandler(nullptr, BHID_SFUIObject, riid, ppv);
    } else if (IsEqualIID(riid, IID_IDataObject)) {
        hr = spItemArray->BindToHandler(nullptr, BHID_DataObject, riid, ppv);
    } else {
        hr = spItemArray->BindToHandler(nullptr, BHID_SFUIObject, riid, ppv);
    }
    if (FAILED(hr) && hr != E_NOTIMPL && hr != E_NOINTERFACE) {
        Log(L"[UIOBJ] BindToHandler failed (cidl=%u, hr=0x%08X)", cidl, hr);
    }
    return hr;
}

HRESULT STDMETHODCALLTYPE CFolder::GetDisplayNameOf(PCUITEMID_CHILD pidl, SHGDNF uFlags, STRRET* pName) {
    if (!pName)
        return E_POINTER;

    {
        std::wstring scopeLabel;
        if (GetScopePidlLabel(pidl, scopeLabel)) {
            pName->uType = STRRET_WSTR;
            const std::wstring out = (uFlags & SHGDN_FORADDRESSBAR) ? GetSearchFolderTitle(scopeLabel) : scopeLabel;
            return ::SHStrDupW(out.c_str(), &pName->pOleStr);
        }
    }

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
        if (displayName.empty()) {
            displayName = GetScopeDisplayName();
        }
        if (displayName.empty()) {
            displayName = GetThisPcDisplayName();
        }
        const std::wstring out = (uFlags & SHGDN_FORADDRESSBAR) ? GetSearchFolderTitle(displayName) : displayName;
        return ::SHStrDupW(out.c_str(), &pName->pOleStr);
    }

    const bool forParsing = (uFlags & (SHGDN_FORPARSING | SHGDN_FORADDRESSBAR)) != 0;
    std::wstring display;
    if (forParsing) {
        if (!GetPidlPath(pidl, display)) {
            return E_INVALIDARG;
        }
    } else {
        const auto* itemData = GetPidlItemData(pidl);
        if (!itemData || !GetPidlName(itemData, display)) {
            return E_INVALIDARG;
        }
    }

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

ComPtr<IShellFolder2> CFolder::GetOrCacheParentFolder(const std::wstring& dirPath) {
    if (dirPath.empty() || g_unloading.load(std::memory_order_acquire)) {
        return nullptr;
    }
    {
        std::lock_guard<std::mutex> lock(m_parentCacheMutex);
        auto it = m_parentCache.find(dirPath);
        if (it != m_parentCache.end()) {
            return it->second;
        }
    }
    PIDLIST_ABSOLUTE pidlDir = ParsePathToPidl(dirPath, true);
    if (!pidlDir) {
        return nullptr;
    }
    ComPtr<IShellFolder2> spParent;
    const HRESULT hr = ::SHBindToObject(nullptr, pidlDir, nullptr, IID_PPV_ARGS(&spParent));
    ::CoTaskMemFree(pidlDir);
    if (FAILED(hr) || !spParent) {
        return nullptr;
    }
    ComPtr<IShellFolder2> evicted;
    {
        std::lock_guard<std::mutex> lock(m_parentCacheMutex);
        auto [it, inserted] = m_parentCache.try_emplace(dirPath, spParent);
        if (inserted) {
            m_parentCacheOrder.push_back(dirPath);
            if (m_parentCacheOrder.size() > kMaxParentFolderCache) {
                const std::wstring oldest = std::move(m_parentCacheOrder.front());
                m_parentCacheOrder.pop_front();
                auto oldIt = m_parentCache.find(oldest);
                if (oldIt != m_parentCache.end()) {
                    evicted = std::move(oldIt->second);
                    m_parentCache.erase(oldIt);
                }
            }
        }
    }
    return spParent;
}

HRESULT CFolder::DelegateGetDetailsEx(PCUITEMID_CHILD pidl, const SHCOLUMNID* pscid, VARIANT* pv) {
    if (!pscid || !pv || g_unloading.load(std::memory_order_acquire)) {
        return E_FAIL;
    }
    const auto* itemData = GetPidlItemData(pidl);
    if (!itemData) {
        return E_INVALIDARG;
    }
    std::wstring dir;
    std::wstring name;
    if (GetPidlParentDir(pidl, dir) && GetPidlName(itemData, name)) {
        ComPtr<IShellFolder2> spParent = GetOrCacheParentFolder(dir);
        if (spParent) {
            PIDLIST_RELATIVE pidlChild = nullptr;
            if (SUCCEEDED(spParent->ParseDisplayName(nullptr, nullptr, const_cast<LPWSTR>(name.c_str()), nullptr,
                                                     &pidlChild, nullptr)) &&
                pidlChild) {
                const HRESULT hr = spParent->GetDetailsEx(pidlChild, pscid, pv);
                ::CoTaskMemFree(pidlChild);
                if (SUCCEEDED(hr)) {
                    return hr;
                }
            }
        }
    }
    std::wstring fullPath;
    if (!GetPidlPath(pidl, fullPath)) {
        return E_FAIL;
    }
    PIDLIST_ABSOLUTE pidlFull = ParsePathToPidl(fullPath);
    if (!pidlFull) {
        return E_FAIL;
    }
    ComPtr<IShellFolder2> spParent;
    PCUITEMID_CHILD pidlChild = nullptr;
    HRESULT hr = E_FAIL;
    if (SUCCEEDED(::SHBindToParent(pidlFull, IID_PPV_ARGS(&spParent), &pidlChild)) && spParent && pidlChild) {
        hr = spParent->GetDetailsEx(pidlChild, pscid, pv);
    }
    ::CoTaskMemFree(pidlFull);
    return hr;
}

HRESULT STDMETHODCALLTYPE CFolder::GetDetailsEx(PCUITEMID_CHILD pidl, const SHCOLUMNID* pscid, VARIANT* pv) {
    if (!pscid || !pv)
        return E_POINTER;
    ::VariantInit(pv);

    const auto* itemData = GetPidlItemData(pidl);
    if (!itemData)
        return E_INVALIDARG;

    const bool isFolder = (itemData->flags & kFlagIsFolder) != 0;

    if (IsEqualPropertyKey(*pscid, PKEY_ItemNameDisplay)) {
        std::wstring name;
        if (!GetPidlName(itemData, name)) {
            return E_FAIL;
        }
        V_VT(pv) = VT_BSTR;
        V_BSTR(pv) = ::SysAllocString(name.c_str());
        return V_BSTR(pv) ? S_OK : E_OUTOFMEMORY;
    }
    if (IsEqualPropertyKey(*pscid, PKEY_ItemPathDisplay)) {
        std::wstring path;
        if (!GetPidlPath(pidl, path)) {
            return E_FAIL;
        }
        V_VT(pv) = VT_BSTR;
        V_BSTR(pv) = ::SysAllocString(path.c_str());
        return V_BSTR(pv) ? S_OK : E_OUTOFMEMORY;
    }
    if (IsEqualPropertyKey(*pscid, kPKEY_PropList_ContentViewModeForBrowse) ||
        IsEqualPropertyKey(*pscid, kPKEY_PropList_ContentViewModeForSearch)) {
        const wchar_t* propList =
            isFolder ? L"prop:~System.ItemNameDisplay;System.DateModified;~System.ItemFolderPathDisplay"
                     : L"prop:~System.ItemNameDisplay;~System.ItemFolderPathDisplay;~System.LayoutPattern.PlaceHolder;"
                       L"~System.LayoutPattern.PlaceHolder;System.ItemTypeText;System.DateModified;System.Size";
        V_VT(pv) = VT_BSTR;
        V_BSTR(pv) = ::SysAllocString(propList);
        return V_BSTR(pv) ? S_OK : E_OUTOFMEMORY;
    }
    if (IsEqualPropertyKey(*pscid, kPKEY_LayoutPattern_ContentViewModeForBrowse) ||
        IsEqualPropertyKey(*pscid, kPKEY_LayoutPattern_ContentViewModeForSearch)) {
        const wchar_t* pattern = isFolder ? L"alpha" : L"delta";
        V_VT(pv) = VT_BSTR;
        V_BSTR(pv) = ::SysAllocString(pattern);
        return V_BSTR(pv) ? S_OK : E_OUTOFMEMORY;
    }
    if (IsEqualPropertyKey(*pscid, kPKEY_ItemFolderPathDisplay) ||
        IsEqualPropertyKey(*pscid, kPKEY_ItemFolderPathDisplayNarrow)) {
        if (SUCCEEDED(DelegateGetDetailsEx(pidl, pscid, pv)) && V_VT(pv) != VT_EMPTY) {
            return S_OK;
        }
        ::VariantClear(pv);
        std::wstring dir;
        if (!GetPidlParentDir(pidl, dir)) {
            return E_FAIL;
        }
        V_VT(pv) = VT_BSTR;
        V_BSTR(pv) = ::SysAllocString(dir.c_str());
        return V_BSTR(pv) ? S_OK : E_OUTOFMEMORY;
    }
    if (IsEqualPropertyKey(*pscid, kPKEY_Size)) {
        if (isFolder) {
            return E_NOTIMPL;
        }
        V_VT(pv) = VT_UI8;
        V_UI8(pv) = itemData->fileSize;
        return S_OK;
    }
    if (IsEqualPropertyKey(*pscid, kPKEY_DateModified)) {
        FILETIME ftLocal{};
        SYSTEMTIME st{};
        DOUBLE vDate = 0.0;
        if (::FileTimeToLocalFileTime(&itemData->dateModified, &ftLocal) &&
            ::FileTimeToSystemTime(&ftLocal, &st) &&
            ::SystemTimeToVariantTime(&st, &vDate)) {
            V_VT(pv) = VT_DATE;
            V_DATE(pv) = vDate;
            return S_OK;
        }
        return E_FAIL;
    }
    if (IsEqualPropertyKey(*pscid, kPKEY_StorageProviderUIStatus) ||
        IsEqualPropertyKey(*pscid, kPKEY_ItemTypeText) ||
        IsEqualPropertyKey(*pscid, kPKEY_DateCreated)) {
        return DelegateGetDetailsEx(pidl, pscid, pv);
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
    case 0: {
        std::wstring name;
        if (!GetPidlName(itemData, name)) {
            return E_FAIL;
        }
        return ::SHStrDupW(name.c_str(), &psd->str.pOleStr);
    }
    case 1: {
        std::wstring path;
        if (!GetPidlPath(pidl, path)) {
            return E_FAIL;
        }
        return ::SHStrDupW(path.c_str(), &psd->str.pOleStr);
    }
    case 2: {
        WCHAR szSize[64] = {0};
        if ((itemData->flags & kFlagIsFolder) == 0) {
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
    case 2:
        *pscid = kPKEY_Size;
        return S_OK;
    case 3:
        *pscid = kPKEY_DateModified;
        return S_OK;
    default:
        return E_INVALIDARG;
    }
}

ComPtr<IFolderView2> CFolder::GetActiveFolderView2() const {
    ComPtr<IShellBrowser> spBrowser;
    ComPtr<IServiceProvider> spSiteSp;
    if (SUCCEEDED(const_cast<CFolder*>(this)->GetSite(IID_PPV_ARGS(&spSiteSp))) && spSiteSp) {
        spSiteSp->QueryService(SID_SShellBrowser, IID_PPV_ARGS(&spBrowser));
    }
    if (!spBrowser) {
        const_cast<CFolder*>(this)->GetSite(IID_PPV_ARGS(&spBrowser));
    }
    if (!spBrowser) {
        return nullptr;
    }
    ComPtr<IShellView> spView;
    if (FAILED(spBrowser->QueryActiveShellView(&spView)) || !spView) {
        return nullptr;
    }
    ComPtr<IFolderView2> spFv2;
    if (FAILED(spView->QueryInterface(IID_PPV_ARGS(&spFv2))) || !spFv2) {
        return nullptr;
    }
    ComPtr<IEverythingFolderInternal> spInternal;
    if (FAILED(spFv2->GetFolder(IID_IEverythingFolderInternal, reinterpret_cast<void**>(spInternal.Put()))) ||
        spInternal.Get() != static_cast<const IEverythingFolderInternal*>(this)) {
        return nullptr;
    }
    return spFv2;
}

STDMETHODIMP CFolder::MessageSFVCB(UINT uMsg, WPARAM wParam, LPARAM lParam) noexcept {
    switch (uMsg) {
    case SFVM_DEFVIEWMODE:
        if (lParam) {
            FOLDERVIEWMODE vm = FVM_CONTENT;
            int iconSz = -1;
            GetSearchViewMode(vm, iconSz);
            m_initialViewMode.store(static_cast<int>(vm), std::memory_order_release);
            *reinterpret_cast<FOLDERVIEWMODE*>(lParam) = vm;
            return S_OK;
        }
        break;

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

    case SFVM_BACKGROUNDENUMDONE:
        Log(L"[SFVCB] SFVM_BACKGROUNDENUMDONE (tab=%p, seq=%u, TID=%lu)", GetTabHwnd(), GetActiveQuerySeq(),
            ::GetCurrentThreadId());
        if (!m_appliedIconSize.exchange(true, std::memory_order_acq_rel)) {
            ComPtr<IFolderView2> spFv2 = GetActiveFolderView2();
            if (spFv2) {
                FOLDERVIEWMODE curVm = FVM_AUTO;
                int curSz = -1;
                if (SUCCEEDED(spFv2->GetViewModeAndIconSize(&curVm, &curSz)) && curVm != FVM_AUTO) {
                    const FOLDERVIEWMODE initialVm =
                        static_cast<FOLDERVIEWMODE>(m_initialViewMode.load(std::memory_order_acquire));
                    if (curVm != initialVm) {
                        SaveSearchViewMode(curVm, curSz);
                    } else {
                        FOLDERVIEWMODE prefVm = FVM_CONTENT;
                        int prefSz = -1;
                        GetSearchViewMode(prefVm, prefSz);
                        if (prefSz > 0 && curSz != prefSz) {
                            spFv2->SetViewModeAndIconSize(curVm, prefSz);
                        }
                    }
                }
            }
        }
        break;

    case SFVM_VIEWRELEASE: {
        ComPtr<IFolderView2> spFv2 = GetActiveFolderView2();
        if (spFv2) {
            FOLDERVIEWMODE curVm = FVM_AUTO;
            int curSz = -1;
            if (SUCCEEDED(spFv2->GetViewModeAndIconSize(&curVm, &curSz)) && curVm != FVM_AUTO) {
                SaveSearchViewMode(curVm, curSz);
            }
        }
        break;
    }

    case SFVM_GETNOTIFY:
        if (wParam && lParam) {
            *reinterpret_cast<LPITEMIDLIST*>(wParam) = nullptr;
            *reinterpret_cast<LONG*>(lParam) = 0;
            return S_OK;
        }
        break;

    case SFVM_GETEMPTYTEXT:
        if (lParam && wParam > 0) {
            const std::wstring emptyText = LoadMuiString(L"@shell32.dll,-32811", L"No items match your search.");
            ::StringCchCopyW(reinterpret_cast<PWSTR>(lParam), static_cast<size_t>(wParam), emptyText.c_str());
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

HRESULT STDMETHODCALLTYPE CFolder::GetPaneState(REFEXPLORERPANE ep, EXPLORERPANESTATE* peps) {
    if (!peps) {
        return E_POINTER;
    }
    if (::IsEqualGUID(ep, kEP_Commands) || ::IsEqualGUID(ep, kEP_Commands_Organize) ||
        ::IsEqualGUID(ep, kEP_Commands_View)) {
        *peps = EPS_DEFAULT_OFF | EPS_FORCE;
        return S_OK;
    }
    if (::IsEqualGUID(ep, kEP_Ribbon)) {
        *peps = EPS_DEFAULT_ON | EPS_FORCE;
        return S_OK;
    }
    *peps = EPS_DONTCARE;
    return S_OK;
}

HRESULT STDMETHODCALLTYPE CFolder::GetFolderType(FOLDERTYPEID* pftid) {
    if (!pftid) {
        return E_POINTER;
    }
    *pftid = kFOLDERTYPEID_GenericSearchResults;
    return S_OK;
}

CEnumIDList::CEnumIDList(CFolder* folder, HWND, DWORD grfFlags)
    : m_folder(folder), m_flags(grfFlags), m_index(0), m_querySeq(0) {
    OnComObjectCreated(g_liveEnumCount);
    if (m_folder) {
        m_folder->AddRef();
        m_session = m_folder->GetSession();
        m_querySeq = m_folder->GetActiveQuerySeq();
    }
}

CEnumIDList::~CEnumIDList() {
    if (g_settings.enableLogging) {
        const DWORD tot = m_folder ? m_folder->GetTotAvailable() : 0;
        const HWND hTab = m_folder ? m_folder->GetTabHwnd() : nullptr;
        Log(L"[ENUM] ~CEnumIDList destroyed (seq=%u, tab=%p, index=%zu, totAvailable=%lu, TID=%lu)", m_querySeq, hTab,
            m_index, tot, ::GetCurrentThreadId());
    }
    if (m_folder) {
        m_folder->ReleaseEnumeratedCache(m_querySeq);
        m_folder->Release();
        m_folder = nullptr;
    }
    OnComObjectDestroyed(g_liveEnumCount);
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
        PITEMID_CHILD pidl = nullptr;
        auto res = m_folder->TryCreateItemPidl(m_session, m_index, m_flags, &pidl);
        if (res == CFolder::PidlFetchResult::NeedLoad) {
            // Fetch-Before-Check invariant: load batch before evaluating limits.
            if (!m_folder->EnsureLoaded(m_index)) {
                break;
            }
            if (!m_session) {
                m_session = m_folder->GetSession();
            }
            res = m_folder->TryCreateItemPidl(m_session, m_index, m_flags, &pidl);
        }
        if (res == CFolder::PidlFetchResult::CancelledOrEnd || res == CFolder::PidlFetchResult::NeedLoad) {
            break;
        }
        if (res == CFolder::PidlFetchResult::Created && pidl) {
            rgelt[fetched++] = pidl;
        }
        m_index++;
    }

    if (pceltFetched)
        *pceltFetched = fetched;

    // Explorer calls Next one item at a time: log only the end of the enumeration and 100k checkpoints.
    if (fetched < celt || (m_index % 100000) == 0) {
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
        // Fetch-Before-Check invariant:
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
        OnComObjectCreated(g_liveFactoryCount);
    }
    ~CFolderClassFactory() {
        OnComObjectDestroyed(g_liveFactoryCount);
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
        if (g_unloading.load(std::memory_order_acquire)) {
            if (ppv) {
                *ppv = nullptr;
            }
            return CO_E_SERVER_STOPPING;
        }
        return CFolder::Create(riid, ppv);
    }

    HRESULT STDMETHODCALLTYPE LockServer(BOOL) override {
        return S_OK;
    }

  private:
    LONG m_ref = 1;
};

enum class FakeKeyKind {
    Clsid,
    ShellFolder,
    InProcServer32,
    DefaultIcon,
};

struct FakeRegHandle {
    FakeKeyKind kind;
};

static std::mutex g_fakeRegMutex;
static std::unordered_map<HKEY, FakeKeyKind> g_fakeRegHandles;

static HKEY AllocFakeRegKey(FakeKeyKind kind) {
    auto* handle = new (std::nothrow) FakeRegHandle{kind};
    if (!handle) {
        return nullptr;
    }
    const HKEY hKey = reinterpret_cast<HKEY>(handle);
    std::lock_guard<std::mutex> lock(g_fakeRegMutex);
    g_fakeRegHandles.emplace(hKey, kind);
    return hKey;
}

static bool TryGetFakeKeyKind(HKEY hKey, FakeKeyKind& outKind) {
    if (!hKey) {
        return false;
    }
    std::lock_guard<std::mutex> lock(g_fakeRegMutex);
    auto it = g_fakeRegHandles.find(hKey);
    if (it == g_fakeRegHandles.end()) {
        return false;
    }
    outKind = it->second;
    return true;
}

static bool IsFakeRegistryKey(HKEY hKey) {
    FakeKeyKind kind{};
    return TryGetFakeKeyKind(hKey, kind);
}

static void FreeFakeRegKey(HKEY hKey) {
    if (!hKey) {
        return;
    }
    bool erased = false;
    {
        std::lock_guard<std::mutex> lock(g_fakeRegMutex);
        erased = g_fakeRegHandles.erase(hKey) > 0;
    }
    if (erased) {
        delete reinterpret_cast<FakeRegHandle*>(hKey);
    }
}

static void CleanupAllFakeRegKeys() {
    std::unordered_map<HKEY, FakeKeyKind> handles;
    {
        std::lock_guard<std::mutex> lock(g_fakeRegMutex);
        handles.swap(g_fakeRegHandles);
    }
    for (const auto& entry : handles) {
        delete reinterpret_cast<FakeRegHandle*>(entry.first);
    }
}

static const std::wstring& GetDefaultSearchIconLocation() {
    static const std::wstring kIcon = [] {
        WCHAR sysDir[MAX_PATH] = {0};
        const UINT len = ::GetSystemDirectoryW(sysDir, ARRAYSIZE(sysDir));
        if (len > 0 && len < ARRAYSIZE(sysDir)) {
            return std::wstring(sysDir, len) + L"\\imageres.dll,-18";
        }
        return std::wstring(L"imageres.dll,-18");
    }();
    return kIcon;
}

static bool IsEverythingComClsidKey(LPCWSTR lpSubKey) {
    if (!lpSubKey || !*lpSubKey) {
        return false;
    }
    constexpr wchar_t kClsidPrefix[] = L"CLSID\\{7B39C2A2-3E1F-4E4C-9E58-2D9A7B1C4F60}";
    constexpr size_t kClsidPrefixLen = ARRAYSIZE(kClsidPrefix) - 1;
    if (_wcsnicmp(lpSubKey, kClsidPrefix, kClsidPrefixLen) == 0) {
        const wchar_t next = lpSubKey[kClsidPrefixLen];
        return next == L'\0' || next == L'\\';
    }
    constexpr wchar_t kClassesPrefix[] = L"Software\\Classes\\CLSID\\{7B39C2A2-3E1F-4E4C-9E58-2D9A7B1C4F60}";
    constexpr size_t kClassesPrefixLen = ARRAYSIZE(kClassesPrefix) - 1;
    if (_wcsnicmp(lpSubKey, kClassesPrefix, kClassesPrefixLen) == 0) {
        const wchar_t next = lpSubKey[kClassesPrefixLen];
        return next == L'\0' || next == L'\\';
    }
    return false;
}

static bool EndsWithInsensitive(LPCWSTR str, size_t len, LPCWSTR suffix, size_t suffixLen) {
    return len >= suffixLen && _wcsicmp(str + len - suffixLen, suffix) == 0;
}

static bool ResolveFakeSubKeyKind(HKEY hKey, LPCWSTR lpSubKey, FakeKeyKind& outKind) {
    FakeKeyKind baseKind{};
    if (TryGetFakeKeyKind(hKey, baseKind)) {
        if (!lpSubKey || *lpSubKey == L'\0') {
            outKind = baseKind;
            return true;
        }
        if (baseKind == FakeKeyKind::Clsid) {
            if (_wcsicmp(lpSubKey, L"ShellFolder") == 0) {
                outKind = FakeKeyKind::ShellFolder;
                return true;
            }
            if (_wcsicmp(lpSubKey, L"InProcServer32") == 0) {
                outKind = FakeKeyKind::InProcServer32;
                return true;
            }
            if (_wcsicmp(lpSubKey, L"DefaultIcon") == 0) {
                outKind = FakeKeyKind::DefaultIcon;
                return true;
            }
        }
        return false;
    }
    if (!g_unloading.load() && IsEverythingComClsidKey(lpSubKey)) {
        const size_t len = wcslen(lpSubKey);
        constexpr wchar_t kShellFolderSuffix[] = L"\\ShellFolder";
        constexpr wchar_t kInProcSuffix[] = L"\\InProcServer32";
        constexpr wchar_t kDefaultIconSuffix[] = L"\\DefaultIcon";
        constexpr wchar_t kClsidSuffix[] = L"{7B39C2A2-3E1F-4E4C-9E58-2D9A7B1C4F60}";
        if (EndsWithInsensitive(lpSubKey, len, kShellFolderSuffix, ARRAYSIZE(kShellFolderSuffix) - 1)) {
            outKind = FakeKeyKind::ShellFolder;
            return true;
        }
        if (EndsWithInsensitive(lpSubKey, len, kInProcSuffix, ARRAYSIZE(kInProcSuffix) - 1)) {
            outKind = FakeKeyKind::InProcServer32;
            return true;
        }
        if (EndsWithInsensitive(lpSubKey, len, kDefaultIconSuffix, ARRAYSIZE(kDefaultIconSuffix) - 1)) {
            outKind = FakeKeyKind::DefaultIcon;
            return true;
        }
        if (EndsWithInsensitive(lpSubKey, len, kClsidSuffix, ARRAYSIZE(kClsidSuffix) - 1)) {
            outKind = FakeKeyKind::Clsid;
            return true;
        }
    }
    return false;
}

static LSTATUS WriteRegBytes(const void* src, DWORD needed, DWORD regType, LPDWORD lpType, LPBYTE lpData,
                             LPDWORD lpcbData) {
    if (lpType) {
        *lpType = regType;
    }
    if (!lpData) {
        if (lpcbData) {
            *lpcbData = needed;
        }
        return ERROR_SUCCESS;
    }
    if (!lpcbData || *lpcbData < needed) {
        if (lpcbData) {
            *lpcbData = needed;
        }
        return ERROR_MORE_DATA;
    }
    memcpy(lpData, src, needed);
    *lpcbData = needed;
    return ERROR_SUCCESS;
}

static LSTATUS ResolveFakeKeyValue(FakeKeyKind kind, LPCWSTR lpValueName, LPDWORD lpType, LPBYTE lpData,
                                   LPDWORD lpcbData) {
    if (kind == FakeKeyKind::Clsid) {
        if (!lpValueName || *lpValueName == L'\0') {
            const std::wstring title = GetThisPcDisplayName();
            const DWORD needed = static_cast<DWORD>((title.length() + 1) * sizeof(wchar_t));
            return WriteRegBytes(title.c_str(), needed, REG_SZ, lpType, lpData, lpcbData);
        }
        return ERROR_FILE_NOT_FOUND;
    }
    if (kind == FakeKeyKind::ShellFolder) {
        if (lpValueName && _wcsicmp(lpValueName, L"Attributes") == 0) {
            const DWORD attr = SFGAO_FOLDER | SFGAO_BROWSABLE | SFGAO_HASSUBFOLDER;
            return WriteRegBytes(&attr, sizeof(DWORD), REG_DWORD, lpType, lpData, lpcbData);
        }
        return ERROR_FILE_NOT_FOUND;
    }
    if (kind == FakeKeyKind::InProcServer32) {
        if (!lpValueName || *lpValueName == L'\0') {
            constexpr wchar_t kServer[] = L"shell32.dll";
            return WriteRegBytes(kServer, sizeof(kServer), REG_SZ, lpType, lpData, lpcbData);
        }
        if (lpValueName && _wcsicmp(lpValueName, L"ThreadingModel") == 0) {
            constexpr wchar_t kThreading[] = L"Both";
            return WriteRegBytes(kThreading, sizeof(kThreading), REG_SZ, lpType, lpData, lpcbData);
        }
        return ERROR_FILE_NOT_FOUND;
    }
    if (kind == FakeKeyKind::DefaultIcon) {
        if (!lpValueName || *lpValueName == L'\0') {
            const std::wstring& icon = GetDefaultSearchIconLocation();
            const DWORD needed = static_cast<DWORD>((icon.length() + 1) * sizeof(wchar_t));
            return WriteRegBytes(icon.c_str(), needed, REG_SZ, lpType, lpData, lpcbData);
        }
        return ERROR_FILE_NOT_FOUND;
    }
    return ERROR_FILE_NOT_FOUND;
}

using PFN_RegOpenKeyExW = LSTATUS(WINAPI*)(HKEY, LPCWSTR, DWORD, REGSAM, PHKEY);
PFN_RegOpenKeyExW pOriginalRegOpenKeyExW = nullptr;

LSTATUS WINAPI Hook_RegOpenKeyExW(HKEY hKey, LPCWSTR lpSubKey, DWORD ulOptions, REGSAM samDesired, PHKEY phkResult) {
    if (IsFakeRegistryKey(hKey) || (!g_unloading.load() && IsEverythingComClsidKey(lpSubKey))) {
        FakeKeyKind kind{};
        if (ResolveFakeSubKeyKind(hKey, lpSubKey, kind)) {
            HKEY fakeKey = AllocFakeRegKey(kind);
            if (!fakeKey) {
                if (phkResult) {
                    *phkResult = nullptr;
                }
                return ERROR_NOT_ENOUGH_MEMORY;
            }
            if (phkResult) {
                *phkResult = fakeKey;
            } else {
                FreeFakeRegKey(fakeKey);
            }
            return ERROR_SUCCESS;
        }
        if (phkResult) {
            *phkResult = nullptr;
        }
        return ERROR_FILE_NOT_FOUND;
    }
    return pOriginalRegOpenKeyExW(hKey, lpSubKey, ulOptions, samDesired, phkResult);
}

using PFN_RegQueryValueExW = LSTATUS(WINAPI*)(HKEY, LPCWSTR, LPDWORD, LPDWORD, LPBYTE, LPDWORD);
PFN_RegQueryValueExW pOriginalRegQueryValueExW = nullptr;

LSTATUS WINAPI Hook_RegQueryValueExW(HKEY hKey, LPCWSTR lpValueName, LPDWORD lpReserved, LPDWORD lpType, LPBYTE lpData,
                                     LPDWORD lpcbData) {
    FakeKeyKind kind{};
    if (TryGetFakeKeyKind(hKey, kind)) {
        return ResolveFakeKeyValue(kind, lpValueName, lpType, lpData, lpcbData);
    }
    return pOriginalRegQueryValueExW(hKey, lpValueName, lpReserved, lpType, lpData, lpcbData);
}

using PFN_RegGetValueW = LSTATUS(WINAPI*)(HKEY, LPCWSTR, LPCWSTR, DWORD, LPDWORD, PVOID, LPDWORD);
PFN_RegGetValueW pOriginalRegGetValueW = nullptr;

LSTATUS WINAPI Hook_RegGetValueW(HKEY hkey, LPCWSTR lpSubKey, LPCWSTR lpValue, DWORD dwFlags, LPDWORD pdwType,
                                 PVOID pvData, LPDWORD pcbData) {
    FakeKeyKind rootKind{};
    const bool isFakeRoot = TryGetFakeKeyKind(hkey, rootKind);
    const bool isEverythingSubKey = !g_unloading.load() && IsEverythingComClsidKey(lpSubKey);
    if (isFakeRoot || isEverythingSubKey) {
        FakeKeyKind targetKind = rootKind;
        if ((lpSubKey && *lpSubKey) && !ResolveFakeSubKeyKind(hkey, lpSubKey, targetKind)) {
            return ERROR_FILE_NOT_FOUND;
        }
        DWORD actualType = REG_NONE;
        const LSTATUS status =
            ResolveFakeKeyValue(targetKind, lpValue, &actualType, static_cast<LPBYTE>(pvData), pcbData);
        if (status == ERROR_SUCCESS || status == ERROR_MORE_DATA) {
            const DWORD typeMask = dwFlags & 0xFFFF;
            if (typeMask != 0 && (dwFlags & RRF_RT_ANY) != RRF_RT_ANY) {
                const bool okDword = (actualType == REG_DWORD) && (typeMask & RRF_RT_REG_DWORD);
                const bool okSz = (actualType == REG_SZ) && (typeMask & RRF_RT_REG_SZ);
                if (!okDword && !okSz) {
                    return ERROR_UNSUPPORTED_TYPE;
                }
            }
            if (pdwType) {
                *pdwType = actualType;
            }
        }
        return status;
    }
    return pOriginalRegGetValueW(hkey, lpSubKey, lpValue, dwFlags, pdwType, pvData, pcbData);
}

using PFN_RegCloseKey = LSTATUS(WINAPI*)(HKEY);
PFN_RegCloseKey pOriginalRegCloseKey = nullptr;

LSTATUS WINAPI Hook_RegCloseKey(HKEY hKey) {
    if (IsFakeRegistryKey(hKey)) {
        FreeFakeRegKey(hKey);
        return ERROR_SUCCESS;
    }
    return pOriginalRegCloseKey(hKey);
}

static bool TryGetEverythingClassFactory(REFCLSID rclsid, REFIID riid, LPVOID* ppv, const wchar_t* source,
                                         HRESULT* outHr) {
    if (g_unloading.load() || !::IsEqualCLSID(rclsid, CLSID_EverythingSearchFolder)) {
        return false;
    }
    if (!ppv) {
        *outHr = E_POINTER;
        return true;
    }
    *ppv = nullptr;
    auto* factory = new (std::nothrow) CFolderClassFactory();
    if (!factory) {
        *outHr = E_OUTOFMEMORY;
        return true;
    }
    *outHr = factory->QueryInterface(riid, ppv);
    factory->Release();
    static std::atomic<bool> s_loggedFirstFactory{false};
    if (FAILED(*outHr) || !s_loggedFirstFactory.exchange(true, std::memory_order_acq_rel)) {
        Log(L"[COM] %ls intercepted (hr=0x%08X)", source, *outHr);
    }
    return true;
}

using PFN_CoGetClassObject = HRESULT(STDAPICALLTYPE*)(REFCLSID, DWORD, LPVOID, REFIID, LPVOID*);
PFN_CoGetClassObject pOriginalCoGetClassObject = nullptr;

HRESULT STDAPICALLTYPE Hook_CoGetClassObject(REFCLSID rclsid, DWORD dwClsContext, LPVOID pvReserved, REFIID riid,
                                             LPVOID* ppv) {
    HRESULT hr = E_FAIL;
    if (TryGetEverythingClassFactory(rclsid, riid, ppv, L"CoGetClassObject", &hr)) {
        return hr;
    }
    return pOriginalCoGetClassObject(rclsid, dwClsContext, pvReserved, riid, ppv);
}

using PFN_DllGetClassObject = HRESULT(STDAPICALLTYPE*)(REFCLSID, REFIID, LPVOID*);
PFN_DllGetClassObject pOriginalShell32DllGetClassObject = nullptr;

HRESULT STDAPICALLTYPE Hook_Shell32DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID* ppv) {
    HRESULT hr = E_FAIL;
    if (TryGetEverythingClassFactory(rclsid, riid, ppv, L"shell32!DllGetClassObject", &hr)) {
        return hr;
    }
    return pOriginalShell32DllGetClassObject(rclsid, riid, ppv);
}

using PFN_CoCreateInstance = HRESULT(STDAPICALLTYPE*)(REFCLSID, LPUNKNOWN, DWORD, REFIID, LPVOID*);
PFN_CoCreateInstance pOriginalCoCreateInstance = nullptr;

HRESULT STDAPICALLTYPE Hook_CoCreateInstance(REFCLSID rclsid, LPUNKNOWN pUnkOuter, DWORD dwClsContext, REFIID riid,
                                             LPVOID* ppv) {
    if (!g_unloading.load() && ::IsEqualCLSID(rclsid, CLSID_EverythingSearchFolder)) {
        if (!ppv) {
            return E_POINTER;
        }
        *ppv = nullptr;
        if (pUnkOuter) {
            return CLASS_E_NOAGGREGATION;
        }
        const HRESULT hr = CFolder::Create(riid, ppv);
        Log(L"[COM] CoCreateInstance intercepted (ctx=0x%lX, hr=0x%08X)", dwClsContext, hr);
        return hr;
    }
    return pOriginalCoCreateInstance(rclsid, pUnkOuter, dwClsContext, riid, ppv);
}

using PFN_CoCreateInstanceEx = HRESULT(STDAPICALLTYPE*)(REFCLSID, IUnknown*, DWORD, COSERVERINFO*, DWORD, MULTI_QI*);
PFN_CoCreateInstanceEx pOriginalCoCreateInstanceEx = nullptr;

HRESULT STDAPICALLTYPE Hook_CoCreateInstanceEx(REFCLSID Clsid, IUnknown* punkOuter, DWORD dwClsCtx,
                                               COSERVERINFO* pServerInfo, DWORD dwCount, MULTI_QI* pResults) {
    if (!g_unloading.load() && ::IsEqualCLSID(Clsid, CLSID_EverythingSearchFolder)) {
        if (!pResults || dwCount == 0) {
            return E_INVALIDARG;
        }
        if (punkOuter) {
            for (DWORD i = 0; i < dwCount; ++i) {
                pResults[i].pItf = nullptr;
                pResults[i].hr = CLASS_E_NOAGGREGATION;
            }
            return CLASS_E_NOAGGREGATION;
        }
        ComPtr<IUnknown> spUnk;
        const HRESULT hrCreate = CFolder::Create(IID_IUnknown, reinterpret_cast<void**>(spUnk.Put()));
        if (FAILED(hrCreate) || !spUnk) {
            for (DWORD i = 0; i < dwCount; ++i) {
                pResults[i].pItf = nullptr;
                pResults[i].hr = hrCreate;
            }
            Log(L"[COM] CoCreateInstanceEx create failed (ctx=0x%lX, hr=0x%08X)", dwClsCtx, hrCreate);
            return hrCreate;
        }
        DWORD successCount = 0;
        for (DWORD i = 0; i < dwCount; ++i) {
            pResults[i].pItf = nullptr;
            if (!pResults[i].pIID) {
                pResults[i].hr = E_INVALIDARG;
                continue;
            }
            pResults[i].hr = spUnk->QueryInterface(*pResults[i].pIID, reinterpret_cast<void**>(&pResults[i].pItf));
            if (SUCCEEDED(pResults[i].hr)) {
                ++successCount;
            }
        }
        const HRESULT hrRet =
            (successCount == dwCount) ? S_OK : (successCount > 0 ? CO_S_NOTALLINTERFACES : E_NOINTERFACE);
        Log(L"[COM] CoCreateInstanceEx intercepted (ctx=0x%lX, count=%lu, ok=%lu, hr=0x%08X)", dwClsCtx, dwCount,
            successCount, hrRet);
        return hrRet;
    }
    return pOriginalCoCreateInstanceEx(Clsid, punkOuter, dwClsCtx, pServerInfo, dwCount, pResults);
}

static bool IsEverythingClsidMatch(PCWSTR pszCLSID, const CLSID* pclsid) {
    if (pclsid && ::IsEqualCLSID(*pclsid, CLSID_EverythingSearchFolder)) {
        return true;
    }
    if (pszCLSID && _wcsicmp(pszCLSID, L"{7B39C2A2-3E1F-4E4C-9E58-2D9A7B1C4F60}") == 0) {
        return true;
    }
    return false;
}

static bool TryCreateEverythingFolderForSHCo(PCWSTR pszCLSID, const CLSID* pclsid, IUnknown* pUnkOuter, REFIID riid,
                                             void** ppv, const wchar_t* apiName, HRESULT* outHr) {
    if (g_unloading.load() || !IsEverythingClsidMatch(pszCLSID, pclsid)) {
        return false;
    }
    if (!ppv) {
        *outHr = E_POINTER;
        return true;
    }
    *ppv = nullptr;
    if (pUnkOuter) {
        *outHr = CLASS_E_NOAGGREGATION;
        return true;
    }
    *outHr = CFolder::Create(riid, ppv);
    Log(L"[COM] %ls intercepted (hr=0x%08X)", apiName, *outHr);
    return true;
}

using PFN_SHCoCreateInstance = HRESULT(STDAPICALLTYPE*)(PCWSTR, const CLSID*, IUnknown*, REFIID, void**);
PFN_SHCoCreateInstance pOriginalSHCoCreateInstanceWorker = nullptr;
PFN_SHCoCreateInstance pOriginalSHCoCreateInstance = nullptr;

HRESULT STDAPICALLTYPE Hook_SHCoCreateInstanceWorker(PCWSTR pszCLSID, const CLSID* pclsid, IUnknown* pUnkOuter,
                                                     REFIID riid, void** ppv) {
    HRESULT hr = E_FAIL;
    if (TryCreateEverythingFolderForSHCo(pszCLSID, pclsid, pUnkOuter, riid, ppv, L"SHCoCreateInstanceWorker", &hr)) {
        return hr;
    }
    return pOriginalSHCoCreateInstanceWorker(pszCLSID, pclsid, pUnkOuter, riid, ppv);
}

HRESULT STDAPICALLTYPE Hook_SHCoCreateInstance(PCWSTR pszCLSID, const CLSID* pclsid, IUnknown* pUnkOuter, REFIID riid,
                                               void** ppv) {
    HRESULT hr = E_FAIL;
    if (TryCreateEverythingFolderForSHCo(pszCLSID, pclsid, pUnkOuter, riid, ppv, L"SHCoCreateInstance", &hr)) {
        return hr;
    }
    return pOriginalSHCoCreateInstance(pszCLSID, pclsid, pUnkOuter, riid, ppv);
}

static bool IsEverythingRegItemPidl(PCIDLIST_ABSOLUTE pidl) {
    if (!pidl || pidl->mkid.cb < 4 + sizeof(CLSID)) {
        return false;
    }
    const auto* bytes = reinterpret_cast<const BYTE*>(pidl);
    if (bytes[2] == 0x1F) {
        CLSID clsid{};
        memcpy(&clsid, bytes + 4, sizeof(CLSID));
        return ::IsEqualCLSID(clsid, CLSID_EverythingSearchFolder) != FALSE;
    }
    return false;
}

using PFN_SHChangeNotifyRegister = ULONG(WINAPI*)(HWND, int, LONG, UINT, int, const SHChangeNotifyEntry*);
PFN_SHChangeNotifyRegister pOriginalSHChangeNotifyRegister = nullptr;

ULONG WINAPI Hook_SHChangeNotifyRegister(HWND hwnd, int fSources, LONG fEvents, UINT wMsg, int cEntries,
                                         const SHChangeNotifyEntry* pshcne) {
    if (cEntries > 0 && pshcne) {
        bool hasOurPidl = false;
        for (int i = 0; i < cEntries; ++i) {
            if (IsEverythingRegItemPidl(pshcne[i].pidl)) {
                hasOurPidl = true;
                break;
            }
        }
        if (hasOurPidl) {
            std::vector<SHChangeNotifyEntry> filtered;
            filtered.reserve(static_cast<size_t>(cEntries));
            for (int i = 0; i < cEntries; ++i) {
                if (!IsEverythingRegItemPidl(pshcne[i].pidl)) {
                    filtered.push_back(pshcne[i]);
                }
            }
            if (filtered.empty()) {
                return 0;
            }
            return pOriginalSHChangeNotifyRegister(hwnd, fSources, fEvents, wMsg, static_cast<int>(filtered.size()),
                                                   filtered.data());
        }
    }
    return pOriginalSHChangeNotifyRegister(hwnd, fSources, fEvents, wMsg, cEntries, pshcne);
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

using PFN_IUnknown_QueryService = HRESULT(STDAPICALLTYPE*)(IUnknown*, REFGUID, REFIID, void**);
PFN_IUnknown_QueryService pOriginalIUnknown_QueryService = nullptr;

HRESULT STDAPICALLTYPE Hook_IUnknown_QueryService(IUnknown* punk, REFGUID guidService, REFIID riid, void** ppvOut) {
    if (!punk || !ppvOut || g_unloading.load(std::memory_order_relaxed) ||
        !::IsEqualGUID(guidService, kSID_ShellTaskScheduler) ||
        !::IsEqualIID(riid, kIID_IShellTaskScheduler2)) {
        return pOriginalIUnknown_QueryService(punk, guidService, riid, ppvOut);
    }

    thread_local bool t_inQueryServiceHook = false;
    if (t_inQueryServiceHook) {
        return pOriginalIUnknown_QueryService(punk, guidService, riid, ppvOut);
    }
    t_inQueryServiceHook = true;
    struct ReentrancyReset {
        bool& flag;
        ~ReentrancyReset() {
            flag = false;
        }
    } resetGuard{t_inQueryServiceHook};

    ComPtr<IFolderView> spFolderView;
    if (SUCCEEDED(punk->QueryInterface(IID_PPV_ARGS(&spFolderView))) && spFolderView) {
        auto spInternal = GetEverythingFolderFromFolderView(spFolderView.Get());
        if (spInternal) {
            *ppvOut = nullptr;
            Log(L"[SCHED] Isolated per-tab task scheduler requested for Everything view (pid=%lu, tab=%p)",
                ::GetCurrentProcessId(), spInternal->GetTabHwnd());
            return E_NOINTERFACE;
        }
    }

    return pOriginalIUnknown_QueryService(punk, guidService, riid, ppvOut);
}

static bool GetFolderFromDefView(void* pThis, std::wstring& outPath, std::wstring& outDisplayName,
                                 bool* pOutIsGlobalVirtual = nullptr) {
    if (pOutIsGlobalVirtual) {
        *pOutIsGlobalVirtual = false;
    }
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

    if (pOutIsGlobalVirtual) {
        *pOutIsGlobalVirtual = IsGlobalVirtualFolderPidl(pidl, clsid);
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
        effectiveQuery = L"!<attrib:h|attrib:s> " + effectiveQuery;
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
        ::GetCurrentProcessId(), hTab, reinterpret_cast<void*>(tabCtx->tabIdentityKey), querySeq);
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

        if (!HasNonWhitespaceChar(q)) {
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
        if (!tabCtx || !tabCtx->isSearching.load()) {
            return pOriginalSearchOnTextFilter ? pOriginalSearchOnTextFilter(pThis) : S_OK;
        }
        if (!IsDefViewActive(spBrowser.Get(), pThis) || !HasFocusedTextCaret(pThis)) {
            Log(L"[HOOK] Empty search ignored without active search focus (pid=%lu, tab=%p)",
                ::GetCurrentProcessId(), hTab);
            return S_OK;
        }
        Log(L"[HOOK] Query is empty (tab=%p), restoring base folder view", hTab);
        RestoreBaseFolderView(spBrowser.Get(), tabCtx, hTab);
        return S_OK;
    }

    if (!HasNonWhitespaceChar(query)) {
        Log(L"[HOOK] Query '%ls' contains only whitespace (tab=%p)", query.c_str(), hTab);
        return S_OK;
    }

    std::wstring ipcClass;
    HWND hEverything = FindEverythingIpcWindow(&ipcClass);
    if (!hEverything) {
        WarnOnce(g_warnedIpcNotFound,
                 L"[HOOK] Everything IPC window not found; delegating to native Windows Search");
        Log(L"[HOOK] Everything window not found, delegating to native search");
        if (pOriginalSearchOnTextFilter) {
            return pOriginalSearchOnTextFilter(pThis);
        }
        return S_OK;
    }

    DWORD ipcErr = ERROR_SUCCESS;
    if (!IsEverythingIpcReachable(hEverything, &ipcErr)) {
        if (ipcErr == ERROR_ACCESS_DENIED) {
            WarnOnce(g_warnedUipiBlock,
                     L"[HOOK] Everything IPC blocked by UIPI (ERROR_ACCESS_DENIED, class='%ls'). Run Everything as a "
                     L"standard user with Everything Service; delegating to native search.",
                     ipcClass.c_str());
        } else {
            WarnOnce(g_warnedIpcTimeout,
                     L"[HOOK] Everything IPC unreachable (err=0x%08X, class='%ls'); delegating to native search.",
                     ipcErr, ipcClass.c_str());
        }
        if (pOriginalSearchOnTextFilter) {
            return pOriginalSearchOnTextFilter(pThis);
        }
        return S_OK;
    }

    std::wstring folderPath;
    std::wstring folderDisplayName;
    bool isGlobalVirtual = false;
    const bool gotFolder = GetFolderFromDefView(pThis, folderPath, folderDisplayName, &isGlobalVirtual);
    Log(L"[DIAG] Source folder resolved (got=%d, path='%ls', display='%ls', globalVirtual=%d, ipcClass='%ls')",
        gotFolder ? 1 : 0, folderPath.c_str(), folderDisplayName.c_str(), isGlobalVirtual ? 1 : 0, ipcClass.c_str());
    if (tabCtx) {
        if (gotFolder) {
            tabCtx->SetBaseFolder(folderPath, folderDisplayName, isGlobalVirtual);
        } else {
            ComPtr<IShellView> spCurView;
            ComPtr<IFolderView> spCurFolderView;
            GetShellViewAndFolder(pThis, spBrowser.Get(), spCurView, spCurFolderView);
            if (!spCurFolderView || !GetEverythingFolderFromFolderView(spCurFolderView.Get())) {
                tabCtx->SetBaseFolder(L"", L"", false);
            }
        }
    }

    std::wstring folder;
    std::wstring displayName;
    bool baseIsGlobalVirtual = false;
    if (tabCtx) {
        tabCtx->SnapshotSearchContext(folder, displayName, &baseIsGlobalVirtual);
    }

    if (g_settings.searchScope != SearchScope::Global) {
        const bool nonFilesystemPath = !folder.empty() && !esx::IsFileSystemPath(folder);
        const bool nonGlobalVirtualFolder = folder.empty() && !baseIsGlobalVirtual;
        if (nonFilesystemPath || nonGlobalVirtualFolder) {
            Log(L"[HOOK] Virtual/non-filesystem folder (path='%ls', display='%ls', tab=%p), delegating to native search",
                folder.c_str(), displayName.c_str(), hTab);
            if (pOriginalSearchOnTextFilter) {
                return pOriginalSearchOnTextFilter(pThis);
            }
            return S_OK;
        }
    }

    esx::QueryRequest req;
    auto session = BuildSearchSession(query, folder, displayName, req);
    {
        std::lock_guard<std::mutex> lock(session->sessionMutex);
        Log(L"[DIAG] Search session built (seq=%u, query='%ls', effective='%ls', scope='%ls')", req.seq,
            query.c_str(), session->effectiveQuery.c_str(), folder.c_str());
    }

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
            ComPtr<IFolderView2> spFv2;
            if (SUCCEEDED(spFolderView->QueryInterface(IID_PPV_ARGS(&spFv2))) && spFv2) {
                FOLDERVIEWMODE vm = FVM_AUTO;
                int iconSz = -1;
                if (SUCCEEDED(spFv2->GetViewModeAndIconSize(&vm, &iconSz)) && vm != FVM_AUTO) {
                    SaveSearchViewMode(vm, iconSz);
                }
            }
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
        PIDLIST_ABSOLUTE pidlRoot = nullptr;
        if (SUCCEEDED(::SHParseDisplayName(L"shell:::{7B39C2A2-3E1F-4E4C-9E58-2D9A7B1C4F60}", nullptr, &pidlRoot, 0,
                                           nullptr)) &&
            pidlRoot) {
            const std::wstring scopeLabel =
                !displayName.empty() ? displayName
                                     : (!folder.empty() ? GetFolderDisplayName(folder) : GetThisPcDisplayName());
            PIDLIST_RELATIVE pidlScope = CreateScopePidl(scopeLabel);
            PIDLIST_ABSOLUTE pidlTarget =
                pidlScope ? ::ILCombine(pidlRoot, reinterpret_cast<PCUIDLIST_RELATIVE>(pidlScope)) : nullptr;
            if (pidlScope) {
                ::CoTaskMemFree(pidlScope);
            }
            if (pidlTarget) {
                ::CoTaskMemFree(pidlRoot);
                pidlRoot = pidlTarget;
            }
            PublishNavPending(tabIdentity.Get(), hTab, session);
            constexpr UINT kNavFlags = SBSP_SAMEBROWSER | SBSP_ABSOLUTE | SBSP_KEEPWORDWHEELTEXT;
            const HRESULT hrNav = spBrowser->BrowseObject(pidlRoot, kNavFlags);
            ::CoTaskMemFree(pidlRoot);
            if (FAILED(hrNav)) {
                WarnOnce(g_warnedNavFailed, L"[NAV] BrowseObject failed (hr=0x%08X)", hrNav);
            }
            Log(L"[NAV] BrowseObject executed with SBSP_KEEPWORDWHEELTEXT (tab=%p, hr=0x%08X)", hTab, hrNav);
            return S_OK;
        } else {
            WarnOnce(g_warnedNavFailed, L"[NAV] SHParseDisplayName failed on virtual folder CLSID");
            Log(L"[NAV] SHParseDisplayName failed on virtual folder CLSID");
        }
    }

    return S_OK;
}

void LoadSettings() {
    const auto scopeStr = WindhawkUtils::StringSetting::make(L"searchScope");
    if (wcscmp(scopeStr.get(), L"currentFolderDirect") == 0) {
        g_settings.searchScope = SearchScope::CurrentFolderDirect;
    } else if (wcscmp(scopeStr.get(), L"global") == 0) {
        g_settings.searchScope = SearchScope::Global;
    } else {
        g_settings.searchScope = SearchScope::CurrentFolder;
    }
    const int maxRes = Wh_GetIntSetting(L"maxResults");
    g_settings.maxResults = std::clamp(maxRes, 0, 5000000);
    g_settings.includeFolders = Wh_GetIntSetting(L"includeFolders") != 0;
    g_settings.includeSystemFiles = Wh_GetIntSetting(L"includeSystemFiles") != 0;
    g_settings.enableLogging = Wh_GetIntSetting(L"enableLogging") != 0;
}

static std::atomic<UINT> g_runFromWindowThreadMsg{0};

struct RunFromWindowThreadParam {
    std::function<void()>* fn = nullptr;
    bool executed = false;
};

static LRESULT CALLBACK RunFromWindowThreadHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const auto* pCwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        const UINT targetMsg = g_runFromWindowThreadMsg.load(std::memory_order_acquire);
        if (pCwp && targetMsg != 0 && pCwp->message == targetMsg && pCwp->wParam) {
            auto* param = reinterpret_cast<RunFromWindowThreadParam*>(pCwp->wParam);
            if (!param->executed && param->fn) {
                param->executed = true;
                try {
                    (*param->fn)();
                } catch (...) {
                    Wh_Log(L"[UNINIT] Exception in RunFromWindowThread callback");
                }
            }
        }
    }
    return ::CallNextHookEx(nullptr, nCode, wParam, lParam);
}

static bool RunFromWindowThread(HWND hWnd, std::function<void()> fn) {
    if (!hWnd || !::IsWindow(hWnd)) {
        return false;
    }
    const DWORD dwThreadId = ::GetWindowThreadProcessId(hWnd, nullptr);
    if (!dwThreadId) {
        return false;
    }
    if (dwThreadId == ::GetCurrentThreadId()) {
        fn();
        return true;
    }
    UINT msg = g_runFromWindowThreadMsg.load(std::memory_order_acquire);
    if (!msg) {
        msg = ::RegisterWindowMessageW(L"WindhawkEverything_RunFromWindowThread");
        if (msg) {
            g_runFromWindowThreadMsg.store(msg, std::memory_order_release);
        }
    }
    if (!msg) {
        return false;
    }
    HHOOK hHook = ::SetWindowsHookExW(WH_CALLWNDPROC, RunFromWindowThreadHookProc, nullptr, dwThreadId);
    if (!hHook) {
        return false;
    }
    RunFromWindowThreadParam param{&fn, false};
    ::SendMessageW(hWnd, msg, reinterpret_cast<WPARAM>(&param), 0);
    ::UnhookWindowsHookEx(hHook);
    return param.executed;
}

static void NotifyShChangeRegistrationState(bool active) {
    const HWND hWnd = g_ipcSlot.hWnd;
    if (hWnd && ::IsWindow(hWnd)) {
        ::PostMessageW(hWnd, WM_EVERYTHING_UPDATE_SHCHANGE, active ? 1 : 0, 0);
    }
}

static bool PathMatchesScope(const std::wstring& path, const std::wstring& scope) {
    if (scope.empty()) {
        return true;
    }
    if (path.size() < scope.size() || _wcsnicmp(path.c_str(), scope.c_str(), scope.size()) != 0) {
        return false;
    }
    return path.size() == scope.size() || scope.back() == L'\\' || path[scope.size()] == L'\\';
}

static void ProcessPendingShChangeRefresh() {
    if (g_unloading.load()) {
        return;
    }

    static ULONGLONG s_lastAutoRefreshTick = 0;
    const ULONGLONG now = ::GetTickCount64();
    if (s_lastAutoRefreshTick != 0 && (now - s_lastAutoRefreshTick) < 1500) {
        const DWORD waitMs = static_cast<DWORD>(1500 - (now - s_lastAutoRefreshTick));
        if (g_hStopEvent) {
            ::WaitForSingleObject(g_hStopEvent, waitMs);
        }
        if (g_unloading.load()) {
            return;
        }
    }

    std::vector<std::wstring> changedPaths;
    {
        std::lock_guard<std::mutex> lock(g_shChangePathsMutex);
        changedPaths.swap(g_shChangePaths);
    }
    if (changedPaths.empty() || g_unloading.load()) {
        return;
    }

    std::vector<ComPtr<CFolder>> liveFolders;
    {
        std::lock_guard<std::mutex> lock(g_liveFoldersMutex);
        liveFolders.reserve(g_liveFolders.size());
        for (CFolder* folder : g_liveFolders) {
            if (folder && folder->TryAddRef()) {
                ComPtr<CFolder> spFolder;
                *spFolder.Put() = folder;
                liveFolders.push_back(std::move(spFolder));
            }
        }
    }

    for (const auto& folder : liveFolders) {
        if (g_unloading.load()) {
            break;
        }
        const HWND hTab = folder->GetTabHwnd();
        auto session = folder->GetSession();
        if (!session || !hTab || !::IsWindow(hTab)) {
            continue;
        }
        bool shouldRefresh = false;
        {
            std::lock_guard<std::mutex> lock(session->sessionMutex);
            if (session->loaded) {
                for (const auto& p : changedPaths) {
                    if (PathMatchesScope(p, session->folderScope)) {
                        shouldRefresh = true;
                        break;
                    }
                }
                if (shouldRefresh) {
                    session->loaded = false;
                    session->baseOffset = 0;
                    std::deque<esx::QueryResultItem>().swap(session->items);
                }
            }
        }
        if (shouldRefresh) {
            s_lastAutoRefreshTick = ::GetTickCount64();
            RunFromWindowThread(hTab, [&folder]() {
                ComPtr<IShellBrowser> spBrowser;
                ComPtr<IServiceProvider> spSiteSp;
                if (SUCCEEDED(folder->GetSite(IID_PPV_ARGS(&spSiteSp))) && spSiteSp) {
                    spSiteSp->QueryService(SID_SShellBrowser, IID_PPV_ARGS(&spBrowser));
                }
                if (!spBrowser) {
                    folder->GetSite(IID_PPV_ARGS(&spBrowser));
                }
                if (!spBrowser) {
                    return;
                }
                ComPtr<IShellView> spView;
                if (SUCCEEDED(spBrowser->QueryActiveShellView(&spView)) && spView) {
                    spView->Refresh();
                }
            });
        }
    }
}

} // namespace

// ============================================================================
// Exported COM Entry Points
// ============================================================================

// In-process COM factory is served via Hook_CoGetClassObject (no DLL export / LoadLibrary needed).

static bool IsCurrentProcessElevated() {
    HANDLE hToken = nullptr;
    if (!::OpenProcessToken(::GetCurrentProcess(), TOKEN_QUERY, &hToken) || !hToken) {
        return false;
    }
    TOKEN_ELEVATION elev{};
    DWORD retLen = 0;
    const bool ok = ::GetTokenInformation(hToken, TokenElevation, &elev, sizeof(elev), &retLen) != FALSE;
    ::CloseHandle(hToken);
    return ok && elev.TokenIsElevated != 0;
}

static std::wstring GetWindowsBuildString() {
    using PFN_RtlGetVersion = LONG(WINAPI*)(PRTL_OSVERSIONINFOW);
    HMODULE hNtDll = ::GetModuleHandleW(L"ntdll.dll");
    if (hNtDll) {
        auto pRtlGetVersion = reinterpret_cast<PFN_RtlGetVersion>(::GetProcAddress(hNtDll, "RtlGetVersion"));
        if (pRtlGetVersion) {
            RTL_OSVERSIONINFOW rovi{};
            rovi.dwOSVersionInfoSize = sizeof(rovi);
            if (pRtlGetVersion(&rovi) == 0) {
                wchar_t buf[64]{};
                ::StringCchPrintfW(buf, ARRAYSIZE(buf), L"%lu.%lu.%lu", rovi.dwMajorVersion, rovi.dwMinorVersion,
                                   rovi.dwBuildNumber);
                return buf;
            }
        }
    }
    return L"unknown";
}

static std::wstring CollectActiveWindhawkMods(size_t* outCount) {
    if (outCount) {
        *outCount = 0;
    }
    HANDLE hSnap = ::CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, ::GetCurrentProcessId());
    if (hSnap == INVALID_HANDLE_VALUE) {
        return L"unavailable";
    }
    std::vector<std::wstring> modIds;
    MODULEENTRY32W me{};
    me.dwSize = sizeof(me);
    if (::Module32FirstW(hSnap, &me)) {
        do {
            if (::StrStrIW(me.szExePath, L"\\Windhawk\\Engine\\Mods\\") != nullptr) {
                std::wstring name(me.szModule);
                if (name.size() > 4 && _wcsicmp(name.c_str() + name.size() - 4, L".dll") == 0) {
                    name.resize(name.size() - 4);
                    const size_t sep = name.find(L'_');
                    if (sep != std::wstring::npos && sep > 0) {
                        name.resize(sep);
                    }
                    modIds.push_back(std::move(name));
                }
            }
        } while (::Module32NextW(hSnap, &me));
    }
    ::CloseHandle(hSnap);

    std::sort(modIds.begin(), modIds.end());
    modIds.erase(std::unique(modIds.begin(), modIds.end()), modIds.end());
    if (outCount) {
        *outCount = modIds.size();
    }
    std::wstring joined;
    for (size_t i = 0; i < modIds.size(); ++i) {
        if (i > 0) {
            joined += L", ";
        }
        joined += modIds[i];
    }
    return joined.empty() ? L"none" : joined;
}

static void LogEnvironmentDiagnostics(const wchar_t* phase) {
    std::wstring ipcClass;
    HWND hEverything = FindEverythingIpcWindow(&ipcClass);
    DWORD ipcErr = ERROR_SUCCESS;
    const bool reachable = hEverything ? IsEverythingIpcReachable(hEverything, &ipcErr) : false;
    DWORD everythingPid = 0;
    if (hEverything) {
        ::GetWindowThreadProcessId(hEverything, &everythingPid);
    }
    const bool elevated = IsCurrentProcessElevated();

    // Tier 1 (always-on): warn immediately if Everything IPC is missing or blocked by UIPI
    if (!hEverything) {
        WarnOnce(g_warnedIpcNotFound,
                 L"[DIAG] %ls Everything IPC not found (explorerElevated=%d); searches will delegate to native "
                 L"Windows Search until Everything is running",
                 phase, elevated ? 1 : 0);
    } else if (!reachable) {
        if (ipcErr == ERROR_ACCESS_DENIED) {
            WarnOnce(g_warnedUipiBlock,
                     L"[DIAG] %ls Everything IPC blocked by UIPI (ERROR_ACCESS_DENIED, pid=%lu, class='%ls', "
                     L"explorerElevated=%d); run Everything as standard user with Everything Service",
                     phase, everythingPid, ipcClass.c_str(), elevated ? 1 : 0);
        } else {
            WarnOnce(g_warnedIpcTimeout,
                     L"[DIAG] %ls Everything IPC unreachable (err=0x%08X, pid=%lu, class='%ls', explorerElevated=%d)",
                     phase, ipcErr, everythingPid, ipcClass.c_str(), elevated ? 1 : 0);
        }
    }

    if (!g_settings.enableLogging) {
        return;
    }

    const std::wstring osVer = GetWindowsBuildString();
    size_t activeModCount = 0;
    const std::wstring activeMods = CollectActiveWindhawkMods(&activeModCount);

    Log(L"[DIAG] %ls env (os=%ls, pid=%lu, elevated=%d)", phase, osVer.c_str(), ::GetCurrentProcessId(),
        elevated ? 1 : 0);
    Log(L"[DIAG] %ls activeMods (count=%zu): %ls", phase, activeModCount, activeMods.c_str());
    Log(L"[DIAG] %ls hooks (SearchOnTextFilter=%d, GetSearchText=%d, SetTextFilter=%d)", phase,
        pOriginalSearchOnTextFilter != nullptr ? 1 : 0, pOriginalGetSearchText != nullptr ? 1 : 0,
        pOriginalSetTextFilter != nullptr ? 1 : 0);
    Log(L"[DIAG] %ls settings (scope=%d, maxResults=%d, includeFolders=%d, includeSystemFiles=%d)", phase,
        static_cast<int>(g_settings.searchScope), g_settings.maxResults, g_settings.includeFolders ? 1 : 0,
        g_settings.includeSystemFiles ? 1 : 0);
    Log(L"[DIAG] %ls Everything IPC (hwnd=%p, pid=%lu, class='%ls', reachable=%d, err=0x%08X)", phase,
        static_cast<void*>(hEverything), everythingPid, ipcClass.c_str(), reachable ? 1 : 0, ipcErr);
}

// ============================================================================
// Windhawk Mod Lifecycle
// ============================================================================

static void* ResolveProcAddress(const wchar_t* primaryDll, const wchar_t* fallbackDll, const char* procName) {
    if (primaryDll) {
        HMODULE hMod = ::GetModuleHandleW(primaryDll);
        if (hMod) {
            if (void* p = reinterpret_cast<void*>(::GetProcAddress(hMod, procName))) {
                return p;
            }
        }
    }
    if (fallbackDll) {
        HMODULE hMod = ::GetModuleHandleW(fallbackDll);
        if (!hMod) {
            hMod = ::LoadLibraryW(fallbackDll);
        }
        if (hMod) {
            if (void* p = reinterpret_cast<void*>(::GetProcAddress(hMod, procName))) {
                return p;
            }
        }
    }
    return nullptr;
}

BOOL Wh_ModInit() {
    Wh_Log(L"[INIT] Initializing Everything in File Explorer");
    g_unloading.store(false);
    g_prefetchThreadRunning.store(false);
    ResetWarningFlags();
    LoadSettings();
    LoadSearchViewMode();

    void* pRegOpenKeyExW = ResolveProcAddress(L"kernelbase.dll", L"advapi32.dll", "RegOpenKeyExW");
    void* pRegQueryValueExW = ResolveProcAddress(L"kernelbase.dll", L"advapi32.dll", "RegQueryValueExW");
    void* pRegGetValueW = ResolveProcAddress(L"kernelbase.dll", L"advapi32.dll", "RegGetValueW");
    void* pRegCloseKey = ResolveProcAddress(L"kernelbase.dll", L"advapi32.dll", "RegCloseKey");
    void* pCoGetClassObject = ResolveProcAddress(L"combase.dll", L"ole32.dll", "CoGetClassObject");
    void* pCoCreateInstance = ResolveProcAddress(L"combase.dll", L"ole32.dll", "CoCreateInstance");
    void* pCoCreateInstanceEx = ResolveProcAddress(L"combase.dll", L"ole32.dll", "CoCreateInstanceEx");
    if (!pRegOpenKeyExW || !pRegQueryValueExW || !pRegGetValueW || !pRegCloseKey || !pCoGetClassObject ||
        !pCoCreateInstance || !pCoCreateInstanceEx) {
        Wh_Log(L"[INIT] Failed to resolve registry/COM functions");
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(pRegOpenKeyExW, reinterpret_cast<void*>(Hook_RegOpenKeyExW),
                                        reinterpret_cast<void**>(&pOriginalRegOpenKeyExW)) ||
        !WindhawkUtils::SetFunctionHook(pRegQueryValueExW, reinterpret_cast<void*>(Hook_RegQueryValueExW),
                                        reinterpret_cast<void**>(&pOriginalRegQueryValueExW)) ||
        !WindhawkUtils::SetFunctionHook(pRegGetValueW, reinterpret_cast<void*>(Hook_RegGetValueW),
                                        reinterpret_cast<void**>(&pOriginalRegGetValueW)) ||
        !WindhawkUtils::SetFunctionHook(pRegCloseKey, reinterpret_cast<void*>(Hook_RegCloseKey),
                                        reinterpret_cast<void**>(&pOriginalRegCloseKey)) ||
        !WindhawkUtils::SetFunctionHook(pCoGetClassObject, reinterpret_cast<void*>(Hook_CoGetClassObject),
                                        reinterpret_cast<void**>(&pOriginalCoGetClassObject)) ||
        !WindhawkUtils::SetFunctionHook(pCoCreateInstance, reinterpret_cast<void*>(Hook_CoCreateInstance),
                                        reinterpret_cast<void**>(&pOriginalCoCreateInstance)) ||
        !WindhawkUtils::SetFunctionHook(pCoCreateInstanceEx, reinterpret_cast<void*>(Hook_CoCreateInstanceEx),
                                        reinterpret_cast<void**>(&pOriginalCoCreateInstanceEx))) {
        Wh_Log(L"[INIT] Failed to install required registry/COM hooks");
        return FALSE;
    }

    void* pSHCoCreateInstanceWorker =
        ResolveProcAddress(L"windows.storage.dll", L"shell32.dll", "SHCoCreateInstanceWorker");
    if (pSHCoCreateInstanceWorker) {
        WindhawkUtils::SetFunctionHook(pSHCoCreateInstanceWorker,
                                       reinterpret_cast<void*>(Hook_SHCoCreateInstanceWorker),
                                       reinterpret_cast<void**>(&pOriginalSHCoCreateInstanceWorker));
    }
    void* pSHCoCreateInstance = ResolveProcAddress(L"windows.storage.dll", L"shell32.dll", "SHCoCreateInstance");
    if (pSHCoCreateInstance && pSHCoCreateInstance != pSHCoCreateInstanceWorker) {
        WindhawkUtils::SetFunctionHook(pSHCoCreateInstance, reinterpret_cast<void*>(Hook_SHCoCreateInstance),
                                       reinterpret_cast<void**>(&pOriginalSHCoCreateInstance));
    }

    void* pIUnknownQueryService = ResolveProcAddress(L"shcore.dll", L"shlwapi.dll", "IUnknown_QueryService");
    if (pIUnknownQueryService) {
        WindhawkUtils::SetFunctionHook(pIUnknownQueryService, reinterpret_cast<void*>(Hook_IUnknown_QueryService),
                                       reinterpret_cast<void**>(&pOriginalIUnknown_QueryService));
    }

    void* pSHChangeNotifyRegister =
        ResolveProcAddress(L"windows.storage.dll", L"shell32.dll", "SHChangeNotifyRegister");
    if (pSHChangeNotifyRegister) {
        WindhawkUtils::SetFunctionHook(pSHChangeNotifyRegister, reinterpret_cast<void*>(Hook_SHChangeNotifyRegister),
                                       reinterpret_cast<void**>(&pOriginalSHChangeNotifyRegister));
    }

    HMODULE hShell32 = ::GetModuleHandleW(L"shell32.dll");
    if (!hShell32) {
        Wh_Log(L"[INIT] Failed to get module handle for shell32.dll");
        return FALSE;
    }

    if (void* pShell32DllGetClassObject = reinterpret_cast<void*>(::GetProcAddress(hShell32, "DllGetClassObject"))) {
        WindhawkUtils::SetFunctionHook(pShell32DllGetClassObject,
                                       reinterpret_cast<void*>(Hook_Shell32DllGetClassObject),
                                       reinterpret_cast<void**>(&pOriginalShell32DllGetClassObject));
    }

    WindhawkUtils::SYMBOL_HOOK shell32DllHooks[] = {
        {
            {LR"(private: long __cdecl CDefView::_SearchOnTextFilter(void))"},
            reinterpret_cast<void**>(&pOriginalSearchOnTextFilter),
            reinterpret_cast<void*>(Hook_SearchOnTextFilter),
            false,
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
            false,
        },
    };
    const bool hooked = WindhawkUtils::HookSymbols(hShell32, shell32DllHooks, ARRAYSIZE(shell32DllHooks));
    if (!hooked || !pOriginalSearchOnTextFilter || !pOriginalSetTextFilter) {
        Wh_Log(L"[INIT] Failed to hook required CDefView search symbols in shell32.dll");
        return FALSE;
    }

    if (!g_hStopEvent) {
        g_hStopEvent = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
    } else {
        ::ResetEvent(g_hStopEvent);
    }

    Wh_Log(L"[INIT] HookSymbols registered on shell32.dll (result=1)");
    LogEnvironmentDiagnostics(L"Startup");

    Wh_Log(L"[INIT] Everything in File Explorer initialized successfully");
    return TRUE;
}

void Wh_ModBeforeUninit() {
    g_unloading.store(true);
    g_prefetchThreadRunning.store(false);
    g_everythingIpcLock.NotifyAll();
    if (g_hStopEvent) {
        ::SetEvent(g_hStopEvent);
    }
    if (g_hPrefetchEvent) {
        ::SetEvent(g_hPrefetchEvent);
    }

    std::vector<ComPtr<CFolder>> liveFolders;
    {
        std::lock_guard<std::mutex> lock(g_liveFoldersMutex);
        liveFolders.reserve(g_liveFolders.size());
        for (CFolder* folder : g_liveFolders) {
            if (folder && folder->TryAddRef()) {
                ComPtr<CFolder> spFolder;
                *spFolder.Put() = folder;
                liveFolders.push_back(std::move(spFolder));
            }
        }
    }
    for (const auto& folder : liveFolders) {
        if (auto session = folder->GetSession()) {
            std::lock_guard<std::mutex> lock(session->sessionMutex);
            session->isCancelled.store(true, std::memory_order_release);
            session->batchCv.notify_all();
        }
    }
    std::vector<HWND> touchedTabs;
    for (const auto& folder : liveFolders) {
        HWND hTab = folder->GetTabHwnd();
        if (!hTab) {
            ComPtr<IUnknown> spSite;
            if (SUCCEEDED(folder->GetSite(IID_PPV_ARGS(&spSite))) && spSite) {
                hTab = GetTabHwndFromSite(spSite.Get());
            }
        }
        if (!hTab || !::IsWindow(hTab)) {
            continue;
        }
        if (std::find(touchedTabs.begin(), touchedTabs.end(), hTab) == touchedTabs.end()) {
            touchedTabs.push_back(hTab);
        }
        RunFromWindowThread(hTab, [&folder, hTab]() {
            ::EndMenu();
            ComPtr<IShellBrowser> spBrowser;
            ComPtr<IServiceProvider> spSiteSp;
            if (SUCCEEDED(folder->GetSite(IID_PPV_ARGS(&spSiteSp))) && spSiteSp) {
                spSiteSp->QueryService(SID_SShellBrowser, IID_PPV_ARGS(&spBrowser));
            }
            if (!spBrowser) {
                folder->GetSite(IID_PPV_ARGS(&spBrowser));
            }
            HRESULT hrNav = E_FAIL;
            if (spBrowser) {
                std::wstring baseFolderPath;
                auto tabIdentity = folder->GetTabIdentity();
                auto tabCtx = TabContextManager::Instance().Find(tabIdentity.Get(), hTab);
                if (tabCtx) {
                    std::wstring dummyDisplay;
                    tabCtx->SnapshotSearchContext(baseFolderPath, dummyDisplay);
                }
                if (!baseFolderPath.empty()) {
                    PIDLIST_ABSOLUTE pidlBase = nullptr;
                    if (SUCCEEDED(::SHParseDisplayName(baseFolderPath.c_str(), nullptr, &pidlBase, 0, nullptr)) &&
                        pidlBase) {
                        hrNav = spBrowser->BrowseObject(pidlBase, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
                        ::CoTaskMemFree(pidlBase);
                    }
                }
                if (FAILED(hrNav)) {
                    PIDLIST_ABSOLUTE pidlComputer = nullptr;
                    if (SUCCEEDED(::SHGetKnownFolderIDList(FOLDERID_ComputerFolder, 0, nullptr, &pidlComputer)) &&
                        pidlComputer) {
                        hrNav = spBrowser->BrowseObject(pidlComputer, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
                        ::CoTaskMemFree(pidlComputer);
                    }
                }
            }
            if (FAILED(hrNav)) {
                Wh_Log(L"[UNINIT] Failed to navigate tab %p away from results view (hr=0x%08X)", hTab, hrNav);
            } else {
                Log(L"[UNINIT] Navigated tab %p away from results view (hr=0x%08X)", hTab, hrNav);
            }
        });
    }
    liveFolders.clear();
    for (HWND hTab : touchedTabs) {
        if (::IsWindow(hTab)) {
            ::SendMessageTimeoutW(hTab, WM_NULL, 0, 0, SMTO_ABORTIFHUNG, 5000, nullptr);
        }
    }
    const HWND hIpcWnd = g_ipcSlot.hWnd;
    if (hIpcWnd && ::IsWindow(hIpcWnd)) {
        ::SendMessageTimeoutW(hIpcWnd, WM_EVERYTHING_UPDATE_SHCHANGE, 0, 0, SMTO_ABORTIFHUNG, 2000, nullptr);
    }
}

void Wh_ModUninit() {
    Wh_Log(L"[UNINIT] Unloading Everything in File Explorer");
    g_unloading.store(true);
    g_prefetchThreadRunning.store(false);
    g_everythingIpcLock.NotifyAll();
    if (g_hStopEvent) {
        ::SetEvent(g_hStopEvent);
    }

    // 1. Stop prefetch thread first (it may call QueryPageDirect on the IPC thread)
    if (g_hPrefetchEvent) {
        ::SetEvent(g_hPrefetchEvent);
    }
    if (g_hPrefetchThread) {
        ::WaitForSingleObject(g_hPrefetchThread, INFINITE);
        ::CloseHandle(g_hPrefetchThread);
        g_hPrefetchThread = nullptr;
    }

    // 2. Clear pending maps and queued shell-change paths
    {
        std::unordered_map<uintptr_t, PendingNavSession> pendingSessions;
        std::unordered_map<HWND, PendingNavSession> pendingTabSessions;
        std::lock_guard<std::mutex> lock(g_navSessionMutex);
        pendingSessions.swap(g_navPending);
        pendingTabSessions.swap(g_navPendingByTab);
    }
    {
        std::lock_guard<std::mutex> lock(g_shChangePathsMutex);
        g_shChangePaths.clear();
    }
    TabContextManager::Instance().ClearAll();

    // 3. Wait event-driven for all COM views/enumerators to release (returns immediately when already 0)
    {
        std::unique_lock<std::mutex> lock(g_zeroObjectsMutex);
        g_zeroObjectsCv.wait_for(lock, std::chrono::milliseconds(2500),
                                 [] { return g_objectCount.load(std::memory_order_acquire) == 0; });
    }
    const LONG remainingObjects = g_objectCount.load(std::memory_order_acquire);
    if (remainingObjects > 0) {
        Wh_Log(L"[UNINIT] %ld COM object(s) still alive after wait (folders=%ld, enums=%ld, factories=%ld)",
               remainingObjects, g_liveFolderCount.load(std::memory_order_relaxed),
               g_liveEnumCount.load(std::memory_order_relaxed), g_liveFactoryCount.load(std::memory_order_relaxed));
    } else {
        Log(L"[UNINIT] All COM objects released cleanly (folders=%ld, enums=%ld, factories=%ld)",
            g_liveFolderCount.load(std::memory_order_relaxed), g_liveEnumCount.load(std::memory_order_relaxed),
            g_liveFactoryCount.load(std::memory_order_relaxed));
    }
    DirectoryInternTable::Instance().Clear();

    // 4. Stop IPC thread after all enumerations have exited
    if (g_dwIpcThreadId) {
        ::PostThreadMessageW(g_dwIpcThreadId, WM_QUIT, 0, 0);
        g_dwIpcThreadId = 0;
    }
    if (g_hIpcThread) {
        ::WaitForSingleObject(g_hIpcThread, INFINITE);
        ::CloseHandle(g_hIpcThread);
        g_hIpcThread = nullptr;
    }

    // 5. Close shared synchronization handles and fake registry handles
    if (g_hPrefetchEvent) {
        ::CloseHandle(g_hPrefetchEvent);
        g_hPrefetchEvent = nullptr;
    }
    if (g_hStopEvent) {
        ::CloseHandle(g_hStopEvent);
        g_hStopEvent = nullptr;
    }
    CleanupAllFakeRegKeys();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"[SETTINGS] Reloading settings");
    LoadSettings();
    LoadSearchViewMode();
    ResetWarningFlags();
    LogEnvironmentDiagnostics(L"SettingsChanged");
    // Sessions preserved on settings change
}

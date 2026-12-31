// ==WindhawkMod==
// @id              everything-in-explorer
// @name            Everything in File Explorer
// @description     Replaces File Explorer search with instant Everything results directly in your folder.
// @version         1.1.2
// @author          gilnett
// @github          https://github.com/gilnett
// @donateUrl       https://buymeacoffee.com/gilnett
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lshlwapi -lshell32 -luuid -limm32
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
- **Native Windows and Everything filters**: Supports Windows File Explorer search filters (localized kind, size, date, and file type) alongside native Everything syntax.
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

## Tip: Reducing Windows Search Indexing
Because this mod uses Everything for File Explorer searches, you can limit **Windows Search Indexing**
(**Settings -> Privacy & security -> Searching Windows -> Advanced indexing options -> Modify**) to the **Start Menu**
only (saving RAM and SSD writes while keeping app search), or disable Windows Search Indexing completely if paired with
[Everything & Power Tools in the Start Menu](https://windhawk.net/mods/start-everything).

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

#include <windows.h>

#include <imm.h>
#include <knownfolders.h>
#include <ocidl.h>
#include <servprov.h>
#include <shellapi.h>
#include <shlguid.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <strsafe.h>
#include <structuredquerycondition.h>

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
#include <set>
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
static std::atomic<bool> g_warnedDbLoading{false};
static std::atomic<bool> g_warnedScopeNotIndexed{false};
static std::atomic<bool> g_warnedUnmappedFilter{false};
static std::atomic<uint64_t> g_queryIdCounter{0};
static std::atomic<uint64_t> g_staleRepliesDropped{0};

inline void ResetWarningFlags() {
    g_warnedUipiBlock.store(false);
    g_warnedIpcNotFound.store(false);
    g_warnedIpcTimeout.store(false);
    g_warnedNavFailed.store(false);
    g_warnedOom.store(false);
    g_warnedDbLoading.store(false);
    g_warnedScopeNotIndexed.store(false);
    g_warnedUnmappedFilter.store(false);
}

[[maybe_unused]] inline void Log(const wchar_t* msg) {
    if (!g_settings.enableLogging)
        return;
    Wh_Log(L"[SYMBOLS] %s", msg ? msg : L"");
}

template <typename... Args>
[[maybe_unused]] inline void Log(const wchar_t* format, Args... args) {
    if (!g_settings.enableLogging)
        return;
    wchar_t buffer[1024];
    _snwprintf_s(buffer, ARRAYSIZE(buffer), _TRUNCATE, format, args...);
    Wh_Log(L"[SYMBOLS] %s", buffer);
}

[[maybe_unused]] inline void WarnOnce(std::atomic<bool>& flag, const wchar_t* msg) {
    if (flag.exchange(true))
        return;
    Wh_Log(L"[WARN] %s", msg ? msg : L"");
}

template <typename... Args>
[[maybe_unused]] inline void WarnOnce(std::atomic<bool>& flag, const wchar_t* format, Args... args) {
    if (flag.exchange(true))
        return;
    wchar_t buffer[1024];
    _snwprintf_s(buffer, ARRAYSIZE(buffer), _TRUNCATE, format, args...);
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

inline std::wstring FormatWin32SystemMessage(DWORD errCode, const wchar_t* fallback) {
    wchar_t buffer[512]{};
    const DWORD len = ::FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, errCode, 0,
                                       buffer, ARRAYSIZE(buffer), nullptr);
    if (len == 0) {
        return fallback ? fallback : L"";
    }
    std::wstring msg(buffer, len);
    while (!msg.empty() && (msg.back() == L'\r' || msg.back() == L'\n' || msg.back() == L' ')) {
        msg.pop_back();
    }
    return msg.empty() ? (fallback ? fallback : L"") : msg;
}

class UniquePidl {
  public:
    UniquePidl() = default;
    explicit UniquePidl(PIDLIST_ABSOLUTE pidl) : m_pidl(pidl) {}
    ~UniquePidl() {
        Reset();
    }
    UniquePidl(const UniquePidl&) = delete;
    UniquePidl& operator=(const UniquePidl&) = delete;
    UniquePidl(UniquePidl&& other) noexcept : m_pidl(other.m_pidl) {
        other.m_pidl = nullptr;
    }
    UniquePidl& operator=(UniquePidl&& other) noexcept {
        if (this != std::addressof(other)) {
            Reset(other.m_pidl);
            other.m_pidl = nullptr;
        }
        return *this;
    }
    void Reset(PIDLIST_ABSOLUTE pidl = nullptr) {
        if (m_pidl) {
            ::CoTaskMemFree(m_pidl);
        }
        m_pidl = pidl;
    }
    PIDLIST_ABSOLUTE Get() const {
        return m_pidl;
    }
    PIDLIST_ABSOLUTE Clone() const {
        return m_pidl ? ::ILCloneFull(m_pidl) : nullptr;
    }

  private:
    PIDLIST_ABSOLUTE m_pidl = nullptr;
};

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

#ifndef SBSP_ACTIVATE_NOFOCUS
#define SBSP_ACTIVATE_NOFOCUS 0x00080000
#endif

// ============================================================================
// Everything IPC Protocol
// ============================================================================
#define EVERYTHING_IPC_GET_MAJOR_VERSION 0
#define EVERYTHING_IPC_GET_MINOR_VERSION 1
#define EVERYTHING_IPC_GET_REVISION 2
#define EVERYTHING_IPC_GET_BUILD_NUMBER 3
#define EVERYTHING_IPC_COPYDATA_QUERY2W 18
#define EVERYTHING_IPC_FOLDER 0x00000001
#define EVERYTHING_IPC_IS_DB_LOADED 401
#define EVERYTHING_IPC_IS_DB_BUSY 402
#define EVERYTHING_IPC_IS_ADMIN 403

#define EVERYTHING_IPC_QUERY2_REQUEST_NAME 0x00000001
#define EVERYTHING_IPC_QUERY2_REQUEST_PATH 0x00000002
#define EVERYTHING_IPC_QUERY2_REQUEST_FULL_PATH_AND_NAME 0x00000004
#define EVERYTHING_IPC_QUERY2_REQUEST_EXTENSION 0x00000008
#define EVERYTHING_IPC_QUERY2_REQUEST_SIZE 0x00000010
#define EVERYTHING_IPC_QUERY2_REQUEST_DATE_CREATED 0x00000020
#define EVERYTHING_IPC_QUERY2_REQUEST_DATE_MODIFIED 0x00000040
#define EVERYTHING_IPC_QUERY2_REQUEST_DATE_ACCESSED 0x00000080
#define EVERYTHING_IPC_QUERY2_REQUEST_ATTRIBUTES 0x00000100
#define EVERYTHING_IPC_QUERY2_REQUEST_FILE_LIST_FILE_NAME 0x00000200
#define EVERYTHING_IPC_QUERY2_REQUEST_RUN_COUNT 0x00000400
#define EVERYTHING_IPC_QUERY2_REQUEST_DATE_RUN 0x00000800
#define EVERYTHING_IPC_QUERY2_REQUEST_HIGHLIGHTED_NAME 0x00001000
#define EVERYTHING_IPC_QUERY2_REQUEST_HIGHLIGHTED_PATH 0x00002000
#define EVERYTHING_IPC_QUERY2_REQUEST_HIGHLIGHTED_FULL_PATH_AND_NAME 0x00004000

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

enum class EmptyReason : uint8_t {
    None = 0,
    EverythingIndexing = 1,
    EverythingTimeout = 2,
    EverythingRejected = 3,
};

struct SearchSession {
    static constexpr size_t kMaxShownDirs = 32768;

    std::wstring query;
    std::wstring folderScope;
    std::wstring folderDisplayName;
    std::wstring effectiveQuery;
    uint32_t querySeq = 0;
    uint64_t queryId = 0;
    HWND ownerTabHwnd = nullptr;
    ULONGLONG typedTick = 0;
    uint32_t coalescedCount = 0;
    std::deque<esx::QueryResultItem> items;
    std::set<std::wstring> shownDirs;
    bool shownDirsOverflowed = false;
    size_t baseOffset = 0;
    DWORD totAvailable = 0;
    bool loaded = false;
    ULONGLONG lastAutoRefreshTick = 0;
    ULONGLONG refreshDueTick = 0;
    std::mutex sessionMutex;
    std::condition_variable batchCv;
    bool isFetchingBatch = false;
    std::atomic<bool> isCancelled{false};
    std::atomic<size_t> lastRequestedIndex{0};
    std::atomic<bool> inPrefetchQueue{false};
    std::atomic<EmptyReason> emptyReason{EmptyReason::None};
};

static std::wstring FoldedPathNoTrailingSlash(std::wstring_view path) {
    while (path.size() > 1 && (path.back() == L'\\' || path.back() == L'/')) {
        path.remove_suffix(1);
    }
    std::wstring out(path);
    if (!out.empty()) {
        ::CharLowerBuffW(out.data(), static_cast<DWORD>(out.size()));
    }
    return out;
}

static std::wstring FoldedParentDir(std::wstring_view fullPath) {
    while (fullPath.size() > 1 && (fullPath.back() == L'\\' || fullPath.back() == L'/')) {
        fullPath.remove_suffix(1);
    }
    const size_t slash = fullPath.find_last_of(L"\\/");
    if (slash == std::wstring_view::npos) {
        return {};
    }
    return FoldedPathNoTrailingSlash(fullPath.substr(0, slash));
}

static bool PathAffectsShownResults(const std::wstring& changedPath, const std::set<std::wstring>& shownDirs,
                                    bool overflowed) {
    if (changedPath.empty()) {
        return false;
    }
    if (overflowed) {
        return true;
    }
    if (shownDirs.empty()) {
        return false;
    }
    const std::wstring folded = FoldedPathNoTrailingSlash(changedPath);
    if (folded.empty()) {
        return false;
    }
    const std::wstring parent = FoldedParentDir(folded);
    if (!parent.empty() && shownDirs.contains(parent)) {
        return true;
    }
    if (shownDirs.contains(folded)) {
        return true;
    }
    const std::wstring prefix = folded + L'\\';
    auto it = shownDirs.lower_bound(prefix);
    return it != shownDirs.end() && it->starts_with(prefix);
}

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

bool IsActiveShellTab(HWND hTab) {
    if (!hTab || !::IsWindow(hTab) || !::IsWindowVisible(hTab)) {
        return false;
    }
    const HWND hParent = ::GetParent(hTab);
    if (!hParent) {
        return true;
    }
    // On Windows 11 tabbed Explorer, inactive ShellTabWindowClass HWNDs remain WS_VISIBLE;
    // the active tab is always the topmost visible ShellTabWindowClass child in Z-order.
    HWND hTopTab = ::FindWindowExW(hParent, nullptr, L"ShellTabWindowClass", nullptr);
    while (hTopTab && !::IsWindowVisible(hTopTab)) {
        hTopTab = ::FindWindowExW(hParent, hTopTab, L"ShellTabWindowClass", nullptr);
    }
    return hTopTab == nullptr || hTopTab == hTab;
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

static void DestroyTabReplyWindow(HWND hReplyWnd);
static std::atomic<uint64_t> g_historyKeyCounter{0};

enum class SearchBoxClearSource : uint8_t {
    SearchController = 1U << 0, // Windows.UI.FileExplorer::FileExplorerSearchController::SetText
    SearchBoxVm = 1U << 1,      // FileExplorerExtensions::SearchBoxControlVM::SearchText
    ExplorerFrame = 1U << 2,    // ExplorerFrame::CSearchBox::SetSearchText
};

struct TabContext {
    static constexpr ULONGLONG kNavigatingTimeoutMs = 5000ULL;
    static constexpr ULONGLONG kClearBlockTimeoutMs = 500ULL;
    static constexpr uint8_t kAllClearSourcesMask = 0x07U;
    static constexpr ULONGLONG kQueryInFlightTimeoutMs = 35000ULL;
    static constexpr ULONGLONG kRestoreTextTimeoutMs = 2000ULL;
    static constexpr ULONGLONG kTabSwitchTimeoutMs = 2000ULL;
    static constexpr size_t kMaxHistorySessionsPerTab = 8;

    uintptr_t tabIdentityKey = 0;
    HWND shellTabHwnd = nullptr;
    mutable std::mutex ctxMutex;
    std::wstring baseFolderPath;
    std::wstring baseFolderDisplayName;
    UniquePidl baseFolderPidl;
    std::wstring pendingSearchQuery;
    std::wstring pendingSearchBoxRestoreQuery;
    std::wstring lastLoggedSearchText;
    esx::QueryRequest activeRequest;
    std::shared_ptr<SearchSession> session;
    std::shared_ptr<SearchSession> lastSession;
    uint64_t activeHistoryKey = 0;
    std::deque<std::pair<uint64_t, std::shared_ptr<SearchSession>>> historySessions;
    std::atomic<ULONGLONG> navigatingArmedTick{0};
    std::atomic<ULONGLONG> blockClearArmedTick{0};
    std::atomic<ULONGLONG> restoreSearchBoxArmedTick{0};
    std::atomic<ULONGLONG> queryInFlightArmedTick{0};
    std::atomic<ULONGLONG> lastActivityTick{0};
    std::atomic<ULONGLONG> tabSwitchArmedTick{0};
    std::atomic<HWND> ipcReplyHwnd{nullptr};
    std::atomic<HWND> savedSearchFocusHwnd{nullptr};
    std::atomic<uint32_t> coalescedCount{0};
    std::atomic<bool> isSearching{false};
    std::atomic<bool> navigating{false};
    std::atomic<bool> expectPostNavEmptyFilter{false};
    std::atomic<uint8_t> blockClearMask{0};
    std::atomic<bool> restoreSearchBoxTextArmed{false};
    std::atomic<bool> queryInFlight{false};
    std::atomic<bool> hasQueuedQuery{false};
    std::atomic<bool> restoreSearchFocusPending{false};
    std::atomic<bool> expectTabSwitchBoxClear{false};
    std::atomic<bool> expectTabSwitchFilterClear{false};
    bool baseFolderIsGlobalVirtual = false;
    std::atomic<DWORD> uiThreadId{0};
    uint64_t lastAccessTick = 0;

    void TouchActivity() {
        lastActivityTick.store(::GetTickCount64(), std::memory_order_release);
    }

    uint64_t AllocateQueryId() {
        const uint64_t id = ++g_queryIdCounter;
        TouchActivity();
        return id;
    }

    void SetNavigating(bool active) {
        if (active) {
            navigatingArmedTick.store(::GetTickCount64(), std::memory_order_release);
            navigating.store(true, std::memory_order_release);
            return;
        }
        navigating.store(false, std::memory_order_release);
        navigatingArmedTick.store(0, std::memory_order_release);
    }

    bool IsNavigatingActive() {
        if (!navigating.load(std::memory_order_acquire)) {
            return false;
        }
        const ULONGLONG armed = navigatingArmedTick.load(std::memory_order_acquire);
        if (armed != 0 && (::GetTickCount64() - armed) > kNavigatingTimeoutMs) {
            navigating.store(false, std::memory_order_release);
            navigatingArmedTick.store(0, std::memory_order_release);
            expectPostNavEmptyFilter.store(false, std::memory_order_release);
            return false;
        }
        return true;
    }

    void ArmSearchBoxClearBlock() {
        blockClearArmedTick.store(::GetTickCount64(), std::memory_order_release);
        blockClearMask.store(kAllClearSourcesMask, std::memory_order_release);
    }

    void DisarmSearchBoxClearBlock() {
        blockClearMask.store(0, std::memory_order_release);
        blockClearArmedTick.store(0, std::memory_order_release);
    }

    bool ConsumeSearchBoxClearBlock(SearchBoxClearSource source) {
        const uint8_t bit = static_cast<uint8_t>(source);
        const uint8_t prev = blockClearMask.fetch_and(static_cast<uint8_t>(~bit), std::memory_order_acq_rel);
        if ((prev & bit) == 0) {
            return false;
        }
        const ULONGLONG armed = blockClearArmedTick.load(std::memory_order_acquire);
        if (armed != 0 && (::GetTickCount64() - armed) > kClearBlockTimeoutMs) {
            DisarmSearchBoxClearBlock();
            return false;
        }
        return true;
    }

    void ArmTabSwitchExpectations() {
        tabSwitchArmedTick.store(::GetTickCount64(), std::memory_order_release);
        expectTabSwitchBoxClear.store(true, std::memory_order_release);
        expectTabSwitchFilterClear.store(true, std::memory_order_release);
    }

    void DisarmTabSwitchExpectations() {
        expectTabSwitchBoxClear.store(false, std::memory_order_release);
        expectTabSwitchFilterClear.store(false, std::memory_order_release);
        tabSwitchArmedTick.store(0, std::memory_order_release);
    }

    bool ConsumeTabSwitchBoxClear() {
        if (!expectTabSwitchBoxClear.exchange(false, std::memory_order_acq_rel)) {
            return false;
        }
        const ULONGLONG armed = tabSwitchArmedTick.load(std::memory_order_acquire);
        return armed == 0 || (::GetTickCount64() - armed) <= kTabSwitchTimeoutMs;
    }

    bool ConsumeTabSwitchFilterClear() {
        if (!expectTabSwitchFilterClear.exchange(false, std::memory_order_acq_rel)) {
            return false;
        }
        const ULONGLONG armed = tabSwitchArmedTick.load(std::memory_order_acquire);
        return armed == 0 || (::GetTickCount64() - armed) <= kTabSwitchTimeoutMs;
    }

    void SetQueryInFlight(bool active) {
        if (active) {
            queryInFlightArmedTick.store(::GetTickCount64(), std::memory_order_release);
            queryInFlight.store(true, std::memory_order_release);
            return;
        }
        queryInFlight.store(false, std::memory_order_release);
        queryInFlightArmedTick.store(0, std::memory_order_release);
    }

    bool IsQueryInFlightActive() {
        if (!queryInFlight.load(std::memory_order_acquire)) {
            return false;
        }
        const ULONGLONG armed = queryInFlightArmedTick.load(std::memory_order_acquire);
        if (armed != 0 && (::GetTickCount64() - armed) > kQueryInFlightTimeoutMs) {
            queryInFlight.store(false, std::memory_order_release);
            queryInFlightArmedTick.store(0, std::memory_order_release);
            return false;
        }
        return true;
    }

    bool ConsumeSearchBoxRestoreText(std::wstring& outText) {
        if (!restoreSearchBoxTextArmed.exchange(false, std::memory_order_acq_rel)) {
            return false;
        }
        const ULONGLONG armed = restoreSearchBoxArmedTick.exchange(0, std::memory_order_acq_rel);
        if (armed != 0 && (::GetTickCount64() - armed) > kRestoreTextTimeoutMs) {
            std::lock_guard<std::mutex> lock(ctxMutex);
            pendingSearchBoxRestoreQuery.clear();
            return false;
        }
        std::lock_guard<std::mutex> lock(ctxMutex);
        if (pendingSearchBoxRestoreQuery.empty()) {
            return false;
        }
        outText = std::move(pendingSearchBoxRestoreQuery);
        pendingSearchBoxRestoreQuery.clear();
        return true;
    }

    std::shared_ptr<SearchSession> GetSession() const {
        std::lock_guard<std::mutex> lock(ctxMutex);
        return session;
    }

    void UpsertHistorySessionLocked(uint64_t key, const std::shared_ptr<SearchSession>& s) {
        if (key == 0 || !s) {
            return;
        }
        for (auto& entry : historySessions) {
            if (entry.first == key) {
                entry.second = s;
                return;
            }
        }
        historySessions.emplace_back(key, s);
        while (historySessions.size() > kMaxHistorySessionsPerTab) {
            historySessions.pop_front();
        }
    }

    uint64_t BeginHistoryNavigation(const std::shared_ptr<SearchSession>& newSession) {
        const uint64_t key = ++g_historyKeyCounter;
        std::lock_guard<std::mutex> lock(ctxMutex);
        activeHistoryKey = key;
        if (newSession) {
            lastSession = newSession;
            UpsertHistorySessionLocked(key, newSession);
        }
        return key;
    }

    void SetSession(const std::shared_ptr<SearchSession>& newSession) {
        std::shared_ptr<SearchSession> oldSession;
        {
            std::lock_guard<std::mutex> lock(ctxMutex);
            oldSession = std::move(session);
            session = newSession;
            if (newSession) {
                lastSession = newSession;
                if (activeHistoryKey != 0) {
                    UpsertHistorySessionLocked(activeHistoryKey, newSession);
                }
            }
        }
        if (oldSession && oldSession != newSession) {
            oldSession->isCancelled.store(true);
            std::lock_guard<std::mutex> lock(oldSession->sessionMutex);
            oldSession->batchCv.notify_all();
        }
    }

    std::shared_ptr<SearchSession> RestoreHistorySession(uint64_t historyKey = 0) {
        std::shared_ptr<SearchSession> restored;
        std::wstring restoredQuery;
        {
            std::lock_guard<std::mutex> lock(ctxMutex);
            if (session) {
                return session;
            }
            if (historyKey != 0) {
                for (auto it = historySessions.rbegin(); it != historySessions.rend(); ++it) {
                    if (it->first == historyKey && it->second) {
                        restored = it->second;
                        activeHistoryKey = historyKey;
                        break;
                    }
                }
            } else if (lastSession) {
                restored = lastSession;
            }
            if (!restored) {
                return nullptr;
            }
            session = restored;
            lastSession = restored;
            restoredQuery = restored->query;
            pendingSearchQuery = restoredQuery;
            pendingSearchBoxRestoreQuery = restoredQuery;
        }
        if (restored->isCancelled.load(std::memory_order_acquire)) {
            std::lock_guard<std::mutex> sl(restored->sessionMutex);
            if (!restored->loaded) {
                restored->isCancelled.store(false, std::memory_order_release);
                restored->emptyReason.store(EmptyReason::None, std::memory_order_release);
            }
        }
        isSearching.store(true, std::memory_order_release);
        if (!restoredQuery.empty()) {
            restoreSearchBoxArmedTick.store(::GetTickCount64(), std::memory_order_release);
            restoreSearchBoxTextArmed.store(true, std::memory_order_release);
        }
        TouchActivity();
        return restored;
    }

    void ClearSearch(bool preserveHistorySession = false) {
        isSearching.store(false, std::memory_order_release);
        SetNavigating(false);
        expectPostNavEmptyFilter.store(false, std::memory_order_release);
        DisarmSearchBoxClearBlock();
        restoreSearchBoxTextArmed.store(false, std::memory_order_release);
        restoreSearchBoxArmedTick.store(0, std::memory_order_release);
        savedSearchFocusHwnd.store(nullptr, std::memory_order_release);
        restoreSearchFocusPending.store(false, std::memory_order_release);
        DisarmTabSwitchExpectations();
        SetQueryInFlight(false);
        hasQueuedQuery.store(false, std::memory_order_release);
        coalescedCount.store(0, std::memory_order_release);

        std::shared_ptr<SearchSession> cancelledSession;
        std::shared_ptr<SearchSession> archivedSession;
        {
            std::lock_guard<std::mutex> lock(ctxMutex);
            pendingSearchQuery.clear();
            pendingSearchBoxRestoreQuery.clear();
            lastLoggedSearchText.clear();
            const uint64_t prevKey = activeHistoryKey;
            activeHistoryKey = 0;
            if (preserveHistorySession && session) {
                archivedSession = session;
                lastSession = session;
                if (prevKey != 0) {
                    UpsertHistorySessionLocked(prevKey, session);
                }
                if (!lastSession->loaded) {
                    cancelledSession = lastSession;
                }
                session.reset();
            } else {
                cancelledSession = std::move(session);
                lastSession.reset();
                historySessions.clear();
                activeRequest = {};
            }
        }
        if (archivedSession) {
            std::lock_guard<std::mutex> lock(archivedSession->sessionMutex);
            if (!archivedSession->isFetchingBatch) {
                if (!archivedSession->items.empty()) {
                    std::deque<esx::QueryResultItem>().swap(archivedSession->items);
                    archivedSession->baseOffset = 0;
                    archivedSession->loaded = false;
                }
                if (!archivedSession->shownDirs.empty()) {
                    std::set<std::wstring>().swap(archivedSession->shownDirs);
                    archivedSession->shownDirsOverflowed = false;
                }
            }
        }
        if (cancelledSession) {
            cancelledSession->isCancelled.store(true, std::memory_order_release);
            std::lock_guard<std::mutex> lock(cancelledSession->sessionMutex);
            cancelledSession->batchCv.notify_all();
        }
    }

    std::wstring GetPendingQuery() const {
        std::lock_guard<std::mutex> lock(ctxMutex);
        return pendingSearchQuery;
    }

    void SetPendingQuery(const std::wstring& query) {
        std::lock_guard<std::mutex> lock(ctxMutex);
        pendingSearchQuery = query;
    }

    void SetBaseFolder(const std::wstring& path, const std::wstring& displayName, bool isGlobalVirtual = false,
                       PIDLIST_ABSOLUTE pidlClone = nullptr) {
        std::lock_guard<std::mutex> lock(ctxMutex);
        baseFolderPath = path;
        baseFolderDisplayName = displayName;
        baseFolderIsGlobalVirtual = isGlobalVirtual;
        baseFolderPidl.Reset(pidlClone);
    }

    PIDLIST_ABSOLUTE CloneBaseFolderPidl() const {
        std::lock_guard<std::mutex> lock(ctxMutex);
        return baseFolderPidl.Clone();
    }

    bool MatchesHistoryKey(uint64_t historyKey) const {
        if (historyKey == 0) {
            return false;
        }
        std::lock_guard<std::mutex> lock(ctxMutex);
        if (activeHistoryKey == historyKey) {
            return true;
        }
        for (const auto& entry : historySessions) {
            if (entry.first == historyKey) {
                return true;
            }
        }
        return false;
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
        std::vector<std::shared_ptr<TabContext>> removedContexts;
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

            // Cap active tab contexts and prune closed tab windows (destroy reply windows after releasing m_mutex)
            for (const auto& c : m_contexts) {
                if (c->shellTabHwnd && !::IsWindow(c->shellTabHwnd)) {
                    removedContexts.push_back(c);
                }
            }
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
                    std::erase_if(m_tabs, [&](const auto& entry) { return entry.second == oldestContext; });
                    std::erase_if(m_tabsByHwnd, [&](const auto& entry) { return entry.second == oldestContext; });
                    std::erase_if(m_contexts, [&](const auto& context) { return context == oldestContext; });
                    removedContexts.push_back(std::move(oldestContext));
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
        for (const auto& removed : removedContexts) {
            if (HWND hReply = removed->ipcReplyHwnd.exchange(nullptr, std::memory_order_acq_rel)) {
                DestroyTabReplyWindow(hReply);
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

    bool IsUiThreadSearching(DWORD tid) {
        if (tid == 0) {
            return false;
        }
        std::lock_guard<std::mutex> lock(m_mutex);
        for (const auto& ctx : m_contexts) {
            if (!ctx || ctx->uiThreadId.load(std::memory_order_acquire) != tid) {
                continue;
            }
            if (ctx->shellTabHwnd && !IsActiveShellTab(ctx->shellTabHwnd)) {
                continue;
            }
            if (ctx->isSearching.load(std::memory_order_acquire) || ctx->IsNavigatingActive()) {
                return true;
            }
        }
        return false;
    }

    bool ConsumeUiThreadSearchBoxClearBlock(DWORD tid, SearchBoxClearSource source, HWND* outTabHwnd = nullptr,
                                            HWND* outFocusHwnd = nullptr) {
        if (outTabHwnd) {
            *outTabHwnd = nullptr;
        }
        if (outFocusHwnd) {
            *outFocusHwnd = nullptr;
        }
        if (tid == 0) {
            return false;
        }
        std::lock_guard<std::mutex> lock(m_mutex);
        for (const auto& ctx : m_contexts) {
            if (!ctx || ctx->uiThreadId.load(std::memory_order_acquire) != tid) {
                continue;
            }
            if (ctx->shellTabHwnd && !IsActiveShellTab(ctx->shellTabHwnd)) {
                continue;
            }
            if (ctx->ConsumeSearchBoxClearBlock(source)) {
                if (outTabHwnd) {
                    *outTabHwnd = ctx->shellTabHwnd;
                }
                if (outFocusHwnd && ctx->restoreSearchFocusPending.exchange(false, std::memory_order_acq_rel)) {
                    *outFocusHwnd = ctx->savedSearchFocusHwnd.load(std::memory_order_acquire);
                }
                return true;
            }
        }
        return false;
    }

    void DisarmUiThreadSearchBoxClearBlock(DWORD tid) {
        if (tid == 0) {
            return;
        }
        std::lock_guard<std::mutex> lock(m_mutex);
        for (const auto& ctx : m_contexts) {
            if (!ctx || ctx->uiThreadId.load(std::memory_order_acquire) != tid) {
                continue;
            }
            if (ctx->shellTabHwnd && !IsActiveShellTab(ctx->shellTabHwnd)) {
                continue;
            }
            ctx->DisarmSearchBoxClearBlock();
        }
    }

    void ObserveUiThreadActiveTab(DWORD tid, HWND hintTab, bool consumeBoxClearFlag, std::wstring& outActiveQuery,
                                  bool& outTabSwitched, bool& outConsumeBoxClear) {
        outActiveQuery.clear();
        outTabSwitched = false;
        outConsumeBoxClear = false;
        if (tid == 0) {
            return;
        }
        std::shared_ptr<TabContext> activeCtx;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            if (hintTab && IsActiveShellTab(hintTab)) {
                auto it = m_tabsByHwnd.find(hintTab);
                if (it != m_tabsByHwnd.end()) {
                    activeCtx = it->second;
                }
            }
            if (!activeCtx) {
                for (const auto& ctx : m_contexts) {
                    if (!ctx || ctx->uiThreadId.load(std::memory_order_acquire) != tid) {
                        continue;
                    }
                    if (ctx->shellTabHwnd && IsActiveShellTab(ctx->shellTabHwnd)) {
                        activeCtx = ctx;
                        break;
                    }
                }
            }
            const HWND curVisible =
                activeCtx ? activeCtx->shellTabHwnd : ((hintTab && IsActiveShellTab(hintTab)) ? hintTab : nullptr);
            auto [itLast, inserted] = m_uiThreadLastTab.try_emplace(tid, curVisible);
            if (!inserted && itLast->second != curVisible) {
                itLast->second = curVisible;
                outTabSwitched = true;
                if (activeCtx && activeCtx->isSearching.load(std::memory_order_acquire)) {
                    activeCtx->ArmTabSwitchExpectations();
                }
            }
        }
        if (activeCtx && activeCtx->isSearching.load(std::memory_order_acquire)) {
            outActiveQuery = activeCtx->GetPendingQuery();
            if (outActiveQuery.empty()) {
                if (auto s = activeCtx->GetSession()) {
                    std::lock_guard<std::mutex> sl(s->sessionMutex);
                    outActiveQuery = s->query;
                }
            }
            if (consumeBoxClearFlag && !outActiveQuery.empty() && activeCtx->ConsumeTabSwitchBoxClear()) {
                outConsumeBoxClear = true;
            }
        }
    }

    bool ConsumeUiThreadSearchBoxRestoreText(DWORD tid, std::wstring& outText) {
        if (tid == 0) {
            return false;
        }
        std::lock_guard<std::mutex> lock(m_mutex);
        for (const auto& ctx : m_contexts) {
            if (!ctx || ctx->uiThreadId.load(std::memory_order_acquire) != tid) {
                continue;
            }
            if (ctx->shellTabHwnd && !IsActiveShellTab(ctx->shellTabHwnd)) {
                continue;
            }
            if (ctx->ConsumeSearchBoxRestoreText(outText)) {
                return true;
            }
        }
        return false;
    }

    std::shared_ptr<TabContext> FindForTearOut(uint64_t historyKey, HWND hwndHint) {
        std::vector<std::shared_ptr<TabContext>> snapshot;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            snapshot = m_contexts;
        }
        if (historyKey != 0) {
            for (const auto& ctx : snapshot) {
                if (ctx && ctx->MatchesHistoryKey(historyKey)) {
                    return ctx;
                }
            }
        }
        const HWND hHintRoot = (hwndHint && ::IsWindow(hwndHint)) ? ::GetAncestor(hwndHint, GA_ROOT) : nullptr;
        if (hHintRoot) {
            for (const auto& ctx : snapshot) {
                if (ctx && ctx->shellTabHwnd && ::IsWindow(ctx->shellTabHwnd) &&
                    ::GetAncestor(ctx->shellTabHwnd, GA_ROOT) == hHintRoot && IsActiveShellTab(ctx->shellTabHwnd)) {
                    return ctx;
                }
            }
        }
        return nullptr;
    }

    void RemoveIfWindowClosed(HWND shellTabHwnd) {
        if (!shellTabHwnd || ::IsWindow(shellTabHwnd)) {
            return;
        }
        std::shared_ptr<TabContext> removed;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            auto it = m_tabsByHwnd.find(shellTabHwnd);
            if (it != m_tabsByHwnd.end()) {
                removed = it->second;
                m_tabsByHwnd.erase(it);
                std::erase_if(m_tabs, [&](const auto& entry) { return entry.second == removed; });
                std::erase_if(m_contexts, [&](const auto& c) { return c == removed; });
            }
        }
        if (removed) {
            if (HWND hReply = removed->ipcReplyHwnd.exchange(nullptr, std::memory_order_acq_rel)) {
                DestroyTabReplyWindow(hReply);
            }
        }
    }

    void ClearAll() {
        std::unordered_map<IUnknown*, std::shared_ptr<TabContext>> removed;
        std::unordered_map<HWND, std::shared_ptr<TabContext>> removedByHwnd;
        std::vector<std::shared_ptr<TabContext>> removedContexts;
        std::unordered_map<DWORD, HWND> removedLastTabs;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            removed.swap(m_tabs);
            removedByHwnd.swap(m_tabsByHwnd);
            removedContexts.swap(m_contexts);
            removedLastTabs.swap(m_uiThreadLastTab);
        }
    }

  private:
    TabContextManager() = default;
    std::mutex m_mutex;
    std::unordered_map<IUnknown*, std::shared_ptr<TabContext>> m_tabs;
    std::unordered_map<HWND, std::shared_ptr<TabContext>> m_tabsByHwnd;
    std::vector<std::shared_ptr<TabContext>> m_contexts;
    std::unordered_map<DWORD, HWND> m_uiThreadLastTab;
};

// ============================================================================
// PIDL Management & Adaptive Compact Storage
// ============================================================================
constexpr BYTE kFlagIsFolder = 0x01;
constexpr BYTE kFlagIsUtf8 = 0x02;
constexpr BYTE kFlagInlinePath = 0x04;
constexpr BYTE kFlagSize64 = 0x08;

#pragma pack(push, 1)
struct ItemPidlData {
    USHORT cb = 0;
    BYTE magic = 0;
    BYTE flags = 0;
    uint32_t dirId = 0;
    uint32_t sortOrder = 0;
    uint32_t sizeLow = 0;  // Low 32 bits of fileSize (or low 32 bits of historyKey for kScopeMagic)
    uint32_t mtimeSec = 0; // Unix seconds UTC 1970..2106 (or high 32 bits of historyKey for kScopeMagic)
    char text[1] = {0};    // If kFlagSize64 is set, first 4 bytes are uint32_t sizeHigh followed by text
};
#pragma pack(pop)

constexpr BYTE kRootMagic = 0xD2;  // v2 root PIDL
constexpr BYTE kItemMagic = 0xE2;  // v2 item PIDL
constexpr BYTE kScopeMagic = 0xC2; // v2 scope PIDL
constexpr size_t kItemHeaderSize = offsetof(ItemPidlData, text);
static_assert(kItemHeaderSize == 20, "Compact ItemPidlData header must be 20 bytes");

constexpr uint64_t kUnixEpoch100ns = 116444736000000000ULL;

inline uint32_t EncodeFileTimeToUnixSec(FILETIME ft) {
    const uint64_t ticks = (static_cast<uint64_t>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
    if (ticks < kUnixEpoch100ns) {
        return 0;
    }
    const uint64_t sec = (ticks - kUnixEpoch100ns) / 10000000ULL;
    return (sec <= 0xFFFFFFFFULL) ? static_cast<uint32_t>(sec) : 0xFFFFFFFFu;
}

inline FILETIME DecodeUnixSecToFileTime(uint32_t sec) {
    if (sec == 0) {
        return {0, 0};
    }
    const uint64_t ticks = static_cast<uint64_t>(sec) * 10000000ULL + kUnixEpoch100ns;
    return {static_cast<DWORD>(ticks & 0xFFFFFFFFULL), static_cast<DWORD>(ticks >> 32)};
}

inline uint64_t GetPidlFileSize(const ItemPidlData* data) {
    if (!data) {
        return 0;
    }
    uint64_t sz = data->sizeLow;
    if ((data->flags & kFlagSize64) != 0 && data->cb >= kItemHeaderSize + sizeof(uint32_t)) {
        uint32_t hi = 0;
        std::memcpy(&hi, data->text, sizeof(uint32_t));
        sz |= (static_cast<uint64_t>(hi) << 32);
    }
    return sz;
}

inline FILETIME GetPidlDateModified(const ItemPidlData* data) {
    return data ? DecodeUnixSecToFileTime(data->mtimeSec) : FILETIME{0, 0};
}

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
    if (!data) {
        return false;
    }
    const size_t extraPrefix = ((data->flags & kFlagSize64) != 0) ? sizeof(uint32_t) : 0;
    if (data->cb < kItemHeaderSize + extraPrefix) {
        return false;
    }
    const size_t payloadBytes = data->cb - kItemHeaderSize - extraPrefix;
    if (payloadBytes == 0) {
        return false;
    }
    const char* textPtr = data->text + extraPrefix;
    if ((data->flags & kFlagIsUtf8) != 0) {
        const size_t len = ::strnlen(textPtr, payloadBytes);
        return DecodeUtf8BytesToWide(textPtr, len, out);
    }
    const size_t wcharCount = payloadBytes / sizeof(WCHAR);
    if (wcharCount == 0) {
        return false;
    }
    out.resize(wcharCount);
    std::memcpy(out.data(), textPtr, wcharCount * sizeof(WCHAR));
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
        const uint64_t hash = HashBytes(utf8.data(), utf8.size());
        {
            std::shared_lock<std::shared_mutex> readLock(m_mutex);
            if (const uint32_t found = FindLocked(utf8, hash); found != 0) {
                return (static_cast<uint32_t>(m_generation) << 24) | found;
            }
            if (CountLocked() >= kMaxInternedDirs) {
                return 0;
            }
        }
        std::unique_lock<std::shared_mutex> writeLock(m_mutex);
        if (const uint32_t found = FindLocked(utf8, hash); found != 0) {
            return (static_cast<uint32_t>(m_generation) << 24) | found;
        }
        const size_t count = CountLocked();
        if (count >= kMaxInternedDirs || (m_blob.size() + utf8.size()) > 0xFFFFFFFFULL) {
            return 0;
        }
        if (m_buckets.empty() || (count + 1) * 10 >= m_buckets.size() * 7) {
            RehashLocked(m_buckets.empty() ? 1024 : (m_buckets.size() * 2));
        }
        m_blob.insert(m_blob.end(), utf8.data(), utf8.data() + utf8.size());
        m_offsets.push_back(static_cast<uint32_t>(m_blob.size()));
        const uint32_t rawId = static_cast<uint32_t>(count + 1);
        InsertBucketLocked(rawId, hash);
        return (static_cast<uint32_t>(m_generation) << 24) | rawId;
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
            if (idx + 1 >= m_offsets.size()) {
                return false;
            }
            const uint32_t start = m_offsets[idx];
            const uint32_t end = m_offsets[idx + 1];
            if (end < start || end > m_blob.size()) {
                return false;
            }
            utf8Copy.assign(m_blob.data() + start, end - start);
        }
        return DecodeUtf8BytesToWide(utf8Copy.data(), utf8Copy.size(), outDir);
    }

    void Clear() {
        std::vector<char> oldBlob;
        std::vector<uint32_t> oldBuckets;
        {
            std::unique_lock<std::shared_mutex> writeLock(m_mutex);
            oldBlob.swap(m_blob);
            oldBuckets.swap(m_buckets);
            if (m_offsets.empty()) {
                m_offsets.push_back(0);
            } else {
                m_offsets.resize(1);
                m_offsets[0] = 0;
                m_offsets.shrink_to_fit();
            }
            m_generation = (m_generation == 255) ? 1 : static_cast<uint8_t>(m_generation + 1);
        }
    }

  private:
    DirectoryInternTable() {
        m_offsets.push_back(0);
    }

    static uint64_t HashBytes(const char* data, size_t len) {
        uint64_t h = 14695981039346656037ULL;
        for (size_t i = 0; i < len; ++i) {
            h ^= static_cast<unsigned char>(data[i]);
            h *= 1099511628211ULL;
        }
        return h;
    }

    size_t CountLocked() const {
        return m_offsets.empty() ? 0 : (m_offsets.size() - 1);
    }

    std::string_view EntryViewLocked(uint32_t rawId) const {
        const size_t idx = static_cast<size_t>(rawId - 1);
        const uint32_t start = m_offsets[idx];
        const uint32_t end = m_offsets[idx + 1];
        return std::string_view(m_blob.data() + start, end - start);
    }

    uint32_t FindLocked(std::string_view key, uint64_t hash) const {
        if (m_buckets.empty()) {
            return 0;
        }
        const size_t mask = m_buckets.size() - 1;
        size_t slot = static_cast<size_t>(hash) & mask;
        for (;;) {
            const uint32_t rawId = m_buckets[slot];
            if (rawId == 0) {
                return 0;
            }
            if (EntryViewLocked(rawId) == key) {
                return rawId;
            }
            slot = (slot + 1) & mask;
        }
    }

    void InsertBucketLocked(uint32_t rawId, uint64_t hash) {
        const size_t mask = m_buckets.size() - 1;
        size_t slot = static_cast<size_t>(hash) & mask;
        while (m_buckets[slot] != 0) {
            slot = (slot + 1) & mask;
        }
        m_buckets[slot] = rawId;
    }

    void RehashLocked(size_t newCap) {
        m_buckets.assign(newCap, 0);
        const size_t count = CountLocked();
        for (size_t i = 0; i < count; ++i) {
            const uint32_t rawId = static_cast<uint32_t>(i + 1);
            const std::string_view view = EntryViewLocked(rawId);
            InsertBucketLocked(rawId, HashBytes(view.data(), view.size()));
        }
    }

    mutable std::shared_mutex m_mutex;
    uint8_t m_generation = 1;
    std::vector<char> m_blob;
    std::vector<uint32_t> m_offsets;
    std::vector<uint32_t> m_buckets;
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
    const bool hasSize64 = (!item.isFolder && (item.fileSize > 0xFFFFFFFFULL));
    const size_t extraPrefix = hasSize64 ? sizeof(uint32_t) : 0;
    const size_t textBytes = useUtf8 ? (textUtf8.size() + 1) : utf16Bytes;
    const size_t payloadBytes = extraPrefix + textBytes;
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
    data->flags = static_cast<BYTE>((item.isFolder ? kFlagIsFolder : 0) | (useUtf8 ? kFlagIsUtf8 : 0) |
                                    (isInline ? kFlagInlinePath : 0) | (hasSize64 ? kFlagSize64 : 0));
    data->dirId = dirId;
    data->sortOrder = sortOrder;
    data->sizeLow = item.isFolder ? 0u : static_cast<uint32_t>(item.fileSize & 0xFFFFFFFFULL);
    data->mtimeSec = EncodeFileTimeToUnixSec(item.dateModified);

    char* textDst = data->text;
    if (hasSize64) {
        const uint32_t sizeHigh = static_cast<uint32_t>(item.fileSize >> 32);
        std::memcpy(textDst, &sizeHigh, sizeof(uint32_t));
        textDst += sizeof(uint32_t);
    }
    if (useUtf8) {
        std::memcpy(textDst, textUtf8.data(), textUtf8.size());
        textDst[textUtf8.size()] = '\0';
    } else {
        std::memcpy(textDst, textView.data(), textView.size() * sizeof(WCHAR));
        const WCHAR nul = L'\0';
        std::memcpy(textDst + textView.size() * sizeof(WCHAR), &nul, sizeof(WCHAR));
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
    data->sizeLow = 0;
    data->mtimeSec = 0;
    *reinterpret_cast<USHORT*>(raw + data->cb) = 0;
    return reinterpret_cast<PIDLIST_ABSOLUTE>(raw);
}

PIDLIST_RELATIVE CreateScopePidl(const std::wstring& scopeDisplayName, uint64_t historyKey = 0) {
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
    data->sizeLow = static_cast<uint32_t>(historyKey & 0xFFFFFFFFULL);
    data->mtimeSec = static_cast<uint32_t>(historyKey >> 32);
    if (useUtf8) {
        std::memcpy(data->text, labelUtf8.data(), labelUtf8.size());
        data->text[labelUtf8.size()] = '\0';
    } else {
        std::memcpy(data->text, scopeDisplayName.c_str(), utf16Bytes);
    }
    *reinterpret_cast<USHORT*>(raw + data->cb) = 0;
    return reinterpret_cast<PIDLIST_RELATIVE>(raw);
}

bool GetScopePidlInfo(PCUIDLIST_RELATIVE pidl, std::wstring& outLabel, uint64_t& outHistoryKey) {
    outLabel.clear();
    outHistoryKey = 0;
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
    outHistoryKey = (static_cast<uint64_t>(data->mtimeSec) << 32) | data->sizeLow;
    return DecodePidlText(data, outLabel) && !outLabel.empty();
}

bool GetScopePidlLabel(PCUIDLIST_RELATIVE pidl, std::wstring& outLabel) {
    uint64_t unusedKey = 0;
    return GetScopePidlInfo(pidl, outLabel, unusedKey);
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
// Per-Tab Non-Blocking Everything IPC Foundation
// ============================================================================
enum class QueryPageStatus : uint8_t {
    Ok = 0,
    Superseded = 1,
    DbLoading = 2,
    Rejected = 3,
    UipiBlocked = 4,
    NotFound = 5,
    TimedOut = 6,
    Unloading = 7,
};

struct PendingIpcQuery {
    DWORD token = 0;
    DWORD maxResults = 0;
    uint64_t queryId = 0;
    HWND replyHwnd = nullptr;
    HWND expectedSender = nullptr;
    HWND ownerTabHwnd = nullptr;
    HANDLE hDoneEvent = nullptr;
    ULONGLONG sentTick = 0;
    std::mutex resultMutex;
    std::vector<esx::QueryResultItem> results;
    DWORD totAvailable = 0;
    bool completed = false;
    bool timedOut = false;
    bool superseded = false;
    std::weak_ptr<SearchSession> sessionWeak;

    ~PendingIpcQuery() {
        if (hDoneEvent) {
            ::CloseHandle(hDoneEvent);
            hDoneEvent = nullptr;
        }
    }
};

static constexpr WCHAR kIpcReplyClassName[] = L"WindhawkEverythingPool_symbols";
static constexpr UINT WM_EVERYTHING_CREATE_TAB_WND = WM_APP + 103;
static constexpr UINT WM_EVERYTHING_DESTROY_TAB_WND = WM_APP + 104;
static constexpr size_t kMaxPendingIpcQueries = 64;

static std::atomic<HWND> g_ipcControlWnd{nullptr};
static std::atomic<HWND> g_hDefaultReplyWnd{nullptr};
static HINSTANCE g_ipcWndInstance = nullptr;
static std::mutex g_ipcThreadMutex;
static std::mutex g_pendingIpcMutex;
static std::unordered_map<DWORD, std::shared_ptr<PendingIpcQuery>> g_pendingIpcQueries;
static std::mutex g_tabReplyWndsMutex;
static std::unordered_set<HWND> g_tabReplyWnds;
static std::mutex g_lateRefreshMutex;
static std::vector<HWND> g_lateRefreshTabs;
static std::atomic<bool> g_pendingLateRefresh{false};
static DWORD g_dwIpcThreadId = 0;

static void WakeAllPendingIpcQueries() {
    std::vector<std::shared_ptr<PendingIpcQuery>> snapshot;
    {
        std::lock_guard<std::mutex> lock(g_pendingIpcMutex);
        snapshot.reserve(g_pendingIpcQueries.size());
        for (const auto& [tok, entry] : g_pendingIpcQueries) {
            if (entry) {
                snapshot.push_back(entry);
            }
        }
        g_pendingIpcQueries.clear();
    }
    for (const auto& entry : snapshot) {
        std::lock_guard<std::mutex> rl(entry->resultMutex);
        entry->superseded = true;
        if (entry->hDoneEvent) {
            ::SetEvent(entry->hDoneEvent);
        }
    }
}

static void CancelPendingForReplyWindow(HWND replyHwnd) {
    if (!replyHwnd) {
        return;
    }
    std::vector<std::shared_ptr<PendingIpcQuery>> toCancel;
    {
        std::lock_guard<std::mutex> lock(g_pendingIpcMutex);
        for (auto it = g_pendingIpcQueries.begin(); it != g_pendingIpcQueries.end();) {
            if (it->second && it->second->replyHwnd == replyHwnd) {
                toCancel.push_back(it->second);
                it = g_pendingIpcQueries.erase(it);
            } else {
                ++it;
            }
        }
    }
    for (const auto& entry : toCancel) {
        std::lock_guard<std::mutex> rl(entry->resultMutex);
        entry->superseded = true;
        if (entry->hDoneEvent) {
            ::SetEvent(entry->hDoneEvent);
        }
    }
}

static void RegisterPendingIpcQuery(const std::shared_ptr<PendingIpcQuery>& entry) {
    std::lock_guard<std::mutex> lock(g_pendingIpcMutex);
    // Evict oldest timed-out or completed entries if bounded capacity reached
    if (g_pendingIpcQueries.size() >= kMaxPendingIpcQueries) {
        DWORD oldestTok = 0;
        ULONGLONG oldestTick = UINT64_MAX;
        for (const auto& [tok, q] : g_pendingIpcQueries) {
            if (!q) {
                oldestTok = tok;
                break;
            }
            if (q->sentTick < oldestTick) {
                oldestTick = q->sentTick;
                oldestTok = tok;
            }
        }
        if (oldestTok != 0) {
            g_pendingIpcQueries.erase(oldestTok);
        }
    }
    g_pendingIpcQueries.emplace(entry->token, entry);
}

static void DestroyTabReplyWindow(HWND hReplyWnd) {
    if (!hReplyWnd) {
        return;
    }
    CancelPendingForReplyWindow(hReplyWnd);
    HWND hCtrl = g_ipcControlWnd.load(std::memory_order_acquire);
    if (hCtrl && ::IsWindow(hCtrl)) {
        ::PostMessageW(hCtrl, WM_EVERYTHING_DESTROY_TAB_WND, reinterpret_cast<WPARAM>(hReplyWnd), 0);
    }
}

static bool ParseEverythingReplyItem(const BYTE* base, const BYTE* end, DWORD offset, DWORD reqFlags,
                                     DWORD itemFlags, esx::QueryResultItem& outItem) {
    if (!base || !end || end < base || static_cast<size_t>(offset) >= static_cast<size_t>(end - base)) {
        return false;
    }
    const BYTE* pData = base + offset;
    outItem = {};
    outItem.isFolder = (itemFlags & EVERYTHING_IPC_FOLDER) != 0;

    auto readStr = [&](std::wstring* dst) -> bool {
        if (static_cast<size_t>(end - pData) < sizeof(DWORD)) {
            return false;
        }
        DWORD len = 0;
        std::memcpy(&len, pData, sizeof(DWORD));
        pData += sizeof(DWORD);
        if (len > 32768) {
            return false;
        }
        const size_t bytes = (static_cast<size_t>(len) + 1) * sizeof(WCHAR);
        if (static_cast<size_t>(end - pData) < bytes) {
            return false;
        }
        if (dst && len > 0) {
            dst->resize(len);
            std::memcpy(dst->data(), pData, static_cast<size_t>(len) * sizeof(WCHAR));
        }
        pData += bytes;
        return true;
    };
    auto readBytes = [&](size_t n, void* dst) -> bool {
        if (static_cast<size_t>(end - pData) < n) {
            return false;
        }
        if (dst) {
            std::memcpy(dst, pData, n);
        }
        pData += n;
        return true;
    };

    std::wstring name;
    std::wstring path;
    // Walk ALL bits in ascending bit order (Everything may populate extra flags)
    if ((reqFlags & EVERYTHING_IPC_QUERY2_REQUEST_NAME) && !readStr(&name)) {
        return false;
    }
    if ((reqFlags & EVERYTHING_IPC_QUERY2_REQUEST_PATH) && !readStr(&path)) {
        return false;
    }
    if ((reqFlags & EVERYTHING_IPC_QUERY2_REQUEST_FULL_PATH_AND_NAME) && !readStr(&outItem.fullPath)) {
        return false;
    }
    if ((reqFlags & EVERYTHING_IPC_QUERY2_REQUEST_EXTENSION) && !readStr(nullptr)) {
        return false;
    }
    if (reqFlags & EVERYTHING_IPC_QUERY2_REQUEST_SIZE) {
        LARGE_INTEGER li{};
        if (!readBytes(sizeof(LARGE_INTEGER), &li)) {
            return false;
        }
        outItem.fileSize = static_cast<uint64_t>(li.QuadPart);
    }
    if ((reqFlags & EVERYTHING_IPC_QUERY2_REQUEST_DATE_CREATED) && !readBytes(sizeof(FILETIME), nullptr)) {
        return false;
    }
    if ((reqFlags & EVERYTHING_IPC_QUERY2_REQUEST_DATE_MODIFIED) &&
        !readBytes(sizeof(FILETIME), &outItem.dateModified)) {
        return false;
    }
    if ((reqFlags & EVERYTHING_IPC_QUERY2_REQUEST_DATE_ACCESSED) && !readBytes(sizeof(FILETIME), nullptr)) {
        return false;
    }
    if ((reqFlags & EVERYTHING_IPC_QUERY2_REQUEST_ATTRIBUTES) && !readBytes(sizeof(DWORD), nullptr)) {
        return false;
    }
    if ((reqFlags & EVERYTHING_IPC_QUERY2_REQUEST_FILE_LIST_FILE_NAME) && !readStr(nullptr)) {
        return false;
    }
    if ((reqFlags & EVERYTHING_IPC_QUERY2_REQUEST_RUN_COUNT) && !readBytes(sizeof(DWORD), nullptr)) {
        return false;
    }
    if ((reqFlags & EVERYTHING_IPC_QUERY2_REQUEST_DATE_RUN) && !readBytes(sizeof(FILETIME), nullptr)) {
        return false;
    }
    if ((reqFlags & EVERYTHING_IPC_QUERY2_REQUEST_HIGHLIGHTED_NAME) && !readStr(nullptr)) {
        return false;
    }
    if ((reqFlags & EVERYTHING_IPC_QUERY2_REQUEST_HIGHLIGHTED_PATH) && !readStr(nullptr)) {
        return false;
    }
    if ((reqFlags & EVERYTHING_IPC_QUERY2_REQUEST_HIGHLIGHTED_FULL_PATH_AND_NAME) && !readStr(nullptr)) {
        return false;
    }

    if (outItem.fullPath.empty() && !name.empty()) {
        if (path.empty()) {
            outItem.fullPath = std::move(name);
        } else if (path.back() == L'\\') {
            outItem.fullPath = path + name;
        } else {
            outItem.fullPath = path + L"\\" + name;
        }
    }
    return !outItem.fullPath.empty();
}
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
static void ProcessPendingLateReplyRefresh();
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
    try {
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

        case WM_EVERYTHING_CREATE_TAB_WND: {
            HWND hTabReply = ::CreateWindowExW(0, kIpcReplyClassName, L"EverythingTabReply", 0, 0, 0, 0, 0, HWND_MESSAGE,
                                               nullptr, g_ipcWndInstance, nullptr);
            if (hTabReply) {
                std::lock_guard<std::mutex> lock(g_tabReplyWndsMutex);
                g_tabReplyWnds.insert(hTabReply);
            }
            return reinterpret_cast<LRESULT>(hTabReply);
        }

        case WM_EVERYTHING_DESTROY_TAB_WND: {
            HWND hTabReply = reinterpret_cast<HWND>(wParam);
            if (hTabReply) {
                {
                    std::lock_guard<std::mutex> lock(g_tabReplyWndsMutex);
                    g_tabReplyWnds.erase(hTabReply);
                }
                if (::IsWindow(hTabReply)) {
                    ::DestroyWindow(hTabReply);
                }
            }
            return 0;
        }

        case WM_CLOSE:
            if (hWnd == g_ipcControlWnd.load(std::memory_order_acquire)) {
                ::PostQuitMessage(0);
                return 0;
            }
            ::DestroyWindow(hWnd);
            return 0;

        case WM_DESTROY:
            return 0;

        case WM_COPYDATA: {
            auto* pcds = reinterpret_cast<const COPYDATASTRUCT*>(lParam);
            if (!pcds || !pcds->lpData) {
                return FALSE;
            }

            const DWORD token = static_cast<DWORD>(pcds->dwData);
            std::shared_ptr<PendingIpcQuery> pending;
            {
                std::lock_guard<std::mutex> lock(g_pendingIpcMutex);
                auto it = g_pendingIpcQueries.find(token);
                if (it != g_pendingIpcQueries.end()) {
                    pending = it->second;
                }
            }
            if (!pending) {
                const uint64_t dropped = ++g_staleRepliesDropped;
                if (dropped <= 5 || (dropped % 25) == 0) {
                    Log(L"[IPC] Stale reply dropped (token=%lu, totalDropped=%llu)", token,
                        static_cast<unsigned long long>(dropped));
                }
                return FALSE;
            }

            if (hWnd != pending->replyHwnd) {
                return FALSE;
            }

            if (pending->expectedSender && reinterpret_cast<HWND>(wParam) != pending->expectedSender) {
                Log(L"[IPC] WM_COPYDATA sender mismatch (Q#%llu, got=%p, expected=%p)",
                    static_cast<unsigned long long>(pending->queryId), reinterpret_cast<void*>(wParam),
                    static_cast<void*>(pending->expectedSender));
                return FALSE;
            }

            if (pcds->cbData < sizeof(EVERYTHING_IPC_LIST2)) {
                return FALSE;
            }

            const auto* plist = reinterpret_cast<const EVERYTHING_IPC_LIST2*>(pcds->lpData);
            const auto* base = reinterpret_cast<const BYTE*>(plist);
            const BYTE* end = base + pcds->cbData;
            const size_t maxItems = (pcds->cbData - sizeof(EVERYTHING_IPC_LIST2)) / sizeof(EVERYTHING_IPC_ITEM2);
            const size_t effectiveCap =
                (pending->maxResults > 0) ? std::min(maxItems, static_cast<size_t>(pending->maxResults)) : maxItems;
            if (plist->numitems > effectiveCap) {
                Log(L"[IPC] Reply rejected (Q#%llu, numitems=%lu > cap=%zu)",
                    static_cast<unsigned long long>(pending->queryId), plist->numitems, effectiveCap);
                return FALSE;
            }
            const auto* items = reinterpret_cast<const EVERYTHING_IPC_ITEM2*>(plist + 1);

            std::vector<esx::QueryResultItem> parsed;
            parsed.reserve(plist->numitems);
            for (DWORD i = 0; i < plist->numitems; ++i) {
                esx::QueryResultItem item{};
                if (ParseEverythingReplyItem(base, end, items[i].data_offset, plist->request_flags, items[i].flags, item)) {
                    parsed.push_back(std::move(item));
                }
            }

            bool deliverLate = false;
            HWND ownerTab = nullptr;
            uint64_t qid = 0;
            std::shared_ptr<SearchSession> lateSession;
            {
                std::lock_guard<std::mutex> rl(pending->resultMutex);
                if (pending->superseded) {
                    ++g_staleRepliesDropped;
                    return FALSE;
                }
                pending->totAvailable = plist->totitems;
                pending->results = std::move(parsed);
                pending->completed = true;
                deliverLate = pending->timedOut;
                ownerTab = pending->ownerTabHwnd;
                qid = pending->queryId;
                if (deliverLate) {
                    lateSession = pending->sessionWeak.lock();
                }
                if (pending->hDoneEvent) {
                    ::SetEvent(pending->hDoneEvent);
                }
            }

            {
                std::lock_guard<std::mutex> lock(g_pendingIpcMutex);
                g_pendingIpcQueries.erase(token);
            }

            if (deliverLate && plist->offset == 0 && lateSession && !lateSession->isCancelled.load() &&
                !g_unloading.load()) {
                {
                    std::lock_guard<std::mutex> sl(lateSession->sessionMutex);
                    if (!lateSession->loaded) {
                        std::lock_guard<std::mutex> rl(pending->resultMutex);
                        lateSession->items.assign(std::make_move_iterator(pending->results.begin()),
                                                  std::make_move_iterator(pending->results.end()));
                        lateSession->baseOffset = 0;
                        lateSession->totAvailable = pending->totAvailable;
                        const DWORD maxLimit = GetEffectiveMaxResults(lateSession->totAvailable);
                        if (lateSession->totAvailable > maxLimit) {
                            lateSession->totAvailable = maxLimit;
                        }
                        lateSession->loaded = true;
                        lateSession->emptyReason.store(EmptyReason::None, std::memory_order_release);
                    }
                }
                Log(L"[IPC] Late reply accepted and delivered (Q#%llu, tab=%p, token=%lu)",
                    static_cast<unsigned long long>(qid), ownerTab, token);
                if (ownerTab && ::IsWindow(ownerTab)) {
                    {
                        std::lock_guard<std::mutex> lock(g_lateRefreshMutex);
                        if (g_lateRefreshTabs.size() < 32) {
                            g_lateRefreshTabs.push_back(ownerTab);
                        }
                    }
                    g_pendingLateRefresh.store(true, std::memory_order_release);
                    EnsurePrefetchThreadInitialized();
                    if (g_hPrefetchEvent) {
                        ::SetEvent(g_hPrefetchEvent);
                    }
                }
            }
            return TRUE;
        }
        default:
            break;
        }
        return ::DefWindowProcW(hWnd, uMsg, wParam, lParam);
    } catch (...) {
        Wh_Log(L"[IPC] Unhandled exception in EverythingReplyWndProc (msg=0x%04X)", uMsg);
        return 0;
    }
}

static HANDLE g_hStopEvent = nullptr;

static DWORD WINAPI IpcThreadProc(LPVOID) {
    g_dwIpcThreadId = ::GetCurrentThreadId();

    HMODULE hSelf = nullptr;
    ::GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                         reinterpret_cast<LPCWSTR>(&IpcThreadProc), &hSelf);

    g_ipcWndInstance = hSelf ? hSelf : ::GetModuleHandleW(nullptr);
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = EverythingReplyWndProc;
    wc.hInstance = g_ipcWndInstance;
    wc.lpszClassName = kIpcReplyClassName;
    if (!::RegisterClassExW(&wc)) {
        if (g_hIpcReadyEvent) {
            ::SetEvent(g_hIpcReadyEvent);
        }
        return 1;
    }

    HWND hCtrl = ::CreateWindowExW(0, kIpcReplyClassName, L"EverythingControl", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr,
                                   g_ipcWndInstance, nullptr);
    HWND hDefaultReply = ::CreateWindowExW(0, kIpcReplyClassName, L"EverythingDefaultReply", 0, 0, 0, 0, 0,
                                           HWND_MESSAGE, nullptr, g_ipcWndInstance, nullptr);
    g_ipcControlWnd.store(hCtrl, std::memory_order_release);
    g_hDefaultReplyWnd.store(hDefaultReply, std::memory_order_release);

    if (hCtrl && g_objectCount.load(std::memory_order_acquire) > 0) {
        UpdateShChangeNotifyRegistration(hCtrl, true);
    }

    if (g_hIpcReadyEvent) {
        ::SetEvent(g_hIpcReadyEvent);
    }

    MSG msg;
    while (::GetMessageW(&msg, nullptr, 0, 0)) {
        ::TranslateMessage(&msg);
        ::DispatchMessageW(&msg);
    }

    UpdateShChangeNotifyRegistration(hCtrl, false);
    {
        std::vector<HWND> remainingTabs;
        {
            std::lock_guard<std::mutex> lock(g_tabReplyWndsMutex);
            remainingTabs.assign(g_tabReplyWnds.begin(), g_tabReplyWnds.end());
            g_tabReplyWnds.clear();
        }
        for (HWND hTabReply : remainingTabs) {
            if (hTabReply && ::IsWindow(hTabReply)) {
                ::DestroyWindow(hTabReply);
            }
        }
    }
    g_ipcControlWnd.store(nullptr, std::memory_order_release);
    g_hDefaultReplyWnd.store(nullptr, std::memory_order_release);
    if (hDefaultReply && ::IsWindow(hDefaultReply)) {
        ::DestroyWindow(hDefaultReply);
    }
    if (hCtrl && ::IsWindow(hCtrl)) {
        ::DestroyWindow(hCtrl);
    }
    ::UnregisterClassW(kIpcReplyClassName, g_ipcWndInstance);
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
    }
}

static HWND EnsureTabReplyWindow(const std::shared_ptr<TabContext>& tabCtx) {
    EnsureIpcThreadInitialized();
    if (tabCtx) {
        HWND existing = tabCtx->ipcReplyHwnd.load(std::memory_order_acquire);
        if (existing && ::IsWindow(existing)) {
            return existing;
        }
        HWND hCtrl = g_ipcControlWnd.load(std::memory_order_acquire);
        if (hCtrl && ::IsWindow(hCtrl)) {
            DWORD_PTR dwWnd = 0;
            if (::SendMessageTimeoutW(hCtrl, WM_EVERYTHING_CREATE_TAB_WND, 0, 0, SMTO_ABORTIFHUNG, 1000, &dwWnd) !=
                    0 &&
                dwWnd != 0) {
                HWND created = reinterpret_cast<HWND>(dwWnd);
                HWND expected = existing;
                if (tabCtx->ipcReplyHwnd.compare_exchange_strong(expected, created, std::memory_order_acq_rel)) {
                    return created;
                }
                DestroyTabReplyWindow(created);
                return expected;
            }
        }
    }
    return g_hDefaultReplyWnd.load(std::memory_order_acquire);
}

static bool IsEverythingDbLoaded(HWND hEverything) {
    if (!hEverything || !::IsWindow(hEverything)) {
        return false;
    }
    DWORD_PTR loaded = 1;
    if (::SendMessageTimeoutW(hEverything, WM_USER, EVERYTHING_IPC_IS_DB_LOADED, 0, SMTO_ABORTIFHUNG, 300, &loaded) ==
        0) {
        return true; // Indeterminate; do not falsely report indexing on send failure
    }
    return loaded != 0;
}

QueryPageStatus QueryPageDirect(const std::wstring& query, DWORD offset, DWORD batchSize,
                                std::vector<esx::QueryResultItem>& outBatch, DWORD* pTotAvailable,
                                const std::shared_ptr<TabContext>& tabCtx = nullptr,
                                const std::shared_ptr<SearchSession>& session = nullptr, uint64_t queryId = 0) {
    outBatch.clear();
    if (pTotAvailable) {
        *pTotAvailable = 0;
    }
    if (g_unloading.load()) {
        return QueryPageStatus::Unloading;
    }

    constexpr size_t kMaxQueryChars = 32768;
    if (query.length() > kMaxQueryChars) {
        return QueryPageStatus::Rejected;
    }

    std::wstring ipcClass;
    HWND hEverything = FindEverythingIpcWindow(&ipcClass);
    if (!hEverything) {
        WarnOnce(g_warnedIpcNotFound, L"[IPC] Everything window not found during query (Q#%llu)",
                 static_cast<unsigned long long>(queryId));
        return QueryPageStatus::NotFound;
    }

    HWND hReplyWnd = EnsureTabReplyWindow(tabCtx);
    if (!hReplyWnd || !::IsWindow(hReplyWnd)) {
        Log(L"[IPC] IPC reply window unavailable (Q#%llu)", static_cast<unsigned long long>(queryId));
        return QueryPageStatus::NotFound;
    }

    // Cancel any earlier in-flight query on this same tab reply window (offset==0 supersedes prior search)
    if (offset == 0) {
        CancelPendingForReplyWindow(hReplyWnd);
    }

    static const DWORD kTokenSalt = []() -> DWORD {
        uint64_t seed = ::GetTickCount64() ^ (static_cast<uint64_t>(::GetCurrentProcessId()) << 16) ^
                        reinterpret_cast<uintptr_t>(&g_replyTokenCounter);
        seed ^= seed >> 33;
        seed *= 0xff51afd7ed558ccdULL;
        seed ^= seed >> 33;
        return static_cast<DWORD>(seed);
    }();
    DWORD seq = ++g_replyTokenCounter;
    if (seq == 0) {
        seq = ++g_replyTokenCounter;
    }
    DWORD token = seq ^ kTokenSalt;
    if (token == 0) {
        token = 1;
    }

    auto pending = std::make_shared<PendingIpcQuery>();
    pending->token = token;
    pending->maxResults = batchSize;
    pending->queryId = queryId;
    pending->replyHwnd = hReplyWnd;
    pending->expectedSender = hEverything;
    pending->ownerTabHwnd = tabCtx ? tabCtx->shellTabHwnd : (session ? session->ownerTabHwnd : nullptr);
    pending->hDoneEvent = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
    pending->sentTick = ::GetTickCount64();
    if (session) {
        pending->sessionWeak = session;
    }
    if (!pending->hDoneEvent) {
        return QueryPageStatus::Rejected;
    }

    RegisterPendingIpcQuery(pending);

    const size_t queryLen = query.length();
    const size_t querySizeBytes = sizeof(EVERYTHING_IPC_QUERY2) + (queryLen + 1) * sizeof(WCHAR);
    if (querySizeBytes > MAXDWORD) {
        return QueryPageStatus::Rejected;
    }
    const DWORD querySize = static_cast<DWORD>(querySizeBytes);
    std::vector<BYTE> buf(querySize, 0);

    auto* q2 = reinterpret_cast<EVERYTHING_IPC_QUERY2*>(buf.data());
    q2->reply_hwnd = static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(hReplyWnd));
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
    ::SetLastError(ERROR_SUCCESS);
    // Short send timeout (500 ms), no SMTO_BLOCK: Everything only queues the query here
    const LRESULT lr = ::SendMessageTimeoutW(hEverything, WM_COPYDATA, reinterpret_cast<WPARAM>(hReplyWnd),
                                             reinterpret_cast<LPARAM>(&cds), SMTO_ABORTIFHUNG, 500, &dwResult);
    if (lr == 0) {
        const DWORD err = ::GetLastError();
        if (err == ERROR_TIMEOUT) {
            // Keep pending registered so a late reply from a briefly busy Everything instance is still delivered
            {
                std::lock_guard<std::mutex> rl(pending->resultMutex);
                pending->timedOut = true;
            }
            WarnOnce(g_warnedIpcTimeout,
                     L"[IPC] SendMessageTimeoutW timed out; awaiting late reply (Q#%llu, token=%lu, class='%ls')",
                     static_cast<unsigned long long>(queryId), token, ipcClass.c_str());
            return QueryPageStatus::TimedOut;
        }
        {
            std::lock_guard<std::mutex> lock(g_pendingIpcMutex);
            g_pendingIpcQueries.erase(token);
        }
        if (err == ERROR_ACCESS_DENIED) {
            WarnOnce(g_warnedUipiBlock,
                     L"[IPC] SendMessageTimeoutW blocked by UIPI (Q#%llu, err=0x%08X, class='%ls'). Everything may be "
                     L"running as Administrator.",
                     static_cast<unsigned long long>(queryId), err, ipcClass.c_str());
            return QueryPageStatus::UipiBlocked;
        }
        WarnOnce(g_warnedIpcTimeout, L"[IPC] SendMessageTimeoutW failed (Q#%llu, token=%lu, err=0x%08X, class='%ls')",
                 static_cast<unsigned long long>(queryId), token, err, ipcClass.c_str());
        return QueryPageStatus::TimedOut;
    }

    if (dwResult == 0) {
        // Everything explicitly rejected the query (e.g., DB not loaded / still indexing)
        {
            std::lock_guard<std::mutex> lock(g_pendingIpcMutex);
            g_pendingIpcQueries.erase(token);
        }
        if (!IsEverythingDbLoaded(hEverything)) {
            WarnOnce(g_warnedDbLoading,
                     L"[IPC] Everything database is still indexing (Q#%llu, class='%ls')",
                     static_cast<unsigned long long>(queryId), ipcClass.c_str());
            return QueryPageStatus::DbLoading;
        }
        Log(L"[IPC] Everything rejected QUERY2W (Q#%llu, token=%lu, dwResult=0, class='%ls')",
            static_cast<unsigned long long>(queryId), token, ipcClass.c_str());
        return QueryPageStatus::Rejected;
    }

    // Activity-aware event-driven wait:
    // - Extends silence window while the user is actively typing
    // - Wakes immediately on reply, superseding query, session cancel, or mod unload
    // - Hard cap 30 s so a worker thread can never hang forever
    constexpr ULONGLONG kSilenceWatchdogMs = 10000;
    constexpr ULONGLONG kHardCapMs = 30000;
    constexpr DWORD kWaitSliceMs = 1000;

    for (;;) {
        HANDLE waits[2] = {pending->hDoneEvent, g_hStopEvent};
        const DWORD waitCount = g_hStopEvent ? 2u : 1u;
        const DWORD waitRes = ::WaitForMultipleObjects(waitCount, waits, FALSE, kWaitSliceMs);
        if (g_unloading.load() || waitRes == WAIT_OBJECT_0 + 1) {
            return QueryPageStatus::Unloading;
        }
        if (session && session->isCancelled.load()) {
            return QueryPageStatus::Superseded;
        }
        if (waitRes == WAIT_OBJECT_0) {
            std::lock_guard<std::mutex> rl(pending->resultMutex);
            if (pending->superseded) {
                return QueryPageStatus::Superseded;
            }
            if (pending->completed) {
                outBatch = std::move(pending->results);
                if (pTotAvailable) {
                    *pTotAvailable = pending->totAvailable;
                }
                if (tabCtx) {
                    tabCtx->TouchActivity();
                }
                const ULONGLONG elapsed = ::GetTickCount64() - tStart;
                const bool isFirstBatch = (offset == 0);
                const bool isFinalBatch = (outBatch.empty() || offset + outBatch.size() >= pending->totAvailable);
                const bool isSampledBatch = ((offset / 2500) % 40 == 0);
                const bool isSlowBatch = (elapsed > 200);
                if (isFirstBatch || isFinalBatch || isSampledBatch || isSlowBatch) {
                    Log(L"[IPC] Query ok (Q#%llu, %llums, offset=%lu, class='%ls', items=%zu, totAvailable=%lu)",
                        static_cast<unsigned long long>(queryId), elapsed, offset, ipcClass.c_str(), outBatch.size(),
                        pending->totAvailable);
                }
                return QueryPageStatus::Ok;
            }
        }

        const ULONGLONG now = ::GetTickCount64();
        const ULONGLONG elapsed = now - tStart;
        const bool userTyping =
            tabCtx && (now - tabCtx->lastActivityTick.load(std::memory_order_acquire) < kSilenceWatchdogMs);
        if (elapsed >= kHardCapMs || (elapsed >= kSilenceWatchdogMs && !userTyping)) {
            // Keep pending registered so a late reply for this still-current query can be delivered!
            {
                std::lock_guard<std::mutex> rl(pending->resultMutex);
                if (pending->superseded) {
                    return QueryPageStatus::Superseded;
                }
                if (pending->completed) {
                    outBatch = std::move(pending->results);
                    if (pTotAvailable) {
                        *pTotAvailable = pending->totAvailable;
                    }
                    return QueryPageStatus::Ok;
                }
                pending->timedOut = true;
            }
            if (!g_unloading.load()) {
                WarnOnce(g_warnedIpcTimeout,
                         L"[IPC] Everything reply watchdog expired (Q#%llu, %llums, token=%lu, class='%ls')",
                         static_cast<unsigned long long>(queryId), elapsed, token, ipcClass.c_str());
                Log(L"[IPC] Watchdog timeout (Q#%llu, %llums, token=%lu, lateReplyArmed=1)",
                    static_cast<unsigned long long>(queryId), elapsed, token);
            }
            return QueryPageStatus::TimedOut;
        }
    }
}
// ============================================================================
// Background Prefetch Worker Engine
// ============================================================================
static HANDLE g_hPrefetchThread = nullptr;
static std::mutex g_prefetchMutex;
static std::deque<std::shared_ptr<SearchSession>> g_prefetchQueue;
static std::atomic<bool> g_prefetchThreadRunning{false};

static DWORD ComputeNextAutoRefreshWaitMs();

static DWORD WINAPI PrefetchThreadProc(LPVOID) {
    ::SetThreadPriority(::GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    constexpr size_t kPrefetchLookahead = 10000;
    while (g_prefetchThreadRunning.load() && !g_unloading.load()) {
        if (g_pendingLateRefresh.exchange(false, std::memory_order_acq_rel) && !g_unloading.load()) {
            ProcessPendingLateReplyRefresh();
            continue;
        }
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
            const DWORD waitMs = ComputeNextAutoRefreshWaitMs();
            if (waitMs == 0) {
                if (!g_unloading.load()) {
                    ProcessPendingShChangeRefresh();
                }
                continue;
            }
            if (g_hPrefetchEvent) {
                ::WaitForSingleObject(g_hPrefetchEvent, waitMs);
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
        uint64_t prefetchQueryId = 0;
        HWND prefetchTabHwnd = nullptr;
        {
            std::lock_guard<std::mutex> lock(session->sessionMutex);
            prefetchQueryId = session->queryId;
            prefetchTabHwnd = session->ownerTabHwnd;
        }
        auto tabCtx = prefetchTabHwnd ? TabContextManager::Instance().Find(nullptr, prefetchTabHwnd) : nullptr;
        const QueryPageStatus qStatus =
            QueryPageDirect(queryToRun, offset, batchSize, fetchedBatch, &tot, tabCtx, session, prefetchQueryId);
        const bool ok = (qStatus == QueryPageStatus::Ok);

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
        PendingNavSession next{};
        next.tabIdentityKey = identityKey;
        next.tabHwnd = hTab;
        next.session = session;
        replaced = std::exchange(slot, std::move(next));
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
static std::vector<CFolder*> g_liveFolders;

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
            g_liveFolders.push_back(this);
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

    bool GetSiteBrowser(IShellBrowser** ppBrowser) {
        if (!ppBrowser) {
            return false;
        }
        *ppBrowser = nullptr;
        ComPtr<IServiceProvider> spSiteSp;
        if (SUCCEEDED(GetSite(IID_PPV_ARGS(&spSiteSp))) && spSiteSp) {
            if (SUCCEEDED(spSiteSp->QueryService(SID_SShellBrowser, IID_PPV_ARGS(ppBrowser))) && *ppBrowser) {
                return true;
            }
        }
        return SUCCEEDED(GetSite(IID_PPV_ARGS(ppBrowser))) && *ppBrowser != nullptr;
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

    void SetHistoryKey(uint64_t key) {
        m_historyKey.store(key, std::memory_order_release);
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
    std::atomic<uint64_t> m_historyKey{0};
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
    try {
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
            std::erase(g_liveFolders, this);
            becameEmpty = g_liveFolders.empty();
        }
        if (becameEmpty) {
            NotifyShChangeRegistrationState(false);
            DirectoryInternTable::Instance().Clear();
        }
        {
            std::lock_guard<std::mutex> lock(m_folderMutex);
            if (m_rootPidl) {
                ::CoTaskMemFree(m_rootPidl);
                m_rootPidl = nullptr;
            }
        }
    } catch (...) {
        Wh_Log(L"[COM] Exception suppressed in ~CFolder");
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
    PIDLIST_ABSOLUTE cloned = pidl ? ::ILCloneFull(pidl) : nullptr;
    PIDLIST_ABSOLUTE oldRoot = nullptr;
    {
        std::lock_guard<std::mutex> lock(m_folderMutex);
        oldRoot = m_rootPidl;
        m_rootPidl = cloned;
    }
    if (oldRoot) {
        ::CoTaskMemFree(oldRoot);
    }
    if (pidl) {
        if (PCUITEMID_CHILD lastId = ::ILFindLastID(pidl)) {
            std::wstring scopeLabel;
            uint64_t historyKey = 0;
            if (GetScopePidlInfo(lastId, scopeLabel, historyKey)) {
                if (m_historyKey.load(std::memory_order_acquire) == 0 && historyKey != 0) {
                    m_historyKey.store(historyKey, std::memory_order_release);
                }
                std::lock_guard<std::mutex> lock(m_folderMutex);
                if (m_scopeDisplayName.empty() && !scopeLabel.empty()) {
                    m_scopeDisplayName = std::move(scopeLabel);
                }
            }
        }
    }
    return S_OK;
}

HRESULT STDMETHODCALLTYPE CFolder::GetCurFolder(PIDLIST_ABSOLUTE* ppidl) {
    if (!ppidl)
        return E_POINTER;
    std::lock_guard<std::mutex> lock(m_folderMutex);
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
            std::lock_guard<std::mutex> sl(oldSession->sessionMutex);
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
        if (!session && tabCtx) {
            session = tabCtx->RestoreHistorySession(m_historyKey.load(std::memory_order_acquire));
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
                m_session = std::move(session);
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
                m_session = std::move(pending);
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
    uint64_t historyKey = 0;
    if (!GetScopePidlInfo(pidl, scopeLabel, historyKey)) {
        return E_NOTIMPL;
    }
    auto* child = new (std::nothrow) CFolder();
    if (!child)
        return E_OUTOFMEMORY;
    child->SetScopeDisplayName(scopeLabel);
    child->SetHistoryKey(historyKey);
    PIDLIST_ABSOLUTE baseRoot = nullptr;
    {
        std::lock_guard<std::mutex> lock(m_folderMutex);
        baseRoot = m_rootPidl ? ::ILCloneFull(m_rootPidl) : CreateRootPidl();
    }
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
            // Small first page (500) keeps Everything responsive for other clients and renders faster
            batchSize = 500;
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
    uint64_t queryId = 0;
    ULONGLONG typedTick = 0;
    uint32_t coalescedCount = 0;
    {
        std::lock_guard<std::mutex> lock(session->sessionMutex);
        queryId = session->queryId;
        typedTick = session->typedTick;
        coalescedCount = session->coalescedCount;
        if (!tabId && session->ownerTabHwnd) {
            tabId = session->ownerTabHwnd;
        } else if (!session->ownerTabHwnd && tabId) {
            session->ownerTabHwnd = tabId;
        }
    }
    auto tabIdentity = GetTabIdentity();
    auto tabCtx = (tabIdentity || tabId) ? TabContextManager::Instance().Find(tabIdentity.Get(), tabId) : nullptr;
    const ULONGLONG sentTick = ::GetTickCount64();
    if (isInitial) {
        Log(L"[SESSION] Initial Everything query (Q#%llu, seq=%u, tab=%p, query='%ls', batch=%lu)",
            static_cast<unsigned long long>(queryId), querySeq, tabId, queryForLog.c_str(), batchSize);
    } else if ((offset / 2500) % 40 == 0) {
        Log(L"[SESSION] Paging Everything query (Q#%llu, seq=%u, tab=%p, query='%ls', offset=%lu, batch=%lu)",
            static_cast<unsigned long long>(queryId), querySeq, tabId, queryForLog.c_str(), offset, batchSize);
    }

    std::vector<esx::QueryResultItem> fetchedBatch;
    DWORD tot = 0;
    const QueryPageStatus qStatus =
        QueryPageDirect(queryToRun, offset, batchSize, fetchedBatch, &tot, tabCtx, session, queryId);
    const bool queryOk = (qStatus == QueryPageStatus::Ok);

    std::lock_guard<std::mutex> lock(session->sessionMutex);
    session->isFetchingBatch = false;
    session->batchCv.notify_all();

    if (session->isCancelled.load() || g_unloading.load() || qStatus == QueryPageStatus::Superseded) {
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
            session->emptyReason.store(EmptyReason::None, std::memory_order_release);
            const ULONGLONG doneTick = ::GetTickCount64();
            const ULONGLONG typedToSent = (typedTick > 0 && sentTick >= typedTick) ? (sentTick - typedTick) : 0;
            const ULONGLONG sentToFirst = (doneTick >= sentTick) ? (doneTick - sentTick) : 0;
            Log(L"[QUERY] done (Q#%llu, seq=%u, tab=%p, typed->sent=%llums, sent->first=%llums, items=%zu, total=%lu, "
                L"coalesced=%u)",
                static_cast<unsigned long long>(queryId), session->querySeq, tabId, typedToSent, sentToFirst,
                session->items.size(), session->totAvailable, coalescedCount);

            // Trigger background prefetching for the remaining items
            if (session->items.size() < session->totAvailable) {
                QueueSessionPrefetch(session);
            }
        } else {
            if (qStatus == QueryPageStatus::DbLoading) {
                session->emptyReason.store(EmptyReason::EverythingIndexing, std::memory_order_release);
            } else if (qStatus == QueryPageStatus::TimedOut) {
                session->emptyReason.store(EmptyReason::EverythingTimeout, std::memory_order_release);
            } else if (qStatus == QueryPageStatus::Rejected) {
                session->emptyReason.store(EmptyReason::EverythingRejected, std::memory_order_release);
            }
            Log(L"[SESSION] Initial query failed (Q#%llu, seq=%u, tab=%p, status=%u, query='%ls')",
                static_cast<unsigned long long>(queryId), session->querySeq, tabId, static_cast<unsigned>(qStatus),
                session->query.c_str());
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
                if (*outPidl != nullptr) {
                    result = PidlFetchResult::Created;
                    if (!session->shownDirsOverflowed) {
                        std::wstring parentDir = FoldedParentDir(itm.fullPath);
                        if (!parentDir.empty()) {
                            if (session->shownDirs.size() < SearchSession::kMaxShownDirs) {
                                session->shownDirs.insert(std::move(parentDir));
                            } else if (!session->shownDirs.contains(parentDir)) {
                                session->shownDirsOverflowed = true;
                            }
                        }
                    }
                } else {
                    result = PidlFetchResult::FilteredOut;
                }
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
        uint64_t key1 = 0;
        uint64_t key2 = 0;
        const bool isScope1 = GetScopePidlInfo(pidl1, s1, key1);
        const bool isScope2 = GetScopePidlInfo(pidl2, s2, key2);
        if (isScope1 || isScope2) {
            if (isScope1 && isScope2) {
                if (key1 != key2) {
                    return MakeCompareResult(key1 < key2 ? -1 : 1);
                }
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
    case 2: {
        const uint64_t sz1 = GetPidlFileSize(d1);
        const uint64_t sz2 = GetPidlFileSize(d2);
        if (sz1 < sz2) {
            cmp = -1;
        } else if (sz1 > sz2) {
            cmp = 1;
        }
        break;
    }
    case 3:
        if (d1->mtimeSec < d2->mtimeSec) {
            cmp = -1;
        } else if (d1->mtimeSec > d2->mtimeSec) {
            cmp = 1;
        }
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
            *spBindData.Put() = new (std::nothrow) CFileSystemBindData(fd);
            if (spBindData && SUCCEEDED(spBindCtx->RegisterObjectParam(
                                  const_cast<LPOLESTR>(STR_FILE_SYS_BIND_DATA), spBindData.Get()))) {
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

    const GUID& bhid = IsEqualIID(riid, IID_IDataObject) ? BHID_DataObject : BHID_SFUIObject;
    hr = spItemArray->BindToHandler(nullptr, bhid, riid, ppv);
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
HRESULT STDMETHODCALLTYPE CFolder::GetDefaultColumnState(UINT iColumn, SHCOLSTATEF* pcsFlags) {
    if (!pcsFlags) {
        return E_POINTER;
    }
    switch (iColumn) {
    case 0:
    case 1:
        *pcsFlags = SHCOLSTATE_TYPE_STR | SHCOLSTATE_ONBYDEFAULT;
        return S_OK;
    case 2:
        *pcsFlags = SHCOLSTATE_TYPE_INT | SHCOLSTATE_ONBYDEFAULT;
        return S_OK;
    case 3:
        *pcsFlags = SHCOLSTATE_TYPE_DATE | SHCOLSTATE_ONBYDEFAULT;
        return S_OK;
    default:
        return E_INVALIDARG;
    }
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
        std::wstring dir;
        if (!GetPidlParentDir(pidl, dir)) {
            return E_FAIL;
        }
        std::wstring outStr = dir;
        if (IsEqualPropertyKey(*pscid, kPKEY_ItemFolderPathDisplayNarrow)) {
            const size_t slash = dir.find_last_of(L"\\/");
            if (slash != std::wstring::npos && slash > 0 && slash + 1 < dir.size()) {
                outStr = dir.substr(slash + 1) + L" (" + dir.substr(0, slash) + L")";
            }
        }
        V_VT(pv) = VT_BSTR;
        V_BSTR(pv) = ::SysAllocString(outStr.c_str());
        return V_BSTR(pv) ? S_OK : E_OUTOFMEMORY;
    }
    if (IsEqualPropertyKey(*pscid, kPKEY_Size)) {
        if (isFolder) {
            return E_NOTIMPL;
        }
        V_VT(pv) = VT_UI8;
        V_UI8(pv) = GetPidlFileSize(itemData);
        return S_OK;
    }
    if (IsEqualPropertyKey(*pscid, kPKEY_DateModified)) {
        const FILETIME ftUtc = GetPidlDateModified(itemData);
        FILETIME ftLocal{};
        SYSTEMTIME st{};
        DOUBLE vDate = 0.0;
        if ((ftUtc.dwLowDateTime != 0 || ftUtc.dwHighDateTime != 0) &&
            ::FileTimeToLocalFileTime(&ftUtc, &ftLocal) && ::FileTimeToSystemTime(&ftLocal, &st) &&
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
            ::StrFormatByteSizeW(static_cast<LONGLONG>(GetPidlFileSize(itemData)), szSize, ARRAYSIZE(szSize));
        }
        return ::SHStrDupW(szSize, &psd->str.pOleStr);
    }
    case 3: {
        WCHAR szDate[128] = {0};
        const FILETIME ftUtc = GetPidlDateModified(itemData);
        FILETIME ftLocal{};
        SYSTEMTIME st{};
        if ((ftUtc.dwLowDateTime != 0 || ftUtc.dwHighDateTime != 0) &&
            ::FileTimeToLocalFileTime(&ftUtc, &ftLocal) && ::FileTimeToSystemTime(&ftLocal, &st)) {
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

static std::shared_ptr<SearchSession> BuildSearchSession(const std::wstring& query, const std::wstring& folder,
                                                         const std::wstring& displayName, esx::QueryRequest& outReq,
                                                         uint64_t queryId = 0, HWND ownerTabHwnd = nullptr,
                                                         ULONGLONG typedTick = 0, uint32_t coalescedCount = 0);

STDMETHODIMP CFolder::MessageSFVCB(UINT uMsg, WPARAM wParam, LPARAM lParam) noexcept {
    try {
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

        case SFVM_BACKGROUNDENUMDONE: {
            const HWND hTab = GetTabHwnd();
            auto tabIdentity = GetTabIdentity();
            auto tabCtx = (tabIdentity || hTab) ? TabContextManager::Instance().Find(tabIdentity.Get(), hTab) : nullptr;
            Log(L"[SFVCB] SFVM_BACKGROUNDENUMDONE (tab=%p, seq=%u, TID=%lu)", hTab, GetActiveQuerySeq(),
                ::GetCurrentThreadId());
            if (tabCtx) {
                tabCtx->SetNavigating(false);
                tabCtx->DisarmSearchBoxClearBlock();
                tabCtx->SetQueryInFlight(false);
                // Event-driven focus preservation: if the user was typing in the search box before BrowseObject
                // and Explorer moved focus to the new list view, restore focus back to the search box once
                // without clearing savedSearchFocusHwnd (needed by the multi-tab _SetTextFilter("") guard)
                if (tabCtx->restoreSearchFocusPending.exchange(false, std::memory_order_acq_rel)) {
                    HWND hSavedFocus = tabCtx->savedSearchFocusHwnd.load(std::memory_order_acquire);
                    if (hSavedFocus && ::IsWindow(hSavedFocus) && hTab && IsActiveShellTab(hTab)) {
                        const HWND hRoot = ::GetAncestor(hTab, GA_ROOT);
                        if (hRoot && ::GetForegroundWindow() == hRoot && ::GetFocus() != hSavedFocus) {
                            ::SetFocus(hSavedFocus);
                            Log(L"[FOCUS] Restored search box focus after initial navigation (tab=%p, focus=%p)", hTab,
                                static_cast<void*>(hSavedFocus));
                        }
                    }
                }
            }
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
            // Event-driven Query Pump drain: if newer text was coalesced while in flight, dispatch it now
            if (tabCtx && tabCtx->isSearching.load(std::memory_order_acquire) &&
                tabCtx->hasQueuedQuery.exchange(false, std::memory_order_acq_rel)) {
                const std::wstring nextQuery = tabCtx->GetPendingQuery();
                auto curSession = GetSession();
                std::wstring curQuery;
                if (curSession) {
                    std::lock_guard<std::mutex> lock(curSession->sessionMutex);
                    curQuery = curSession->query;
                }
                if (!nextQuery.empty() && HasNonWhitespaceChar(nextQuery) && nextQuery != curQuery) {
                    std::wstring folder;
                    std::wstring displayName;
                    tabCtx->SnapshotSearchContext(folder, displayName);
                    const uint32_t coalesced = tabCtx->coalescedCount.exchange(0, std::memory_order_acq_rel);
                    const uint64_t nextQid = tabCtx->AllocateQueryId();
                    esx::QueryRequest req;
                    auto nextSession = BuildSearchSession(nextQuery, folder, displayName, req, nextQid, hTab,
                                                          tabCtx->lastActivityTick.load(std::memory_order_acquire),
                                                          coalesced);
                    tabCtx->SetActiveRequest(req);
                    tabCtx->SetSession(nextSession);
                    tabCtx->SetQueryInFlight(true);
                    UpdateSession(nextSession, req.seq);
                    Log(L"[PUMP] Draining coalesced query (Q#%llu, tab=%p, query='%ls', coalesced=%u)",
                        static_cast<unsigned long long>(nextQid), hTab, nextQuery.c_str(), coalesced);
                    ComPtr<IShellBrowser> spBrowser;
                    if (GetSiteBrowser(&spBrowser) && spBrowser) {
                        ComPtr<IShellView> spView;
                        if (SUCCEEDED(spBrowser->QueryActiveShellView(&spView)) && spView) {
                            spView->Refresh();
                        }
                    }
                }
            }
            break;
        }

        case SFVM_VIEWRELEASE: {
            ComPtr<IFolderView2> spFv2 = GetActiveFolderView2();
            if (spFv2) {
                FOLDERVIEWMODE curVm = FVM_AUTO;
                int curSz = -1;
                if (SUCCEEDED(spFv2->GetViewModeAndIconSize(&curVm, &curSz)) && curVm != FVM_AUTO) {
                    SaveSearchViewMode(curVm, curSz);
                }
            }
            // Clear active search flags when leaving the Everything view for a non-Everything folder
            // (even if navigating was still armed), while preserving the history session for Back navigation.
            const HWND hTab = GetTabHwnd();
            auto tabIdentity = GetTabIdentity();
            auto tabCtx = (tabIdentity || hTab) ? TabContextManager::Instance().Find(tabIdentity.Get(), hTab) : nullptr;
            if (tabCtx &&
                (tabCtx->isSearching.load(std::memory_order_acquire) || tabCtx->IsNavigatingActive() ||
                 tabCtx->IsQueryInFlightActive())) {
                bool stillInEverything = false;
                ComPtr<IShellBrowser> spBrowser;
                if (GetSiteBrowser(&spBrowser) && spBrowser) {
                    ComPtr<IShellView> spActiveView;
                    if (SUCCEEDED(spBrowser->QueryActiveShellView(&spActiveView)) && spActiveView) {
                        ComPtr<IFolderView> spActiveFv;
                        if (SUCCEEDED(spActiveView->QueryInterface(IID_PPV_ARGS(&spActiveFv))) && spActiveFv) {
                            ComPtr<IShellFolder> spActiveFolder;
                            if (SUCCEEDED(spActiveFv->GetFolder(IID_PPV_ARGS(&spActiveFolder))) && spActiveFolder) {
                                ComPtr<IEverythingFolderInternal> spActiveInternal;
                                if (SUCCEEDED(spActiveFolder->QueryInterface(
                                        IID_IEverythingFolderInternal,
                                        reinterpret_cast<void**>(spActiveInternal.Put()))) &&
                                    spActiveInternal) {
                                    stillInEverything = true;
                                }
                            }
                        }
                    }
                }
                if (!stillInEverything) {
                    Log(L"[SESSION] View released after leaving search, clearing active tab state (preserving history, tab=%p)",
                        hTab);
                    tabCtx->ClearSearch(true);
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
                EmptyReason reason = EmptyReason::None;
                auto session = GetSession();
                if (session) {
                    reason = session->emptyReason.load(std::memory_order_acquire);
                }
                std::wstring emptyText;
                switch (reason) {
                case EmptyReason::EverythingIndexing:
                    emptyText = L"Everything: " + LoadMuiString(L"@shell32.dll,-32908", L"Working on it...");
                    break;
                case EmptyReason::EverythingTimeout:
                    emptyText = L"Everything: " +
                                FormatWin32SystemMessage(ERROR_TIMEOUT, L"This operation returned because the timeout period expired.");
                    break;
                case EmptyReason::EverythingRejected:
                    emptyText =
                        L"Everything: " + FormatWin32SystemMessage(ERROR_INVALID_PARAMETER, L"The parameter is incorrect.");
                    break;
                default:
                    emptyText = LoadMuiString(L"@shell32.dll,-13333", L"No items match your search.");
                    break;
                }
                ::StringCchCopyW(reinterpret_cast<PWSTR>(lParam), static_cast<size_t>(wParam), emptyText.c_str());
                return S_OK;
            }
            break;

        default:
            break;
        }
        return E_NOTIMPL;
    } catch (...) {
        Wh_Log(L"[SFVCB] Exception suppressed in MessageSFVCB (msg=%u)", uMsg);
        return E_FAIL;
    }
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
static std::unordered_map<uintptr_t, FakeKeyKind> g_fakeRegHandles;

static HKEY AllocFakeRegKey(FakeKeyKind kind) {
    auto* handle = new (std::nothrow) FakeRegHandle{kind};
    if (!handle) {
        return nullptr;
    }
    const HKEY hKey = reinterpret_cast<HKEY>(handle);
    std::lock_guard<std::mutex> lock(g_fakeRegMutex);
    g_fakeRegHandles.emplace(reinterpret_cast<uintptr_t>(hKey), kind);
    return hKey;
}

static bool TryGetFakeKeyKind(HKEY hKey, FakeKeyKind& outKind) {
    if (!hKey) {
        return false;
    }
    std::lock_guard<std::mutex> lock(g_fakeRegMutex);
    auto it = g_fakeRegHandles.find(reinterpret_cast<uintptr_t>(hKey));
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
        erased = g_fakeRegHandles.erase(reinterpret_cast<uintptr_t>(hKey)) > 0;
    }
    if (erased) {
        delete reinterpret_cast<FakeRegHandle*>(hKey);
    }
}

static void CleanupAllFakeRegKeys() {
    std::unordered_map<uintptr_t, FakeKeyKind> handles;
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

static PIDLIST_ABSOLUTE ResolveTearOutFallbackPidl(uint64_t historyKey, HWND hwndHint) {
    if (auto tabCtx = TabContextManager::Instance().FindForTearOut(historyKey, hwndHint)) {
        if (PIDLIST_ABSOLUTE pidlBase = tabCtx->CloneBaseFolderPidl()) {
            return pidlBase;
        }
        std::wstring basePath;
        std::wstring baseDisplay;
        tabCtx->SnapshotSearchContext(basePath, baseDisplay);
        if (!basePath.empty()) {
            PIDLIST_ABSOLUTE pidlParsed = nullptr;
            if (SUCCEEDED(::SHParseDisplayName(basePath.c_str(), nullptr, &pidlParsed, 0, nullptr)) && pidlParsed) {
                return pidlParsed;
            }
        }
    }
    PIDLIST_ABSOLUTE pidlComputer = nullptr;
    if (SUCCEEDED(::SHGetKnownFolderIDList(FOLDERID_ComputerFolder, 0, nullptr, &pidlComputer)) && pidlComputer) {
        return pidlComputer;
    }
    return nullptr;
}

using PFN_ShellExecuteExW = BOOL(WINAPI*)(SHELLEXECUTEINFOW*);
static PFN_ShellExecuteExW pOriginalShellExecuteExW = nullptr;

// Redirects Explorer Tab Tear-Out (CExplorerFrame::MoveTabToNewWindow -> ShellExecuteExW)
// away from the in-process virtual CLSID PIDL to the underlying real folder PIDL,
// preventing E_NOINTERFACE error dialogs and frozen TabView empty slots.
static BOOL WINAPI Hook_ShellExecuteExW(SHELLEXECUTEINFOW* pExecInfo) {
    if (!pExecInfo || g_unloading.load(std::memory_order_acquire) || pExecInfo->cbSize < sizeof(SHELLEXECUTEINFOW)) {
        return pOriginalShellExecuteExW ? pOriginalShellExecuteExW(pExecInfo) : FALSE;
    }
    const bool hasIdList = (pExecInfo->fMask & SEE_MASK_IDLIST) != 0 && pExecInfo->lpIDList != nullptr;
    const bool isOurIdList =
        hasIdList && IsEverythingRegItemPidl(reinterpret_cast<PCIDLIST_ABSOLUTE>(pExecInfo->lpIDList));
    const bool isOurFile = !isOurIdList && pExecInfo->lpFile != nullptr &&
                           wcsstr(pExecInfo->lpFile, L"{7B39C2A2-3E1F-4E4C-9E58-2D9A7B1C4F60}") != nullptr;
    if (!isOurIdList && !isOurFile) {
        return pOriginalShellExecuteExW ? pOriginalShellExecuteExW(pExecInfo) : FALSE;
    }

    uint64_t historyKey = 0;
    if (isOurIdList) {
        const auto pidl = reinterpret_cast<PCIDLIST_ABSOLUTE>(pExecInfo->lpIDList);
        if (PCUITEMID_CHILD lastId = ::ILFindLastID(pidl)) {
            std::wstring scopeLabel;
            GetScopePidlInfo(lastId, scopeLabel, historyKey);
        }
    }

    PIDLIST_ABSOLUTE pidlFallback = ResolveTearOutFallbackPidl(historyKey, pExecInfo->hwnd);
    if (!pidlFallback) {
        return pOriginalShellExecuteExW ? pOriginalShellExecuteExW(pExecInfo) : FALSE;
    }

    SHELLEXECUTEINFOW localInfo = *pExecInfo;
    localInfo.cbSize = sizeof(localInfo);
    localInfo.fMask |= SEE_MASK_IDLIST;
    localInfo.lpIDList = pidlFallback;
    if (isOurFile) {
        localInfo.lpFile = nullptr;
    }

    const BOOL ok = pOriginalShellExecuteExW ? pOriginalShellExecuteExW(&localInfo) : FALSE;
    const DWORD lastError = ::GetLastError();
    pExecInfo->hInstApp = localInfo.hInstApp;
    pExecInfo->hProcess = localInfo.hProcess;
    ::CoTaskMemFree(pidlFallback);
    Log(L"[NAV] Redirected ShellExecuteExW on virtual search PIDL to base folder (historyKey=%llu, ok=%d)",
        static_cast<unsigned long long>(historyKey), ok ? 1 : 0);
    ::SetLastError(lastError);
    return ok;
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
                                 bool* pOutIsGlobalVirtual = nullptr, PIDLIST_ABSOLUTE* pOutPidlClone = nullptr) {
    if (pOutIsGlobalVirtual) {
        *pOutIsGlobalVirtual = false;
    }
    if (pOutPidlClone) {
        *pOutPidlClone = nullptr;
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
    if (pOutPidlClone) {
        *pOutPidlClone = ::ILCloneFull(pidl);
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

// ============================================================================
// Native Windows AQS Filter Translation (IQueryParser -> Everything Syntax)
// ============================================================================

static constexpr CLSID kClsidQueryParserManager = {
    0x5088B39A, 0x29B4, 0x4D9D, {0x82, 0x45, 0x4E, 0xE2, 0x89, 0x22, 0x2F, 0x66}};
static constexpr IID kIidQueryParserManager = {
    0xA879E3C4, 0xAF77, 0x44FB, {0x8F, 0x37, 0xEB, 0xD1, 0x48, 0x7C, 0xF9, 0x20}};
static constexpr IID kIidQueryParser = {
    0x2EBDEE67, 0x3505, 0x43F8, {0x99, 0x46, 0xEA, 0x44, 0xAB, 0xC8, 0xE5, 0xB0}};
static constexpr IID kIidCondition = {
    0x0FC988D4, 0xC935, 0x4B97, {0xA9, 0x73, 0x46, 0x28, 0x2E, 0xA1, 0x75, 0xC8}};

struct IConditionFactoryMin : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE MakeNot(ICondition* pcSub, BOOL fSimplify, ICondition** ppcResult) = 0;
    virtual HRESULT STDMETHODCALLTYPE MakeAndOr(CONDITION_TYPE ct, IEnumUnknown* peuSubs, BOOL fSimplify,
                                                ICondition** ppcResult) = 0;
    virtual HRESULT STDMETHODCALLTYPE MakeLeaf(LPCWSTR pszPropertyName, CONDITION_OPERATION cop, LPCWSTR pszValueType,
                                               const PROPVARIANT* ppropvar, IRichChunk* pPropertyNameTerm,
                                               IRichChunk* pOperationTerm, IRichChunk* pValueTerm, BOOL fExpand,
                                               ICondition** ppcResult) = 0;
    virtual HRESULT STDMETHODCALLTYPE Resolve(ICondition* pc, DWORD sqro, const SYSTEMTIME* pstReferenceTime,
                                              ICondition** ppcResolved) = 0;
};

struct IQuerySolutionMin : IConditionFactoryMin {
    virtual HRESULT STDMETHODCALLTYPE GetQuery(ICondition** ppQueryNode, IUnknown** ppMainType) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetErrors(REFIID riid, void** ppParseErrors) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetLexicalData(LPWSTR* ppszInputString, IUnknown** ppTokens, LCID* plcid,
                                                     IUnknown** ppWordBreaker) = 0;
};

struct IQueryParserMin : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Parse(LPCWSTR pszInputString, IEnumUnknown* pCustomProperties,
                                            IQuerySolutionMin** ppSolution) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetOption(int option, const PROPVARIANT* pOptionValue) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetOption(int option, PROPVARIANT* pOptionValue) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetMultiOption(int option, LPCWSTR pszOptionKey,
                                                     const PROPVARIANT* pOptionValue) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSchemaProvider(IUnknown** ppSchemaProvider) = 0;
    virtual HRESULT STDMETHODCALLTYPE RestateToString(ICondition* pCondition, BOOL fUseEnglish,
                                                      LPWSTR* ppszQueryString) = 0;
    virtual HRESULT STDMETHODCALLTYPE ParsePropertyValue(LPCWSTR pszPropertyName, LPCWSTR pszInputString,
                                                         IQuerySolutionMin** ppSolution) = 0;
    virtual HRESULT STDMETHODCALLTYPE RestatePropertyValueToString(ICondition* pCondition, BOOL fUseEnglish,
                                                                   LPWSTR* ppszPropertyName,
                                                                   LPWSTR* ppszQueryString) = 0;
};

struct IQueryParserManagerMin : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateLoadedParser(LPCWSTR pszCatalog, LANGID langidForKeywords, REFIID riid,
                                                         void** ppQueryParser) = 0;
    virtual HRESULT STDMETHODCALLTYPE InitializeOptions(BOOL fUnderstandNQS, BOOL fAutoWildCard,
                                                        IQueryParserMin* pQueryParser) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetOption(int option, const PROPVARIANT* pOptionValue) = 0;
};

static std::wstring QuoteIfSpaced(const std::wstring& s) {
    if (s.find(L' ') != std::wstring::npos && (s.empty() || s.front() != L'"')) {
        return L"\"" + s + L"\"";
    }
    return s;
}

static const wchar_t* MapKindToEverything(const std::wstring& kind) {
    // Everything 1.4 IPC does not expand GUI filter macros (pic:, doc:, etc.);
    // use native built-in ext: / folder: functions that work across both 1.4 and 1.5a.
    if (_wcsicmp(kind.c_str(), L"picture") == 0 || _wcsicmp(kind.c_str(), L"pictures") == 0) {
        return L"ext:jpg;jpeg;png;gif;bmp;webp;tif;tiff;ico;svg;heic;heif;avif;raw;psd";
    }
    if (_wcsicmp(kind.c_str(), L"music") == 0 || _wcsicmp(kind.c_str(), L"audio") == 0) {
        return L"ext:mp3;wav;flac;aac;ogg;m4a;wma;opus;mid;midi";
    }
    if (_wcsicmp(kind.c_str(), L"video") == 0 || _wcsicmp(kind.c_str(), L"videos") == 0) {
        return L"ext:mp4;mkv;avi;mov;wmv;flv;webm;m4v;mpeg;mpg;ts";
    }
    if (_wcsicmp(kind.c_str(), L"document") == 0 || _wcsicmp(kind.c_str(), L"documents") == 0) {
        return L"ext:pdf;doc;docx;xls;xlsx;ppt;pptx;txt;rtf;odt;ods;odp;csv;md;epub";
    }
    if (_wcsicmp(kind.c_str(), L"folder") == 0 || _wcsicmp(kind.c_str(), L"folders") == 0) {
        return L"folder:";
    }
    if (_wcsicmp(kind.c_str(), L"program") == 0 || _wcsicmp(kind.c_str(), L"programs") == 0) {
        return L"ext:exe;msi;bat;cmd;ps1;com;scr";
    }
    if (_wcsicmp(kind.c_str(), L"compressed") == 0) {
        return L"ext:zip;rar;7z;tar;gz;bz2;xz;iso;cab";
    }
    return nullptr;
}

static const wchar_t* ComparisonOpPrefix(CONDITION_OPERATION op) {
    switch (op) {
    case COP_LESSTHAN:
        return L"<";
    case COP_LESSTHANOREQUAL:
        return L"<=";
    case COP_GREATERTHAN:
        return L">";
    case COP_GREATERTHANOREQUAL:
        return L">=";
    case COP_EQUAL:
        return L"=";
    default:
        return L"";
    }
}

static std::wstring FormatFileTimeIsoLocal(const FILETIME& ftUtc) {
    FILETIME ftLocal{};
    SYSTEMTIME st{};
    if (!::FileTimeToLocalFileTime(&ftUtc, &ftLocal) || !::FileTimeToSystemTime(&ftLocal, &st)) {
        return L"";
    }
    wchar_t buf[32]{};
    if (st.wHour == 0 && st.wMinute == 0 && st.wSecond == 0) {
        ::StringCchPrintfW(buf, ARRAYSIZE(buf), L"%04u-%02u-%02u", st.wYear, st.wMonth, st.wDay);
    } else {
        ::StringCchPrintfW(buf, ARRAYSIZE(buf), L"%04u-%02u-%02uT%02u:%02u:%02u", st.wYear, st.wMonth, st.wDay,
                           st.wHour, st.wMinute, st.wSecond);
    }
    return buf;
}

struct AqsWalkState {
    bool hasStructuredProperty = false;
    bool hasUnmappedProperty = false;
    std::wstring propsLogged;
};

static std::wstring TranslateConditionNode(ICondition* pCond, AqsWalkState& state, int depth = 0) {
    if (!pCond || depth > 16) {
        return L"";
    }
    CONDITION_TYPE ct{};
    if (FAILED(pCond->GetConditionType(&ct))) {
        return L"";
    }

    if (ct == CT_AND_CONDITION || ct == CT_OR_CONDITION) {
        ComPtr<IEnumUnknown> spEnum;
        if (FAILED(pCond->GetSubConditions(IID_PPV_ARGS(&spEnum))) || !spEnum) {
            return L"";
        }
        std::vector<std::wstring> parts;
        IUnknown* pUnk = nullptr;
        while (spEnum->Next(1, &pUnk, nullptr) == S_OK) {
            ComPtr<IUnknown> spUnk;
            *spUnk.Put() = pUnk;
            ComPtr<ICondition> spSub;
            if (SUCCEEDED(spUnk->QueryInterface(kIidCondition, reinterpret_cast<void**>(spSub.Put()))) && spSub) {
                std::wstring part = TranslateConditionNode(spSub.Get(), state, depth + 1);
                if (!part.empty()) {
                    parts.push_back(std::move(part));
                }
            }
        }
        if (parts.empty()) {
            return L"";
        }
        if (parts.size() == 1) {
            return parts[0];
        }
        std::wstring joined;
        const wchar_t* sep = (ct == CT_OR_CONDITION) ? L"|" : L" ";
        for (size_t i = 0; i < parts.size(); ++i) {
            if (i > 0) {
                joined += sep;
            }
            joined += parts[i];
        }
        return (ct == CT_OR_CONDITION) ? (L"<" + joined + L">") : joined;
    }

    if (ct == CT_NOT_CONDITION) {
        ComPtr<IEnumUnknown> spEnum;
        if (FAILED(pCond->GetSubConditions(IID_PPV_ARGS(&spEnum))) || !spEnum) {
            return L"";
        }
        IUnknown* pUnk = nullptr;
        if (spEnum->Next(1, &pUnk, nullptr) == S_OK) {
            ComPtr<IUnknown> spUnk;
            *spUnk.Put() = pUnk;
            ComPtr<ICondition> spSub;
            if (SUCCEEDED(spUnk->QueryInterface(kIidCondition, reinterpret_cast<void**>(spSub.Put()))) && spSub) {
                std::wstring sub = TranslateConditionNode(spSub.Get(), state, depth + 1);
                if (!sub.empty()) {
                    return L"!<" + sub + L">";
                }
            }
        }
        return L"";
    }

    if (ct == CT_LEAF_CONDITION) {
        LPWSTR pszProp = nullptr;
        CONDITION_OPERATION op{};
        PROPVARIANT pv{};
        PropVariantInit(&pv);
        if (FAILED(pCond->GetComparisonInfo(&pszProp, &op, &pv))) {
            return L"";
        }
        const std::wstring prop = pszProp ? pszProp : L"*";
        if (pszProp) {
            ::CoTaskMemFree(pszProp);
        }

        std::wstring result;
        if (prop == L"*" || _wcsicmp(prop.c_str(), L"System.Generic.String") == 0 ||
            _wcsicmp(prop.c_str(), L"System.ItemName") == 0 ||
            _wcsicmp(prop.c_str(), L"System.ItemNameDisplay") == 0) {
            if (pv.vt == VT_LPWSTR && pv.pwszVal && pv.pwszVal[0] != L'\0') {
                result = QuoteIfSpaced(pv.pwszVal);
            }
        } else if (_wcsicmp(prop.c_str(), L"System.Kind") == 0) {
            state.hasStructuredProperty = true;
            if (!state.propsLogged.empty()) {
                state.propsLogged += L',';
            }
            state.propsLogged += L"Kind";
            if (pv.vt == VT_LPWSTR && pv.pwszVal) {
                const wchar_t* mapped = MapKindToEverything(pv.pwszVal);
                result = mapped ? mapped : QuoteIfSpaced(pv.pwszVal);
            }
        } else if (_wcsicmp(prop.c_str(), L"System.Size") == 0) {
            state.hasStructuredProperty = true;
            if (!state.propsLogged.empty()) {
                state.propsLogged += L',';
            }
            state.propsLogged += L"Size";
            uint64_t bytes = 0;
            bool hasNum = false;
            if (pv.vt == VT_UI8) {
                bytes = pv.uhVal.QuadPart;
                hasNum = true;
            } else if (pv.vt == VT_I8 && pv.hVal.QuadPart >= 0) {
                bytes = static_cast<uint64_t>(pv.hVal.QuadPart);
                hasNum = true;
            } else if (pv.vt == VT_UI4) {
                bytes = pv.ulVal;
                hasNum = true;
            } else if (pv.vt == VT_I4 && pv.lVal >= 0) {
                bytes = static_cast<uint64_t>(pv.lVal);
                hasNum = true;
            }
            if (hasNum) {
                result = std::wstring(L"size:") + ComparisonOpPrefix(op) + std::to_wstring(bytes);
            }
        } else if (_wcsicmp(prop.c_str(), L"System.DateModified") == 0 ||
                   _wcsicmp(prop.c_str(), L"System.DateCreated") == 0) {
            state.hasStructuredProperty = true;
            const bool isCreated = (_wcsicmp(prop.c_str(), L"System.DateCreated") == 0);
            if (!state.propsLogged.empty()) {
                state.propsLogged += L',';
            }
            state.propsLogged += isCreated ? L"DateCreated" : L"DateModified";
            if (pv.vt == VT_FILETIME) {
                const std::wstring iso = FormatFileTimeIsoLocal(pv.filetime);
                if (!iso.empty()) {
                    result = std::wstring(isCreated ? L"dc:" : L"dm:") + ComparisonOpPrefix(op) + iso;
                }
            }
        } else if (_wcsicmp(prop.c_str(), L"System.StructuredQuery.Virtual.Type") == 0 ||
                   _wcsicmp(prop.c_str(), L"System.FileExtension") == 0 ||
                   _wcsicmp(prop.c_str(), L"System.ItemType") == 0) {
            state.hasStructuredProperty = true;
            if (!state.propsLogged.empty()) {
                state.propsLogged += L',';
            }
            state.propsLogged += L"Type";
            if (pv.vt == VT_LPWSTR && pv.pwszVal && pv.pwszVal[0] != L'\0') {
                std::wstring ext = pv.pwszVal;
                while (!ext.empty() && ext.front() == L'.') {
                    ext.erase(ext.begin());
                }
                if (!ext.empty()) {
                    result = L"ext:" + ext;
                }
            }
        } else if (_wcsicmp(prop.c_str(), L"System.ItemPathDisplay") == 0) {
            state.hasStructuredProperty = true;
            if (pv.vt == VT_LPWSTR && pv.pwszVal && pv.pwszVal[0] != L'\0') {
                result = L"path:" + QuoteIfSpaced(pv.pwszVal);
            }
        } else if (_wcsicmp(prop.c_str(), L"System.FileName") == 0) {
            state.hasStructuredProperty = true;
            if (pv.vt == VT_LPWSTR && pv.pwszVal && pv.pwszVal[0] != L'\0') {
                const std::wstring val = pv.pwszVal;
                switch (op) {
                case COP_VALUE_ENDSWITH:
                    result = L"*" + QuoteIfSpaced(val);
                    break;
                case COP_VALUE_STARTSWITH:
                    result = QuoteIfSpaced(val) + L"*";
                    break;
                case COP_VALUE_CONTAINS:
                    result = L"*" + QuoteIfSpaced(val) + L"*";
                    break;
                case COP_DOSWILDCARDS:
                default:
                    result = QuoteIfSpaced(val);
                    break;
                }
            }
        } else {
            state.hasUnmappedProperty = true;
            if (pv.vt == VT_LPWSTR && pv.pwszVal && pv.pwszVal[0] != L'\0') {
                result = QuoteIfSpaced(pv.pwszVal);
            }
        }

        ::PropVariantClear(&pv);
        return result;
    }

    return L"";
}

static bool EqualsIgnoreCaseAscii(std::wstring_view a, std::wstring_view b) noexcept {
    if (a.size() != b.size()) {
        return false;
    }
    for (size_t i = 0; i < a.size(); ++i) {
        wchar_t ca = a[i];
        wchar_t cb = b[i];
        if (ca >= L'A' && ca <= L'Z') {
            ca = static_cast<wchar_t>(ca + (L'a' - L'A'));
        }
        if (cb >= L'A' && cb <= L'Z') {
            cb = static_cast<wchar_t>(cb + (L'a' - L'A'));
        }
        if (ca != cb) {
            return false;
        }
    }
    return true;
}

static bool IsExclusiveEverythingPrefix(std::wstring_view prefix) {
    static constexpr std::wstring_view kExclusive[] = {
        L"regex",
        L"attrib",
        L"parent",
        L"wfn",
        L"exact",
        L"case",
        L"wholeword",
        L"dupe",
        L"sizedupe",
        L"infolder",
        L"nosubfolders",
        L"child",
        L"depth",
        L"len",
        L"root",
        L"content",
        L"file",
        L"folder",
    };
    for (const auto& op : kExclusive) {
        if (EqualsIgnoreCaseAscii(prefix, op)) {
            return true;
        }
    }
    return false;
}

static bool IsEverythingNativePrefix(std::wstring_view prefix, std::wstring_view value) {
    if (IsExclusiveEverythingPrefix(prefix)) {
        return true;
    }
    static constexpr std::wstring_view kNative[] = {
        L"ext",
        L"dm",
        L"dc",
        L"da",
        L"path",
    };
    for (const auto& op : kNative) {
        if (EqualsIgnoreCaseAscii(prefix, op)) {
            return true;
        }
    }
    if (EqualsIgnoreCaseAscii(prefix, L"size") && !value.empty()) {
        const wchar_t c = value.front();
        if ((c >= L'0' && c <= L'9') || c == L'<' || c == L'>' || c == L'=') {
            return true;
        }
    }
    return false;
}

static void InspectColonTokens(const std::wstring& rawQuery, bool& outAllNative, bool& outHasExclusiveEverything) {
    outAllNative = true;
    outHasExclusiveEverything = false;
    bool inQuotes = false;
    const size_t n = rawQuery.size();
    size_t i = 0;
    while (i < n) {
        if (rawQuery[i] == L'"') {
            inQuotes = !inQuotes;
            ++i;
            continue;
        }
        if (inQuotes || rawQuery[i] == L' ' || rawQuery[i] == L'\t') {
            ++i;
            continue;
        }
        const size_t tokStart = i;
        while (i < n && rawQuery[i] != L' ' && rawQuery[i] != L'\t') {
            if (rawQuery[i] == L'"') {
                inQuotes = !inQuotes;
            }
            ++i;
        }
        std::wstring_view tok(rawQuery.data() + tokStart, i - tokStart);
        while (!tok.empty() && (tok.front() == L'!' || tok.front() == L'<' || tok.front() == L'(')) {
            tok.remove_prefix(1);
        }
        const size_t colon = tok.find(L':');
        if (colon == std::wstring_view::npos) {
            continue;
        }
        // Drive path like C:\ or D:/ is native filesystem/Everything syntax
        if (colon == 1 && ((tok[0] >= L'A' && tok[0] <= L'Z') || (tok[0] >= L'a' && tok[0] <= L'z')) &&
            tok.size() >= 3 && (tok[2] == L'\\' || tok[2] == L'/')) {
            continue;
        }
        const std::wstring_view prefix = tok.substr(0, colon);
        const std::wstring_view value = tok.substr(colon + 1);
        if (IsExclusiveEverythingPrefix(prefix)) {
            outHasExclusiveEverything = true;
        }
        if (!IsEverythingNativePrefix(prefix, value)) {
            outAllNative = false;
        }
    }
}

static std::wstring TranslateWindowsFiltersToEverything(const std::wstring& rawQuery, uint64_t queryId) {
    // Fast-path: no ':' means plain text search (zero COM overhead on normal typing)
    if (rawQuery.find(L':') == std::wstring::npos) {
        return rawQuery;
    }

    // Fast-path: pure Everything native syntax (ext:, dm:, C:\..., size:>10mb, etc.) or mixed exclusive operators
    bool allNative = false;
    bool hasExclusiveEverything = false;
    InspectColonTokens(rawQuery, allNative, hasExclusiveEverything);
    if (allNative || hasExclusiveEverything) {
        return rawQuery;
    }

    try {
        if (g_unloading.load(std::memory_order_acquire)) {
            return rawQuery;
        }
        const LANGID lang = ::GetUserDefaultUILanguage();
        ComPtr<IQueryParserManagerMin> spMgr;
        if (SUCCEEDED(::CoCreateInstance(kClsidQueryParserManager, nullptr, CLSCTX_INPROC_SERVER,
                                         kIidQueryParserManager, reinterpret_cast<void**>(spMgr.Put()))) &&
            spMgr) {
            ComPtr<IQueryParserMin> spParser;
            if (SUCCEEDED(spMgr->CreateLoadedParser(L"SystemIndex", lang, kIidQueryParser,
                                                    reinterpret_cast<void**>(spParser.Put()))) &&
                spParser) {
                spMgr->InitializeOptions(TRUE, TRUE, spParser.Get());
                ComPtr<IQuerySolutionMin> spSol;
                if (SUCCEEDED(spParser->Parse(rawQuery.c_str(), nullptr, spSol.Put())) && spSol) {
                    ComPtr<ICondition> spRaw;
                    if (SUCCEEDED(spSol->GetQuery(spRaw.Put(), nullptr)) && spRaw) {
                        SYSTEMTIME stNow{};
                        ::GetLocalTime(&stNow);
                        ComPtr<ICondition> spResolved;
                        ICondition* pTree = spRaw.Get();
                        if (SUCCEEDED(spSol->Resolve(spRaw.Get(), 0 /* SQRO_DEFAULT */, &stNow, spResolved.Put())) &&
                            spResolved) {
                            pTree = spResolved.Get();
                        }
                        AqsWalkState walkState{};
                        const std::wstring translated = TranslateConditionNode(pTree, walkState);
                        if (walkState.hasStructuredProperty && !walkState.hasUnmappedProperty && !translated.empty()) {
                            Log(L"[FILTER] Q#%llu Windows AQS parsed (props=%ls) '%ls' -> '%ls'",
                                static_cast<unsigned long long>(queryId), walkState.propsLogged.c_str(),
                                rawQuery.c_str(), translated.c_str());
                            return translated;
                        }
                        if (walkState.hasUnmappedProperty) {
                            WarnOnce(g_warnedUnmappedFilter,
                                     L"[FILTER] Unmapped or mixed Windows filter passed verbatim (Q#%llu, query='%ls')",
                                     static_cast<unsigned long long>(queryId), rawQuery.c_str());
                        }
                    }
                }
            }
        }
    } catch (...) {
        Log(L"[FILTER] Exception in Windows AQS parser (Q#%llu), keeping raw query",
            static_cast<unsigned long long>(queryId));
    }

    // Everything syntax passthrough (ext:, regex:, case:, dm:, dc:, size:, etc.) stays verbatim
    return rawQuery;
}

static void WarnIfScopePotentiallyUnindexed(const std::wstring& folder, uint64_t queryId) {
    if (folder.size() < 2) {
        return;
    }
    if (folder[0] == L'\\' && folder[1] == L'\\') {
        WarnOnce(g_warnedScopeNotIndexed,
                 L"[SCOPE] UNC/network path '%ls' may not be indexed by Everything unless added under Folder Indexing "
                 L"(Q#%llu).",
                 folder.c_str(), static_cast<unsigned long long>(queryId));
        return;
    }
    if (folder[1] == L':') {
        wchar_t driveRoot[4] = {folder[0], L':', L'\\', L'\0'};
        const UINT driveType = ::GetDriveTypeW(driveRoot);
        if (driveType == DRIVE_REMOTE || driveType == DRIVE_REMOVABLE || driveType == DRIVE_CDROM) {
            WarnOnce(g_warnedScopeNotIndexed,
                     L"[SCOPE] Drive '%ls' (type=%u) may not be indexed by Everything unless configured in Folder "
                     L"Indexing (Q#%llu).",
                     driveRoot, driveType, static_cast<unsigned long long>(queryId));
            return;
        }
        wchar_t driveName[3] = {folder[0], L':', L'\0'};
        wchar_t dosTarget[MAX_PATH]{};
        if (::QueryDosDeviceW(driveName, dosTarget, ARRAYSIZE(dosTarget)) > 0 &&
            wcsncmp(dosTarget, L"\\??\\", 4) == 0) {
            WarnOnce(g_warnedScopeNotIndexed,
                     L"[SCOPE] Drive '%ls' is a SUBST virtual drive (-> '%ls') and may not be indexed by Everything "
                     L"(Q#%llu).",
                     driveName, dosTarget, static_cast<unsigned long long>(queryId));
        }
    }
}

static std::shared_ptr<SearchSession> BuildSearchSession(const std::wstring& query, const std::wstring& folder,
                                                         const std::wstring& displayName, esx::QueryRequest& outReq,
                                                         uint64_t queryId, HWND ownerTabHwnd, ULONGLONG typedTick,
                                                         uint32_t coalescedCount) {
    outReq = {};
    outReq.seq = ++g_querySeqCounter;
    if (queryId == 0) {
        queryId = ++g_queryIdCounter;
    }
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
    session->queryId = queryId;
    session->ownerTabHwnd = ownerTabHwnd;
    session->typedTick = typedTick;
    session->coalescedCount = coalescedCount;

    const std::wstring translatedQuery = TranslateWindowsFiltersToEverything(outReq.query, queryId);
    // Wrap user query in <...> so OR expressions (e.g. a|b) cannot escape the folder scope
    std::wstring effectiveQuery = L"<" + translatedQuery + L">";
    if (!outReq.folder.empty() && (outReq.flags & esx::ScopeToFolder)) {
        if (outReq.flags & esx::IncludeSubfolders) {
            std::wstring folderPrefixed = outReq.folder;
            if (folderPrefixed.back() != L'\\')
                folderPrefixed += L'\\';
            effectiveQuery = L"\"" + folderPrefixed + L"\" " + effectiveQuery;
        } else {
            std::wstring folderNoSlash = outReq.folder;
            if (folderNoSlash.size() > 3 && folderNoSlash.back() == L'\\')
                folderNoSlash.pop_back();
            effectiveQuery = L"parent:\"" + folderNoSlash + L"\" " + effectiveQuery;
        }
    }
    if (!g_settings.includeFolders) {
        effectiveQuery = L"file: " + effectiveQuery;
    }
    if (!g_settings.includeSystemFiles) {
        effectiveQuery += L" !<attrib:h|attrib:s>";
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
    bool baseIsGlobalVirtual = false;
    tabCtx->SnapshotSearchContext(baseFolderPath, baseFolderDisplayName, &baseIsGlobalVirtual);
    auto session = tabCtx->GetSession();
    uint32_t querySeq = 0;
    if (session) {
        std::lock_guard<std::mutex> lock(session->sessionMutex);
        querySeq = session->querySeq;
    }
    PIDLIST_ABSOLUTE pidlBase = tabCtx->CloneBaseFolderPidl();
    Log(L"[SESSION] Cancelling search after explicit clear (pid=%lu, tab=%p, identity=%p, seq=%u)",
        ::GetCurrentProcessId(), hTab, reinterpret_cast<void*>(tabCtx->tabIdentityKey), querySeq);
    tabCtx->ClearSearch(false);
    if (!pBrowser || (!pidlBase && baseFolderPath.empty() && !baseIsGlobalVirtual)) {
        if (pidlBase) {
            ::CoTaskMemFree(pidlBase);
        }
        Log(L"[NAV] Base folder restore unavailable (pid=%lu, tab=%p, browser=%p, pathEmpty=%d)",
            ::GetCurrentProcessId(), hTab, pBrowser, baseFolderPath.empty());
        return;
    }

    if (!pidlBase) {
        HRESULT parseHr = E_FAIL;
        if (baseFolderPath.empty() && baseIsGlobalVirtual) {
            parseHr = ::SHGetKnownFolderIDList(FOLDERID_ComputerFolder, 0, nullptr, &pidlBase);
        } else {
            parseHr = ::SHParseDisplayName(baseFolderPath.c_str(), nullptr, &pidlBase, 0, nullptr);
        }
        if (FAILED(parseHr) || !pidlBase) {
            Log(L"[NAV] Failed to parse base folder (pid=%lu, tab=%p, hr=0x%08X)",
                ::GetCurrentProcessId(), hTab, parseHr);
            return;
        }
    }

    const HRESULT hr = pBrowser->BrowseObject(pidlBase, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
    ::CoTaskMemFree(pidlBase);
    Log(L"[NAV] Restored base folder '%ls' (%ls, pid=%lu, tab=%p, hr=0x%08X)",
        baseFolderPath.c_str(), baseFolderDisplayName.c_str(), ::GetCurrentProcessId(), hTab, hr);
}

static bool HasActiveImeComposition() {
    HWND hFocus = ::GetFocus();
    if (!hFocus) {
        return false;
    }
    HIMC hImc = ::ImmGetContext(hFocus);
    if (!hImc) {
        return false;
    }
    const LONG compBytes = ::ImmGetCompositionStringW(hImc, GCS_COMPSTR, nullptr, 0);
    ::ImmReleaseContext(hFocus, hImc);
    return compBytes > 0;
}

static bool HasPendingReplacementKeyInput() {
    if (HasActiveImeComposition()) {
        return true;
    }
    MSG msg{};
    constexpr UINT kPeekFlags = PM_NOREMOVE | PM_QS_INPUT;
    if (::PeekMessageW(&msg, nullptr, WM_KEYDOWN, WM_KEYDOWN, kPeekFlags)) {
        if (msg.wParam == VK_PACKET || msg.wParam == VK_PROCESSKEY) {
            return true;
        }
    }
    if (::PeekMessageW(&msg, nullptr, WM_DEADCHAR, WM_DEADCHAR, kPeekFlags) ||
        ::PeekMessageW(&msg, nullptr, WM_SYSDEADCHAR, WM_SYSDEADCHAR, kPeekFlags) ||
        ::PeekMessageW(&msg, nullptr, WM_IME_STARTCOMPOSITION, WM_IME_COMPOSITION, kPeekFlags) ||
        ::PeekMessageW(&msg, nullptr, WM_IME_CHAR, WM_IME_CHAR, kPeekFlags)) {
        return true;
    }
    if (::PeekMessageW(&msg, nullptr, WM_CHAR, WM_CHAR, kPeekFlags)) {
        if (msg.wParam != VK_BACK && msg.wParam != VK_ESCAPE && msg.wParam != 0x7F) {
            return true;
        }
    }
    if (::PeekMessageW(&msg, nullptr, WM_UNICHAR, WM_UNICHAR, kPeekFlags)) {
        if (msg.wParam != UNICODE_NOCHAR && msg.wParam != VK_BACK && msg.wParam != VK_ESCAPE && msg.wParam != 0x7F) {
            return true;
        }
    }
    return false;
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

    if (tabCtx) {
        tabCtx->uiThreadId.store(::GetCurrentThreadId(), std::memory_order_release);
        tabCtx->TouchActivity();
    }

    ComPtr<IShellBrowser> spBrowser = GetShellBrowserFromDefView(pThis);
    ComPtr<IShellView> spView;
    ComPtr<IFolderView> spFolderView;
    GetShellViewAndFolder(pThis, spBrowser.Get(), spView, spFolderView);

    auto spInternal = GetEverythingFolderFromFolderView(spFolderView.Get());
    if (spInternal) {
        if (q.empty()) {
            // Always observe active-tab transitions first (even while navigating) so switching to a
            // still-loading tab arms expectTabSwitchBoxClear for the upcoming SearchText("") call.
            std::wstring activeQuery;
            bool tabSwitched = false;
            bool unusedBoxClear = false;
            TabContextManager::Instance().ObserveUiThreadActiveTab(::GetCurrentThreadId(), hTab, false, activeQuery,
                                                                   tabSwitched, unusedBoxClear);
            // Ignore programmatic empty filters fired while BrowseObject is transitioning views,
            // or the single delayed post-navigation empty filter Explorer fires right after fast queries.
            if (tabCtx && tabCtx->IsNavigatingActive()) {
                tabCtx->expectPostNavEmptyFilter.store(false, std::memory_order_release);
                Log(L"[HOOK] CDefView::_SetTextFilter ignored empty query during navigation (pid=%lu, tab=%p)",
                    ::GetCurrentProcessId(), hTab);
                return S_OK;
            }
            if (tabCtx && tabCtx->expectPostNavEmptyFilter.exchange(false, std::memory_order_acq_rel)) {
                Log(L"[HOOK] CDefView::_SetTextFilter ignored post-nav empty filter (pid=%lu, tab=%p)",
                    ::GetCurrentProcessId(), hTab);
                return S_OK;
            }
            if (!IsDefViewActive(spBrowser.Get(), pThis)) {
                Log(L"[HOOK] CDefView::_SetTextFilter ignored empty query on inactive view (pid=%lu, tab=%p)",
                    ::GetCurrentProcessId(), hTab);
                return S_OK;
            }
            // Multi-tab guard (zero-timer, deterministic):
            // 1) Consume one programmatic _SetTextFilter("") on tab switch unless a real user clear input is active.
            // 2) Outside tab switch, ignore programmatic clears when focus is not in the search box.
            if (tabCtx) {
                const int primaryMouseBtn = ::GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;
                const bool realUserClearInput =
                    ((::GetAsyncKeyState(VK_BACK) | ::GetAsyncKeyState(VK_DELETE) | ::GetAsyncKeyState(VK_ESCAPE) |
                      ::GetAsyncKeyState(primaryMouseBtn)) &
                     0x8000) != 0;
                if (tabCtx->ConsumeTabSwitchFilterClear() && !realUserClearInput) {
                    Log(L"[HOOK] CDefView::_SetTextFilter ignored programmatic empty query after tab switch (tab=%p)",
                        hTab);
                    return S_OK;
                }
                HWND hSearchBox = tabCtx->savedSearchFocusHwnd.load(std::memory_order_acquire);
                HWND hCurFocus = ::GetFocus();
                if (hSearchBox && ::IsWindow(hSearchBox) && hCurFocus != hSearchBox) {
                    Log(L"[HOOK] CDefView::_SetTextFilter ignored empty query outside search box (tab=%p, "
                        L"focus=%p, searchBox=%p)",
                        hTab, static_cast<void*>(hCurFocus), static_cast<void*>(hSearchBox));
                    return S_OK;
                }
            }
            if (HasPendingReplacementKeyInput()) {
                Log(L"[HOOK] CDefView::_SetTextFilter ignored transient empty query with pending Unicode/IME keystroke "
                    L"(tab=%p)",
                    hTab);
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
            tabCtx->expectPostNavEmptyFilter.store(false, std::memory_order_release);
            tabCtx->DisarmTabSwitchExpectations();
            if (!tabCtx->IsNavigatingActive()) {
                tabCtx->DisarmSearchBoxClearBlock();
            }
            // Keep savedSearchFocusHwnd fresh while typing in the search box
            HWND hCurFocus = ::GetFocus();
            HWND hRoot = (hTab && ::IsWindow(hTab)) ? ::GetAncestor(hTab, GA_ROOT) : nullptr;
            if (hCurFocus && hRoot && ::GetAncestor(hCurFocus, GA_ROOT) == hRoot) {
                tabCtx->savedSearchFocusHwnd.store(hCurFocus, std::memory_order_release);
            }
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

        // Event-driven Query Pump (zero timer):
        // If a query is already in flight on this tab, coalesce to latest text and cancel prior IPC
        if (tabCtx && tabCtx->IsQueryInFlightActive()) {
            tabCtx->hasQueuedQuery.store(true, std::memory_order_release);
            tabCtx->coalescedCount.fetch_add(1, std::memory_order_relaxed);
            HWND hReply = tabCtx->ipcReplyHwnd.load(std::memory_order_acquire);
            if (hReply) {
                CancelPendingForReplyWindow(hReply);
            }
            if (curSession) {
                curSession->isCancelled.store(true, std::memory_order_release);
                std::lock_guard<std::mutex> sl(curSession->sessionMutex);
                curSession->batchCv.notify_all();
            }
            return S_OK;
        }

        std::wstring folder;
        std::wstring displayName;
        uint64_t qid = 0;
        uint32_t coalesced = 0;
        ULONGLONG typedTick = ::GetTickCount64();
        if (tabCtx) {
            tabCtx->SnapshotSearchContext(folder, displayName);
            qid = tabCtx->AllocateQueryId();
            coalesced = tabCtx->coalescedCount.exchange(0, std::memory_order_acq_rel);
            typedTick = tabCtx->lastActivityTick.load(std::memory_order_acquire);
        }
        esx::QueryRequest req;
        auto session = BuildSearchSession(q, folder, displayName, req, qid, hTab, typedTick, coalesced);
        if (tabCtx) {
            tabCtx->SetActiveRequest(req);
            tabCtx->SetSession(session);
            tabCtx->isSearching.store(true, std::memory_order_release);
            tabCtx->SetQueryInFlight(true);
            tabCtx->hasQueuedQuery.store(false, std::memory_order_release);
        }

        Log(L"[NAV] Live re-query in Everything search folder (Q#%llu, tab=%p, seq=%u, query='%ls')",
            static_cast<unsigned long long>(qid), hTab, req.seq, q.c_str());
        spInternal->UpdateSession(session, req.seq);
        if (spView) {
            spView->Refresh();
        }
        return S_OK;
    }

    if (tabCtx) {
        if (tabCtx->IsNavigatingActive()) {
            // Preserve typed characters arriving during BrowseObject and ignore empty resets
            if (!q.empty()) {
                tabCtx->SetPendingQuery(q);
                tabCtx->hasQueuedQuery.store(true, std::memory_order_release);
                tabCtx->coalescedCount.fetch_add(1, std::memory_order_relaxed);
            }
            return S_OK;
        }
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
                        session = std::move(contextSession);
                        uint32_t querySeq = 0;
                        {
                            std::lock_guard<std::mutex> lock(session->sessionMutex);
                            querySeq = session->querySeq;
                        }
                        spInternal->UpdateSession(session, querySeq);
                    }
                    const std::wstring pendingQuery = tabCtx->GetPendingQuery();
                    if (tabCtx->isSearching.load(std::memory_order_acquire) && !pendingQuery.empty()) {
                        const HRESULT hr = ::StringCchCopyW(pszBuffer, cchBuffer, pendingQuery.c_str());
                        bool shouldLog = false;
                        {
                            std::lock_guard<std::mutex> lock(tabCtx->ctxMutex);
                            if (tabCtx->lastLoggedSearchText != pendingQuery) {
                                tabCtx->lastLoggedSearchText = pendingQuery;
                                shouldLog = true;
                            }
                        }
                        if (shouldLog) {
                            Log(L"[HOOK] CDefView::GetSearchText intercepted from pending query: '%ls' (tab=%p, "
                                L"hr=0x%08X)",
                                pendingQuery.c_str(), hTab, hr);
                        }
                        return hr;
                    }
                }
            }
            if (session) {
                std::lock_guard<std::mutex> lock(session->sessionMutex);
                if (!session->query.empty()) {
                    return ::StringCchCopyW(pszBuffer, cchBuffer, session->query.c_str());
                }
            }
            return S_OK;
        }
    }

    // 2. Only intercept GetSearchText on a non-Everything view while navigating into Everything.
    // Once navigation is over and we are in a normal folder, clear active search flags (preserving
    // the history session for Back navigation) so the query never leaks into the tab title.
    auto tabIdentity = GetTabIdentityFromDefView(pThis);
    const HWND hTab = GetTabHwndFromDefView(pThis);
    if (tabIdentity || hTab) {
        auto tabCtx = TabContextManager::Instance().Find(tabIdentity.Get(), hTab);
        if (tabCtx) {
            if (tabCtx->IsNavigatingActive() && tabCtx->isSearching.load(std::memory_order_acquire)) {
                const std::wstring pendingQuery = tabCtx->GetPendingQuery();
                if (!pendingQuery.empty()) {
                    return ::StringCchCopyW(pszBuffer, cchBuffer, pendingQuery.c_str());
                }
            } else if (spFolderView && tabCtx->isSearching.load(std::memory_order_acquire)) {
                Log(L"[SESSION] Non-Everything view active after search exit; clearing active tab search state "
                    L"(preserving history, tab=%p)",
                    hTab);
                tabCtx->ClearSearch(true);
            }
        }
    }

    // 3. Delegate to native shell32 implementation for non-Everything views
    if (pOriginalGetSearchText) {
        return pOriginalGetSearchText(pThis, pszBuffer, cchBuffer);
    }
    return S_OK;
}

static void TryHookFileExplorerExtensions(HMODULE hMod, bool applyNow);
static void TryHookExplorerFrameSearchBox(HMODULE hMod, bool applyNow);
static void TryHookWindowsUiFileExplorer(HMODULE hMod, bool applyNow);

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
    if (tabCtx) {
        tabCtx->uiThreadId.store(::GetCurrentThreadId(), std::memory_order_release);
    }
    TryHookFileExplorerExtensions(nullptr, true);
    TryHookExplorerFrameSearchBox(nullptr, true);
    TryHookWindowsUiFileExplorer(nullptr, true);
    Log(L"[HOOK] CDefView::_SearchOnTextFilter triggered (tab=%p)", hTab);

    // Query captured solely from CDefView::_SetTextFilter (never call GetSearchText on CDefView*)
    const std::wstring query = tabCtx ? tabCtx->GetPendingQuery() : L"";
    Log(L"[HOOK] Resolved search query (tab=%p): '%ls'", hTab, query.c_str());

    ComPtr<IShellBrowser> spBrowser = GetShellBrowserFromDefView(pThis);

    if (query.empty()) {
        if (!tabCtx || !tabCtx->isSearching.load(std::memory_order_acquire)) {
            return pOriginalSearchOnTextFilter ? pOriginalSearchOnTextFilter(pThis) : S_OK;
        }
        if (tabCtx->IsNavigatingActive() || !IsDefViewActive(spBrowser.Get(), pThis)) {
            Log(L"[HOOK] Empty search ignored during navigation or inactive view (pid=%lu, tab=%p)",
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
    PIDLIST_ABSOLUTE basePidlClone = nullptr;
    const bool gotFolder =
        GetFolderFromDefView(pThis, folderPath, folderDisplayName, &isGlobalVirtual, &basePidlClone);
    Log(L"[DIAG] Source folder resolved (got=%d, path='%ls', display='%ls', globalVirtual=%d, ipcClass='%ls')",
        gotFolder ? 1 : 0, folderPath.c_str(), folderDisplayName.c_str(), isGlobalVirtual ? 1 : 0, ipcClass.c_str());
    if (tabCtx) {
        if (gotFolder) {
            tabCtx->SetBaseFolder(folderPath, folderDisplayName, isGlobalVirtual, basePidlClone);
            basePidlClone = nullptr;
        } else {
            ComPtr<IShellView> spCurView;
            ComPtr<IFolderView> spCurFolderView;
            GetShellViewAndFolder(pThis, spBrowser.Get(), spCurView, spCurFolderView);
            if (!spCurFolderView || !GetEverythingFolderFromFolderView(spCurFolderView.Get())) {
                tabCtx->SetBaseFolder(L"", L"", false, nullptr);
            }
        }
    }
    if (basePidlClone) {
        ::CoTaskMemFree(basePidlClone);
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

    const uint64_t qid = tabCtx ? tabCtx->AllocateQueryId() : ++g_queryIdCounter;
    const uint32_t coalesced = tabCtx ? tabCtx->coalescedCount.exchange(0, std::memory_order_acq_rel) : 0;
    const ULONGLONG typedTick =
        tabCtx ? tabCtx->lastActivityTick.load(std::memory_order_acquire) : ::GetTickCount64();
    if (g_settings.searchScope != SearchScope::Global && !folder.empty()) {
        WarnIfScopePotentiallyUnindexed(folder, qid);
    }

    esx::QueryRequest req;
    auto session = BuildSearchSession(query, folder, displayName, req, qid, hTab, typedTick, coalesced);
    {
        std::lock_guard<std::mutex> lock(session->sessionMutex);
        Log(L"[DIAG] Search session built (Q#%llu, seq=%u, query='%ls', effective='%ls', scope='%ls')",
            static_cast<unsigned long long>(qid), req.seq, query.c_str(), session->effectiveQuery.c_str(),
            folder.c_str());
    }

    if (tabCtx) {
        tabCtx->SetActiveRequest(req);
        tabCtx->SetSession(session);
        tabCtx->isSearching.store(true, std::memory_order_release);
        tabCtx->SetQueryInFlight(true);
        tabCtx->hasQueuedQuery.store(false, std::memory_order_release);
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
            Log(L"[NAV] Already in Everything search folder, refreshing active view (Q#%llu, tab=%p, seq=%u, "
                L"query='%ls')",
                static_cast<unsigned long long>(qid), hTab, req.seq, query.c_str());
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
            const uint64_t historyKey = tabCtx ? tabCtx->BeginHistoryNavigation(session) : ++g_historyKeyCounter;
            PIDLIST_RELATIVE pidlScope = CreateScopePidl(scopeLabel, historyKey);
            PIDLIST_ABSOLUTE pidlTarget =
                pidlScope ? ::ILCombine(pidlRoot, reinterpret_cast<PCUIDLIST_RELATIVE>(pidlScope)) : nullptr;
            if (pidlScope) {
                ::CoTaskMemFree(pidlScope);
            }
            if (pidlTarget) {
                ::CoTaskMemFree(pidlRoot);
                pidlRoot = pidlTarget;
            }
            if (tabCtx) {
                tabCtx->SetNavigating(true);
                tabCtx->expectPostNavEmptyFilter.store(true, std::memory_order_release);
                tabCtx->ArmSearchBoxClearBlock();
                // Snapshot the currently focused search box control so we can keep focus in it across BrowseObject
                HWND hCurFocus = ::GetFocus();
                HWND hRoot = (hTab && ::IsWindow(hTab)) ? ::GetAncestor(hTab, GA_ROOT) : nullptr;
                if (hCurFocus && hRoot && ::GetAncestor(hCurFocus, GA_ROOT) == hRoot) {
                    tabCtx->savedSearchFocusHwnd.store(hCurFocus, std::memory_order_release);
                    tabCtx->restoreSearchFocusPending.store(true, std::memory_order_release);
                } else {
                    tabCtx->savedSearchFocusHwnd.store(nullptr, std::memory_order_release);
                    tabCtx->restoreSearchFocusPending.store(false, std::memory_order_release);
                }
            }
            PublishNavPending(tabIdentity.Get(), hTab, session);
            constexpr UINT kNavFlags =
                SBSP_SAMEBROWSER | SBSP_ABSOLUTE | SBSP_KEEPWORDWHEELTEXT | SBSP_ACTIVATE_NOFOCUS;
            const HRESULT hrNav = spBrowser->BrowseObject(pidlRoot, kNavFlags);
            ::CoTaskMemFree(pidlRoot);
            if (FAILED(hrNav)) {
                if (tabCtx) {
                    tabCtx->SetNavigating(false);
                    tabCtx->expectPostNavEmptyFilter.store(false, std::memory_order_release);
                    tabCtx->DisarmSearchBoxClearBlock();
                    tabCtx->savedSearchFocusHwnd.store(nullptr, std::memory_order_release);
                    tabCtx->restoreSearchFocusPending.store(false, std::memory_order_release);
                    tabCtx->SetQueryInFlight(false);
                }
                WarnOnce(g_warnedNavFailed, L"[NAV] BrowseObject failed (Q#%llu, hr=0x%08X)",
                         static_cast<unsigned long long>(qid), hrNav);
            } else if (tabCtx) {
                HWND hSavedFocus = tabCtx->savedSearchFocusHwnd.load(std::memory_order_acquire);
                HWND hRoot = (hTab && ::IsWindow(hTab)) ? ::GetAncestor(hTab, GA_ROOT) : nullptr;
                if (hSavedFocus && ::IsWindow(hSavedFocus) && hRoot && ::GetForegroundWindow() == hRoot &&
                    ::GetFocus() != hSavedFocus) {
                    ::SetFocus(hSavedFocus);
                }
            }
            Log(L"[NAV] BrowseObject executed with SBSP_KEEPWORDWHEELTEXT|SBSP_ACTIVATE_NOFOCUS (Q#%llu, tab=%p, "
                L"hr=0x%08X)",
                static_cast<unsigned long long>(qid), hTab, hrNav);
            return S_OK;
        } else {
            if (tabCtx) {
                tabCtx->SetQueryInFlight(false);
            }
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
    HANDLE doneEvent = nullptr;
};

static std::mutex g_runFromWindowThreadMutex;
static std::atomic<HWND> g_runFromWindowThreadExpectedHwnd{nullptr};
static std::atomic<RunFromWindowThreadParam*> g_runFromWindowThreadPending{nullptr};

static LRESULT CALLBACK RunFromWindowThreadHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const auto* pCwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        const UINT targetMsg = g_runFromWindowThreadMsg.load(std::memory_order_acquire);
        if (pCwp && targetMsg != 0 && pCwp->message == targetMsg &&
            pCwp->hwnd == g_runFromWindowThreadExpectedHwnd.load(std::memory_order_acquire)) {
            auto* param = g_runFromWindowThreadPending.exchange(nullptr, std::memory_order_acq_rel);
            if (param) {
                HANDLE doneEvent = param->doneEvent;
                if (!param->executed && param->fn) {
                    param->executed = true;
                    try {
                        (*param->fn)();
                    } catch (...) {
                        Wh_Log(L"[UNINIT] Exception in RunFromWindowThread callback");
                    }
                }
                if (doneEvent) {
                    ::SetEvent(doneEvent);
                }
            }
        }
    }
    return ::CallNextHookEx(nullptr, nCode, wParam, lParam);
}

static bool RunFromWindowThread(HWND hWnd, std::function<void()> fn, DWORD timeoutMs = 2000) {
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
    std::lock_guard<std::mutex> lock(g_runFromWindowThreadMutex);
    HANDLE doneEvent = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!doneEvent) {
        return false;
    }
    RunFromWindowThreadParam param{&fn, false, doneEvent};
    g_runFromWindowThreadExpectedHwnd.store(hWnd, std::memory_order_release);
    g_runFromWindowThreadPending.store(&param, std::memory_order_release);

    HHOOK hHook = ::SetWindowsHookExW(WH_CALLWNDPROC, RunFromWindowThreadHookProc, nullptr, dwThreadId);
    if (!hHook) {
        g_runFromWindowThreadPending.store(nullptr, std::memory_order_release);
        g_runFromWindowThreadExpectedHwnd.store(nullptr, std::memory_order_release);
        ::CloseHandle(doneEvent);
        return false;
    }
    DWORD_PTR sendRes = 0;
    ::SendMessageTimeoutW(hWnd, msg, 0, 0, SMTO_ABORTIFHUNG | SMTO_NORMAL, timeoutMs, &sendRes);
    if (!g_runFromWindowThreadPending.exchange(nullptr, std::memory_order_acq_rel)) {
        // The hook already claimed `param` and may still be executing `fn` on the UI thread;
        // wait until it signals `doneEvent` before destroying `param` / `fn`.
        ::WaitForSingleObject(doneEvent, INFINITE);
    }
    g_runFromWindowThreadExpectedHwnd.store(nullptr, std::memory_order_release);
    ::UnhookWindowsHookEx(hHook);
    ::CloseHandle(doneEvent);
    return param.executed;
}

static void NotifyShChangeRegistrationState(bool active) {
    const HWND hWnd = g_ipcControlWnd.load(std::memory_order_acquire);
    if (hWnd && ::IsWindow(hWnd)) {
        ::PostMessageW(hWnd, WM_EVERYTHING_UPDATE_SHCHANGE, active ? 1 : 0, 0);
    }
}

// ============================================================================
// FileExplorerExtensions.dll & ExplorerFrame.dll SearchBox Hooks
// Prevents Explorer from clearing search box text on BrowseObject and refills
// the search box when returning via Back navigation.
// ============================================================================

using PFN_SearchBoxIsSearchLocation = bool(THISCALL*)(void* pThis);
static PFN_SearchBoxIsSearchLocation pOriginalSearchBoxIsSearchLocation = nullptr;

using PFN_SearchBoxSetText = void(THISCALL*)(void* pThis, void* pHstring);
static PFN_SearchBoxSetText pOriginalSearchBoxSetText = nullptr;

using PFN_CSearchBoxSetSearchText = HRESULT(THISCALL*)(void* pThis, PCWSTR pszText, DWORD flags);
static PFN_CSearchBoxSetSearchText pOriginalCSearchBoxSetSearchText = nullptr;

using PFN_FileExplorerSearchControllerSetText = HRESULT(THISCALL*)(void* pThis, PCWSTR pszText, DWORD flags);
static PFN_FileExplorerSearchControllerSetText pOriginalFileExplorerSearchControllerSetText = nullptr;

using PFN_LoadLibraryExW = HMODULE(WINAPI*)(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags);
static PFN_LoadLibraryExW pOriginalLoadLibraryExW = nullptr;

using PFN_WindowsGetStringRawBuffer = PCWSTR(WINAPI*)(void* hstring, UINT32* length);
using PFN_WindowsCreateString = HRESULT(WINAPI*)(LPCWSTR sourceString, UINT32 length, void** string);
using PFN_WindowsDeleteString = HRESULT(WINAPI*)(void* string);
static PFN_WindowsGetStringRawBuffer g_pfnWindowsGetStringRawBuffer = nullptr;
static PFN_WindowsCreateString g_pfnWindowsCreateString = nullptr;
static PFN_WindowsDeleteString g_pfnWindowsDeleteString = nullptr;

static std::mutex g_lateHookMutex;
static std::atomic<HMODULE> g_hookedFeeModule{nullptr};
static std::atomic<HMODULE> g_hookedEfModule{nullptr};
static std::atomic<HMODULE> g_hookedWufeModule{nullptr};

static std::once_flag g_winRtStringApisOnce;

static void EnsureWinRtStringApisLoaded() {
    std::call_once(g_winRtStringApisOnce, []() {
        HMODULE hStrMod = ::GetModuleHandleW(L"api-ms-win-core-winrt-string-l1-1-0.dll");
        if (!hStrMod) {
            hStrMod = ::GetModuleHandleW(L"combase.dll");
        }
        if (!hStrMod) {
            return;
        }
        g_pfnWindowsGetStringRawBuffer = reinterpret_cast<PFN_WindowsGetStringRawBuffer>(
            ::GetProcAddress(hStrMod, "WindowsGetStringRawBuffer"));
        g_pfnWindowsCreateString =
            reinterpret_cast<PFN_WindowsCreateString>(::GetProcAddress(hStrMod, "WindowsCreateString"));
        g_pfnWindowsDeleteString =
            reinterpret_cast<PFN_WindowsDeleteString>(::GetProcAddress(hStrMod, "WindowsDeleteString"));
    });
}

static bool IsWinRtHstringEmpty(void* pHstring) {
    if (!pHstring) {
        return true;
    }
    void* hstr = *reinterpret_cast<void* const*>(pHstring);
    if (!hstr) {
        return true;
    }
    EnsureWinRtStringApisLoaded();
    if (g_pfnWindowsGetStringRawBuffer) {
        UINT32 len = 0;
        const PCWSTR buf = g_pfnWindowsGetStringRawBuffer(hstr, &len);
        return len == 0 || !buf || buf[0] == L'\0';
    }
    return false;
}

static bool ApplyWinRtSearchBoxText(void* pSearchBoxVm, const std::wstring& text) {
    if (!pSearchBoxVm || !pOriginalSearchBoxSetText || text.empty()) {
        return false;
    }
    EnsureWinRtStringApisLoaded();
    if (!g_pfnWindowsCreateString || !g_pfnWindowsDeleteString) {
        return false;
    }
    void* hstr = nullptr;
    if (FAILED(g_pfnWindowsCreateString(text.c_str(), static_cast<UINT32>(text.size()), &hstr)) || !hstr) {
        return false;
    }
    pOriginalSearchBoxSetText(pSearchBoxVm, &hstr);
    g_pfnWindowsDeleteString(hstr);
    return true;
}

static bool THISCALL Hook_SearchBoxIsSearchLocation(void* pThis) {
    if (!g_unloading.load(std::memory_order_acquire)) {
        const DWORD tid = ::GetCurrentThreadId();
        std::wstring restoreQuery;
        if (TabContextManager::Instance().ConsumeUiThreadSearchBoxRestoreText(tid, restoreQuery)) {
            if (ApplyWinRtSearchBoxText(pThis, restoreQuery)) {
                Log(L"[UI] Restored FileExplorerExtensions SearchText('%ls') after Back navigation (TID=%lu)",
                    restoreQuery.c_str(), tid);
            }
        }
        std::wstring activeQuery;
        bool tabSwitched = false;
        bool consumeBoxClear = false;
        TabContextManager::Instance().ObserveUiThreadActiveTab(tid, nullptr, false, activeQuery, tabSwitched,
                                                               consumeBoxClear);
        if (TabContextManager::Instance().IsUiThreadSearching(tid)) {
            return true;
        }
    }
    return pOriginalSearchBoxIsSearchLocation ? pOriginalSearchBoxIsSearchLocation(pThis) : false;
}

static void THISCALL Hook_SearchBoxSetText(void* pThis, void* pHstring) {
    if (!g_unloading.load(std::memory_order_acquire) && IsWinRtHstringEmpty(pHstring)) {
        const DWORD tid = ::GetCurrentThreadId();
        std::wstring restoreQuery;
        if (TabContextManager::Instance().ConsumeUiThreadSearchBoxRestoreText(tid, restoreQuery)) {
            if (ApplyWinRtSearchBoxText(pThis, restoreQuery)) {
                Log(L"[UI] Refilled FileExplorerExtensions SearchText('%ls') on Back navigation (TID=%lu)",
                    restoreQuery.c_str(), tid);
                return;
            }
        }
        HWND hNavTab = nullptr;
        HWND hSavedFocus = nullptr;
        if (TabContextManager::Instance().ConsumeUiThreadSearchBoxClearBlock(tid, SearchBoxClearSource::SearchBoxVm,
                                                                             &hNavTab, &hSavedFocus)) {
            if (hSavedFocus && ::IsWindow(hSavedFocus) && hNavTab && IsActiveShellTab(hNavTab)) {
                const HWND hRoot = ::GetAncestor(hNavTab, GA_ROOT);
                if (hRoot && ::GetForegroundWindow() == hRoot && ::GetFocus() != hSavedFocus) {
                    ::SetFocus(hSavedFocus);
                    Log(L"[FOCUS] Restored search box focus immediately after BrowseObject (tab=%p, focus=%p)",
                        hNavTab, static_cast<void*>(hSavedFocus));
                }
            }
            Log(L"[UI] Blocked programmatic FileExplorerExtensions SearchText('') during navigation (TID=%lu)", tid);
            return;
        }
        std::wstring activeQuery;
        bool tabSwitched = false;
        bool consumeBoxClear = false;
        TabContextManager::Instance().ObserveUiThreadActiveTab(tid, nullptr, true, activeQuery, tabSwitched,
                                                               consumeBoxClear);
        if ((tabSwitched || consumeBoxClear) && !activeQuery.empty()) {
            if (ApplyWinRtSearchBoxText(pThis, activeQuery)) {
                Log(L"[UI] Blocked tab-switch SearchText('') and kept '%ls' (TID=%lu)", activeQuery.c_str(), tid);
                return;
            }
        }
        TabContextManager::Instance().DisarmUiThreadSearchBoxClearBlock(tid);
    }
    if (pOriginalSearchBoxSetText) {
        pOriginalSearchBoxSetText(pThis, pHstring);
    }
}

static HRESULT THISCALL Hook_CSearchBoxSetSearchText(void* pThis, PCWSTR pszText, DWORD flags) {
    if (!g_unloading.load(std::memory_order_acquire) && (!pszText || pszText[0] == L'\0')) {
        const DWORD tid = ::GetCurrentThreadId();
        std::wstring restoreQuery;
        if (TabContextManager::Instance().ConsumeUiThreadSearchBoxRestoreText(tid, restoreQuery)) {
            Log(L"[UI] Refilled CSearchBox::SetSearchText('%ls') on Back navigation (TID=%lu)", restoreQuery.c_str(),
                tid);
            return pOriginalCSearchBoxSetSearchText
                       ? pOriginalCSearchBoxSetSearchText(pThis, restoreQuery.c_str(), flags)
                       : S_OK;
        }
        if (TabContextManager::Instance().ConsumeUiThreadSearchBoxClearBlock(tid,
                                                                             SearchBoxClearSource::ExplorerFrame)) {
            Log(L"[UI] Blocked programmatic CSearchBox::SetSearchText('') during navigation (TID=%lu)", tid);
            return S_OK;
        }
        std::wstring activeQuery;
        bool tabSwitched = false;
        bool consumeBoxClear = false;
        TabContextManager::Instance().ObserveUiThreadActiveTab(tid, nullptr, true, activeQuery, tabSwitched,
                                                               consumeBoxClear);
        if ((tabSwitched || consumeBoxClear) && !activeQuery.empty()) {
            Log(L"[UI] Refilled CSearchBox::SetSearchText('%ls') on tab switch (TID=%lu)", activeQuery.c_str(), tid);
            return pOriginalCSearchBoxSetSearchText
                       ? pOriginalCSearchBoxSetSearchText(pThis, activeQuery.c_str(), flags)
                       : S_OK;
        }
        TabContextManager::Instance().DisarmUiThreadSearchBoxClearBlock(tid);
    }
    return pOriginalCSearchBoxSetSearchText ? pOriginalCSearchBoxSetSearchText(pThis, pszText, flags) : S_OK;
}

static void TryHookFileExplorerExtensions(HMODULE hMod, bool applyNow) {
    if (g_unloading.load(std::memory_order_acquire)) {
        return;
    }
    if (!hMod) {
        if (g_hookedFeeModule.load(std::memory_order_acquire) != nullptr) {
            return;
        }
        hMod = ::GetModuleHandleW(L"FileExplorerExtensions.dll");
        if (!hMod) {
            return;
        }
    }
    if (g_hookedFeeModule.load(std::memory_order_acquire) == hMod) {
        return;
    }
    std::lock_guard<std::mutex> lock(g_lateHookMutex);
    if (g_unloading.load(std::memory_order_acquire) || g_hookedFeeModule.load(std::memory_order_acquire) == hMod) {
        return;
    }
    WindhawkUtils::SYMBOL_HOOK fileExplorerExtensionsDllHooks[] = {
        {
            {
                LR"(private: bool __cdecl winrt::FileExplorerExtensions::implementation::SearchBoxControlVM::IsSearchLocation(void))",
            },
            reinterpret_cast<void**>(&pOriginalSearchBoxIsSearchLocation),
            reinterpret_cast<void*>(Hook_SearchBoxIsSearchLocation),
            true,
        },
        {
            {
                LR"(public: void __cdecl winrt::FileExplorerExtensions::implementation::SearchBoxControlVM::SearchText(struct winrt::hstring const &))",
            },
            reinterpret_cast<void**>(&pOriginalSearchBoxSetText),
            reinterpret_cast<void*>(Hook_SearchBoxSetText),
            true,
        },
    };
    WindhawkUtils::HookSymbols(hMod, fileExplorerExtensionsDllHooks, ARRAYSIZE(fileExplorerExtensionsDllHooks));
    if (applyNow) {
        Wh_ApplyHookOperations();
    }
    g_hookedFeeModule.store(hMod, std::memory_order_release);
    Log(L"[INIT] FileExplorerExtensions hooks (IsSearchLocation=%d, SearchText=%d, lazy=%d)",
        pOriginalSearchBoxIsSearchLocation != nullptr ? 1 : 0, pOriginalSearchBoxSetText != nullptr ? 1 : 0,
        applyNow ? 1 : 0);
}

static void TryHookExplorerFrameSearchBox(HMODULE hMod, bool applyNow) {
    if (g_unloading.load(std::memory_order_acquire)) {
        return;
    }
    if (!hMod) {
        if (g_hookedEfModule.load(std::memory_order_acquire) != nullptr) {
            return;
        }
        hMod = ::GetModuleHandleW(L"ExplorerFrame.dll");
        if (!hMod) {
            return;
        }
    }
    if (g_hookedEfModule.load(std::memory_order_acquire) == hMod) {
        return;
    }
    std::lock_guard<std::mutex> lock(g_lateHookMutex);
    if (g_unloading.load(std::memory_order_acquire) || g_hookedEfModule.load(std::memory_order_acquire) == hMod) {
        return;
    }
    WindhawkUtils::SYMBOL_HOOK explorerFrameDllHooks[] = {
        {
            {
                LR"(public: virtual long __cdecl CSearchBox::SetSearchText(unsigned short const *,enum tagSBSST_FLAGS))",
            },
            reinterpret_cast<void**>(&pOriginalCSearchBoxSetSearchText),
            reinterpret_cast<void*>(Hook_CSearchBoxSetSearchText),
            true,
        },
    };
    WindhawkUtils::HookSymbols(hMod, explorerFrameDllHooks, ARRAYSIZE(explorerFrameDllHooks));
    if (applyNow) {
        Wh_ApplyHookOperations();
    }
    g_hookedEfModule.store(hMod, std::memory_order_release);
    Log(L"[INIT] ExplorerFrame hooks (CSearchBox::SetSearchText=%d, lazy=%d)",
        pOriginalCSearchBoxSetSearchText != nullptr ? 1 : 0, applyNow ? 1 : 0);
}

static HRESULT THISCALL Hook_FileExplorerSearchControllerSetText(void* pThis, PCWSTR pszText, DWORD flags) {
    if (!g_unloading.load(std::memory_order_acquire) && (!pszText || pszText[0] == L'\0')) {
        const DWORD tid = ::GetCurrentThreadId();
        std::wstring restoreQuery;
        if (TabContextManager::Instance().ConsumeUiThreadSearchBoxRestoreText(tid, restoreQuery)) {
            Log(L"[UI] Refilled FileExplorerSearchController::SetText('%ls') on Back navigation (TID=%lu)",
                restoreQuery.c_str(), tid);
            return pOriginalFileExplorerSearchControllerSetText
                       ? pOriginalFileExplorerSearchControllerSetText(pThis, restoreQuery.c_str(), flags)
                       : S_OK;
        }
        HWND hNavTab = nullptr;
        HWND hSavedFocus = nullptr;
        if (TabContextManager::Instance().ConsumeUiThreadSearchBoxClearBlock(
                tid, SearchBoxClearSource::SearchController, &hNavTab, &hSavedFocus)) {
            if (hSavedFocus && ::IsWindow(hSavedFocus) && hNavTab && IsActiveShellTab(hNavTab)) {
                const HWND hRoot = ::GetAncestor(hNavTab, GA_ROOT);
                if (hRoot && ::GetForegroundWindow() == hRoot && ::GetFocus() != hSavedFocus) {
                    ::SetFocus(hSavedFocus);
                    Log(L"[FOCUS] Restored search box focus in FileExplorerSearchController::SetText (tab=%p, "
                        L"focus=%p)",
                        hNavTab, static_cast<void*>(hSavedFocus));
                }
            }
            Log(L"[UI] Blocked programmatic FileExplorerSearchController::SetText('', flags=%lu) during navigation "
                L"(TID=%lu)",
                flags, tid);
            return S_OK;
        }
        std::wstring activeQuery;
        bool tabSwitched = false;
        bool consumeBoxClear = false;
        TabContextManager::Instance().ObserveUiThreadActiveTab(tid, nullptr, true, activeQuery, tabSwitched,
                                                               consumeBoxClear);
        if ((tabSwitched || consumeBoxClear) && !activeQuery.empty()) {
            const HRESULT hrRefill =
                pOriginalFileExplorerSearchControllerSetText
                    ? pOriginalFileExplorerSearchControllerSetText(pThis, activeQuery.c_str(), flags)
                    : S_OK;
            Log(L"[UI] Refilled FileExplorerSearchController::SetText('%ls') on tab switch (hr=0x%08X, TID=%lu)",
                activeQuery.c_str(), hrRefill, tid);
            return hrRefill;
        }
        TabContextManager::Instance().DisarmUiThreadSearchBoxClearBlock(tid);
        Log(L"[UI] Allowed FileExplorerSearchController::SetText('', flags=%lu, tabSwitched=%d, activeQuery='%ls', "
            L"TID=%lu)",
            flags, tabSwitched ? 1 : 0, activeQuery.c_str(), tid);
    }
    return pOriginalFileExplorerSearchControllerSetText
               ? pOriginalFileExplorerSearchControllerSetText(pThis, pszText, flags)
               : S_OK;
}

static void TryHookWindowsUiFileExplorer(HMODULE hMod, bool applyNow) {
    if (g_unloading.load(std::memory_order_acquire)) {
        return;
    }
    if (!hMod) {
        if (g_hookedWufeModule.load(std::memory_order_acquire) != nullptr) {
            return;
        }
        hMod = ::GetModuleHandleW(L"Windows.UI.FileExplorer.dll");
        if (!hMod) {
            return;
        }
    }
    if (g_hookedWufeModule.load(std::memory_order_acquire) == hMod) {
        return;
    }
    std::lock_guard<std::mutex> lock(g_lateHookMutex);
    if (g_unloading.load(std::memory_order_acquire) || g_hookedWufeModule.load(std::memory_order_acquire) == hMod) {
        return;
    }
    // Windows.UI.FileExplorer.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {
                LR"(public: virtual long __cdecl winrt::WindowsUdk::UI::Shell::implementation::FileExplorerSearchController::SetText(unsigned short const *,enum SSCTEXTFLAGS))",
            },
            reinterpret_cast<void**>(&pOriginalFileExplorerSearchControllerSetText),
            reinterpret_cast<void*>(Hook_FileExplorerSearchControllerSetText),
            true,
        },
    };
    WindhawkUtils::HookSymbols(hMod, hooks, ARRAYSIZE(hooks));
    if (applyNow) {
        Wh_ApplyHookOperations();
    }
    g_hookedWufeModule.store(hMod, std::memory_order_release);
    Log(L"[INIT] Windows.UI.FileExplorer hooks (FileExplorerSearchController::SetText=%d, lazy=%d)",
        pOriginalFileExplorerSearchControllerSetText != nullptr ? 1 : 0, applyNow ? 1 : 0);
}

static HMODULE WINAPI Hook_LoadLibraryExW(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    HMODULE hMod = pOriginalLoadLibraryExW ? pOriginalLoadLibraryExW(lpLibFileName, hFile, dwFlags) : nullptr;
    if (!hMod || !lpLibFileName || g_unloading.load(std::memory_order_acquire)) {
        return hMod;
    }
    constexpr DWORD kDatafileFlags =
        LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE;
    if ((dwFlags & kDatafileFlags) != 0) {
        return hMod;
    }
    thread_local bool s_inLoadLibHook = false;
    if (s_inLoadLibHook) {
        return hMod;
    }
    const wchar_t* fileName = lpLibFileName;
    for (const wchar_t* p = lpLibFileName; *p != L'\0'; ++p) {
        if (*p == L'\\' || *p == L'/') {
            fileName = p + 1;
        }
    }
    if (_wcsicmp(fileName, L"FileExplorerExtensions.dll") == 0 ||
        _wcsicmp(fileName, L"FileExplorerExtensions") == 0) {
        s_inLoadLibHook = true;
        TryHookFileExplorerExtensions(hMod, true);
        s_inLoadLibHook = false;
    } else if (_wcsicmp(fileName, L"ExplorerFrame.dll") == 0 ||
               _wcsicmp(fileName, L"ExplorerFrame") == 0) {
        s_inLoadLibHook = true;
        TryHookExplorerFrameSearchBox(hMod, true);
        s_inLoadLibHook = false;
    } else if (_wcsicmp(fileName, L"Windows.UI.FileExplorer.dll") == 0 ||
               _wcsicmp(fileName, L"Windows.UI.FileExplorer") == 0) {
        s_inLoadLibHook = true;
        TryHookWindowsUiFileExplorer(hMod, true);
        s_inLoadLibHook = false;
    }
    return hMod;
}

static void ProcessPendingLateReplyRefresh() {
    if (g_unloading.load()) {
        return;
    }
    std::vector<HWND> tabsToRefresh;
    {
        std::lock_guard<std::mutex> lock(g_lateRefreshMutex);
        tabsToRefresh.swap(g_lateRefreshTabs);
    }
    if (tabsToRefresh.empty()) {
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
    for (HWND targetTab : tabsToRefresh) {
        if (g_unloading.load() || !targetTab || !::IsWindow(targetTab)) {
            continue;
        }
        for (const auto& folder : liveFolders) {
            if (folder->GetTabHwnd() == targetTab) {
                RunFromWindowThread(
                    targetTab,
                    [&folder]() {
                        ComPtr<IShellBrowser> spBrowser;
                        if (folder->GetSiteBrowser(&spBrowser) && spBrowser) {
                            ComPtr<IShellView> spView;
                            if (SUCCEEDED(spBrowser->QueryActiveShellView(&spView)) && spView) {
                                spView->Refresh();
                            }
                        }
                    },
                    5000);
                break;
            }
        }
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

static ULONGLONG ComputeAutoRefreshCooldownMs(DWORD totAvailable) {
    if (totAvailable > 10000) {
        return 15000ULL;
    }
    if (totAvailable > 1000) {
        return 5000ULL;
    }
    return 1500ULL;
}

static DWORD ComputeNextAutoRefreshWaitMs() {
    if (g_unloading.load()) {
        return INFINITE;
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
    const ULONGLONG now = ::GetTickCount64();
    ULONGLONG minWait = INFINITE;
    for (const auto& folder : liveFolders) {
        const HWND hTab = folder->GetTabHwnd();
        auto session = folder->GetSession();
        if (!session || !hTab || !::IsWindow(hTab)) {
            continue;
        }
        const bool tabActive = IsActiveShellTab(hTab);
        std::lock_guard<std::mutex> lock(session->sessionMutex);
        if (session->refreshDueTick == 0 || session->isCancelled.load(std::memory_order_acquire)) {
            continue;
        }
        if (!tabActive || !session->loaded || session->isFetchingBatch) {
            // Re-check periodically while a delayed refresh is pending on an inactive/fetching tab.
            if (1000ULL < minWait) {
                minWait = 1000ULL;
            }
            continue;
        }
        if (now >= session->refreshDueTick) {
            return 0;
        }
        const ULONGLONG rem = session->refreshDueTick - now;
        if (rem < minWait) {
            minWait = rem;
        }
    }
    if (minWait == INFINITE) {
        return INFINITE;
    }
    return static_cast<DWORD>(std::clamp<ULONGLONG>(minWait, 50ULL, 60000ULL));
}

static void ProcessPendingShChangeRefresh() {
    if (g_unloading.load()) {
        return;
    }

    std::vector<std::wstring> changedPaths;
    {
        std::lock_guard<std::mutex> lock(g_shChangePathsMutex);
        changedPaths.swap(g_shChangePaths);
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
    if (liveFolders.empty() || g_unloading.load()) {
        return;
    }

    const ULONGLONG refreshNow = ::GetTickCount64();
    for (const auto& folder : liveFolders) {
        if (g_unloading.load()) {
            break;
        }
        const HWND hTab = folder->GetTabHwnd();
        auto session = folder->GetSession();
        if (!session || !hTab || !::IsWindow(hTab)) {
            continue;
        }
        const bool tabActive = IsActiveShellTab(hTab);
        bool shouldRefresh = false;
        {
            std::lock_guard<std::mutex> lock(session->sessionMutex);
            if (!session->isCancelled.load(std::memory_order_acquire)) {
                const ULONGLONG cooldownMs = ComputeAutoRefreshCooldownMs(session->totAvailable);
                bool relevantChange = false;
                for (const auto& p : changedPaths) {
                    if (PathMatchesScope(p, session->folderScope) &&
                        PathAffectsShownResults(p, session->shownDirs, session->shownDirsOverflowed)) {
                        relevantChange = true;
                        break;
                    }
                }
                if (relevantChange) {
                    const ULONGLONG earliestDue =
                        (session->lastAutoRefreshTick == 0) ? refreshNow : (session->lastAutoRefreshTick + cooldownMs);
                    const ULONGLONG targetDue = (earliestDue > refreshNow) ? earliestDue : refreshNow;
                    if (session->refreshDueTick == 0 || targetDue < session->refreshDueTick) {
                        session->refreshDueTick = targetDue;
                    }
                }
                if (session->refreshDueTick != 0 && refreshNow >= session->refreshDueTick && session->loaded &&
                    !session->isFetchingBatch && tabActive) {
                    shouldRefresh = true;
                }
            }
        }
        if (shouldRefresh) {
            const bool ran = RunFromWindowThread(hTab, [&folder, session]() {
                {
                    std::lock_guard<std::mutex> lock(session->sessionMutex);
                    if (session->isCancelled.load(std::memory_order_acquire) || session->refreshDueTick == 0 ||
                        !session->loaded || session->isFetchingBatch) {
                        return;
                    }
                    session->refreshDueTick = 0;
                    session->lastAutoRefreshTick = ::GetTickCount64();
                    session->loaded = false;
                    session->baseOffset = 0;
                    std::set<std::wstring>().swap(session->shownDirs);
                    session->shownDirsOverflowed = false;
                    std::deque<esx::QueryResultItem>().swap(session->items);
                }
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
            if (!ran) {
                // UI thread is busy or hung: back off 1s instead of spinning immediately.
                std::lock_guard<std::mutex> lock(session->sessionMutex);
                if (session->refreshDueTick != 0) {
                    session->refreshDueTick = ::GetTickCount64() + 1000ULL;
                }
            }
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

static bool QueryEverythingIpcDword(HWND hEverything, WPARAM cmd, DWORD* outVal) {
    if (!hEverything || !::IsWindow(hEverything) || !outVal) {
        return false;
    }
    DWORD_PTR res = 0;
    if (::SendMessageTimeoutW(hEverything, WM_USER, cmd, 0, SMTO_ABORTIFHUNG, 50, &res) == 0) {
        return false;
    }
    *outVal = static_cast<DWORD>(res);
    return true;
}

static bool DetectEverythingInstallation(std::wstring* outRegVersion) {
    if (outRegVersion) {
        outRegVersion->clear();
    }
    struct RegProbe {
        HKEY root = nullptr;
        const wchar_t* subkey = nullptr;
        bool checkBothViews = false;
    };
    const RegProbe kProbes[] = {
        {HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Services\\Everything", false},
        {HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Services\\Everything (1.5a)", false},
        {HKEY_LOCAL_MACHINE, L"SOFTWARE\\voidtools\\Everything", true},
        {HKEY_LOCAL_MACHINE, L"SOFTWARE\\voidtools\\Everything 1.5a", true},
        {HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Everything", true},
        {HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Everything 1.5a", true},
        {HKEY_CURRENT_USER, L"SOFTWARE\\voidtools\\Everything", false},
        {HKEY_CURRENT_USER, L"SOFTWARE\\voidtools\\Everything 1.5a", false},
        {HKEY_CURRENT_USER, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Everything", false},
        {HKEY_CURRENT_USER, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Everything 1.5a", false},
    };
    bool found = false;
    for (const auto& probe : kProbes) {
        const REGSAM views[2] = {KEY_READ | KEY_WOW64_64KEY, KEY_READ | KEY_WOW64_32KEY};
        const int viewCount = probe.checkBothViews ? 2 : 1;
        for (int i = 0; i < viewCount; ++i) {
            HKEY hKey = nullptr;
            if (::RegOpenKeyExW(probe.root, probe.subkey, 0, views[i], &hKey) == ERROR_SUCCESS && hKey) {
                found = true;
                if (outRegVersion && outRegVersion->empty()) {
                    wchar_t verBuf[64]{};
                    DWORD verType = 0;
                    DWORD verBytes = sizeof(verBuf) - sizeof(wchar_t);
                    if (::RegQueryValueExW(hKey, L"DisplayVersion", nullptr, &verType,
                                           reinterpret_cast<BYTE*>(verBuf), &verBytes) == ERROR_SUCCESS &&
                        verType == REG_SZ && verBuf[0] != L'\0') {
                        *outRegVersion = verBuf;
                    }
                }
                ::RegCloseKey(hKey);
                if (!outRegVersion || !outRegVersion->empty()) {
                    return true;
                }
            }
        }
    }
    return found;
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
    std::wstring regVersion;
    const bool installed = (hEverything != nullptr) || DetectEverythingInstallation(&regVersion);
    const bool uipiBlocked = (hEverything != nullptr && !reachable && ipcErr == ERROR_ACCESS_DENIED);
    const bool dbLoaded = reachable ? IsEverythingDbLoaded(hEverything) : false;
    DWORD dbBusyVal = 0;
    DWORD adminVal = 0;
    DWORD verMajor = 0;
    DWORD verMinor = 0;
    DWORD verRev = 0;
    DWORD verBuild = 0;
    if (reachable) {
        if (QueryEverythingIpcDword(hEverything, EVERYTHING_IPC_IS_DB_BUSY, &dbBusyVal) &&
            QueryEverythingIpcDword(hEverything, EVERYTHING_IPC_IS_ADMIN, &adminVal) &&
            QueryEverythingIpcDword(hEverything, EVERYTHING_IPC_GET_MAJOR_VERSION, &verMajor) &&
            QueryEverythingIpcDword(hEverything, EVERYTHING_IPC_GET_MINOR_VERSION, &verMinor) &&
            QueryEverythingIpcDword(hEverything, EVERYTHING_IPC_GET_REVISION, &verRev)) {
            QueryEverythingIpcDword(hEverything, EVERYTHING_IPC_GET_BUILD_NUMBER, &verBuild);
        }
    }
    wchar_t verStr[64]{};
    if (reachable && (verMajor || verMinor || verRev || verBuild)) {
        ::StringCchPrintfW(verStr, ARRAYSIZE(verStr), L"%lu.%lu.%lu.%lu", verMajor, verMinor, verRev, verBuild);
    } else if (!regVersion.empty()) {
        ::StringCchCopyW(verStr, ARRAYSIZE(verStr), regVersion.c_str());
    } else {
        ::StringCchCopyW(verStr, ARRAYSIZE(verStr), L"unknown");
    }
    const std::wstring osVer = GetWindowsBuildString();

    // Tier 1 (always-on): concise startup/settings summary + targeted warnings for environmental blockers
    Wh_Log(L"[INIT] %ls env (os=%ls, explorerElevated=%d, everythingInstalled=%d, ipcFound=%d, class='%ls', "
           L"ver=%ls, reachable=%d, uipiBlocked=%d, everythingAdmin=%d, dbLoaded=%d, dbBusy=%d, "
           L"scope=%d, maxResults=%d, folders=%d, sysFiles=%d, hooks=fee:%d/ef:%d/wufe:%d)",
           phase, osVer.c_str(), elevated ? 1 : 0, installed ? 1 : 0, hEverything ? 1 : 0, ipcClass.c_str(), verStr,
           reachable ? 1 : 0, uipiBlocked ? 1 : 0, adminVal != 0 ? 1 : 0, dbLoaded ? 1 : 0, dbBusyVal != 0 ? 1 : 0,
           static_cast<int>(g_settings.searchScope), g_settings.maxResults, g_settings.includeFolders ? 1 : 0,
           g_settings.includeSystemFiles ? 1 : 0, pOriginalSearchBoxSetText != nullptr ? 1 : 0,
           pOriginalCSearchBoxSetSearchText != nullptr ? 1 : 0,
           pOriginalFileExplorerSearchControllerSetText != nullptr ? 1 : 0);

    if (!hEverything) {
        WarnOnce(g_warnedIpcNotFound,
                 L"[DIAG] %ls Everything IPC not found (installed=%d, explorerElevated=%d); searches will delegate "
                 L"to native Windows Search until Everything is running",
                 phase, installed ? 1 : 0, elevated ? 1 : 0);
    } else if (!reachable) {
        if (uipiBlocked) {
            WarnOnce(g_warnedUipiBlock,
                     L"[DIAG] %ls Everything IPC blocked by UIPI (ERROR_ACCESS_DENIED, pid=%lu, class='%ls', "
                     L"explorerElevated=%d); run Everything as standard user with Everything Service",
                     phase, everythingPid, ipcClass.c_str(), elevated ? 1 : 0);
        } else {
            WarnOnce(g_warnedIpcTimeout,
                     L"[DIAG] %ls Everything IPC unreachable (err=0x%08X, pid=%lu, class='%ls', explorerElevated=%d)",
                     phase, ipcErr, everythingPid, ipcClass.c_str(), elevated ? 1 : 0);
        }
    } else if (!dbLoaded) {
        WarnOnce(g_warnedDbLoading, L"[DIAG] %ls Everything database is currently indexing (pid=%lu, class='%ls')",
                 phase, everythingPid, ipcClass.c_str());
    }

    if (!g_settings.enableLogging) {
        return;
    }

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
    Log(L"[DIAG] %ls Everything IPC (hwnd=%p, pid=%lu, class='%ls', ver=%lu.%lu.%lu.%lu, reachable=%d, admin=%d, "
        L"dbLoaded=%d, dbBusy=%d, err=0x%08X)",
        phase, static_cast<void*>(hEverything), everythingPid, ipcClass.c_str(), verMajor, verMinor, verRev, verBuild,
        reachable ? 1 : 0, adminVal != 0 ? 1 : 0, dbLoaded ? 1 : 0, dbBusyVal != 0 ? 1 : 0, ipcErr);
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
            hMod = ::LoadLibraryExW(fallbackDll, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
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

    void* pShellExecuteExW = ResolveProcAddress(L"windows.storage.dll", L"shell32.dll", "ShellExecuteExW");
    if (pShellExecuteExW) {
        WindhawkUtils::SetFunctionHook(pShellExecuteExW, reinterpret_cast<void*>(Hook_ShellExecuteExW),
                                       reinterpret_cast<void**>(&pOriginalShellExecuteExW));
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
    if (HMODULE hKernelBase = ::GetModuleHandleW(L"kernelbase.dll")) {
        if (auto pLoadLibExW =
                reinterpret_cast<decltype(&LoadLibraryExW)>(::GetProcAddress(hKernelBase, "LoadLibraryExW"))) {
            WindhawkUtils::SetFunctionHook(pLoadLibExW, Hook_LoadLibraryExW, &pOriginalLoadLibraryExW);
        }
    }
    TryHookFileExplorerExtensions(nullptr, false);
    TryHookExplorerFrameSearchBox(nullptr, false);
    TryHookWindowsUiFileExplorer(nullptr, false);
    LogEnvironmentDiagnostics(L"Startup");

    Wh_Log(L"[INIT] Everything in File Explorer initialized successfully");
    return TRUE;
}

void Wh_ModBeforeUninit() {
    g_unloading.store(true);
    g_prefetchThreadRunning.store(false);
    WakeAllPendingIpcQueries();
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
        const bool navigatedAway = RunFromWindowThread(
            hTab,
            [&folder, hTab]() {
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
                    PIDLIST_ABSOLUTE pidlBase = nullptr;
                    auto tabIdentity = folder->GetTabIdentity();
                    auto tabCtx = TabContextManager::Instance().Find(tabIdentity.Get(), hTab);
                    if (tabCtx) {
                        std::wstring dummyDisplay;
                        tabCtx->SnapshotSearchContext(baseFolderPath, dummyDisplay);
                        pidlBase = tabCtx->CloneBaseFolderPidl();
                    }
                    if (pidlBase) {
                        hrNav = spBrowser->BrowseObject(pidlBase, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
                        ::CoTaskMemFree(pidlBase);
                    }
                    if (FAILED(hrNav) && !baseFolderPath.empty()) {
                        PIDLIST_ABSOLUTE pidlParsed = nullptr;
                        if (SUCCEEDED(::SHParseDisplayName(baseFolderPath.c_str(), nullptr, &pidlParsed, 0, nullptr)) &&
                            pidlParsed) {
                            hrNav = spBrowser->BrowseObject(pidlParsed, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
                            ::CoTaskMemFree(pidlParsed);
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
            },
            15000);
        if (!navigatedAway) {
            Wh_Log(L"[UNINIT] Skipped navigating tab %p away (UI thread busy or hung)", hTab);
        }
    }
    liveFolders.clear();
    for (HWND hTab : touchedTabs) {
        if (::IsWindow(hTab)) {
            ::SendMessageTimeoutW(hTab, WM_NULL, 0, 0, SMTO_ABORTIFHUNG, 5000, nullptr);
        }
    }
    const HWND hIpcWnd = g_ipcControlWnd.load(std::memory_order_acquire);
    if (hIpcWnd && ::IsWindow(hIpcWnd)) {
        ::SendMessageTimeoutW(hIpcWnd, WM_EVERYTHING_UPDATE_SHCHANGE, 0, 0, SMTO_ABORTIFHUNG, 2000, nullptr);
    }
}

void Wh_ModUninit() {
    Wh_Log(L"[UNINIT] Unloading Everything in File Explorer");
    g_unloading.store(true);
    g_prefetchThreadRunning.store(false);
    WakeAllPendingIpcQueries();
    if (g_hStopEvent) {
        ::SetEvent(g_hStopEvent);
    }

    // 1. Stop prefetch thread first (synchronized with EnsurePrefetchThreadInitialized)
    HANDLE hPrefetchThread = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_prefetchMutex);
        if (g_hPrefetchEvent) {
            ::SetEvent(g_hPrefetchEvent);
        }
        hPrefetchThread = g_hPrefetchThread;
        g_hPrefetchThread = nullptr;
    }
    if (hPrefetchThread) {
        ::WaitForSingleObject(hPrefetchThread, INFINITE);
        ::CloseHandle(hPrefetchThread);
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

    // 4. Stop IPC thread after all enumerations have exited (synchronized with EnsureIpcThreadInitialized)
    HANDLE hIpcThread = nullptr;
    HANDLE hIpcReady = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_ipcThreadMutex);
        hIpcThread = g_hIpcThread;
        g_hIpcThread = nullptr;
        hIpcReady = g_hIpcReadyEvent;
        g_hIpcReadyEvent = nullptr;
    }
    if (hIpcThread) {
        HWND hCtrl = g_ipcControlWnd.load(std::memory_order_acquire);
        if (hCtrl && ::IsWindow(hCtrl)) {
            ::PostMessageW(hCtrl, WM_CLOSE, 0, 0);
        } else if (g_dwIpcThreadId) {
            ::PostThreadMessageW(g_dwIpcThreadId, WM_QUIT, 0, 0);
        }
        g_dwIpcThreadId = 0;
        ::WaitForSingleObject(hIpcThread, INFINITE);
        ::CloseHandle(hIpcThread);
    }
    if (hIpcReady) {
        ::CloseHandle(hIpcReady);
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

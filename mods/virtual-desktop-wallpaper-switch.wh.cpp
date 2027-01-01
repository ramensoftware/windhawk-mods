// ==WindhawkMod==
// @id              virtual-desktop-wallpaper-switch
// @name            Virtual Desktop Wallpaper Switch
// @description     Set unique background wallpapers for each Windows 11 (24H2+) virtual desktop.
// @version         1.3.0
// @author          Dev-StudioCode
// @github          https://github.com/Dev-StudioCode
// @homepage        https://github.com/Dev-StudioCode/FluxDesk
// @include         windhawk.exe
// @compilerOptions -lole32 -lruntimeobject -lshlwapi -lshell32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Virtual Desktop Wallpaper Switch

Assigns, preloads, and coordinates distinct background wallpapers across virtual desktops on Windows 11 Version 24H2 and newer (Build 26100+).

![Distinct wallpapers per virtual desktop in Windows 11 Task View](https://raw.githubusercontent.com/Dev-StudioCode/FluxDesk/main/assets/virtual-desktops-preview.jpg)

### Key Features
* **Per-Desktop Wallpapers**: Assigns individual background images per virtual workspace from a folder or specific overrides.
* **Cycle & Refresh Hotkeys**: Optional global shortcuts to cycle only the active desktop's wallpaper through the folder or immediately re-shuffle and re-apply wallpapers across all desktops.
* **Touchpad & Fast-Switch Preloading**: Proactively pre-warms thumbnails (`IThumbnailCache`) and Windows OS standby file pages for all virtual desktops (ordered closest-first from the active desktop) after assignments, cycles, and switches so both 4-finger touchpad swipes and non-adjacent jumps render without cold decode stalls.
* **Persistent Wallpaper Backup**: Safely saves original desktop wallpaper paths to Windhawk mod storage before any assignment is applied, ensuring your original backgrounds can be restored even across Explorer restarts or reboots.
* **Isolated Tool Mod Design**: Runs as a dedicated background tool mod process (`windhawk.exe`) making COM calls to the Immersive Shell, guaranteeing Explorer stability with zero in-process hooks.

### System Changes and Persistence
* **What Windows Stores**: The mod assigns backgrounds using `IVirtualDesktopManagerInternal::SetDesktopWallpaper`. Windows persists per-desktop wallpapers in the user registry under `HKCU\Software\Microsoft\Windows\CurrentVersion\Explorer\VirtualDesktops\Desktops\{GUID}`.
* **Restoration on Exit**: When `restoreOriginalOnUnload` is enabled (default), unloading or disabling the mod restores your original desktop wallpapers from Windhawk storage and clears the saved backup entries. If disabled, the assigned wallpapers remain active in Windows settings and storage entries are cleared for a fresh baseline.
* **Position Sync & Cloned Overrides**: Assignments follow desktop positions when desktops are created, removed, or reordered. If a newly created unassigned desktop inherits an override wallpaper from the active desktop, the mod reverts it to the pre-mod baseline wallpaper (without creating a per-desktop backup for that new desktop).
* **Thumbnail Cache Pre-warming**: Calling `IThumbnailCache::GetThumbnail` (`WTS_EXTRACT`) stores thumbnails for virtual desktop wallpapers in Windows' local thumbnail cache (`%LocalAppData%\Microsoft\Windows\Explorer\thumbcache_*.db`). Windows manages and evicts this cache automatically, and cached entries persist after the mod is unloaded. The background pre-warm thread also performs low-I/O-priority sequential reads once per path per session/reload on assigned wallpaper files and matching `%AppData%\Microsoft\Windows\Themes\TranscodedWallpaperCache` entries to populate the OS standby cache.
* **Optional Global Hotkeys**: When `cycleWallpaperHotkey` or `refreshWallpapersHotkey` is configured, the mod registers the shortcut via Win32 `RegisterHotKey` on its background window while active and unregisters it on unload or settings reload. Both hotkeys default to empty (disabled). Manual per-desktop cycle picks follow desktop position and reset on settings reload, refresh hotkey, or mod restart. Parse or registration failures are logged cleanly via `Wh_Log`.

### Compatibility Note
* Designed specifically for Windows 11 Version 24H2 and newer (Build 26100+).
* If using **Wallpaper Engine**: Open Wallpaper Engine Settings -> General -> uncheck "Override wallpaper image" so Windows native per-desktop backgrounds remain active.

Source code, issue tracker & roadmap: [GitHub Repository](https://github.com/Dev-StudioCode/FluxDesk)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- wallpaperFolder: ""
  $name: Wallpaper Folder Path
  $description: 'Full path to a folder containing images to distribute across virtual desktops.'
- desktop1Wallpaper: ""
  $name: Desktop 1 Wallpaper (Optional)
  $description: 'Specific image path to assign to virtual desktop 1.'
- desktop2Wallpaper: ""
  $name: Desktop 2 Wallpaper (Optional)
  $description: 'Specific image path to assign to virtual desktop 2.'
- desktop3Wallpaper: ""
  $name: Desktop 3 Wallpaper (Optional)
  $description: 'Specific image path to assign to virtual desktop 3.'
- desktop4Wallpaper: ""
  $name: Desktop 4 Wallpaper (Optional)
  $description: 'Specific image path to assign to virtual desktop 4.'
- shuffle: true
  $name: Shuffle Folder Wallpapers
  $description: 'Randomize wallpaper assignments across desktops from the folder.'
- restoreOriginalOnUnload: true
  $name: Restore Original Wallpapers on Exit
  $description: 'Restore original desktop wallpapers when the mod is disabled or unloaded.'
- cycleWallpaperHotkey: ""
  $name: Cycle Active Desktop Wallpaper Hotkey
  $description: 'Optional global shortcut to switch the active virtual desktop to the next unused wallpaper in the folder (e.g. "Ctrl+Alt+N" or "Ctrl+Shift+Right"). Supports Ctrl, Alt, Shift, Win with A-Z, 0-9, F1-F24 (F13-F24 without modifier), Space, Tab, Enter, Esc, Left/Right/Up/Down, Home/End, PgUp/PgDn, or punctuation. Failures are written to the mod log. Leave empty to disable.'
- refreshWallpapersHotkey: ""
  $name: Refresh All Wallpapers Hotkey
  $description: 'Optional global shortcut to re-scan the folder, re-shuffle (if enabled), and re-apply wallpapers across all virtual desktops (e.g. "Ctrl+Alt+R"). Uses the same key syntax as the cycle hotkey. Failures are written to the mod log. Leave empty to disable.'
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <servprov.h>
#include <objectarray.h>
#include <shobjidl.h>
#include <shlobj.h>
#include <thumbcache.h>
#include <shlwapi.h>
#include <winstring.h>
#include <wrl/client.h>

#include <algorithm>
#include <atomic>
#include <cwctype>
#include <random>
#include <string>
#include <utility>
#include <vector>

// ---------------------------------------------------------------------------
// Shell COM Interface Declarations (Windows 11 24H2+ / Build 26100+)
// ---------------------------------------------------------------------------

EXTERN_C IMAGE_DOS_HEADER __ImageBase;

namespace {

constexpr CLSID CLSID_ImmersiveShell = {
    0xC2F03A33, 0x21F5, 0x47FA, {0xB4, 0xBB, 0x15, 0x63, 0x62, 0xA2, 0xF2, 0x39}};
constexpr CLSID CLSID_LocalThumbnailCacheVal = {
    0x50EF4544, 0xAC9F, 0x4A8E, {0xB2, 0x1B, 0x8A, 0x26, 0x18, 0x0D, 0xB1, 0x3F}};
constexpr GUID FOLDERID_RoamingAppDataVal = {
    0x3EB685DB, 0x65F9, 0x4CF6, {0xA0, 0x3A, 0xE3, 0xEF, 0x65, 0x72, 0x9F, 0x3D}};
constexpr GUID SID_VirtualDesktopManagerInternal = {
    0xC5E0CDCA, 0x7B6E, 0x41B2, {0x9F, 0xC4, 0xD9, 0x39, 0x75, 0xCC, 0x46, 0x7B}};
constexpr GUID SID_VirtualDesktopNotificationService = {
    0xA501FDEC, 0x4A09, 0x464C, {0xAE, 0x4E, 0x1B, 0x9C, 0x21, 0xB8, 0x49, 0x18}};

constexpr IID IID_IVirtualDesktop = {
    0x3F07F4BE, 0xB107, 0x441A, {0xAF, 0x0F, 0x39, 0xD8, 0x25, 0x29, 0x07, 0x2C}};
constexpr IID IID_IVirtualDesktopManagerInternal = {
    0x53F5CA0B, 0x158F, 0x4124, {0x90, 0x0C, 0x05, 0x71, 0x58, 0x06, 0x0B, 0x27}};
constexpr IID IID_IVirtualDesktopNotification = {
    0xB9E5E94D, 0x233E, 0x49AB, {0xAF, 0x5C, 0x2B, 0x45, 0x41, 0xC3, 0xAA, 0xDE}};
constexpr IID IID_IVirtualDesktopNotificationService = {
    0x0CD45E71, 0xD927, 0x4F15, {0x8B, 0x0A, 0x8F, 0xEF, 0x52, 0x53, 0x37, 0xBF}};

constexpr UINT WM_APP_RELOAD_SETTINGS = WM_APP + 101;
constexpr UINT WM_APP_DESKTOPS_CHANGED = WM_APP + 102;
constexpr UINT WM_APP_RECONNECT = WM_APP + 103;
constexpr UINT WM_APP_DESKTOP_SWITCHED = WM_APP + 104;

constexpr UINT_PTR TIMER_CONNECT = 1001;
constexpr UINT_PTR TIMER_APPLY_DEBOUNCE = 1002;
constexpr UINT_PTR TIMER_PREWARM = 1003;

constexpr int HOTKEY_ID_CYCLE_WALLPAPER = 1;
constexpr int HOTKEY_ID_REFRESH_WALLPAPERS = 2;

constexpr PCWSTR SYSTEM_DEFAULT_WALLPAPER_TAG = L"__SYSTEM_DEFAULT__";
constexpr PCWSTR BASELINE_WALLPAPER_KEY = L"__BASELINE_WALLPAPER__";

constexpr PCWSTR DESKTOP_SETTING_NAMES[4] = {
    L"desktop1Wallpaper",
    L"desktop2Wallpaper",
    L"desktop3Wallpaper",
    L"desktop4Wallpaper",
};

struct IApplicationView : IUnknown {};

struct IVirtualDesktop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE IsViewVisible(IApplicationView*, BOOL*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetId(GUID*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetName(HSTRING*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetWallpaperPath(HSTRING*) = 0;
    virtual HRESULT STDMETHODCALLTYPE IsRemote(BOOL*) = 0;
};

struct IVirtualDesktopManagerInternal : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetCount(UINT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveViewToDesktop(IApplicationView*, IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE CanViewMoveDesktops(IApplicationView*, BOOL*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetCurrentDesktop(IVirtualDesktop**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDesktops(IObjectArray**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAdjacentDesktop(IVirtualDesktop*, UINT, IVirtualDesktop**) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchDesktop(IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchDesktopAndMoveForegroundView(IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateDesktop(IVirtualDesktop**) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveDesktop(IVirtualDesktop*, UINT) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoveDesktop(IVirtualDesktop*, IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE FindDesktop(const GUID*, IVirtualDesktop**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDesktopSwitchIncludeExcludeViews(IVirtualDesktop*, IObjectArray**, IObjectArray**) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDesktopName(IVirtualDesktop*, HSTRING) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDesktopWallpaper(IVirtualDesktop*, HSTRING) = 0;
    virtual HRESULT STDMETHODCALLTYPE UpdateWallpaperPathForAllDesktops(HSTRING) = 0;
    virtual HRESULT STDMETHODCALLTYPE CopyDesktopState(IApplicationView*, IApplicationView*) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateRemoteDesktop(HSTRING, IVirtualDesktop**) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchRemoteDesktop(IVirtualDesktop*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchDesktopWithAnimation(IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetLastActiveDesktop(IVirtualDesktop**) = 0;
    virtual HRESULT STDMETHODCALLTYPE WaitForAnimationToComplete() = 0;
};

struct IVirtualDesktopNotification : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopCreated(IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyBegin(IVirtualDesktop*, IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyFailed(IVirtualDesktop*, IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyed(IVirtualDesktop*, IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopMoved(IVirtualDesktop*, INT64, INT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopNameChanged(IVirtualDesktop*, HSTRING) = 0;
    virtual HRESULT STDMETHODCALLTYPE ViewVirtualDesktopChanged(IApplicationView*) = 0;
    virtual HRESULT STDMETHODCALLTYPE CurrentVirtualDesktopChanged(IVirtualDesktop*, IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopWallpaperChanged(IVirtualDesktop*, HSTRING) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopSwitched(IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoteVirtualDesktopConnected(IVirtualDesktop*) = 0;
};

struct IVirtualDesktopNotificationService : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Register(IVirtualDesktopNotification*, DWORD*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Unregister(DWORD) = 0;
};

struct ScopedHString {
    HSTRING hstr = nullptr;
    ScopedHString(const std::wstring& str) {
        if (!str.empty()) {
            WindowsCreateString(str.c_str(), static_cast<UINT32>(str.length()), &hstr);
        }
    }
    ~ScopedHString() {
        if (hstr) {
            WindowsDeleteString(hstr);
        }
    }
    operator HSTRING() const { return hstr; }
};

inline bool IsDisconnectedHr(HRESULT hr) {
    return hr == RPC_E_DISCONNECTED ||
           hr == HRESULT_FROM_WIN32(RPC_S_SERVER_UNAVAILABLE) ||
           hr == HRESULT_FROM_WIN32(RPC_S_CALL_FAILED) ||
           hr == CO_E_OBJNOTCONNECTED;
}

// ---------------------------------------------------------------------------
// Mod Settings & State
// ---------------------------------------------------------------------------

struct Settings {
    std::wstring wallpaperFolder;
    std::wstring desktopOverrides[4];
    std::wstring cycleWallpaperHotkey;
    std::wstring refreshWallpapersHotkey;
    bool shuffle = true;
    bool restoreOriginalOnUnload = true;
} g_settings;

std::vector<std::wstring> g_folderWallpapers;
std::vector<std::wstring> g_effectiveFolderWallpapers;
std::vector<std::pair<UINT, std::wstring>> g_cycledWallpapers;
std::vector<std::wstring> g_seenDesktopGuids;
std::vector<std::wstring> g_warmedThumbnails;
std::vector<std::wstring> g_warmedTranscodedFiles;
std::vector<std::wstring> g_prewarmQueue;
std::vector<std::wstring> g_prewarmActiveTargets;
std::vector<UINT> g_prewarmReqWidths;

CRITICAL_SECTION g_prewarmCs{};
bool g_prewarmCsInit = false;
HANDLE g_hPrewarmThread = nullptr;
HANDLE g_hPrewarmEvent = nullptr;
std::atomic<bool> g_stopPrewarm{false};
std::atomic<bool> g_allDesktopsWarmed{false};

HANDLE g_hWorkerThread = nullptr;
HANDLE g_hWndReadyEvent = nullptr;
bool g_wndInitSuccess = false;
HWND g_hWndMsg = nullptr;
UINT g_msgTaskbarCreated = 0;

IServiceProvider* g_pServiceProvider = nullptr;
IVirtualDesktopManagerInternal* g_pDesktopManager = nullptr;
IVirtualDesktopNotificationService* g_pNotificationService = nullptr;
class NotificationSink* g_pSink = nullptr;
DWORD g_dwCookie = 0;

// ---------------------------------------------------------------------------
// Settings Loader
// ---------------------------------------------------------------------------

// Trims whitespace and surrounding quotes (e.g. from Explorer "Copy as path") and normalizes slashes.
std::wstring NormalizeInputPath(std::wstring path) {
    auto isTrimChar = [](wchar_t ch) {
        return ch == L' ' || ch == L'\t' || ch == L'\r' || ch == L'\n';
    };
    while (!path.empty() && isTrimChar(path.front())) path.erase(path.begin());
    while (!path.empty() && isTrimChar(path.back())) path.pop_back();
    while (!path.empty() && path.front() == L'"') path.erase(path.begin());
    while (!path.empty() && path.back() == L'"') path.pop_back();
    while (!path.empty() && isTrimChar(path.front())) path.erase(path.begin());
    while (!path.empty() && isTrimChar(path.back())) path.pop_back();
    std::replace(path.begin(), path.end(), L'/', L'\\');
    return path;
}

bool FileExists(const std::wstring& path) {
    if (path.empty()) return false;
    DWORD attrs = GetFileAttributesW(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES && !(attrs & FILE_ATTRIBUTE_DIRECTORY);
}

bool ContainsNoCase(const std::vector<std::wstring>& list, const std::wstring& path) {
    for (const auto& item : list) {
        if (_wcsicmp(item.c_str(), path.c_str()) == 0) {
            return true;
        }
    }
    return false;
}

bool IsStaticOverridePath(const std::wstring& path) {
    if (path.empty()) return false;
    for (const auto& ov : g_settings.desktopOverrides) {
        if (!ov.empty() && _wcsicmp(ov.c_str(), path.c_str()) == 0) {
            return true;
        }
    }
    return false;
}

void ClearPrewarmState() {
    g_allDesktopsWarmed.store(false);
    if (!g_prewarmCsInit) return;
    EnterCriticalSection(&g_prewarmCs);
    g_warmedThumbnails.clear();
    g_warmedTranscodedFiles.clear();
    g_prewarmQueue.clear();
    g_prewarmActiveTargets.clear();
    g_prewarmReqWidths.clear();
    LeaveCriticalSection(&g_prewarmCs);
}

bool IsPathInLockedCache(const std::vector<std::wstring>& cache, const std::wstring& path) {
    if (!g_prewarmCsInit) return false;
    EnterCriticalSection(&g_prewarmCs);
    const bool warmed = ContainsNoCase(cache, path);
    LeaveCriticalSection(&g_prewarmCs);
    return warmed;
}

void MarkPathInLockedCache(std::vector<std::wstring>& cache, const std::wstring& path) {
    if (!g_prewarmCsInit || path.empty()) return;
    EnterCriticalSection(&g_prewarmCs);
    if (!ContainsNoCase(cache, path)) {
        if (cache.size() >= 64) {
            cache.clear();
        }
        cache.push_back(path);
    }
    LeaveCriticalSection(&g_prewarmCs);
}

bool IsThumbnailWarmed(const std::wstring& path) {
    return IsPathInLockedCache(g_warmedThumbnails, path);
}

void MarkThumbnailWarmed(const std::wstring& path) {
    MarkPathInLockedCache(g_warmedThumbnails, path);
}

bool IsTranscodedFileWarmed(const std::wstring& path) {
    return IsPathInLockedCache(g_warmedTranscodedFiles, path);
}

void MarkTranscodedFileWarmed(const std::wstring& path) {
    MarkPathInLockedCache(g_warmedTranscodedFiles, path);
}

void LoadSettings() {
    g_settings.wallpaperFolder = NormalizeInputPath(
        WindhawkUtils::StringSetting(Wh_GetStringSetting(L"wallpaperFolder")).get());

    for (size_t i = 0; i < ARRAYSIZE(DESKTOP_SETTING_NAMES); i++) {
        std::wstring raw = NormalizeInputPath(
            WindhawkUtils::StringSetting(Wh_GetStringSetting(DESKTOP_SETTING_NAMES[i])).get());
        if (!raw.empty() && !FileExists(raw)) {
            Wh_Log(L"Ignoring missing or invalid wallpaper path for %s: %s",
                   DESKTOP_SETTING_NAMES[i], raw.c_str());
            g_settings.desktopOverrides[i].clear();
        } else {
            g_settings.desktopOverrides[i] = std::move(raw);
        }
    }

    g_settings.shuffle = Wh_GetIntSetting(L"shuffle") != 0;
    g_settings.restoreOriginalOnUnload = Wh_GetIntSetting(L"restoreOriginalOnUnload") != 0;
    g_settings.cycleWallpaperHotkey = WindhawkUtils::StringSetting(Wh_GetStringSetting(L"cycleWallpaperHotkey")).get();
    g_settings.refreshWallpapersHotkey = WindhawkUtils::StringSetting(Wh_GetStringSetting(L"refreshWallpapersHotkey")).get();

    g_folderWallpapers.clear();
    g_effectiveFolderWallpapers.clear();
    g_cycledWallpapers.clear();
    ClearPrewarmState();

    if (!g_settings.wallpaperFolder.empty()) {
        std::wstring searchPattern = g_settings.wallpaperFolder;
        if (searchPattern.back() != L'\\') {
            searchPattern += L'\\';
        }
        std::wstring basePath = searchPattern;
        searchPattern += L"*.*";

        WIN32_FIND_DATAW fd;
        HANDLE hFind = FindFirstFileW(searchPattern.c_str(), &fd);
        if (hFind != INVALID_HANDLE_VALUE) {
            do {
                if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                    LPCWSTR ext = PathFindExtensionW(fd.cFileName);
                    if (ext && (_wcsicmp(ext, L".jpg") == 0 ||
                                _wcsicmp(ext, L".jpeg") == 0 ||
                                _wcsicmp(ext, L".png") == 0 ||
                                _wcsicmp(ext, L".bmp") == 0 ||
                                _wcsicmp(ext, L".webp") == 0)) {
                        g_folderWallpapers.push_back(basePath + fd.cFileName);
                    }
                }
            } while (FindNextFileW(hFind, &fd));
            FindClose(hFind);
        }

        if (g_settings.shuffle && g_folderWallpapers.size() > 1) {
            std::random_device rd;
            std::mt19937 g(rd());
            std::shuffle(g_folderWallpapers.begin(), g_folderWallpapers.end(), g);
        }

        // Exclude paths already pinned via per-desktop overrides so folder desktops do not duplicate them.
        for (const auto& candidate : g_folderWallpapers) {
            if (!IsStaticOverridePath(candidate)) {
                g_effectiveFolderWallpapers.push_back(candidate);
            }
        }
        if (g_effectiveFolderWallpapers.empty() && !g_folderWallpapers.empty()) {
            g_effectiveFolderWallpapers = g_folderWallpapers;
        }
    }
}

// ---------------------------------------------------------------------------
// Wallpaper Helpers & Storage Management
// ---------------------------------------------------------------------------

std::wstring GetDesktopWallpaperPath(IVirtualDesktop* pDesktop) {
    HSTRING hPath = nullptr;
    std::wstring pathStr;
    if (SUCCEEDED(pDesktop->GetWallpaperPath(&hPath)) && hPath) {
        PCWSTR raw = WindowsGetStringRawBuffer(hPath, nullptr);
        if (raw) {
            pathStr = raw;
        }
        WindowsDeleteString(hPath);
    }
    return pathStr;
}

std::wstring GetStoredOriginal(PCWSTR guidStr) {
    std::wstring value(32768, L'\0');
    size_t len = Wh_GetStringValue(guidStr, value.data(), value.size());
    value.resize(len);
    return value;
}

HRESULT ApplyWallpaperPath(IVirtualDesktopManagerInternal* pMgr, IVirtualDesktop* pDesktop, const std::wstring& path) {
    // Empty string yields a null HSTRING, reverting the desktop to the system default.
    ScopedHString hPath(path);
    HRESULT hr = pMgr->SetDesktopWallpaper(pDesktop, hPath);
    if (FAILED(hr)) {
        Wh_Log(L"SetDesktopWallpaper failed (hr=0x%08X) for path: %s",
               hr, path.empty() ? L"<default>" : path.c_str());
    }
    return hr;
}

HRESULT RestoreDesktopFromBackup(IVirtualDesktopManagerInternal* pMgr, IVirtualDesktop* pDesktop, PCWSTR guidStr) {
    std::wstring orig = GetStoredOriginal(guidStr);
    if (orig.empty()) {
        return S_OK;
    }

    HRESULT hr = ApplyWallpaperPath(
        pMgr, pDesktop, orig == SYSTEM_DEFAULT_WALLPAPER_TAG ? std::wstring() : orig);
    if (SUCCEEDED(hr) || !IsDisconnectedHr(hr)) {
        Wh_DeleteValue(guidStr);
    }
    return hr;
}

bool HasAnyConfiguredWallpaper() {
    if (!g_effectiveFolderWallpapers.empty()) return true;
    for (const auto& ov : g_settings.desktopOverrides) {
        if (!ov.empty()) return true;
    }
    return false;
}

bool IsCycledWallpaperPath(const std::wstring& path) {
    for (const auto& cycled : g_cycledWallpapers) {
        if (!cycled.second.empty() && _wcsicmp(cycled.second.c_str(), path.c_str()) == 0) {
            return true;
        }
    }
    return false;
}

std::wstring GetTargetWallpaperForDesktop(UINT index, size_t& folderCursor) {
    const bool hasOverride = (index < ARRAYSIZE(g_settings.desktopOverrides) &&
                              !g_settings.desktopOverrides[index].empty());

    for (const auto& cycled : g_cycledWallpapers) {
        if (cycled.first == index && !cycled.second.empty()) {
            if (!hasOverride && !g_effectiveFolderWallpapers.empty()) {
                folderCursor++;
            }
            return cycled.second;
        }
    }

    if (hasOverride) {
        return g_settings.desktopOverrides[index];
    }

    if (!g_effectiveFolderWallpapers.empty()) {
        const size_t n = g_effectiveFolderWallpapers.size();
        size_t chosenOffset = 0;
        for (size_t step = 0; step < n; step++) {
            const std::wstring& candidate = g_effectiveFolderWallpapers[(folderCursor + step) % n];
            if (!IsCycledWallpaperPath(candidate)) {
                chosenOffset = step;
                break;
            }
        }
        const std::wstring& picked = g_effectiveFolderWallpapers[(folderCursor + chosenOffset) % n];
        folderCursor += chosenOffset + 1;
        return picked;
    }

    return L"";
}

std::wstring TrimToken(std::wstring token) {
    auto isSpace = [](wchar_t ch) {
        return ch == L' ' || ch == L'\t' || ch == L'\r' || ch == L'\n';
    };
    while (!token.empty() && isSpace(token.front())) token.erase(token.begin());
    while (!token.empty() && isSpace(token.back())) token.pop_back();
    return token;
}

std::wstring TrimUpperToken(std::wstring token) {
    token = TrimToken(std::move(token));
    for (wchar_t& ch : token) {
        ch = static_cast<wchar_t>(std::towupper(ch));
    }
    return token;
}

UINT ParseHotkeyTokenKey(const std::wstring& rawTok, const std::wstring& upper) {
    if (rawTok.size() == 1 && upper.size() == 1) {
        wchar_t rawCh = rawTok[0];
        wchar_t upCh = upper[0];
        if ((upCh >= L'A' && upCh <= L'Z') || (rawCh >= L'0' && rawCh <= L'9')) {
            return static_cast<UINT>(upCh);
        }
        // Lowercase non-ASCII letters (e.g. 'ö', 'é', 'ñ') before VkKeyScanW so Shift isn't inferred,
        // and reject characters that require Shift/AltGr on the active layout instead of guessing US OEM keys.
        wchar_t scanCh = rawCh;
        CharLowerBuffW(&scanCh, 1);
        SHORT vkScan = VkKeyScanW(scanCh);
        if (vkScan == -1 || (HIBYTE(vkScan) & 7) != 0) {
            vkScan = VkKeyScanW(rawCh);
        }
        if (vkScan != -1 && (HIBYTE(vkScan) & 7) == 0) {
            return static_cast<UINT>(LOBYTE(vkScan));
        }
        return 0;
    }

    if (upper[0] == L'F' && upper.size() <= 3) {
        bool allDigits = true;
        int fNum = 0;
        for (size_t i = 1; i < upper.size(); i++) {
            if (upper[i] < L'0' || upper[i] > L'9') {
                allDigits = false;
                break;
            }
            fNum = fNum * 10 + (upper[i] - L'0');
        }
        if (allDigits && fNum >= 1 && fNum <= 24) {
            return static_cast<UINT>(VK_F1 + (fNum - 1));
        }
    }

    struct KeyEntry {
        PCWSTR name;
        UINT vk;
    };
    static constexpr KeyEntry KEY_MAP[] = {
        {L"SPACE", VK_SPACE},
        {L"TAB", VK_TAB},
        {L"ENTER", VK_RETURN},
        {L"RETURN", VK_RETURN},
        {L"ESC", VK_ESCAPE},
        {L"ESCAPE", VK_ESCAPE},
        {L"BACKSPACE", VK_BACK},
        {L"BACK", VK_BACK},
        {L"DELETE", VK_DELETE},
        {L"DEL", VK_DELETE},
        {L"INSERT", VK_INSERT},
        {L"INS", VK_INSERT},
        {L"HOME", VK_HOME},
        {L"END", VK_END},
        {L"PAGEUP", VK_PRIOR},
        {L"PGUP", VK_PRIOR},
        {L"PAGEDOWN", VK_NEXT},
        {L"PGDN", VK_NEXT},
        {L"LEFT", VK_LEFT},
        {L"RIGHT", VK_RIGHT},
        {L"UP", VK_UP},
        {L"DOWN", VK_DOWN},
        {L"PAUSE", VK_PAUSE},
        {L"PRINTSCREEN", VK_SNAPSHOT},
        {L"PRTSC", VK_SNAPSHOT},
        {L"SNAPSHOT", VK_SNAPSHOT},
        {L"PLUS", VK_OEM_PLUS},
        {L"MINUS", VK_OEM_MINUS},
        {L"COMMA", VK_OEM_COMMA},
        {L"PERIOD", VK_OEM_PERIOD},
    };
    for (const auto& entry : KEY_MAP) {
        if (upper == entry.name) {
            return entry.vk;
        }
    }
    return 0;
}

bool ParseHotkeyString(const std::wstring& raw, UINT& outMods, UINT& outVk) {
    outMods = 0;
    outVk = 0;
    std::wstring trimmed = TrimToken(raw);
    if (trimmed.empty()) {
        return false;
    }

    size_t start = 0;
    while (start <= trimmed.size()) {
        size_t plusPos = trimmed.find(L'+', start);
        std::wstring part = (plusPos == std::wstring::npos)
                                ? trimmed.substr(start)
                                : trimmed.substr(start, plusPos - start);
        std::wstring tokRaw = TrimToken(part);
        std::wstring tok = TrimUpperToken(tokRaw);
        if (tok.empty()) {
            return false;
        }

        if (tok == L"CTRL" || tok == L"CONTROL") {
            outMods |= MOD_CONTROL;
        } else if (tok == L"ALT") {
            outMods |= MOD_ALT;
        } else if (tok == L"SHIFT") {
            outMods |= MOD_SHIFT;
        } else if (tok == L"WIN" || tok == L"WINDOWS") {
            outMods |= MOD_WIN;
        } else {
            if (outVk != 0) {
                return false;
            }
            outVk = ParseHotkeyTokenKey(tokRaw, tok);
            if (outVk == 0) {
                return false;
            }
        }

        if (plusPos == std::wstring::npos) {
            break;
        }
        start = plusPos + 1;
    }

    return outVk != 0 && (outMods != 0 || (outVk >= VK_F13 && outVk <= VK_F24));
}

void UnregisterHotkeys(HWND hWnd) {
    if (!hWnd) return;
    UnregisterHotKey(hWnd, HOTKEY_ID_CYCLE_WALLPAPER);
    UnregisterHotKey(hWnd, HOTKEY_ID_REFRESH_WALLPAPERS);
}

void UpdateRegisteredHotkeys(HWND hWnd) {
    if (!hWnd) return;
    UnregisterHotkeys(hWnd);

    struct HotkeyConfig {
        int id;
        PCWSTR settingName;
        const std::wstring& value;
    };
    const HotkeyConfig configs[] = {
        {HOTKEY_ID_CYCLE_WALLPAPER, L"cycleWallpaperHotkey", g_settings.cycleWallpaperHotkey},
        {HOTKEY_ID_REFRESH_WALLPAPERS, L"refreshWallpapersHotkey", g_settings.refreshWallpapersHotkey},
    };

    for (const auto& cfg : configs) {
        std::wstring trimmed = TrimUpperToken(cfg.value);
        if (trimmed.empty()) {
            continue;
        }
        UINT mods = 0;
        UINT vk = 0;
        if (!ParseHotkeyString(cfg.value, mods, vk)) {
            Wh_Log(L"Ignoring invalid hotkey for %s: %s", cfg.settingName, cfg.value.c_str());
            continue;
        }
        if (!RegisterHotKey(hWnd, cfg.id, mods | MOD_NOREPEAT, vk)) {
            Wh_Log(L"Failed to register hotkey %s='%s' (err=%lu)",
                   cfg.settingName, cfg.value.c_str(), GetLastError());
        } else {
            Wh_Log(L"Registered hotkey %s='%s'", cfg.settingName, cfg.value.c_str());
        }
    }
}

BOOL CALLBACK CollectMonitorWidthProc(HMONITOR hMonitor, HDC, LPRECT, LPARAM lParam) {
    auto* widths = reinterpret_cast<std::vector<UINT>*>(lParam);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(hMonitor, &mi)) {
        UINT w = static_cast<UINT>(mi.rcMonitor.right - mi.rcMonitor.left);
        if (w < 1024) w = 1024;
        if (w > 2560) w = 2560;
        if (std::find(widths->begin(), widths->end(), w) == widths->end()) {
            widths->push_back(w);
        }
    }
    return TRUE;
}

std::vector<UINT> GetMonitorPrewarmWidths() {
    std::vector<UINT> widths;
    EnumDisplayMonitors(nullptr, nullptr, CollectMonitorWidthProc, reinterpret_cast<LPARAM>(&widths));
    if (widths.empty()) {
        widths.push_back(1920);
    }
    if (std::find(widths.begin(), widths.end(), 1024u) == widths.end()) {
        widths.push_back(1024u);
    }
    return widths;
}

void SchedulePrewarm(HWND hWnd, UINT delayMs = 50) {
    if (hWnd) {
        SetTimer(hWnd, TIMER_PREWARM, delayMs, nullptr);
    }
}

void WarmFileIntoOsCache(const std::wstring& path, ULONGLONG maxBytes = 32ULL * 1024 * 1024) {
    if (path.empty() || g_stopPrewarm.load()) {
        return;
    }

    HANDLE hFile = CreateFileW(
        path.c_str(),
        GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr,
        OPEN_EXISTING,
        FILE_FLAG_SEQUENTIAL_SCAN,
        nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        return;
    }

    FILE_IO_PRIORITY_HINT_INFO prio{IoPriorityHintLow};
    SetFileInformationByHandle(hFile, FileIoPriorityHintInfo, &prio, sizeof(prio));

    std::vector<BYTE> buffer(65536);
    ULONGLONG totalRead = 0;
    DWORD bytesRead = 0;
    while (!g_stopPrewarm.load() &&
           totalRead < maxBytes &&
           ReadFile(hFile, buffer.data(), static_cast<DWORD>(buffer.size()), &bytesRead, nullptr) &&
           bytesRead > 0) {
        totalRead += bytesRead;
    }

    CloseHandle(hFile);
}

bool TryReadTranscodedMetaSourcePath(const std::wstring& metaPath, std::wstring& outSourcePath) {
    outSourcePath.clear();
    HANDLE hFile = CreateFileW(
        metaPath.c_str(),
        GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr,
        OPEN_EXISTING,
        FILE_FLAG_SEQUENTIAL_SCAN,
        nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        return false;
    }

    BYTE buf[560]{};
    DWORD bytesRead = 0;
    BOOL ok = ReadFile(hFile, buf, sizeof(buf), &bytesRead, nullptr);
    CloseHandle(hFile);
    // Windows 11 .meta entries store a 20-byte header followed by a UTF-16LE source wallpaper path.
    if (!ok || bytesRead <= 24) {
        return false;
    }

    size_t wcharCount = (bytesRead - 20) / sizeof(wchar_t);
    const wchar_t* rawPath = reinterpret_cast<const wchar_t*>(buf + 20);
    size_t len = wcsnlen(rawPath, wcharCount);
    if (len == 0) {
        return false;
    }
    outSourcePath.assign(rawPath, len);
    return true;
}

void WarmTranscodedWallpaperCacheForPaths(const std::vector<std::wstring>& targetPaths) {
    if (g_stopPrewarm.load() || targetPaths.empty()) {
        return;
    }

    PWSTR appDataPath = nullptr;
    if (FAILED(SHGetKnownFolderPath(FOLDERID_RoamingAppDataVal, 0, nullptr, &appDataPath)) || !appDataPath) {
        return;
    }
    std::wstring baseDir(appDataPath);
    CoTaskMemFree(appDataPath);
    baseDir += L"\\Microsoft\\Windows\\Themes\\TranscodedWallpaperCache";

    std::wstring pattern = baseDir + L"\\TranscodedWallpaper_*.meta";
    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW(pattern.c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) {
        return;
    }

    ULONGLONG totalBudget = 32ULL * 1024 * 1024;
    do {
        if (g_stopPrewarm.load()) {
            break;
        }
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            continue;
        }

        std::wstring metaName(fd.cFileName);
        if (metaName.size() <= 5) {
            continue;
        }
        std::wstring dataPath = baseDir + L"\\" + metaName.substr(0, metaName.size() - 5);
        if (IsTranscodedFileWarmed(dataPath)) {
            continue;
        }

        std::wstring sourcePath;
        if (!TryReadTranscodedMetaSourcePath(baseDir + L"\\" + metaName, sourcePath) ||
            !ContainsNoCase(targetPaths, sourcePath)) {
            continue;
        }

        WIN32_FILE_ATTRIBUTE_DATA fad{};
        if (!GetFileAttributesExW(dataPath.c_str(), GetFileExInfoStandard, &fad)) {
            continue;
        }
        ULONGLONG fileSize = (static_cast<ULONGLONG>(fad.nFileSizeHigh) << 32) | fad.nFileSizeLow;
        if (fileSize == 0 || fileSize > totalBudget) {
            continue;
        }

        WarmFileIntoOsCache(dataPath, fileSize);
        if (!g_stopPrewarm.load()) {
            MarkTranscodedFileWarmed(dataPath);
        }
        totalBudget -= fileSize;
    } while (totalBudget > 0 && FindNextFileW(hFind, &fd));

    FindClose(hFind);
}

void PrewarmWallpaperThumbnail(IThumbnailCache* pCache, const std::wstring& path, const std::vector<UINT>& reqWidths) {
    if (!pCache || path.empty()) {
        return;
    }
    if (!FileExists(path)) {
        MarkThumbnailWarmed(path);
        return;
    }

    WarmFileIntoOsCache(path);
    if (g_stopPrewarm.load()) {
        return;
    }

    Microsoft::WRL::ComPtr<IShellItem> pItem;
    HRESULT hr = SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&pItem));
    if (FAILED(hr) || !pItem) {
        Wh_Log(L"Prewarm %s (shell-item failed): hr=0x%08X", path.c_str(), hr);
        MarkThumbnailWarmed(path);
        return;
    }

    for (UINT reqSize : reqWidths) {
        if (g_stopPrewarm.load()) {
            return;
        }

        Microsoft::WRL::ComPtr<ISharedBitmap> pBmp;
        WTS_CACHEFLAGS outFlags = WTS_DEFAULT;
        hr = pCache->GetThumbnail(pItem.Get(), reqSize, WTS_INCACHEONLY, &pBmp, &outFlags, nullptr);
        const bool cachedFullQuality = (hr == S_OK && pBmp && !(outFlags & WTS_LOWQUALITY));
        if (!cachedFullQuality) {
            pBmp.Reset();
            outFlags = WTS_DEFAULT;
            hr = pCache->GetThumbnail(pItem.Get(), reqSize, WTS_EXTRACT, &pBmp, &outFlags, nullptr);
        }

        SIZE sz{};
        if (pBmp) {
            pBmp->GetSize(&sz);
            pBmp.Reset();
        }

        Wh_Log(L"Prewarm %s (%s): req=%u hr=0x%08X flags=0x%X size=%ldx%ld",
               path.c_str(),
               cachedFullQuality ? L"cached" : L"extracted",
               reqSize,
               hr,
               static_cast<unsigned>(outFlags),
               sz.cx,
               sz.cy);
    }

    // Record both succeeded and failed paths so unreadable files are not retried on every switch.
    MarkThumbnailWarmed(path);
}

DWORD WINAPI PrewarmThreadProc(LPVOID) {
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);

    // Keep thumbnail extraction isolated from WorkerThreadProc so Explorer notification callbacks never wait on disk/decode I/O.
    Microsoft::WRL::ComPtr<IThumbnailCache> pCache;

    while (!g_stopPrewarm.load()) {
        std::wstring nextPath;
        std::vector<std::wstring> activeTargets;
        std::vector<UINT> reqWidths;

        EnterCriticalSection(&g_prewarmCs);
        if (!g_prewarmQueue.empty()) {
            nextPath = std::move(g_prewarmQueue.back());
            g_prewarmQueue.pop_back();
            reqWidths = g_prewarmReqWidths;
        }
        if (!g_prewarmActiveTargets.empty()) {
            activeTargets = std::move(g_prewarmActiveTargets);
            g_prewarmActiveTargets.clear();
        }
        LeaveCriticalSection(&g_prewarmCs);

        if (nextPath.empty() && activeTargets.empty()) {
            if (g_hPrewarmEvent) {
                DWORD waitIdx = 0;
                CoWaitForMultipleHandles(0, INFINITE, 1, &g_hPrewarmEvent, &waitIdx);
            } else {
                break;
            }
            continue;
        }

        if (!activeTargets.empty()) {
            WarmTranscodedWallpaperCacheForPaths(activeTargets);
        }

        if (nextPath.empty() || IsThumbnailWarmed(nextPath)) {
            continue;
        }

        if (!pCache) {
            CoCreateInstance(
                CLSID_LocalThumbnailCacheVal, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&pCache));
        }
        if (pCache) {
            PrewarmWallpaperThumbnail(pCache.Get(), nextPath, reqWidths);
        }
    }

    pCache.Reset();
    if (SUCCEEDED(hrCo)) {
        CoUninitialize();
    }
    return 0;
}

void PrewarmAllDesktops(IVirtualDesktopManagerInternal* pMgr) {
    if (!pMgr || !g_hPrewarmEvent || !g_hPrewarmThread || g_allDesktopsWarmed.load()) return;

    Microsoft::WRL::ComPtr<IVirtualDesktop> pCurrent;
    HRESULT hrCur = pMgr->GetCurrentDesktop(&pCurrent);
    if (FAILED(hrCur) || !pCurrent) {
        if (IsDisconnectedHr(hrCur) && g_hWndMsg) {
            PostMessageW(g_hWndMsg, WM_APP_RECONNECT, 0, 0);
        }
        return;
    }

    GUID currentId{};
    if (FAILED(pCurrent->GetId(&currentId))) {
        return;
    }

    Microsoft::WRL::ComPtr<IObjectArray> pDesktops;
    HRESULT hrDesktops = pMgr->GetDesktops(&pDesktops);
    if (FAILED(hrDesktops) || !pDesktops) {
        if (IsDisconnectedHr(hrDesktops) && g_hWndMsg) {
            PostMessageW(g_hWndMsg, WM_APP_RECONNECT, 0, 0);
        }
        return;
    }

    UINT count = 0;
    pDesktops->GetCount(&count);
    if (count == 0) {
        return;
    }

    UINT currentIndex = count;
    for (UINT i = 0; i < count; i++) {
        Microsoft::WRL::ComPtr<IVirtualDesktop> pDesktop;
        if (SUCCEEDED(pDesktops->GetAt(i, IID_IVirtualDesktop, &pDesktop)) && pDesktop) {
            GUID id{};
            if (SUCCEEDED(pDesktop->GetId(&id)) && InlineIsEqualGUID(id, currentId)) {
                currentIndex = i;
                break;
            }
        }
    }
    if (currentIndex >= count) {
        currentIndex = 0;
    }

    std::vector<std::wstring> activeTargets;
    std::vector<std::wstring> orderedPaths;
    auto collectDesktop = [&](UINT idx) {
        Microsoft::WRL::ComPtr<IVirtualDesktop> pDesktop;
        if (SUCCEEDED(pDesktops->GetAt(idx, IID_IVirtualDesktop, &pDesktop)) && pDesktop) {
            std::wstring path = GetDesktopWallpaperPath(pDesktop.Get());
            if (!path.empty()) {
                if (!ContainsNoCase(activeTargets, path)) {
                    activeTargets.push_back(path);
                }
                if (!IsThumbnailWarmed(path) && !ContainsNoCase(orderedPaths, path)) {
                    orderedPaths.push_back(std::move(path));
                }
            }
        }
    };

    // Order closest-first around currentIndex so immediate swipe neighbors warm first,
    // followed by distant desktops (for direct 1 -> N jumps), then reverse for pop_back().
    for (UINT dist = 1; dist < count; dist++) {
        if (currentIndex + dist < count) {
            collectDesktop(currentIndex + dist);
        }
        if (currentIndex >= dist) {
            collectDesktop(currentIndex - dist);
        }
    }
    collectDesktop(currentIndex);

    if (orderedPaths.empty()) {
        g_allDesktopsWarmed.store(true);
        return;
    }
    std::reverse(orderedPaths.begin(), orderedPaths.end());

    std::vector<UINT> reqWidths = GetMonitorPrewarmWidths();
    EnterCriticalSection(&g_prewarmCs);
    g_prewarmQueue = std::move(orderedPaths);
    g_prewarmActiveTargets = std::move(activeTargets);
    g_prewarmReqWidths = std::move(reqWidths);
    LeaveCriticalSection(&g_prewarmCs);
    SetEvent(g_hPrewarmEvent);
}

void EnsureDesktopBackup(PCWSTR guidStr, const std::wstring& currentWallpaper) {
    if (!guidStr || guidStr[0] == L'\0') return;
    if (GetStoredOriginal(guidStr).empty()) {
        Wh_SetStringValue(
            guidStr,
            currentWallpaper.empty() ? SYSTEM_DEFAULT_WALLPAPER_TAG : currentWallpaper.c_str());
    }
}

void EnsureBaselineBackup(PCWSTR guidStr, const std::wstring& currentWallpaper, std::wstring& baseline) {
    if (!baseline.empty()) return;
    std::wstring existingBackup = (guidStr && guidStr[0] != L'\0') ? GetStoredOriginal(guidStr) : L"";
    baseline = !existingBackup.empty()
                   ? existingBackup
                   : (currentWallpaper.empty() ? SYSTEM_DEFAULT_WALLPAPER_TAG : currentWallpaper);
    Wh_SetStringValue(BASELINE_WALLPAPER_KEY, baseline.c_str());
}

void ApplyAllWallpapers(IVirtualDesktopManagerInternal* pMgr) {
    if (!pMgr) return;

    Microsoft::WRL::ComPtr<IObjectArray> pDesktops;
    HRESULT hrDesktops = pMgr->GetDesktops(&pDesktops);
    if (FAILED(hrDesktops) || !pDesktops) {
        if (IsDisconnectedHr(hrDesktops) && g_hWndMsg) {
            PostMessageW(g_hWndMsg, WM_APP_RECONNECT, 0, 0);
        }
        return;
    }

    UINT count = 0;
    pDesktops->GetCount(&count);

    const bool hasAnyTarget = HasAnyConfiguredWallpaper();
    const bool isInitialEnumeration = g_seenDesktopGuids.empty();
    std::wstring baseline = hasAnyTarget ? GetStoredOriginal(BASELINE_WALLPAPER_KEY) : L"";
    size_t folderCursor = 0;

    for (UINT i = 0; i < count; i++) {
        Microsoft::WRL::ComPtr<IVirtualDesktop> pDesktop;
        if (SUCCEEDED(pDesktops->GetAt(i, IID_IVirtualDesktop, &pDesktop)) && pDesktop) {
            GUID id{};
            pDesktop->GetId(&id);
            WCHAR guidStr[40] = {0};
            StringFromGUID2(id, guidStr, ARRAYSIZE(guidStr));
            const bool isNewDesktop = !isInitialEnumeration && guidStr[0] != L'\0' &&
                                      !ContainsNoCase(g_seenDesktopGuids, guidStr);
            if (guidStr[0] != L'\0' && !ContainsNoCase(g_seenDesktopGuids, guidStr)) {
                g_seenDesktopGuids.push_back(guidStr);
            }

            std::wstring currentWallpaper = GetDesktopWallpaperPath(pDesktop.Get());

            if (hasAnyTarget) {
                EnsureBaselineBackup(guidStr, currentWallpaper, baseline);
            }

            std::wstring targetWallpaper = GetTargetWallpaperForDesktop(i, folderCursor);

            if (!targetWallpaper.empty()) {
                EnsureDesktopBackup(guidStr, currentWallpaper);

                if (_wcsicmp(currentWallpaper.c_str(), targetWallpaper.c_str()) != 0) {
                    HRESULT hrSet = ApplyWallpaperPath(pMgr, pDesktop.Get(), targetWallpaper);
                    if (IsDisconnectedHr(hrSet)) {
                        if (g_hWndMsg) PostMessageW(g_hWndMsg, WM_APP_RECONNECT, 0, 0);
                        return;
                    }
                }
            } else if (guidStr[0] != L'\0') {
                std::wstring stored = GetStoredOriginal(guidStr);
                if (!stored.empty()) {
                    HRESULT hrRestore = RestoreDesktopFromBackup(pMgr, pDesktop.Get(), guidStr);
                    if (IsDisconnectedHr(hrRestore)) {
                        if (g_hWndMsg) PostMessageW(g_hWndMsg, WM_APP_RECONNECT, 0, 0);
                        return;
                    }
                } else if (isNewDesktop && !baseline.empty() && IsStaticOverridePath(currentWallpaper)) {
                    // Newly created unassigned desktop cloned an override wallpaper; revert to baseline.
                    std::wstring baselineTarget = (baseline == SYSTEM_DEFAULT_WALLPAPER_TAG) ? L"" : baseline;
                    if (_wcsicmp(currentWallpaper.c_str(), baselineTarget.c_str()) != 0) {
                        HRESULT hrBaseline = ApplyWallpaperPath(pMgr, pDesktop.Get(), baselineTarget);
                        if (IsDisconnectedHr(hrBaseline)) {
                            if (g_hWndMsg) PostMessageW(g_hWndMsg, WM_APP_RECONNECT, 0, 0);
                            return;
                        }
                    }
                }
            }
        }
    }

    g_cycledWallpapers.erase(
        std::remove_if(g_cycledWallpapers.begin(), g_cycledWallpapers.end(),
                       [count](const auto& item) { return item.first >= count; }),
        g_cycledWallpapers.end());

    if (!hasAnyTarget) {
        Wh_DeleteValue(BASELINE_WALLPAPER_KEY);
    } else {
        g_allDesktopsWarmed.store(false);
        SchedulePrewarm(g_hWndMsg, 25);
    }
}

void CycleActiveDesktopWallpaper(IVirtualDesktopManagerInternal* pMgr) {
    if (!pMgr) return;
    if (g_effectiveFolderWallpapers.empty()) {
        Wh_Log(L"Cycle hotkey ignored: no folder wallpapers available");
        return;
    }

    Microsoft::WRL::ComPtr<IVirtualDesktop> pCurrent;
    HRESULT hrCur = pMgr->GetCurrentDesktop(&pCurrent);
    if (FAILED(hrCur) || !pCurrent) {
        if (IsDisconnectedHr(hrCur) && g_hWndMsg) {
            PostMessageW(g_hWndMsg, WM_APP_RECONNECT, 0, 0);
        }
        return;
    }

    GUID currentId{};
    if (FAILED(pCurrent->GetId(&currentId))) {
        return;
    }
    WCHAR guidStr[40] = {0};
    StringFromGUID2(currentId, guidStr, ARRAYSIZE(guidStr));

    UINT currentIndex = UINT_MAX;
    std::vector<std::wstring> otherDesktopWallpapers;
    Microsoft::WRL::ComPtr<IObjectArray> pDesktops;
    HRESULT hrDesktops = pMgr->GetDesktops(&pDesktops);
    if (SUCCEEDED(hrDesktops) && pDesktops) {
        UINT count = 0;
        pDesktops->GetCount(&count);
        for (UINT i = 0; i < count; i++) {
            Microsoft::WRL::ComPtr<IVirtualDesktop> pDesktop;
            if (SUCCEEDED(pDesktops->GetAt(i, IID_IVirtualDesktop, &pDesktop)) && pDesktop) {
                GUID id{};
                if (SUCCEEDED(pDesktop->GetId(&id)) && InlineIsEqualGUID(id, currentId)) {
                    currentIndex = i;
                } else {
                    std::wstring otherPath = GetDesktopWallpaperPath(pDesktop.Get());
                    if (!otherPath.empty()) {
                        otherDesktopWallpapers.push_back(std::move(otherPath));
                    }
                }
            }
        }
    } else if (IsDisconnectedHr(hrDesktops) && g_hWndMsg) {
        PostMessageW(g_hWndMsg, WM_APP_RECONNECT, 0, 0);
        return;
    }

    std::wstring currentWallpaper = GetDesktopWallpaperPath(pCurrent.Get());
    EnsureDesktopBackup(guidStr, currentWallpaper);
    std::wstring baseline = GetStoredOriginal(BASELINE_WALLPAPER_KEY);
    EnsureBaselineBackup(guidStr, currentWallpaper, baseline);

    size_t startIdx = 0;
    for (size_t i = 0; i < g_effectiveFolderWallpapers.size(); i++) {
        if (_wcsicmp(currentWallpaper.c_str(), g_effectiveFolderWallpapers[i].c_str()) == 0) {
            startIdx = (i + 1) % g_effectiveFolderWallpapers.size();
            break;
        }
    }

    size_t chosenIdx = startIdx;
    for (size_t step = 0; step < g_effectiveFolderWallpapers.size(); step++) {
        size_t candidateIdx = (startIdx + step) % g_effectiveFolderWallpapers.size();
        if (!ContainsNoCase(otherDesktopWallpapers, g_effectiveFolderWallpapers[candidateIdx])) {
            chosenIdx = candidateIdx;
            break;
        }
    }

    // Copy by value so an incoming settings reload during the COM call cannot invalidate the string.
    const std::wstring nextWallpaper = g_effectiveFolderWallpapers[chosenIdx];
    if (_wcsicmp(currentWallpaper.c_str(), nextWallpaper.c_str()) != 0) {
        HRESULT hrSet = ApplyWallpaperPath(pMgr, pCurrent.Get(), nextWallpaper);
        if (IsDisconnectedHr(hrSet)) {
            if (g_hWndMsg) PostMessageW(g_hWndMsg, WM_APP_RECONNECT, 0, 0);
            return;
        }
        if (FAILED(hrSet)) {
            return;
        }
    }

    if (currentIndex != UINT_MAX) {
        bool updated = false;
        for (auto& cycled : g_cycledWallpapers) {
            if (cycled.first == currentIndex) {
                cycled.second = nextWallpaper;
                updated = true;
                break;
            }
        }
        if (!updated) {
            g_cycledWallpapers.emplace_back(currentIndex, nextWallpaper);
        }
    }

    Wh_Log(L"Cycled desktop %u wallpaper -> %s",
           currentIndex == UINT_MAX ? 0u : (currentIndex + 1),
           nextWallpaper.c_str());
    g_allDesktopsWarmed.store(false);
    SchedulePrewarm(g_hWndMsg, 25);
}

void RefreshAllWallpapers(IVirtualDesktopManagerInternal* pMgr) {
    if (!pMgr) return;
    LoadSettings();
    ApplyAllWallpapers(pMgr);
    Wh_Log(L"Refreshed all desktop wallpapers (%zu folder wallpapers loaded)",
           g_effectiveFolderWallpapers.size());
}

void RestoreOriginalWallpapers(IVirtualDesktopManagerInternal* pMgr) {
    if (!pMgr) return;

    IObjectArray* pDesktops = nullptr;
    if (FAILED(pMgr->GetDesktops(&pDesktops)) || !pDesktops) {
        return;
    }

    Wh_Log(L"Processing virtual desktop wallpapers unload routine");
    UINT count = 0;
    pDesktops->GetCount(&count);

    for (UINT i = 0; i < count; i++) {
        IVirtualDesktop* pDesktop = nullptr;
        if (SUCCEEDED(pDesktops->GetAt(i, IID_IVirtualDesktop, (void**)&pDesktop)) && pDesktop) {
            GUID id{};
            pDesktop->GetId(&id);
            WCHAR guidStr[40] = {0};
            if (StringFromGUID2(id, guidStr, ARRAYSIZE(guidStr)) > 0) {
                if (g_settings.restoreOriginalOnUnload) {
                    RestoreDesktopFromBackup(pMgr, pDesktop, guidStr);
                } else {
                    Wh_DeleteValue(guidStr);
                }
            }
            pDesktop->Release();
        }
    }

    Wh_DeleteValue(BASELINE_WALLPAPER_KEY);
    pDesktops->Release();
}

// ---------------------------------------------------------------------------
// Shell Notification Sink (Async Message Dispatcher)
// ---------------------------------------------------------------------------

class NotificationSink final : public IVirtualDesktopNotification {
private:
    std::atomic<ULONG> m_refCount{1};
    HWND m_hWndTarget = nullptr;

public:
    NotificationSink(HWND hWndTarget) : m_hWndTarget(hWndTarget) {}

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) override {
        if (!ppvObject) return E_POINTER;
        if (riid == __uuidof(IUnknown) || riid == IID_IVirtualDesktopNotification) {
            *ppvObject = static_cast<IVirtualDesktopNotification*>(this);
            AddRef();
            return S_OK;
        }
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }

    ULONG STDMETHODCALLTYPE AddRef() override {
        return ++m_refCount;
    }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG r = --m_refCount;
        if (!r) delete this;
        return r;
    }

    HRESULT STDMETHODCALLTYPE VirtualDesktopCreated(IVirtualDesktop*) override {
        if (m_hWndTarget) PostMessageW(m_hWndTarget, WM_APP_DESKTOPS_CHANGED, 0, 0);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyBegin(IVirtualDesktop*, IVirtualDesktop*) override {
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyFailed(IVirtualDesktop*, IVirtualDesktop*) override {
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyed(IVirtualDesktop*, IVirtualDesktop*) override {
        if (m_hWndTarget) PostMessageW(m_hWndTarget, WM_APP_DESKTOPS_CHANGED, 0, 0);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopMoved(IVirtualDesktop*, INT64, INT64) override {
        if (m_hWndTarget) PostMessageW(m_hWndTarget, WM_APP_DESKTOPS_CHANGED, 0, 0);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopNameChanged(IVirtualDesktop*, HSTRING) override {
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE ViewVirtualDesktopChanged(IApplicationView*) override {
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE CurrentVirtualDesktopChanged(IVirtualDesktop*, IVirtualDesktop*) override {
        if (m_hWndTarget) PostMessageW(m_hWndTarget, WM_APP_DESKTOP_SWITCHED, 0, 0);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopWallpaperChanged(IVirtualDesktop*, HSTRING) override {
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopSwitched(IVirtualDesktop*) override {
        if (m_hWndTarget) PostMessageW(m_hWndTarget, WM_APP_DESKTOP_SWITCHED, 0, 0);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE RemoteVirtualDesktopConnected(IVirtualDesktop*) override {
        return S_OK;
    }
};

// ---------------------------------------------------------------------------
// Shell Connection & Disconnection Management
// ---------------------------------------------------------------------------

void DisconnectShell() {
    if (g_pNotificationService && g_dwCookie) {
        g_pNotificationService->Unregister(g_dwCookie);
        g_dwCookie = 0;
    }

    if (g_pSink) {
        CoDisconnectObject(static_cast<IUnknown*>(g_pSink), 0);
        g_pSink->Release();
        g_pSink = nullptr;
    }

    if (g_pDesktopManager) {
        g_pDesktopManager->Release();
        g_pDesktopManager = nullptr;
    }

    if (g_pNotificationService) {
        g_pNotificationService->Release();
        g_pNotificationService = nullptr;
    }

    if (g_pServiceProvider) {
        g_pServiceProvider->Release();
        g_pServiceProvider = nullptr;
    }

    g_seenDesktopGuids.clear();
    ClearPrewarmState();
}

HRESULT ConnectShell() {
    DisconnectShell();

    HRESULT hr = CoCreateInstance(
        CLSID_ImmersiveShell, nullptr, CLSCTX_LOCAL_SERVER,
        IID_PPV_ARGS(&g_pServiceProvider));

    if (FAILED(hr) || !g_pServiceProvider) {
        return hr;
    }

    hr = g_pServiceProvider->QueryService(
        SID_VirtualDesktopManagerInternal,
        IID_IVirtualDesktopManagerInternal,
        (void**)&g_pDesktopManager);
    if (FAILED(hr) || !g_pDesktopManager) {
        DisconnectShell();
        return hr;
    }

    hr = g_pServiceProvider->QueryService(
        SID_VirtualDesktopNotificationService,
        IID_IVirtualDesktopNotificationService,
        (void**)&g_pNotificationService);
    if (FAILED(hr) || !g_pNotificationService) {
        DisconnectShell();
        return hr;
    }

    g_pSink = new NotificationSink(g_hWndMsg);
    HRESULT hrReg = g_pNotificationService->Register(g_pSink, &g_dwCookie);
    if (FAILED(hrReg)) {
        Wh_Log(L"Notification register failed: 0x%08X", hrReg);
    }

    return S_OK;
}

// ---------------------------------------------------------------------------
// Message Window Procedure & Event-Driven Message Loop
// ---------------------------------------------------------------------------

LRESULT CALLBACK MessageWindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == g_msgTaskbarCreated && g_msgTaskbarCreated != 0) {
        if (g_pDesktopManager) {
            UINT count = 0;
            HRESULT hr = g_pDesktopManager->GetCount(&count);
            if (SUCCEEDED(hr)) {
                // Connection remains live; re-apply wallpapers without unnecessary restore
                ApplyAllWallpapers(g_pDesktopManager);
                return 0;
            }
        }
        // Connection died or not established; disconnect and schedule reconnect
        DisconnectShell();
        SetTimer(hWnd, TIMER_CONNECT, 500, nullptr);
        return 0;
    }

    switch (uMsg) {
        case WM_TIMER:
            if (wParam == TIMER_CONNECT) {
                KillTimer(hWnd, TIMER_CONNECT);
                HRESULT hr = ConnectShell();
                if (SUCCEEDED(hr)) {
                    ApplyAllWallpapers(g_pDesktopManager);
                } else if (hr == E_NOINTERFACE) {
                    Wh_Log(L"Virtual desktop COM interfaces unavailable on this Windows build: 0x%08X", hr);
                } else {
                    // Shell not yet ready; retry in 2000ms while keeping message queue active
                    SetTimer(hWnd, TIMER_CONNECT, 2000, nullptr);
                }
                return 0;
            } else if (wParam == TIMER_APPLY_DEBOUNCE) {
                KillTimer(hWnd, TIMER_APPLY_DEBOUNCE);
                if (g_pDesktopManager) {
                    ApplyAllWallpapers(g_pDesktopManager);
                }
                return 0;
            } else if (wParam == TIMER_PREWARM) {
                KillTimer(hWnd, TIMER_PREWARM);
                if (g_pDesktopManager) {
                    PrewarmAllDesktops(g_pDesktopManager);
                }
                return 0;
            }
            break;

        case WM_APP_RELOAD_SETTINGS:
            KillTimer(hWnd, TIMER_APPLY_DEBOUNCE);
            KillTimer(hWnd, TIMER_PREWARM);
            LoadSettings();
            UpdateRegisteredHotkeys(hWnd);
            if (g_pDesktopManager) {
                ApplyAllWallpapers(g_pDesktopManager);
            }
            return 0;

        case WM_HOTKEY:
            if (wParam == HOTKEY_ID_CYCLE_WALLPAPER) {
                if (g_pDesktopManager) {
                    CycleActiveDesktopWallpaper(g_pDesktopManager);
                }
                return 0;
            } else if (wParam == HOTKEY_ID_REFRESH_WALLPAPERS) {
                KillTimer(hWnd, TIMER_APPLY_DEBOUNCE);
                KillTimer(hWnd, TIMER_PREWARM);
                if (g_pDesktopManager) {
                    RefreshAllWallpapers(g_pDesktopManager);
                }
                return 0;
            }
            break;

        case WM_APP_DESKTOPS_CHANGED:
            // Debounce rapid create/destroy/reorder bursts so Task View animations settle first.
            SetTimer(hWnd, TIMER_APPLY_DEBOUNCE, 150, nullptr);
            return 0;

        case WM_APP_DESKTOP_SWITCHED:
            SchedulePrewarm(hWnd, 50);
            return 0;

        case WM_APP_RECONNECT:
            KillTimer(hWnd, TIMER_APPLY_DEBOUNCE);
            KillTimer(hWnd, TIMER_PREWARM);
            DisconnectShell();
            SetTimer(hWnd, TIMER_CONNECT, 1000, nullptr);
            return 0;

        case WM_CLOSE:
            return 0;

        case WM_DESTROY:
            UnregisterHotkeys(hWnd);
            KillTimer(hWnd, TIMER_CONNECT);
            KillTimer(hWnd, TIMER_APPLY_DEBOUNCE);
            KillTimer(hWnd, TIMER_PREWARM);
            g_hWndMsg = nullptr;
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    HINSTANCE hModInst = reinterpret_cast<HINSTANCE>(&__ImageBase);

    WNDCLASSW wc = {0};
    wc.lpfnWndProc = MessageWindowProc;
    wc.hInstance = hModInst;
    wc.lpszClassName = L"Windhawk_VDWS_MsgWnd";

    if (!RegisterClassW(&wc)) {
        Wh_Log(L"RegisterClassW failed: %lu", GetLastError());
        if (g_hWndReadyEvent) SetEvent(g_hWndReadyEvent);
        if (SUCCEEDED(hrCo)) CoUninitialize();
        return 1;
    }

    g_hWndMsg = CreateWindowExW(
        WS_EX_TOOLWINDOW, wc.lpszClassName, L"", WS_POPUP,
        0, 0, 0, 0, nullptr, nullptr, hModInst, nullptr);

    if (!g_hWndMsg) {
        Wh_Log(L"CreateWindowExW failed: %lu", GetLastError());
        UnregisterClassW(wc.lpszClassName, hModInst);
        if (g_hWndReadyEvent) SetEvent(g_hWndReadyEvent);
        if (SUCCEEDED(hrCo)) CoUninitialize();
        return 1;
    }

    g_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    g_wndInitSuccess = true;
    if (g_hWndReadyEvent) {
        SetEvent(g_hWndReadyEvent);
    }

    InitializeCriticalSection(&g_prewarmCs);
    g_prewarmCsInit = true;
    g_stopPrewarm.store(false);
    g_hPrewarmEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_hPrewarmEvent) {
        g_hPrewarmThread = CreateThread(nullptr, 0, PrewarmThreadProc, nullptr, 0, nullptr);
    }

    LoadSettings();
    UpdateRegisteredHotkeys(g_hWndMsg);

    // Start event-driven connection attempt without blocking message processing
    SetTimer(g_hWndMsg, TIMER_CONNECT, 50, nullptr);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    // Unload path: stop background prewarm worker before restoring wallpapers and freeing state
    g_stopPrewarm.store(true);
    if (g_hPrewarmEvent) {
        SetEvent(g_hPrewarmEvent);
    }
    if (g_hPrewarmThread) {
        WaitForSingleObject(g_hPrewarmThread, INFINITE);
        CloseHandle(g_hPrewarmThread);
        g_hPrewarmThread = nullptr;
    }
    if (g_hPrewarmEvent) {
        CloseHandle(g_hPrewarmEvent);
        g_hPrewarmEvent = nullptr;
    }
    if (g_prewarmCsInit) {
        ClearPrewarmState();
        DeleteCriticalSection(&g_prewarmCs);
        g_prewarmCsInit = false;
    }

    if (g_hWndMsg) {
        UnregisterHotkeys(g_hWndMsg);
        KillTimer(g_hWndMsg, TIMER_CONNECT);
        KillTimer(g_hWndMsg, TIMER_APPLY_DEBOUNCE);
        KillTimer(g_hWndMsg, TIMER_PREWARM);
    }
    if (g_pDesktopManager) {
        RestoreOriginalWallpapers(g_pDesktopManager);
    }
    DisconnectShell();

    if (g_hWndMsg) {
        DestroyWindow(g_hWndMsg);
        g_hWndMsg = nullptr;
    }
    UnregisterClassW(wc.lpszClassName, hModInst);

    if (SUCCEEDED(hrCo)) {
        CoUninitialize();
    }
    return 0;
}

}  // namespace

// ---------------------------------------------------------------------------
// Tool Mod Dedicated Process Callbacks
// ---------------------------------------------------------------------------

BOOL WhTool_ModInit() {
    Wh_Log(L"Initializing Virtual Desktop Wallpaper Switch (Dedicated Tool Mod)");

    g_wndInitSuccess = false;
    g_hWndReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_hWndReadyEvent) {
        Wh_Log(L"Failed to create ready event: %lu", GetLastError());
        return FALSE;
    }

    g_hWorkerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    if (!g_hWorkerThread) {
        Wh_Log(L"Failed to create worker thread: %lu", GetLastError());
        CloseHandle(g_hWndReadyEvent);
        g_hWndReadyEvent = nullptr;
        return FALSE;
    }

    WaitForSingleObject(g_hWndReadyEvent, INFINITE);
    CloseHandle(g_hWndReadyEvent);
    g_hWndReadyEvent = nullptr;

    if (!g_wndInitSuccess) {
        WaitForSingleObject(g_hWorkerThread, INFINITE);
        CloseHandle(g_hWorkerThread);
        g_hWorkerThread = nullptr;
        return FALSE;
    }

    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (g_hWndMsg) {
        PostMessageW(g_hWndMsg, WM_APP_RELOAD_SETTINGS, 0, 0);
    }
}

void WhTool_ModUninit() {
    Wh_Log(L"Uninitializing Virtual Desktop Wallpaper Switch");

    if (g_hWorkerThread) {
        if (g_hWndMsg) {
            PostMessageW(g_hWndMsg, WM_QUIT, 0, 0);
        }
        WaitForSingleObject(g_hWorkerThread, INFINITE);
        CloseHandle(g_hWorkerThread);
        g_hWorkerThread = nullptr;
    }
}

// ---------------------------------------------------------------------------
// Canonical Windhawk Tool Mod Launcher Boilerplate (Verbatim from Wiki)
// ---------------------------------------------------------------------------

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

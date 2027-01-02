// ==WindhawkMod==
// @id              onedrive-task-view-wallpaper-fix
// @name            OneDrive Task View Wallpaper Fix
// @description     Cache OneDrive wallpaper pictures locally to repair virtual desktop previews.
// @version         1.0.0
// @author          Asteski
// @github          https://github.com/Asteski
// @include         windhawk.exe
// @compilerOptions -lole32 -lruntimeobject -lshell32 -ladvapi32 -luuid
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# OneDrive Task View Wallpaper Fix

Workaround for Task View showing a file icon instead of a desktop's wallpaper
when the image is in OneDrive. Each desktop keeps its own picture: this mod
copies the image into a per-user folder in Windhawk's mod storage
and assigns the local copy to that desktop. The OneDrive original is untouched.
It does not synchronize different desktop pictures or switch the active desktop.

OneDrive folders are discovered from environment variables and account folders
at startup. On load and desktop, wallpaper or theme changes, OneDrive
picture assignments are replaced with a content-hashed local copy. Local paths
(including the cache) are ignored, avoiding recursive assignments. Online-only
files may be downloaded when copied. PNG, JPG, JPEG, BMP and WebP up to 128 MiB
are accepted; this does not implement slideshow/Spotlight/per-monitor semantics.

This changes the stored wallpaper path, not Windows' thumbnail implementation.
Editing the OneDrive file later does not update the immutable copy: select the
original image as wallpaper again. On disable, the mod restores the original
if the desktop still uses a known copy and the original is available. This
includes desktops that inherited a copy. Only your account and SYSTEM get
access to the cache through its folder permissions.
It retries recovery on startup after an interrupted exit. If recovery fails,
reselect the original before uninstalling, since Windhawk removes mod storage.
Unused copies and abandoned temporary files are cleaned up after complete scans.
Copies made by earlier versions outside mod storage are left alone.

Can be used alongside Virtual Desktop Wallpaper Sync: that mod decides whether
to share a picture, while this one supplies a local path. Their combined live
behavior still needs testing. No Explorer hooks or automatic Explorer restarts.
Windows 11 x64 build 26100+ with the original private COM interfaces is required.
Future shell builds are not guaranteed compatible. Failed copies/setters back
off for 30 seconds per source. Each shell connection gets up to six attempts.

COM declarations and dedicated-process launcher derived from Virtual Desktop
Wallpaper Switch 1.0.0 by Dev-StudioCode (https://github.com/Dev-StudioCode/FluxDesk),
via Virtual Desktop Wallpaper Sync. Both mods remain separate.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <windows.h>
#include <servprov.h>
#include <objectarray.h>
#include <winstring.h>
#include <wincrypt.h>
#include <shlobj.h>
#include <sddl.h>
#include <aclapi.h>
#include <map>

#include <algorithm>
#include <atomic>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// Shell COM Interface Declarations (Windows 11 24H2+ / Build 26100+)
// ---------------------------------------------------------------------------

EXTERN_C IMAGE_DOS_HEADER __ImageBase;

namespace {

constexpr CLSID CLSID_ImmersiveShell = {
    0xC2F03A33, 0x21F5, 0x47FA, {0xB4, 0xBB, 0x15, 0x63, 0x62, 0xA2, 0xF2, 0x39}};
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

constexpr UINT_PTR TIMER_CONNECT = 1001;
constexpr UINT_PTR TIMER_SYNC = 1002;
constexpr UINT_PTR TIMER_RETRY = 1003;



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

// All COM objects and scheduling state belong to the worker STA.
HANDLE g_hWorkerThread = nullptr;
HANDLE g_hWndReadyEvent = nullptr;
bool g_wndInitSuccess = false;
HWND g_hWndMsg = nullptr;  // Published by ready event; cleared only after join.
UINT g_msgTaskbarCreated = 0;
IServiceProvider* g_pServiceProvider = nullptr;
IVirtualDesktopManagerInternal* g_pDesktopManager = nullptr;
IVirtualDesktopNotificationService* g_pNotificationService = nullptr;
class NotificationSink* g_pSink = nullptr;
DWORD g_dwCookie = 0;
bool g_registered = false;
bool g_busy = false;
bool g_stopping = false;
bool g_reconnect = false;
bool g_unsupported = false;
unsigned g_connectAttempts = 0;
std::atomic<bool> g_notificationPosted{false};
std::vector<std::wstring> g_oneDriveRoots;
std::wstring g_cacheDirectory;
std::map<std::wstring, ULONGLONG> g_retryAfter;
bool g_recoverOnStart = true;

bool IsInFolder(const std::wstring& path, const std::wstring& folder) {
    return path.size() > folder.size() &&
        _wcsnicmp(path.c_str(), folder.c_str(), folder.size()) == 0 &&
        (path[folder.size()] == L'\\' || path[folder.size()] == L'/');
}

void AddRoot(std::wstring root) {
    while (!root.empty() && (root.back() == L'\\' || root.back() == L'/')) root.pop_back();
    if (!root.empty()) g_oneDriveRoots.push_back(std::move(root));
}

void LoadRoots() {
    g_oneDriveRoots.clear();
    for (PCWSTR name : {L"OneDrive", L"OneDriveConsumer", L"OneDriveCommercial"}) {
        WCHAR path[32768];
        DWORD length = GetEnvironmentVariableW(name, path, ARRAYSIZE(path));
        if (length && length < ARRAYSIZE(path)) AddRoot(path);
    }
    HKEY accounts = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\OneDrive\\Accounts",
                      0, KEY_READ, &accounts) == ERROR_SUCCESS) {
        for (DWORD i = 0;; ++i) {
            WCHAR name[256]; DWORD length = ARRAYSIZE(name);
            LONG result = RegEnumKeyExW(accounts, i, name, &length, nullptr, nullptr, nullptr, nullptr);
            if (result == ERROR_NO_MORE_ITEMS) break;
            if (result != ERROR_SUCCESS) break;
            WCHAR path[32768]; DWORD bytes = sizeof(path);
            if (RegGetValueW(accounts, name, L"UserFolder", RRF_RT_REG_SZ,
                             nullptr, path, &bytes) == ERROR_SUCCESS) AddRoot(path);
        }
        RegCloseKey(accounts);
    }
}

bool InitializePrivateDirectory(PCWSTR storage) {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return false;
    DWORD size = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &size);
    if (!size) { CloseHandle(token); return false; }
    std::vector<BYTE> buffer(size);
    const BOOL obtained = GetTokenInformation(token, TokenUser, buffer.data(), size, &size);
    CloseHandle(token);
    if (!obtained) return false;
    PWSTR sid = nullptr;
    if (!ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(buffer.data())->User.Sid, &sid))
        return false;
    g_cacheDirectory = std::wstring(storage) + L"\\" + sid;
    std::wstring rules = std::wstring(L"D:P(A;OICI;FA;;;") + sid + L")(A;OICI;FA;;;SY)";
    LocalFree(sid);
    if (g_cacheDirectory.size() + 80 >= MAX_PATH) return false;
    PSECURITY_DESCRIPTOR sd = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(
            rules.c_str(), SDDL_REVISION_1, &sd, nullptr)) return false;
    SECURITY_ATTRIBUTES sa{sizeof(sa), sd, FALSE};
    bool ok = CreateDirectoryW(g_cacheDirectory.c_str(), &sa) || GetLastError() == ERROR_ALREADY_EXISTS;
    if (ok) {
        HANDLE dir = CreateFileW(g_cacheDirectory.c_str(), READ_CONTROL | WRITE_DAC |
            FILE_READ_ATTRIBUTES | FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
        BY_HANDLE_FILE_INFORMATION info{};
        PSID owner = nullptr;
        PSECURITY_DESCRIPTOR existing = nullptr;
        PACL acl = nullptr;
        BOOL present, defaulted;
        // Reject links and foreign-owned folders in the shared storage tree.
        ok = dir != INVALID_HANDLE_VALUE && GetFileInformationByHandle(dir, &info) &&
             (info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
             !(info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) &&
             GetSecurityInfo(dir, SE_FILE_OBJECT, OWNER_SECURITY_INFORMATION,
                             &owner, nullptr, nullptr, nullptr, &existing) == ERROR_SUCCESS &&
             owner && EqualSid(owner, reinterpret_cast<TOKEN_USER*>(buffer.data())->User.Sid) &&
             GetSecurityDescriptorDacl(sd, &present, &acl, &defaulted) && present && acl &&
             SetSecurityInfo(dir, SE_FILE_OBJECT, DACL_SECURITY_INFORMATION |
                 PROTECTED_DACL_SECURITY_INFORMATION, nullptr, nullptr, acl, nullptr) == ERROR_SUCCESS;
        if (existing) LocalFree(existing);
        if (dir != INVALID_HANDLE_VALUE) CloseHandle(dir);
    }
    LocalFree(sd);
    return ok;
}

bool InitializeCache() {
    WCHAR storage[MAX_PATH];
    size_t length = Wh_GetModStoragePath(storage, ARRAYSIZE(storage));
    if (!length || length >= ARRAYSIZE(storage)) return false;
    int result = SHCreateDirectoryExW(nullptr, storage, nullptr);
    return (result == ERROR_SUCCESS || result == ERROR_ALREADY_EXISTS) &&
           InitializePrivateDirectory(storage);
}

bool IsOneDrivePicture(const std::wstring& path) {
    if (IsInFolder(path, g_cacheDirectory)) return false;
    return std::any_of(g_oneDriveRoots.begin(), g_oneDriveRoots.end(),
                      [&](const auto& root) { return IsInFolder(path, root); });
}

// Snapshot the source, then name the local immutable copy by its SHA-256.
// This preserves original bytes and deduplicates equal images across desktops.
bool CachePicture(const std::wstring& source, std::wstring& destination) {
    if (g_cacheDirectory.empty()) return false;
    const auto extension = source.substr(source.find_last_of(L'.'));
    WCHAR temporary[MAX_PATH];
    if (!GetTempFileNameW(g_cacheDirectory.c_str(), L"wpt", 0, temporary)) return false;
    bool success = false;
    HCRYPTPROV provider = 0;
    HCRYPTHASH hash = 0;
    HANDLE file = INVALID_HANDLE_VALUE;
    do {
        // May hydrate an online-only source. All I/O runs outside Explorer.
        if (!CryptAcquireContextW(&provider, nullptr, nullptr, PROV_RSA_AES, CRYPT_VERIFYCONTEXT)) break;
        if (!CryptCreateHash(provider, CALG_SHA_256, 0, 0, &hash)) break;
        file = CreateFileW(source.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                           FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
        if (file == INVALID_HANDLE_VALUE) break;
        // Keep the private temp file's inherited ACL instead of copying source permissions.
        HANDLE output = CreateFileW(temporary, GENERIC_WRITE, 0, nullptr, TRUNCATE_EXISTING,
                                    FILE_ATTRIBUTE_NORMAL, nullptr);
        if (output == INVALID_HANDLE_VALUE) break;
        DWORD total = 0;
        BYTE buffer[65536]; DWORD read = 0; bool hashed = true;
        for (;;) {
            if (!ReadFile(file, buffer, sizeof(buffer), &read, nullptr)) { hashed = false; break; }
            if (!read) break;
            DWORD written = 0;
            total += read;
            if (total > 128 * 1024 * 1024 || !WriteFile(output, buffer, read, &written, nullptr) ||
                written != read || !CryptHashData(hash, buffer, read, 0)) { hashed = false; break; }
        }
        CloseHandle(output);
        CloseHandle(file); file = INVALID_HANDLE_VALUE;
        if (!hashed || !total) break;
        BYTE digest[32]; DWORD length = sizeof(digest);
        if (!CryptGetHashParam(hash, HP_HASHVAL, digest, &length, 0)) break;
        std::wstring name;
        for (BYTE byte : digest) {
            name += L"0123456789abcdef"[byte >> 4];
            name += L"0123456789abcdef"[byte & 15];
        }
        destination = g_cacheDirectory + L"\\" + name + extension;
        // The temporary file is fully written before publishing the cached path.
        if (!MoveFileExW(temporary, destination.c_str(), MOVEFILE_REPLACE_EXISTING)) break;
        success = true;
    } while (false);
    if (file != INVALID_HANDLE_VALUE) CloseHandle(file);
    if (hash) CryptDestroyHash(hash);
    if (provider) CryptReleaseContext(provider, 0);
    if (!success) DeleteFileW(temporary);
    return success;
}

void QueueChange(HWND hwnd) {
    if (!g_notificationPosted.exchange(true) &&
        !PostMessageW(hwnd, WM_APP_DESKTOPS_CHANGED, 0, 0)) {
        g_notificationPosted = false;
    }
}

bool IsDisconnectedHr(HRESULT hr) {
    return hr == RPC_E_DISCONNECTED || hr == CO_E_OBJNOTCONNECTED ||
        hr == HRESULT_FROM_WIN32(RPC_S_SERVER_UNAVAILABLE) ||
        hr == HRESULT_FROM_WIN32(RPC_S_CALL_FAILED);
}

void CheckResult(HRESULT hr) {
    if (IsDisconnectedHr(hr)) g_reconnect = true;
}

template<typename T> struct ComPtr {
    T* p = nullptr;
    ~ComPtr() { if (p) p->Release(); }
    T* operator->() const { return p; }
    ComPtr() = default;
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;
};

HRESULT ReadWallpaper(IVirtualDesktop* desktop, std::wstring& path) {
    HSTRING value = nullptr;
    HRESULT hr = desktop->GetWallpaperPath(&value);
    if (SUCCEEDED(hr)) {
        UINT32 length = 0;
        PCWSTR raw = WindowsGetStringRawBuffer(value, &length);
        path.assign(raw, length);
    }
    WindowsDeleteString(value);
    CheckResult(hr);
    return hr;
}

bool SupportedPicture(const std::wstring& name) {
    auto dot = name.find_last_of(L'.');
    if (dot == std::wstring::npos) return false;
    for (PCWSTR ext : {L".png", L".jpg", L".jpeg", L".bmp", L".webp"})
        if (!_wcsicmp(name.c_str() + dot, ext)) return true;
    return false;
}

std::wstring CopyKey(const std::wstring& path) {
    if (!IsInFolder(path, g_cacheDirectory)) return {};
    auto name = path.substr(g_cacheDirectory.size() + 1);
    if (name.find(L'.') != 64 || !SupportedPicture(name) ||
        name.find_first_not_of(L"0123456789abcdef") != 64) return {};
    CharLowerBuffW(name.data(), static_cast<DWORD>(name.size()));
    return g_cacheDirectory.substr(g_cacheDirectory.rfind(L'\\') + 1) + L"-" + name;
}

void CleanCache(const std::vector<std::wstring>& used) {
    WIN32_FIND_DATAW data{};
    HANDLE search = FindFirstFileW((g_cacheDirectory + L"\\*").c_str(), &data);
    if (search == INVALID_HANDLE_VALUE) return;
    do {
        if (data.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) continue;
        std::wstring name = data.cFileName;
        bool picture = name.find(L'.') == 64 && SupportedPicture(name) &&
                       name.find_first_not_of(L"0123456789abcdef") == 64;
        bool temp = name.starts_with(L"wpt") && name.ends_with(L".tmp") &&
                    name.size() >= 8 && name.size() <= 11 &&
                    name.find_first_not_of(L"0123456789abcdefABCDEF", 3) == name.size() - 4;
        if (!picture && !temp) continue;
        auto path = g_cacheDirectory + L"\\" + name;
        if (std::none_of(used.begin(), used.end(), [&](const auto& item) {
                return !_wcsicmp(path.c_str(), item.c_str());
            })) {
            if (data.dwFileAttributes & FILE_ATTRIBUTE_READONLY)
                SetFileAttributesW(path.c_str(), FILE_ATTRIBUTE_NORMAL);
            if (DeleteFileW(path.c_str()) && picture) Wh_DeleteValue(CopyKey(path).c_str());
        }
    } while (FindNextFileW(search, &data));
    FindClose(search);
}

std::wstring ReadMapping(PCWSTR key) {
    std::wstring value(32768 + MAX_PATH + 2, L'\0');
    value.resize(Wh_GetStringValue(key, value.data(), value.size()));
    return value;
}

bool Assign(IVirtualDesktopManagerInternal* manager, IVirtualDesktop* desktop,
            const std::wstring& expected, const std::wstring& target) {
    std::wstring latest;
    if (FAILED(ReadWallpaper(desktop, latest)) || latest != expected || g_reconnect) return false;
    HSTRING value = nullptr;
    if (FAILED(WindowsCreateString(target.c_str(), static_cast<UINT32>(target.size()), &value))) return false;
    HRESULT hr = manager->SetDesktopWallpaper(desktop, value);
    WindowsDeleteString(value);
    CheckResult(hr);
    return SUCCEEDED(hr);
}

// Prefer the desktop's exact original when identical images have different
// source paths. An inherited copy has no such record, so use the copy index.
bool Restore(IVirtualDesktopManagerInternal* manager, IVirtualDesktop* desktop,
             PCWSTR key, const std::wstring& current) {
    auto record = ReadMapping(key);
    auto split = record.find(L'|');
    auto copyKey = CopyKey(current);
    if (copyKey.empty()) return true;
    bool exact = split != std::wstring::npos && record.substr(split + 1) == current;
    auto original = exact ? record.substr(0, split) : ReadMapping(copyKey.c_str());
    if (original.empty()) return false;
    if (exact && ReadMapping(copyKey.c_str()).empty())
        Wh_SetStringValue(copyKey.c_str(), original.c_str());
    DWORD attrs = GetFileAttributesW(original.c_str());
    std::wstring confirmed;
    if (attrs != INVALID_FILE_ATTRIBUTES && !(attrs & FILE_ATTRIBUTE_DIRECTORY) &&
        Assign(manager, desktop, current, original) &&
        SUCCEEDED(ReadWallpaper(desktop, confirmed)) && confirmed == original)
        Wh_DeleteValue(key);
    return true;
}

void ApplyAllWallpapers(IVirtualDesktopManagerInternal* manager, bool unload = false) {
    ComPtr<IObjectArray> desktops;
    HRESULT hr = manager->GetDesktops(&desktops.p);
    CheckResult(hr);
    if (FAILED(hr) || !desktops.p) return;
    UINT count = 0;
    hr = desktops->GetCount(&count);
    CheckResult(hr);
    if (FAILED(hr) || !count) return;
    bool complete = true;
    struct Unmapped { UINT index; std::wstring key, path; };
    std::vector<Unmapped> unmapped;
    std::vector<std::wstring> used;
    std::map<std::wstring, ULONGLONG> retries;
    for (UINT i = 0; i < count && !g_reconnect; ++i) {
        ComPtr<IVirtualDesktop> desktop;
        hr = desktops->GetAt(i, IID_IVirtualDesktop, (void**)&desktop.p);
        CheckResult(hr);
        if (FAILED(hr) || !desktop.p) { complete = false; continue; }
        GUID id{};
        hr = desktop->GetId(&id);
        CheckResult(hr);
        WCHAR key[40];
        std::wstring source;
        if (FAILED(hr) || !StringFromGUID2(id, key, ARRAYSIZE(key)) ||
            FAILED(ReadWallpaper(desktop.p, source))) { complete = false; continue; }
        if (IsInFolder(source, g_cacheDirectory)) {
            used.push_back(source);
            if ((unload || g_recoverOnStart) && !Restore(manager, desktop.p, key, source))
                unmapped.push_back({i, key, source});
            continue;
        }
        if (unload || g_recoverOnStart || !IsOneDrivePicture(source) || !SupportedPicture(source)) continue;
        auto retry = g_retryAfter.find(source);
        if (retry != g_retryAfter.end() && GetTickCount64() < retry->second) {
            retries[source] = retry->second;
            continue;
        }
        WIN32_FILE_ATTRIBUTE_DATA attrs{};
        if (!GetFileAttributesExW(source.c_str(), GetFileExInfoStandard, &attrs)) {
            DWORD error = GetLastError();
            if (error != ERROR_FILE_NOT_FOUND && error != ERROR_PATH_NOT_FOUND)
                retries[source] = GetTickCount64() + 30000;
            continue;
        }
        if ((attrs.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || attrs.nFileSizeHigh ||
            !attrs.nFileSizeLow || attrs.nFileSizeLow > 128 * 1024 * 1024) continue;
        std::wstring cached;
        if (!CachePicture(source, cached)) {
            retries[source] = GetTickCount64() + 30000;
            continue;
        }
        used.push_back(cached);
        auto record = source + L"|" + cached;
        auto copyKey = CopyKey(cached);
        if (copyKey.empty() || !Wh_SetStringValue(copyKey.c_str(), source.c_str()) ||
            ReadMapping(copyKey.c_str()) != source ||
            !Wh_SetStringValue(key, record.c_str()) || ReadMapping(key) != record ||
            !Assign(manager, desktop.p, source, cached)) {
            retries[source] = GetTickCount64() + 30000;
            continue;
        }
    }
    // Older versions only recorded desktop GUIDs. A later desktop may have
    // supplied the missing copy index during this same recovery pass.
    for (const auto& item : unmapped) {
        if (g_reconnect) break;
        ComPtr<IVirtualDesktop> desktop;
        hr = desktops->GetAt(item.index, IID_IVirtualDesktop, (void**)&desktop.p);
        CheckResult(hr);
        GUID id{};
        WCHAR key[40];
        if (SUCCEEDED(hr) && desktop.p && SUCCEEDED(desktop->GetId(&id)) &&
            StringFromGUID2(id, key, ARRAYSIZE(key)) && key == item.key)
            Restore(manager, desktop.p, key, item.path);
    }
    if (unload || g_reconnect) return;
    if (complete) CleanCache(used);
    if (g_recoverOnStart) {
        g_recoverOnStart = false;
        SetTimer(g_hWndMsg, TIMER_SYNC, 750, nullptr);
        return;
    }
    g_retryAfter.swap(retries);
    KillTimer(g_hWndMsg, TIMER_RETRY);
    if (!g_retryAfter.empty()) {
        auto earliest = std::min_element(g_retryAfter.begin(), g_retryAfter.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; })->second;
        auto now = GetTickCount64();
        SetTimer(g_hWndMsg, TIMER_RETRY, earliest > now ? static_cast<UINT>(earliest - now) : 1, nullptr);
    }
}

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
        if (m_hWndTarget) QueueChange(m_hWndTarget);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyBegin(IVirtualDesktop*, IVirtualDesktop*) override {
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyFailed(IVirtualDesktop*, IVirtualDesktop*) override {
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyed(IVirtualDesktop*, IVirtualDesktop*) override {
        if (m_hWndTarget) QueueChange(m_hWndTarget);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopMoved(IVirtualDesktop*, INT64, INT64) override {
        if (m_hWndTarget) QueueChange(m_hWndTarget);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopNameChanged(IVirtualDesktop*, HSTRING) override {
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE ViewVirtualDesktopChanged(IApplicationView*) override {
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE CurrentVirtualDesktopChanged(IVirtualDesktop*, IVirtualDesktop*) override {
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopWallpaperChanged(IVirtualDesktop*, HSTRING) override {
        if (m_hWndTarget) QueueChange(m_hWndTarget);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopSwitched(IVirtualDesktop*) override {
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE RemoteVirtualDesktopConnected(IVirtualDesktop*) override {
        return S_OK;
    }
};

void DisconnectShell() {
    if (g_pNotificationService && g_registered) {
        g_pNotificationService->Unregister(g_dwCookie);
        g_dwCookie = 0;
        g_registered = false;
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
}

HRESULT ConnectShell() {
    DisconnectShell();
    if (!GetShellWindow()) return HRESULT_FROM_WIN32(ERROR_NOT_READY);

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
        DisconnectShell();
        return hrReg;
    }

    g_registered = true;
    return S_OK;
}

// Broadcasts/callbacks only schedule work. No COM calls on the sender's stack.
LRESULT CALLBACK MessageWindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (g_stopping) return DefWindowProcW(hwnd, msg, wp, lp);
    if (msg == g_msgTaskbarCreated && g_msgTaskbarCreated) {
        g_reconnect = true;
        g_connectAttempts = 0;
        if (!g_unsupported) SetTimer(hwnd, TIMER_CONNECT, 5000, nullptr);
        return 0;
    }
    switch (msg) {
        case WM_APP_DESKTOPS_CHANGED:
            g_notificationPosted = false;
            [[fallthrough]];
        case WM_THEMECHANGED:
        case WM_SETTINGCHANGE:
            SetTimer(hwnd, TIMER_SYNC, 750, nullptr);
            return 0;
        case WM_APP_RELOAD_SETTINGS:
            SetTimer(hwnd, TIMER_SYNC, 750, nullptr);
            return 0;
        case WM_TIMER:
            if (g_busy) return 0;
            g_busy = true;
            if (wp == TIMER_CONNECT) {
                KillTimer(hwnd, TIMER_CONNECT);
                g_reconnect = false;
                if (g_unsupported || g_connectAttempts >= 6) { g_busy = false; return 0; }
                ++g_connectAttempts;
                HRESULT hr = ConnectShell();
                if (SUCCEEDED(hr)) {
                    g_connectAttempts = 0;
                    SetTimer(hwnd, TIMER_SYNC, 750, nullptr);
                } else {
                    DisconnectShell();
                    Wh_Log(L"Shell connect attempt %u failed: 0x%08X", g_connectAttempts, hr);
                    g_unsupported = hr == E_NOINTERFACE;
                    if (hr != E_NOINTERFACE && g_connectAttempts < 6)
                        SetTimer(hwnd, TIMER_CONNECT, 5000, nullptr);
                }
            } else if (wp == TIMER_SYNC || wp == TIMER_RETRY) {
                KillTimer(hwnd, wp);
                if (g_pDesktopManager && !g_reconnect) ApplyAllWallpapers(g_pDesktopManager);
            }
            if (g_reconnect) {
                // Release proxies only after the outer COM operation has returned.
                DisconnectShell();
                g_reconnect = false;
                if (!g_unsupported && g_connectAttempts < 6) SetTimer(hwnd, TIMER_CONNECT, 5000, nullptr);
            }
            g_busy = false;
            return 0;
        case WM_CLOSE:
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(hrCo)) {
        SetEvent(g_hWndReadyEvent);
        return 1;
    }
    HINSTANCE hModInst = reinterpret_cast<HINSTANCE>(&__ImageBase);

    WNDCLASSW wc = {0};
    wc.lpfnWndProc = MessageWindowProc;
    wc.hInstance = hModInst;
    wc.lpszClassName = L"Windhawk_OneDriveWallpaperPreview_MsgWnd";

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
    if (!InitializeCache()) {
        Wh_Log(L"Cannot initialize Windhawk wallpaper cache");
        SetEvent(g_hWndReadyEvent);
        DestroyWindow(g_hWndMsg);
        UnregisterClassW(wc.lpszClassName, hModInst);
        CoUninitialize();
        return 1;
    }
    g_wndInitSuccess = true;
    if (g_hWndReadyEvent) {
        SetEvent(g_hWndReadyEvent);
    }

    LoadRoots();


    // Start event-driven connection attempt without blocking message processing
    SetTimer(g_hWndMsg, TIMER_CONNECT, 50, nullptr);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    g_stopping = true;
    if (g_pDesktopManager && !g_reconnect) ApplyAllWallpapers(g_pDesktopManager, true);
    // Unregister callbacks and release proxies on their owning apartment.
    if (g_hWndMsg) {
        KillTimer(g_hWndMsg, TIMER_CONNECT);
        KillTimer(g_hWndMsg, TIMER_SYNC);
        KillTimer(g_hWndMsg, TIMER_RETRY);
    }
    DisconnectShell();

    if (g_hWndMsg) {
        DestroyWindow(g_hWndMsg);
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
    Wh_Log(L"Initializing OneDrive Task View Wallpaper Fix (Dedicated Tool Mod)");

    // RtlGetVersion is not affected by application compatibility manifests.
    using RtlGetVersion_t = LONG(WINAPI*)(OSVERSIONINFOW*);
    auto getVersion = reinterpret_cast<RtlGetVersion_t>(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion"));
    OSVERSIONINFOW version{sizeof(version)};
    if (!getVersion || getVersion(&version) < 0 || version.dwMajorVersion != 10 ||
        version.dwBuildNumber < 26100) {
        Wh_Log(L"Requires Windows 11 build 26100+ and compatible private COM interfaces");
        return FALSE;
    }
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
    Wh_Log(L"Uninitializing OneDrive Task View Wallpaper Fix");

    if (g_hWorkerThread) {
        if (g_hWndMsg) {
            PostMessageW(g_hWndMsg, WM_QUIT, 0, 0);
        }
        WaitForSingleObject(g_hWorkerThread, INFINITE);
        CloseHandle(g_hWorkerThread);
        g_hWorkerThread = nullptr;
        g_hWndMsg = nullptr;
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

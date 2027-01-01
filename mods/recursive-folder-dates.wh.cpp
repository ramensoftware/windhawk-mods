// ==WindhawkMod==
// @id              recursive-folder-dates
// @name            Recursive Folder Dates
// @description     Show a folder's true latest activity: its Date modified becomes the newest file deep inside, at any level. Display only, nothing is written to disk.
// @version         1.0.0
// @author          Roberto Gogoni
// @github          https://github.com/robertogogoni
// @include         explorer.exe
// @include         OneCommander.exe
// @architecture    x86-64
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Recursive Folder Dates

Show each folder's true latest activity in the **Date modified** column: the
newest file or subfolder deep inside it, at any level (recursive folder date).
Display only, nothing is written to disk.

By default, Windows only updates a folder's **Date modified** when direct
children are created, deleted, or renamed inside that folder. Editing a file
two or more levels deep leaves the parent folders showing an older timestamp.

This mod intercepts directory listings in memory and displays the most recent
modification date found anywhere inside each folder, **without modifying any
timestamps on disk**.

## Supported file managers

Out of the box, the mod targets:

* **File Explorer** (`explorer.exe`)
* **OneCommander** (`OneCommander.exe`)

To enable the mod in additional file managers (for example Total Commander,
Directory Opus, Files, or Q-Dir):

1. Open this mod in Windhawk and switch to the **Advanced** tab.
2. Add the program's 64-bit executable name (such as `TOTALCMD64.EXE`) to the
   **Custom process inclusion list**.
3. Click **Save**.

This mod is built for 64-bit processes only.

## How dates are computed

### Via "Everything" integration (recommended, enabled by default)

If [Everything](https://www.voidtools.com/) (1.4 or 1.5) is running with
**Index date modified** and **Fast date modified sort** enabled, the mod
queries Everything over its local IPC for the single newest item under each
folder. Within the configured time budget for each directory query, results
appear immediately on the first view; any remaining folders in very large
directories are resolved in the background and cached.

To configure Everything:

1. Open **Everything** and go to **Tools > Options > Indexes**.
2. Enable **Index date modified** and **Fast date modified sort**.
3. Click **OK**.

### Bounded background scan fallback

When Everything is not running or does not return a date for a path, an
optional background worker performs a bounded recursive scan (limited by depth,
item count, and time per folder) and stores the result in an in-memory LRU
cache. Directory listings never block waiting for a disk scan; once cached,
the updated date appears on the next refresh or view update.

## Settings

Settings are grouped in the mod's Settings tab. Changes apply immediately;
refresh the folder view if a date does not update at once.

### Everything integration

* **Use Everything integration:** Query a running Everything instance for
  recursive folder dates. Recommended; leave this on when Everything is
  installed.
* **Synchronous IPC budget per listing (ms):** How long one directory query may
  wait for Everything before remaining folders are resolved in the background.
  Set to 0 to always query in the background.
* **Per-query IPC timeout (ms):** How long to wait for a single Everything
  reply.

### Fallback background scan

* **Enable fallback background scan:** Scan folders on a background thread when
  Everything is unavailable or has no indexed date.
* **Maximum recursion depth**, **Maximum items per folder**, and **Maximum scan
  time per folder (ms):** Limits for that background scan.

### Cache

* **Cache TTL (seconds):** How long a computed folder date is treated as fresh.
  After that, the last known date stays visible while a background refresh
  runs.
* **Maximum cached folders:** How many folder dates are kept in memory.

### Scope and exclusions

* **Include network drives and UNC paths:** Off by default.
* **Include removable and optical drives:** Off by default.
* **Follow symlinks and junctions:** Off by default, to avoid cycles and
  repeated scans of the same folders.
* **Excluded folder names:** Folder names skipped when showing or scanning
  recursive dates. Defaults: `.git`, `node_modules`, `$RECYCLE.BIN`,
  `System Volume Information`.

## Limitations

* **Display-only:** NTFS folder timestamps on disk are never modified.
* **Everything is recommended:** Without Everything, dates come from the
  bounded background scan and may appear after a refresh, and very large trees
  can hit the scan limits.
* **Apps that preserve folder timestamps on copy:** In File Explorer, copy and
  move operations are left on the raw NTFS dates when the shell copy engine can
  be identified. Other file managers, including OneCommander, may still read
  the displayed recursive date if they preserve folder modification dates.
* **Sync and backup tools:** Sync clients (OneDrive, Google Drive, Dropbox) and
  backup tools are not targeted by default so they continue seeing real NTFS
  timestamps.
* **Skipped by default:** Reparse points (symlinks/junctions), network shares,
  removable drives, and common noisy folders (`.git`, `node_modules`,
  `$RECYCLE.BIN`, `System Volume Information`) are skipped unless enabled in
  settings.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- everythingIntegration:
  - enabled: true
    $name: Use Everything integration
    $description: >-
      Query a running Everything instance (1.4 or 1.5) for instant recursive
      folder dates before falling back to disk scanning.
  - syncBudgetMs: 40
    $name: Synchronous IPC budget per listing (ms)
    $description: >-
      Maximum time spent waiting on Everything IPC during a single directory
      listing call before deferring remaining folders to the background queue.
      Set to 0 to always query in the background.
  - ipcTimeoutMs: 150
    $name: Per-query IPC timeout (ms)
    $description: >-
      Timeout for a single Everything IPC request before aborting.
  $name: Everything integration
- fallbackScan:
  - enabled: true
    $name: Enable fallback background scan
    $description: >-
      Scan folders on a background thread when Everything is unavailable or
      returns no indexed date.
  - maxDepth: 12
    $name: Maximum recursion depth
    $description: Maximum subfolder nesting depth scanned during fallback.
  - maxItems: 5000
    $name: Maximum items per folder
    $description: Maximum number of files and subfolders inspected per folder.
  - maxTimeMs: 250
    $name: Maximum scan time per folder (ms)
    $description: Time limit for scanning a single folder in the background.
  $name: Fallback background scan
- cache:
  - ttlSeconds: 30
    $name: Cache TTL (seconds)
    $description: How long computed folder dates stay cached in memory.
  - maxEntries: 4096
    $name: Maximum cached folders
    $description: Maximum number of folder entries kept in the LRU cache.
  $name: Cache
- scope:
  - includeNetworkDrives: false
    $name: Include network drives and UNC paths
    $description: Enable recursive date lookup for remote shares.
  - includeRemovableDrives: false
    $name: Include removable and optical drives
    $description: Enable recursive date lookup for USB and optical media.
  - followReparsePoints: false
    $name: Follow symlinks and junctions
    $description: >-
      Include reparse point folders. Disabled by default to avoid cycles and
      redundant scans.
  - excludedFolders:
    - .git
    - node_modules
    - $RECYCLE.BIN
    - System Volume Information
    $name: Excluded folder names
    $description: >-
      Case-insensitive folder names to skip when displaying or scanning
      recursive dates.
  $name: Scope and exclusions
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <winternl.h>

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwctype>
#include <deque>
#include <list>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

// ---------------------------------------------------------------------------
// NT directory query definitions
// ---------------------------------------------------------------------------

constexpr NTSTATUS kStatusSuccess = 0x00000000;

// FILE_INFORMATION_CLASS values that expose LastWriteTime + FileName.
constexpr ULONG kFileDirectoryInformation = 1;
constexpr ULONG kFileFullDirectoryInformation = 2;
constexpr ULONG kFileBothDirectoryInformation = 3;
constexpr ULONG kFileIdBothDirectoryInformation = 37;
constexpr ULONG kFileIdFullDirectoryInformation = 38;
constexpr ULONG kFileIdExtdDirectoryInformation = 60;
constexpr ULONG kFileIdExtdBothDirectoryInformation = 63;

struct DirInfoPrefix {
    ULONG NextEntryOffset;
    ULONG FileIndex;
    LARGE_INTEGER CreationTime;
    LARGE_INTEGER LastAccessTime;
    LARGE_INTEGER LastWriteTime;
    LARGE_INTEGER ChangeTime;
    LARGE_INTEGER EndOfFile;
    LARGE_INTEGER AllocationSize;
    ULONG FileAttributes;
    ULONG FileNameLength;
};

static_assert(sizeof(DirInfoPrefix) == 64, "DirInfoPrefix size mismatch");

// Returns the byte offset of the WCHAR FileName[] field, or 0 if unsupported.
size_t GetFileNameOffset(ULONG fileInformationClass) {
    switch (fileInformationClass) {
        case kFileDirectoryInformation:
            return 64;
        case kFileFullDirectoryInformation:
            return 68;
        case kFileBothDirectoryInformation:
            return 94;
        case kFileIdFullDirectoryInformation:
            return 80;
        case kFileIdExtdDirectoryInformation:
            return 88;
        case kFileIdBothDirectoryInformation:
            return 104;
        case kFileIdExtdBothDirectoryInformation:
            return 114;
        default:
            return 0;
    }
}

using NtQueryDirectoryFile_t =
    NTSTATUS(NTAPI*)(HANDLE FileHandle,
                     HANDLE Event,
                     PIO_APC_ROUTINE ApcRoutine,
                     PVOID ApcContext,
                     PIO_STATUS_BLOCK IoStatusBlock,
                     PVOID FileInformation,
                     ULONG Length,
                     FILE_INFORMATION_CLASS FileInformationClass,
                     BOOLEAN ReturnSingleEntry,
                     PUNICODE_STRING FileName,
                     BOOLEAN RestartScan);

using NtQueryDirectoryFileEx_t =
    NTSTATUS(NTAPI*)(HANDLE FileHandle,
                     HANDLE Event,
                     PIO_APC_ROUTINE ApcRoutine,
                     PVOID ApcContext,
                     PIO_STATUS_BLOCK IoStatusBlock,
                     PVOID FileInformation,
                     ULONG Length,
                     FILE_INFORMATION_CLASS FileInformationClass,
                     ULONG QueryFlags,
                     PUNICODE_STRING FileName);

NtQueryDirectoryFile_t NtQueryDirectoryFile_Original = nullptr;
NtQueryDirectoryFileEx_t NtQueryDirectoryFileEx_Original = nullptr;
decltype(&GetFileAttributesExW) GetFileAttributesExW_Original = nullptr;

// ---------------------------------------------------------------------------
// Everything IPC protocol (subset of Everything_IPC.h, Copyright David
// Carpenter)
// ---------------------------------------------------------------------------

constexpr PCWSTR kEverythingWndClass = L"EVERYTHING_TASKBAR_NOTIFICATION";
constexpr PCWSTR kEverythingWndClass15a =
    L"EVERYTHING_TASKBAR_NOTIFICATION_(1.5a)";

constexpr DWORD kEverythingIpcMatchPath = 0x00000004;
constexpr ULONG_PTR kEverythingIpcCopyDataQuery2W = 18;
constexpr DWORD kEverythingIpcSortDateModifiedDesc = 14;
constexpr DWORD kEverythingIpcRequestDateModified = 0x00000040;
constexpr ULONGLONG kEverythingUnknownDate = 0xFFFFFFFFFFFFFFFFULL;

struct EverythingIpcQuery2 {
    DWORD reply_hwnd;
    DWORD reply_copydata_message;
    DWORD search_flags;
    DWORD offset;
    DWORD max_results;
    DWORD request_flags;
    DWORD sort_type;
};

struct EverythingIpcList2 {
    DWORD totitems;
    DWORD numitems;
    DWORD offset;
    DWORD request_flags;
    DWORD sort_type;
};

struct EverythingIpcItem2 {
    DWORD flags;
    DWORD data_offset;
};

// ---------------------------------------------------------------------------
// Mod settings & global state
// ---------------------------------------------------------------------------

struct ModSettings {
    bool everythingEnabled = true;
    DWORD syncBudgetMs = 40;
    DWORD ipcTimeoutMs = 150;

    bool fallbackEnabled = true;
    int maxDepth = 12;
    int maxItems = 5000;
    DWORD maxTimeMs = 250;

    DWORD cacheTtlMs = 30000;
    size_t cacheMaxEntries = 4096;

    bool includeNetworkDrives = false;
    bool includeRemovableDrives = false;
    bool followReparsePoints = false;
    std::unordered_set<std::wstring> excludedFoldersLower;
};

std::mutex g_settingsMutex;
std::shared_ptr<const ModSettings> g_settings;

std::atomic<bool> g_unloading{false};
std::atomic<int> g_hookRefCount{0};

thread_local bool g_inHook = false;
thread_local int g_copyEngineDepth = 0;

struct HookGuard {
    bool active = false;
    HookGuard() {
        if (!g_inHook && !g_unloading.load(std::memory_order_acquire)) {
            g_inHook = true;
            g_hookRefCount.fetch_add(1, std::memory_order_acq_rel);
            active = true;
        }
    }
    ~HookGuard() {
        if (active) {
            g_hookRefCount.fetch_sub(1, std::memory_order_acq_rel);
            g_inHook = false;
        }
    }
};

// ---------------------------------------------------------------------------
// String & path helpers
// ---------------------------------------------------------------------------

std::wstring ToLower(std::wstring_view sv) {
    std::wstring out;
    out.reserve(sv.size());
    for (wchar_t ch : sv) {
        out.push_back(static_cast<wchar_t>(std::towlower(ch)));
    }
    return out;
}

std::wstring NormalizeDosPath(std::wstring_view raw) {
    constexpr std::wstring_view kUncPrefix = L"\\\\?\\UNC\\";
    constexpr std::wstring_view kLocalPrefix = L"\\\\?\\";

    std::wstring result;
    if (raw.starts_with(kUncPrefix)) {
        result.reserve(raw.size() - kUncPrefix.size() + 2);
        result.append(L"\\\\");
        result.append(raw.substr(kUncPrefix.size()));
    } else if (raw.starts_with(kLocalPrefix)) {
        result.assign(raw.substr(kLocalPrefix.size()));
    } else {
        result.assign(raw);
    }

    // Trim trailing backslashes except for drive roots like "C:\"
    while (result.size() > 3 && result.back() == L'\\') {
        result.pop_back();
    }
    return result;
}

void ResolveSubstDrive(std::wstring& path) {
    if (path.size() < 2 || path[1] != L':') {
        return;
    }

    wchar_t drive[3] = {path[0], L':', L'\0'};
    wchar_t target[512];
    DWORD len =
        QueryDosDeviceW(drive, target, static_cast<DWORD>(std::size(target)));
    if (len == 0) {
        return;
    }

    std::wstring_view mapped(target);
    constexpr std::wstring_view kDosPrefix = L"\\??\\";
    if (mapped.starts_with(kDosPrefix)) {
        mapped.remove_prefix(kDosPrefix.size());
    }

    // A normal volume maps to \Device\HarddiskVolume..., which is not a DOS
    // path. Only subst drives map to another DOS path such as D:\folder.
    if (mapped.size() < 2 || mapped[1] != L':') {
        return;
    }

    std::wstring resolved(mapped);
    if (path.size() > 2) {
        if (resolved.back() != L'\\' && path[2] != L'\\') {
            resolved.push_back(L'\\');
        }
        resolved.append(path.substr(2));
    }
    path = NormalizeDosPath(resolved);
}

bool BuildAttributeLookupPath(LPCWSTR input, std::wstring& outPath) {
    wchar_t stackBuf[MAX_PATH];
    DWORD len = GetFullPathNameW(input, MAX_PATH, stackBuf, nullptr);
    if (len == 0) {
        outPath = NormalizeDosPath(input);
    } else if (len < MAX_PATH) {
        outPath = NormalizeDosPath(std::wstring_view(stackBuf, len));
    } else {
        std::wstring dynBuf(len, L'\0');
        DWORD len2 = GetFullPathNameW(input, len, dynBuf.data(), nullptr);
        if (len2 == 0 || len2 >= len) {
            return false;
        }
        outPath = NormalizeDosPath(std::wstring_view(dynBuf.data(), len2));
    }

    if (outPath.empty()) {
        return false;
    }
    ResolveSubstDrive(outPath);
    return !outPath.empty();
}

bool GetDirectoryPathFromHandle(HANDLE hDir, std::wstring& outPath);

bool TryGetFinalDosPath(const std::wstring& path,
                        bool followReparsePoints,
                        std::wstring& outPath) {
    DWORD flags = FILE_FLAG_BACKUP_SEMANTICS;
    if (!followReparsePoints) {
        flags |= FILE_FLAG_OPEN_REPARSE_POINT;
    }

    HANDLE handle = CreateFileW(
        path.c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr, OPEN_EXISTING, flags, nullptr);
    if (handle == INVALID_HANDLE_VALUE) {
        return false;
    }

    bool ok = GetDirectoryPathFromHandle(handle, outPath);
    CloseHandle(handle);
    return ok;
}

bool IsPathAllowedByScope(const std::wstring& path, const ModSettings& cfg) {
    if (path.size() < 2) {
        return false;
    }

    // UNC path (\\server\share)
    if (path[0] == L'\\' && path[1] == L'\\') {
        return cfg.includeNetworkDrives;
    }

    // Drive letter path (X:\...)
    if (path.size() >= 3 && path[1] == L':' && path[2] == L'\\') {
        wchar_t root[4] = {path[0], L':', L'\\', L'\0'};
        UINT driveType = GetDriveTypeW(root);
        if (driveType == DRIVE_REMOTE) {
            return cfg.includeNetworkDrives;
        }
        if (driveType == DRIVE_REMOVABLE || driveType == DRIVE_CDROM) {
            return cfg.includeRemovableDrives;
        }
        return driveType == DRIVE_FIXED || driveType == DRIVE_RAMDISK;
    }

    return false;
}

bool IsExcludedFolderName(std::wstring_view name, const ModSettings& cfg) {
    if (cfg.excludedFoldersLower.empty()) {
        return false;
    }
    return cfg.excludedFoldersLower.contains(ToLower(name));
}

bool GetDirectoryPathFromHandle(HANDLE hDir, std::wstring& outPath) {
    wchar_t stackBuf[MAX_PATH + 32];
    DWORD len = GetFinalPathNameByHandleW(
        hDir, stackBuf, static_cast<DWORD>(std::size(stackBuf)),
        FILE_NAME_NORMALIZED | VOLUME_NAME_DOS);
    if (len == 0) {
        return false;
    }
    if (len < std::size(stackBuf)) {
        outPath = NormalizeDosPath(std::wstring_view(stackBuf, len));
        return !outPath.empty();
    }

    std::wstring dynBuf(len + 1, L'\0');
    DWORD len2 = GetFinalPathNameByHandleW(
        hDir, dynBuf.data(), static_cast<DWORD>(dynBuf.size()),
        FILE_NAME_NORMALIZED | VOLUME_NAME_DOS);
    if (len2 == 0 || len2 >= dynBuf.size()) {
        return false;
    }
    outPath = NormalizeDosPath(std::wstring_view(dynBuf.data(), len2));
    return !outPath.empty();
}

// ---------------------------------------------------------------------------
// Thread-safe LRU cache
// ---------------------------------------------------------------------------

struct CacheEntry {
    ULONGLONG newestTime = 0;  // 0 means empty/no newer descendant
    ULONGLONG cachedAtMs = 0;
};

struct LruNode {
    std::wstring key;
    CacheEntry value;
};

std::mutex g_cacheMutex;
std::list<LruNode> g_cacheList;
std::unordered_map<std::wstring, std::list<LruNode>::iterator> g_cacheMap;

enum class CacheLookupResult {
    Miss,
    Fresh,
    Stale,
};

CacheLookupResult CacheLookup(const std::wstring& keyLower,
                              DWORD ttlMs,
                              ULONGLONG& outTime) {
    std::lock_guard<std::mutex> lock(g_cacheMutex);
    auto it = g_cacheMap.find(keyLower);
    if (it == g_cacheMap.end()) {
        return CacheLookupResult::Miss;
    }

    // Move to front (most recently used)
    g_cacheList.splice(g_cacheList.begin(), g_cacheList, it->second);
    outTime = it->second->value.newestTime;

    ULONGLONG now = GetTickCount64();
    if (now - it->second->value.cachedAtMs > ttlMs) {
        return CacheLookupResult::Stale;
    }
    return CacheLookupResult::Fresh;
}

void CachePut(const std::wstring& keyLower,
              ULONGLONG newestTime,
              size_t maxEntries) {
    if (maxEntries == 0) {
        return;
    }
    std::lock_guard<std::mutex> lock(g_cacheMutex);
    ULONGLONG now = GetTickCount64();

    auto it = g_cacheMap.find(keyLower);
    if (it != g_cacheMap.end()) {
        it->second->value.newestTime = newestTime;
        it->second->value.cachedAtMs = now;
        g_cacheList.splice(g_cacheList.begin(), g_cacheList, it->second);
    } else {
        g_cacheList.push_front(LruNode{keyLower, CacheEntry{newestTime, now}});
        g_cacheMap[keyLower] = g_cacheList.begin();
    }

    while (g_cacheMap.size() > maxEntries && !g_cacheList.empty()) {
        const auto& backKey = g_cacheList.back().key;
        g_cacheMap.erase(backKey);
        g_cacheList.pop_back();
    }
}

void CacheClear() {
    std::lock_guard<std::mutex> lock(g_cacheMutex);
    g_cacheMap.clear();
    g_cacheList.clear();
}

// ---------------------------------------------------------------------------
// Everything IPC client (dedicated hidden message-only receiver window)
// ---------------------------------------------------------------------------

std::mutex g_ipcLifecycleMutex;
std::mutex g_ipcQueryMutex;
std::mutex g_ipcReplyMutex;

HANDLE g_ipcThread = nullptr;
HANDLE g_ipcReadyEvent = nullptr;
HANDLE g_ipcReplyEvent = nullptr;
std::atomic<HWND> g_ipcReceiverWnd{nullptr};
std::wstring g_ipcClassName;
std::atomic<DWORD> g_ipcQueryCounter{0};
std::atomic<ULONGLONG> g_ipcBackoffUntilMs{0};

HMODULE GetCurrentModuleHandle();

struct EverythingReplyState {
    DWORD queryId = 0;
    bool hasResult = false;
    ULONGLONG dateModified = 0;
} g_ipcReply;

LRESULT CALLBACK EverythingReceiverWndProc(HWND hwnd,
                                           UINT msg,
                                           WPARAM wParam,
                                           LPARAM lParam) {
    if (msg == WM_COPYDATA) {
        const auto* cds = reinterpret_cast<const COPYDATASTRUCT*>(lParam);
        if (cds && cds->lpData && cds->cbData >= sizeof(EverythingIpcList2)) {
            std::lock_guard<std::mutex> lock(g_ipcReplyMutex);
            if (static_cast<DWORD>(cds->dwData) == g_ipcReply.queryId) {
                const auto* list =
                    reinterpret_cast<const EverythingIpcList2*>(cds->lpData);
                g_ipcReply.hasResult = false;
                g_ipcReply.dateModified = 0;

                if (list->numitems > 0 &&
                    (list->request_flags & kEverythingIpcRequestDateModified)) {
                    size_t itemsEnd =
                        sizeof(EverythingIpcList2) + sizeof(EverythingIpcItem2);
                    if (cds->cbData >= itemsEnd) {
                        const auto* item =
                            reinterpret_cast<const EverythingIpcItem2*>(list +
                                                                        1);
                        size_t offset = item->data_offset;
                        if (offset + sizeof(ULONGLONG) <= cds->cbData) {
                            ULONGLONG ft = 0;
                            std::memcpy(
                                &ft,
                                reinterpret_cast<const BYTE*>(list) + offset,
                                sizeof(ULONGLONG));
                            if (ft != 0 && ft != kEverythingUnknownDate) {
                                g_ipcReply.hasResult = true;
                                g_ipcReply.dateModified = ft;
                            }
                        }
                    }
                }
                // Note: numitems == 0 may mean the folder is empty OR excluded
                // from Everything's index (e.g. Temp). Leave hasResult = false
                // so the bounded background scanner can verify on disk.

                if (g_ipcReplyEvent) {
                    SetEvent(g_ipcReplyEvent);
                }
                return TRUE;
            }
        }
        return FALSE;
    }

    if (msg == WM_CLOSE) {
        DestroyWindow(hwnd);
        return 0;
    }

    if (msg == WM_DESTROY) {
        g_ipcReceiverWnd.store(nullptr, std::memory_order_release);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI EverythingReceiverThreadProc(LPVOID) {
    g_inHook = true;

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = EverythingReceiverWndProc;
    wc.hInstance = GetCurrentModuleHandle();
    if (!wc.hInstance) {
        wc.hInstance = GetModuleHandleW(nullptr);
    }
    wc.lpszClassName = g_ipcClassName.c_str();

    ATOM atom = RegisterClassExW(&wc);
    HWND hwnd = nullptr;
    if (atom != 0) {
        hwnd = CreateWindowExW(0, g_ipcClassName.c_str(), L"", 0, 0, 0, 0, 0,
                               HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
        if (hwnd) {
            ChangeWindowMessageFilterEx(hwnd, WM_COPYDATA, MSGFLT_ALLOW,
                                        nullptr);
        }
    }

    g_ipcReceiverWnd.store(hwnd, std::memory_order_release);
    if (g_ipcReadyEvent) {
        SetEvent(g_ipcReadyEvent);
    }

    if (hwnd) {
        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    g_ipcReceiverWnd.store(nullptr, std::memory_order_release);
    if (atom != 0) {
        UnregisterClassW(g_ipcClassName.c_str(), wc.hInstance);
    }
    return 0;
}

HMODULE GetCurrentModuleHandle() {
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&GetCurrentModuleHandle),
                            &module)) {
        return nullptr;
    }
    return module;
}

void ResetEverythingReceiverLocked() {
    if (g_ipcThread) {
        CloseHandle(g_ipcThread);
        g_ipcThread = nullptr;
    }
    if (g_ipcReadyEvent) {
        CloseHandle(g_ipcReadyEvent);
        g_ipcReadyEvent = nullptr;
    }
    if (g_ipcReplyEvent) {
        CloseHandle(g_ipcReplyEvent);
        g_ipcReplyEvent = nullptr;
    }
}

bool EnsureEverythingReceiverStarted() {
    if (g_ipcReceiverWnd.load(std::memory_order_acquire) != nullptr) {
        return true;
    }
    if (g_unloading.load(std::memory_order_acquire)) {
        return false;
    }

    std::lock_guard<std::mutex> lock(g_ipcLifecycleMutex);
    if (g_ipcReceiverWnd.load(std::memory_order_acquire) != nullptr) {
        return true;
    }
    if (g_unloading.load(std::memory_order_acquire)) {
        return false;
    }
    if (g_ipcThread != nullptr) {
        if (WaitForSingleObject(g_ipcThread, 0) != WAIT_OBJECT_0) {
            return false;
        }
        // The previous receiver thread exited after a start failure.
        ResetEverythingReceiverLocked();
    }

    g_ipcClassName = L"WhRfdEverythingIpc_" +
                     std::to_wstring(GetCurrentProcessId()) + L"_" +
                     std::to_wstring(GetTickCount64());

    g_ipcReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_ipcReplyEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_ipcReadyEvent || !g_ipcReplyEvent) {
        if (g_ipcReadyEvent) {
            CloseHandle(g_ipcReadyEvent);
            g_ipcReadyEvent = nullptr;
        }
        if (g_ipcReplyEvent) {
            CloseHandle(g_ipcReplyEvent);
            g_ipcReplyEvent = nullptr;
        }
        return false;
    }

    g_ipcThread = CreateThread(nullptr, 0, EverythingReceiverThreadProc,
                               nullptr, 0, nullptr);
    if (!g_ipcThread) {
        CloseHandle(g_ipcReadyEvent);
        CloseHandle(g_ipcReplyEvent);
        g_ipcReadyEvent = nullptr;
        g_ipcReplyEvent = nullptr;
        return false;
    }

    WaitForSingleObject(g_ipcReadyEvent, 500);
    if (g_ipcReceiverWnd.load(std::memory_order_acquire) != nullptr) {
        return true;
    }

    if (WaitForSingleObject(g_ipcThread, 0) == WAIT_OBJECT_0) {
        ResetEverythingReceiverLocked();
    }
    return false;
}

void StopEverythingReceiver() {
    std::lock_guard<std::mutex> lock(g_ipcLifecycleMutex);
    HWND hwnd = g_ipcReceiverWnd.load(std::memory_order_acquire);
    if (hwnd) {
        PostMessageW(hwnd, WM_CLOSE, 0, 0);
    }
    if (g_ipcThread) {
        WaitForSingleObject(g_ipcThread, INFINITE);
        CloseHandle(g_ipcThread);
        g_ipcThread = nullptr;
    }
    if (g_ipcReadyEvent) {
        CloseHandle(g_ipcReadyEvent);
        g_ipcReadyEvent = nullptr;
    }
    if (g_ipcReplyEvent) {
        CloseHandle(g_ipcReplyEvent);
        g_ipcReplyEvent = nullptr;
    }
}

HWND FindEverythingIpcWindow() {
    HWND hwnd = FindWindowW(kEverythingWndClass, nullptr);
    if (!hwnd) {
        hwnd = FindWindowW(kEverythingWndClass15a, nullptr);
    }
    return hwnd;
}

enum class EverythingStatus {
    Hit,
    NoMatch,
    IpcUnavailable,
    Busy,
};

// Queries Everything for the newest descendant Date Modified under folderPath.
EverythingStatus QueryEverythingNewestTime(const std::wstring& folderPath,
                                           const ModSettings& cfg,
                                           ULONGLONG& outTime,
                                           DWORD timeoutMs,
                                           bool tryLock) {
    HWND evWnd = FindEverythingIpcWindow();
    if (!evWnd) {
        return EverythingStatus::IpcUnavailable;
    }

    if (!EnsureEverythingReceiverStarted()) {
        return EverythingStatus::IpcUnavailable;
    }

    HWND replyWnd = g_ipcReceiverWnd.load(std::memory_order_acquire);
    if (!replyWnd) {
        return EverythingStatus::IpcUnavailable;
    }

    // Build Everything query: "C:\path\to\folder\" !"\.git\" !"\node_modules\"
    std::wstring query;
    query.reserve(folderPath.size() + 64);
    query.push_back(L'"');
    query.append(folderPath);
    if (!folderPath.empty() && folderPath.back() != L'\\') {
        query.push_back(L'\\');
    }
    query.push_back(L'"');

    for (const auto& excl : cfg.excludedFoldersLower) {
        if (!excl.empty() && excl.find(L'"') == std::wstring::npos) {
            // Exclude the folder itself and anything under it, matching the
            // disk scan which skips the excluded directory entirely.
            query.append(L" !wfn:\"");
            query.append(excl);
            query.append(L"\"");
            query.append(L" !\"\\");
            query.append(excl);
            query.append(L"\\\"");
        }
    }

    size_t searchBytes = (query.size() + 1) * sizeof(wchar_t);
    size_t totalBytes = sizeof(EverythingIpcQuery2) + searchBytes;
    std::vector<BYTE> buf(totalBytes, 0);

    std::unique_lock<std::mutex> queryLock(g_ipcQueryMutex, std::defer_lock);
    if (tryLock) {
        if (!queryLock.try_lock()) {
            return EverythingStatus::Busy;
        }
    } else {
        queryLock.lock();
    }
    if (g_unloading.load(std::memory_order_acquire)) {
        return EverythingStatus::IpcUnavailable;
    }
    if (timeoutMs == 0) {
        return EverythingStatus::IpcUnavailable;
    }

    DWORD queryId =
        g_ipcQueryCounter.fetch_add(1, std::memory_order_relaxed) + 1;
    {
        std::lock_guard<std::mutex> replyLock(g_ipcReplyMutex);
        g_ipcReply.queryId = queryId;
        g_ipcReply.hasResult = false;
        g_ipcReply.dateModified = 0;
        ResetEvent(g_ipcReplyEvent);
    }

    auto* q = reinterpret_cast<EverythingIpcQuery2*>(buf.data());
    q->reply_hwnd = static_cast<DWORD>(reinterpret_cast<uintptr_t>(replyWnd));
    q->reply_copydata_message = queryId;
    q->search_flags = kEverythingIpcMatchPath;
    q->offset = 0;
    q->max_results = 1;
    q->request_flags = kEverythingIpcRequestDateModified;
    q->sort_type = kEverythingIpcSortDateModifiedDesc;

    std::memcpy(buf.data() + sizeof(EverythingIpcQuery2), query.c_str(),
                searchBytes);

    COPYDATASTRUCT cds{};
    cds.dwData = kEverythingIpcCopyDataQuery2W;
    cds.cbData = static_cast<DWORD>(totalBytes);
    cds.lpData = buf.data();

    DWORD_PTR sendResult = 0;
    if (!SendMessageTimeoutW(
            evWnd, WM_COPYDATA, reinterpret_cast<WPARAM>(replyWnd),
            reinterpret_cast<LPARAM>(&cds), SMTO_ABORTIFHUNG | SMTO_NORMAL,
            timeoutMs, &sendResult) ||
        sendResult == 0) {
        g_ipcBackoffUntilMs.store(GetTickCount64() + 2000,
                                  std::memory_order_release);
        return EverythingStatus::IpcUnavailable;
    }

    DWORD waitRes = WaitForSingleObject(g_ipcReplyEvent, timeoutMs);
    if (waitRes != WAIT_OBJECT_0) {
        g_ipcBackoffUntilMs.store(GetTickCount64() + 2000,
                                  std::memory_order_release);
        return EverythingStatus::IpcUnavailable;
    }

    std::lock_guard<std::mutex> replyLock(g_ipcReplyMutex);
    if (!g_ipcReply.hasResult) {
        return EverythingStatus::NoMatch;
    }
    outTime = g_ipcReply.dateModified;
    return EverythingStatus::Hit;
}

// ---------------------------------------------------------------------------
// Bounded fallback recursive scanner (runs only on background worker thread)
// ---------------------------------------------------------------------------

ULONGLONG FileTimeToU64(const FILETIME& ft) {
    ULARGE_INTEGER uli;
    uli.LowPart = ft.dwLowDateTime;
    uli.HighPart = ft.dwHighDateTime;
    return uli.QuadPart;
}

ULONGLONG ScanFolderBounded(const std::wstring& rootPath,
                            const ModSettings& cfg) {
    ULONGLONG newest = 0;
    ULONGLONG startMs = GetTickCount64();
    int itemsVisited = 0;

    struct StackItem {
        std::wstring path;
        int depth;
    };
    std::vector<StackItem> stack;
    stack.reserve(32);
    stack.push_back({rootPath, 0});

    while (!stack.empty()) {
        if (g_unloading.load(std::memory_order_acquire)) {
            break;
        }
        if (GetTickCount64() - startMs >= cfg.maxTimeMs) {
            break;
        }

        StackItem cur = std::move(stack.back());
        stack.pop_back();

        std::wstring pattern = cur.path;
        if (!pattern.empty() && pattern.back() != L'\\') {
            pattern.push_back(L'\\');
        }
        pattern.push_back(L'*');

        // Use extended-length prefix for long paths (> MAX_PATH)
        std::wstring winPattern;
        if (pattern.size() >= MAX_PATH - 12 &&
            !pattern.starts_with(L"\\\\?\\")) {
            if (pattern.starts_with(L"\\\\")) {
                winPattern = L"\\\\?\\UNC\\" + pattern.substr(2);
            } else {
                winPattern = L"\\\\?\\" + pattern;
            }
        } else {
            winPattern = pattern;
        }

        WIN32_FIND_DATAW fd{};
        HANDLE hFind = FindFirstFileExW(winPattern.c_str(), FindExInfoBasic,
                                        &fd, FindExSearchNameMatch, nullptr,
                                        FIND_FIRST_EX_LARGE_FETCH);
        if (hFind == INVALID_HANDLE_VALUE) {
            continue;
        }

        do {
            if (g_unloading.load(std::memory_order_acquire)) {
                break;
            }
            if (++itemsVisited > cfg.maxItems) {
                break;
            }
            if ((itemsVisited & 63) == 0 &&
                GetTickCount64() - startMs >= cfg.maxTimeMs) {
                break;
            }

            std::wstring_view name(fd.cFileName);
            if (name == L"." || name == L"..") {
                continue;
            }

            bool isDir = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
            bool isReparse =
                (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0;
            bool isCloudPlaceholder =
                (fd.dwFileAttributes & (FILE_ATTRIBUTE_RECALL_ON_OPEN |
                                        FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS |
                                        FILE_ATTRIBUTE_OFFLINE)) != 0;

            if (isDir) {
                if (isReparse && !cfg.followReparsePoints) {
                    continue;
                }
                if (IsExcludedFolderName(name, cfg)) {
                    continue;
                }
            }

            ULONGLONG t = FileTimeToU64(fd.ftLastWriteTime);
            if (t > newest) {
                newest = t;
            }

            if (isDir && !isCloudPlaceholder && cur.depth < cfg.maxDepth) {
                std::wstring child = cur.path;
                if (!child.empty() && child.back() != L'\\') {
                    child.push_back(L'\\');
                }
                child.append(name);
                stack.push_back({std::move(child), cur.depth + 1});
            }
        } while (FindNextFileW(hFind, &fd));

        FindClose(hFind);

        if (itemsVisited > cfg.maxItems) {
            break;
        }
    }

    return newest;
}

// ---------------------------------------------------------------------------
// Background worker queue
// ---------------------------------------------------------------------------

constexpr size_t kMaxQueueSize = 256;

std::mutex g_workerMutex;
std::condition_variable g_workerCv;
std::deque<std::pair<std::wstring, std::wstring>> g_workerQueue;
std::unordered_set<std::wstring> g_workerPending;
HANDLE g_workerThread = nullptr;

std::shared_ptr<const ModSettings> GetSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

void EnqueueBackgroundLookup(const std::wstring& path,
                             const std::wstring& keyLower) {
    if (g_unloading.load(std::memory_order_acquire)) {
        return;
    }

    std::lock_guard<std::mutex> lock(g_workerMutex);
    if (g_workerPending.contains(keyLower)) {
        return;
    }
    if (g_workerQueue.size() >= kMaxQueueSize) {
        return;
    }
    g_workerPending.insert(keyLower);
    g_workerQueue.emplace_back(path, keyLower);
    g_workerCv.notify_one();
}

DWORD WINAPI BackgroundWorkerProc(LPVOID) {
    g_inHook = true;
    SetThreadPriority(GetCurrentThread(), THREAD_MODE_BACKGROUND_BEGIN);

    while (!g_unloading.load(std::memory_order_acquire)) {
        std::pair<std::wstring, std::wstring> job;
        {
            std::unique_lock<std::mutex> lock(g_workerMutex);
            g_workerCv.wait(lock, [] {
                return g_unloading.load(std::memory_order_acquire) ||
                       !g_workerQueue.empty();
            });
            if (g_unloading.load(std::memory_order_acquire)) {
                break;
            }
            job = std::move(g_workerQueue.front());
            g_workerQueue.pop_front();
        }

        auto cfgPtr = GetSettings();
        if (!cfgPtr) {
            std::lock_guard<std::mutex> lock(g_workerMutex);
            g_workerPending.erase(job.second);
            continue;
        }
        const ModSettings& cfg = *cfgPtr;
        ULONGLONG resolved = 0;
        bool gotValue = false;

        if (cfg.everythingEnabled) {
            EverythingStatus status = QueryEverythingNewestTime(
                job.first, cfg, resolved, cfg.ipcTimeoutMs, false);
            gotValue = status == EverythingStatus::Hit;
            if (!gotValue && !cfg.fallbackEnabled &&
                status == EverythingStatus::NoMatch) {
                resolved = 0;
                gotValue = true;
            }
        }
        if (!gotValue && cfg.fallbackEnabled) {
            resolved = ScanFolderBounded(job.first, cfg);
            gotValue = true;
        }

        if (gotValue) {
            CachePut(job.second, resolved, cfg.cacheMaxEntries);
        }

        {
            std::lock_guard<std::mutex> lock(g_workerMutex);
            g_workerPending.erase(job.second);
        }
    }

    return 0;
}

void StartWorkerThread() {
    std::lock_guard<std::mutex> lock(g_workerMutex);
    if (!g_workerThread && !g_unloading.load(std::memory_order_acquire)) {
        g_workerThread =
            CreateThread(nullptr, 0, BackgroundWorkerProc, nullptr, 0, nullptr);
    }
}

void StopWorkerThread() {
    HANDLE hThread = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_workerMutex);
        hThread = g_workerThread;
        g_workerThread = nullptr;
        g_workerQueue.clear();
        g_workerPending.clear();
    }
    g_workerCv.notify_all();
    if (hThread) {
        WaitForSingleObject(hThread, INFINITE);
        CloseHandle(hThread);
    }
}

// ---------------------------------------------------------------------------
// Directory buffer patching logic
// ---------------------------------------------------------------------------

bool BufferHasPatchableDirectory(PVOID fileInformation,
                                 ULONG_PTR bytesReturned,
                                 size_t nameOffset) {
    BYTE* base = static_cast<BYTE*>(fileInformation);
    size_t offset = 0;

    while (offset + sizeof(DirInfoPrefix) <= bytesReturned) {
        auto* entry = reinterpret_cast<DirInfoPrefix*>(base + offset);
        ULONG nextOffset = entry->NextEntryOffset;

        if ((entry->FileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
            size_t nameBytes = entry->FileNameLength;
            if (nameBytes >= sizeof(wchar_t) &&
                (nameBytes % sizeof(wchar_t)) == 0 &&
                offset + nameOffset + nameBytes <= bytesReturned) {
                std::wstring_view name(reinterpret_cast<const wchar_t*>(
                                           base + offset + nameOffset),
                                       nameBytes / sizeof(wchar_t));
                if (name != L"." && name != L"..") {
                    return true;
                }
            }
        }

        if (nextOffset == 0) {
            break;
        }
        if (offset + nextOffset <= offset) {
            break;
        }
        offset += nextOffset;
    }

    return false;
}

void PatchDirectoryBuffer(HANDLE fileHandle,
                          PVOID fileInformation,
                          ULONG_PTR bytesReturned,
                          FILE_INFORMATION_CLASS infoClass) {
    if (g_copyEngineDepth > 0) {
        return;
    }

    size_t nameOffset = GetFileNameOffset(static_cast<ULONG>(infoClass));
    if (nameOffset == 0 || !fileInformation ||
        bytesReturned < sizeof(DirInfoPrefix)) {
        return;
    }

    if (!BufferHasPatchableDirectory(fileInformation, bytesReturned,
                                     nameOffset)) {
        return;
    }

    auto cfgPtr = GetSettings();
    if (!cfgPtr) {
        return;
    }
    const ModSettings& cfg = *cfgPtr;

    std::wstring parentPath;
    if (!GetDirectoryPathFromHandle(fileHandle, parentPath)) {
        return;
    }
    if (!IsPathAllowedByScope(parentPath, cfg)) {
        return;
    }

    bool everythingAvailable =
        cfg.everythingEnabled && FindEverythingIpcWindow() != nullptr;
    ULONGLONG callStartMs = GetTickCount64();

    BYTE* base = static_cast<BYTE*>(fileInformation);
    size_t offset = 0;

    while (offset + sizeof(DirInfoPrefix) <= bytesReturned) {
        auto* entry = reinterpret_cast<DirInfoPrefix*>(base + offset);
        ULONG nextOffset = entry->NextEntryOffset;

        bool isDir = (entry->FileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        bool isReparse =
            (entry->FileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0;

        if (isDir && (!isReparse || cfg.followReparsePoints)) {
            size_t nameBytes = entry->FileNameLength;
            if (nameBytes >= sizeof(wchar_t) &&
                (nameBytes % sizeof(wchar_t)) == 0 &&
                offset + nameOffset + nameBytes <= bytesReturned) {
                std::wstring_view name(reinterpret_cast<const wchar_t*>(
                                           base + offset + nameOffset),
                                       nameBytes / sizeof(wchar_t));

                if (name != L"." && name != L".." &&
                    !IsExcludedFolderName(name, cfg)) {
                    std::wstring fullPath;
                    fullPath.reserve(parentPath.size() + 1 + name.size());
                    fullPath.append(parentPath);
                    if (!fullPath.empty() && fullPath.back() != L'\\') {
                        fullPath.push_back(L'\\');
                    }
                    fullPath.append(name);

                    std::wstring keyLower = ToLower(fullPath);
                    ULONGLONG newest = 0;
                    CacheLookupResult cacheResult =
                        CacheLookup(keyLower, cfg.cacheTtlMs, newest);
                    bool found = cacheResult != CacheLookupResult::Miss;

                    if (cacheResult == CacheLookupResult::Stale) {
                        EnqueueBackgroundLookup(fullPath, keyLower);
                    } else if (!found) {
                        ULONGLONG elapsed = GetTickCount64() - callStartMs;
                        bool backingOff =
                            GetTickCount64() <
                            g_ipcBackoffUntilMs.load(std::memory_order_acquire);
                        if (everythingAvailable && cfg.syncBudgetMs > 0 &&
                            elapsed < cfg.syncBudgetMs && !backingOff) {
                            DWORD remaining =
                                static_cast<DWORD>(cfg.syncBudgetMs - elapsed);
                            DWORD timeoutMs = remaining < cfg.ipcTimeoutMs
                                                  ? remaining
                                                  : cfg.ipcTimeoutMs;
                            auto evStatus = QueryEverythingNewestTime(
                                fullPath, cfg, newest, timeoutMs, true);
                            if (evStatus == EverythingStatus::Hit) {
                                CachePut(keyLower, newest, cfg.cacheMaxEntries);
                                found = true;
                            } else {
                                if (evStatus ==
                                    EverythingStatus::IpcUnavailable) {
                                    everythingAvailable = false;
                                }
                                if (evStatus == EverythingStatus::NoMatch &&
                                    !cfg.fallbackEnabled) {
                                    CachePut(keyLower, 0, cfg.cacheMaxEntries);
                                } else if (cfg.fallbackEnabled ||
                                           evStatus !=
                                               EverythingStatus::NoMatch) {
                                    EnqueueBackgroundLookup(fullPath, keyLower);
                                }
                            }
                        } else if (everythingAvailable || cfg.fallbackEnabled) {
                            EnqueueBackgroundLookup(fullPath, keyLower);
                        }
                    }

                    if (found && newest > 0) {
                        ULONGLONG origWrite = static_cast<ULONGLONG>(
                            entry->LastWriteTime.QuadPart);
                        if (newest > origWrite) {
                            entry->LastWriteTime.QuadPart =
                                static_cast<LONGLONG>(newest);
                            Wh_Log(L"Patched %s: %llu -> %llu",
                                   fullPath.c_str(), origWrite, newest);
                        }
                    }
                }
            }
        }

        if (nextOffset == 0) {
            break;
        }
        if (offset + nextOffset <= offset) {
            break;
        }
        offset += nextOffset;
    }
}

// ---------------------------------------------------------------------------
// Hooks
// ---------------------------------------------------------------------------

NTSTATUS NTAPI
NtQueryDirectoryFile_Hook(HANDLE FileHandle,
                          HANDLE Event,
                          PIO_APC_ROUTINE ApcRoutine,
                          PVOID ApcContext,
                          PIO_STATUS_BLOCK IoStatusBlock,
                          PVOID FileInformation,
                          ULONG Length,
                          FILE_INFORMATION_CLASS FileInformationClass,
                          BOOLEAN ReturnSingleEntry,
                          PUNICODE_STRING FileName,
                          BOOLEAN RestartScan) {
    NTSTATUS status = NtQueryDirectoryFile_Original(
        FileHandle, Event, ApcRoutine, ApcContext, IoStatusBlock,
        FileInformation, Length, FileInformationClass, ReturnSingleEntry,
        FileName, RestartScan);

    if (status == kStatusSuccess && IoStatusBlock &&
        IoStatusBlock->Information > 0 && Event == nullptr &&
        ApcRoutine == nullptr) {
        HookGuard guard;
        if (guard.active) {
            PatchDirectoryBuffer(FileHandle, FileInformation,
                                 IoStatusBlock->Information,
                                 FileInformationClass);
        }
    }

    return status;
}

NTSTATUS NTAPI
NtQueryDirectoryFileEx_Hook(HANDLE FileHandle,
                            HANDLE Event,
                            PIO_APC_ROUTINE ApcRoutine,
                            PVOID ApcContext,
                            PIO_STATUS_BLOCK IoStatusBlock,
                            PVOID FileInformation,
                            ULONG Length,
                            FILE_INFORMATION_CLASS FileInformationClass,
                            ULONG QueryFlags,
                            PUNICODE_STRING FileName) {
    NTSTATUS status = NtQueryDirectoryFileEx_Original(
        FileHandle, Event, ApcRoutine, ApcContext, IoStatusBlock,
        FileInformation, Length, FileInformationClass, QueryFlags, FileName);

    if (status == kStatusSuccess && IoStatusBlock &&
        IoStatusBlock->Information > 0 && Event == nullptr &&
        ApcRoutine == nullptr) {
        HookGuard guard;
        if (guard.active) {
            PatchDirectoryBuffer(FileHandle, FileInformation,
                                 IoStatusBlock->Information,
                                 FileInformationClass);
        }
    }

    return status;
}

BOOL WINAPI GetFileAttributesExW_Hook(LPCWSTR lpFileName,
                                      GET_FILEEX_INFO_LEVELS fInfoLevelId,
                                      LPVOID lpFileInformation) {
    BOOL ok = GetFileAttributesExW_Original(lpFileName, fInfoLevelId,
                                            lpFileInformation);
    if (!ok || fInfoLevelId != GetFileExInfoStandard || !lpFileName ||
        !lpFileInformation) {
        return ok;
    }

    auto* data = static_cast<WIN32_FILE_ATTRIBUTE_DATA*>(lpFileInformation);
    if ((data->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0) {
        return ok;
    }

    HookGuard guard;
    if (!guard.active) {
        return ok;
    }

    if (g_copyEngineDepth > 0) {
        return ok;
    }

    auto cfgPtr = GetSettings();
    if (!cfgPtr) {
        return ok;
    }
    const ModSettings& cfg = *cfgPtr;
    if ((data->dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0 &&
        !cfg.followReparsePoints) {
        return ok;
    }

    std::wstring lookupPath;
    if (!BuildAttributeLookupPath(lpFileName, lookupPath)) {
        return ok;
    }
    if (!IsPathAllowedByScope(lookupPath, cfg)) {
        return ok;
    }

    std::wstring keyLower = ToLower(lookupPath);
    ULONGLONG newest = 0;
    CacheLookupResult cacheResult =
        CacheLookup(keyLower, cfg.cacheTtlMs, newest);
    if (cacheResult == CacheLookupResult::Miss) {
        std::wstring finalPath;
        if (TryGetFinalDosPath(lookupPath, cfg.followReparsePoints,
                               finalPath) &&
            ToLower(finalPath) != keyLower) {
            lookupPath = std::move(finalPath);
            keyLower = ToLower(lookupPath);
            cacheResult = CacheLookup(keyLower, cfg.cacheTtlMs, newest);
        }
    }

    if (cacheResult == CacheLookupResult::Stale) {
        EnqueueBackgroundLookup(lookupPath, keyLower);
    }

    if (cacheResult != CacheLookupResult::Miss && newest > 0) {
        ULONGLONG origWrite = FileTimeToU64(data->ftLastWriteTime);
        if (newest > origWrite) {
            data->ftLastWriteTime.dwLowDateTime = static_cast<DWORD>(newest);
            data->ftLastWriteTime.dwHighDateTime =
                static_cast<DWORD>(newest >> 32);
        }
    }

    return ok;
}

// ---------------------------------------------------------------------------
// Settings loader
// ---------------------------------------------------------------------------

void LoadSettings() {
    ModSettings cfg;

    cfg.everythingEnabled =
        Wh_GetIntSetting(L"everythingIntegration.enabled") != 0;
    int syncBudget = Wh_GetIntSetting(L"everythingIntegration.syncBudgetMs");
    cfg.syncBudgetMs = static_cast<DWORD>(std::clamp(syncBudget, 0, 5000));
    int ipcTimeout = Wh_GetIntSetting(L"everythingIntegration.ipcTimeoutMs");
    cfg.ipcTimeoutMs = static_cast<DWORD>(std::clamp(ipcTimeout, 20, 5000));

    cfg.fallbackEnabled = Wh_GetIntSetting(L"fallbackScan.enabled") != 0;
    cfg.maxDepth =
        std::clamp(Wh_GetIntSetting(L"fallbackScan.maxDepth"), 1, 64);
    cfg.maxItems =
        std::clamp(Wh_GetIntSetting(L"fallbackScan.maxItems"), 10, 500000);
    int maxTime = Wh_GetIntSetting(L"fallbackScan.maxTimeMs");
    cfg.maxTimeMs = static_cast<DWORD>(std::clamp(maxTime, 10, 10000));

    int ttlSec = Wh_GetIntSetting(L"cache.ttlSeconds");
    cfg.cacheTtlMs = static_cast<DWORD>(std::clamp(ttlSec, 1, 3600)) * 1000;
    int maxEntries = Wh_GetIntSetting(L"cache.maxEntries");
    cfg.cacheMaxEntries =
        static_cast<size_t>(std::clamp(maxEntries, 64, 100000));

    cfg.includeNetworkDrives =
        Wh_GetIntSetting(L"scope.includeNetworkDrives") != 0;
    cfg.includeRemovableDrives =
        Wh_GetIntSetting(L"scope.includeRemovableDrives") != 0;
    cfg.followReparsePoints =
        Wh_GetIntSetting(L"scope.followReparsePoints") != 0;

    for (int i = 0;; ++i) {
        auto val =
            WindhawkUtils::StringSetting::make(L"scope.excludedFolders[%d]", i);
        if (!*val.get()) {
            break;
        }
        cfg.excludedFoldersLower.insert(ToLower(val.get()));
    }

    auto settingsSnapshot =
        std::make_shared<const ModSettings>(std::move(cfg));
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings.swap(settingsSnapshot);
    }
    CacheClear();
}

bool IsExplorerProcess() {
    wchar_t path[MAX_PATH];
    DWORD len = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (len == 0 || len >= MAX_PATH) {
        return false;
    }
    std::wstring_view full(path, len);
    size_t slash = full.find_last_of(L"\\/");
    std::wstring_view name =
        slash == std::wstring_view::npos ? full : full.substr(slash + 1);
    return CompareStringOrdinal(name.data(), static_cast<int>(name.size()),
                                L"explorer.exe", -1, TRUE) == CSTR_EQUAL;
}

using CRecursiveFolderOperation_t = HRESULT(WINAPI*)(void* pThis);
CRecursiveFolderOperation_t CRecursiveFolderOperation_Prepare_Original;
CRecursiveFolderOperation_t CRecursiveFolderOperation_Do_Original;

HRESULT WINAPI CRecursiveFolderOperation_Prepare_Hook(void* pThis) {
    HookGuard guard;
    int previous = g_copyEngineDepth;
    if (guard.active) {
        g_copyEngineDepth = previous + 1;
    }
    HRESULT hr = CRecursiveFolderOperation_Prepare_Original(pThis);
    g_copyEngineDepth = previous;
    return hr;
}

HRESULT WINAPI CRecursiveFolderOperation_Do_Hook(void* pThis) {
    HookGuard guard;
    int previous = g_copyEngineDepth;
    if (guard.active) {
        g_copyEngineDepth = previous + 1;
    }
    HRESULT hr = CRecursiveFolderOperation_Do_Original(pThis);
    g_copyEngineDepth = previous;
    return hr;
}

void HookExplorerCopyEngine() {
    if (!IsExplorerProcess()) {
        return;
    }

    HMODULE windowsStorage = LoadLibraryExW(L"windows.storage.dll", nullptr,
                                            LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!windowsStorage) {
        Wh_Log(
            L"windows.storage.dll not loaded; Explorer copies keep displayed "
            L"dates");
        return;
    }

    // windows.storage.dll
    WindhawkUtils::SYMBOL_HOOK windowsStorageHooks[] = {
        {
            {LR"(public: long __cdecl CRecursiveFolderOperation::Prepare(void))"},
            &CRecursiveFolderOperation_Prepare_Original,
            CRecursiveFolderOperation_Prepare_Hook,
            true,
        },
        {
            {LR"(public: virtual long __cdecl CRecursiveFolderOperation::Do(void))"},
            &CRecursiveFolderOperation_Do_Original,
            CRecursiveFolderOperation_Do_Hook,
            true,
        },
    };

    if (!WindhawkUtils::HookSymbols(windowsStorage, windowsStorageHooks,
                                    ARRAYSIZE(windowsStorageHooks))) {
        Wh_Log(
            L"Copy-engine symbols unavailable; Explorer copies keep displayed "
            L"dates");
    }
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Init");

    g_unloading.store(false, std::memory_order_release);
    LoadSettings();

    HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll");
    if (!hNtdll) {
        Wh_Log(L"Failed to get ntdll.dll handle");
        return FALSE;
    }

    auto pNtQueryDirectoryFile = reinterpret_cast<NtQueryDirectoryFile_t>(
        GetProcAddress(hNtdll, "NtQueryDirectoryFile"));
    auto pNtQueryDirectoryFileEx = reinterpret_cast<NtQueryDirectoryFileEx_t>(
        GetProcAddress(hNtdll, "NtQueryDirectoryFileEx"));

    if (!pNtQueryDirectoryFile) {
        Wh_Log(L"Failed to resolve NtQueryDirectoryFile");
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(pNtQueryDirectoryFile,
                                        NtQueryDirectoryFile_Hook,
                                        &NtQueryDirectoryFile_Original)) {
        Wh_Log(L"Failed to hook NtQueryDirectoryFile");
        return FALSE;
    }

    if (pNtQueryDirectoryFileEx) {
        if (!WindhawkUtils::SetFunctionHook(pNtQueryDirectoryFileEx,
                                            NtQueryDirectoryFileEx_Hook,
                                            &NtQueryDirectoryFileEx_Original)) {
            Wh_Log(L"Warning: failed to hook NtQueryDirectoryFileEx");
        }
    }

    HMODULE hKernelBase = GetModuleHandleW(L"kernelbase.dll");
    if (hKernelBase) {
        auto pGetFileAttributesExW =
            reinterpret_cast<decltype(&GetFileAttributesExW)>(
                GetProcAddress(hKernelBase, "GetFileAttributesExW"));
        if (pGetFileAttributesExW) {
            WindhawkUtils::SetFunctionHook(pGetFileAttributesExW,
                                           GetFileAttributesExW_Hook,
                                           &GetFileAttributesExW_Original);
        }
    }

    HookExplorerCopyEngine();

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L"AfterInit");
    StartWorkerThread();
}

void Wh_ModBeforeUninit() {
    Wh_Log(L"BeforeUninit");
    g_unloading.store(true, std::memory_order_release);
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");
    g_unloading.store(true, std::memory_order_release);

    // Hooks are already removed. Let calls that entered a hook finish before
    // the worker, receiver, and IPC handles are torn down.
    while (g_hookRefCount.load(std::memory_order_acquire) > 0) {
        Sleep(10);
    }

    StopWorkerThread();
    StopEverythingReceiver();
    CacheClear();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"SettingsChanged");
    LoadSettings();
}

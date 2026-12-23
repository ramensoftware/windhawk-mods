// ==WindhawkMod==
// @id              explorer-nav-pane-folder-sizes
// @name            Explorer Navigation Pane Folder Sizes
// @description     Shows folder sizes and drive space in File Explorer's navigation pane. Uses the Everything search app for instant sizes if installed, otherwise scans folders in the background.
// @version         1.0.0
// @author          NadafMM
// @github          https://github.com/NadafMM
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -lshell32 -lcomctl32 -lgdi32 -luser32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer Navigation Pane Folder Sizes

![Folder sizes and drive space in the navigation pane (inline display style)](https://raw.githubusercontent.com/NadafMM/windhawk-mods/assets/explorer-nav-pane-folder-sizes-1.0.0.png)

Displays formatted **folder sizes** and **drive space usage** directly inside
Windows File Explorer's left navigation pane (`CNscTree` / `SysTreeView32`)
without modifying underlying item names, sorting, renaming, or tooltips.

## How folder sizes are found

- **With Everything (instant):** [Everything](https://www.voidtools.com/) is a
  free file search app by voidtools that keeps an index of every file on your
  drives. If it's running with folder sizes indexed, this mod asks it for each
  folder's size, which takes no time and no extra disk activity.
- **Without Everything (background scan):** the mod adds up the folder's files
  itself, on a background thread so Explorer never freezes. Very large folders
  are scanned for a limited time (1.5 s by default). If the scan stops early
  or encounters an inaccessible subfolder (access denied), the size is shown
  with a `>` prefix (e.g. `>12.4 GB`), meaning "at least this much". Folders
  containing admin-only subfolders (such as `C:\Windows` or some profile
  folders) therefore keep the `>` prefix unless Everything provides the size.

By default the mod uses Everything when available and the background scan
otherwise. You can force either one with the **Size source** setting.

## Features

- **Hybrid size lookup (default):** Queries
  [Everything](https://www.voidtools.com/) (1.5 named pipe IPC and 1.4
  `WM_COPYDATA` IPC) for instant indexed folder sizes, and falls back to an
  iterative background filesystem scan when Everything is unavailable or does
  not report a size. Also supports **Everything-only** and **Manual-only**
  modes.
- **Drive space display:** Shows used/total, free, or used space for drive
  roots (e.g. `C:\`, `D:\`) via `GetDiskFreeSpaceExW`. Mapped network drives
  are included only when **Scan network paths** is enabled; CD/DVD drives are
  skipped.
- **Configurable display style:**
  - **Right-aligned muted text** (e.g. `1.40 GB`), with automatic overlap
    protection and Quick Access pin clearance.
  - **Inline after folder name** (e.g. `(1.40 GB)`).
- **Configurable units:**
  - **Explorer** (base 1024, labeled `KB`, `MB`, `GB`, `TB`).
  - **Binary / IEC** (base 1024, labeled `KiB`, `MiB`, `GiB`, `TiB`).
  - **Decimal / SI** (base 1000, labeled `KB`, `MB`, `GB`, `TB`).
- **Safe & non-blocking:**
  - All Everything queries and directory traversals run on a background worker
    thread; painting never blocks Explorer's UI thread.
  - Skips reparse points (junctions/symlinks) to avoid loops and
    double-counting.
  - Skips network paths by default.
  - Enforces configurable depth, entry count, and timeout caps on manual scans
    (partial or access-denied results are prefixed with `>`).
  - Adapts automatically to light and dark themes and per-monitor DPI.

## Requirements

- Windows 11 (`explorer.exe`, x86-64). Windows 10 has not been tested.
- Windhawk must be able to load symbols for `ExplorerFrame.dll`
  (`CNscTree::_OnCDNotify` and `CNscTree::_GetFullIDList`).
- For instant folder sizes via Everything, install Everything (not the Lite
  version), keep it running, and enable **Tools → Options → Indexes → Index
  file size** and **Index folder size**.

## Related mods

- **[Better file sizes in Explorer details](https://windhawk.net/mods/explorer-details-better-file-sizes)**
  shows folder sizes in the right-hand file list (Details view), which this mod
  doesn't touch. It can also mix files and folders when sorting by size, and it
  works in File Open/Save dialogs too. The two mods complement each other: use
  this one for the navigation pane and that one for the file list. Both can
  use the same Everything setup.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- sizeSource: hybrid
  $name: Size source
  $description: How folder sizes are obtained. Hybrid tries Everything first and falls back to manual scanning.
  $options:
  - hybrid: Hybrid (Everything + manual fallback)
  - everything: Everything only
  - manual: Manual scan only
- displayStyle: right
  $name: Display style
  $description: Where to draw the size label relative to the folder name.
  $options:
  - right: Right-aligned muted text
  - inline: Inline after folder name
- units: explorer
  $name: Size units
  $description: Number base and unit suffixes used to format sizes.
  $options:
  - explorer: Explorer style (1024-based, KB/MB/GB)
  - binary: Binary / IEC (1024-based, KiB/MiB/GiB)
  - decimal: Decimal / SI (1000-based, KB/MB/GB)
- showDrives: true
  $name: Show drive space usage
  $description: Show disk space information on drive roots (e.g. C:\, D:\).
- driveDisplayFormat: usedTotal
  $name: Drive space format
  $description: Information displayed for drive roots when Show drive space usage is enabled.
  $options:
  - usedTotal: Used / Total
  - free: Free space
  - used: Used space
- showScanningIndicator: true
  $name: Show scanning indicator
  $description: Enable or disable the loading indicator while a folder size is being computed.
- animateScanningIndicator: true
  $name: Animate scanning indicator
  $description: Show a sliding-dot animation while scanning (stops automatically when idle and respects Windows animation settings). Disable for a static ellipsis (…).
- useMutedColor: true
  $name: Use muted text color
  $description: Blend the size label color toward the background for a subtler appearance.
- reservePinSpace: true
  $name: Leave space for Quick Access pins
  $description: Keep size labels clear of the Quick Access pin icon on pinned items (applies to both display styles).
- rightPadding: 8
  $name: Right padding (px at 96 DPI)
  $description: Margin from the right edge of the navigation pane (applies to both display styles).
- cacheTtlSeconds: 120
  $name: Cache TTL (seconds)
  $description: How long cached folder and drive sizes remain fresh before being re-queried.
- minFolderSizeToShowKB: 0
  $name: Minimum folder size to show (KB)
  $description: Hide folder size labels smaller than this threshold (0 shows all folders, including empty ones).
- scanNetworkPaths: false
  $name: Scan network paths
  $description: Allow querying UNC paths and mapped network drives (may be slow).
- maxManualScanDepth: 12
  $name: Max manual scan depth
  $description: Maximum subdirectory recursion depth for manual fallback scans.
- maxManualScanEntries: 150000
  $name: Max manual scan entries
  $description: Maximum files and folders visited per manual scan before returning a partial (>) estimate.
- maxManualScanTimeMs: 1500
  $name: Max manual scan time (ms)
  $description: Maximum duration per manual scan before returning a partial (>) estimate.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <commctrl.h>
#include <shlobj.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <cstring>
#include <deque>
#include <limits>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

enum class SizeSource {
    Hybrid,
    Everything,
    Manual,
};

enum class DisplayStyle {
    Right,
    Inline,
};

enum class SizeUnits {
    Explorer,  // 1024-based, KB/MB/GB/TB
    Binary,    // 1024-based, KiB/MiB/GiB/TiB
    Decimal,   // 1000-based, KB/MB/GB/TB
};

enum class DriveDisplayFormat {
    UsedTotal,
    Free,
    Used,
};

struct Settings {
    SizeSource sizeSource = SizeSource::Hybrid;
    DisplayStyle displayStyle = DisplayStyle::Right;
    SizeUnits units = SizeUnits::Explorer;
    bool showDrives = true;
    DriveDisplayFormat driveDisplayFormat = DriveDisplayFormat::UsedTotal;
    bool showScanningIndicator = true;
    bool animateScanningIndicator = true;
    bool useMutedColor = true;
    bool reservePinSpace = true;
    int rightPadding = 8;
    int cacheTtlSeconds = 120;
    uint64_t minFolderSizeBytes = 0;
    bool scanNetworkPaths = false;
    int maxManualScanDepth = 12;
    uint64_t maxManualScanEntries = 150000;
    ULONGLONG maxManualScanTimeMs = 1500;
};

std::mutex g_settingsMutex;
std::shared_ptr<const Settings> g_settings = std::make_shared<Settings>();

std::shared_ptr<const Settings> CurrentSettings() {
    std::lock_guard lock(g_settingsMutex);
    return g_settings;
}

std::wstring ReadStringSetting(PCWSTR name, PCWSTR fallback) {
    auto raw = WindhawkUtils::StringSetting::make(name);
    if (!raw.get()[0]) {
        return fallback;
    }
    return raw.get();
}

std::shared_ptr<const Settings> LoadSettings() {
    auto s = std::make_shared<Settings>();

    const std::wstring source = ReadStringSetting(L"sizeSource", L"hybrid");
    if (source == L"everything") {
        s->sizeSource = SizeSource::Everything;
    } else if (source == L"manual") {
        s->sizeSource = SizeSource::Manual;
    } else {
        s->sizeSource = SizeSource::Hybrid;
    }

    const std::wstring style = ReadStringSetting(L"displayStyle", L"right");
    s->displayStyle = (style == L"inline") ? DisplayStyle::Inline : DisplayStyle::Right;

    const std::wstring units = ReadStringSetting(L"units", L"explorer");
    if (units == L"binary") {
        s->units = SizeUnits::Binary;
    } else if (units == L"decimal") {
        s->units = SizeUnits::Decimal;
    } else {
        s->units = SizeUnits::Explorer;
    }

    s->showDrives = Wh_GetIntSetting(L"showDrives") != 0;

    const std::wstring driveFmt = ReadStringSetting(L"driveDisplayFormat", L"usedTotal");
    if (driveFmt == L"free") {
        s->driveDisplayFormat = DriveDisplayFormat::Free;
    } else if (driveFmt == L"used") {
        s->driveDisplayFormat = DriveDisplayFormat::Used;
    } else {
        s->driveDisplayFormat = DriveDisplayFormat::UsedTotal;
    }

    s->showScanningIndicator = Wh_GetIntSetting(L"showScanningIndicator") != 0;
    s->animateScanningIndicator = Wh_GetIntSetting(L"animateScanningIndicator") != 0;
    s->useMutedColor = Wh_GetIntSetting(L"useMutedColor") != 0;
    s->reservePinSpace = Wh_GetIntSetting(L"reservePinSpace") != 0;
    s->rightPadding = std::clamp(Wh_GetIntSetting(L"rightPadding"), 0, 128);
    s->cacheTtlSeconds = std::clamp(Wh_GetIntSetting(L"cacheTtlSeconds"), 5, 86400);

    const int minKB = std::max(0, Wh_GetIntSetting(L"minFolderSizeToShowKB"));
    s->minFolderSizeBytes = static_cast<uint64_t>(minKB) * 1024ULL;

    s->scanNetworkPaths = Wh_GetIntSetting(L"scanNetworkPaths") != 0;
    s->maxManualScanDepth = std::clamp(Wh_GetIntSetting(L"maxManualScanDepth"), 1, 64);

    const int maxEntries = std::clamp(Wh_GetIntSetting(L"maxManualScanEntries"), 1000, 5000000);
    s->maxManualScanEntries = static_cast<uint64_t>(maxEntries);

    const int maxTimeMs = std::clamp(Wh_GetIntSetting(L"maxManualScanTimeMs"), 100, 30000);
    s->maxManualScanTimeMs = static_cast<ULONGLONG>(maxTimeMs);

    return s;
}

// ---------------------------------------------------------------------------
// Path & formatting helpers
// ---------------------------------------------------------------------------

bool IsDriveRoot(std::wstring_view path) {
    return path.size() == 3 &&
           ((path[0] >= L'A' && path[0] <= L'Z') ||
            (path[0] >= L'a' && path[0] <= L'z')) &&
           path[1] == L':' && path[2] == L'\\';
}

bool IsUncPath(std::wstring_view path) {
    return path.size() >= 2 && path[0] == L'\\' && path[1] == L'\\';
}

bool IsNetworkPath(std::wstring_view path) {
    if (IsUncPath(path)) {
        return true;
    }
    if (path.size() >= 3 &&
        ((path[0] >= L'A' && path[0] <= L'Z') ||
         (path[0] >= L'a' && path[0] <= L'z')) &&
        path[1] == L':' && path[2] == L'\\') {
        const WCHAR root[] = {path[0], L':', L'\\', L'\0'};
        return GetDriveTypeW(root) == DRIVE_REMOTE;
    }
    return false;
}

std::wstring NormalizePathForLookup(std::wstring_view path) {
    std::wstring result(path);
    // Strip trailing backslashes except for drive roots (C:\).
    while (result.size() > 3 && result.back() == L'\\') {
        result.pop_back();
    }
    return result;
}

std::wstring MakeCacheKey(const std::wstring& normalizedPath) {
    std::wstring key = normalizedPath;
    CharLowerBuffW(key.data(), static_cast<DWORD>(key.size()));
    return key;
}

// Win32 file APIs reject paths of MAX_PATH or more unless the process opts in
// to long paths, which explorer.exe can't be assumed to do. Long paths are
// given the extended-length prefix: C:\x -> \\?\C:\x, \\srv\share -> \\?\UNC\srv\share.
// Short paths are left unchanged to keep the usual Win32 path normalization.
std::wstring ToApiPath(std::wstring path) {
    if (path.size() < MAX_PATH || path.starts_with(L"\\\\?\\")) {
        return path;
    }
    if (IsUncPath(path)) {
        return L"\\\\?\\UNC\\" + path.substr(2);
    }
    return L"\\\\?\\" + path;
}

// Builds a FindFirstFileExW pattern ("<dir>\*") usable at any path length.
std::wstring MakeFindPattern(const std::wstring& dir) {
    std::wstring pattern = dir;
    if (!pattern.empty() && pattern.back() != L'\\') {
        pattern.push_back(L'\\');
    }
    pattern.push_back(L'*');
    return ToApiPath(std::move(pattern));
}

bool IsReparsePoint(const std::wstring& path) {
    WIN32_FILE_ATTRIBUTE_DATA fad{};
    return GetFileAttributesExW(ToApiPath(path).c_str(), GetFileExInfoStandard, &fad) &&
           (fad.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT);
}

std::wstring FormatBytes(uint64_t bytes, SizeUnits units) {
    const double base = (units == SizeUnits::Decimal) ? 1000.0 : 1024.0;
    static constexpr PCWSTR kExplorerUnits[] = {L"B", L"KB", L"MB", L"GB", L"TB", L"PB"};
    static constexpr PCWSTR kBinaryUnits[] = {L"B", L"KiB", L"MiB", L"GiB", L"TiB", L"PiB"};
    static constexpr PCWSTR kDecimalUnits[] = {L"B", L"KB", L"MB", L"GB", L"TB", L"PB"};

    PCWSTR const* names = kExplorerUnits;
    if (units == SizeUnits::Binary) {
        names = kBinaryUnits;
    } else if (units == SizeUnits::Decimal) {
        names = kDecimalUnits;
    }

    if (bytes < static_cast<uint64_t>(base)) {
        WCHAR buf[64];
        swprintf_s(buf, L"%llu %s", static_cast<unsigned long long>(bytes), names[0]);
        return buf;
    }

    double value = static_cast<double>(bytes);
    size_t unitIndex = 0;
    constexpr size_t kMaxUnit = 5;
    while (value >= base && unitIndex < kMaxUnit) {
        value /= base;
        ++unitIndex;
    }

    // Compact precision: 2 decimals for <10, 1 decimal for <100, 0 for >=100.
    WCHAR buf[64];
    if (value < 10.0) {
        swprintf_s(buf, L"%.2f %s", value, names[unitIndex]);
    } else if (value < 100.0) {
        swprintf_s(buf, L"%.1f %s", value, names[unitIndex]);
    } else {
        swprintf_s(buf, L"%.0f %s", value, names[unitIndex]);
    }
    return buf;
}

COLORREF BlendColors(COLORREF fg, COLORREF bg, int fgWeightPercent) {
    const int bgWeight = 100 - fgWeightPercent;
    const int r = (GetRValue(fg) * fgWeightPercent + GetRValue(bg) * bgWeight) / 100;
    const int g = (GetGValue(fg) * fgWeightPercent + GetGValue(bg) * bgWeight) / 100;
    const int b = (GetBValue(fg) * fgWeightPercent + GetBValue(bg) * bgWeight) / 100;
    return RGB(r, g, b);
}

// ---------------------------------------------------------------------------
// Everything IPC (1.5 named pipe + 1.4 WM_COPYDATA fallback)
// ---------------------------------------------------------------------------

constexpr DWORD kEverything3CommandGetFolderSize = 18;
constexpr DWORD kEverything3ResponseOk = 200;
constexpr DWORD kEverything3ResponseOkMoreData = 100;

constexpr PCWSTR kEverythingIpcWndClass = L"EVERYTHING_TASKBAR_NOTIFICATION";
constexpr PCWSTR kEverythingIpcWndClass15a = L"EVERYTHING_TASKBAR_NOTIFICATION_(1.5a)";
constexpr DWORD kEverythingIpcMatchCase = 0x00000001;
constexpr DWORD kEverythingIpcMatchDiacritics = 0x00000010;
constexpr DWORD kEverythingIpcCopyDataQuery2W = 18;
constexpr DWORD kEverythingIpcSortNameAscending = 1;
constexpr DWORD kEverythingIpcQuery2RequestSize = 0x00000010;
constexpr DWORD kEverythingTimeoutMs = 1000;

struct Everything3MessageHeader {
    DWORD code;
    DWORD size;
};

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

bool PipeWriteAll(HANDLE pipe, const void* data, DWORD size, HANDLE event, ULONGLONG deadline) {
    const BYTE* ptr = static_cast<const BYTE*>(data);
    DWORD remaining = size;
    while (remaining > 0) {
        const ULONGLONG now = GetTickCount64();
        if (now >= deadline) {
            return false;
        }
        const DWORD timeoutMs = static_cast<DWORD>(deadline - now);

        OVERLAPPED ov{};
        ov.hEvent = event;
        ResetEvent(event);

        DWORD written = 0;
        if (!WriteFile(pipe, ptr, remaining, &written, &ov)) {
            const DWORD err = GetLastError();
            if (err != ERROR_IO_PENDING) {
                return false;
            }
            if (WaitForSingleObject(event, timeoutMs) != WAIT_OBJECT_0) {
                CancelIoEx(pipe, &ov);
                DWORD unused = 0;
                GetOverlappedResult(pipe, &ov, &unused, TRUE);
                return false;
            }
            if (!GetOverlappedResult(pipe, &ov, &written, FALSE)) {
                return false;
            }
        }
        if (written == 0) {
            return false;
        }
        ptr += written;
        remaining -= written;
    }
    return true;
}

bool PipeReadAll(HANDLE pipe, void* data, DWORD size, HANDLE event, ULONGLONG deadline) {
    BYTE* ptr = static_cast<BYTE*>(data);
    DWORD remaining = size;
    while (remaining > 0) {
        const ULONGLONG now = GetTickCount64();
        if (now >= deadline) {
            return false;
        }
        const DWORD timeoutMs = static_cast<DWORD>(deadline - now);

        OVERLAPPED ov{};
        ov.hEvent = event;
        ResetEvent(event);

        DWORD read = 0;
        if (!ReadFile(pipe, ptr, remaining, &read, &ov)) {
            const DWORD err = GetLastError();
            if (err != ERROR_IO_PENDING) {
                return false;
            }
            if (WaitForSingleObject(event, timeoutMs) != WAIT_OBJECT_0) {
                CancelIoEx(pipe, &ov);
                DWORD unused = 0;
                GetOverlappedResult(pipe, &ov, &unused, TRUE);
                return false;
            }
            if (!GetOverlappedResult(pipe, &ov, &read, FALSE)) {
                return false;
            }
        }
        if (read == 0) {
            return false;
        }
        ptr += read;
        remaining -= read;
    }
    return true;
}

std::string WideToUtf8(std::wstring_view ws) {
    if (ws.empty()) {
        return {};
    }
    const int needed = WideCharToMultiByte(
        CP_UTF8, 0, ws.data(), static_cast<int>(ws.size()),
        nullptr, 0, nullptr, nullptr);
    if (needed <= 0) {
        return {};
    }
    std::string out(needed, '\0');
    WideCharToMultiByte(
        CP_UTF8, 0, ws.data(), static_cast<int>(ws.size()),
        out.data(), needed, nullptr, nullptr);
    return out;
}

enum class EverythingResult {
    Ok,
    Unavailable,
    NotIndexed,
};

EverythingResult QueryEverything15Pipe(PCWSTR pipeName, const std::wstring& folderPath, uint64_t* outSize) {
    HANDLE pipe = CreateFileW(
        pipeName, GENERIC_READ | GENERIC_WRITE, 0, nullptr,
        OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
    if (pipe == INVALID_HANDLE_VALUE) {
        return EverythingResult::Unavailable;
    }

    HANDLE event = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!event) {
        CloseHandle(pipe);
        return EverythingResult::Unavailable;
    }

    const std::string utf8Path = WideToUtf8(folderPath);
    const ULONGLONG deadline = GetTickCount64() + kEverythingTimeoutMs;

    Everything3MessageHeader req{
        kEverything3CommandGetFolderSize,
        static_cast<DWORD>(utf8Path.size()),
    };

    EverythingResult result = EverythingResult::Unavailable;
    if (!utf8Path.empty() &&
        PipeWriteAll(pipe, &req, sizeof(req), event, deadline) &&
        PipeWriteAll(pipe, utf8Path.data(), req.size, event, deadline)) {
        Everything3MessageHeader resp{};
        if (PipeReadAll(pipe, &resp, sizeof(resp), event, deadline)) {
            if ((resp.code == kEverything3ResponseOk ||
                 resp.code == kEverything3ResponseOkMoreData) &&
                resp.size == sizeof(uint64_t)) {
                uint64_t value = 0;
                if (PipeReadAll(pipe, &value, sizeof(value), event, deadline)) {
                    if (value == std::numeric_limits<uint64_t>::max()) {
                        result = EverythingResult::NotIndexed;
                    } else if (value == 0 && IsReparsePoint(folderPath)) {
                        result = EverythingResult::NotIndexed;
                    } else {
                        *outSize = value;
                        result = EverythingResult::Ok;
                    }
                }
            } else {
                result = EverythingResult::NotIndexed;
            }
        }
    }

    CloseHandle(event);
    CloseHandle(pipe);
    return result;
}

// Everything 1.4 WM_COPYDATA receiver thread.
std::mutex g_ev14ThreadMutex;
HANDLE g_ev14Thread = nullptr;
DWORD g_ev14ThreadId = 0;
HANDLE g_ev14ReadyEvent = nullptr;
std::atomic<HWND> g_ev14ReceiverWnd = nullptr;

std::mutex g_ev14QueryMutex;
std::mutex g_ev14CopyDataMutex;
HANDLE g_ev14ReplyEvent = nullptr;
DWORD g_ev14ActiveReplyId = 0;
bool g_ev14ReplyHasItem = false;
int64_t g_ev14ReplySize = 0;
std::atomic<DWORD> g_ev14ReplyCounter = 0;

HMODULE GetCurrentModuleHandle() {
    HMODULE module = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&GetCurrentModuleHandle), &module);
    return module;
}

LRESULT CALLBACK Everything14ReceiverWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_COPYDATA) {
        std::lock_guard lock(g_ev14CopyDataMutex);
        const auto* cds = reinterpret_cast<const COPYDATASTRUCT*>(lParam);
        if (cds && cds->lpData && cds->cbData >= sizeof(EverythingIpcList2) &&
            g_ev14ActiveReplyId != 0 && cds->dwData == g_ev14ActiveReplyId) {
            const BYTE* base = static_cast<const BYTE*>(cds->lpData);
            const auto* list = reinterpret_cast<const EverythingIpcList2*>(base);
            g_ev14ReplySize = 0;
            g_ev14ReplyHasItem = false;
            // Locate the first item's data through its data_offset (relative to
            // the start of the list, as in the Everything SDK) instead of
            // assuming it directly follows the item array. Validate every
            // offset against cbData since the buffer comes from another process.
            if (list->numitems > 0 &&
                (list->request_flags & kEverythingIpcQuery2RequestSize) &&
                cds->cbData >= sizeof(EverythingIpcList2) + sizeof(EverythingIpcItem2)) {
                const auto* item = reinterpret_cast<const EverythingIpcItem2*>(list + 1);
                const uint64_t dataOffset = item->data_offset;
                if (dataOffset >= sizeof(EverythingIpcList2) + sizeof(EverythingIpcItem2) &&
                    dataOffset + sizeof(int64_t) <= cds->cbData) {
                    int64_t size = 0;
                    memcpy(&size, base + dataOffset, sizeof(size));
                    g_ev14ReplySize = size;
                    g_ev14ReplyHasItem = (size >= 0);
                }
            }
            if (g_ev14ReplyEvent) {
                SetEvent(g_ev14ReplyEvent);
            }
        }
        return TRUE;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI Everything14ReceiverThread(void*) {
    constexpr WCHAR kClassName[] = L"WindhawkNavPaneSizesEv14_" WH_MOD_ID;
    HINSTANCE instance = GetCurrentModuleHandle();

    HANDLE replyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!replyEvent) {
        SetEvent(g_ev14ReadyEvent);
        return 1;
    }

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = Everything14ReceiverWndProc;
    wc.hInstance = instance;
    wc.lpszClassName = kClassName;
    if (!RegisterClassExW(&wc)) {
        CloseHandle(replyEvent);
        SetEvent(g_ev14ReadyEvent);
        return 1;
    }

    HWND wnd = CreateWindowExW(
        0, kClassName, nullptr, 0, 0, 0, 0, 0,
        HWND_MESSAGE, nullptr, instance, nullptr);
    if (!wnd) {
        UnregisterClassW(kClassName, instance);
        CloseHandle(replyEvent);
        SetEvent(g_ev14ReadyEvent);
        return 1;
    }

    {
        std::lock_guard lock(g_ev14CopyDataMutex);
        g_ev14ReplyEvent = replyEvent;
    }
    g_ev14ReceiverWnd = wnd;
    SetEvent(g_ev14ReadyEvent);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.hwnd == nullptr && msg.message == WM_APP) {
            break;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    g_ev14ReceiverWnd = nullptr;
    {
        std::lock_guard lock(g_ev14CopyDataMutex);
        g_ev14ReplyEvent = nullptr;
    }
    DestroyWindow(wnd);
    UnregisterClassW(kClassName, instance);
    CloseHandle(replyEvent);
    return 0;
}

bool EnsureEverything14Receiver() {
    if (g_ev14ReceiverWnd.load()) {
        return true;
    }
    std::lock_guard lock(g_ev14ThreadMutex);
    if (g_ev14Thread) {
        return g_ev14ReceiverWnd.load() != nullptr;
    }
    g_ev14ReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_ev14ReadyEvent) {
        return false;
    }
    g_ev14Thread = CreateThread(
        nullptr, 0, Everything14ReceiverThread, nullptr, 0, &g_ev14ThreadId);
    if (g_ev14Thread) {
        WaitForSingleObject(g_ev14ReadyEvent, INFINITE);
    }
    CloseHandle(g_ev14ReadyEvent);
    g_ev14ReadyEvent = nullptr;
    return g_ev14ReceiverWnd.load() != nullptr;
}

void StopEverything14Receiver() {
    std::lock_guard lock(g_ev14ThreadMutex);
    if (g_ev14Thread) {
        PostThreadMessageW(g_ev14ThreadId, WM_APP, 0, 0);
        WaitForSingleObject(g_ev14Thread, INFINITE);
        CloseHandle(g_ev14Thread);
        g_ev14Thread = nullptr;
        g_ev14ThreadId = 0;
    }
}

EverythingResult QueryEverything14Ipc(const std::wstring& folderPath, uint64_t* outSize) {
    HWND hEverything = FindWindowW(kEverythingIpcWndClass15a, nullptr);
    if (!hEverything) {
        hEverything = FindWindowW(kEverythingIpcWndClass, nullptr);
    }
    if (!hEverything) {
        return EverythingResult::Unavailable;
    }

    if (!EnsureEverything14Receiver()) {
        return EverythingResult::Unavailable;
    }

    HWND hReceiver = g_ev14ReceiverWnd.load();
    if (!hReceiver) {
        return EverythingResult::Unavailable;
    }

    constexpr PCWSTR kPrefix = L"folder:wfn:\"";
    constexpr PCWSTR kSuffix = L"\"";
    const std::wstring queryText = std::wstring(kPrefix) + folderPath + kSuffix;
    const DWORD queryBytes = static_cast<DWORD>(
        sizeof(EverythingIpcQuery2) + (queryText.size() + 1) * sizeof(WCHAR));

    std::vector<BYTE> buffer(queryBytes, 0);
    auto* query = reinterpret_cast<EverythingIpcQuery2*>(buffer.data());
    const DWORD replyId = ++g_ev14ReplyCounter;

    query->reply_hwnd = static_cast<DWORD>(reinterpret_cast<DWORD_PTR>(hReceiver));
    query->reply_copydata_message = replyId;
    query->search_flags = kEverythingIpcMatchCase | kEverythingIpcMatchDiacritics;
    query->offset = 0;
    query->max_results = 1;
    query->request_flags = kEverythingIpcQuery2RequestSize;
    query->sort_type = kEverythingIpcSortNameAscending;
    memcpy(query + 1, queryText.c_str(), (queryText.size() + 1) * sizeof(WCHAR));

    COPYDATASTRUCT cds{};
    cds.dwData = kEverythingIpcCopyDataQuery2W;
    cds.cbData = queryBytes;
    cds.lpData = query;

    std::lock_guard queryLock(g_ev14QueryMutex);
    HANDLE replyEvent = nullptr;
    {
        std::lock_guard copyLock(g_ev14CopyDataMutex);
        replyEvent = g_ev14ReplyEvent;
        if (!replyEvent) {
            return EverythingResult::Unavailable;
        }
        g_ev14ActiveReplyId = replyId;
        g_ev14ReplyHasItem = false;
        g_ev14ReplySize = 0;
        ResetEvent(replyEvent);
    }

    EverythingResult result = EverythingResult::Unavailable;
    LRESULT sent = SendMessageTimeoutW(
        hEverything, WM_COPYDATA, reinterpret_cast<WPARAM>(hReceiver),
        reinterpret_cast<LPARAM>(&cds),
        SMTO_BLOCK | SMTO_ABORTIFHUNG, kEverythingTimeoutMs, nullptr);
    if (sent) {
        if (WaitForSingleObject(replyEvent, kEverythingTimeoutMs) == WAIT_OBJECT_0) {
            std::lock_guard copyLock(g_ev14CopyDataMutex);
            if (!g_ev14ReplyHasItem) {
                result = EverythingResult::NotIndexed;
            } else if (g_ev14ReplySize == 0 && IsReparsePoint(folderPath)) {
                result = EverythingResult::NotIndexed;
            } else {
                *outSize = static_cast<uint64_t>(g_ev14ReplySize);
                result = EverythingResult::Ok;
            }
        }
    }

    {
        std::lock_guard copyLock(g_ev14CopyDataMutex);
        g_ev14ActiveReplyId = 0;
    }

    return result;
}

EverythingResult QueryEverythingFolderSize(const std::wstring& folderPath, uint64_t* outSize) {
    // Prefer Everything 1.5 named pipe (much faster, no receiver window needed).
    EverythingResult r = QueryEverything15Pipe(
        L"\\\\.\\PIPE\\Everything IPC", folderPath, outSize);
    if (r == EverythingResult::Unavailable) {
        r = QueryEverything15Pipe(
            L"\\\\.\\PIPE\\Everything IPC (1.5a)", folderPath, outSize);
    }
    if (r != EverythingResult::Unavailable) {
        return r;
    }
    // Fall back to Everything 1.4 WM_COPYDATA IPC.
    return QueryEverything14Ipc(folderPath, outSize);
}

// ---------------------------------------------------------------------------
// Cache & background worker
// ---------------------------------------------------------------------------

enum class EntryState {
    Pending,
    Ready,
    Unavailable,
};

struct DirectChildRecord {
    std::wstring key;
    uint64_t scannedBytes = 0;
    bool complete = false;
};

struct CacheEntry {
    EntryState state = EntryState::Pending;
    uint64_t sizeBytes = 0;   // Folder size, or used bytes for drives.
    uint64_t totalBytes = 0;  // Drive total capacity (0 for folders).
    bool isDrive = false;
    bool isPartial = false;
    bool directSubdirsComplete = false;
    uint64_t directFilesBytes = 0;
    std::vector<DirectChildRecord> directChildren;
    ULONGLONG updatedTick = 0;
};

struct DisplayEntry {
    EntryState state = EntryState::Pending;
    uint64_t sizeBytes = 0;   // Folder size, or used bytes for drives.
    uint64_t totalBytes = 0;  // Drive total capacity (0 for folders).
    bool isDrive = false;
    bool isPartial = false;
};

struct WorkItem {
    std::wstring key;
    std::wstring path;
    bool isDrive = false;
    HWND targetTree = nullptr;
};

std::mutex g_cacheMutex;
std::unordered_map<std::wstring, CacheEntry> g_cache;
std::deque<WorkItem> g_queue;
std::unordered_set<std::wstring> g_queuedKeys;
uint64_t g_cacheGeneration = 0;
std::condition_variable g_queueCv;
HANDLE g_workerThread = nullptr;
std::atomic<bool> g_stopWorker = false;

std::mutex g_treesMutex;
std::unordered_set<HWND> g_knownTrees;

constexpr size_t kMaxCacheEntries = 4096;
constexpr size_t kMaxQueueSize = 256;
// When the cache is full, evict down to this size so eviction runs rarely.
constexpr size_t kCacheEvictTarget = kMaxCacheEntries * 3 / 4;

DisplayEntry ToDisplayEntry(const CacheEntry& entry) {
    return {
        entry.state,
        entry.sizeBytes,
        entry.totalBytes,
        entry.isDrive,
        entry.isPartial,
    };
}

// Keeps the work queue bounded by dropping the oldest queued items (at the
// back, since newly painted rows are pushed to the front). Any Pending cache
// entry for a dropped item is removed so a later paint will re-queue it.
// Caller must hold g_cacheMutex.
void EnqueueWorkItemLocked(WorkItem item) {
    if (g_queuedKeys.contains(item.key)) {
        return;
    }
    while (g_queue.size() >= kMaxQueueSize) {
        WorkItem dropped = std::move(g_queue.back());
        g_queue.pop_back();
        g_queuedKeys.erase(dropped.key);
        auto it = g_cache.find(dropped.key);
        if (it != g_cache.end() && it->second.state == EntryState::Pending) {
            g_cache.erase(it);
        }
    }
    g_queuedKeys.insert(item.key);
    g_queue.push_front(std::move(item));
    g_queueCv.notify_one();
}

// Evicts expired entries first, then the least recently updated ones, until
// the cache is at kCacheEvictTarget. Pending entries are kept: their scan is
// queued or in flight and the worker will write the result back anyway.
// Caller must hold g_cacheMutex.
void EvictOldestCacheEntriesLocked(ULONGLONG now, ULONGLONG ttlMs) {
    for (auto it = g_cache.begin(); it != g_cache.end();) {
        if (it->second.state != EntryState::Pending &&
            (now - it->second.updatedTick) >= ttlMs) {
            it = g_cache.erase(it);
        } else {
            ++it;
        }
    }
    if (g_cache.size() <= kCacheEvictTarget) {
        return;
    }

    std::vector<std::pair<ULONGLONG, const std::wstring*>> candidates;
    candidates.reserve(g_cache.size());
    for (const auto& [key, entry] : g_cache) {
        if (entry.state != EntryState::Pending) {
            candidates.emplace_back(entry.updatedTick, &key);
        }
    }

    const size_t excess = g_cache.size() - kCacheEvictTarget;
    const size_t evictCount = std::min(excess, candidates.size());
    if (evictCount == 0) {
        return;
    }
    std::nth_element(candidates.begin(), candidates.begin() + (evictCount - 1),
                     candidates.end(), [](const auto& a, const auto& b) {
                         return a.first < b.first;
                     });
    // Copy keys first: erasing invalidates the key pointers held in candidates.
    std::vector<std::wstring> victims;
    victims.reserve(evictCount);
    for (size_t i = 0; i < evictCount; ++i) {
        victims.push_back(*candidates[i].second);
    }
    for (const auto& victim : victims) {
        g_cache.erase(victim);
    }
}

std::wstring GetParentCacheKey(const std::wstring& key) {
    if (key.size() <= 3) {
        return {};
    }
    const size_t pos = key.rfind(L'\\');
    if (pos == std::wstring::npos) {
        return {};
    }
    if (pos == 2 && key[1] == L':') {
        return key.substr(0, 3);
    }
    return key.substr(0, pos);
}

bool TryLookupExactCachedBytes(
    const std::wstring& key,
    ULONGLONG now,
    ULONGLONG ttlMs,
    uint64_t* outBytes) {
    std::lock_guard lock(g_cacheMutex);
    auto it = g_cache.find(key);
    if (it == g_cache.end()) {
        return false;
    }
    const auto& entry = it->second;
    if (entry.state != EntryState::Ready || entry.isDrive || entry.isPartial) {
        return false;
    }
    if ((now - entry.updatedTick) >= ttlMs) {
        return false;
    }
    *outBytes = entry.sizeBytes;
    return true;
}

// Recomputes a partial folder entry's lower-bound total (and flips isPartial
// to false if every direct child is now complete) using cached direct child
// entries. Strictly disjoint (directFilesBytes + sum of direct child subtrees),
// so it can never double-count. Caller must hold g_cacheMutex.
bool ApplyRollUpLocked(CacheEntry& entry) {
    if (entry.state != EntryState::Ready || entry.isDrive ||
        !entry.isPartial || !entry.directSubdirsComplete) {
        return false;
    }

    uint64_t total = entry.directFilesBytes;
    bool allComplete = true;

    for (const auto& child : entry.directChildren) {
        uint64_t bestBytes = child.scannedBytes;
        bool childComplete = child.complete;

        auto childIt = g_cache.find(child.key);
        if (childIt != g_cache.end() &&
            childIt->second.state == EntryState::Ready &&
            !childIt->second.isDrive) {
            if (childIt->second.sizeBytes > bestBytes) {
                bestBytes = childIt->second.sizeBytes;
            }
            if (!childIt->second.isPartial) {
                childComplete = true;
            }
        }

        total += bestBytes;
        if (!childComplete) {
            allComplete = false;
        }
    }

    bool changed = false;
    if (total > entry.sizeBytes) {
        entry.sizeBytes = total;
        changed = true;
    }
    if (allComplete && entry.isPartial) {
        entry.isPartial = false;
        entry.directChildren.clear();
        entry.directChildren.shrink_to_fit();
        changed = true;
    }
    return changed;
}

// Propagates improved sizes upward to any cached partial ancestors.
// Caller must hold g_cacheMutex.
bool RollUpAncestorsLocked(const std::wstring& childKey) {
    bool anyChanged = false;
    std::wstring currentKey = GetParentCacheKey(childKey);
    while (!currentKey.empty()) {
        auto it = g_cache.find(currentKey);
        if (it == g_cache.end()) {
            break;
        }
        if (ApplyRollUpLocked(it->second)) {
            anyChanged = true;
        }
        currentKey = GetParentCacheKey(currentKey);
    }
    return anyChanged;
}

// ---------------------------------------------------------------------------
// Manual iterative BFS folder scanner with cached-child reuse
// ---------------------------------------------------------------------------

struct ScanResult {
    bool ok = false;
    uint64_t bytes = 0;
    bool partial = false;
    bool directSubdirsComplete = false;
    uint64_t directFilesBytes = 0;
    std::vector<DirectChildRecord> directChildren;
};

ScanResult ScanFolderManually(const std::wstring& rootPath, const Settings& settings) {
    ScanResult out{};
    if (rootPath.empty()) {
        return out;
    }

    const ULONGLONG now = GetTickCount64();
    const ULONGLONG deadline = now + settings.maxManualScanTimeMs;
    const ULONGLONG ttlMs = static_cast<ULONGLONG>(settings.cacheTtlSeconds) * 1000ULL;
    uint64_t visitedEntries = 0;

    // Step 1: Enumerate rootPath's direct entries first so directFilesBytes and
    // every direct non-reparse subdirectory are recorded even if a huge child
    // later hits the time or entry budget.
    struct QueueItem {
        std::wstring path;
        int depth;
        size_t childIdx;
    };

    std::deque<QueueItem> bfsQueue;
    out.directSubdirsComplete = true;

    {
        const std::wstring pattern = MakeFindPattern(rootPath);

        WIN32_FIND_DATAW ffd{};
        HANDLE hFind = FindFirstFileExW(
            pattern.c_str(), FindExInfoBasic, &ffd,
            FindExSearchNameMatch, nullptr, FIND_FIRST_EX_LARGE_FETCH);
        if (hFind == INVALID_HANDLE_VALUE) {
            out.directSubdirsComplete = false;
            return out;
        }

        out.ok = true;

        do {
            if (g_stopWorker.load(std::memory_order_relaxed)) {
                FindClose(hFind);
                return {};
            }

            if ((ffd.cFileName[0] == L'.' && ffd.cFileName[1] == L'\0') ||
                (ffd.cFileName[0] == L'.' && ffd.cFileName[1] == L'.' && ffd.cFileName[2] == L'\0')) {
                continue;
            }

            ++visitedEntries;
            if (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                // Skip symlinks/junctions to prevent infinite loops and double-counting.
                if (ffd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) {
                    continue;
                }

                std::wstring childPath = rootPath;
                if (childPath.back() != L'\\') {
                    childPath.push_back(L'\\');
                }
                childPath += ffd.cFileName;

                DirectChildRecord rec{};
                rec.key = MakeCacheKey(childPath);

                uint64_t cachedBytes = 0;
                if (TryLookupExactCachedBytes(rec.key, now, ttlMs, &cachedBytes)) {
                    // Reuse completed cached subtree without re-walking it.
                    rec.scannedBytes = cachedBytes;
                    rec.complete = true;
                    out.directChildren.push_back(std::move(rec));
                } else {
                    const size_t childIdx = out.directChildren.size();
                    rec.complete = true;
                    out.directChildren.push_back(std::move(rec));
                    if (settings.maxManualScanDepth > 0) {
                        bfsQueue.push_back({std::move(childPath), 1, childIdx});
                    } else {
                        out.directChildren[childIdx].complete = false;
                    }
                }
            } else {
                const uint64_t fileSize =
                    (static_cast<uint64_t>(ffd.nFileSizeHigh) << 32) |
                    static_cast<uint64_t>(ffd.nFileSizeLow);
                out.directFilesBytes += fileSize;
            }

            if (visitedEntries >= settings.maxManualScanEntries ||
                (visitedEntries % 512 == 0 && GetTickCount64() >= deadline)) {
                out.directSubdirsComplete = false;
                break;
            }
        } while (FindNextFileW(hFind, &ffd));

        FindClose(hFind);
    }

    // Step 2: Breadth-first scan across remaining direct child subtrees so the
    // budget is shared evenly instead of being exhausted by one deep folder.
    bool stoppedEarly = !out.directSubdirsComplete;

    while (!bfsQueue.empty() && !stoppedEarly) {
        if (g_stopWorker.load(std::memory_order_relaxed)) {
            return {};
        }

        if (visitedEntries >= settings.maxManualScanEntries ||
            GetTickCount64() >= deadline) {
            stoppedEarly = true;
            break;
        }

        QueueItem current = std::move(bfsQueue.front());
        bfsQueue.pop_front();

        const std::wstring pattern = MakeFindPattern(current.path);

        WIN32_FIND_DATAW ffd{};
        HANDLE hFind = FindFirstFileExW(
            pattern.c_str(), FindExInfoBasic, &ffd,
            FindExSearchNameMatch, nullptr, FIND_FIRST_EX_LARGE_FETCH);
        if (hFind == INVALID_HANDLE_VALUE) {
            if (GetLastError() == ERROR_ACCESS_DENIED) {
                out.directChildren[current.childIdx].complete = false;
            }
            continue;
        }

        do {
            if (g_stopWorker.load(std::memory_order_relaxed)) {
                FindClose(hFind);
                return {};
            }

            if ((ffd.cFileName[0] == L'.' && ffd.cFileName[1] == L'\0') ||
                (ffd.cFileName[0] == L'.' && ffd.cFileName[1] == L'.' && ffd.cFileName[2] == L'\0')) {
                continue;
            }

            ++visitedEntries;
            if (visitedEntries >= settings.maxManualScanEntries ||
                (visitedEntries % 256 == 0 && GetTickCount64() >= deadline)) {
                out.directChildren[current.childIdx].complete = false;
                stoppedEarly = true;
                break;
            }

            if (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                if (ffd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) {
                    continue;
                }
                if (current.depth < settings.maxManualScanDepth) {
                    std::wstring subPath = current.path;
                    if (!subPath.empty() && subPath.back() != L'\\') {
                        subPath.push_back(L'\\');
                    }
                    subPath += ffd.cFileName;

                    uint64_t cachedBytes = 0;
                    if (TryLookupExactCachedBytes(
                            MakeCacheKey(subPath), now, ttlMs, &cachedBytes)) {
                        out.directChildren[current.childIdx].scannedBytes += cachedBytes;
                    } else {
                        bfsQueue.push_back(
                            {std::move(subPath), current.depth + 1, current.childIdx});
                    }
                } else {
                    out.directChildren[current.childIdx].complete = false;
                }
            } else {
                const uint64_t fileSize =
                    (static_cast<uint64_t>(ffd.nFileSizeHigh) << 32) |
                    static_cast<uint64_t>(ffd.nFileSizeLow);
                out.directChildren[current.childIdx].scannedBytes += fileSize;
            }
        } while (FindNextFileW(hFind, &ffd));

        FindClose(hFind);
    }

    // Any child that still has unvisited directories in the queue is incomplete.
    for (const auto& remaining : bfsQueue) {
        out.directChildren[remaining.childIdx].complete = false;
    }

    out.bytes = out.directFilesBytes;
    out.partial = !out.directSubdirsComplete;
    for (const auto& child : out.directChildren) {
        out.bytes += child.scannedBytes;
        if (!child.complete) {
            out.partial = true;
        }
    }

    if (!out.partial || !out.directSubdirsComplete) {
        out.directChildren.clear();
        out.directChildren.shrink_to_fit();
    }

    return out;
}

void RegisterTreeWindow(HWND tree) {
    std::lock_guard lock(g_treesMutex);
    g_knownTrees.insert(tree);
}

void InvalidateAllKnownTrees() {
    std::vector<HWND> trees;
    {
        std::lock_guard lock(g_treesMutex);
        for (auto it = g_knownTrees.begin(); it != g_knownTrees.end();) {
            if (IsWindow(*it)) {
                trees.push_back(*it);
                ++it;
            } else {
                it = g_knownTrees.erase(it);
            }
        }
    }
    for (HWND tree : trees) {
        InvalidateRect(tree, nullptr, FALSE);
    }
}

void ClearCacheAndRepaint() {
    {
        std::lock_guard lock(g_cacheMutex);
        ++g_cacheGeneration;
        g_cache.clear();
        g_queue.clear();
        g_queuedKeys.clear();
    }
    InvalidateAllKnownTrees();
}

std::optional<DisplayEntry> LookupOrEnqueue(
    const std::wstring& normalizedPath,
    bool isDrive,
    HWND tree,
    const Settings& settings) {
    if (isDrive && !settings.showDrives) {
        return std::nullopt;
    }
    if (!settings.scanNetworkPaths && IsNetworkPath(normalizedPath)) {
        return std::nullopt;
    }

    const std::wstring key = MakeCacheKey(normalizedPath);
    const ULONGLONG now = GetTickCount64();
    const ULONGLONG ttlMs = static_cast<ULONGLONG>(settings.cacheTtlSeconds) * 1000ULL;

    std::lock_guard lock(g_cacheMutex);
    auto it = g_cache.find(key);
    if (it != g_cache.end()) {
        const bool expired =
            it->second.state != EntryState::Pending &&
            (now - it->second.updatedTick) >= ttlMs;
        if (!expired) {
            return ToDisplayEntry(it->second);
        }
        // Re-queue expired item while returning stale value if Ready.
        const DisplayEntry stale = ToDisplayEntry(it->second);
        it->second.updatedTick = now;  // Avoid re-queue storm while pending.
        EnqueueWorkItemLocked({key, normalizedPath, isDrive, tree});
        if (stale.state == EntryState::Ready) {
            return stale;
        }
        return DisplayEntry{EntryState::Pending};
    }

    // Bound memory over long Explorer sessions without discarding everything
    // (which would also drop partial ancestors' roll-up bookkeeping).
    if (g_cache.size() >= kMaxCacheEntries) {
        EvictOldestCacheEntriesLocked(now, ttlMs);
    }

    CacheEntry pending{};
    pending.state = EntryState::Pending;
    pending.isDrive = isDrive;
    pending.updatedTick = now;
    g_cache.emplace(key, pending);

    EnqueueWorkItemLocked({key, normalizedPath, isDrive, tree});

    return ToDisplayEntry(pending);
}

DWORD WINAPI WorkerThreadProc(void*) {
    SetThreadPriority(GetCurrentThread(), THREAD_MODE_BACKGROUND_BEGIN);

    while (true) {
        WorkItem item;
        uint64_t generation = 0;
        {
            std::unique_lock lock(g_cacheMutex);
            g_queueCv.wait(lock, [] {
                return g_stopWorker.load(std::memory_order_acquire) || !g_queue.empty();
            });
            if (g_stopWorker.load(std::memory_order_acquire)) {
                break;
            }
            item = std::move(g_queue.front());
            g_queue.pop_front();
            g_queuedKeys.erase(item.key);
            generation = g_cacheGeneration;

            // Skip work queued for a window that was closed or hidden before we
            // reached it; drop its Pending entry so a later paint re-queues it.
            if (!item.targetTree || !IsWindow(item.targetTree) ||
                !IsWindowVisible(item.targetTree)) {
                auto it = g_cache.find(item.key);
                if (it != g_cache.end() && it->second.state == EntryState::Pending) {
                    g_cache.erase(it);
                }
                continue;
            }
        }

        const auto settings = CurrentSettings();

        CacheEntry result{};
        result.isDrive = item.isDrive;
        result.updatedTick = GetTickCount64();

        if (item.isDrive) {
            const UINT driveType = GetDriveTypeW(item.path.c_str());
            if (driveType == DRIVE_NO_ROOT_DIR || driveType == DRIVE_CDROM ||
                (driveType == DRIVE_REMOTE && !settings->scanNetworkPaths)) {
                result.state = EntryState::Unavailable;
            } else {
                ULARGE_INTEGER freeBytesAvailable{};
                ULARGE_INTEGER totalBytes{};
                ULARGE_INTEGER totalFreeBytes{};
                if (GetDiskFreeSpaceExW(
                        item.path.c_str(), &freeBytesAvailable,
                        &totalBytes, &totalFreeBytes) &&
                    totalBytes.QuadPart > 0) {
                    result.state = EntryState::Ready;
                    result.totalBytes = totalBytes.QuadPart;
                    result.sizeBytes =
                        (totalFreeBytes.QuadPart <= totalBytes.QuadPart)
                            ? (totalBytes.QuadPart - totalFreeBytes.QuadPart)
                            : 0;
                } else {
                    result.state = EntryState::Unavailable;
                }
            }
        } else {
            bool resolved = false;

            if (settings->sizeSource == SizeSource::Hybrid ||
                settings->sizeSource == SizeSource::Everything) {
                uint64_t evSize = 0;
                if (QueryEverythingFolderSize(item.path, &evSize) == EverythingResult::Ok) {
                    result.state = EntryState::Ready;
                    result.sizeBytes = evSize;
                    result.isPartial = false;
                    resolved = true;
                }
            }

            if (!resolved &&
                (settings->sizeSource == SizeSource::Hybrid ||
                 settings->sizeSource == SizeSource::Manual)) {
                if (g_stopWorker.load(std::memory_order_acquire)) {
                    break;
                }
                ScanResult scan = ScanFolderManually(item.path, *settings);
                if (scan.ok || scan.partial) {
                    result.state = EntryState::Ready;
                    result.sizeBytes = scan.bytes;
                    result.isPartial = scan.partial;
                    result.directSubdirsComplete = scan.directSubdirsComplete;
                    result.directFilesBytes = scan.directFilesBytes;
                    result.directChildren = std::move(scan.directChildren);
                    resolved = true;
                }
            }

            if (!resolved) {
                result.state = EntryState::Unavailable;
            }
        }

        if (g_stopWorker.load(std::memory_order_acquire)) {
            break;
        }

        bool stored = false;
        result.updatedTick = GetTickCount64();
        {
            std::lock_guard lock(g_cacheMutex);
            // Drop results computed before a cache-clearing settings change.
            if (generation == g_cacheGeneration) {
                // Fold in any cached direct children (including partial ones that
                // finished while this folder was being scanned).
                ApplyRollUpLocked(result);
                g_cache[item.key] = std::move(result);
                // Propagate improved size upward to any cached partial ancestors.
                if (!item.isDrive) {
                    RollUpAncestorsLocked(item.key);
                }
                stored = true;
            }
        }

        if (stored) {
            InvalidateAllKnownTrees();
        }
    }

    SetThreadPriority(GetCurrentThread(), THREAD_MODE_BACKGROUND_END);
    return 0;
}

// ---------------------------------------------------------------------------
// Demand-driven sliding-dot animation ticker (0% CPU when idle)
// ---------------------------------------------------------------------------

constexpr DWORD kAnimIntervalMs = 350;
constexpr unsigned kAnimFrameCount = 3;
constexpr size_t kMaxAnimRectsPerTree = 128;

std::mutex g_animMutex;
std::unordered_map<HWND, std::vector<RECT>> g_pendingAnimRects;
std::condition_variable g_animCv;
HANDLE g_animThread = nullptr;
std::atomic<unsigned> g_animFrame = 0;

bool AreClientAnimationsEnabled() {
    BOOL enabled = TRUE;
    if (SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &enabled, 0)) {
        return enabled != FALSE;
    }
    return true;
}

DWORD WINAPI AnimTickerThreadProc(void*) {
    while (true) {
        {
            std::unique_lock lock(g_animMutex);
            g_animCv.wait(lock, [] {
                return g_stopWorker.load(std::memory_order_acquire) ||
                       !g_pendingAnimRects.empty();
            });
            if (g_stopWorker.load(std::memory_order_acquire)) {
                break;
            }
            // Wait one frame interval before swapping so we never repaint 0ms
            // after frame 0 was just drawn.
            g_animCv.wait_for(lock, std::chrono::milliseconds(kAnimIntervalMs), [] {
                return g_stopWorker.load(std::memory_order_acquire);
            });
            if (g_stopWorker.load(std::memory_order_acquire)) {
                break;
            }
        }

        std::unordered_map<HWND, std::vector<RECT>> batch;
        {
            std::lock_guard lock(g_animMutex);
            if (g_pendingAnimRects.empty()) {
                continue;
            }
            batch.swap(g_pendingAnimRects);
        }

        const unsigned next =
            (g_animFrame.load(std::memory_order_relaxed) + 1) % kAnimFrameCount;
        g_animFrame.store(next, std::memory_order_relaxed);

        for (const auto& [tree, rects] : batch) {
            if (!IsWindow(tree) || !IsWindowVisible(tree)) {
                continue;
            }
            for (const RECT& rc : rects) {
                InvalidateRect(tree, &rc, FALSE);
            }
        }
    }
    return 0;
}

void RegisterPendingAnimRect(HWND tree, const RECT& rect) {
    if (!tree || g_stopWorker.load(std::memory_order_acquire)) {
        return;
    }

    std::lock_guard lock(g_animMutex);
    if (g_stopWorker.load(std::memory_order_acquire)) {
        return;
    }

    // Lazily create the ticker thread only when animation is actually used.
    if (!g_animThread) {
        g_animThread = CreateThread(nullptr, 0, AnimTickerThreadProc, nullptr, 0, nullptr);
        if (!g_animThread) {
            return;
        }
    }

    const bool wasEmpty = g_pendingAnimRects.empty();
    auto& rects = g_pendingAnimRects[tree];
    if (rects.size() >= kMaxAnimRectsPerTree) {
        return;
    }
    for (const RECT& existing : rects) {
        if (EqualRect(&existing, &rect)) {
            return;
        }
    }
    rects.push_back(rect);
    if (wasEmpty) {
        g_animCv.notify_one();
    }
}

void ClearPendingAnimRects() {
    std::lock_guard lock(g_animMutex);
    g_pendingAnimRects.clear();
}

void StopAnimTicker() {
    // g_stopWorker is already set by StopWorker. Acquiring g_animMutex before
    // notifying guarantees the ticker is either blocked in wait() (and will
    // receive the notification) or has not yet evaluated its predicate (and
    // will observe the flag). Notifying without the lock could be lost in the
    // gap between predicate check and block, hanging the join below forever.
    HANDLE thread = nullptr;
    {
        std::lock_guard lock(g_animMutex);
        g_pendingAnimRects.clear();
        thread = g_animThread;
        g_animThread = nullptr;
    }
    g_animCv.notify_all();
    if (thread) {
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
    }
}

void StartWorker() {
    g_stopWorker.store(false, std::memory_order_release);
    if (!g_workerThread) {
        g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    }
}

void StopWorker() {
    // Publish the stop flag under the mutex the worker's condition variable
    // waits on, so the wakeup cannot slip between the worker's predicate check
    // and its block (lost-wakeup), which would hang the join below forever.
    {
        std::lock_guard lock(g_cacheMutex);
        g_stopWorker.store(true, std::memory_order_release);
    }
    g_queueCv.notify_all();
    StopAnimTicker();
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    StopEverything14Receiver();
}

// ---------------------------------------------------------------------------
// Label formatting & Explorer CNscTree drawing
// ---------------------------------------------------------------------------

std::wstring FormatEntryLabel(const DisplayEntry& entry, const Settings& settings) {
    if (entry.state == EntryState::Pending) {
        return settings.showScanningIndicator ? L"…" : std::wstring{};
    }
    if (entry.state != EntryState::Ready) {
        return {};
    }

    if (entry.isDrive) {
        const uint64_t used = entry.sizeBytes;
        const uint64_t total = entry.totalBytes;
        const uint64_t freeBytes = (used <= total) ? (total - used) : 0;
        switch (settings.driveDisplayFormat) {
            case DriveDisplayFormat::Free:
                return FormatBytes(freeBytes, settings.units) + L" free";
            case DriveDisplayFormat::Used:
                return FormatBytes(used, settings.units);
            case DriveDisplayFormat::UsedTotal:
            default:
                return FormatBytes(used, settings.units) + L" / " +
                       FormatBytes(total, settings.units);
        }
    }

    if (entry.sizeBytes < settings.minFolderSizeBytes && !entry.isPartial) {
        return {};
    }

    std::wstring label = FormatBytes(entry.sizeBytes, settings.units);
    if (entry.isPartial) {
        label.insert(label.begin(), L'>');
    }
    return label;
}

using CNscTree_OnCDNotify_t = LRESULT(WINAPI*)(void* control, NMCUSTOMDRAW* draw);
using CNscTree_GetFullIDList_t = LPITEMIDLIST(WINAPI*)(void* control, HWND tree, HTREEITEM item);

CNscTree_OnCDNotify_t g_onCDNotifyOriginal = nullptr;
CNscTree_GetFullIDList_t g_getFullIdList = nullptr;
HMODULE g_explorerFrame = nullptr;

void PaintFolderSizeOnRow(void* control, NMCUSTOMDRAW* draw) {
    if (!g_getFullIdList || g_stopWorker.load(std::memory_order_relaxed)) {
        return;
    }

    HWND tree = draw->hdr.hwndFrom;
    auto item = reinterpret_cast<HTREEITEM>(draw->dwItemSpec);
    if (!tree || !item) {
        return;
    }

    const auto settings = CurrentSettings();

    RegisterTreeWindow(tree);

    LPITEMIDLIST pidl = g_getFullIdList(control, tree, item);
    if (!pidl) {
        return;
    }

    // SIGDN_FILESYSPATH returns a heap string of any length (unlike the
    // MAX_PATH buffer SHGetPathFromIDListW needs) and fails for virtual items
    // such as Home, Gallery, Network or Control Panel, which are skipped.
    PWSTR fsPath = nullptr;
    const HRESULT hr = SHGetNameFromIDList(pidl, SIGDN_FILESYSPATH, &fsPath);
    CoTaskMemFree(pidl);
    if (FAILED(hr) || !fsPath) {
        return;
    }
    if (!fsPath[0]) {
        CoTaskMemFree(fsPath);
        return;
    }
    const std::wstring normalized = NormalizePathForLookup(fsPath);
    CoTaskMemFree(fsPath);
    const bool isDrive = IsDriveRoot(normalized);

    const auto entryOpt = LookupOrEnqueue(normalized, isDrive, tree, *settings);
    if (!entryOpt) {
        return;
    }

    const bool isPending = (entryOpt->state == EntryState::Pending);
    if (isPending && !settings->showScanningIndicator) {
        return;
    }
    const bool useSlidingDots =
        isPending && settings->animateScanningIndicator && AreClientAnimationsEnabled();

    std::wstring label;
    if (!useSlidingDots) {
        label = FormatEntryLabel(*entryOpt, *settings);
        if (label.empty()) {
            return;
        }
        if (settings->displayStyle == DisplayStyle::Inline) {
            label = L"(" + label + L")";
        }
    }

    RECT textRect{};
    RECT clientRect{};
    if (!TreeView_GetItemRect(tree, item, &textRect, TRUE) ||
        !GetClientRect(tree, &clientRect)) {
        return;
    }

    const int itemHeight = TreeView_GetItemHeight(tree);
    if (itemHeight <= 0) {
        return;
    }

    RECT rowRect{
        clientRect.left,
        std::max(textRect.top, textRect.bottom - itemHeight),
        clientRect.right,
        textRect.bottom,
    };

    HDC dc = draw->hdc;
    const int savedDc = SaveDC(dc);
    if (!savedDc) {
        return;
    }

    const int dpi = GetDpiForWindow(tree);
    const int gap = MulDiv(8, dpi, 96);
    int rightMargin = MulDiv(settings->rightPadding, dpi, 96);

    if (settings->reservePinSpace) {
        HIMAGELIST states = TreeView_GetImageList(tree, TVSIL_STATE);
        int pinWidth = 0;
        int pinHeight = 0;
        const int pinState = TreeView_GetItemState(tree, item, TVIS_STATEIMAGEMASK) >> 12;
        if (pinState && states && ImageList_GetIconSize(states, &pinWidth, &pinHeight)) {
            rightMargin += pinWidth + MulDiv(4, dpi, 96);
        }
    }

    HFONT treeFont = reinterpret_cast<HFONT>(SendMessageW(tree, WM_GETFONT, 0, 0));
    if (treeFont) {
        SelectObject(dc, treeFont);
    }

    COLORREF fgColor = TreeView_GetTextColor(tree);
    if (fgColor == CLR_NONE || fgColor == CLR_DEFAULT) {
        fgColor = GetSysColor(COLOR_WINDOWTEXT);
    }
    COLORREF bgColor = TreeView_GetBkColor(tree);
    if (bgColor == CLR_NONE || bgColor == CLR_DEFAULT) {
        bgColor = GetSysColor(COLOR_WINDOW);
    }

    const COLORREF drawColor = settings->useMutedColor
                                   ? BlendColors(fgColor, bgColor, 58)
                                   : fgColor;

    const int maxRight = rowRect.right - rightMargin;

    if (useSlidingDots) {
        static constexpr WCHAR kDotGlyph = L'\u2022';  // •
        SIZE dotSize{};
        SIZE openSize{};
        SIZE closeSize{};
        if (!GetTextExtentPoint32W(dc, &kDotGlyph, 1, &dotSize)) {
            RestoreDC(dc, savedDc);
            return;
        }
        const bool isInline = (settings->displayStyle == DisplayStyle::Inline);
        if (isInline) {
            GetTextExtentPoint32W(dc, L"(", 1, &openSize);
            GetTextExtentPoint32W(dc, L")", 1, &closeSize);
        }

        const int dotStep = dotSize.cx + MulDiv(2, dpi, 96);
        const int dotsWidth = dotSize.cx + static_cast<int>(kAnimFrameCount - 1) * dotStep;
        const int totalWidth = openSize.cx + dotsWidth + closeSize.cx;

        RECT drawRect = rowRect;
        if (isInline) {
            drawRect.left = textRect.right + MulDiv(6, dpi, 96);
            drawRect.right = drawRect.left + totalWidth;
            if (drawRect.right > maxRight) {
                RestoreDC(dc, savedDc);
                return;
            }
        } else {
            drawRect.right = maxRight;
            drawRect.left = drawRect.right - totalWidth;
            if (drawRect.left < textRect.right + gap) {
                RestoreDC(dc, savedDc);
                return;
            }
        }

        const COLORREF dimColor = BlendColors(fgColor, bgColor, 20);
        const unsigned frame = g_animFrame.load(std::memory_order_relaxed) % kAnimFrameCount;
        constexpr UINT kSlotFlags = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX;

        SetBkMode(dc, TRANSPARENT);
        IntersectClipRect(dc, rowRect.left, rowRect.top, rowRect.right, rowRect.bottom);

        int x = drawRect.left;
        if (isInline) {
            RECT parenRect{x, rowRect.top, x + openSize.cx + 2, rowRect.bottom};
            SetTextColor(dc, drawColor);
            DrawTextW(dc, L"(", 1, &parenRect, kSlotFlags);
            x += openSize.cx;
        }

        for (unsigned i = 0; i < kAnimFrameCount; ++i) {
            RECT slotRect{x, rowRect.top, x + dotSize.cx + 2, rowRect.bottom};
            SetTextColor(dc, (i == frame) ? drawColor : dimColor);
            DrawTextW(dc, &kDotGlyph, 1, &slotRect, kSlotFlags);
            x += dotStep;
        }

        if (isInline) {
            RECT parenRect{drawRect.right - closeSize.cx, rowRect.top,
                           drawRect.right + 2, rowRect.bottom};
            SetTextColor(dc, drawColor);
            DrawTextW(dc, L")", 1, &parenRect, kSlotFlags);
        }

        RestoreDC(dc, savedDc);

        const int padX = MulDiv(2, dpi, 96);
        RECT invalidRect{
            std::max(rowRect.left, drawRect.left - padX),
            rowRect.top,
            std::min(rowRect.right, drawRect.right + padX),
            rowRect.bottom,
        };
        RegisterPendingAnimRect(tree, invalidRect);
        return;
    }

    SIZE textSize{};
    if (!GetTextExtentPoint32W(dc, label.c_str(), static_cast<int>(label.size()), &textSize)) {
        RestoreDC(dc, savedDc);
        return;
    }

    RECT drawRect = rowRect;
    UINT format = DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX;

    if (settings->displayStyle == DisplayStyle::Inline) {
        drawRect.left = textRect.right + MulDiv(6, dpi, 96);
        drawRect.right = maxRight;
        if (drawRect.left + textSize.cx > drawRect.right) {
            RestoreDC(dc, savedDc);
            return;
        }
        format |= DT_LEFT;
    } else {
        drawRect.right = maxRight;
        drawRect.left = drawRect.right - textSize.cx;
        // Skip drawing if the size label would collide with the folder name.
        if (drawRect.left < textRect.right + gap) {
            RestoreDC(dc, savedDc);
            return;
        }
        format |= DT_RIGHT;
    }

    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, drawColor);
    IntersectClipRect(dc, rowRect.left, rowRect.top, rowRect.right, rowRect.bottom);
    DrawTextW(dc, label.c_str(), static_cast<int>(label.size()), &drawRect, format);

    RestoreDC(dc, savedDc);
}

LRESULT WINAPI OnCDNotifyHook(void* control, NMCUSTOMDRAW* draw) {
    LRESULT result = g_onCDNotifyOriginal(control, draw);
    if (!draw) {
        return result;
    }

    if (draw->dwDrawStage == CDDS_PREPAINT) {
        result |= CDRF_NOTIFYITEMDRAW;
    } else if (draw->dwDrawStage == CDDS_ITEMPREPAINT) {
        result |= CDRF_NOTIFYPOSTPAINT;
    } else if (draw->dwDrawStage == CDDS_ITEMPOSTPAINT) {
        PaintFolderSizeOnRow(control, draw);
    }

    return result;
}

}  // namespace

// ---------------------------------------------------------------------------
// Windhawk mod lifecycle
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing explorer-nav-pane-folder-sizes");

    {
        std::lock_guard lock(g_settingsMutex);
        g_settings = LoadSettings();
    }

    g_explorerFrame = LoadLibraryExW(
        L"ExplorerFrame.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_explorerFrame) {
        Wh_Log(L"Failed to load ExplorerFrame.dll");
        return FALSE;
    }

    const WindhawkUtils::SYMBOL_HOOK explorerFrameDllHooks[] = {
        {
            {L"private: __int64 __cdecl CNscTree::_OnCDNotify("
             L"struct tagNMCUSTOMDRAWINFO *)"},
            &g_onCDNotifyOriginal,
            OnCDNotifyHook,
            false,
        },
        {
            {L"private: struct _ITEMIDLIST_ABSOLUTE * __cdecl "
             L"CNscTree::_GetFullIDList(struct HWND__ *,struct _TREEITEM *)"},
            &g_getFullIdList,
            nullptr,
            false,
        },
    };

    if (!WindhawkUtils::HookSymbols(
            g_explorerFrame, explorerFrameDllHooks, std::size(explorerFrameDllHooks))) {
        Wh_Log(L"Failed to hook CNscTree symbols in ExplorerFrame.dll");
        return FALSE;
    }

    StartWorker();
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Uninitializing explorer-nav-pane-folder-sizes");
    StopWorker();
    InvalidateAllKnownTrees();
}

void Wh_ModSettingsChanged() {
    const auto oldSettings = CurrentSettings();
    const auto newSettings = LoadSettings();

    const bool shouldClearCache =
        oldSettings->sizeSource != newSettings->sizeSource ||
        oldSettings->scanNetworkPaths != newSettings->scanNetworkPaths ||
        oldSettings->maxManualScanDepth != newSettings->maxManualScanDepth ||
        oldSettings->maxManualScanEntries != newSettings->maxManualScanEntries ||
        oldSettings->maxManualScanTimeMs != newSettings->maxManualScanTimeMs;

    {
        std::lock_guard lock(g_settingsMutex);
        g_settings = newSettings;
    }

    if (!newSettings->showScanningIndicator || !newSettings->animateScanningIndicator) {
        ClearPendingAnimRects();
    }

    if (shouldClearCache) {
        ClearCacheAndRepaint();
    } else {
        InvalidateAllKnownTrees();
    }
}

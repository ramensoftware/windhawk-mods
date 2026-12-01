// ==WindhawkMod==
// @id              explorer-media-resolution-columns
// @name            Resolution and aspect ratio columns in Explorer
// @description     Adds "Resolution" and "Aspect ratio" columns to File Explorer's details view for videos and images, shown automatically in media folders
// @version         1.0.0
// @author          Alchimistje
// @github          https://github.com/Alchimistje
// @license         GPL-3.0
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lpropsys -lshlwapi -luuid
// ==/WindhawkMod==

// Structure and the windows.storage.dll column hooks are based on
// "Size on disk column in Explorer details" by stoilms and "Better file sizes
// in Explorer details" by m417z.

// ==WindhawkModReadme==
/*
# Resolution and aspect ratio columns in Explorer

Adds two columns to File Explorer's details view:

* **Resolution** – for example `3840 × 2160`, `1080 × 1920`, `6000 × 4000`
* **Aspect ratio** – for example `16:9`, `2.39:1`, `9:16`, `4:5`, `1.43:1`

![Resolution and Aspect ratio columns in Explorer](https://i.imgur.com/nNX4if4.png)

## How to use

Enable the mod. Folders that are mostly videos or images get the columns
automatically (see below); switch the folder to **Details** view
(Ctrl+Shift+6) to see them.

In any other folder, right-click a column header, click **More...** and tick
**Resolution** and/or **Aspect ratio**.

## Where the values come from

The mod only uses metadata Windows already provides: frame width and height
for videos, and image width and height for pictures. Files Windows can't read
(for example ProRes MOV, MXF, BRAW or R3D without extra codecs) show an empty
cell. Installing a codec / property handler pack makes more formats work.

The aspect ratio is based on the stored pixel dimensions, so **anamorphic**
footage shows the squeezed (storage) ratio, not the display ratio.

## Aspect ratio names

The ratio is width ÷ height, so it doesn't depend on the resolution: 1280×720,
1920×1080, 2560×1440 and 3840×2160 are all `16:9`. Ratios within 1% of a
common ratio get its name (`1:1`, `5:4`, `4:3`, `3:2`, `16:10`, `16:9`,
`1.85:1`, `17:9`, `2:1`), and anything from 2.33 to 2.40 shows as `2.39:1`.
Portrait files show the flipped name (`9:16`, `4:5`, ...). Other ratios show
as a decimal, for example `1.43:1` or `1:1.43`.

## Showing the columns automatically

With **Add the columns to video and photo folders** on (the default), the mod
checks each folder you open. If at least half of its files are videos or
images, Resolution and Aspect ratio are added to the folder's columns a moment
after it opens, just as if you had ticked them under **More...**. This works
for any folder, whatever folder type Windows picked for it (also *General
items*). Explorer saves them with the folder's view as usual.

If the folder contains videos, Windows' own **Length** column is added too
(setting: **Also add Length in folders with videos**).

The columns are added to a folder only once. If you remove them, they stay
removed for that folder. Folders keep their view mode: if a folder opens in
icon view, switch to Details (Ctrl+Shift+6) to see the columns.

## Speed and network shares

Values are read in the background and appear a moment after the folder opens,
so Explorer never waits for them. Each file is read once and remembered until
it changes.

On network shares, reading metadata can be slow, so sorting by these columns
never reads files: it uses the values loaded so far, and files that haven't
loaded yet sort to the end. Showing or sorting a column in a network folder
starts loading every image and video in that folder in the background, so
sorting again a little later gives the complete order. On local drives,
sorting is always complete.

## Limitations

* The columns are available in regular file system folders (local drives and
  network shares), not in Libraries, search results or the Gallery.
* After disabling the mod, the columns disappear right away, but its code
  stays loaded in Explorer (inactive) until Explorer restarts or you sign out.
  Explorer keeps the column descriptions the mod gave it, so unloading
  earlier could crash Explorer.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- separator: times
  $name: Resolution separator
  $options:
  - times: "3840 × 2160"
  - x: "3840 x 2160"
- ratioStyle: named
  $name: Aspect ratio style
  $options:
  - named: Named ratios (16:9, 2.39:1, ...)
  - decimal: Decimals only (1.78:1, 2.39:1, ...)
- videos: true
  $name: Show values for videos
- images: true
  $name: Show values for images
- autoColumns: true
  $name: Add the columns to video and photo folders
  $description: >-
    When at least half of the files in a folder are videos or images, adds
    both columns to that folder's view once. Removing them afterwards sticks.
- autoLength: true
  $name: Also add Length in folders with videos
  $description: >-
    Adds Windows' own Length column too when the folder contains videos.
    Added once per folder, like the other columns.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <propkey.h>
#include <propsys.h>
#include <propvarutil.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <strsafe.h>

#include <atomic>
#include <mutex>
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <memory>
#include <vector>
#include <cmath>
#include <cstdint>
#include <string>

// BEGIN FORMAT
////////////////////////////////////////////////////////////////////////////////
// Formatting. Pure functions, no Windows calls (unit-tested separately).

struct NamedRatio {
    double value;
    const wchar_t* landscape;
    const wchar_t* portrait;
};

// Width / height of common ratios. Matching is relative (±1%), so it works
// for any resolution with the same shape.
constexpr NamedRatio kNamedRatios[] = {
    {1.0, L"1:1", L"1:1"},
    {5.0 / 4.0, L"5:4", L"4:5"},
    {4.0 / 3.0, L"4:3", L"3:4"},
    {3.0 / 2.0, L"3:2", L"2:3"},
    {16.0 / 10.0, L"16:10", L"10:16"},
    {16.0 / 9.0, L"16:9", L"9:16"},
    {1.85, L"1.85:1", L"1:1.85"},
    {256.0 / 135.0, L"17:9", L"9:17"},  // DCI 4096x2160 / 2048x1080
    {2.0, L"2:1", L"1:2"},
};

constexpr double kRatioTolerance = 0.01;

// Everything from 2.33 to 2.40 (scope, "21:9" ultrawide) is called 2.39:1.
constexpr double kScopeMin = 2.33 * (1.0 - kRatioTolerance);
constexpr double kScopeMax = 2.40 * (1.0 + kRatioTolerance);

std::wstring FormatDecimalRatio(double ratio, bool portrait) {
    long hundredths = std::lround(ratio * 100.0);
    std::wstring frac = std::to_wstring(hundredths % 100);
    if (frac.size() < 2) {
        frac.insert(0, 1, L'0');
    }
    std::wstring number = std::to_wstring(hundredths / 100) + L"." + frac;
    return portrait ? L"1:" + number : number + L":1";
}

// Empty string when either dimension is unknown.
std::wstring FormatAspectRatio(uint32_t width, uint32_t height, bool named) {
    if (width == 0 || height == 0) {
        return {};
    }

    bool portrait = height > width;
    double ratio = portrait ? (double)height / width : (double)width / height;

    if (named) {
        for (const auto& r : kNamedRatios) {
            if (std::fabs(ratio / r.value - 1.0) <= kRatioTolerance) {
                return portrait ? r.portrait : r.landscape;
            }
        }
        if (ratio >= kScopeMin && ratio <= kScopeMax) {
            return portrait ? L"1:2.39" : L"2.39:1";
        }
    }

    return FormatDecimalRatio(ratio, portrait);
}

std::wstring FormatResolution(uint32_t width, uint32_t height, bool timesSign) {
    if (width == 0 || height == 0) {
        return {};
    }
    return std::to_wstring(width) + (timesSign ? L" × " : L" x ") +
           std::to_wstring(height);
}

// Column values are passed to Explorer as numbers that sort correctly, and
// turned into text only for display.
//
// Resolution: pixel count in the high 32 bits, then width, then height (16
// bits each), so it sorts by pixel count, then width. Sizes above 65535 can't
// be encoded and are left empty.
// Aspect ratio: width / height in millionths.
constexpr uint64_t kRatioScale = 1000000;

bool EncodeResolution(uint32_t width, uint32_t height, uint64_t* value) {
    if (width == 0 || height == 0 || width > 0xFFFF || height > 0xFFFF) {
        return false;
    }
    *value = ((uint64_t)width * height << 32) | ((uint64_t)width << 16) |
             height;
    return true;
}

bool EncodeAspectRatio(uint32_t width, uint32_t height, uint64_t* value) {
    if (width == 0 || height == 0) {
        return false;
    }
    *value = (uint64_t)std::llround((double)width / height * kRatioScale);
    return *value > 0;
}

std::wstring FormatEncodedResolution(uint64_t value, bool timesSign) {
    return FormatResolution((uint32_t)(value >> 16) & 0xFFFF,
                            (uint32_t)value & 0xFFFF, timesSign);
}

std::wstring FormatEncodedAspectRatio(uint64_t value, bool named) {
    if (value == 0 || value > 0xFFFFFFFF) {
        return {};
    }
    return FormatAspectRatio((uint32_t)value, (uint32_t)kRatioScale, named);
}
// END FORMAT

////////////////////////////////////////////////////////////////////////////////
// Settings and constants

struct {
    bool timesSign;
    bool namedRatios;
    bool videos;
    bool images;
    bool autoColumns;
    bool autoLength;
} g_settings;

// Our own property keys. They are not registered with the property system;
// the hooks below supply the column title and the values.
// FMTID {7F9F37E0-F93B-48C8-9E1E-75D50B7B6E51}
constexpr GUID kFmtMediaColumns = {
    0x7F9F37E0,
    0xF93B,
    0x48C8,
    {0x9E, 0x1E, 0x75, 0xD5, 0x0B, 0x7B, 0x6E, 0x51}};
constexpr PROPERTYKEY kPKEY_Resolution = {kFmtMediaColumns, 2};
constexpr PROPERTYKEY kPKEY_AspectRatio = {kFmtMediaColumns, 3};

constexpr PROPERTYKEY kPKEY_VideoWidth = {
    {0x64440491, 0x4C8B, 0x11D1, {0x8B, 0x70, 0x08, 0x00, 0x36, 0xB1, 0x1A, 0x03}},
    3};
constexpr PROPERTYKEY kPKEY_VideoHeight = {
    {0x64440491, 0x4C8B, 0x11D1, {0x8B, 0x70, 0x08, 0x00, 0x36, 0xB1, 0x1A, 0x03}},
    4};
constexpr PROPERTYKEY kPKEY_ImageWidth = {
    {0x6444048F, 0x4C8B, 0x11D1, {0x8B, 0x70, 0x08, 0x00, 0x36, 0xB1, 0x1A, 0x03}},
    3};
constexpr PROPERTYKEY kPKEY_ImageHeight = {
    {0x6444048F, 0x4C8B, 0x11D1, {0x8B, 0x70, 0x08, 0x00, 0x36, 0xB1, 0x1A, 0x03}},
    4};

enum class Column { None, Resolution, AspectRatio };

Column ColumnFromKey(const PROPERTYKEY& key) {
    if (key.fmtid != kFmtMediaColumns) {
        return Column::None;
    }
    if (key.pid == kPKEY_Resolution.pid) {
        return Column::Resolution;
    }
    if (key.pid == kPKEY_AspectRatio.pid) {
        return Column::AspectRatio;
    }
    return Column::None;
}

const PROPERTYKEY& KeyFromColumn(Column column) {
    return column == Column::Resolution ? kPKEY_Resolution : kPKEY_AspectRatio;
}

std::atomic<int> g_hookRefCount;

auto HookRefCountScope() {
    g_hookRefCount++;
    return std::unique_ptr<decltype(g_hookRefCount),
                           void (*)(decltype(g_hookRefCount)*)>{
        &g_hookRefCount, [](auto refCount) { (*refCount)--; }};
}

// Set while we fetch width/height, so our own hooks pass everything through.
thread_local bool g_inOurLookup;

struct ReentrancyGuard {
    bool previous;
    ReentrancyGuard() : previous(g_inOurLookup) { g_inOurLookup = true; }
    ~ReentrancyGuard() { g_inOurLookup = previous; }
};

struct Dims {
    uint32_t width = 0;
    uint32_t height = 0;
    bool valid() const { return width > 0 && height > 0; }
};

std::wstring FormatColumn(Column column, Dims dims) {
    if (!dims.valid()) {
        return {};
    }
    if (column == Column::Resolution) {
        return FormatResolution(dims.width, dims.height, g_settings.timesSign);
    }
    return FormatAspectRatio(dims.width, dims.height, g_settings.namedRatios);
}

// Display text for a column value: our encoded number, or text (older paths).
std::wstring FormatValue(Column column, const PROPVARIANT& value) {
    if (value.vt == VT_UI8) {
        return column == Column::Resolution
                   ? FormatEncodedResolution(value.uhVal.QuadPart,
                                             g_settings.timesSign)
                   : FormatEncodedAspectRatio(value.uhVal.QuadPart,
                                              g_settings.namedRatios);
    }
    if (value.vt == VT_LPWSTR && value.pwszVal) {
        return value.pwszVal;
    }
    if (value.vt == VT_BSTR && value.bstrVal) {
        return value.bstrVal;
    }
    return {};
}

// Sort key: resolution by pixel count then width, aspect ratio by W/H.
double SortValue(Column column, Dims dims) {
    if (!dims.valid()) {
        return -1.0;
    }
    if (column == Column::Resolution) {
        return (double)dims.width * dims.height + dims.width / 1.0e6;
    }
    return (double)dims.width / dims.height;
}

////////////////////////////////////////////////////////////////////////////////
// windows.storage.dll hooks (CFSFolder)

using CFSFolder_MapColumnToSCID_t = HRESULT(WINAPI*)(void* pThis,
                                                     UINT column,
                                                     PROPERTYKEY* key);
CFSFolder_MapColumnToSCID_t CFSFolder_MapColumnToSCID_Original;

// Our two columns are appended right after the last column the folder (or a
// mod hooked before us) reports.
Column AppendedColumn(void* pThis, UINT column) {
    PROPERTYKEY key;
    if (SUCCEEDED(CFSFolder_MapColumnToSCID_Original(pThis, column, &key))) {
        return Column::None;
    }
    if (column >= 1 &&
        SUCCEEDED(CFSFolder_MapColumnToSCID_Original(pThis, column - 1, &key))) {
        return Column::Resolution;
    }
    if (column >= 2 &&
        SUCCEEDED(CFSFolder_MapColumnToSCID_Original(pThis, column - 2, &key))) {
        return Column::AspectRatio;
    }
    return Column::None;
}

HRESULT WINAPI CFSFolder_MapColumnToSCID_Hook(void* pThis,
                                              UINT column,
                                              PROPERTYKEY* key) {
    HRESULT hr = CFSFolder_MapColumnToSCID_Original(pThis, column, key);
    if (SUCCEEDED(hr) || !key || g_inOurLookup) {
        return hr;
    }

    auto scope = HookRefCountScope();
    Column c = AppendedColumn(pThis, column);
    if (c == Column::None) {
        return hr;
    }


    *key = KeyFromColumn(c);
    return S_OK;
}

Column ColumnFromIndex(void* pThis, UINT column) {
    PROPERTYKEY key;
    if (SUCCEEDED(CFSFolder_MapColumnToSCID_Original(pThis, column, &key))) {
        return ColumnFromKey(key);  // Another mod may have mapped our key.
    }
    return AppendedColumn(pThis, column);
}

using CFSFolder_GetDetailsEx_t = HRESULT(WINAPI*)(void* pThis,
                                                  PCUITEMID_CHILD pidl,
                                                  const PROPERTYKEY* key,
                                                  VARIANT* value);
CFSFolder_GetDetailsEx_t CFSFolder_GetDetailsEx_Original;

uint32_t GetUInt32ViaDetailsEx(void* pThis,
                               PCUITEMID_CHILD pidl,
                               const PROPERTYKEY& key) {
    VARIANT v;
    VariantInit(&v);
    uint32_t result = 0;
    if (SUCCEEDED(CFSFolder_GetDetailsEx_Original(pThis, pidl, &key, &v))) {
        if (v.vt != VT_EMPTY &&
            SUCCEEDED(VariantChangeType(&v, &v, 0, VT_UI4))) {
            result = v.ulVal;
        }
    }
    VariantClear(&v);
    return result;
}

// Width and height through the folder's normal property path.
Dims GetDimsViaDetailsEx(void* pThis, PCUITEMID_CHILD pidl) {
    ReentrancyGuard guard;
    Dims dims;
    if (g_settings.videos) {
        dims.width = GetUInt32ViaDetailsEx(pThis, pidl, kPKEY_VideoWidth);
        if (dims.width) {
            dims.height = GetUInt32ViaDetailsEx(pThis, pidl, kPKEY_VideoHeight);
        }
        if (dims.valid()) {
            return dims;
        }
    }
    dims = {};
    if (g_settings.images) {
        dims.width = GetUInt32ViaDetailsEx(pThis, pidl, kPKEY_ImageWidth);
        if (dims.width) {
            dims.height = GetUInt32ViaDetailsEx(pThis, pidl, kPKEY_ImageHeight);
        }
    }
    return dims.valid() ? dims : Dims{};
}

////////////////////////////////////////////////////////////////////////////////
// Dimension cache. Reading metadata can take 100+ ms per file on a network
// share, and sorting compares every item many times, so each item is read
// once and remembered. Entries are keyed by full path and are only reused while
// the size and modified time Explorer has for the item (from its pidl, no I/O)
// still match. Files without dimensions are cached too, so they're not
// re-read on every comparison.

struct ItemIdentity {
    std::wstring path;
    ULONGLONG size;
    ULONGLONG mtime;
};

struct CacheEntry {
    ULONGLONG size;
    ULONGLONG mtime;
    Dims dims;
    // Insertion order, so a sort can ignore values that arrived after it
    // started (see CompareIDs).
    uint64_t seq;
};

constexpr size_t kMaxCacheEntries = 30000;

std::mutex g_cacheMutex;
std::unordered_map<std::wstring, CacheEntry> g_cache;
uint64_t g_cacheSeq;  // Guarded by g_cacheMutex.
// Last time any thread compared items for our column. The cache is never
// emptied while a sort may be running.
std::atomic<ULONGLONG> g_lastCompareTick;

void ClearCache() {
    std::lock_guard lock(g_cacheMutex);
    g_cache.clear();
}

// Path, size and modified time, all from data Explorer already holds.
std::optional<ItemIdentity> GetItemIdentity(void* pThis, PCUITEMID_CHILD pidl) {
    IShellFolder* shellFolder = nullptr;
    if (FAILED(static_cast<IUnknown*>(pThis)->QueryInterface(
            IID_PPV_ARGS(&shellFolder))) ||
        !shellFolder) {
        return std::nullopt;
    }

    std::optional<ItemIdentity> result;
    WIN32_FIND_DATAW findData;
    STRRET strret;
    if (SUCCEEDED(SHGetDataFromIDListW(shellFolder, pidl, SHGDFIL_FINDDATA,
                                       &findData, sizeof(findData))) &&
        SUCCEEDED(shellFolder->GetDisplayNameOf(pidl, SHGDN_FORPARSING,
                                                &strret))) {
        PWSTR path = nullptr;
        if (SUCCEEDED(StrRetToStrW(&strret, pidl, &path)) && path) {
            result = ItemIdentity{
                path,
                ((ULONGLONG)findData.nFileSizeHigh << 32) |
                    findData.nFileSizeLow,
                ((ULONGLONG)findData.ftLastWriteTime.dwHighDateTime << 32) |
                    findData.ftLastWriteTime.dwLowDateTime,
            };
            CoTaskMemFree(path);
        }
    }
    shellFolder->Release();
    return result;
}

// maxSeq: only accept entries stored at or before this point.
std::optional<Dims> LookupCache(const ItemIdentity& id,
                                uint64_t maxSeq = UINT64_MAX) {
    std::lock_guard lock(g_cacheMutex);
    auto it = g_cache.find(id.path);
    if (it != g_cache.end() && it->second.size == id.size &&
        it->second.mtime == id.mtime && it->second.seq <= maxSeq) {
        return it->second.dims;
    }
    return std::nullopt;
}

uint64_t CurrentCacheSeq() {
    std::lock_guard lock(g_cacheMutex);
    return g_cacheSeq;
}

void StoreCache(const ItemIdentity& id, Dims dims) {
    try {
        std::lock_guard lock(g_cacheMutex);
        if (g_cache.size() >= kMaxCacheEntries &&
            g_cache.find(id.path) == g_cache.end()) {
            // Emptying the cache during a sort would change values under it,
            // so when full, only start over while no sort is running.
            if (GetTickCount64() - g_lastCompareTick < 5000) {
                return;
            }
            g_cache.clear();
        }
        g_cache.insert_or_assign(
            id.path, CacheEntry{id.size, id.mtime, dims, ++g_cacheSeq});
    } catch (...) {
        // Out of memory: just don't cache.
    }
}

bool IsNetworkPath(const std::wstring& path) {
    if (path.starts_with(L"\\\\")) {
        return true;
    }
    if (path.size() >= 2 && path[1] == L':') {
        WCHAR root[] = {path[0], L':', L'\\', L'\0'};
        return GetDriveTypeW(root) == DRIVE_REMOTE;
    }
    return false;
}

////////////////////////////////////////////////////////////////////////////////
// Background reads. Explorer asks for our column text on its UI thread, and
// reading metadata can take hundreds of milliseconds on a network share. On a
// cache miss the UI thread gets an empty value at once, the file is read on a
// small private thread pool, and Explorer is told to redraw the item.

constexpr DWORD kMaxReadThreads = 4;
constexpr size_t kMaxPendingReads = 5000;

std::atomic<bool> g_stopping;
PTP_POOL g_readPool;
PTP_CLEANUP_GROUP g_readCleanupGroup;
TP_CALLBACK_ENVIRON g_readEnvironment;

std::mutex g_pendingMutex;
std::unordered_set<std::wstring> g_pendingPaths;

// Same lookup order as GetDimsViaDetailsEx, through the item's property store.
Dims ReadDimsFromPath(const std::wstring& path) {
    Dims dims;
    IShellItem2* item = nullptr;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr,
                                           IID_PPV_ARGS(&item))) ||
        !item) {
        return dims;
    }

    IPropertyStore* store = nullptr;
    if (SUCCEEDED(item->GetPropertyStore(GPS_DEFAULT, IID_PPV_ARGS(&store))) &&
        store) {
        auto get = [&](const PROPERTYKEY& key) -> uint32_t {
            PROPVARIANT pv;
            PropVariantInit(&pv);
            uint32_t result = 0;
            ULONG value = 0;
            if (SUCCEEDED(store->GetValue(key, &pv)) && pv.vt != VT_EMPTY &&
                SUCCEEDED(PropVariantToUInt32(pv, &value))) {
                result = value;
            }
            PropVariantClear(&pv);
            return result;
        };

        if (g_settings.videos) {
            dims.width = get(kPKEY_VideoWidth);
            if (dims.width) {
                dims.height = get(kPKEY_VideoHeight);
            }
        }
        if (!dims.valid()) {
            dims = {};
            if (g_settings.images) {
                dims.width = get(kPKEY_ImageWidth);
                if (dims.width) {
                    dims.height = get(kPKEY_ImageHeight);
                }
            }
        }
        store->Release();
    }
    item->Release();
    return dims.valid() ? dims : Dims{};
}

void CALLBACK ReadJob(PTP_CALLBACK_INSTANCE, void* parameter) {
    std::unique_ptr<ItemIdentity> id(static_cast<ItemIdentity*>(parameter));

    try {
        if (!g_stopping) {
            HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
            bool background = SetThreadPriority(GetCurrentThread(),
                                                THREAD_MODE_BACKGROUND_BEGIN);

            Dims dims = ReadDimsFromPath(id->path);

            if (background) {
                SetThreadPriority(GetCurrentThread(),
                                  THREAD_MODE_BACKGROUND_END);
            }
            if (SUCCEEDED(co)) {
                CoUninitialize();
            }

            if (!g_stopping) {
                StoreCache(*id, dims);
                // Explorer already shows an empty cell, so only redraw items
                // that now have a value.
                if (dims.valid()) {
                    SHChangeNotify(SHCNE_UPDATEITEM,
                                   SHCNF_PATHW | SHCNF_FLUSHNOWAIT,
                                   id->path.c_str(), nullptr);
                }
            }
        }
    } catch (...) {
    }

    std::lock_guard lock(g_pendingMutex);
    g_pendingPaths.erase(id->path);
}

void QueueRead(const ItemIdentity& id) {
    if (g_stopping || !g_readPool) {
        return;
    }

    try {
        {
            std::lock_guard lock(g_pendingMutex);
            if (g_pendingPaths.size() >= kMaxPendingReads ||
                !g_pendingPaths.insert(id.path).second) {
                return;  // Already queued, or too much queued already.
            }
        }

        auto* parameter = new ItemIdentity(id);
        if (!TrySubmitThreadpoolCallback(ReadJob, parameter,
                                         &g_readEnvironment)) {
            std::lock_guard lock(g_pendingMutex);
            g_pendingPaths.erase(parameter->path);
            delete parameter;
        }
    } catch (...) {
    }
}

// Folder prefetch (network shares only). Sorting on a share never reads files
// (it would freeze Explorer), so as soon as our column is shown or sorted in a
// network folder, every image and video in it is queued for a background
// read. Re-sorting once those are in gives the full order.

constexpr ULONGLONG kPrefetchIntervalMs = 5 * 60 * 1000;

std::mutex g_prefetchMutex;
std::unordered_map<std::wstring, ULONGLONG> g_prefetchedFolders;

// Images and videos by the type Windows registers for the extension, so
// documents, sidecars and audio aren't opened.
bool IsMediaFileName(PCWSTR name) {
    PCWSTR ext = PathFindExtensionW(name);
    if (!ext || !*ext) {
        return false;
    }
    PERCEIVED type = PERCEIVED_TYPE_UNSPECIFIED;
    PERCEIVEDFLAG flags = 0;
    if (FAILED(AssocGetPerceivedType(ext, &type, &flags, nullptr))) {
        return false;
    }
    return (type == PERCEIVED_TYPE_IMAGE && g_settings.images) ||
           (type == PERCEIVED_TYPE_VIDEO && g_settings.videos);
}

void CALLBACK PrefetchJob(PTP_CALLBACK_INSTANCE, void* parameter) {
    std::unique_ptr<std::wstring> folder(static_cast<std::wstring*>(parameter));

    try {
        std::wstring pattern = *folder + L"\\*";
        WIN32_FIND_DATAW findData;
        HANDLE find = FindFirstFileExW(pattern.c_str(), FindExInfoBasic,
                                       &findData, FindExSearchNameMatch,
                                       nullptr, FIND_FIRST_EX_LARGE_FETCH);
        if (find == INVALID_HANDLE_VALUE) {
            return;
        }

        do {
            if (g_stopping) {
                break;
            }
            if ((findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ||
                !IsMediaFileName(findData.cFileName)) {
                continue;
            }
            ItemIdentity id{
                *folder + L"\\" + findData.cFileName,
                ((ULONGLONG)findData.nFileSizeHigh << 32) |
                    findData.nFileSizeLow,
                ((ULONGLONG)findData.ftLastWriteTime.dwHighDateTime << 32) |
                    findData.ftLastWriteTime.dwLowDateTime,
            };
            if (!LookupCache(id)) {
                QueueRead(id);
            }
        } while (FindNextFileW(find, &findData));
        FindClose(find);
    } catch (...) {
    }
}

void QueueFolderPrefetch(const std::wstring& itemPath) {
    if (g_stopping || !g_readPool) {
        return;
    }

    try {
        size_t slash = itemPath.find_last_of(L'\\');
        if (slash == std::wstring::npos || slash == 0) {
            return;
        }
        std::wstring folder = itemPath.substr(0, slash);

        {
            std::lock_guard lock(g_prefetchMutex);
            ULONGLONG now = GetTickCount64();
            auto it = g_prefetchedFolders.find(folder);
            if (it != g_prefetchedFolders.end() &&
                now - it->second < kPrefetchIntervalMs) {
                return;
            }
            if (g_prefetchedFolders.size() > 1000) {
                g_prefetchedFolders.clear();
            }
            g_prefetchedFolders[folder] = now;
        }

        auto* parameter = new std::wstring(std::move(folder));
        if (!TrySubmitThreadpoolCallback(PrefetchJob, parameter,
                                         &g_readEnvironment)) {
            delete parameter;
        }
    } catch (...) {
    }
}

bool StartReadPool() {
    g_readPool = CreateThreadpool(nullptr);
    g_readCleanupGroup = CreateThreadpoolCleanupGroup();
    if (!g_readPool || !g_readCleanupGroup) {
        if (g_readCleanupGroup) {
            CloseThreadpoolCleanupGroup(g_readCleanupGroup);
            g_readCleanupGroup = nullptr;
        }
        if (g_readPool) {
            CloseThreadpool(g_readPool);
            g_readPool = nullptr;
        }
        return false;
    }
    SetThreadpoolThreadMaximum(g_readPool, kMaxReadThreads);
    InitializeThreadpoolEnvironment(&g_readEnvironment);
    SetThreadpoolCallbackPool(&g_readEnvironment, g_readPool);
    SetThreadpoolCallbackCleanupGroup(&g_readEnvironment, g_readCleanupGroup,
                                      nullptr);
    return true;
}

void StopReadPool() {
    if (!g_readPool) {
        return;
    }
    // Returns once every running read has finished; queued reads that haven't
    // started see g_stopping and return at once.
    CloseThreadpoolCleanupGroupMembers(g_readCleanupGroup, FALSE, nullptr);
    CloseThreadpoolCleanupGroup(g_readCleanupGroup);
    g_readCleanupGroup = nullptr;
    DestroyThreadpoolEnvironment(&g_readEnvironment);
    CloseThreadpool(g_readPool);
    g_readPool = nullptr;
}

enum class ReadMode {
    Async,           // Never read on this thread; queue it.
    AsyncOnNetwork,  // Read now on local drives, queue on network shares.
};

// sortSeq: when set, network items only use values cached before the sort
// started, so every comparison in one sort sees the same values. (Local items
// are read on the spot, which always gives the same value.)
Dims GetDims(void* pThis,
             PCUITEMID_CHILD pidl,
             ReadMode mode,
             std::optional<uint64_t> sortSeq = std::nullopt) {
    std::optional<ItemIdentity> id;
    try {
        id = GetItemIdentity(pThis, pidl);
    } catch (...) {
        // Out of memory building the path.
    }

    // Without a path there's nothing to cache or queue, and the item might be
    // on a network share, so don't read it on this (possibly UI) thread.
    if (!id) {
        return {};
    }

    bool network = IsNetworkPath(id->path);

    if (auto cached = LookupCache(
            *id, network && sortSeq ? *sortSeq : UINT64_MAX)) {
        return *cached;
    }

    if (mode == ReadMode::Async || network) {
        QueueRead(*id);
        if (network) {
            QueueFolderPrefetch(id->path);
        }
        return {};
    }

    Dims dims = GetDimsViaDetailsEx(pThis, pidl);
    StoreCache(*id, dims);
    return dims;
}

HRESULT WINAPI CFSFolder_GetDetailsEx_Hook(void* pThis,
                                           PCUITEMID_CHILD pidl,
                                           const PROPERTYKEY* key,
                                           VARIANT* value) {
    Column column;
    if (!pidl || !key || !value || g_inOurLookup ||
        (column = ColumnFromKey(*key)) == Column::None) {
        return CFSFolder_GetDetailsEx_Original(pThis, pidl, key, value);
    }

    auto scope = HookRefCountScope();


    VariantInit(value);
    Dims dims = GetDims(pThis, pidl, ReadMode::AsyncOnNetwork);
    uint64_t encoded;
    bool ok = column == Column::Resolution
                  ? EncodeResolution(dims.width, dims.height, &encoded)
                  : EncodeAspectRatio(dims.width, dims.height, &encoded);
    if (ok) {
        value->vt = VT_UI8;
        value->ullVal = encoded;
    }
    return S_OK;
}

HRESULT SetStrRet(STRRET* strret, PCWSTR text) {
    strret->uType = STRRET_WSTR;
    return SHStrDupW(text, &strret->pOleStr);
}

using CFSFolder_GetDetailsOf_t = HRESULT(WINAPI*)(void* pThis,
                                                  PCUITEMID_CHILD pidl,
                                                  UINT column,
                                                  SHELLDETAILS* details);
CFSFolder_GetDetailsOf_t CFSFolder_GetDetailsOf_Original;
HRESULT WINAPI CFSFolder_GetDetailsOf_Hook(void* pThis,
                                           PCUITEMID_CHILD pidl,
                                           UINT column,
                                           SHELLDETAILS* details) {
    Column c;
    if (!details || g_inOurLookup ||
        (c = ColumnFromIndex(pThis, column)) == Column::None) {
        return CFSFolder_GetDetailsOf_Original(pThis, pidl, column, details);
    }

    auto scope = HookRefCountScope();


    details->fmt = LVCFMT_LEFT;
    details->cxChar = c == Column::Resolution ? 14 : 10;

    if (!pidl) {
        return SetStrRet(&details->str,
                         c == Column::Resolution ? L"Resolution"
                                                 : L"Aspect ratio");
    }

    return SetStrRet(&details->str,
                     FormatColumn(c, GetDims(pThis, pidl, ReadMode::Async)).c_str());
}

using CFSFolder_GetDefaultColumnState_t = HRESULT(WINAPI*)(void* pThis,
                                                           UINT column,
                                                           SHCOLSTATEF* flags);
CFSFolder_GetDefaultColumnState_t CFSFolder_GetDefaultColumnState_Original;
HRESULT WINAPI CFSFolder_GetDefaultColumnState_Hook(void* pThis,
                                                    UINT column,
                                                    SHCOLSTATEF* flags) {
    if (!flags || g_inOurLookup ||
        ColumnFromIndex(pThis, column) == Column::None) {
        return CFSFolder_GetDefaultColumnState_Original(pThis, column, flags);
    }

    // SLOW asks the view to fetch values on a background thread, so reading
    // metadata (e.g. on a network share) never blocks the UI thread.
    *flags = SHCOLSTATE_TYPE_STR | SHCOLSTATE_SLOW;
    return S_OK;
}

using CFSFolder_CompareIDs_t = HRESULT(WINAPI*)(void* pThis,
                                                LPARAM lParam,
                                                PCUIDLIST_RELATIVE pidl1,
                                                PCUIDLIST_RELATIVE pidl2);
CFSFolder_CompareIDs_t CFSFolder_CompareIDs_Original;
HRESULT WINAPI CFSFolder_CompareIDs_Hook(void* pThis,
                                         LPARAM lParam,
                                         PCUIDLIST_RELATIVE pidl1,
                                         PCUIDLIST_RELATIVE pidl2) {
    auto original = [=]() {
        return CFSFolder_CompareIDs_Original(pThis, lParam, pidl1, pidl2);
    };

    if (!pidl1 || !pidl2 || g_inOurLookup ||
        (lParam & (SHCIDS_ALLFIELDS | SHCIDS_CANONICALONLY))) {
        return original();
    }

    Column c = ColumnFromIndex(pThis, (UINT)(lParam & SHCIDS_COLUMNMASK));
    if (c == Column::None) {
        return original();
    }

    // Only handle direct children.
    if (!ILIsEmpty(ILNext(pidl1)) || !ILIsEmpty(ILNext(pidl2))) {
        return original();
    }

    auto scope = HookRefCountScope();


    // A sort is a burst of comparisons on one thread. Treat a gap of more
    // than 250 ms as the start of a new sort and snapshot the cache position,
    // so values arriving from background reads mid-sort don't change any
    // item's value (an inconsistent comparison could break Explorer's sort).
    thread_local ULONGLONG lastCompareTick;
    thread_local uint64_t sortSeq;
    ULONGLONG now = GetTickCount64();
    if (now - lastCompareTick > 250) {
        sortSeq = CurrentCacheSeq();
    }
    lastCompareTick = now;
    g_lastCompareTick = now;

    double v1 = SortValue(c, GetDims(pThis, (PCUITEMID_CHILD)pidl1,
                                     ReadMode::AsyncOnNetwork, sortSeq));
    double v2 = SortValue(c, GetDims(pThis, (PCUITEMID_CHILD)pidl2,
                                     ReadMode::AsyncOnNetwork, sortSeq));
    // Measured after the comparison too, so a slow local read isn't taken
    // for the gap between two sorts.
    lastCompareTick = GetTickCount64();
    if (v1 != v2) {
        return MAKE_HRESULT(SEVERITY_SUCCESS, 0, v1 < v2 ? (USHORT)-1 : 1);
    }

    // Tie-break by name, which is column 0 in CFSFolder.
    return CFSFolder_CompareIDs_Original(
        pThis, lParam & ~(LPARAM)SHCIDS_COLUMNMASK, pidl1, pidl2);
}

////////////////////////////////////////////////////////////////////////////////
// windows.storage.dll hook (CDefCollection): the item-store value path the
// Windows 11 view uses. It asks the item store for the value of a key, so for
// our keys ask it for width and height of the same item instead.

using CDefCollection__GetItemProperty_t =
    HRESULT(WINAPI*)(void* pThis,
                     void* itemStore,
                     const void* itemKey,
                     int gipType,
                     const PROPERTYKEY* key,
                     int* dirty,
                     PROPVARIANT* propVariant);
CDefCollection__GetItemProperty_t CDefCollection__GetItemProperty_Original;

uint32_t GetUInt32ViaItemStore(void* pThis,
                               void* itemStore,
                               const void* itemKey,
                               int gipType,
                               const PROPERTYKEY& key,
                               bool* dirty) {
    PROPVARIANT pv;
    PropVariantInit(&pv);
    int isDirty = 0;
    uint32_t result = 0;
    if (SUCCEEDED(CDefCollection__GetItemProperty_Original(
            pThis, itemStore, itemKey, gipType, &key, &isDirty, &pv))) {
        ULONG value = 0;
        if (pv.vt != VT_EMPTY && SUCCEEDED(PropVariantToUInt32(pv, &value))) {
            result = value;
        }
    }
    if (isDirty) {
        *dirty = true;
    }
    PropVariantClear(&pv);
    return result;
}

// The GIPTYPE that makes _GetItemProperty extract (load) a value instead of
// only looking in the item store's cache (see m417z's better-file-sizes mod).
constexpr int kGipTypeExtract = 0;

constexpr PROPERTYKEY kPKEY_ParsingPath = {
    {0x28636AA6, 0x953D, 0x11D2, {0xB5, 0xD6, 0x00, 0xC0, 0x4F, 0xD9, 0x18, 0xD0}},
    30};
constexpr PROPERTYKEY kPKEY_Size = {
    {0xB725F130, 0x47EF, 0x101A, {0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC}},
    12};
constexpr PROPERTYKEY kPKEY_DateModified = {
    {0xB725F130, 0x47EF, 0x101A, {0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC}},
    14};

// Path, size and modified time of the item. These come from the file system
// data Explorer already holds for the item, not from opening the file.
std::optional<ItemIdentity> GetIdentityViaItemStore(void* pThis,
                                                    void* itemStore,
                                                    const void* itemKey) {
    auto get = [&](const PROPERTYKEY& key, PROPVARIANT* pv) {
        PropVariantInit(pv);
        int isDirty = 0;
        return SUCCEEDED(CDefCollection__GetItemProperty_Original(
            pThis, itemStore, itemKey, kGipTypeExtract, &key, &isDirty, pv));
    };

    std::optional<ItemIdentity> result;
    PROPVARIANT path, size, mtime;
    // All three run (and initialize their PROPVARIANT) so all can be cleared.
    bool gotPath = get(kPKEY_ParsingPath, &path);
    bool gotSize = get(kPKEY_Size, &size);
    bool gotMtime = get(kPKEY_DateModified, &mtime);
    bool ok = gotPath && gotSize && gotMtime;
    ULONGLONG sizeValue = 0;
    if (ok && path.vt == VT_LPWSTR && path.pwszVal && *path.pwszVal &&
        mtime.vt == VT_FILETIME &&
        SUCCEEDED(PropVariantToUInt64(size, &sizeValue))) {
        try {
            result = ItemIdentity{
                path.pwszVal,
                sizeValue,
                ((ULONGLONG)mtime.filetime.dwHighDateTime << 32) |
                    mtime.filetime.dwLowDateTime,
            };
        } catch (...) {
        }
    }
    PropVariantClear(&path);
    PropVariantClear(&size);
    PropVariantClear(&mtime);
    return result;
}

Dims ReadDimsViaItemStore(void* pThis, void* itemStore, const void* itemKey) {
    bool unusedDirty = false;
    auto get = [&](const PROPERTYKEY& k) {
        return GetUInt32ViaItemStore(pThis, itemStore, itemKey,
                                     kGipTypeExtract, k, &unusedDirty);
    };

    Dims dims;
    if (g_settings.videos) {
        dims.width = get(kPKEY_VideoWidth);
        if (dims.width) {
            dims.height = get(kPKEY_VideoHeight);
        }
    }
    if (!dims.valid()) {
        dims = {};
        if (g_settings.images) {
            dims.width = get(kPKEY_ImageWidth);
            if (dims.width) {
                dims.height = get(kPKEY_ImageHeight);
            }
        }
    }
    return dims.valid() ? dims : Dims{};
}

// Fills `value` with the column's number, or VT_EMPTY.
void SetColumnValue(Column column, Dims dims, PROPVARIANT* value) {
    PropVariantInit(value);
    uint64_t encoded;
    bool ok = column == Column::Resolution
                  ? EncodeResolution(dims.width, dims.height, &encoded)
                  : EncodeAspectRatio(dims.width, dims.height, &encoded);
    if (ok) {
        InitPropVariantFromUInt64(encoded, value);
    }
}

HRESULT WINAPI CDefCollection__GetItemProperty_Hook(void* pThis,
                                                    void* itemStore,
                                                    const void* itemKey,
                                                    int gipType,
                                                    const PROPERTYKEY* key,
                                                    int* dirty,
                                                    PROPVARIANT* propVariant) {
    auto original = [&]() {
        return CDefCollection__GetItemProperty_Original(
            pThis, itemStore, itemKey, gipType, key, dirty, propVariant);
    };

    Column column;
    if (!key || !propVariant || g_inOurLookup ||
        (column = ColumnFromKey(*key)) == Column::None) {
        return original();
    }

    auto scope = HookRefCountScope();
    ReentrancyGuard guard;

    std::optional<ItemIdentity> id;
    std::optional<Dims> dims;
    try {
        id = GetIdentityViaItemStore(pThis, itemStore, itemKey);
        if (id) {
            dims = LookupCache(*id);
        }
    } catch (...) {
    }

    bool network = id && IsNetworkPath(id->path);
    bool guiThread = IsGUIThread(FALSE);
    bool canRead = gipType == kGipTypeExtract && !(network && guiThread);

    if (!dims) {
        if (canRead) {
            dims = ReadDimsViaItemStore(pThis, itemStore, itemKey);
            if (id) {
                StoreCache(*id, *dims);
            }
        } else {
            // Only a cache lookup was asked for, or reading here could block
            // the UI: let Explorer handle it as not loaded yet (so it
            // schedules a load), and load it ourselves in the background.
            if (id) {
                QueueRead(*id);
                if (network) {
                    QueueFolderPrefetch(id->path);
                }
            }
            return original();
        }
    }

    SetColumnValue(column, *dims, propVariant);
    if (dirty) {
        *dirty = 0;
    }
    return S_OK;
}

////////////////////////////////////////////////////////////////////////////////
// propsys.dll hooks. Our keys aren't registered, so propsys can't format
// them; the values are already display strings.

using PSFormatForDisplayAlloc_t = decltype(&PSFormatForDisplayAlloc);
PSFormatForDisplayAlloc_t PSFormatForDisplayAlloc_Original;
HRESULT WINAPI PSFormatForDisplayAlloc_Hook(const PROPERTYKEY& key,
                                            const PROPVARIANT& value,
                                            PROPDESC_FORMAT_FLAGS flags,
                                            PWSTR* display) {
    if (ColumnFromKey(key) == Column::None || !display) {
        return PSFormatForDisplayAlloc_Original(key, value, flags, display);
    }

    auto scope = HookRefCountScope();


    return SHStrDupW(FormatValue(ColumnFromKey(key), value).c_str(), display);
}

using PSFormatForDisplay_t = decltype(&PSFormatForDisplay);
PSFormatForDisplay_t PSFormatForDisplay_Original;
HRESULT WINAPI PSFormatForDisplay_Hook(const PROPERTYKEY& key,
                                       const PROPVARIANT& value,
                                       PROPDESC_FORMAT_FLAGS flags,
                                       LPWSTR text,
                                       DWORD textLength) {
    if (ColumnFromKey(key) == Column::None || !text || textLength == 0) {
        return PSFormatForDisplay_Original(key, value, flags, text, textLength);
    }

    auto scope = HookRefCountScope();


    return StringCchCopyW(text, textLength,
                          FormatValue(ColumnFromKey(key), value).c_str());
}

////////////////////////////////////////////////////////////////////////////////
// Property descriptions. Our keys aren't registered with the property system,
// and Explorer drops saved columns it can't get a description for, so a folder
// forgot our columns when reopened. propsys lookups for our keys are answered
// with this in-process description instead.

constexpr WCHAR kCanonicalResolution[] = L"MediaColumns.Resolution";
constexpr WCHAR kCanonicalAspectRatio[] = L"MediaColumns.AspectRatio";

PCWSTR CanonicalName(Column column) {
    return column == Column::Resolution ? kCanonicalResolution
                                        : kCanonicalAspectRatio;
}

Column ColumnFromCanonicalName(PCWSTR name) {
    if (!name) {
        return Column::None;
    }
    if (_wcsicmp(name, kCanonicalResolution) == 0) {
        return Column::Resolution;
    }
    if (_wcsicmp(name, kCanonicalAspectRatio) == 0) {
        return Column::AspectRatio;
    }
    return Column::None;
}

// Explorer can keep descriptions for as long as it runs, and view timers call
// back into the mod, so once either is handed out, the mod's DLL is pinned: after the mod is disabled its code
// stays loaded (inactive) until Explorer restarts, instead of Explorer calling
// into unloaded code.
void PinModuleOnce() {
    static std::atomic<bool> pinned;
    if (pinned.exchange(true)) {
        return;
    }
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_PIN,
                       reinterpret_cast<LPCWSTR>(&PinModuleOnce), &module);
    Wh_Log(L"Pinned module");
}

class MediaPropertyDescription final : public IPropertyDescription {
   public:
    explicit MediaPropertyDescription(Column column) : m_column(column) {}

    // IUnknown
    IFACEMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) {
            return E_POINTER;
        }
        if (riid == IID_IUnknown || riid == IID_IPropertyDescription) {
            *ppv = static_cast<IPropertyDescription*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    IFACEMETHODIMP_(ULONG) AddRef() override {
        return InterlockedIncrement(&m_refCount);
    }
    IFACEMETHODIMP_(ULONG) Release() override {
        ULONG count = InterlockedDecrement(&m_refCount);
        if (count == 0) {
            delete this;
        }
        return count;
    }

    // IPropertyDescription
    IFACEMETHODIMP GetPropertyKey(PROPERTYKEY* key) override {
        if (!key) {
            return E_POINTER;
        }
        *key = KeyFromColumn(m_column);
        return S_OK;
    }
    IFACEMETHODIMP GetCanonicalName(LPWSTR* name) override {
        return DupOut(CanonicalName(m_column), name);
    }
    IFACEMETHODIMP GetPropertyType(VARTYPE* vt) override {
        if (!vt) {
            return E_POINTER;
        }
        *vt = VT_UI8;
        return S_OK;
    }
    IFACEMETHODIMP GetDisplayName(LPWSTR* name) override {
        return DupOut(m_column == Column::Resolution ? L"Resolution"
                                                     : L"Aspect ratio",
                      name);
    }
    IFACEMETHODIMP GetEditInvitation(LPWSTR* text) override {
        return DupOut(L"", text);
    }
    IFACEMETHODIMP GetTypeFlags(PROPDESC_TYPE_FLAGS mask,
                                PROPDESC_TYPE_FLAGS* flags) override {
        if (!flags) {
            return E_POINTER;
        }
        *flags = (PROPDESC_TYPE_FLAGS)(
            (PDTF_ISVIEWABLE | PDTF_CANGROUPBY | PDTF_CANSTACKBY) & mask);
        return S_OK;
    }
    IFACEMETHODIMP GetViewFlags(PROPDESC_VIEW_FLAGS* flags) override {
        if (!flags) {
            return E_POINTER;
        }
        *flags = PDVF_DEFAULT;
        return S_OK;
    }
    IFACEMETHODIMP GetDefaultColumnWidth(UINT* chars) override {
        if (!chars) {
            return E_POINTER;
        }
        *chars = m_column == Column::Resolution ? 14 : 10;
        return S_OK;
    }
    IFACEMETHODIMP GetDisplayType(PROPDESC_DISPLAYTYPE* type) override {
        if (!type) {
            return E_POINTER;
        }
        *type = PDDT_NUMBER;
        return S_OK;
    }
    IFACEMETHODIMP GetColumnState(SHCOLSTATEF* state) override {
        if (!state) {
            return E_POINTER;
        }
        *state = SHCOLSTATE_TYPE_INT | SHCOLSTATE_SLOW;
        return S_OK;
    }
    IFACEMETHODIMP GetGroupingRange(PROPDESC_GROUPING_RANGE* range) override {
        if (!range) {
            return E_POINTER;
        }
        *range = PDGR_DISCRETE;
        return S_OK;
    }
    IFACEMETHODIMP GetRelativeDescriptionType(
        PROPDESC_RELATIVEDESCRIPTION_TYPE* type) override {
        if (!type) {
            return E_POINTER;
        }
        *type = PDRDT_GENERAL;
        return S_OK;
    }
    IFACEMETHODIMP GetRelativeDescription(REFPROPVARIANT,
                                          REFPROPVARIANT,
                                          LPWSTR* desc1,
                                          LPWSTR* desc2) override {
        if (desc1) {
            *desc1 = nullptr;
        }
        if (desc2) {
            *desc2 = nullptr;
        }
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetSortDescription(PROPDESC_SORTDESCRIPTION* sort) override {
        if (!sort) {
            return E_POINTER;
        }
        *sort = PDSD_GENERAL;
        return S_OK;
    }
    IFACEMETHODIMP GetSortDescriptionLabel(BOOL descending,
                                           LPWSTR* label) override {
        return DupOut(descending ? L"Descending" : L"Ascending", label);
    }
    IFACEMETHODIMP GetAggregationType(PROPDESC_AGGREGATION_TYPE* type) override {
        if (!type) {
            return E_POINTER;
        }
        *type = PDAT_DEFAULT;
        return S_OK;
    }
    IFACEMETHODIMP GetConditionType(PROPDESC_CONDITION_TYPE* type,
                                    CONDITION_OPERATION* op) override {
        if (type) {
            *type = PDCOT_NONE;
        }
        if (op) {
            *op = COP_EQUAL;
        }
        return S_OK;
    }
    IFACEMETHODIMP GetEnumTypeList(REFIID, void** ppv) override {
        if (ppv) {
            *ppv = nullptr;
        }
        return E_NOTIMPL;
    }
    IFACEMETHODIMP CoerceToCanonicalValue(PROPVARIANT* value) override {
        if (!value) {
            return E_POINTER;
        }
        if (value->vt == VT_EMPTY || value->vt == VT_UI8) {
            return S_OK;
        }
        ULONGLONG number = 0;
        if (SUCCEEDED(PropVariantToUInt64(*value, &number))) {
            PropVariantClear(value);
            InitPropVariantFromUInt64(number, value);
            return S_OK;
        }
        PropVariantClear(value);
        return INPLACE_S_TRUNCATED;
    }
    IFACEMETHODIMP FormatForDisplay(REFPROPVARIANT value,
                                    PROPDESC_FORMAT_FLAGS,
                                    LPWSTR* display) override {
        return DupOut(FormatValue(m_column, value).c_str(), display);
    }
    IFACEMETHODIMP IsValueCanonical(REFPROPVARIANT value) override {
        return value.vt == VT_EMPTY || value.vt == VT_UI8 ? S_OK : S_FALSE;
    }

   private:
    static HRESULT DupOut(PCWSTR text, LPWSTR* out) {
        if (!out) {
            return E_POINTER;
        }
        return SHStrDupW(text, out);
    }

    LONG m_refCount = 1;
    Column m_column;
};

HRESULT CreateDescription(Column column, REFIID riid, void** ppv) {
    if (!ppv) {
        return E_POINTER;
    }
    *ppv = nullptr;
    auto* description = new (std::nothrow) MediaPropertyDescription(column);
    if (!description) {
        return E_OUTOFMEMORY;
    }
    PinModuleOnce();
    HRESULT hr = description->QueryInterface(riid, ppv);
    description->Release();
    return hr;
}

using PSGetPropertyDescription_t = decltype(&PSGetPropertyDescription);
PSGetPropertyDescription_t PSGetPropertyDescription_Original;
HRESULT WINAPI PSGetPropertyDescription_Hook(REFPROPERTYKEY key,
                                             REFIID riid,
                                             void** ppv) {
    Column column = ColumnFromKey(key);
    if (column == Column::None) {
        return PSGetPropertyDescription_Original(key, riid, ppv);
    }

    return CreateDescription(column, riid, ppv);
}

using PSGetPropertyDescriptionByName_t =
    decltype(&PSGetPropertyDescriptionByName);
PSGetPropertyDescriptionByName_t PSGetPropertyDescriptionByName_Original;
HRESULT WINAPI PSGetPropertyDescriptionByName_Hook(LPCWSTR name,
                                                   REFIID riid,
                                                   void** ppv) {
    Column column = ColumnFromCanonicalName(name);
    if (column == Column::None) {
        return PSGetPropertyDescriptionByName_Original(name, riid, ppv);
    }
    return CreateDescription(column, riid, ppv);
}

using PSGetNameFromPropertyKey_t = decltype(&PSGetNameFromPropertyKey);
PSGetNameFromPropertyKey_t PSGetNameFromPropertyKey_Original;
HRESULT WINAPI PSGetNameFromPropertyKey_Hook(REFPROPERTYKEY key,
                                             PWSTR* name) {
    Column column = ColumnFromKey(key);
    if (column == Column::None || !name) {
        return PSGetNameFromPropertyKey_Original(key, name);
    }
    return SHStrDupW(CanonicalName(column), name);
}

using PSGetPropertyKeyFromName_t = decltype(&PSGetPropertyKeyFromName);
PSGetPropertyKeyFromName_t PSGetPropertyKeyFromName_Original;
HRESULT WINAPI PSGetPropertyKeyFromName_Hook(PCWSTR name, PROPERTYKEY* key) {
    Column column = ColumnFromCanonicalName(name);
    if (column == Column::None || !key) {
        return PSGetPropertyKeyFromName_Original(name, key);
    }
    *key = KeyFromColumn(column);
    return S_OK;
}

////////////////////////////////////////////////////////////////////////////////
// Automatic columns for media folders. Explorer creates a new
// SHELLDLL_DefView window for every folder it shows. Shortly after one is
// created (on its own UI thread, through a window timer), the mod looks at the
// items in the view. If at least half of the files are videos or images, it
// adds both columns to the view's column set, the same way the More... dialog
// does. Explorer then saves them with the folder's view as usual.
//
// Each folder gets the columns added at most once, remembered in the mod's own
// storage, so removing them by hand sticks.

constexpr UINT kCwmGetIShellBrowser = WM_USER + 7;
constexpr UINT_PTR kAutoTimerId = 0x4D434F4C;  // "MCOL"
// Checks after the view is created. Enumeration may still be running, so the
// view is checked again until its item count stops changing.
constexpr UINT kAutoDelaysMs[] = {250, 500, 1000, 2000, 4000, 8000};
constexpr ULONG kAutoMaxItems = 5000;

struct AutoViewState {
    int attempt = 0;
    int lastCount = -1;
};
std::mutex g_autoMutex;
std::unordered_map<HWND, AutoViewState> g_autoViews;

// Windows' own Length column (System.Media.Duration).
constexpr PROPERTYKEY kPKEY_MediaDuration = {
    {0x64440490, 0x4C8B, 0x11D1, {0x8B, 0x70, 0x08, 0x00, 0x36, 0xB1, 0x1A, 0x03}},
    3};

// Bits in the per-folder storage value: which columns were added before.
constexpr int kAutoAddedMedia = 1;   // Resolution + Aspect ratio
constexpr int kAutoAddedLength = 2;  // Length

enum class MediaKind : uint8_t { None, Image, Video };

std::mutex g_extMutex;
std::unordered_map<std::wstring, MediaKind> g_mediaExtCache;

// Media type of a file name by extension, respecting the videos/images
// settings, with a per-extension cache for counting large folders on the UI
// thread.
MediaKind GetMediaKindCached(PCWSTR name) {
    PCWSTR ext = PathFindExtensionW(name);
    if (!ext || !*ext) {
        return MediaKind::None;
    }
    std::wstring key(ext);
    CharLowerBuffW(key.data(), (DWORD)key.size());
    {
        std::lock_guard lock(g_extMutex);
        auto it = g_mediaExtCache.find(key);
        if (it != g_mediaExtCache.end()) {
            return it->second;
        }
    }
    MediaKind kind = MediaKind::None;
    PERCEIVED type = PERCEIVED_TYPE_UNSPECIFIED;
    PERCEIVEDFLAG flags = 0;
    if (SUCCEEDED(AssocGetPerceivedType(key.c_str(), &type, &flags, nullptr))) {
        if (type == PERCEIVED_TYPE_VIDEO && g_settings.videos) {
            kind = MediaKind::Video;
        } else if (type == PERCEIVED_TYPE_IMAGE && g_settings.images) {
            kind = MediaKind::Image;
        }
    }
    std::lock_guard lock(g_extMutex);
    if (g_mediaExtCache.size() < 1000) {
        g_mediaExtCache[key] = kind;
    }
    return kind;
}

std::wstring AutoStorageName(const std::wstring& folderPath) {
    // FNV-1a over the lower-case path.
    uint64_t hash = 0xcbf29ce484222325ull;
    for (WCHAR c : folderPath) {
        WCHAR lower = (WCHAR)(ULONG_PTR)CharLowerW((LPWSTR)(ULONG_PTR)c);
        hash ^= lower;
        hash *= 0x100000001b3ull;
    }
    WCHAR name[32];
    StringCchPrintfW(name, ARRAYSIZE(name), L"auto-%016llx", hash);
    return name;
}

IShellBrowser* GetBrowserForView(HWND viewWindow) {
    for (HWND h = GetParent(viewWindow); h; h = GetParent(h)) {
        WCHAR className[64];
        if (!GetClassNameW(h, className, ARRAYSIZE(className))) {
            continue;
        }
        if (wcscmp(className, L"ShellTabWindowClass") == 0 ||
            wcscmp(className, L"CabinetWClass") == 0) {
            // Not AddRef'ed by the browser.
            return reinterpret_cast<IShellBrowser*>(
                SendMessageW(h, kCwmGetIShellBrowser, 0, 0));
        }
    }
    return nullptr;
}

bool GetVisibleColumns(IColumnManager* columns,
                       std::vector<PROPERTYKEY>* visible) {
    UINT count = 0;
    if (FAILED(columns->GetColumnCount(CM_ENUM_VISIBLE, &count)) ||
        count == 0 || count > 1000) {
        return false;
    }
    visible->resize(count);
    if (FAILED(columns->GetColumns(CM_ENUM_VISIBLE, visible->data(), count))) {
        visible->clear();
        return false;
    }
    return true;
}

enum class AutoResult { Retry, Done };

AutoResult CheckViewForAutoColumns(HWND viewWindow, AutoViewState& state) {
    IShellBrowser* browser = GetBrowserForView(viewWindow);
    if (!browser) {
        return AutoResult::Done;  // Not an Explorer window (e.g. a dialog).
    }

    IShellView* rawView = nullptr;
    if (FAILED(browser->QueryActiveShellView(&rawView)) || !rawView) {
        return AutoResult::Retry;
    }
    std::unique_ptr<IShellView, decltype([](IShellView* p) { p->Release(); })>
        view(rawView);

    HWND activeWindow = nullptr;
    if (FAILED(view->GetWindow(&activeWindow)) || activeWindow != viewWindow) {
        return AutoResult::Done;  // Navigated away already.
    }

    IFolderView2* rawFolderView = nullptr;
    if (FAILED(view->QueryInterface(IID_PPV_ARGS(&rawFolderView)))) {
        return AutoResult::Done;
    }
    std::unique_ptr<IFolderView2, decltype([](IFolderView2* p) { p->Release(); })>
        folderView(rawFolderView);

    int count = 0;
    if (FAILED(folderView->ItemCount(SVGIO_ALLVIEW, &count))) {
        return AutoResult::Done;
    }
    bool stable = count == state.lastCount;
    state.lastCount = count;
    if (count == 0) {
        return AutoResult::Retry;
    }

    // Only file system folders (local drives and network shares).
    IPersistFolder2* rawPersist = nullptr;
    if (FAILED(folderView->GetFolder(IID_PPV_ARGS(&rawPersist)))) {
        return AutoResult::Done;
    }
    PIDLIST_ABSOLUTE folderPidl = nullptr;
    HRESULT hr = rawPersist->GetCurFolder(&folderPidl);
    rawPersist->Release();
    if (FAILED(hr) || !folderPidl) {
        return AutoResult::Done;
    }
    WCHAR folderPath[MAX_PATH * 4] = {};
    BOOL isFileSystem =
        SHGetPathFromIDListEx(folderPidl, folderPath, ARRAYSIZE(folderPath),
                              GPFIDL_DEFAULT);
    CoTaskMemFree(folderPidl);
    if (!isFileSystem || !*folderPath) {
        return AutoResult::Done;
    }

    IColumnManager* rawColumns = nullptr;
    if (FAILED(view->QueryInterface(IID_PPV_ARGS(&rawColumns)))) {
        return AutoResult::Done;
    }
    std::unique_ptr<IColumnManager,
                    decltype([](IColumnManager* p) { p->Release(); })>
        columns(rawColumns);

    std::vector<PROPERTYKEY> visible;
    if (!GetVisibleColumns(columns.get(), &visible)) {
        return AutoResult::Retry;
    }
    bool hasMediaColumn = false;
    bool hasLength = false;
    for (const PROPERTYKEY& key : visible) {
        hasMediaColumn |= ColumnFromKey(key) != Column::None;
        hasLength |= IsEqualPropertyKey(key, kPKEY_MediaDuration);
    }

    // Columns added before stay as the user left them (removing them sticks).
    std::wstring storageName = AutoStorageName(folderPath);
    int added = Wh_GetIntValue(storageName.c_str(), 0);
    bool mayAddMedia = !hasMediaColumn && !(added & kAutoAddedMedia);
    bool mayAddLength = g_settings.autoLength && g_settings.videos &&
                        !hasLength && !(added & kAutoAddedLength);
    if (!mayAddMedia && !mayAddLength) {
        return AutoResult::Done;
    }

    IShellFolder* rawFolder = nullptr;
    if (FAILED(folderView->GetFolder(IID_PPV_ARGS(&rawFolder)))) {
        return AutoResult::Done;
    }
    std::unique_ptr<IShellFolder, decltype([](IShellFolder* p) { p->Release(); })>
        folder(rawFolder);

    IEnumIDList* rawEnum = nullptr;
    if (FAILED(folderView->Items(SVGIO_ALLVIEW, IID_PPV_ARGS(&rawEnum))) ||
        !rawEnum) {
        return AutoResult::Done;
    }
    std::unique_ptr<IEnumIDList, decltype([](IEnumIDList* p) { p->Release(); })>
        items(rawEnum);

    ULONG files = 0;
    ULONG media = 0;
    ULONG videos = 0;
    ULONG seen = 0;
    PITEMID_CHILD child = nullptr;
    while (seen < kAutoMaxItems && items->Next(1, &child, nullptr) == S_OK) {
        seen++;
        SFGAOF attributes = SFGAO_FOLDER | SFGAO_STREAM;
        PCUITEMID_CHILD childConst = child;
        if (SUCCEEDED(folder->GetAttributesOf(1, &childConst, &attributes)) &&
            (attributes & SFGAO_FOLDER) && !(attributes & SFGAO_STREAM)) {
            CoTaskMemFree(child);
            continue;  // Subfolders don't count.
        }
        files++;
        STRRET strret;
        WCHAR name[MAX_PATH];
        if (SUCCEEDED(folder->GetDisplayNameOf(
                child, SHGDN_INFOLDER | SHGDN_FORPARSING, &strret)) &&
            SUCCEEDED(StrRetToBufW(&strret, child, name, ARRAYSIZE(name)))) {
            MediaKind kind = GetMediaKindCached(name);
            if (kind != MediaKind::None) {
                media++;
            }
            if (kind == MediaKind::Video) {
                videos++;
            }
        }
        CoTaskMemFree(child);
    }

    bool isMediaFolder = media > 0 && media * 2 >= files;
    if (!isMediaFolder) {
        // Enumeration may still be adding items; decide once it settles.
        return stable ? AutoResult::Done : AutoResult::Retry;
    }

    bool addLength = mayAddLength && videos > 0;
    if (!mayAddMedia && !addLength) {
        return stable ? AutoResult::Done : AutoResult::Retry;
    }

    std::vector<PROPERTYKEY> newColumns = visible;
    int newAdded = added;
    if (mayAddMedia) {
        newColumns.push_back(kPKEY_Resolution);
        newColumns.push_back(kPKEY_AspectRatio);
        newAdded |= kAutoAddedMedia;
    }
    if (addLength) {
        newColumns.push_back(kPKEY_MediaDuration);
        newAdded |= kAutoAddedLength;
    }
    hr = columns->SetColumns(newColumns.data(), (UINT)newColumns.size());
    Wh_Log(L"Auto columns: %s (%lu of %lu files are media, %lu videos), "
           L"media=%d length=%d -> 0x%08X",
           folderPath, media, files, videos, mayAddMedia, addLength, hr);
    if (SUCCEEDED(hr)) {
        Wh_SetIntValue(storageName.c_str(), newAdded);
    }
    // More videos may still arrive while enumeration runs.
    return mayAddLength && !addLength && !stable ? AutoResult::Retry
                                                 : AutoResult::Done;
}

void CALLBACK AutoColumnsTimerProc(HWND hwnd, UINT, UINT_PTR id, DWORD) {
    KillTimer(hwnd, id);
    if (g_stopping || !g_settings.autoColumns) {
        std::lock_guard lock(g_autoMutex);
        g_autoViews.erase(hwnd);
        return;
    }
    auto scope = HookRefCountScope();

    AutoViewState state;
    {
        std::lock_guard lock(g_autoMutex);
        auto it = g_autoViews.find(hwnd);
        if (it == g_autoViews.end()) {
            return;
        }
        state = it->second;
    }

    AutoResult result = AutoResult::Done;
    try {
        result = CheckViewForAutoColumns(hwnd, state);
    } catch (...) {
    }

    state.attempt++;
    std::lock_guard lock(g_autoMutex);
    if (result == AutoResult::Retry && state.attempt < (int)ARRAYSIZE(kAutoDelaysMs) &&
        SetTimer(hwnd, kAutoTimerId, kAutoDelaysMs[state.attempt],
                 AutoColumnsTimerProc)) {
        g_autoViews[hwnd] = state;
    } else {
        g_autoViews.erase(hwnd);
    }
}

bool IsDefViewWindow(HWND hwnd, LPCWSTR className) {
    if (className && !IS_INTRESOURCE(className)) {
        return _wcsicmp(className, L"SHELLDLL_DefView") == 0;
    }
    WCHAR name[32];
    return GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
           _wcsicmp(name, L"SHELLDLL_DefView") == 0;
}

void WatchNewView(HWND hwnd) {
    // The timer calls into this module; keep it loaded (see PinModuleOnce).
    PinModuleOnce();
    std::lock_guard lock(g_autoMutex);
    // Window handles are reused; drop entries of windows that are gone.
    if (g_autoViews.size() > 256) {
        std::erase_if(g_autoViews,
                      [](const auto& entry) { return !IsWindow(entry.first); });
    }
    if (SetTimer(hwnd, kAutoTimerId, kAutoDelaysMs[0], AutoColumnsTimerProc)) {
        g_autoViews[hwnd] = AutoViewState{};
    }
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD exStyle,
                                 LPCWSTR className,
                                 LPCWSTR windowName,
                                 DWORD style,
                                 int x,
                                 int y,
                                 int width,
                                 int height,
                                 HWND parent,
                                 HMENU menu,
                                 HINSTANCE instance,
                                 LPVOID param) {
    HWND hwnd = CreateWindowExW_Original(exStyle, className, windowName, style,
                                         x, y, width, height, parent, menu,
                                         instance, param);
    if (hwnd && parent && g_settings.autoColumns && !g_stopping &&
        IsDefViewWindow(hwnd, className)) {
        auto scope = HookRefCountScope();
        try {
            WatchNewView(hwnd);
        } catch (...) {
        }
    }
    return hwnd;
}

bool HookCreateWindow() {
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    void* target =
        user32 ? (void*)GetProcAddress(user32, "CreateWindowExW") : nullptr;
    return target && Wh_SetFunctionHook(target, (void*)CreateWindowExW_Hook,
                                        (void**)&CreateWindowExW_Original);
}

////////////////////////////////////////////////////////////////////////////////
// Setup

bool HookWindowsStorageSymbols() {
    HMODULE module = LoadLibraryExW(L"windows.storage.dll", nullptr,
                                    LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load windows.storage.dll");
        return false;
    }

    // clang-format off
    // windows.storage.dll
    WindhawkUtils::SYMBOL_HOOK windowsStorageDllHooks[] = {
        {
            {LR"(public: virtual long __cdecl CFSFolder::MapColumnToSCID(unsigned int,struct _tagpropertykey *))"},
            &CFSFolder_MapColumnToSCID_Original,
            CFSFolder_MapColumnToSCID_Hook,
        },
        {
            {LR"(public: virtual long __cdecl CFSFolder::GetDetailsEx(struct _ITEMID_CHILD const __unaligned *,struct _tagpropertykey const *,struct tagVARIANT *))"},
            &CFSFolder_GetDetailsEx_Original,
            CFSFolder_GetDetailsEx_Hook,
        },
        {
            {LR"(public: virtual long __cdecl CFSFolder::GetDetailsOf(struct _ITEMID_CHILD const __unaligned *,unsigned int,struct _SHELLDETAILS *))"},
            &CFSFolder_GetDetailsOf_Original,
            CFSFolder_GetDetailsOf_Hook,
        },
        {
            {LR"(public: virtual long __cdecl CFSFolder::GetDefaultColumnState(unsigned int,unsigned long *))"},
            &CFSFolder_GetDefaultColumnState_Original,
            CFSFolder_GetDefaultColumnState_Hook,
        },
        {
            {LR"(public: virtual long __cdecl CFSFolder::CompareIDs(__int64,struct _ITEMIDLIST_RELATIVE const __unaligned *,struct _ITEMIDLIST_RELATIVE const __unaligned *))"},
            &CFSFolder_CompareIDs_Original,
            CFSFolder_CompareIDs_Hook,
            true,
        },
        {
            {LR"(private: long __cdecl CDefCollection::_GetItemProperty(struct IItemStore *,struct tagITEMKEY const *,enum GIPTYPE,struct _tagpropertykey const &,int *,struct tagPROPVARIANT *))"},
            &CDefCollection__GetItemProperty_Original,
            CDefCollection__GetItemProperty_Hook,
            true,
        },
    };
    // clang-format on

    return WindhawkUtils::HookSymbols(module, windowsStorageDllHooks,
                                     ARRAYSIZE(windowsStorageDllHooks));
}

bool HookPropsys() {
    HMODULE propsys = LoadLibraryExW(L"propsys.dll", nullptr,
                                     LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!propsys) {
        Wh_Log(L"Failed to load propsys.dll");
        return false;
    }

    auto hook = [&](const char* name, void* hookFn, void** original) {
        void* target = (void*)GetProcAddress(propsys, name);
        if (!target) {
            Wh_Log(L"Missing propsys export %S", name);
            return false;
        }
        return (bool)Wh_SetFunctionHook(target, hookFn, original);
    };

    return hook("PSFormatForDisplayAlloc", (void*)PSFormatForDisplayAlloc_Hook,
                (void**)&PSFormatForDisplayAlloc_Original) &&
           hook("PSFormatForDisplay", (void*)PSFormatForDisplay_Hook,
                (void**)&PSFormatForDisplay_Original) &&
           hook("PSGetPropertyDescription",
                (void*)PSGetPropertyDescription_Hook,
                (void**)&PSGetPropertyDescription_Original) &&
           hook("PSGetPropertyDescriptionByName",
                (void*)PSGetPropertyDescriptionByName_Hook,
                (void**)&PSGetPropertyDescriptionByName_Original) &&
           hook("PSGetNameFromPropertyKey",
                (void*)PSGetNameFromPropertyKey_Hook,
                (void**)&PSGetNameFromPropertyKey_Original) &&
           hook("PSGetPropertyKeyFromName",
                (void*)PSGetPropertyKeyFromName_Hook,
                (void**)&PSGetPropertyKeyFromName_Original);
}

void LoadSettings() {
    PCWSTR separator = Wh_GetStringSetting(L"separator");
    g_settings.timesSign = wcscmp(separator, L"x") != 0;
    Wh_FreeStringSetting(separator);

    PCWSTR ratioStyle = Wh_GetStringSetting(L"ratioStyle");
    g_settings.namedRatios = wcscmp(ratioStyle, L"decimal") != 0;
    Wh_FreeStringSetting(ratioStyle);

    g_settings.videos = Wh_GetIntSetting(L"videos");
    g_settings.images = Wh_GetIntSetting(L"images");
    g_settings.autoColumns = Wh_GetIntSetting(L"autoColumns");
    g_settings.autoLength = Wh_GetIntSetting(L"autoLength");
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    if (!HookWindowsStorageSymbols()) {
        Wh_Log(L"Failed hooking windows.storage.dll symbols");
        return FALSE;
    }

    if (!HookPropsys()) {
        Wh_Log(L"Failed hooking propsys.dll");
        return FALSE;
    }

    // Optional: only adds the columns to media folders automatically.
    if (!HookCreateWindow()) {
        Wh_Log(L"Failed hooking CreateWindowExW");
    }

    // Without the pool, values that would be read in the background stay
    // empty; nothing is read on the UI thread instead.
    if (!StartReadPool()) {
        Wh_Log(L"Failed to create the read thread pool");
    }

    return TRUE;
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");
    g_stopping = true;
}

void Wh_ModUninit() {
    Wh_Log(L">");

    g_stopping = true;
    // Hooks are already removed; wait for calls still running in our code.
    // Reads are only queued from hooks, so none can be added after this.
    while (g_hookRefCount > 0) {
        Sleep(100);
    }
    StopReadPool();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    LoadSettings();
    // The video/image toggles change which dimensions are found.
    ClearCache();
    std::lock_guard lock(g_extMutex);
    g_mediaExtCache.clear();
}

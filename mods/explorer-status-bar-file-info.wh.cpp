// ==WindhawkMod==
// @id                explorer-status-bar-file-info
// @name              Explorer Status Bar File Info
// @name:zh-CN        资源管理器状态栏显示文件信息
// @description       Displays file type, modified date, dimensions, duration, FPS, and bitrate in the File Explorer status bar with native dividers.
// @description:zh-CN 在资源管理器状态栏以原生分隔线显示选中文件的类型、修改日期、分辨率、时长、帧速率和比特率。
// @version           1.0.0
// @author            yzqb
// @github            https://github.com/yzqb
// @include           explorer.exe
// @compilerOptions   -lole32 -lpropsys -luuid -lgdi32
// @license           MIT
// ==/WindhawkMod==

// Copyright (c) 2026 yzqb (MIT License)
// Portions based on explorer-status-metadata by VitalS (MIT License)

// ==WindhawkModReadme==
/*
# Explorer Status Bar File Info

Displays extra details about the selected file in the Windows File Explorer status bar, next to the file size.

![Before and after comparison in File Explorer status bar](https://raw.githubusercontent.com/yzqb/explorer-status-bar-file-info/main/assets/preview.png)

![Adaptive narrow-window hiding demo](https://raw.githubusercontent.com/yzqb/explorer-status-bar-file-info/main/assets/demo.gif)

When a single file is selected, the following fields are shown based on file type:

- **Images**: File type · Date modified · Dimensions
- **Videos**: File type · Date modified · Duration · Dimensions · Frame rate · Bitrate
- **Audio**: File type · Date modified · Duration · Bitrate
- **Other files**: File type · Date modified

Unavailable fields are automatically omitted.

## Features
- **Native appearance**: Draws Windows' own status bar dividers and formats all values through the Windows Property System so dates, units, language, and time zone match Explorer natively.
- **Adaptive narrow-window layout**: Automatically hides fields from right to left as the window gets narrower instead of hiding the entire selection block at once (x64).
- **Fast and up to date**: Caches results for instant browsing and automatically refreshes when a file's size or modification time changes.
- **Zero-config and safe**: Works out of the box on local and removable drives (including local symlinks and downloaded cloud files), while skipping network shares and cloud-only placeholders to prevent freezes or unwanted downloads.

## Requirements
- Windows 10 or Windows 11 (x64 recommended for adaptive narrow-window hiding)
- Windhawk v1.5 or later

## Credits
Based on [Explorer Status Bar Metadata](https://windhawk.net/mods/explorer-status-metadata) by VitalS (MIT License). Compared to the original mod, this version renders Windows' native status bar dividers in both light and dark modes instead of plain-text `│` characters, progressively hides rightmost fields when the Explorer window narrows (x64), formats duration/frame rate/bitrate natively through the Windows Property System, invalidates cached entries when files change, and uses a zero-configuration design.

---

# 资源管理器状态栏显示文件信息

在 Windows 文件资源管理器的底部状态栏中，除了原有的文件大小外，还会按文件类型补充显示选中文件的详细信息：

- **图片文件**：文件类型 · 修改日期 · 分辨率
- **视频文件**：文件类型 · 修改日期 · 时长 · 分辨率 · 帧速率 · 比特率
- **音频文件**：文件类型 · 修改日期 · 时长 · 比特率
- **其他文件**：文件类型 · 修改日期

无法获取的字段会自动跳过。

## 特性
- **原生风格**：绘制系统原生状态栏分隔线，全部字段通过 Windows 属性系统格式化，自动跟随系统语言、日期格式和时区。
- **适配窗口宽度**：窗口变窄时从右向左逐段隐藏放不下的信息，避免整条内容一次性消失（x64）。
- **流畅且实时更新**：缓存查询结果以保证浏览流畅，文件大小或修改时间变化时自动刷新。
- **零配置、安全不卡顿**：开箱即用，支持本地磁盘、可移动设备、本地符号链接及已下载的云盘文件，自动跳过网络共享盘与云端未下载占位文件。

## 运行要求
- Windows 10 或 Windows 11（窄窗口逐段隐藏需 x64 系统）
- Windhawk v1.5 及以上版本

## 致谢
基于 VitalS 的 [Explorer Status Bar Metadata](https://windhawk.net/mods/explorer-status-metadata)（MIT License）。相比原模组，本版本在浅色与深色模式下均采用系统原生状态栏分隔线替代纯文本 `│`，支持窗口变窄时从右向左逐段隐藏字段（x64），全部字段通过 Windows 属性系统原生格式化，文件修改后自动失效刷新缓存，并采用零配置设计。
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

#include <windows.h>
#include <winioctl.h>
#include <uxtheme.h>
#include <propsys.h>
#include <shlobj.h>
#include <shlguid.h>
#include <propkey.h>

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cwchar>
#include <cwctype>
#include <list>
#include <mutex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#ifndef FILE_ATTRIBUTE_RECALL_ON_OPEN
#define FILE_ATTRIBUTE_RECALL_ON_OPEN 0x00040000
#endif
#ifndef FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS
#define FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS 0x00400000
#endif
#ifndef IO_REPARSE_TAG_SYMLINK
#define IO_REPARSE_TAG_SYMLINK 0xA000000CL
#endif

// ─── Undocumented message to obtain IShellBrowser from a window ──────────────
#define CWM_GETISHELLBROWSER (WM_USER + 7)

// ─── Hooked & dynamically resolved APIs ──────────────────────────────────────
static decltype(&PSFormatForDisplayAlloc) g_origPSF = nullptr;
static decltype(&DrawTextW)               g_origDrawTextW = nullptr;
static decltype(&GetTextExtentPoint32W)   g_origGetTextExtentPoint32W = nullptr;
static decltype(&DrawThemeTextEx)         g_origDrawThemeTextEx = nullptr;
static decltype(&GetThemeTextExtent)      g_origGetThemeTextExtent = nullptr;

#if defined(_M_AMD64) || defined(__x86_64__)
#define ENABLE_DUI_X64_HOOK 1
// DirectUI (dui70.dll) layout hooks — x86-64 MSVC ABI only:
// non-static member returning tagSIZE passes hidden SIZE* out-param in RDX.
using DUI_UpdateDesiredSize_t =
    SIZE* (__fastcall*)(void* pElem, SIZE* outSize, int cxConstraint, int cyConstraint, void* psrf);
static DUI_UpdateDesiredSize_t g_origDuiUpdateDesiredSize = nullptr;

using DUI_GetContentString_t = PCWSTR (__fastcall*)(void* pElem, void** ppValue);
static DUI_GetContentString_t g_pfnDuiGetContentString = nullptr;

using DUI_ValueRelease_t = void (__fastcall*)(void* pValue);
static DUI_ValueRelease_t g_pfnDuiValueRelease = nullptr;

using DUI_InvalidateCachedDS_t = void (__fastcall*)(void* pElem);
static DUI_InvalidateCachedDS_t g_pfnDuiInvalidateCachedDS = nullptr;

using DUI_GetParent_t = void* (__fastcall*)(void* pElem);
static DUI_GetParent_t g_pfnDuiGetParent = nullptr;
#endif

using GetDpiForWindow_t = UINT (WINAPI*)(HWND);
static GetDpiForWindow_t g_pfnGetDpiForWindow = nullptr;

static decltype(&OpenThemeData)       g_pfnOpenThemeData = nullptr;
static decltype(&CloseThemeData)      g_pfnCloseThemeData = nullptr;
static decltype(&DrawThemeBackground) g_pfnDrawThemeBackground = nullptr;
static decltype(&GetThemePartSize)    g_pfnGetThemePartSize = nullptr;

// ─── Unload drain & RAII helpers ─────────────────────────────────────────────
static std::atomic<bool>    g_unloading{false};
static std::atomic<int>     g_activeCalls{0};
static std::atomic<HMODULE> g_hShell32{nullptr};
static std::atomic<HMODULE> g_hExplorerFrame{nullptr};
static HMODULE              g_loadedModules[2] = {};
static size_t               g_loadedModuleCount = 0;

struct ActiveCallGuard {
    ActiveCallGuard()  { g_activeCalls.fetch_add(1, std::memory_order_acquire); }
    ~ActiveCallGuard() { g_activeCalls.fetch_sub(1, std::memory_order_release); }
    ActiveCallGuard(const ActiveCallGuard&) = delete;
    ActiveCallGuard& operator=(const ActiveCallGuard&) = delete;
};

template <typename T>
struct ValueScopeGuard {
    T& ref;
    T  prev;
    ValueScopeGuard(T& target, T nextVal) : ref(target), prev(target) { ref = nextVal; }
    ~ValueScopeGuard() { ref = prev; }
    ValueScopeGuard(const ValueScopeGuard&) = delete;
    ValueScopeGuard& operator=(const ValueScopeGuard&) = delete;
};

static HMODULE LoadModuleTracked(LPCWSTR name)
{
    if (HMODULE h = GetModuleHandleW(name))
        return h;
    HMODULE h = LoadLibraryExW(name, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (h && g_loadedModuleCount < (sizeof(g_loadedModules) / sizeof(g_loadedModules[0])))
        g_loadedModules[g_loadedModuleCount++] = h;
    return h;
}

static bool IsSystemSize(REFPROPERTYKEY k)
{
    return k.pid == PKEY_Size.pid && IsEqualGUID(k.fmtid, PKEY_Size.fmtid);
}

// ─── Native divider sentinel ─────────────────────────────────────────────────
// Multi-character invisible sequence placed at the center of padded spaces so
// text hooks never misidentify real Explorer strings (e.g. filenames with a
// stray U+200B), while remaining invisible to UIA / screen readers.
static constexpr wchar_t kDividerSentinel[]  = L"\u200B\u2060\u200B";
static constexpr size_t  kDividerSentinelLen = 3;
static constexpr wchar_t kDividerSep[]       = L"   \u200B\u2060\u200B   ";
static constexpr size_t  kDividerPadChars    = 3;

// ─── True O(1) validated LRU metadata cache ──────────────────────────────────
struct FileStamp {
    FILETIME lastWriteTime = {};
    DWORD    sizeHigh      = 0;
    DWORD    sizeLow       = 0;
    bool     isSymlink     = false;

    ULONGLONG fileSize() const {
        return ((ULONGLONG)sizeHigh << 32) | (ULONGLONG)sizeLow;
    }

    bool operator==(const FileStamp& o) const {
        return lastWriteTime.dwLowDateTime  == o.lastWriteTime.dwLowDateTime  &&
               lastWriteTime.dwHighDateTime == o.lastWriteTime.dwHighDateTime &&
               sizeHigh == o.sizeHigh &&
               sizeLow  == o.sizeLow;
    }
};

struct CacheItem {
    std::wstring path;
    FileStamp    stamp;
    std::wstring suffix;
    uint64_t     seq = 0;
};

static std::mutex g_cacheMutex;
static std::list<CacheItem> g_lruList;
static std::unordered_map<std::wstring, std::list<CacheItem>::iterator> g_metaCache;
static uint64_t g_cacheGen = 0;
static constexpr size_t kMaxCacheSize = 1000;

// ═══════════════════════════════════════════════════════════════════════════════
// BLOCK 1: Lazy format fallback parsers (MKV/WebM, SVG, PSD/PSB)
//   Invoked on demand ONLY when Windows Property System leaves dimensions or
//   frame rate empty.
// ═══════════════════════════════════════════════════════════════════════════════

struct CustomMeta {
    int    width  = 0;
    int    height = 0;
    double fps    = 0.0;
};

// Flat EBML streaming parser for MKV/WebM headers (first 64 KB).
// Isolates TrackEntry fields so an audio track's DefaultDuration can never
// overwrite the video track's frame rate.
static CustomMeta ParseMkvWebmVideoMeta(HANDLE hFile)
{
    CustomMeta meta;
    DWORD bytesRead = 0;
    std::vector<unsigned char> bufVec(65536);
    if (!ReadFile(hFile, bufVec.data(), (DWORD)bufVec.size(), &bytesRead, nullptr) || bytesRead <= 16)
        return meta;

    const unsigned char* p   = bufVec.data();
    const unsigned char* end = bufVec.data() + bytesRead;

    uint64_t curTrackType = 0;
    int      curWidth     = 0;
    int      curHeight    = 0;
    double   curFps       = 0.0;

    auto commitTrack = [&]() {
        bool isVideoTrack = (curTrackType == 1) || curWidth > 0 || curHeight > 0;
        if (isVideoTrack) {
            if (meta.width  == 0 && curWidth  > 0)   meta.width  = curWidth;
            if (meta.height == 0 && curHeight > 0)   meta.height = curHeight;
            if (meta.fps    == 0.0 && curFps  > 0.0) meta.fps    = curFps;
        }
        curTrackType = 0;
        curWidth     = 0;
        curHeight    = 0;
        curFps       = 0.0;
    };

    auto readID = [&]() -> uint32_t {
        if (p >= end) return 0;
        uint8_t first = *p;
        if (first == 0) return 0;
        int     len  = 1;
        uint8_t mask = 0x80;
        while (!(first & mask) && len < 4) { mask >>= 1; ++len; }
        if (!(first & mask) || (size_t)(end - p) < (size_t)len) return 0;
        uint32_t val = 0;
        for (int i = 0; i < len; ++i) val = (val << 8) | *p++;
        return val;
    };

    auto readSize = [&]() -> uint64_t {
        if (p >= end) return 0;
        uint8_t first = *p;
        if (first == 0) return 0;
        int     len  = 1;
        uint8_t mask = 0x80;
        while (!(first & mask) && len < 8) { mask >>= 1; ++len; }
        if (!(first & mask) || (size_t)(end - p) < (size_t)len) return 0;
        uint64_t val = (*p++) & ~mask;
        for (int i = 1; i < len; ++i) val = (val << 8) | *p++;
        uint64_t unknownSize = (1ULL << (7 * len)) - 1;
        if (val == unknownSize) return (uint64_t)-1;
        return val;
    };

    auto readUint = [&](uint64_t size) -> uint64_t {
        uint64_t avail = (uint64_t)(end - p);
        if (size > avail) { p = end; return 0; }
        if (size > 8)     { p += size; return 0; }
        uint64_t val = 0;
        for (uint64_t i = 0; i < size; ++i) val = (val << 8) | *p++;
        return val;
    };

    while (p < end) {
        const unsigned char* elemStart = p;
        uint32_t id = readID();
        if (id == 0) break;
        const unsigned char* beforeSize = p;
        uint64_t size = readSize();
        if (p == beforeSize || p <= elemStart) break;

        uint64_t rem = (uint64_t)(end - p);
        if (size == (uint64_t)-1) {
            if (id == 0x18538067 /*Segment*/) size = rem;
            else break;
        } else if (size > rem) {
            if (id == 0x18538067 /*Segment*/ || id == 0x1549A966 /*Info*/       ||
                id == 0x1654AE6B /*Tracks*/  || id == 0xAE       /*TrackEntry*/ ||
                id == 0xE0       /*Video*/)
                size = rem;
            else
                break;
        }

        if (id == 0x18538067 || id == 0x1549A966 || id == 0x1654AE6B ||
            id == 0xAE       || id == 0xE0) {
            if (id == 0xAE) {
                commitTrack();
                if (meta.width > 0 && meta.height > 0 && meta.fps > 0.0)
                    break;
            }
            continue;
        } else if (id == 0x83) {           // TrackType (1=video, 2=audio, ...)
            curTrackType = readUint(size);
        } else if (id == 0xB0) {           // PixelWidth
            curWidth = (int)readUint(size);
        } else if (id == 0xBA) {           // PixelHeight
            curHeight = (int)readUint(size);
        } else if (id == 0x23E383) {       // DefaultDuration (nanoseconds)
            uint64_t defDur = readUint(size);
            if (defDur > 0 && curFps == 0.0) curFps = 1000000000.0 / (double)defDur;
        } else {
            p += size;
        }
    }

    commitTrack();
    return meta;
}

static CustomMeta ParseSvgMeta(HANDLE hFile)
{
    CustomMeta meta;
    char buf[4096] = {};
    DWORD bytesRead = 0;
    if (!ReadFile(hFile, buf, sizeof(buf) - 1, &bytesRead, nullptr) || bytesRead == 0)
        return meta;

    auto isWs = [](char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; };
    std::string_view s(buf, bytesRead);

    // Find opening <svg ...> tag while skipping XML comments (<!-- ... -->).
    size_t tagPos = std::string_view::npos;
    for (size_t pos = 0; pos < s.size(); ) {
        size_t lt = s.find('<', pos);
        if (lt == std::string_view::npos) break;
        if (s.substr(lt, 4) == "<!--") {
            size_t endCmt = s.find("-->", lt + 4);
            if (endCmt == std::string_view::npos) break;
            pos = endCmt + 3;
            continue;
        }
        if (lt + 4 <= s.size() && _strnicmp(s.data() + lt, "<svg", 4) == 0 &&
            (lt + 4 == s.size() || isWs(s[lt + 4]) || s[lt + 4] == '>' || s[lt + 4] == '/')) {
            tagPos = lt;
            break;
        }
        pos = lt + 1;
    }
    if (tagPos == std::string_view::npos) return meta;

    size_t tagEnd = s.find('>', tagPos);
    std::string_view tag = s.substr(tagPos + 4, (tagEnd == std::string_view::npos ? s.size() : tagEnd) - (tagPos + 4));

    auto extractAttr = [&](std::string_view name) -> std::string {
        for (size_t pos = 0; pos < tag.size(); ) {
            size_t f = tag.find(name, pos);
            if (f == std::string_view::npos) break;
            pos = f + 1;
            if (f == 0 || !isWs(tag[f - 1])) continue;
            size_t eq = f + name.size();
            while (eq < tag.size() && isWs(tag[eq])) ++eq;
            if (eq >= tag.size() || tag[eq] != '=') continue;
            ++eq;
            while (eq < tag.size() && isWs(tag[eq])) ++eq;
            if (eq >= tag.size() || (tag[eq] != '"' && tag[eq] != '\'')) continue;
            char q = tag[eq++];
            size_t qEnd = tag.find(q, eq);
            if (qEnd == std::string_view::npos) break;
            return std::string(tag.substr(eq, qEnd - eq));
        }
        return "";
    };

    // Parse absolute pixel lengths only (unitless or "px"; reject "%", "em", etc.)
    auto parsePx = [&](const std::string& v) -> int {
        const char* p = v.c_str();
        while (*p && isWs(*p)) ++p;
        char* endPtr = nullptr;
        double num = std::strtod(p, &endPtr);
        if (endPtr == p || num <= 0.0 || num > 300000.0) return 0;
        while (*endPtr && isWs(*endPtr)) ++endPtr;
        if (*endPtr == '\0' || _stricmp(endPtr, "px") == 0)
            return (int)(num + 0.5);
        return 0;
    };

    // Prefer explicit absolute pixel width/height; fall back to viewBox.
    int w = parsePx(extractAttr("width"));
    int h = parsePx(extractAttr("height"));
    if (w > 0 && h > 0) {
        meta.width  = w;
        meta.height = h;
    } else {
        std::string vb = extractAttr("viewBox");
        if (!vb.empty()) {
            std::replace(vb.begin(), vb.end(), ',', ' ');
            float vx = 0, vy = 0, vw = 0, vh = 0;
            if (sscanf_s(vb.c_str(), "%f %f %f %f", &vx, &vy, &vw, &vh) == 4 &&
                vw > 0.0f && vh > 0.0f && vw <= 300000.0f && vh <= 300000.0f) {
                meta.width  = (int)(vw + 0.5f);
                meta.height = (int)(vh + 0.5f);
            }
        }
    }
    return meta;
}

static CustomMeta ParsePsdMeta(HANDLE hFile)
{
    CustomMeta meta;
    unsigned char hdr[26] = {};
    DWORD bytesRead = 0;
    if (ReadFile(hFile, hdr, sizeof(hdr), &bytesRead, nullptr) &&
        bytesRead == sizeof(hdr) &&
        hdr[0] == '8' && hdr[1] == 'B' && hdr[2] == 'P' && hdr[3] == 'S' &&
        hdr[4] == 0 && (hdr[5] == 1 || hdr[5] == 2))
    {
        DWORD h = ((DWORD)hdr[14] << 24) | ((DWORD)hdr[15] << 16) |
                  ((DWORD)hdr[16] <<  8) |  (DWORD)hdr[17];
        DWORD w = ((DWORD)hdr[18] << 24) | ((DWORD)hdr[19] << 16) |
                  ((DWORD)hdr[20] <<  8) |  (DWORD)hdr[21];
        if (w > 0 && h > 0 && w <= 300000 && h <= 300000) {
            meta.width  = (int)w;
            meta.height = (int)h;
        }
    }
    return meta;
}

static bool IsSupportedFallbackExt(const std::wstring& ext)
{
    return ext == L"mkv" || ext == L"webm" || ext == L"svg" ||
           ext == L"psd" || ext == L"psb";
}

static CustomMeta ParseCustomFormatFallback(const std::wstring& filePath, const std::wstring& ext)
{
    CustomMeta meta;
    HANDLE hFile = CreateFileW(
        filePath.c_str(), GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE)
        return meta;

    if (ext == L"mkv" || ext == L"webm")
        meta = ParseMkvWebmVideoMeta(hFile);
    else if (ext == L"svg")
        meta = ParseSvgMeta(hFile);
    else if (ext == L"psd" || ext == L"psb")
        meta = ParsePsdMeta(hFile);

    CloseHandle(hFile);
    return meta;
}

// ═══════════════════════════════════════════════════════════════════════════════
// BLOCK 2: Utility helpers
// ═══════════════════════════════════════════════════════════════════════════════

static bool IsLocalDriveLetter(wchar_t driveLetter)
{
    if (!iswalpha(driveLetter)) return false;
    wchar_t root[4] = { driveLetter, L':', L'\\', L'\0' };
    UINT driveType = GetDriveTypeW(root);
    return driveType == DRIVE_FIXED || driveType == DRIVE_REMOVABLE;
}

// Checks whether a symlink's target points to a remote/UNC location WITHOUT
// traversing the reparse point over SMB. Returns true if safe to resolve.
static bool IsReparseTargetSafeToTraverse(const std::wstring& path)
{
    HANDLE hReparse = CreateFileW(
        path.c_str(), FILE_READ_ATTRIBUTES,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr, OPEN_EXISTING,
        FILE_FLAG_OPEN_REPARSE_POINT | FILE_FLAG_BACKUP_SEMANTICS, nullptr);
    if (hReparse == INVALID_HANDLE_VALUE)
        return false;

    struct SymlinkReparseHeader {
        ULONG  ReparseTag;
        USHORT ReparseDataLength;
        USHORT Reserved;
        USHORT SubstituteNameOffset;
        USHORT SubstituteNameLength;
        USHORT PrintNameOffset;
        USHORT PrintNameLength;
        ULONG  Flags;
        WCHAR  PathBuffer[1];
    };

    alignas(8) unsigned char buf[2048] = {};
    DWORD bytesReturned = 0;
    bool safe = true;
    if (DeviceIoControl(hReparse, FSCTL_GET_REPARSE_POINT, nullptr, 0,
                        buf, sizeof(buf), &bytesReturned, nullptr) &&
        bytesReturned >= offsetof(SymlinkReparseHeader, PathBuffer))
    {
        const auto* hdr = reinterpret_cast<const SymlinkReparseHeader*>(buf);
        if (hdr->ReparseTag == IO_REPARSE_TAG_SYMLINK) {
            size_t availBytes = bytesReturned - offsetof(SymlinkReparseHeader, PathBuffer);
            if ((size_t)hdr->SubstituteNameOffset + (size_t)hdr->SubstituteNameLength <= availBytes) {
                std::wstring_view target(
                    hdr->PathBuffer + (hdr->SubstituteNameOffset / sizeof(WCHAR)),
                    hdr->SubstituteNameLength / sizeof(WCHAR));
                if ((target.size() >= 8 && _wcsnicmp(target.data(), L"\\??\\UNC\\", 8) == 0) ||
                    (target.size() >= 8 && _wcsnicmp(target.data(), L"\\\\?\\UNC\\", 8) == 0)) {
                    safe = false;
                } else if (target.size() >= 6 &&
                           (target.compare(0, 4, L"\\??\\") == 0 || target.compare(0, 4, L"\\\\?\\") == 0) &&
                           target[5] == L':') {
                    safe = IsLocalDriveLetter(target[4]);
                } else if (target.size() >= 2 && target[0] == L'\\' && target[1] == L'\\') {
                    safe = false;
                } else if (target.size() >= 2 && target[1] == L':') {
                    safe = IsLocalDriveLetter(target[0]);
                }
            }
        }
    }

    CloseHandle(hReparse);
    return safe;
}

// Returns true if the file at `path` is safe to read synchronously, and
// populates `outStamp`.
// - Local fixed & removable drives: allowed
// - Network drives (UNC & mapped DRIVE_REMOTE): skipped to prevent UI freezes
// - Cloud-only placeholders (OFFLINE / RECALL_*): skipped
// - Local symlinks / hydrated cloud reparse points: allowed after verifying local target
static bool IsSafeToParse(const std::wstring& path, FileStamp& outStamp)
{
    if (path.length() < 3 || path[1] != L':')
        return false;
    if (!IsLocalDriveLetter(path[0]))
        return false;

    constexpr DWORD kCloudFlags =
        FILE_ATTRIBUTE_OFFLINE |
        FILE_ATTRIBUTE_RECALL_ON_OPEN |
        FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS;

    WIN32_FILE_ATTRIBUTE_DATA fad = {};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fad))
        return false;
    if (fad.dwFileAttributes == INVALID_FILE_ATTRIBUTES) return false;
    if (fad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) return false;
    if (fad.dwFileAttributes & kCloudFlags)              return false;

    if (fad.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) {
        if (!IsReparseTargetSafeToTraverse(path))
            return false;

        HANDLE hTarget = CreateFileW(
            path.c_str(), FILE_READ_ATTRIBUTES,
            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
            nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (hTarget == INVALID_HANDLE_VALUE)
            return false;

        bool ok = false;
        wchar_t finalPath[1024] = {};
        DWORD finalLen = GetFinalPathNameByHandleW(hTarget, finalPath, 1024, FILE_NAME_NORMALIZED);
        bool targetIsLocal = false;
        if (finalLen > 0 && finalLen < 1024) {
            if (_wcsnicmp(finalPath, L"\\\\?\\UNC\\", 8) != 0) {
                const wchar_t* driveStart =
                    (wcsncmp(finalPath, L"\\\\?\\", 4) == 0) ? (finalPath + 4) : finalPath;
                if (driveStart[0] && driveStart[1] == L':')
                    targetIsLocal = IsLocalDriveLetter(driveStart[0]);
            }
        }

        if (targetIsLocal) {
            BY_HANDLE_FILE_INFORMATION bhfi = {};
            if (GetFileInformationByHandle(hTarget, &bhfi) &&
                !(bhfi.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
                !(bhfi.dwFileAttributes & kCloudFlags))
            {
                outStamp.lastWriteTime = bhfi.ftLastWriteTime;
                outStamp.sizeHigh      = bhfi.nFileSizeHigh;
                outStamp.sizeLow       = bhfi.nFileSizeLow;
                outStamp.isSymlink     = true;
                ok = true;
            }
        }
        CloseHandle(hTarget);
        return ok;
    }

    outStamp.lastWriteTime = fad.ftLastWriteTime;
    outStamp.sizeHigh      = fad.nFileSizeHigh;
    outStamp.sizeLow       = fad.nFileSizeLow;
    outStamp.isSymlink     = false;
    return true;
}

// Strips Unicode LTR/RTL directional marks (U+200E, U+200F) that Windows
// appends to formatted date strings.
static std::wstring CleanPropString(LPCWSTR src)
{
    if (!src) return L"";
    std::wstring s(src);
    s.erase(std::remove(s.begin(), s.end(), L'\x200e'), s.end());
    s.erase(std::remove(s.begin(), s.end(), L'\x200f'), s.end());
    return s;
}

// ═══════════════════════════════════════════════════════════════════════════════
// BLOCK 3: STA-safe selection path discovery
// ═══════════════════════════════════════════════════════════════════════════════

// Must ONLY be called on the STA UI thread that owns the IShellBrowser window.
// Uses IShellItem::GetAttributes(SFGAO_FOLDER) to skip folders with zero extra
// filesystem/network I/O before IsSafeToParse runs.
static std::wstring ExtractPathFromBrowser(IShellBrowser* pSB)
{
    if (!pSB) return L"";
    IShellView* pSV = nullptr;
    if (FAILED(pSB->QueryActiveShellView(&pSV)) || !pSV) return L"";

    std::wstring path;
    IFolderView2* pFV2 = nullptr;
    if (SUCCEEDED(pSV->QueryInterface(IID_IFolderView2, (void**)&pFV2)) && pFV2) {
        IShellItemArray* pIA = nullptr;
        if (SUCCEEDED(pFV2->GetSelection(FALSE, &pIA)) && pIA) {
            DWORD cnt = 0;
            if (SUCCEEDED(pIA->GetCount(&cnt)) && cnt == 1) {
                IShellItem* pItem = nullptr;
                if (SUCCEEDED(pIA->GetItemAt(0, &pItem)) && pItem) {
                    SFGAOF attrs = 0;
                    // Real folders have SFGAO_FOLDER without SFGAO_STREAM;
                    // archives like .zip/.cab have both flags and should be kept.
                    bool isRealFolder = SUCCEEDED(pItem->GetAttributes(SFGAO_FOLDER | SFGAO_STREAM, &attrs)) &&
                                        (attrs & SFGAO_FOLDER) != 0 &&
                                        (attrs & SFGAO_STREAM) == 0;
                    if (!isRealFolder) {
                        LPWSTR ps = nullptr;
                        if (SUCCEEDED(pItem->GetDisplayName(SIGDN_FILESYSPATH, &ps)) && ps) {
                            path = ps;
                            CoTaskMemFree(ps);
                        }
                    }
                    pItem->Release();
                }
            }
            pIA->Release();
        }
        pFV2->Release();
    }
    pSV->Release();
    return path;
}

static bool IsSafeExplorerWindowClass(HWND h)
{
    wchar_t cls[64] = {};
    if (GetClassNameW(h, cls, 64) == 0)
        return false;
    return _wcsicmp(cls, L"CabinetWClass") == 0 ||
           _wcsicmp(cls, L"ShellTabWindowClass") == 0;
}

// Cross-thread STA marshaling for selection queries:
// When Hook_PSF runs on a shell worker thread, we NEVER dereference a raw
// IShellBrowser* from the worker thread. Instead, we dispatch a private window
// message via SendMessageTimeoutW + a temporary thread-scoped WH_CALLWNDPROC
// hook so ExtractPathFromBrowser executes strictly on the window's own STA
// thread. WPARAM carries a monotonic sequence ID (never a stack pointer), so
// late delivery after a 50ms timeout is completely harmless.
static UINT               g_msgQuerySelection = 0;
static std::mutex         g_querySerializeMutex;
static std::mutex         g_queryResultMutex;
static std::atomic<DWORD> g_pendingQuerySeq{0};
static DWORD              g_querySeqCounter = 0;
static std::wstring       g_pendingQueryResult;

static LRESULT CALLBACK SelectionQueryHookProc(int nCode, WPARAM wParam, LPARAM lParam)
{
    if (nCode >= 0 && lParam && !g_unloading.load(std::memory_order_acquire)) {
        const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (cwp->message == g_msgQuerySelection && g_msgQuerySelection != 0) {
            ActiveCallGuard guard;
            DWORD activeSeq = g_pendingQuerySeq.load(std::memory_order_acquire);
            if (activeSeq != 0 && (DWORD)cwp->wParam == activeSeq) {
                auto* pSB = reinterpret_cast<IShellBrowser*>(
                    SendMessageW(cwp->hwnd, CWM_GETISHELLBROWSER, 0, 0));
                std::wstring path = ExtractPathFromBrowser(pSB);
                std::lock_guard<std::mutex> lock(g_queryResultMutex);
                if (g_pendingQuerySeq.load(std::memory_order_acquire) == activeSeq)
                    g_pendingQueryResult = std::move(path);
            }
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

static std::wstring QueryPathFromExplorerWindow(HWND h)
{
    if (!h) return L"";
    DWORD pid = 0;
    DWORD tid = GetWindowThreadProcessId(h, &pid);
    if (pid != GetCurrentProcessId() || tid == 0)
        return L"";
    if (!IsSafeExplorerWindowClass(h))
        return L"";

    // Fast path: already on the Explorer window's own STA UI thread.
    if (tid == GetCurrentThreadId()) {
        auto* pSB = reinterpret_cast<IShellBrowser*>(
            SendMessageW(h, CWM_GETISHELLBROWSER, 0, 0));
        return ExtractPathFromBrowser(pSB);
    }

    // Worker thread path: execute CWM_GETISHELLBROWSER + ExtractPathFromBrowser
    // synchronously on `tid` via a temporary thread-scoped WH_CALLWNDPROC hook.
    if (g_msgQuerySelection == 0 || g_unloading.load(std::memory_order_acquire))
        return L"";

    std::unique_lock<std::mutex> serializeLock(g_querySerializeMutex, std::try_to_lock);
    if (!serializeLock.owns_lock() || g_unloading.load(std::memory_order_acquire))
        return L"";

    DWORD seq = ++g_querySeqCounter;
    if (seq == 0) seq = ++g_querySeqCounter;

    {
        std::lock_guard<std::mutex> resLock(g_queryResultMutex);
        g_pendingQueryResult.clear();
    }
    g_pendingQuerySeq.store(seq, std::memory_order_release);

    HHOOK hHook = SetWindowsHookExW(WH_CALLWNDPROC, SelectionQueryHookProc, nullptr, tid);
    if (hHook) {
        DWORD_PTR dummy = 0;
        SendMessageTimeoutW(h, g_msgQuerySelection, (WPARAM)seq, 0,
                            SMTO_ABORTIFHUNG | SMTO_NORMAL, 150, &dummy);
        UnhookWindowsHookEx(hHook);
    }

    g_pendingQuerySeq.store(0, std::memory_order_release);

    std::wstring result;
    {
        std::lock_guard<std::mutex> resLock(g_queryResultMutex);
        result.swap(g_pendingQueryResult);
    }
    return result;
}

// Finds the path of the single selected file in the active/foreground Explorer
// window, checking the visible ShellTabWindowClass child first (Win11 tabs)
// and falling back to the root CabinetWClass (Win10 / single-tab).
static std::wstring GetSelectedFilePath()
{
    HWND hFocus = nullptr;
    GUITHREADINFO gti = {};
    gti.cbSize = sizeof(GUITHREADINFO);
    if (GetGUIThreadInfo(GetCurrentThreadId(), &gti))
        hFocus = gti.hwndFocus ? gti.hwndFocus : gti.hwndActive;
    if (!hFocus)
        hFocus = GetForegroundWindow();
    if (!hFocus) return L"";

    // Strategy 1: if focus is directly inside a visible ShellTabWindowClass, query it first
    for (HWND h = hFocus; h; h = GetParent(h)) {
        wchar_t cls[64] = {};
        if (GetClassNameW(h, cls, 64) > 0 && _wcsicmp(cls, L"ShellTabWindowClass") == 0) {
            if (IsWindowVisible(h)) {
                std::wstring p = QueryPathFromExplorerWindow(h);
                if (!p.empty()) return p;
            }
            break;
        }
    }

    // Strategy 2: visible ShellTabWindowClass child of the active root window
    HWND hRoot = GetAncestor(hFocus, GA_ROOT);
    if (hRoot) {
        HWND hTab = nullptr;
        while ((hTab = FindWindowExW(hRoot, hTab, L"ShellTabWindowClass", nullptr)) != nullptr) {
            if (!IsWindowVisible(hTab))
                continue;
            std::wstring p = QueryPathFromExplorerWindow(hTab);
            if (!p.empty()) return p;
        }
        // Strategy 3: root CabinetWClass itself (Win10 / single-tab)
        std::wstring p = QueryPathFromExplorerWindow(hRoot);
        if (!p.empty()) return p;
    }

    return L"";
}

// ═══════════════════════════════════════════════════════════════════════════════
// BLOCK 4: Metadata suffix builder
// ═══════════════════════════════════════════════════════════════════════════════

static bool IsVideoExtension(const std::wstring& ext)
{
    return ext == L"mp4"  || ext == L"mkv"  || ext == L"webm" || ext == L"avi"  ||
           ext == L"mov"  || ext == L"wmv"  || ext == L"m4v"  || ext == L"flv"  ||
           ext == L"ts"   || ext == L"m2ts" || ext == L"mts"  || ext == L"mpg"  ||
           ext == L"mpeg" || ext == L"3gp"  || ext == L"ogv"  || ext == L"rmvb" ||
           ext == L"vob"  || ext == L"asf"  || ext == L"f4v"  || ext == L"mxf";
}

// Display order (left to right, after native File Size):
//   - Images : File Type | Date Modified | Dimensions
//   - Videos : File Type | Date Modified | Duration | Dimensions | Frame Rate | Total Bitrate
//   - Audio  : File Type | Date Modified | Duration | Bitrate
//   - Others : File Type | Date Modified
static std::wstring BuildMetadataSuffix(const std::wstring& filePath, ULONGLONG fileSize)
{
    IShellItem2* pItem2 = nullptr;
    if (FAILED(SHCreateItemFromParsingName(
            filePath.c_str(), nullptr, IID_PPV_ARGS(&pItem2))) || !pItem2)
        return L"";

    // Extract lowercase filename extension (ignoring dots in parent directory names)
    std::wstring ext;
    size_t slash = filePath.find_last_of(L"\\/");
    size_t dot   = filePath.find_last_of(L'.');
    if (dot != std::wstring::npos && (slash == std::wstring::npos || dot > slash)) {
        ext = filePath.substr(dot + 1);
        std::transform(ext.begin(), ext.end(), ext.begin(), ::towlower);
    }

    auto formatProp = [&](REFPROPERTYKEY pkey) -> std::wstring {
        PROPVARIANT pv;
        PropVariantInit(&pv);
        std::wstring out;
        if (SUCCEEDED(pItem2->GetProperty(pkey, &pv)) && pv.vt != VT_EMPTY) {
            LPWSTR psz = nullptr;
            if (SUCCEEDED(g_origPSF(pkey, pv, PDFF_DEFAULT, &psz)) && psz) {
                out = CleanPropString(psz);
                CoTaskMemFree(psz);
            }
            PropVariantClear(&pv);
        }
        return out;
    };

    bool parsedCustom = false;
    CustomMeta customMeta;
    auto ensureCustomParsed = [&]() {
        if (parsedCustom) return;
        parsedCustom = true;
        if (IsSupportedFallbackExt(ext))
            customMeta = ParseCustomFormatFallback(filePath, ext);
    };

    // 1. Date Modified
    std::wstring dateStr = formatProp(PKEY_DateModified);

    // 2. Duration
    ULONGLONG duration100ns = 0;
    bool hasDuration = SUCCEEDED(pItem2->GetUInt64(PKEY_Media_Duration, &duration100ns))
                       && duration100ns > 0;
    std::wstring durStr = hasDuration ? formatProp(PKEY_Media_Duration) : L"";

    // 3. Dimensions (Image or Video)
    std::wstring dimStr;
    bool hasVideoDims = false;
    {
        LPWSTR pszDim = nullptr;
        if (SUCCEEDED(pItem2->GetString(PKEY_Image_Dimensions, &pszDim)) && pszDim) {
            dimStr = CleanPropString(pszDim);
            CoTaskMemFree(pszDim);
        }
        if (dimStr.empty()) {
            ULONG fw = 0, fh = 0;
            if (SUCCEEDED(pItem2->GetUInt32(PKEY_Video_FrameWidth,  &fw)) && fw > 0 &&
                SUCCEEDED(pItem2->GetUInt32(PKEY_Video_FrameHeight, &fh)) && fh > 0) {
                hasVideoDims = true;
                wchar_t buf[64];
                swprintf_s(buf, L"%u x %u", fw, fh);
                dimStr = buf;
            }
        }
        if (dimStr.empty() && IsSupportedFallbackExt(ext)) {
            ensureCustomParsed();
            if (customMeta.width > 0 && customMeta.height > 0) {
                if (ext == L"mkv" || ext == L"webm")
                    hasVideoDims = true;
                wchar_t buf[64];
                swprintf_s(buf, L"%d x %d", customMeta.width, customMeta.height);
                dimStr = buf;
            }
        }
    }

    auto formatUInt32Prop = [&](REFPROPERTYKEY pkey, ULONG val) -> std::wstring {
        PROPVARIANT pv;
        PropVariantInit(&pv);
        pv.vt    = VT_UI4;
        pv.ulVal = val;
        std::wstring out;
        LPWSTR psz = nullptr;
        if (SUCCEEDED(g_origPSF(pkey, pv, PDFF_DEFAULT, &psz)) && psz) {
            out = CleanPropString(psz);
            CoTaskMemFree(psz);
        }
        return out;
    };

    // 4. Frame Rate
    ULONG fps1000 = 0;
    if (!SUCCEEDED(pItem2->GetUInt32(PKEY_Video_FrameRate, &fps1000)) || !fps1000) {
        if (ext == L"mkv" || ext == L"webm") {
            ensureCustomParsed();
            if (customMeta.fps > 0.0)
                fps1000 = (ULONG)(customMeta.fps * 1000.0 + 0.5);
        }
    }
    std::wstring fpsStr = (fps1000 > 0) ? formatUInt32Prop(PKEY_Video_FrameRate, fps1000) : L"";

    // 5. Video total bitrate & Audio bitrate
    ULONG videoTotalBps = 0;
    ULONG audioBps      = 0;
    pItem2->GetUInt32(PKEY_Video_TotalBitrate,    &videoTotalBps);
    pItem2->GetUInt32(PKEY_Audio_EncodingBitrate, &audioBps);

    bool isVideo = IsVideoExtension(ext) || hasVideoDims || fps1000 > 0 || videoTotalBps > 0;

    std::wstring videoTotalBitrateStr;
    if (videoTotalBps > 0) {
        videoTotalBitrateStr = formatProp(PKEY_Video_TotalBitrate);
    } else if (isVideo && duration100ns >= 10000000ULL && fileSize > 0) {
        double durSec = (double)duration100ns / 10000000.0;
        double bpsD   = ((double)fileSize * 8.0) / durSec;
        if (bpsD >= 1000.0 && bpsD <= (double)UINT32_MAX)
            videoTotalBitrateStr = formatUInt32Prop(PKEY_Video_TotalBitrate, (ULONG)(bpsD + 0.5));
    }
    std::wstring audioBitrateStr = (audioBps > 0) ? formatProp(PKEY_Audio_EncodingBitrate) : L"";

    // 6. File type description
    std::wstring typeStr;
    {
        LPWSTR pszType = nullptr;
        if (SUCCEEDED(pItem2->GetString(PKEY_ItemTypeText, &pszType)) && pszType) {
            typeStr = CleanPropString(pszType);
            CoTaskMemFree(pszType);
        }
        if (typeStr.empty()) {
            SHFILEINFOW sfi = {};
            if (SHGetFileInfoW(filePath.c_str(), FILE_ATTRIBUTE_NORMAL, &sfi, sizeof(sfi),
                               SHGFI_USEFILEATTRIBUTES | SHGFI_TYPENAME) && sfi.szTypeName[0])
                typeStr = CleanPropString(sfi.szTypeName);
        }
    }

    // Assemble final suffix
    std::wstring sfx;
    auto appendField = [&](const std::wstring& val) {
        if (!val.empty()) {
            sfx += kDividerSep;
            sfx += val;
        }
    };

    if (isVideo) {
        appendField(typeStr);
        appendField(dateStr);
        appendField(durStr);
        appendField(dimStr);
        appendField(fpsStr);
        appendField(videoTotalBitrateStr);
    } else if (hasDuration) {
        appendField(typeStr);
        appendField(dateStr);
        appendField(durStr);
        appendField(audioBitrateStr);
    } else {
        appendField(typeStr);
        appendField(dateStr);
        appendField(dimStr);
    }

    pItem2->Release();
    return sfx;
}

// ═══════════════════════════════════════════════════════════════════════════════
// BLOCK 5: PSFormatForDisplayAlloc hook
// ═══════════════════════════════════════════════════════════════════════════════

static bool TryGetPropVarSize(REFPROPVARIANT pv, ULONGLONG& outSize)
{
    switch (pv.vt) {
        case VT_UI8: outSize = pv.uhVal.QuadPart; return true;
        case VT_I8:  if (pv.hVal.QuadPart >= 0) { outSize = (ULONGLONG)pv.hVal.QuadPart; return true; } return false;
        case VT_UI4: outSize = pv.ulVal; return true;
        case VT_I4:  if (pv.lVal >= 0) { outSize = (ULONGLONG)pv.lVal; return true; } return false;
        default:     return false;
    }
}

static void AppendSuffixToDisplayString(PWSTR* ppszDisplay, const std::wstring& suffix)
{
    if (!ppszDisplay || !*ppszDisplay || suffix.empty()) return;
    std::wstring full = std::wstring(*ppszDisplay) + suffix;
    if (auto* s = (PWSTR)CoTaskMemAlloc((full.size() + 1) * sizeof(WCHAR))) {
        wcscpy_s(s, full.size() + 1, full.c_str());
        CoTaskMemFree(*ppszDisplay);
        *ppszDisplay = s;
    }
}

HRESULT WINAPI Hook_PSF(REFPROPERTYKEY key, REFPROPVARIANT propvar,
                        PROPDESC_FORMAT_FLAGS pdff, PWSTR* ppszDisplay)
{
    HRESULT hr = g_origPSF(key, propvar, pdff, ppszDisplay);

    if (g_unloading.load(std::memory_order_acquire)) return hr;
    if (!IsSystemSize(key)) return hr;
    if (FAILED(hr) || !ppszDisplay || !*ppszDisplay) return hr;
    // Status bar never prefixes the property name ("Size: ..."); skip InfoTips.
    if (pdff & PDFF_PREFIXNAME) return hr;

    ActiveCallGuard activeGuard;

    // Stack filter: status bar calls originate in shell32.dll; Details view
    // columns go through explorerframe.dll. Compare cached HMODULE handles
    // directly to avoid per-frame GetModuleFileNameW + string comparisons.
    {
        HMODULE hShell32 = g_hShell32.load(std::memory_order_relaxed);
        if (!hShell32) {
            hShell32 = GetModuleHandleW(L"shell32.dll");
            if (hShell32) g_hShell32.store(hShell32, std::memory_order_relaxed);
        }
        HMODULE hExplorerFrame = g_hExplorerFrame.load(std::memory_order_relaxed);
        if (!hExplorerFrame) {
            hExplorerFrame = GetModuleHandleW(L"explorerframe.dll");
            if (hExplorerFrame) g_hExplorerFrame.store(hExplorerFrame, std::memory_order_relaxed);
        }

        void* frames[8] = {};
        CaptureStackBackTrace(1, 8, frames, nullptr);
        bool isStatusBar = false;
        for (int i = 0; i < 8 && frames[i]; ++i) {
            HMODULE hMod = nullptr;
            if (!GetModuleHandleExW(
                    GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                    GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                    (LPCWSTR)frames[i], &hMod) || !hMod)
                continue;
            if (hExplorerFrame && hMod == hExplorerFrame) return hr;
            if (hShell32 && hMod == hShell32) { isStatusBar = true; break; }
        }
        if (!isStatusBar) return hr;
    }

    // Require a valid numeric System.Size value to cross-check against the file
    ULONGLONG expectedSize = 0;
    if (!TryGetPropVarSize(propvar, expectedSize))
        return hr;

    std::wstring path = GetSelectedFilePath();
    if (path.empty()) return hr;

    FileStamp stamp;
    if (!IsSafeToParse(path, stamp)) return hr;

    // Cross-check exact byte size to guarantee we never attach metadata from
    // a different file or background tab.
    ULONGLONG actualSize = stamp.fileSize();
    if (expectedSize != actualSize && !(stamp.isSymlink && expectedSize == 0))
        return hr;

    // O(1) LRU cache lookup
    uint64_t observedGen = 0;
    std::wstring cached;
    bool cacheHit = false;
    {
        std::lock_guard<std::mutex> lock(g_cacheMutex);
        auto it = g_metaCache.find(path);
        if (it != g_metaCache.end() && it->second->stamp == stamp) {
            cached = it->second->suffix;
            g_lruList.splice(g_lruList.end(), g_lruList, it->second);
            cacheHit = true;
        } else {
            observedGen = g_cacheGen;
        }
    }
    if (cacheHit) {
        AppendSuffixToDisplayString(ppszDisplay, cached);
        return hr;
    }

    if (g_unloading.load(std::memory_order_acquire))
        return hr;

    std::wstring suffix = BuildMetadataSuffix(path, actualSize);
    if (suffix.empty()) return hr; // Never cache transient empty results

    {
        std::lock_guard<std::mutex> lock(g_cacheMutex);
        auto it = g_metaCache.find(path);
        if (it == g_metaCache.end()) {
            if (g_metaCache.size() >= kMaxCacheSize && !g_lruList.empty()) {
                g_metaCache.erase(g_lruList.front().path);
                g_lruList.pop_front();
            }
            g_lruList.push_back(CacheItem{ path, stamp, suffix, ++g_cacheGen });
            auto lit = std::prev(g_lruList.end());
            g_metaCache.emplace(lit->path, lit);
        } else if (it->second->seq <= observedGen) {
            it->second->stamp  = stamp;
            it->second->suffix = suffix;
            it->second->seq    = ++g_cacheGen;
            g_lruList.splice(g_lruList.end(), g_lruList, it->second);
        }
    }

    AppendSuffixToDisplayString(ppszDisplay, suffix);
    return hr;
}

// ═══════════════════════════════════════════════════════════════════════════════
// BLOCK 6: Native divider renderer & progressive narrow-window layout hooks
// ═══════════════════════════════════════════════════════════════════════════════

static thread_local bool g_inDividerDraw = false;
static thread_local int  g_layoutAvailW  = 0;

#ifdef ENABLE_DUI_X64_HOOK
// Per-UI-thread 16-slot ring of known PropertyField* parents of our
// MetadataLabel elements (DirectUI elements live strictly on one UI thread,
// so this avoids any cross-thread lock while supporting multiple tabs/windows).
static constexpr size_t kMaxTrackedParents = 16;
static thread_local void*  g_trackedParents[kMaxTrackedParents] = {};
static thread_local size_t g_trackedParentIdx = 0;

static void TrackMetadataParent(void* pParent)
{
    if (!pParent) return;
    for (void* p : g_trackedParents) {
        if (p == pParent) return;
    }
    g_trackedParents[g_trackedParentIdx % kMaxTrackedParents] = pParent;
    ++g_trackedParentIdx;
}

static bool IsTrackedMetadataParent(void* pElem)
{
    if (!pElem) return false;
    for (void* p : g_trackedParents) {
        if (p == pElem) return true;
    }
    return false;
}
#endif

static bool HasDividerSentinel(LPCWSTR text, int cchText, size_t& outLen)
{
    if (!text) return false;
    outLen = (cchText < 0) ? wcslen(text) : (size_t)cchText;
    return outLen >= kDividerSentinelLen &&
           std::wstring_view(text, outLen).find(kDividerSentinel) != std::wstring_view::npos;
}

static void ExtractDividerPositions(
    LPCWSTR text, size_t len,
    std::wstring& outCleanText,
    std::vector<size_t>& outPositions)
{
    std::wstring_view sv(text, len);
    outCleanText.reserve(len);
    size_t pos = 0;
    while (pos < sv.size()) {
        size_t found = sv.find(kDividerSentinel, pos);
        if (found == std::wstring_view::npos) {
            outCleanText.append(sv.data() + pos, sv.size() - pos);
            break;
        }
        outCleanText.append(sv.data() + pos, found - pos);
        outPositions.push_back(outCleanText.size());
        pos = found + kDividerSentinelLen;
    }
}

static int GetWindowDpi(HWND hwnd, HDC hdc)
{
    if (hwnd && g_pfnGetDpiForWindow) {
        UINT d = g_pfnGetDpiForWindow(hwnd);
        if (d > 0) return (int)d;
    }
    if (hdc) {
        int d = GetDeviceCaps(hdc, LOGPIXELSX);
        if (d > 0) return d;
    }
    if (hwnd) {
        if (HDC hScreen = GetDC(hwnd)) {
            int d = GetDeviceCaps(hScreen, LOGPIXELSX);
            ReleaseDC(hwnd, hScreen);
            if (d > 0) return d;
        }
    }
    return 96;
}

static BOOL CALLBACK FindThreadCabinetProc(HWND hwnd, LPARAM lParam)
{
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd))
        return TRUE;
    wchar_t cls[32] = {};
    if (GetClassNameW(hwnd, cls, 32) > 0 && _wcsicmp(cls, L"CabinetWClass") == 0) {
        *reinterpret_cast<HWND*>(lParam) = hwnd;
        return FALSE;
    }
    return TRUE;
}

// Returns the usable pixel width for the selected-item metadata field inside
// the current Explorer window's status bar, or 0 if unavailable.
static int GetExplorerStatusBarAvailWidth(HDC hdc)
{
    HWND hRoot = nullptr;
    if (hdc) {
        if (HWND hDc = WindowFromDC(hdc))
            hRoot = GetAncestor(hDc, GA_ROOT);
    }
    if (!hRoot) {
        GUITHREADINFO gti = {};
        gti.cbSize = sizeof(GUITHREADINFO);
        if (GetGUIThreadInfo(GetCurrentThreadId(), &gti)) {
            HWND hAct = gti.hwndActive ? gti.hwndActive : gti.hwndFocus;
            if (hAct) hRoot = GetAncestor(hAct, GA_ROOT);
        }
    }
    if (!hRoot) {
        // Prefer the CabinetWClass owned by the current UI thread (handles
        // resizing a non-foreground Explorer window accurately).
        EnumThreadWindows(GetCurrentThreadId(), FindThreadCabinetProc,
                          reinterpret_cast<LPARAM>(&hRoot));
    }
    if (!hRoot) {
        if (HWND hFg = GetForegroundWindow())
            hRoot = GetAncestor(hFg, GA_ROOT);
    }
    if (!hRoot) return 0;

    DWORD pid = 0;
    GetWindowThreadProcessId(hRoot, &pid);
    if (pid != GetCurrentProcessId()) return 0;

    wchar_t cls[64] = {};
    GetClassNameW(hRoot, cls, 64);
    if (_wcsicmp(cls, L"CabinetWClass") != 0) return 0;

    RECT rc = {};
    if (!GetClientRect(hRoot, &rc)) return 0;
    int winW = rc.right - rc.left;

    int dpi = GetWindowDpi(hRoot, hdc);
    // Reserve horizontal space for sibling status-bar controls:
    // left "N items" + divider (~95rp), right ViewButtonsGroup + margins (~80rp).
    int reserve = MulDiv(175, dpi, 96);
    int avail = winW - reserve;
    return (avail > 0) ? avail : 1;
}

static int GetEffectiveAvailWidth(HDC hdc)
{
    if (g_layoutAvailW > 0) return g_layoutAvailW;
    return GetExplorerStatusBarAvailWidth(hdc);
}

static int MeasureCleanPrefixWidth(
    HDC hdc,
    const std::wstring& cleanText,
    size_t count,
    UINT format,
    HTHEME hTheme,
    int iPartId,
    int iStateId)
{
    if (count == 0) return 0;
    RECT rc = {};
    UINT calcFlags = (format & ~(DT_CENTER | DT_RIGHT | DT_VCENTER | DT_BOTTOM |
                                 DT_END_ELLIPSIS | DT_PATH_ELLIPSIS | DT_WORD_ELLIPSIS |
                                 DT_MODIFYSTRING)) | DT_CALCRECT | DT_SINGLELINE;
    if (hTheme && g_origGetThemeTextExtent) {
        if (SUCCEEDED(g_origGetThemeTextExtent(
                hTheme, hdc, iPartId, iStateId,
                cleanText.c_str(), (int)count, calcFlags, nullptr, &rc))) {
            return rc.right - rc.left;
        }
    }
    if (g_origDrawTextW) {
        g_origDrawTextW(hdc, cleanText.c_str(), (int)count, &rc, calcFlags);
        return rc.right - rc.left;
    }
    SIZE sz = {};
    if (g_origGetTextExtentPoint32W) {
        if (g_origGetTextExtentPoint32W(hdc, cleanText.c_str(), (int)count, &sz))
            return sz.cx;
    } else if (GetTextExtentPoint32W(hdc, cleanText.c_str(), (int)count, &sz)) {
        return sz.cx;
    }
    return 0;
}

// Progressively drops rightmost metadata segments until the remaining string
// fits within maxWidth, always preserving segment 0 (native file size).
static void TrimSegmentsToWidth(
    HDC hdc,
    std::wstring& cleanText,
    std::vector<size_t>& positions,
    int maxWidth,
    UINT format,
    HTHEME hTheme,
    int iPartId,
    int iStateId)
{
    if (maxWidth <= 0 || positions.empty()) return;

    size_t keepDivs = positions.size();
    size_t cutLen   = cleanText.size();

    while (keepDivs > 0) {
        int w = MeasureCleanPrefixWidth(hdc, cleanText, cutLen, format, hTheme, iPartId, iStateId);
        if (w <= maxWidth) break;
        --keepDivs;
        size_t sepCenter = positions[keepDivs];
        cutLen = (sepCenter >= kDividerPadChars) ? (sepCenter - kDividerPadChars) : 0;
    }

    if (keepDivs < positions.size()) {
        cleanText.resize(cutLen);
        positions.resize(keepDivs);
    }
}

static void PaintNativeDividers(
    HDC hdc,
    const std::wstring& cleanText,
    const std::vector<size_t>& positions,
    const RECT* lprc,
    UINT format,
    HTHEME hTheme,
    int iPartId,
    int iStateId)
{
    if (!hdc || !lprc || positions.empty()) return;
    if (lprc->right <= lprc->left || lprc->bottom <= lprc->top) return;

    auto measurePrefix = [&](size_t count) -> int {
        return MeasureCleanPrefixWidth(hdc, cleanText, count, format, hTheme, iPartId, iStateId);
    };

    int totalW = measurePrefix(cleanText.size());

    int baseX = lprc->left;
    if (format & DT_CENTER)
        baseX = lprc->left + ((lprc->right - lprc->left) - totalW) / 2;
    else if (format & DT_RIGHT)
        baseX = lprc->right - totalW;

    HWND hwnd = WindowFromDC(hdc);
    HWND hRoot = hwnd ? GetAncestor(hwnd, GA_ROOT) : nullptr;
    int dpi = GetWindowDpi(hRoot ? hRoot : hwnd, hdc);
    int divH = MulDiv(13, dpi, 96);
    if (divH < 8) divH = 8;

    int midY = (lprc->top + lprc->bottom) / 2;
    int topY = midY - divH / 2;
    int botY = topY + divH;
    if (topY < lprc->top)    topY = lprc->top;
    if (botY > lprc->bottom) botY = lprc->bottom;
    if (botY <= topY) return;

    bool truncated = (totalW > (lprc->right - lprc->left)) &&
                     (format & (DT_END_ELLIPSIS | DT_PATH_ELLIPSIS | DT_WORD_ELLIPSIS));
    int maxDivX = truncated ? (lprc->right - 14) : (lprc->right - 1);

    // Render via Windows' exact native visual style: dtb(ShellStatusBarSeparator, 1, 0).
    if (g_pfnOpenThemeData && g_pfnCloseThemeData && g_pfnDrawThemeBackground) {
        HTHEME hSepTheme = g_pfnOpenThemeData(hwnd, L"ShellStatusBarSeparator");
        if (!hSepTheme && hwnd)
            hSepTheme = g_pfnOpenThemeData(nullptr, L"ShellStatusBarSeparator");
        if (hSepTheme) {
            int lineW = 1;
            if (g_pfnGetThemePartSize) {
                SIZE partSz = {};
                if (SUCCEEDED(g_pfnGetThemePartSize(hSepTheme, hdc, 1, 0, nullptr, TS_TRUE, &partSz)) &&
                    partSz.cx > 0) {
                    lineW = partSz.cx;
                }
            }
            for (size_t pos : positions) {
                int divX = baseX + measurePrefix(pos);
                if (divX >= lprc->left && divX + lineW <= maxDivX + 1) {
                    RECT rcLine = { divX, topY, divX + lineW, botY };
                    g_pfnDrawThemeBackground(hSepTheme, hdc, 1, 0, &rcLine, nullptr);
                }
            }
            g_pfnCloseThemeData(hSepTheme);
            return;
        }
    }

    // Fallback for Classic / unthemed / High-Contrast mode: clean 1px system hairline.
    HBRUSH hBrush = CreateSolidBrush(GetSysColor(COLOR_GRAYTEXT));
    if (!hBrush) return;
    for (size_t pos : positions) {
        int divX = baseX + measurePrefix(pos);
        if (divX >= lprc->left && divX < maxDivX) {
            RECT rcLine = { divX, topY, divX + 1, botY };
            FillRect(hdc, &rcLine, hBrush);
        }
    }
    DeleteObject(hBrush);
}

static int ComputeTrimLimit(HDC hdc, const RECT* lprc, bool isCalc)
{
    int availW = GetEffectiveAvailWidth(hdc);
    if (isCalc) return availW;
    int maxW = (lprc && lprc->right > lprc->left) ? ((lprc->right - lprc->left) + 2) : 0;
    if (availW > 0 && (maxW <= 0 || availW < maxW))
        maxW = availW;
    return maxW;
}

int WINAPI Hook_DrawTextW(HDC hdc, LPCWSTR lpchText, int cchText, LPRECT lprc, UINT format)
{
    size_t len = 0;
    if (g_inDividerDraw ||
        g_unloading.load(std::memory_order_acquire) ||
        !HasDividerSentinel(lpchText, cchText, len)) {
        return g_origDrawTextW(hdc, lpchText, cchText, lprc, format);
    }

    ActiveCallGuard activeGuard;
    ValueScopeGuard<bool> drawGuard(g_inDividerDraw, true);

    std::wstring cleanText;
    std::vector<size_t> positions;
    ExtractDividerPositions(lpchText, len, cleanText, positions);

    bool isCalc = (format & DT_CALCRECT) != 0;
    int maxW = ComputeTrimLimit(hdc, lprc, isCalc);
    if (maxW > 0)
        TrimSegmentsToWidth(hdc, cleanText, positions, maxW, format, nullptr, 0, 0);

    int ret = (!isCalc && (format & DT_MODIFYSTRING))
        ? g_origDrawTextW(hdc, lpchText, cchText, lprc, format)
        : g_origDrawTextW(hdc, cleanText.c_str(), (int)cleanText.size(), lprc, format);
    if (!isCalc && ret != 0)
        PaintNativeDividers(hdc, cleanText, positions, lprc, format, nullptr, 0, 0);
    return ret;
}

BOOL WINAPI Hook_GetTextExtentPoint32W(HDC hdc, LPCWSTR lpString, int c, LPSIZE psizl)
{
    size_t len = 0;
    if (g_inDividerDraw ||
        g_unloading.load(std::memory_order_acquire) ||
        !HasDividerSentinel(lpString, c, len)) {
        return g_origGetTextExtentPoint32W(hdc, lpString, c, psizl);
    }

    ActiveCallGuard activeGuard;
    ValueScopeGuard<bool> drawGuard(g_inDividerDraw, true);

    std::wstring cleanText;
    std::vector<size_t> positions;
    ExtractDividerPositions(lpString, len, cleanText, positions);

    int availW = GetEffectiveAvailWidth(hdc);
    if (availW > 0)
        TrimSegmentsToWidth(hdc, cleanText, positions, availW, DT_SINGLELINE, nullptr, 0, 0);

    return g_origGetTextExtentPoint32W(hdc, cleanText.c_str(), (int)cleanText.size(), psizl);
}

HRESULT WINAPI Hook_GetThemeTextExtent(
    HTHEME hTheme, HDC hdc, int iPartId, int iStateId,
    LPCWSTR pszText, int cchCharCount, DWORD dwTextFlags,
    LPCRECT pBoundingRect, LPRECT pExtentRect)
{
    size_t len = 0;
    if (g_inDividerDraw ||
        g_unloading.load(std::memory_order_acquire) ||
        !HasDividerSentinel(pszText, cchCharCount, len)) {
        return g_origGetThemeTextExtent(hTheme, hdc, iPartId, iStateId,
                                        pszText, cchCharCount, dwTextFlags,
                                        pBoundingRect, pExtentRect);
    }

    ActiveCallGuard activeGuard;
    ValueScopeGuard<bool> drawGuard(g_inDividerDraw, true);

    std::wstring cleanText;
    std::vector<size_t> positions;
    ExtractDividerPositions(pszText, len, cleanText, positions);

    int availW = GetEffectiveAvailWidth(hdc);
    if (availW > 0)
        TrimSegmentsToWidth(hdc, cleanText, positions, availW, dwTextFlags, hTheme, iPartId, iStateId);

    return g_origGetThemeTextExtent(hTheme, hdc, iPartId, iStateId,
                                    cleanText.c_str(), (int)cleanText.size(), dwTextFlags,
                                    pBoundingRect, pExtentRect);
}

HRESULT WINAPI Hook_DrawThemeTextEx(
    HTHEME hTheme, HDC hdc, int iPartId, int iStateId,
    LPCWSTR pszText, int cchText, DWORD dwTextFlags,
    LPRECT pRect, const DTTOPTS* pOptions)
{
    size_t len = 0;
    if (g_inDividerDraw ||
        g_unloading.load(std::memory_order_acquire) ||
        !HasDividerSentinel(pszText, cchText, len)) {
        return g_origDrawThemeTextEx(hTheme, hdc, iPartId, iStateId,
                                     pszText, cchText, dwTextFlags, pRect, pOptions);
    }

    ActiveCallGuard activeGuard;
    ValueScopeGuard<bool> drawGuard(g_inDividerDraw, true);

    std::wstring cleanText;
    std::vector<size_t> positions;
    ExtractDividerPositions(pszText, len, cleanText, positions);

    bool isCalc = (dwTextFlags & DT_CALCRECT) != 0 ||
                  (pOptions && (pOptions->dwFlags & DTT_CALCRECT) != 0);
    int maxW = ComputeTrimLimit(hdc, pRect, isCalc);
    if (maxW > 0)
        TrimSegmentsToWidth(hdc, cleanText, positions, maxW, dwTextFlags, hTheme, iPartId, iStateId);

    HRESULT hr = (!isCalc && (dwTextFlags & DT_MODIFYSTRING))
        ? g_origDrawThemeTextEx(hTheme, hdc, iPartId, iStateId,
                                pszText, cchText, dwTextFlags, pRect, pOptions)
        : g_origDrawThemeTextEx(hTheme, hdc, iPartId, iStateId,
                                cleanText.c_str(), (int)cleanText.size(),
                                dwTextFlags, pRect, pOptions);
    if (!isCalc && SUCCEEDED(hr)) {
        PaintNativeDividers(hdc, cleanText, positions, pRect, dwTextFlags,
                            hTheme, iPartId, iStateId);
    }
    return hr;
}

#ifdef ENABLE_DUI_X64_HOOK
SIZE* __fastcall Hook_DuiUpdateDesiredSize(
    void* pElem, SIZE* outSize, int cxConstraint, int cyConstraint, void* psrf)
{
    if (pElem && g_pfnDuiInvalidateCachedDS && !g_unloading.load(std::memory_order_acquire)) {
        // 1. Re-measure tracked PropertyField parents/grandparents on resize.
        if (IsTrackedMetadataParent(pElem)) {
            g_pfnDuiInvalidateCachedDS(pElem);
            return g_origDuiUpdateDesiredSize(pElem, outSize, cxConstraint, cyConstraint, psrf);
        }

        // 2. If this element's content contains our sentinel, invalidate its
        //    cached desired size and pass the live available width down.
        if (g_pfnDuiGetContentString) {
            void* pVal = nullptr;
            PCWSTR content = g_pfnDuiGetContentString(pElem, &pVal);
            bool isOurs = (content && wcsstr(content, kDividerSentinel) != nullptr);
            if (pVal && g_pfnDuiValueRelease)
                g_pfnDuiValueRelease(pVal);

            if (isOurs) {
                ActiveCallGuard activeGuard;
                if (g_pfnDuiGetParent) {
                    if (void* pParent = g_pfnDuiGetParent(pElem)) {
                        TrackMetadataParent(pParent);
                        if (void* pGrandParent = g_pfnDuiGetParent(pParent))
                            TrackMetadataParent(pGrandParent);
                    }
                }
                g_pfnDuiInvalidateCachedDS(pElem);

                int availW = GetExplorerStatusBarAvailWidth(nullptr);
                if (cxConstraint > 0 && cxConstraint < 10000) {
                    if (availW <= 0 || cxConstraint < availW)
                        availW = cxConstraint;
                }
                ValueScopeGuard<int> availGuard(g_layoutAvailW, availW);
                return g_origDuiUpdateDesiredSize(pElem, outSize, cxConstraint, cyConstraint, psrf);
            }
        }
    }

    return g_origDuiUpdateDesiredSize(pElem, outSize, cxConstraint, cyConstraint, psrf);
}
#endif

// ═══════════════════════════════════════════════════════════════════════════════
// BLOCK 7: Mod lifecycle
// ═══════════════════════════════════════════════════════════════════════════════

BOOL Wh_ModInit()
{
    Wh_Log(L"Wh_ModInit: starting");

    g_msgQuerySelection = RegisterWindowMessageW(L"WhExplorerStatusBarFileInfo_QuerySel");
    g_hShell32.store(GetModuleHandleW(L"shell32.dll"), std::memory_order_relaxed);
    g_hExplorerFrame.store(GetModuleHandleW(L"explorerframe.dll"), std::memory_order_relaxed);

    if (!WindhawkUtils::SetFunctionHook(PSFormatForDisplayAlloc, Hook_PSF, &g_origPSF)) {
        Wh_Log(L"Wh_ModInit: FAILED — could not hook PSFormatForDisplayAlloc");
        return FALSE;
    }

    if (HMODULE hUser32 = GetModuleHandleW(L"user32.dll")) {
        g_pfnGetDpiForWindow =
            reinterpret_cast<GetDpiForWindow_t>(GetProcAddress(hUser32, "GetDpiForWindow"));
    }
    WindhawkUtils::SetFunctionHook(DrawTextW, Hook_DrawTextW, &g_origDrawTextW);
    WindhawkUtils::SetFunctionHook(GetTextExtentPoint32W, Hook_GetTextExtentPoint32W, &g_origGetTextExtentPoint32W);

    if (HMODULE hUxTheme = LoadModuleTracked(L"uxtheme.dll")) {
        g_pfnOpenThemeData =
            reinterpret_cast<decltype(g_pfnOpenThemeData)>(GetProcAddress(hUxTheme, "OpenThemeData"));
        g_pfnCloseThemeData =
            reinterpret_cast<decltype(g_pfnCloseThemeData)>(GetProcAddress(hUxTheme, "CloseThemeData"));
        g_pfnDrawThemeBackground =
            reinterpret_cast<decltype(g_pfnDrawThemeBackground)>(GetProcAddress(hUxTheme, "DrawThemeBackground"));
        g_pfnGetThemePartSize =
            reinterpret_cast<decltype(g_pfnGetThemePartSize)>(GetProcAddress(hUxTheme, "GetThemePartSize"));
        if (auto pfnGTE = reinterpret_cast<decltype(g_origGetThemeTextExtent)>(
                GetProcAddress(hUxTheme, "GetThemeTextExtent"))) {
            WindhawkUtils::SetFunctionHook(pfnGTE, Hook_GetThemeTextExtent, &g_origGetThemeTextExtent);
        }
        if (auto pfnDTT = reinterpret_cast<decltype(g_origDrawThemeTextEx)>(
                GetProcAddress(hUxTheme, "DrawThemeTextEx"))) {
            WindhawkUtils::SetFunctionHook(pfnDTT, Hook_DrawThemeTextEx, &g_origDrawThemeTextEx);
        }
    }

#ifdef ENABLE_DUI_X64_HOOK
    if (HMODULE hDui = LoadModuleTracked(L"dui70.dll")) {
        g_pfnDuiGetContentString = reinterpret_cast<DUI_GetContentString_t>(
            GetProcAddress(hDui, "?GetContentString@Element@DirectUI@@QEAAPEBGPEAPEAVValue@2@@Z"));
        g_pfnDuiValueRelease = reinterpret_cast<DUI_ValueRelease_t>(
            GetProcAddress(hDui, "?Release@Value@DirectUI@@QEAAXXZ"));
        g_pfnDuiInvalidateCachedDS = reinterpret_cast<DUI_InvalidateCachedDS_t>(
            GetProcAddress(hDui, "?_InvalidateCachedDSConstraints@Element@DirectUI@@KAXPEAV12@@Z"));
        g_pfnDuiGetParent = reinterpret_cast<DUI_GetParent_t>(
            GetProcAddress(hDui, "?GetParent@Element@DirectUI@@QEAAPEAV12@XZ"));
        if (auto pfnUDS = reinterpret_cast<DUI_UpdateDesiredSize_t>(
                GetProcAddress(hDui, "?_UpdateDesiredSize@Element@DirectUI@@QEAA?AUtagSIZE@@HHPEAVSurface@2@@Z"))) {
            WindhawkUtils::SetFunctionHook(pfnUDS, Hook_DuiUpdateDesiredSize, &g_origDuiUpdateDesiredSize);
        }
    }
#endif

    Wh_Log(L"Wh_ModInit: hooks set — OK");
    return TRUE;
}

void Wh_ModBeforeUninit()
{
    g_unloading.store(true, std::memory_order_release);
}

void Wh_ModUninit()
{
    Wh_Log(L"Wh_ModUninit: unloading");
    g_unloading.store(true, std::memory_order_release);

    // Wait briefly for any in-flight hook calls to finish before tearing down state.
    for (int i = 0; i < 200 && g_activeCalls.load(std::memory_order_acquire) > 0; ++i)
        Sleep(10);

    {
        std::lock_guard<std::mutex> lock(g_cacheMutex);
        g_metaCache.clear();
        g_lruList.clear();
    }

    {
        std::lock_guard<std::mutex> lock(g_queryResultMutex);
        g_pendingQueryResult.clear();
    }

    for (size_t i = 0; i < g_loadedModuleCount; ++i) {
        if (g_loadedModules[i]) {
            FreeLibrary(g_loadedModules[i]);
            g_loadedModules[i] = nullptr;
        }
    }
    g_loadedModuleCount = 0;
}

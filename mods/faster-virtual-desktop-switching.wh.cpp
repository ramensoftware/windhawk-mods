// ==WindhawkMod==
// @id              faster-virtual-desktop-switching
// @name            Faster Virtual Desktop Switching
// @description     Makes virtual desktop switches, especially touchpad swipes, start faster
// @version         1.6.0
// @author          meteoni
// @github          https://github.com/Meteoni
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -luser32 -lshell32 -lgdi32 -ladvapi32 -luuid -lruntimeobject -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Faster Virtual Desktop Switching

Makes virtual desktop switches start faster, especially four-finger touchpad
swipes. The animation looks the same as without the mod.

- Wallpapers of nearby desktops are prepared in the background, so a switch
  doesn't wait for Windows to load them.
- A swipe reuses a window kept ready instead of creating a new one, and
  Windows' search for the desktop window is shortened.
- The next desktop's wallpaper is scaled up by the GPU instead of the CPU.
- Windows is asked for a short performance boost when a switch starts.

Together, a swipe's first frame comes about 10 ms sooner on a typical laptop.

Tested on Windows 11, version 24H2. On other versions, and after Windows
updates, any part whose Windows code differs from what the mod expects turns
itself off, and Windows behaves as usual.

If swipes ever look wrong, turn off **Faster swipe start** in the settings.
Only wallpapers on local drives are prepared ahead.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- fasterSwipeStart: true
  $name: Faster swipe start
  $description: Reuse a ready window, shorten the desktop window search and scale the wallpaper on the GPU when a swipe starts. Turn off if swipes look wrong.
- neighborsEachDirection: 2
  $name: Desktops to prepare on each side
  $description: Half your desktop count or more prepares all of them. 0 prepares none ahead.
- maximumThumbnailSize: 1024
  $name: Wallpaper image size (px)
  $description: Largest size of the wallpaper images shown during a switch (64-1024). 0 uses full size, which is sharper but needs more memory.
- cacheMemoryMb: 64
  $name: Memory for wallpaper images (MiB)
  $description: 16-1024. At full size, each image can take 20-40 MiB.
*/
// ==/WindhawkModSettings==

#define NOMINMAX
#include <windows.h>
#include <dwmapi.h>
#include <objbase.h>
#include <roapi.h>
#include <shobjidl.h>
#include <thumbcache.h>
#include <winstring.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <memory>
#include <regex>
#include <string>
#include <vector>

namespace {

using ThumbnailCacheGetThumbnail = HRESULT(STDMETHODCALLTYPE*)(
    IThumbnailCache*, IShellItem*, UINT, WTS_FLAGS, ISharedBitmap**,
    WTS_CACHEFLAGS*, WTS_THUMBNAILID*);

ThumbnailCacheGetThumbnail g_getThumbnailOriginal = nullptr;
HMODULE g_twinuiPcShell = nullptr;
HMODULE g_twinui = nullptr;  // GPU wallpaper scaling only
HMODULE g_thumbnailCacheServer = nullptr;
uintptr_t g_targetFunctionStart = 0;
uintptr_t g_targetFunctionEnd = 0;
std::atomic<bool> g_stopping{false}, g_suspended{false}, g_workerReady{false};
// 0 disables the size limit or neighbor prefetching.
std::atomic<UINT> g_maximumThumbnailSize{1024};
std::atomic<int> g_neighbors{2};
// The swipe-start changes: ready window, desktop window search, GPU scaling.
std::atomic<bool> g_fasterSwipeStart{true};
// Background extraction starts only this long after the last transition
// request or desktop change. This absorbs the burst of registry writes and
// hook calls of one switch, so the plan reflects the new desktop, and keeps
// prefetching from competing with the switch's own extraction.
constexpr ULONGLONG kQuietMs = 100;
std::atomic<ULONGLONG> g_sequence{0}, g_epoch{0}, g_lastActivity{0};
HANDLE g_stopEvent = nullptr, g_workEvent = nullptr, g_worker = nullptr;
SRWLOCK g_cacheLock = SRWLOCK_INIT, g_queueLock = SRWLOCK_INIT;

constexpr size_t kCacheEntries = 64;
// Image bytes plus each entry's ready copy.
std::atomic<size_t> g_cacheLimitBytes{64u * 1024 * 1024};
// A swipe is in progress from gesture start until its end animation's cleanup.
// Background work also waits for this, bounded by a timeout in case no
// cleanup arrives.
constexpr ULONGLONG kTransitionTimeoutMs = 3000;
std::atomic<bool> g_transitionActive{false};
std::atomic<ULONGLONG> g_transitionStart{0};
// Windows cleans up any previous gesture at the start of a new one; that
// call must not end the transition that is beginning.
std::atomic<DWORD> g_initializingThread{0};
// Startup warm-up waits this long after the worker starts.
constexpr ULONGLONG kStartupDelayMs = 2000;
std::atomic<ULONGLONG> g_workerStartTick{0};
// Set when a cache entry needs a new ready copy.
std::atomic<bool> g_spareRefill{false};
// Size and flags of real requests, remembered across restarts.
constexpr wchar_t kVariantsValueName[] = L"requestVariants";
constexpr wchar_t kDesktopRoot[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\VirtualDesktops";

struct FileStamp {
    DWORD sizeHigh{}, sizeLow{};
    FILETIME modified{};
    bool operator==(const FileStamp& other) const {
        return sizeHigh == other.sizeHigh && sizeLow == other.sizeLow &&
            modified.dwHighDateTime == other.modified.dwHighDateTime &&
            modified.dwLowDateTime == other.modified.dwLowDateTime;
    }
};

struct Request {
    std::wstring path;
    UINT size{};
    WTS_FLAGS flags{};
};

// This state belongs to the worker and never retains Shell objects.
struct DesktopHistory {
    std::vector<GUID> order;
    GUID current{};
    int direction{};
};

struct CachedBitmap {
    Request request;
    FileStamp stamp;
    HBITMAP bitmap{};
    WTS_ALPHATYPE alpha{};
    WTS_CACHEFLAGS outFlags{};
    WTS_THUMBNAILID thumbnailId{};
    size_t bytes{};  // image, plus its ready copy when one is reserved
    ULONGLONG epoch{};
    std::atomic<ULONGLONG> lastUsed{0};
    // Set when the budget had room for a ready copy. Large images skip it and
    // copy on each hit instead, so they still fit in half the budget.
    bool keepsSpare{};
    // A ready, independent copy that the next hit hands to Windows. Taken and
    // replaced atomically; any thread may own it once exchanged out.
    std::atomic<HBITMAP> spare{nullptr};
    ~CachedBitmap() {
        if (bitmap) DeleteObject(bitmap);
        if (HBITMAP ready = spare.exchange(nullptr)) DeleteObject(ready);
    }
};

struct RequestVariant {
    UINT size{};
    WTS_FLAGS flags{};
};

std::array<std::shared_ptr<CachedBitmap>, kCacheEntries> g_cache;
std::array<Request, 8> g_recentRequests;
size_t g_recentCount = 0, g_cacheBytes = 0;

// Images too large for the cache budget, by request and file version, so the
// worker does not extract them again after every switch. Guarded by
// g_cacheLock; cleared with the cache, so a new limit retries them.
struct TooLarge {
    Request request;
    FileStamp stamp;
};
constexpr size_t kTooLargeEntries = 16;
std::array<TooLarge, kTooLargeEntries> g_tooLarge;  // ring; empty path = unused
size_t g_tooLargeNext = 0;
// Guarded by g_queueLock. Used to plan work before any real request is seen.
std::vector<RequestVariant> g_persistedVariants;

// Hidden window filter. Windows' transition background walks every top-level
// window; its callback reads a window property (a system call) before it
// checks visibility, so hidden windows are rejected only after that read.
using EnumWindowsFunction = BOOL(WINAPI*)(WNDENUMPROC, LPARAM);
EnumWindowsFunction g_enumWindowsOriginal = nullptr;
uintptr_t g_backgroundFunctionStart = 0;
uintptr_t g_backgroundFunctionEnd = 0;

// Desktop window search. The walk looks for windows carrying this property;
// in practice only Explorer's own desktop window (Progman) has it. A full scan
// remembers them, and later walks visit only those while they keep it.
constexpr wchar_t kDesktopWindowProperty[] = L"DesktopWindow";
constexpr ULONGLONG kDesktopWindowRescanMs = 30000;
// Set at load when Windows' walk checks out; both the filter and the shortcut
// rely on it.
bool g_desktopShortcutSupported = false;
SRWLOCK g_desktopWindowsLock = SRWLOCK_INIT;
std::array<HWND, 8> g_desktopWindows{};
size_t g_desktopWindowCount = 0;  // 0 = unknown; the full walk is used
std::atomic<ULONGLONG> g_desktopWindowsScanned{0};

// The ready swipe window itself is further below.
void CloseFreeReadyWindows();

// GPU wallpaper scaling. Windows' wallpaper helper creates a surface the size
// of the screen and stretches the cached image onto it with GDI. Its thumbnail
// scales content to its rectangle, so a surface at the image's own size shows
// the same picture, scaled by the GPU. The state is used only by the thread
// that is inside the helper; g_paintThread names it (0 = none).
bool g_gpuWallpaperScalingSupported = false;  // set at load when the checks pass
// Set once a helper call was seen drawing as expected: one surface and one
// draw of the whole image. Until then nothing is changed.
std::atomic<bool> g_wallpaperDrawChecked{false};
std::atomic<DWORD> g_paintThread{0};
struct WallpaperPaint {
    bool allowed{};
    SIZE bitmap{};      // the image Windows got for this call
    int surfaces{};     // surfaces the helper asked for
    int draws{};        // StretchBlt calls
    bool wholeImage{};  // a draw took the whole image
    bool smaller{};     // the surface was made smaller than the screen
    double scale{};     // set by a smaller surface; cleared by the one draw
};
WallpaperPaint g_paint;

// From the thumbnail-cache hook: the image the helper will draw.
void NoteWallpaperBitmap(ISharedBitmap* bitmap) {
    if (!bitmap || g_paintThread.load() != GetCurrentThreadId()) return;
    SIZE size{};
    if (SUCCEEDED(bitmap->GetSize(&size))) g_paint.bitmap = size;
}

// Restrict speculative work to local fixed-drive files and retain a file
// version in each cache key so an overwritten wallpaper cannot hit stale data.
bool ReadFileStamp(const std::wstring& path, FileStamp& stamp) {
    if (path.size() < 3 || path[1] != L':' ||
        (path[2] != L'\\' && path[2] != L'/')) return false;
    wchar_t root[] = {path[0], L':', L'\\', L'\0'};
    if (GetDriveTypeW(root) != DRIVE_FIXED) return false;
    WIN32_FILE_ATTRIBUTE_DATA data{};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &data) ||
        (data.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY |
            FILE_ATTRIBUTE_OFFLINE | FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS |
            FILE_ATTRIBUTE_RECALL_ON_OPEN | FILE_ATTRIBUTE_REPARSE_POINT))) return false;
    stamp = {data.nFileSizeHigh, data.nFileSizeLow, data.ftLastWriteTime};
    return true;
}

// Compare the full extraction contract; desktop/monitor identities are not
// part of an image's identity when the source, size and flags are identical.
bool SameRequest(const Request& a, const Request& b) {
    return a.size == b.size && a.flags == b.flags &&
        _wcsicmp(a.path.c_str(), b.path.c_str()) == 0;
}

// Drop owned GDI bitmaps without retaining any Shell or composition objects.
void ClearCache() {
    // Destroy outside the lock; resetting a string never allocates.
    std::array<std::shared_ptr<CachedBitmap>, kCacheEntries> old;
    AcquireSRWLockExclusive(&g_cacheLock);
    old.swap(g_cache);
    g_cacheBytes = 0;
    for (auto& item : g_tooLarge) item.request.path.clear();
    g_tooLargeNext = 0;
    ReleaseSRWLockExclusive(&g_cacheLock);
}

bool IsTooLarge(const Request& request, const FileStamp& stamp);

// Record an image that cannot fit, so the worker skips it until the cache is
// cleared (for example by a new memory limit) or the file changes.
void RememberTooLarge(const Request& request, const FileStamp& stamp,
                      size_t imageBytes) {
    if (IsTooLarge(request, stamp)) return;
    TooLarge item{request, stamp};  // copy outside the lock
    AcquireSRWLockExclusive(&g_cacheLock);
    g_tooLarge[g_tooLargeNext] = std::move(item);
    g_tooLargeNext = (g_tooLargeNext + 1) % kTooLargeEntries;
    ReleaseSRWLockExclusive(&g_cacheLock);
    const size_t limit = g_cacheLimitBytes.load();
    Wh_Log(L"A %.1f MiB wallpaper image doesn't fit in %zu MiB. Set \"Memory for "
           L"wallpaper images\" to at least %zu MiB to prepare it ahead.",
           imageBytes / 1048576.0, limit >> 20, ((imageBytes * 2) >> 20) + 1);
}

bool IsTooLarge(const Request& request, const FileStamp& stamp) {
    bool found = false;
    AcquireSRWLockShared(&g_cacheLock);
    for (const auto& item : g_tooLarge) {
        if (!item.request.path.empty() && item.stamp == stamp &&
            SameRequest(item.request, request)) {
            found = true;
            break;
        }
    }
    ReleaseSRWLockShared(&g_cacheLock);
    return found;
}

// Notify the worker without posting to Explorer's UI thread. Incrementing the
// epoch prevents an extraction already in progress from publishing stale data.
void InvalidateCache() {
    ++g_epoch;
    ++g_sequence;
    if (g_workEvent) SetEvent(g_workEvent);
}

// Record a foreground transition request or desktop-state change. Background
// extraction waits for a quiet period after the latest activity.
void NoteActivity() {
    g_lastActivity = GetTickCount64();
}

// Background work may start at this tick: after the quiet period, after a
// swipe in progress has finished (bounded), and after the startup delay.
ULONGLONG QuietUntil() {
    ULONGLONG until = g_lastActivity.load() + kQuietMs;
    if (g_transitionActive.load())
        until = std::max(until, g_transitionStart.load() + kTransitionTimeoutMs);
    return std::max(until, g_workerStartTick.load() + kStartupDelayMs);
}

void RequestSpareRefill() {
    g_spareRefill = true;
    if (g_workEvent) SetEvent(g_workEvent);
}

struct WalkContext {
    WNDENUMPROC callback;
    LPARAM param;
};

// Windows' own callback rejects a window that is not visible, after reading
// its property. Checking visibility first (no system call) rejects the same
// windows; every visible window goes to Windows' callback unchanged.
BOOL CALLBACK FilterWindow(HWND window, LPARAM param) {
    auto* context = reinterpret_cast<WalkContext*>(param);
    if (!IsWindowVisible(window)) return TRUE;
    return context->callback(window, context->param);
}

// Scan every top-level window for the desktop window property. This is the
// slow part, so it runs outside a swipe's start: at load and after a swipe ends.
void ScanDesktopWindows() {
    // Without a scan nothing is remembered, and walks use the filter.
    if (!g_enumWindowsOriginal || !g_desktopShortcutSupported) return;
    struct Found {
        std::array<HWND, 8> windows{};
        size_t count{};
    } found;
    g_enumWindowsOriginal([](HWND window, LPARAM param) -> BOOL {
        auto* found = reinterpret_cast<Found*>(param);
        if (GetPropW(window, kDesktopWindowProperty) &&
            found->count < found->windows.size()) {
            found->windows[found->count++] = window;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&found));
    AcquireSRWLockExclusive(&g_desktopWindowsLock);
    g_desktopWindows = found.windows;
    g_desktopWindowCount = found.count;
    ReleaseSRWLockExclusive(&g_desktopWindowsLock);
    g_desktopWindowsScanned = GetTickCount64();
}

// Visit only the remembered desktop windows, in the order the scan found them
// (top to bottom, as EnumWindows would). Returns false, without calling the
// callback, when any of them no longer exists or carries the property.
bool WalkDesktopWindows(WNDENUMPROC callback, LPARAM param, BOOL& result) {
    std::array<HWND, 8> windows{};
    AcquireSRWLockShared(&g_desktopWindowsLock);
    windows = g_desktopWindows;
    const size_t count = g_desktopWindowCount;
    ReleaseSRWLockShared(&g_desktopWindowsLock);
    if (!count) return false;
    for (size_t i = 0; i < count; ++i)
        if (!IsWindow(windows[i]) || !GetPropW(windows[i], kDesktopWindowProperty))
            return false;
    result = TRUE;
    for (size_t i = 0; i < count; ++i) {
        if (!callback(windows[i], param)) {
            result = FALSE;
            break;
        }
    }
    return true;
}

// Shorten only the transition background's walk; every other EnumWindows
// caller in Explorer goes straight to Windows. The remembered desktop window
// is tried first, then a walk that skips hidden windows.
__attribute__((noinline))
BOOL WINAPI EnumWindowsHook(WNDENUMPROC callback, LPARAM param) {
    const uintptr_t caller =
        reinterpret_cast<uintptr_t>(__builtin_return_address(0));
    if (caller < g_backgroundFunctionStart || caller >= g_backgroundFunctionEnd ||
        !callback || g_stopping || !g_fasterSwipeStart) {
        return g_enumWindowsOriginal(callback, param);
    }
    NoteActivity();
    BOOL result = TRUE;
    if (WalkDesktopWindows(callback, param, result)) return result;
    WalkContext context{callback, param};
    result = g_enumWindowsOriginal(FilterWindow, reinterpret_cast<LPARAM>(&context));
    // Remember the desktop window again after this switch.
    g_desktopWindowsScanned = 0;
    return result;
}

// Return a retained image only when its file version and generation match.
// There is no age limit: the file stamp rejects overwritten wallpapers, and
// the epoch rejects display, settings and power changes, so entries remain
// useful while the user stays on one desktop for a long time.
std::shared_ptr<CachedBitmap> FindBitmap(const Request& request,
                                       const FileStamp& stamp) {
    std::shared_ptr<CachedBitmap> found;
    const ULONGLONG now = GetTickCount64(), epoch = g_epoch.load();
    AcquireSRWLockShared(&g_cacheLock);
    for (const auto& entry : g_cache) {
        if (entry && entry->epoch == epoch && entry->stamp == stamp &&
            SameRequest(entry->request, request)) {
            found = entry;
            entry->lastUsed = now;
            break;
        }
    }
    ReleaseSRWLockShared(&g_cacheLock);
    return found;
}

// Duplicate an uncompressed 24/32-bit DIB section at the same bit depth.
// GetObject reports a positive biHeight even for top-down DIB sections, so
// the source orientation cannot be read back and its rows must not be copied
// raw. Instead the copy is always top-down and GetDIBits converts from the
// source's real orientation. GetDIBits does not select either bitmap into a
// device context, so several threads may copy the same cached bitmap at once.
HBITMAP DuplicateDib(HBITMAP source, size_t* copiedBytes) {
    DIBSECTION section{};
    if (!source ||
        GetObjectW(source, sizeof(section), &section) != sizeof(section) ||
        !section.dsBm.bmBits || section.dsBmih.biCompression != BI_RGB ||
        (section.dsBmih.biBitCount != 32 && section.dsBmih.biBitCount != 24) ||
        section.dsBm.bmWidth <= 0 || section.dsBm.bmHeight <= 0 ||
        section.dsBm.bmWidth > 4096 || section.dsBm.bmHeight > 4096) {
        return nullptr;
    }
    // DIB rows are DWORD-aligned; compute the stride rather than trusting
    // BITMAP::bmWidthBytes, which documents only WORD alignment.
    const size_t stride =
        ((static_cast<size_t>(section.dsBm.bmWidth) *
          section.dsBmih.biBitCount + 31) / 32) * 4;
    const size_t bytes = stride * static_cast<size_t>(section.dsBm.bmHeight);
    const int height = section.dsBm.bmHeight;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = section.dsBm.bmWidth;
    info.bmiHeader.biHeight = -height;  // Top-down, explicitly.
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = section.dsBmih.biBitCount;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP copy = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits,
                                    nullptr, 0);
    if (!copy || !bits) {
        if (copy) DeleteObject(copy);
        return nullptr;
    }
    GdiFlush();
    // Same-format GetDIBits copies all 32 bits per pixel, including alpha.
    HDC screen = GetDC(nullptr);
    const int lines = screen ?
        GetDIBits(screen, source, 0, static_cast<UINT>(height), bits, &info,
                  DIB_RGB_COLORS) : 0;
    if (screen) ReleaseDC(nullptr, screen);
    if (lines != height) {
        DeleteObject(copy);
        return nullptr;
    }
    if (copiedBytes) *copiedBytes = bytes;
    return copy;
}

// Copy a cached image, which DuplicateDib created: always top-down,
// uncompressed 24/32-bit, DWORD-aligned rows. Its layout is known, so a plain
// memory copy of the pixels is exact and avoids GDI's conversion path. Never
// use this for a bitmap from Windows, whose orientation cannot be read back.
// Cached images are never drawn into, so concurrent readers are safe.
HBITMAP CopyOwnDib(HBITMAP source) {
    DIBSECTION section{};
    if (!source ||
        GetObjectW(source, sizeof(section), &section) != sizeof(section) ||
        !section.dsBm.bmBits || section.dsBmih.biCompression != BI_RGB ||
        (section.dsBmih.biBitCount != 32 && section.dsBmih.biBitCount != 24) ||
        section.dsBm.bmWidth <= 0 || section.dsBm.bmHeight <= 0) {
        return nullptr;
    }
    const size_t stride =
        ((static_cast<size_t>(section.dsBm.bmWidth) *
          section.dsBmih.biBitCount + 31) / 32) * 4;
    const size_t bytes = stride * static_cast<size_t>(section.dsBm.bmHeight);
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = section.dsBm.bmWidth;
    info.bmiHeader.biHeight = -section.dsBm.bmHeight;  // same top-down layout
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = section.dsBmih.biBitCount;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP copy = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits,
                                    nullptr, 0);
    if (!copy || !bits) {
        if (copy) DeleteObject(copy);
        return nullptr;
    }
    std::memcpy(bits, section.dsBm.bmBits, bytes);
    return copy;
}

// Copy a successful native thumbnail while still in its owning apartment.
// Only a private DIB and value metadata enter the process-wide cache.
// Returns whether the image entered the cache.
bool StoreBitmap(const Request& request, const FileStamp& stamp,
                 ISharedBitmap* shared, WTS_CACHEFLAGS outFlags,
                 const WTS_THUMBNAILID& id, ULONGLONG epoch) {
    if (!shared || g_stopping || epoch != g_epoch) return false;
    HBITMAP borrowed = nullptr;
    WTS_ALPHATYPE alpha{};
    if (FAILED(shared->GetSharedBitmap(&borrowed)) || !borrowed ||
        FAILED(shared->GetFormat(&alpha))) return false;
    auto entry = std::make_shared<CachedBitmap>();
    size_t bytes = 0;
    HBITMAP copy = DuplicateDib(borrowed, &bytes);
    if (!copy) return false;
    // Own the copy before any further check so every early return frees it.
    entry->bitmap = copy;
    // An image may use up to half the budget. A ready copy is reserved only
    // when image and copy fit in that half.
    const size_t limit = g_cacheLimitBytes.load();
    if (bytes > limit / 2) {
        RememberTooLarge(request, stamp, bytes);
        return false;
    }
    entry->keepsSpare = bytes * 2 <= limit / 2;
    const size_t entryBytes = entry->keepsSpare ? bytes * 2 : bytes;
    entry->request = request;
    entry->stamp = stamp;
    entry->alpha = alpha;
    entry->outFlags = outFlags;
    entry->thumbnailId = id;
    entry->bytes = entryBytes;
    entry->lastUsed = GetTickCount64();
    entry->epoch = epoch;
    const bool entryKeepsSpare = entry->keepsSpare;  // entry is moved below

    bool stored = false;
    AcquireSRWLockExclusive(&g_cacheLock);
    if (!g_stopping && epoch == g_epoch) {
        size_t slot = kCacheEntries;
        for (size_t i = 0; i < kCacheEntries; ++i) {
            if (g_cache[i] && SameRequest(g_cache[i]->request, request)) {
                slot = i;
                break;
            }
            if (!g_cache[i]) slot = i;
        }
        if (slot == kCacheEntries) {
            slot = 0;
            for (size_t i = 1; i < kCacheEntries; ++i)
                if (g_cache[i]->lastUsed < g_cache[slot]->lastUsed) slot = i;
        }
        if (g_cache[slot]) g_cacheBytes -= g_cache[slot]->bytes;
        g_cache[slot].reset();
        while (g_cacheBytes + entryBytes > limit) {
            size_t oldest = kCacheEntries;
            for (size_t i = 0; i < kCacheEntries; ++i)
                if (g_cache[i] && (oldest == kCacheEntries ||
                    g_cache[i]->lastUsed < g_cache[oldest]->lastUsed)) oldest = i;
            if (oldest == kCacheEntries) break;
            g_cacheBytes -= g_cache[oldest]->bytes;
            g_cache[oldest].reset();
        }
        g_cache[slot] = std::move(entry);
        g_cacheBytes += entryBytes;
        stored = true;
    }
    ReleaseSRWLockExclusive(&g_cacheLock);
    // The worker makes the ready copy right away.
    if (stored && entryKeepsSpare) RequestSpareRefill();
    return stored;
}

// Return an independent Windows-owned bitmap. Its vtable and lifetime do not
// depend on this mod, even if Explorer retains it across a mod reload. The
// entry's ready copy is handed over when present; otherwise a copy is made
// here. Either way the worker is asked to prepare the next one.
HRESULT MakeSharedBitmap(CachedBitmap& entry, ISharedBitmap** output) {
    ISharedBitmap* shared = nullptr;
    HRESULT hr = CoCreateInstance(__uuidof(SharedBitmap), nullptr,
                                 CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&shared));
    if (FAILED(hr)) return hr;
    HBITMAP copy = entry.keepsSpare ? entry.spare.exchange(nullptr) : nullptr;
    if (!copy) copy = CopyOwnDib(entry.bitmap);
    if (entry.keepsSpare) RequestSpareRefill();
    if (!copy) {
        shared->Release();
        return E_OUTOFMEMORY;
    }
    hr = shared->InitializeBitmap(copy, entry.alpha);
    if (FAILED(hr)) {
        DeleteObject(copy);
        shared->Release();
        return hr;
    }
    // InitializeBitmap transfers ownership on success.
    *output = shared;
    return S_OK;
}

// Runs on the worker only, as soon as a copy is needed. A copy that loses a
// race (another refill, or an entry already holding one) is freed.
void RefillSpares() {
    g_spareRefill = false;
    std::vector<std::shared_ptr<CachedBitmap>> missing;
    // Reserve before locking so nothing under the lock can throw.
    missing.reserve(kCacheEntries);
    const ULONGLONG epoch = g_epoch.load();
    AcquireSRWLockShared(&g_cacheLock);
    for (const auto& entry : g_cache)
        if (entry && entry->keepsSpare && entry->epoch == epoch &&
            !entry->spare.load())
            missing.push_back(entry);
    ReleaseSRWLockShared(&g_cacheLock);
    for (const auto& entry : missing) {
        if (g_stopping || g_suspended || epoch != g_epoch) return;
        HBITMAP copy = CopyOwnDib(entry->bitmap);
        if (!copy) continue;
        HBITMAP expected = nullptr;
        if (!entry->spare.compare_exchange_strong(expected, copy)) DeleteObject(copy);
    }
}

// Keep recent real request variants so speculative requests reproduce Windows'
// sizing/flags instead of guessing a monitor-dependent extraction contract.
void QueueRequest(const Request& request) {
    Request pending = request;
    AcquireSRWLockExclusive(&g_queueLock);
    size_t index = 0;
    while (index < g_recentCount &&
           !SameRequest(g_recentRequests[index], request)) ++index;
    if (index == g_recentCount && g_recentCount < g_recentRequests.size())
        ++g_recentCount;
    if (index >= g_recentRequests.size()) index = g_recentRequests.size() - 1;
    for (; index > 0; --index)
        g_recentRequests[index] = std::move(g_recentRequests[index - 1]);
    g_recentRequests[0] = std::move(pending);
    ReleaseSRWLockExclusive(&g_queueLock);
    ++g_sequence;
    if (g_workEvent) SetEvent(g_workEvent);
}

// Limit only the original wallpaper helper. A failed cache lookup or native
// object creation always falls back to Windows with the same clamped size.
__attribute__((noinline))
HRESULT STDMETHODCALLTYPE GetThumbnailHook(
    IThumbnailCache* self, IShellItem* shellItem, UINT requestedSize,
    WTS_FLAGS flags, ISharedBitmap** sharedBitmap, WTS_CACHEFLAGS* outFlags,
    WTS_THUMBNAILID* thumbnailId) {
    const uintptr_t caller =
        reinterpret_cast<uintptr_t>(__builtin_return_address(0));
    if (caller < g_targetFunctionStart || caller >= g_targetFunctionEnd ||
        g_stopping) {
        return g_getThumbnailOriginal(self, shellItem, requestedSize, flags,
                                      sharedBitmap, outFlags, thumbnailId);
    }
    NoteActivity();
    if (const UINT limit = g_maximumThumbnailSize.load())
        requestedSize = std::min(requestedSize, limit);
    constexpr DWORD knownFlags = 0x1 | 0x2 | 0x4 | 0x8 | 0x20 | 0x40 |
        0x80 | 0x100 | 0x200 | 0x400 | 0x800 | 0x2000 | 0x4000 | 0x8000 | 0x10000;
    const bool cacheable = g_workerReady && !g_suspended && shellItem &&
        sharedBitmap && !(static_cast<DWORD>(flags) &
            (WTS_FORCEEXTRACTION | WTS_EXTRACTDONOTCACHE | ~knownFlags));
    const ULONGLONG epoch = g_epoch.load();
    Request request;
    FileStamp before{};
    bool haveRequest = false;
    try {
        if (cacheable) {
            PWSTR name = nullptr;
            if (SUCCEEDED(shellItem->GetDisplayName(SIGDN_FILESYSPATH, &name)) && name) {
                // Ensure the Shell allocation is released even if std::wstring throws.
                std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> owned(name, CoTaskMemFree);
                request = {name, requestedSize, flags};
                haveRequest = ReadFileStamp(request.path, before);
            }
            if (haveRequest) {
                auto cached = FindBitmap(request, before);
                if (cached && SUCCEEDED(MakeSharedBitmap(*cached, sharedBitmap))) {
                    if (outFlags) *outFlags = static_cast<WTS_CACHEFLAGS>(
                        cached->outFlags | WTS_CACHED);
                    if (thumbnailId) *thumbnailId = cached->thumbnailId;
                    try { QueueRequest(request); } catch (...) {}
                    NoteWallpaperBitmap(*sharedBitmap);
                    return S_OK;
                }
            }
        }
    } catch (...) {
        // Allocation failures must not escape into Explorer.
        haveRequest = false;
    }

    WTS_CACHEFLAGS actualFlags{};
    WTS_THUMBNAILID actualId{};
    const HRESULT hr = g_getThumbnailOriginal(
        self, shellItem, requestedSize, flags, sharedBitmap,
        outFlags ? outFlags : &actualFlags,
        thumbnailId ? thumbnailId : &actualId);
    // Measure the quiet period from the end of the foreground extraction.
    NoteActivity();
    if (SUCCEEDED(hr) && sharedBitmap) NoteWallpaperBitmap(*sharedBitmap);
    if (haveRequest) {
        try {
            FileStamp after{};
            if (SUCCEEDED(hr) && sharedBitmap && *sharedBitmap &&
                ReadFileStamp(request.path, after) && before == after) {
                StoreBitmap(request, before, *sharedBitmap,
                    outFlags ? *outFlags : actualFlags,
                    thumbnailId ? *thumbnailId : actualId, epoch);
            }
            // Start speculative work after this foreground request completes,
            // rather than racing a second extraction against its cold miss.
            QueueRequest(request);
        } catch (...) {}
    }
    return hr;
}

// Up to four distinct size/flag contracts, most recent first.
std::vector<RequestVariant> VariantsOf(const std::vector<Request>& requests) {
    std::vector<RequestVariant> variants;
    for (const auto& request : requests) {
        if (std::none_of(variants.begin(), variants.end(), [&](const RequestVariant& old) {
            return old.size == request.size && old.flags == request.flags;
        })) variants.push_back({request.size, request.flags});
        if (variants.size() == 4) break;
    }
    return variants;
}

// Read the latest desktop order and prioritize nearby wallpapers in the last
// observed direction. Unknown registry state falls back to recent real
// requests. Before any real request, remembered contracts plan the warm-up.
std::vector<Request> BuildWorkList(DesktopHistory& history) {
    std::vector<Request> recent, work;
    std::vector<RequestVariant> persisted;
    AcquireSRWLockShared(&g_queueLock);
    try {
        recent.assign(g_recentRequests.begin(), g_recentRequests.begin() + g_recentCount);
        persisted = g_persistedVariants;
    } catch (...) {
        ReleaseSRWLockShared(&g_queueLock);
        throw;
    }
    ReleaseSRWLockShared(&g_queueLock);
    const std::vector<RequestVariant> variants =
        recent.empty() ? persisted : VariantsOf(recent);
    if (variants.empty()) return work;

    auto append = [&](const Request& request) {
        if (work.size() < kCacheEntries && std::none_of(work.begin(), work.end(),
            [&](const Request& old) { return SameRequest(old, request); }))
            work.push_back(request);
    };
    // Keep registry failures local so recent requests are still appended.
    auto appendNeighbors = [&] {
        GUID desktops[128]{}, current{};
        DWORD bytes = sizeof(desktops), currentBytes = sizeof(current);
        if (RegGetValueW(HKEY_CURRENT_USER, kDesktopRoot, L"VirtualDesktopIDs",
                        RRF_RT_REG_BINARY, nullptr, desktops, &bytes) != ERROR_SUCCESS ||
            !bytes || bytes % sizeof(GUID)) return;
        LONG status = RegGetValueW(HKEY_CURRENT_USER, kDesktopRoot,
            L"CurrentVirtualDesktop", RRF_RT_REG_BINARY, nullptr, &current, &currentBytes);
        if (status != ERROR_SUCCESS || currentBytes != sizeof(GUID)) {
            DWORD session = 0;
            if (!ProcessIdToSessionId(GetCurrentProcessId(), &session)) return;
            std::wstring sessionKey =
                L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\SessionInfo\\" +
                std::to_wstring(session) + L"\\VirtualDesktops";
            currentBytes = sizeof(current);
            if (RegGetValueW(HKEY_CURRENT_USER, sessionKey.c_str(),
                L"CurrentVirtualDesktop", RRF_RT_REG_BINARY, nullptr, &current,
                &currentBytes) != ERROR_SUCCESS || currentBytes != sizeof(GUID)) return;
        }
        const int count = bytes / sizeof(GUID);
        int index = 0;
        while (index < count && !IsEqualGUID(desktops[index], current)) ++index;
        if (index == count) return;

        const bool sameOrder = history.order.size() == static_cast<size_t>(count) &&
            std::equal(history.order.begin(), history.order.end(), desktops,
                       [](const GUID& a, const GUID& b) { return IsEqualGUID(a, b); });
        if (sameOrder && !IsEqualGUID(history.current, current)) {
            auto previous = std::find_if(history.order.begin(), history.order.end(),
                [&](const GUID& id) { return IsEqualGUID(id, history.current); });
            if (previous != history.order.end()) {
                int delta = index - static_cast<int>(previous - history.order.begin());
                // Treat desktops as a ring: last -> first is one step forward,
                // not a long jump backward. Take the shorter way around.
                if (count > 2) {
                    if (delta > count / 2) delta -= count;
                    else if (delta < -count / 2) delta += count;
                }
                history.direction = delta > 0 ? 1 : delta < 0 ? -1 : 0;
            } else {
                history.direction = 0;
            }
        } else if (!sameOrder) {
            history.direction = 0;
        }
        history.order.assign(desktops, desktops + count);
        history.current = current;
        auto appendDesktop = [&](int desktop) {
            wchar_t guid[40]{}, path[32768]{};
            if (!StringFromGUID2(desktops[desktop], guid, ARRAYSIZE(guid))) return;
            const std::wstring key = std::wstring(kDesktopRoot) + L"\\Desktops\\" + guid;
            DWORD pathBytes = sizeof(path);
            if (RegGetValueW(HKEY_CURRENT_USER, key.c_str(), L"Wallpaper",
                RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ, nullptr, path,
                &pathBytes) != ERROR_SUCCESS || !path[0]) return;
            for (const auto& variant : variants)
                append({path, variant.size, variant.flags});
        };
        const int preferred = history.direction < 0 ? -1 : 1;
        // On a ring, distances beyond half the desktop count repeat desktops.
        const int neighbors = std::min(g_neighbors.load(), count / 2);
        for (int distance = 1; distance <= neighbors; ++distance) {
            for (int direction : {preferred, -preferred}) {
                // Desktops form a ring, so the ends are each other's neighbors.
                const int neighbor =
                    ((index + direction * distance) % count + count) % count;
                if (neighbor == index) continue;
                appendDesktop(neighbor);
            }
        }
        // Lowest priority: switching back to where you are now.
        if (neighbors > 0) appendDesktop(index);
    };
    appendNeighbors();
    // Recent requests cover alternate monitor images and unavailable registry
    // entries, but must not displace the next likely desktop from the queue.
    for (const auto& request : recent) append(request);
    return work;
}

// Stored as "limit;size,flags;size,flags...". The size limit is part of the
// record because requests are clamped by it: contracts saved under another
// limit would never match a real request.
std::wstring FormatVariants(const std::vector<RequestVariant>& variants) {
    std::wstring text = std::to_wstring(g_maximumThumbnailSize.load());
    for (const auto& variant : variants) {
        text += L';';
        text += std::to_wstring(variant.size);
        text += L',';
        text += std::to_wstring(static_cast<DWORD>(variant.flags));
    }
    return text;
}

// Worker only: seed the warm-up plan from the last session's contracts.
// Returns the stored text so unchanged contracts are not rewritten.
std::wstring LoadPersistedVariants() {
    wchar_t stored[256]{};
    Wh_GetStringValue(kVariantsValueName, stored, ARRAYSIZE(stored));
    std::vector<RequestVariant> variants;
    wchar_t* cursor = stored;
    wchar_t* end = nullptr;
    const unsigned long limit = wcstoul(cursor, &end, 10);
    if (end == cursor || limit != g_maximumThumbnailSize.load()) return L"";
    cursor = end;
    while (*cursor == L';' && variants.size() < 4) {
        const unsigned long size = wcstoul(cursor + 1, &end, 10);
        if (end == cursor + 1 || *end != L',') break;
        cursor = end + 1;
        const unsigned long flags = wcstoul(cursor, &end, 10);
        if (end == cursor) break;
        cursor = end;
        // Only contracts the cache can serve.
        if (!size || size > 4096 ||
            (flags & (WTS_FORCEEXTRACTION | WTS_EXTRACTDONOTCACHE))) continue;
        variants.push_back({static_cast<UINT>(size), static_cast<WTS_FLAGS>(flags)});
    }
    if (variants.empty()) return L"";
    // The worker's first pass plans with these.
    AcquireSRWLockExclusive(&g_queueLock);
    g_persistedVariants.swap(variants);
    ReleaseSRWLockExclusive(&g_queueLock);
    return stored;
}

// Worker only: remember real contracts, writing only when they change.
void PersistVariants(std::wstring& persistedText) {
    std::vector<Request> recent;
    AcquireSRWLockShared(&g_queueLock);
    try {
        recent.assign(g_recentRequests.begin(), g_recentRequests.begin() + g_recentCount);
    } catch (...) {
        ReleaseSRWLockShared(&g_queueLock);
        throw;
    }
    ReleaseSRWLockShared(&g_queueLock);
    if (recent.empty()) return;
    const std::wstring text = FormatVariants(VariantsOf(recent));
    if (text == persistedText) return;
    if (Wh_SetStringValue(kVariantsValueName, text.c_str())) persistedText = text;
}

// The worker owns the notification window; message callbacks never run on an
// Explorer thread and no window-procedure pointer survives worker shutdown.
LRESULT CALLBACK WorkerWindowProc(HWND window, UINT message,
                                 WPARAM wParam, LPARAM lParam) {
    if (message == WM_DISPLAYCHANGE ||
        (message == WM_SETTINGCHANGE && wParam != SPI_SETDESKWALLPAPER)) {
        InvalidateCache();
    } else if (message == WM_SETTINGCHANGE) {
        ++g_sequence;
        if (g_workEvent) SetEvent(g_workEvent);
    } else if (message == WM_POWERBROADCAST) {
        if (wParam == PBT_APMSUSPEND) {
            g_suspended = true;
            InvalidateCache();
        } else if (wParam == PBT_APMRESUMEAUTOMATIC ||
                   wParam == PBT_APMRESUMESUSPEND ||
                   wParam == PBT_APMRESUMECRITICAL) {
            g_suspended = false;
            InvalidateCache();
        }
        return TRUE;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

// Run one STA with a message pump. Replan on every update and between files,
// retaining valid results completed during another switch.
DWORD WINAPI CacheWorker(void*) {
    const HRESULT initialized = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(initialized)) {
        Wh_Log(L"Cache worker COM initialization failed: 0x%08lX",
               static_cast<unsigned long>(initialized));
        return 0;
    }
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
        GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&CacheWorker), &module);
    wchar_t className[96]{};
    swprintf_s(className, L"WindhawkDesktopThumbnailCache_%llu",
               static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(module)));
    WNDCLASSW wc{};
    wc.hInstance = module;
    wc.lpfnWndProc = WorkerWindowProc;
    wc.lpszClassName = className;
    const ATOM atom = RegisterClassW(&wc);
    HWND window = atom ? CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        className, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
        module, nullptr) : nullptr;
    if (!window) {
        Wh_Log(L"Wallpapers won't be prepared ahead: worker window creation failed");
        if (atom) UnregisterClassW(className, module);
        CoUninitialize();
        return 0;
    }

    g_workerStartTick = GetTickCount64();
    std::wstring persistedText = LoadPersistedVariants();
    g_workerReady = true;
    struct Watch { HKEY key{}; HANDLE event{}; wchar_t path[256]{}; };
    std::array<Watch, 3> watches{};
    wcscpy_s(watches[0].path, kDesktopRoot);
    wcscpy_s(watches[1].path, L"Control Panel\\Desktop");
    DWORD session = 0;
    ProcessIdToSessionId(GetCurrentProcessId(), &session);
    swprintf_s(watches[2].path,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\SessionInfo\\%lu\\VirtualDesktops",
        session);
    IThumbnailCache* cache = nullptr;
    ULONGLONG clearedEpoch = g_epoch.load();
    ULONGLONG observedSequence = g_sequence.load();
    bool pending = true;
    DesktopHistory history;
    std::vector<Request> work;
    size_t nextRequest = 0;

    try {
        while (!g_stopping) {
            HANDLE handles[5] = {g_stopEvent, g_workEvent};
            DWORD handleCount = 2;
            for (auto& watch : watches) {
                if (!watch.key && RegOpenKeyExW(HKEY_CURRENT_USER, watch.path,
                    0, KEY_NOTIFY, &watch.key) == ERROR_SUCCESS) {
                    watch.event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
                    if (!watch.event || RegNotifyChangeKeyValue(watch.key, TRUE,
                        REG_NOTIFY_CHANGE_NAME | REG_NOTIFY_CHANGE_LAST_SET,
                        watch.event, TRUE) != ERROR_SUCCESS) {
                        if (watch.event) CloseHandle(watch.event);
                        RegCloseKey(watch.key);
                        watch.key = nullptr;
                        watch.event = nullptr;
                    }
                }
                if (watch.event) handles[handleCount++] = watch.event;
            }
            if (observedSequence != g_sequence.load()) {
                observedSequence = g_sequence.load();
                pending = true;
            }
            // With work queued, sleep until the quiet period after the most
            // recent transition request or desktop change has elapsed, and any
            // swipe in progress has finished. The cleanup hook wakes this wait.
            const ULONGLONG now = GetTickCount64();
            const ULONGLONG quietUntil = QuietUntil();
            // A ready-copy refill runs at once: it is a memory copy on this
            // low-priority thread, and the next swipe may come within half a
            // second. Refills are skipped while suspended, so they must not
            // shorten the wait then.
            const bool refillNow = g_spareRefill.load() && !g_suspended.load();
            const DWORD timeout = pending || refillNow ? 0 :
                (nextRequest < work.size() ?
                    static_cast<DWORD>(quietUntil > now ? quietUntil - now : 0) :
                    INFINITE);
            const DWORD wait = MsgWaitForMultipleObjectsEx(handleCount, handles,
                timeout, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            if (wait == WAIT_OBJECT_0 || g_stopping) break;
            if (wait == WAIT_FAILED) break;
            if (wait >= WAIT_OBJECT_0 + 2 && wait < WAIT_OBJECT_0 + handleCount) {
                HANDLE triggered = handles[wait - WAIT_OBJECT_0];
                for (auto& watch : watches) {
                    if (watch.event == triggered) {
                        // Desktop-order/current-desktop changes schedule fresh work
                        // without discarding useful wallpaper images.
                        // Windows may rewrite the current wallpaper setting on
                        // every switch. Path/version keys already handle it.
                        if (RegNotifyChangeKeyValue(watch.key, TRUE,
                            REG_NOTIFY_CHANGE_NAME | REG_NOTIFY_CHANGE_LAST_SET,
                            watch.event, TRUE) != ERROR_SUCCESS) {
                            RegCloseKey(watch.key);
                            CloseHandle(watch.event);
                            watch.key = nullptr;
                            watch.event = nullptr;
                        }
                        break;
                    }
                }
                // A desktop switch writes this state as it begins, possibly
                // before Explorer requests the transition wallpapers.
                NoteActivity();
                ++g_sequence;
            }
            MSG message{};
            // Bound each drain so a message stream cannot postpone useful work.
            for (int drained = 0; drained < 64 &&
                 PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE); ++drained) {
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
            if (observedSequence != g_sequence.load()) {
                observedSequence = g_sequence.load();
                pending = true;
            }
            if (clearedEpoch != g_epoch.load()) {
                ClearCache();
                clearedEpoch = g_epoch.load();
                work.clear();
                nextRequest = 0;
            }
            // Planning is a few registry reads, so replan on every update.
            // Extraction itself waits for the quiet period, which absorbs the
            // burst of events a single switch produces.
            if (pending) {
                pending = false;
                work = BuildWorkList(history);
                nextRequest = 0;
                PersistVariants(persistedText);
            }
            if (g_suspended) {
                work.clear();
                nextRequest = 0;
                continue;
            }
            // Before extraction: the next hit needs the copy soon, while a new
            // image still waits for the quiet period anyway.
            if (g_spareRefill.load()) RefillSpares();
            const ULONGLONG sequence = g_sequence.load(), epoch = g_epoch.load();
            while (nextRequest < work.size()) {
                if (g_stopping || g_suspended ||
                    sequence != g_sequence || epoch != g_epoch) break;
                const auto& request = work[nextRequest];
                FileStamp before{};
                // Skip images already cached, and those known not to fit.
                if (!ReadFileStamp(request.path, before) || FindBitmap(request, before) ||
                    IsTooLarge(request, before)) {
                    ++nextRequest;
                    continue;
                }
                // Leave this request queued until foreground activity settles;
                // the outer wait sleeps for the remaining quiet period.
                if (GetTickCount64() < QuietUntil())
                    break;
                ++nextRequest;
                if (!cache && FAILED(CoCreateInstance(__uuidof(LocalThumbnailCache),
                    nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&cache)))) break;
                IShellItem* item = nullptr;
                if (FAILED(SHCreateItemFromParsingName(request.path.c_str(), nullptr,
                    IID_PPV_ARGS(&item)))) continue;
                ISharedBitmap* bitmap = nullptr;
                WTS_CACHEFLAGS outFlags{};
                WTS_THUMBNAILID id{};
                const HRESULT hr = g_getThumbnailOriginal(cache, item, request.size,
                    request.flags, &bitmap, &outFlags, &id);
                item->Release();
                try {
                    FileStamp after{};
                    // A newer switch changes priority, not this image's validity.
                    if (SUCCEEDED(hr) && bitmap &&
                        epoch == g_epoch && ReadFileStamp(request.path, after) &&
                        before == after) {
                        StoreBitmap(request, before, bitmap, outFlags, id, epoch);
                    }
                } catch (...) {
                    if (bitmap) bitmap->Release();
                    throw;
                }
                if (bitmap) bitmap->Release();
                // Return to event handling after one extraction. Useful pending
                // requests remain in the plan unless a newer plan replaces it.
                break;
            }
        }
    } catch (...) {
        Wh_Log(L"Wallpaper preparation stopped after an allocation failure");
    }
    g_workerReady = false;
    if (cache) cache->Release();
    for (auto& watch : watches) {
        if (watch.key) RegCloseKey(watch.key);
        if (watch.event) CloseHandle(watch.event);
    }
    DestroyWindow(window);
    UnregisterClassW(className, module);
    CoUninitialize();
    return 0;
}

// Keep routine settings atomic. A size-limit change invalidates entries and
// forgets observed requests, whose clamped size can no longer match. Other
// changes merely replan the queue.
void LoadSettings(bool initial) {
    // 0 disables the limit; other values are clamped to the supported range.
    const int sizeSetting = Wh_GetIntSetting(L"maximumThumbnailSize");
    const UINT maximumSize = sizeSetting <= 0 ? 0 :
        static_cast<UINT>(std::clamp(sizeSetting, 64, 1024));
    const bool sizeChanged = initial || maximumSize != g_maximumThumbnailSize.load();

    g_maximumThumbnailSize = maximumSize;
    // No artificial cap: the planner stops at half the desktop count, which
    // already covers every desktop, and the memory limit bounds the cache.
    g_neighbors = std::clamp(Wh_GetIntSetting(L"neighborsEachDirection"), 0, 1024);
    g_fasterSwipeStart = Wh_GetIntSetting(L"fasterSwipeStart") != 0;
    if (!initial && !g_fasterSwipeStart) CloseFreeReadyWindows();
    const size_t limitBytes = static_cast<size_t>(
        std::clamp(Wh_GetIntSetting(L"cacheMemoryMb"), 16, 1024)) * 1024 * 1024;
    const bool limitChanged = limitBytes != g_cacheLimitBytes.load();
    g_cacheLimitBytes = limitBytes;

    if (sizeChanged) {
        AcquireSRWLockExclusive(&g_queueLock);
        for (auto& request : g_recentRequests) request = {};
        g_recentCount = 0;
        // Remembered contracts were clamped by the old limit.
        g_persistedVariants.clear();
        ReleaseSRWLockExclusive(&g_queueLock);
        InvalidateCache();
    } else if (limitChanged) {
        // Rebuild within the new limit rather than evicting piecemeal.
        InvalidateCache();
    } else {
        ++g_sequence;
        if (g_workEvent) SetEvent(g_workEvent);
    }
}

// Use the same private WinRT interface and boost type as Explorer's screen
// clipping experience. These interfaces are an optional feature on Windows 11.
void RequestLowLatencyBoost() {
    if (g_stopping) return;

    // Some paths can nest or enter twice across monitors during one switch.
    constexpr ULONGLONG kMinimumRequestIntervalMs = 250;
    static std::atomic<ULONGLONG> lastRequest{0};
    const ULONGLONG now = GetTickCount64();
    ULONGLONG previous = lastRequest.load(std::memory_order_relaxed);
    if ((previous && (now <= previous || now - previous < kMinimumRequestIntervalMs)) ||
        !lastRequest.compare_exchange_strong(previous, now, std::memory_order_relaxed)) {
        return;
    }

    struct LowLatencyAction : IInspectable {
        virtual HRESULT STDMETHODCALLTYPE TriggerBoost(int boostType) = 0;
    };
    struct LowLatencyActionStatics : IInspectable {
        virtual HRESULT STDMETHODCALLTYPE Create(HSTRING name, LowLatencyAction** action) = 0;
    };
    constexpr GUID kLowLatencyActionStaticsId{0x4be1f989, 0xfd14, 0x593d,
        {0x96, 0x50, 0x16, 0xd2, 0x9a, 0x36, 0x80, 0xb7}};
    constexpr int kScreenClippingBoostType = 4;
    constexpr wchar_t kClassName[] = L"WindowsUdk.UI.Shell.LowLatencyAction";
    constexpr wchar_t kActionName[] = L"FasterVirtualDesktopSwitching";
    HSTRING_HEADER classNameHeader{}, actionNameHeader{};
    HSTRING className = nullptr, actionName = nullptr;
    if (FAILED(WindowsCreateStringReference(kClassName, ARRAYSIZE(kClassName) - 1,
                                            &classNameHeader, &className)) ||
        FAILED(WindowsCreateStringReference(kActionName, ARRAYSIZE(kActionName) - 1,
                                            &actionNameHeader, &actionName))) {
        return;
    }

    LowLatencyActionStatics* factory = nullptr;
    if (FAILED(RoGetActivationFactory(className, kLowLatencyActionStaticsId,
                                      reinterpret_cast<void**>(&factory))) || !factory) {
        return;
    }
    LowLatencyAction* action = nullptr;
    if (SUCCEEDED(factory->Create(actionName, &action)) && action) {
        action->TriggerBoost(kScreenClippingBoostType);
        action->Release();
    }
    factory->Release();
}

// Ready swipe window. Windows creates one full-screen window per monitor for
// every swipe and destroys it at the end. The mod keeps windows of the same
// class name, band and styles ready: shown but cloaked, so they are invisible
// and ignored by clicks, and revealing one is several times faster than
// showing a hidden window. When Windows creates its swipe window, it gets one
// of those instead, attached to Windows' window procedure with the messages a
// new window gets (WM_NCCREATE, WM_CREATE). When Windows destroys it, it is
// cloaked again, gets WM_DESTROY and WM_NCDESTROY as user32 would send, and
// goes back to DefWindowProcW for the next swipe. So Windows sees the usual
// lifecycle, and no mod code ever runs inside the windows: they stay safe
// after the mod unloads. They live on the gesture thread like Windows' own,
// and other mods recognize them by the class name.
constexpr wchar_t kSwipeWindowClass[] = L"VirtualDesktopGestureSwitcher";
constexpr size_t kReadyWindowsPerMonitor = 2;
constexpr int kMaxReadyWindowFailures = 2;

using CreateWindowInBandFunction = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD,
    int, int, int, int, HWND, HMENU, HINSTANCE, LPVOID, DWORD);
using DestroyWindowFunction = BOOL(WINAPI*)(HWND);
CreateWindowInBandFunction g_createWindowInBand = nullptr;  // the export
CreateWindowInBandFunction g_createWindowInBandOriginal = nullptr;
DestroyWindowFunction g_destroyWindowOriginal = nullptr;

// How Windows creates its swipe windows; updated by every swipe.
struct SwipeWindowKind {
    DWORD exStyle = 0x08200080;  // NOACTIVATE|NOREDIRECTIONBITMAP|TOOLWINDOW
    DWORD style = WS_POPUP;      // without WS_VISIBLE
    DWORD band = 2;
    bool operator==(const SwipeWindowKind& other) const {
        return exStyle == other.exStyle && style == other.style && band == other.band;
    }
};

// A window's styles as user32 reports them, which include bits it adds itself
// (such as WS_CLIPSIBLINGS and, in this band, WS_EX_TOPMOST).
struct WindowStyles {
    LONG_PTR style{}, exStyle{};
    bool operator==(const WindowStyles& other) const {
        return style == other.style && exStyle == other.exStyle;
    }
};

WindowStyles CurrentStyles(HWND window) {
    return {GetWindowLongPtrW(window, GWL_STYLE) & ~static_cast<LONG_PTR>(WS_VISIBLE),
            GetWindowLongPtrW(window, GWL_EXSTYLE)};
}

struct ReadyWindow {
    HWND window{};
    RECT rect{};
    SwipeWindowKind kind;
    WindowStyles styles;  // when it was made
    bool inUse{};
    LONG_PTR procedure{};  // Windows' window procedure, while in use
    ULONGLONG swipe{};  // the swipe it was handed out in
    ULONGLONG released{};
};

// A free ready window is used only as the mod made it: its own class's
// procedure, so no other mod has subclassed it, and the same styles.
bool Untouched(const ReadyWindow& ready) {
    return GetWindowLongPtrW(ready.window, GWLP_WNDPROC) ==
               GetClassLongPtrW(ready.window, GCLP_WNDPROC) &&
        CurrentStyles(ready.window) == ready.styles;
}
// Windows are created, handed out and taken back on the gesture thread; the
// unload and settings threads only close free ones. The lock covers the list.
SRWLOCK g_readyLock = SRWLOCK_INIT;
std::vector<ReadyWindow> g_readyWindows;
std::atomic<int> g_readyInUse{0};
std::atomic<DWORD> g_gestureThread{0};
// Set by the first swipe. Until then, g_gestureThread may be the load-time
// guess, which a swipe on another thread corrects.
std::atomic<bool> g_gestureThreadConfirmed{false};
std::atomic<bool> g_readyWindowBroken{false};
bool g_readyWindowSupported = false;  // set at load when the hooks are in place
int g_readyWindowFailures = 0;
// Gesture thread only.
SwipeWindowKind g_swipeKind;
ULONGLONG g_swipeSerial = 0;
std::array<RECT, 8> g_swipeRects{};  // monitors used by the latest swipe
size_t g_swipeRectCount = 0;
bool g_classMismatchLogged = false, g_styleChangeLogged = false;

bool ReadyWindowUsable() {
    return g_readyWindowSupported && g_fasterSwipeStart && !g_readyWindowBroken &&
        !g_stopping;
}

void NoteSwipeRect(const RECT& rect) {
    for (size_t i = 0; i < g_swipeRectCount; ++i)
        if (EqualRect(&g_swipeRects[i], &rect)) return;
    if (g_swipeRectCount < g_swipeRects.size()) g_swipeRects[g_swipeRectCount++] = rect;
}

bool SetCloaked(HWND window, bool cloaked) {
    const BOOL value = cloaked;
    return SUCCEEDED(DwmSetWindowAttribute(window, DWMWA_CLOAK, &value, sizeof(value)));
}

void NoteReadyWindowFailure(const wchar_t* what) {
    Wh_Log(L"Ready swipe window: %ls", what);
    if (++g_readyWindowFailures >= kMaxReadyWindowFailures) {
        g_readyWindowBroken = true;
        Wh_Log(L"Ready swipe window turned off after %d failures", g_readyWindowFailures);
    }
}

// Windows' class must match the mod's in everything a window takes from it
// other than the window procedure, which the ready window is given.
bool SameSwipeWindowClass(HINSTANCE instance, WNDCLASSEXW& windows) {
    WNDCLASSEXW ours{sizeof(ours)};
    windows = {sizeof(windows)};
    const bool same = GetClassInfoExW(instance, kSwipeWindowClass, &windows) &&
        GetClassInfoExW(GetModuleHandleW(nullptr), kSwipeWindowClass, &ours) &&
        windows.style == ours.style && windows.cbWndExtra == ours.cbWndExtra &&
        windows.hCursor == ours.hCursor && windows.hbrBackground == ours.hbrBackground;
    if (!same && !g_classMismatchLogged) {
        g_classMismatchLogged = true;
        Wh_Log(L"Ready swipe window: not used, Windows' window class differs");
    }
    return same;
}

// Windows is creating a swipe window: hand out a ready one, or return null.
// `refused` is set when Windows' window procedure failed the creation, which
// then fails as it would have for a new window.
HWND HandOutReadyWindow(CREATESTRUCTW cs, DWORD band, bool& refused) {
    const DWORD thread = GetCurrentThreadId();
    if (!g_gestureThreadConfirmed.exchange(true) && g_gestureThread.exchange(thread) != thread) {
        // Any windows prepared at load are on another thread.
        CloseFreeReadyWindows();
    }
    const RECT rect{cs.x, cs.y, cs.x + cs.cx, cs.y + cs.cy};
    NoteSwipeRect(rect);
    SwipeWindowKind kind;
    kind.exStyle = cs.dwExStyle;
    kind.style = cs.style & ~WS_VISIBLE;
    kind.band = band;
    g_swipeKind = kind;
    WNDCLASSEXW windowsClass;
    if (!ReadyWindowUsable() || g_gestureThread != thread ||
        !SameSwipeWindowClass(cs.hInstance, windowsClass)) {
        return nullptr;
    }
    HWND window = nullptr;
    AcquireSRWLockExclusive(&g_readyLock);
    ReadyWindow* best = nullptr;
    for (auto& ready : g_readyWindows) {
        if (ready.inUse || !(ready.kind == kind) || !EqualRect(&ready.rect, &rect) ||
            !IsWindow(ready.window) ||
            GetWindowThreadProcessId(ready.window, nullptr) != thread ||
            !Untouched(ready)) continue;
        // The one released longest ago, so Windows has finished with it.
        if (!best || ready.released < best->released) best = &ready;
    }
    const WNDPROC procedure = windowsClass.lpfnWndProc;
    if (best) {
        best->inUse = true;
        best->procedure = reinterpret_cast<LONG_PTR>(procedure);
        best->swipe = g_swipeSerial;
        window = best->window;
        ++g_readyInUse;
    }
    ReleaseSRWLockExclusive(&g_readyLock);
    if (!window) return nullptr;

    // As user32 creates a window: Windows' procedure gets WM_NCCREATE, which
    // also sets the title, then WM_CREATE. This sets the window's base
    // procedure, as creating it with Windows' class would have, rather than
    // subclassing it: no mod code runs in the window, and a subclass that
    // another mod adds on top works as on Windows' own window.
    SetWindowLongPtrW(window, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(procedure));
    cs.lpszClass = kSwipeWindowClass;
    if (!CallWindowProcW(procedure, window, WM_NCCREATE, 0, reinterpret_cast<LPARAM>(&cs)) ||
        CallWindowProcW(procedure, window, WM_CREATE, 0, reinterpret_cast<LPARAM>(&cs)) == -1) {
        // As a failed creation: destroyed, with Windows' procedure attached.
        AcquireSRWLockExclusive(&g_readyLock);
        for (auto it = g_readyWindows.begin(); it != g_readyWindows.end(); ++it) {
            if (it->window != window) continue;
            g_readyWindows.erase(it);
            --g_readyInUse;
            break;
        }
        ReleaseSRWLockExclusive(&g_readyLock);
        g_destroyWindowOriginal(window);
        NoteReadyWindowFailure(L"Windows' window procedure refused it");
        refused = true;
        return nullptr;
    }
    // Like a new window: on top of its band, shown, not activated. A ready
    // window is already shown, only cloaked, so revealing it is cheap.
    SetWindowPos(window, HWND_TOP, rect.left, rect.top, rect.right - rect.left,
                 rect.bottom - rect.top, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    SetCloaked(window, false);
    return window;
}

// Windows is destroying a window: take it back if it is a ready one.
bool TakeBackReadyWindow(HWND window) {
    const DWORD thread = GetCurrentThreadId();
    if (!window || g_gestureThread != thread) return false;
    bool failed = false, keep = false, changed = false;
    AcquireSRWLockExclusive(&g_readyLock);
    for (auto it = g_readyWindows.begin(); it != g_readyWindows.end(); ++it) {
        if (!it->inUse || it->window != window) continue;
        // Windows destroying a window of the swipe it is setting up means its
        // setup failed.
        failed = g_initializingThread == thread && it->swipe == g_swipeSerial;
        --g_readyInUse;
        // Kept only while needed and unchanged: a window whose styles Windows
        // changed, or that another mod still has subclassed, is destroyed for
        // real (its subclasses see the usual destruction), like one that is
        // no longer needed.
        changed = !(CurrentStyles(window) == it->styles) ||
            GetWindowLongPtrW(window, GWLP_WNDPROC) != it->procedure;
        keep = ReadyWindowUsable() && !changed;
        if (keep) {
            it->inUse = false;
            it->released = GetTickCount64();
        } else {
            g_readyWindows.erase(it);
        }
        break;
    }
    ReleaseSRWLockExclusive(&g_readyLock);
    if (failed) NoteReadyWindowFailure(L"Windows' window setup failed");
    if (changed && !g_styleChangeLogged) {
        g_styleChangeLogged = true;
        Wh_Log(L"Ready swipe window: a window was changed during a swipe; such windows aren't reused");
    }
    if (!keep) return false;  // DestroyWindow destroys it

    // As user32 destroys a window: out of sight first (cloaked, staying
    // shown for the next swipe), then WM_DESTROY and WM_NCDESTROY, after which
    // Windows lets go of it.
    SetCloaked(window, true);
    const auto procedure = reinterpret_cast<WNDPROC>(GetWindowLongPtrW(window, GWLP_WNDPROC));
    CallWindowProcW(procedure, window, WM_DESTROY, 0, 0);
    CallWindowProcW(procedure, window, WM_NCDESTROY, 0, 0);
    SetWindowLongPtrW(window, 0, 0);
    // Back to its class's procedure, DefWindowProcW.
    SetWindowLongPtrW(window, GWLP_WNDPROC, GetClassLongPtrW(window, GCLP_WNDPROC));
    return true;
}

bool EnsureSwipeWindowClass() {
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = DefWindowProcW;
    wc.cbWndExtra = sizeof(void*);  // as Windows' class
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kSwipeWindowClass;
    // Registered for explorer.exe, apart from Windows' class (twinui.pcshell),
    // and kept after unload: it holds no mod code, and a reload reuses it.
    return RegisterClassExW(&wc) || GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
}

// On the gesture thread: create one ready window for the monitor and keep it.
void AddReadyWindow(const RECT& rect) {
    const SwipeWindowKind kind = g_swipeKind;
    // As Windows creates it, but not yet shown.
    HWND window = EnsureSwipeWindowClass() ? g_createWindowInBand(kind.exStyle,
        kSwipeWindowClass, nullptr, kind.style, rect.left, rect.top,
        rect.right - rect.left, rect.bottom - rect.top, nullptr, nullptr,
        GetModuleHandleW(nullptr), nullptr, kind.band) : nullptr;
    if (!window) {
        Wh_Log(L"Ready swipe window creation failed: %lu", GetLastError());
        return;
    }
    // Cloaked first, then shown; see the comment above kSwipeWindowClass.
    if (!SetCloaked(window, true)) {
        DestroyWindow(window);
        return;
    }
    SetWindowPos(window, nullptr, 0, 0, 0, 0, SWP_SHOWWINDOW | SWP_NOMOVE | SWP_NOSIZE |
                 SWP_NOZORDER | SWP_NOACTIVATE);
    bool kept = false;
    AcquireSRWLockExclusive(&g_readyLock);
    try {
        g_readyWindows.push_back({window, rect, kind, CurrentStyles(window)});
        kept = true;
    } catch (...) {}
    ReleaseSRWLockExclusive(&g_readyLock);
    if (!kept) DestroyWindow(window);
}

// After a swipe ends: drop windows for monitors no longer used and create at
// most one missing window, so each swipe end costs at most one creation.
void RefillReadyWindows() {
    if (!ReadyWindowUsable() || g_gestureThread != GetCurrentThreadId() ||
        !g_swipeRectCount) return;
    std::array<HWND, 16> destroy{};
    size_t destroyCount = 0;
    const RECT* missing = nullptr;
    AcquireSRWLockExclusive(&g_readyLock);
    for (auto it = g_readyWindows.begin(); it != g_readyWindows.end();) {
        bool used = false;
        for (size_t i = 0; i < g_swipeRectCount; ++i)
            used = used || EqualRect(&it->rect, &g_swipeRects[i]);
        used = used && it->kind == g_swipeKind;
        // A window made on another thread can't be used or destroyed here.
        if (!it->inUse && IsWindow(it->window) &&
            GetWindowThreadProcessId(it->window, nullptr) != GetCurrentThreadId()) {
            PostMessageW(it->window, WM_CLOSE, 0, 0);
            it = g_readyWindows.erase(it);
            continue;
        }
        // A destroyed window goes even if it was never given back.
        if (!IsWindow(it->window) || (!it->inUse && (!used || !Untouched(*it)))) {
            if (it->inUse) --g_readyInUse;
            else if (destroyCount < destroy.size()) destroy[destroyCount++] = it->window;
            it = g_readyWindows.erase(it);
        } else {
            ++it;
        }
    }
    for (size_t i = 0; i < g_swipeRectCount && !missing; ++i) {
        size_t have = 0;
        for (const auto& ready : g_readyWindows)
            if (ready.kind == g_swipeKind && EqualRect(&ready.rect, &g_swipeRects[i])) ++have;
        if (have < kReadyWindowsPerMonitor) missing = &g_swipeRects[i];
    }
    ReleaseSRWLockExclusive(&g_readyLock);
    for (size_t i = 0; i < destroyCount; ++i) DestroyWindow(destroy[i]);
    if (missing) AddReadyWindow(*missing);
}

// Unload or setting change, on any thread: close the windows not in use. A
// window Explorer is using stays with it; Windows' own cleanup destroys it.
void CloseFreeReadyWindows() {
    AcquireSRWLockExclusive(&g_readyLock);
    for (auto it = g_readyWindows.begin(); it != g_readyWindows.end();) {
        if (!it->inUse) {
            // DefWindowProcW destroys the window on its own thread.
            PostMessageW(it->window, WM_CLOSE, 0, 0);
            it = g_readyWindows.erase(it);
        } else {
            ++it;
        }
    }
    ReleaseSRWLockExclusive(&g_readyLock);
}

// Ready windows at load, so that the first swipe already uses them. Windows
// creates its swipe windows on the thread of Explorer's desktop shell window;
// the mod runs there through a temporary message hook. While Explorer starts,
// that window may not exist yet, so a timer retries once a second for a while.
// If the first swipe comes from another thread, HandOutReadyWindow closes
// these windows and the usual refill after each swipe takes over.
constexpr wchar_t kShellThreadWindowClass[] = L"ApplicationManager_DesktopShellWindow";
constexpr WPARAM kPrepareMagic = 0x46564453;
constexpr int kPrepareAttempts = 60;
UINT g_prepareMessage = 0;
PTP_TIMER g_prepareTimer = nullptr;
int g_prepareAttemptsMade = 0;  // timer callbacks only, which never overlap

// On the shell window's thread: two ready windows for each monitor.
void PrepareReadyWindowsHere() {
    const DWORD thread = GetCurrentThreadId();
    DWORD expected = 0;
    g_gestureThread.compare_exchange_strong(expected, thread);
    if (!ReadyWindowUsable() || g_gestureThread != thread) return;
    struct Monitors {
        std::array<RECT, 8> rects{};
        size_t count{};
    } monitors;
    EnumDisplayMonitors(nullptr, nullptr, [](HMONITOR monitor, HDC, LPRECT,
                                             LPARAM param) -> BOOL {
        auto* monitors = reinterpret_cast<Monitors*>(param);
        MONITORINFO info{sizeof(info)};
        if (GetMonitorInfoW(monitor, &info) && monitors->count < monitors->rects.size())
            monitors->rects[monitors->count++] = info.rcMonitor;
        return TRUE;
    }, reinterpret_cast<LPARAM>(&monitors));
    for (size_t i = 0; i < monitors.count; ++i) {
        size_t have = 0;
        AcquireSRWLockShared(&g_readyLock);
        for (const auto& ready : g_readyWindows)
            if (EqualRect(&ready.rect, &monitors.rects[i])) ++have;
        ReleaseSRWLockShared(&g_readyLock);
        for (; have < kReadyWindowsPerMonitor; ++have) AddReadyWindow(monitors.rects[i]);
    }
    Wh_Log(L"Ready swipe windows prepared for %zu monitor(s)", monitors.count);
}

LRESULT CALLBACK PrepareHookProc(int code, WPARAM wParam, LPARAM lParam) {
    const auto* message = reinterpret_cast<const CWPSTRUCT*>(lParam);
    if (code == HC_ACTION && message->message == g_prepareMessage &&
        message->wParam == kPrepareMagic) {
        PrepareReadyWindowsHere();
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

// Returns true when there is nothing more to try.
bool TryPrepareReadyWindows() {
    if (!ReadyWindowUsable() || g_gestureThreadConfirmed) return true;
    HWND shell = FindWindowW(kShellThreadWindowClass, nullptr);
    DWORD process = 0;
    const DWORD thread = shell ? GetWindowThreadProcessId(shell, &process) : 0;
    if (!thread) return false;
    if (process != GetCurrentProcessId()) return true;  // not the shell process
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, PrepareHookProc, nullptr, thread);
    if (!hook) return false;
    // Returns only after the hook procedure has finished, so no mod code is
    // left running on that thread once the hook is removed.
    SendMessageW(shell, g_prepareMessage, kPrepareMagic, 0);
    UnhookWindowsHookEx(hook);
    return true;
}

void ArmPrepareTimer(LONGLONG delayMs) {
    ULARGE_INTEGER due;
    due.QuadPart = static_cast<ULONGLONG>(-delayMs * 10000);  // relative
    FILETIME dueTime{due.LowPart, due.HighPart};
    SetThreadpoolTimer(g_prepareTimer, &dueTime, 0, 0);
}

void CALLBACK PrepareTimerCallback(PTP_CALLBACK_INSTANCE, void*, PTP_TIMER) {
    if (g_stopping || TryPrepareReadyWindows() || g_stopping) return;
    if (++g_prepareAttemptsMade < kPrepareAttempts) ArmPrepareTimer(1000);
    else Wh_Log(L"Ready swipe windows will be made after the first swipe");
}

void StartPreparingReadyWindows() {
    if (!ReadyWindowUsable()) return;
    g_prepareMessage = RegisterWindowMessageW(L"Windhawk_FasterVirtualDesktopSwitching_Prepare");
    if (!g_prepareMessage) return;
    g_prepareTimer = CreateThreadpoolTimer(PrepareTimerCallback, nullptr, nullptr);
    if (g_prepareTimer) ArmPrepareTimer(0);
}

void StopPreparingReadyWindows() {
    if (!g_prepareTimer) return;
    // g_stopping is already set, so callbacks that start from now on don't
    // re-arm; the second round cancels a re-arm that raced with the first.
    for (int i = 0; i < 2; ++i) {
        SetThreadpoolTimer(g_prepareTimer, nullptr, 0, 0);
        WaitForThreadpoolTimerCallbacks(g_prepareTimer, TRUE);
    }
    CloseThreadpoolTimer(g_prepareTimer);
    g_prepareTimer = nullptr;
}

HRESULT (*g_switchByHotkeyOriginal)(void*, int);
HRESULT (*g_switchWithAnimationOriginal)(void*, void*);
HRESULT (*g_initializeGestureOriginal)(void*, unsigned int);
void (*g_gestureCleanupOriginal)(void*, unsigned int);

// Windows creates its swipe windows (one per monitor) while it sets up a
// swipe, passing its window object as the creation parameter. Keyboard and
// animated switches use another class; ready windows are for swipes only.
HWND WINAPI CreateWindowInBandHook(DWORD exStyle, LPCWSTR className, LPCWSTR title,
                                   DWORD style, int x, int y, int width, int height,
                                   HWND parent, HMENU menu, HINSTANCE instance,
                                   LPVOID param, DWORD band) {
    if (g_initializingThread.load(std::memory_order_relaxed) == GetCurrentThreadId() &&
        !IS_INTRESOURCE(className) && wcscmp(className, kSwipeWindowClass) == 0 &&
        param && !parent && !menu && (style & WS_VISIBLE)) {
        const CREATESTRUCTW cs{param, instance, menu, parent, height, width, y, x,
                               static_cast<LONG>(style), title, className, exStyle};
        bool refused = false;
        if (HWND window = HandOutReadyWindow(cs, band, refused)) return window;
        if (refused) {
            // Not created a second time: Windows' object was already set up
            // and torn down once.
            SetLastError(ERROR_GEN_FAILURE);
            return nullptr;
        }
    }
    return g_createWindowInBandOriginal(exStyle, className, title, style, x, y, width,
                                        height, parent, menu, instance, param, band);
}

BOOL WINAPI DestroyWindowHook(HWND window) {
    if (g_readyInUse.load(std::memory_order_relaxed) && TakeBackReadyWindow(window))
        return TRUE;
    return g_destroyWindowOriginal(window);
}

// GPU wallpaper scaling; see WallpaperPaint. Only for swipes (operation 5)
// does Windows also clip the thumbnail, and then to the same rectangle it
// scales the content to, so the clip cuts nothing more with a smaller surface
// than with a full one; other operations don't clip.
// The rectangle is passed by value, as declared, so that each architecture's
// calling convention places the arguments after it correctly.
using WallpaperHelperFunction = HRESULT(*)(void*, void*, void*, void*, RECT, void**);
using CreateCustomPaintFunction = HRESULT(*)(void*, void*, SIZE, int, REFIID, void**);
using StretchBltFunction = BOOL(WINAPI*)(HDC, int, int, int, int, HDC, int, int, int,
                                         int, DWORD);
WallpaperHelperFunction g_wallpaperHelperOriginal = nullptr;
CreateCustomPaintFunction g_createCustomPaintOriginal = nullptr;
StretchBltFunction g_stretchBltOriginal = nullptr;

// The positions for which the helper draws the whole image once (Fill, Fit,
// Stretch, Center). Tile and Span draw it otherwise, so their surfaces keep
// the screen's size.
bool WallpaperDrawnWhole() {
    constexpr wchar_t kKey[] = L"Control Panel\\Desktop";
    wchar_t style[8]{}, tile[8]{};
    DWORD size = sizeof(style);
    if (RegGetValueW(HKEY_CURRENT_USER, kKey, L"WallpaperStyle", RRF_RT_REG_SZ, nullptr,
                     style, &size) != ERROR_SUCCESS) return false;
    size = sizeof(tile);
    if (RegGetValueW(HKEY_CURRENT_USER, kKey, L"TileWallpaper", RRF_RT_REG_SZ, nullptr,
                     tile, &size) != ERROR_SUCCESS) tile[0] = L'\0';
    const int position = _wtoi(style);
    return (position == 0 && _wtoi(tile) == 0) || position == 2 || position == 6 ||
        position == 10;
}

HRESULT WallpaperHelperHook(void* self, void* parent, void* desktop, void* path,
                            RECT rect, void** result) {
    // One helper call at a time owns the paint state; another thread passes
    // through unchanged.
    DWORD idle = 0;
    if (!g_paintThread.compare_exchange_strong(idle, GetCurrentThreadId()))
        return g_wallpaperHelperOriginal(self, parent, desktop, path, rect, result);
    g_paint = WallpaperPaint{};
    g_paint.allowed = g_gpuWallpaperScalingSupported && g_wallpaperDrawChecked &&
        g_fasterSwipeStart && !g_stopping && WallpaperDrawnWhole();
    const HRESULT hr = g_wallpaperHelperOriginal(self, parent, desktop, path, rect, result);
    g_paintThread = 0;
    if (g_paint.smaller && (g_paint.scale || g_paint.draws != 1)) {
        // The surface was made smaller but the drawing wasn't the one scaled
        // draw, so this preview was wrong. Don't do it again.
        g_gpuWallpaperScalingSupported = false;
        Wh_Log(L"GPU wallpaper scaling turned off: Windows drew the wallpaper differently");
    } else if (!g_paint.smaller && !g_wallpaperDrawChecked && SUCCEEDED(hr) &&
               g_paint.surfaces == 1 && g_paint.draws == 1 && g_paint.wholeImage) {
        g_wallpaperDrawChecked = true;
        Wh_Log(L"GPU wallpaper scaling: Windows' wallpaper draw checks out");
    }
    return hr;
}

// Windows asks for a surface the size of the screen. When the image is
// smaller, ask for one at the image's resolution with the screen's aspect
// ratio; the thumbnail scales it to the same rectangle.
HRESULT CreateCustomPaintHook(void* self, void* parent, SIZE size, int flags,
                              REFIID riid, void** result) {
    const uintptr_t caller = reinterpret_cast<uintptr_t>(__builtin_return_address(0));
    if (caller < g_targetFunctionStart || caller >= g_targetFunctionEnd ||
        g_paintThread.load() != GetCurrentThreadId()) {
        return g_createCustomPaintOriginal(self, parent, size, flags, riid, result);
    }
    ++g_paint.surfaces;
    if (g_paint.allowed && g_paint.surfaces == 1 &&
        g_paint.bitmap.cx > 0 && g_paint.bitmap.cy > 0 && size.cx > 0 && size.cy > 0) {
        const double scale = std::max(
            static_cast<double>(g_paint.bitmap.cx) / size.cx,
            static_cast<double>(g_paint.bitmap.cy) / size.cy);
        if (scale < 0.9) {
            // Keep the screen's aspect ratio: the width sets the scale, and
            // the height rounds up so the picture always reaches the bottom.
            SIZE surface{std::max(1L, std::lround(size.cx * scale)), 0};
            const double exact = static_cast<double>(surface.cx) / size.cx;
            surface.cy = std::max(1L, static_cast<LONG>(std::ceil(size.cy * exact - 1e-6)));
            const HRESULT hr = g_createCustomPaintOriginal(self, parent, surface, flags,
                                                           riid, result);
            if (SUCCEEDED(hr)) {
                g_paint.smaller = true;
                g_paint.scale = exact;
                return hr;
            }
            Wh_Log(L"Smaller wallpaper surface failed: 0x%08lX",
                   static_cast<unsigned long>(hr));
        }
    }
    return g_createCustomPaintOriginal(self, parent, size, flags, riid, result);
}

// The helper's one draw: the whole image (from 0,0) into the screen-sized
// rectangle that Windows computed. Scale that rectangle to the surface.
BOOL WINAPI StretchBltHook(HDC target, int x, int y, int width, int height, HDC source,
                           int sourceX, int sourceY, int sourceWidth, int sourceHeight,
                           DWORD rop) {
    if (g_paintThread.load(std::memory_order_relaxed) != GetCurrentThreadId()) {
        return g_stretchBltOriginal(target, x, y, width, height, source, sourceX,
                                    sourceY, sourceWidth, sourceHeight, rop);
    }
    ++g_paint.draws;
    const bool wholeImage = rop == SRCCOPY && !sourceX && !sourceY &&
        sourceWidth == g_paint.bitmap.cx && sourceHeight == g_paint.bitmap.cy &&
        sourceWidth > 0 && sourceHeight > 0;
    g_paint.wholeImage = g_paint.wholeImage || wholeImage;
    if (!g_paint.scale || !wholeImage) {
        return g_stretchBltOriginal(target, x, y, width, height, source, sourceX,
                                    sourceY, sourceWidth, sourceHeight, rop);
    }
    const double s = g_paint.scale;
    g_paint.scale = 0;
    const int left = static_cast<int>(std::floor(x * s));
    const int top = static_cast<int>(std::floor(y * s));
    const int right = static_cast<int>(std::ceil((static_cast<double>(x) + width) * s));
    const int bottom = static_cast<int>(std::ceil((static_cast<double>(y) + height) * s));
    return g_stretchBltOriginal(target, left, top, right - left, bottom - top, source,
                                sourceX, sourceY, sourceWidth, sourceHeight, rop);
}

// Right after Explorer starts, the desktop window may not exist yet when the
// mod loads, so walks fall back until the next scan. Keyboard and animated
// switches have no end-of-swipe cleanup, so they rescan after a fallback.
void RescanDesktopWindowsAfterFallback() {
    if (g_fasterSwipeStart && g_desktopWindowsScanned.load() == 0) ScanDesktopWindows();
}

// A transition start also counts as activity, so background extraction stays
// out of the way of the switch that is beginning. Keyboard and animated
// switches have no end signal here, so their quiet period also restarts when
// the synchronous part of the switch returns.
HRESULT SwitchByHotkeyHook(void* self, int direction) {
    NoteActivity();
    RequestLowLatencyBoost();
    const HRESULT hr = g_switchByHotkeyOriginal(self, direction);
    NoteActivity();
    RescanDesktopWindowsAfterFallback();
    return hr;
}

HRESULT SwitchWithAnimationHook(void* self, void* desktop) {
    NoteActivity();
    RequestLowLatencyBoost();
    const HRESULT hr = g_switchWithAnimationOriginal(self, desktop);
    NoteActivity();
    RescanDesktopWindowsAfterFallback();
    return hr;
}

// A swipe runs from here until its cleanup after the end animation. Without
// the cleanup hook there is no end signal, so the transition is not tracked.
HRESULT InitializeGestureHook(void* self, unsigned int operation) {
    NoteActivity();
    RequestLowLatencyBoost();
    const bool track = g_gestureCleanupOriginal != nullptr;
    if (track) {
        g_transitionStart = GetTickCount64();
        g_transitionActive = true;
    }
    g_initializingThread = GetCurrentThreadId();
    ++g_swipeSerial;
    g_swipeRectCount = 0;
    const HRESULT hr = g_initializeGestureOriginal(self, operation);
    g_initializingThread = 0;
    if (track && FAILED(hr)) g_transitionActive = false;
    return hr;
}

// Windows also calls this at the start of a gesture to discard the previous
// one; only a cleanup outside gesture initialization ends the transition.
void GestureCleanupHook(void* self, unsigned int reason) {
    g_gestureCleanupOriginal(self, reason);
    if (g_initializingThread.load() == GetCurrentThreadId()) return;
    g_transitionActive = false;
    // The quiet period now counts from the end of the animation.
    NoteActivity();
    if (g_workEvent) SetEvent(g_workEvent);
    // The swipe is over; prepare for the next one.
    RefillReadyWindows();
    if (g_fasterSwipeStart &&
        GetTickCount64() - g_desktopWindowsScanned.load() >= kDesktopWindowRescanMs) {
        ScanDesktopWindows();
    }
}

// Return true for the shell process, including early Explorer startup before
// its shell window exists. Separate folder processes are skipped once known.
bool IsOrMayBecomeShellExplorer() {
    HWND shellWindow = GetShellWindow();
    if (!shellWindow) {
        return true;
    }

    DWORD shellProcessId = 0;
    GetWindowThreadProcessId(shellWindow, &shellProcessId);
    return shellProcessId == GetCurrentProcessId();
}

// Obtain a function's exact primary code range from the unwind table.
bool GetFunctionRange(void* function, uintptr_t& start, uintptr_t& end) {
    DWORD64 imageBase = 0;
    PRUNTIME_FUNCTION runtimeFunction = RtlLookupFunctionEntry(
        reinterpret_cast<DWORD64>(function), &imageBase, nullptr);
    if (!runtimeFunction || !imageBase) return false;
    const uintptr_t functionStart =
        static_cast<uintptr_t>(imageBase + runtimeFunction->BeginAddress);
#if defined(__aarch64__) || defined(_M_ARM64)
    // ARM64 entries store a length, not an end address, in 4-byte units:
    // inline for packed unwind data (Flag 1 or 2), otherwise in the first 18
    // bits of the .xdata record that UnwindData points to (Flag 0). Flag 3 is
    // reserved, so the range is unknown and the feature stays off.
    const DWORD unwindData = runtimeFunction->UnwindData;
    const DWORD flag = unwindData & 3;
    DWORD length = 0;
    if (flag == 1 || flag == 2) {
        length = ((unwindData >> 2) & 0x7FF) * 4;
    } else if (flag == 0) {
        const DWORD header =
            *reinterpret_cast<const DWORD*>(imageBase + unwindData);
        length = (header & 0x3FFFF) * 4;
    }
    if (!length) return false;
    const uintptr_t functionEnd = functionStart + length;
#else
    const uintptr_t functionEnd =
        static_cast<uintptr_t>(imageBase + runtimeFunction->EndAddress);
#endif
    const uintptr_t symbolAddress = reinterpret_cast<uintptr_t>(function);
    if (symbolAddress < functionStart || symbolAddress >= functionEnd ||
        functionEnd - functionStart > 0x4000) {
        return false;
    }
    start = functionStart;
    end = functionEnd;
    return true;
}

// Following Windows' code from a function to what it calls, for the checks
// below. Every read stays inside the module's image.
struct ModuleImage {
    const BYTE* base{};
    size_t size{};
    bool Contains(uintptr_t p, size_t n) const {
        const auto b = reinterpret_cast<uintptr_t>(base);
        return p >= b && n <= size && p - b <= size - n;
    }
};

ModuleImage ImageOf(HMODULE module) {
    const auto* base = reinterpret_cast<const BYTE*>(module);
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    return {base, nt->OptionalHeader.SizeOfImage};
}

// The name of the function imported through an import address table slot,
// from the regular or the delay-load import table.
const char* ImportName(const ModuleImage& image, uintptr_t slot) {
    // One DLL's slots and their names, given as image offsets.
    auto find = [&](DWORD slotsOffset, DWORD namesOffset) -> const char* {
        if (!slotsOffset || !namesOffset) return nullptr;
        const auto* slots = reinterpret_cast<const IMAGE_THUNK_DATA*>(image.base + slotsOffset);
        const auto* names = reinterpret_cast<const IMAGE_THUNK_DATA*>(image.base + namesOffset);
        for (size_t i = 0; image.Contains(reinterpret_cast<uintptr_t>(&names[i]), sizeof(names[i])) &&
                           names[i].u1.AddressOfData; ++i) {
            if (reinterpret_cast<uintptr_t>(&slots[i]) != slot) continue;
            if (IMAGE_SNAP_BY_ORDINAL(names[i].u1.Ordinal)) return "";
            const auto* byName = reinterpret_cast<const IMAGE_IMPORT_BY_NAME*>(
                image.base + names[i].u1.AddressOfData);
            return image.Contains(reinterpret_cast<uintptr_t>(byName), sizeof(*byName)) ?
                byName->Name : "";
        }
        return nullptr;
    };
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(
        image.base + reinterpret_cast<const IMAGE_DOS_HEADER*>(image.base)->e_lfanew);
    const auto* directories = nt->OptionalHeader.DataDirectory;
    if (const DWORD offset = directories[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress) {
        for (const auto* d = reinterpret_cast<const IMAGE_IMPORT_DESCRIPTOR*>(image.base + offset);
             image.Contains(reinterpret_cast<uintptr_t>(d), sizeof(*d)) && d->Name; ++d) {
            if (const char* name = find(d->FirstThunk, d->OriginalFirstThunk)) return name;
        }
    }
    if (const DWORD offset = directories[IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT].VirtualAddress) {
        for (const auto* d = reinterpret_cast<const IMAGE_DELAYLOAD_DESCRIPTOR*>(image.base + offset);
             image.Contains(reinterpret_cast<uintptr_t>(d), sizeof(*d)) && d->DllNameRVA; ++d) {
            if (!d->Attributes.RvaBased) continue;
            if (const char* name = find(d->ImportAddressTableRVA, d->ImportNameTableRVA))
                return name;
        }
    }
    return "";
}

// One instruction as Windhawk disassembles it, in lowercase with a single
// space after the mnemonic, e.g. "call [0x7ff8...]" (x64) or "bl 0x1804e6688"
// (ARM64). Empty when the address is outside the image or can't be decoded.
std::string Instruction(const ModuleImage& image, uintptr_t address, size_t& length) {
    WH_DISASM_RESULT result{};
    length = 0;
    if (!image.Contains(address, 16) ||
        !Wh_Disasm(reinterpret_cast<void*>(address), &result) || !result.length) return {};
    length = result.length;
    std::string text(result.text, strnlen(result.text, sizeof(result.text)));
    for (char& c : text) c = c == '\t' ? ' ' : static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return text;
}

// A function's instructions, each followed by ';'. Empty if any fails.
std::string FunctionText(const ModuleImage& image, uintptr_t start, uintptr_t end) {
    std::string text;
    for (uintptr_t p = start; p < end;) {
        size_t length = 0;
        const std::string instruction = Instruction(image, p, length);
        if (!length) return {};
        text += instruction;
        text += ';';
        p += length;
    }
    return text;
}

// The import a direct call reaches: x64 "call [slot]", or ARM64 "bl stub"
// where the stub is "adrp x16, page; ldr x16, [x16, #offset]; br x16".
const char* CalledImport(const ModuleImage& image, const std::string& call) {
    unsigned long long slot = 0, offset = 0;
    size_t length = 0;
    if (sscanf(call.c_str(), "call [0x%llx]", &slot) == 1) return ImportName(image, slot);
    if (sscanf(call.c_str(), "bl 0x%llx", &slot) != 1) return "";
    uintptr_t stub = slot;
    if (sscanf(Instruction(image, stub, length).c_str(), "adrp x16, 0x%llx", &slot) != 1 ||
        sscanf(Instruction(image, stub + 4, length).c_str(), "ldr x16, [x16, #0x%llx]",
               &offset) != 1 ||
        Instruction(image, stub + 8, length) != "br x16") return "";
    return ImportName(image, slot + offset);
}

// What a compiler thunk that only moves registers jumps to, or the address
// itself when it isn't one.
uintptr_t ThroughThunk(const ModuleImage& image, uintptr_t address) {
    uintptr_t p = address;
    for (int i = 0; i < 5; ++i) {
        size_t length = 0;
        const std::string text = Instruction(image, p, length);
        unsigned long long target = 0;
        if (sscanf(text.c_str(), "jmp 0x%llx", &target) == 1 ||
            sscanf(text.c_str(), "b 0x%llx", &target) == 1) return target;
        if (text.rfind("mov ", 0) != 0 || text.find_first_of("[#") != std::string::npos ||
            text.find("0x") != std::string::npos) break;
        p += length;
    }
    return address;
}

// Windows' code reduced to what the checks look at: calls, with the import
// they reach and the addresses loaded into the first two argument registers,
// and branches taken when the previous call returned zero.
struct CodeStep {
    bool call{};
    const char* import{};  // a call's import, "" for none
    uintptr_t args[2]{};
    uintptr_t target{};    // a branch's destination
};

std::vector<CodeStep> CodeSteps(const ModuleImage& image, uintptr_t start, uintptr_t end) {
#if defined(__aarch64__) || defined(_M_ARM64)
    const char* argumentRegisters[2] = {"x0", "x1"};
#else
    const char* argumentRegisters[2] = {"rcx", "rdx"};
#endif
    std::vector<CodeStep> steps;
    std::vector<std::pair<std::string, uintptr_t>> known;  // register addresses
    auto value = [&](const std::string& reg) -> uintptr_t {
        for (const auto& [name, address] : known) if (name == reg) return address;
        return 0;
    };
    auto set = [&](const std::string& reg, uintptr_t address) {
        for (auto it = known.begin(); it != known.end(); ++it)
            if (it->first == reg) { known.erase(it); break; }
        if (address) known.emplace_back(reg, address);
    };
    std::string previous;
    for (uintptr_t p = start; p < end;) {
        size_t length = 0;
        const std::string text = Instruction(image, p, length);
        if (!length) break;
        p += length;
        char reg[8] = {}, source[8] = {};
        unsigned long long a = 0;
        if (sscanf(text.c_str(), "lea %7[a-z0-9], [0x%llx]", reg, &a) == 2 ||
            sscanf(text.c_str(), "adrp %7[a-z0-9], 0x%llx", reg, &a) == 2) {
            set(reg, a);
        } else if (sscanf(text.c_str(), "add %7[a-z0-9], %7[a-z0-9], #0x%llx", reg, source, &a) == 3) {
            const uintptr_t base = value(source);
            set(reg, base ? base + a : 0);
        } else if (text.rfind("call ", 0) == 0 || text.rfind("bl ", 0) == 0) {
            steps.push_back({true, CalledImport(image, text),
                             {value(argumentRegisters[0]), value(argumentRegisters[1])}});
            known.clear();
        } else if ((sscanf(text.c_str(), "jz 0x%llx", &a) == 1 &&
                    (previous == "test rax, rax" || previous == "test eax, eax")) ||
                   sscanf(text.c_str(), "cbz x0, 0x%llx", &a) == 1 ||
                   sscanf(text.c_str(), "cbz w0, 0x%llx", &a) == 1) {
            steps.push_back({false, "", {}, static_cast<uintptr_t>(a)});
        } else if (sscanf(text.c_str(), "%*s %7[a-z0-9]", reg) == 1 &&
                   text.rfind("st", 0) != 0 && text.rfind("cmp ", 0) != 0 &&
                   text.rfind("test ", 0) != 0) {
            // Anything else may overwrite its first operand.
            std::string name = reg;
            if (name[0] == 'w') name[0] = 'x';
            if (name.size() == 3 && name[0] == 'e') name[0] = 'r';
            set(name, 0);
        }
        previous = text;
    }
    return steps;
}

// The desktop window shortcut remembers windows with kDesktopWindowProperty,
// and the filter skips hidden windows. Windows' walk (EnumWindows) must use a
// callback that first reads exactly that property, then checks visibility,
// and ignores a window without the property and a hidden one alike. Calls
// into the module itself before that, such as stack protection, are allowed.
bool CheckDesktopWalk(HMODULE module) {
    if (!g_backgroundFunctionStart) return false;
    const ModuleImage image = ImageOf(module);
    for (const auto& walk : CodeSteps(image, g_backgroundFunctionStart, g_backgroundFunctionEnd)) {
        if (!walk.call || strcmp(walk.import, "EnumWindows") != 0) continue;
        const uintptr_t callback = ThroughThunk(image, walk.args[0]);
        uintptr_t start = 0, end = 0;
        if (!GetFunctionRange(reinterpret_cast<void*>(callback), start, end)) return false;
        const auto steps = CodeSteps(image, callback, std::min(end, callback + 0x200));
        size_t i = 0;
        while (i < steps.size() && steps[i].call && !*steps[i].import) ++i;
        if (steps.size() < i + 4) return false;
        const CodeStep &property = steps[i], &noProperty = steps[i + 1],
                       &visible = steps[i + 2], &hidden = steps[i + 3];
        return property.call && strcmp(property.import, "GetPropW") == 0 &&
            image.Contains(property.args[1], sizeof(kDesktopWindowProperty)) &&
            memcmp(reinterpret_cast<const void*>(property.args[1]), kDesktopWindowProperty,
                   sizeof(kDesktopWindowProperty)) == 0 &&
            !noProperty.call && visible.call && strcmp(visible.import, "IsWindowVisible") == 0 &&
            !hidden.call && hidden.target == noProperty.target;
    }
    return false;
}

// GPU wallpaper scaling relies on the thumbnail scaling its content by
// rectangle size / content size, with the content size at +0x18 (width) and
// +0x1c (height): each is converted and divided into the rectangle's.
bool CheckThumbnailScaling(HMODULE module, void* setRect) {
    uintptr_t start = 0, end = 0;
    if (!GetFunctionRange(setRect, start, end)) return false;
    const std::string code = FunctionText(ImageOf(module), start, end);
#if defined(__aarch64__) || defined(_M_ARM64)
    static const std::regex scaling(
        R"(ldp (w\d+), (w\d+), \[x\d+, #0x18\];(?:[^;]*;){0,3}scvtf (d\d+), \1;)"
        R"((?:[^;]*;){0,3}fdiv d\d+, d\d+, \3;(?:[^;]*;){0,3}scvtf (d\d+), \2;)"
        R"((?:[^;]*;){0,4}fdiv d\d+, d\d+, \4;)");
#else
    static const std::regex scaling(
        R"(movd (xmm\d+), dword ptr \[(\w+)\+0x18\];cvtdq2pd \1, \1;(?:[^;]*;){0,2})"
        R"(divsd xmm\d+, \1;movd (xmm\d+), dword ptr \[\2\+0x1c\];cvtdq2pd \3, \3;)"
        R"((?:[^;]*;){0,2}divsd xmm\d+, \3;)");
#endif
    return !code.empty() && std::regex_search(code, scaling);
}

// GPU wallpaper scaling needs the factory to take the size by value, as its
// symbol declares, and the thumbnail to scale content as checked above. How
// the helper draws is checked on its first call; see WallpaperHelperHook.
void SetUpGpuWallpaperScaling(void* helper) {
    g_twinui = LoadLibraryExW(L"twinui.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_twinui) {
        Wh_Log(L"GPU wallpaper scaling: unavailable (twinui.dll %lu)", GetLastError());
        return;
    }
    void *createCustomPaint = nullptr, *setRect = nullptr;
    WindhawkUtils::SYMBOL_HOOK twinuiDllHooks[] = {
        {{L"public: virtual long __cdecl CSwitchThumbnailFactory::CreateCustomPaintThumbnail(struct IDCompThumbnail *,struct tagSIZE,enum CustomPaintThumbnailFlags,struct _GUID const &,void * *)"},
         &createCustomPaint, nullptr, true},
        {{L"protected: virtual long __cdecl CDCompAbstractThumbnail::SetRect(struct tagRECT const &,enum DCompThumbnailAnimation,struct IUIAnimationStoryboardEventHandler2 *)"},
         &setRect, nullptr, true},
    };
    if (!WindhawkUtils::HookSymbols(g_twinui, twinuiDllHooks,
                                    ARRAYSIZE(twinuiDllHooks))) {
        Wh_Log(L"GPU wallpaper scaling: symbols not found");
    }
    bool layoutOk = false;
    try {
        layoutOk = createCustomPaint && setRect && CheckThumbnailScaling(g_twinui, setRect);
    } catch (...) {
        layoutOk = false;
    }
    HMODULE gdi32 = GetModuleHandleW(L"gdi32.dll");
    void* stretchBlt = gdi32 ? reinterpret_cast<void*>(GetProcAddress(gdi32, "StretchBlt")) : nullptr;
    if (layoutOk && stretchBlt &&
        Wh_SetFunctionHook(helper, reinterpret_cast<void*>(WallpaperHelperHook),
                           reinterpret_cast<void**>(&g_wallpaperHelperOriginal)) &&
        Wh_SetFunctionHook(createCustomPaint, reinterpret_cast<void*>(CreateCustomPaintHook),
                           reinterpret_cast<void**>(&g_createCustomPaintOriginal)) &&
        Wh_SetFunctionHook(stretchBlt, reinterpret_cast<void*>(StretchBltHook),
                           reinterpret_cast<void**>(&g_stretchBltOriginal))) {
        g_gpuWallpaperScalingSupported = true;
    }
    // A partial set of hooks stays harmless: each passes through on its own.
    Wh_Log(L"GPU wallpaper scaling: %ls", g_gpuWallpaperScalingSupported ? L"available" :
           layoutOk ? L"unavailable (hooks)" : L"unavailable (Windows code differs)");
}

void ResolveVirtualDesktopSymbols() {
    void* targetFunction = nullptr;
    void* backgroundFunction = nullptr;
    void *switchByHotkey = nullptr, *switchWithAnimation = nullptr,
         *initializeContext = nullptr, *cleanup = nullptr;
    // Every address is resolved first; hooks are set below, after the code checks.
    // twinui.pcshell.dll
    WindhawkUtils::SYMBOL_HOOK twinuiPcshellHooks[] = {
        {
            {
                L"protected: long __cdecl VirtualDesktopGestureWindow::MakeBackgroundThumbnailFromThumbnailCache(struct IDCompThumbnail *,struct IVirtualDesktop *,struct HSTRING__ *,struct tagRECT,struct IDCompThumbnail * *)",
            },
            &targetFunction,
            nullptr,
            true,
        },
        {
            {
                L"protected: long __cdecl VirtualDesktopGestureWindow::MakeBackgroundThumbnail(struct IDCompThumbnail *,class CCoSimpleArray<class Microsoft::WRL::ComPtr<struct IDCompThumbnail>,4294967294,class CSimpleArrayStandardCompareHelper<class Microsoft::WRL::ComPtr<struct IDCompThumbnail> > > &,struct IDCompThumbnail * *)",
            },
            &backgroundFunction,
            nullptr,
            true,
        },
        {{L"private: long __cdecl CVirtualDesktopHotkeyHandler::InvokeSwitchDesktopWithAnimation(enum VirtualDesktopSwitchDirection)"},
         &switchByHotkey, nullptr, true},
        {{L"public: virtual long __cdecl CVirtualDesktopManager::SwitchDesktopWithAnimation(struct IVirtualDesktop *)"},
         &switchWithAnimation, nullptr, true},
        {{L"private: long __cdecl VirtualDesktopGestureHandler::InitializeContext(unsigned int)"},
         &initializeContext, nullptr, true},
        {{L"public: virtual void __cdecl VirtualDesktopGestureHandler::Cleanup(unsigned int)"},
         &cleanup, nullptr, true},
    };

    // Windhawk stores one symbol cache entry per module for the mod.
    if (!WindhawkUtils::HookSymbols(
            g_twinuiPcShell, twinuiPcshellHooks,
            ARRAYSIZE(twinuiPcshellHooks))) {
        Wh_Log(L"Failed to resolve one or more virtual desktop symbols");
    }

    auto hook = [](void* target, void* detour, void* original) {
        auto** slot = static_cast<void**>(original);
        if (!target || !Wh_SetFunctionHook(target, detour, slot)) *slot = nullptr;
    };
    hook(switchByHotkey, reinterpret_cast<void*>(SwitchByHotkeyHook), &g_switchByHotkeyOriginal);
    hook(switchWithAnimation, reinterpret_cast<void*>(SwitchWithAnimationHook),
         &g_switchWithAnimationOriginal);
    hook(initializeContext, reinterpret_cast<void*>(InitializeGestureHook),
         &g_initializeGestureOriginal);
    hook(cleanup, reinterpret_cast<void*>(GestureCleanupHook), &g_gestureCleanupOriginal);
    // The ready window needs both ends of a swipe, and window creation and
    // destruction.
    if (g_initializeGestureOriginal && g_gestureCleanupOriginal) {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        g_createWindowInBand = reinterpret_cast<CreateWindowInBandFunction>(
            GetProcAddress(user32, "CreateWindowInBand"));
        hook(reinterpret_cast<void*>(g_createWindowInBand),
             reinterpret_cast<void*>(CreateWindowInBandHook), &g_createWindowInBandOriginal);
        hook(reinterpret_cast<void*>(GetProcAddress(user32, "DestroyWindow")),
             reinterpret_cast<void*>(DestroyWindowHook), &g_destroyWindowOriginal);
    }
    g_readyWindowSupported = g_createWindowInBandOriginal && g_destroyWindowOriginal;
    Wh_Log(L"Ready swipe window: %ls", g_readyWindowSupported ? L"available" :
           L"unavailable (hooks)");

    if (!backgroundFunction ||
        !GetFunctionRange(backgroundFunction, g_backgroundFunctionStart,
                          g_backgroundFunctionEnd)) {
        g_backgroundFunctionStart = g_backgroundFunctionEnd = 0;
    }
    try {
        g_desktopShortcutSupported = CheckDesktopWalk(g_twinuiPcShell);
    } catch (...) {
        g_desktopShortcutSupported = false;
    }
    Wh_Log(L"Desktop window search: %ls", g_desktopShortcutSupported ? L"available" :
           L"unavailable (Windows code differs)");

    if (!targetFunction) {
        Wh_Log(L"Failed to resolve the virtual desktop wallpaper helper");
    } else if (!GetFunctionRange(targetFunction, g_targetFunctionStart,
                                 g_targetFunctionEnd)) {
        Wh_Log(L"Resolved an invalid virtual desktop helper range");
    } else {
        SetUpGpuWallpaperScaling(targetFunction);
    }
}

// Independent of the thumbnail cache and its worker: the filter keeps no state.
bool HookHiddenWindowFilter() {
    if (!g_desktopShortcutSupported) return false;
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    void* enumWindows = user32 ?
        reinterpret_cast<void*>(GetProcAddress(user32, "EnumWindows")) : nullptr;
    const bool hooked = enumWindows &&
        Wh_SetFunctionHook(enumWindows, reinterpret_cast<void*>(EnumWindowsHook),
                           reinterpret_cast<void**>(&g_enumWindowsOriginal));
    if (!hooked) g_enumWindowsOriginal = nullptr;
    Wh_Log(L"Desktop window search hook: %ls", hooked ? L"installed" : L"unavailable");
    return hooked;
}

// Wallpaper file lookup. On every swipe, Windows' wallpaper helper turns the
// wallpaper's path into a Shell item, which is comparatively slow. The item only
// names the file, so the result is kept per path and file version and the same
// item is handed out again. Only calls from that helper are affected.
using ParseNameFunction = HRESULT(WINAPI*)(PCWSTR, IBindCtx*, REFIID, void**);
ParseNameFunction g_parseNameOriginal = nullptr;
struct ParsedItem {
    std::wstring path;
    FileStamp stamp;
    IShellItem* item{};
};
std::array<ParsedItem, 8> g_parsedItems;  // ring; guarded by g_parsedLock
size_t g_parsedNext = 0;
SRWLOCK g_parsedLock = SRWLOCK_INIT;

__attribute__((noinline))
HRESULT WINAPI ParseNameHook(PCWSTR name, IBindCtx* bindContext, REFIID riid,
                             void** result) {
    const uintptr_t caller =
        reinterpret_cast<uintptr_t>(__builtin_return_address(0));
    if (caller < g_targetFunctionStart || caller >= g_targetFunctionEnd ||
        g_stopping || !name || !result) {
        return g_parseNameOriginal(name, bindContext, riid, result);
    }
    std::wstring path;
    FileStamp stamp{};
    try {
        path = name;
    } catch (...) {
        return g_parseNameOriginal(name, bindContext, riid, result);
    }
    if (!ReadFileStamp(path, stamp)) return g_parseNameOriginal(name, bindContext, riid, result);

    IShellItem* known = nullptr;
    AcquireSRWLockShared(&g_parsedLock);
    for (const auto& entry : g_parsedItems) {
        if (entry.item && entry.stamp == stamp && _wcsicmp(entry.path.c_str(), name) == 0) {
            known = entry.item;
            known->AddRef();
            break;
        }
    }
    ReleaseSRWLockShared(&g_parsedLock);
    if (known) {
        const HRESULT hr = known->QueryInterface(riid, result);
        known->Release();
        if (SUCCEEDED(hr)) return hr;
    }

    const HRESULT hr = g_parseNameOriginal(name, bindContext, riid, result);
    IShellItem* item = nullptr;
    if (SUCCEEDED(hr) && *result &&
        SUCCEEDED(static_cast<IUnknown*>(*result)->QueryInterface(IID_PPV_ARGS(&item)))) {
        IShellItem* old = nullptr;
        AcquireSRWLockExclusive(&g_parsedLock);
        size_t slot = g_parsedNext;
        for (size_t i = 0; i < g_parsedItems.size(); ++i) {
            if (g_parsedItems[i].item && _wcsicmp(g_parsedItems[i].path.c_str(), name) == 0) {
                slot = i;  // a new version of a known file replaces its entry
                break;
            }
        }
        if (slot == g_parsedNext) g_parsedNext = (g_parsedNext + 1) % g_parsedItems.size();
        old = g_parsedItems[slot].item;
        g_parsedItems[slot].path.swap(path);  // never allocates
        g_parsedItems[slot].stamp = stamp;
        g_parsedItems[slot].item = item;
        ReleaseSRWLockExclusive(&g_parsedLock);
        if (old) old->Release();
    }
    return hr;
}

void ClearParsedItems() {
    for (auto& entry : g_parsedItems) {
        if (entry.item) entry.item->Release();
        entry = ParsedItem{};
    }
}

bool HookParseName() {
    if (!g_targetFunctionStart) return false;
    HMODULE storage = GetModuleHandleW(L"windows.storage.dll");
    void* parseName = storage ?
        reinterpret_cast<void*>(GetProcAddress(storage, "SHCreateItemFromParsingName")) : nullptr;
    const bool hooked = parseName &&
        Wh_SetFunctionHook(parseName, reinterpret_cast<void*>(ParseNameHook),
                           reinterpret_cast<void**>(&g_parseNameOriginal));
    if (!hooked) g_parseNameOriginal = nullptr;
    Wh_Log(L"Wallpaper file lookup hook: %ls", hooked ? L"installed" : L"unavailable");
    return hooked;
}

// Activate the public thumbnail-cache COM class long enough to discover its
// implementation, then pin only the implementing DLL for the hook lifetime.
bool HookThumbnailCache() {
    const HRESULT initializeResult =
        CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    const bool uninitializeCom = SUCCEEDED(initializeResult);
    if (FAILED(initializeResult) &&
        initializeResult != RPC_E_CHANGED_MODE) {
        Wh_Log(L"COM initialization failed: 0x%08lX",
               static_cast<unsigned long>(initializeResult));
        return false;
    }

    IThumbnailCache* cache = nullptr;
    const HRESULT activationResult = CoCreateInstance(
        __uuidof(LocalThumbnailCache),
        nullptr,
        CLSCTX_INPROC_SERVER,
        __uuidof(IThumbnailCache),
        reinterpret_cast<void**>(&cache));
    if (FAILED(activationResult) || !cache) {
        Wh_Log(L"LocalThumbnailCache activation failed: 0x%08lX",
               static_cast<unsigned long>(activationResult));
        if (uninitializeCom) {
            CoUninitialize();
        }
        return false;
    }

    void** vtable = *reinterpret_cast<void***>(cache);
    void* getThumbnailImplementation = vtable[3];
    const BOOL modulePinned = GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
        reinterpret_cast<LPCWSTR>(getThumbnailImplementation),
        &g_thumbnailCacheServer);
    const DWORD modulePinError = modulePinned ? ERROR_SUCCESS : GetLastError();

    bool hookRegistered = false;
    if (modulePinned) {
        hookRegistered = Wh_SetFunctionHook(
            getThumbnailImplementation,
            reinterpret_cast<void*>(GetThumbnailHook),
            reinterpret_cast<void**>(&g_getThumbnailOriginal)) != FALSE;
    }

    cache->Release();
    if (uninitializeCom) {
        CoUninitialize();
    }

    if (!modulePinned) {
        Wh_Log(L"Failed to pin the thumbnail-cache implementation: %lu",
               modulePinError);
        return false;
    }

    if (!hookRegistered || !g_getThumbnailOriginal) {
        Wh_Log(L"Failed to hook IThumbnailCache::GetThumbnail");
        FreeLibrary(g_thumbnailCacheServer);
        g_thumbnailCacheServer = nullptr;
        return false;
    }

    return true;
}

// Balance local module references on every initialization failure. Hook
// removal is owned by Windhawk and occurs before Wh_ModUninit.
void ReleaseModuleReferences() {
    if (g_thumbnailCacheServer) {
        FreeLibrary(g_thumbnailCacheServer);
        g_thumbnailCacheServer = nullptr;
    }

    if (g_twinuiPcShell) {
        FreeLibrary(g_twinuiPcShell);
        g_twinuiPcShell = nullptr;
    }

    if (g_twinui) {
        FreeLibrary(g_twinui);
        g_twinui = nullptr;
    }
}


}  // namespace

BOOL Wh_ModInit() {
    LoadSettings(true);
    if (!IsOrMayBecomeShellExplorer()) return TRUE;

    g_twinuiPcShell = LoadLibraryExW(
        L"twinui.pcshell.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_twinuiPcShell) {
        Wh_Log(L"Failed to load twinui.pcshell.dll: %lu", GetLastError());
        return FALSE;
    }

    ResolveVirtualDesktopSymbols();
    const bool thumbnailHookInstalled = g_targetFunctionStart && HookThumbnailCache();
    const bool filterHookInstalled = HookHiddenWindowFilter();
    const bool parseHookInstalled = HookParseName();
    Wh_Log(L"Transition hooks: keyboard=%d animated=%d gesture=%d gesture-end=%d",
           g_switchByHotkeyOriginal != nullptr, g_switchWithAnimationOriginal != nullptr,
           g_initializeGestureOriginal != nullptr, g_gestureCleanupOriginal != nullptr);
    if (!thumbnailHookInstalled) {
        if (filterHookInstalled || parseHookInstalled || g_switchByHotkeyOriginal ||
            g_switchWithAnimationOriginal || g_initializeGestureOriginal) {
            return TRUE;
        }
        ReleaseModuleReferences();
        return FALSE;
    }

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_workEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_workEvent)
        Wh_Log(L"Wallpapers won't be prepared ahead: event creation failed");
    return TRUE;
}

// Start only after Windhawk has applied the hook and its trampoline is ready.
void Wh_ModAfterInit() {
    if (g_enumWindowsOriginal && g_fasterSwipeStart) ScanDesktopWindows();
    StartPreparingReadyWindows();
    if (!g_getThumbnailOriginal || !g_stopEvent || !g_workEvent) return;
    g_worker = CreateThread(nullptr, 0, CacheWorker, nullptr, 0, nullptr);
    if (!g_worker) Wh_Log(L"Wallpapers won't be prepared ahead: thread creation failed: %lu",
                          GetLastError());
}

void Wh_ModSettingsChanged() {
    LoadSettings(false);
}

// Join before hook removal so background extraction never calls a removed
// trampoline. Do not terminate a thread while Shell/COM code owns resources.
void Wh_ModBeforeUninit() {
    g_stopping = true;
    StopPreparingReadyWindows();
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_worker) WaitForSingleObject(g_worker, INFINITE);
}

void Wh_ModUninit() {
    // Hooks are gone, so no window is handed out any more.
    CloseFreeReadyWindows();
    ClearCache();
    ClearParsedItems();
    if (g_worker) CloseHandle(g_worker);
    if (g_workEvent) CloseHandle(g_workEvent);
    if (g_stopEvent) CloseHandle(g_stopEvent);
    g_worker = g_workEvent = g_stopEvent = nullptr;
    ReleaseModuleReferences();
}


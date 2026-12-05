// ==WindhawkMod==
// @id              explorer-video-scrubber
// @name            Explorer Video Scrubber
// @name:ru         Перемотка видео в миниатюре Проводника
// @description     Scrub videos horizontally inside their native Explorer thumbnails. No popup windows.
// @description:ru  Перемотка видео движением мыши внутри родной миниатюры. Без всплывающих окон.
// @version         0.2.9
// @author          HeyOkay
// @github          https://github.com/HeyOkay
// @homepage        https://github.com/HeyOkay/ExplorerVideoScrubber
// @license         MIT
// @include         explorer.exe
// @include         windhawk-ui.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -luuid -lcomctl32 -lgdi32 -lshlwapi -lshell32 -lpsapi -lruntimeobject -lwindowscodecs
// ==/WindhawkMod==

// clang-format off
// ==WindhawkModReadme==
/*
# Explorer Video Scrubber

Scrub videos directly inside their native File Explorer thumbnails by moving
the pointer horizontally: left is the beginning, right is the end. Frames
replace Explorer's own thumbnail drawing; there are no popup windows or audio.
The ordinary thumbnail returns when the pointer leaves the item.

![Explorer Video Scrubber demo](https://raw.githubusercontent.com/HeyOkay/ExplorerVideoScrubber/182cc76971c395309bfa49688657026d2bf443cf/assets/demo-driveclub.gif)

## Setup

1. Install FFmpeg, with `ffmpeg.exe` and `ffprobe.exe` in the same folder.
2. Set **FFmpeg executable** to the full path to `ffmpeg.exe`. Leave it empty
   to search PATH and WinGet Links automatically.
3. Open an ordinary filesystem folder in Explorer or a standard Windows
   Open/Save file dialog and use Medium, Large or Extra large icons.
   Details and List views are excluded.
4. On Windhawk 2.0 beta 1 or newer, enable the mod and open its **Settings**.
   Use **Additional target applications** to choose an application and apply
   the list. Fully exit and reopen that application, including background
   processes, before testing its file dialog.
5. To save frames, explicitly enable **Middle button > Save frame as Windows
   thumbnail**. A fresh installation keeps the ordinary middle-button action.

Network videos and cloud placeholder files are excluded by default. Virtual
folders and views such as search results are not supported.
The application picker edits Windhawk's **Custom process inclusion list**;
existing entries are retained. The Advanced tab remains available for manual
configuration and older Windhawk versions. Explorer is the default preview
target. A separate branch runs in Windhawk's settings window to show the picker;
it does not initialize video preview there. The picker is available while the
mod is enabled and included in the Windhawk UI process.
Application-specific file pickers and 32-bit applications are not supported.
In selected applications, preview workers start only after a native file view
appears. The RAM cache is separate per process.

## Controls

- Move horizontally across a video thumbnail to select a sampled position.
- Press **Esc** to dismiss the preview until the pointer leaves that item.
- **Middle-click** a visible preview to save that exact frame as its Windows
  thumbnail. This deliberate action writes the system thumbnail cache.
- **Shift+middle-click** restores Windows' automatically generated thumbnail.
  These shortcuts require enabling saving in the **Middle button** setting.

Saving or restoring a thumbnail does not alter the video file. A saved frame
remains visible with the mod disabled until Windows rebuilds the thumbnail
cache or the file's cache identity changes. This is a cache entry, not a
permanent thumbnail embedded in the video.

## Preview quality and caching

Decoding runs in a hidden, cancellable FFmpeg child process on a worker.
This is sampled scrubbing, not full-rate playback. On the first hover,
positions that are not ready use the nearest decoded frame. Subsequent visits
can reuse frames in the bounded RAM cache. These frames last only while the
mod's worker retains them and may be evicted to make room; there is no custom
disk frame cache. Hovering alone does not save frames to the Windows cache.

The default Sharp profile uses 512-pixel Lanczos frames, smoothed rendering
and a 128 MiB RAM cache. Balanced uses 384 pixels and 96 MiB. Custom uses the
frame size and memory controls. Background seeks are batched without delaying
a missing requested frame; 4K/8K inputs use smaller batches. Fast mode first
shows the preceding seek-point frame, then refines it to the requested sample
without reducing the selected resolution.

The timeline follows the Windows accent color. While a frame is available,
it replaces the native thumbnail, including its filmstrip and file-type
badge. Explorer's existing background remains around the aspect-fit frame.
Until a frame is ready, and after leaving the item, native drawing is used.

## Compatibility

Explorer rendering varies across Windows builds. The mod only replaces an
unambiguously detected native image-list draw. Unsupported renderers retain
the ordinary thumbnail. Enable diagnostic logging to investigate missing
previews.

Saving thumbnails uses an internal Windows thumbnail-stream cache interface
that the Windows SDK describes as internal and intended for Photos. It has
been verified on the development system, but saving and restoring are not
guaranteed to work on every Windows build. A failed operation may partially
update the system cache.

## Credits

Inspired by the idea of
[ExplorerVideoPreview](https://github.com/AleksaB98/ExplorerVideoPreview) by
AleksaB98. This mod is an independent implementation.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- ffmpegPath: ""
  $name: FFmpeg executable
  $description: Full path to ffmpeg.exe. ffprobe.exe must be alongside it. Empty = automatic lookup.
- qualityPreset: sharp
  $name: Preview quality
  $description: Sets frame size and RAM cache limit. Custom uses the controls below.
  $options:
    - sharp: Sharp - 512 pixels, 128 MiB
    - balanced: Balanced - 384 pixels, 96 MiB
    - custom: Custom
- previewMode: fast
  $name: First frame
  $description: Fast shows the preceding seek-point frame, then refines the requested position without reducing resolution.
  $options:
    - fast: Fast, then precise
    - precise: Precise immediately
- hoverDelayMs: 0
  $name: Hover delay (ms)
  $description: 0-2000. Set to 0 for immediate previews. Updates preserve your existing setting.
- frameCount: 48
  $name: Sample positions
  $description: 12-120. More positions give finer scrubbing but take longer to prepare.
- resolution: 256
  $name: Maximum frame size (pixels)
  $description: 96-512. Used only with the Custom quality profile.
- cacheMiB: 64
  $name: RAM cache limit (MiB)
  $description: 16-256. Used only with Custom. Stores preview frames in RAM.
- allowNetwork: false
  $name: Read network videos
- autoAdvance: false
  $name: Cycle while stationary
- autoAdvanceMs: 800
  $name: Auto cycle interval (ms)
- progressBar: true
  $name: Timeline in thumbnail
- middleClick: off
  $name: Middle button
  $description: Off by default. Saving writes Windows' thumbnail cache and persists after disabling or removing the mod. Shift+middle-click restores automatic extraction. The video is unchanged. Windows can discard saved entries; a failed write may update only some sizes.
  $options:
    - save: Save frame as Windows thumbnail
    - off: Ordinary middle-button action
- debugLogging: false
  $name: Diagnostic logging
*/
// ==/WindhawkModSettings==
// clang-format on

#include <commctrl.h>
#include <commoncontrols.h>
#include <exdisp.h>
#include <oleacc.h>
#include <psapi.h>
#include <roapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <uiautomation.h>
#include <windhawk_utils.h>
#include <windows.h>
#include <windows.ui.viewmanagement.h>
#include <winstring.h>
#include <wrl/client.h>
#include <algorithm>
#include <atomic>
#include <charconv>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cwchar>
#include <deque>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
// Native Windows cache writer (embedded for single-file Windhawk installation).
// SDK interface/GUID source:
// https://github.com/microsoft/win32metadata/blob/main/generation/WinSDK/RecompiledIdlHeaders/um/thumbnailstreamcache.h
// The SDK describes this interface as internal/photos-only. Activation and
// persistence were verified on this Windows installation, not guaranteed on all
// builds.
#include <shobjidl.h>
#include <thumbcache.h>
#include <wincodec.h>
#include <array>
#include <limits>

namespace nativepin {
using Microsoft::WRL::ComPtr;
enum class StreamOptions : int {
    ExtractIfNotCached = 0,
    ReturnOnlyIfCached = 1,
    ResizeThumbnail = 2,
    AllowSmallerSize = 4
};
struct ThumbnailStreamCacheInterface : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetThumbnailStream(LPCWSTR,
                                                         ULONGLONG,
                                                         StreamOptions,
                                                         UINT,
                                                         SIZE*,
                                                         IStream**) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetThumbnailStream(LPCWSTR,
                                                         ULONGLONG,
                                                         SIZE,
                                                         IStream*) = 0;
};
inline constexpr GUID kClass = {
    0xcbe0fed3,
    0x4b91,
    0x4e90,
    {0x83, 0x54, 0x8a, 0x8c, 0x84, 0xec, 0x68, 0x72}};
inline constexpr GUID kInterface = {
    0x90e11430,
    0x9569,
    0x41d8,
    {0xae, 0x75, 0x6d, 0x4d, 0x2a, 0xe7, 0xcc, 0xa0}};
inline constexpr PROPERTYKEY kThumbnailCacheId = {
    {0x446d16b1,
     0x8dad,
     0x4870,
     {0xa7, 0x48, 0x40, 0x2e, 0xa4, 0x3d, 0x78, 0x8c}},
    100};
inline constexpr GUID kLocalClass = {
    0x50ef4544,
    0xac9f,
    0x4a8e,
    {0xb2, 0x1b, 0x8a, 0x26, 0x18, 0x0d, 0xb1, 0x3f}};
// The ordinary buckets present on the verified Windows build. This includes
// 768 (512 requests) and 1280 (1024 requests); sizes are not universal SDK
// promises.
inline constexpr std::array<UINT, 9> kBuckets = {16,  32,   48,   96,  256,
                                                 768, 1280, 1920, 2560};
enum class Stage {
    Validate,
    ShellItem,
    CacheId,
    Activate,
    Wic,
    Encode,
    Write,
    VerifyIdentity,
    VerifyNativeCache,
    Complete
};
struct Result {
    Stage stage = Stage::Validate;
    HRESULT hresult = E_PENDING;
    ULONGLONG cacheId = 0;
    UINT bucket = 0, bucketsWritten = 0, cacheReadsVerified = 0;
};
inline SIZE AspectSize(UINT width, UINT height, UINT edge) {
    const double scale = double(edge) / (std::max)(width, height);
    return {LONG((std::max)(1.0, std::round(width * scale))),
            LONG((std::max)(1.0, std::round(height * scale)))};
}
inline HRESULT EncodePng(IWICImagingFactory* wic,
                         IWICBitmapSource* source,
                         SIZE size,
                         ComPtr<IStream>& stream) {
    HRESULT hr = CreateStreamOnHGlobal(nullptr, TRUE, &stream);
    if (FAILED(hr))
        return hr;
    ComPtr<IWICBitmapScaler> scaler;
    hr = wic->CreateBitmapScaler(&scaler);
    if (FAILED(hr))
        return hr;
    hr = scaler->Initialize(source, UINT(size.cx), UINT(size.cy),
                            WICBitmapInterpolationModeCubic);
    if (FAILED(hr))
        return hr;
    ComPtr<IWICBitmapEncoder> encoder;
    hr = wic->CreateEncoder(GUID_ContainerFormatPng, nullptr, &encoder);
    if (FAILED(hr))
        return hr;
    hr = encoder->Initialize(stream.Get(), WICBitmapEncoderNoCache);
    if (FAILED(hr))
        return hr;
    ComPtr<IWICBitmapFrameEncode> frame;
    hr = encoder->CreateNewFrame(&frame, nullptr);
    if (FAILED(hr))
        return hr;
    hr = frame->Initialize(nullptr);
    if (FAILED(hr))
        return hr;
    hr = frame->SetSize(UINT(size.cx), UINT(size.cy));
    if (FAILED(hr))
        return hr;
    WICPixelFormatGUID format = GUID_WICPixelFormat24bppBGR;
    hr = frame->SetPixelFormat(&format);
    if (FAILED(hr))
        return hr;
    hr = frame->WriteSource(scaler.Get(), nullptr);
    if (FAILED(hr))
        return hr;
    hr = frame->Commit();
    if (FAILED(hr))
        return hr;
    hr = encoder->Commit();
    if (FAILED(hr))
        return hr;
    LARGE_INTEGER zero{};
    return stream->Seek(zero, STREAM_SEEK_SET, nullptr);
}
inline HRESULT Write(const std::wstring& path,
                     std::span<const BYTE> bgr24,
                     UINT width,
                     UINT height,
                     UINT stride,
                     Result* status = nullptr) {
    Result result;
    auto finish = [&](HRESULT hr) {
        result.hresult = hr;
        if (status)
            *status = result;
        return hr;
    };
    if (path.empty() || !width || !height || width > 16384 || height > 16384 ||
        stride < uint64_t(width) * 3 ||
        uint64_t(stride) * height > bgr24.size() ||
        uint64_t(stride) * height > (std::numeric_limits<UINT>::max)())
        return finish(E_INVALIDARG);
    result.stage = Stage::ShellItem;
    ComPtr<IShellItem2> item;
    HRESULT hr =
        SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&item));
    if (FAILED(hr))
        return finish(hr);
    result.stage = Stage::CacheId;
    hr = item->GetUInt64(kThumbnailCacheId, &result.cacheId);
    if (FAILED(hr))
        return finish(hr);
    if (!result.cacheId)
        return finish(E_UNEXPECTED);
    result.stage = Stage::Activate;
    ComPtr<ThumbnailStreamCacheInterface> cache;
    hr = CoCreateInstance(kClass, nullptr, CLSCTX_INPROC_SERVER, kInterface,
                          reinterpret_cast<void**>(cache.GetAddressOf()));
    if (FAILED(hr))
        return finish(hr);
    result.stage = Stage::Wic;
    ComPtr<IWICImagingFactory> wic;
    hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                          CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic));
    if (FAILED(hr))
        return finish(hr);
    ComPtr<IWICBitmap> source;
    hr = wic->CreateBitmapFromMemory(width, height, GUID_WICPixelFormat24bppBGR,
                                     stride, UINT(uint64_t(stride) * height),
                                     const_cast<BYTE*>(bgr24.data()), &source);
    if (FAILED(hr))
        return finish(hr);
    for (UINT bucket : kBuckets) {
        result.bucket = bucket;
        result.stage = Stage::Encode;
        SIZE size = AspectSize(width, height, bucket);
        ComPtr<IStream> stream;
        hr = EncodePng(wic.Get(), source.Get(), size, stream);
        if (FAILED(hr))
            return finish(hr);
        result.stage = Stage::Write;
        hr = cache->SetThumbnailStream(path.c_str(), result.cacheId, size,
                                       stream.Get());
        if (FAILED(hr))
            return finish(hr);
        ++result.bucketsWritten;
    }
    result.stage = Stage::VerifyIdentity;
    ComPtr<IShellItem2> current;
    hr = SHCreateItemFromParsingName(path.c_str(), nullptr,
                                     IID_PPV_ARGS(&current));
    if (FAILED(hr))
        return finish(hr);
    ULONGLONG currentId = 0;
    hr = current->GetUInt64(kThumbnailCacheId, &currentId);
    if (FAILED(hr))
        return finish(hr);
    if (currentId != result.cacheId)
        return finish(HRESULT_FROM_WIN32(ERROR_FILE_INVALID));
    result.stage = Stage::VerifyNativeCache;
    ComPtr<IThumbnailCache> native;
    hr = CoCreateInstance(kLocalClass, nullptr, CLSCTX_INPROC_SERVER,
                          IID_PPV_ARGS(&native));
    if (FAILED(hr))
        return finish(hr);
    for (UINT requested : {96u, 256u, 512u}) {
        result.bucket = requested;
        ComPtr<ISharedBitmap> bitmap;
        WTS_CACHEFLAGS flags{};
        hr = native->GetThumbnail(current.Get(), requested, WTS_INCACHEONLY,
                                  &bitmap, &flags, nullptr);
        if (FAILED(hr))
            return finish(hr);
        SIZE size{};
        hr = bitmap->GetSize(&size);
        if (FAILED(hr))
            return finish(hr);
        // A cache-only hit is checked here. Pixel identity is demonstrated by
        // the separate-process fixture probe, not inferred from an S_OK result.
        if (size.cx <= 0 || size.cy <= 0)
            return finish(E_UNEXPECTED);
        ++result.cacheReadsVerified;
    }
    result.stage = Stage::Complete;
    return finish(S_OK);
}
struct WriteResult {
    HRESULT hr;
    unsigned written;
};
inline WriteResult Save(const std::wstring& path,
                        UINT width,
                        UINT height,
                        UINT stride,
                        std::span<const BYTE> pixels) {
    Result result;
    HRESULT hr = Write(path, pixels, width, height, stride, &result);
    return {hr, result.bucketsWritten};
}
inline HRESULT Restore(const std::wstring& path) {
    if (path.empty())
        return E_INVALIDARG;
    ComPtr<IShellItem> item;
    HRESULT hr =
        SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&item));
    if (FAILED(hr))
        return hr;
    ComPtr<IThumbnailCache> cache;
    hr = CoCreateInstance(kLocalClass, nullptr, CLSCTX_INPROC_SERVER,
                          IID_PPV_ARGS(&cache));
    if (FAILED(hr))
        return hr;
    for (UINT bucket : kBuckets) {
        ComPtr<ISharedBitmap> bitmap;
        WTS_CACHEFLAGS flags{};
        hr = cache->GetThumbnail(item.Get(), bucket, WTS_FORCEEXTRACTION,
                                 &bitmap, &flags, nullptr);
        if (FAILED(hr))
            return hr;
    }
    return S_OK;
}
}  // namespace nativepin

// End of native cache writer.

using Microsoft::WRL::ComPtr;
namespace evs {

struct Handle {
    HANDLE h = nullptr;
    Handle() = default;
    explicit Handle(HANDLE v) : h(v) {}
    ~Handle() {
        if (h && h != INVALID_HANDLE_VALUE)
            CloseHandle(h);
    }
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
    operator HANDLE() const { return h; }
};

struct MessageHook {
    HHOOK hook = nullptr;
    Handle thread;
    explicit MessageHook(HANDLE value) : thread(value) {}
    ~MessageHook() { Unhook(); }
    void Unhook() {
        if (hook) {
            if (WaitForSingleObject(thread, 0) != WAIT_OBJECT_0)
                UnhookWindowsHookEx(hook);
            hook = nullptr;
        }
    }
};
using MessageHooks = std::map<DWORD, std::unique_ptr<MessageHook>>;

struct Settings {
    std::wstring ffmpeg, ffprobe;
    int delay = 0, samples = 48, resolution = 512, cacheMiB = 128;
    int autoMs = 800;
    bool network = false, autoAdvance = false, progress = true, debug = false,
         quick = true, pin = false;
};
struct Frame {
    int width = 0, height = 0;
    std::vector<BYTE>
        pixels;  // Top-down, DWORD-aligned 24-bit BGR: 25% less RAM than BGRA.
};
struct Video {
    std::wstring path;
    uint64_t stamp = 0, size = 0, used = 0;
    double duration = 0;
    bool probed = false, failed = false;
    bool batchSupported = true;
    bool quickSupported = true;
    int batchLimit = 2, decodeThreads = 1;
    std::vector<std::shared_ptr<Frame>> frames;
    std::vector<bool> preciseSamples;  // A temporary seek-point frame is never
                                       // a completed sample.
    std::vector<bool> badSamples;
};
struct Target {
    uint64_t epoch = 0;
    HWND window = nullptr;
    RECT item{};   // Native view client coordinates, includes name.
    RECT image{};  // Observed native image-list draw, never guessed.
    std::wstring path;
    std::shared_ptr<Video> video;
    std::shared_ptr<Frame> displayedFrame;  // Last successfully painted raw
                                            // frame, without the timeline.
    int desired = 0;
    double fraction = 0;
    bool sawDraw = false;
    unsigned traces = 0;
};
struct PinRequest {
    std::wstring path;
    std::shared_ptr<Frame> frame;
    uint64_t stamp = 0, size = 0;
    bool restore = false;
};
struct BindRequest {
    uint64_t token = 0;
    HWND window = nullptr, shellView = nullptr;
    bool started = false, cancelled = false;
    HRESULT result = E_PENDING;
    IStream* stream = nullptr;
    Handle done{CreateEventW(nullptr, TRUE, FALSE, nullptr)};
};
struct BindRetry {
    uint64_t due = 0;
    bool pending = false, scheduled = false;
    bool Ready(uint64_t now, bool event) const {
        return now >= due && (pending || event);
    }
    void Failed(uint64_t now) {
        due = now + 1000;
        pending = !scheduled;  // One timed retry per view/layout binding.
        scheduled = true;      // Later retries require another native event.
    }
};
struct TrackedView {
    IShellView* view = nullptr;  // Borrowed; used only on the owning UI thread.
    DWORD thread = 0;
};
struct App {
    Settings cfg;
    bool explorerProcess = false;
    std::mutex startMutex;
    std::atomic<bool> afterInit{false};
    std::mutex hookMutex;
    std::set<HMODULE> pinnedHookModules;
    std::mutex viewMutex;
    std::map<HWND, TrackedView> shellViews;
    std::atomic<bool> viewTrackingDisabled{false};
    std::atomic<bool> drawRefresh{false};
    std::set<HMODULE> drawModules;
    std::atomic<bool> stopping{false};
    std::atomic<uint64_t> epoch{0};
    std::atomic<uint64_t> seekRevision{1};
    std::atomic<uint64_t> layoutRevision{0};
    std::atomic<uint64_t> scrollQuietUntil{0};
    std::atomic<uint64_t> cancelRevision{0};
    std::atomic<HWND> sensorRoot{nullptr};
    std::atomic<COLORREF> accent{GetSysColor(COLOR_HIGHLIGHT)};
    Handle stop{CreateEventW(nullptr, TRUE, FALSE, nullptr)};
    Handle wake{CreateEventW(nullptr, FALSE, FALSE, nullptr)};
    // Sensor input must not consume decoder work notifications.
    Handle sensorWake{CreateEventW(nullptr, FALSE, FALSE, nullptr)};
    std::atomic<bool> colorDirty{true};
    std::atomic<LONG> lastBindResult{E_PENDING};
    std::atomic<LONG> sensorInitResult{E_PENDING};
    std::atomic<unsigned> sensorBackend{0};  // 1: UIA, 2: MSAA fallback.
    Handle bootstrap, sensor, decoder;
    Handle pinWake{CreateEventW(nullptr, FALSE, FALSE, nullptr)}, saver;
    std::mutex pinMutex;
    std::deque<PinRequest> pinRequests;
    std::atomic<HWND> middleButtonWindow{nullptr};
    std::mutex mutex;
    Target target;
    std::mutex subclassMutex;
    std::set<HWND> subclassed;
    MessageHooks messageHooks;
    unsigned attaching = 0;
    Handle attached{CreateEventW(nullptr, TRUE, TRUE, nullptr)};
    unsigned callbacks = 0;
    Handle callbacksDone{CreateEventW(nullptr, TRUE, TRUE, nullptr)};
    std::mutex bindMutex;
    uint64_t nextBindToken = 0;
    std::map<uint64_t, std::shared_ptr<BindRequest>> bindings;
};

// UIA rectangles and sensor cursor points stay in physical screen pixels.
// Only copies crossing into native HWND client geometry are converted.
class DpiContextScope {
    DPI_AWARENESS_CONTEXT previous_ = nullptr;

   public:
    explicit DpiContextScope(HWND window) {
        if (window && IsWindow(window)) {
            auto context = GetWindowDpiAwarenessContext(window);
            if (context)
                previous_ = SetThreadDpiAwarenessContext(context);
        }
    }
    ~DpiContextScope() {
        if (previous_)
            SetThreadDpiAwarenessContext(previous_);
    }
    DpiContextScope(const DpiContextScope&) = delete;
    DpiContextScope& operator=(const DpiContextScope&) = delete;
    explicit operator bool() const { return previous_ != nullptr; }
};

bool PhysicalPointToClient(HWND window, POINT& point) {
    POINT converted = point;
    {
        DpiContextScope context(window);
        if (!context ||
            !PhysicalToLogicalPointForPerMonitorDPI(window, &converted))
            return false;
        SetLastError(ERROR_SUCCESS);
        if (!MapWindowPoints(HWND_DESKTOP, window, &converted, 1) &&
            GetLastError() != ERROR_SUCCESS)
            return false;
    }
    point = converted;
    return true;
}

bool PhysicalRectToClient(HWND window, RECT& rectangle) {
    RECT converted = rectangle;
    {
        DpiContextScope context(window);
        if (!context ||
            !PhysicalToLogicalPointForPerMonitorDPI(
                window, reinterpret_cast<POINT*>(&converted)) ||
            !PhysicalToLogicalPointForPerMonitorDPI(
                window, reinterpret_cast<POINT*>(&converted) + 1))
            return false;
        // A two-point RECT also preserves MapWindowPoints' RTL handling.
        SetLastError(ERROR_SUCCESS);
        if (!MapWindowPoints(HWND_DESKTOP, window,
                             reinterpret_cast<POINT*>(&converted), 2) &&
            GetLastError() != ERROR_SUCCESS)
            return false;
    }
    rectangle = converted;
    return true;
}

bool ClientPointToClient(HWND source, HWND render, POINT& point) {
    POINT converted = point;
    {
        DpiContextScope context(source);
        if (!context || !ClientToScreen(source, &converted) ||
            !LogicalToPhysicalPointForPerMonitorDPI(source, &converted))
            return false;
    }
    if (!PhysicalPointToClient(render, converted))
        return false;
    point = converted;
    return true;
}

// Explicit lifetime: no COM/thread/static STL destructors during process exit.
App* g = nullptr;
thread_local unsigned hookInstallDepth = 0;
struct HookInstallScope {
    HookInstallScope() { ++hookInstallDepth; }
    ~HookInstallScope() { --hookInstallDepth; }
};
bool RetainHookModule(void* address) {
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                            reinterpret_cast<PCWSTR>(address), &module))
        return false;
    try {
        if (!g->pinnedHookModules.insert(module).second)
            FreeLibrary(module);
    } catch (...) {
        FreeLibrary(module);
        return false;
    }
    return true;
}
void ReleaseHookModules() {
    if (!g)
        return;
    for (HMODULE module : g->pinnedHookModules)
        FreeLibrary(module);
    g->pinnedHookModules.clear();
}
thread_local HWND paintWindow = nullptr;
thread_local RECT paintUpdate{};
thread_local unsigned drawDepth = 0;

bool IsFile(const std::wstring& p) {
    DWORD a = GetFileAttributesW(p.c_str());
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}
std::wstring FindExe(const wchar_t* name) {
    std::vector<wchar_t> buf(32768);
    DWORD n = SearchPathW(nullptr, name, nullptr, (DWORD)buf.size(), buf.data(),
                          nullptr);
    if (n && n < buf.size())
        return {buf.data(), n};
    n = GetEnvironmentVariableW(L"LOCALAPPDATA", buf.data(), (DWORD)buf.size());
    if (n && n < buf.size()) {
        std::wstring p =
            std::wstring(buf.data()) + L"\\Microsoft\\WinGet\\Links\\" + name;
        if (IsFile(p))
            return p;
    }
    return {};
}
bool FindTools(Settings& c) {
    if (c.ffmpeg.empty())
        c.ffmpeg = FindExe(L"ffmpeg.exe");
    if (!IsFile(c.ffmpeg))
        return false;
    auto slash = c.ffmpeg.find_last_of(L"\\/");
    if (slash == std::wstring::npos)
        return false;  // Require an absolute resolved executable.
    c.ffprobe = c.ffmpeg.substr(0, slash + 1) + L"ffprobe.exe";
    if (!IsFile(c.ffprobe))
        c.ffprobe = FindExe(L"ffprobe.exe");
    return IsFile(c.ffprobe);
}
Settings LoadSettings() {
    Settings c;
    PCWSTR p = Wh_GetStringSetting(L"ffmpegPath");
    if (p)
        c.ffmpeg = p;
    Wh_FreeStringSetting(p);
    c.delay = std::clamp(Wh_GetIntSetting(L"hoverDelayMs"), 0, 2000);
    PCWSTR mode = Wh_GetStringSetting(L"previewMode");
    c.quick = !mode || std::wstring_view(mode) != L"precise";
    Wh_FreeStringSetting(mode);
    c.samples = std::clamp(Wh_GetIntSetting(L"frameCount"), 12, 120);
    c.resolution = std::clamp(Wh_GetIntSetting(L"resolution"), 96, 512);
    c.cacheMiB = std::clamp(Wh_GetIntSetting(L"cacheMiB"), 16, 256);
    PCWSTR presetValue = Wh_GetStringSetting(L"qualityPreset");
    std::wstring preset = presetValue ? presetValue : L"";
    Wh_FreeStringSetting(presetValue);
    if (preset != L"custom") {
        c.resolution = preset == L"balanced" ? 384 : 512;
        c.cacheMiB = preset == L"balanced" ? 96 : 128;
    }
    c.autoMs = std::clamp(Wh_GetIntSetting(L"autoAdvanceMs"), 250, 5000);
    c.network = Wh_GetIntSetting(L"allowNetwork") != 0;
    c.autoAdvance = Wh_GetIntSetting(L"autoAdvance") != 0;
    c.progress = Wh_GetIntSetting(L"progressBar") != 0;
    PCWSTR click = Wh_GetStringSetting(L"middleClick");
    c.pin = click && std::wstring_view(click) == L"save";
    Wh_FreeStringSetting(click);
    c.debug = Wh_GetIntSetting(L"debugLogging") != 0;
    return c;
}

// Windows argv quoting, including trailing slashes; never invoke a shell.
std::wstring Quote(const std::wstring& arg) {
    std::wstring out = L"\"";
    size_t slashes = 0;
    for (wchar_t ch : arg) {
        if (ch == L'\\') {
            ++slashes;
            continue;
        }
        if (ch == L'\"')
            out.append(slashes * 2 + 1, L'\\');
        else
            out.append(slashes, L'\\');
        slashes = 0;
        out += ch;
    }
    out.append(slashes * 2, L'\\');
    return out + L'\"';
}
bool Cancelled(uint64_t epoch, uint64_t seek = 0) {
    return g->stopping.load() || g->epoch.load() != epoch ||
           (seek && g->seekRevision.load() != seek);
}

// Bounded, cancellable child. Only its own job is terminated. No detached work
// may execute this mod after unloading. Handles are explicitly whitelisted.
bool Run(const std::wstring& exe,
         const std::vector<std::wstring>& args,
         uint64_t epoch,
         size_t maxBytes,
         std::vector<BYTE>& output,
         DWORD timeout = 10000,
         uint64_t seek = 0) {
    output.clear();
    if (Cancelled(epoch, seek))
        return false;
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
    Handle rd, wr;
    // A 4 KiB pipe made the child repeatedly stall on large BMP writes while
    // the cancellation poll slept. A bounded 1 MiB pipe drains whole frames.
    if (!CreatePipe(&rd.h, &wr.h, &sa, 1024 * 1024) ||
        !SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0))
        return false;
    Handle nullIn(CreateFileW(L"NUL", GENERIC_READ,
                              FILE_SHARE_READ | FILE_SHARE_WRITE, &sa,
                              OPEN_EXISTING, 0, nullptr));
    Handle nullOut(CreateFileW(L"NUL", GENERIC_WRITE,
                               FILE_SHARE_READ | FILE_SHARE_WRITE, &sa,
                               OPEN_EXISTING, 0, nullptr));
    if (nullIn.h == INVALID_HANDLE_VALUE || nullOut.h == INVALID_HANDLE_VALUE)
        return false;
    SIZE_T attrBytes = 0;
    InitializeProcThreadAttributeList(nullptr, 1, 0, &attrBytes);
    std::vector<BYTE> attrs(attrBytes);
    auto attr = reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attrs.data());
    if (!InitializeProcThreadAttributeList(attr, 1, 0, &attrBytes))
        return false;
    HANDLE inherited[]{wr.h, nullIn.h, nullOut.h};
    bool updated = UpdateProcThreadAttribute(
        attr, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, inherited,
        sizeof(inherited), nullptr, nullptr);
    STARTUPINFOEXW si{};
    si.StartupInfo.cb = sizeof(si);
    si.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
    si.StartupInfo.hStdInput = nullIn;
    si.StartupInfo.hStdOutput = wr;
    si.StartupInfo.hStdError = nullOut;
    si.lpAttributeList = attr;
    std::wstring command = Quote(exe);
    for (const auto& a : args)
        command += L" " + Quote(a);
    PROCESS_INFORMATION pi{};
    BOOL created =
        updated &&
        CreateProcessW(
            exe.c_str(), command.data(), nullptr, nullptr, TRUE,
            CREATE_NO_WINDOW | CREATE_SUSPENDED | EXTENDED_STARTUPINFO_PRESENT,
            nullptr, nullptr, &si.StartupInfo, &pi);
    DeleteProcThreadAttributeList(attr);
    if (!created)
        return false;
    Handle process(pi.hProcess), thread(pi.hThread);
    Handle job(CreateJobObjectW(nullptr, nullptr));
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
    limits.BasicLimitInformation.LimitFlags =
        JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    if (!job.h ||
        !SetInformationJobObject(job, JobObjectExtendedLimitInformation,
                                 &limits, sizeof(limits)) ||
        !AssignProcessToJobObject(job, process)) {
        TerminateProcess(process, ERROR_CANCELLED);
        WaitForSingleObject(process, INFINITE);
        return false;
    }
    CloseHandle(wr.h);
    wr.h = nullptr;
    SetPriorityClass(process, BELOW_NORMAL_PRIORITY_CLASS);
    if (ResumeThread(thread) == (DWORD)-1) {
        TerminateJobObject(job, ERROR_CANCELLED);
        WaitForSingleObject(process, INFINITE);
        return false;
    }
    uint64_t started = GetTickCount64();
    bool ok = true;
    bool processDone = false;
    for (;;) {
        if (Cancelled(epoch, seek) || GetTickCount64() - started >= timeout) {
            ok = false;
            break;
        }
        DWORD available = 0;
        if (!PeekNamedPipe(rd, nullptr, 0, nullptr, &available, nullptr)) {
            if (GetLastError() != ERROR_BROKEN_PIPE)
                ok = false;
            break;
        }
        if (available) {
            if (output.size() + available > maxBytes) {
                ok = false;
                break;
            }
            size_t old = output.size();
            output.resize(old + available);
            DWORD n = 0;
            if (!ReadFile(rd, output.data() + old, available, &n, nullptr)) {
                ok = false;
                break;
            }
            output.resize(old + n);
            continue;
        }
        // The child can write and exit between PeekNamedPipe and the process
        // check. Peek once more after observing exit before declaring EOF.
        if (processDone)
            break;
        if (WaitForSingleObject(process, 0) == WAIT_OBJECT_0) {
            processDone = true;
            continue;
        }
        WaitForSingleObject(g->stop, 4);
    }
    if (!ok)
        TerminateJobObject(job, ERROR_CANCELLED);
    // Even on a broken pipe, don't wait indefinitely for a child that is still
    // running.
    if (WaitForSingleObject(process, 100) != WAIT_OBJECT_0) {
        TerminateJobObject(job, ERROR_CANCELLED);
        ok = false;
    }
    WaitForSingleObject(process, INFINITE);
    DWORD code = 1;
    GetExitCodeProcess(process, &code);
    return ok && code == 0 && !Cancelled(epoch, seek);
}

std::shared_ptr<Frame> ParseBmp(std::span<const BYTE> data) {
    if (data.size() < sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER))
        return {};
    BITMAPFILEHEADER file{};
    BITMAPINFOHEADER info{};
    memcpy(&file, data.data(), sizeof(file));
    memcpy(&info, data.data() + sizeof(file), sizeof(info));
    if (file.bfType != 0x4D42 || info.biSize < sizeof(info) ||
        info.biPlanes != 1 || info.biCompression != BI_RGB ||
        info.biBitCount != 24 || info.biWidth < 1 || info.biWidth > 512 ||
        info.biHeight == 0 || info.biHeight < -512 || info.biHeight > 512 ||
        file.bfOffBits < sizeof(file) + info.biSize)
        return {};
    int h = std::abs(info.biHeight), w = info.biWidth;
    size_t stride = (size_t(w) * 3 + 3) & ~size_t(3);
    if (file.bfOffBits > data.size() ||
        stride * h > data.size() - file.bfOffBits)
        return {};
    auto f = std::make_shared<Frame>();
    f->width = w;
    f->height = h;
    f->pixels.resize(stride * h);
    for (int y = 0; y < h; ++y) {
        auto src = data.data() + file.bfOffBits +
                   stride * (info.biHeight > 0 ? h - y - 1 : y);
        memcpy(f->pixels.data() + size_t(y) * stride, src, stride);
    }
    return f;
}
struct MediaInfo {
    double duration = 0;
    int width = 0, height = 0;
};
MediaInfo ProbeMedia(const std::wstring& path, uint64_t epoch) {
    std::vector<BYTE> data;
    if (!Run(g->cfg.ffprobe,
             {L"-v", L"error", L"-protocol_whitelist", L"file,crypto,data",
              L"-select_streams", L"v:0", L"-show_entries",
              L"stream=width,height:format=duration", L"-of",
              L"default=noprint_wrappers=1", L"-i", path},
             epoch, 4096, data))
        return {};
    std::string value(data.begin(), data.end());
    MediaInfo info;
    size_t begin = 0;
    while (begin < value.size()) {
        size_t end = value.find('\n', begin);
        if (end == std::string::npos)
            end = value.size();
        auto line = std::string_view(value).substr(begin, end - begin);
        auto equals = line.find('=');
        if (equals != std::string_view::npos) {
            auto key = line.substr(0, equals), number = line.substr(equals + 1);
            if (key == "duration")
                std::from_chars(number.data(), number.data() + number.size(),
                                info.duration);
            else if (key == "width")
                std::from_chars(number.data(), number.data() + number.size(),
                                info.width);
            else if (key == "height")
                std::from_chars(number.data(), number.data() + number.size(),
                                info.height);
        }
        begin = end + 1;
    }
    if (!std::isfinite(info.duration) || info.duration <= 0 ||
        info.duration >= 1e9)
        info.duration = 0;
    return info;
}
int PrefetchLimit(const MediaInfo& info) {
    if (info.width <= 0 || info.height <= 0 || info.width > 32768 ||
        info.height > 32768)
        return 2;
    uint64_t pixels = uint64_t(info.width) * info.height;
    if (pixels >= uint64_t(7680) * 4320)
        return 1;
    return pixels >= uint64_t(3840) * 2160 ? 2 : 4;
}
int RefinementThreads(const MediaInfo& info) {
    if (info.width <= 0 || info.height <= 0 ||
        uint64_t(info.width) * info.height < uint64_t(1280) * 720)
        return 1;
    return int(std::clamp(GetActiveProcessorCount(ALL_PROCESSOR_GROUPS) / 2,
                          DWORD(1), DWORD(4)));
}
std::wstring SeekTime(double seconds) {
    uint64_t millis = uint64_t(std::llround(seconds * 1000));
    auto fraction = std::to_wstring(millis % 1000);
    return std::to_wstring(millis / 1000) + L"." +
           std::wstring(3 - fraction.size(), L'0') + fraction;
}
std::wstring ScaleFilter() {
    std::wstring size = std::to_wstring(g->cfg.resolution);
    return L"scale=" + size + L":" + size +
           L":force_original_aspect_ratio=decrease:flags=lanczos";
}
std::shared_ptr<Frame> Decode(const std::wstring& path,
                              double seconds,
                              uint64_t epoch,
                              uint64_t seek = 0,
                              bool quick = false,
                              int threads = 1) {
    std::vector<BYTE> data;
    std::vector<std::wstring> args{
        L"-nostdin",
        L"-hide_banner",
        L"-loglevel",
        L"error",
        L"-protocol_whitelist",
        L"file,crypto,data",
        L"-threads",
        std::to_wstring(quick ? 1 : std::clamp(threads, 1, 4)),
        L"-ss",
        SeekTime(seconds)};
    if (quick)
        args.push_back(L"-noaccurate_seek");
    args.insert(args.end(), {L"-i", path, L"-map", L"0:v:0", L"-an", L"-sn",
                             L"-dn", L"-filter_threads", L"1", L"-vf",
                             ScaleFilter(), L"-frames:v", L"1", L"-threads",
                             L"1", L"-pix_fmt", L"bgr24", L"-c:v", L"bmp"});
    // Preserve negative seek preroll. Default frame synchronization would drop
    // the quick frame and decode all the way to the accurate timestamp again.
    if (quick)
        args.insert(args.end(), {L"-fps_mode", L"passthrough"});
    args.insert(args.end(), {L"-f", L"image2pipe", L"pipe:1"});
    if (!Run(g->cfg.ffmpeg, args, epoch,
             size_t(g->cfg.resolution) * g->cfg.resolution * 4 + 4096, data,
             10000, seek))
        return {};
    return ParseBmp(data);
}

std::vector<std::shared_ptr<Frame>> DecodeBatch(
    const std::wstring& path,
    const std::vector<double>& times,
    uint64_t epoch,
    uint64_t seek) {
    if (times.empty() || times.size() > 4)
        return {};
    std::vector<std::wstring> args{L"-nostdin",
                                   L"-hide_banner",
                                   L"-loglevel",
                                   L"error",
                                   L"-filter_complex_threads",
                                   L"1"};
    std::wstring graph, inputs;
    for (size_t i = 0; i < times.size(); ++i) {
        args.insert(args.end(),
                    {L"-protocol_whitelist", L"file,crypto,data", L"-threads",
                     L"1", L"-ss", SeekTime(times[i]), L"-i", path});
        std::wstring n = std::to_wstring(i), label = L"[s" + n + L"]";
        graph += L"[" + n + L":v:0]trim=end_frame=1,setpts=PTS-STARTPTS," +
                 ScaleFilter() + label + L";";
        inputs += label;
    }
    graph += inputs + L"concat=n=" + std::to_wstring(times.size()) +
             L":v=1:a=0[out]";
    args.insert(args.end(), {L"-filter_complex",
                             graph,
                             L"-map",
                             L"[out]",
                             L"-an",
                             L"-sn",
                             L"-dn",
                             L"-fps_mode",
                             L"passthrough",
                             L"-frames:v",
                             std::to_wstring(times.size()),
                             L"-threads",
                             L"1",
                             L"-pix_fmt",
                             L"bgr24",
                             L"-c:v",
                             L"bmp",
                             L"-f",
                             L"image2pipe",
                             L"pipe:1"});
    size_t maximum =
        (size_t(g->cfg.resolution) * g->cfg.resolution * 4 + 4096) *
        times.size();
    std::vector<BYTE> data;
    if (!Run(g->cfg.ffmpeg, args, epoch, maximum, data, 10000, seek))
        return {};
    std::vector<std::shared_ptr<Frame>> frames;
    size_t offset = 0;
    while (offset < data.size() && frames.size() < times.size()) {
        if (data.size() - offset < sizeof(BITMAPFILEHEADER))
            return {};
        BITMAPFILEHEADER header{};
        memcpy(&header, data.data() + offset, sizeof(header));
        if (header.bfType != 0x4d42 || header.bfSize < 54 ||
            header.bfSize > data.size() - offset)
            return {};
        auto frame = ParseBmp(
            std::span<const BYTE>(data.data() + offset, header.bfSize));
        if (!frame)
            return {};
        frames.push_back(std::move(frame));
        offset += header.bfSize;
    }
    return frames.size() == times.size() && offset == data.size()
               ? frames
               : std::vector<std::shared_ptr<Frame>>{};
}

int Position(double fraction, int samples) {
    return std::clamp(
        int(std::lround(std::clamp(fraction, 0.0, 1.0) * (samples - 1))), 0,
        samples - 1);
}
double SampleTime(double duration, int index, int samples) {
    // End-of-file often has no decodable frame. Stay just inside the last
    // frame.
    return std::max(0.0, duration - std::min(0.15, duration * 0.1)) * index /
           (samples - 1);
}
std::shared_ptr<Frame> Nearest(const Video& video, int desired) {
    if (video.frames.empty())
        return {};
    desired = std::clamp(desired, 0, int(video.frames.size()) - 1);
    for (int distance = 0; distance < int(video.frames.size()); ++distance) {
        int lo = desired - distance, hi = desired + distance;
        if (lo >= 0 && video.frames[lo])
            return video.frames[lo];
        if (hi < int(video.frames.size()) && video.frames[hi])
            return video.frames[hi];
    }
    return {};
}
size_t Bytes(const Video& v) {
    size_t bytes = 0;
    for (auto& f : v.frames)
        if (f)
            bytes += f->pixels.size();
    return bytes;
}
void Repaint(HWND hwnd, RECT r) {
    if (hwnd && IsWindow(hwnd))
        InvalidateRect(hwnd, &r, FALSE);
}
using ColorSettings = ABI::Windows::UI::ViewManagement::IUISettings3;
ComPtr<ColorSettings> CreateColorSettings() {
    constexpr wchar_t name[] = L"Windows.UI.ViewManagement.UISettings";
    HSTRING_HEADER header{};
    HSTRING className = nullptr;
    ComPtr<IInspectable> instance;
    ComPtr<ColorSettings> colors;
    if (SUCCEEDED(WindowsCreateStringReference(
            name, UINT32(std::size(name) - 1), &header, &className)) &&
        SUCCEEDED(RoActivateInstance(className, &instance)))
        instance.As(&colors);
    return colors;
}
void RefreshAccent(ColorSettings* colors) {
    ABI::Windows::UI::Color color{};
    COLORREF value = GetSysColor(COLOR_HIGHLIGHT);
    if (colors &&
        SUCCEEDED(colors->GetColorValue(
            ABI::Windows::UI::ViewManagement::UIColorType_Accent, &color)))
        value = RGB(color.R, color.G, color.B);
    if (g->accent.exchange(value, std::memory_order_relaxed) != value) {
        HWND window = nullptr;
        RECT item{};
        {
            std::lock_guard lock(g->mutex);
            window = g->target.window;
            item = g->target.item;
        }
        Repaint(window, item);
    }
}
void ClearTarget() {
    Target old;
    {
        std::lock_guard lock(g->mutex);
        if (!g->target.window)
            return;
        old = std::move(g->target);
        g->target = {};
        g->epoch.fetch_add(1);
    }
    Repaint(old.window, old.item);
    SetEvent(g->wake);
}

// UI-thread work is only a shared_ptr snapshot and a bounded queue push.
// Never encode pixels, call Shell COM, or write the cache in a mouse callback.
bool QueueThumbnail(HWND window, POINT point, bool restore = false) {
    if (!g->cfg.pin || g->stopping.load())
        return false;
    PinRequest request;
    {
        std::lock_guard lock(g->mutex);
        const auto& target = g->target;
        if (target.window != window || !target.video ||
            (!restore && !target.displayedFrame) ||
            !PtInRect(&target.image, point))
            return false;
        request.path = target.path;
        request.frame = target.displayedFrame;
        request.stamp = target.video->stamp;
        request.size = target.video->size;
        request.restore = restore;
    }
    {
        std::lock_guard lock(g->pinMutex);
        if (g->stopping.load())
            return false;
        if (!g->pinRequests.empty() &&
            g->pinRequests.back().path == request.path)
            g->pinRequests.back() = std::move(request);
        else if (g->pinRequests.size() >= 8)
            Wh_Log(L"Thumbnail save queue full; click discarded");
        else
            g->pinRequests.push_back(std::move(request));
    }
    SetEvent(g->pinWake);
    return true;  // Also consume an overflowing click instead of starting
                  // native autoscroll.
}
DWORD WINAPI SaveThread(void*) {
    HRESULT initialized = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    for (;;) {
        PinRequest request;
        bool done = false;
        {
            std::lock_guard lock(g->pinMutex);
            if (!g->pinRequests.empty()) {
                request = std::move(g->pinRequests.front());
                g->pinRequests.pop_front();
            } else
                done = g->stopping.load();
        }
        if (done)
            break;
        if (request.path.empty()) {
            WaitForSingleObject(g->pinWake, INFINITE);
            continue;
        }
        HRESULT result = initialized;
        unsigned written = 0;
        WIN32_FILE_ATTRIBUTE_DATA info{};
        // Deny ordinary write/delete opens throughout the cache transaction.
        // Sharing reads still allows FFmpeg and Windows' thumbnail provider.
        Handle stable(CreateFileW(request.path.c_str(), GENERIC_READ,
                                  FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                                  FILE_FLAG_OPEN_NO_RECALL, nullptr));
        if (SUCCEEDED(result)) {
            if (stable.h == INVALID_HANDLE_VALUE)
                result = HRESULT_FROM_WIN32(GetLastError());
            else if (!GetFileAttributesExW(request.path.c_str(),
                                           GetFileExInfoStandard, &info))
                result = HRESULT_FROM_WIN32(GetLastError());
            else {
                uint64_t stamp = uint64_t(info.ftLastWriteTime.dwHighDateTime)
                                     << 32 |
                                 info.ftLastWriteTime.dwLowDateTime;
                uint64_t size =
                    uint64_t(info.nFileSizeHigh) << 32 | info.nFileSizeLow;
                if (info.dwFileAttributes &
                    (FILE_ATTRIBUTE_OFFLINE | FILE_ATTRIBUTE_RECALL_ON_OPEN |
                     FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS))
                    result = HRESULT_FROM_WIN32(ERROR_FILE_OFFLINE);
                else if (stamp != request.stamp || size != request.size)
                    result = HRESULT_FROM_WIN32(ERROR_FILE_INVALID);
            }
        }
        if (SUCCEEDED(result) && request.restore)
            result = nativepin::Restore(request.path);
        else if (SUCCEEDED(result)) {
            auto& f = *request.frame;
            auto saved = nativepin::Save(
                request.path, UINT(f.width), UINT(f.height),
                UINT((size_t(f.width) * 3 + 3) & ~size_t(3)), f.pixels);
            result = saved.hr;
            written = saved.written;
        }
        if (SUCCEEDED(result) || written)
            SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW | SHCNF_FLUSHNOWAIT,
                           request.path.c_str(), nullptr);
        Wh_Log(L"Windows thumbnail save: HRESULT=0x%08X, sizes=%u",
               unsigned(result), written);
    }
    if (SUCCEEDED(initialized))
        CoUninitialize();
    return 0;
}

DWORD WINAPI DecodeThread(void*) {
    std::vector<std::shared_ptr<Video>> cache;
    uint64_t clock = 0;
    unsigned interrupted = 0;
    uint64_t lastEpoch = 0;
    while (!g->stopping.load()) {
        Target t;
        {
            std::lock_guard lock(g->mutex);
            t = g->target;
        }
        if (!t.window) {
            WaitForSingleObject(g->wake, INFINITE);
            continue;
        }
        if (!t.sawDraw) {
            WaitForSingleObject(g->wake, INFINITE);
            continue;
        }
        if (t.epoch != lastEpoch) {
            interrupted = 0;
            lastEpoch = t.epoch;
        }
        if (!t.video) {
            WIN32_FILE_ATTRIBUTE_DATA info{};
            if (!GetFileAttributesExW(t.path.c_str(), GetFileExInfoStandard,
                                      &info)) {
                WaitForSingleObject(g->wake, INFINITE);
                continue;
            }
            uint64_t stamp = uint64_t(info.ftLastWriteTime.dwHighDateTime)
                                 << 32 |
                             info.ftLastWriteTime.dwLowDateTime;
            uint64_t size =
                uint64_t(info.nFileSizeHigh) << 32 | info.nFileSizeLow;
            std::shared_ptr<Video> v;
            for (auto& item : cache)
                if (item->path == t.path && item->stamp == stamp &&
                    item->size == size) {
                    v = item;
                    break;
                }
            if (!v) {
                v = std::make_shared<Video>();
                v->path = t.path;
                v->stamp = stamp;
                v->size = size;
                v->frames.resize(g->cfg.samples);
                v->preciseSamples.resize(g->cfg.samples);
                v->badSamples.resize(g->cfg.samples);
                cache.push_back(v);
            }
            v->used = ++clock;
            {
                std::lock_guard lock(g->mutex);
                if (g->target.epoch != t.epoch)
                    continue;
                g->target.video = v;
                t.video = v;
                while (cache.size() > 64) {
                    auto victim = cache.end();
                    for (auto it = cache.begin(); it != cache.end(); ++it)
                        if (*it != v && (victim == cache.end() ||
                                         (*it)->used < (*victim)->used))
                            victim = it;
                    if (victim == cache.end())
                        break;
                    cache.erase(victim);
                }
            }
            Repaint(t.window, t.item);
        }
        auto v = t.video;
        if (!v->probed) {
            auto media = ProbeMedia(v->path, t.epoch);
            if (Cancelled(t.epoch))
                continue;
            {
                std::lock_guard lock(g->mutex);
                v->duration = media.duration;
                v->probed = true;
                v->failed = media.duration <= 0;
                v->batchLimit = PrefetchLimit(media);
                v->decodeThreads = RefinementThreads(media);
            }
            if (v->failed)
                Wh_Log(
                    L"Cannot read video duration; retaining original "
                    L"thumbnail");
        }
        if (v->failed) {
            WaitForSingleObject(g->wake, INFINITE);
            continue;
        }
        int index = -1;
        uint64_t seek = 0;
        bool quick = false;
        std::vector<int> indices;
        {
            std::lock_guard lock(g->mutex);
            if (g->target.epoch != t.epoch)
                continue;
            int desired = g->target.desired;
            bool foregroundMissing =
                !v->frames[desired] && !v->badSamples[desired];
            bool foregroundCoarse = v->frames[desired] &&
                                    !v->preciseSamples[desired] &&
                                    !v->badSamples[desired];
            auto needed = [&](int candidate) {
                return !v->preciseSamples[candidate] &&
                       !v->badSamples[candidate];
            };
            seek = g->seekRevision.load();
            bool any = false;
            for (auto& cached : v->frames)
                if (cached) {
                    any = true;
                    break;
                }
            // Guarantee a first frame even while the pointer moves
            // continuously. After repeated cancellations complete one coarse
            // seek, so a cold timeline gradually gains coverage instead of
            // starving indefinitely. In fast mode only the short quick seek may
            // ignore pointer changes. A precise 4K/long-GOP refinement must
            // always yield to a new request.
            if ((!any || interrupted >= 2) &&
                (!g->cfg.quick || !v->quickSupported || foregroundMissing))
                seek = 0;
            if (g->cfg.quick && v->quickSupported && foregroundMissing) {
                index = desired;
                quick = true;
            }
            if (index < 0 && interrupted >= 2 && !foregroundCoarse) {
                for (int i = 0; i < 9 && index < 0; ++i) {
                    int coarse = Position(i / 8.0, g->cfg.samples);
                    if (needed(coarse))
                        index = coarse;
                }
            }
            if (index < 0 && needed(desired))
                index = desired;
            // Prepare coverage of the whole timeline first, then neighboring
            // samples.
            for (int i = 0; index < 0 && i < 9; ++i) {
                int coarse = Position(i / 8.0, g->cfg.samples);
                if (needed(coarse))
                    index = coarse;
            }
            for (int d = 1; index < 0 && d < g->cfg.samples; ++d) {
                int lo = desired - d, hi = desired + d;
                if (lo >= 0 && needed(lo))
                    index = lo;
                else if (hi < g->cfg.samples && needed(hi))
                    index = hi;
            }
            if (index >= 0)
                indices.push_back(index);
            // The requested missing frame remains a single fast seek. Only
            // background preparation is batched, so it cannot delay first
            // paint.
            if (index >= 0 && any && !foregroundMissing && !foregroundCoarse &&
                v->batchSupported && v->batchLimit > 1 && seek != 0) {
                auto append = [&](int candidate) {
                    if (indices.size() < size_t(v->batchLimit) &&
                        candidate >= 0 && candidate < g->cfg.samples &&
                        needed(candidate) &&
                        std::find(indices.begin(), indices.end(), candidate) ==
                            indices.end())
                        indices.push_back(candidate);
                };
                for (int i = 0; i < 9; ++i)
                    append(Position(i / 8.0, g->cfg.samples));
                for (int d = 1; indices.size() < size_t(v->batchLimit) &&
                                d < g->cfg.samples;
                     ++d) {
                    append(desired - d);
                    append(desired + d);
                }
            }
        }
        if (index < 0) {
            WaitForSingleObject(g->wake, INFINITE);
            continue;
        }
        std::vector<std::shared_ptr<Frame>> frames;
        if (indices.size() > 1) {
            std::vector<double> times;
            for (int selected : indices)
                times.push_back(
                    SampleTime(v->duration, selected, g->cfg.samples));
            frames = DecodeBatch(v->path, times, t.epoch, seek);
            if (frames.empty() && !Cancelled(t.epoch, seek)) {
                // Unusual timestamps/resolution changes can reject concat.
                // Keep this video working with the established single-seek
                // path.
                v->batchSupported = false;
                indices.resize(1);
            }
        }
        if (indices.size() == 1)
            frames = {Decode(v->path,
                             SampleTime(v->duration, index, g->cfg.samples),
                             t.epoch, seek, quick, v->decodeThreads)};
        if (Cancelled(t.epoch, seek)) {
            if (!Cancelled(t.epoch))
                ++interrupted;
            continue;
        }
        interrupted = 0;
        if (frames.empty() || !frames.front()) {
            if (quick) {
                // Some codecs cannot produce preroll frames. Retry the same
                // requested sample through the established accurate path.
                v->quickSupported = false;
                continue;
            }
            // A bad file must not spin up failed child processes forever.
            std::lock_guard lock(g->mutex);
            v->badSamples[index] = true;
            Wh_Log(
                L"Frame extraction failed; retaining available/original "
                L"thumbnail");
            continue;
        }
        {
            std::lock_guard lock(g->mutex);
            for (size_t i = 0; i < frames.size(); ++i) {
                v->frames[indices[i]] = std::move(frames[i]);
                v->preciseSamples[indices[i]] = !quick;
            }
            size_t total = 0;
            for (auto& item : cache)
                total += Bytes(*item);
            const size_t limit = size_t(g->cfg.cacheMiB) * 1024 * 1024;
            while ((total > limit || cache.size() > 64) && cache.size() > 1) {
                auto victim = cache.end();
                for (auto it = cache.begin(); it != cache.end(); ++it)
                    if (*it != v && (victim == cache.end() ||
                                     (*it)->used < (*victim)->used))
                        victim = it;
                if (victim == cache.end())
                    break;
                total -= Bytes(**victim);
                cache.erase(victim);
            }
            // Active sample count is capped at initialization, so it fits even
            // for square video. Never evict/redecode active samples in a loop.
        }
        Repaint(t.window, t.item);
        // Yield between background seeks; foreground input never waits for
        // decoding.
        WaitForSingleObject(g->stop, 8);
    }
    return 0;
}

bool ClassIs(HWND w, const wchar_t* cls) {
    wchar_t name[128]{};
    return GetClassNameW(w, name, ARRAYSIZE(name)) && wcscmp(name, cls) == 0;
}
bool SupportedPath(const std::wstring& path) {
    const wchar_t* extension = PathFindExtensionW(path.c_str());
    const wchar_t* known[]{L".mp4",  L".mkv",  L".mov",  L".avi",
                           L".wmv",  L".webm", L".m4v",  L".mpg",
                           L".mpeg", L".mts",  L".m2ts", L".ts",
                           L".vob",  L".flv",  L".3gp",  L".ogv"};
    bool video = false;
    for (auto ext : known)
        if (_wcsicmp(extension, ext) == 0)
            video = true;
    if (!video)
        return false;
    if (!g->cfg.network) {
        if (PathIsUNCW(path.c_str()))
            return false;
        wchar_t root[MAX_PATH]{};
        if (path.size() >=
            ARRAYSIZE(
                root)) {  // Long drive paths still have a three-char root.
            if (path.size() > 2 && path[1] == L':') {
                root[0] = path[0];
                root[1] = L':';
                root[2] = L'\\';
            }
        } else {
            wcscpy_s(root, path.c_str());
            PathStripToRootW(root);
        }
        if (!root[0] || GetDriveTypeW(root) == DRIVE_REMOTE)
            return false;
    }
    DWORD a = GetFileAttributesW(path.c_str());
    // Never implicitly hydrate cloud placeholders.
    return a != INVALID_FILE_ATTRIBUTES &&
           !(a & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_OFFLINE |
                  FILE_ATTRIBUTE_RECALL_ON_OPEN |
                  FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS));
}

struct Candidate {
    HWND window = nullptr, shellView = nullptr;
    RECT screen{};
    std::wstring name;
    std::vector<int> runtimeId;
};
bool SupportedRoot(HWND w) {
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    return pid == GetCurrentProcessId() &&
           (ClassIs(w, L"CabinetWClass") || ClassIs(w, L"ExploreWClass") ||
            ClassIs(w, L"#32770"));
}
bool Same(const Candidate& a, const Candidate& b) {
    return a.window == b.window && a.shellView == b.shellView &&
           a.name == b.name && a.runtimeId == b.runtimeId &&
           EqualRect(&a.screen, &b.screen);
}
using AccessiblePointFn = HRESULT(WINAPI*)(POINT, IAccessible**, VARIANT*);

struct AccessiblePointBackend {
    HMODULE module = nullptr;
    AccessiblePointFn fromPoint = nullptr;

    AccessiblePointBackend() = default;
    AccessiblePointBackend(const AccessiblePointBackend&) = delete;
    AccessiblePointBackend& operator=(const AccessiblePointBackend&) = delete;
    ~AccessiblePointBackend() {
        // Sensor-thread local. No IAccessible survives an individual hit.
        if (module)
            FreeLibrary(module);
    }
    HRESULT Initialize() {
        if (fromPoint)
            return S_OK;
        HMODULE loaded = LoadLibraryExW(L"oleacc.dll", nullptr,
                                        LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!loaded)
            return HRESULT_FROM_WIN32(GetLastError());
        auto entry = reinterpret_cast<AccessiblePointFn>(
            GetProcAddress(loaded, "AccessibleObjectFromPoint"));
        if (!entry) {
            DWORD error = GetLastError();
            FreeLibrary(loaded);
            return HRESULT_FROM_WIN32(error ? error : ERROR_PROC_NOT_FOUND);
        }
        module = loaded;
        fromPoint = entry;
        return S_OK;
    }
};

struct AccessibleVariant {
    VARIANT value{};
    AccessibleVariant() = default;
    AccessibleVariant(const AccessibleVariant&) = delete;
    AccessibleVariant& operator=(const AccessibleVariant&) = delete;
    ~AccessibleVariant() { VariantClear(&value); }
};

struct AccessibleName {
    BSTR value = nullptr;
    AccessibleName() = default;
    AccessibleName(const AccessibleName&) = delete;
    AccessibleName& operator=(const AccessibleName&) = delete;
    ~AccessibleName() { SysFreeString(value); }
};

Candidate HitAccessible(HWND render,
                        HWND shellView,
                        POINT physical,
                        AccessiblePointFn fromPoint) {
    Candidate result;
    if (!render || !shellView || !fromPoint)
        return result;
    ComPtr<IAccessible> accessible;
    AccessibleVariant child;
    if (FAILED(fromPoint(physical, &accessible, &child.value)) || !accessible ||
        child.value.vt != VT_I4)
        return result;
    for (int depth = 0; accessible && depth < 12; ++depth) {
        AccessibleVariant role;
        HRESULT roleHr = accessible->get_accRole(child.value, &role.value);
        if (SUCCEEDED(roleHr) && role.value.vt == VT_I4 &&
            (role.value.lVal == ROLE_SYSTEM_LISTITEM ||
             role.value.lVal == ROLE_SYSTEM_ROW)) {
            AccessibleVariant state;
            AccessibleName name;
            LONG left = 0, top = 0, width = 0, height = 0;
            if (FAILED(accessible->get_accState(child.value, &state.value)) ||
                state.value.vt != VT_I4 ||
                (state.value.lVal &
                 (STATE_SYSTEM_INVISIBLE | STATE_SYSTEM_OFFSCREEN)) ||
                FAILED(accessible->get_accName(child.value, &name.value)) ||
                !name.value || !SysStringLen(name.value) ||
                SysStringLen(name.value) > 32768 ||
                FAILED(accessible->accLocation(&left, &top, &width, &height,
                                               child.value)) ||
                width <= 0 || height <= 0)
                return result;
            // MSAA supplies origin + size. Check addition before narrowing so
            // malformed provider geometry cannot wrap into a valid hit box.
            LONGLONG right = LONGLONG(left) + width;
            LONGLONG bottom = LONGLONG(top) + height;
            if (right > LONG_MAX || right < LONG_MIN || bottom > LONG_MAX ||
                bottom < LONG_MIN)
                return result;
            RECT bounds{left, top, LONG(right), LONG(bottom)};
            if (!PtInRect(&bounds, physical))
                return result;
            result.window = render;
            result.shellView = shellView;
            result.screen = bounds;
            result.name.assign(name.value, SysStringLen(name.value));
            // Distinguish this backend from UIA IDs without retaining COM
            // identities. Same() also compares window, view, name, and bounds.
            result.runtimeId = {0x4d534141, int(role.value.lVal),
                                int(child.value.lVal)};
            return result;
        }
        if (child.value.lVal != CHILDID_SELF) {
            // The point's simple child belongs to this IAccessible object.
            // Ascend to that object's SELF before asking for its parent.
            child.value.lVal = CHILDID_SELF;
            continue;
        }
        ComPtr<IDispatch> dispatch;
        if (FAILED(accessible->get_accParent(&dispatch)) || !dispatch)
            break;
        ComPtr<IAccessible> parent;
        if (FAILED(dispatch.As(&parent)) || !parent)
            break;
        accessible = std::move(parent);
    }
    return result;
}

Candidate Hit(IUIAutomation* automation,
              IUIAutomationTreeWalker* walker,
              POINT cursor,
              AccessiblePointFn fromPoint = nullptr) {
    Candidate result;
    HWND under = WindowFromPoint(cursor);
    DWORD pid = 0;
    GetWindowThreadProcessId(under, &pid);
    if (pid != GetCurrentProcessId())
        return result;
    HWND root = GetAncestor(under, GA_ROOT);
    if (!SupportedRoot(root))
        return result;
    HWND view = nullptr, render = nullptr;
    for (HWND p = under; p && p != root; p = GetParent(p)) {
        if (!render &&
            (ClassIs(p, L"DirectUIHWND") || ClassIs(p, L"SysListView32")))
            render = p;
        if (ClassIs(p, L"SHELLDLL_DefView")) {
            view = p;
            break;
        }
    }
    if (!view || !render)
        return result;
    if (!automation || !walker)
        return HitAccessible(render, view, cursor, fromPoint);
    ComPtr<IUIAutomationElement> element;
    if (FAILED(automation->ElementFromPoint(cursor, &element)))
        return result;
    for (int depth = 0; element && depth < 12; ++depth) {
        CONTROLTYPEID type = 0;
        element->get_CurrentControlType(&type);
        if (type == UIA_ListItemControlTypeId ||
            type == UIA_DataItemControlTypeId) {
            BSTR name = nullptr;
            RECT bounds{};
            BOOL offscreen = TRUE;
            element->get_CurrentIsOffscreen(&offscreen);
            if (SUCCEEDED(element->get_CurrentName(&name)) && name &&
                SUCCEEDED(element->get_CurrentBoundingRectangle(&bounds)) &&
                !offscreen && PtInRect(&bounds, cursor)) {
                result.window = render;
                result.shellView = view;
                result.screen = bounds;
                result.name = name;
                SAFEARRAY* id = nullptr;
                if (SUCCEEDED(element->GetRuntimeId(&id)) && id) {
                    LONG lo = 0, hi = -1;
                    int* values = nullptr;
                    SafeArrayGetLBound(id, 1, &lo);
                    SafeArrayGetUBound(id, 1, &hi);
                    if (hi >= lo && hi - lo < 128 &&
                        SUCCEEDED(SafeArrayAccessData(
                            id, reinterpret_cast<void**>(&values)))) {
                        result.runtimeId.assign(values, values + (hi - lo + 1));
                        SafeArrayUnaccessData(id);
                    }
                    SafeArrayDestroy(id);
                }
            }
            SysFreeString(name);
            break;
        }
        ComPtr<IUIAutomationElement> parent;
        if (FAILED(walker->GetParentElement(element.Get(), &parent)))
            break;
        element = std::move(parent);
    }
    return result;
}

ComPtr<IFolderView2> ViewFolder(const Candidate& c, IShellWindows* windows) {
    long count = 0;
    if (FAILED(windows->get_Count(&count)))
        return {};
    for (long i = 0; i < count && !g->stopping.load(); ++i) {
        VARIANT index{};
        index.vt = VT_I4;
        index.lVal = i;
        ComPtr<IDispatch> dispatch;
        ComPtr<IServiceProvider> service;
        ComPtr<IShellBrowser> browser;
        ComPtr<IShellView> view;
        if (FAILED(windows->Item(index, &dispatch)) || !dispatch ||
            FAILED(dispatch.As(&service)) ||
            FAILED(service->QueryService(SID_STopLevelBrowser,
                                         IID_PPV_ARGS(&browser))) ||
            FAILED(browser->QueryActiveShellView(&view)))
            continue;
        HWND viewWindow = nullptr;
        view->GetWindow(&viewWindow);
        if (!viewWindow || !IsWindowVisible(viewWindow) ||
            !(viewWindow == c.shellView || IsChild(viewWindow, c.window)))
            continue;
        ComPtr<IFolderView2> folder;
        if (FAILED(view.As(&folder)))
            continue;
        return folder;
    }
    return {};
}
ComPtr<IFolderView2> TrackedFolder(const Candidate& c);
void ForgetTrackedWindow(HWND w);
void ClearTrackedViews();
ComPtr<IFolderView2> DialogFolder(const Candidate& c) {
    // The native Shell view exposes its owning IShellBrowser through the
    // common-dialog compatibility message. Its return value is borrowed.
    // Never probe arbitrary host controls or take ownership of that pointer.
    if (!ClassIs(c.shellView, L"SHELLDLL_DefView") ||
        !ClassIs(GetAncestor(c.shellView, GA_ROOT), L"#32770") ||
        GetWindowThreadProcessId(c.shellView, nullptr) != GetCurrentThreadId())
        return {};
    auto browser = reinterpret_cast<IShellBrowser*>(
        SendMessageW(c.shellView, WM_USER + 7, 0, 0));
    // Modern Windows dialogs answer on the dialog root; some Shell versions
    // answer on the view itself. Both are queried only on their owning thread.
    if (!browser)
        browser = reinterpret_cast<IShellBrowser*>(
            SendMessageW(GetAncestor(c.shellView, GA_ROOT), WM_USER + 7, 0, 0));
    if (!browser)
        return {};
    ComPtr<IShellView> view;
    if (FAILED(browser->QueryActiveShellView(&view)) || !view)
        return {};
    HWND window = nullptr;
    if (FAILED(view->GetWindow(&window)) || window != c.shellView)
        return {};
    ComPtr<IFolderView2> folder;
    view.As(&folder);
    return folder;
}
std::vector<BYTE> FolderIdentity(IFolderView2* folder) {
    ComPtr<IPersistFolder2> persist;
    if (!folder || FAILED(folder->GetFolder(IID_PPV_ARGS(&persist))))
        return {};
    PIDLIST_ABSOLUTE pidl = nullptr;
    std::vector<BYTE> identity;
    if (SUCCEEDED(persist->GetCurFolder(&pidl)) && pidl) {
        auto bytes = reinterpret_cast<const BYTE*>(pidl);
        identity.assign(bytes, bytes + ILGetSize(pidl));
    }
    CoTaskMemFree(pidl);
    return identity;
}
std::wstring ResolveFilesystemName(const std::wstring& directory,
                                   const std::wstring& label) {
    if (directory.empty() || label.empty() || label == L"." || label == L".." ||
        label.find_first_of(L"\\/:*?\"<>|") != std::wstring::npos)
        return {};
    if (!g->cfg.network) {
        if (PathIsUNCW(directory.c_str()))
            return {};
        if (directory.size() > 2 && directory[1] == L':') {
            wchar_t root[]{directory[0], L':', L'\\', L'\0'};
            if (GetDriveTypeW(root) == DRIVE_REMOTE)
                return {};
        }
    }
    std::wstring prefix = directory;
    if (prefix.back() != L'\\')
        prefix += L'\\';
    // Arbitrary localized aliases cannot be resolved by a filename/stem query.
    // Refuse that uncommon case rather than confuse an alias with another file.
    std::wstring ini = prefix + L"desktop.ini";
    if (GetFileAttributesW(ini.c_str()) != INVALID_FILE_ATTRIBUTES) {
        wchar_t aliases[1024]{};
        if (GetPrivateProfileSectionW(L"LocalizedFileNames", aliases,
                                      ARRAYSIZE(aliases), ini.c_str()))
            return {};
    }
    std::wstring found;
    std::set<std::wstring> seen;
    int matches = 0;
    uint64_t deadline = GetTickCount64() + 150;
    // Query exact name and exact stem only. No Shell-view item enumeration,
    // virtual-item realization, selection, or scrolling is involved.
    for (const auto& pattern : {label, label + L".*"}) {
        WIN32_FIND_DATAW data{};
        HANDLE search =
            FindFirstFileExW((prefix + pattern).c_str(), FindExInfoBasic, &data,
                             FindExSearchNameMatch, nullptr, 0);
        if (search == INVALID_HANDLE_VALUE) {
            if (GetLastError() != ERROR_FILE_NOT_FOUND)
                return {};
            continue;
        }
        do {
            if (g->stopping.load() || GetTickCount64() > deadline) {
                FindClose(search);
                return {};
            }
            std::wstring filename = data.cFileName;
            auto dot = filename.find_last_of(L'.');
            std::wstring stem =
                dot == std::wstring::npos ? filename : filename.substr(0, dot);
            if (filename != label && stem != label)
                continue;
            std::wstring path = prefix + filename;
            if (!seen.insert(path).second)
                continue;
            SHFILEINFOW info{};
            if (!SHGetFileInfoW(path.c_str(), 0, &info, sizeof(info),
                                SHGFI_DISPLAYNAME) ||
                label != info.szDisplayName)
                continue;
            if (++matches > 1) {
                FindClose(search);
                return {};
            }
            // Count matching folders, pictures and shortcuts too: with hidden
            // extensions they can have exactly the same displayed name as a
            // video.
            if (!(data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
                SupportedPath(path))
                found = std::move(path);
        } while (FindNextFileW(search, &data));
        DWORD error = GetLastError();
        FindClose(search);
        if (error != ERROR_NO_MORE_FILES)
            return {};
    }
    return matches == 1 ? found : std::wstring();
}
std::wstring ResolveInFolder(const Candidate& c, IFolderView2* folder) {
    if (!folder)
        return {};
    FOLDERVIEWMODE mode{};
    int icon = 0;
    if (FAILED(folder->GetViewModeAndIconSize(&mode, &icon)) || icon < 48 ||
        (mode != FVM_ICON && mode != FVM_THUMBNAIL && mode != FVM_THUMBSTRIP))
        return {};
    auto identity = FolderIdentity(folder);
    if (identity.empty())
        return {};
    std::vector<wchar_t> directory(32768);
    if (!SHGetPathFromIDListEx(
            reinterpret_cast<PCIDLIST_ABSOLUTE>(identity.data()),
            directory.data(), DWORD(directory.size()), GPFIDL_DEFAULT))
        return {};
    return ResolveFilesystemName(directory.data(), c.name);
}

UINT BindMessage() {
    static UINT message =
        RegisterWindowMessageW(L"Windhawk_EVS_BindView_" WH_MOD_ID);
    return message;
}

// A posted UI-thread task avoids IOleWindow::GetWindow calls from the MTA
// (which can fail with RPC_E_CANTCALLOUT_ININPUTSYNCCALL in real Explorer).
// Only a standard marshaled IFolderView2 crosses back to the sensor thread.
void BindOnUi(HWND window, uint64_t token) {
    std::shared_ptr<BindRequest> request;
    {
        std::lock_guard lock(g->bindMutex);
        auto it = g->bindings.find(token);
        if (it == g->bindings.end())
            return;
        request = it->second;
        request->started = true;
        if (request->cancelled || g->stopping.load() ||
            GetTickCount64() < g->scrollQuietUntil.load()) {
            request->result = E_ABORT;
            SetEvent(request->done);
            return;
        }
    }
    try {
        Candidate c;
        c.window = window;
        c.shellView = request->shellView;
        ComPtr<IFolderView2> folder;
        if (ClassIs(GetAncestor(window, GA_ROOT), L"#32770")) {
            folder = DialogFolder(c);
            request->result = folder ? S_OK : E_NOINTERFACE;
        } else {
            ComPtr<IShellWindows> windows;
            request->result =
                CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
                                 IID_PPV_ARGS(&windows));
            if (SUCCEEDED(request->result))
                folder = ViewFolder(c, windows.Get());
        }
        if (!folder)
            folder = TrackedFolder(c);
        if (folder)
            request->result = CoMarshalInterThreadInterfaceInStream(
                IID_IFolderView2, folder.Get(), &request->stream);
        else if (SUCCEEDED(request->result))
            request->result = E_NOINTERFACE;
    } catch (...) {
        request->result = E_FAIL;
    }
    SetEvent(request->done);
}

ComPtr<IFolderView2> BindFolder(const Candidate& c) {
    auto request = std::make_shared<BindRequest>();
    if (!request->done.h) {
        g->lastBindResult.store(HRESULT_FROM_WIN32(GetLastError()));
        return {};
    }
    request->window = c.window;
    request->shellView = c.shellView;
    {
        std::lock_guard lock(g->bindMutex);
        request->token = ++g->nextBindToken;
        g->bindings.emplace(request->token, request);
    }
    bool posted = PostMessageW(c.window, BindMessage(), WPARAM(request->token),
                               0) != FALSE;
    HANDLE events[]{request->done.h, g->stop.h};
    DWORD wait =
        posted ? WaitForMultipleObjects(2, events, FALSE, 1500) : WAIT_FAILED;
    if (wait != WAIT_OBJECT_0) {
        bool running = false;
        {
            std::lock_guard lock(g->bindMutex);
            request->cancelled = true;
            running = request->started;
            if (!running)
                g->bindings.erase(request->token);
        }
        // A queued token owns no raw pointer. A task already executing must
        // finish before unloading; never detach a callback from the mod DLL.
        if (running)
            WaitForSingleObject(request->done, INFINITE);
    }
    ComPtr<IFolderView2> folder;
    if (request->stream) {
        HRESULT result = CoGetInterfaceAndReleaseStream(request->stream,
                                                        IID_PPV_ARGS(&folder));
        request->stream = nullptr;
        if (FAILED(result))
            request->result = result;
    }
    {
        std::lock_guard lock(g->bindMutex);
        g->bindings.erase(request->token);
    }
    HRESULT finalResult =
        request->cancelled || g->stopping.load() ? E_ABORT : request->result;
    g->lastBindResult.store(finalResult);
    if (FAILED(finalResult))
        return {};
    return folder;
}

void MousePosition(HWND w, POINT point) {
    RECT dirty{};
    bool redraw = false;
    {
        std::lock_guard lock(g->mutex);
        auto& t = g->target;
        if (t.window != w || !PtInRect(&t.item, point))
            return;
        double fraction =
            std::clamp(double(point.x - t.item.left) /
                           std::max(1L, t.item.right - t.item.left - 1),
                       0.0, 1.0);
        if (fraction != t.fraction) {
            int desired = Position(fraction, g->cfg.samples);
            if (desired != t.desired)
                g->seekRevision.fetch_add(1);
            t.desired = desired;
            t.fraction = fraction;
            dirty = t.item;
            redraw = true;
        }
    }
    if (redraw) {
        Repaint(w, dirty);
        SetEvent(g->wake);
    }
}

// WM_NCDESTROY removes the utility subclass before entering our callback.
// Keep that final callback accounted for even after its HWND leaves the set.
struct SubclassLifetime {
    SubclassLifetime() {
        std::lock_guard lock(g->subclassMutex);
        ++g->callbacks;
        ResetEvent(g->callbacksDone);
    }
    ~SubclassLifetime() {
        std::lock_guard lock(g->subclassMutex);
        if (!--g->callbacks)
            SetEvent(g->callbacksDone);
    }
};
bool RelevantWindow(HWND w) {
    HWND root = GetAncestor(w, GA_ROOT);
    HWND target = nullptr;
    {
        std::lock_guard lock(g->mutex);
        target = g->target.window;
    }
    if (target)
        return root && root == GetAncestor(target, GA_ROOT);
    return root && (root == g->sensorRoot.load() ||
                    root == GetAncestor(GetForegroundWindow(), GA_ROOT));
}
HWND RenderForWindow(HWND w) {
    HWND render = nullptr;
    for (HWND parent = w; parent; parent = GetParent(parent)) {
        if (!render && (ClassIs(parent, L"DirectUIHWND") ||
                        ClassIs(parent, L"SysListView32")))
            render = parent;
        if (ClassIs(parent, L"SHELLDLL_DefView"))
            return render;
    }
    return nullptr;
}
struct QueuedInput {
    HWND window = nullptr;
    UINT message = 0;
    WPARAM wp = 0;
    LPARAM lp = 0;
    bool pending = false;
};
thread_local QueuedInput queuedInput;
bool InputWasObserved(HWND w, UINT msg, WPARAM wp, LPARAM lp) {
    if (queuedInput.pending && queuedInput.window == w &&
        queuedInput.message == msg && queuedInput.wp == wp &&
        queuedInput.lp == lp) {
        queuedInput.pending = false;
        return true;
    }
    return false;
}
bool HandleInput(HWND w, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR flags) {
    HWND render = reinterpret_cast<HWND>(flags);
    POINT mouse{(short)LOWORD(lp), (short)HIWORD(lp)};
    if (render && render != w &&
        (msg == WM_MOUSEMOVE || msg == WM_MBUTTONDOWN ||
         msg == WM_MBUTTONDBLCLK))
        if (!ClientPointToClient(w, render, mouse))
            return false;
    if (msg == WM_POINTERUPDATE && render) {
        wp = 0;  // Pointer wParam is a pointer ID, not mouse MK_* flags.
        mouse = {(short)LOWORD(lp), (short)HIWORD(lp)};
        if (!PhysicalPointToClient(render, mouse))
            return false;
        if ((GetAsyncKeyState(VK_LBUTTON) | GetAsyncKeyState(VK_RBUTTON) |
             GetAsyncKeyState(VK_MBUTTON)) &
            0x8000)
            wp |= MK_LBUTTON;
    }
    if (((msg == WM_KEYDOWN && wp == VK_ESCAPE) || msg == WM_LBUTTONDOWN ||
         msg == WM_LBUTTONDBLCLK || msg == WM_RBUTTONDOWN ||
         msg == WM_RBUTTONDBLCLK || (msg == WM_MBUTTONDOWN && !g->cfg.pin)) &&
        RelevantWindow(w)) {
        g->cancelRevision.fetch_add(1);
        ClearTarget();
        SetEvent(g->sensorWake);
    }
    if ((msg == WM_MBUTTONDOWN || msg == WM_MBUTTONDBLCLK) &&
        !(wp & (MK_LBUTTON | MK_RBUTTON)) &&
        (!GetCapture() || GetCapture() == w) &&
        QueueThumbnail(render, mouse, (wp & MK_SHIFT) != 0)) {
        g->middleButtonWindow.store(w);
        SetCapture(w);
        return true;
    }
    if (msg == WM_MBUTTONUP) {
        HWND expected = w;
        if (g->middleButtonWindow.compare_exchange_strong(expected, nullptr)) {
            if (GetCapture() == w)
                ReleaseCapture();
            return true;
        }
    }
    if (msg == WM_CAPTURECHANGED || msg == WM_CANCELMODE) {
        HWND expected = w;
        bool ours =
            g->middleButtonWindow.compare_exchange_strong(expected, nullptr);
        if (ours && msg == WM_CANCELMODE && GetCapture() == w)
            ReleaseCapture();
    }
    if (render && (msg == WM_MOUSEMOVE || msg == WM_POINTERUPDATE) &&
        !(wp & (MK_LBUTTON | MK_RBUTTON | MK_MBUTTON))) {
        // Interactive scrubbing never waits for UIA, Shell COM, or FFmpeg.
        POINT point = mouse;
        bool outside = false;
        {
            std::lock_guard lock(g->mutex);
            outside =
                g->target.window == render && !PtInRect(&g->target.item, point);
        }
        if (outside)
            ClearTarget();
        MousePosition(render, point);
        TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, w, 0};
        TrackMouseEvent(&track);
    }
    if (msg == WM_NCMOUSEMOVE || msg == WM_POINTERUPDATE ||
        msg == WM_MOUSEMOVE || msg == WM_MOUSEHOVER || msg == WM_SETFOCUS ||
        msg == WM_KEYUP || msg == WM_LBUTTONUP || msg == WM_RBUTTONUP ||
        msg == WM_MBUTTONUP)
        SetEvent(g->sensorWake);
    bool leftRender = false;
    if (msg == WM_MOUSELEAVE && render) {
        POINT cursor{};
        GetCursorPos(&cursor);
        HWND under = WindowFromPoint(cursor);
        leftRender = under != render && !IsChild(render, under);
    }
    if ((leftRender || msg == WM_MOUSEWHEEL || msg == WM_MOUSEHWHEEL ||
         msg == WM_HSCROLL || msg == WM_VSCROLL ||
         (msg == WM_KEYDOWN && wp != VK_ESCAPE) || msg == WM_CANCELMODE) &&
        RelevantWindow(w)) {
        if (msg == WM_MOUSEWHEEL || msg == WM_MOUSEHWHEEL ||
            msg == WM_HSCROLL || msg == WM_VSCROLL)
            g->scrollQuietUntil.store(GetTickCount64() + 140);
        g->layoutRevision.fetch_add(1);
        ClearTarget();
        SetEvent(g->sensorWake);
    }
    return false;
}
LRESULT CALLBACK
ViewSubclass(HWND w, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR flags) {
    SubclassLifetime lifetime;
    // Lifetime records must disappear even during shutdown.
    if (msg == WM_NCDESTROY)
        ForgetTrackedWindow(w);
    if (msg == BindMessage()) {
        BindOnUi(w, uint64_t(wp));
        return 0;
    }
    if (g->stopping.load())
        return DefSubclassProc(w, msg, wp, lp);
    if (msg == WM_THEMECHANGED || msg == WM_SETTINGCHANGE ||
        msg == WM_SYSCOLORCHANGE || msg == WM_DWMCOLORIZATIONCOLORCHANGED) {
        g->colorDirty.store(true);
        SetEvent(g->sensorWake);
    }
    HWND render = reinterpret_cast<HWND>(flags);
    if (!InputWasObserved(w, msg, wp, lp) && HandleInput(w, msg, wp, lp, flags))
        return 0;
    bool itemsChanged = false;
    if (msg == WM_NOTIFY && lp) {
        const auto* notification = reinterpret_cast<const NMHDR*>(lp);
        itemsChanged = notification->code == LVN_INSERTITEM ||
                       notification->code == LVN_DELETEITEM ||
                       notification->code == LVN_DELETEALLITEMS ||
                       notification->code == LVN_COLUMNCLICK;
    }
    if (msg == WM_NCDESTROY) {
        HWND expected = w;
        if (g->middleButtonWindow.compare_exchange_strong(expected, nullptr) &&
            GetCapture() == w)
            ReleaseCapture();
        std::lock_guard lock(g->subclassMutex);
        g->subclassed.erase(w);
    }
    if ((msg == WM_SIZE || msg == WM_WINDOWPOSCHANGED || msg == WM_SHOWWINDOW ||
         msg == WM_COMMAND || msg == WM_SETTEXT || msg == WM_NCDESTROY ||
         itemsChanged || msg == WM_ACTIVATE) &&
        RelevantWindow(w)) {
        g->layoutRevision.fetch_add(1);
        ClearTarget();
        SetEvent(g->sensorWake);
    }
    if (render == w && (msg == WM_PAINT || msg == WM_PRINTCLIENT)) {
        HWND previous = paintWindow;
        RECT previousUpdate = paintUpdate;
        paintWindow = w;
        if (msg != WM_PAINT || !GetUpdateRect(w, &paintUpdate, FALSE))
            GetClientRect(w, &paintUpdate);
        LRESULT result = DefSubclassProc(w, msg, wp, lp);
        paintWindow = previous;
        paintUpdate = previousUpdate;
        return result;
    }
    return DefSubclassProc(w, msg, wp, lp);
}
LRESULT CALLBACK QueueMessageHook(int code, WPARAM remove, LPARAM parameter);
bool EnsureMessageHook(HWND w) {
    DWORD pid = 0;
    DWORD thread = GetWindowThreadProcessId(w, &pid);
    if (!thread || pid != GetCurrentProcessId())
        return false;
    std::lock_guard lock(g->subclassMutex);
    if (g->stopping.load())
        return false;
    // Thread IDs are reusable. Retain the actual thread object and retire
    // terminated threads during discovery, never on an idle polling clock.
    for (auto it = g->messageHooks.begin(); it != g->messageHooks.end();) {
        if (WaitForSingleObject(it->second->thread, 0) == WAIT_OBJECT_0)
            // Windows has already removed this thread's hooks.
            it = g->messageHooks.erase(it);
        else
            ++it;
    }
    if (auto it = g->messageHooks.find(thread); it != g->messageHooks.end())
        return WaitForSingleObject(it->second->thread, 0) == WAIT_TIMEOUT;
    auto entry =
        std::make_unique<MessageHook>(OpenThread(SYNCHRONIZE, FALSE, thread));
    if (!entry->thread.h) {
        Wh_Log(L"Cannot track Explorer UI thread: error=%u", GetLastError());
        return false;
    }
    // A window/thread may disappear between discovery and OpenThread.
    // Revalidate ownership while holding the thread's stable identity.
    DWORD currentPid = 0;
    if (GetWindowThreadProcessId(w, &currentPid) != thread ||
        currentPid != GetCurrentProcessId() ||
        WaitForSingleObject(entry->thread, 0) != WAIT_TIMEOUT)
        return false;
    // Same-process, per-thread hook: callback runs only when a message is
    // available, never while GetMessage is blocked waiting for input.
    HHOOK hook =
        SetWindowsHookExW(WH_GETMESSAGE, QueueMessageHook, nullptr, thread);
    if (!hook) {
        Wh_Log(L"Cannot observe Explorer UI message queue: error=%u",
               GetLastError());
        return false;
    }
    entry->hook = hook;
    if (WaitForSingleObject(entry->thread, 0) != WAIT_TIMEOUT)
        return false;
    g->messageHooks.emplace(thread, std::move(entry));
    return true;
}
bool Attach(HWND w) {
    if (!EnsureMessageHook(w))
        return false;
    {
        std::lock_guard lock(g->subclassMutex);
        if (g->stopping.load())
            return false;
        if (g->subclassed.count(w))
            return true;
        ++g->attaching;
        ResetEvent(g->attached);
    }
    // Classification is immutable for a window's lifetime, not a per-message
    // class query on Explorer's paint/input path.
    DWORD_PTR flags = reinterpret_cast<DWORD_PTR>(RenderForWindow(w));
    bool installed =
        WindhawkUtils::SetWindowSubclassFromAnyThread(w, ViewSubclass, flags);
    std::lock_guard lock(g->subclassMutex);
    installed = installed && IsWindow(w);
    if (installed)
        g->subclassed.insert(w);
    if (!--g->attaching)
        SetEvent(g->attached);
    return installed;
}

// Native Shell-view lifetime tracking for hosts outside IShellWindows.
using ShellCreate1 = HRESULT(STDMETHODCALLTYPE*)(IShellView*,
                                                 IShellView*,
                                                 LPCFOLDERSETTINGS,
                                                 IShellBrowser*,
                                                 RECT*,
                                                 HWND*);
using ShellCreate2 = HRESULT(STDMETHODCALLTYPE*)(IShellView2*,
                                                 LPSV2CVW2_PARAMS);
using ShellCreate3 = HRESULT(STDMETHODCALLTYPE*)(IShellView3*,
                                                 IShellBrowser*,
                                                 IShellView*,
                                                 SV3CVW3_FLAGS,
                                                 FOLDERFLAGS,
                                                 FOLDERFLAGS,
                                                 FOLDERVIEWMODE,
                                                 const SHELLVIEWID*,
                                                 const RECT*,
                                                 HWND*);
using ShellDestroy = HRESULT(STDMETHODCALLTYPE*)(IShellView*);
using ShellFactory = HRESULT(WINAPI*)(const SFV_CREATE*, IShellView**);
using WithinLoaderCallout = BOOLEAN(NTAPI*)();

enum class ShellViewHookKind : unsigned { Create1, Create2, Create3, Destroy };
constexpr size_t kShellViewHookSlots = 8;
struct ShellViewHookSlot {
    void* target = nullptr;
    void* original = nullptr;
    bool retired = false;
};
// POD tables survive Stop until Windhawk has removed every function hook.
ShellViewHookSlot shellViewHooks[4][kShellViewHookSlots]{};
ShellFactory shellFactoryOriginal = nullptr;
WithinLoaderCallout withinLoaderCallout = nullptr;
bool shellViewHookOperationsPending = false;  // protected by hookMutex
thread_local unsigned shellViewCreationDepth = 0;
constexpr PCWSTR kTrackedShellViewProperty =
    L"Windhawk_EVS_TrackedBorrowedShellView_v1";

bool ShellViewLoaderContextSafe() {
    return withinLoaderCallout && !withinLoaderCallout();
}
void ClearTrackedViews() {
    std::lock_guard lock(g->viewMutex);
    for (const auto& entry : g->shellViews)
        if (GetPropW(entry.first, kTrackedShellViewProperty) ==
            reinterpret_cast<HANDLE>(entry.second.view))
            RemovePropW(entry.first, kTrackedShellViewProperty);
    g->shellViews
        .clear();  // All pointers are borrowed: deliberately no Release.
}
void DisableTrackedViews() {
    g->viewTrackingDisabled.store(true);
    ClearTrackedViews();
}
void ForgetTrackedWindow(HWND window) {
    std::lock_guard lock(g->viewMutex);
    auto it = g->shellViews.find(window);
    if (it == g->shellViews.end())
        return;
    if (GetPropW(window, kTrackedShellViewProperty) ==
        reinterpret_cast<HANDLE>(it->second.view))
        RemovePropW(window, kTrackedShellViewProperty);
    g->shellViews.erase(it);
}
void ForgetTrackedView(IShellView* view) {
    // Called on the interface's UI thread, before DestroyViewWindow can destroy
    // the HWND or release the host's ownership of the view.
    // Canonicalize while the caller still owns the object. Pointer+thread
    // matching also avoids erasing an HWND subsequently reused by another view.
    ComPtr<IShellView> canonical;
    if (SUCCEEDED(view->QueryInterface(IID_PPV_ARGS(&canonical)))) {
        std::lock_guard lock(g->viewMutex);
        for (auto it = g->shellViews.begin(); it != g->shellViews.end();) {
            if (it->second.thread == GetCurrentThreadId() &&
                it->second.view == canonical.Get()) {
                if (GetPropW(it->first, kTrackedShellViewProperty) ==
                    reinterpret_cast<HANDLE>(it->second.view))
                    RemovePropW(it->first, kTrackedShellViewProperty);
                it = g->shellViews.erase(it);
            } else
                ++it;
        }
    }
}
void TrackCreatedShellView(IUnknown* source, HWND expectedWindow) {
    if (!expectedWindow || g->stopping.load() || g->viewTrackingDisabled.load())
        return;
    if (!ShellViewLoaderContextSafe()) {
        DisableTrackedViews();
        return;
    }
    ComPtr<IShellView> view;
    HWND window = nullptr;
    DWORD pid = 0;
    if (FAILED(source->QueryInterface(IID_PPV_ARGS(&view))) ||
        FAILED(view->GetWindow(&window)) || window != expectedWindow ||
        GetWindowThreadProcessId(window, &pid) != GetCurrentThreadId() ||
        pid != GetCurrentProcessId() || !ClassIs(window, L"SHELLDLL_DefView") ||
        !SupportedRoot(GetAncestor(window, GA_ROOT)))
        return;
    // The creation method has returned, so native view initialization has
    // finished before we attach the lifetime subclass. NCDESTROY now retires
    // this entry even if the host destroys the HWND directly.
    if (!Attach(window))
        return;
    try {
        std::lock_guard lock(g->viewMutex);
        if (!g->stopping.load() && !g->viewTrackingDisabled.load() &&
            IsWindow(window) &&
            GetWindowThreadProcessId(window, nullptr) == GetCurrentThreadId() &&
            SetPropW(window, kTrackedShellViewProperty,
                     reinterpret_cast<HANDLE>(view.Get())))
            g->shellViews.insert_or_assign(
                window, TrackedView{view.Get(), GetCurrentThreadId()});
    } catch (...) {
        if (GetPropW(window, kTrackedShellViewProperty) ==
            reinterpret_cast<HANDLE>(view.Get()))
            RemovePropW(window, kTrackedShellViewProperty);
        DisableTrackedViews();
    }
    // The local QI reference is released here. The map never extends the host's
    // ownership; only the host's still-live view window makes the entry usable.
}
ComPtr<IFolderView2> TrackedFolder(const Candidate& candidate) {
    if (g->stopping.load() || g->viewTrackingDisabled.load() ||
        !ShellViewLoaderContextSafe())
        return {};
    DWORD pid = 0;
    if (GetWindowThreadProcessId(candidate.shellView, &pid) !=
            GetCurrentThreadId() ||
        pid != GetCurrentProcessId() ||
        !ClassIs(candidate.shellView, L"SHELLDLL_DefView") ||
        !SupportedRoot(GetAncestor(candidate.shellView, GA_ROOT)) ||
        !(candidate.window == candidate.shellView ||
          IsChild(candidate.shellView, candidate.window)))
        return {};
    IShellView* borrowed = nullptr;
    {
        std::lock_guard lock(g->viewMutex);
        auto it = g->shellViews.find(candidate.shellView);
        if (it == g->shellViews.end() ||
            it->second.thread != GetCurrentThreadId() ||
            GetPropW(candidate.shellView, kTrackedShellViewProperty) !=
                reinterpret_cast<HANDLE>(it->second.view))
            return {};
        borrowed = it->second.view;
    }
    // A window's destruction and this QI execute on the same UI thread. Never
    // copy this borrowed pointer to the sensor thread or make COM calls while
    // holding viewMutex. BindOnUi marshals the returned owning IFolderView2.
    HWND actualWindow = nullptr;
    if (FAILED(borrowed->GetWindow(&actualWindow)) ||
        actualWindow != candidate.shellView)
        return {};
    ComPtr<IFolderView2> folder;
    borrowed->QueryInterface(IID_PPV_ARGS(&folder));
    return folder;
}

template <size_t I>
HRESULT STDMETHODCALLTYPE ShellCreate1Hook(IShellView* view,
                                           IShellView* previous,
                                           LPCFOLDERSETTINGS settings,
                                           IShellBrowser* browser,
                                           RECT* bounds,
                                           HWND* window) {
    SubclassLifetime lifetime;
    ++shellViewCreationDepth;
    auto original =
        reinterpret_cast<ShellCreate1>(shellViewHooks[0][I].original);
    HRESULT result =
        original(view, previous, settings, browser, bounds, window);
    if (!--shellViewCreationDepth && SUCCEEDED(result) && !g->stopping.load() &&
        !g->viewTrackingDisabled.load() && window)
        TrackCreatedShellView(view, *window);
    return result;
}
template <size_t I>
HRESULT STDMETHODCALLTYPE ShellCreate2Hook(IShellView2* view,
                                           LPSV2CVW2_PARAMS parameters) {
    SubclassLifetime lifetime;
    ++shellViewCreationDepth;
    auto original =
        reinterpret_cast<ShellCreate2>(shellViewHooks[1][I].original);
    HRESULT result = original(view, parameters);
    if (!--shellViewCreationDepth && SUCCEEDED(result) && !g->stopping.load() &&
        !g->viewTrackingDisabled.load() && parameters)
        TrackCreatedShellView(view, parameters->hwndView);
    return result;
}
template <size_t I>
HRESULT STDMETHODCALLTYPE ShellCreate3Hook(IShellView3* view,
                                           IShellBrowser* browser,
                                           IShellView* previous,
                                           SV3CVW3_FLAGS viewFlags,
                                           FOLDERFLAGS mask,
                                           FOLDERFLAGS flags,
                                           FOLDERVIEWMODE mode,
                                           const SHELLVIEWID* id,
                                           const RECT* bounds,
                                           HWND* window) {
    SubclassLifetime lifetime;
    ++shellViewCreationDepth;
    auto original =
        reinterpret_cast<ShellCreate3>(shellViewHooks[2][I].original);
    HRESULT result = original(view, browser, previous, viewFlags, mask, flags,
                              mode, id, bounds, window);
    if (!--shellViewCreationDepth && SUCCEEDED(result) && !g->stopping.load() &&
        !g->viewTrackingDisabled.load() && window)
        TrackCreatedShellView(view, *window);
    return result;
}
template <size_t I>
HRESULT STDMETHODCALLTYPE ShellDestroyHook(IShellView* view) {
    SubclassLifetime lifetime;
    if (!g->stopping.load() && !g->viewTrackingDisabled.load()) {
        if (ShellViewLoaderContextSafe())
            ForgetTrackedView(view);
        else
            DisableTrackedViews();
    }
    auto original =
        reinterpret_cast<ShellDestroy>(shellViewHooks[3][I].original);
    return original(view);
}
#define EVS_VIEW_HOOKS(method)                                              \
    reinterpret_cast<void*>(method<0>), reinterpret_cast<void*>(method<1>), \
        reinterpret_cast<void*>(method<2>),                                 \
        reinterpret_cast<void*>(method<3>),                                 \
        reinterpret_cast<void*>(method<4>),                                 \
        reinterpret_cast<void*>(method<5>),                                 \
        reinterpret_cast<void*>(method<6>), reinterpret_cast<void*>(method<7>)
void* const shellViewDetours[4][kShellViewHookSlots]{
    {EVS_VIEW_HOOKS(ShellCreate1Hook)},
    {EVS_VIEW_HOOKS(ShellCreate2Hook)},
    {EVS_VIEW_HOOKS(ShellCreate3Hook)},
    {EVS_VIEW_HOOKS(ShellDestroyHook)}};
#undef EVS_VIEW_HOOKS

// Called only with hookMutex held. A different-signature collision can occur
// with generic COM stubs; never install two incompatible detours on one target.
bool RegisterShellViewTarget(void* target, ShellViewHookKind kind) {
    if (!target)
        return false;
    size_t requested = static_cast<size_t>(kind);
    for (size_t type = 0; type < 4; ++type) {
        for (auto& slot : shellViewHooks[type]) {
            if (slot.target != target)
                continue;
            if (type == requested)
                return !slot.retired;
            DisableTrackedViews();
            // Removal is legal only after ModInit. A pre-init conflict aborts
            // initialization (PrepareShellViewHooks returns false), so Windhawk
            // never activates that pending candidate's hooks.
            if (g->afterInit.load() && !slot.retired &&
                Wh_RemoveFunctionHook(target)) {
                slot.retired = true;
                shellViewHookOperationsPending = true;
            }
            return false;
        }
    }
    for (size_t i = 0; i < kShellViewHookSlots; ++i) {
        auto& slot = shellViewHooks[requested][i];
        if (slot.target)
            continue;
        if (!RetainHookModule(target) ||
            !Wh_SetFunctionHook(target, shellViewDetours[requested][i],
                                &slot.original))
            return false;
        slot.target = target;
        shellViewHookOperationsPending = true;
        return true;
    }
    return false;
}
bool RegisterShellViewMethods(IShellView* view) {
    // Discover the full target set before registering anything. In particular,
    // reject a same-address/different-signature stub in the initial candidate
    // without leaving an unsafe pending hook behind.
    struct Target {
        void* address;
        ShellViewHookKind kind;
    } targets[9]{};
    size_t count = 0;
    auto add = [&](IUnknown* object, size_t index, ShellViewHookKind kind) {
        auto table = *reinterpret_cast<void***>(object);
        targets[count++] = {table[index], kind};
    };
    add(view, 9, ShellViewHookKind::Create1);
    add(view, 10, ShellViewHookKind::Destroy);
    ComPtr<IShellView2> view2;
    ComPtr<IShellView3> view3;
    if (SUCCEEDED(view->QueryInterface(IID_PPV_ARGS(&view2)))) {
        add(view2.Get(), 9, ShellViewHookKind::Create1);
        add(view2.Get(), 10, ShellViewHookKind::Destroy);
        add(view2.Get(), 17, ShellViewHookKind::Create2);
    }
    if (SUCCEEDED(view->QueryInterface(IID_PPV_ARGS(&view3)))) {
        add(view3.Get(), 9, ShellViewHookKind::Create1);
        add(view3.Get(), 10, ShellViewHookKind::Destroy);
        add(view3.Get(), 17, ShellViewHookKind::Create2);
        add(view3.Get(), 20, ShellViewHookKind::Create3);
    }
    for (size_t i = 0; i < count; ++i) {
        for (size_t j = 0; j < i; ++j) {
            if (targets[i].address == targets[j].address &&
                targets[i].kind != targets[j].kind) {
                // Retire an already hooked version of this address. Do not
                // register either conflicting target from this candidate.
                for (auto& table : shellViewHooks) {
                    for (auto& slot : table) {
                        if (slot.target == targets[i].address &&
                            !slot.retired && g->afterInit.load() &&
                            Wh_RemoveFunctionHook(slot.target)) {
                            slot.retired = true;
                            shellViewHookOperationsPending = true;
                        }
                    }
                }
                DisableTrackedViews();
                return false;
            }
        }
    }
    bool complete = true;
    for (size_t i = 0; i < count; ++i)
        if (!RegisterShellViewTarget(targets[i].address, targets[i].kind))
            complete = false;
    return complete;
}
bool ApplyShellViewHooksLocked() {
    if (!shellViewHookOperationsPending)
        return true;
    if (!g->afterInit.load() || g->stopping.load() ||
        !ShellViewLoaderContextSafe())
        return false;
    // hookMutex also serializes the integration's late draw-hook installer.
    // No view/subclass/bind mutex is held across this expensive operation.
    if (!Wh_ApplyHookOperations()) {
        DisableTrackedViews();
        return false;
    }
    shellViewHookOperationsPending = false;
    return true;
}
HRESULT WINAPI SHFactoryHook(const SFV_CREATE* parameters, IShellView** view) {
    SubclassLifetime lifetime;
    HRESULT result = shellFactoryOriginal(parameters, view);
    if (FAILED(result) || !view || !*view || g->stopping.load() ||
        g->viewTrackingDisabled.load() || hookInstallDepth)
        return result;
    // COM view construction from a loader callout is unsupported. In particular
    // do not acquire the install mutex or call Apply while the loader owns us.
    if (!ShellViewLoaderContextSafe()) {
        DisableTrackedViews();
        return result;
    }
    if (!g->afterInit.load())
        return result;
    std::lock_guard lock(g->hookMutex);
    HookInstallScope installing;
    if (g->stopping.load() || g->viewTrackingDisabled.load())
        return result;
    if (!RegisterShellViewMethods(*view))
        DisableTrackedViews();
    // Activate before returning the factory's IShellView to its caller. A
    // worker-deferred Apply would miss its immediate CreateViewWindow3 call.
    if (!ApplyShellViewHooksLocked())
        DisableTrackedViews();
    return result;
}
bool HookShellFolderFactory() {
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    withinLoaderCallout =
        ntdll ? reinterpret_cast<WithinLoaderCallout>(
                    GetProcAddress(ntdll, "RtlIsThreadWithinLoaderCallout"))
              : nullptr;
    // Rtl is the actual export on this machine; retain the alternate name only
    // for hosts which expose that spelling. Neither present means no tracking.
    if (!withinLoaderCallout && ntdll)
        withinLoaderCallout = reinterpret_cast<WithinLoaderCallout>(
            GetProcAddress(ntdll, "LdrIsThreadWithinLoaderCallout"));
    if (!withinLoaderCallout) {
        DisableTrackedViews();
        return false;
    }
    HMODULE shell = GetModuleHandleW(L"shell32.dll");
    void* target = shell ? reinterpret_cast<void*>(
                               GetProcAddress(shell, "SHCreateShellFolderView"))
                         : nullptr;
    return target && RetainHookModule(target) &&
           Wh_SetFunctionHook(target, reinterpret_cast<void*>(SHFactoryHook),
                              reinterpret_cast<void**>(&shellFactoryOriginal));
}
bool PrepareShellViewHooks() {
    // Explorer-only ModInit prewarming: no HWND, item enumeration or dialog is
    // created. Windhawk applies the registered methods automatically when
    // ModInit returns, before the factory hook can expose the first view.
    if (!ShellViewLoaderContextSafe()) {
        DisableTrackedViews();
        return false;
    }
    HRESULT initialized = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(initialized) && initialized != RPC_E_CHANGED_MODE)
        return false;
    bool complete = false;
    {
        ComPtr<IShellFolder> desktop;
        ComPtr<IShellView> view;
        SFV_CREATE parameters{};
        parameters.cbSize = sizeof(parameters);
        if (SUCCEEDED(SHGetDesktopFolder(&desktop))) {
            parameters.pshf = desktop.Get();
            if (SUCCEEDED(SHCreateShellFolderView(&parameters, &view)) &&
                view) {
                std::lock_guard lock(g->hookMutex);
                complete = RegisterShellViewMethods(view.Get());
            }
        }
    }
    if (SUCCEEDED(initialized))
        CoUninitialize();
    if (!complete)
        DisableTrackedViews();
    return complete;
}

void StartRuntime();
void RefreshDrawHooks();
void ObserveWindow(HWND w) {
    HWND root = GetAncestor(w, GA_ROOT);
    if (!SupportedRoot(root))
        return;
    bool shell = ClassIs(w, L"SHELLDLL_DefView");
    HWND render = RenderForWindow(w);
    // Generic dialogs alone must not start workers or hook their queues.
    if (ClassIs(root, L"#32770") && !shell && !render)
        return;
    // Native DirectUI initialization may replace its window procedure after
    // creation. Observe message queues now; install paint subclasses only once
    // an actual UIA candidate proves that the native view is ready.
    if (w == root || shell || render)
        EnsureMessageHook(w);
    if (shell || render == w) {
        g->drawRefresh.store(true);
        StartRuntime();
        if (RelevantWindow(w))
            SetEvent(g->sensorWake);
    }
}
bool AttachCandidate(const Candidate& candidate) {
    HWND root = GetAncestor(candidate.window, GA_ROOT);
    return SupportedRoot(root) && Attach(root) && Attach(candidate.shellView) &&
           Attach(candidate.window);
}
BOOL CALLBACK ObserveChild(HWND w, LPARAM) {
    ObserveWindow(w);
    return TRUE;
}
BOOL CALLBACK ObserveRoot(HWND w, LPARAM) {
    if (SupportedRoot(w)) {
        if (!ClassIs(w, L"#32770"))
            EnsureMessageHook(w);
        EnumChildWindows(w, ObserveChild, 0);
    }
    return TRUE;
}
using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t createWindowExWOriginal = nullptr;
HWND WINAPI CreateWindowExWHook(DWORD ex,
                                LPCWSTR cls,
                                LPCWSTR title,
                                DWORD style,
                                int x,
                                int y,
                                int width,
                                int height,
                                HWND parent,
                                HMENU menu,
                                HINSTANCE instance,
                                LPVOID parameter) {
    HWND w = createWindowExWOriginal(ex, cls, title, style, x, y, width, height,
                                     parent, menu, instance, parameter);
    // Query the created HWND, so both a string class and MAKEINTATOM work.
    if (w && g && !g->stopping.load())
        ObserveWindow(w);
    return w;
}

bool InputMessage(UINT msg) {
    switch (msg) {
        case WM_MOUSEMOVE:
        case WM_POINTERUPDATE:
        case WM_NCMOUSEMOVE:
        case WM_MOUSEHOVER:
        case WM_MOUSELEAVE:
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK:
        case WM_LBUTTONUP:
        case WM_RBUTTONDOWN:
        case WM_RBUTTONDBLCLK:
        case WM_RBUTTONUP:
        case WM_MBUTTONDOWN:
        case WM_MBUTTONDBLCLK:
        case WM_MBUTTONUP:
        case WM_KEYDOWN:
        case WM_KEYUP:
        case WM_MOUSEWHEEL:
        case WM_MOUSEHWHEEL:
        case WM_HSCROLL:
        case WM_VSCROLL:
        case WM_CANCELMODE:
        case WM_CAPTURECHANGED:
        case WM_SETFOCUS:
            return true;
        default:
            return false;
    }
}
void ObserveRemovedMessage(MSG* message) {
    if (!g || g->stopping.load() || !message)
        return;
    queuedInput.pending = false;
    if (message->message == BindMessage()) {
        // Posted tokens contain no raw pointers. Bind on this UI thread before
        // Explorer's pretranslation can consume the private task message.
        BindOnUi(message->hwnd, uint64_t(message->wParam));
        message->message = WM_NULL;
        return;
    }
    if (!message->hwnd || !InputMessage(message->message) ||
        !SupportedRoot(GetAncestor(message->hwnd, GA_ROOT)))
        return;
    DWORD_PTR flags =
        reinterpret_cast<DWORD_PTR>(RenderForWindow(message->hwnd));
    if (HandleInput(message->hwnd, message->message, message->wParam,
                    message->lParam, flags)) {
        // Only our deliberate thumbnail save/restore click is swallowed.
        message->message = WM_NULL;
    } else {
        // If DispatchMessage follows, the subclass must not process input
        // twice.
        queuedInput = {message->hwnd, message->message, message->wParam,
                       message->lParam, true};
    }
}
LRESULT CALLBACK QueueMessageHook(int code, WPARAM remove, LPARAM parameter) {
    SubclassLifetime lifetime;
    if (code >= 0 && remove == PM_REMOVE && !g->stopping.load())
        ObserveRemovedMessage(reinterpret_cast<MSG*>(parameter));
    return CallNextHookEx(nullptr, code, remove, parameter);
}

DWORD WINAPI SensorThread(void*) {
    auto oldDpi = SetThreadDpiAwarenessContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HRESULT com = RoInitialize(RO_INIT_MULTITHREADED);
    if (FAILED(com)) {
        g->sensorInitResult.store(com);
        Wh_Log(L"Sensor COM initialization failed: HRESULT=0x%08X",
               unsigned(com));
        if (oldDpi)
            SetThreadDpiAwarenessContext(oldDpi);
        return 0;
    }
    {
        auto colors = CreateColorSettings();
        RefreshAccent(colors.Get());
        ComPtr<IUIAutomation> automation;
        ComPtr<IUIAutomationTreeWalker> walker;
        AccessiblePointBackend accessible;
        HRESULT initialized =
            CoCreateInstance(CLSID_CUIAutomation8, nullptr,
                             CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&automation));
        if (SUCCEEDED(initialized))
            initialized = automation->get_ControlViewWalker(&walker);
        if (FAILED(initialized)) {
            // Some dialog hosts cannot initialize the Windows 8 UIA client.
            // Use the documented compatible client, without bypassing COM or
            // changing the application's COM security policy.
            Wh_Log(
                L"Sensor UI Automation initialization failed (modern): "
                L"HRESULT=0x%08X; trying compatible client.",
                unsigned(initialized));
            walker.Reset();
            automation.Reset();
            initialized = CoCreateInstance(CLSID_CUIAutomation, nullptr,
                                           CLSCTX_INPROC_SERVER,
                                           IID_PPV_ARGS(&automation));
            if (SUCCEEDED(initialized))
                initialized = automation->get_ControlViewWalker(&walker);
        }
        if (FAILED(initialized)) {
            Wh_Log(
                L"Sensor UI Automation initialization failed: "
                L"HRESULT=0x%08X; trying MSAA.",
                unsigned(initialized));
            walker.Reset();
            automation.Reset();
            initialized = accessible.Initialize();
        }
        g->sensorInitResult.store(initialized);
        if (FAILED(initialized))
            Wh_Log(
                L"Sensor accessibility initialization failed: "
                L"HRESULT=0x%08X",
                unsigned(initialized));
        if (SUCCEEDED(initialized)) {
            g->sensorBackend.store(accessible.fromPoint ? 2 : 1);
            ComPtr<IUIAutomation2> timed;
            if (automation && SUCCEEDED(automation.As(&timed))) {
                timed->put_ConnectionTimeout(400);
                timed->put_TransactionTimeout(400);
            }
            Candidate previous;
            uint64_t since = 0, lastMove = 0, lastAuto = 0, lastHit = 0;
            uint64_t layout = ~uint64_t(0);
            uint64_t cancelled = g->cancelRevision.load();
            std::vector<BYTE> folderId;
            ComPtr<IFolderView2> boundFolder;
            HWND boundWindow = nullptr, boundShellView = nullptr;
            uint64_t boundLayout = 0;
            BindRetry bindRetry;
            POINT sampled{};
            bool haveSample = false, pendingHit = false, pendingCancel = false;
            int lastX = 0;
            bool attempted = false, dismissed = false, logged = false;
            for (;;) {
                // No clock runs at rest. Only unfinished pointer discovery,
                // hover delay, and explicitly enabled auto cycling have a due
                // time.
                uint64_t tick = GetTickCount64();
                DWORD timeout = INFINITE;
                auto due = [&](uint64_t deadline) {
                    timeout = std::min(
                        timeout, DWORD(deadline > tick
                                           ? std::min<uint64_t>(deadline - tick,
                                                                MAXDWORD - 1)
                                           : 0));
                };
                uint64_t scrollQuietUntil = g->scrollQuietUntil.load();
                // Only an unfinished native scroll burst has a quiet timer.
                // Ignore older hover/hit deadlines while item geometry moves.
                if (scrollQuietUntil > tick) {
                    due(scrollQuietUntil);
                } else {
                    if (pendingHit)
                        due(lastHit + 80);
                    if (!pendingHit && previous.window && !dismissed) {
                        if (!attempted && boundFolder)
                            due(since + g->cfg.delay);
                        if (!boundFolder && bindRetry.pending)
                            due(bindRetry.due);
                        if (g->cfg.autoAdvance) {
                            std::lock_guard lock(g->mutex);
                            if (g->target.window)
                                due(std::max(lastMove, lastAuto) +
                                    g->cfg.autoMs);
                        }
                    }
                }
                HANDLE events[]{g->stop.h, g->sensorWake.h};
                DWORD wait = WaitForMultipleObjects(2, events, FALSE, timeout);
                if (wait == WAIT_FAILED) {
                    HRESULT error = HRESULT_FROM_WIN32(GetLastError());
                    g->sensorInitResult.store(error);
                    Wh_Log(L"Sensor event wait failed: HRESULT=0x%08X",
                           unsigned(error));
                    break;
                }
                if (wait == WAIT_OBJECT_0 || g->stopping.load())
                    break;
                RefreshDrawHooks();
                if (g->stopping.load())
                    break;
                // Input is already forwarded; defer UIA/Shell work until
                // the latest event deadline. Rest has no periodic timer.
                if (GetTickCount64() < g->scrollQuietUntil.load())
                    continue;
                if (g->colorDirty.exchange(false))
                    RefreshAccent(colors.Get());
                POINT cursor{};
                GetCursorPos(&cursor);
                uint64_t now = GetTickCount64();
                uint64_t cancelRevision = g->cancelRevision.load();
                pendingCancel = pendingCancel || cancelled != cancelRevision;
                cancelled = cancelRevision;
                bool changedLayout = layout != g->layoutRevision.load();
                if (changedLayout) {
                    layout = g->layoutRevision.load();
                    previous = {};
                    ClearTarget();
                }
                bool moved = !haveSample || cursor.x != sampled.x ||
                             cursor.y != sampled.y;
                sampled = cursor;
                haveSample = true;
                Candidate c = previous;
                HWND under = WindowFromPoint(cursor);
                bool inside = previous.window &&
                              PtInRect(&previous.screen, cursor) &&
                              (under == previous.window ||
                               IsChild(previous.window, under));
                if (!inside && (moved || changedLayout || pendingHit)) {
                    // Cache misses too: a stationary pointer over a non-video
                    // item, whitespace, or another application does no UIA
                    // work.
                    if (lastHit && now - lastHit < 80) {
                        pendingHit = true;
                        continue;
                    }
                    pendingHit = false;
                    c = Hit(automation.Get(), walker.Get(), cursor,
                            accessible.fromPoint);
                    lastHit = GetTickCount64();
                } else if (inside) {
                    pendingHit = false;
                }
                g->sensorRoot.store(c.window ? GetAncestor(c.window, GA_ROOT)
                                             : nullptr);
                bool newBinding = boundWindow != c.window ||
                                  boundShellView != c.shellView ||
                                  boundLayout != layout;
                if (c.window &&
                    (newBinding ||
                     (!boundFolder &&
                      bindRetry.Ready(now, wait == WAIT_OBJECT_0 + 1 || moved ||
                                               !Same(c, previous))))) {
                    if (newBinding)
                        bindRetry = {};
                    bindRetry.pending = false;
                    boundFolder.Reset();
                    boundWindow = c.window;
                    boundShellView = c.shellView;
                    boundLayout = layout;
                    if (AttachCandidate(c))
                        boundFolder = BindFolder(c);
                    if (!boundFolder) {
                        bindRetry.Failed(GetTickCount64());
                        Wh_Log(
                            L"Cannot bind native Explorer view: HRESULT=0x%08X",
                            unsigned(g->lastBindResult.load()));
                    } else {
                        attempted = false;
                    }
                    // A folder identity is queried only after native navigation
                    // or layout events, never on a periodic polling clock.
                    auto currentId = FolderIdentity(boundFolder.Get());
                    if (!folderId.empty() && currentId != folderId) {
                        previous = {};
                        ClearTarget();
                    }
                    folderId = std::move(currentId);
                }
                if (!Same(c, previous)) {
                    ClearTarget();
                    RefreshAccent(colors.Get());
                    // A queued cancellation belongs to the old hover. A fast
                    // move to a new item must not dismiss that new item.
                    pendingCancel = false;
                    cancelled = g->cancelRevision.load();
                    previous = c;
                    since = now;
                    lastMove = now;
                    lastAuto = now;
                    lastX = cursor.x;
                    attempted = dismissed = logged = false;
                }
                if (!c.window) {
                    pendingCancel = false;
                    continue;
                }
                if (pendingCancel) {
                    pendingCancel = false;
                    dismissed = true;
                    ClearTarget();
                }
                if ((GetAsyncKeyState(VK_ESCAPE) |
                     GetAsyncKeyState(VK_LBUTTON) |
                     GetAsyncKeyState(VK_RBUTTON) |
                     (g->cfg.pin ? 0 : GetAsyncKeyState(VK_MBUTTON))) &
                    0x8000) {
                    dismissed = true;
                    ClearTarget();
                    continue;
                }
                if (dismissed)
                    continue;
                if (!attempted && boundFolder &&
                    now - since >= (unsigned)g->cfg.delay) {
                    attempted = true;
                    uint64_t resolvedLayout = layout;
                    uint64_t resolvedCancel = cancelled;
                    auto path = ResolveInFolder(c, boundFolder.Get());
                    POINT after{};
                    GetCursorPos(&after);
                    HWND afterWindow = WindowFromPoint(after);
                    Candidate confirmed;
                    if (!path.empty()) {
                        // One confirmation per resolved hover protects against
                        // an item changing identity while Shell COM resolves
                        // it. This is never an idle or per-mouse-move UIA
                        // query.
                        confirmed = Hit(automation.Get(), walker.Get(), after,
                                        accessible.fromPoint);
                        lastHit = GetTickCount64();
                    }
                    if (!path.empty() && Same(c, confirmed) &&
                        PtInRect(&c.screen, after) &&
                        (afterWindow == c.window ||
                         IsChild(c.window, afterWindow)) &&
                        resolvedLayout == g->layoutRevision.load() &&
                        resolvedCancel == g->cancelRevision.load() &&
                        AttachCandidate(c)) {
                        Target t;
                        t.epoch = g->epoch.fetch_add(1) + 1;
                        t.window = c.window;
                        t.path = std::move(path);
                        t.item = c.screen;
                        if (!PhysicalRectToClient(c.window, t.item))
                            continue;
                        t.fraction =
                            std::clamp(double(after.x - c.screen.left) /
                                           std::max(1L, c.screen.right -
                                                            c.screen.left - 1),
                                       0.0, 1.0);
                        t.desired = Position(t.fraction, g->cfg.samples);
                        RECT initialDirty = t.item;
                        {
                            std::lock_guard lock(g->mutex);
                            if (resolvedLayout != g->layoutRevision.load() ||
                                resolvedCancel != g->cancelRevision.load() ||
                                g->stopping.load())
                                continue;
                            g->target = std::move(t);
                        }
                        Repaint(c.window, initialDirty);
                        SetEvent(g->wake);
                        if (g->cfg.debug)
                            Wh_Log(
                                L"Hover resolved; waiting for native thumbnail "
                                L"draw");
                    }
                }
                if (cursor.x != lastX) {
                    lastX = cursor.x;
                    lastMove = now;
                    lastAuto = now;
                }
                GetCursorPos(&cursor);  // COM may have taken time: never
                                        // publish an old position.
                if (!PtInRect(&c.screen, cursor)) {
                    ClearTarget();
                    previous = {};
                    continue;
                }
                HWND redraw = nullptr;
                RECT dirty{};
                {
                    std::lock_guard lock(g->mutex);
                    auto& t = g->target;
                    if (!t.window)
                        continue;
                    double fraction = std::clamp(
                        double(cursor.x - c.screen.left) /
                            std::max(1L, c.screen.right - c.screen.left - 1),
                        0.0, 1.0);
                    if (g->cfg.autoAdvance &&
                        now - lastMove >= (unsigned)g->cfg.autoMs) {
                        if (now - lastAuto >= (unsigned)g->cfg.autoMs) {
                            t.desired = (t.desired + 1) % g->cfg.samples;
                            g->seekRevision.fetch_add(1);
                            t.fraction =
                                double(t.desired) / (g->cfg.samples - 1);
                            lastAuto = now;
                            redraw = t.window;
                            dirty = t.item;
                        }
                    } else if (fraction != t.fraction) {
                        int next = Position(fraction, g->cfg.samples);
                        if (next != t.desired)
                            g->seekRevision.fetch_add(1);
                        t.fraction = fraction;
                        t.desired = next;
                        redraw = t.window;
                        dirty = t.item;
                    }
                    if (!logged && now - since > 2500) {
                        logged = true;
                        if (g->cfg.debug)
                            Wh_Log(L"Native image draw detected: %d",
                                   t.sawDraw);
                    }
                }
                if (redraw) {
                    Repaint(redraw, dirty);
                    SetEvent(g->wake);
                }
            }
        } else {
            Wh_Log(L"UI Automation / Shell Windows initialization failed");
        }
    }
    RoUninitialize();
    if (oldDpi)
        SetThreadDpiAwarenessContext(oldDpi);
    return 0;
}

// Only called inside Explorer's native paint. Never render via GetDC
// afterwards.
using IconSize = BOOL(WINAPI*)(HIMAGELIST, int*, int*);
bool PaintFrame(IMAGELISTDRAWPARAMS* p,
                IImageList* list = nullptr,
                IconSize iconSize = nullptr) {
    if (!g || g->stopping.load() || !paintWindow || !p || !p->hdcDst)
        return false;
    if ((p->fStyle & ILD_MASK) ||
        ((p->fStyle & ILD_ROP) && p->dwRop != SRCCOPY))
        return false;
    int cx = p->cx, cy = p->cy;
    if (cx <= 0 || cy <= 0) {
        int x = 0, y = 0;
        if (list)
            list->GetIconSize(&x, &y);
        else if (p->himl && iconSize)
            iconSize(p->himl, &x, &y);
        if (cx <= 0)
            cx = x;
        if (cy <= 0)
            cy = y;
    }
    if (std::max(cx, cy) < 48 || cx < 16 || cy < 16 || cx > 1024 || cy > 1024)
        return false;
    if (GetMapMode(p->hdcDst) != MM_TEXT)
        return false;
    XFORM transform{1, 0, 0, 1, 0, 0};
    if (GetGraphicsMode(p->hdcDst) == GM_ADVANCED &&
        !GetWorldTransform(p->hdcDst, &transform))
        return false;
    if (transform.eM11 != 1 || transform.eM22 != 1 || transform.eM12 != 0 ||
        transform.eM21 != 0)
        return false;
    POINT viewport{}, origin{};
    if (!GetViewportOrgEx(p->hdcDst, &viewport) ||
        !GetWindowOrgEx(p->hdcDst, &origin))
        return false;
    float offsetX = transform.eDx + viewport.x - origin.x;
    float offsetY = transform.eDy + viewport.y - origin.y;
    // DirectUI paints either to the full view DC, or to a dirty-rectangle
    // backbuffer translated by -update.left/-update.top. Logical draw positions
    // remain view-client coordinates in both cases (verified with
    // ExplorerBrowser).
    bool full = std::abs(offsetX) < .01f && std::abs(offsetY) < .01f;
    bool buffered = std::abs(offsetX + paintUpdate.left) < .01f &&
                    std::abs(offsetY + paintUpdate.top) < .01f;
    if (!full && !buffered)
        return false;
    RECT image{p->x, p->y, p->x + cx, p->y + cy};
    std::shared_ptr<Frame> frame;
    uint64_t paintedEpoch = 0;
    double fraction = 0;
    {
        std::lock_guard lock(g->mutex);
        auto& t = g->target;
        if (t.window != paintWindow)
            return false;
        if (g->cfg.debug && t.traces++ < 6) {
            POINT vo{}, wo{};
            GetViewportOrgEx(p->hdcDst, &vo);
            GetWindowOrgEx(p->hdcDst, &wo);
            Wh_Log(
                L"draw x=%d y=%d size=%dx%d viewport=%d,%d window=%d,%d "
                L"item=%ld,%ld,%ld,%ld",
                p->x, p->y, cx, cy, vo.x, vo.y, wo.x, wo.y, t.item.left,
                t.item.top, t.item.right, t.item.bottom);
        }
        // Strict geometry match: complete native image must belong to hovered
        // item.
        constexpr int tolerance = 2;
        if (image.left < t.item.left - tolerance ||
            image.right > t.item.right + tolerance ||
            image.top < t.item.top - tolerance ||
            image.bottom > t.item.bottom + tolerance)
            return false;
        t.displayedFrame.reset();
        t.image = image;
        if (!t.sawDraw) {
            t.sawDraw = true;
            SetEvent(g->wake);
        }
        if (!t.video)
            return false;
        frame = Nearest(*t.video, t.desired);
        paintedEpoch = t.epoch;
        fraction = t.fraction;
    }
    if (!frame)
        return false;
    int inset = std::max(1, std::min(cx, cy) / 64);
    int availableW = cx - inset * 2, availableH = cy - inset * 2;
    double scale = std::min(double(availableW) / frame->width,
                            double(availableH) / frame->height);
    int w = std::max(1, int(frame->width * scale)),
        h = std::max(1, int(frame->height * scale));
    int x = p->x + (cx - w) / 2, y = p->y + (cy - h) / 2;
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = frame->width;
    bi.bmiHeader.biHeight = -frame->height;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 24;
    bi.bmiHeader.biCompression = BI_RGB;
    int saved = SaveDC(p->hdcDst);
    if (!saved)
        return false;
    IntersectClipRect(p->hdcDst, image.left, image.top, image.right,
                      image.bottom);
    SetStretchBltMode(p->hdcDst, HALFTONE);
    SetBrushOrgEx(p->hdcDst, 0, 0, nullptr);
    int lines =
        StretchDIBits(p->hdcDst, x, y, w, h, 0, 0, frame->width, frame->height,
                      frame->pixels.data(), &bi, DIB_RGB_COLORS, SRCCOPY);
    if (!lines || lines == static_cast<int>(GDI_ERROR)) {
        RestoreDC(p->hdcDst, saved);
        return false;
    }
    // Leave margins untouched: Explorer paints the item's background before
    // this image-list draw. Skipping the original draw hides its decorations
    // while preserving the native background, hover and selection treatment.
    if (g->cfg.progress && w >= 32) {
        int bar = std::max(2, h / 50);
        RECT base{x, y + h - bar, x + w, y + h};
        HBRUSH dark = CreateSolidBrush(RGB(35, 35, 35));
        FillRect(p->hdcDst, &base, dark);
        DeleteObject(dark);
        RECT filled = base;
        filled.right = x + std::max(1, int(w * fraction));
        HBRUSH accent =
            CreateSolidBrush(g->accent.load(std::memory_order_relaxed));
        FillRect(p->hdcDst, &filled, accent);
        DeleteObject(accent);
    }
    RestoreDC(p->hdcDst, saved);
    {
        std::lock_guard lock(g->mutex);
        if (g->target.epoch == paintedEpoch && g->target.window == paintWindow)
            g->target.displayedFrame = frame;
    }
    return true;
}

using DrawIndirect = BOOL(WINAPI*)(IMAGELISTDRAWPARAMS*);
using DrawCom = HRESULT(WINAPI*)(IImageList*, IMAGELISTDRAWPARAMS*);
constexpr size_t kHooks = 8;
DrawIndirect indirectOriginal[kHooks]{};
IconSize indirectIconSize[kHooks]{};
DrawCom comOriginal[kHooks]{};
void* indirectAddress[kHooks]{};
void* comAddress[kHooks]{};
size_t indirectCount = 0, comCount = 0;
template <size_t I>
BOOL WINAPI IndirectHook(IMAGELISTDRAWPARAMS* p) {
    bool outer = drawDepth++ == 0;
    // Replace the entire ready thumbnail, including its baked-in filmstrip
    // and app badge. Never alter the shared image list or its cached bitmap.
    BOOL result = outer && PaintFrame(p, nullptr, indirectIconSize[I])
                      ? TRUE
                      : indirectOriginal[I](p);
    --drawDepth;
    return result;
}
template <size_t I>
HRESULT WINAPI ComHook(IImageList* list, IMAGELISTDRAWPARAMS* p) {
    bool outer = drawDepth++ == 0;
    HRESULT result =
        outer && PaintFrame(p, list) ? S_OK : comOriginal[I](list, p);
    --drawDepth;
    return result;
}
DrawIndirect indirectHooks[]{IndirectHook<0>, IndirectHook<1>, IndirectHook<2>,
                             IndirectHook<3>, IndirectHook<4>, IndirectHook<5>,
                             IndirectHook<6>, IndirectHook<7>};
DrawCom comHooks[]{ComHook<0>, ComHook<1>, ComHook<2>, ComHook<3>,
                   ComHook<4>, ComHook<5>, ComHook<6>, ComHook<7>};

bool AddIndirect(void* address, IconSize iconSize) {
    if (!address)
        return false;
    for (size_t i = 0; i < indirectCount; ++i)
        if (indirectAddress[i] == address)
            return true;
    if (indirectCount == kHooks)
        return false;
    size_t i = indirectCount;
    indirectIconSize[i] = iconSize;
    if (!RetainHookModule(address) ||
        !Wh_SetFunctionHook(address, reinterpret_cast<void*>(indirectHooks[i]),
                            reinterpret_cast<void**>(&indirectOriginal[i])))
        return false;
    indirectAddress[indirectCount++] = address;
    return true;
}
bool AddCom(IImageList* list) {
    void* address = (*reinterpret_cast<void***>(
        list))[8];  // IImageList::Draw, not an object patch.
    for (size_t i = 0; i < comCount; ++i)
        if (comAddress[i] == address)
            return true;
    if (comCount == kHooks)
        return false;
    size_t i = comCount;
    if (!RetainHookModule(address) ||
        !Wh_SetFunctionHook(address, reinterpret_cast<void*>(comHooks[i]),
                            reinterpret_cast<void**>(&comOriginal[i])))
        return false;
    comAddress[comCount++] = address;
    return true;
}
bool RegisterDrawHooksUnlocked() {
    // Inspect all loaded comctl32 versions, including the Explorer v6 SxS copy.
    bool changed = indirectCount + comCount == 0;
    HMODULE modules[1024]{};
    DWORD bytes = 0;
    if (EnumProcessModules(GetCurrentProcess(), modules, sizeof(modules),
                           &bytes)) {
        for (size_t i = 0;
             i < std::min<size_t>(bytes / sizeof(HMODULE), ARRAYSIZE(modules));
             ++i) {
            wchar_t name[MAX_PATH]{};
            if (!GetModuleBaseNameW(GetCurrentProcess(), modules[i], name,
                                    ARRAYSIZE(name)) ||
                _wcsicmp(name, L"comctl32.dll"))
                continue;
            if (!g->drawModules.insert(modules[i]).second)
                continue;
            changed = true;
            AddIndirect(reinterpret_cast<void*>(GetProcAddress(
                            modules[i], "ImageList_DrawIndirect")),
                        reinterpret_cast<IconSize>(GetProcAddress(
                            modules[i], "ImageList_GetIconSize")));
            using Create = HIMAGELIST(WINAPI*)(int, int, UINT, int, int);
            using Destroy = BOOL(WINAPI*)(HIMAGELIST);
            using Query = HRESULT(WINAPI*)(HIMAGELIST, REFIID, void**);
            auto create = reinterpret_cast<Create>(
                GetProcAddress(modules[i], "ImageList_Create"));
            auto destroy = reinterpret_cast<Destroy>(
                GetProcAddress(modules[i], "ImageList_Destroy"));
            auto query = reinterpret_cast<Query>(
                GetProcAddress(modules[i], "HIMAGELIST_QueryInterface"));
            if (create && destroy && query) {
                HIMAGELIST temporary = create(64, 64, ILC_COLOR32, 1, 1);
                ComPtr<IImageList> list;
                if (temporary &&
                    SUCCEEDED(query(temporary, IID_PPV_ARGS(&list))))
                    AddCom(list.Get());
                list.Reset();
                if (temporary)
                    destroy(temporary);
            }
        }
    }
    if (!changed)
        return indirectCount + comCount > 0;
    HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (SUCCEEDED(com) || com == RPC_E_CHANGED_MODE) {
        for (int kind : {SHIL_LARGE, SHIL_EXTRALARGE, SHIL_JUMBO}) {
            ComPtr<IImageList> list;
            if (SUCCEEDED(SHGetImageList(kind, IID_PPV_ARGS(&list))))
                AddCom(list.Get());
        }
    }
    if (SUCCEEDED(com))
        CoUninitialize();
    Wh_Log(L"Native draw hooks: Win32=%u COM=%u", (unsigned)indirectCount,
           (unsigned)comCount);
    return indirectCount + comCount > 0;
}
bool EnsureDrawHooks(bool applyChanges) {
    std::lock_guard lock(g->hookMutex);
    HookInstallScope installing;
    if (g->stopping.load())
        return false;
    size_t before = indirectCount + comCount;
    bool available = RegisterDrawHooksUnlocked();
    if (applyChanges && g->afterInit.load() &&
        indirectCount + comCount != before && !Wh_ApplyHookOperations()) {
        Wh_Log(L"Cannot activate late-loaded native draw hooks.");
        return false;
    }
    return available;
}
void RefreshDrawHooks() {
    if (!g->drawRefresh.exchange(false) || g->stopping.load())
        return;
    if (!EnsureDrawHooks(true)) {
        g->stopping.store(true);
        SetEvent(g->wake);
        SetEvent(g->pinWake);
    }
}
bool InstallDiscoveryHook() {
    auto user32 = GetModuleHandleW(L"user32.dll");
    void* create =
        user32
            ? reinterpret_cast<void*>(GetProcAddress(user32, "CreateWindowExW"))
            : nullptr;
    return create && Wh_SetFunctionHook(
                         create, reinterpret_cast<void*>(CreateWindowExWHook),
                         reinterpret_cast<void**>(&createWindowExWOriginal));
}
DWORD WINAPI RuntimeThread(void*) {
    // Only processes that actually create a native file view enter here.
    // Explorer retains its eager draw-hook/FFmpeg setup during ModInit.
    if ((!g->explorerProcess &&
         (!FindTools(g->cfg) || !EnsureDrawHooks(true))) ||
        g->stopping.load()) {
        Wh_Log(L"Preview startup failed or was cancelled.");
        return 0;
    }
    g->decoder.h = CreateThread(nullptr, 0, DecodeThread, nullptr, 0, nullptr);
    if (g->cfg.pin)
        g->saver.h = CreateThread(nullptr, 0, SaveThread, nullptr, 0, nullptr);
    g->sensor.h = CreateThread(nullptr, 0, SensorThread, nullptr, 0, nullptr);
    if (!g->sensor.h || !g->decoder.h || (g->cfg.pin && !g->saver.h)) {
        g->stopping.store(true);
        SetEvent(g->wake);
        SetEvent(g->pinWake);
        Wh_Log(L"Cannot start preview workers: error=%u", GetLastError());
        return 0;
    }
    SetEvent(g->sensorWake);
    return 0;
}
void StartRuntime() {
    // Stop takes this same lock before joining, so it cannot miss a startup
    // handle, including while a dialog is being created on another UI thread.
    std::lock_guard lock(g->startMutex);
    if (!g->afterInit || g->stopping.load() || g->bootstrap.h)
        return;
    g->bootstrap.h =
        CreateThread(nullptr, 0, RuntimeThread, nullptr, 0, nullptr);
    if (!g->bootstrap.h)
        Wh_Log(L"Cannot start preview runtime: error=%u", GetLastError());
}
void Stop() {
    if (!g)
        return;
    {
        std::lock_guard startLock(g->startMutex);
        std::lock_guard lock(g->subclassMutex);
        g->stopping.store(true);
    }
    g->epoch.fetch_add(1);
    SetEvent(g->stop);
    SetEvent(g->sensorWake);
    SetEvent(g->wake);
    SetEvent(g->pinWake);
    // Join workers without holding a mutex or the Explorer UI thread.
    if (g->bootstrap.h)
        WaitForSingleObject(g->bootstrap, INFINITE);
    if (g->sensor.h)
        WaitForSingleObject(g->sensor, INFINITE);
    if (g->decoder.h)
        WaitForSingleObject(g->decoder, INFINITE);
    // Finish already accepted saves before unloading this module's code.
    if (g->saver.h)
        WaitForSingleObject(g->saver, INFINITE);
    {
        // Wait out any factory callback installing hooks before borrowed
        // mappings/subclasses are cleared; never hold this during worker joins.
        std::lock_guard lock(g->hookMutex);
    }
    ClearTrackedViews();
    MessageHooks messageHooks;
    {
        std::lock_guard lock(g->subclassMutex);
        messageHooks.swap(g->messageHooks);
    }
    for (const auto& entry : messageHooks)
        entry.second->Unhook();
    WaitForSingleObject(g->attached, INFINITE);
    ClearTarget();
    std::set<HWND> windows;
    {
        std::lock_guard lock(g->subclassMutex);
        windows.swap(g->subclassed);
    }
    for (HWND w : windows)
        if (IsWindow(w))
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(w, ViewSubclass);
    WaitForSingleObject(g->callbacksDone, INFINITE);
}
}  // namespace evs

namespace processpicker {
// Windhawk 2's public UI extension ABI. This branch runs only in the settings
// host; it never creates the preview App, hooks a view, or starts FFmpeg.
using MessageHandler = void (*)(void*, UINT64, const wchar_t*, size_t);
using Register = UINT64 (*)(const wchar_t*, MessageHandler, void*);
using Post = BOOL (*)(UINT64, const wchar_t*, size_t);
using Unregister = void (*)(UINT64);
struct State {
    Register add = nullptr;
    Post post = nullptr;
    Unregister remove = nullptr;
    evs::Handle stop{CreateEventW(nullptr, TRUE, FALSE, nullptr)};
    evs::Handle wake{CreateEventW(nullptr, FALSE, FALSE, nullptr)};
    evs::Handle worker;
    std::atomic<UINT64> requested{0};
    UINT64 extension = 0;
};
std::unique_ptr<State> state;
bool uiProcess = false;

std::wstring JsonString(std::wstring_view value) {
    std::wstring out = L"\"";
    for (wchar_t c : value) {
        if (c == L'\\' || c == L'\"') {
            out += L'\\';
            out += c;
        } else if (c < 0x20) {
            wchar_t escaped[7]{};
            swprintf_s(escaped, ARRAYSIZE(escaped), L"\\u%04x", unsigned(c));
            out += escaped;
        } else {
            out += c;
        }
    }
    return out + L'\"';
}
bool SelectableName(std::wstring_view name) {
    if (name.size() < 5 || name.size() > 255 ||
        std::any_of(name.begin(), name.end(),
                    [](wchar_t c) { return c < 0x20; }) ||
        name.find_first_of(L"\\/:*?\"<>|\r\n") != std::wstring_view::npos ||
        _wcsicmp(std::wstring(name.substr(name.size() - 4)).c_str(), L".exe"))
        return false;
    bool host = name.size() >= 8 &&
                CompareStringOrdinal(name.data(), 8, L"windhawk", 8, TRUE) ==
                    CSTR_EQUAL;
    return !host && _wcsicmp(std::wstring(name).c_str(), L"explorer.exe");
}
struct NameLess {
    bool operator()(const std::wstring& a, const std::wstring& b) const {
        return CompareStringOrdinal(a.c_str(), int(a.size()), b.c_str(),
                                    int(b.size()), TRUE) == CSTR_LESS_THAN;
    }
};
BOOL CALLBACK VisibleProcess(HWND window, LPARAM data) {
    if (IsWindowVisible(window)) {
        DWORD pid = 0;
        GetWindowThreadProcessId(window, &pid);
        if (pid)
            reinterpret_cast<std::set<DWORD>*>(data)->insert(pid);
    }
    return TRUE;
}
std::wstring ProcessOptions(State& s) {
    std::set<DWORD> pids;
    if (!EnumWindows(VisibleProcess, reinterpret_cast<LPARAM>(&pids)))
        return L"{\"type\":\"processes\",\"items\":[],"
               L"\"error\":\"Cannot enumerate applications\"}";
    DWORD session = 0;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &session))
        return L"{\"type\":\"processes\",\"items\":[],"
               L"\"error\":\"Cannot query session\"}";
    std::set<std::wstring, NameLess> names;
    for (DWORD pid : pids) {
        if (WaitForSingleObject(s.stop, 0) == WAIT_OBJECT_0)
            break;
        DWORD processSession = 0;
        if (!ProcessIdToSessionId(pid, &processSession) ||
            processSession != session)
            continue;
        evs::Handle process(
            OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid));
        if (!process.h)
            continue;
        USHORT machine = 0, native = 0;
        if (!IsWow64Process2(process, &machine, &native) ||
            (machine != IMAGE_FILE_MACHINE_UNKNOWN &&
             machine != IMAGE_FILE_MACHINE_AMD64 &&
             machine != IMAGE_FILE_MACHINE_ARM64))
            continue;
        wchar_t path[32768]{};
        DWORD length = ARRAYSIZE(path);
        if (!QueryFullProcessImageNameW(process, 0, path, &length))
            continue;
        std::wstring name = PathFindFileNameW(path);
        if (SelectableName(name))
            names.insert(std::move(name));
        if (names.size() >= 256)
            break;
    }
    std::wstring json = L"{\"type\":\"processes\",\"items\":[";
    for (const auto& name : names) {
        if (json.back() != L'[')
            json += L',';
        auto value = JsonString(name);
        json += L"{\"value\":" + value + L",\"label\":" + value + L"}";
    }
    return json + L"]}";
}
DWORD WINAPI Worker(void* context) {
    auto& s = *static_cast<State*>(context);
    HANDLE events[]{s.stop.h, s.wake.h};
    while (WaitForMultipleObjects(2, events, FALSE, INFINITE) ==
           WAIT_OBJECT_0 + 1) {
        UINT64 extension = s.requested.exchange(0);
        if (!extension)
            continue;
        auto json = ProcessOptions(s);
        if (WaitForSingleObject(s.stop, 0) == WAIT_OBJECT_0)
            break;
        s.post(extension, json.c_str(), json.size());
    }
    return 0;
}
void Message(void* context,
             UINT64 extension,
             const wchar_t* text,
             size_t length) {
    if (!text || std::wstring_view(text, length) != L"processes")
        return;
    auto& s = *static_cast<State*>(context);
    // The first request can arrive before Register returns its extension ID.
    // Keep this shared host callback short; the worker does the enumeration.
    s.requested.store(extension);
    SetEvent(s.wake);
}
bool Init() {
    int count = 0;
    auto args = CommandLineToArgvW(GetCommandLineW(), &count);
    if (!args)
        return false;
    bool broker = false;
    for (int i = 1; args && i < count; ++i)
        broker = broker || !wcscmp(args[i], L"--runtime-broker");
    LocalFree(args);
    if (broker)
        return false;
    auto app = GetModuleHandleW(nullptr);
    auto s = std::make_unique<State>();
    s->add = reinterpret_cast<Register>(
        GetProcAddress(app, "WhUiExtensionRegister"));
    s->post =
        reinterpret_cast<Post>(GetProcAddress(app, "WhUiExtensionPostMessage"));
    s->remove = reinterpret_cast<Unregister>(
        GetProcAddress(app, "WhUiExtensionUnregister"));
    if (!s->add || !s->post || !s->remove || !s->stop.h || !s->wake.h)
        return false;
    state = std::move(s);
    return true;
}
void Start() {
    if (!state)
        return;
    std::wstring script =
        LR"EVSUI(
// Executed as a Windhawk UI extension. The native embedding replaces this token
// with a JSON string literal. No settings values are duplicated in mod YAML.
(() => {
  'use strict';
  const modId = __EVS_MOD_ID__;
  const ru = /^ru(-|$)/i.test(document.documentElement.lang || navigator.language || '');
  const tr = (en, russian) => ru ? russian : en;
  const text = {
    title: tr('Additional target applications', 'Дополнительные приложения'),
    description: tr('Choose applications whose standard Open / Save dialogs should show video previews. Explorer is enabled by default.', 'Выберите приложения, в стандартных окнах «Открыть / Сохранить» которых нужно превью видео. Проводник включён по умолчанию.'),
    apps: tr('Running 64-bit applications', 'Запущенные 64-разрядные приложения'),
    choose: tr('Select an application…', 'Выберите приложение…'),
    manual: tr('Or enter an executable name, e.g. chrome.exe', 'Или введите имя процесса, например chrome.exe'),
    add: tr('Add', 'Добавить'),
    apply: tr('Apply targets', 'Применить список'),
    reload: tr('Reload saved list', 'Загрузить сохранённый список'),
    remove: tr('Remove', 'Удалить'),
    advanced: tr('Advanced entry', 'Запись из расширенных настроек'),
    restart: tr('After applying, fully exit the selected application, including its background processes, then reopen it. Closing only its window may not be enough.', 'После применения полностью закройте выбранное приложение, включая его фоновые процессы, затем откройте его снова. Закрытия одного окна может быть недостаточно.'),
    customOnly: tr('“Use only custom inclusion/exclusion lists” is enabled in Advanced. Default targets, including Explorer and this settings extension, may be excluded. This control does not change that option.', 'В расширенных настройках включено «Использовать только пользовательские списки включения/исключения». Проводник и это расширение настроек могут быть исключены. Этот переключатель здесь не изменяется.'),
    invalid: tr('Enter only an executable basename ending in .exe, without paths, wildcards or separators.', 'Введите только имя файла с расширением .exe, без пути, масок и разделителей.'),
    conflict: tr('The saved targets or configuration scope changed elsewhere. Reload the saved list before editing again.', 'Сохранённый список или область конфигурации изменились в другом месте. Загрузите сохранённый список перед дальнейшим редактированием.'),
    unavailable: tr('The installed editable configuration is unavailable.', 'Установленная конфигурация для редактирования недоступна.'),
    success: tr('Targets saved and checked. Restart the affected application.', 'Список сохранён и проверен. Перезапустите выбранное приложение.'),
    loading: tr('Reading saved targets…', 'Чтение сохранённого списка…'),
    saving: tr('Saving and checking targets…', 'Сохранение и проверка списка…'),
    empty: tr('No additional targets.', 'Дополнительных процессов нет.'),
    noApps: tr('No eligible running applications found.', 'Подходящие запущенные приложения не найдены.'),
  };
  let closed = false, mounted = null, unlisten = null, listenerExpired = false, rejectListener = null;
  let nextId = -1 - Math.floor(Math.random() * 1000000000);
  let nativeItems = [], nativeError = '', nativePending = false, nativeTimer = null;
  const pending = new Map();
  const timers = new Set();
  const later = (fn, delay) => {
    const id = setTimeout(() => { timers.delete(id); fn(); }, delay);
    timers.add(id);
    return id;
  };
  const clear = id => { if (id !== null) { clearTimeout(id); timers.delete(id); } };
  const unique = values => { const seen = new Set(); return values.filter(value => { const key = value.toLowerCase(); if (seen.has(key)) return false; seen.add(key); return true; }); };
  const equivalent = (a, b) => {
    const left = new Set(a.map(value => value.toLowerCase()));
    const right = new Set(b.map(value => value.toLowerCase()));
    return left.size === right.size && [...left].every(value => right.has(value));
  };
  const exeName = value => value.length <= 255 && !/[\\/:*?"<>|;\x00-\x1f]/.test(value) && /^\S(?:.*\S)?\.exe$/i.test(value);
  const entries = config => {
    if (!config || !Array.isArray(config.includeCustom) || !config.includeCustom.every(value => typeof value === 'string')) throw new Error(text.unavailable);
    return unique(config.includeCustom);
  };
  const scope = config => config.userScope === 'active' ? 'user' : 'global';
  const dirty = state => !equivalent(state.draft, state.base);
  const active = state => !closed && mounted === state;
  const errorMessage = error => error instanceof Error ? error.message : String(error);
  const element = (tag, content, parent) => {
    const node = document.createElement(tag);
    if (content !== undefined) node.textContent = content;
    if (parent) parent.appendChild(node);
    return node;
  };
  const button = (label, parent, click) => {
    const node = element('button', label, parent);
    node.type = 'button'; node.addEventListener('click', click);
    return node;
  };
  const style = element('style', `
    .evs-target-picker{--evs-bg:#fff;--evs-fg:#242424;--evs-border:#b7b7b7;--evs-muted:#606060;--evs-error:#ac2424;--evs-good:#237335;color:var(--evs-fg);background:var(--evs-bg);border:1px solid var(--evs-border);border-radius:10px;padding:16px;margin:12px 0;font:inherit;color-scheme:light}
    .evs-target-picker[data-evs-theme=dark]{--evs-bg:#242424;--evs-fg:#eee;--evs-border:#626262;--evs-muted:#bbb;--evs-error:#ffabab;--evs-good:#9bd7a4;color-scheme:dark}
    .evs-target-picker h3{margin:0 0 8px;font-size:1.05em}.evs-target-picker p{margin:8px 0;line-height:1.45}.evs-target-picker .evs-muted{color:var(--evs-muted)}
    .evs-target-picker .evs-controls{display:flex;flex-wrap:wrap;gap:8px;align-items:center;margin:10px 0}.evs-target-picker input,.evs-target-picker select,.evs-target-picker button{font:inherit;color:var(--evs-fg);background:var(--evs-bg);border:1px solid var(--evs-border);border-radius:6px;padding:7px 10px;max-width:100%}.evs-target-picker select{min-width:220px}.evs-target-picker input{flex:1;min-width:200px}
    .evs-target-picker button{cursor:pointer}.evs-target-picker button:disabled,.evs-target-picker select:disabled,.evs-target-picker input:disabled{opacity:.55;cursor:default}.evs-target-picker :focus-visible{outline:2px solid #6b9ff5;outline-offset:2px}
    .evs-target-picker ul{list-style:none;padding:0;margin:10px 0}.evs-target-picker li{display:flex;align-items:center;gap:10px;padding:5px 0}.evs-target-picker li span{overflow-wrap:anywhere;flex:1}.evs-target-picker li small{color:var(--evs-muted)}.evs-target-picker [data-kind=error]{color:var(--evs-error)}.evs-target-picker [data-kind=success]{color:var(--evs-good)}
  `, document.head || document.documentElement);

  const listenerReady = new Promise((resolve, reject) => {
    rejectListener = reject;
    const api = window.__TAURI__;
    if (!api?.event?.listen || !api?.core?.invoke) { reject(new Error('Windhawk IPC is unavailable.')); return; }
    const deadline = later(() => { listenerExpired = true; reject(new Error('Windhawk IPC listener timed out.')); }, 8000);
    Promise.resolve().then(() => api.event.listen('wh-ipc', event => {
      if (closed) return;
      const envelope = event.payload;
      if (!envelope || typeof envelope !== 'object') return;
      if (envelope.type === 'reply') {
        const request = pending.get(envelope.messageId);
        if (request && request.command === envelope.command && envelope.data?.modId === modId) {
          pending.delete(envelope.messageId); clear(request.timer); request.resolve(envelope.data);
        }
      } else if (envelope.type === 'event' && envelope.command === 'setNewModConfig' && envelope.data?.modId === modId && mounted) {
        if (mounted.saving) mounted.deferredRead = true;
        else void readConfig(mounted, false);
      }
    })).then(remove => {
      clear(deadline);
      if (closed || listenerExpired) { remove(); reject(new Error('Extension closed.')); return; }
      unlisten = remove; resolve();
    }, error => { clear(deadline); reject(error); });
  });
  // A listener failure may precede mounting the settings page.
  listenerReady.catch(() => {});

  async function rpc(command, data) {
    await listenerReady;
    if (closed) throw new Error('Extension closed.');
    return new Promise((resolve, reject) => {
      const id = nextId--;
      const fail = error => {
        if (!pending.has(id)) return;
        clear(pending.get(id).timer); pending.delete(id); reject(error);
      };
      const timer = later(() => fail(new Error(tr('Windhawk did not reply in time.', 'Windhawk не ответил вовремя.'))), 12000);
      pending.set(id, { command, timer, resolve, reject });
      Promise.resolve().then(() => window.__TAURI__.core.invoke('wh_ipc', {
        envelope: { type: 'messageWithReply', command, messageId: id, data: { ...data, modId } }
      })).catch(fail);
    });
  }
  async function getConfig() {
    const reply = await rpc('getModConfig', {});
    if (reply.error) throw new Error(reply.error.message || JSON.stringify(reply.error));
    entries(reply.config);
    return reply.config;
  }
  function status(state, message, kind = '') {
    state.message = message; state.kind = kind;
    if (active(state)) { state.status.textContent = message; state.status.dataset.kind = kind; }
  }
  function theme(state) {
    const values = (getComputedStyle(state.form).color || '').match(/[\d.]+/g);
    state.section.dataset.evsTheme = values && (+values[0] + +values[1] + +values[2]) / 3 > 145 ? 'dark' : 'light';
  }
  function options(state) {
    const chosen = new Set(state.draft.map(value => value.toLowerCase()));
    const available = nativeItems.filter(item => !chosen.has(item.value.toLowerCase()));
    const fingerprint = JSON.stringify(available);
    // Replacing native select options while its popup is open can dismiss it.
    // Keep the current menu stable, then apply changed results on blur/change.
    if (!state.selectOpen && fingerprint !== state.optionsFingerprint) {
      state.select.replaceChildren();
      const placeholder = element('option', text.choose, state.select); placeholder.value = '';
      for (const item of available) {
        const option = element('option', item.label, state.select); option.value = item.value;
      }
      state.optionsFingerprint = fingerprint;
    }
    state.processStatus.textContent = nativeError || (nativeItems.length === 0 && !nativePending ? text.noApps : '');
    state.processStatus.dataset.kind = nativeError ? 'error' : '';
  }
  function render(state) {
    if (!active(state)) return;
    state.list.replaceChildren();
    if (!state.draft.length) element('li', text.empty, state.list);
    for (const value of state.draft) {
      const row = element('li', undefined, state.list);
      element('span', value, row);
      if (!exeName(value)) element('small', text.advanced, row);
      const remove = button(text.remove, row, () => {
        state.draft = state.draft.filter(item => item.toLowerCase() !== value.toLowerCase());
        ++state.draftRevision;
        status(state, state.conflict ? text.conflict : '', state.conflict ? 'error' : ''); render(state);
      });
      remove.setAttribute('aria-label', `${text.remove}: ${value}`); remove.disabled = state.saving || !state.loaded || state.conflict;
    }
    const disabled = !state.loaded || state.saving || state.conflict;
    state.select.disabled = disabled; state.manual.disabled = disabled; state.add.disabled = disabled;
    state.apply.disabled = disabled || !dirty(state); state.reload.disabled = state.saving;
    state.warning.hidden = !state.config?.includeExcludeCustomOnly;
    options(state); theme(state);
  }
  function acceptConfig(state, config, discard) {
    const saved = entries(config);
    if (!discard && state.loaded && dirty(state) && (!equivalent(saved, state.base) || scope(config) !== state.baseScope)) {
      state.config = config; state.conflict = true;
      status(state, text.conflict, 'error'); render(state); return;
    }
    state.config = config;
    if (discard || !state.loaded || !dirty(state)) {
      state.base = saved; state.draft = [...saved]; state.baseScope = scope(config); state.conflict = false;
      status(state, '');
    }
    state.loaded = true; render(state);
  }
  async function readConfig(state, discard) {
    const generation = ++state.readGeneration;
    const revision = state.draftRevision;
    try {
      const config = await getConfig();
      if (active(state) && generation === state.readGeneration) acceptConfig(state, config, discard && revision === state.draftRevision);
    } catch (error) {
      if (active(state) && generation === state.readGeneration) { status(state, errorMessage(error), 'error'); render(state); }
    }
  }
  async function save(state) {
    if (!active(state) || !state.loaded || state.saving || state.conflict || !dirty(state)) return;
    const wanted = [...state.draft]; state.saving = true; ++state.readGeneration;
    status(state, text.saving); render(state);
    try {
      const fresh = await getConfig();
      if (!active(state)) return;
      if (!equivalent(entries(fresh), state.base) || scope(fresh) !== state.baseScope) {
        state.config = fresh; state.conflict = true; throw new Error(text.conflict);
      }
      const reply = await rpc('updateModConfig', { config: { includeCustom: wanted } });
      if (!reply.succeeded) throw new Error(reply.error?.message || tr('Windhawk refused the change.', 'Windhawk отклонил изменение.'));
      const checked = await getConfig();
      if (!active(state)) return;
      if (!equivalent(entries(checked), wanted) || scope(checked) !== scope(fresh)) {
        state.conflict = true; throw new Error(tr('The saved targets did not match. Reload the saved list.', 'Сохранённый список не совпадает. Загрузите сохранённый список.'));
      }
      state.config = checked; state.base = entries(checked); state.draft = [...state.base];
      state.baseScope = scope(checked); state.conflict = false; state.deferredRead = false;
      status(state, text.success, 'success');
    } catch (error) { if (active(state)) status(state, errorMessage(error), 'error'); }
    finally {
      state.saving = false;
      if (active(state)) {
        render(state);
        if (state.deferredRead) { state.deferredRead = false; if (!state.conflict) void readConfig(state, false); }
      }
    }
  }
  function requestProcesses() {
    if (closed || nativePending) return;
    nativePending = true;
    nativeTimer = later(() => {
      nativePending = false; nativeTimer = null;
      nativeError = tr('The running application list did not arrive.', 'Список запущенных приложений не получен.');
      if (mounted) options(mounted);
    }, 8000);
    try { windhawkExtension.postMessage('processes'); }
    catch (error) { clear(nativeTimer); nativeTimer = null; nativePending = false; nativeError = errorMessage(error); if (mounted) options(mounted); }
  }
  function onNativeMessage(event) {
    if (closed) return;
    try {
      const reply = JSON.parse(event.data);
      if (reply.type !== 'processes' || !Array.isArray(reply.items)) return;
      clear(nativeTimer); nativeTimer = null; nativePending = false;
      nativeItems = [...new Map(reply.items.filter(item => item && typeof item.value === 'string' && exeName(item.value) && typeof item.label === 'string').map(item => [item.value.toLowerCase(), item])).values()];
      nativeError = typeof reply.error === 'string' ? reply.error : '';
      if (mounted) options(mounted);
    } catch { /* Ignore messages outside this extension's protocol. */ }
  }
  function mount(form) {
    const state = { form, base: [], draft: [], config: null, loaded: false, saving: false, conflict: false, deferredRead: false, readGeneration: 0, draftRevision: 0 };
    mounted = state;
    state.section = element('section'); state.section.className = 'evs-target-picker';
    state.section.setAttribute('data-evs-process-picker', '');
    element('h3', text.title, state.section); element('p', text.description, state.section);
    state.list = element('ul', undefined, state.section);
    element('p', text.apps, state.section);
    const controls = element('div', undefined, state.section); controls.className = 'evs-controls';
    state.select = element('select', undefined, controls); state.select.setAttribute('aria-label', text.apps);
    const openSelect = () => { state.selectOpen = true; requestProcesses(); };
    state.select.addEventListener('focus', openSelect); state.select.addEventListener('pointerdown', openSelect);
    state.select.addEventListener('blur', () => { state.selectOpen = false; options(state); });
    const addValue = value => {
      if (!state.loaded || state.saving || state.conflict) return;
      value = value.trim();
      if (!exeName(value)) { status(state, text.invalid, 'error'); return; }
      if (!state.draft.some(item => item.toLowerCase() === value.toLowerCase())) {
        state.draft.push(value); ++state.draftRevision;
      }
      state.manual.value = ''; status(state, ''); render(state);
    };
    state.select.addEventListener('change', () => { state.selectOpen = false; if (state.select.value) addValue(state.select.value); else options(state); });
    state.processStatus = element('p', '', state.section); state.processStatus.className = 'evs-muted'; state.processStatus.setAttribute('aria-live', 'polite');
    const manualRow = element('div', undefined, state.section); manualRow.className = 'evs-controls';
    state.manual = element('input', undefined, manualRow); state.manual.type = 'text'; state.manual.placeholder = text.manual; state.manual.setAttribute('aria-label', text.manual);
    state.manual.addEventListener('keydown', event => { if (event.key === 'Enter') { event.preventDefault(); addValue(state.manual.value); } });
    state.add = button(text.add, manualRow, () => addValue(state.manual.value));
    const actions = element('div', undefined, state.section); actions.className = 'evs-controls';
    state.apply = button(text.apply, actions, () => { void save(state); });
    state.reload = button(text.reload, actions, () => { if (!state.saving) void readConfig(state, true); });
    element('p', text.restart, state.section).className = 'evs-muted';
    state.warning = element('p', text.customOnly, state.section); state.warning.dataset.kind = 'error';
    state.status = element('p', '', state.section); state.status.setAttribute('role', 'status'); state.status.setAttribute('aria-live', 'polite');
    form.parentNode.appendChild(state.section);
    status(state, text.loading); render(state); void readConfig(state, true); requestProcesses();
  }
  function syncMount() {
    if (closed) return;
    const root = [...document.querySelectorAll('[data-testid="mod-details"]')].find(node => node.getAttribute('data-mod-id') === modId);
    const toolbar = root?.querySelector('[data-testid="mod-settings-toolbar"]');
    const form = toolbar?.closest('form');
    const editable = form && root.contains(form) && form.querySelector('[data-testid="mod-settings-save"]');
    if (mounted && (!editable || mounted.form !== form || !mounted.section.isConnected)) {
      ++mounted.readGeneration; mounted.section.remove(); mounted = null;
    }
    if (!mounted && editable) mount(form);
  }
  function close() {
    if (closed) return;
    closed = true; listenerExpired = true; rejectListener?.(new Error('Extension closed.'));
    observer.disconnect(); themeObserver.disconnect();
    windhawkExtension.removeEventListener('message', onNativeMessage);
    windhawkExtension.removeEventListener('close', close);
    if (unlisten) { unlisten(); unlisten = null; }
    mounted?.section.remove(); mounted = null; style.remove();
    for (const request of pending.values()) request.reject(new Error('Extension closed.'));
    pending.clear(); for (const id of timers) clearTimeout(id); timers.clear();
  }
  const observer = new MutationObserver(syncMount);
  const themeObserver = new MutationObserver(() => { if (mounted) theme(mounted); });
  observer.observe(document.documentElement, { childList: true, subtree: true });
  themeObserver.observe(document.documentElement, { attributes: true, attributeFilter: ['class', 'style', 'data-theme'] });
  if (document.body) themeObserver.observe(document.body, { attributes: true, attributeFilter: ['class', 'style', 'data-theme'] });
  windhawkExtension.addEventListener('message', onNativeMessage);
  windhawkExtension.addEventListener('close', close);
  syncMount();
})();

)EVSUI";
    constexpr std::wstring_view marker = L"__EVS_MOD_ID__";
    auto location = script.find(marker);
    if (location == std::wstring::npos)
        return;
    script.replace(location, marker.size(), JsonString(WH_MOD_ID));
    state->worker.h = CreateThread(nullptr, 0, Worker, state.get(), 0, nullptr);
    if (!state->worker.h) {
        Wh_Log(L"Cannot start application picker worker: error=%u",
               GetLastError());
        return;
    }
    state->extension = state->add(script.c_str(), Message, state.get());
    if (!state->extension) {
        SetEvent(state->stop);
        WaitForSingleObject(state->worker, INFINITE);
        Wh_Log(L"Cannot register application picker UI.");
    }
}

void Stop() {
    if (!state)
        return;
    if (state->extension)
        state->remove(std::exchange(state->extension, 0));
    SetEvent(state->stop);
    SetEvent(state->wake);
    if (state->worker.h)
        WaitForSingleObject(state->worker, INFINITE);
}
}  // namespace processpicker

BOOL Wh_ModInit() {
    using namespace evs;
    wchar_t processPath[32768]{};
    DWORD length =
        GetModuleFileNameW(nullptr, processPath, ARRAYSIZE(processPath));
    if (!length || length >= ARRAYSIZE(processPath))
        return FALSE;
    if (!_wcsicmp(PathFindFileNameW(processPath), L"windhawk-ui.exe")) {
        processpicker::uiProcess = true;
        return processpicker::Init();
    }
    bool explorer = !_wcsicmp(PathFindFileNameW(processPath), L"explorer.exe");
    g = new App;
    g->cfg = LoadSettings();
    g->explorerProcess = explorer;
    size_t budget = size_t(g->cfg.cacheMiB) * 1024 * 1024;
    g->cfg.samples = std::min(
        g->cfg.samples,
        int(budget / (((size_t(g->cfg.resolution) * 3 + 3) & ~size_t(3)) *
                      g->cfg.resolution)));
    if (!g->stop.h || !g->wake.h || !g->sensorWake.h || !g->attached.h ||
        !g->callbacksDone.h || !g->pinWake.h ||
        (g->explorerProcess &&
         (!FindTools(g->cfg) || !EnsureDrawHooks(false))) ||
        !InstallDiscoveryHook()) {
        Wh_Log(
            L"Initialization failed. Set the full path to ffmpeg.exe and "
            L"install ffprobe.exe.");
        ReleaseHookModules();
        delete g;
        g = nullptr;
        return FALSE;
    }
    bool factory = HookShellFolderFactory();
    if (!factory) {
        DisableTrackedViews();
        Wh_Log(
            L"Shell-view lifetime tracking unavailable; using browser "
            L"binding.");
    } else if (g->explorerProcess && !PrepareShellViewHooks()) {
        Wh_Log(L"Cannot safely prepare Shell-view lifetime hooks.");
        ReleaseHookModules();
        delete g;
        g = nullptr;
        return FALSE;
    }
    return TRUE;
}
void Wh_ModAfterInit() {
    if (processpicker::uiProcess) {
        processpicker::Start();
        return;
    }
    using namespace evs;
    {
        // Windhawk has applied all hooks queued during ModInit.
        std::lock_guard lock(g->hookMutex);
        shellViewHookOperationsPending = false;
    }
    {
        std::lock_guard lock(g->startMutex);
        g->afterInit = true;
    }
    if (g->explorerProcess)
        StartRuntime();
    EnumWindows(ObserveRoot, 0);
}
void Wh_ModBeforeUninit() {
    if (processpicker::uiProcess) {
        processpicker::Stop();
        return;
    }
    evs::Stop();
}
void Wh_ModUninit() {
    if (processpicker::uiProcess) {
        processpicker::state.reset();
        return;
    }
    // Function hooks have been removed before this entry point.
    evs::ReleaseHookModules();
    delete evs::g;
    evs::g = nullptr;
}
BOOL Wh_ModSettingsChanged(BOOL* reload) {
    *reload = !processpicker::uiProcess;
    return TRUE;
}

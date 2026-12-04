// ==WindhawkMod==
// @id              parallax-wallpaper-multi-monitor
// @name            Parallax Wallpaper Multi-Monitor + Effects
// @description     Mouse-reactive parallax wallpaper with water, smoke and fire effects under the pointer; knows where each monitor sits, so a spanned wallpaper lines up and every screen moves as one
// @version         1.2
// @author          akilluminati47
// @github          https://github.com/akilluminati47
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -lgdi32 -lgdiplus -lole32 -luuid -ldwmapi -ld2d1 -ld3d11 -ldxgi -ldcomp -lshell32
// ==/WindhawkMod==

// clang-format off
// ==WindhawkModReadme==
/*
# Parallax Wallpaper Multi-Monitor + Effects

Moves the wallpaper with the mouse, using where Windows places each monitor,
and can add a mouse effect: **water ripples**, **smoke** or **fire** that
follow the pointer across every monitor as one surface. They settle and stop
drawing when the mouse rests.

![Water ripples, smoke and fire](https://raw.githubusercontent.com/akilluminati47/windhawk-mods/parallax-wallpaper-multi-monitor-assets/parallax-effects.gif)

- A wallpaper set to **Span** is cut across the monitors the way Windows shows
  it, so it lines up at the edges.
- With **One canvas**, the mouse anywhere on the desktop moves every monitor
  by the same amount, so the edges stay lined up while it moves.

## Monitor layout

- **Auto**: one canvas when the Windows wallpaper is set to Span.
- **One canvas**: always.
- **Separate**: each monitor on its own (see Independent monitors).

One canvas uses the global motion settings on every monitor, and perspective
tilts the whole canvas as one panel, so the edges still line up. Per-monitor
rules can still turn a monitor off or give it its own image.

Turn off the original Parallax Wallpaper mod before using this one.

Based on [Parallax Wallpaper](https://windhawk.net/mods/parallax-wallpaper) by
HaVeN80 (MIT). Presets, dead zone, perspective, HDR and per-monitor rules work
as they do there.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- effect: off
  $name: Mouse effect
  $description: Drawn on the wallpaper under the pointer, across every monitor
  $options:
  - off: Off
  - ripple: Water ripples
  - smoke: Smoke
  - fire: Fire
- effectStrength: 50
  $name: Effect strength (%)
  $description: 10 to 100
- motionPreset: elegance
  $name: Motion preset
  $options:
  - elegance: Elegance - subtle and restrained
  - silk: Silk - soft and floating
  - depth: Depth - noticeable and composed
  - cinema: Cinema - broad and slow
- thresholdPercent: -1
  $name: Floating dead zone (%)
  $description: -1 uses the preset. Range 0 to 20. Zero follows every pointer movement; 3 ignores approximately 3% of the screen.
- manualMotion: false
  $name: Customize travel and settling time
  $description: Enable to use the next three fields instead of the preset values.
- strength: 25
  $name: Horizontal travel (pixels)
  $description: Range 0 to 150. Used only when manual customization is enabled.
- strengthY: 25
  $name: Vertical travel (pixels)
  $description: Range 0 to 150. Used only when manual customization is enabled.
- responseMs: 750
  $name: Approximate settling time (ms)
  $description: Range 200 to 2500. Time to reach approximately 95% of a new target, used only in manual mode.
- opposite: true
  $name: Move opposite to the pointer
- perspective: false
  $name: Enable perspective
  $description: Tilt the wallpaper with the pointer. Requires Subpixel motion and a working Direct3D 11 pipeline.
- perspectiveX: 4
  $name: Horizontal perspective tilt (degrees)
  $description: Range 0 to 8. Maximum tilt when moving the pointer horizontally.
- perspectiveY: 4
  $name: Vertical perspective tilt (degrees)
  $description: Range 0 to 8. Maximum tilt when moving the pointer vertically.
- perspectiveDepth: 100
  $name: Perspective intensity (%)
  $description: Range 0 to 200. Controls foreshortening; 0 uses an orthographic tilt. 100 is a balanced starting point.
- perspectiveAutoZoom: true
  $name: Automatically compensate perspective edges
  $description: Applies the minimum constant zoom needed to keep the screen covered at maximum tilt. Disabling this can reveal black edges.
- monitorLayout: auto
  $name: Monitor layout
  $options:
  - auto: Auto - one canvas when the Windows wallpaper is set to Span
  - canvas: One canvas - all monitors move together
  - separate: Separate - each monitor on its own
- independent: true
  $name: Independent monitors
  $description: Separate layout only. Each monitor follows its own pointer. Disable to give every monitor the same motion.
- smoothFps: 0
  $name: Frame rate limit
  $description: 0 follows the highest detected refresh rate, up to 240. Otherwise choose 30 to 240; 60 reduces resource usage.
- smoothRendering: true
  $name: Subpixel motion
  $description: Recommended. When off, the image moves in whole-pixel steps, and perspective and HDR color management are disabled.
- hdrColorManagement: true
  $name: HDR color management
  $description: On monitors with Windows HDR turned on, renders through a native scRGB pipeline that follows Windows' SDR content brightness. No effect on other monitors or if Subpixel motion is off.
- pauseFullscreen: true
  $name: Pause for fullscreen applications
  $description: Pauses monitors completely covered by the foreground application.
- monitors:
  - - monitor: ""
      $name: Monitor
      $description: DISPLAY1, DISPLAY2, or the full hardware path from the log. An empty entry ends the list.
    - enabled: true
      $name: Enable the effect on this monitor
    - preset: inherit
      $name: Motion preset
      $options:
      - inherit: Use global settings
      - elegance: Elegance
      - silk: Silk
      - depth: Depth
      - cinema: Cinema
    - manualMotion: false
      $name: Customize travel and settling time for this monitor
      $description: Enable to use the next three fields instead of the preset.
    - strengthX: 25
      $name: Horizontal travel (pixels)
    - strengthY: 25
      $name: Vertical travel (pixels)
    - responseMs: 750
      $name: Approximate settling time (ms)
    - direction: inherit
      $name: Direction
      $options:
      - inherit: Use the global setting
      - opposite: Move opposite to the pointer
      - follow: Move with the pointer
    - perspectiveMode: inherit
      $name: Perspective
      $options:
      - inherit: Use global perspective settings
      - off: Disable perspective
      - custom: Use the following perspective settings
    - perspectiveX: 4
      $name: Horizontal perspective tilt (degrees)
      $description: Range 0 to 8. Used in custom perspective mode.
    - perspectiveY: 4
      $name: Vertical perspective tilt (degrees)
      $description: Range 0 to 8. Used in custom perspective mode.
    - perspectiveDepth: 100
      $name: Perspective intensity (%)
      $description: Range 0 to 200. Used in custom perspective mode.
    - perspectiveAutoZoom: true
      $name: Automatically compensate perspective edges
      $description: Used in custom perspective mode. Turning this off can reveal black edges.
    - image: ""
      $name: Custom image
      $description: Full path to a local image. Environment variables are expanded. Leave empty to use the Windows wallpaper.
  $name: Per-monitor rules
*/
// ==/WindhawkModSettings==
// clang-format on

#ifndef NOMINMAX
#define NOMINMAX
#endif
#define INITGUID
#ifndef WINVER
#define WINVER 0x0A00
#endif
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif
#include <d2d1.h>
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <d3d11.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <dxgi1_6.h>
#include <gdiplus.h>
#include <objbase.h>
#include <objidl.h>
#include <shellapi.h>
#include <shobjidl.h>
#include <windows.h>
#include <windhawk_utils.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#ifndef WS_EX_NOREDIRECTIONBITMAP
#define WS_EX_NOREDIRECTIONBITMAP 0x00200000L
#endif

// ABI property indices and values from the Windows SDK. Some MinGW headers
// expose these effect CLSIDs but omit their property enumerations.
constexpr UINT32 kColorSourceContext = 0;
constexpr UINT32 kColorDestinationContext = 2;
constexpr UINT32 kColorQuality = 5;
constexpr UINT32 kColorQualityBest = 2;
constexpr UINT32 kTransform3DInterpolation = 0;
constexpr UINT32 kTransform3DBorderMode = 1;
constexpr UINT32 kTransform3DMatrix = 2;
constexpr UINT32 kBorderModeHard = 1;
// D2D1_3DTRANSFORM_INTERPOLATION_MODE_CUBIC. The 3D transform accepts only
// values 0-4; HIGH_QUALITY_CUBIC (5) exists for the 2D affine transform only.
constexpr UINT32 kInterpolationCubic = 2;
constexpr UINT32 kColorMatrixValue = 0;
constexpr DISPLAYCONFIG_DEVICE_INFO_TYPE kGetSdrWhiteLevel =
    static_cast<DISPLAYCONFIG_DEVICE_INFO_TYPE>(11);
// Layout of DISPLAYCONFIG_SDR_WHITE_LEVEL; declared locally for older headers.
struct SdrWhiteLevelInfo {
    DISPLAYCONFIG_DEVICE_INFO_HEADER header;
    ULONG sdrWhiteLevel;  // 1000 corresponds to 80 nits.
};

constexpr wchar_t kClass[] = L"WindhawkParallaxWallpaperMM_Pane";
// DESKTOP_WALLPAPER_POSITION's DWPOS_SPAN; declared locally for older headers.
constexpr int kWallpaperSpan = 5;
constexpr int kMaxConsecutiveFailures = 5;
constexpr double kNever = std::numeric_limits<double>::infinity();

HANDLE g_thread = nullptr, g_stop = nullptr, g_settingsEvent = nullptr;

// Only the render thread touches the state below, unless noted otherwise.
HWND g_controller = nullptr, g_parent = nullptr, g_icons = nullptr;
IDesktopWallpaper* g_wallpaper = nullptr;
ID2D1Factory1* g_d2d = nullptr;
// Shared Direct3D 11 / Direct2D / DirectComposition devices. Created lazily
// and recreated after a device loss.
ID3D11Device* g_d3dDevice = nullptr;
IDXGIDevice* g_dxgiDevice = nullptr;
ID2D1Device* g_d2dDevice = nullptr;
IDXGIFactory2* g_dxgiFactory = nullptr;
IDCompositionDevice* g_dcomp = nullptr;
double g_deviceRetryAt = 0;
int g_deviceFailures = 0, g_deviceLosses = 0;
bool g_rebuild = true, g_rebuilding = false, g_retryWindows = false;
ULONGLONG g_nextMaintenance = 0;
double g_lastTick = 0;
uint64_t g_nextPaneSerial = 1;

double ClockMs() {
    static const double frequency = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return double(f.QuadPart);
    }();
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return double(counter.QuadPart) * 1000.0 / frequency;
}
// Retry delay after the n-th consecutive failure: 2 s, 4 s, 8 s ... 60 s.
double Backoff(int failures) {
    if (failures <= 0)
        return 0;
    return std::min(60000.0, 2000.0 * double(1 << std::min(failures - 1, 5)));
}
bool SameStamp(const FILETIME& a, const FILETIME& b) {
    return CompareFileTime(&a, &b) == 0;
}

struct Options {
    int x = 14, y = 8, response = 750;
    double threshold = 0.06;  // 3% screen displacement in [-1, 1] coordinates.
    bool enabled = true, opposite = true;
    bool perspective = false, perspectiveAutoZoom = true;
    int perspectiveX = 4, perspectiveY = 4, perspectiveDepth = 100;
    std::wstring image;
};
struct Rule {
    std::wstring selector;
    Options options;
};
Options g_defaults;
std::vector<Rule> g_rules;
bool g_independent = true, g_pauseFullscreen = true;
bool g_smoothRendering = true;
bool g_hdrColorManagement = true;
int g_fps = 60, g_requestedFps = 0;

// Monitor layout. One canvas: every monitor shares a single motion state and
// the cursor is measured against the bounding box of all monitors, so the
// wallpaper moves as one surface. Span: Windows' wallpaper position is Span,
// so each monitor shows its slice of one image fitted to that bounding box.
enum class Layout { Auto, Canvas, Separate };
Layout g_layoutMode = Layout::Auto;
bool g_canvas = false, g_span = false;
RECT g_canvasRect{};  // Bounding box of all monitors, physical pixels.

// Spring state of one moving surface: a pane, or the shared canvas.
struct Motion {
    double x = 0, y = 0, vx = 0, vy = 0, acceptedX = 0, acceptedY = 0;
    double submittedX = 0, submittedY = 0;
    double tiltX = 0, tiltY = 0, tiltVx = 0, tiltVy = 0;
    double submittedTiltX = 0, submittedTiltY = 0;
    int cropX = 0, cropY = 0;  // Whole-pixel offsets when subpixel is off.
};
Options g_canvasOptions;
Motion g_canvasMotion;

struct Display {
    RECT rect{};
    std::wstring name, id;
    bool hdr = false;            // Windows HDR is currently turned on.
    ULONG sdrWhiteLevel = 1000;  // SDR content brightness; 1000 = 80 nits.
};

// ---------------------------------------------------------------------------
// Background image loader. Requests and results cross threads under
// g_loadLock; everything else stays on the render thread.

struct LoadRequest {
    uint64_t serial = 0;
    std::wstring path;
    FILETIME stamp{};
    int width = 0, height = 0;
    // Span: the image is fitted to a canvas of this size and the request's
    // width x height is cut from it at canvasX, canvasY. Zero = no span.
    int canvasWidth = 0, canvasHeight = 0, canvasX = 0, canvasY = 0;
};
struct LoadResult {
    uint64_t serial = 0;
    std::wstring path;
    FILETIME stamp{};
    HBITMAP bitmap = nullptr;
    void* pixels = nullptr;
};
CRITICAL_SECTION g_loadLock;
bool g_loadLockReady = false;
std::vector<LoadRequest> g_loadQueue;
std::vector<LoadResult> g_loadResults;
HANDLE g_loaderThread = nullptr, g_loaderStop = nullptr, g_loadWake = nullptr,
       g_loadDone = nullptr;

void ApplyExifOrientation(Gdiplus::Bitmap& image) {
    UINT size = image.GetPropertyItemSize(PropertyTagOrientation);
    if (size < sizeof(Gdiplus::PropertyItem))
        return;
    std::vector<BYTE> buffer(size);
    auto item = reinterpret_cast<Gdiplus::PropertyItem*>(buffer.data());
    if (image.GetPropertyItem(PropertyTagOrientation, size, item) !=
            Gdiplus::Ok ||
        item->type != PropertyTagTypeShort || !item->value ||
        item->length < sizeof(USHORT))
        return;
    Gdiplus::RotateFlipType rotation;
    switch (*static_cast<const USHORT*>(item->value)) {
        case 2:
            rotation = Gdiplus::RotateNoneFlipX;
            break;
        case 3:
            rotation = Gdiplus::Rotate180FlipNone;
            break;
        case 4:
            rotation = Gdiplus::RotateNoneFlipY;
            break;
        case 5:
            rotation = Gdiplus::Rotate90FlipX;
            break;
        case 6:
            rotation = Gdiplus::Rotate90FlipNone;
            break;
        case 7:
            rotation = Gdiplus::Rotate270FlipX;
            break;
        case 8:
            rotation = Gdiplus::Rotate270FlipNone;
            break;
        default:
            return;
    }
    image.RotateFlip(rotation);
}

// Decodes and resizes an image into a top-down 32-bit DIB section. Runs on the
// loader thread; only GDI+ and GDI objects that are not thread-affine are used.
LoadResult DecodeImage(const LoadRequest& request) {
    LoadResult result;
    result.serial = request.serial;
    result.path = request.path;
    result.stamp = request.stamp;
    if (request.width <= 0 || request.height <= 0)
        return result;
    Gdiplus::Bitmap source(request.path.c_str());
    if (source.GetLastStatus() != Gdiplus::Ok || !source.GetWidth() ||
        !source.GetHeight())
        return result;
    ApplyExifOrientation(source);
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = request.width;
    info.bmiHeader.biHeight = -request.height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* pixels = nullptr;
    HBITMAP bitmap =
        CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &pixels, nullptr, 0);
    if (!bitmap || !pixels) {
        if (bitmap)
            DeleteObject(bitmap);
        return result;
    }
    bool ok = false;
    {
        Gdiplus::Bitmap canvas(request.width, request.height, request.width * 4,
                               PixelFormat32bppRGB, static_cast<BYTE*>(pixels));
        Gdiplus::Graphics graphics(&canvas);
        if (canvas.GetLastStatus() == Gdiplus::Ok &&
            graphics.GetLastStatus() == Gdiplus::Ok) {
            graphics.Clear(Gdiplus::Color(255, 0, 0, 0));
            graphics.SetInterpolationMode(
                Gdiplus::InterpolationModeHighQualityBicubic);
            graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
            // Fill the canvas (Span) or the pane itself and draw the part
            // that falls on this pane. Windows' Span (measured against a
            // capture of the desktop) centers the image horizontally but
            // crops a third of the extra height from the top, two thirds
            // from the bottom; the pane-only fill stays centered.
            const bool span = request.canvasWidth > 0 && request.canvasHeight > 0;
            const int fitWidth = span ? request.canvasWidth : request.width;
            const int fitHeight = span ? request.canvasHeight : request.height;
            const float left = span ? float(request.canvasX) : 0.0f;
            const float top = span ? float(request.canvasY) : 0.0f;
            const float verticalShare = span ? 1.0f / 3 : 0.5f;
            double scale =
                std::max(double(fitWidth) / source.GetWidth(),
                         double(fitHeight) / source.GetHeight());
            float w = static_cast<float>(source.GetWidth() * scale),
                  h = static_cast<float>(source.GetHeight() * scale);
            Gdiplus::ImageAttributes attributes;
            attributes.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
            ok = graphics.DrawImage(
                     &source,
                     Gdiplus::RectF((fitWidth - w) / 2 - left,
                                    (fitHeight - h) * verticalShare - top, w, h),
                     0, 0, static_cast<float>(source.GetWidth()),
                     static_cast<float>(source.GetHeight()), Gdiplus::UnitPixel,
                     &attributes) == Gdiplus::Ok;
        }
    }
    if (!ok) {
        DeleteObject(bitmap);
        return result;
    }
    GdiFlush();
    result.bitmap = bitmap;
    result.pixels = pixels;
    return result;
}

void PushLoadResult(LoadResult&& result) {
    EnterCriticalSection(&g_loadLock);
    g_loadResults.push_back(std::move(result));
    LeaveCriticalSection(&g_loadLock);
    SetEvent(g_loadDone);
}
bool PopLoadRequest(LoadRequest& request) {
    EnterCriticalSection(&g_loadLock);
    bool available = !g_loadQueue.empty();
    if (available) {
        request = std::move(g_loadQueue.front());
        g_loadQueue.erase(g_loadQueue.begin());
    }
    LeaveCriticalSection(&g_loadLock);
    return available;
}
DWORD WINAPI LoaderThread(void*) {
    HANDLE events[]{g_loaderStop, g_loadWake};
    while (WaitForMultipleObjects(2, events, FALSE, INFINITE) ==
           WAIT_OBJECT_0 + 1) {
        LoadRequest request;
        while (WaitForSingleObject(g_loaderStop, 0) == WAIT_TIMEOUT &&
               PopLoadRequest(request))
            PushLoadResult(DecodeImage(request));
    }
    return 0;
}
void RequestLoad(LoadRequest&& request) {
    if (!g_loaderThread) {
        // Synchronous fallback if the loader thread could not be created.
        PushLoadResult(DecodeImage(request));
        return;
    }
    EnterCriticalSection(&g_loadLock);
    // Only the newest request per pane matters.
    g_loadQueue.erase(std::remove_if(g_loadQueue.begin(), g_loadQueue.end(),
                                     [&](const LoadRequest& queued) {
                                         return queued.serial == request.serial;
                                     }),
                      g_loadQueue.end());
    g_loadQueue.push_back(std::move(request));
    LeaveCriticalSection(&g_loadLock);
    SetEvent(g_loadWake);
}
void StopLoader() {
    if (g_loaderThread) {
        SetEvent(g_loaderStop);
        WaitForSingleObject(g_loaderThread, INFINITE);
        CloseHandle(g_loaderThread);
        g_loaderThread = nullptr;
    }
    if (!g_loadLockReady)
        return;
    EnterCriticalSection(&g_loadLock);
    g_loadQueue.clear();
    for (auto& result : g_loadResults)
        if (result.bitmap)
            DeleteObject(result.bitmap);
    g_loadResults.clear();
    LeaveCriticalSection(&g_loadLock);
}

// ---------------------------------------------------------------------------

// ==== mousefx begin ====
// Mouse effects for the wallpaper: water ripples, smoke and fire that follow
// the pointer across every monitor as one surface.
//
// The simulation runs on the CPU on a coarse grid over the whole desktop
// (fixed 60 steps a second, nothing at all once it has settled); each monitor
// samples its part into two small bitmaps that Direct2D scales up on the GPU:
//   water: a displacement map (refraction) and highlights,
//   smoke: colored density, drawn over the wallpaper,
//   fire:  heat mapped to flame colors, drawn over the wallpaper.
namespace fx {

template <class T>
class Ptr {
   public:
    Ptr() = default;
    ~Ptr() { Reset(); }
    Ptr(const Ptr&) = delete;
    Ptr& operator=(const Ptr&) = delete;
    T* get() const { return p_; }
    T* operator->() const { return p_; }
    T** put() {
        Reset();
        return &p_;
    }
    explicit operator bool() const { return p_ != nullptr; }
    void Reset() {
        if (p_)
            p_->Release();
        p_ = nullptr;
    }

   private:
    T* p_ = nullptr;
};

enum class Kind { None, Ripple, Smoke, Fire };

inline Kind KindFromName(const std::wstring& name) {
    if (name == L"ripple")
        return Kind::Ripple;
    if (name == L"smoke")
        return Kind::Smoke;
    if (name == L"fire")
        return Kind::Fire;
    return Kind::None;
}

inline const wchar_t* KindName(Kind kind) {
    switch (kind) {
        case Kind::Ripple:
            return L"water ripples";
        case Kind::Smoke:
            return L"smoke";
        case Kind::Fire:
            return L"fire";
        default:
            return L"none";
    }
}

// A monitor's piece of the effect at grid resolution: premultiplied BGRA.
// Cell (0,0) of the patch has its top-left corner at (x, y) in desktop px.
struct Patch {
    int w = 0, h = 0;
    double x = 0, y = 0, cell = 1;
    std::vector<uint32_t> shift;  // Water: R, G = displacement (128 = none).
    std::vector<uint32_t> light;  // Highlights, smoke or flames.
};

inline uint32_t Pack(double r, double g, double b, double a) {
    auto c = [](double v) { return uint32_t(std::clamp(v, 0.0, 1.0) * 255.0 + 0.5); };
    return (c(a) << 24) | (c(r) << 16) | (c(g) << 8) | c(b);
}

class Sim {
   public:
    // canvas: the desktop box the effect covers (desktop px).
    // strength: 0..1, how strong it looks and how much the pointer stirs it.
    void Configure(Kind kind, const RECT& canvas, double strength) {
        strength = std::clamp(strength, 0.05, 1.0);
        if (kind == kind_ && EqualRect(&canvas, &canvas_) && strength == strength_)
            return;
        kind_ = kind;
        canvas_ = canvas;
        strength_ = strength;
        double cw = std::max<LONG>(1, canvas.right - canvas.left);
        double ch = std::max<LONG>(1, canvas.bottom - canvas.top);
        // Water needs a fine grid for crisp rings; smoke and fire look soft
        // and need far fewer cells (the GPU smooths them when scaling up).
        cell_ = kind == Kind::Ripple ? std::max(6.0, std::sqrt(cw * ch / 62000.0))
                                     : std::max(8.0, std::sqrt(cw * ch / 46000.0));
        w_ = int(std::ceil(cw / cell_)) + 2;
        h_ = int(std::ceil(ch / cell_)) + 2;
        size_t n = size_t(w_) * h_;
        auto zero = [this, n](std::vector<float>& v) { v.assign(kind_ != Kind::None ? n : 0, 0.0f); };
        for (auto* v : {&a_, &b_, &u_, &v_, &u2_, &v2_, &p_, &div_, &curl_, &r_, &g_, &bl_,
                        &r2_, &g2_, &b2_})
            zero(*v);
        active_ = false;
        advanced_ = false;
        havePointer_ = false;
        acc_ = 0;
        time_ = 0;
    }

    Kind kind() const { return kind_; }
    double cell() const { return cell_; }
    bool Active() const { return active_; }
    // Whether the last Step ran a fixed step, so the picture changed (it
    // steps at 60 Hz; frames can come faster).
    bool Advanced() const { return advanced_; }
    const RECT& canvas() const { return canvas_; }

    // Feeds the pointer (desktop px; valid false when it can't be read or
    // shouldn't stir) and moves the effect on by dt seconds. True while
    // anything shows.
    bool Step(double px, double py, bool valid, double dt) {
        advanced_ = false;
        if (kind_ == Kind::None)
            return false;
        dt = std::clamp(dt, 0.0, 0.25);
        double gx = (px - canvas_.left) / cell_ + 1, gy = (py - canvas_.top) / cell_ + 1;
        if (valid && havePointer_) {
            double dx = gx - lastX_, dy = gy - lastY_;
            double moved = std::hypot(dx, dy);
            // Jumps (another monitor's pointer, a teleport) don't stir.
            if (moved > 0.01 && moved * cell_ < 600)
                Stir(lastX_, lastY_, gx, gy, std::max(dt, 1.0 / 240));
        }
        if (valid) {
            lastX_ = gx;
            lastY_ = gy;
        }
        havePointer_ = valid;
        // Settled and not stirred: nothing to do at all.
        if (!active_) {
            acc_ = 0;
            return false;
        }
        acc_ += dt;
        int steps = 0;
        while (acc_ >= kStep && steps < 4) {
            StepOnce(kStep);
            acc_ -= kStep;
            ++steps;
        }
        if (steps == 4)
            acc_ = 0;
        advanced_ = steps > 0;
        return active_;
    }

    // The part of the effect under `rect` (desktop px).
    void Sample(const RECT& rect, Patch& out) const {
        out.cell = cell_;
        if (kind_ == Kind::None) {
            out.w = out.h = 0;
            return;
        }
        // One cell more all round, for the smooth scaling.
        int x0 = std::max(0, int(std::floor((rect.left - canvas_.left) / cell_)) - 1);
        int y0 = std::max(0, int(std::floor((rect.top - canvas_.top) / cell_)) - 1);
        int x1 = std::min(w_ - 2, int(std::ceil((rect.right - canvas_.left) / cell_)) + 1);
        int y1 = std::min(h_ - 2, int(std::ceil((rect.bottom - canvas_.top) / cell_)) + 1);
        out.w = std::max(1, x1 - x0 + 1);
        out.h = std::max(1, y1 - y0 + 1);
        // Field index x sits at desktop canvas.left + (x - 1) * cell; patch
        // pixel i is index x0 + 1 + i, its center half a cell into it.
        out.x = canvas_.left + x0 * cell_ - cell_ / 2;
        out.y = canvas_.top + y0 * cell_ - cell_ / 2;
        size_t n = size_t(out.w) * out.h;
        out.light.assign(n, 0);
        if (kind_ == Kind::Ripple)
            out.shift.assign(n, 0xFF808000u);
        else
            out.shift.clear();
        double s = strength_;
        for (int j = 0; j < out.h; ++j) {
            int y = std::clamp(y0 + 1 + j, 1, h_ - 2);
            for (int i = 0; i < out.w; ++i) {
                int x = std::clamp(x0 + 1 + i, 1, w_ - 2);
                size_t k = size_t(y) * w_ + x, o = size_t(j) * out.w + i;
                if (kind_ == Kind::Ripple) {
                    // Slope of the water: refraction one way, light the other.
                    double dx = a_[k + 1] - a_[k - 1], dy = a_[k + w_] - a_[k - w_];
                    double sx = std::clamp(dx * 6.0, -0.5, 0.5), sy = std::clamp(dy * 6.0, -0.5, 0.5);
                    out.shift[o] = Pack(0.5 + sx, 0.5 + sy, 0, 1);
                    // A soft light from the upper left on the ripples' faces.
                    double nx = -sx * 1.6, ny = -sy * 1.6, nz = 1;
                    double len = std::sqrt(nx * nx + ny * ny + nz * nz);
                    double lit = (nx * -0.45 + ny * -0.55 + nz * 0.70) / len;
                    double spec = std::pow(std::max(0.0, lit - 0.70) / 0.30, 1.6) * (0.5 + 0.9 * s);
                    double shade = std::max(0.0, 0.70 - lit) * (0.4 + 0.9 * s);
                    // Highlights add light; the far sides darken a touch.
                    double a = std::clamp(spec + shade, 0.0, 0.8);
                    double c = a > 0 ? spec / a : 0;
                    out.light[o] = Pack(c * a, c * a, c * a, a);
                } else if (kind_ == Kind::Smoke) {
                    double r = r_[k], g = g_[k], b = bl_[k];
                    double d = std::max({r, g, b});
                    double a = std::min(0.82, 1 - std::exp(-d * (1.6 + 1.6 * s)));
                    double m = std::max({r, g, b, 1e-6});
                    out.light[o] = Pack(r / m * a, g / m * a, b / m * a, a);
                } else {
                    double t = r_[k] * (0.6 + 0.6 * s);
                    double cr, cg, cb, a;
                    FlameColor(t, cr, cg, cb, a);
                    out.light[o] = Pack(cr * a, cg * a, cb * a, a);
                }
            }
        }
    }

   private:
    static constexpr double kStep = 1.0 / 60;

    size_t At(int x, int y) const { return size_t(y) * w_ + x; }

    float Bilinear(const std::vector<float>& f, double x, double y) const {
        x = std::clamp(x, 0.5, w_ - 1.5);
        y = std::clamp(y, 0.5, h_ - 1.5);
        int x0 = int(x), y0 = int(y);
        double fx = x - x0, fy = y - y0;
        size_t k = At(x0, y0);
        return float((f[k] * (1 - fx) + f[k + 1] * fx) * (1 - fy) +
                     (f[k + w_] * (1 - fx) + f[k + w_ + 1] * fx) * fy);
    }

    static void FlameColor(double t, double& r, double& g, double& b, double& a) {
        // Red edges -> orange -> yellow core (a hint of white only at the
        // hottest). Drawn over the picture, so it stays fire-colored on any
        // wallpaper (added light turned purple on blue ones).
        t = std::max(0.0, t);
        r = std::clamp(0.62 + t * 1.2, 0.0, 1.0);
        g = std::clamp(0.10 + (t - 0.12) * 1.25, 0.0, 0.95);
        b = std::clamp((t - 0.85) * 1.2, 0.0, 0.55);
        a = std::clamp(t * 1.45, 0.0, 1.0);  // A wide ramp: soft edges on the coarse grid.
        a = a * a * (3 - 2 * a) * 0.92;
    }

    static void Hue(double h, double& r, double& g, double& b) {
        h = (h - std::floor(h)) * 6;
        double x = 1 - std::abs(std::fmod(h, 2.0) - 1);
        int i = int(h);
        r = i == 0 || i == 5 ? 1 : i == 1 || i == 4 ? x : 0;
        g = i == 1 || i == 2 ? 1 : i == 0 || i == 3 ? x : 0;
        b = i == 3 || i == 4 ? 1 : i == 2 || i == 5 ? x : 0;
    }

    // The pointer moved from (x0, y0) to (x1, y1) (grid cells) in dt.
    void Stir(double x0, double y0, double x1, double y1, double dt) {
        double dx = x1 - x0, dy = y1 - y0, dist = std::hypot(dx, dy);
        double speedPx = dist * cell_ / dt;  // Desktop px a second.
        double s = strength_;
        if (kind_ == Kind::Ripple) {
            // Drops along the path, a little stronger the faster it moves.
            double radius = std::max(1.6, 15.0 / cell_ * (0.8 + 0.4 * s));
            double strength = (0.4 + 0.6 * std::min(1.0, speedPx / 1500)) * 0.05 * (0.4 + 1.2 * s);
            int n = std::max(1, int(dist / (radius * 1.2)));
            for (int i = 1; i <= n; ++i) {
                double t = double(i) / n;
                Drop(x0 + dx * t, y0 + dy * t, radius, strength / std::sqrt(double(n)));
            }
            active_ = true;
            return;
        }
        // Smoke and fire push the air along with the pointer and leave dye
        // (smoke) or heat (fire) behind.
        double radius = (kind_ == Kind::Smoke ? 30.0 : 26.0) / cell_ * (0.75 + 0.5 * s);
        double vx = dx / dt, vy = dy / dt;  // Cells a second.
        double push = kind_ == Kind::Smoke ? 1.1 : 0.45;
        double amount = std::min(1.0, speedPx / 900.0);
        double cr = 0, cg = 0, cb = 0;
        if (kind_ == Kind::Smoke) {
            Hue(time_ * 0.22 + hueOffset_, cr, cg, cb);
            double k = (0.05 + 0.10 * amount) * (0.6 + 0.8 * s);
            cr *= k;
            cg *= k;
            cb *= k;
        }
        // Sideways kicks that change along the path start eddies.
        double len = std::max(1e-6, dist), sideX = -dy / len, sideY = dx / len;
        int n = std::max(1, int(dist / std::max(1.0, radius * 0.5)));
        for (int i = 1; i <= n; ++i) {
            double t = double(i) / n;
            double cx = x0 + dx * t, cy = y0 + dy * t;
            double wobble = std::sin(time_ * 7.3 + (lastStir_ += 0.9)) * 0.55;
            double kx = vx * push + sideX * wobble * std::hypot(vx, vy) * push;
            double ky = vy * push + sideY * wobble * std::hypot(vx, vy) * push;
            Splat(cx, cy, radius, kx, ky, cr / n * 2, cg / n * 2, cb / n * 2,
                  kind_ == Kind::Fire ? (0.24 + 0.55 * amount) * (0.6 + 0.8 * s) / n * 2 : 0);
        }
        active_ = true;
    }

    void Drop(double cx, double cy, double radius, double strength) {
        int r = int(std::ceil(radius));
        for (int y = int(cy) - r; y <= int(cy) + r; ++y)
            for (int x = int(cx) - r; x <= int(cx) + r; ++x) {
                if (x < 1 || y < 1 || x >= w_ - 1 || y >= h_ - 1)
                    continue;
                double d = std::hypot(x - cx, y - cy) / radius;
                if (d < 1)
                    a_[At(x, y)] -= float(strength * 0.5 * (1 + std::cos(d * 3.14159265)));
            }
    }

    void Splat(double cx, double cy, double radius, double vx, double vy, double cr,
               double cg, double cb, double heat) {
        int r = int(std::ceil(radius * 2.2));
        double inv = 1.0 / (radius * radius);
        for (int y = int(cy) - r; y <= int(cy) + r; ++y)
            for (int x = int(cx) - r; x <= int(cx) + r; ++x) {
                if (x < 1 || y < 1 || x >= w_ - 1 || y >= h_ - 1)
                    continue;
                double d2 = ((x - cx) * (x - cx) + (y - cy) * (y - cy)) * inv;
                if (d2 > 4.8)
                    continue;
                float f = float(std::exp(-d2));
                size_t k = At(x, y);
                u_[k] += float(vx) * f * 0.6f + (u_[k] * -0.4f) * f;
                v_[k] += float(vy) * f * 0.6f + (v_[k] * -0.4f) * f;
                if (kind_ == Kind::Smoke) {
                    r_[k] += float(cr) * f;
                    g_[k] += float(cg) * f;
                    bl_[k] += float(cb) * f;
                } else {
                    r_[k] = std::min(2.0f, r_[k] + float(heat) * f);
                }
            }
    }

    void StepOnce(double dt) {
        time_ += dt;
        if (kind_ == Kind::Ripple) {
            // Two wave steps a frame: rings travel about 1000 px a second,
            // faster than a hand sweeps, so each drop shows as its own ring.
            StepWater();
            StepWater();
        } else
            StepAir(dt);
    }

    // Water: the classic height-field wave (each cell pulled toward the
    // average of its neighbours), with a little loss so rings fade out.
    void StepWater() {
        const float damping = 0.986f;
        float peak = 0;
        for (int y = 1; y < h_ - 1; ++y) {
            size_t k = At(1, y);
            for (int x = 1; x < w_ - 1; ++x, ++k) {
                float next = (a_[k - 1] + a_[k + 1] + a_[k - w_] + a_[k + w_]) * 0.5f - b_[k];
                next = std::clamp(next * damping, -0.25f, 0.25f);
                b_[k] = next;
                peak = std::max(peak, std::abs(next));
            }
        }
        std::swap(a_, b_);
        if (peak < 0.0015f) {
            if (active_) {
                std::fill(a_.begin(), a_.end(), 0.0f);
                std::fill(b_.begin(), b_.end(), 0.0f);
            }
            active_ = false;
        } else {
            active_ = true;
        }
    }

    // Smoke and fire: a small incompressible fluid (stable fluids, with
    // vorticity confinement for curls; fire also rises as it burns).
    void StepAir(double dt) {
        const bool fire = kind_ == Kind::Fire;
        // Curls.
        for (int y = 1; y < h_ - 1; ++y)
            for (int x = 1; x < w_ - 1; ++x) {
                size_t k = At(x, y);
                curl_[k] = 0.5f * ((v_[k + 1] - v_[k - 1]) - (u_[k + w_] - u_[k - w_]));
            }
        const float confine = fire ? 30.0f : 34.0f;
        for (int y = 2; y < h_ - 2; ++y)
            for (int x = 2; x < w_ - 2; ++x) {
                size_t k = At(x, y);
                float gx = 0.5f * (std::abs(curl_[k + 1]) - std::abs(curl_[k - 1]));
                float gy = 0.5f * (std::abs(curl_[k + w_]) - std::abs(curl_[k - w_]));
                float len = std::sqrt(gx * gx + gy * gy) + 1e-5f;
                gx /= len;
                gy /= len;
                u_[k] += float(dt) * confine * gy * curl_[k];
                v_[k] -= float(dt) * confine * gx * curl_[k];
            }
        if (fire) {
            // Heat rises; a little wobble keeps the flames alive.
            for (int y = 1; y < h_ - 1; ++y)
                for (int x = 1; x < w_ - 1; ++x) {
                    size_t k = At(x, y);
                    float t = r_[k];
                    if (t > 0.01f) {
                        v_[k] -= float(dt) * 190.0f * t;
                        u_[k] += float(dt) * 70.0f * t *
                                 float(std::sin(time_ * 11.0 + y * 0.8 + x * 0.45) +
                                       0.5 * std::sin(time_ * 23.0 - y * 1.7 + x * 0.9));
                    }
                }
        }
        // Make it incompressible: pressure from the divergence, then subtract
        // its gradient.
        for (int y = 1; y < h_ - 1; ++y)
            for (int x = 1; x < w_ - 1; ++x) {
                size_t k = At(x, y);
                div_[k] = 0.5f * (u_[k + 1] - u_[k - 1] + v_[k + w_] - v_[k - w_]);
                p_[k] *= 0.8f;
            }
        // Red-black Gauss-Seidel.
        for (int it = 0; it < 14; ++it)
            for (int color = 0; color < 2; ++color)
                for (int y = 1; y < h_ - 1; ++y)
                    for (int x = 1 + ((y + color) & 1); x < w_ - 1; x += 2) {
                        size_t k = At(x, y);
                        p_[k] = (p_[k - 1] + p_[k + 1] + p_[k - w_] + p_[k + w_] - div_[k]) * 0.25f;
                    }
        for (int y = 1; y < h_ - 1; ++y)
            for (int x = 1; x < w_ - 1; ++x) {
                size_t k = At(x, y);
                u_[k] -= 0.5f * (p_[k + 1] - p_[k - 1]);
                v_[k] -= 0.5f * (p_[k + w_] - p_[k - w_]);
            }
        // Carry everything along (semi-Lagrangian), losing a little each step.
        const float keepVel = float(1.0 / (1.0 + (fire ? 1.2 : 0.25) * dt));
        const float keepDye = float(1.0 / (1.0 + (fire ? 2.8 : 1.1) * dt));
        float peakDye = 0, peakVel = 0;
        for (int y = 1; y < h_ - 1; ++y)
            for (int x = 1; x < w_ - 1; ++x) {
                size_t k = At(x, y);
                double bx = x - u_[k] * dt, by = y - v_[k] * dt;
                u2_[k] = Bilinear(u_, bx, by) * keepVel;
                v2_[k] = Bilinear(v_, bx, by) * keepVel;
                r2_[k] = Bilinear(r_, bx, by) * keepDye;
                if (!fire) {
                    g2_[k] = Bilinear(g_, bx, by) * keepDye;
                    b2_[k] = Bilinear(bl_, bx, by) * keepDye;
                    peakDye = std::max({peakDye, r2_[k], g2_[k], b2_[k]});
                } else {
                    peakDye = std::max(peakDye, r2_[k]);
                }
                peakVel = std::max(peakVel, std::abs(u2_[k]) + std::abs(v2_[k]));
            }
        std::swap(u_, u2_);
        std::swap(v_, v2_);
        std::swap(r_, r2_);
        if (!fire) {
            std::swap(g_, g2_);
            std::swap(bl_, b2_);
        }
        // Walls: nothing flows out of the desktop.
        for (int x = 0; x < w_; ++x)
            for (int y : {0, h_ - 1}) {
                size_t k = At(x, y);
                u_[k] = v_[k] = 0;
            }
        for (int y = 0; y < h_; ++y)
            for (int x : {0, w_ - 1}) {
                size_t k = At(x, y);
                u_[k] = v_[k] = 0;
            }
        bool still = peakDye < 0.004f && peakVel < 0.05f;
        if (still && active_) {
            for (auto* f : {&u_, &v_, &p_, &r_, &g_, &bl_})
                std::fill(f->begin(), f->end(), 0.0f);
            hueOffset_ += 0.37;
        }
        active_ = !still;
    }

    Kind kind_ = Kind::None;
    RECT canvas_{};
    double strength_ = 0.5, cell_ = 8, acc_ = 0, time_ = 0, hueOffset_ = 0.55;
    int w_ = 0, h_ = 0;
    bool active_ = false, advanced_ = false, havePointer_ = false;
    double lastX_ = 0, lastY_ = 0, lastStir_ = 0;
    // Water: a_ (now) and b_ (before). Air: velocity u_, v_ (cells a
    // second), pressure p_, dye r_, g_, bl_ (fire: heat in r_).
    std::vector<float> a_, b_, u_, v_, u2_, v2_, p_, div_, curl_, r_, g_, bl_, r2_, g2_, b2_;
};

// Draws a Sim's patch over a monitor's wallpaper with Direct2D effects.
class Layer {
   public:
    void Reset() {
        out_.Reset();
        mix_.Reset();
        displace_.Reset();
        edge_.Reset();
        lightScale_.Reset();
        shiftScale_.Reset();
        lightBmp_.Reset();
        shiftBmp_.Reset();
        context_ = nullptr;
        bw_ = bh_ = 0;
        built_ = Kind::None;
    }

    // base: the wallpaper as it shows on this monitor, in its own pixels.
    // rect: the monitor in desktop px. Returns the picture to draw (base
    // itself when there's nothing to add), or nullptr after a failure.
    ID2D1Image* Apply(ID2D1DeviceContext* dc, ID2D1Image* base, const Sim& sim,
                      const RECT& rect) {
        if (sim.kind() == Kind::None || !sim.Active())
            return base;
        sim.Sample(rect, patch_);
        return Apply(dc, base, patch_, sim.kind(),
                     D2D1::Matrix3x2F::Translation(-float(rect.left), -float(rect.top)));
    }

    // The same with a patch sampled beforehand and any placement: toTarget
    // maps desktop px to the pixels drawn into.
    ID2D1Image* Apply(ID2D1DeviceContext* dc, ID2D1Image* base, const Patch& patch, Kind kind,
                      const D2D1_MATRIX_3X2_F& toTarget) {
        if (kind == Kind::None || patch.w <= 0 || patch.h <= 0 ||
            (kind == Kind::Ripple && patch.shift.size() != patch.light.size()))
            return base;
        if (dc != context_ || built_ != kind)
            Reset();
        HRESULT hr = S_OK;
        if (!mix_) {
            context_ = dc;
            built_ = kind;
            hr = Build(dc, kind);
            if (FAILED(hr)) {
                Reset();
                return nullptr;
            }
        }
        if (patch.w != bw_ || patch.h != bh_) {
            auto props = D2D1::BitmapProperties1(
                D2D1_BITMAP_OPTIONS_NONE,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
            bw_ = patch.w;
            bh_ = patch.h;
            hr = dc->CreateBitmap(D2D1::SizeU(bw_, bh_), patch.light.data(), bw_ * 4, props,
                                  lightBmp_.put());
            if (SUCCEEDED(hr) && kind == Kind::Ripple)
                hr = dc->CreateBitmap(D2D1::SizeU(bw_, bh_), patch.shift.data(), bw_ * 4, props,
                                      shiftBmp_.put());
            if (FAILED(hr)) {
                Reset();
                return nullptr;
            }
            lightScale_->SetInput(0, lightBmp_.get());
            if (shiftScale_)
                shiftScale_->SetInput(0, shiftBmp_.get());
        } else {
            lightBmp_->CopyFromMemory(nullptr, patch.light.data(), bw_ * 4);
            if (shiftBmp_)
                shiftBmp_->CopyFromMemory(nullptr, patch.shift.data(), bw_ * 4);
        }
        // Grid cells -> desktop px -> the target's pixels.
        D2D1_MATRIX_3X2_F place =
            D2D1::Matrix3x2F::Scale(float(patch.cell), float(patch.cell)) *
            D2D1::Matrix3x2F::Translation(float(patch.x), float(patch.y)) * toTarget;
        Set(lightScale_.get(), D2D1_2DAFFINETRANSFORM_PROP_TRANSFORM_MATRIX, place);
        if (shiftScale_) {
            Set(shiftScale_.get(), D2D1_2DAFFINETRANSFORM_PROP_TRANSFORM_MATRIX, place);
            edge_->SetInput(0, base);
        } else {
            mix_->SetInput(0, base);
        }
        return out_.get();
    }

   private:
    template <class T>
    static HRESULT Set(ID2D1Effect* e, UINT32 index, const T& value) {
        return e->SetValue(index, D2D1_PROPERTY_TYPE_UNKNOWN,
                           reinterpret_cast<const BYTE*>(&value), sizeof(value));
    }

    HRESULT Scaler(ID2D1DeviceContext* dc, Ptr<ID2D1Effect>& e) {
        HRESULT hr = dc->CreateEffect(CLSID_D2D12DAffineTransform, e.put());
        if (SUCCEEDED(hr))
            Set(e.get(), D2D1_2DAFFINETRANSFORM_PROP_INTERPOLATION_MODE,
                D2D1_2DAFFINETRANSFORM_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
        if (SUCCEEDED(hr))
            Set(e.get(), D2D1_2DAFFINETRANSFORM_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
        return hr;
    }

    HRESULT Build(ID2D1DeviceContext* dc, Kind kind) {
        HRESULT hr = Scaler(dc, lightScale_);
        if (SUCCEEDED(hr))
            hr = dc->CreateEffect(CLSID_D2D1Composite, mix_.put());
        if (FAILED(hr))
            return hr;
        // Water highlights and shading, smoke and fire all lie over the
        // picture (fire added as light turned purple on blue wallpapers).
        Set(mix_.get(), D2D1_COMPOSITE_PROP_MODE, D2D1_COMPOSITE_MODE_SOURCE_OVER);
        if (kind == Kind::Ripple) {
            hr = Scaler(dc, shiftScale_);
            if (SUCCEEDED(hr))
                hr = dc->CreateEffect(CLSID_D2D1Border, edge_.put());
            if (SUCCEEDED(hr))
                hr = dc->CreateEffect(CLSID_D2D1DisplacementMap, displace_.put());
            if (FAILED(hr))
                return hr;
            // Ripples read up to 32 px away: past the picture's edge they
            // see it mirrored, not transparent (black).
            Set(edge_.get(), D2D1_BORDER_PROP_EDGE_MODE_X, D2D1_BORDER_EDGE_MODE_MIRROR);
            Set(edge_.get(), D2D1_BORDER_PROP_EDGE_MODE_Y, D2D1_BORDER_EDGE_MODE_MIRROR);
            // 128 means still water; the extremes move a pixel this far.
            Set(displace_.get(), D2D1_DISPLACEMENTMAP_PROP_SCALE, 64.0f);
            Set(displace_.get(), D2D1_DISPLACEMENTMAP_PROP_X_CHANNEL_SELECT,
                D2D1_CHANNEL_SELECTOR_R);
            Set(displace_.get(), D2D1_DISPLACEMENTMAP_PROP_Y_CHANNEL_SELECT,
                D2D1_CHANNEL_SELECTOR_G);
            displace_->SetInputEffect(0, edge_.get());
            displace_->SetInputEffect(1, shiftScale_.get());
            mix_->SetInputEffect(0, displace_.get());
        }
        mix_->SetInputEffect(1, lightScale_.get());
        mix_->GetOutput(out_.put());
        return S_OK;
    }

    ID2D1DeviceContext* context_ = nullptr;
    Kind built_ = Kind::None;
    Patch patch_;
    int bw_ = 0, bh_ = 0;
    Ptr<ID2D1Bitmap1> shiftBmp_, lightBmp_;
    Ptr<ID2D1Effect> shiftScale_, lightScale_, edge_, displace_, mix_;
    Ptr<ID2D1Image> out_;
};

}  // namespace fx
// ==== mousefx end ====

// The mouse effect: one simulation over every monitor (render thread only).
fx::Kind g_effect = fx::Kind::None;
double g_effectStrength = 0.5;
fx::Sim g_fx;

struct Pane : Motion {
    uint64_t serial = g_nextPaneSerial++;
    Display display;
    Options options;
    HWND window = nullptr;
    bool shown = false;
    // Decoded image, larger than the monitor by the travel on each side.
    HBITMAP bitmap = nullptr;
    void* pixels = nullptr;
    int width = 0, height = 0, cacheWidth = 0, cacheHeight = 0;
    // Span: this pane's cache is cut from the shared canvas at this offset.
    bool spanned = false;
    int canvasWidth = 0, canvasHeight = 0, canvasX = 0, canvasY = 0;
    // Perspective: the cache also holds this much beyond the travel (one
    // canvas tilts about its center, so a monitor reads past its own
    // rectangle), and the tilt turns about this point of the monitor.
    int padLeft = 0, padTop = 0, padRight = 0, padBottom = 0;
    double projectionX = 0, projectionY = 0, projectionSize = 1;
    // GPU renderer: Direct2D into a composition swap chain, attached to the
    // window through DirectComposition.
    IDXGISwapChain1* swap = nullptr;
    IDCompositionTarget* compositionTarget = nullptr;
    IDCompositionVisual* visual = nullptr;
    ID2D1DeviceContext* context = nullptr;
    ID2D1Bitmap1* swapTarget = nullptr;
    ID2D1Bitmap1* source = nullptr;
    ID2D1Effect* perspectiveEffect = nullptr;
    ID2D1Effect* colorEffect = nullptr;
    ID2D1Effect* whiteEffect = nullptr;
    ID2D1Image* output = nullptr;  // Image drawn each frame.
    // Mouse effect: the picture placed on the monitor as an effect input
    // (moved, or tilted and cut to the screen), and the effect over it.
    ID2D1Effect* placeEffect = nullptr;
    ID2D1Effect* fxCropEffect = nullptr;
    fx::Layer fxLayer;
    bool fxWired = false;
    bool effectsDisabled = false;
    bool dirty = true;
    double retryRender = 0;
    int failures = 0;
    double perspectiveZoom = 1;
    bool paused = false;
    // Image bookkeeping.
    std::wstring path, pendingPath, failedPath;
    FILETIME stamp{}, pendingStamp{}, failedStamp{};
    bool loading = false;

    Pane() = default;
    Pane(const Pane&) = delete;
    Pane& operator=(const Pane&) = delete;
    void FreeRenderer() {
        bool composed = compositionTarget || visual;
        fxLayer.Reset();
        fxWired = false;
        if (placeEffect)
            placeEffect->Release();
        placeEffect = nullptr;
        if (fxCropEffect)
            fxCropEffect->Release();
        fxCropEffect = nullptr;
        if (output)
            output->Release();
        if (whiteEffect)
            whiteEffect->Release();
        if (colorEffect)
            colorEffect->Release();
        if (perspectiveEffect)
            perspectiveEffect->Release();
        if (source)
            source->Release();
        if (context)
            context->SetTarget(nullptr);
        if (swapTarget)
            swapTarget->Release();
        if (context)
            context->Release();
        if (visual)
            visual->Release();
        if (compositionTarget)
            compositionTarget->Release();
        if (swap)
            swap->Release();
        output = nullptr;
        whiteEffect = colorEffect = perspectiveEffect = nullptr;
        source = swapTarget = nullptr;
        context = nullptr;
        visual = nullptr;
        compositionTarget = nullptr;
        swap = nullptr;
        if (composed && g_dcomp)
            g_dcomp->Commit();
    }
    void FreeImage() {
        FreeRenderer();
        if (bitmap)
            DeleteObject(bitmap);
        bitmap = nullptr;
        pixels = nullptr;
    }
    ~Pane() {
        // Release the swap chain and composition target before the window.
        FreeImage();
        if (window && IsWindow(window))
            DestroyWindow(window);
    }
};
// Panes own GPU resources and windows created on the render thread. They are
// released explicitly in RenderThread's teardown, never by the automatic
// destructor at process shutdown.
[[clang::no_destroy]] std::optional<std::vector<std::unique_ptr<Pane>>> g_panes;
std::vector<Display> g_layout;

// Hides a pane so the regular Windows wallpaper shows through until the pane
// renders again.
void HidePane(Pane& pane) {
    if (pane.shown && pane.window && IsWindow(pane.window))
        ShowWindow(pane.window, SW_HIDE);
    pane.shown = false;
    pane.dirty = true;
}
Pane* FindPane(uint64_t serial) {
    for (auto& pane : *g_panes)
        if (pane->serial == serial)
            return pane.get();
    return nullptr;
}

// ---------------------------------------------------------------------------
// Settings.

std::wstring StringSetting(const wchar_t* key) {
    return WindhawkUtils::StringSetting::make(key).get();
}
std::wstring NormalizePath(std::wstring path) {
    const wchar_t* blanks = L" \t\r\n";
    size_t first = path.find_first_not_of(blanks);
    if (first == std::wstring::npos)
        return L"";
    path = path.substr(first, path.find_last_not_of(blanks) - first + 1);
    if (path.size() >= 2 && path.front() == L'"' && path.back() == L'"')
        path = path.substr(1, path.size() - 2);
    if (path.find(L'%') != std::wstring::npos) {
        DWORD needed = ExpandEnvironmentStringsW(path.c_str(), nullptr, 0);
        if (needed) {
            std::wstring expanded(needed, L'\0');
            DWORD written =
                ExpandEnvironmentStringsW(path.c_str(), &expanded[0], needed);
            if (written && written <= needed) {
                expanded.resize(written - 1);
                path = std::move(expanded);
            }
        }
    }
    return path;
}
Options Preset(const std::wstring& name) {
    Options options;
    if (name == L"silk") {
        options.x = 22;
        options.y = 12;
        options.response = 1050;
        options.threshold = 0.08;
    } else if (name == L"depth") {
        options.x = 32;
        options.y = 18;
        options.response = 850;
        options.threshold = 0.04;
    } else if (name == L"cinema") {
        options.x = 42;
        options.y = 24;
        options.response = 1350;
        options.threshold = 0.10;
    }
    return options;  // Elegance also covers missing or unknown values.
}
void ReadPerspective(Options& options, const std::wstring& prefix) {
    options.perspectiveX =
        std::clamp(Wh_GetIntSetting((prefix + L"perspectiveX").c_str()), 0, 8);
    options.perspectiveY =
        std::clamp(Wh_GetIntSetting((prefix + L"perspectiveY").c_str()), 0, 8);
    options.perspectiveDepth = std::clamp(
        Wh_GetIntSetting((prefix + L"perspectiveDepth").c_str()), 0, 200);
    options.perspectiveAutoZoom =
        Wh_GetIntSetting((prefix + L"perspectiveAutoZoom").c_str()) != 0;
}
void ReadSettings() {
    g_effect = fx::KindFromName(StringSetting(L"effect"));
    g_effectStrength = std::clamp(Wh_GetIntSetting(L"effectStrength"), 10, 100) / 100.0;
    g_defaults = Preset(StringSetting(L"motionPreset"));
    if (Wh_GetIntSetting(L"manualMotion")) {
        g_defaults.x = std::clamp(Wh_GetIntSetting(L"strength"), 0, 150);
        g_defaults.y = std::clamp(Wh_GetIntSetting(L"strengthY"), 0, 150);
        g_defaults.response =
            std::clamp(Wh_GetIntSetting(L"responseMs"), 200, 2500);
    }
    int threshold = std::clamp(Wh_GetIntSetting(L"thresholdPercent"), -1, 20);
    if (threshold >= 0)
        g_defaults.threshold = threshold / 50.0;
    g_defaults.opposite = Wh_GetIntSetting(L"opposite") != 0;
    g_defaults.perspective = Wh_GetIntSetting(L"perspective") != 0;
    ReadPerspective(g_defaults, L"");
    std::wstring layout = StringSetting(L"monitorLayout");
    g_layoutMode = layout == L"canvas"     ? Layout::Canvas
                   : layout == L"separate" ? Layout::Separate
                                           : Layout::Auto;
    g_independent = Wh_GetIntSetting(L"independent") != 0;
    g_pauseFullscreen = Wh_GetIntSetting(L"pauseFullscreen") != 0;
    g_requestedFps = Wh_GetIntSetting(L"smoothFps");
    if (g_requestedFps)
        g_requestedFps = std::clamp(g_requestedFps, 30, 240);
    g_smoothRendering = Wh_GetIntSetting(L"smoothRendering") != 0;
    g_hdrColorManagement = Wh_GetIntSetting(L"hdrColorManagement") != 0;
    g_rules.clear();
    for (int i = 0; i < 32; ++i) {
        std::wstring prefix = L"monitors[" + std::to_wstring(i) + L"].";
        Rule rule;
        rule.selector = StringSetting((prefix + L"monitor").c_str());
        if (rule.selector.empty())
            break;
        std::wstring preset = StringSetting((prefix + L"preset").c_str());
        rule.options = preset.empty() || preset == L"inherit" ? g_defaults
                                                              : Preset(preset);
        if (threshold >= 0)
            rule.options.threshold = threshold / 50.0;
        rule.options.enabled =
            Wh_GetIntSetting((prefix + L"enabled").c_str()) != 0;
        if (Wh_GetIntSetting((prefix + L"manualMotion").c_str())) {
            rule.options.x = std::clamp(
                Wh_GetIntSetting((prefix + L"strengthX").c_str()), 0, 150);
            rule.options.y = std::clamp(
                Wh_GetIntSetting((prefix + L"strengthY").c_str()), 0, 150);
            rule.options.response = std::clamp(
                Wh_GetIntSetting((prefix + L"responseMs").c_str()), 200, 2500);
        }
        // Direction and perspective inherit the global settings independently
        // of the motion preset.
        std::wstring direction = StringSetting((prefix + L"direction").c_str());
        rule.options.opposite = direction == L"opposite" ? true
                                : direction == L"follow" ? false
                                                         : g_defaults.opposite;
        rule.options.perspective = g_defaults.perspective;
        rule.options.perspectiveX = g_defaults.perspectiveX;
        rule.options.perspectiveY = g_defaults.perspectiveY;
        rule.options.perspectiveDepth = g_defaults.perspectiveDepth;
        rule.options.perspectiveAutoZoom = g_defaults.perspectiveAutoZoom;
        std::wstring perspectiveMode =
            StringSetting((prefix + L"perspectiveMode").c_str());
        if (perspectiveMode == L"off") {
            rule.options.perspective = false;
        } else if (perspectiveMode == L"custom") {
            rule.options.perspective = true;
            ReadPerspective(rule.options, prefix);
        }
        rule.options.image =
            NormalizePath(StringSetting((prefix + L"image").c_str()));
        g_rules.push_back(std::move(rule));
    }
}

bool UsesPerspective(const Options& options) {
    return g_smoothRendering && options.perspective &&
           (options.perspectiveX || options.perspectiveY);
}
bool UsesPerspective(const Pane& pane) {
    return UsesPerspective(pane.options);
}
// Where the monitor's view starts in its cache: past the perspective padding,
// at the travel margin plus the current offset.
double SourceX(const Pane& pane) {
    return pane.padLeft +
           (g_smoothRendering ? pane.options.x + pane.x : pane.cropX);
}
double SourceY(const Pane& pane) {
    return pane.padTop +
           (g_smoothRendering ? pane.options.y + pane.y : pane.cropY);
}
bool UsesHdr(const Pane& pane) {
    return g_smoothRendering && g_hdrColorManagement && pane.display.hdr;
}
bool WantsEffects(const Pane& pane) {
    return UsesHdr(pane) || UsesPerspective(pane);
}

bool Matches(const std::wstring& selector, const Display& d) {
    std::wstring shortName = d.name;
    if (shortName.rfind(L"\\\\.\\", 0) == 0)
        shortName.erase(0, 4);
    return !selector.empty() &&
           (!_wcsicmp(selector.c_str(), d.name.c_str()) ||
            !_wcsicmp(selector.c_str(), shortName.c_str()) ||
            (!d.id.empty() && !_wcsicmp(selector.c_str(), d.id.c_str())));
}
Options OptionsFor(const Display& d) {
    for (const auto& rule : g_rules)
        if (Matches(rule.selector, d))
            return rule.options;
    return g_defaults;
}

// ---------------------------------------------------------------------------
// Display enumeration.

// Reads the HDR state and SDR content brightness of the monitor identified by
// its GDI device name (e.g. "\\.\DISPLAY1"). Windows' automatic color
// management on SDR monitors also reports advanced color as enabled; those
// report wideColorEnforced and are treated as SDR.
void ReadDisplayColor(Display& display) {
    UINT32 pathCount = 0, modeCount = 0;
    if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &pathCount,
                                    &modeCount) != ERROR_SUCCESS ||
        !pathCount)
        return;
    std::vector<DISPLAYCONFIG_PATH_INFO> paths(pathCount);
    std::vector<DISPLAYCONFIG_MODE_INFO> modes(modeCount);
    if (QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &pathCount, paths.data(),
                           &modeCount, modes.data(), nullptr) != ERROR_SUCCESS)
        return;
    paths.resize(pathCount);
    for (const auto& path : paths) {
        DISPLAYCONFIG_SOURCE_DEVICE_NAME source{};
        source.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME;
        source.header.size = sizeof(source);
        source.header.adapterId = path.sourceInfo.adapterId;
        source.header.id = path.sourceInfo.id;
        if (DisplayConfigGetDeviceInfo(&source.header) != ERROR_SUCCESS ||
            _wcsicmp(source.viewGdiDeviceName, display.name.c_str()))
            continue;
        DISPLAYCONFIG_GET_ADVANCED_COLOR_INFO color{};
        color.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_ADVANCED_COLOR_INFO;
        color.header.size = sizeof(color);
        color.header.adapterId = path.targetInfo.adapterId;
        color.header.id = path.targetInfo.id;
        display.hdr =
            DisplayConfigGetDeviceInfo(&color.header) == ERROR_SUCCESS &&
            color.advancedColorEnabled && !color.wideColorEnforced;
        if (display.hdr) {
            SdrWhiteLevelInfo white{};
            white.header.type = kGetSdrWhiteLevel;
            white.header.size = sizeof(white);
            white.header.adapterId = path.targetInfo.adapterId;
            white.header.id = path.targetInfo.id;
            if (DisplayConfigGetDeviceInfo(&white.header) == ERROR_SUCCESS &&
                white.sdrWhiteLevel >= 1000)
                display.sdrWhiteLevel = std::min<ULONG>(
                    white.sdrWhiteLevel, 1000 * 10000 / 80);  // 10000 nits.
        }
        return;
    }
}

BOOL CALLBACK EnumerateDisplay(HMONITOR monitor, HDC, LPRECT, LPARAM data) {
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info))
        return TRUE;
    Display d;
    d.rect = info.rcMonitor;
    d.name = info.szDevice;
    DISPLAY_DEVICEW device{};
    device.cb = sizeof(device);
    if (EnumDisplayDevicesW(info.szDevice, 0, &device,
                            EDD_GET_DEVICE_INTERFACE_NAME))
        d.id = device.DeviceID;
    ReadDisplayColor(d);
    reinterpret_cast<std::vector<Display>*>(data)->push_back(std::move(d));
    return TRUE;
}
std::vector<Display> Displays() {
    std::vector<Display> displays;
    EnumDisplayMonitors(nullptr, nullptr, EnumerateDisplay,
                        reinterpret_cast<LPARAM>(&displays));
    std::sort(
        displays.begin(), displays.end(),
        [](const Display& a, const Display& b) { return a.name < b.name; });
    return displays;
}
// The SDR brightness is deliberately excluded: it is applied in place without
// rebuilding the panes.
bool SameLayout(const std::vector<Display>& a, const std::vector<Display>& b) {
    if (a.size() != b.size())
        return false;
    for (size_t i = 0; i < a.size(); ++i)
        if (a[i].name != b[i].name || a[i].id != b[i].id ||
            a[i].hdr != b[i].hdr || !EqualRect(&a[i].rect, &b[i].rect))
            return false;
    return true;
}

// ---------------------------------------------------------------------------
// Desktop attachment.

// The process that owns the desktop (Progman). The mod runs in its own
// process, so windows are matched against the shell's process instead.
DWORD ShellProcessId() {
    DWORD process = 0;
    if (HWND shell = GetShellWindow())
        GetWindowThreadProcessId(shell, &process);
    return process;
}
struct IconHostSearch {
    DWORD shellProcess;
    HWND result;
};
BOOL CALLBACK FindIconHost(HWND window, LPARAM data) {
    auto search = reinterpret_cast<IconHostSearch*>(data);
    DWORD process = 0;
    GetWindowThreadProcessId(window, &process);
    if (process == search->shellProcess && IsWindowVisible(window) &&
        FindWindowExW(window, nullptr, L"SHELLDLL_DefView", nullptr)) {
        search->result = window;
        return FALSE;
    }
    return TRUE;
}
HWND FindWallpaperHost(HWND& iconView) {
    iconView = nullptr;
    DWORD shellProcess = ShellProcessId();
    if (!shellProcess)
        return nullptr;
    HWND progman = FindWindowW(L"Progman", nullptr);
    DWORD owner = 0;
    if (progman) {
        GetWindowThreadProcessId(progman, &owner);
        HWND view =
            FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr);
        HWND wallpaper = FindWindowExW(progman, nullptr, L"WorkerW", nullptr);
        if (owner == shellProcess && view && wallpaper &&
            (GetWindowLongPtrW(progman, GWL_EXSTYLE) &
             WS_EX_NOREDIRECTIONBITMAP) &&
            (GetWindowLongPtrW(view, GWL_EXSTYLE) & WS_EX_LAYERED)) {
            iconView = view;
            return progman;
        }
    }
    IconHostSearch search{shellProcess, nullptr};
    EnumWindows(FindIconHost, reinterpret_cast<LPARAM>(&search));
    if (!search.result)
        return nullptr;
    HWND host = FindWindowExW(nullptr, search.result, L"WorkerW", nullptr);
    owner = 0;
    if (host)
        GetWindowThreadProcessId(host, &owner);
    if (!host || !IsWindowVisible(host) || owner != shellProcess ||
        FindWindowExW(host, nullptr, L"SHELLDLL_DefView", nullptr))
        return nullptr;
    return host;
}
bool Position(Pane& pane, UINT flags) {
    if (!pane.window || !IsWindow(pane.window))
        return false;
    if (!IsWindow(g_parent) || (g_icons && !IsWindow(g_icons)))
        return false;
    POINT origin{pane.display.rect.left, pane.display.rect.top};
    MapWindowPoints(nullptr, g_parent, &origin, 1);
    return SetWindowPos(pane.window, g_icons ? g_icons : HWND_BOTTOM, origin.x,
                        origin.y, pane.width, pane.height,
                        SWP_NOACTIVATE | flags) != FALSE;
}
bool LayerOrderValid(const Pane& pane) {
    if (!g_icons)
        return true;
    for (HWND previous = GetWindow(pane.window, GW_HWNDPREV); previous;
         previous = GetWindow(previous, GW_HWNDPREV)) {
        if (previous == g_icons)
            return true;
        wchar_t name[64]{};
        GetClassNameW(previous, name, ARRAYSIZE(name));
        if (!wcscmp(name, L"WorkerW"))
            return false;
    }
    return false;
}

// ---------------------------------------------------------------------------
// Images.

bool WallpaperPath(const Pane& pane, std::wstring& path) {
    if (!pane.options.image.empty()) {
        path = pane.options.image;
        return true;
    }
    if (g_wallpaper) {
        LPWSTR value = nullptr;
        // The hardware path normally matches IDesktopWallpaper's identifier.
        HRESULT hr =
            pane.display.id.empty()
                ? E_FAIL
                : g_wallpaper->GetWallpaper(pane.display.id.c_str(), &value);
        if (SUCCEEDED(hr)) {
            path = value ? value : L"";
            CoTaskMemFree(value);
            return true;
        }
        CoTaskMemFree(value);
        // Match by screen rectangle if a driver uses a different identifier.
        UINT count = 0;
        if (SUCCEEDED(g_wallpaper->GetMonitorDevicePathCount(&count))) {
            for (UINT i = 0; i < count; ++i) {
                LPWSTR id = nullptr;
                RECT rect{};
                if (g_wallpaper->GetMonitorDevicePathAt(i, &id) == S_OK && id &&
                    g_wallpaper->GetMonitorRECT(id, &rect) == S_OK &&
                    EqualRect(&rect, &pane.display.rect)) {
                    value = nullptr;
                    hr = g_wallpaper->GetWallpaper(id, &value);
                    if (SUCCEEDED(hr))
                        path = value ? value : L"";
                    CoTaskMemFree(value);
                    CoTaskMemFree(id);
                    return SUCCEEDED(hr);
                }
                CoTaskMemFree(id);
            }
        }
        return false;  // Don't substitute another monitor's wallpaper on a
                       // transient failure.
    }
    wchar_t fallback[MAX_PATH * 4]{};
    if (!SystemParametersInfoW(SPI_GETDESKWALLPAPER, ARRAYSIZE(fallback),
                               fallback, 0))
        return false;
    path = fallback;
    return true;
}
FILETIME FileStamp(const std::wstring& path) {
    WIN32_FILE_ATTRIBUTE_DATA data{};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &data))
        return {};
    return data.ftLastWriteTime;
}

void RefreshImage(Pane& pane) {
    if (!pane.window || !IsWindow(pane.window))
        return;
    std::wstring path;
    if (!WallpaperPath(pane, path))
        return;
    if (!pane.window || !IsWindow(pane.window))
        return;  // COM can dispatch window messages.
    if (path.empty()) {
        HidePane(pane);
        pane.FreeImage();
        pane.path.clear();
        pane.stamp = {};
        pane.loading = false;
        pane.failedPath.clear();
        return;
    }
    FILETIME stamp = FileStamp(path);
    if (pane.pixels && path == pane.path && SameStamp(stamp, pane.stamp))
        return;
    if (pane.loading && path == pane.pendingPath &&
        SameStamp(stamp, pane.pendingStamp))
        return;
    // A file that failed to load is retried only after it changes.
    if (path == pane.failedPath && SameStamp(stamp, pane.failedStamp))
        return;
    pane.loading = true;
    pane.pendingPath = path;
    pane.pendingStamp = stamp;
    LoadRequest request;
    request.serial = pane.serial;
    request.path = path;
    request.stamp = stamp;
    request.width = pane.cacheWidth;
    request.height = pane.cacheHeight;
    if (pane.spanned) {
        request.canvasWidth = pane.canvasWidth;
        request.canvasHeight = pane.canvasHeight;
        request.canvasX = pane.canvasX;
        request.canvasY = pane.canvasY;
    }
    RequestLoad(std::move(request));
}
bool InstallImage(Pane& pane, LoadResult& result) {
    pane.FreeImage();
    pane.bitmap = result.bitmap;
    pane.pixels = result.pixels;
    result.bitmap = nullptr;
    pane.path = result.path;
    pane.stamp = result.stamp;
    pane.failedPath.clear();
    // On one canvas the next frame copies the shared motion instead.
    static_cast<Motion&>(pane) = Motion{};
    pane.cropX = pane.options.x;
    pane.cropY = pane.options.y;
    pane.retryRender = 0;
    pane.failures = 0;
    pane.dirty = true;  // Rendered and shown on the next frame.
    return true;
}
void ProcessLoadResults() {
    std::vector<LoadResult> results;
    EnterCriticalSection(&g_loadLock);
    results.swap(g_loadResults);
    LeaveCriticalSection(&g_loadLock);
    for (auto& result : results) {
        Pane* pane = FindPane(result.serial);
        // Discard results for destroyed panes and superseded requests.
        if (pane && pane->loading && result.path == pane->pendingPath &&
            SameStamp(result.stamp, pane->pendingStamp) && pane->window &&
            IsWindow(pane->window)) {
            pane->loading = false;
            if (!result.bitmap || !InstallImage(*pane, result)) {
                pane->failedPath = result.path;
                pane->failedStamp = result.stamp;
                Wh_Log(
                    L"Unable to load the image for %s (unreadable or "
                    L"unsupported format): %s",
                    pane->display.name.c_str(), result.path.c_str());
            }
        }
        if (result.bitmap)
            DeleteObject(result.bitmap);
    }
}

// ---------------------------------------------------------------------------
// Perspective geometry.

struct TiltCoefficients {
    double a, b, c, d, p, q;
};
// size: the larger side of the surface that tilts (a monitor, or on one
// canvas the bounding box of every monitor).
TiltCoefficients Tilt(const Options& options, double size, double tiltX,
                      double tiltY) {
    constexpr double radians = 3.14159265358979323846 / 180.0;
    double ry = tiltX * options.perspectiveX * radians;
    double rx = -tiltY * options.perspectiveY * radians;
    // At 100% intensity the virtual camera sits one screen size away, which
    // makes the keystone of a few degrees of tilt clearly visible (about 7%
    // of the screen height at 4 degrees) instead of reading as extra
    // translation.
    double inverseDistance = (options.perspectiveDepth / 100.0) / size;
    return {std::cos(ry),
            std::sin(rx) * std::sin(ry),
            0,
            std::cos(rx),
            -std::sin(ry) * inverseDistance,
            std::sin(rx) * std::cos(ry) * inverseDistance};
}
// The point of the tilted plane (relative to its center) that lands on
// (u, v) after the zoom, relative to the center too. False when none does.
bool Unproject(const TiltCoefficients& t, double u, double v, double& sx,
               double& sy) {
    double aa = t.a - u * t.p, bb = t.b - u * t.q;
    double cc = t.c - v * t.p, dd = t.d - v * t.q;
    double determinant = aa * dd - bb * cc;
    if (std::abs(determinant) < 1e-9)
        return false;
    sx = (u * dd - bb * v) / determinant;
    sy = (aa * v - u * cc) / determinant;
    return 1 + t.p * sx + t.q * sy > 0;
}
// Inverse-projects the viewport corners into the source crop. Positive
// homogeneous W and a convex quadrilateral make corner containment sufficient
// for the whole viewport. The travel margin is ignored, which keeps the test
// valid for any translation. A one-pixel guard avoids sampling the border.
bool CoversViewport(double width, double height, const TiltCoefficients& t,
                    double zoom) {
    double cx = width * 0.5, cy = height * 0.5;
    double limitX = cx - std::min(1.0, cx * 0.01);
    double limitY = cy - std::min(1.0, cy * 0.01);
    for (int ix = -1; ix <= 1; ix += 2) {
        for (int iy = -1; iy <= 1; iy += 2) {
            double sx, sy;
            if (!Unproject(t, ix * cx / zoom, iy * cy / zoom, sx, sy) ||
                std::abs(sx) > limitX || std::abs(sy) > limitY)
                return false;
        }
    }
    return true;
}
// Constant zoom that covers a width x height surface over the whole tilt
// range, so the image does not visibly zoom in and out while the tilt
// changes.
double PerspectiveZoom(const Options& options, double width, double height) {
    if (!UsesPerspective(options) || !options.perspectiveAutoZoom ||
        width <= 0 || height <= 0)
        return 1;
    double size = std::max(width, height);
    double zoom = 1;
    for (int i = -4; i <= 4; ++i) {
        for (int j = -4; j <= 4; ++j) {
            TiltCoefficients t = Tilt(options, size, i / 4.0, j / 4.0);
            if (CoversViewport(width, height, t, zoom))
                continue;
            double low = zoom, high = 8;
            for (int k = 0; k < 24; ++k) {
                double mid = (low + high) * 0.5;
                if (CoversViewport(width, height, t, mid))
                    high = mid;
                else
                    low = mid;
            }
            zoom = high;
        }
    }
    return zoom;
}
// One canvas with a spanned image: the whole canvas tilts as one plane about
// its center, so each monitor shows its part of it and the edges between
// monitors stay lined up. A monitor away from the center then reads past its
// own rectangle; this finds how far (over the whole tilt range) and grows
// its cache by that. Other monitors tilt about their own centers and need
// nothing extra.
void PlacePerspective(Pane& pane, const RECT* canvas, double zoom) {
    pane.padLeft = pane.padTop = pane.padRight = pane.padBottom = 0;
    pane.projectionX = pane.width * 0.5;
    pane.projectionY = pane.height * 0.5;
    pane.projectionSize = std::max(pane.width, pane.height);
    pane.perspectiveZoom = zoom;
    if (!canvas || !UsesPerspective(pane))
        return;
    pane.projectionX = (canvas->left + canvas->right) * 0.5 - pane.display.rect.left;
    pane.projectionY = (canvas->top + canvas->bottom) * 0.5 - pane.display.rect.top;
    pane.projectionSize =
        std::max(canvas->right - canvas->left, canvas->bottom - canvas->top);
    double left = 0, top = 0, right = pane.width, bottom = pane.height;
    for (int i = -4; i <= 4; ++i) {
        for (int j = -4; j <= 4; ++j) {
            TiltCoefficients t =
                Tilt(pane.options, pane.projectionSize, i / 4.0, j / 4.0);
            for (int corner = 0; corner < 4; ++corner) {
                double x = corner & 1 ? pane.width : 0;
                double y = corner & 2 ? pane.height : 0;
                double sx, sy;
                if (!Unproject(t, (x - pane.projectionX) / zoom,
                               (y - pane.projectionY) / zoom, sx, sy))
                    continue;
                left = std::min(left, pane.projectionX + sx);
                right = std::max(right, pane.projectionX + sx);
                top = std::min(top, pane.projectionY + sy);
                bottom = std::max(bottom, pane.projectionY + sy);
            }
        }
    }
    // Two pixels of guard for the cubic sampling.
    pane.padLeft = int(std::ceil(-left)) + (left < 0 ? 2 : 0);
    pane.padTop = int(std::ceil(-top)) + (top < 0 ? 2 : 0);
    pane.padRight = int(std::ceil(right - pane.width)) + (right > pane.width ? 2 : 0);
    pane.padBottom =
        int(std::ceil(bottom - pane.height)) + (bottom > pane.height ? 2 : 0);
}
D2D1_MATRIX_4X4_F PerspectiveMatrix(const Pane& pane) {
    TiltCoefficients t =
        Tilt(pane.options, pane.projectionSize, pane.tiltX, pane.tiltY);
    double zoom = pane.perspectiveZoom;
    // The tilt's center on this monitor, and the source pixel that lands
    // there (its cache starts the travel and any padding before it).
    double cx = pane.projectionX, cy = pane.projectionY;
    double sourceX = cx + SourceX(pane);
    double sourceY = cy + SourceY(pane);
    D2D1_MATRIX_4X4_F m{};
    m._11 = float(zoom * t.a + cx * t.p);
    m._12 = float(zoom * t.c + cy * t.p);
    m._14 = float(t.p);
    m._21 = float(zoom * t.b + cx * t.q);
    m._22 = float(zoom * t.d + cy * t.q);
    m._24 = float(t.q);
    m._33 = 1;
    m._41 = float(cx - sourceX * (zoom * t.a + cx * t.p) -
                  sourceY * (zoom * t.b + cx * t.q));
    m._42 = float(cy - sourceX * (zoom * t.c + cy * t.p) -
                  sourceY * (zoom * t.d + cy * t.q));
    m._44 = float(1 - sourceX * t.p - sourceY * t.q);
    return m;
}

// ---------------------------------------------------------------------------
// Rendering: Direct3D 11 + Direct2D into composition swap chains, attached to
// the pane windows with DirectComposition. This works on the classic WorkerW
// layout and on the layered Windows 11 layout, across processes.

template <typename T>
HRESULT SetProperty(ID2D1Effect* effect, UINT32 index, const T& value) {
    return effect->SetValue(index, D2D1_PROPERTY_TYPE_UNKNOWN,
                            reinterpret_cast<const BYTE*>(&value),
                            sizeof(value));
}
bool IsDeviceLost(HRESULT hr) {
    return hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET ||
           hr == DXGI_ERROR_DEVICE_HUNG ||
           hr == static_cast<HRESULT>(D2DERR_RECREATE_TARGET);
}
bool UsesEffects(const Pane& pane) {
    return WantsEffects(pane) && !pane.effectsDisabled;
}

void ReleaseDevice() {
    if (g_panes)
        for (auto& pane : *g_panes)
            pane->FreeRenderer();
    if (g_dcomp)
        g_dcomp->Release();
    if (g_dxgiFactory)
        g_dxgiFactory->Release();
    if (g_d2dDevice)
        g_d2dDevice->Release();
    if (g_dxgiDevice)
        g_dxgiDevice->Release();
    if (g_d3dDevice)
        g_d3dDevice->Release();
    g_dcomp = nullptr;
    g_dxgiFactory = nullptr;
    g_d2dDevice = nullptr;
    g_dxgiDevice = nullptr;
    g_d3dDevice = nullptr;
}
// Driver updates, TDRs and remote desktop sessions remove the device. Every
// GPU resource belongs to it, so all of them are recreated.
void HandleDeviceLoss(HRESULT hr) {
    ++g_deviceLosses;
    double delay = Backoff(g_deviceLosses) / 4;  // 0.5 s, 1 s, 2 s ... 15 s.
    if (g_deviceLosses <= kMaxConsecutiveFailures)
        Wh_Log(L"GPU device lost (0x%08lX); recreating the renderer in %d ms",
               static_cast<unsigned long>(hr), static_cast<int>(delay));
    if (g_panes)
        for (auto& pane : *g_panes)
            HidePane(*pane);
    ReleaseDevice();
    g_deviceRetryAt = ClockMs() + delay;
}
bool EnsureDevice() {
    if (g_dcomp) {
        HRESULT reason = g_d3dDevice->GetDeviceRemovedReason();
        if (SUCCEEDED(reason))
            return true;
        HandleDeviceLoss(reason);
    }
    if (!g_d2d || ClockMs() < g_deviceRetryAt)
        return false;
    HRESULT hr = E_FAIL;
    // WARP keeps the mod working without a usable GPU driver.
    for (D3D_DRIVER_TYPE type :
         {D3D_DRIVER_TYPE_HARDWARE, D3D_DRIVER_TYPE_WARP}) {
        D3D_FEATURE_LEVEL level{};
        hr = D3D11CreateDevice(
            nullptr, type, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr,
            0, D3D11_SDK_VERSION, &g_d3dDevice, &level, nullptr);
        if (SUCCEEDED(hr)) {
            if (type == D3D_DRIVER_TYPE_WARP)
                Wh_Log(L"Hardware Direct3D unavailable; using WARP");
            break;
        }
    }
    if (SUCCEEDED(hr))
        hr = g_d3dDevice->QueryInterface(IID_PPV_ARGS(&g_dxgiDevice));
    if (SUCCEEDED(hr))
        hr = g_d2d->CreateDevice(g_dxgiDevice, &g_d2dDevice);
    if (SUCCEEDED(hr)) {
        IDXGIAdapter* adapter = nullptr;
        hr = g_dxgiDevice->GetAdapter(&adapter);
        if (SUCCEEDED(hr)) {
            hr = adapter->GetParent(IID_PPV_ARGS(&g_dxgiFactory));
            adapter->Release();
        }
    }
    if (SUCCEEDED(hr))
        hr = DCompositionCreateDevice(g_dxgiDevice, IID_PPV_ARGS(&g_dcomp));
    if (SUCCEEDED(hr)) {
        g_deviceFailures = 0;
        return true;
    }
    ReleaseDevice();
    ++g_deviceFailures;
    double delay = Backoff(g_deviceFailures);
    g_deviceRetryAt = ClockMs() + delay;
    if (g_deviceFailures <= kMaxConsecutiveFailures)
        Wh_Log(
            L"Renderer unavailable (0x%08lX); Windows wallpaper shown, "
            L"retry in %d ms%s",
            static_cast<unsigned long>(hr), static_cast<int>(delay),
            g_deviceFailures == kMaxConsecutiveFailures
                ? L" (further failures are not logged)"
                : L"");
    return false;
}

HRESULT ApplyWhiteLevel(Pane& pane) {
    if (!pane.whiteEffect)
        return S_OK;
    // Linear scRGB: 1.0 is 80 nits, so scale to Windows' SDR content
    // brightness. The matrix is 5x4, row-major: R, G, B, A, offset.
    float scale = pane.display.sdrWhiteLevel / 1000.0f;
    float matrix[20]{};
    matrix[0] = matrix[5] = matrix[10] = scale;
    matrix[15] = 1;
    return SetProperty(pane.whiteEffect, kColorMatrixValue, matrix);
}
HRESULT SetSwapChainColorSpace(IDXGISwapChain1* swap, bool hdr) {
    IDXGISwapChain3* swap3 = nullptr;
    HRESULT hr = swap->QueryInterface(IID_PPV_ARGS(&swap3));
    if (FAILED(hr))
        return hdr ? hr : S_OK;  // SDR already uses the default color space.
    const DXGI_COLOR_SPACE_TYPE space =
        hdr ? DXGI_COLOR_SPACE_RGB_FULL_G10_NONE_P709
            : DXGI_COLOR_SPACE_RGB_FULL_G22_NONE_P709;
    UINT support = 0;
    hr = swap3->CheckColorSpaceSupport(space, &support);
    if (SUCCEEDED(hr) &&
        !(support & DXGI_SWAP_CHAIN_COLOR_SPACE_SUPPORT_FLAG_PRESENT))
        hr = DXGI_ERROR_UNSUPPORTED;
    if (SUCCEEDED(hr))
        hr = swap3->SetColorSpace1(space);
    swap3->Release();
    return hr;
}
// Builds source -> [3D transform] -> [color management -> white level] ->
// swap chain. The geometric transform works on 8-bit sRGB data; the
// conversion to linear scRGB happens last, straight into the FP16 target.
// Without effects, the source bitmap is drawn directly.
HRESULT CreateRenderer(Pane& pane) {
    const bool effects = UsesEffects(pane);
    const bool hdr = effects && UsesHdr(pane);
    const bool perspective = effects && UsesPerspective(pane);
    const DXGI_FORMAT format =
        hdr ? DXGI_FORMAT_R16G16B16A16_FLOAT : DXGI_FORMAT_B8G8R8A8_UNORM;
    HRESULT hr = g_d2dDevice->CreateDeviceContext(
        D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &pane.context);
    if (SUCCEEDED(hr)) {
        D2D1_RENDERING_CONTROLS controls{};
        pane.context->GetRenderingControls(&controls);
        if (hdr && pane.context->IsBufferPrecisionSupported(
                       D2D1_BUFFER_PRECISION_16BPC_FLOAT))
            controls.bufferPrecision = D2D1_BUFFER_PRECISION_16BPC_FLOAT;
        // Render the effect graph in a single tile where the GPU allows it.
        // With the default tiles, the resampling 3D transform shows faint
        // seams along tile edges that crawl across the image during motion.
        UINT32 limit = pane.context->GetMaximumBitmapSize();
        controls.tileSize.width = std::min<UINT32>(
            limit, static_cast<UINT32>(std::max(pane.cacheWidth, pane.width)));
        controls.tileSize.height = std::min<UINT32>(
            limit,
            static_cast<UINT32>(std::max(pane.cacheHeight, pane.height)));
        pane.context->SetRenderingControls(&controls);
    }
    if (SUCCEEDED(hr)) {
        DXGI_SWAP_CHAIN_DESC1 desc{};
        desc.Width = static_cast<UINT>(pane.width);
        desc.Height = static_cast<UINT>(pane.height);
        desc.Format = format;
        desc.SampleDesc.Count = 1;
        desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        desc.BufferCount = 2;
        desc.Scaling = DXGI_SCALING_STRETCH;
        desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
        desc.AlphaMode = DXGI_ALPHA_MODE_IGNORE;
        hr = g_dxgiFactory->CreateSwapChainForComposition(g_d3dDevice, &desc,
                                                          nullptr, &pane.swap);
    }
    if (SUCCEEDED(hr))
        hr = SetSwapChainColorSpace(pane.swap, hdr);
    if (SUCCEEDED(hr)) {
        IDXGISurface* surface = nullptr;
        hr = pane.swap->GetBuffer(0, IID_PPV_ARGS(&surface));
        if (SUCCEEDED(hr)) {
            auto properties = D2D1::BitmapProperties1(
                D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
                D2D1::PixelFormat(format, D2D1_ALPHA_MODE_IGNORE));
            hr = pane.context->CreateBitmapFromDxgiSurface(surface, properties,
                                                           &pane.swapTarget);
            surface->Release();
        }
    }
    if (SUCCEEDED(hr)) {
        pane.context->SetTarget(pane.swapTarget);
        auto properties = D2D1::BitmapProperties1(
            D2D1_BITMAP_OPTIONS_NONE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_IGNORE));
        hr = pane.context->CreateBitmap(
            D2D1::SizeU(pane.cacheWidth, pane.cacheHeight), pane.pixels,
            pane.cacheWidth * 4, properties, &pane.source);
    }
    ID2D1Effect* last = nullptr;  // Not owned.
    if (SUCCEEDED(hr) && perspective) {
        hr = pane.context->CreateEffect(CLSID_D2D13DTransform,
                                        &pane.perspectiveEffect);
        if (SUCCEEDED(hr)) {
            pane.perspectiveEffect->SetInput(0, pane.source);
            hr = SetProperty(pane.perspectiveEffect, kTransform3DBorderMode,
                             kBorderModeHard);
            // Bilinear sampling at a scale close to 1 produces a periodic
            // sharp/soft pattern (visible as moving vertical and horizontal
            // lines). Cubic sampling suppresses it; if a driver rejects it,
            // keep the default linear sampling rather than losing perspective.
            if (SUCCEEDED(hr) && FAILED(SetProperty(pane.perspectiveEffect,
                                                    kTransform3DInterpolation,
                                                    kInterpolationCubic)))
                Wh_Log(L"Cubic sampling unavailable for %s; using linear",
                       pane.display.name.c_str());
            last = pane.perspectiveEffect;
        }
    }
    if (SUCCEEDED(hr) && hdr) {
        ID2D1ColorContext *srgb = nullptr, *scrgb = nullptr;
        hr = pane.context->CreateEffect(CLSID_D2D1ColorManagement,
                                        &pane.colorEffect);
        if (SUCCEEDED(hr))
            hr = pane.context->CreateColorContext(D2D1_COLOR_SPACE_SRGB,
                                                  nullptr, 0, &srgb);
        if (SUCCEEDED(hr))
            hr = pane.context->CreateColorContext(D2D1_COLOR_SPACE_SCRGB,
                                                  nullptr, 0, &scrgb);
        if (SUCCEEDED(hr))
            hr = SetProperty(pane.colorEffect, kColorSourceContext, srgb);
        if (SUCCEEDED(hr))
            hr = SetProperty(pane.colorEffect, kColorDestinationContext, scrgb);
        if (SUCCEEDED(hr))
            hr =
                SetProperty(pane.colorEffect, kColorQuality, kColorQualityBest);
        if (srgb)
            srgb->Release();
        if (scrgb)
            scrgb->Release();
        if (SUCCEEDED(hr)) {
            if (last)
                pane.colorEffect->SetInputEffect(0, last);
            else
                pane.colorEffect->SetInput(0, pane.source);
            hr = pane.context->CreateEffect(CLSID_D2D1ColorMatrix,
                                            &pane.whiteEffect);
        }
        if (SUCCEEDED(hr)) {
            pane.whiteEffect->SetInputEffect(0, pane.colorEffect);
            hr = ApplyWhiteLevel(pane);
            last = pane.whiteEffect;
        }
    }
    if (SUCCEEDED(hr)) {
        if (last) {
            last->GetOutput(&pane.output);
        } else {
            pane.output = pane.source;
            pane.output->AddRef();
        }
    }
    if (SUCCEEDED(hr))
        hr = g_dcomp->CreateTargetForHwnd(pane.window, TRUE,
                                          &pane.compositionTarget);
    if (SUCCEEDED(hr))
        hr = g_dcomp->CreateVisual(&pane.visual);
    if (SUCCEEDED(hr))
        hr = pane.visual->SetContent(pane.swap);
    if (SUCCEEDED(hr))
        hr = pane.compositionTarget->SetRoot(pane.visual);
    if (SUCCEEDED(hr))
        hr = g_dcomp->Commit();
    return hr;
}
void RenderFailed(Pane& pane, HRESULT hr, const wchar_t* stage) {
    pane.FreeRenderer();
    HidePane(pane);
    if (IsDeviceLost(hr)) {
        HandleDeviceLoss(hr);
        return;
    }
    ++pane.failures;
    if (UsesEffects(pane) && pane.failures >= 3) {
        pane.effectsDisabled = true;
        pane.failures = 0;
        pane.retryRender = 0;
        Wh_Log(
            L"Perspective/HDR %s failed for %s (0x%08lX); using standard "
            L"rendering on this monitor until the layout or settings change",
            stage, pane.display.name.c_str(), static_cast<unsigned long>(hr));
        return;
    }
    if (pane.failures >= kMaxConsecutiveFailures) {
        pane.retryRender = kNever;
        Wh_Log(
            L"Rendering %s failed for %s (0x%08lX); the Windows wallpaper "
            L"stays visible on this monitor until the layout or settings "
            L"change",
            stage, pane.display.name.c_str(), static_cast<unsigned long>(hr));
        return;
    }
    double delay = Backoff(pane.failures);
    pane.retryRender = ClockMs() + delay;
    Wh_Log(L"Rendering %s failed for %s (0x%08lX); retry in %d ms", stage,
           pane.display.name.c_str(), static_cast<unsigned long>(hr),
           static_cast<int>(delay));
}
bool RenderWithEffect(Pane& pane);

bool Render(Pane& pane) {
    if (!pane.pixels || !pane.window || ClockMs() < pane.retryRender ||
        !EnsureDevice())
        return false;
    HRESULT hr = S_OK;
    if (!pane.context) {
        hr = CreateRenderer(pane);
        if (FAILED(hr)) {
            RenderFailed(pane, hr, L"setup");
            return false;
        }
    }
    if (g_effect != fx::Kind::None && g_fx.Active() && !pane.paused)
        return RenderWithEffect(pane);
    if (pane.fxWired) {
        // Back to the plain chain: color management reads the picture again.
        pane.fxWired = false;
        if (pane.colorEffect) {
            if (pane.perspectiveEffect)
                pane.colorEffect->SetInputEffect(0, pane.perspectiveEffect);
            else
                pane.colorEffect->SetInput(0, pane.source);
        }
    }
    pane.context->BeginDraw();
    pane.context->Clear(D2D1::ColorF(0, 0, 0, 1));
    if (pane.perspectiveEffect) {
        pane.context->SetTransform(D2D1::Matrix3x2F::Identity());
        hr = SetProperty(pane.perspectiveEffect, kTransform3DMatrix,
                         PerspectiveMatrix(pane));
    } else {
        double x = SourceX(pane), y = SourceY(pane);
        pane.context->SetTransform(D2D1::Matrix3x2F::Translation(
            static_cast<float>(-x), static_cast<float>(-y)));
    }
    if (SUCCEEDED(hr))
        pane.context->DrawImage(pane.output, nullptr, nullptr,
                                D2D1_INTERPOLATION_MODE_LINEAR,
                                D2D1_COMPOSITE_MODE_SOURCE_OVER);
    HRESULT endHr = pane.context->EndDraw();
    if (SUCCEEDED(hr))
        hr = endHr;
    if (SUCCEEDED(hr)) {
        DXGI_PRESENT_PARAMETERS present{};
        hr = pane.swap->Present1(0, 0, &present);
    }
    if (FAILED(hr)) {
        RenderFailed(pane, hr, L"drawing");
        return false;
    }
    pane.failures = 0;
    g_deviceLosses = 0;
    pane.dirty = false;
    if (!pane.shown)
        pane.shown = Position(pane, SWP_SHOWWINDOW);
    return true;
}

// ---------------------------------------------------------------------------
// Fullscreen pause and motion.

// The picture on the monitor (moved, or tilted by perspective) -> the mouse
// effect -> [color management] -> the swap chain.
bool RenderWithEffect(Pane& pane) {
    HRESULT hr = S_OK;
    ID2D1Image* placed = nullptr;  // Owned here.
    if (pane.perspectiveEffect) {
        hr = SetProperty(pane.perspectiveEffect, kTransform3DMatrix, PerspectiveMatrix(pane));
        // The tilted picture's bounds box the quad, with transparent wedges
        // around it. Cut to the screen, so ripples at an edge mirror what
        // shows instead of reading black.
        if (SUCCEEDED(hr) && !pane.fxCropEffect) {
            hr = pane.context->CreateEffect(CLSID_D2D1Crop, &pane.fxCropEffect);
            if (SUCCEEDED(hr))
                pane.fxCropEffect->SetInputEffect(0, pane.perspectiveEffect);
        }
        if (SUCCEEDED(hr))
            hr = SetProperty(pane.fxCropEffect, D2D1_CROP_PROP_RECT,
                             D2D1::Vector4F(0, 0, float(pane.width), float(pane.height)));
        if (SUCCEEDED(hr))
            pane.fxCropEffect->GetOutput(&placed);
    } else {
        if (!pane.placeEffect) {
            hr = pane.context->CreateEffect(CLSID_D2D12DAffineTransform, &pane.placeEffect);
            if (SUCCEEDED(hr)) {
                pane.placeEffect->SetInput(0, pane.source);
                SetProperty(pane.placeEffect, D2D1_2DAFFINETRANSFORM_PROP_BORDER_MODE,
                            D2D1_BORDER_MODE_HARD);
            }
        }
        if (SUCCEEDED(hr)) {
            double x = SourceX(pane), y = SourceY(pane);
            hr = SetProperty(pane.placeEffect, D2D1_2DAFFINETRANSFORM_PROP_TRANSFORM_MATRIX,
                             D2D1::Matrix3x2F::Translation(float(-x), float(-y)));
            pane.placeEffect->GetOutput(&placed);
        }
    }
    ID2D1Image* picture = nullptr;  // Not owned.
    if (SUCCEEDED(hr) && placed) {
        picture = pane.fxLayer.Apply(pane.context, placed, g_fx, pane.display.rect);
        if (!picture) {
            Wh_Log(L"Mouse effect unavailable on %s; drawing without it",
                   pane.display.name.c_str());
            picture = placed;
        }
    }
    if (SUCCEEDED(hr) && picture) {
        pane.context->BeginDraw();
        pane.context->Clear(D2D1::ColorF(0, 0, 0, 1));
        pane.context->SetTransform(D2D1::Matrix3x2F::Identity());
        if (pane.colorEffect) {
            pane.colorEffect->SetInput(0, picture);
            pane.fxWired = true;
            pane.context->DrawImage(pane.output, nullptr, nullptr,
                                    D2D1_INTERPOLATION_MODE_LINEAR,
                                    D2D1_COMPOSITE_MODE_SOURCE_OVER);
        } else {
            pane.context->DrawImage(picture, nullptr, nullptr, D2D1_INTERPOLATION_MODE_LINEAR,
                                    D2D1_COMPOSITE_MODE_SOURCE_OVER);
        }
        hr = pane.context->EndDraw();
    }
    if (placed)
        placed->Release();
    if (SUCCEEDED(hr) && !picture)
        hr = E_FAIL;
    if (SUCCEEDED(hr)) {
        DXGI_PRESENT_PARAMETERS present{};
        hr = pane.swap->Present1(0, 0, &present);
    }
    if (FAILED(hr)) {
        RenderFailed(pane, hr, L"drawing");
        return false;
    }
    pane.failures = 0;
    g_deviceLosses = 0;
    pane.dirty = false;
    if (!pane.shown)
        pane.shown = Position(pane, SWP_SHOWWINDOW);
    return true;
}

bool Covers(const RECT& window, const RECT& monitor) {
    return window.left <= monitor.left && window.top <= monitor.top &&
           window.right >= monitor.right && window.bottom >= monitor.bottom;
}
void UpdatePause() {
    RECT rect{};
    bool full = false;
    HWND foreground = GetForegroundWindow();
    wchar_t cls[128]{};
    if (foreground)
        GetClassNameW(foreground, cls, ARRAYSIZE(cls));
    if (g_pauseFullscreen && foreground && IsWindowVisible(foreground) &&
        !IsIconic(foreground) && wcscmp(cls, L"Progman") &&
        wcscmp(cls, L"WorkerW") && wcscmp(cls, kClass) &&
        wcscmp(cls, L"Shell_TrayWnd") &&
        wcscmp(cls, L"Shell_SecondaryTrayWnd")) {
        DWORD cloaked = 0;
        DwmGetWindowAttribute(foreground, DWMWA_CLOAKED, &cloaked,
                              sizeof(cloaked));
        if (!cloaked) {
            full = SUCCEEDED(DwmGetWindowAttribute(
                foreground, DWMWA_EXTENDED_FRAME_BOUNDS, &rect, sizeof(rect)));
            if (!full)
                full = GetWindowRect(foreground, &rect) != FALSE;
        }
    }
    for (auto& p : *g_panes) {
        bool pause = full && Covers(rect, p->display.rect);
        if (pause && !p->paused) {
            p->vx = p->vy = 0;
            p->tiltVx = p->tiltVy = 0;
        }
        // Back from a pause: draw the effect as it is now.
        if (!pause && p->paused && g_effect != fx::Kind::None)
            p->dirty = true;
        p->paused = pause;
    }
}

void Normalized(const RECT& rect, POINT cursor, double& x, double& y) {
    x = std::clamp(
        2.0 * (cursor.x - rect.left) / (rect.right - rect.left) - 1.0, -1.0,
        1.0);
    y = std::clamp(2.0 * (cursor.y - rect.top) / (rect.bottom - rect.top) - 1.0,
                   -1.0, 1.0);
}
void AcceptInput(Motion& m, const Options& o, double nx, double ny) {
    double dx = nx - m.acceptedX, dy = ny - m.acceptedY;
    double distance = std::hypot(dx, dy);
    if (distance > o.threshold) {
        double fraction = 1.0 - o.threshold / distance;
        m.acceptedX += dx * fraction;
        m.acceptedY += dy * fraction;
    }
}
void SpringAxis(double& position,
                double& velocity,
                double target,
                double omega,
                double dt,
                double limit) {
    // Exact solution of the critically damped spring for a constant target.
    double offset = position - target;
    double c = velocity + omega * offset;
    double decay = std::exp(-omega * dt);
    position = target + (offset + c * dt) * decay;
    velocity = (velocity - omega * c * dt) * decay;
    if (position < -limit || position > limit) {
        position = std::clamp(position, -limit, limit);
        velocity = 0;
    }
    if (std::abs(position - target) < 0.001 && std::abs(velocity) < 0.005) {
        position = target;
        velocity = 0;
    }
}
bool Advance(Motion& m, const Options& o, double elapsed) {
    double sign = o.opposite ? 1.0 : -1.0;
    double omega = 4.744 / (o.response / 1000.0);
    // Avoid a jump after a long stall or suspend; normal frame-rate changes
    // remain time-based.
    double dt = std::clamp(elapsed, 0.0, 50.0) / 1000.0;
    SpringAxis(m.x, m.vx, sign * m.acceptedX * o.x, omega, dt, o.x);
    SpringAxis(m.y, m.vy, sign * m.acceptedY * o.y, omega, dt, o.y);
    bool perspective = UsesPerspective(o);
    if (perspective) {
        // Normalized axes also allow perspective with zero travel.
        SpringAxis(m.tiltX, m.tiltVx, sign * m.acceptedX, omega, dt, 1);
        SpringAxis(m.tiltY, m.tiltVy, sign * m.acceptedY, omega, dt, 1);
    }
    int x = std::clamp(o.x + int(std::lround(m.x)), 0, 2 * o.x);
    int y = std::clamp(o.y + int(std::lround(m.y)), 0, 2 * o.y);
    bool changed = g_smoothRendering
                       ? std::abs(m.x - m.submittedX) >= 0.005 ||
                             std::abs(m.y - m.submittedY) >= 0.005
                       : x != m.cropX || y != m.cropY;
    changed = changed ||
              (perspective && (std::abs(m.tiltX - m.submittedTiltX) >= 0.00001 ||
                               std::abs(m.tiltY - m.submittedTiltY) >= 0.00001));
    m.cropX = x;
    m.cropY = y;
    if (changed) {
        m.submittedX = m.x;
        m.submittedY = m.y;
        m.submittedTiltX = m.tiltX;
        m.submittedTiltY = m.tiltY;
    }
    return changed;
}
bool StillMoving(const Motion& m, const Options& o) {
    return std::abs(m.vx) > 0.005 || std::abs(m.vy) > 0.005 ||
           (UsesPerspective(o) &&
            (std::abs(m.tiltVx) > 0.005 || std::abs(m.tiltVy) > 0.005));
}
bool ShouldAnimate(const Pane& pane, const Display& active) {
    return !pane.paused && (!g_independent || pane.display.name == active.name);
}

enum class Activity { Moving, Idle, Dormant };
Activity Tick() {
    double now = ClockMs();
    double elapsed = now - g_lastTick;
    g_lastTick = now;
    POINT cursor{};
    bool haveCursor = GetCursorPos(&cursor) != FALSE;  // Fails on the secure
                                                       // desktop.
    // Use all displays, including ones where the animation is disabled.
    const Display* active = nullptr;
    if (haveCursor)
        for (const auto& d : g_layout)
            if (PtInRect(&d.rect, cursor)) {
                active = &d;
                break;
            }
    double nx = 0, ny = 0;
    // One canvas measures the cursor against all monitors together, so a
    // pointer anywhere on the desktop gives every monitor the same offset.
    if (active)
        Normalized(g_canvas ? g_canvasRect : active->rect, cursor, nx, ny);
    bool moving = false, animatable = false, canvasChanged = false;
    // With every monitor paused (fullscreen apps), nothing is drawn, so
    // neither the effect nor the shared canvas moves.
    bool live = false;
    for (const auto& p : *g_panes)
        if (p->pixels && p->window && !p->paused) {
            live = true;
            break;
        }
    // The mouse effect: one surface over every monitor, stepped here and
    // drawn by each pane while it shows.
    if (g_effect != fx::Kind::None && !IsRectEmpty(&g_canvasRect)) {
        g_fx.Configure(g_effect, g_canvasRect, g_effectStrength);
        if (live) {
            // A pointer over a paused monitor doesn't stir it.
            bool pointerLive = haveCursor;
            if (active)
                for (const auto& p : *g_panes)
                    if (p->paused && p->display.name == active->name) {
                        pointerLive = false;
                        break;
                    }
            bool was = g_fx.Active();
            bool effectActive =
                g_fx.Step(cursor.x, cursor.y, pointerLive, elapsed / 1000.0);
            // Redraw when it moved on (60 steps a second) or just settled.
            if (g_fx.Advanced() || (was && !effectActive))
                for (auto& p : *g_panes)
                    if (p->pixels && p->window && !p->paused)
                        p->dirty = true;
            moving = moving || effectActive;
        } else {
            // Paused: drop the pointer, so its next move doesn't stir a line
            // from where it was.
            g_fx.Step(0, 0, false, 0);
        }
    }
    if (g_canvas && haveCursor && live) {
        if (active)
            AcceptInput(g_canvasMotion, g_canvasOptions, nx, ny);
        canvasChanged = Advance(g_canvasMotion, g_canvasOptions, elapsed);
        moving = moving || canvasChanged ||
                 StillMoving(g_canvasMotion, g_canvasOptions);
    }
    for (auto& p : *g_panes) {
        if (!p->pixels || !p->window)
            continue;
        if (!p->paused && haveCursor) {
            animatable = true;
            if (g_canvas) {
                // Every monitor takes the shared state, including one whose
                // image just loaded or that was paused.
                const Motion& c = g_canvasMotion;
                bool behind = p->submittedX != c.submittedX ||
                              p->submittedY != c.submittedY ||
                              p->submittedTiltX != c.submittedTiltX ||
                              p->submittedTiltY != c.submittedTiltY ||
                              p->cropX != c.cropX || p->cropY != c.cropY;
                static_cast<Motion&>(*p) = c;
                if (canvasChanged || behind)
                    p->dirty = true;
            } else {
                if (active && ShouldAnimate(*p, *active))
                    AcceptInput(*p, p->options, nx, ny);
                if (Advance(*p, p->options, elapsed)) {
                    moving = true;
                    p->dirty = true;
                }
                moving = moving || StillMoving(*p, p->options);
            }
        }
        // New images, retries and device recovery also go through here.
        if (p->dirty && now >= p->retryRender)
            Render(*p);
    }
    return moving       ? Activity::Moving
           : animatable ? Activity::Idle
                        : Activity::Dormant;
}

// ---------------------------------------------------------------------------
// Windows and layout.

LRESULT CALLBACK WindowProc(HWND window, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCCREATE) {
        auto create = reinterpret_cast<CREATESTRUCTW*>(lp);
        SetWindowLongPtrW(window, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(create->lpCreateParams));
    }
    auto pane =
        reinterpret_cast<Pane*>(GetWindowLongPtrW(window, GWLP_USERDATA));
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_PAINT: {
            // Content is presented through DirectComposition.
            PAINTSTRUCT paint{};
            BeginPaint(window, &paint);
            EndPaint(window, &paint);
            return 0;
        }
        case WM_TIMER:
            // Timers belong only to the hidden controller, which survives
            // monitor rebuilds.
            if (window == g_controller && !g_rebuilding && wp == 2)
                UpdatePause();
            return 0;
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            g_rebuild = true;
            return 0;
        case WM_NCDESTROY:
            if (pane) {
                pane->window = nullptr;
                pane->shown = false;
                if (!g_rebuilding)
                    g_rebuild = true;
            }
            SetWindowLongPtrW(window, GWLP_USERDATA, 0);
            break;
    }
    return DefWindowProcW(window, msg, wp, lp);
}

void CreateWallpaperInterface() {
    if (g_wallpaper) {
        g_wallpaper->Release();
        g_wallpaper = nullptr;
    }
    if (FAILED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(&g_wallpaper))))
        g_wallpaper = nullptr;
    if (!g_wallpaper)
        Wh_Log(L"IDesktopWallpaper unavailable; using the common wallpaper");
}

// Windows' wallpaper position, or `fallback` if Explorer can't be asked.
bool WallpaperSpans(bool fallback) {
    DESKTOP_WALLPAPER_POSITION position{};
    if (!g_wallpaper || FAILED(g_wallpaper->GetPosition(&position)))
        return fallback;
    return static_cast<int>(position) == kWallpaperSpan;
}
bool WantsCanvas(bool span) {
    return g_layoutMode == Layout::Canvas ||
           (g_layoutMode == Layout::Auto && span);
}

void Rebuild(const std::vector<Display>& layout,
             HWND parent,
             HWND icons,
             bool span) {
    g_rebuilding = true;
    g_rebuild = false;
    g_retryWindows = false;
    g_panes->clear();
    // After an Explorer restart, reconnect to the new shell.
    if (parent != g_parent && parent) {
        CreateWallpaperInterface();
        span = WallpaperSpans(span);
    }
    g_layout = layout;
    g_parent = parent;
    g_icons = icons;
    g_span = span;
    g_canvas = WantsCanvas(span);
    // The bounding box of every monitor, as Windows uses for Span.
    g_canvasRect = {};
    for (size_t i = 0; i < layout.size(); ++i) {
        if (i == 0)
            g_canvasRect = layout[i].rect;
        else
            UnionRect(&g_canvasRect, &g_canvasRect, &layout[i].rect);
    }
    // One canvas moves as one surface: one set of motion values, and the
    // perspective tilts the whole canvas about its center.
    g_canvasOptions = g_defaults;
    g_canvasMotion = Motion{};
    g_canvasMotion.cropX = g_canvasOptions.x;
    g_canvasMotion.cropY = g_canvasOptions.y;
    // A new layout or new settings deserve a fresh attempt at the GPU path.
    g_deviceRetryAt = 0;
    g_deviceFailures = 0;
    g_deviceLosses = 0;
    g_fps = g_requestedFps ? g_requestedFps : 60;
    if (!g_requestedFps) {
        for (const auto& d : layout) {
            DEVMODEW mode{};
            mode.dmSize = sizeof(mode);
            if (EnumDisplaySettingsW(d.name.c_str(), ENUM_CURRENT_SETTINGS,
                                     &mode))
                g_fps = std::max(
                    g_fps, std::clamp(static_cast<int>(mode.dmDisplayFrequency),
                                      30, 240));
        }
    }
    if (g_parent) {
        Wh_Log(L"Desktop layout: %s",
               g_icons ? L"layered (Progman)" : L"classic (WorkerW)");
        Wh_Log(L"Monitors: %s, wallpaper %s, bounds=(%ld,%ld,%ld,%ld)",
               g_canvas ? L"one canvas" : L"separate",
               g_span ? L"spanned" : L"per monitor", g_canvasRect.left,
               g_canvasRect.top, g_canvasRect.right, g_canvasRect.bottom);
        // Settings per monitor first: a spanned image needs the largest
        // travel to size the shared canvas.
        std::vector<std::pair<const Display*, Options>> planned;
        int marginX = 0, marginY = 0;
        for (const auto& d : layout) {
            Wh_Log(
                L"Monitor %s, rect=(%ld,%ld,%ld,%ld), id=%s, hdr=%d, "
                L"sdrWhite=%lu nits",
                d.name.c_str(), d.rect.left, d.rect.top, d.rect.right,
                d.rect.bottom, d.id.c_str(), d.hdr ? 1 : 0,
                static_cast<unsigned long>(d.sdrWhiteLevel * 80 / 1000));
            Options options = OptionsFor(d);
            if (!options.enabled)
                continue;
            if (g_canvas) {
                std::wstring image = std::move(options.image);
                options = g_canvasOptions;
                options.image = std::move(image);
            }
            if (g_span && options.image.empty()) {
                marginX = std::max(marginX, options.x);
                marginY = std::max(marginY, options.y);
            }
            planned.emplace_back(&d, std::move(options));
        }
        // The spanned image fills the bounding box plus the travel margin,
        // centered, like Windows' Span with room to move.
        const int canvasWidth =
            g_canvasRect.right - g_canvasRect.left + 2 * marginX;
        const int canvasHeight =
            g_canvasRect.bottom - g_canvasRect.top + 2 * marginY;
        // One canvas tilts as one surface, with one zoom that covers it all.
        const double canvasZoom =
            g_canvas ? PerspectiveZoom(g_canvasOptions,
                                       g_canvasRect.right - g_canvasRect.left,
                                       g_canvasRect.bottom - g_canvasRect.top)
                     : 1;
        for (auto& [display, options] : planned) {
            if (WaitForSingleObject(g_stop, 0) != WAIT_TIMEOUT)
                break;
            const Display& d = *display;
            auto p = std::make_unique<Pane>();
            p->display = d;
            p->options = options;
            p->width = d.rect.right - d.rect.left;
            p->height = d.rect.bottom - d.rect.top;
            if (p->width <= 0 || p->height <= 0)
                continue;
            p->spanned = g_span && options.image.empty();
            // A monitor with its own picture has no shared image to line up
            // with: it tilts about its own center (with the shared tilt).
            const bool shared = g_canvas && p->spanned;
            PlacePerspective(*p, shared ? &g_canvasRect : nullptr,
                             shared ? canvasZoom
                                    : PerspectiveZoom(options, p->width, p->height));
            int atX = d.rect.left - g_canvasRect.left + marginX - options.x;
            int atY = d.rect.top - g_canvasRect.top + marginY - options.y;
            if (p->spanned) {
                // No padding past the spanned image: auto zoom keeps the
                // view inside it.
                p->padLeft = std::min(p->padLeft, std::max(0, atX));
                p->padTop = std::min(p->padTop, std::max(0, atY));
                p->padRight = std::min(
                    p->padRight, std::max(0, canvasWidth - atX - p->width - 2 * options.x));
                p->padBottom = std::min(
                    p->padBottom,
                    std::max(0, canvasHeight - atY - p->height - 2 * options.y));
            }
            p->cacheWidth = p->padLeft + p->width + 2 * options.x + p->padRight;
            p->cacheHeight = p->padTop + p->height + 2 * options.y + p->padBottom;
            p->cropX = options.x;
            p->cropY = options.y;
            if (p->spanned) {
                // Where this pane's cache (monitor, its travel and any
                // perspective padding) starts on the canvas.
                p->canvasWidth = canvasWidth;
                p->canvasHeight = canvasHeight;
                p->canvasX = atX - p->padLeft;
                p->canvasY = atY - p->padTop;
            }
            // The pane is a child of Explorer's wallpaper host, created by
            // this process. It has no redirection surface: content comes only
            // from DirectComposition. WS_EX_NOPARENTNOTIFY avoids synchronous
            // notifications to Explorer when panes are created or destroyed.
            p->window = CreateWindowExW(
                WS_EX_NOREDIRECTIONBITMAP | WS_EX_NOACTIVATE |
                    WS_EX_TOOLWINDOW | WS_EX_NOPARENTNOTIFY | WS_EX_TRANSPARENT,
                kClass, L"", WS_CHILD | WS_CLIPSIBLINGS, 0, 0, 0, 0, g_parent,
                nullptr, GetModuleHandleW(nullptr), p.get());
            if (!p->window) {
                Wh_Log(L"Window setup failed for %s, error=%lu", d.name.c_str(),
                       GetLastError());
                g_retryWindows = true;
                continue;
            }
            Position(*p, 0);  // Shown after the first successful frame.
            Pane* pane = p.get();
            g_panes->push_back(std::move(p));
            RefreshImage(*pane);
        }
    } else {
        Wh_Log(L"Waiting for a supported desktop layout");
    }
    g_lastTick = ClockMs();
    g_rebuilding = false;
    UpdatePause();
}
void Maintenance() {
    auto layout = Displays();
    HWND icons = nullptr;
    HWND parent = FindWallpaperHost(icons);
    if (!parent) {
        HWND progman = FindWindowW(L"Progman", nullptr);
        DWORD owner = 0;
        if (progman)
            GetWindowThreadProcessId(progman, &owner);
        if (progman && owner && owner == ShellProcessId()) {
            // Ask Explorer to create the WorkerW wallpaper layer.
            DWORD_PTR result = 0;
            SendMessageTimeoutW(progman, 0x052C, 0xD, 1, SMTO_ABORTIFHUNG, 1000,
                                &result);
            parent = FindWallpaperHost(icons);
        }
    }
    // Switching Windows' wallpaper to or from Span keeps the same file, so
    // it is watched separately.
    bool span = WallpaperSpans(g_span);
    if (g_rebuild || g_retryWindows || parent != g_parent || icons != g_icons ||
        !SameLayout(layout, g_layout) || span != g_span) {
        Rebuild(layout, parent, icons, span);
        return;
    }
    g_layout = layout;
    for (auto& p : *g_panes) {
        // Follow Windows' SDR brightness slider without a rebuild.
        for (const auto& d : layout) {
            if (d.name != p->display.name ||
                d.sdrWhiteLevel == p->display.sdrWhiteLevel)
                continue;
            p->display.sdrWhiteLevel = d.sdrWhiteLevel;
            if (FAILED(ApplyWhiteLevel(*p)))
                p->FreeRenderer();
            p->dirty = true;
        }
        RefreshImage(*p);
        if (p->window && p->shown && g_icons && !LayerOrderValid(*p))
            Position(*p, 0);
    }
}

bool ArmFrameTimer(HANDLE timer, double deadline) {
    LARGE_INTEGER due;
    due.QuadPart =
        -static_cast<LONGLONG>(std::max(1.0, (deadline - ClockMs()) * 10000.0));
    return SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE) != FALSE;
}

DWORD WINAPI RenderThread(void*) {
    HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    using SetDpiProc = HANDLE(WINAPI*)(HANDLE);
    auto setDpi =
        reinterpret_cast<SetDpiProc>(reinterpret_cast<void*>(GetProcAddress(
            GetModuleHandleW(L"user32.dll"), "SetThreadDpiAwarenessContext")));
    // DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2: physical coordinates.
    HANDLE dpi = setDpi ? setDpi(reinterpret_cast<HANDLE>(-4)) : nullptr;
    ULONG_PTR token = 0;
    Gdiplus::GdiplusStartupInput input;
    HINSTANCE instance = GetModuleHandleW(nullptr);
    bool registered = false;
    HANDLE frameTimer = nullptr;
    g_panes.emplace();
    g_parent = g_icons = nullptr;
    g_rebuild = true;
    g_nextMaintenance = 0;
    g_deviceRetryAt = 0;
    g_deviceFailures = g_deviceLosses = 0;
    InitializeCriticalSection(&g_loadLock);
    g_loadLockReady = true;
    g_loaderStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_loadWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_loadDone = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_loaderStop && g_loadWake && g_loadDone &&
        Gdiplus::GdiplusStartup(&token, &input, nullptr) == Gdiplus::Ok) {
        g_loaderThread =
            CreateThread(nullptr, 0, LoaderThread, nullptr, 0, nullptr);
        if (!g_loaderThread)
            Wh_Log(L"Loader thread unavailable; images load synchronously");
        if (FAILED(
                D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &g_d2d)))
            Wh_Log(L"Direct2D initialization failed; the mod stays idle");
        if (SUCCEEDED(com))
            CreateWallpaperInterface();
        ReadSettings();
        WNDCLASSW wc{};
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = instance;
        wc.lpszClassName = kClass;
        registered = RegisterClassW(&wc) != 0;
        // Hidden top-level window receives display broadcasts; never shown.
        if (registered)
            g_controller = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
                                           kClass, L"", WS_POPUP, 0, 0, 0, 0,
                                           nullptr, nullptr, instance, nullptr);
        // High-resolution one-shot timer; no process-wide timer resolution
        // changes. 0x2 is CREATE_WAITABLE_TIMER_HIGH_RESOLUTION.
        frameTimer = CreateWaitableTimerExW(nullptr, nullptr, 0x00000002,
                                            TIMER_ALL_ACCESS);
        if (!frameTimer)
            frameTimer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
        double nextFrame = ClockMs();
        if (g_controller && frameTimer &&
            ArmFrameTimer(frameTimer, nextFrame) &&
            SetTimer(g_controller, 2, 250, nullptr)) {
            HANDLE events[]{g_stop, g_settingsEvent, frameTimer, g_loadDone};
            constexpr DWORD kEventCount = ARRAYSIZE(events);
            bool running = true;
            while (running && WaitForSingleObject(g_stop, 0) == WAIT_TIMEOUT) {
                if (g_rebuild || GetTickCount64() >= g_nextMaintenance) {
                    Maintenance();
                    g_nextMaintenance = GetTickCount64() + 2000;
                }
                DWORD wait = MsgWaitForMultipleObjectsEx(
                    kEventCount, events, 250, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
                if (wait == WAIT_OBJECT_0 || wait == WAIT_FAILED)
                    break;
                if (wait == WAIT_OBJECT_0 + 1) {
                    ReadSettings();
                    g_rebuild = true;
                }
                if (wait == WAIT_OBJECT_0 + 2) {
                    Activity activity = Tick();
                    int fps = activity == Activity::Moving ? g_fps
                              : activity == Activity::Idle ? std::min(g_fps, 30)
                                                           : 10;
                    nextFrame =
                        std::max(nextFrame + 1000.0 / fps, ClockMs() + 0.1);
                    if (!ArmFrameTimer(frameTimer, nextFrame))
                        break;
                }
                if (wait == WAIT_OBJECT_0 + 3)
                    ProcessLoadResults();
                MSG msg{};
                // A bounded batch leaves room for shutdown and maintenance
                // under load.
                for (int i = 0;
                     i < 256 && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE);
                     ++i) {
                    if (msg.message == WM_QUIT) {
                        running = false;
                        break;
                    }
                    TranslateMessage(&msg);
                    DispatchMessageW(&msg);
                }
            }
        } else {
            Wh_Log(L"Controller/timer creation failed, error=%lu",
                   GetLastError());
        }
        g_rebuilding = true;
        StopLoader();
        if (frameTimer) {
            CancelWaitableTimer(frameTimer);
            CloseHandle(frameTimer);
        }
        // Destroys the pane windows and their GPU resources on this thread.
        g_panes.reset();
        g_layout.clear();
        g_rules.clear();
        if (g_controller)
            DestroyWindow(g_controller);
        g_controller = nullptr;
        if (registered)
            UnregisterClassW(kClass, instance);
        if (g_wallpaper) {
            g_wallpaper->Release();
            g_wallpaper = nullptr;
        }
        ReleaseDevice();
        if (g_d2d) {
            g_d2d->Release();
            g_d2d = nullptr;
        }
        Gdiplus::GdiplusShutdown(token);
        g_rebuilding = false;
    } else {
        Wh_Log(L"Initialization failed, error=%lu", GetLastError());
    }
    StopLoader();
    g_panes.reset();
    for (HANDLE* event : {&g_loaderStop, &g_loadWake, &g_loadDone}) {
        if (*event)
            CloseHandle(*event);
        *event = nullptr;
    }
    g_loadLockReady = false;
    DeleteCriticalSection(&g_loadLock);
    if (dpi && setDpi)
        setDpi(dpi);
    if (SUCCEEDED(com))
        CoUninitialize();
    return 0;
}

// ---------------------------------------------------------------------------
// Tool mod callbacks. The mod runs in a dedicated windhawk.exe process, so a
// failure in the renderer cannot affect Explorer.

BOOL WhTool_ModInit() {
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_settingsEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_stop && g_settingsEvent)
        g_thread = CreateThread(nullptr, 0, RenderThread, nullptr, 0, nullptr);
    if (g_thread)
        return TRUE;
    if (g_stop)
        CloseHandle(g_stop);
    if (g_settingsEvent)
        CloseHandle(g_settingsEvent);
    g_stop = g_settingsEvent = nullptr;
    return FALSE;
}
void WhTool_ModSettingsChanged() {
    if (g_settingsEvent)
        SetEvent(g_settingsEvent);
}
void WhTool_ModUninit() {
    if (g_thread) {
        SetEvent(g_stop);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_stop)
        CloseHandle(g_stop);
    if (g_settingsEvent)
        CloseHandle(g_settingsEvent);
    g_stop = g_settingsEvent = nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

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

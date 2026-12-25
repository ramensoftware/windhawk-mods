// ==WindhawkMod==
// @id              parallax-wallpaper-multi-monitor
// @name            Parallax Wallpaper Multi-Monitor + Effects
// @description     Mouse-reactive parallax wallpaper with water, smoke and fire effects under the pointer; knows where each monitor sits, so a spanned wallpaper lines up and every screen moves as one
// @version         1.5.1
// @author          akilluminati47
// @github          https://github.com/akilluminati47
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -lgdi32 -lgdiplus -lole32 -loleaut32 -luuid -ldwmapi -ld2d1 -ld3d11 -ldxgi -ldcomp -lshell32 -lmfplat -lmfreadwrite -lmfuuid
// ==/WindhawkMod==

// clang-format off
// ==WindhawkModReadme==
/*
# Parallax Wallpaper Multi-Monitor + Effects

Moves the wallpaper with the mouse, using where Windows places each monitor,
and can add a mouse effect: **water ripples**, **smoke** or **fire** that
follow the pointer across every monitor as one surface. They settle and stop
drawing when the mouse rests. Effect quality trades detail for speed: low is
lighter on the CPU, high draws finer ripples, smoke and flames, and very high
finer still, for large sharp screens. Smoke and fire can take your own
colors: a palette of hex or rgb() colors (fire burns from the first to the
last).

![Water ripples, smoke and fire](https://raw.githubusercontent.com/akilluminati47/windhawk-mods/parallax-wallpaper-multi-monitor-assets/parallax-effects.gif)

## Wallpaper

Set up the same way as Lock Screen All Monitors:

- **Windows desktop wallpaper**: your wallpaper, cut across the monitors the
  way Windows shows it when it's set to Span, so it lines up at the edges.
- **One media across all monitors**: one image or video, cut the same way.
- **One media per monitor**: each monitor's own. Monitors without media
  use the Windows wallpaper.

## Monitors

Per-monitor media and per-monitor motion come with Display 1, Display 2
and Display 3 filled in: Display 1 is the main monitor, then the others
from left to right. Add entries for more. Text in brackets after the
number is a note for you, such as "Display 2 (HP M27h, HDMI 1)"; the
mod's log lists every monitor that way, with the port it's plugged into.

A monitor can also be named by its model ("AW2725DM", with or without its
maker), "main", or the device name or hardware path from the log, which
finds it wherever it sits. An empty name or one of your own takes the
next monitor without an entry.

Media is an image or a video (mp4, m4v, mov, wmv, mkv, webm, avi). A video
fills like an image, loops without sound, and moves, tilts and takes the mouse
effect the same way. A video across all monitors plays once, so every monitor
shows the same frame. It pauses while a fullscreen app covers its monitor and
while the PC is locked.

With Lock Screen All Monitors, signing in fades from the lock media to this
wallpaper once it's drawn on every monitor.

## Monitor layout

- **Auto**: one canvas when the wallpaper spans (one media across all
  monitors, or the Windows wallpaper set to Span).
- **One canvas**: always.
- **Separate**: each monitor on its own (see Independent monitors).

With one canvas the mouse anywhere on the desktop moves every monitor by the
same amount, and perspective tilts the whole canvas as one panel, so the edges
stay lined up. Per-monitor motion can still turn a monitor off or change how
it moves.

Turn off the original Parallax Wallpaper mod before using this one. Turn off
Live Video Wallpaper too: it draws behind this mod's wallpaper, so its video
would play hidden. Here a video is media for the parallax (it moves, tilts and
takes the mouse effects); for a video wallpaper that stays still, with Live
Video Wallpaper's own features such as sound and hotkeys, use that mod
instead of this one.

Based on [Parallax Wallpaper](https://windhawk.net/mods/parallax-wallpaper) by
HaVeN80 (MIT). Presets, dead zone, perspective, HDR and per-monitor motion
work as they do there.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- wallpaper: windows
  $name: Wallpaper
  $options:
  - windows: Windows desktop wallpaper
  - span: One media across all monitors
  - each: One media per monitor
- spanImage: ""
  $name: Media across all monitors
  $description: Full path to an image or a video
- images:
  - - monitor: Display 1
      $name: Monitor
    - image: ""
      $name: Media
      $description: Full path to an image or a video
  - - monitor: Display 2
      $name: Monitor
    - image: ""
      $name: Media
      $description: Full path to an image or a video
  - - monitor: Display 3
      $name: Monitor
    - image: ""
      $name: Media
      $description: Full path to an image or a video
  $name: Per-monitor media
  $description: For "One media per monitor". Display 1 is the main monitor, then left to right; text in brackets is a note. Monitors without media use the Windows wallpaper
- motion: elegance
  $name: Mouse motion
  $description: "Elegance: subtle and restrained. Silk: soft and floating. Depth: noticeable and composed. Cinema: broad and slow"
  $options:
  - off: Off
  - elegance: Elegance
  - silk: Silk
  - depth: Depth
  - cinema: Cinema
- mouseEffect: off
  $name: Mouse effect
  $description: Water, smoke or fire under the pointer, on every monitor
  $options:
  - off: Off
  - ripple: Water ripples
  - smoke: Smoke
  - fire: Fire
- effectStrength: 50
  $name: Effect strength (%)
  $description: 10 to 100
- effectQuality: default
  $name: Effect quality
  $description: "Low: lighter on the CPU. High: finer ripples, smoke and flames, at two to four times the work. Very high: water three times as fine as default, smoke and fire color twice as fine as high (for large sharp screens)"
  $options:
  - low: Low (faster)
  - default: Default
  - high: High
  - veryhigh: Very high (finest detail)
- effectColors: [""]
  $name: Smoke and fire colors
  $description: "Your own palette, one color per entry (or several in one): #RRGGBB, #RGB or rgb(r, g, b). Fire burns from the first color (its edges) to the last (its core); one color burns from a deeper shade of it to a pale one. Smoke drifts from each color to the next. Empty: the built-in colors (rainbow smoke, orange fire)"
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
  - auto: Auto - one canvas when the wallpaper spans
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
  $description: Recommended. When off, the media moves in whole-pixel steps, and perspective and HDR color management are disabled.
- hdrColorManagement: true
  $name: HDR color management
  $description: On monitors with Windows HDR turned on, renders through a native scRGB pipeline that follows Windows' SDR content brightness. No effect on other monitors or if Subpixel motion is off.
- pauseFullscreen: true
  $name: Pause for fullscreen applications
  $description: Pauses monitors completely covered by the foreground application.
- monitors:
  - - monitor: Display 1
      $name: Monitor
    - enabled: true
      $name: Enable the effect on this monitor
    - preset: inherit
      $name: Mouse motion
      $options:
      - inherit: Use global settings
      - off: Off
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
  - - monitor: Display 2
      $name: Monitor
    - enabled: true
      $name: Enable the effect on this monitor
    - preset: inherit
      $name: Mouse motion
      $options:
      - inherit: Use global settings
      - off: Off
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
  - - monitor: Display 3
      $name: Monitor
    - enabled: true
      $name: Enable the effect on this monitor
    - preset: inherit
      $name: Mouse motion
      $options:
      - inherit: Use global settings
      - off: Off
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
  $name: Per-monitor motion
  $description: Display 1 is the main monitor, then left to right; text in brackets is a note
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
#include <d3d10.h>
#include <d3d11.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <dxgi1_6.h>
#include <gdiplus.h>
#include <mfapi.h>
#include <mferror.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <objbase.h>
#include <objidl.h>
#include <shellapi.h>
#include <shobjidl.h>
#include <windows.h>
#include <windhawk_utils.h>
#include <algorithm>
#include <atomic>
#include <bit>
#if defined(__x86_64__) || defined(__i386__)
#include <xmmintrin.h>  // The engine's DenormalsOff.
#endif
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
// Video media: Media Foundation (started with the render thread) decodes on
// the same device, through this manager.
bool g_mf = false;
IMFDXGIDeviceManager* g_videoManager = nullptr;
UINT g_videoToken = 0;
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
// Where the media comes from, set up as in Lock Screen All Monitors: the
// Windows wallpaper, one media across all monitors, or one per monitor
// (monitor selector, path; monitors without one use the Windows wallpaper).
enum class Wallpaper { Windows, Span, Each };
Wallpaper g_wallpaperMode = Wallpaper::Windows;
std::wstring g_spanMedia;
std::vector<std::pair<std::wstring, std::wstring>> g_media;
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
    // The screens showing it, as "maker model" pairs ("Dell", "AW2725DM");
    // more than one when Windows duplicates the display.
    std::vector<std::pair<std::wstring, std::wstring>> screens;
    // The port each screen is plugged into ("HDMI", "DisplayPort 2").
    std::vector<std::wstring> ports;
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
// (fixed 60 steps a second, nothing at all once it has settled; water only
// where it moves); each monitor samples its part (once a step, however fast
// it draws) into two small bitmaps that Direct2D scales up on the GPU:
//   water: a displacement map (refraction) and highlights,
//   smoke: colored density, drawn over the wallpaper,
//   fire:  heat mapped to flame colors, drawn over the wallpaper.
// Smoke and fire at very high quality carry their color (or heat) on a grid
// twice as fine as the air that moves it: fine filaments for little more
// work (the pressure solve, most of the work, stays on the coarser grid).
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

// Grid detail: low uses bigger cells (faster), high smaller ones (finer),
// very high finer still (water's cells a third of default's; smoke and fire
// color at twice high's detail).
enum class Quality { Low, Default, High, VeryHigh };

inline Quality QualityFromName(const std::wstring& name) {
    if (name == L"low")
        return Quality::Low;
    if (name == L"high")
        return Quality::High;
    if (name == L"veryhigh")
        return Quality::VeryHigh;
    return Quality::Default;
}

// Colors as settings give them: #RRGGBB or #RGB (the # optional) or
// rgb(r, g, b), any number of them in one text, apart by spaces, commas or
// semicolons. Appends 0xRRGGBB for each; false when any part didn't read
// (the rest still count).
inline bool ParseColors(const std::wstring& text, std::vector<uint32_t>& out) {
    auto hex = [](wchar_t c) {
        return c >= L'0' && c <= L'9'   ? c - L'0'
               : c >= L'a' && c <= L'f' ? c - L'a' + 10
               : c >= L'A' && c <= L'F' ? c - L'A' + 10
                                        : -1;
    };
    auto gap = [](wchar_t c) { return c == L' ' || c == L',' || c == L';' || c == L'\t'; };
    bool ok = true;
    size_t i = 0, n = text.size();
    while (i < n) {
        if (gap(text[i])) {
            ++i;
            continue;
        }
        if (n - i >= 3 && _wcsnicmp(text.c_str() + i, L"rgb", 3) == 0) {
            size_t open = text.find(L'(', i), close = text.find(L')', i);
            if (open == std::wstring::npos || close == std::wstring::npos || close < open) {
                ok = false;
                break;
            }
            int v[3] = {}, count = 0;
            for (size_t j = open + 1; j < close && count < 3;) {
                if (text[j] < L'0' || text[j] > L'9') {
                    ++j;
                    continue;
                }
                int x = 0;
                for (; j < close && text[j] >= L'0' && text[j] <= L'9'; ++j)
                    x = std::min(255, x * 10 + (text[j] - L'0'));
                v[count++] = x;
            }
            if (count == 3)
                out.push_back(uint32_t(v[0] << 16 | v[1] << 8 | v[2]));
            else
                ok = false;
            i = close + 1;
            continue;
        }
        if (text[i] == L'#')
            ++i;
        else if (n - i >= 2 && text[i] == L'0' && (text[i + 1] == L'x' || text[i + 1] == L'X'))
            i += 2;
        size_t start = i;
        while (i < n && hex(text[i]) >= 0)
            ++i;
        uint32_t c = 0;
        for (size_t j = start; j < i; ++j)
            c = c << 4 | uint32_t(hex(text[j]));
        if (i - start == 6 && (i == n || gap(text[i]))) {
            out.push_back(c);
        } else if (i - start == 3 && (i == n || gap(text[i]))) {
            uint32_t r = c >> 8 & 15, g = c >> 4 & 15, b = c & 15;
            out.push_back((r * 17) << 16 | (g * 17) << 8 | b * 17);
        } else {
            ok = false;
            while (i < n && !gap(text[i]))  // Skips what didn't read.
                ++i;
        }
    }
    return ok;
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

// While a step runs, the CPU takes denormal floats as zero (see
// Sim::Flush): the thread's own setting, put back after. x86 and x64 only
// (MXCSR); ARM64 takes denormals at full speed, and Flush keeps the fields
// out of their range anyway.
class DenormalsOff {
   public:
#if defined(__x86_64__) || defined(__i386__)
    DenormalsOff() : old_(_mm_getcsr()) { _mm_setcsr(old_ | 0x8040); }
    ~DenormalsOff() { _mm_setcsr(old_); }
#else
    DenormalsOff() {}
#endif
    DenormalsOff(const DenormalsOff&) = delete;
    DenormalsOff& operator=(const DenormalsOff&) = delete;
#if defined(__x86_64__) || defined(__i386__)

   private:
    unsigned old_;
#endif
};

class Sim {
   public:
    // canvas: the desktop box the effect covers (desktop px).
    // strength: 0..1, how strong it looks and how much the pointer stirs it.
    void Configure(Kind kind, const RECT& canvas, double strength,
                   Quality quality = Quality::Default) {
        strength = std::clamp(strength, 0.05, 1.0);
        if (kind == kind_ && EqualRect(&canvas, &canvas_) && strength == strength_ &&
            quality == quality_)
            return;
        kind_ = kind;
        canvas_ = canvas;
        strength_ = strength;
        quality_ = quality;
        double cw = std::max<LONG>(1, canvas.right - canvas.left);
        double ch = std::max<LONG>(1, canvas.bottom - canvas.top);
        // Water needs a fine grid for crisp rings; smoke and fire look soft
        // and need far fewer cells (the GPU smooths them when scaling up).
        // Quality scales the cells; water then takes as many wave steps as
        // keep its rings travelling (and fading) at the same speed in px.
        const bool water = kind == Kind::Ripple;
        grid_ = quality == Quality::Low        ? (water ? 2.0 : 1.5)
                : quality == Quality::High     ? 2.0 / 3
                : quality == Quality::VeryHigh ? (water ? 1.0 / 3 : 2.0 / 3)
                                               : 1.0;
        waveSteps_ = quality == Quality::Low        ? 1
                     : quality == Quality::High     ? 3
                     : quality == Quality::VeryHigh ? 6
                                                    : 2;
        dyeScale_ = quality == Quality::VeryHigh && !water ? 2 : 1;
        damping_ = float(std::pow(0.986, 2.0 / waveSteps_));
        cell_ = grid_ * (water ? std::max(6.0, std::sqrt(cw * ch / 62000.0))
                               : std::max(8.0, std::sqrt(cw * ch / 46000.0)));
        w_ = int(std::ceil(cw / cell_)) + 2;
        h_ = int(std::ceil(ch / cell_)) + 2;
        // The color grid: the same interior, dyeScale_ times as fine.
        dw_ = (w_ - 3) * dyeScale_ + 3;
        dh_ = (h_ - 3) * dyeScale_ + 3;
        Allocate();
        if (water)
            BuildLightTable();
        else
            std::vector<uint32_t>().swap(lightTable_);
        active_ = false;
        advanced_ = false;
        havePointer_ = false;
        acc_ = 0;
        time_ = 0;
        ++version_;
    }

    // Smoke and fire in these colors (0xRRGGBB each; none: the built-in
    // ones). Fire burns from the first (its edges) to the last (its core),
    // one color from a deeper shade of it to a pale one; smoke drifts from
    // each to the next.
    void SetColors(const std::vector<uint32_t>& colors) {
        if (colors == colors_)
            return;
        bool hadOwn = !colors_.empty();
        colors_ = colors;
        stops_.clear();
        for (uint32_t c : colors_)
            stops_.push_back({(c >> 16 & 255) / 255.0, (c >> 8 & 255) / 255.0, (c & 255) / 255.0});
        if (stops_.size() == 1) {
            Rgb c = stops_[0], deep, pale;
            for (int i = 0; i < 3; ++i) {
                deep.v[i] = c.v[i] * 0.55;
                pale.v[i] = c.v[i] + (1 - c.v[i]) * 0.65;
            }
            stops_ = {deep, c, pale};
        }
        // Own colors keep smoke's amount apart from its color (so dark
        // smoke shows dark): its fields change, so the smoke starts over.
        if (kind_ == Kind::Smoke && hadOwn != !colors_.empty()) {
            Allocate();
            active_ = false;
        }
        ++version_;
    }

    Kind kind() const { return kind_; }
    double cell() const { return cell_; }
    bool Active() const { return active_; }
    // Whether the last Step ran a fixed step, so the picture changed (it
    // steps at 60 Hz; frames can come faster).
    bool Advanced() const { return advanced_; }
    // Changes whenever the field does: a sample stays good until it changes.
    uint64_t Version() const { return version_; }
    const RECT& canvas() const { return canvas_; }

    // Feeds the pointer (desktop px; valid false when it can't be read or
    // shouldn't stir) and moves the effect on by dt seconds. True while
    // anything shows.
    bool Step(double px, double py, bool valid, double dt) {
        DenormalsOff flush;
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
        if (kind_ == Kind::None) {
            out.cell = cell_;
            out.w = out.h = 0;
            return;
        }
        // Water on its grid; smoke and fire on their color grid.
        const bool water = kind_ == Kind::Ripple;
        const int fw = water ? w_ : dw_, fh = water ? h_ : dh_;
        const double cell = water ? cell_ : cell_ / dyeScale_;
        out.cell = cell;
        // One cell more all round, for the smooth scaling.
        int x0 = std::max(0, int(std::floor((rect.left - canvas_.left) / cell)) - 1);
        int y0 = std::max(0, int(std::floor((rect.top - canvas_.top) / cell)) - 1);
        int x1 = std::min(fw - 2, int(std::ceil((rect.right - canvas_.left) / cell)) + 1);
        int y1 = std::min(fh - 2, int(std::ceil((rect.bottom - canvas_.top) / cell)) + 1);
        out.w = std::max(1, x1 - x0 + 1);
        out.h = std::max(1, y1 - y0 + 1);
        // Field index x sits at desktop canvas.left + (x - 1) * cell; patch
        // pixel i is index x0 + 1 + i, its center half a cell into it.
        out.x = canvas_.left + x0 * cell - cell / 2;
        out.y = canvas_.top + y0 * cell - cell / 2;
        size_t n = size_t(out.w) * out.h;
        out.light.assign(n, 0);
        if (water)
            out.shift.assign(n, 0xFF808000u);  // Flat water: no shift, no light.
        else
            out.shift.clear();
        if (water) {
            // Slope of the water: refraction one way, light the other. Both
            // go out as 8-bit levels, so the slope is taken straight to its
            // levels and the light read from the table of every pair. Only
            // where the water moves (its box, grown by one for the slope);
            // the rest is flat and keeps the defaults.
            const int bx0 = boxA_.x0 - 1, bx1 = boxA_.x1 + 1;
            const int by0 = boxA_.y0 - 1, by1 = boxA_.y1 + 1;
            const float k6 = float(6.0 / grid_);
            const uint32_t* table = lightTable_.data();
            for (int j = 0; j < out.h; ++j) {
                int y = std::clamp(y0 + 1 + j, 1, h_ - 2);
                if (y < by0 || y > by1)
                    continue;
                for (int i = 0; i < out.w; ++i) {
                    int x = std::clamp(x0 + 1 + i, 1, w_ - 2);
                    if (x < bx0 || x > bx1)
                        continue;
                    size_t k = size_t(y) * w_ + x, o = size_t(j) * out.w + i;
                    uint32_t qx = Level(0.5f + (a_[k + 1] - a_[k - 1]) * k6);
                    uint32_t qy = Level(0.5f + (a_[k + w_] - a_[k - w_]) * k6);
                    out.shift[o] = 0xFF000000u | (qx << 16) | (qy << 8);
                    out.light[o] = table[qy * 256 + qx];
                }
            }
            return;
        }
        const double s = strength_;
        const bool own = !colors_.empty();
        for (int j = 0; j < out.h; ++j) {
            int y = std::clamp(y0 + 1 + j, 1, dh_ - 2);
            for (int i = 0; i < out.w; ++i) {
                int x = std::clamp(x0 + 1 + i, 1, dw_ - 2);
                size_t k = size_t(y) * dw_ + x, o = size_t(j) * out.w + i;
                if (kind_ == Kind::Smoke) {
                    double r = r_[k], g = g_[k], b = bl_[k];
                    // Built-in colors are all at full brightness, so the
                    // brightest channel is the amount; own colors carry it
                    // apart (dark smoke stays dark).
                    double d = own ? amt_[k] : std::max({r, g, b});
                    if (d < 1e-4)
                        continue;
                    double a = std::min(0.82, 1 - std::exp(-d * (1.6 + 1.6 * s)));
                    double m = own ? std::max(d, 1e-6) : std::max({r, g, b, 1e-6});
                    out.light[o] = Pack(std::min(1.0, r / m) * a, std::min(1.0, g / m) * a,
                                        std::min(1.0, b / m) * a, a);
                } else {
                    double t = r_[k] * (0.6 + 0.6 * s);
                    if (t <= 0)
                        continue;
                    double cr, cg, cb, a;
                    if (own)
                        OwnFlame(t, cr, cg, cb, a);
                    else
                        FlameColor(t, cr, cg, cb, a);
                    out.light[o] = Pack(cr * a, cg * a, cb * a, a);
                }
            }
        }
    }

   private:
    static constexpr double kStep = 1.0 / 60;

    // Cells where the water isn't flat, inclusive; empty when x0 > x1 (the
    // empty box stays empty when grown, joined or clipped).
    struct Box {
        int x0 = 1 << 20, y0 = 1 << 20, x1 = -(1 << 20), y1 = -(1 << 20);
        void Add(int x, int y) {
            x0 = std::min(x0, x);
            y0 = std::min(y0, y);
            x1 = std::max(x1, x);
            y1 = std::max(y1, y);
        }
        Box Grown(int n) const { return {x0 - n, y0 - n, x1 + n, y1 + n}; }
        Box Joined(const Box& o) const {
            return {std::min(x0, o.x0), std::min(y0, o.y0), std::max(x1, o.x1), std::max(y1, o.y1)};
        }
        Box Clipped(int lx, int ly, int hx, int hy) const {
            return {std::max(x0, lx), std::max(y0, ly), std::min(x1, hx), std::min(y1, hy)};
        }
    };

    // Fading values sink toward zero for ever and, below ~1e-38, into
    // denormal floats, which the CPU runs many times slower (a minute after
    // a stir, smoke and fire took 5-8 times as long a step). Long before
    // that, far below anything that shows, they're zero.
    static float Flush(float v) { return std::abs(v) < 1e-6f ? 0.0f : v; }

    // 0..1 to its 8-bit level, as Pack rounds it.
    static uint32_t Level(float v) { return uint32_t(std::clamp(v, 0.0f, 1.0f) * 255.0f + 0.5f); }

    // Water's light hangs only on the slope, which goes out in 8-bit levels
    // each way: all 65536 lights, worked out once for this strength (each
    // at its level's middle).
    void BuildLightTable() {
        lightTable_.resize(256 * 256);
        const double s = strength_;
        for (int qy = 0; qy < 256; ++qy)
            for (int qx = 0; qx < 256; ++qx) {
                double sx = qx / 255.0 - 0.5, sy = qy / 255.0 - 0.5;
                // A soft light from the upper left on the ripples' faces.
                double nx = -sx * 1.6, ny = -sy * 1.6, nz = 1;
                double len = std::sqrt(nx * nx + ny * ny + nz * nz);
                double lit = (nx * -0.45 + ny * -0.55 + nz * 0.70) / len;
                double spec = std::pow(std::max(0.0, lit - 0.70) / 0.30, 1.6) * (0.5 + 0.9 * s);
                double shade = std::max(0.0, 0.70 - lit) * (0.4 + 0.9 * s);
                // Highlights add light; the far sides darken a touch.
                double a = std::clamp(spec + shade, 0.0, 0.8);
                double c = a > 0 ? spec / a : 0;
                lightTable_[size_t(qy) * 256 + qx] = Pack(c * a, c * a, c * a, a);
            }
    }

    size_t At(int x, int y) const { return size_t(y) * w_ + x; }

    // Only the fields this effect uses, zeroed; the rest let go (water uses
    // two of the fifteen).
    void Allocate() {
        const size_t n = size_t(w_) * h_, dn = size_t(dw_) * dh_;
        const bool water = kind_ == Kind::Ripple, smoke = kind_ == Kind::Smoke;
        const bool air = smoke || kind_ == Kind::Fire, own = smoke && !colors_.empty();
        auto set = [](std::vector<float>& v, bool use, size_t size) {
            std::vector<float>(use ? size : 0, 0.0f).swap(v);
        };
        set(a_, water, n);
        set(b_, water, n);
        for (auto* v : {&u_, &v_, &u2_, &v2_, &p_, &div_, &curl_})
            set(*v, air, n);
        for (auto* v : {&r_, &r2_})
            set(*v, air, dn);
        for (auto* v : {&g_, &bl_, &g2_, &b2_})
            set(*v, smoke, dn);
        for (auto* v : {&amt_, &amt2_})
            set(*v, own, dn);
        // Each dye column's (and, after them, row's) place on the air grid:
        // the air point before it and how far past it.
        std::vector<int>(dyeScale_ != 1 && air ? dw_ + dh_ : 0).swap(dyeX_);
        std::vector<float>(dyeX_.size()).swap(dyeFx_);
        for (size_t i = 0; i < dyeX_.size(); ++i) {
            int at = i < size_t(dw_) ? int(i) : int(i) - dw_, size = i < size_t(dw_) ? w_ : h_;
            double place = std::clamp((at - 1) / double(dyeScale_) + 1, 0.5, size - 1.5);
            dyeX_[i] = int(place);
            dyeFx_[i] = float(place - int(place));
        }
        // Fire's wobble along each column (see StepAir).
        std::vector<double>(kind_ == Kind::Fire ? size_t(w_) * 4 : 0).swap(wobble_);
        for (int x = 0; x < w_ && kind_ == Kind::Fire; ++x) {
            double a = x * 0.45 * grid_, b = x * 0.9 * grid_;
            wobble_[x * 4 + 0] = std::sin(a);
            wobble_[x * 4 + 1] = std::cos(a);
            wobble_[x * 4 + 2] = std::sin(b);
            wobble_[x * 4 + 3] = std::cos(b);
        }
        boxA_ = boxB_ = dyeBox_ = dyeOld_ = Box{};
    }

    // A point between grid points (of a field w wide, h high): its four
    // neighbours and their weights, worked out once for all the fields read
    // there.
    struct Tap {
        size_t k;
        double fx, fy;
    };
    static Tap TapAt(double x, double y, int w, int h) {
        x = std::clamp(x, 0.5, w - 1.5);
        y = std::clamp(y, 0.5, h - 1.5);
        int x0 = int(x), y0 = int(y);
        return {size_t(y0) * w + x0, x - x0, y - y0};
    }
    static float Read(const std::vector<float>& f, const Tap& t, int w) {
        return float((f[t.k] * (1 - t.fx) + f[t.k + 1] * t.fx) * (1 - t.fy) +
                     (f[t.k + w] * (1 - t.fx) + f[t.k + w + 1] * t.fx) * t.fy);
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

    // Own colors: the built-in flame's opacity, its color from the stops
    // (edges to core).
    void OwnFlame(double t, double& r, double& g, double& b, double& a) const {
        FlameColor(t, r, g, b, a);
        double u = std::clamp(t / 1.05, 0.0, 1.0) * double(stops_.size() - 1);
        size_t i = std::min(size_t(u), stops_.size() - 2);
        double f = u - double(i);
        const Rgb &p = stops_[i], &q = stops_[i + 1];
        r = p.v[0] + (q.v[0] - p.v[0]) * f;
        g = p.v[1] + (q.v[1] - p.v[1]) * f;
        b = p.v[2] + (q.v[2] - p.v[2]) * f;
    }

    static void Hue(double h, double& r, double& g, double& b) {
        h = (h - std::floor(h)) * 6;
        double x = 1 - std::abs(std::fmod(h, 2.0) - 1);
        int i = int(h);
        r = i == 0 || i == 5 ? 1 : i == 1 || i == 4 ? x : 0;
        g = i == 1 || i == 2 ? 1 : i == 0 || i == 3 ? x : 0;
        b = i == 3 || i == 4 ? 1 : i == 2 || i == 5 ? x : 0;
    }

    // Own colors in turn, as Hue goes round the color wheel.
    void OwnHue(double h, double& r, double& g, double& b) const {
        size_t n = colors_.size();
        double u = (h - std::floor(h)) * double(n);
        size_t i = std::min(size_t(u), n - 1), j = (i + 1) % n;
        double f = u - double(i);
        auto at = [&](size_t k, int shift) { return (colors_[k] >> shift & 255) / 255.0; };
        r = at(i, 16) + (at(j, 16) - at(i, 16)) * f;
        g = at(i, 8) + (at(j, 8) - at(i, 8)) * f;
        b = at(i, 0) + (at(j, 0) - at(i, 0)) * f;
    }

    // The pointer moved from (x0, y0) to (x1, y1) (grid cells) in dt.
    void Stir(double x0, double y0, double x1, double y1, double dt) {
        ++version_;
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
        // A finer grid smears the dye less: less of it, for the same look at
        // every quality (the dye's grid: finer than the air's at very high).
        const double dyeGrid = grid_ / dyeScale_;
        double cr = 0, cg = 0, cb = 0, k = 0;
        if (kind_ == Kind::Smoke) {
            if (colors_.empty())
                Hue(time_ * 0.22 + hueOffset_, cr, cg, cb);
            else
                OwnHue(time_ * 0.22 + hueOffset_, cr, cg, cb);
            k = (0.05 + 0.10 * amount) * (0.6 + 0.8 * s) * dyeGrid;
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
            Splat(cx, cy, radius, kx, ky, cr / n * 2, cg / n * 2, cb / n * 2, k / n * 2,
                  kind_ == Kind::Fire
                      ? (0.24 + 0.55 * amount) * (0.6 + 0.8 * s) * std::pow(dyeGrid, 0.4) / n * 2
                      : 0);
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
                if (d < 1) {
                    a_[At(x, y)] -= float(strength * 0.5 * (1 + std::cos(d * 3.14159265)));
                    boxA_.Add(x, y);
                }
            }
    }

    // A soft push of the air (on its grid) and of dye or heat (on theirs),
    // around (cx, cy) in air cells.
    void Splat(double cx, double cy, double radius, double vx, double vy, double cr,
               double cg, double cb, double amount, double heat) {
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
            }
        // The same in the dye's cells (the same cells but at very high).
        const int ds = dyeScale_;
        if (ds != 1) {
            cx = (cx - 1) * ds + 1;
            cy = (cy - 1) * ds + 1;
            radius *= ds;
            r = int(std::ceil(radius * 2.2));
            inv = 1.0 / (radius * radius);
        }
        const bool own = !amt_.empty();
        Box reach = Box{int(cx) - r, int(cy) - r, int(cx) + r, int(cy) + r}.Clipped(1, 1, dw_ - 2, dh_ - 2);
        if (reach.x0 <= reach.x1 && reach.y0 <= reach.y1)
            dyeBox_ = dyeBox_.Joined(reach);
        for (int y = int(cy) - r; y <= int(cy) + r; ++y)
            for (int x = int(cx) - r; x <= int(cx) + r; ++x) {
                if (x < 1 || y < 1 || x >= dw_ - 1 || y >= dh_ - 1)
                    continue;
                double d2 = ((x - cx) * (x - cx) + (y - cy) * (y - cy)) * inv;
                if (d2 > 4.8)
                    continue;
                float f = float(std::exp(-d2));
                size_t k = size_t(y) * dw_ + x;
                if (kind_ == Kind::Smoke) {
                    r_[k] += float(cr) * f;
                    g_[k] += float(cg) * f;
                    bl_[k] += float(cb) * f;
                    if (own)
                        amt_[k] += float(amount) * f;
                } else {
                    r_[k] = std::min(2.0f, r_[k] + float(heat) * f);
                }
            }
    }

    void StepOnce(double dt) {
        ++version_;
        time_ += dt;
        if (kind_ == Kind::Ripple) {
            // Two wave steps a frame (at default quality): rings travel about
            // 1000 px a second, faster than a hand sweeps, so each drop shows
            // as its own ring.
            for (int i = 0; i < waveSteps_; ++i)
                StepWater();
        } else
            StepAir(dt);
    }

    // Water: the classic height-field wave (each cell pulled toward the
    // average of its neighbours), with a little loss so rings fade out.
    // Only where it can change: the next height reads now's neighbours and
    // the one before, so now's box grown by one cell (a wave moves one cell
    // a step) and the box before. Everything else is exactly zero and stays
    // so. Each row runs straight through (no branches: the compiler does it
    // several cells at a time); where it moved is found after.
    void StepWater() {
        const float damping = damping_;
        const Box r = boxA_.Grown(1).Joined(boxB_).Clipped(1, 1, w_ - 2, h_ - 2);
        Box moved;
        uint32_t peakBits = 0;
        for (int y = r.y0; y <= r.y1; ++y) {
            const float* now = a_.data() + At(0, y);
            const float* up = now - w_;
            const float* down = now + w_;
            float* next = b_.data() + At(0, y);
            uint32_t rowBits = 0;
            for (int x = r.x0; x <= r.x1; ++x) {
                float v = (now[x - 1] + now[x + 1] + up[x] + down[x]) * 0.5f - next[x];
                v = std::clamp(v * damping, -0.25f, 0.25f);
                // Far below anything that shows (one 8-bit level is a slope
                // of ~3e-4): zero, so the box can shrink and fading rings
                // never reach denormal floats (which the CPU runs slowly).
                v = std::abs(v) < 1e-5f ? 0.0f : v;
                next[x] = v;
                // |v| as bits: for floats of one sign, larger bits are
                // larger numbers, and whole numbers' max runs in parallel.
                rowBits = std::max(rowBits, std::bit_cast<uint32_t>(v) & 0x7FFFFFFFu);
            }
            if (rowBits) {
                int lo = r.x0, hi = r.x1;
                while (next[lo] == 0)
                    ++lo;
                while (next[hi] == 0)
                    --hi;
                moved.Add(lo, y);
                moved.Add(hi, y);
                peakBits = std::max(peakBits, rowBits);
            }
        }
        std::swap(a_, b_);
        boxB_ = boxA_;
        boxA_ = moved;
        if (std::bit_cast<float>(peakBits) < 0.0015f) {
            if (active_) {
                std::fill(a_.begin(), a_.end(), 0.0f);
                std::fill(b_.begin(), b_.end(), 0.0f);
            }
            boxA_ = boxB_ = Box{};
            active_ = false;
        } else {
            active_ = true;
        }
    }

    // Smoke and fire: a small incompressible fluid (stable fluids, with
    // vorticity confinement for curls; fire also rises as it burns).
    void StepAir(double dt) {
        const bool fire = kind_ == Kind::Fire;
        const int ds = dyeScale_;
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
            // Heat rises; a little wobble keeps the flames alive. The wobble
            // is two waves, sin(time + row + column) each: by the angle sum,
            // sin(row part) cos(column part) + cos(row part) sin(column
            // part), the column parts worked out once (Allocate) and the row
            // parts once a row, not two sines a cell.
            const double g = grid_;
            const double* wob = wobble_.data();
            for (int y = 1; y < h_ - 1; ++y) {
                const double ra = time_ * 11.0 + y * 0.8 * g, rb = time_ * 23.0 - y * 1.7 * g;
                const double sa = std::sin(ra), ca = std::cos(ra);
                const double sb = std::sin(rb), cb = std::cos(rb);
                // The heat under each air cell: the dye grid's point there.
                const size_t row = size_t((y - 1) * ds + 1) * dw_;
                for (int x = 1; x < w_ - 1; ++x) {
                    size_t k = At(x, y);
                    float t = r_[row + size_t((x - 1) * ds + 1)];
                    if (t > 0.01f) {
                        const double* c = wob + x * 4;
                        v_[k] -= float(dt * 190.0 / g) * t;
                        u_[k] += float(dt * 70.0 / g) * t *
                                 float(sa * c[1] + ca * c[0] + 0.5 * (sb * c[3] + cb * c[2]));
                    }
                }
            }
        }
        // Make it incompressible: pressure from the divergence, then subtract
        // its gradient.
        for (int y = 1; y < h_ - 1; ++y)
            for (int x = 1; x < w_ - 1; ++x) {
                size_t k = At(x, y);
                div_[k] = 0.5f * (u_[k + 1] - u_[k - 1] + v_[k + w_] - v_[k - w_]);
                p_[k] = Flush(p_[k] * 0.8f);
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
        // Carry everything along (semi-Lagrangian), losing a little each
        // step: each cell's source point found once, every field read there.
        const float keepVel = float(1.0 / (1.0 + (fire ? 1.2 : 0.25) * dt));
        const float keepDye = float(1.0 / (1.0 + (fire ? 2.8 : 1.1) * dt));
        const bool own = !amt_.empty();
        float peakDye = 0, peakVel = 0, airMax = 0;
        auto carryDye = [&](size_t k, const Tap& t, int w) {
            r2_[k] = Flush(Read(r_, t, w) * keepDye);
            if (fire) {
                peakDye = std::max(peakDye, r2_[k]);
                return;
            }
            g2_[k] = Flush(Read(g_, t, w) * keepDye);
            b2_[k] = Flush(Read(bl_, t, w) * keepDye);
            if (own) {
                amt2_[k] = Flush(Read(amt_, t, w) * keepDye);
                peakDye = std::max(peakDye, amt2_[k]);
            } else {
                peakDye = std::max({peakDye, r2_[k], g2_[k], b2_[k]});
            }
        };
        for (int y = 1; y < h_ - 1; ++y)
            for (int x = 1; x < w_ - 1; ++x) {
                size_t k = At(x, y);
                airMax = std::max(airMax, std::abs(u_[k]) + std::abs(v_[k]));
                Tap t = TapAt(x - u_[k] * dt, y - v_[k] * dt, w_, h_);
                u2_[k] = Flush(Read(u_, t, w_) * keepVel);
                v2_[k] = Flush(Read(v_, t, w_) * keepVel);
                if (ds == 1)
                    carryDye(k, t, w_);
                peakVel = std::max(peakVel, std::abs(u2_[k]) + std::abs(v2_[k]));
            }
        if (ds != 1) {
            // The dye's finer grid: the air's velocity read between its
            // points (each column's place among the air's worked out once,
            // in Allocate), then the dye from upstream; in floats, as the
            // fields are. Only where dye can be: where it was, as far as
            // the air carries it in a step (and a read's reach of a cell
            // more); everywhere else it's exactly zero (Flush) and stays so.
            const float step = float(ds * dt), keep = keepDye;
            const float hx = float(dw_) - 1.5f, hy = float(dh_) - 1.5f;
            const int* ax = dyeX_.data();
            const float* afx = dyeFx_.data();
            const int reach = int(std::ceil(std::min(airMax * step, float(dw_ + dh_)))) + 2;
            const Box region = dyeBox_.Grown(reach).Clipped(1, 1, dw_ - 2, dh_ - 2);
            // The fields written into still hold the dye of the step before
            // last: clear where it was.
            const Box old = dyeOld_.Clipped(1, 1, dw_ - 2, dh_ - 2);
            for (int y = old.y0; y <= old.y1; ++y)
                for (auto* f : {&r2_, &g2_, &b2_, &amt2_})
                    if (!f->empty())
                        std::fill_n(f->data() + size_t(y) * dw_ + old.x0, old.x1 - old.x0 + 1, 0.0f);
            Box moved;
            for (int y = region.y0; y <= region.y1; ++y) {
                const int ay = dyeX_[dw_ + y];
                const float afy = dyeFx_[dw_ + y], bfy = 1 - afy;
                const float *u0 = u_.data() + size_t(ay) * w_, *u1 = u0 + w_;
                const float *v0 = v_.data() + size_t(ay) * w_, *v1 = v0 + w_;
                bool any = false;
                for (int x = region.x0; x <= region.x1; ++x) {
                    const int i = ax[x];
                    const float fx = afx[x], gx = 1 - fx;
                    float ux = (u0[i] * gx + u0[i + 1] * fx) * bfy + (u1[i] * gx + u1[i + 1] * fx) * afy;
                    float vy = (v0[i] * gx + v0[i + 1] * fx) * bfy + (v1[i] * gx + v1[i + 1] * fx) * afy;
                    float bx = std::clamp(float(x) - ux * step, 0.5f, hx);
                    float by = std::clamp(float(y) - vy * step, 0.5f, hy);
                    int x0 = int(bx), y0 = int(by);
                    float tx = bx - float(x0), ty = by - float(y0);
                    float w00 = (1 - tx) * (1 - ty), w10 = tx * (1 - ty);
                    float w01 = (1 - tx) * ty, w11 = tx * ty;
                    size_t j = size_t(y0) * dw_ + x0, k = size_t(y) * dw_ + x;
                    auto at = [&](const std::vector<float>& f) {
                        const float* q = f.data() + j;
                        return Flush((q[0] * w00 + q[1] * w10 + q[dw_] * w01 + q[dw_ + 1] * w11) * keep);
                    };
                    float r = r2_[k] = at(r_);
                    if (fire) {
                        peakDye = std::max(peakDye, r);
                        any = any || r != 0;
                        continue;
                    }
                    float g = g2_[k] = at(g_), b = b2_[k] = at(bl_);
                    if (own)
                        peakDye = std::max(peakDye, amt2_[k] = at(amt_));
                    else
                        peakDye = std::max({peakDye, r, g, b});
                    any = any || r != 0 || g != 0 || b != 0;
                }
                if (any) {
                    // Dye is never negative: a cell has some when its
                    // fields add to more than zero.
                    auto has = [&](int x) {
                        size_t k = size_t(y) * dw_ + x;
                        return r2_[k] + (fire ? 0.0f : g2_[k] + b2_[k]) > 0;
                    };
                    int lo = region.x0, hi = region.x1;
                    while (!has(lo))
                        ++lo;
                    while (!has(hi))
                        --hi;
                    moved.Add(lo, y);
                    moved.Add(hi, y);
                }
            }
            dyeOld_ = dyeBox_;  // Now r_'s, about to be r2_'s.
            dyeBox_ = moved;
        }
        std::swap(u_, u2_);
        std::swap(v_, v2_);
        std::swap(r_, r2_);
        std::swap(g_, g2_);
        std::swap(bl_, b2_);
        std::swap(amt_, amt2_);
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
        // Settled once nothing shows: the air alone draws nothing, and its
        // curls (kept up by the confinement) never quite stop, which kept
        // every monitor drawing at 60 frames a second for good.
        (void)peakVel;
        bool still = peakDye < 0.004f;
        if (still && active_) {
            for (auto* f : {&u_, &v_, &p_, &r_, &g_, &bl_, &amt_, &r2_, &g2_, &b2_, &amt2_})
                std::fill(f->begin(), f->end(), 0.0f);
            dyeBox_ = dyeOld_ = Box{};
            hueOffset_ += 0.37;
        }
        active_ = !still;
    }

    struct Rgb {
        double v[3] = {};
    };

    Kind kind_ = Kind::None;
    Quality quality_ = Quality::Default;
    RECT canvas_{};
    double strength_ = 0.5, cell_ = 8, acc_ = 0, time_ = 0, hueOffset_ = 0.55;
    double grid_ = 1;  // Cell size against default quality's.
    int waveSteps_ = 2;
    float damping_ = 0.986f;
    int w_ = 0, h_ = 0;
    int dyeScale_ = 1, dw_ = 0, dh_ = 0;  // The dye's grid: dyeScale_ times as fine.
    bool active_ = false, advanced_ = false, havePointer_ = false;
    double lastX_ = 0, lastY_ = 0, lastStir_ = 0;
    uint64_t version_ = 0;
    Box boxA_, boxB_;                   // Water that isn't flat, now and before.
    Box dyeBox_, dyeOld_;               // Very high: where dye is (r_) and was (r2_).
    std::vector<uint32_t> lightTable_;  // Water's light for each slope level pair.
    std::vector<uint32_t> colors_;      // Own smoke and fire colors (none: built in).
    std::vector<Rgb> stops_;            // Fire's, edges to core.
    std::vector<double> wobble_;        // Fire's wobble, per column (see StepAir).
    std::vector<int> dyeX_;             // The dye grid on the air's (see Allocate).
    std::vector<float> dyeFx_;
    // Water: a_ (now) and b_ (before). Air: velocity u_, v_ (cells a
    // second), pressure p_; on the dye's grid dye r_, g_, bl_ (fire: heat
    // in r_) and, with own colors, its amount amt_.
    std::vector<float> a_, b_, u_, v_, u2_, v2_, p_, div_, curl_;
    std::vector<float> r_, g_, bl_, r2_, g2_, b2_, amt_, amt2_;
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
    // The field changes at most 60 times a second and frames can come much
    // faster: it's sampled, and sent to the GPU, only when it changed.
    ID2D1Image* Apply(ID2D1DeviceContext* dc, ID2D1Image* base, const Sim& sim,
                      const RECT& rect) {
        if (sim.kind() == Kind::None || !sim.Active())
            return base;
        bool fresh = &sim != sampledSim_ || sim.Version() != sampledVersion_ ||
                     !EqualRect(&rect, &sampledRect_);
        if (fresh) {
            sim.Sample(rect, patch_);
            sampledSim_ = &sim;
            sampledVersion_ = sim.Version();
            sampledRect_ = rect;
        }
        return Apply(dc, base, patch_, sim.kind(),
                     D2D1::Matrix3x2F::Translation(-float(rect.left), -float(rect.top)), fresh);
    }

    // The same with a patch sampled beforehand and any placement: toTarget
    // maps desktop px to the pixels drawn into. upload false: the patch is
    // the one already sent (only the placement may differ).
    ID2D1Image* Apply(ID2D1DeviceContext* dc, ID2D1Image* base, const Patch& patch, Kind kind,
                      const D2D1_MATRIX_3X2_F& toTarget, bool upload = true) {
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
        } else if (upload) {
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
    const Sim* sampledSim_ = nullptr;  // What patch_ holds.
    uint64_t sampledVersion_ = 0;
    RECT sampledRect_{};
    int bw_ = 0, bh_ = 0;
    Ptr<ID2D1Bitmap1> shiftBmp_, lightBmp_;
    Ptr<ID2D1Effect> shiftScale_, lightScale_, edge_, displace_, mix_;
    Ptr<ID2D1Image> out_;
};

}  // namespace fx
// ==== mousefx end ====

// The mouse effect: one simulation over every monitor.
fx::Kind g_effect = fx::Kind::None;
double g_effectStrength = 0.5;
fx::Quality g_effectQuality = fx::Quality::Default;
std::vector<uint32_t> g_effectColors;  // Own smoke and fire colors (none: built in).

// It steps on its own thread: smoke and fire take a few ms a step, which on
// the drawing thread made frames late (video with them). The drawing thread
// hands it the pointer each frame and, once per step, takes each monitor's
// newest piece. While the thread runs only it touches g_fx.
struct FxPoint {
    double x, y, dt;
    bool valid;
};
struct FxConfig {
    fx::Kind kind = fx::Kind::None;
    RECT canvas{};
    double strength = 0.5;
    fx::Quality quality = fx::Quality::Default;
    std::vector<uint32_t> colors;
    bool Same(const FxConfig& o) const {
        return kind == o.kind && EqualRect(&canvas, &o.canvas) && strength == o.strength &&
               quality == o.quality && colors == o.colors;
    }
};
bool SameRects(const std::vector<RECT>& a, const std::vector<RECT>& b) {
    return std::equal(a.begin(), a.end(), b.begin(), b.end(),
                      [](const RECT& x, const RECT& y) { return EqualRect(&x, &y) != FALSE; });
}
fx::Sim g_fx;
HANDLE g_fxThread = nullptr, g_fxWake = nullptr;
std::atomic<bool> g_fxStop{false}, g_fxFailed{false};
SRWLOCK g_fxLock = SRWLOCK_INIT;  // Guards the seven below.
std::vector<FxPoint> g_fxIn;      // The pointer, frame by frame, not stepped yet.
FxConfig g_fxWant;                // The effect as the settings and layout have it.
std::vector<RECT> g_fxRects;      // Each pane's monitor (see Pane::fxIndex).
std::vector<fx::Patch> g_fxOut;   // The newest piece for each of g_fxRects.
unsigned g_fxStep = 0;            // Counts the effect thread's new pieces.
bool g_fxActive = false;          // Anything shows.
fx::Kind g_fxKind = fx::Kind::None;  // What the pieces are of.
unsigned g_fxSeen = 0;  // The drawing thread's: the last g_fxStep read...
bool g_fxOn = false;    // ...and g_fxActive with it.

DWORD WINAPI FxThread(void*) {
    try {
        std::vector<FxPoint> points;
        std::vector<RECT> rects;
        std::vector<fx::Patch> pieces;
        FxConfig config;
        bool wasActive = false;
        while (!g_fxStop) {
            // Set with each point and by StopFx: nothing to do otherwise.
            WaitForSingleObject(g_fxWake, INFINITE);
            bool changed = false;
            AcquireSRWLockExclusive(&g_fxLock);
            points.swap(g_fxIn);
            if (!config.Same(g_fxWant)) {
                config = g_fxWant;
                changed = true;
            }
            if (!SameRects(rects, g_fxRects)) {
                rects = g_fxRects;
                changed = true;
            }
            ReleaseSRWLockExclusive(&g_fxLock);
            if (g_fxStop)
                break;
            if (changed) {
                g_fx.Configure(config.kind, config.canvas, config.strength, config.quality);
                g_fx.SetColors(config.colors);
            }
            bool advanced = false, active = g_fx.Active();
            for (const auto& p : points) {
                active = g_fx.Step(p.x, p.y, p.valid, p.dt);
                advanced = advanced || g_fx.Advanced();
            }
            points.clear();
            if (!advanced && active == wasActive && !changed)
                continue;
            wasActive = active;
            pieces.resize(rects.size());
            if (active)
                for (size_t i = 0; i < rects.size(); ++i)
                    g_fx.Sample(rects[i], pieces[i]);
            AcquireSRWLockExclusive(&g_fxLock);
            if (active)
                g_fxOut.swap(pieces);  // pieces keeps the old ones' memory for the next.
            ++g_fxStep;
            g_fxActive = active;
            g_fxKind = g_fx.kind();
            ReleaseSRWLockExclusive(&g_fxLock);
        }
    } catch (...) {
        // Out of memory: the effect stops, the rest goes on.
        AcquireSRWLockExclusive(&g_fxLock);
        g_fxActive = false;
        ++g_fxStep;
        ReleaseSRWLockExclusive(&g_fxLock);
        g_fxFailed = true;
    }
    return 0;
}

bool StartFx() {
    if (g_fxThread)
        return true;
    if (g_fxFailed)
        return false;
    if (!g_fxWake)
        g_fxWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_fxWake)
        g_fxThread = CreateThread(nullptr, 0, FxThread, nullptr, 0, nullptr);
    if (!g_fxThread) {
        g_fxFailed = true;
        Wh_Log(L"Mouse effect off: no thread for it");
    }
    return g_fxThread != nullptr;
}

// Ends the effect thread and lets go of all the effect's memory.
void StopFx() {
    if (g_fxThread) {
        g_fxStop = true;
        SetEvent(g_fxWake);
        WaitForSingleObject(g_fxThread, INFINITE);  // Never waits on this thread.
        CloseHandle(g_fxThread);
        g_fxThread = nullptr;
        g_fxStop = false;
    }
    if (g_fxWake)
        CloseHandle(g_fxWake);
    g_fxWake = nullptr;
    g_fx.Configure(fx::Kind::None, RECT{}, 0.5);
    std::vector<FxPoint>().swap(g_fxIn);
    std::vector<RECT>().swap(g_fxRects);
    std::vector<fx::Patch>().swap(g_fxOut);
    g_fxWant = FxConfig{};
    g_fxActive = g_fxOn = false;
    g_fxKind = fx::Kind::None;
    g_fxFailed = false;
}

// Media that is a video, by its extension; anything else loads as an image.
bool IsVideoPath(const std::wstring& path) {
    size_t dot = path.find_last_of(L'.');
    if (dot == std::wstring::npos)
        return false;
    for (const wchar_t* video : {L"mp4", L"m4v", L"mov", L"wmv", L"mkv", L"webm", L"avi"})
        if (!_wcsicmp(path.c_str() + dot + 1, video))
            return true;
    return false;
}

// A picture decoded from a video, in a texture of its own.
struct VideoFrame {
    ID3D11Texture2D* texture = nullptr;
    RECT area{};  // The part of the texture that is picture.
    int turn = 0;  // Shown turned clockwise: 0, 90, 180 or 270 degrees.
    D3D11_VIDEO_PROCESSOR_COLOR_SPACE color{};
    LONGLONG time = 0;           // In the file, in 100 ns.
    double due = 0, length = 0;  // When to show it on the video's clock, and for how long (ms).

    bool Turned() const { return turn == 90 || turn == 270; }
    DWORD Width() const { return Turned() ? area.bottom - area.top : area.right - area.left; }
    DWORD Height() const { return Turned() ? area.right - area.left : area.bottom - area.top; }
};

// One per video file, shared by every pane that shows it, so a video across
// all monitors shows the same frame on each.
//
// A thread of its own decodes a few frames ahead (see DecodeVideo) and the
// render thread shows each one when it's due by the video's clock (see
// NextFrame). At the end of the file the decoder goes back to the start
// while the frames ahead keep playing, so a loop skips and holds nothing.
// (A media engine takes ~90 ms to start over, and changing to a second one at
// the length the file states, as in 1.4, cut the last frames: a video with
// B-frames plays a few frames past that length.)
struct Video {
    static constexpr int kFrames = 8;

    std::wstring path;
    FILETIME stamp{};
    int users = 0;

    // The decoder.
    IMFDXGIDeviceManager* manager = nullptr;
    ID3D11Device* device = nullptr;
    HANDLE thread = nullptr, stop = nullptr, room = nullptr;
    std::atomic<HRESULT> error{S_OK};
    // Frame n is in frames[n % kFrames]. The decoder has made the frames
    // before `made`; the render thread shows `shown` and is done with the
    // ones before it.
    VideoFrame frames[kFrames];
    SRWLOCK lock = SRWLOCK_INIT;
    long long made = 0, shown = -1;

    // The clock (render thread), in ms: it read `position` at `since`.
    bool playing = false;
    bool waiting = true;  // For a frame that is due: the clock waits too.
    double position = 0, since = 0;

    // Scales frames and converts their colors on the GPU (render thread).
    ID3D11VideoDevice* videoDevice = nullptr;
    ID3D11VideoContext* videoContext = nullptr;
    ID3D11VideoProcessorEnumerator* enumerator = nullptr;
    ID3D11VideoProcessor* processor = nullptr;
    UINT sourceWidth = 0, sourceHeight = 0;

    const VideoFrame& Frame(long long n) const { return frames[n % kFrames]; }
    void SetClock(double to, double now) {
        position = to;
        since = now;
    }
    // Moves the clock on to now; like the motion (see Advance), by no more
    // than a short step after a stall, so the picture never leaps.
    double Step(double now) {
        double most = std::max(25.0, 2000.0 / g_fps);
        SetClock(position + std::clamp(now - since, 0.0, most), now);
        return position;
    }
    void FreeProcessor() {
        if (processor)
            processor->Release();
        if (enumerator)
            enumerator->Release();
        processor = nullptr;
        enumerator = nullptr;
    }

    Video() = default;
    Video(const Video&) = delete;
    Video& operator=(const Video&) = delete;
    ~Video() {
        if (stop)
            SetEvent(stop);
        if (thread) {
            // Busy with one frame at most.
            WaitForSingleObject(thread, INFINITE);
            CloseHandle(thread);
        }
        for (HANDLE event : {stop, room})
            if (event)
                CloseHandle(event);
        for (auto& frame : frames)
            if (frame.texture)
                frame.texture->Release();
        FreeProcessor();
        if (videoContext)
            videoContext->Release();
        if (videoDevice)
            videoDevice->Release();
        if (device)
            device->Release();
        if (manager)
            manager->Release();
    }
};
// Emplaced when the render thread starts and reset on it before
// MFShutdown; ~Video joins a thread and releases D3D objects.
[[clang::no_destroy]] std::optional<std::vector<std::unique_ptr<Video>>> g_videos;

// A pane lets go of its video; the last one closes it.
void ReleaseVideo(Video* video) {
    if (!video || --video->users > 0 || !g_videos)
        return;
    for (auto it = g_videos->begin(); it != g_videos->end(); ++it)
        if (it->get() == video) {
            g_videos->erase(it);
            return;
        }
}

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
    // Video media: the shared video's frames are drawn on the GPU into a
    // texture the size of the cache, which `source` reads like an image's
    // pixels. Made with the renderer.
    bool isVideo = false;
    Video* video = nullptr;
    ID3D11Texture2D* videoTexture = nullptr;
    bool videoFrame = false;
    LONGLONG videoTime = 0;  // The frame's time in the file.
    ID2D1Effect* perspectiveEffect = nullptr;
    ID2D1Effect* colorEffect = nullptr;
    ID2D1Effect* whiteEffect = nullptr;
    ID2D1Image* output = nullptr;  // Image drawn each frame.
    // Mouse effect: the picture placed on the monitor as an effect input
    // (moved, or tilted and cut to the screen), and the effect over it.
    ID2D1Effect* placeEffect = nullptr;
    ID2D1Effect* fxCropEffect = nullptr;
    fx::Layer fxLayer;
    fx::Patch fxPatch;           // The effect thread's newest piece for this monitor...
    unsigned fxStep = ~0u;       // ...as of g_fxSeen this,
    fx::Kind fxKind = fx::Kind::None;  // of this effect,
    size_t fxIndex = SIZE_MAX;   // from g_fxOut[this].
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
        ReleaseVideo(video);
        video = nullptr;
        videoFrame = false;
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
        if (videoTexture)
            videoTexture->Release();
        videoTexture = nullptr;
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
        isVideo = false;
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

// The pane has media to draw: an image's pixels, or a video.
bool HasMedia(const Pane& pane) {
    return pane.pixels || pane.isVideo;
}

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
    if (name == L"off") {
        options.x = options.y = 0;  // No travel; perspective is its own switch.
    } else if (name == L"silk") {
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
    std::wstring wallpaper = StringSetting(L"wallpaper");
    g_wallpaperMode = wallpaper == L"span"   ? Wallpaper::Span
                      : wallpaper == L"each" ? Wallpaper::Each
                                             : Wallpaper::Windows;
    g_spanMedia = NormalizePath(StringSetting(L"spanImage"));
    g_media.clear();
    for (int i = 0; i < 32; ++i) {
        std::wstring prefix = L"images[" + std::to_wstring(i) + L"].";
        std::wstring media = NormalizePath(StringSetting((prefix + L"image").c_str()));
        std::wstring monitor = NormalizePath(StringSetting((prefix + L"monitor").c_str()));
        // A monitor listed without media keeps the Windows wallpaper; an
        // entry with neither ends the list.
        if (media.empty() && monitor.empty())
            break;
        g_media.emplace_back(std::move(monitor), std::move(media));
    }
    g_effect = fx::KindFromName(StringSetting(L"mouseEffect"));
    g_effectStrength = std::clamp(Wh_GetIntSetting(L"effectStrength"), 10, 100) / 100.0;
    g_effectQuality = fx::QualityFromName(StringSetting(L"effectQuality"));
    g_effectColors.clear();
    for (int i = 0; i < 16; ++i) {
        std::wstring text = StringSetting((L"effectColors[" + std::to_wstring(i) + L"]").c_str());
        if (!fx::ParseColors(text, g_effectColors))
            Wh_Log(L"Smoke and fire colors: couldn't read all of \"%s\" (#RRGGBB, #RGB or "
                   L"rgb(r, g, b))",
                   text.c_str());
    }
    if (g_effectColors.size() > 16)
        g_effectColors.resize(16);
    g_defaults = Preset(StringSetting(L"motion"));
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

bool IsMain(const Display& d) {
    return d.rect.left == 0 && d.rect.top == 0;  // Where Windows puts it.
}
// The order Display 1, 2, 3... count in: the main monitor first, then the
// others left to right (top to bottom where they line up).
std::vector<size_t> DisplayOrder(const std::vector<Display>& layout) {
    std::vector<size_t> order;
    for (size_t k = 0; k < layout.size(); ++k)
        order.push_back(k);
    std::stable_sort(order.begin(), order.end(), [&](size_t a, size_t b) {
        const Display &da = layout[a], &db = layout[b];
        if (IsMain(da) != IsMain(db))
            return IsMain(da);
        if (da.rect.left != db.rect.left)
            return da.rect.left < db.rect.left;
        return da.rect.top < db.rect.top;
    });
    return order;
}
// "Display 2 (HP M27h, HDMI 1)": its number, then the screens showing it
// and the ports they're plugged into.
std::wstring Label(size_t number, const Display& d) {
    std::wstring note;
    for (size_t i = 0; i < d.screens.size(); ++i) {
        const auto& [maker, model] = d.screens[i];
        std::wstring screen =
            maker.empty() || !_wcsnicmp(model.c_str(), maker.c_str(), maker.size())
                ? model
                : maker + L" " + model;
        if (i < d.ports.size() && !d.ports[i].empty())
            screen += L", " + d.ports[i];
        note += (i ? L" + " : L"") + screen;
    }
    std::wstring label = L"Display " + std::to_wstring(number);
    return note.empty() ? label : label + L" (" + note + L")";
}
// A Monitor field without its note: "Display 2 (HP M27h)" is "Display 2".
std::wstring WithoutNote(std::wstring s) {
    if (!s.empty() && s.back() == L')')
        if (size_t open = s.rfind(L'('); open != std::wstring::npos)
            s.erase(open);
    size_t first = s.find_first_not_of(L' ');
    if (first == std::wstring::npos)
        return L"";
    return s.substr(first, s.find_last_not_of(L' ') - first + 1);
}
// "Display 2", "Display2" or "Monitor 2": 2. Zero when it isn't one.
int Ordinal(const std::wstring& s) {
    for (const wchar_t* word : {L"display", L"monitor"}) {
        size_t at = wcslen(word);
        if (s.size() <= at || _wcsnicmp(s.c_str(), word, at))
            continue;
        while (at < s.size() && s[at] == L' ')
            ++at;
        int number = 0;
        for (; at < s.size(); ++at) {
            if (s[at] < L'0' || s[at] > L'9' || number > 999)
                return 0;
            number = number * 10 + (s[at] - L'0');
        }
        return number;
    }
    return 0;
}
// Takes the next monitor without an entry (see NamedMonitor).
constexpr int kNextFree = -2;
// The monitor a Monitor field names: "Display 2" counts as DisplayOrder
// does; "main", a model ("AW2725DM", with or without its maker), the device
// name ("\\.\DISPLAY2") or the hardware path name one wherever it sits.
// -1: none connected (or already taken). kNextFree: empty, or a name of
// your own. Of two identical monitors, a model takes the first not taken.
int NamedMonitor(const std::wstring& field, const std::vector<Display>& layout,
                 const std::vector<size_t>& order, const std::vector<bool>& taken) {
    std::wstring s = WithoutNote(field);
    if (s.empty())
        return kNextFree;
    if (int number = Ordinal(s)) {
        if (size_t(number) > order.size())
            return -1;
        size_t k = order[size_t(number) - 1];
        return taken[k] ? -1 : int(k);
    }
    bool named = false;
    for (size_t k : order) {
        const Display& d = layout[k];
        bool match = (!_wcsicmp(s.c_str(), L"main") && IsMain(d)) ||
                     !_wcsicmp(s.c_str(), d.name.c_str()) ||
                     (!d.id.empty() && !_wcsicmp(s.c_str(), d.id.c_str()));
        for (const auto& screen : d.screens) {
            const std::wstring& model = screen.second;
            if (match || model.empty())
                continue;
            // The name the monitor gives itself. Either may be the end of the
            // other: "M27h" for "HP M27h", "Alienware AW2725DM" for "AW2725DM".
            const bool longer = s.size() >= model.size();
            const std::wstring& whole = longer ? s : model;
            const std::wstring& end = longer ? model : s;
            size_t at = whole.size() - end.size();
            match = !_wcsicmp(whole.c_str() + at, end.c_str()) && (at == 0 || whole[at - 1] == L' ');
        }
        if (match && !taken[k])
            return int(k);
        named = named || match;
    }
    // A device name or hardware path that isn't connected names nothing.
    if (named || !_wcsicmp(s.c_str(), L"main") || s.rfind(L"\\\\", 0) == 0)
        return -1;
    return kNextFree;
}
// Which monitor each entry of a per-monitor list goes to (-1: none). Entries
// that name a monitor go first, so a name of your own can't take it; within
// each kind the first entry wins.
std::vector<int> AssignMonitors(const std::vector<std::wstring>& fields,
                                const std::vector<Display>& layout) {
    const std::vector<size_t> order = DisplayOrder(layout);
    std::vector<int> at(fields.size(), -1);
    std::vector<bool> taken(layout.size());
    for (size_t i = 0; i < fields.size(); ++i) {
        int k = NamedMonitor(fields[i], layout, order, taken);
        if (k >= 0) {
            taken[size_t(k)] = true;
            at[i] = k;
        } else if (k == kNextFree) {
            at[i] = kNextFree;
        }
    }
    for (size_t i = 0; i < fields.size(); ++i) {
        if (at[i] != kNextFree)
            continue;
        at[i] = -1;
        for (size_t k : order)
            if (!taken[k]) {
                taken[k] = true;
                at[i] = int(k);
                break;
            }
    }
    return at;
}
// Each monitor's motion: its Per-monitor motion entry, or the global settings.
std::vector<Options> MotionFor(const std::vector<Display>& layout) {
    std::vector<std::wstring> fields;
    for (const auto& rule : g_rules)
        fields.push_back(rule.selector);
    const std::vector<int> at = AssignMonitors(fields, layout);
    std::vector<Options> out(layout.size(), g_defaults);
    for (size_t i = 0; i < at.size(); ++i)
        if (at[i] >= 0)
            out[size_t(at[i])] = g_rules[i].options;
    return out;
}

// One media across all monitors: every monitor shows its cut of it.
bool SpansMedia() {
    return g_wallpaperMode == Wallpaper::Span && !g_spanMedia.empty();
}
// Each monitor's media path (empty: the Windows wallpaper), from Per-monitor
// media as AssignMonitors places its entries.
std::vector<std::wstring> AssignMedia(const std::vector<Display>& layout) {
    std::vector<std::wstring> out(layout.size());
    if (SpansMedia()) {
        std::fill(out.begin(), out.end(), g_spanMedia);
        return out;
    }
    if (g_wallpaperMode != Wallpaper::Each)
        return out;
    std::vector<std::wstring> fields;
    for (const auto& entry : g_media)
        fields.push_back(entry.first);
    const std::vector<int> at = AssignMonitors(fields, layout);
    for (size_t i = 0; i < at.size(); ++i)
        if (at[i] >= 0)
            out[size_t(at[i])] = g_media[i].second;
    return out;
}

// ---------------------------------------------------------------------------
// Display enumeration.

// The maker of a monitor from the PnP id in its device path
// ("\\?\DISPLAY#DELD19F#..." is Dell); empty when unknown.
std::wstring Maker(const wchar_t* devicePath) {
    const wchar_t* at = wcsstr(devicePath, L"DISPLAY#");
    if (!at || wcslen(at) < 11)
        return L"";
    std::wstring id(at + 8, 3);
    static const std::pair<const wchar_t*, const wchar_t*> kMakers[] = {
        {L"ACR", L"Acer"},     {L"AOC", L"AOC"},     {L"APP", L"Apple"},
        {L"AUS", L"ASUS"},     {L"BNQ", L"BenQ"},    {L"DEL", L"Dell"},
        {L"ENC", L"EIZO"},     {L"GBT", L"Gigabyte"}, {L"GSM", L"LG"},
        {L"HEC", L"Hisense"},  {L"HPN", L"HP"},      {L"HWP", L"HP"},
        {L"IVM", L"iiyama"},   {L"LEN", L"Lenovo"},  {L"MSI", L"MSI"},
        {L"NEC", L"NEC"},      {L"PHL", L"Philips"}, {L"SAM", L"Samsung"},
        {L"SEC", L"Samsung"},  {L"SHP", L"Sharp"},   {L"SNY", L"Sony"},
        {L"TCL", L"TCL"},      {L"VSC", L"ViewSonic"}, {L"VIZ", L"Vizio"},
        {L"XMI", L"Xiaomi"},   {L"MEI", L"Panasonic"}, {L"HKC", L"HKC"},
        {L"KTC", L"KTC"},      {L"RZR", L"Razer"},   {L"CMN", L"Chimei"},
    };
    for (const auto& [pnp, maker] : kMakers)
        if (!_wcsicmp(id.c_str(), pnp))
            return maker;
    return L"";
}

// The port a screen is plugged into: "HDMI", "DisplayPort 2" (the GPU's
// second DisplayPort; no number when it has one) or "built-in". Empty when
// Windows doesn't say.
std::wstring PortName(const DISPLAYCONFIG_TARGET_DEVICE_NAME& target) {
    const wchar_t* kind = nullptr;
    bool numbered = true;
    switch (target.outputTechnology) {
        case DISPLAYCONFIG_OUTPUT_TECHNOLOGY_HDMI:
            kind = L"HDMI";
            break;
        case DISPLAYCONFIG_OUTPUT_TECHNOLOGY_DISPLAYPORT_EXTERNAL:
            kind = L"DisplayPort";
            break;
        case DISPLAYCONFIG_OUTPUT_TECHNOLOGY_DISPLAYPORT_USB_TUNNEL:
            kind = L"USB-C";
            break;
        case DISPLAYCONFIG_OUTPUT_TECHNOLOGY_DVI:
            kind = L"DVI";
            break;
        case DISPLAYCONFIG_OUTPUT_TECHNOLOGY_HD15:
            kind = L"VGA";
            break;
        case DISPLAYCONFIG_OUTPUT_TECHNOLOGY_INDIRECT_WIRED:
            kind = L"USB";
            break;
        case DISPLAYCONFIG_OUTPUT_TECHNOLOGY_MIRACAST:
            kind = L"wireless";
            numbered = false;
            break;
        case DISPLAYCONFIG_OUTPUT_TECHNOLOGY_INTERNAL:
        case DISPLAYCONFIG_OUTPUT_TECHNOLOGY_DISPLAYPORT_EMBEDDED:
        case DISPLAYCONFIG_OUTPUT_TECHNOLOGY_LVDS:
        case DISPLAYCONFIG_OUTPUT_TECHNOLOGY_UDI_EMBEDDED:
            kind = L"built-in";
            numbered = false;
            break;
        default:
            return L"";
    }
    std::wstring port = kind;
    if (numbered && target.connectorInstance)
        port += L" " + std::to_wstring(target.connectorInstance);
    return port;
}

// Reads the screens showing the monitor identified by its GDI device name
// (e.g. "\\.\DISPLAY1"), with its HDR state and SDR content brightness.
// Windows' automatic color management on SDR monitors also reports advanced
// color as enabled; those report wideColorEnforced and are treated as SDR.
void ReadDisplayConfig(Display& display) {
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
        DISPLAYCONFIG_TARGET_DEVICE_NAME target{};
        target.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_TARGET_NAME;
        target.header.size = sizeof(target);
        target.header.adapterId = path.targetInfo.adapterId;
        target.header.id = path.targetInfo.id;
        if (DisplayConfigGetDeviceInfo(&target.header) == ERROR_SUCCESS &&
            target.monitorFriendlyDeviceName[0]) {
            std::wstring maker = Maker(target.monitorDevicePath);
            std::wstring model = target.monitorFriendlyDeviceName;
            // Alienware monitors report Dell's id.
            if (maker == L"Dell" && model.rfind(L"AW", 0) == 0)
                maker = L"Alienware";
            display.screens.emplace_back(std::move(maker), std::move(model));
            display.ports.push_back(PortName(target));
        }
        // A duplicated display: the first screen gives its color.
        if (display.screens.size() > 1)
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
    ReadDisplayConfig(d);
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
            a[i].screens != b[i].screens || a[i].hdr != b[i].hdr ||
            !EqualRect(&a[i].rect, &b[i].rect))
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
    if (HasMedia(pane) && path == pane.path && SameStamp(stamp, pane.stamp))
        return;
    if (pane.loading && path == pane.pendingPath &&
        SameStamp(stamp, pane.pendingStamp))
        return;
    // A file that failed to load is retried only after it changes.
    if (path == pane.failedPath && SameStamp(stamp, pane.failedStamp))
        return;
    if (IsVideoPath(path)) {
        // Played, not loaded: the renderer opens it (CreateVideo), and the
        // pane shows from its first frame.
        HidePane(pane);
        pane.FreeImage();
        pane.loading = false;
        if (GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) {
            pane.path.clear();
            pane.stamp = {};
            pane.failedPath = path;
            pane.failedStamp = stamp;
            Wh_Log(L"Unable to load the media for %s (not found): %s",
                   pane.display.name.c_str(), path.c_str());
            return;
        }
        pane.isVideo = true;
        pane.path = path;
        pane.stamp = stamp;
        pane.failedPath.clear();
        static_cast<Motion&>(pane) = Motion{};
        pane.cropX = pane.options.x;
        pane.cropY = pane.options.y;
        pane.retryRender = 0;
        pane.failures = 0;
        return;
    }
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
                    L"Unable to load the media for %s (unreadable or "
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
    // Device loss: the videos open again on the new device.
    if (g_videos)
        g_videos->clear();
    if (g_videoManager)
        g_videoManager->Release();
    g_videoManager = nullptr;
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
        // Video support lets Media Foundation decode videos on this device;
        // without it, images still draw.
        for (UINT flags : {UINT(D3D11_CREATE_DEVICE_BGRA_SUPPORT |
                               D3D11_CREATE_DEVICE_VIDEO_SUPPORT),
                           UINT(D3D11_CREATE_DEVICE_BGRA_SUPPORT)}) {
            D3D_FEATURE_LEVEL level{};
            hr = D3D11CreateDevice(nullptr, type, nullptr, flags, nullptr, 0,
                                   D3D11_SDK_VERSION, &g_d3dDevice, &level,
                                   nullptr);
            if (SUCCEEDED(hr))
                break;
        }
        if (SUCCEEDED(hr)) {
            if (type == D3D_DRIVER_TYPE_WARP)
                Wh_Log(L"Hardware Direct3D unavailable; using WARP");
            break;
        }
    }
    if (SUCCEEDED(hr)) {
        // Media Foundation's threads use the device too.
        ID3D10Multithread* multithread = nullptr;
        if (SUCCEEDED(g_d3dDevice->QueryInterface(IID_PPV_ARGS(&multithread)))) {
            multithread->SetMultithreadProtected(TRUE);
            multithread->Release();
        }
        hr = g_d3dDevice->QueryInterface(IID_PPV_ARGS(&g_dxgiDevice));
    }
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
// Opens a video file's pictures (not its sound), decoded on `manager`'s device.
HRESULT OpenReader(const std::wstring& path, IMFDXGIDeviceManager* manager,
                   IMFSourceReader** out) {
    IMFAttributes* attributes = nullptr;
    IMFByteStream* stream = nullptr;
    IMFMediaType* type = nullptr;
    IMFSourceReader* reader = nullptr;
    HRESULT hr = MFCreateAttributes(&attributes, 2);
    if (SUCCEEDED(hr))
        hr = attributes->SetUnknown(MF_SOURCE_READER_D3D_MANAGER, manager);
    // Converts what a decoder doesn't put out as NV12 (10-bit video, say).
    if (SUCCEEDED(hr))
        hr = attributes->SetUINT32(MF_SOURCE_READER_ENABLE_ADVANCED_VIDEO_PROCESSING, TRUE);
    if (SUCCEEDED(hr))
        hr = MFCreateFile(MF_ACCESSMODE_READ, MF_OPENMODE_FAIL_IF_NOT_EXIST,
                          MF_FILEFLAGS_NONE, path.c_str(), &stream);
    if (SUCCEEDED(hr))
        hr = MFCreateSourceReaderFromByteStream(stream, attributes, &reader);
    const DWORD all = static_cast<DWORD>(MF_SOURCE_READER_ALL_STREAMS);
    const DWORD video = static_cast<DWORD>(MF_SOURCE_READER_FIRST_VIDEO_STREAM);
    if (SUCCEEDED(hr))
        hr = reader->SetStreamSelection(all, FALSE);
    if (SUCCEEDED(hr))
        hr = reader->SetStreamSelection(video, TRUE);
    if (SUCCEEDED(hr))
        hr = MFCreateMediaType(&type);
    if (SUCCEEDED(hr))
        hr = type->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
    if (SUCCEEDED(hr))
        hr = type->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_NV12);
    if (SUCCEEDED(hr))
        hr = reader->SetCurrentMediaType(video, nullptr, type);
    if (type)
        type->Release();
    if (stream)
        stream->Release();
    if (attributes)
        attributes->Release();
    if (FAILED(hr) && reader) {
        reader->Release();
        reader = nullptr;
    }
    *out = reader;
    return hr;
}

// How a video's frames are to be read.
struct VideoFormat {
    VideoFrame look;  // Its area, turn and color.
    UINT32 width = 0, height = 0, stride = 0;
    LONGLONG length = 0;  // Of a frame, in 100 ns.
};
HRESULT ReadFormat(IMFSourceReader* reader, VideoFormat& format) {
    const DWORD video = static_cast<DWORD>(MF_SOURCE_READER_FIRST_VIDEO_STREAM);
    IMFMediaType* type = nullptr;
    HRESULT hr = reader->GetCurrentMediaType(video, &type);
    if (SUCCEEDED(hr))
        hr = MFGetAttributeSize(type, MF_MT_FRAME_SIZE, &format.width, &format.height);
    if (FAILED(hr)) {
        if (type)
            type->Release();
        return hr;
    }
    format.stride = MFGetAttributeUINT32(type, MF_MT_DEFAULT_STRIDE, format.width);
    // Decoders pad frames to whole blocks; this is the part to show.
    MFVideoArea area{};
    format.look.area = {0, 0, LONG(format.width), LONG(format.height)};
    if (SUCCEEDED(type->GetBlob(MF_MT_MINIMUM_DISPLAY_APERTURE,
                                reinterpret_cast<UINT8*>(&area), sizeof(area), nullptr)) &&
        area.Area.cx > 0 && area.Area.cy > 0) {
        LONG x = area.OffsetX.value, y = area.OffsetY.value;
        format.look.area = {x, y, x + area.Area.cx, y + area.Area.cy};
    }
    // Unlabeled: HD's colors, or SD's for small videos.
    UINT32 matrix = MFGetAttributeUINT32(type, MF_MT_YUV_MATRIX, MFVideoTransferMatrix_Unknown);
    bool sd = matrix == MFVideoTransferMatrix_BT601 ||
              (matrix == MFVideoTransferMatrix_Unknown &&
               format.look.area.bottom - format.look.area.top <= 576);
    bool full = MFGetAttributeUINT32(type, MF_MT_VIDEO_NOMINAL_RANGE, MFNominalRange_16_235) ==
                MFNominalRange_0_255;
    format.look.color = {};
    format.look.color.YCbCr_Matrix = sd ? 0 : 1;
    format.look.color.Nominal_Range = full ? D3D11_VIDEO_PROCESSOR_NOMINAL_RANGE_0_255
                                           : D3D11_VIDEO_PROCESSOR_NOMINAL_RANGE_16_235;
    UINT32 frames = 0, seconds = 0;
    format.length = 333333;
    if (SUCCEEDED(MFGetAttributeRatio(type, MF_MT_FRAME_RATE, &frames, &seconds)) && frames &&
        seconds)
        format.length = LONGLONG(1e7 * seconds / frames);
    // Held upright: the file says how far to turn it.
    UINT32 turn = MFGetAttributeUINT32(type, MF_MT_VIDEO_ROTATION, 0);
    type->Release();
    type = nullptr;
    if (!turn && SUCCEEDED(reader->GetNativeMediaType(video, 0, &type))) {
        turn = MFGetAttributeUINT32(type, MF_MT_VIDEO_ROTATION, 0);
        type->Release();
    }
    format.look.turn = turn == 90 || turn == 180 || turn == 270 ? int(turn) : 0;
    return S_OK;
}

// Copies a decoded picture into a frame of ours: the decoder needs its own
// textures back.
HRESULT CopyPicture(Video& video, const VideoFormat& format, IMFSample* sample,
                    VideoFrame& frame) {
    IMFMediaBuffer* buffer = nullptr;
    IMFDXGIBuffer* dxgi = nullptr;
    ID3D11Texture2D* picture = nullptr;
    ID3D11DeviceContext* context = nullptr;
    UINT slice = 0;
    D3D11_TEXTURE2D_DESC want{};
    HRESULT hr = sample->GetBufferByIndex(0, &buffer);
    const bool onGpu = SUCCEEDED(hr) && SUCCEEDED(buffer->QueryInterface(IID_PPV_ARGS(&dxgi)));
    if (onGpu) {
        hr = dxgi->GetResource(IID_PPV_ARGS(&picture));
        if (SUCCEEDED(hr))
            hr = dxgi->GetSubresourceIndex(&slice);
        if (SUCCEEDED(hr))
            picture->GetDesc(&want);
    } else {
        // Decoded on the CPU.
        want.Width = format.width;
        want.Height = format.height;
        want.Format = DXGI_FORMAT_NV12;
    }
    if (SUCCEEDED(hr) && frame.texture) {
        D3D11_TEXTURE2D_DESC have{};
        frame.texture->GetDesc(&have);
        if (have.Width != want.Width || have.Height != want.Height || have.Format != want.Format) {
            frame.texture->Release();
            frame.texture = nullptr;
        }
    }
    if (SUCCEEDED(hr) && !frame.texture) {
        want.MipLevels = want.ArraySize = want.SampleDesc.Count = 1;
        want.SampleDesc.Quality = 0;
        want.Usage = D3D11_USAGE_DEFAULT;
        want.CPUAccessFlags = want.MiscFlags = 0;
        // Either way the video processor can read it.
        for (UINT bind : {D3D11_BIND_DECODER, D3D11_BIND_RENDER_TARGET}) {
            want.BindFlags = bind;
            hr = video.device->CreateTexture2D(&want, nullptr, &frame.texture);
            if (SUCCEEDED(hr))
                break;
        }
    }
    if (SUCCEEDED(hr)) {
        video.device->GetImmediateContext(&context);
        if (onGpu) {
            context->CopySubresourceRegion(frame.texture, 0, 0, 0, 0, picture, slice, nullptr);
        } else {
            IMFMediaBuffer* whole = nullptr;
            BYTE* data = nullptr;
            DWORD size = 0;
            hr = sample->ConvertToContiguousBuffer(&whole);
            if (SUCCEEDED(hr))
                hr = whole->Lock(&data, nullptr, &size);
            if (SUCCEEDED(hr)) {
                if (size >= size_t(format.stride) * want.Height * 3 / 2)
                    context->UpdateSubresource(frame.texture, 0, nullptr, data, format.stride, 0);
                else
                    hr = MF_E_INVALIDMEDIATYPE;
                whole->Unlock();
            }
            if (whole)
                whole->Release();
        }
        context->Release();
    }
    if (picture)
        picture->Release();
    if (dxgi)
        dxgi->Release();
    if (buffer)
        buffer->Release();
    if (SUCCEEDED(hr)) {
        frame.area = format.look.area;
        frame.turn = format.look.turn;
        frame.color = format.look.color;
    }
    return hr;
}

// Waits until the decoder may make another frame; false once it's to stop.
bool WaitForRoom(Video& video) {
    HANDLE events[]{video.stop, video.room};
    for (;;) {
        AcquireSRWLockShared(&video.lock);
        bool room = video.made - std::max(video.shown, 0LL) < Video::kFrames;
        ReleaseSRWLockShared(&video.lock);
        if (room)
            return WaitForSingleObject(video.stop, 0) == WAIT_TIMEOUT;
        if (WaitForMultipleObjects(2, events, FALSE, INFINITE) != WAIT_OBJECT_0 + 1)
            return false;
    }
}

// Decodes the file over and over, a few frames ahead of the one on show,
// until told to stop. Frames carry the time they are due on a clock that
// only goes on: each play's follow the last one's.
HRESULT DecodeVideo(Video& video) {
    const DWORD stream = static_cast<DWORD>(MF_SOURCE_READER_FIRST_VIDEO_STREAM);
    IMFSourceReader* reader = nullptr;
    VideoFormat format;
    HRESULT hr = OpenReader(video.path, video.manager, &reader);
    if (SUCCEEDED(hr))
        hr = ReadFormat(reader, format);
    double base = 0;               // Where this play starts on the clock.
    LONGLONG first = -1, end = 0;  // Its first frame's time, and its length so far.
    while (SUCCEEDED(hr) && WaitForRoom(video)) {
        DWORD flags = 0;
        LONGLONG time = 0;
        IMFSample* sample = nullptr;
        hr = reader->ReadSample(stream, 0, nullptr, &flags, &time, &sample);
        if (SUCCEEDED(hr) && (flags & MF_SOURCE_READERF_ERROR))
            hr = E_FAIL;
        if (SUCCEEDED(hr) && (flags & MF_SOURCE_READERF_CURRENTMEDIATYPECHANGED))
            hr = ReadFormat(reader, format);
        if (SUCCEEDED(hr) && sample) {
            VideoFrame& frame = video.frames[video.made % Video::kFrames];
            hr = CopyPicture(video, format, sample, frame);
            if (SUCCEEDED(hr)) {
                LONGLONG length = 0;
                if (FAILED(sample->GetSampleDuration(&length)) || length <= 0)
                    length = format.length;
                if (first < 0)
                    first = time;
                frame.time = time;
                frame.due = base + (time - first) / 1e4;
                frame.length = length / 1e4;
                end = std::max(end, time - first + length);
                AcquireSRWLockExclusive(&video.lock);
                ++video.made;
                ReleaseSRWLockExclusive(&video.lock);
            }
        }
        if (sample)
            sample->Release();
        if (SUCCEEDED(hr) && (flags & MF_SOURCE_READERF_ENDOFSTREAM)) {
            if (first < 0) {
                hr = MF_E_INVALIDMEDIATYPE;  // Not one picture in it.
                break;
            }
            base += end / 1e4;
            first = -1;
            end = 0;
            PROPVARIANT start{};
            start.vt = VT_I8;
            if (FAILED(reader->SetCurrentPosition(GUID{}, start))) {
                // It can't go back: opened again.
                reader->Release();
                hr = OpenReader(video.path, video.manager, &reader);
                if (SUCCEEDED(hr))
                    hr = ReadFormat(reader, format);
            }
        }
    }
    if (reader)
        reader->Release();
    return hr;
}
DWORD WINAPI VideoThread(void* param) {
    auto& video = *static_cast<Video*>(param);
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    HRESULT hr = DecodeVideo(video);
    if (FAILED(hr))
        video.error = hr;
    if (SUCCEEDED(co))
        CoUninitialize();
    return 0;
}
HRESULT OpenVideo(Video& video) {
    HRESULT hr = S_OK;
    if (!g_videoManager) {
        hr = MFCreateDXGIDeviceManager(&g_videoToken, &g_videoManager);
        if (SUCCEEDED(hr))
            hr = g_videoManager->ResetDevice(g_d3dDevice, g_videoToken);
        if (FAILED(hr) && g_videoManager) {
            g_videoManager->Release();
            g_videoManager = nullptr;
        }
    }
    if (FAILED(hr))
        return hr;
    video.manager = g_videoManager;
    video.manager->AddRef();
    video.device = g_d3dDevice;
    video.device->AddRef();
    video.stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    video.room = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (video.stop && video.room)
        video.thread = CreateThread(nullptr, 0, VideoThread, &video, 0, nullptr);
    return video.thread ? S_OK : HRESULT_FROM_WIN32(GetLastError());
}

// Moves a playing video on to the frame due now; true if that's a new one.
// A frame that isn't decoded in time stops the clock until it is: a hitch
// holds the picture, and never makes it leap ahead to catch up.
bool NextFrame(Video& video, double now) {
    bool fresh = false;
    double clock = video.Step(now);
    AcquireSRWLockExclusive(&video.lock);
    long long next = video.shown + 1;
    if (video.waiting && next < video.made) {
        video.waiting = false;
        clock = video.Frame(next).due;
        video.SetClock(clock, now);
    }
    while (next < video.made && video.Frame(next).due <= clock) {
        video.shown = next++;
        fresh = true;
    }
    if (next == video.made && video.shown >= 0) {
        const VideoFrame& frame = video.Frame(video.shown);
        if (clock >= frame.due + frame.length)
            video.waiting = true;
    }
    ReleaseSRWLockExclusive(&video.lock);
    if (fresh)
        SetEvent(video.room);
    return fresh;
}

// Draws the frame on show into a pane's copy: its `from` part (0 to 1, as
// shown) onto `to`.
HRESULT DrawFrame(Video& video, ID3D11Texture2D* target, const D2D1_RECT_F& from, const RECT& to) {
    const VideoFrame& frame = video.Frame(video.shown);
    D3D11_TEXTURE2D_DESC source{}, out{};
    frame.texture->GetDesc(&source);
    target->GetDesc(&out);
    HRESULT hr = S_OK;
    if (!video.videoContext) {
        ID3D11DeviceContext* context = nullptr;
        video.device->GetImmediateContext(&context);
        hr = context->QueryInterface(IID_PPV_ARGS(&video.videoContext));
        context->Release();
    }
    if (SUCCEEDED(hr) && !video.videoDevice)
        hr = video.device->QueryInterface(IID_PPV_ARGS(&video.videoDevice));
    if (FAILED(hr))
        return hr;
    ID3D11VideoContext* context = video.videoContext;
    if (video.sourceWidth != source.Width || video.sourceHeight != source.Height)
        video.FreeProcessor();
    if (!video.processor) {
        D3D11_VIDEO_PROCESSOR_CONTENT_DESC content{};
        content.InputFrameFormat = D3D11_VIDEO_FRAME_FORMAT_PROGRESSIVE;
        content.InputFrameRate = content.OutputFrameRate = {60, 1};
        content.InputWidth = video.sourceWidth = source.Width;
        content.InputHeight = video.sourceHeight = source.Height;
        content.OutputWidth = out.Width;
        content.OutputHeight = out.Height;
        content.Usage = D3D11_VIDEO_USAGE_OPTIMAL_QUALITY;
        hr = video.videoDevice->CreateVideoProcessorEnumerator(&content, &video.enumerator);
        if (SUCCEEDED(hr))
            hr = video.videoDevice->CreateVideoProcessor(video.enumerator, 0, &video.processor);
        if (FAILED(hr)) {
            video.FreeProcessor();
            return hr;
        }
        context->VideoProcessorSetStreamFrameFormat(video.processor, 0,
                                                    D3D11_VIDEO_FRAME_FORMAT_PROGRESSIVE);
        // The picture as it is, without the driver's own touches to video.
        context->VideoProcessorSetStreamAutoProcessingMode(video.processor, 0, FALSE);
        D3D11_VIDEO_COLOR black{};
        black.RGBA.A = 1;
        context->VideoProcessorSetOutputBackgroundColor(video.processor, FALSE, &black);
        D3D11_VIDEO_PROCESSOR_COLOR_SPACE screen{};  // Full range RGB.
        context->VideoProcessorSetOutputColorSpace(video.processor, &screen);
    }
    ID3D11VideoProcessorInputView* input = nullptr;
    ID3D11VideoProcessorOutputView* output = nullptr;
    D3D11_VIDEO_PROCESSOR_INPUT_VIEW_DESC inputDesc{};
    inputDesc.ViewDimension = D3D11_VPIV_DIMENSION_TEXTURE2D;
    hr = video.videoDevice->CreateVideoProcessorInputView(frame.texture, video.enumerator,
                                                          &inputDesc, &input);
    D3D11_VIDEO_PROCESSOR_OUTPUT_VIEW_DESC outputDesc{};
    outputDesc.ViewDimension = D3D11_VPOV_DIMENSION_TEXTURE2D;
    if (SUCCEEDED(hr))
        hr = video.videoDevice->CreateVideoProcessorOutputView(target, video.enumerator,
                                                               &outputDesc, &output);
    if (SUCCEEDED(hr)) {
        // `from` in the picture as it is stored, before its turn.
        D2D1_RECT_F part = from;
        D3D11_VIDEO_PROCESSOR_ROTATION turn = D3D11_VIDEO_PROCESSOR_ROTATION_IDENTITY;
        if (frame.turn == 90) {
            turn = D3D11_VIDEO_PROCESSOR_ROTATION_90;
            part = {from.top, 1 - from.right, from.bottom, 1 - from.left};
        } else if (frame.turn == 180) {
            turn = D3D11_VIDEO_PROCESSOR_ROTATION_180;
            part = {1 - from.right, 1 - from.bottom, 1 - from.left, 1 - from.top};
        } else if (frame.turn == 270) {
            turn = D3D11_VIDEO_PROCESSOR_ROTATION_270;
            part = {1 - from.bottom, from.left, 1 - from.top, from.right};
        }
        const double w = frame.area.right - frame.area.left;
        const double h = frame.area.bottom - frame.area.top;
        RECT cut{frame.area.left + LONG(std::lround(part.left * w)),
                 frame.area.top + LONG(std::lround(part.top * h)),
                 frame.area.left + LONG(std::lround(part.right * w)),
                 frame.area.top + LONG(std::lround(part.bottom * h))};
        context->VideoProcessorSetStreamColorSpace(video.processor, 0, &frame.color);
        context->VideoProcessorSetStreamRotation(video.processor, 0, frame.turn != 0, turn);
        context->VideoProcessorSetStreamSourceRect(video.processor, 0, TRUE, &cut);
        context->VideoProcessorSetStreamDestRect(video.processor, 0, TRUE, &to);
        D3D11_VIDEO_PROCESSOR_STREAM stream{};
        stream.Enable = TRUE;
        stream.pInputSurface = input;
        hr = context->VideoProcessorBlt(video.processor, output, 0, 1, &stream);
    }
    if (output)
        output->Release();
    if (input)
        input->Release();
    return hr;
}

// Video media: a texture the size of the cache for `source` to read, filled
// from the file's shared frames (PumpVideos), opened by its first pane.
HRESULT CreateVideo(Pane& pane) {
    if (!g_mf)
        return E_NOTIMPL;  // Media Foundation didn't start.
    D3D11_TEXTURE2D_DESC desc{};
    desc.Width = static_cast<UINT>(pane.cacheWidth);
    desc.Height = static_cast<UINT>(pane.cacheHeight);
    desc.MipLevels = desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    HRESULT hr = g_d3dDevice->CreateTexture2D(&desc, nullptr, &pane.videoTexture);
    if (SUCCEEDED(hr)) {
        IDXGISurface* surface = nullptr;
        hr = pane.videoTexture->QueryInterface(IID_PPV_ARGS(&surface));
        if (SUCCEEDED(hr)) {
            auto properties = D2D1::BitmapProperties1(
                D2D1_BITMAP_OPTIONS_NONE,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE));
            hr = pane.context->CreateBitmapFromDxgiSurface(surface, properties,
                                                           &pane.source);
            surface->Release();
        }
    }
    if (FAILED(hr))
        return hr;
    if (!g_videos)
        return E_UNEXPECTED;
    for (auto& video : *g_videos)
        if (video->path == pane.path && SameStamp(video->stamp, pane.stamp)) {
            ++video->users;
            pane.video = video.get();
            return S_OK;
        }
    auto video = std::make_unique<Video>();
    video->path = pane.path;
    video->stamp = pane.stamp;
    hr = OpenVideo(*video);
    if (FAILED(hr))
        return hr;
    video->users = 1;
    pane.video = video.get();
    g_videos->push_back(std::move(video));
    return S_OK;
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
        hr = pane.isVideo
                 ? CreateVideo(pane)
                 : pane.context->CreateBitmap(
                       D2D1::SizeU(pane.cacheWidth, pane.cacheHeight),
                       pane.pixels, pane.cacheWidth * 4, properties,
                       &pane.source);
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
    if (!HasMedia(pane) || !pane.window || ClockMs() < pane.retryRender ||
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
    // A video shows from its first frame; PumpVideos asks again then.
    if (pane.isVideo && !pane.videoFrame) {
        pane.dirty = false;
        return false;
    }
    if (g_effect != fx::Kind::None && g_fxOn && !pane.paused)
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
        // The effect thread's newest piece for this monitor, taken (and
        // sent to the GPU) once per step, however fast this draws.
        bool fresh = pane.fxStep != g_fxSeen;
        if (fresh) {
            AcquireSRWLockShared(&g_fxLock);
            if (pane.fxIndex < g_fxOut.size())
                pane.fxPatch = g_fxOut[pane.fxIndex];
            pane.fxKind = g_fxKind;
            ReleaseSRWLockShared(&g_fxLock);
            pane.fxStep = g_fxSeen;
        }
        picture = pane.fxLayer.Apply(
            pane.context, placed, pane.fxPatch, pane.fxKind,
            D2D1::Matrix3x2F::Translation(-float(pane.display.rect.left),
                                          -float(pane.display.rect.top)),
            fresh);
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

// Where a video lands in the pane's cache: filled like an image
// (DecodeImage), over the canvas when spanned, else over the cache.
void FitVideo(const Pane& pane,
              DWORD videoWidth,
              DWORD videoHeight,
              D2D1_RECT_F& from,
              RECT& to) {
    const bool span = pane.spanned;
    const double fitWidth = span ? pane.canvasWidth : pane.cacheWidth;
    const double fitHeight = span ? pane.canvasHeight : pane.cacheHeight;
    const double scale =
        std::max(fitWidth / videoWidth, fitHeight / videoHeight);
    const double w = videoWidth * scale, h = videoHeight * scale;
    // The video's corner in the cache.
    const double left = (fitWidth - w) / 2 - (span ? pane.canvasX : 0);
    const double top =
        (fitHeight - h) * (span ? 1.0 / 3 : 0.5) - (span ? pane.canvasY : 0);
    const double x0 = std::max(0.0, left), y0 = std::max(0.0, top);
    const double x1 = std::min<double>(pane.cacheWidth, left + w);
    const double y1 = std::min<double>(pane.cacheHeight, top + h);
    to = {LONG(std::lround(x0)), LONG(std::lround(y0)), LONG(std::lround(x1)),
          LONG(std::lround(y1))};
    from = {float((x0 - left) / w), float((y0 - top) / h),
            float((x1 - left) / w), float((y1 - top) / h)};
}

// A video failed: its panes show the Windows wallpaper, and like an image
// that fails to load, the file is retried once it changes.
void FailVideo(Video* video) {
    HRESULT error = video->error;
    for (auto& pane : *g_panes) {
        if (pane->video != video)
            continue;
        Wh_Log(L"Unable to play the media for %s (0x%08lX): %s",
               pane->display.name.c_str(), static_cast<unsigned long>(error),
               pane->path.c_str());
        pane->failedPath = pane->path;
        pane->failedStamp = pane->stamp;
        HidePane(*pane);
        pane->FreeImage();  // The last one closes the video.
        pane->path.clear();
        pane->stamp = {};
    }
}

// Plays each video while a monitor shows it, and copies each new frame into
// the caches of the panes that show it. Returns true while one plays.
bool PumpVideos(bool haveCursor) {
    if (!g_videos || g_videos->empty() || !g_panes)
        return false;
    bool anyPlaying = false;
    const double now = ClockMs();
    std::vector<Video*> videos;
    for (auto& video : *g_videos)
        videos.push_back(video.get());
    for (Video* video : videos) {
        if (FAILED(video->error)) {
            // The GPU device went, and the decoder with it: every video
            // plays on once there is a new one.
            HRESULT reason = g_d3dDevice ? g_d3dDevice->GetDeviceRemovedReason() : S_OK;
            if (FAILED(reason)) {
                HandleDeviceLoss(reason);  // Closes every video.
                return false;
            }
            FailVideo(video);  // Closes it.
            continue;
        }
        // It holds while every monitor showing it is paused, and on the
        // secure desktop (locked, or a UAC prompt), where there is no cursor.
        bool play = false;
        if (haveCursor)
            for (auto& pane : *g_panes)
                if (pane->video == video && pane->window && !pane->paused)
                    play = true;
        if (play != video->playing) {
            // Its clock stops where it is, and goes on from there.
            video->SetClock(video->position, now);
            video->playing = play;
        }
        anyPlaying = anyPlaying || play;
        if (play)
            NextFrame(*video, now);
        if (video->shown < 0)
            continue;
        const VideoFrame& frame = video->Frame(video->shown);
        for (auto& pane : *g_panes) {
            if (pane->video != video || pane->paused ||
                (pane->videoFrame && pane->videoTime == frame.time))
                continue;
            D2D1_RECT_F from{};
            RECT to{};
            FitVideo(*pane, frame.Width(), frame.Height(), from, to);
            HRESULT hr = DrawFrame(*video, pane->videoTexture, from, to);
            if (FAILED(hr)) {
                if (IsDeviceLost(hr)) {
                    HandleDeviceLoss(hr);  // Closes every video.
                    return false;
                }
                video->error = hr;
                break;
            }
            pane->videoFrame = true;
            pane->videoTime = frame.time;
            pane->dirty = true;
        }
    }
    return anyPlaying;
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
        if (HasMedia(*p) && p->window && !p->paused) {
            live = true;
            break;
        }
    // The mouse effect: one surface over every monitor, stepped by the
    // effect thread (see FxThread) and drawn by each pane while it shows.
    if (g_effect != fx::Kind::None && !IsRectEmpty(&g_canvasRect) && StartFx()) {
        // Paused: no time passes and the pointer is dropped, so its next
        // move doesn't stir a line from where it was. A pointer over a
        // paused monitor doesn't stir it.
        FxPoint point{double(cursor.x), double(cursor.y), live ? elapsed / 1000.0 : 0,
                      live && haveCursor};
        if (active)
            for (const auto& p : *g_panes)
                if (p->paused && p->display.name == active->name) {
                    point.valid = false;
                    break;
                }
        static std::vector<RECT> rects;  // This thread's; kept for its memory.
        rects.clear();
        for (auto& p : *g_panes) {
            p->fxIndex = rects.size();
            rects.push_back(p->display.rect);
        }
        FxConfig want{g_effect, g_canvasRect, g_effectStrength, g_effectQuality, g_effectColors};
        AcquireSRWLockExclusive(&g_fxLock);
        if (!g_fxWant.Same(want))
            g_fxWant = want;
        if (!SameRects(g_fxRects, rects))
            g_fxRects = rects;
        if (g_fxIn.size() < 64) {
            g_fxIn.push_back(point);
        } else {
            point.dt += g_fxIn.back().dt;  // It's behind: the latest, all the time.
            g_fxIn.back() = point;
        }
        unsigned step = g_fxStep;
        bool effectActive = g_fxActive;
        ReleaseSRWLockExclusive(&g_fxLock);
        SetEvent(g_fxWake);
        // Redraw when it moved on (60 steps a second) or just settled.
        if (step != g_fxSeen || effectActive != g_fxOn) {
            g_fxSeen = step;
            g_fxOn = effectActive;
            for (auto& p : *g_panes)
                if (HasMedia(*p) && p->window && !p->paused)
                    p->dirty = true;
        }
        // Frozen while every monitor is paused: nothing to draw, the loop rests.
        moving = moving || (live && effectActive);
    } else if (g_fxThread || g_fxOn) {
        StopFx();  // Off: its thread and memory go.
        for (auto& p : *g_panes)
            p->dirty = true;
    }
    if (g_canvas && haveCursor && live) {
        if (active)
            AcceptInput(g_canvasMotion, g_canvasOptions, nx, ny);
        canvasChanged = Advance(g_canvasMotion, g_canvasOptions, elapsed);
        moving = moving || canvasChanged ||
                 StillMoving(g_canvasMotion, g_canvasOptions);
    }
    const bool playing = PumpVideos(haveCursor);
    for (auto& p : *g_panes) {
        if (!HasMedia(*p) || !p->window)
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
    // A playing video is looked at every frame for its next one.
    return moving || playing ? Activity::Moving
           : animatable      ? Activity::Idle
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
    g_canvas = WantsCanvas(span || SpansMedia());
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
        Wh_Log(L"Monitors: %s, wallpaper %s, Windows wallpaper %s, "
               L"bounds=(%ld,%ld,%ld,%ld)",
               g_canvas ? L"one canvas" : L"separate",
               SpansMedia() ? L"one media across all monitors"
               : g_wallpaperMode == Wallpaper::Each ? L"one media per monitor"
                                                    : L"Windows'",
               g_span ? L"spanned" : L"per monitor", g_canvasRect.left,
               g_canvasRect.top, g_canvasRect.right, g_canvasRect.bottom);
        // Settings per monitor first: spanned media needs the largest
        // travel to size the shared canvas.
        const std::vector<std::wstring> media = AssignMedia(layout);
        const std::vector<Options> motion = MotionFor(layout);
        const std::vector<size_t> order = DisplayOrder(layout);
        std::vector<size_t> number(layout.size());
        for (size_t n = 0; n < order.size(); ++n)
            number[order[n]] = n + 1;
        std::vector<std::pair<const Display*, Options>> planned;
        int marginX = 0, marginY = 0;
        for (size_t i = 0; i < layout.size(); ++i) {
            const Display& d = layout[i];
            Wh_Log(
                L"%s: %s, rect=(%ld,%ld,%ld,%ld), id=%s, hdr=%d, "
                L"sdrWhite=%lu nits, media=%s",
                Label(number[i], d).c_str(), d.name.c_str(), d.rect.left,
                d.rect.top, d.rect.right, d.rect.bottom, d.id.c_str(),
                d.hdr ? 1 : 0,
                static_cast<unsigned long>(d.sdrWhiteLevel * 80 / 1000),
                media[i].empty() ? L"(Windows wallpaper)" : media[i].c_str());
            Options options = motion[i];
            if (!options.enabled)
                continue;
            if (g_canvas)
                options = g_canvasOptions;
            options.image = media[i];
            if (SpansMedia() || (g_span && options.image.empty())) {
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
            p->spanned = SpansMedia() || (g_span && options.image.empty());
            // A monitor with its own media has nothing shared to line up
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

// ---------------------------------------------------------------------------
// Signing in: the handoff with a lock screen mod (Lock Screen All Monitors).
// That mod keeps its lock media over the desktop as it comes on and asks;
// this answers once every monitor here shows a fresh frame, and the lock
// media fades out over a finished wallpaper. Nothing asks: nothing happens.

constexpr wchar_t kHandoffMap[] = L"Local\\WindhawkUnlockHandoff";
constexpr wchar_t kHandoffAsk[] = L"Local\\WindhawkUnlockHandoffAsk";
struct UnlockHandoff {
    LONG version;        // 1.
    LONG asked;          // Counted up by the lock screen side at each ask.
    LONG answered;       // Set to `asked` here once drawn.
    DWORD wallpaperPid;  // This process while it runs, else 0.
};
HANDLE g_handoffMap = nullptr, g_handoffAsk = nullptr;
UnlockHandoff* g_handoff = nullptr;
LONG g_handoffPending = 0;  // The ask being answered; 0: none.
double g_handoffSince = 0;

void CloseHandoff() {
    if (g_handoff) {
        InterlockedCompareExchange(reinterpret_cast<LONG*>(&g_handoff->wallpaperPid), 0,
                                   LONG(GetCurrentProcessId()));
        UnmapViewOfFile(g_handoff);
    }
    for (HANDLE* h : {&g_handoffMap, &g_handoffAsk})
        if (*h) {
            CloseHandle(*h);
            *h = nullptr;
        }
    g_handoff = nullptr;
    g_handoffPending = 0;
}

void OpenHandoff() {
    g_handoffMap = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0,
                                      sizeof(UnlockHandoff), kHandoffMap);
    if (g_handoffMap)
        g_handoff = static_cast<UnlockHandoff*>(
            MapViewOfFile(g_handoffMap, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, sizeof(UnlockHandoff)));
    if (g_handoff)
        g_handoffAsk = CreateEventW(nullptr, FALSE, FALSE, kHandoffAsk);
    if (!g_handoffAsk) {
        Wh_Log(L"Sign-in handoff unavailable, error=%lu", GetLastError());
        CloseHandoff();
        return;
    }
    // Nothing from before counts as asked.
    InterlockedExchange(&g_handoff->answered, InterlockedCompareExchange(&g_handoff->asked, 0, 0));
    InterlockedExchange(&g_handoff->version, 1);
    InterlockedExchange(reinterpret_cast<LONG*>(&g_handoff->wallpaperPid),
                        LONG(GetCurrentProcessId()));
}

// Asked: which monitors a fullscreen app covers now (the lock screen gone),
// and every monitor drawn again.
void TakeHandoffAsk() {
    if (!g_handoff || !g_panes)
        return;
    LONG asked = InterlockedCompareExchange(&g_handoff->asked, 0, 0);
    if (asked == InterlockedCompareExchange(&g_handoff->answered, 0, 0))
        return;
    g_handoffPending = asked;
    g_handoffSince = ClockMs();
    UpdatePause();
    for (auto& p : *g_panes)
        p->dirty = true;
}

// After each frame: answered once every monitor with media here, not paused,
// has drawn since the ask, with this desktop on screen (2 s at most).
void AnswerHandoff() {
    if (!g_handoffPending || !g_handoff)
        return;
    POINT cursor;
    bool ready = GetCursorPos(&cursor) != FALSE;  // Fails on the secure desktop.
    if (g_panes)
        for (auto& p : *g_panes)
            if (ready && HasMedia(*p) && p->window && !p->paused &&
                (p->dirty || !p->shown || (p->isVideo && !p->videoFrame)))
                ready = false;
    double waited = ClockMs() - g_handoffSince;
    if (!ready && waited < 2000)
        return;
    InterlockedExchange(&g_handoff->answered, g_handoffPending);
    g_handoffPending = 0;
    Wh_Log(L"Signing in: the wallpaper %s %.0f ms after the lock screen asked",
           ready ? L"drawn" : L"still not drawn", waited);
}

DWORD WINAPI RenderThread(void*) {
    HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    g_mf = SUCCEEDED(MFStartup(MF_VERSION, MFSTARTUP_LITE));
    if (!g_mf)
        Wh_Log(L"Media Foundation unavailable; videos are not played");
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
    g_videos.emplace();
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
            Wh_Log(L"Loader thread unavailable; media loads synchronously");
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
            OpenHandoff();
            HANDLE events[]{g_stop, g_settingsEvent, frameTimer, g_loadDone, g_handoffAsk};
            const DWORD kEventCount = g_handoffAsk ? 5 : 4;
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
                if (wait == WAIT_OBJECT_0 + 4) {
                    // The lock screen mod asks (signing in): a frame now.
                    TakeHandoffAsk();
                    nextFrame = ClockMs();
                    if (!ArmFrameTimer(frameTimer, nextFrame))
                        break;
                }
                if (wait == WAIT_OBJECT_0 + 2) {
                    Activity activity = Tick();
                    AnswerHandoff();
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
        CloseHandoff();
        StopLoader();
        StopFx();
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
    g_videos.reset();
    if (g_mf)
        MFShutdown();
    g_mf = false;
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

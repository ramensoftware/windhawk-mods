// ==WindhawkMod==
// @id              overhaulded-desktop-grid
// @name            Overhaulded Desktop Grid
// @description     Shows a proximity-based drop grid while dragging desktop icons, with icon settling and tilt animations.
// @version         1.0.11
// @author          IMiloDev
// @github          https://github.com/IMiloDev
// @homepage        https://github.com/IMiloDev/Overhaulded-Desktop-Grid
// @include         explorer.exe
// @compilerOptions -lcomctl32 -ld2d1 -ld3d11 -ldxgi -ldcomp -lgdi32 -luser32 -luuid -lole32 -lshell32 -lwindowscodecs
// ==/WindhawkMod==
// ==WindhawkModReadme==
/*
# Overhaulded Desktop Grid

A visual enhancement for the Windows desktop, bringing a more dynamic and polished experience to desktop icon management.

Modern Desktop Environment Manage introduces an interactive desktop grid, visual drop-target feedback, and smooth icon settling animations — while keeping the familiar Windows desktop workflow.

You can also [see the original repo here.](https://github.com/IMiloDev/Overhaulded-Desktop-Grid)

![Modern Desktop Environment Manage](https://raw.githubusercontent.com/IMiloDev/Overhaulded-Desktop-Grid/main/assets/thumbnail.png)

**Designed to make the Windows desktop feel more responsive, organized, and alive.**

---

## Features

### Desktop Grid

An interactive grid that enhances the desktop icon arrangement experience.

- Fixed grid that remains independent of the dragged icon.
- Dynamic cell highlighting based on cursor proximity.
- Visual feedback for folder and occupied cells.
- Support for dragging multiple selected icons while preserving their relative positions.

### Icon Settling

Smooth animations that help desktop icons settle into their new positions.

- Animated icon repositioning.
- Approximately 60 FPS animation target.
- Configurable animation duration and frame rate.
- Designed to preserve the native Windows desktop interaction model.

### Visual Effects

Subtle visual details that give the desktop a more refined appearance.

- Translucent grid cells.
- Folder and occupied-cell highlighting.
- Subtle icon tilt during dragging.
- Smooth visual transitions.

---

## Preview

![Desktop Grid preview](https://raw.githubusercontent.com/IMiloDev/Overhaulded-Desktop-Grid/main/assets/Icon_Drag.webp)
 **Icon Dragging**

![Color Scheme preview](https://raw.githubusercontent.com/IMiloDev/Overhaulded-Desktop-Grid/main/assets/Colorsheme.png)

**Color Scheme** 

- 🟥 **Red:** Recycle Bin
- 🟨 **Yellow:** Cell occupied by a folder
- 🟦 **Blue:** Cell occupied by another item

---

## License

See the [LICENSE](https://github.com/IMiloDev/Overhaulded-Desktop-Grid?tab=MIT-1-ov-file) file for the complete license text.

![TheFirstLastLarp](https://raw.githubusercontent.com/IMiloDev/Overhaulded-Desktop-Grid/main/assets/Anothershit.gif)
*/
// ==/WindhawkModReadme==
// ==WindhawkModSettings==
/*
- DesktopGrid:
  - EnableDesktopGrid: true
    $name: Enable Desktop Grid
    $description: Show the proximity-based desktop grid while dragging icons.
  - EnableDesktopBlur: false
    $name: Enable Desktop Blur
    $description: Apply subtle Gaussian blur to the desktop background while keeping desktop icons above it
  - DarkenOnGrab: false
    $name: Darken On Grab
    $description: Briefly darken the desktop before the blur appears when you grab an icon.
  - DesktopBlurAmount: 5
    $name: Desktop Blur Amount
    $description: Adjust the subtle Gaussian blur strength applied behind desktop icons.
    #! $min: 0
    #! $max: 20
    #! $format: slider
  - GridOpacity: 100
    $name: Grid Opacity
    $description: Adjust the opacity of the grid highlights.
    #! $min: 0
    #! $max: 100
    #! $format: slider
  - FolderHighlight: true
    $name: Folder Highlight
    $description: Highlight folders as special drop targets.
  - OccupiedCellHighlight: true
    $name: Occupied Cell Highlight
    $description: Highlight cells occupied by desktop items.
- DragAndDrop:
  - IconTilt: true
    $name: Icon Tilt
    $description: Apply subtle directional tilt to the native drag image.
- Animations:
  - EnableCancelAnimation: true
    $name: Cancel Animation
    $description: Fade the dragged icon and desktop grid when a drag operation is cancelled.
- IconSettling:
  - EnableIconSettling: true
    $name: Enable Icon Settling
    $description: Animate icons into their final grid positions after dropping them on the desktop.
  - IconSettleDuration: 260
    $name: Animation Duration
    $description: Duration of the icon settling animation in milliseconds.
    #! $min: 100
    #! $max: 1000
    #! $format: slider
  - IconSettleFrameRate: '60'
    $name: Animation Frame Rate
    $description: Target frame rate for the icon settling animation.
    $options:
    - '30': 30 FPS
    - '60': 60 FPS
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <commctrl.h>
#include <shellapi.h>
#include <d2d1.h>
#include <d2d1_1.h>
#include <wincodec.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <dcomp.h>
#include <ole2.h>
#include <exdisp.h>
#include <shlobj.h>
#include <knownfolders.h>

#ifndef ABM_GETAUTOHIDEBAREX
#define ABM_GETAUTOHIDEBAREX 0x0000000B
#endif

#include <algorithm>
#include <atomic>
#include <cmath>
#include <climits>
#include <cstdint>
#include <vector>
#include <string>

namespace {

constexpr UINT_PTR kSubclassId = 0x4F444747;
constexpr float kGridFrostedFadeInDurationMs = 220.0f;

float SmoothStep(float value);
constexpr int kFrameIntervalMs = 16;
constexpr LONGLONG kIconSettleFrameInterval100ns = 166667;
#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif
constexpr uint64_t kGpuSurfacePixelLimit = 16777216ull;
constexpr float kVisibleRadiusCells = 3.25f * 0.93f * 0.95f;
constexpr int kVisibleRadiusBounds = 3;
constexpr float kCornerScale = 0.23f;
constexpr float kBorderScale = 1.35f;
constexpr float kGridVerticalOffsetCells = 0.08f;
constexpr float kTargetHysteresisPixels = 5.0f;


constexpr float kTiltMaxDegrees = 10.0f;
constexpr float kTiltVelocityRefPxPerSec = 1600.0f;
constexpr float kTiltVelocityTauSec = 0.04f;
constexpr float kTiltStiffness = 170.0f;
constexpr float kTiltDamping = 24.0f;
constexpr float kTiltIdentityDegrees = 0.05f;


constexpr float kAppearMs = 200.0f;
constexpr float kAppearStaggerMs = 40.0f;
constexpr float kSettleMs = 300.0f;
constexpr int kDefaultIconSettleMs = 260;
constexpr float kWhiteboardFadeMs = 300.0f;
constexpr float kFolderDropAnimationMs = 560.0f;
constexpr ULONGLONG kReleaseHoldMs = 820;
constexpr ULONGLONG kHideDroppedItemsMaxMs =
    static_cast<ULONGLONG>(kFolderDropAnimationMs) + 250;

struct Dib {
    HBITMAP bitmap = nullptr;
    HDC dc = nullptr;
    void* bits = nullptr;
    int width = 0;
    int height = 0;

    bool Create(int w, int h) {
        Destroy();
        width = w;
        height = h;

        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = w;
        bmi.bmiHeader.biHeight = -h;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        HDC screen = GetDC(nullptr);
        bitmap = CreateDIBSection(screen, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        ReleaseDC(nullptr, screen);
        if (!bitmap || !bits) {
            Destroy();
            return false;
        }

        dc = CreateCompatibleDC(nullptr);
        if (!dc) {
            Destroy();
            return false;
        }
        SelectObject(dc, bitmap);
        return true;
    }

    void Destroy() {
        if (dc) DeleteDC(dc);
        if (bitmap) DeleteObject(bitmap);
        bitmap = nullptr;
        dc = nullptr;
        bits = nullptr;
        width = height = 0;
    }
};

std::atomic<HWND> g_defView{nullptr};
std::atomic<HWND> g_listView{nullptr};
std::atomic<bool> g_defViewSubclassed{false};
std::atomic<bool> g_wallpaperCacheInvalidated{false};
std::atomic<bool> g_dragActive{false};
std::atomic<bool> g_hideDroppedItems{false};
std::atomic<ULONGLONG> g_hideStartTick{0};
std::vector<int> g_suppressedDesktopIndices;
int g_suppressedItemCount = 0;
std::atomic<bool> g_running{true};
HANDLE g_wakeEvent = nullptr;          // auto-reset; wakes the render thread
bool g_rendererReady = false;          // only touched by the render thread
std::vector<RECT> g_dragWorkAreas;     // protected by g_dragStateLock
UINT g_iconSettleFrameMessage = 0;     // registered in Wh_ModInit

void WakeRenderThread() {
    HANDLE e = g_wakeEvent;
    if (e) SetEvent(e);
}
std::atomic<int> g_dragButton{VK_LBUTTON};
std::atomic<ULONGLONG> g_releaseTick{0};
std::atomic<bool> g_freePlacementMode{false};
std::atomic<bool> g_whiteboardDrawn{false};
std::atomic<bool> g_desktopGridEnabled{true};
std::atomic<int> g_gridOpacity{100};
std::atomic<bool> g_desktopBlurEnabled{false};
std::atomic<int> g_desktopBlurAmount{5};
std::atomic<bool> g_darkenOnGrab{false};
std::atomic<bool> g_folderHighlightEnabled{true};
std::atomic<bool> g_occupiedCellHighlightEnabled{true};
std::atomic<bool> g_iconTiltEnabled{true};
std::atomic<bool> g_iconSettlingEnabled{true};
std::atomic<int> g_iconSettleDurationMs{kDefaultIconSettleMs};
std::atomic<int> g_iconSettleFrameRate{60};

HANDLE g_worker = nullptr;
HWND g_overlay = nullptr;
HINSTANCE g_overlayModuleInstance = nullptr;
bool g_overlayClassRegistered = false;
constexpr wchar_t kOverlayWindowClassName[] = L"OverhauldedDesktopGridOverlay";
Dib g_surface;
int g_surfaceWidth = 0;
int g_surfaceHeight = 0;
POINT g_whiteboardOrigin = {};
int g_whiteboardWidth = 0;
int g_whiteboardHeight = 0;
std::vector<RECT> g_whiteboardWorkAreas;
ULONGLONG g_whiteboardAreaCheckTick = 0;

ID2D1Factory* g_d2dFactory = nullptr;
ID2D1Factory1* g_d2dFactory1 = nullptr;
ID2D1RenderTarget* g_d2dTarget = nullptr;
ID2D1DCRenderTarget* g_d2dDcTarget = nullptr;
ID2D1Device* g_d2dDevice = nullptr;
ID2D1DeviceContext* g_d2dContext = nullptr;
ID2D1Bitmap1* g_gpuTargetBitmap = nullptr;
ID3D11Device* g_d3dDevice = nullptr;
ID3D11DeviceContext* g_d3dContext = nullptr;
IDXGISwapChain1* g_swapChain = nullptr;
IDCompositionDevice* g_compositionDevice = nullptr;
IDCompositionTarget* g_compositionTarget = nullptr;
IDCompositionVisual* g_compositionVisual = nullptr;
ID2D1SolidColorBrush* g_fillBrush = nullptr;
ID2D1SolidColorBrush* g_borderBrush = nullptr;
bool g_gpuRenderer = false;
int g_gpuSurfaceWidth = 0;
int g_gpuSurfaceHeight = 0;
UINT g_gpuMaxSurfaceDimension = 0;
bool g_hasLastScene = false;
bool g_lastFrameWasAnimated = false;
uint64_t g_lastSceneHash = 0;
unsigned g_lastSceneGeneration = 0;
POINT g_lastOverlayOrigin = {};
int g_lastOverlayWidth = 0;
int g_lastOverlayHeight = 0;
bool g_overlayPositionValid = false;


constexpr wchar_t kGridFrostedHostClass[] = L"OverhauldedGridWallpaperBlurHost";
UINT g_gridFrostedHostCommandMessage = 0;

enum class GridFrostedHostCommandType : UINT {
    Create, Destroy, PositionAndShow, Hide
};

struct GridFrostedHostCommand {
    GridFrostedHostCommandType type;
    HWND parent = nullptr;
    HWND host = nullptr;
    HWND insertAfter = HWND_TOP;
    HWND wallpaperWorker = nullptr;
    HINSTANCE module = nullptr;
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;
    bool success = false;
    bool reorderWallpaperWorker = false;
};

LRESULT HandleGridFrostedHostCommand(HWND hwnd, LPARAM lParam);

bool DispatchGridFrostedHostCommand(HWND desktopView, GridFrostedHostCommand& command) {
    if (!desktopView || !IsWindow(desktopView) || !g_gridFrostedHostCommandMessage)
        return false;
    SendMessageW(desktopView, g_gridFrostedHostCommandMessage,
        0, reinterpret_cast<LPARAM>(&command));
    return command.success;
}

bool DispatchGridFrostedHostWindowCommand(HWND host, GridFrostedHostCommand& command) {
    if (!host || !IsWindow(host) || !g_gridFrostedHostCommandMessage)
        return false;
    SendMessageW(host, g_gridFrostedHostCommandMessage,
        0, reinterpret_cast<LPARAM>(&command));
    return command.success;
}

LRESULT CALLBACK GridFrostedHostWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == g_gridFrostedHostCommandMessage)
        return HandleGridFrostedHostCommand(hwnd, lParam);
    if (message == WM_NCHITTEST) return HTTRANSPARENT;
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

struct DesktopWallpaperTarget {
    HWND parent = nullptr;
    HWND desktopView = nullptr;
    HWND wallpaperWorker = nullptr;
    bool raisedDesktop = false;
};

DesktopWallpaperTarget FindDesktopWallpaperTarget(HWND desktopView) {
    DesktopWallpaperTarget target = {};
    if (!desktopView || !IsWindow(desktopView)) return target;

    HWND desktopParent = GetParent(desktopView);
    if (!desktopParent || !IsWindow(desktopParent)) return target;

    wchar_t parentClass[64] = {};
    GetClassNameW(desktopParent, parentClass, ARRAYSIZE(parentClass));

    if (wcscmp(parentClass, L"Progman") == 0) {
        target.desktopView = desktopView;
        target.raisedDesktop =
            (GetWindowLongPtrW(desktopParent, GWL_EXSTYLE) & WS_EX_NOREDIRECTIONBITMAP) != 0;

        if (target.raisedDesktop) {
            target.parent = desktopParent;
            HWND worker = FindWindowExW(desktopParent, desktopView,
                L"WorkerW", nullptr);
            if (!FindWindowExW(desktopParent, nullptr, L"WorkerW", nullptr)) {
                // Mensaje no documentado: pide la capa de fondo separada.
                DWORD_PTR result = 0;
                SendMessageTimeoutW(desktopParent, 0x052C, 0xD, 0x1,
                    SMTO_ABORTIFHUNG | SMTO_NORMAL, 1000, &result);
                worker = FindWindowExW(desktopParent, nullptr, L"WorkerW", nullptr);
            }
            target.wallpaperWorker = worker && IsWindow(worker) ? worker : nullptr;
            return target;
        }

        HWND worker = FindWindowExW(nullptr, desktopParent, L"WorkerW", nullptr);
        if (worker && IsWindow(worker)) {
            target.parent = worker;
            target.wallpaperWorker = worker;
        }
        return target;
    }

    if (wcscmp(parentClass, L"WorkerW") == 0) {
        HWND wallpaperWorker = FindWindowExW(nullptr, desktopParent,
            L"WorkerW", nullptr);
        if (wallpaperWorker && IsWindow(wallpaperWorker)) {
            target.parent = wallpaperWorker;
            target.desktopView = desktopView;
            target.wallpaperWorker = wallpaperWorker;
            target.raisedDesktop = false;
        }
    }

    return target;
}

class GridFrostedHost {
public:
    HWND Window() const { return host_; }

    // True while more frames are needed to finish the fade-in.
    bool IsFadingIn() const {
        return shown_ && GetTickCount64() - fadeStartTick_ < 250;
    }

    bool PrepareWallpaperForCursor(POINT cursor, float blurAmount,
                                   HMONITOR& monitor, RECT& rect,
                                   int& width, int& height, int& radius) {
        if (blurAmount < 0.5f) return false;
        monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi = {};
        mi.cbSize = sizeof(mi);
        if (!monitor || !GetMonitorInfoW(monitor, &mi)) return false;
        rect = mi.rcMonitor;
        width = rect.right - rect.left;
        height = rect.bottom - rect.top;
        if (width <= 0 || height <= 0 ||
            static_cast<uint64_t>(width) * height > 16777216ull) return false;
        radius = std::clamp(static_cast<int>(std::lround(blurAmount)), 0, 20);
        wchar_t wallpaper[MAX_PATH] = {};
        if (!SystemParametersInfoW(SPI_GETDESKWALLPAPER, ARRAYSIZE(wallpaper),
                wallpaper, 0) || !wallpaper[0]) return false;
        FILETIME writeTime = {};
        WIN32_FILE_ATTRIBUTE_DATA fileInfo = {};
        if (GetFileAttributesExW(wallpaper, GetFileExInfoStandard, &fileInfo))
            writeTime = fileInfo.ftLastWriteTime;
        const bool wallpaperChanged = wallpaperPath_ != wallpaper ||
            CompareFileTime(&wallpaperWriteTime_, &writeTime) != 0 ||
            g_wallpaperCacheInvalidated.exchange(false);
        if (wallpaperChanged) {
            pixelsReady_ = false;
            failedWallpaperPath_.clear();
            failedWallpaperWriteTime_ = {};
            wallpaperPath_ = wallpaper;
            wallpaperWriteTime_ = writeTime;
        }
        const bool rebuild = monitor_ != monitor ||
            memcmp(&lastRect_, &rect, sizeof(rect)) != 0 ||
            radius != lastRadius_ || !pixelsReady_;
        if (!rebuild) return true;
        if (!BuildWallpaper(width, height, radius, wallpaper, writeTime)) return false;
        if (sourceBitmap_) { sourceBitmap_->Release(); sourceBitmap_ = nullptr; }
        sourceBitmapWidth_ = sourceBitmapHeight_ = 0;
        monitor_ = monitor;
        lastRect_ = rect;
        lastRadius_ = radius;
        return true;
    }

    bool Prewarm(POINT cursor, float blurAmount) {
        HMONITOR monitor = nullptr;
        RECT rect = {};
        int width = 0, height = 0, radius = 0;
        if (!PrepareWallpaperForCursor(cursor, blurAmount,
                monitor, rect, width, height, radius)) return false;

        // Deja listos tambien la capa de fondo, la ventana (oculta) y la GPU.
        HWND desktopView = g_defView.load();
        if (!desktopView || !IsWindow(desktopView)) return false;
        const DesktopWallpaperTarget target =
            FindDesktopWallpaperTarget(desktopView);
        if (!target.parent || !IsWindow(target.parent) ||
            !EnsureWindow(target.parent, desktopView)) return false;
        return EnsureCompositionResources(width, height);
    }

    bool Update(POINT cursor, float blurAmount, float opacityMultiplier = 1.0f) {
        if (blurAmount < 0.5f) { Hide(); return true; }
        // Fallback renderer: there is no GPU device to draw the blur with.
        if (!g_d3dDevice || !g_compositionDevice) { Hide(); return false; }
        HMONITOR monitor = nullptr;
        RECT rect = {};
        int width = 0, height = 0, radius = 0;
        if (!PrepareWallpaperForCursor(cursor, blurAmount,
                monitor, rect, width, height, radius)) {
            Hide(); return false;
        }

        HWND desktopView = g_defView.load();
        if (!desktopView || !IsWindow(desktopView)) {
            Hide(); return false;
        }
        const DesktopWallpaperTarget target =
            FindDesktopWallpaperTarget(desktopView);
        if (!target.parent || !IsWindow(target.parent)) {
            Hide(); return false;
        }
        if (!EnsureWindow(target.parent, desktopView)) {
            return false;
        }

        // Invisible hasta que haya un fotograma dibujado.
        if (!shown_) SetLayeredWindowAttributes(host_, 0, 0, LWA_ALPHA);

        const POINT childPosition = {rect.left, rect.top};
        const bool targetChanged = hostParent_ != target.parent ||
            hostDesktopView_ != desktopView || hostWallpaperWorker_ != target.wallpaperWorker;
        const bool positionChanged = !shown_ || targetChanged ||
            hostX_ != childPosition.x || hostY_ != childPosition.y ||
            hostWidth_ != width || hostHeight_ != height;
        if (positionChanged) {
            GridFrostedHostCommand positionCommand = {};
            positionCommand.type = GridFrostedHostCommandType::PositionAndShow;
            positionCommand.host = host_;
            positionCommand.insertAfter = target.raisedDesktop ? target.desktopView : HWND_TOP;
            positionCommand.wallpaperWorker = target.wallpaperWorker;
            positionCommand.reorderWallpaperWorker = targetChanged || !shown_;
            positionCommand.x = childPosition.x;
            positionCommand.y = childPosition.y;
            positionCommand.width = width;
            positionCommand.height = height;
            if (!DispatchGridFrostedHostWindowCommand(host_, positionCommand)) {
                Hide(); return false;
            }
            hostParent_ = target.parent;
            hostDesktopView_ = desktopView;
            hostWallpaperWorker_ = target.wallpaperWorker;
            hostX_ = childPosition.x;
            hostY_ = childPosition.y;
            hostWidth_ = width;
            hostHeight_ = height;
        }

        const ULONGLONG now = GetTickCount64();
        if (!shown_) fadeStartTick_ = now;
        float fadeProgress = std::clamp(
            static_cast<float>(now - fadeStartTick_) / kGridFrostedFadeInDurationMs,
            0.0f, 1.0f);
        fadeProgress = SmoothStep(fadeProgress);
        // Sin oscurecer: imagen opaca y se desvanece la ventana entera.
        // Con DarkenOnGrab, la entrada aparece desde el negro de la ventana.
        float windowOpacity = std::clamp(opacityMultiplier, 0.0f, 1.0f);
        const bool darken = g_darkenOnGrab.load() && windowOpacity >= 1.0f;
        if (!PresentCompositionFrame(width, height,
                darken ? fadeProgress : 1.0f)) {
            Hide(); return false;
        }
        if (!darken) windowOpacity *= fadeProgress;
        SetLayeredWindowAttributes(host_, 0,
            static_cast<BYTE>(std::lround(windowOpacity * 255.0f)), LWA_ALPHA);
        monitor_ = monitor;
        lastRect_ = rect;
        lastRadius_ = radius;
        shown_ = true;
        return true;
    }

    void Hide() {
        if (host_ && shown_) {
            GridFrostedHostCommand command = {};
            command.type = GridFrostedHostCommandType::Hide;
            command.host = host_;
            DispatchGridFrostedHostWindowCommand(host_, command);
        }
        shown_ = false;
    }

    void ClearCpuCache() {
        std::vector<uint32_t>().swap(pixels_);
        pixelsReady_ = false;
        monitor_ = nullptr;
        lastRect_ = {};
        lastRadius_ = -1;
        if (sourceBitmap_) { sourceBitmap_->Release(); sourceBitmap_ = nullptr; }
        sourceBitmapWidth_ = sourceBitmapHeight_ = 0;
    }

    void ReleaseForIdle() {
        Hide();
        ReleaseCompositionResources();
        if (host_) {
            GridFrostedHostCommand command = {};
            command.type = GridFrostedHostCommandType::Destroy;
            command.host = host_;
            DispatchGridFrostedHostWindowCommand(host_, command);
            host_ = nullptr;
        }
        shown_ = false;
        hostParent_ = hostDesktopView_ = hostWallpaperWorker_ = nullptr;
        hostX_ = hostY_ = hostWidth_ = hostHeight_ = 0;
        fadeStartTick_ = 0;
    }

    // Sin SendMessage: puede llamarse con g_dragStateLock tomado.
    void ReleaseDeviceResources() {
        if (host_) ShowWindowAsync(host_, SW_HIDE);
        ReleaseCompositionResources();
        shown_ = false;
    }

    void Shutdown() {
        Hide();
        ReleaseCompositionResources();
        if (host_) {
            GridFrostedHostCommand command = {};
            command.type = GridFrostedHostCommandType::Destroy;
            command.host = host_;
            DispatchGridFrostedHostWindowCommand(host_, command);
            host_ = nullptr;
        }
        std::vector<uint32_t>().swap(pixels_);
        pixelsReady_ = false;
        if (classRegistered_) {
            UnregisterClassW(kGridFrostedHostClass, module_);
            classRegistered_ = false;
        }
        module_ = nullptr;
        hostParent_ = hostDesktopView_ = hostWallpaperWorker_ = nullptr;
        hostX_ = hostY_ = hostWidth_ = hostHeight_ = 0;
        monitor_ = nullptr;
        lastRect_ = {};
        lastRadius_ = -1;
        fadeStartTick_ = 0;
    }

private:
    bool EnsureWindow(HWND parent, HWND desktopView) {
        if (host_ && IsWindow(host_)) {
            if (hostParent_ == parent) return true;
            ReleaseCompositionResources();
            GridFrostedHostCommand destroyCommand = {};
            destroyCommand.type = GridFrostedHostCommandType::Destroy;
            destroyCommand.host = host_;
            if (!DispatchGridFrostedHostWindowCommand(host_, destroyCommand)) return false;
            host_ = nullptr;
            hostParent_ = nullptr;
        } else if (host_) {
            host_ = nullptr;
            hostParent_ = nullptr;
            ReleaseCompositionResources();
        }
        module_ = g_overlayModuleInstance;
        if (!module_) return false;
        if (!classRegistered_) {
            WNDCLASSEXW wc = {};
            wc.cbSize = sizeof(wc);
            wc.lpfnWndProc = GridFrostedHostWndProc;
            wc.hInstance = module_;
            wc.lpszClassName = kGridFrostedHostClass;
            if (!RegisterClassExW(&wc)) return false;
            classRegistered_ = true;
        }
        GridFrostedHostCommand createCommand = {};
        createCommand.type = GridFrostedHostCommandType::Create;
        createCommand.parent = parent;
        createCommand.module = module_;
        if (!DispatchGridFrostedHostCommand(desktopView, createCommand)) return false;
        host_ = createCommand.host;
        return host_ != nullptr;
    }

    void ReleaseCompositionResources() {
        if (g_d2dContext && compositionTargetBitmap_) {
            ID2D1Image* currentTarget = nullptr;
            g_d2dContext->GetTarget(&currentTarget);
            if (currentTarget == compositionTargetBitmap_) {
                g_d2dContext->SetTarget(nullptr);
            }
            if (currentTarget) currentTarget->Release();
        }
        if (sourceBitmap_) { sourceBitmap_->Release(); sourceBitmap_ = nullptr; }
        if (compositionTargetBitmap_) {
            compositionTargetBitmap_->Release();
            compositionTargetBitmap_ = nullptr;
        }
        if (compositionVisual_) { compositionVisual_->Release(); compositionVisual_ = nullptr; }
        if (compositionTarget_) { compositionTarget_->Release(); compositionTarget_ = nullptr; }
        if (compositionSwapChain_) { compositionSwapChain_->Release(); compositionSwapChain_ = nullptr; }
        compositionAttached_ = false;
        compositionWidth_ = compositionHeight_ = 0;
    }

    bool EnsureCompositionResources(int width, int height) {
        if (!host_ || !g_d3dDevice || !g_d2dContext || !g_compositionDevice) {
            return false;
        }

        if (compositionSwapChain_ &&
            (compositionWidth_ != width || compositionHeight_ != height)) {
            if (compositionTargetBitmap_) {
                compositionTargetBitmap_->Release();
                compositionTargetBitmap_ = nullptr;
            }
            HRESULT hr = compositionSwapChain_->ResizeBuffers(
                0, static_cast<UINT>(width), static_cast<UINT>(height),
                DXGI_FORMAT_UNKNOWN, 0);
            if (FAILED(hr)) return false;
        }

        if (!compositionSwapChain_) {
            IDXGIDevice* dxgiDevice = nullptr;
            IDXGIAdapter* adapter = nullptr;
            IDXGIFactory2* factory = nullptr;
            HRESULT hr = g_d3dDevice->QueryInterface(
                __uuidof(IDXGIDevice), reinterpret_cast<void**>(&dxgiDevice));
            if (SUCCEEDED(hr)) hr = dxgiDevice->GetAdapter(&adapter);
            if (SUCCEEDED(hr)) hr = adapter->GetParent(
                __uuidof(IDXGIFactory2), reinterpret_cast<void**>(&factory));
            if (adapter) adapter->Release();
            if (SUCCEEDED(hr)) {
                DXGI_SWAP_CHAIN_DESC1 desc = {};
                desc.Width = static_cast<UINT>(width);
                desc.Height = static_cast<UINT>(height);
                desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
                desc.SampleDesc.Count = 1;
                desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
                desc.BufferCount = 2;
                desc.Scaling = DXGI_SCALING_STRETCH;
                desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
                desc.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
                hr = factory->CreateSwapChainForComposition(
                    g_d3dDevice, &desc, nullptr, &compositionSwapChain_);
            }
            if (factory) factory->Release();
            if (dxgiDevice) dxgiDevice->Release();
            if (FAILED(hr)) return false;
        }

        if (!compositionTarget_) {
            HRESULT hr = g_compositionDevice->CreateTargetForHwnd(
                host_, TRUE, &compositionTarget_);
            if (FAILED(hr)) return false;
        }
        if (!compositionVisual_) {
            HRESULT hr = g_compositionDevice->CreateVisual(&compositionVisual_);
            if (FAILED(hr)) return false;
        }
        if (!compositionAttached_) {
            HRESULT hr = compositionVisual_->SetContent(compositionSwapChain_);
            if (SUCCEEDED(hr)) hr = compositionTarget_->SetRoot(compositionVisual_);
            if (FAILED(hr)) return false;
            compositionAttached_ = true;
        }

        if (!compositionTargetBitmap_) {
            IDXGISurface* surface = nullptr;
            HRESULT hr = compositionSwapChain_->GetBuffer(
                0, __uuidof(IDXGISurface), reinterpret_cast<void**>(&surface));
            if (FAILED(hr)) return false;
            D2D1_BITMAP_PROPERTIES1 properties = {};
            properties.pixelFormat = D2D1::PixelFormat(
                DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED);
            properties.dpiX = properties.dpiY = 96.0f;
            properties.bitmapOptions = D2D1_BITMAP_OPTIONS_TARGET |
                D2D1_BITMAP_OPTIONS_CANNOT_DRAW;
            hr = g_d2dContext->CreateBitmapFromDxgiSurface(
                surface, &properties, &compositionTargetBitmap_);
            surface->Release();
            if (FAILED(hr)) return false;
            compositionWidth_ = width;
            compositionHeight_ = height;
        }

        if (!sourceBitmap_ || sourceBitmapWidth_ != width || sourceBitmapHeight_ != height) {
            if (sourceBitmap_) { sourceBitmap_->Release(); sourceBitmap_ = nullptr; }
            D2D1_BITMAP_PROPERTIES1 properties = {};
            properties.pixelFormat = D2D1::PixelFormat(
                DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED);
            properties.dpiX = properties.dpiY = 96.0f;
            properties.bitmapOptions = D2D1_BITMAP_OPTIONS_NONE;
            HRESULT hr = g_d2dContext->CreateBitmap(
                D2D1::SizeU(static_cast<UINT32>(width), static_cast<UINT32>(height)),
                pixels_.data(), static_cast<UINT32>(width * 4),
                &properties, &sourceBitmap_);
            if (FAILED(hr)) return false;
            sourceBitmapWidth_ = width;
            sourceBitmapHeight_ = height;
        }
        return true;
    }

    bool PresentCompositionFrame(int width, int height, float opacity) {
        if (!EnsureCompositionResources(width, height)) return false;
        HRESULT hr = S_OK;
        ID2D1Image* previousTarget = nullptr;
        g_d2dContext->GetTarget(&previousTarget);
        g_d2dContext->SetTarget(compositionTargetBitmap_);
        g_d2dContext->BeginDraw();
        g_d2dContext->Clear(D2D1::ColorF(D2D1::ColorF::Black, 0.0f));
        g_d2dContext->DrawBitmap(sourceBitmap_,
            D2D1::RectF(0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height)),
            opacity, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        hr = g_d2dContext->EndDraw();
        g_d2dContext->SetTarget(previousTarget);
        if (previousTarget) previousTarget->Release();
        if (FAILED(hr)) return false;
        hr = compositionSwapChain_->Present(0, 0);
        if (SUCCEEDED(hr)) hr = g_compositionDevice->Commit();
        return SUCCEEDED(hr);
    }

    bool BuildWallpaper(int width, int height, int radius,
                        const wchar_t* wallpaper, const FILETIME& writeTime) {
        pixelsReady_ = false;
        if (!wallpaper || !wallpaper[0]) return false;
        if (failedWallpaperPath_ == wallpaper &&
            CompareFileTime(&failedWallpaperWriteTime_, &writeTime) == 0) {
            return false;
        }

        const HRESULT initHr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        const bool uninitialize = SUCCEEDED(initHr);
        if (FAILED(initHr) && initHr != RPC_E_CHANGED_MODE) {
            failedWallpaperPath_ = wallpaper;
            failedWallpaperWriteTime_ = writeTime;
            return false;
        }

        IWICImagingFactory* factory = nullptr;
        IWICBitmapDecoder* decoder = nullptr;
        IWICBitmapFrameDecode* frame = nullptr;
        IWICFormatConverter* converter = nullptr;
        IWICBitmapScaler* scaler = nullptr;
        bool success = false;
        do {
            HRESULT hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory));
            if (FAILED(hr)) break;
            hr = factory->CreateDecoderFromFilename(wallpaper, nullptr,
                GENERIC_READ, WICDecodeMetadataCacheOnLoad, &decoder);
            if (FAILED(hr)) break;
            hr = decoder->GetFrame(0, &frame);
            if (FAILED(hr)) break;
            hr = factory->CreateFormatConverter(&converter);
            if (FAILED(hr)) break;
            hr = converter->Initialize(frame, GUID_WICPixelFormat32bppPBGRA,
                WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom);
            if (FAILED(hr)) break;
            hr = factory->CreateBitmapScaler(&scaler);
            if (FAILED(hr)) break;
            hr = scaler->Initialize(converter, width, height,
                WICBitmapInterpolationModeFant);
            if (FAILED(hr)) break;

            const UINT stride = static_cast<UINT>(width) * 4;
            const UINT bytes = stride * static_cast<UINT>(height);
            pixels_.resize(static_cast<size_t>(width) * height);
            hr = scaler->CopyPixels(nullptr, stride, bytes,
                reinterpret_cast<BYTE*>(pixels_.data()));
            if (FAILED(hr)) break;

            if (radius > 0) {
                std::vector<uint32_t> scratch(pixels_.size());
                for (int pass = 0; pass < 3; ++pass) {
                    BoxBlur(pixels_, scratch, width, height, radius, true);
                    BoxBlur(scratch, pixels_, width, height, radius, false);
                }
            }
            pixelsReady_ = true;
            success = true;
        } while (false);

        if (scaler) scaler->Release();
        if (converter) converter->Release();
        if (frame) frame->Release();
        if (decoder) decoder->Release();
        if (factory) factory->Release();
        if (uninitialize) CoUninitialize();
        if (!success) {
            failedWallpaperPath_ = wallpaper;
            failedWallpaperWriteTime_ = writeTime;
        } else {
            failedWallpaperPath_.clear();
            failedWallpaperWriteTime_ = {};
        }
        return success;
    }

    static void BoxBlur(const std::vector<uint32_t>& source,
                        std::vector<uint32_t>& destination,
                        int width, int height, int radius, bool horizontal) {
        const int major = horizontal ? height : width;
        const int minor = horizontal ? width : height;
        const int window = radius * 2 + 1;
        for (int a = 0; a < major; ++a) {
            uint64_t sums[4] = {};
            auto pixelAt = [&](int b) -> uint32_t {
                b = std::clamp(b, 0, minor - 1);
                const size_t index = horizontal
                    ? static_cast<size_t>(a) * width + b
                    : static_cast<size_t>(b) * width + a;
                return source[index];
            };
            for (int k = -radius; k <= radius; ++k) {
                const uint32_t pixel = pixelAt(k);
                for (int c = 0; c < 4; ++c) sums[c] += (pixel >> (c * 8)) & 0xFF;
            }
            for (int b = 0; b < minor; ++b) {
                uint32_t result = 0;
                for (int c = 0; c < 4; ++c)
                    result |= static_cast<uint32_t>(sums[c] / window) << (c * 8);
                const size_t index = horizontal
                    ? static_cast<size_t>(a) * width + b
                    : static_cast<size_t>(b) * width + a;
                destination[index] = result;
                const uint32_t removePixel = pixelAt(b - radius);
                const uint32_t addPixel = pixelAt(b + radius + 1);
                for (int c = 0; c < 4; ++c) {
                    sums[c] -= (removePixel >> (c * 8)) & 0xFF;
                    sums[c] += (addPixel >> (c * 8)) & 0xFF;
                }
            }
        }
    }

    HWND host_ = nullptr;
    HINSTANCE module_ = nullptr;
    bool classRegistered_ = false;
    bool shown_ = false;
    HWND hostParent_ = nullptr;
    HWND hostDesktopView_ = nullptr;
    HWND hostWallpaperWorker_ = nullptr;
    int hostX_ = 0;
    int hostY_ = 0;
    int hostWidth_ = 0;
    int hostHeight_ = 0;
    bool pixelsReady_ = false;
    std::wstring wallpaperPath_;
    FILETIME wallpaperWriteTime_ = {};
    std::wstring failedWallpaperPath_;
    FILETIME failedWallpaperWriteTime_ = {};
    HMONITOR monitor_ = nullptr;
    RECT lastRect_ = {};
    int lastRadius_ = -1;
    ULONGLONG fadeStartTick_ = 0;
    std::vector<uint32_t> pixels_;
    IDXGISwapChain1* compositionSwapChain_ = nullptr;
    IDCompositionTarget* compositionTarget_ = nullptr;
    IDCompositionVisual* compositionVisual_ = nullptr;
    ID2D1Bitmap1* compositionTargetBitmap_ = nullptr;
    ID2D1Bitmap1* sourceBitmap_ = nullptr;
    int compositionWidth_ = 0;
    int compositionHeight_ = 0;
    int sourceBitmapWidth_ = 0;
    int sourceBitmapHeight_ = 0;
    bool compositionAttached_ = false;
};
static GridFrostedHost g_gridFrosted;

uint64_t MixSceneHash(uint64_t hash, int64_t value) {
    hash ^= static_cast<uint64_t>(value);
    hash *= 1099511628211ull;
    return hash;
}

HWND DesktopInsertAfter() {
    HWND defView = g_defView.load();
    if (!defView || !IsWindow(defView)) return HWND_TOP;

    HWND desktopRoot = GetAncestor(defView, GA_ROOT);
    if (!desktopRoot) return HWND_TOP;

    HWND window = desktopRoot;
    while ((window = GetWindow(window, GW_HWNDPREV)) != nullptr) {
        if (window == g_overlay || window == g_gridFrosted.Window() || !IsWindowVisible(window)) continue;

        const LONG_PTR exStyle = GetWindowLongPtrW(window, GWL_EXSTYLE);
        if (exStyle & WS_EX_TOPMOST) return HWND_TOP;
        return window;
    }

    return HWND_TOP;
}

bool SetOverlayWindowPos(int x, int y, int width, int height, UINT flags) {
    if (!g_overlay || !IsWindow(g_overlay)) return false;

    const HWND insertAfter = DesktopInsertAfter();
    if (SetWindowPos(g_overlay, insertAfter, x, y, width, height, flags)) {
        return true;
    }

    // A higher-integrity window can reject being used as the Z-order anchor.
    if (insertAfter != HWND_TOP) {
        return SetWindowPos(g_overlay, HWND_TOP, x, y, width, height, flags) != FALSE;
    }
    return false;
}

bool PositionGpuOverlay(POINT origin, int width, int height) {
    if (!g_overlay || !IsWindow(g_overlay)) return false;
    const bool visible = IsWindowVisible(g_overlay) != FALSE;
    if (g_overlayPositionValid && visible &&
        g_lastOverlayOrigin.x == origin.x && g_lastOverlayOrigin.y == origin.y &&
        g_lastOverlayWidth == width && g_lastOverlayHeight == height) {
        return true;
    }
    if (!SetOverlayWindowPos(origin.x, origin.y, width, height,
            SWP_NOACTIVATE)) return false;
    g_lastOverlayOrigin = origin;
    g_lastOverlayWidth = width;
    g_lastOverlayHeight = height;
    g_overlayPositionValid = true;
    return true;
}

bool ShowGpuOverlay() {
    if (!g_overlay || !IsWindow(g_overlay)) return false;
    return SetOverlayWindowPos(g_lastOverlayOrigin.x, g_lastOverlayOrigin.y,
        g_lastOverlayWidth, g_lastOverlayHeight,
        SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

bool PresentGpuFrame() {
    if (!g_swapChain || !g_compositionDevice) return false;
    HRESULT hr = g_swapChain->Present(0, 0);
    if (SUCCEEDED(hr)) hr = g_compositionDevice->Commit();
    if (SUCCEEDED(hr) && !ShowGpuOverlay()) hr = E_FAIL;
    return SUCCEEDED(hr);
}

bool EnsureD2DFactory() {
    if (g_d2dFactory) return true;

    HRESULT hr = D2D1CreateFactory(
        D2D1_FACTORY_TYPE_SINGLE_THREADED,
        __uuidof(ID2D1Factory1),
        nullptr,
        reinterpret_cast<void**>(&g_d2dFactory1));
    if (SUCCEEDED(hr) && g_d2dFactory1) {
        g_d2dFactory = g_d2dFactory1;
        g_d2dFactory->AddRef();
        return true;
    }

    hr = D2D1CreateFactory(
        D2D1_FACTORY_TYPE_SINGLE_THREADED,
        __uuidof(ID2D1Factory),
        nullptr,
        reinterpret_cast<void**>(&g_d2dFactory));
    return SUCCEEDED(hr) && g_d2dFactory;
}

bool EnsureD2DResources() {
    if (!EnsureD2DFactory()) return false;

    if (!g_d2dDcTarget) {
        const D2D1_RENDER_TARGET_PROPERTIES properties = {
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            {DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED},
            96.0f,
            96.0f,
            D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE,
            D2D1_FEATURE_LEVEL_DEFAULT
        };

        HRESULT hr = g_d2dFactory->CreateDCRenderTarget(
            &properties, &g_d2dDcTarget);
        if (FAILED(hr)) return false;
        g_d2dTarget = g_d2dDcTarget;
        g_d2dTarget->AddRef();
    }

    if (!g_fillBrush) {
        HRESULT hr = g_d2dTarget->CreateSolidColorBrush(
            D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f), &g_fillBrush);
        if (FAILED(hr)) return false;
    }

    if (!g_borderBrush) {
        HRESULT hr = g_d2dTarget->CreateSolidColorBrush(
            D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f), &g_borderBrush);
        if (FAILED(hr)) return false;
    }

    return true;
}

void ReleaseD2DTarget() {
    if (g_fillBrush) {
        g_fillBrush->Release();
        g_fillBrush = nullptr;
    }
    if (g_borderBrush) {
        g_borderBrush->Release();
        g_borderBrush = nullptr;
    }
    if (g_d2dTarget) {
        g_d2dTarget->Release();
        g_d2dTarget = nullptr;
    }
    if (g_d2dDcTarget) {
        g_d2dDcTarget->Release();
        g_d2dDcTarget = nullptr;
    }
}

void UnregisterOverlayWindowClass();

bool CreateOverlay(bool gpuComposition) {
    if (g_overlay && IsWindow(g_overlay)) return true;

    HMODULE moduleInstance = nullptr;
    if (!GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&CreateOverlay), &moduleInstance)) {
        return false;
    }

    WNDCLASSW wc = {};
    wc.lpfnWndProc = DefWindowProcW;
    wc.hInstance = moduleInstance;
    wc.lpszClassName = kOverlayWindowClassName;
    if (!RegisterClassW(&wc)) {
        return false;
    }
    g_overlayModuleInstance = moduleInstance;
    g_overlayClassRegistered = true;

    const DWORD exStyle = WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
        WS_EX_LAYERED | (gpuComposition ? WS_EX_NOREDIRECTIONBITMAP : 0);
    // Keep the overlay unowned: a cross-thread owner would attach input queues.
    g_overlay = CreateWindowExW(
        exStyle, kOverlayWindowClassName, L"", WS_POPUP,
        0, 0, 1, 1, nullptr, nullptr, wc.hInstance, nullptr);
    g_overlayPositionValid = false;
    if (!g_overlay) {
        UnregisterOverlayWindowClass();
        return false;
    }
    if (gpuComposition &&
        !SetLayeredWindowAttributes(g_overlay, 0, 255, LWA_ALPHA)) {
        DestroyWindow(g_overlay);
        g_overlay = nullptr;
        UnregisterOverlayWindowClass();
        return false;
    }
    return true;
}

void DestroyOverlay() {
    if (g_overlay && IsWindow(g_overlay)) DestroyWindow(g_overlay);
    g_overlay = nullptr;
    UnregisterOverlayWindowClass();
}

void UnregisterOverlayWindowClass() {
    if (g_overlayClassRegistered && g_overlayModuleInstance) {
        UnregisterClassW(kOverlayWindowClassName, g_overlayModuleInstance);
    }
    g_overlayClassRegistered = false;
    g_overlayModuleInstance = nullptr;
}

void ReleaseGpuResources() {
    g_gridFrosted.ReleaseDeviceResources();
    if (g_d2dContext) g_d2dContext->SetTarget(nullptr);
    if (g_gpuTargetBitmap) {
        g_gpuTargetBitmap->Release();
        g_gpuTargetBitmap = nullptr;
    }
    ReleaseD2DTarget();
    if (g_compositionVisual) {
        g_compositionVisual->Release();
        g_compositionVisual = nullptr;
    }
    if (g_compositionTarget) {
        g_compositionTarget->Release();
        g_compositionTarget = nullptr;
    }
    if (g_compositionDevice) {
        g_compositionDevice->Release();
        g_compositionDevice = nullptr;
    }
    if (g_swapChain) {
        g_swapChain->Release();
        g_swapChain = nullptr;
    }
    if (g_d2dContext) {
        g_d2dContext->Release();
        g_d2dContext = nullptr;
    }
    if (g_d2dDevice) {
        g_d2dDevice->Release();
        g_d2dDevice = nullptr;
    }
    if (g_d3dContext) {
        g_d3dContext->ClearState();
        g_d3dContext->Release();
        g_d3dContext = nullptr;
    }
    if (g_d3dDevice) {
        g_d3dDevice->Release();
        g_d3dDevice = nullptr;
    }
    g_gpuRenderer = false;
    g_gpuSurfaceWidth = 0;
    g_gpuSurfaceHeight = 0;
    g_gpuMaxSurfaceDimension = 0;
    g_overlayPositionValid = false;
    g_hasLastScene = false;
    g_lastFrameWasAnimated = false;
}

bool InitializeGpuRenderer() {
    if (!CreateOverlay(true)) return false;

    const D3D_FEATURE_LEVEL requestedLevels[] = {
        D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0,
        D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0
    };
    D3D_FEATURE_LEVEL obtainedLevel = D3D_FEATURE_LEVEL_10_0;
    UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
    HRESULT hr = D3D11CreateDevice(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags,
        requestedLevels, ARRAYSIZE(requestedLevels), D3D11_SDK_VERSION,
        &g_d3dDevice, &obtainedLevel, &g_d3dContext);
    if (hr == E_INVALIDARG) {
        hr = D3D11CreateDevice(
            nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags,
            requestedLevels + 1, ARRAYSIZE(requestedLevels) - 1,
            D3D11_SDK_VERSION, &g_d3dDevice, &obtainedLevel, &g_d3dContext);
    }
    if (FAILED(hr)) return false;
    g_gpuMaxSurfaceDimension = obtainedLevel >= D3D_FEATURE_LEVEL_11_0
        ? 16384u : 8192u;

    if (!g_d2dFactory1) {
        hr = D2D1CreateFactory(
            D2D1_FACTORY_TYPE_SINGLE_THREADED,
            __uuidof(ID2D1Factory1), nullptr,
            reinterpret_cast<void**>(&g_d2dFactory1));
        if (FAILED(hr) || !g_d2dFactory1) return false;
        g_d2dFactory = g_d2dFactory1;
        g_d2dFactory->AddRef();
    }

    IDXGIDevice* dxgiDevice = nullptr;
    hr = g_d3dDevice->QueryInterface(__uuidof(IDXGIDevice),
                                     reinterpret_cast<void**>(&dxgiDevice));
    if (FAILED(hr)) return false;
    hr = g_d2dFactory1->CreateDevice(dxgiDevice, &g_d2dDevice);
    if (SUCCEEDED(hr)) {
        hr = g_d2dDevice->CreateDeviceContext(
            D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &g_d2dContext);
    }
    if (FAILED(hr)) {
        dxgiDevice->Release();
        return false;
    }
    g_d2dContext->SetDpi(96.0f, 96.0f);

    hr = DCompositionCreateDevice(
        dxgiDevice, __uuidof(IDCompositionDevice),
        reinterpret_cast<void**>(&g_compositionDevice));
    if (FAILED(hr)) {
        dxgiDevice->Release();
        return false;
    }

    IDXGIAdapter* adapter = nullptr;
    IDXGIFactory2* dxgiFactory = nullptr;
    hr = dxgiDevice->GetAdapter(&adapter);
    if (SUCCEEDED(hr)) {
        hr = adapter->GetParent(__uuidof(IDXGIFactory2),
                                reinterpret_cast<void**>(&dxgiFactory));
    }
    if (adapter) adapter->Release();
    if (FAILED(hr) || !dxgiFactory) {
        dxgiDevice->Release();
        return false;
    }

    DXGI_SWAP_CHAIN_DESC1 swapDesc = {};
    swapDesc.Width = 1;
    swapDesc.Height = 1;
    swapDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    swapDesc.Stereo = FALSE;
    swapDesc.SampleDesc.Count = 1;
    swapDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    swapDesc.BufferCount = 2;
    swapDesc.Scaling = DXGI_SCALING_STRETCH;
    swapDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
    swapDesc.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
    hr = dxgiFactory->CreateSwapChainForComposition(
        g_d3dDevice, &swapDesc, nullptr, &g_swapChain);
    dxgiFactory->Release();
    if (FAILED(hr)) {
        dxgiDevice->Release();
        return false;
    }

    hr = g_compositionDevice->CreateTargetForHwnd(
        g_overlay, TRUE, &g_compositionTarget);
    if (SUCCEEDED(hr)) hr = g_compositionDevice->CreateVisual(&g_compositionVisual);
    if (SUCCEEDED(hr)) hr = g_compositionVisual->SetContent(g_swapChain);
    if (SUCCEEDED(hr)) hr = g_compositionTarget->SetRoot(g_compositionVisual);
    if (SUCCEEDED(hr)) hr = g_compositionDevice->Commit();
    dxgiDevice->Release();
    if (FAILED(hr)) return false;

    g_d2dTarget = g_d2dContext;
    g_d2dTarget->AddRef();
    hr = g_d2dTarget->CreateSolidColorBrush(
        D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f), &g_fillBrush);
    if (SUCCEEDED(hr)) {
        hr = g_d2dTarget->CreateSolidColorBrush(
            D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f), &g_borderBrush);
    }
    if (FAILED(hr)) return false;

    g_gpuRenderer = true;
    return true;
}

bool EnsureGpuSurface(int width, int height) {
    width = std::max(1, width);
    height = std::max(1, height);
    if (width == g_gpuSurfaceWidth && height == g_gpuSurfaceHeight &&
        g_gpuTargetBitmap) return true;

    if (g_d2dContext) g_d2dContext->SetTarget(nullptr);
    if (g_gpuTargetBitmap) {
        g_gpuTargetBitmap->Release();
        g_gpuTargetBitmap = nullptr;
    }

    HRESULT hr = g_swapChain->ResizeBuffers(
        0, static_cast<UINT>(width), static_cast<UINT>(height),
        DXGI_FORMAT_UNKNOWN, 0);
    if (FAILED(hr)) return false;

    IDXGISurface* surface = nullptr;
    hr = g_swapChain->GetBuffer(0, __uuidof(IDXGISurface),
                                reinterpret_cast<void**>(&surface));
    if (FAILED(hr)) return false;

    D2D1_BITMAP_PROPERTIES1 bitmapProperties = {};
    bitmapProperties.pixelFormat = D2D1::PixelFormat(
        DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED);
    bitmapProperties.dpiX = 96.0f;
    bitmapProperties.dpiY = 96.0f;
    bitmapProperties.bitmapOptions = D2D1_BITMAP_OPTIONS_TARGET |
                                     D2D1_BITMAP_OPTIONS_CANNOT_DRAW;
    hr = g_d2dContext->CreateBitmapFromDxgiSurface(
        surface, &bitmapProperties, &g_gpuTargetBitmap);
    surface->Release();
    if (FAILED(hr)) return false;

    g_d2dContext->SetTarget(g_gpuTargetBitmap);
    g_gpuSurfaceWidth = width;
    g_gpuSurfaceHeight = height;
    return true;
}

bool InitializeFallbackRenderer() {
    ReleaseGpuResources();
    DestroyOverlay();
    g_surface.Destroy();
    g_surfaceWidth = 0;
    g_surfaceHeight = 0;
    g_hasLastScene = false;
    g_lastFrameWasAnimated = false;
    return CreateOverlay(false) && EnsureD2DResources();
}

bool InitializeRenderer() {
    if (InitializeGpuRenderer()) {
        const POINT origin = {
            GetSystemMetrics(SM_XVIRTUALSCREEN),
            GetSystemMetrics(SM_YVIRTUALSCREEN)
        };
        const int width = GetSystemMetrics(SM_CXVIRTUALSCREEN);
        const int height = GetSystemMetrics(SM_CYVIRTUALSCREEN);
        const uint64_t pixelCount = static_cast<uint64_t>(width) *
                                    static_cast<uint64_t>(height);
        if (width > 0 && height > 0 &&
            static_cast<UINT>(width) <= g_gpuMaxSurfaceDimension &&
            static_cast<UINT>(height) <= g_gpuMaxSurfaceDimension &&
            pixelCount <= kGpuSurfacePixelLimit &&
            EnsureGpuSurface(width, height) &&
            PositionGpuOverlay(origin, width, height)) {
            return true;
        }
    }
    return InitializeFallbackRenderer();
}

void RecoverRenderer() {
    InitializeFallbackRenderer();
}

POINT g_iconOffset = {};
POINT g_baseCenter = {};
std::vector<POINT> g_draggedIconOffsets;
std::vector<int> g_draggedItemIndices;
int g_dragItemCount = 0;


struct DropTarget {
    POINT cell = {};
    bool free = false;
};
SRWLOCK g_dropTargetLock = SRWLOCK_INIT;
SRWLOCK g_dragStateLock = SRWLOCK_INIT;
SRWLOCK g_dropImageLock = SRWLOCK_INIT;

class SharedSrwLockGuard {
public:
    explicit SharedSrwLockGuard(SRWLOCK& lock) : m_lock(lock) {
        AcquireSRWLockShared(&m_lock);
    }
    ~SharedSrwLockGuard() { if (m_locked) ReleaseSRWLockShared(&m_lock); }
    void Unlock() {
        if (m_locked) {
            ReleaseSRWLockShared(&m_lock);
            m_locked = false;
        }
    }
    SharedSrwLockGuard(const SharedSrwLockGuard&) = delete;
    SharedSrwLockGuard& operator=(const SharedSrwLockGuard&) = delete;
private:
    SRWLOCK& m_lock;
    bool m_locked = true;
};

class ExclusiveSrwLockGuard {
public:
    explicit ExclusiveSrwLockGuard(SRWLOCK& lock) : m_lock(lock) {
        AcquireSRWLockExclusive(&m_lock);
    }
    ~ExclusiveSrwLockGuard() { ReleaseSRWLockExclusive(&m_lock); }
    ExclusiveSrwLockGuard(const ExclusiveSrwLockGuard&) = delete;
    ExclusiveSrwLockGuard& operator=(const ExclusiveSrwLockGuard&) = delete;
private:
    SRWLOCK& m_lock;
};

std::vector<DropTarget> g_dropTargets;
std::vector<POINT> g_folderCells;
std::vector<RECT> g_folderDropRects;
std::vector<POINT> g_recycleBinCells;
std::vector<POINT> g_occupiedCells;


RECT g_itemBoundsOffset = {-48, -48, 48, 48};
POINT g_lastCursor = {};
LONGLONG g_lastCursorQpc = 0;


std::atomic<float> g_tiltX{0.0f};
std::atomic<float> g_tiltY{0.0f};

std::atomic<unsigned> g_dragGeneration{0};
UINT g_dragImageMessage = 0;
std::atomic<bool> g_dragImageListViewSubclassed{false};

LRESULT CALLBACK DragImageSubclassProc(HWND hwnd, UINT message, WPARAM wParam,
                                       LPARAM lParam, DWORD_PTR refData);
ULONGLONG g_dragStartTick = 0;
POINT g_releaseCursor = {};
std::atomic<bool> g_dropFinished{false};
std::atomic<bool> g_blurDropFadeActive{false};
std::atomic<ULONGLONG> g_blurDropFadeStart{0};
constexpr ULONGLONG kBlurDropFadeDurationMs = 300;
std::vector<uint32_t> g_dropImagePixels;
int g_dropImageWidth = 0;
int g_dropImageHeight = 0;
POINT g_dropImageOffset = {};
std::atomic<bool> g_dropAnimationActive{false};
std::atomic<bool> g_cancelAnimationEnabled{true};
std::atomic<bool> g_cancelAnimationActive{false};
ULONGLONG g_cancelAnimationStart = 0;
constexpr ULONGLONG kCancelAnimationMs = 180;
ULONGLONG g_dropAnimationStart = 0;
POINT g_dropAnimationStartCenter = {};
POINT g_dropAnimationTargetCenter = {};
ID2D1Bitmap* g_dropAnimationBitmap = nullptr;
unsigned g_dropAnimationBitmapGeneration = UINT_MAX;

struct TargetAnimation {
    int cellX = INT_MIN;
    int cellY = INT_MIN;
    ULONGLONG started = 0;
};

std::vector<TargetAnimation> g_targetAnimations;
int g_pitchX = 96;
int g_pitchY = 96;

using DoDragDrop_t = HRESULT(WINAPI*)(IDataObject*, IDropSource*, DWORD, DWORD*);
DoDragDrop_t DoDragDrop_Original = nullptr;
constexpr UINT_PTR kDragImageSubclassId = 0x4F444748;

LONGLONG GetIconSettleFrameInterval100ns() {
    return g_iconSettleFrameRate.load() == 30 ? 333333 : kIconSettleFrameInterval100ns;
}

int GetIconSettleDurationMs() {
    return g_iconSettleDurationMs.load();
}

void LoadSettings() {
    g_desktopGridEnabled.store(Wh_GetIntSetting(L"DesktopGrid.EnableDesktopGrid") != 0);
    g_gridOpacity.store(std::clamp(Wh_GetIntSetting(L"DesktopGrid.GridOpacity"), 0, 100));
    g_desktopBlurEnabled.store(Wh_GetIntSetting(L"DesktopGrid.EnableDesktopBlur") != 0);
    g_darkenOnGrab.store(Wh_GetIntSetting(L"DesktopGrid.DarkenOnGrab") != 0);
    g_desktopBlurAmount.store(std::clamp(Wh_GetIntSetting(L"DesktopGrid.DesktopBlurAmount"), 0, 20));
    g_folderHighlightEnabled.store(Wh_GetIntSetting(L"DesktopGrid.FolderHighlight") != 0);
    g_occupiedCellHighlightEnabled.store(Wh_GetIntSetting(L"DesktopGrid.OccupiedCellHighlight") != 0);
    g_iconTiltEnabled.store(Wh_GetIntSetting(L"DragAndDrop.IconTilt") != 0);
    g_cancelAnimationEnabled.store(Wh_GetIntSetting(L"Animations.EnableCancelAnimation") != 0);
    g_iconSettlingEnabled.store(Wh_GetIntSetting(L"IconSettling.EnableIconSettling") != 0);
    g_iconSettleDurationMs.store(std::clamp(
        Wh_GetIntSetting(L"IconSettling.IconSettleDuration"), 100, 1000));
    const auto frameRate = WindhawkUtils::StringSetting::make(
        L"IconSettling.IconSettleFrameRate");
    const bool use30Fps = wcscmp(frameRate.get(), L"30") == 0;
    g_iconSettleFrameRate.store(use30Fps ? 30 : 60);
    if (!g_iconTiltEnabled.load()) {
        g_tiltX.store(0.0f);
        g_tiltY.store(0.0f);
    }
}

bool FindDesktopViews(HWND* defView, HWND* listView) {
    *defView = nullptr;
    *listView = nullptr;

    HWND shell = GetShellWindow();
    HWND dv = shell ? FindWindowExW(shell, nullptr, L"SHELLDLL_DefView", nullptr) : nullptr;
    if (!dv) {
        HWND worker = nullptr;
        while ((worker = FindWindowExW(nullptr, worker, L"WorkerW", nullptr)) != nullptr) {
            dv = FindWindowExW(worker, nullptr, L"SHELLDLL_DefView", nullptr);
            if (dv) break;
        }
    }
    if (!dv) return false;

    DWORD pid = 0;
    GetWindowThreadProcessId(dv, &pid);
    if (pid != GetCurrentProcessId()) return false;

    HWND lv = FindWindowExW(dv, nullptr, L"SysListView32", nullptr);
    if (!lv) return false;

    *defView = dv;
    *listView = lv;
    return true;
}

bool EnsureSurface(int width, int height) {
    width = std::max(1, width);
    height = std::max(1, height);
    if (width == g_surfaceWidth && height == g_surfaceHeight && g_surface.bits) return true;
    if (!g_surface.Create(width, height)) return false;
    g_surfaceWidth = width;
    g_surfaceHeight = height;
    return true;
}

void HideOverlay() {
    g_gridFrosted.Hide();
    if (g_overlay && IsWindowVisible(g_overlay)) ShowWindow(g_overlay, SW_HIDE);
}

float SmoothStep(float value) {
    value = std::clamp(value, 0.0f, 1.0f);
    return value * value * (3.0f - 2.0f * value);
}


struct TiltPhysics {
    float velX = 0.0f, velY = 0.0f;
    float angleX = 0.0f, angleY = 0.0f;
    float spinX = 0.0f, spinY = 0.0f;

    void Reset() { *this = TiltPhysics(); }

    static void Integrate(float& angle, float& spin, float target, float h) {
        const float accel = kTiltStiffness * (target - angle) - kTiltDamping * spin;
        spin += accel * h;
        angle += spin * h;
    }


    void Step(float dx, float dy, float dt) {
        if (dt <= 0.0f) return;
        const float blend = 1.0f - std::exp(-dt / kTiltVelocityTauSec);
        velX += (dx / dt - velX) * blend;
        velY += (dy / dt - velY) * blend;


        const float targetY = -kTiltMaxDegrees * std::tanh(velX / kTiltVelocityRefPxPerSec);
        const float targetX =  kTiltMaxDegrees * std::tanh(velY / kTiltVelocityRefPxPerSec);

        const float stepDt = std::min(dt, 0.05f);
        const int steps = std::max(1, static_cast<int>(std::ceil(stepDt / 0.008f)));
        const float h = stepDt / steps;
        for (int i = 0; i < steps; ++i) {
            Integrate(angleX, spinX, targetX, h);
            Integrate(angleY, spinY, targetY, h);
        }


        if (std::fabs(velX) < 1.0f) velX = 0.0f;
        if (std::fabs(velY) < 1.0f) velY = 0.0f;
        if (std::fabs(targetX) < 0.02f && std::fabs(angleX) < 0.02f && std::fabs(spinX) < 0.2f)
            angleX = spinX = 0.0f;
        if (std::fabs(targetY) < 0.02f && std::fabs(angleY) < 0.02f && std::fabs(spinY) < 0.2f)
            angleY = spinY = 0.0f;
    }
};

TiltPhysics g_tilt;

void ResetTilt(POINT cursor) {
    LARGE_INTEGER now = {};
    QueryPerformanceCounter(&now);
    g_lastCursor = cursor;
    g_lastCursorQpc = now.QuadPart;
    g_tilt.Reset();
    g_tiltX.store(0.0f);
    g_tiltY.store(0.0f);
}

void UpdateTilt(POINT cursor) {
    LARGE_INTEGER now = {}, freq = {};
    QueryPerformanceCounter(&now);
    QueryPerformanceFrequency(&freq);
    if (!g_lastCursorQpc || freq.QuadPart <= 0) {
        ResetTilt(cursor);
        return;
    }
    const float dt = static_cast<float>(now.QuadPart - g_lastCursorQpc) /
                     static_cast<float>(freq.QuadPart);
    if (dt < 0.0005f) return;
    g_tilt.Step(static_cast<float>(cursor.x - g_lastCursor.x),
                static_cast<float>(cursor.y - g_lastCursor.y), dt);
    g_lastCursor = cursor;
    g_lastCursorQpc = now.QuadPart;
    g_tiltX.store(g_tilt.angleX);
    g_tiltY.store(g_tilt.angleY);
}


struct WhiteboardAreaData {
    std::vector<RECT> taskbarRects;
    std::vector<RECT> workAreas;
};

BOOL CALLBACK CollectTaskbarWindowProc(HWND window, LPARAM param) {
    wchar_t className[64] = {};
    if (!GetClassNameW(window, className, ARRAYSIZE(className))) return TRUE;
    if (lstrcmpW(className, L"Shell_TrayWnd") != 0 &&
        lstrcmpW(className, L"Shell_SecondaryTrayWnd") != 0) {
        return TRUE;
    }

    RECT taskbarRect = {};
    if (GetWindowRect(window, &taskbarRect)) {
        reinterpret_cast<WhiteboardAreaData*>(param)->taskbarRects.push_back(taskbarRect);
    }
    return TRUE;
}

BOOL CALLBACK CollectDesktopWorkAreaProc(HMONITOR monitor, HDC, LPRECT,
                                           LPARAM param) {
    MONITORINFO info = {};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info)) return TRUE;

    auto* data = reinterpret_cast<WhiteboardAreaData*>(param);
    RECT area = info.rcWork;
    const UINT edges[] = {ABE_LEFT, ABE_TOP, ABE_RIGHT, ABE_BOTTOM};
    for (UINT edge : edges) {
        APPBARDATA appBarData = {};
        appBarData.cbSize = sizeof(appBarData);
        appBarData.uEdge = edge;
        appBarData.rc = info.rcMonitor;
        const HWND appBar = reinterpret_cast<HWND>(SHAppBarMessage(
            ABM_GETAUTOHIDEBAREX, &appBarData));
        RECT barRect = {};
        if (!appBar || !GetWindowRect(appBar, &barRect)) continue;

        switch (edge) {
            case ABE_LEFT:
                if (area.left <= info.rcMonitor.left) {
                    area.left = std::min(area.right, info.rcMonitor.left +
                        std::max<LONG>(1, barRect.right - barRect.left));
                }
                break;
            case ABE_TOP:
                if (area.top <= info.rcMonitor.top) {
                    area.top = std::min(area.bottom, info.rcMonitor.top +
                        std::max<LONG>(1, barRect.bottom - barRect.top));
                }
                break;
            case ABE_RIGHT:
                if (area.right >= info.rcMonitor.right) {
                    area.right = std::max(area.left, info.rcMonitor.right -
                        std::max<LONG>(1, barRect.right - barRect.left));
                }
                break;
            case ABE_BOTTOM:
                if (area.bottom >= info.rcMonitor.bottom) {
                    area.bottom = std::max(area.top, info.rcMonitor.bottom -
                        std::max<LONG>(1, barRect.bottom - barRect.top));
                }
                break;
        }
    }

    for (const RECT& bar : data->taskbarRects) {
        if (bar.right <= info.rcMonitor.left || bar.left >= info.rcMonitor.right ||
            bar.bottom <= info.rcMonitor.top || bar.top >= info.rcMonitor.bottom) {
            continue;
        }

        const LONG barWidth = bar.right - bar.left;
        const LONG barHeight = bar.bottom - bar.top;
        const bool horizontal = barWidth >= barHeight;
        if (horizontal && barWidth >= (info.rcMonitor.right - info.rcMonitor.left) / 2) {
            const LONG thickness = std::max<LONG>(1, barHeight);
            if (bar.top <= info.rcMonitor.top + 2 && bar.bottom > info.rcMonitor.top) {
                area.top = std::max(area.top,
                    std::min(info.rcMonitor.bottom, info.rcMonitor.top + thickness));
            } else if (bar.bottom >= info.rcMonitor.bottom - 2 &&
                       bar.top < info.rcMonitor.bottom) {
                area.bottom = std::min(area.bottom,
                    std::max(info.rcMonitor.top, info.rcMonitor.bottom - thickness));
            }
        } else if (!horizontal &&
                   barHeight >= (info.rcMonitor.bottom - info.rcMonitor.top) / 2) {
            const LONG thickness = std::max<LONG>(1, barWidth);
            if (bar.left <= info.rcMonitor.left + 2 && bar.right > info.rcMonitor.left) {
                area.left = std::max(area.left,
                    std::min(info.rcMonitor.right, info.rcMonitor.left + thickness));
            } else if (bar.right >= info.rcMonitor.right - 2 &&
                       bar.left < info.rcMonitor.right) {
                area.right = std::min(area.right,
                    std::max(info.rcMonitor.left, info.rcMonitor.right - thickness));
            }
        }
    }

    if (area.right > area.left && area.bottom > area.top) {
        data->workAreas.push_back(area);
    }
    return TRUE;
}

void CollectDesktopWorkAreas(std::vector<RECT>& workAreas) {
    WhiteboardAreaData data;
    EnumWindows(CollectTaskbarWindowProc, reinterpret_cast<LPARAM>(&data));

    APPBARDATA taskbarData = {};
    taskbarData.cbSize = sizeof(taskbarData);
    if (SHAppBarMessage(ABM_GETTASKBARPOS, &taskbarData) &&
        taskbarData.rc.right > taskbarData.rc.left &&
        taskbarData.rc.bottom > taskbarData.rc.top) {
        data.taskbarRects.push_back(taskbarData.rc);
    }

    EnumDisplayMonitors(nullptr, nullptr, CollectDesktopWorkAreaProc,
                        reinterpret_cast<LPARAM>(&data));
    workAreas = std::move(data.workAreas);

    if (workAreas.empty()) {
        const POINT origin = {
            GetSystemMetrics(SM_XVIRTUALSCREEN),
            GetSystemMetrics(SM_YVIRTUALSCREEN)
        };
        const int width = GetSystemMetrics(SM_CXVIRTUALSCREEN);
        const int height = GetSystemMetrics(SM_CYVIRTUALSCREEN);
        if (width > 0 && height > 0) {
            workAreas.push_back({origin.x, origin.y, origin.x + width, origin.y + height});
        }
    }
}

bool SameWorkAreas(const std::vector<RECT>& first, const std::vector<RECT>& second) {
    if (first.size() != second.size()) return false;
    for (size_t i = 0; i < first.size(); ++i) {
        if (first[i].left != second[i].left || first[i].top != second[i].top ||
            first[i].right != second[i].right || first[i].bottom != second[i].bottom) {
            return false;
        }
    }
    return true;
}


bool CellFitsWorkArea(const std::vector<RECT>& workAreas, float x, float y,
                      const RECT& extent, float tolerance) {
    if (workAreas.empty()) return true;
    for (const RECT& area : workAreas) {
        if (x + extent.left >= area.left - tolerance &&
            x + extent.right <= area.right + tolerance &&
            y + extent.top >= area.top - tolerance &&
            y + extent.bottom <= area.bottom + tolerance) {
            return true;
        }
    }
    return false;
}

bool CellPointLess(const POINT& first, const POINT& second) {
    return first.y < second.y || (first.y == second.y && first.x < second.x);
}

bool ContainsCell(const std::vector<POINT>& sortedCells, int x, int y) {
    const POINT cell = {x, y};
    return std::binary_search(sortedCells.begin(), sortedCells.end(), cell,
                              CellPointLess);
}

void RenderWhiteboard() {
    if (!g_overlay || !IsWindow(g_overlay)) return;

    POINT origin = {
        GetSystemMetrics(SM_XVIRTUALSCREEN),
        GetSystemMetrics(SM_YVIRTUALSCREEN)
    };
    const int width = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    const int height = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (width <= 0 || height <= 0) return;

    const ULONGLONG areaCheckTick = GetTickCount64();
    const ULONGLONG releasedAt = g_releaseTick.load();
    const bool fading = releasedAt != 0;
    const float fadeProgress = fading
        ? std::clamp(static_cast<float>(areaCheckTick - releasedAt) / kWhiteboardFadeMs, 0.0f, 1.0f)
        : 0.0f;
    const float opacity = 1.0f - SmoothStep(fadeProgress);
    const bool sameCanvas = g_whiteboardDrawn.load() && IsWindowVisible(g_overlay) &&
        g_whiteboardOrigin.x == origin.x && g_whiteboardOrigin.y == origin.y &&
        g_whiteboardWidth == width && g_whiteboardHeight == height;
    if (sameCanvas && !fading && areaCheckTick - g_whiteboardAreaCheckTick < 100) return;

    const std::vector<RECT>& workAreas = g_dragWorkAreas;

    if (sameCanvas && !fading && SameWorkAreas(g_whiteboardWorkAreas, workAreas)) {
        g_whiteboardAreaCheckTick = areaCheckTick;
        return;
    }

    if (g_gpuRenderer) {
        if (!EnsureGpuSurface(width, height) ||
            !PositionGpuOverlay(origin, width, height)) {
            g_whiteboardDrawn = false;
            RecoverRenderer();
            return;
        }
    } else {
        if (!EnsureSurface(width, height) || !EnsureD2DResources()) return;
        RECT surfaceRect = {0, 0, g_surfaceWidth, g_surfaceHeight};
        if (FAILED(g_d2dDcTarget->BindDC(g_surface.dc, &surfaceRect))) return;
    }

    const float pitchX = static_cast<float>(std::max(16, g_pitchX));
    const float pitchY = static_cast<float>(std::max(16, g_pitchY));
    const float crossHalfSize = std::clamp(
        std::min(pitchX, pitchY) * 0.055f, 3.0f, 5.0f);
    const float edgeInset = 3.0f;

    g_d2dTarget->BeginDraw();
    g_d2dTarget->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));
    for (const RECT& area : workAreas) {
        const float left = static_cast<float>(area.left - origin.x) + edgeInset;
        const float top = static_cast<float>(area.top - origin.y) + edgeInset;
        const float right = static_cast<float>(area.right - origin.x) - edgeInset;
        const float bottom = static_cast<float>(area.bottom - origin.y) - edgeInset;
        const float innerWidth = right - left;
        const float innerHeight = bottom - top;
        if (innerWidth <= 0.0f || innerHeight <= 0.0f) continue;

        const float minDimension = std::min(innerWidth, innerHeight);
        const float cornerRadius = std::min(30.0f, minDimension * 0.035f);
        const int columns = std::max(1, static_cast<int>(std::floor(innerWidth / pitchX)));
        const int rows = std::max(1, static_cast<int>(std::floor(innerHeight / pitchY)));
        const float spacingX = innerWidth / columns;
        const float spacingY = innerHeight / rows;
        const D2D1_ROUNDED_RECT board = {
            D2D1::RectF(left, top, right, bottom), cornerRadius, cornerRadius
        };

        g_fillBrush->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.025f * opacity));
        g_borderBrush->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.55f * opacity));
        g_d2dTarget->FillRoundedRectangle(board, g_fillBrush);
        g_d2dTarget->DrawRoundedRectangle(board, g_borderBrush, 2.0f);

        g_borderBrush->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.34f * opacity));
        for (int row = 0; row < rows; ++row) {
            const float y = top + (row + 0.5f) * spacingY;
            for (int column = 0; column < columns; ++column) {
                const float x = left + (column + 0.5f) * spacingX;
                g_d2dTarget->DrawLine(
                    D2D1::Point2F(x - crossHalfSize, y),
                    D2D1::Point2F(x + crossHalfSize, y),
                    g_borderBrush, 1.25f);
                g_d2dTarget->DrawLine(
                    D2D1::Point2F(x, y - crossHalfSize),
                    D2D1::Point2F(x, y + crossHalfSize),
                    g_borderBrush, 1.25f);
            }
        }
    }

    if (FAILED(g_d2dTarget->EndDraw())) {
        g_whiteboardDrawn = false;
        if (g_gpuRenderer) RecoverRenderer();
        else ReleaseD2DTarget();
        return;
    }

    bool presented = false;
    if (g_gpuRenderer) {
        presented = PresentGpuFrame();
    } else {
        SIZE size = {width, height};
        POINT source = {0, 0};
        BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        presented = UpdateLayeredWindow(g_overlay, nullptr, &origin, &size,
            g_surface.dc, &source, 0, &blend, ULW_ALPHA) != FALSE;
        if (presented) {
            SetOverlayWindowPos(origin.x, origin.y, width, height,
                SWP_NOACTIVATE | SWP_SHOWWINDOW);
        }
    }
    if (!presented) {
        g_whiteboardDrawn = false;
        if (g_gpuRenderer) RecoverRenderer();
        return;
    }

    g_whiteboardOrigin = origin;
    g_whiteboardWidth = width;
    g_whiteboardHeight = height;
    g_whiteboardWorkAreas = workAreas;
    g_whiteboardAreaCheckTick = areaCheckTick;
    g_whiteboardDrawn = true;
}

bool RenderDropAnimation(ULONGLONG now) {
    if (!g_dropAnimationActive.load() || !g_overlay || !IsWindow(g_overlay)) return false;

    if (g_blurDropFadeActive.load()) {
        const ULONGLONG fadeStart = g_blurDropFadeStart.load();
        const ULONGLONG fadeElapsed = now >= fadeStart ? now - fadeStart : 0;
        const float fadeProgress = std::clamp(
            static_cast<float>(fadeElapsed) / kBlurDropFadeDurationMs,
            0.0f, 1.0f);
        const float blurOpacity = 1.0f - SmoothStep(fadeProgress);
        if (g_desktopGridEnabled.load() && g_desktopBlurEnabled.load() &&
            g_rendererReady && blurOpacity > 0.001f) {
            g_gridFrosted.Update(g_releaseCursor,
                static_cast<float>(g_desktopBlurAmount.load()), blurOpacity);
        } else {
            g_gridFrosted.Hide();
        }
        if (fadeProgress >= 1.0f) {
            g_blurDropFadeActive.store(false);
            g_gridFrosted.Hide();
        }
    }

    SharedSrwLockGuard imageGuard(g_dropImageLock);
    if (!g_dropAnimationActive.load()) return false;
    const float t = std::clamp(static_cast<float>(now - g_dropAnimationStart) /
                               kFolderDropAnimationMs, 0.0f, 1.0f);
    const float eased = t * t * (3.0f - 2.0f * t);
    const float shrink = 1.0f - 0.78f * eased;
    const float opacity = 1.0f - eased;

    POINT center = {
        static_cast<LONG>(std::lround(
            g_dropAnimationStartCenter.x +
            (g_dropAnimationTargetCenter.x - g_dropAnimationStartCenter.x) * eased)),
        static_cast<LONG>(std::lround(
            g_dropAnimationStartCenter.y +
            (g_dropAnimationTargetCenter.y - g_dropAnimationStartCenter.y) * eased))
    };

    if (t >= 1.0f) {
        g_dropAnimationActive.store(false);
        if (g_dropAnimationBitmap) {
            g_dropAnimationBitmap->Release();
            g_dropAnimationBitmap = nullptr;
            g_dropAnimationBitmapGeneration = UINT_MAX;
        }
        return false;
    }

    POINT origin = {GetSystemMetrics(SM_XVIRTUALSCREEN),
                    GetSystemMetrics(SM_YVIRTUALSCREEN)};
    const int width = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    const int height = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (width <= 0 || height <= 0) return false;
    if (g_gpuRenderer) {
        if (!EnsureGpuSurface(width, height) || !PositionGpuOverlay(origin, width, height)) return false;
    } else {
        if (!EnsureSurface(width, height) || !EnsureD2DResources()) return false;
        RECT surfaceRect = {0, 0, g_surfaceWidth, g_surfaceHeight};
        if (FAILED(g_d2dDcTarget->BindDC(g_surface.dc, &surfaceRect))) return false;
    }

    const unsigned bitmapGeneration = g_dragGeneration.load();
    if (g_dropAnimationBitmap &&
        g_dropAnimationBitmapGeneration != bitmapGeneration) {
        g_dropAnimationBitmap->Release();
        g_dropAnimationBitmap = nullptr;
        g_dropAnimationBitmapGeneration = UINT_MAX;
    }
    if (!g_dropAnimationBitmap) {
        const D2D1_BITMAP_PROPERTIES properties = {
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
            96.0f, 96.0f
        };
        if (FAILED(g_d2dTarget->CreateBitmap(
                D2D1::SizeU(static_cast<UINT32>(g_dropImageWidth),
                            static_cast<UINT32>(g_dropImageHeight)),
                g_dropImagePixels.data(),
                static_cast<UINT32>(g_dropImageWidth * sizeof(uint32_t)),
                &properties, &g_dropAnimationBitmap))) return false;
        g_dropAnimationBitmapGeneration = bitmapGeneration;
    }

    g_d2dTarget->BeginDraw();
    g_d2dTarget->Clear(D2D1::ColorF(0, 0, 0, 0));
    const float halfW = g_dropImageWidth * 0.5f * shrink;
    const float halfH = g_dropImageHeight * 0.5f * shrink;
    const D2D1_RECT_F destination = D2D1::RectF(
        static_cast<float>(center.x - origin.x) - halfW,
        static_cast<float>(center.y - origin.y) - halfH,
        static_cast<float>(center.x - origin.x) + halfW,
        static_cast<float>(center.y - origin.y) + halfH);
    g_d2dTarget->DrawBitmap(g_dropAnimationBitmap, destination, opacity,
                            D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
    if (FAILED(g_d2dTarget->EndDraw())) {
        if (g_gpuRenderer) RecoverRenderer(); else ReleaseD2DTarget();
        return false;
    }

    if (g_gpuRenderer) return PresentGpuFrame();
    SIZE size = {width, height};
    POINT source = {};
    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    if (!UpdateLayeredWindow(g_overlay, nullptr, &origin, &size,
            g_surface.dc, &source, 0, &blend, ULW_ALPHA)) return false;
    SetOverlayWindowPos(origin.x, origin.y, width, height,
                        SWP_NOACTIVATE | SWP_SHOWWINDOW);
    return true;
}

void ReleaseInactiveDropAnimationBitmap() {
    ExclusiveSrwLockGuard imageGuard(g_dropImageLock);
    if (!g_dropAnimationActive.load() && !g_cancelAnimationActive.load() &&
        g_dropAnimationBitmap) {
        g_dropAnimationBitmap->Release();
        g_dropAnimationBitmap = nullptr;
        g_dropAnimationBitmapGeneration = UINT_MAX;
    }
}

void RenderGrid() {
    if (!g_desktopGridEnabled.load()) {
        g_hasLastScene = false;
        HideOverlay();
        return;
    }
    SharedSrwLockGuard dragStateGuard(g_dragStateLock);
    if (!g_overlay || g_draggedIconOffsets.empty()) return;

    const unsigned generation = g_dragGeneration.load();
    if (generation != g_lastSceneGeneration) {
        g_lastSceneGeneration = generation;
        g_hasLastScene = false;
    }

    if (g_freePlacementMode.load()) {
        RenderWhiteboard();
        return;
    }


    const ULONGLONG releasedAt = g_releaseTick.load();
    const ULONGLONG now = GetTickCount64();
    const bool cancelAnimation = g_cancelAnimationActive.load();
    const float cancelProgress = cancelAnimation
        ? std::clamp(static_cast<float>(now - g_cancelAnimationStart) /
                     static_cast<float>(kCancelAnimationMs), 0.0f, 1.0f)
        : 0.0f;
    const float cancelPresence = cancelAnimation
        ? 1.0f - SmoothStep(cancelProgress)
        : 1.0f;
    POINT cursor = {};
    if (releasedAt) {
        cursor = g_releaseCursor;
    } else {
        GetCursorPos(&cursor);
    }

    if (g_iconTiltEnabled.load()) {
        UpdateTilt(cursor);
    } else {
        g_tiltX.store(0.0f);
        g_tiltY.store(0.0f);
    }

    const float fitTolerance = 4.0f;
    const float gridShiftY = static_cast<float>(
        std::lround(g_pitchY * kGridVerticalOffsetCells));
    const std::vector<RECT>& workAreas = g_dragWorkAreas;

    const POINT anchorCenter = {
        cursor.x + g_iconOffset.x,
        cursor.y + g_iconOffset.y
    };

    std::vector<POINT> iconCenters;
    std::vector<POINT> targetCells;
    iconCenters.reserve(g_draggedIconOffsets.size());
    targetCells.reserve(g_draggedIconOffsets.size());

    for (const POINT& offset : g_draggedIconOffsets) {
        const POINT center = {
            anchorCenter.x + offset.x,
            anchorCenter.y + offset.y
        };
        iconCenters.push_back(center);
        targetCells.push_back({0, 0});
    }

    const std::vector<POINT>& occupiedCells = g_occupiedCells;

    if (g_targetAnimations.size() != targetCells.size()) {
        g_targetAnimations.resize(targetCells.size());
    }

    for (size_t i = 0; i < targetCells.size(); ++i) {
        const POINT& center = iconCenters[i];
        const float gridX = static_cast<float>(center.x - g_baseCenter.x) / g_pitchX;
        const float gridY = static_cast<float>(center.y - g_baseCenter.y) / g_pitchY;
        int targetX = static_cast<int>(std::lround(gridX));
        int targetY = static_cast<int>(std::lround(gridY));
        const TargetAnimation& previous = g_targetAnimations[i];

        if (previous.cellX != INT_MIN && targetX != previous.cellX) {
            const float boundary = previous.cellX +
                (targetX > previous.cellX ? 0.5f : -0.5f) +
                (targetX > previous.cellX ? 1.0f : -1.0f) *
                    (kTargetHysteresisPixels / g_pitchX);
            if ((targetX > previous.cellX && gridX < boundary) ||
                (targetX < previous.cellX && gridX > boundary)) {
                targetX = previous.cellX;
            }
        }

        if (previous.cellY != INT_MIN && targetY != previous.cellY) {
            const float boundary = previous.cellY +
                (targetY > previous.cellY ? 0.5f : -0.5f) +
                (targetY > previous.cellY ? 1.0f : -1.0f) *
                    (kTargetHysteresisPixels / g_pitchY);
            if ((targetY > previous.cellY && gridY < boundary) ||
                (targetY < previous.cellY && gridY > boundary)) {
                targetY = previous.cellY;
            }
        }

        targetCells[i] = {targetX, targetY};
        TargetAnimation& animation = g_targetAnimations[i];
        if (animation.cellX != targetX || animation.cellY != targetY) {
            animation.cellX = targetX;
            animation.cellY = targetY;
            animation.started = now;
        }
    }


    {
        AcquireSRWLockExclusive(&g_dropTargetLock);
        if (!g_releaseTick.load() && !g_dropFinished.load()) {
            g_dropTargets.assign(targetCells.size(), DropTarget());
            for (size_t i = 0; i < targetCells.size(); ++i) {
                const POINT cell = targetCells[i];
                g_dropTargets[i].cell = cell;
                const float destinationX = static_cast<float>(
                    g_baseCenter.x + cell.x * g_pitchX);
                const float destinationY = static_cast<float>(
                    g_baseCenter.y - gridShiftY + cell.y * g_pitchY);
                g_dropTargets[i].free =
                    !ContainsCell(occupiedCells, cell.x, cell.y) &&
                    !ContainsCell(g_folderCells, cell.x, cell.y) &&
                    CellFitsWorkArea(workAreas, destinationX, destinationY,
                                     g_itemBoundsOffset, fitTolerance);
            }
        } else if (g_dropTargets.size() == targetCells.size()) {
            for (size_t i = 0; i < targetCells.size(); ++i) {
                targetCells[i] = g_dropTargets[i].cell;
            }
        }
        ReleaseSRWLockExclusive(&g_dropTargetLock);
    }

    int minCellX = INT_MAX, minCellY = INT_MAX;
    int maxCellX = INT_MIN, maxCellY = INT_MIN;
    for (const POINT& cell : targetCells) {
        minCellX = std::min(minCellX, static_cast<int>(cell.x) - kVisibleRadiusBounds);
        minCellY = std::min(minCellY, static_cast<int>(cell.y) - kVisibleRadiusBounds);
        maxCellX = std::max(maxCellX, static_cast<int>(cell.x) + kVisibleRadiusBounds);
        maxCellY = std::max(maxCellY, static_cast<int>(cell.y) + kVisibleRadiusBounds);
    }

    POINT surfaceOrigin = {
        g_baseCenter.x + minCellX * g_pitchX - g_pitchX / 2,
        g_baseCenter.y + minCellY * g_pitchY - g_pitchY / 2
    };

    const int columns = maxCellX - minCellX + 1;
    const int rows = maxCellY - minCellY + 1;
    int surfaceWidth = columns * g_pitchX;
    int surfaceHeight = rows * g_pitchY;
    if (!g_overlay || !IsWindow(g_overlay)) return;

    if (g_gpuRenderer) {
        surfaceOrigin = {
            GetSystemMetrics(SM_XVIRTUALSCREEN),
            GetSystemMetrics(SM_YVIRTUALSCREEN)
        };
        surfaceWidth = GetSystemMetrics(SM_CXVIRTUALSCREEN);
        surfaceHeight = GetSystemMetrics(SM_CYVIRTUALSCREEN);
        const uint64_t pixelCount = static_cast<uint64_t>(surfaceWidth) *
                                    static_cast<uint64_t>(surfaceHeight);
        if (surfaceWidth <= 0 || surfaceHeight <= 0 ||
            static_cast<UINT>(surfaceWidth) > g_gpuMaxSurfaceDimension ||
            static_cast<UINT>(surfaceHeight) > g_gpuMaxSurfaceDimension ||
            pixelCount > kGpuSurfacePixelLimit) {
            InitializeFallbackRenderer();
            return;
        }
        if (!EnsureGpuSurface(surfaceWidth, surfaceHeight) ||
            !PositionGpuOverlay(surfaceOrigin, surfaceWidth, surfaceHeight)) {
            RecoverRenderer();
            return;
        }
    } else {
        if (!EnsureSurface(surfaceWidth, surfaceHeight) || !EnsureD2DResources()) return;
        RECT surfaceRect = {0, 0, g_surfaceWidth, g_surfaceHeight};
        if (FAILED(g_d2dDcTarget->BindDC(g_surface.dc, &surfaceRect))) return;
    }

    const float cellSize = static_cast<float>(std::min(g_pitchX, g_pitchY));
    const float normalSize = cellSize * 0.68f;
    const float nearbyMaxSize = cellSize * 0.93f;
    const float targetStartSize = cellSize * 0.68f;
    const float targetEndSize = cellSize * 0.99f;
    const float corner = cellSize * kCornerScale;
    const float border = std::max(1.2f, cellSize / 90.0f * kBorderScale);
    const float radiusX = g_pitchX * kVisibleRadiusCells;
    const float radiusY = g_pitchY * kVisibleRadiusCells;

    const float sinceGrab = static_cast<float>(now - g_dragStartTick);
    const float settle = releasedAt
        ? std::clamp(static_cast<float>(now - releasedAt) / kSettleMs, 0.0f, 1.0f)
        : 0.0f;


    uint64_t sceneHash = 1469598103934665603ull;
    sceneHash = MixSceneHash(sceneHash, g_baseCenter.x);
    sceneHash = MixSceneHash(sceneHash, g_baseCenter.y);
    sceneHash = MixSceneHash(sceneHash, g_pitchX);
    sceneHash = MixSceneHash(sceneHash, g_pitchY);
    sceneHash = MixSceneHash(sceneHash, g_gridOpacity.load());
    sceneHash = MixSceneHash(sceneHash, g_desktopBlurEnabled.load());
    sceneHash = MixSceneHash(sceneHash, g_desktopBlurAmount.load());
    sceneHash = MixSceneHash(sceneHash, g_folderHighlightEnabled.load());
    sceneHash = MixSceneHash(sceneHash, g_occupiedCellHighlightEnabled.load());
    sceneHash = MixSceneHash(sceneHash, g_iconTiltEnabled.load());
    sceneHash = MixSceneHash(sceneHash, g_itemBoundsOffset.left);
    sceneHash = MixSceneHash(sceneHash, g_itemBoundsOffset.top);
    sceneHash = MixSceneHash(sceneHash, g_itemBoundsOffset.right);
    sceneHash = MixSceneHash(sceneHash, g_itemBoundsOffset.bottom);
    for (const POINT& center : iconCenters) {
        sceneHash = MixSceneHash(sceneHash, center.x);
        sceneHash = MixSceneHash(sceneHash, center.y);
    }
    for (const POINT& cell : targetCells) {
        sceneHash = MixSceneHash(sceneHash, cell.x);
        sceneHash = MixSceneHash(sceneHash, cell.y);
    }
    for (const POINT& cell : occupiedCells) {
        sceneHash = MixSceneHash(sceneHash, cell.x);
        sceneHash = MixSceneHash(sceneHash, cell.y);
    }
    for (const POINT& cell : g_folderCells) {
        sceneHash = MixSceneHash(sceneHash, cell.x);
        sceneHash = MixSceneHash(sceneHash, cell.y);
    }
    for (const POINT& cell : g_recycleBinCells) {
        sceneHash = MixSceneHash(sceneHash, cell.x);
        sceneHash = MixSceneHash(sceneHash, cell.y);
    }
    for (const RECT& area : workAreas) {
        sceneHash = MixSceneHash(sceneHash, area.left);
        sceneHash = MixSceneHash(sceneHash, area.top);
        sceneHash = MixSceneHash(sceneHash, area.right);
        sceneHash = MixSceneHash(sceneHash, area.bottom);
    }

    bool timedAnimationActive = sinceGrab <
        kAppearMs + kAppearStaggerMs * (kVisibleRadiusCells + 0.5f);
    if (cancelAnimation && cancelProgress < 1.0f) {
        timedAnimationActive = true;
    }
    if (releasedAt && now - releasedAt < static_cast<ULONGLONG>(kSettleMs)) {
        timedAnimationActive = true;
    }
    for (const TargetAnimation& animation : g_targetAnimations) {
        if (animation.started && now - animation.started < 180) {
            timedAnimationActive = true;
            break;
        }
    }
    if (g_hasLastScene && !timedAnimationActive && !g_lastFrameWasAnimated &&
        sceneHash == g_lastSceneHash) {
        return;
    }

    g_d2dTarget->BeginDraw();
    g_d2dTarget->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            const int cellX = minCellX + column;
            const int cellY = minCellY + row;
            const float screenX = static_cast<float>(g_baseCenter.x + cellX * g_pitchX);
            const float screenY = static_cast<float>(g_baseCenter.y + cellY * g_pitchY);


            if (!CellFitsWorkArea(workAreas, screenX, screenY - gridShiftY,
                                  g_itemBoundsOffset, fitTolerance)) continue;

            float proximity = 0.0f;
            float nearestCells = 1000.0f;
            int targetIndex = -1;

            for (size_t i = 0; i < targetCells.size(); ++i) {
                const float dx = (screenX - iconCenters[i].x) / radiusX;
                const float dy = (screenY - iconCenters[i].y) / radiusY;
                const float distance = std::sqrt(dx * dx + dy * dy);
                nearestCells = std::min(nearestCells, distance * kVisibleRadiusCells);
                if (distance <= 1.0f) {
                    proximity = std::max(proximity, 1.0f - SmoothStep(distance));
                }

                if (targetCells[i].x == cellX && targetCells[i].y == cellY) {
                    targetIndex = static_cast<int>(i);
                }
            }

            const bool isDropCell = targetIndex >= 0;
            const bool occupiedHighlightEnabled =
                g_occupiedCellHighlightEnabled.load();
            const bool isOccupied = occupiedHighlightEnabled &&
                ContainsCell(occupiedCells, cellX, cellY);
            const bool isRecycleBin = occupiedHighlightEnabled &&
                ContainsCell(g_recycleBinCells, cellX, cellY);
            const bool isFolder = g_folderHighlightEnabled.load() &&
                ContainsCell(g_folderCells, cellX, cellY);
            if (isDropCell) proximity = std::max(proximity, 0.96f);
            if (proximity <= 0.015f) continue;

            float squareSize = normalSize +
                (nearbyMaxSize - normalSize) * proximity;
            float fillAlpha = 2.0f + 14.0f * proximity;
            float borderAlpha = 6.0f + 104.0f * proximity;
            float cellBorder = border;

            if (isDropCell) {
                const ULONGLONG elapsed = now - g_targetAnimations[targetIndex].started;
                const float progress = SmoothStep(
                    static_cast<float>(std::min<ULONGLONG>(elapsed, 180)) / 180.0f);
                squareSize = targetStartSize +
                    (targetEndSize - targetStartSize) * progress;
                fillAlpha = 30.0f + 20.0f * progress;
                borderAlpha = 205.0f;
                cellBorder = border * 1.35f;
            }


            if (isRecycleBin) {
                fillAlpha = isDropCell ? 50.0f : 4.0f + 46.0f * proximity;
                borderAlpha = isDropCell ? 200.0f : 6.0f + 194.0f * proximity;
                cellBorder = std::max(cellBorder, border * 1.75f);
            } else if (isFolder) {
                fillAlpha = isDropCell ? 50.0f : 4.0f + 46.0f * proximity;
                borderAlpha = isDropCell ? 200.0f : 6.0f + 194.0f * proximity;
                cellBorder = std::max(cellBorder, border * 1.45f);
            } else if (isOccupied) {
                fillAlpha = isDropCell ? 50.0f : 3.0f + 37.0f * proximity;
                borderAlpha = isDropCell ? 200.0f : 6.0f + 194.0f * proximity;
                cellBorder = std::max(cellBorder, border * 1.75f);
            }


            float presence = SmoothStep(
                (sinceGrab - kAppearStaggerMs * nearestCells) / kAppearMs);
            if (settle > 0.0f && !cancelAnimation) {
                if (isDropCell) {

                    const float press = SmoothStep(std::min(1.0f, settle / 0.5f));
                    squareSize += (cellSize * 0.86f - squareSize) * press;
                    fillAlpha += 35.0f * std::sin(3.14159265f * std::min(1.0f, settle / 0.5f));
                    presence *= 1.0f - SmoothStep((settle - 0.45f) / 0.55f);
                } else {
                    presence *= 1.0f - SmoothStep(settle);
                }
            }
            presence *= cancelPresence;
            if (presence <= 0.01f) continue;
            squareSize *= 0.88f + 0.12f * presence;
            const float configuredOpacity = g_gridOpacity.load() / 100.0f;
            fillAlpha *= presence * configuredOpacity;
            borderAlpha *= presence * configuredOpacity;

            const float halfSize = squareSize * 0.5f;
            const float centerX = g_gpuRenderer
                ? screenX - surfaceOrigin.x
                : (column + 0.5f) * g_pitchX;
            const float centerY = g_gpuRenderer
                ? screenY - surfaceOrigin.y
                : (row + 0.5f) * g_pitchY;

            const float radius = std::min(corner, squareSize * 0.25f);
            const D2D1_ROUNDED_RECT roundedRect = {
                D2D1::RectF(
                    centerX - halfSize,
                    centerY - halfSize,
                    centerX + halfSize,
                    centerY + halfSize),
                radius,
                radius
            };
            const float red = isRecycleBin ? 1.0f : (isFolder ? 1.0f :
                (isOccupied ? 0.08f : 1.0f));
            const float green = isRecycleBin ? 0.08f : (isFolder ? 0.72f :
                (isOccupied ? 0.42f : 1.0f));
            const float blue = isRecycleBin ? 0.08f : (isFolder ? 0.0f :
                (isOccupied ? 1.0f : 1.0f));
            g_fillBrush->SetColor(D2D1::ColorF(
                red, green, blue,
                std::clamp(fillAlpha / 255.0f, 0.0f, 1.0f)));
            g_borderBrush->SetColor(D2D1::ColorF(
                red, green, blue,
                std::clamp(borderAlpha / 255.0f, 0.0f, 1.0f)));

            g_d2dTarget->FillRoundedRectangle(roundedRect, g_fillBrush);
            g_d2dTarget->DrawRoundedRectangle(
                roundedRect, g_borderBrush, cellBorder);
        }
    }

    if (cancelAnimation && cancelProgress < 1.0f) {
        SharedSrwLockGuard imageGuard(g_dropImageLock);
        if (g_dropImageWidth > 0 && g_dropImageHeight > 0 &&
            !g_dropImagePixels.empty()) {
            const unsigned bitmapGeneration = g_dragGeneration.load();
            if (g_dropAnimationBitmap &&
                g_dropAnimationBitmapGeneration != bitmapGeneration) {
                g_dropAnimationBitmap->Release();
                g_dropAnimationBitmap = nullptr;
                g_dropAnimationBitmapGeneration = UINT_MAX;
            }
            if (!g_dropAnimationBitmap) {
                const D2D1_BITMAP_PROPERTIES properties = {
                    D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                      D2D1_ALPHA_MODE_PREMULTIPLIED),
                    96.0f, 96.0f
                };
                if (SUCCEEDED(g_d2dTarget->CreateBitmap(
                        D2D1::SizeU(static_cast<UINT32>(g_dropImageWidth),
                                    static_cast<UINT32>(g_dropImageHeight)),
                        g_dropImagePixels.data(),
                        static_cast<UINT32>(g_dropImageWidth * sizeof(uint32_t)),
                        &properties, &g_dropAnimationBitmap))) {
                    g_dropAnimationBitmapGeneration = bitmapGeneration;
                }
            }

            if (g_dropAnimationBitmap) {
                const float eased = SmoothStep(cancelProgress);
                const float opacity = 1.0f - eased;
                const float centerX = static_cast<float>(
                    cursor.x - g_dropImageOffset.x +
                    g_dropImageWidth * 0.5f - surfaceOrigin.x);
                const float centerY = static_cast<float>(
                    cursor.y - g_dropImageOffset.y +
                    g_dropImageHeight * 0.5f - surfaceOrigin.y);
                const float halfW = g_dropImageWidth * 0.5f;
                const float halfH = g_dropImageHeight * 0.5f;
                const D2D1_RECT_F destination = D2D1::RectF(
                    centerX - halfW, centerY - halfH,
                    centerX + halfW, centerY + halfH);
                g_d2dTarget->DrawBitmap(
                    g_dropAnimationBitmap, destination, opacity,
                    D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            }
        }
    }

    const HRESULT drawResult = g_d2dTarget->EndDraw();
    if (FAILED(drawResult)) {
        g_hasLastScene = false;
        g_lastFrameWasAnimated = false;
        if (g_gpuRenderer) RecoverRenderer();
        else ReleaseD2DTarget();
        return;
    }

    dragStateGuard.Unlock();
    if (g_desktopBlurEnabled.load()) {
        float blurOpacity = 1.0f;
        if (g_blurDropFadeActive.load()) {
            const ULONGLONG fadeStart = g_blurDropFadeStart.load();
            const ULONGLONG fadeElapsed = now >= fadeStart ? now - fadeStart : 0;
            const float progress = std::clamp(
                static_cast<float>(fadeElapsed) / kBlurDropFadeDurationMs,
                0.0f, 1.0f);
            const float eased = progress * progress * (3.0f - 2.0f * progress);
            blurOpacity = 1.0f - eased;
        }
        if (blurOpacity > 0.001f) {
            g_gridFrosted.Update(cursor,
                static_cast<float>(g_desktopBlurAmount.load()), blurOpacity);
            // Keep rendering even if the scene is static, until the fade ends.
            timedAnimationActive |= g_gridFrosted.IsFadingIn();
        } else {
            g_gridFrosted.Hide();
        }
    } else {
        g_gridFrosted.Hide();
    }

    if (g_gpuRenderer) {
        if (!PresentGpuFrame()) {
            RecoverRenderer();
        } else {
            g_lastSceneHash = sceneHash;
            g_hasLastScene = true;
            g_lastFrameWasAnimated = timedAnimationActive;
        }
        return;
    }

    SIZE size = {g_surfaceWidth, g_surfaceHeight};
    POINT source = {0, 0};
    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    if (UpdateLayeredWindow(g_overlay, nullptr, &surfaceOrigin, &size,
            g_surface.dc, &source, 0, &blend, ULW_ALPHA)) {
        g_lastSceneHash = sceneHash;
        g_hasLastScene = true;
        g_lastFrameWasAnimated = timedAnimationActive;
        SetOverlayWindowPos(surfaceOrigin.x, surfaceOrigin.y,
            size.cx, size.cy, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    } else {
        g_hasLastScene = false;
        g_lastFrameWasAnimated = false;
    }
}

void StopDrag() {
    g_cancelAnimationActive.store(false);
    HWND listView = g_listView.load();
    if (g_dragImageListViewSubclassed.exchange(false) && listView && IsWindow(listView)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(listView, DragImageSubclassProc);
    }
    ExclusiveSrwLockGuard dragStateGuard(g_dragStateLock);
    g_dragActive = false;
    g_dropAnimationActive.store(false);
    {
        ExclusiveSrwLockGuard imageGuard(g_dropImageLock);
        g_dropImagePixels.clear();
        g_dropImageWidth = g_dropImageHeight = 0;
        g_dropImageOffset = {};
    }
    g_freePlacementMode = false;
    g_whiteboardDrawn = false;
    g_draggedIconOffsets.clear();
    g_folderCells.clear();
    g_folderDropRects.clear();
    g_recycleBinCells.clear();
    g_occupiedCells.clear();
    g_targetAnimations.clear();
    g_lastCursorQpc = 0;
    g_tiltX.store(0.0f);
    g_tiltY.store(0.0f);
    g_dropFinished = false;
    g_releaseTick = 0;
    g_draggedItemIndices.clear();
}

int PositiveModulo(int value, int divisor) {
    const int remainder = value % divisor;
    return remainder < 0 ? remainder + divisor : remainder;
}

int Median(std::vector<int>& values) {
    if (values.empty()) return 0;
    const size_t middle = values.size() / 2;
    std::nth_element(values.begin(), values.begin() + middle, values.end());
    return values[middle];
}

POINT GetDesktopGridOrigin(HWND listView, POINT referenceCenter) {
    std::vector<int> phasesX;
    std::vector<int> phasesY;
    const int itemCount = static_cast<int>(SendMessageW(listView, LVM_GETITEMCOUNT, 0, 0));

    phasesX.reserve(itemCount);
    phasesY.reserve(itemCount);

    for (int index = 0; index < itemCount; ++index) {
        RECT rect = {};
        rect.left = LVIR_ICON;
        if (!SendMessageW(listView, LVM_GETITEMRECT, index,
                          reinterpret_cast<LPARAM>(&rect))) continue;

        POINT center = {
            (rect.left + rect.right) / 2,
            (rect.top + rect.bottom) / 2
        };
        if (!ClientToScreen(listView, &center)) continue;

        phasesX.push_back(PositiveModulo(center.x, g_pitchX));
        phasesY.push_back(PositiveModulo(center.y, g_pitchY));
    }

    if (phasesX.empty() || phasesY.empty()) return referenceCenter;

    const int phaseX = Median(phasesX);
    const int phaseY = Median(phasesY);
    return {
        phaseX + static_cast<int>(std::lround(
            static_cast<double>(referenceCenter.x - phaseX) / g_pitchX)) * g_pitchX,
        phaseY + static_cast<int>(std::lround(
            static_cast<double>(referenceCenter.y - phaseY) / g_pitchY)) * g_pitchY
    };
}

class ScopedComInitialization {
public:
    ScopedComInitialization()
        : m_result(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED)) {}

    ~ScopedComInitialization() {
        if (SUCCEEDED(m_result)) CoUninitialize();
    }

    bool IsAvailable() const {
        return SUCCEEDED(m_result) || m_result == RPC_E_CHANGED_MODE;
    }

private:
    HRESULT m_result;
};

HRESULT GetDesktopFolderView(IFolderView** folderView) {
    if (!folderView) return E_POINTER;
    *folderView = nullptr;

    IShellWindows* shellWindows = nullptr;
    IDispatch* desktopDispatch = nullptr;
    IServiceProvider* serviceProvider = nullptr;
    IShellBrowser* shellBrowser = nullptr;
    IShellView* shellView = nullptr;

    HRESULT hr = CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
        IID_IShellWindows, reinterpret_cast<void**>(&shellWindows));
    if (SUCCEEDED(hr)) {
        VARIANT location = {};
        location.vt = VT_I4;
        location.lVal = CSIDL_DESKTOP;
        VARIANT root = {};
        root.vt = VT_EMPTY;
        long desktopWindow = 0;
        hr = shellWindows->FindWindowSW(&location, &root, SWC_DESKTOP,
            &desktopWindow, SWFO_NEEDDISPATCH, &desktopDispatch);
    }
    if (SUCCEEDED(hr)) {
        hr = desktopDispatch->QueryInterface(IID_IServiceProvider,
            reinterpret_cast<void**>(&serviceProvider));
    }
    if (SUCCEEDED(hr)) {
        hr = serviceProvider->QueryService(SID_STopLevelBrowser,
            IID_IShellBrowser, reinterpret_cast<void**>(&shellBrowser));
    }
    if (SUCCEEDED(hr)) hr = shellBrowser->QueryActiveShellView(&shellView);
    if (SUCCEEDED(hr)) {
        hr = shellView->QueryInterface(IID_IFolderView,
            reinterpret_cast<void**>(folderView));
    }

    if (shellView) shellView->Release();
    if (shellBrowser) shellBrowser->Release();
    if (serviceProvider) serviceProvider->Release();
    if (desktopDispatch) desktopDispatch->Release();
    if (shellWindows) shellWindows->Release();
    return hr;
}

struct RecycleBinIdentity {
    PIDLIST_ABSOLUTE absolutePidl = nullptr;
    IShellFolder* parentFolder = nullptr;
    PCUITEMID_CHILD childPidl = nullptr;

    ~RecycleBinIdentity() {
        if (parentFolder) parentFolder->Release();
        if (absolutePidl) CoTaskMemFree(absolutePidl);
    }

    bool Initialize() {
        if (FAILED(SHGetKnownFolderIDList(FOLDERID_RecycleBinFolder,
                KF_FLAG_DEFAULT, nullptr, &absolutePidl))) {
            return false;
        }

        if (FAILED(SHBindToParent(absolutePidl, IID_IShellFolder,
                reinterpret_cast<void**>(&parentFolder), &childPidl))) {
            CoTaskMemFree(absolutePidl);
            absolutePidl = nullptr;
            childPidl = nullptr;
            return false;
        }

        return true;
    }

    bool Matches(PCUITEMID_CHILD itemPidl) const {
        if (!parentFolder || !childPidl || !itemPidl) return false;
        const HRESULT comparison = parentFolder->CompareIDs(0, itemPidl, childPidl);
        return SUCCEEDED(comparison) && HRESULT_CODE(comparison) == 0;
    }
};

bool IsDesktopFolderItem(IFolderView* folderView,
                         IShellFolder* desktopFolder,
                         int index,
                         const RecycleBinIdentity* recycleBin,
                         bool* isRecycleBinItem = nullptr) {
    if (isRecycleBinItem) *isRecycleBinItem = false;
    if (!folderView || !desktopFolder) return false;

    PITEMID_CHILD itemPidl = nullptr;
    if (FAILED(folderView->Item(index, &itemPidl)) || !itemPidl) return false;

    const bool isRecycleBin = recycleBin && recycleBin->Matches(itemPidl);
    if (isRecycleBinItem) *isRecycleBinItem = isRecycleBin;
    bool isFolder = false;
    if (!isRecycleBin) {
        PCUITEMID_CHILD children[] = {itemPidl};
        SFGAOF attributes = SFGAO_FOLDER;
        if (SUCCEEDED(desktopFolder->GetAttributesOf(
                ARRAYSIZE(children), children, &attributes))) {
            isFolder = (attributes & SFGAO_FOLDER) != 0;
        }
    }

    CoTaskMemFree(itemPidl);
    return isRecycleBin || isFolder;
}

void CacheFolderCells(HWND listView, int draggedIndex) {
    g_folderCells.clear();
    g_folderDropRects.clear();
    g_recycleBinCells.clear();
    g_occupiedCells.clear();
    if (!listView || !IsWindow(listView)) return;

    ScopedComInitialization com;
    IFolderView* folderView = nullptr;
    IShellFolder* desktopFolder = nullptr;
    RecycleBinIdentity recycleBin;
    const bool haveView = com.IsAvailable() &&
        SUCCEEDED(GetDesktopFolderView(&folderView)) && folderView &&
        SUCCEEDED(folderView->GetFolder(IID_IShellFolder,
            reinterpret_cast<void**>(&desktopFolder))) && desktopFolder;
    const bool haveRecycleBin = haveView && recycleBin.Initialize();

    const int itemCount = static_cast<int>(SendMessageW(
        listView, LVM_GETITEMCOUNT, 0, 0));
    g_occupiedCells.reserve(itemCount);
    g_folderCells.reserve(itemCount);
    for (int index = 0; index < itemCount; ++index) {
        const UINT state = static_cast<UINT>(SendMessageW(
            listView, LVM_GETITEMSTATE, index, LVIS_SELECTED));
        if ((state & LVIS_SELECTED) || index == draggedIndex) continue;

        RECT itemRect = {};
        itemRect.left = LVIR_ICON;
        if (!SendMessageW(listView, LVM_GETITEMRECT, index,
                          reinterpret_cast<LPARAM>(&itemRect))) continue;

        POINT center = {
            (itemRect.left + itemRect.right) / 2,
            (itemRect.top + itemRect.bottom) / 2
        };
        if (!ClientToScreen(listView, &center)) continue;

        const int cellX = static_cast<int>(std::lround(
            static_cast<float>(center.x - g_baseCenter.x) / g_pitchX));
        const int cellY = static_cast<int>(std::lround(
            static_cast<float>(center.y - g_baseCenter.y) / g_pitchY));
        const POINT cell = {cellX, cellY};
        g_occupiedCells.push_back(cell);
        bool isRecycleBin = false;
        const bool isFolder = haveView && IsDesktopFolderItem(folderView,
            desktopFolder, index, haveRecycleBin ? &recycleBin : nullptr,
            &isRecycleBin);
        if (isRecycleBin) g_recycleBinCells.push_back(cell);
        if (isFolder) {
            g_folderCells.push_back(cell);
            RECT bounds = {};
            bounds.left = LVIR_BOUNDS;
            if (SendMessageW(listView, LVM_GETITEMRECT, index,
                             reinterpret_cast<LPARAM>(&bounds))) {
                POINT topLeft = {bounds.left, bounds.top};
                POINT bottomRight = {bounds.right, bounds.bottom};
                if (ClientToScreen(listView, &topLeft) &&
                    ClientToScreen(listView, &bottomRight)) {
                    bounds = {topLeft.x, topLeft.y,
                              bottomRight.x, bottomRight.y};
                    g_folderDropRects.push_back(bounds);
                }
            }
        }
    }

    if (desktopFolder) desktopFolder->Release();
    if (folderView) folderView->Release();
    std::sort(g_occupiedCells.begin(), g_occupiedCells.end(), CellPointLess);
    std::sort(g_folderCells.begin(), g_folderCells.end(), CellPointLess);
}


struct IconSettle {
    int index = 0;
    POINT start = {};
    POINT finalPos = {};
};

SRWLOCK g_iconSettleLock = SRWLOCK_INIT;
std::vector<IconSettle> g_iconSettles;
std::atomic<bool> g_iconSettleActive{false};
ULONGLONG g_iconSettleStart = 0;
LARGE_INTEGER g_iconSettleStartQpc = {};
LARGE_INTEGER g_iconSettleQpcFrequency = {};
bool g_iconSettleRestoreSnap = false;

constexpr UINT_PTR kIconSettleSubclassId = 0x4F444749;

struct IconSettleFrameItem {
    int index = 0;
    POINT pos = {};
};

SRWLOCK g_iconSettleFrameLock = SRWLOCK_INIT;
std::vector<IconSettleFrameItem> g_pendingIconSettleFrame;
bool g_pendingIconSettleRestoreSnap = false;
bool g_iconSettleFrameMessagePending = false;
std::atomic<bool> g_iconSettleSubclassInstalled{false};
std::atomic<HWND> g_iconSettleSubclassWindow{nullptr};
SRWLOCK g_iconSettleSubclassLock = SRWLOCK_INIT;
uint64_t g_iconSettleSubclassGeneration = 0;

LRESULT CALLBACK IconSettleSubclassProc(HWND hwnd, UINT message, WPARAM wParam,
                                        LPARAM lParam, DWORD_PTR refData) {
    (void)refData;
    if (!g_iconSettleFrameMessage || message != g_iconSettleFrameMessage) {
        return DefSubclassProc(hwnd, message, wParam, lParam);
    }
    if (hwnd != g_listView.load()) return 0;

    std::vector<IconSettleFrameItem> frame;
    bool restoreSnap = false;
    AcquireSRWLockExclusive(&g_iconSettleFrameLock);
    frame.swap(g_pendingIconSettleFrame);
    restoreSnap = g_pendingIconSettleRestoreSnap;
    g_pendingIconSettleRestoreSnap = false;
    g_iconSettleFrameMessagePending = false;
    ReleaseSRWLockExclusive(&g_iconSettleFrameLock);

    for (const IconSettleFrameItem& item : frame) {
        DefSubclassProc(hwnd, LVM_SETITEMPOSITION, item.index,
                        MAKELPARAM(item.pos.x, item.pos.y));
    }
    if (restoreSnap) {
        DefSubclassProc(hwnd, LVM_SETEXTENDEDLISTVIEWSTYLE,
                        LVS_EX_SNAPTOGRID, LVS_EX_SNAPTOGRID);
    }
    return 0;
}

void RemoveIconSettleSubclass() {
    HWND hwnd = nullptr;
    AcquireSRWLockExclusive(&g_iconSettleSubclassLock);
    ++g_iconSettleSubclassGeneration;
    hwnd = g_iconSettleSubclassWindow.exchange(nullptr);
    g_iconSettleSubclassInstalled.store(false);
    ReleaseSRWLockExclusive(&g_iconSettleSubclassLock);

    if (hwnd && IsWindow(hwnd)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            hwnd, IconSettleSubclassProc);
    }
}

bool InstallIconSettleSubclass(HWND hwnd) {
    if (!g_iconSettleFrameMessage) return false;
    if (!hwnd || !IsWindow(hwnd)) return false;

    HWND installedOn = nullptr;
    uint64_t generation = 0;
    AcquireSRWLockExclusive(&g_iconSettleSubclassLock);
    installedOn = g_iconSettleSubclassWindow.load();
    if (installedOn == hwnd && g_iconSettleSubclassInstalled.load()) {
        ReleaseSRWLockExclusive(&g_iconSettleSubclassLock);
        return true;
    }
    generation = ++g_iconSettleSubclassGeneration;
    g_iconSettleSubclassWindow.store(nullptr);
    g_iconSettleSubclassInstalled.store(false);
    ReleaseSRWLockExclusive(&g_iconSettleSubclassLock);

    if (installedOn && IsWindow(installedOn)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            installedOn, IconSettleSubclassProc);
    }

    const bool installed = WindhawkUtils::SetWindowSubclassFromAnyThread(
        hwnd, IconSettleSubclassProc, kIconSettleSubclassId);

    AcquireSRWLockExclusive(&g_iconSettleSubclassLock);
    const bool keepInstalled = installed &&
        generation == g_iconSettleSubclassGeneration &&
        g_listView.load() == hwnd;
    if (keepInstalled) {
        g_iconSettleSubclassInstalled.store(true);
        g_iconSettleSubclassWindow.store(hwnd);
    }
    ReleaseSRWLockExclusive(&g_iconSettleSubclassLock);

    if (installed && !keepInstalled && IsWindow(hwnd)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            hwnd, IconSettleSubclassProc);
    }
    return keepInstalled;
}

void FinishIconSettle() {
    if (!g_iconSettleActive.load()) return;
    std::vector<IconSettle> settles;
    bool restoreSnap = false;
    AcquireSRWLockExclusive(&g_iconSettleLock);
    settles.swap(g_iconSettles);
    restoreSnap = g_iconSettleRestoreSnap;
    g_iconSettleRestoreSnap = false;
    g_iconSettleActive = false;
    ReleaseSRWLockExclusive(&g_iconSettleLock);

    HWND listView = g_listView.load();
    if (!listView || !IsWindow(listView)) return;
    for (const IconSettle& item : settles) {
        SendMessageW(listView, LVM_SETITEMPOSITION, item.index,
                     MAKELPARAM(item.finalPos.x, item.finalPos.y));
    }
    if (restoreSnap) {
        SendMessageW(listView, LVM_SETEXTENDEDLISTVIEWSTYLE,
                     LVS_EX_SNAPTOGRID, LVS_EX_SNAPTOGRID);
    }
    AcquireSRWLockExclusive(&g_iconSettleFrameLock);
    g_pendingIconSettleFrame.clear();
    g_pendingIconSettleRestoreSnap = false;
    ReleaseSRWLockExclusive(&g_iconSettleFrameLock);
}

bool IsDesktopFolderDropTargetAtCursor(HWND listView, RECT* targetBounds = nullptr) {
    if (!listView || !IsWindow(listView)) return false;

    std::vector<RECT> folderRects;
    {
        SharedSrwLockGuard dragStateGuard(g_dragStateLock);
        folderRects = g_folderDropRects;
    }
    POINT cursor = {};
    if (!GetCursorPos(&cursor)) return false;
    HWND dropWindow = WindowFromPoint(cursor);
    HWND defView = g_defView.load();
    const bool overDesktop = dropWindow == listView || IsChild(listView, dropWindow) ||
        (defView && (dropWindow == defView || IsChild(defView, dropWindow)));
    if (!overDesktop) return false;

    for (const RECT& folderBounds : folderRects) {
        if (PtInRect(&folderBounds, cursor)) {
            if (targetBounds) *targetBounds = folderBounds;
            return true;
        }
    }
    return false;
}

void BeginDropAnimation(bool droppedOnFolderTarget, const RECT& folderBounds) {
    if (!droppedOnFolderTarget) return;
    HWND listView = g_listView.load();
    if (!listView || !IsWindow(listView)) return;

    std::vector<int> draggedIndices;
    int dragItemCount = 0;
    {
        SharedSrwLockGuard dragStateGuard(g_dragStateLock);
        draggedIndices = g_draggedItemIndices;
        dragItemCount = g_dragItemCount;
    }

    const int currentItemCount = static_cast<int>(
        SendMessageW(listView, LVM_GETITEMCOUNT, 0, 0));
    if (currentItemCount == dragItemCount && !draggedIndices.empty()) {
        g_suppressedDesktopIndices = draggedIndices;
        g_suppressedItemCount = currentItemCount;
        g_hideStartTick.store(GetTickCount64());
        g_hideDroppedItems.store(true);
        RedrawWindow(listView, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
    }

    ExclusiveSrwLockGuard imageGuard(g_dropImageLock);
    if (g_dropImageWidth <= 0 || g_dropImageHeight <= 0 ||
        g_dropImagePixels.size() != static_cast<size_t>(g_dropImageWidth) *
                                    static_cast<size_t>(g_dropImageHeight)) {
        return;
    }

    POINT cursor = {};
    if (!GetCursorPos(&cursor)) return;
    const POINT imageTopLeft = {cursor.x - g_dropImageOffset.x,
                                cursor.y - g_dropImageOffset.y};
    g_dropAnimationStartCenter = {
        imageTopLeft.x + g_dropImageWidth / 2,
        imageTopLeft.y + g_dropImageHeight / 2};
    g_dropAnimationTargetCenter = {
        (folderBounds.left + folderBounds.right) / 2,
        (folderBounds.top + folderBounds.bottom) / 2};
    g_dropAnimationStart = GetTickCount64();
    g_dropAnimationActive.store(true);
}



void BeginIconSettle(bool droppedOnFolderTarget) {
    HWND listView = g_listView.load();
    if (!listView || !IsWindow(listView)) return;
    FinishIconSettle();
    if (droppedOnFolderTarget) return;
    if (!g_iconSettlingEnabled.load()) return;
    if (GetWindowLongPtrW(listView, GWL_STYLE) & LVS_AUTOARRANGE) return;

    std::vector<int> draggedItemIndices;
    std::vector<POINT> draggedIconOffsets;
    POINT iconOffset = {};
    POINT baseCenter = {};
    int pitchX = 96;
    int pitchY = 96;
    int dragItemCount = 0;
    {
        SharedSrwLockGuard dragStateGuard(g_dragStateLock);
        draggedItemIndices = g_draggedItemIndices;
        draggedIconOffsets = g_draggedIconOffsets;
        iconOffset = g_iconOffset;
        baseCenter = g_baseCenter;
        pitchX = g_pitchX;
        pitchY = g_pitchY;
        dragItemCount = g_dragItemCount;
    }
    if (draggedItemIndices.size() != draggedIconOffsets.size()) return;

    POINT cursor = {};
    GetCursorPos(&cursor);
    HWND dropWindow = WindowFromPoint(cursor);
    HWND defView = g_defView.load();
    const bool droppedOnDesktop = dropWindow == listView || IsChild(listView, dropWindow) ||
        (defView && (dropWindow == defView || IsChild(defView, dropWindow)));
    if (!droppedOnDesktop) return;


    if (static_cast<int>(SendMessageW(listView, LVM_GETITEMCOUNT, 0, 0)) != dragItemCount) return;

    std::vector<DropTarget> targets;
    AcquireSRWLockExclusive(&g_dropTargetLock);
    targets = g_dropTargets;
    ReleaseSRWLockExclusive(&g_dropTargetLock);
    const bool haveTargets = targets.size() == draggedItemIndices.size();
    const int gridShiftY = static_cast<int>(std::lround(pitchY * kGridVerticalOffsetCells));
    std::vector<RECT> workAreas;
    CollectDesktopWorkAreas(workAreas);

    const POINT anchor = {cursor.x + iconOffset.x, cursor.y + iconOffset.y};

    std::vector<IconSettle> settles;
    for (size_t i = 0; i < draggedItemIndices.size(); ++i) {
        const int index = draggedItemIndices[i];
        POINT finalPos = {};
        if (!SendMessageW(listView, LVM_GETITEMPOSITION, index,
                          reinterpret_cast<LPARAM>(&finalPos))) continue;
        RECT iconRect = {};
        iconRect.left = LVIR_ICON;
        if (!SendMessageW(listView, LVM_GETITEMRECT, index,
                          reinterpret_cast<LPARAM>(&iconRect))) continue;
        POINT finalCenter = {(iconRect.left + iconRect.right) / 2,
                             (iconRect.top + iconRect.bottom) / 2};
        ClientToScreen(listView, &finalCenter);


        const POINT startCenter = {anchor.x + draggedIconOffsets[i].x,
                                   anchor.y + draggedIconOffsets[i].y};


        POINT destination = finalPos;
        if (!g_freePlacementMode.load() && haveTargets && targets[i].free) {
            const POINT desired = {
                baseCenter.x + targets[i].cell.x * pitchX,
                baseCenter.y - gridShiftY + targets[i].cell.y * pitchY};
            if (CellFitsWorkArea(workAreas, static_cast<float>(desired.x),
                                 static_cast<float>(desired.y), g_itemBoundsOffset, 4.0f)) {
                destination = {finalPos.x + (desired.x - finalCenter.x),
                               finalPos.y + (desired.y - finalCenter.y)};
            }
        }

        IconSettle item;
        item.index = index;
        item.finalPos = destination;
        item.start = {finalPos.x + (startCenter.x - finalCenter.x),
                      finalPos.y + (startCenter.y - finalCenter.y)};
        const bool alreadyThere = std::abs(item.start.x - destination.x) < 2 &&
                                  std::abs(item.start.y - destination.y) < 2 &&
                                  destination.x == finalPos.x && destination.y == finalPos.y;
        if (alreadyThere) continue;
        settles.push_back(item);
    }
    if (settles.empty()) return;

    InstallIconSettleSubclass(listView);

    const LRESULT exStyle = SendMessageW(listView, LVM_GETEXTENDEDLISTVIEWSTYLE, 0, 0);
    const bool hadSnap = (exStyle & LVS_EX_SNAPTOGRID) != 0;
    if (hadSnap) {
        SendMessageW(listView, LVM_SETEXTENDEDLISTVIEWSTYLE, LVS_EX_SNAPTOGRID, 0);
    }
    for (const IconSettle& item : settles) {
        SendMessageW(listView, LVM_SETITEMPOSITION, item.index,
                     MAKELPARAM(item.start.x, item.start.y));
    }

    AcquireSRWLockExclusive(&g_iconSettleLock);
    g_iconSettles = std::move(settles);
    g_iconSettleRestoreSnap = hadSnap;
    g_iconSettleStart = GetTickCount64();
    QueryPerformanceFrequency(&g_iconSettleQpcFrequency);
    QueryPerformanceCounter(&g_iconSettleStartQpc);
    g_iconSettleActive = true;


    ReleaseSRWLockExclusive(&g_iconSettleLock);
    WakeRenderThread();
}


void UpdateIconSettle(ULONGLONG now, bool forceComplete = false) {
    if (!g_iconSettleActive.load()) return;

    LARGE_INTEGER currentQpc = {};
    QueryPerformanceCounter(&currentQpc);
    const double elapsedMs = g_iconSettleQpcFrequency.QuadPart > 0
        ? static_cast<double>(currentQpc.QuadPart - g_iconSettleStartQpc.QuadPart) *
              1000.0 / static_cast<double>(g_iconSettleQpcFrequency.QuadPart)
        : static_cast<double>(now - g_iconSettleStart);

    std::vector<IconSettleFrameItem> frame;
    bool done = false;
    bool restoreSnap = false;

    AcquireSRWLockExclusive(&g_iconSettleLock);
    const float t = forceComplete ? 1.0f : std::clamp(
        static_cast<float>(elapsedMs / static_cast<float>(GetIconSettleDurationMs())), 0.0f, 1.0f);
    const float inv = 1.0f - t;
    const float eased = 1.0f - inv * inv * inv;
    done = t >= 1.0f;
    frame.reserve(g_iconSettles.size());
    for (const IconSettle& item : g_iconSettles) {
        POINT pos = item.finalPos;
        if (!done) {
            pos.x = item.start.x + static_cast<LONG>(
                std::lround((item.finalPos.x - item.start.x) * eased));
            pos.y = item.start.y + static_cast<LONG>(
                std::lround((item.finalPos.y - item.start.y) * eased));
        }
        frame.push_back({item.index, pos});
    }
    if (done) {
        restoreSnap = g_iconSettleRestoreSnap;
        g_iconSettleRestoreSnap = false;
        g_iconSettles.clear();
        g_iconSettleActive = false;
    }
    ReleaseSRWLockExclusive(&g_iconSettleLock);

    HWND listView = g_listView.load();
    if (!listView || !IsWindow(listView)) return;

    if (!g_iconSettleSubclassInstalled.load()) {
        for (const IconSettleFrameItem& item : frame) {
            PostMessageW(listView, LVM_SETITEMPOSITION, item.index,
                         MAKELPARAM(item.pos.x, item.pos.y));
        }
        if (done && restoreSnap) {
            PostMessageW(listView, LVM_SETEXTENDEDLISTVIEWSTYLE,
                         LVS_EX_SNAPTOGRID, LVS_EX_SNAPTOGRID);
        }
        return;
    }

    bool postFrameMessage = false;
    AcquireSRWLockExclusive(&g_iconSettleFrameLock);
    g_pendingIconSettleFrame = std::move(frame);
    g_pendingIconSettleRestoreSnap = done && restoreSnap;
    if (!g_iconSettleFrameMessagePending) {
        g_iconSettleFrameMessagePending = true;
        postFrameMessage = true;
    }
    ReleaseSRWLockExclusive(&g_iconSettleFrameLock);

    if (postFrameMessage && !PostMessageW(listView, g_iconSettleFrameMessage, 0, 0)) {
        AcquireSRWLockExclusive(&g_iconSettleFrameLock);
        g_pendingIconSettleFrame.clear();
        g_pendingIconSettleRestoreSnap = false;
        g_iconSettleFrameMessagePending = false;
        ReleaseSRWLockExclusive(&g_iconSettleFrameLock);
    }
}

void BeginDrag(HWND listView, const NMLISTVIEW* notification) {
    if (!listView || !notification || notification->iItem < 0) return;
    FinishIconSettle();
    const DWORD extendedStyle = static_cast<DWORD>(SendMessageW(
        listView, LVM_GETEXTENDEDLISTVIEWSTYLE, 0, 0));
    g_freePlacementMode = (extendedStyle & LVS_EX_SNAPTOGRID) == 0;
    g_whiteboardDrawn = false;
    RECT iconRect = {};
    iconRect.left = LVIR_ICON;
    if (!SendMessageW(listView, LVM_GETITEMRECT, notification->iItem, reinterpret_cast<LPARAM>(&iconRect))) return;
    RECT boundsRect = {};
    boundsRect.left = LVIR_BOUNDS;
    if (!SendMessageW(listView, LVM_GETITEMRECT, notification->iItem, reinterpret_cast<LPARAM>(&boundsRect))) return;

    std::vector<RECT> dragWorkAreas;
    CollectDesktopWorkAreas(dragWorkAreas);

    ExclusiveSrwLockGuard dragStateGuard(g_dragStateLock);
    g_dragWorkAreas = std::move(dragWorkAreas);
    {
        const LONG iconCenterX = (iconRect.left + iconRect.right) / 2;
        const LONG iconCenterY = (iconRect.top + iconRect.bottom) / 2;
        g_itemBoundsOffset = {boundsRect.left - iconCenterX, boundsRect.top - iconCenterY,
                              boundsRect.right - iconCenterX, boundsRect.bottom - iconCenterY};
    }
    POINT anchorCenter = {(iconRect.left + iconRect.right) / 2, (iconRect.top + iconRect.bottom) / 2};
    ClientToScreen(listView, &anchorCenter);

    const DWORD spacing = static_cast<DWORD>(SendMessageW(listView, LVM_GETITEMSPACING, FALSE, 0));
    const int spacingX = LOWORD(spacing), spacingY = HIWORD(spacing);
    if (spacingX > 16) g_pitchX = spacingX;
    if (spacingY > 16) g_pitchY = spacingY;

    POINT cursor = {};
    GetCursorPos(&cursor);
    g_iconOffset = {anchorCenter.x - cursor.x, anchorCenter.y - cursor.y};
    g_draggedIconOffsets.clear();
    g_draggedItemIndices.clear();
    g_hideDroppedItems.store(false);
    g_suppressedDesktopIndices.clear();
    g_suppressedItemCount = 0;
    AcquireSRWLockExclusive(&g_dropTargetLock);
    g_dropTargets.clear();
    ReleaseSRWLockExclusive(&g_dropTargetLock);
    const int itemCount = static_cast<int>(SendMessageW(listView, LVM_GETITEMCOUNT, 0, 0));
    g_dragItemCount = itemCount;
    bool anchorIncluded = false;

    for (int index = 0; index < itemCount; ++index) {
        const UINT state = static_cast<UINT>(SendMessageW(listView, LVM_GETITEMSTATE, index, LVIS_SELECTED));
        if (!(state & LVIS_SELECTED) && index != notification->iItem) continue;
        RECT itemIconRect = {};
        itemIconRect.left = LVIR_ICON;
        if (!SendMessageW(listView, LVM_GETITEMRECT, index, reinterpret_cast<LPARAM>(&itemIconRect))) continue;
        POINT center = {
            (itemIconRect.left + itemIconRect.right) / 2,
            (itemIconRect.top + itemIconRect.bottom) / 2
        };
        ClientToScreen(listView, &center);
        g_draggedIconOffsets.push_back({center.x - anchorCenter.x, center.y - anchorCenter.y});
        g_draggedItemIndices.push_back(index);
        if (index == notification->iItem) anchorIncluded = true;
    }
    if (!anchorIncluded) {
        g_draggedIconOffsets.push_back({0, 0});
        g_draggedItemIndices.push_back(notification->iItem);
    }
    if (g_draggedIconOffsets.empty()) {
        g_draggedIconOffsets.push_back({0, 0});
        g_draggedItemIndices.push_back(notification->iItem);
    }

    ResetTilt(cursor);
    g_dragGeneration.fetch_add(1);
    g_dropAnimationActive.store(false);
    {
        ExclusiveSrwLockGuard imageGuard(g_dropImageLock);
        g_dropImagePixels.clear();
        g_dropImageWidth = g_dropImageHeight = 0;
        g_dropImageOffset = {};
    }

    g_baseCenter = GetDesktopGridOrigin(listView, anchorCenter);
    g_baseCenter.y += static_cast<LONG>(std::lround(g_pitchY * kGridVerticalOffsetCells));
    CacheFolderCells(listView, notification->iItem);
    g_dragButton = notification->hdr.code == LVN_BEGINRDRAG ? VK_RBUTTON : VK_LBUTTON;
    // A new drag takes priority over the previous drop's blur fade.
    g_blurDropFadeActive.store(false);
    g_blurDropFadeStart.store(0);
    g_releaseTick = 0;
    g_dropFinished = false;
    g_dragStartTick = GetTickCount64();
    g_dragActive = true;
    if (g_dragImageMessage && !g_dragImageListViewSubclassed.load()) {
        g_dragImageListViewSubclassed.store(WindhawkUtils::SetWindowSubclassFromAnyThread(
            listView, DragImageSubclassProc, kDragImageSubclassId));
    }
    WakeRenderThread();
}

LRESULT HandleGridFrostedHostCommand(HWND hwnd, LPARAM lParam) {
    auto* command = reinterpret_cast<GridFrostedHostCommand*>(lParam);
    if (!command) return 0;
    switch (command->type) {
    case GridFrostedHostCommandType::Create:
        command->host = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
            WS_EX_TRANSPARENT | WS_EX_NOPARENTNOTIFY | WS_EX_LAYERED,
            kGridFrostedHostClass, L"Overhaulded Desktop Wallpaper Blur", WS_CHILD,
            0, 0, 1, 1, command->parent, nullptr, command->module, nullptr);
        // Raised desktop (Windows 11 24H2+): Progman has no redirection surface,
        // so the child needs to be layered and fully opaque.
        command->success = command->host &&
            SetLayeredWindowAttributes(command->host, 0, 255, LWA_ALPHA);
        if (!command->success && command->host) {
            DestroyWindow(command->host);
            command->host = nullptr;
        }
        break;
    case GridFrostedHostCommandType::Destroy:
        command->success = command->host && IsWindow(command->host) &&
            DestroyWindow(command->host);
        break;
    case GridFrostedHostCommandType::PositionAndShow:
        command->success = command->host && IsWindow(command->host);
        if (command->success) {
            POINT position = {command->x, command->y};
            HWND parent = GetParent(command->host);
            if (!parent) {
                command->success = false;
            } else {
                MapWindowPoints(HWND_DESKTOP, parent, &position, 1);
                command->success = SetWindowPos(command->host, command->insertAfter,
                    position.x, position.y, command->width, command->height,
                    SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
            }
        }
        if (command->success && command->reorderWallpaperWorker &&
            command->wallpaperWorker && IsWindow(command->wallpaperWorker) &&
            GetParent(command->wallpaperWorker) == GetParent(command->host)) {
            SetWindowPos(command->wallpaperWorker, command->host, 0, 0, 0, 0,
                SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
        }
        break;
    case GridFrostedHostCommandType::Hide:
        command->success = command->host && IsWindow(command->host);
        if (command->success) ShowWindow(command->host, SW_HIDE);
        break;
    }
    return 1;
}

LRESULT CALLBACK DefViewSubclassProc(HWND hwnd, UINT message, WPARAM wParam,
                                     LPARAM lParam, DWORD_PTR refData) {
    if (message == WM_SETTINGCHANGE && wParam == SPI_SETDESKWALLPAPER)
        g_wallpaperCacheInvalidated.store(true);
    if (message == g_gridFrostedHostCommandMessage)
        return HandleGridFrostedHostCommand(hwnd, lParam);
    if (message == WM_NOTIFY && lParam) {
        const NMHDR* header = reinterpret_cast<const NMHDR*>(lParam);
        HWND listView = g_listView.load();
        if (header && listView && header->hwndFrom == listView) {
            if (header->code == NM_CUSTOMDRAW && g_hideDroppedItems.load()) {
                NMLVCUSTOMDRAW* draw = reinterpret_cast<NMLVCUSTOMDRAW*>(lParam);
                if (draw->nmcd.dwDrawStage == CDDS_PREPAINT) {
                    return CDRF_NOTIFYITEMDRAW;
                }
                if (draw->nmcd.dwDrawStage == CDDS_ITEMPREPAINT) {
                    const int itemCount = static_cast<int>(SendMessageW(
                        listView, LVM_GETITEMCOUNT, 0, 0));
                    if (itemCount != g_suppressedItemCount ||
                        GetTickCount64() - g_hideStartTick.load() >= kHideDroppedItemsMaxMs) {
                        g_hideDroppedItems.store(false);
                        g_suppressedDesktopIndices.clear();
                        g_suppressedItemCount = 0;
                    } else {
                        const int index = static_cast<int>(draw->nmcd.dwItemSpec);
                        if (std::find(g_suppressedDesktopIndices.begin(),
                                      g_suppressedDesktopIndices.end(), index) !=
                            g_suppressedDesktopIndices.end()) {
                            return CDRF_SKIPDEFAULT;
                        }
                    }
                }
            }
            if (header->code == LVN_BEGINDRAG || header->code == LVN_BEGINRDRAG) {
                BeginDrag(listView, reinterpret_cast<const NMLISTVIEW*>(lParam));
            }
        }
    }
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

inline uint32_t SampleBilinear(const uint32_t* pixels, int width, int height,
                              float sx, float sy) {

    const float fx = sx - 0.5f, fy = sy - 0.5f;
    const float flx = std::floor(fx), fly = std::floor(fy);
    const int x0 = static_cast<int>(flx), y0 = static_cast<int>(fly);
    if (x0 < -1 || y0 < -1 || x0 >= width || y0 >= height) return 0u;

    const uint32_t wx = static_cast<uint32_t>((fx - flx) * 256.0f);
    const uint32_t wy = static_cast<uint32_t>((fy - fly) * 256.0f);
    auto fetch = [&](int x, int y) -> uint32_t {
        return (x < 0 || y < 0 || x >= width || y >= height)
            ? 0u : pixels[static_cast<size_t>(y) * width + x];
    };
    const uint32_t p00 = fetch(x0, y0), p10 = fetch(x0 + 1, y0);
    const uint32_t p01 = fetch(x0, y0 + 1), p11 = fetch(x0 + 1, y0 + 1);
    const uint32_t w00 = (256 - wx) * (256 - wy), w10 = wx * (256 - wy);
    const uint32_t w01 = (256 - wx) * wy, w11 = wx * wy;


    uint32_t out = 0;
    for (int shift = 0; shift < 32; shift += 8) {
        const uint32_t c = (((p00 >> shift) & 0xFF) * w00 + ((p10 >> shift) & 0xFF) * w10 +
                            ((p01 >> shift) & 0xFF) * w01 + ((p11 >> shift) & 0xFF) * w11 +
                            0x8000u) >> 16;
        out |= std::min<uint32_t>(c, 255u) << shift;
    }
    return out;
}


bool RenderTiltedPixels(const uint32_t* source, uint32_t* output, int width, int height,
                        float tiltX, float tiltY) {
    const float radiansX = std::clamp(tiltX, -14.0f, 14.0f) * 0.01745329252f;
    const float radiansY = std::clamp(tiltY, -14.0f, 14.0f) * 0.01745329252f;
    float shearX = std::sin(radiansY) * 0.45f;
    float shearY = std::sin(radiansX) * 0.45f;
    float scaleY = std::cos(radiansX);
    float scaleX = std::cos(radiansY);


    const float halfWidth = width * 0.5f;
    const float halfHeight = height * 0.5f;
    const float extentX = std::fabs(scaleX) * halfWidth + std::fabs(shearX) * halfHeight;
    const float extentY = std::fabs(shearY) * halfWidth + std::fabs(scaleY) * halfHeight;
    const float fit = std::min(1.0f, std::min(halfWidth / extentX, halfHeight / extentY));
    shearX *= fit; shearY *= fit; scaleX *= fit; scaleY *= fit;

    const float determinant = scaleX * scaleY - shearX * shearY;
    if (std::fabs(determinant) < 0.1f) return false;

    const float invDet = 1.0f / determinant;
    for (int y = 0; y < height; ++y) {
        const float dy = (y + 0.5f) - halfHeight;
        for (int x = 0; x < width; ++x) {
            const float dx = (x + 0.5f) - halfWidth;
            const float sx = (scaleY * dx - shearX * dy) * invDet + halfWidth;
            const float sy = (-shearY * dx + scaleX * dy) * invDet + halfHeight;
            output[static_cast<size_t>(y) * width + x] =
                SampleBilinear(source, width, height, sx, sy);
        }
    }
    return true;
}


struct DragBitmapCache {
    bool valid = false;
    bool dirty = false;
    unsigned generation = 0;
    int width = 0, height = 0;
    std::vector<uint32_t> original;
    std::vector<uint32_t> transformed;
};

bool TransformShellDragBitmap(SHDRAGIMAGE* dragImage, float tiltX, float tiltY) {
    if (!dragImage || !dragImage->hbmpDragImage) return false;
    ExclusiveSrwLockGuard imageGuard(g_dropImageLock);

    BITMAP bitmap = {};
    if (!GetObjectW(dragImage->hbmpDragImage, sizeof(bitmap), &bitmap)) return false;
    const int width = bitmap.bmWidth;
    const int height = std::abs(bitmap.bmHeight);
    if (width <= 1 || height <= 1 || width > 2048 || height > 2048) return false;

    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;

    static DragBitmapCache cache;
    const unsigned generation = g_dragGeneration.load();
    const bool identity = std::fabs(tiltX) < kTiltIdentityDegrees &&
                          std::fabs(tiltY) < kTiltIdentityDegrees;

    HDC screen = nullptr;

    if (!cache.valid || cache.generation != generation ||
        cache.width != width || cache.height != height) {

        cache.valid = false;
        cache.original.assign(static_cast<size_t>(width) * height, 0u);
        screen = GetDC(nullptr);
        if (!screen) return false;
        const int copied = GetDIBits(screen, dragImage->hbmpDragImage, 0, height,
                                     cache.original.data(), &info, DIB_RGB_COLORS);
        if (copied != height) {
            ReleaseDC(nullptr, screen);
            return false;
        }
        ReleaseDC(nullptr, screen);
        screen = nullptr;

        bool hasAlpha = false;
        for (uint32_t pixel : cache.original) {
            if ((pixel >> 24) != 0) { hasAlpha = true; break; }
        }
        if (!hasAlpha) {
            const uint32_t colorKey = dragImage->crColorKey & 0x00FFFFFFu;
            for (uint32_t& pixel : cache.original) {
                const uint32_t rgb = pixel & 0x00FFFFFFu;
                const bool transparentKey = dragImage->crColorKey != CLR_NONE && rgb == colorKey;
                pixel = (transparentKey ? 0u : 0xFF000000u) | rgb;
            }
        }
        cache.transformed.assign(cache.original.size(), 0u);
        cache.generation = generation;
        cache.width = width;
        cache.height = height;
        cache.dirty = false;
        cache.valid = true;
        g_dropImagePixels = cache.original;
        g_dropImageWidth = width;
        g_dropImageHeight = height;
        g_dropImageOffset = dragImage->ptOffset;
    }


    if (identity && !cache.dirty) {
        if (screen) ReleaseDC(nullptr, screen);
        return true;
    }

    const std::vector<uint32_t>* pixels = &cache.original;
    if (!identity) {
        if (!RenderTiltedPixels(cache.original.data(), cache.transformed.data(),
                                width, height, tiltX, tiltY)) {
            if (screen) ReleaseDC(nullptr, screen);
            return false;
        }
        pixels = &cache.transformed;
    }

    if (!screen) screen = GetDC(nullptr);
    if (!screen) return false;
    const int written = SetDIBits(screen, dragImage->hbmpDragImage, 0, height,
                                  pixels->data(), &info, DIB_RGB_COLORS);
    ReleaseDC(nullptr, screen);
    if (written != height) return false;
    cache.dirty = !identity;
    return true;
}

LRESULT CALLBACK DragImageSubclassProc(HWND hwnd, UINT message, WPARAM wParam,
                                       LPARAM lParam, DWORD_PTR refData) {
    if (message == g_dragImageMessage && lParam && g_dragActive.load()) {
        const LRESULT result = DefSubclassProc(hwnd, message, wParam, lParam);
        if (result) {
            SHDRAGIMAGE* dragImage = reinterpret_cast<SHDRAGIMAGE*>(lParam);
            const float tiltX = g_iconTiltEnabled.load() ? g_tiltX.load() : 0.0f;
            const float tiltY = g_iconTiltEnabled.load() ? g_tiltY.load() : 0.0f;

            TransformShellDragBitmap(dragImage, tiltX, tiltY);
        }
        return result;
    }
    return DefSubclassProc(hwnd, message, wParam, lParam);
}


void FinishDrag(HRESULT result) {
    if (!g_dragActive.load()) return;
    if (result == DRAGDROP_S_CANCEL) {
        POINT cursor = {};
        GetCursorPos(&cursor);
        g_releaseCursor = cursor;
        g_releaseTick.store(GetTickCount64());
        if (g_cancelAnimationEnabled.load()) {
            g_cancelAnimationStart = GetTickCount64();
            g_cancelAnimationActive.store(true);
            WakeRenderThread();
        }
        return;
    }
    if (result == DRAGDROP_S_DROP) {
        g_releaseCursor = {};
        GetCursorPos(&g_releaseCursor);
        g_blurDropFadeStart.store(GetTickCount64());
        g_blurDropFadeActive.store(true);
        WakeRenderThread();
        if (!g_dropFinished.exchange(true)) {
            HWND listView = g_listView.load();
            RECT folderBounds = {};
            const bool droppedOnFolderTarget =
                IsDesktopFolderDropTargetAtCursor(listView, &folderBounds);
            BeginDropAnimation(droppedOnFolderTarget, folderBounds);
            BeginIconSettle(droppedOnFolderTarget);
            if (g_dragImageListViewSubclassed.exchange(false) && listView && IsWindow(listView)) {
                WindhawkUtils::RemoveWindowSubclassFromAnyThread(listView, DragImageSubclassProc);
            }
        }
    } else {
        StopDrag();
    }
}

HRESULT WINAPI DoDragDrop_Hook(IDataObject* dataObject, IDropSource* dropSource,
                               DWORD allowedEffects, DWORD* effect) {
    const HRESULT result = DoDragDrop_Original(dataObject, dropSource, allowedEffects, effect);
    FinishDrag(result);
    return result;
}

void RediscoverDesktop() {
    HWND defView = nullptr;
    HWND listView = nullptr;
    HWND oldDefView = g_defView.load();
    HWND oldListView = g_listView.load();
    if (!FindDesktopViews(&defView, &listView)) {
        if (oldDefView && IsWindow(oldDefView)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(
                oldDefView, DefViewSubclassProc);
        }
        if (g_dragImageListViewSubclassed.exchange(false) &&
            oldListView && IsWindow(oldListView)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(
                oldListView, DragImageSubclassProc);
        }
        g_defViewSubclassed.store(false);
        g_defView.store(nullptr);
        g_listView.store(nullptr);
        RemoveIconSettleSubclass();
        return;
    }

    const bool defViewChanged = oldDefView != defView;
    const bool listViewChanged = oldListView != listView;

    if (!defViewChanged && !listViewChanged &&
        g_defViewSubclassed.load()) {
        return;
    }

    if (defViewChanged) {
        if (oldDefView && IsWindow(oldDefView)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(
                oldDefView, DefViewSubclassProc);
        }

        g_defViewSubclassed.store(false);
        g_defView.store(defView);
    }

    if (listViewChanged) {
        if (g_dragImageListViewSubclassed.exchange(false) &&
            oldListView && IsWindow(oldListView)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(
                oldListView, DragImageSubclassProc);
        }

        RemoveIconSettleSubclass();
    }

    g_listView.store(listView);

    if (!g_defViewSubclassed.load()) {
        const bool installed =
            WindhawkUtils::SetWindowSubclassFromAnyThread(
                defView, DefViewSubclassProc, kSubclassId);

        g_defViewSubclassed.store(installed);
    }
}

HANDLE CreateIconSettleTimer() {
    HANDLE timer = CreateWaitableTimerExW(
        nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
        TIMER_MODIFY_STATE | SYNCHRONIZE);
    if (!timer) {
        timer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    }
    return timer;
}


void ExpireHiddenDroppedItems(ULONGLONG now) {
    if (!g_hideDroppedItems.load()) return;
    if (now - g_hideStartTick.load() < kHideDroppedItemsMaxMs) return;
    if (g_hideDroppedItems.exchange(false)) {
        HWND lv = g_listView.load();
        if (lv && IsWindow(lv)) InvalidateRect(lv, nullptr, TRUE);
    }
}

void PumpMessages() {
    MSG msg;
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        DispatchMessageW(&msg);
    }
}

void SleepPumping(DWORD ms) {
    MsgWaitForMultipleObjects(0, nullptr, FALSE, ms, QS_ALLINPUT);
    PumpMessages();
}

// Idle wait: wakes on the event, on incoming messages, or on timeout.
void WaitIdle(HANDLE wakeEvent, DWORD timeoutMs) {
    const ULONGLONG deadline = GetTickCount64() + timeoutMs;
    for (;;) {
        const ULONGLONG now = GetTickCount64();
        if (now >= deadline) return;
        const DWORD r = MsgWaitForMultipleObjects(
            1, &wakeEvent, FALSE, static_cast<DWORD>(deadline - now),
            QS_ALLINPUT);
        if (r == WAIT_OBJECT_0 + 1) { PumpMessages(); continue; }
        return;
    }
}

void WaitForRenderFrame(HANDLE timer, const LARGE_INTEGER& frameStartQpc,
                        const LARGE_INTEGER& qpcFrequency) {
    PumpMessages();
    if (qpcFrequency.QuadPart <= 0) {
        SleepPumping(kFrameIntervalMs);
        return;
    }

    LARGE_INTEGER nowQpc = {};
    QueryPerformanceCounter(&nowQpc);
    const LONGLONG frameInterval100ns = g_iconSettleActive.load()
        ? GetIconSettleFrameInterval100ns() : kIconSettleFrameInterval100ns;
    const LONGLONG frameTicks = qpcFrequency.QuadPart *
        frameInterval100ns / 10000000;
    const LONGLONG remainingTicks = frameTicks -
        (nowQpc.QuadPart - frameStartQpc.QuadPart);
    if (remainingTicks <= 0) return;

    const LONGLONG remaining100ns =
        (remainingTicks * 10000000LL + qpcFrequency.QuadPart - 1) /
        qpcFrequency.QuadPart;

    if (timer) {
        LARGE_INTEGER dueTime = {};
        dueTime.QuadPart = -std::max<LONGLONG>(1, remaining100ns);
        if (SetWaitableTimer(timer, &dueTime, 0, nullptr, nullptr, FALSE)) {
            for (;;) {
                const DWORD r = MsgWaitForMultipleObjects(
                    1, &timer, FALSE, INFINITE, QS_ALLINPUT);
                if (r == WAIT_OBJECT_0 + 1) { PumpMessages(); continue; }
                break;
            }
            return;
        }
    }
    SleepPumping(static_cast<DWORD>(
        std::max<LONGLONG>(1, (remaining100ns + 9999) / 10000)));
}

void ShutdownRenderer() {
    HideOverlay();
    g_gridFrosted.Shutdown();
    {
        ExclusiveSrwLockGuard imageGuard(g_dropImageLock);
        if (g_dropAnimationBitmap) {
            g_dropAnimationBitmap->Release();
            g_dropAnimationBitmap = nullptr;
            g_dropAnimationBitmapGeneration = UINT_MAX;
        }
    }
    ReleaseGpuResources();
    DestroyOverlay();
    if (g_d2dFactory)  { g_d2dFactory->Release();  g_d2dFactory = nullptr; }
    if (g_d2dFactory1) { g_d2dFactory1->Release(); g_d2dFactory1 = nullptr; }
    g_surface.Destroy();
    g_surfaceWidth = 0;
    g_surfaceHeight = 0;
    g_whiteboardDrawn = false;
    g_rendererReady = false;
}

DWORD WINAPI RenderThread(LPVOID) {
    HANDLE iconSettleTimer = CreateIconSettleTimer();
    HANDLE wakeEvent = g_wakeEvent;
    ULONGLONG lastDiscovery = 0;
    bool discoverDesktop = true;
    ULONGLONG nextRendererAttempt = 0;
    ULONGLONG nextEagerInitAttempt = 0;
    constexpr ULONGLONG kEagerInitRetryMs = 60000;
    ULONGLONG nextPrewarmAttempt = 0;
    bool blurPrewarmed = false;
    ULONGLONG rendererIdleSince = 0;
    constexpr ULONGLONG kRendererIdleReleaseMs = 5000;
    LARGE_INTEGER renderQpcFrequency = {};
    QueryPerformanceFrequency(&renderQpcFrequency);

    while (g_running.load()) {
        LARGE_INTEGER loopQpc = {};
        QueryPerformanceCounter(&loopQpc);
        const ULONGLONG now = GetTickCount64();

        PumpMessages();
        ExpireHiddenDroppedItems(now);
        ReleaseInactiveDropAnimationBitmap();
        UpdateIconSettle(now);
        if (discoverDesktop || now - lastDiscovery >= 1000) {
            RediscoverDesktop();
            lastDiscovery = now;
            discoverDesktop = false;
        }

        const bool rendererBusy = g_dragActive.load() ||
            g_iconSettleActive.load() || g_cancelAnimationActive.load() ||
            g_blurDropFadeActive.load();
        // Only the GPU renderer is kept warm. A fallback renderer goes through
        // the idle release, so the GPU path gets retried.
        const bool keepWarm = g_gpuRenderer && g_desktopBlurEnabled.load() &&
            g_desktopGridEnabled.load();
        if (rendererBusy) {
            rendererIdleSince = 0;
        } else if (g_rendererReady && !keepWarm) {
            if (!rendererIdleSince) rendererIdleSince = now;
            if (now - rendererIdleSince >= kRendererIdleReleaseMs) {
                g_gridFrosted.ReleaseForIdle();
                ReleaseGpuResources();
                DestroyOverlay();
                if (g_d2dFactory) { g_d2dFactory->Release(); g_d2dFactory = nullptr; }
                if (g_d2dFactory1) { g_d2dFactory1->Release(); g_d2dFactory1 = nullptr; }
                g_surface.Destroy();
                g_surfaceWidth = g_surfaceHeight = 0;
                g_rendererReady = false;
                g_hasLastScene = false;
                g_lastFrameWasAnimated = false;
                rendererIdleSince = 0;
            }
        }

        if (g_wallpaperCacheInvalidated.load()) {
            blurPrewarmed = false;
            nextPrewarmAttempt = 0;
        }

        if (!rendererBusy && g_desktopBlurEnabled.load() &&
            g_desktopGridEnabled.load() && !g_rendererReady &&
            now >= nextEagerInitAttempt) {
            g_rendererReady = InitializeRenderer();
            // Longer wait after a fallback, to avoid recreating D3D every few
            // seconds (for example, when the screen exceeds the GPU limit).
            if (!g_rendererReady || !g_gpuRenderer)
                nextEagerInitAttempt = now + kEagerInitRetryMs;
            blurPrewarmed = false;
        }

        if (!rendererBusy && g_rendererReady && g_gpuRenderer &&
            g_desktopBlurEnabled.load() &&
            g_desktopGridEnabled.load() && !blurPrewarmed &&
            now >= nextPrewarmAttempt && g_desktopBlurAmount.load() >= 1) {
            POINT prewarmCursor = {};
            if (GetCursorPos(&prewarmCursor) &&
                g_gridFrosted.Prewarm(prewarmCursor,
                    static_cast<float>(g_desktopBlurAmount.load()))) {
                blurPrewarmed = true;
            } else {
                nextPrewarmAttempt = now + 1000;
            }
        }
        if (!g_desktopBlurEnabled.load()) {
            blurPrewarmed = false;
            nextPrewarmAttempt = 0;
            g_gridFrosted.ClearCpuCache();
        }

        if (g_cancelAnimationActive.load()) {
            if (now - g_cancelAnimationStart >= kCancelAnimationMs) {
                StopDrag();
            } else if (g_rendererReady && g_desktopGridEnabled.load()) {
                RenderGrid();
                if (g_freePlacementMode) g_gridFrosted.Hide();
            } else {
                HideOverlay();
            }
            WaitForRenderFrame(iconSettleTimer, loopQpc, renderQpcFrequency);
            continue;
        }

        const bool dragActive = g_dragActive.load();
        if (dragActive) {
            if (g_desktopGridEnabled.load() && !g_rendererReady &&
                now >= nextRendererAttempt) {
                g_rendererReady = InitializeRenderer();
                if (!g_rendererReady) nextRendererAttempt = now + 1000;
            }

            const int button = g_dragButton.load();
            if (!g_dropFinished.load() && (GetAsyncKeyState(button) & 0x8000)) {
                g_releaseTick = 0;
            } else {
                ULONGLONG released = g_releaseTick.load();
                if (!released) {
                    GetCursorPos(&g_releaseCursor);
                    g_releaseTick = now;
                } else if (now - released >= kReleaseHoldMs) {
                    StopDrag();
                }
            }

            if (g_dragActive.load()) {
                if (g_rendererReady && g_desktopGridEnabled.load()) {
                    if (g_dropAnimationActive.load()) {
                        const bool dropRendered = RenderDropAnimation(now);
                        if (!dropRendered && !g_dropAnimationActive.load()) {
                            RenderGrid();
                            if (g_freePlacementMode) g_gridFrosted.Hide();
                        }
                    } else {
                        RenderGrid();
                        if (g_freePlacementMode) g_gridFrosted.Hide();
                    }
                } else {
                    HideOverlay();
                }
                WaitForRenderFrame(iconSettleTimer, loopQpc, renderQpcFrequency);
                continue;
            }
        }

        if (g_blurDropFadeActive.load()) {
            const ULONGLONG fadeStart = g_blurDropFadeStart.load();
            const ULONGLONG fadeElapsed = now >= fadeStart ? now - fadeStart : 0;
            const float fadeProgress = std::clamp(
                static_cast<float>(fadeElapsed) / kBlurDropFadeDurationMs,
                0.0f, 1.0f);
            const float eased = SmoothStep(fadeProgress);
            const float blurOpacity = 1.0f - eased;
            if (g_desktopGridEnabled.load() && g_desktopBlurEnabled.load() &&
                g_rendererReady && blurOpacity > 0.001f) {
                g_gridFrosted.Update(g_releaseCursor,
                    static_cast<float>(g_desktopBlurAmount.load()), blurOpacity);
            } else {
                g_gridFrosted.Hide();
            }
            if (fadeProgress >= 1.0f) {
                g_blurDropFadeActive.store(false);
                g_gridFrosted.Hide();
            }
            if (g_iconSettleActive.load()) {
                if (g_overlay && IsWindowVisible(g_overlay)) ShowWindow(g_overlay, SW_HIDE);
                WaitForRenderFrame(iconSettleTimer, loopQpc, renderQpcFrequency);
                continue;
            }
            if (fadeProgress < 1.0f) {
                WaitForRenderFrame(iconSettleTimer, loopQpc, renderQpcFrequency);
                continue;
            }
        }

        if (g_iconSettleActive.load()) {
            if (g_overlay && IsWindowVisible(g_overlay)) {
                ShowWindow(g_overlay, SW_HIDE);
            }
            WaitForRenderFrame(iconSettleTimer, loopQpc, renderQpcFrequency);
            continue;
        }

        g_gridFrosted.Hide();
        HideOverlay();

        WaitIdle(wakeEvent, g_hideDroppedItems.load() ? 50 : 1000);
    }

    if (iconSettleTimer) {
        CloseHandle(iconSettleTimer);
    }
    ShutdownRenderer();
    UnregisterOverlayWindowClass();
    {
        ExclusiveSrwLockGuard imageGuard(g_dropImageLock);
        g_dropImagePixels.clear();
        g_dropImageWidth = g_dropImageHeight = 0;
    }
    return 0;
}

} // namespace

BOOL Wh_ModInit() {
    LoadSettings();
    g_running = true;

    if (!WindhawkUtils::SetFunctionHook(
            DoDragDrop, DoDragDrop_Hook, &DoDragDrop_Original)) {
        return FALSE;
    }

    g_dragImageMessage = RegisterWindowMessageW(DI_GETDRAGIMAGE);
    g_gridFrostedHostCommandMessage = RegisterWindowMessageW(
        L"OverhauldedDesktopGrid_FrostedHostCommand");

    g_iconSettleFrameMessage = RegisterWindowMessageW(
        L"OverhauldedDesktopGrid_IconSettleFrame");
    g_wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_wakeEvent) return FALSE;

    g_worker = CreateThread(nullptr, 0, RenderThread, nullptr, 0, nullptr);
    if (!g_worker) {
        CloseHandle(g_wakeEvent);
        g_wakeEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}

void Wh_ModUninit() {
    g_running = false;
    WakeRenderThread();
    g_dragActive = false;
    g_dragImageMessage = 0;

    if (g_worker) {
        WaitForSingleObject(g_worker, INFINITE);
        CloseHandle(g_worker);
        g_worker = nullptr;
    }

    HWND listView = g_listView.load();
    if (g_dragImageListViewSubclassed.exchange(false) && listView &&
        IsWindow(listView)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            listView, DragImageSubclassProc);
    }
    FinishIconSettle();
    RemoveIconSettleSubclass();
    {
        ExclusiveSrwLockGuard dragStateGuard(g_dragStateLock);
        g_draggedIconOffsets.clear();
        g_folderCells.clear();
        g_folderDropRects.clear();
        g_recycleBinCells.clear();
        g_occupiedCells.clear();
        g_targetAnimations.clear();
    }

    HWND defView = g_defView.exchange(nullptr);
    if (defView && IsWindow(defView)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            defView, DefViewSubclassProc);
    }
    g_defViewSubclassed.store(false);

    if (g_wakeEvent) {
        CloseHandle(g_wakeEvent);
        g_wakeEvent = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    WakeRenderThread();
}

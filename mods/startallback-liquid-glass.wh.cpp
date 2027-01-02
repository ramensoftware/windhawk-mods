// ==WindhawkMod==
// @id              startallback-liquid-glass
// @name            StartAllBack Liquid Glass Dock
// @description     Refractive liquid glass, spring hover swell, and icon magnification for StartAllBack's centered taskbar, with matching optical glass for jump lists, Start menu, and classic context menus.
// @version         1.3.12
// @author          d00xy4b14n
// @github          https://github.com/upvalc
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ld3d11 -ldcomp -ldwmapi -lgdi32 -lole32 -loleacc -loleaut32 -luser32 -ld3dcompiler_47 -lwindowscodecs -lcomctl32 -lmfplat -lmfreadwrite -lmfuuid -lruntimeobject -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*

![StartAllBack Liquid Glass Preview](https://raw.githubusercontent.com/upvalc/startallback-liquid-glass-assets/main/a.gif)

# StartAllBack Liquid Glass Dock

Replaces the background of StartAllBack's centered taskbar segment with a
Direct3D 11 / DirectComposition refractive glass surface that reacts to the
cursor and pairs with dock-style icon magnification, and optionally applies
matching optical liquid glass to StartAllBack jump lists, Start menu, and
classic context menus.

## Requirements

- Windows 10 or Windows 11 (x64) with DirectX 11
- StartAllBack configured with:
  - **Enhanced classic taskbar**
  - **Centered task icons**
  - **Segments: Just central segment**
  - Primary monitor horizontal bottom taskbar

Disable separate taskbar dock animation mods (such as Mac Dock Animation) so
two paint handlers do not fight over `MSTaskListWClass`.

## Compatibility with other menu mods

**Context menu liquid glass** styles classic `#32768` menus in `explorer.exe`
(including the Start button Win+X menu, taskbar/dock right-click menu with
StartAllBack's Properties entry, Desktop, and File Explorer classic menus) so
every menu opened from or alongside the dock matches the same optical glass.
If you use **`liquid-glass-context-menu`** or **`explorer-translucent-menus`**,
turn off **Context menu liquid glass** in this mod's settings so both mods do
not compete over `#32768` menus.

## Backdrop modes

- **Smart** (default): Captures the screen behind the taskbar while it is hidden
  by Auto-hide or StartAllBack Dynamic shyness, then switches back to Wallpaper
  Engine or the Windows wallpaper whenever no app window overlaps the dock.
  Live desktop wallpapers and app windows animate smoothly through both the
  dock and menus while keeping the taskbar visible in OBS and screenshots
  (a non-printable window changing behind an open menu may briefly exclude only
  that menu for a single refresh frame).
- **Realtime**: Uses DXGI Desktop Duplication while the bar is open for live
  refraction over moving windows and video. The taskbar is excluded from screen
  capture in this mode to prevent self-refraction.
- **Wallpaper**: Samples only the desktop wallpaper. Supports live Wallpaper
  Engine scenes (`.pkg`), videos, web wallpapers, compatible desktop engines,
  and standard Windows wallpapers.

## Notes

- Works with StartAllBack's native Auto-hide and Dynamic shyness without
  changing taskbar hide settings. The soft shadow follows the rounded ends
  and the raised glass, and stays visible at rest.
- Optionally extends full-surface optical liquid glass to StartAllBack jump
  lists (`SIBJumpView`), StartAllBack's Start menu (`DV2ControlHost`), and
  StartAllBack context menus (`#32768`, including the Start button Win+X menu,
  Desktop, and File Explorer classic menus). These menus retain chromatic
  dispersion with a neutral base tint. The glass locally darkens behind light
  lettering on bright backgrounds when a transparent foreground is available.
- Replaces StartAllBack's square active-app highlight with a soft radial glow
  (adaptive icon color, white glass, or Windows accent), a glass pill, or none.
- Set **Icon scale** to `100` to keep native taskbar buttons.
- Set **Hover bulge height** and **Hover stretch** to `0` for a static pill.
- If full taskbar mode is used or the centered segment cannot be identified,
  the effect stays off. Disabling the mod restores the taskbar immediately.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Backdrop: smart
  $name: Backdrop source
  $description: Smart captures open windows while auto-hidden and uses the wallpaper on the desktop (visible in recordings). Realtime captures continuously via DXGI (hidden from screen capture).
  $options:
  - smart: Smart (auto-hide capture + wallpaper)
  - realtime: Realtime (DXGI capture, hidden from recordings)
  - wallpaper: Wallpaper only
- GlassMode: dark
  $name: Glass tone
  $description: Auto adjusts light or dark glass tint from the backdrop luminance.
  $options:
  - auto: Auto
  - dark: Dark
  - light: Light
- Radius: 21
  $name: Corner radius (DIP, 4-64)
- Refract: 100
  $name: Edge refraction (%, 0-180)
- Dispersion: 100
  $name: Chromatic dispersion (%, 0-200)
- Rim: 100
  $name: Edge highlights (%, 0-150)
- Glow: 75
  $name: Pointer highlight (%, 0-100, 0 disables)
- Tint: 18
  $name: Glass tint (0-65)
- Cool: 25
  $name: Dock blue tint shift (0-100)
- Blur: 4
  $name: Softness (0-50)
- Stretch: 100
  $name: Hover stretch (%, 0-200, 0 disables)
- Bulge: 100
  $name: Hover bulge height (%, 0-160, 0 disables)
- Elasticity: 60
  $name: Spring bounce (0-100)
- MaxScale: 135
  $name: Icon scale (100-175%, 100 disables animation)
- Overflow: 20
  $name: Icon overflow above bar (0-80 DIP)
- Spread: 150
  $name: Neighbor spread (0-250%)
- HoverLift: 2
  $name: Icon lift (0-16 DIP)
- WaveRadius: 100
  $name: Magnification radius (40-240 DIP)
- Speed: 22
  $name: Animation speed (5-60)
- MaxFps: fps60
  $name: Animation FPS
  $description: Caps hover animation refresh rate. Lower values reduce GPU usage on integrated graphics.
  $options:
  - fps30: 30 FPS (lowest GPU)
  - fps45: 45 FPS (balanced)
  - fps60: 60 FPS (default)
  - fps90: 90 FPS (high refresh)
  - fps120: 120 FPS (maximum)
- Bounce: 10
  $name: Click bounce (0-24 DIP)
- ActiveStyle: glow
  $name: Active app highlight
  $description: Replaces StartAllBack's square active button background.
  $options:
  - glow: Glow
  - pill: Glass pill
  - none: None
  - native: Native (StartAllBack)
- ActiveColor: icon
  $name: Active highlight color
  $description: Adaptive samples the active icon's dominant color and falls back to white for monochrome icons.
  $options:
  - icon: Adaptive icon color
  - white: White glass
  - accent: Windows accent
- ActiveStrength: 75
  $name: Active highlight intensity (0-100)
- JumpListGlass: true
  $name: Jump list liquid glass
  $description: Applies matching optical liquid glass to StartAllBack taskbar jump lists.
- StartMenuGlass: true
  $name: Start menu liquid glass
  $description: Applies matching optical liquid glass to StartAllBack's Start menu.
- ContextMenuGlass: true
  $name: Context menu liquid glass
  $description: Applies matching optical liquid glass to StartAllBack right-click menus (Start button, taskbar, Desktop, and File Explorer). Disable if using liquid-glass-context-menu or explorer-translucent-menus.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <wincodec.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <oleacc.h>
#include <oleauto.h>
#include <roapi.h>
#include <windows.data.json.h>
#include <wrl/wrappers/corewrappers.h>
#include <atomic>
#include <d3dcompiler.h>
#include <windhawk_utils.h>
#include <wrl/client.h>
#include <algorithm>
#include <cmath>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <memory>
#include <new>

#ifndef WS_EX_NOREDIRECTIONBITMAP
#define WS_EX_NOREDIRECTIONBITMAP 0x00200000L
#endif
#ifndef WDA_NONE
#define WDA_NONE 0x00000000
#endif
#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif
#ifndef DWMWA_TRANSITIONS_FORCEDISABLED
#define DWMWA_TRANSITIONS_FORCEDISABLED 3
#endif
#ifndef DWMWA_CLOAK
#define DWMWA_CLOAK 13
#endif
#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif
#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif
#ifndef DWMWA_BORDER_COLOR
#define DWMWA_BORDER_COLOR 34
#endif
#ifndef DWMWA_SYSTEMBACKDROP_TYPE
#define DWMWA_SYSTEMBACKDROP_TYPE 38
#endif
#ifndef DWMWA_COLOR_NONE
#define DWMWA_COLOR_NONE 0xFFFFFFFEu
#endif
#ifndef DWMWA_COLOR_DEFAULT
#define DWMWA_COLOR_DEFAULT 0xFFFFFFFFu
#endif
#ifndef PW_RENDERFULLCONTENT
#define PW_RENDERFULLCONTENT 0x00000002
#endif

namespace {
using Microsoft::WRL::ComPtr;
constexpr int maxWidth = 8192, maxHeight = 384;
class DockLayer;

std::atomic<HWND> g_stripPopup{nullptr};
std::atomic<HWND> g_hookHost{nullptr};
std::atomic<HWND> g_hookTray{nullptr};
std::atomic<HWND> g_hookCrest{nullptr};
std::atomic<DockLayer*> g_activeLayer{nullptr};
std::atomic<BYTE> g_hostAlpha{255};
std::atomic<BYTE> g_crestAlpha{255};
std::atomic<ULONGLONG> g_cloakSince{0};

struct AccentPolicy {
    int accentState;
    int accentFlags;
    DWORD gradientColor;
    int animationId;
};
struct WinCompAttrData {
    DWORD attrib;
    void* pvData;
    SIZE_T cbData;
};

using SetLayeredWindowAttributes_t = decltype(&SetLayeredWindowAttributes);
using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
using SetWindowCompositionAttribute_t = BOOL(WINAPI*)(HWND, WinCompAttrData*);
SetLayeredWindowAttributes_t SetLayeredWindowAttributes_Orig = nullptr;
DwmSetWindowAttribute_t DwmSetWindowAttribute_Orig = nullptr;
SetWindowCompositionAttribute_t SetWindowCompositionAttribute_Orig = nullptr;

constexpr int kMaxMenuSlots = 6;
std::atomic<bool> g_menuRendererReady{false};
std::atomic<bool> g_jumpListGlass{true};
std::atomic<bool> g_startMenuGlass{true};
std::atomic<bool> g_contextMenuGlass{true};
std::atomic<bool> g_menuScanPending{true};
std::atomic<int> g_menuVisibleMask{0};
std::atomic<HWND> g_menuHwndFast[kMaxMenuSlots]{};
std::atomic<HWND> g_menuGlassFast[kMaxMenuSlots]{};
std::atomic<bool> g_menuFadingOut[kMaxMenuSlots]{};
std::atomic<BYTE> g_menuLastAlpha[kMaxMenuSlots]{};
UINT menuSyncMsg{}, menuCloseMsg{};

inline bool isWindowCloaked(HWND w) {
    if (!w) return false;
    DWORD clk = 0;
    return SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_CLOAKED, &clk, sizeof(clk))) && clk != 0;
}

inline bool isWindowResponsive(HWND hwnd) {
    return hwnd && SendMessageTimeoutW(hwnd, WM_NULL, 0, 0,
               SMTO_ABORTIFHUNG | SMTO_BLOCK, 50, nullptr) != 0;
}

HANDLE layoutChanged{};
std::atomic<bool> workerSleeping{false};
std::atomic<uint32_t> g_wakeSeq{0};

inline void wakeWorker() {
    g_wakeSeq.fetch_add(1, std::memory_order_release);
    workerSleeping.store(false, std::memory_order_release);
    if (layoutChanged) {
        SetEvent(layoutChanged);
    }
}

inline void wakeWorkerIfSleeping() {
    if (workerSleeping.load(std::memory_order_relaxed)) {
        wakeWorker();
    }
}

enum class BackdropMode { Smart, Realtime, Wallpaper };
enum class GlassToneMode { Auto, Dark, Light };
enum class ActiveStyle { Glow, Pill, None, Native };
enum class ActiveColor { Icon, White, Accent };

struct Options {
    BackdropMode backdrop = BackdropMode::Smart;
    GlassToneMode toneMode = GlassToneMode::Auto;
    ActiveStyle activeStyle = ActiveStyle::Glow;
    ActiveColor activeColor = ActiveColor::Icon;
    int activeStrength = 75;
    int radius = 21, refract = 100, dispersion = 100, rim = 100;
    int glow = 75, tint = 18, cool = 25, blur = 4;
    int stretch = 100, bulge = 100, elasticity = 60;
    int maxScale = 135, overflow = 20, spread = 150, lift = 2, wave = 100, speed = 22, bounce = 10;
    int frameMs = 16;
    bool jumpListGlass = true;
    bool startMenuGlass = true;
    bool contextMenuGlass = true;
    bool operator==(const Options&) const = default;
};

struct Segment {
    HWND tray{};
    HWND host{};
    int x{}, y{}, w{}, h{};
    int screenX{}, screenY{};
    int barWidth{};
    UINT dpi{};
    bool hidden = false;
    bool operator==(const Segment&) const = default;
};

struct Canvas {
    int hostX{}, hostY{};
    int screenX{}, screenY{};
    int w{}, h{};
    int padL{}, padR{}, padT{};
    bool operator==(const Canvas&) const = default;
};

struct Hover {
    bool active = false;
    int x = 0;
};

struct DockMotion {
    bool hoverList = false;
    float weight = 0.f;
    float focusX = 0.f;
    float extraWidthPx = 0.f;
    float peakRisePx = 0.f;
    float pitchPx = 48.f;
    float startWidthPx = 0.f;
    bool hasSlotCenter = false;
    float slotCenterSegX = 0.f;
    float bridge = 0.f;
    float clickWave = 0.f;
};

struct Spring {
    float x = 0.f, v = 0.f;
    void reset(float val = 0.f) { x = val; v = 0.f; }

    bool followX(float target, float dt, float pitch, float speed) {
        const float error = x - target;
        const float lag = std::abs(error) / std::max(16.f, pitch);
        const float rate = std::clamp(63.f * speed + 65.f * lag, 35.f, 125.f);
        const float decay = std::exp(-rate * dt);
        const float c = v + rate * error;
        const float next = (error + c * dt) * decay;
        v = (v - rate * c * dt) * decay;
        if (next * error <= 0.f || (std::abs(next) < 0.025f && std::abs(v) < 0.20f)) {
            reset(target);
            return false;
        }
        x = target + next;
        return true;
    }
    bool step(float target, float dtSec, float stiffness, float damping) {
        const float dt = std::clamp(dtSec, 0.001f, 0.050f);
        const int steps = std::max(2, int(std::ceil(dt * 120.f)));
        const float h = dt / float(steps);
        for (int i = 0; i < steps; ++i) {
            const float a = (target - x) * stiffness - v * damping;
            v += a * h;
            x += v * h;
        }
        if (std::abs(target - x) < 0.025f && std::abs(v) < 0.20f) {
            x = target;
            v = 0.f;
            return false;
        }
        return true;
    }
};

float barHeightScale(int barH, float dpi) {
    return std::clamp(float(barH) / std::max(1.f, 56.f * dpi), 0.50f, 1.45f);
}

Canvas computeCanvas(const Segment& s, const Options& opt) {
    if (!s.host || s.w < 16 || s.h < 16) return {};
    const float dpi = std::clamp(s.dpi / 96.f, 1.f, 5.f);
    const float bs = barHeightScale(s.h, dpi);
    const int wantX = std::clamp(int(std::round(72.f * dpi * bs)), 28, 176);
    const int wantT = std::clamp(int(std::round(std::max(float(opt.overflow) + 38.f, 62.f) * dpi * bs)), 36, 168);
    const int roomL = std::max(0, s.x);
    const int roomR = std::max(0, s.barWidth - (s.x + s.w));
    const int padL = std::min(wantX, roomL);
    const int padR = std::min(wantX, roomR);
    const int padT = std::min(wantT, std::max(0, maxHeight - s.h));
    const int cw = s.w + padL + padR;
    const int ch = s.h + padT;
    if (cw > maxWidth || ch > maxHeight) return {};
    return {s.x - padL, s.y, s.screenX - padL, s.screenY - padT, cw, ch, padL, padR, padT};
}

bool owned(HWND h) {
    DWORD pid = 0;
    return h && GetWindowThreadProcessId(h, &pid) && pid == GetCurrentProcessId();
}

int monitorBottom(HWND w) {
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (w && GetMonitorInfoW(MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST), &mi))
        return mi.rcMonitor.bottom;
    return GetSystemMetrics(SM_CYSCREEN);
}

bool isTrayVisibleForReveal(HWND tray) {
    if (!tray || !IsWindowVisible(tray)) return false;
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(tray, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0)
        return false;
    const int edgeStrip = std::clamp(int(std::ceil(2.f * (GetDpiForWindow(tray) / 96.f))), 2, 6);
    RECT bar{};
    if (GetWindowRect(tray, &bar) && bar.top >= monitorBottom(tray) - edgeStrip) return false;
    return true;
}

bool isStartAllBackHidden(HWND tray, HWND layer) {
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(tray, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0) {
        return true;
    }
    if (layer && SUCCEEDED(DwmGetWindowAttribute(layer, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0) {
        return true;
    }
    const int edgeStrip = std::clamp(int(std::ceil(2.f * (GetDpiForWindow(tray) / 96.f))), 2, 6);
    const int bottom = monitorBottom(tray);
    RECT bar{};
    if (GetWindowRect(tray, &bar) && bar.top >= bottom - edgeStrip) return true;
    if (layer && GetWindowRect(layer, &bar) && bar.top >= bottom - edgeStrip) return true;
    BYTE alpha = 255;
    DWORD flags = 0;
    if (GetLayeredWindowAttributes(layer, nullptr, &alpha, &flags) && (flags & LWA_ALPHA) && alpha == 0) {
        return true;
    }
    return false;
}

HWND startButton(HWND tray) {
    if (!owned(tray)) return nullptr;
    const DWORD tid = GetWindowThreadProcessId(tray, nullptr);
    HWND button = nullptr;
    for (int i = 0; i < 64; ++i) {
        button = FindWindowExW(nullptr, button, L"Button", nullptr);
        if (!button) break;
        if (!owned(button) || GetWindowThreadProcessId(button, nullptr) != tid ||
            GetWindow(button, GW_OWNER) != tray) continue;
        RECT r{};
        if (GetWindowRect(button, &r)) {
            const int bw = r.right - r.left, bh = r.bottom - r.top;
            if (bw >= 16 && bw <= 256 && bh >= 16 && bh <= 256) return button;
        }
    }
    return nullptr;
}

bool isFullyHiddenForCapture(HWND tray, HWND layer, HWND crestWnd, bool crestVisible) {
    if (crestVisible) return false;
    HWND pop = g_stripPopup.load(std::memory_order_relaxed);
    if (pop && IsWindowVisible(pop)) return false;

    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    RECT monRc{0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
    if (HMONITOR hm = MonitorFromWindow(tray, MONITOR_DEFAULTTOPRIMARY)) {
        if (GetMonitorInfoW(hm, &mi)) monRc = mi.rcMonitor;
    }

    auto windowGone = [&](HWND w, bool checkAlpha) -> bool {
        if (!w || !IsWindow(w) || !IsWindowVisible(w)) return true;
        DWORD clk = 0;
        if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_CLOAKED, &clk, sizeof(clk))) && clk != 0) return true;
        if (checkAlpha) {
            BYTE a = 255;
            DWORD fl = 0;
            if (GetLayeredWindowAttributes(w, nullptr, &a, &fl) && (fl & LWA_ALPHA) && a == 0) return true;
        }
        RECT wr{};
        if (GetWindowRect(w, &wr) && (wr.top >= monRc.bottom - 2 || wr.bottom <= monRc.top + 2)) return true;
        return false;
    };

    if (crestWnd && !windowGone(crestWnd, true)) return false;
    if (!windowGone(tray, true)) return false;
    if (!windowGone(layer, true)) return false;

    HWND startBtn = startButton(tray);
    if (startBtn && !windowGone(startBtn, true)) return false;
    return true;
}

bool hasWindowBehindDock(const Segment& s, HWND crestWnd) {
    struct Query {
        RECT dock;
        HWND tray, host, crest, pop;
        bool occluded = false;
        static BOOL CALLBACK visit(HWND w, LPARAM lp) {
            auto* qp = reinterpret_cast<Query*>(lp);
            if (w == qp->tray || w == qp->host || w == qp->crest || w == qp->pop) return TRUE;
            if (!IsWindowVisible(w) || IsIconic(w)) return TRUE;
            DWORD clk = 0;
            if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_CLOAKED, &clk, sizeof(clk))) && clk != 0) return TRUE;
            const LONG_PTR ex = GetWindowLongPtrW(w, GWL_EXSTYLE);
            if (ex & (WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW)) return TRUE;
            if (ex & WS_EX_LAYERED) {
                BYTE a = 255;
                DWORD fl = 0;
                if (GetLayeredWindowAttributes(w, nullptr, &a, &fl) && (fl & LWA_ALPHA) && a < 16) return TRUE;
            }
            wchar_t cls[64]{};
            if (GetClassNameW(w, cls, 64)) {
                if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") ||
                    !wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd") ||
                    !wcscmp(cls, L"SIBTranslucentLayer") || !wcscmp(cls, L"Windows.UI.Core.CoreWindow") ||
                    !wcscmp(cls, L"EdgeUiInputTopWndClass") || !wcscmp(cls, L"EdgeUiInputWndClass") ||
                    !wcscmp(cls, L"DummyDwmListenerWindow") || !wcscmp(cls, L"MultitaskingViewFrame") ||
                    !wcscmp(cls, L"TaskListThumbnailWnd")) return TRUE;
            }
            RECT wr{};
            if (FAILED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &wr, sizeof(wr)))) {
                if (!GetWindowRect(w, &wr)) return TRUE;
            }
            if ((wr.right - wr.left) < 48 || (wr.bottom - wr.top) < 48) return TRUE;
            RECT inter{};
            if (IntersectRect(&inter, &wr, &qp->dock) &&
                (inter.right - inter.left) >= 8 && (inter.bottom - inter.top) >= 8) {
                qp->occluded = true;
                return FALSE;
            }
            return TRUE;
        }
    } q{
        {s.screenX + 4, s.screenY + 4, s.screenX + s.w - 4, s.screenY + s.h - 4},
        s.tray, s.host, crestWnd, g_stripPopup.load(std::memory_order_relaxed), false
    };
    if (q.dock.right <= q.dock.left || q.dock.bottom <= q.dock.top) return false;
    EnumWindows(Query::visit, reinterpret_cast<LPARAM>(&q));
    return q.occluded;
}

int readDockRegion(HWND window, HRGN out) {
    const int result = GetWindowRgn(window, out);
    if (result == ERROR && GetLastError() == ERROR_INVALID_HANDLE && owned(window))
        return GetWindowRgn(window, out);
    return result;
}

Segment locate(HRGN region) {
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    RECT bounds{}, r{};
    if (!owned(tray) || !IsWindowVisible(tray) || !GetWindowRect(tray, &bounds) ||
        readDockRegion(tray, region) < SIMPLEREGION ||
        GetRgnBox(region, &r) < SIMPLEREGION) return {};
    const int w = r.right - r.left, h = r.bottom - r.top;
    const int barWidth = bounds.right - bounds.left;
    if (h < 16 || h > 256 || w < h || w > maxWidth ||
        r.left < 1 || r.right >= barWidth || r.top < 0 ||
        r.bottom > bounds.bottom - bounds.top ||
        std::abs(r.left + r.right - barWidth) > h ||
        !PtInRegion(region, barWidth / 2, r.top + h / 2)) return {};
    HWND layer = FindWindowExW(nullptr, nullptr, L"SIBTranslucentLayer", nullptr);
    HWND fallbackLayer{}, hiddenLayer{};
    for (int n = 0; layer && n < 16; ++n) {
        RECT lr{};
        if (owned(layer) && GetWindowRect(layer, &lr)) {
            if (IsWindowVisible(layer)) {
                if (EqualRect(&bounds, &lr)) {
                    const int sx = bounds.left + r.left;
                    const int sy = bounds.top + r.top;
                    POINT p{sx, sy};
                    if (!ScreenToClient(layer, &p)) return {};
                    const bool hid = isStartAllBackHidden(tray, layer);
                    return {tray, layer, int(p.x), int(p.y), w, h, sx, sy,
                            barWidth, GetDpiForWindow(tray), hid};
                }
                if (!fallbackLayer && (lr.right - lr.left) == barWidth &&
                    lr.left == bounds.left && std::abs(lr.top - bounds.top) <= h) {
                    fallbackLayer = layer;
                }
            } else if (!hiddenLayer && (lr.right - lr.left) == barWidth && lr.left == bounds.left) {
                hiddenLayer = layer;
            }
        }
        layer = FindWindowExW(nullptr, layer, L"SIBTranslucentLayer", nullptr);
    }
    if (fallbackLayer) {
        const int sx = bounds.left + r.left;
        const int sy = bounds.top + r.top;
        POINT p{sx, sy};
        if (ScreenToClient(fallbackLayer, &p)) {
            const bool hid = isStartAllBackHidden(tray, fallbackLayer);
            return {tray, fallbackLayer, int(p.x), int(p.y), w, h, sx, sy,
                    barWidth, GetDpiForWindow(tray), hid};
        }
    }
    if (hiddenLayer) {
        const int sx = bounds.left + r.left;
        const int sy = bounds.top + r.top;
        POINT p{sx, sy};
        if (ScreenToClient(hiddenLayer, &p)) {
            return {tray, hiddenLayer, int(p.x), int(p.y), w, h, sx, sy,
                    barWidth, GetDpiForWindow(tray), true};
        }
    }
    return {};
}

#define CHECK_HR(call) do { HRESULT result_ = (call); if (FAILED(result_)) return result_; } while (0)

constexpr char optics[] = R"HLSL(
cbuffer GlassSettings : register(b0) {
    float2 canvasSize; float dpi; float radius;
    float4 baseRect;
    float4 morph;
    float4 dome;
    float4 optics1;
    float4 optics2;
    float4 pointerLight;
    float4 sdfBox;
    float4 sdfOval1;
    float4 sdfOval2;
};
Texture2D<float4> scene : register(t0);
SamplerState linearClamp : register(s0);

float4 vs(uint n : SV_VertexID) : SV_Position {
    float2 uv = float2((n << 1) & 2, n & 2);
    return float4(uv * float2(2, -2) + float2(-1, 1), 0, 1);
}
float sminCubic(float a, float b, float k) {
    float res = min(a, b);
    if (k > 0.0001) {
        float h = max(k - abs(a - b), 0.0) / k;
        res -= h * h * h * k * (1.0 / 6.0);
    }
    return res;
}
float sdRoundBox(float2 p, float2 b, float r) {
    float2 q = abs(p) - b + r;
    return length(max(q, 0.0)) + min(max(q.x, q.y), 0.0) - r;
}
float sdEllipseApprox(float2 p, float2 r) {
    float k0 = length(p / r);
    if (k0 < 0.0001) return -min(r.x, r.y);
    float k1 = length(p / (r * r));
    return k0 * (k0 - 1.0) / max(k1, 0.0001);
}
float liquidSdf(float2 p) {
    float dRes = sdRoundBox(p - sdfBox.xy, sdfBox.zw, sdfOval2.w);
    if (sdfOval2.z > 0.0) {
        float dx = p.x - sdfOval1.x;
        float sideT = smoothstep(-sdfOval2.y, sdfOval2.y, dx);
        float rx = lerp(sdfOval1.z, sdfOval1.w, sideT);
        float dOval = sdEllipseApprox(float2(dx, p.y - sdfOval1.y), float2(rx, sdfOval2.x));
        float d = sminCubic(dRes, dOval, sdfOval2.z);
        dRes = max(d, p.y - baseRect.w);
    }
    return dRes;
}

float3 sampleScene(float2 pxPos, float lod) {
    float2 uv = pxPos / canvasSize;
    return scene.SampleLevel(linearClamp, uv, lod).rgb;
}

float3 sampleCrystalRGB(float2 pxPos, float2 n, float dShift, float lod, float blurAmt) {
    float3 rgb;
    if (dShift > 0.05) {
        rgb.r = sampleScene(pxPos - n * dShift, lod).r;
        rgb.g = sampleScene(pxPos, lod).g;
        rgb.b = sampleScene(pxPos + n * dShift, lod).b;
    } else {
        rgb = sampleScene(pxPos, lod);
    }
    if (blurAmt < 0.65) {
        float3 soft = sampleScene(pxPos + float2(1.2, 1.2) * dpi, lod);
        rgb = lerp(rgb, soft, 0.14);
    }
    return rgb;
}

float4 ps(float4 pos : SV_Position) : SV_Target {
    float2 p = pos.xy;
    float sd = liquidSdf(p);
    bool darkTint = (optics2.z > 0.5);
    float refractScale = optics1.x;
    float dispScale = optics1.y;
    float rimScale = optics1.z;
    float blurLod = optics1.w;
    float tintAmt = optics2.x;
    float coolAmt = optics2.y;
    float sourceReady = optics2.w;

    float pillH = pointerLight.z;
    float barScale = pointerLight.w;

    float shadow = 0.0;
    if (sd > -0.5) {
        float unit = dpi * barScale;
        float height = saturate(morph.w / max(1.0, 21.0 * unit));
        float dx = (p.x - dome.x) / max(1.0, pillH * dome.y * 0.72);
        float lift = height * exp2(-dx * dx);
        float distancePx = max(0.0, sd);
        float reach = min((10.5 + 3.0 * lift) * unit, max(1.0, baseRect.y - morph.w));
        float soft = saturate(1.0 - distancePx / reach);
        float contact = saturate(1.0 - distancePx / max(1.0, 3.2 * unit));
        float topWeight = 1.0 - smoothstep(baseRect.y - unit, baseRect.y + 0.75 * pillH, p.y);
        float alpha = (darkTint ? 0.16 : 0.105) * lerp(0.48, 1.0, topWeight);
        shadow = alpha * (0.80 * soft * soft + 0.20 * contact * contact);
    }
    if (sd >= 0.5) return float4(0.0, 0.0, 0.0, shadow);

    float cov = saturate(0.5 - sd);

    float eps = 0.35;
    float2 grad = float2(
        liquidSdf(p + float2(eps, 0.0)) - sd,
        liquidSdf(p + float2(0.0, eps)) - sd
    );
    float2 n = grad / max(length(grad), 0.0001);

    float top = baseRect.y;
    float2 pillCenter = sdfBox.xy;

    float depth = -sd;
    float rimThick = min(14.5 * dpi * barScale, pillH * 0.42);
    float edge = saturate(1.0 - depth / max(1.0, rimThick));
    float bend = edge * edge * sqrt(edge);
    float maxRefract = 16.5 * dpi * barScale * refractScale;
    float dispDelta = 2.3 * dpi * barScale * refractScale * dispScale;

    float2 rel = p - pillCenter;
    float2 deltaCur = (p - float2(pointerLight.x, top + 0.46 * pillH)) / pillH;
    float focus = pointerLight.y * exp2(-dot(deltaCur * float2(0.92, 1.55), deltaCur * float2(0.92, 1.55)));
    float domeBoost = saturate(morph.w / max(1.0, 14.0 * dpi * barScale)) * focus;

    float ripple = 0.0;
    if (dome.w > 0.001) {
        float dist = length(deltaCur);
        ripple = dome.w * sin(dist * 7.5 - (1.0 - dome.w) * 10.0) * exp2(-dist * 1.8) * 3.8 * dpi * barScale;
    }

    float mag = 0.036 * refractScale;
    float2 samplePos = p + rel * (-mag) - n * (bend * maxRefract) - deltaCur * (focus * 4.5 * dpi * barScale * refractScale + ripple);
    float u = saturate(2.0 * depth / pillH);
    float shoulder = 4.0 * u * (1.0 - u);
    shoulder *= shoulder;
    float innerPull = shoulder * max(depth, 0.0) * min(0.90, 0.76 * refractScale);
    samplePos += n * innerPull;
    float dShift = (bend + 0.62 * shoulder) * dispDelta;

    float effLod = max(0.0, blurLod * (1.0 - 0.55 * bend));
    float3 rgb;
    if (sourceReady > 0.5) {
        rgb = sampleCrystalRGB(samplePos, n, dShift, effLod, blurLod);
        float luma = dot(rgb, float3(0.2126, 0.7152, 0.0722));
        rgb = saturate(lerp(luma.xxx, rgb, 1.16 + 0.06 * domeBoost));
    } else {
        rgb = darkTint ? float3(0.08, 0.09, 0.12) : float3(0.86, 0.88, 0.92);
    }

    float3 coolShift = lerp(float3(0.0, 0.0, 0.0), float3(-0.015, 0.004, 0.032), coolAmt);
    if (darkTint) {
        float keep = lerp(0.92, 0.56, tintAmt);
        rgb = rgb * keep + float3(8.0 / 255.0, 10.0 / 255.0, 14.0 / 255.0) + coolShift * (0.25 + tintAmt);
    } else {
        float keep = lerp(0.96, 0.72, tintAmt);
        rgb = rgb * keep + float3(14.0 / 255.0, 15.0 / 255.0, 18.0 / 255.0) + coolShift * 0.25;
    }

    float dotTL = max(0.0, dot(n, float2(-0.64, -0.77)));
    float dotBR = max(0.0, dot(n, float2( 0.64,  0.77)));
    float rimWidth = max(1.25 * dpi, 1.65 * dpi * barScale);
    float rimBand = saturate(1.0 - depth / rimWidth);
    float fresnel = (edge * edge * edge) * 0.075;
    float dotTL2 = dotTL * dotTL;
    float specTL = (dotTL2 * dotTL2) * rimBand * 0.58;
    float specBR = (dotBR * dotBR * dotBR) * rimBand * 0.26;

    float tirBand = saturate(1.0 - abs(depth - 2.6 * dpi * barScale) / max(1.2 * dpi, 2.2 * dpi * barScale));
    float darkRim = saturate(1.0 - depth / max(1.1 * dpi, 1.5 * dpi * barScale)) * max(0.0, n.y * 0.85) * 0.16
                  + tirBand * (darkTint ? 0.095 : 0.065);

    float glint = exp2(-pow((p.x - pointerLight.x) / (pillH * 0.78), 2.0)) * pointerLight.y;
    float crestRim = saturate(-n.y) * domeBoost * rimBand * 0.30;

    float gloss = (specTL + specBR + fresnel + glint * (rimBand * 0.44 + 0.05 * bend) + crestRim) * rimScale;
    float shade = darkRim * (110.0 / 255.0) * rimScale;
    float3 baseGlass = saturate(rgb + gloss.xxx - float3(shade, shade, shade * 0.92));

    float alpha = (sourceReady > 0.5) ? cov : (cov * 0.88);
    return float4(baseGlass * alpha, alpha + (1.0 - cov) * shadow);
}
)HLSL";

struct MorphParams {
    float expandL = 0.f;
    float expandR = 0.f;
    float bulgeH = 0.f;
    float bulgeX = 0.f;
    float ovalAspect = 1.52f;
    float smoothK = 18.f;
    float clickWave = 0.f;
};

inline int wantMipLevels(int blur) {
    if (blur <= 0) return 1;
    return std::clamp(int(std::ceil(blur * 0.085f)) + 1, 2, 6);
}

class Lens {
    struct Params {
        float w, h, dpi, radius;
        float bx0, by0, bx1, by1;
        float expandL, expandR, pad0, bulgeH;
        float bulgeX, ovalAspect, smoothK, clickWave;
        float refractScale, dispScale, rimScale, blurLod;
        float tint, cool, darkTint, sourceReady;
        float cursorX, glowAmt, pillH, barScale;
        float boxCx, boxCy, boxHx, boxHy;
        float ovalBx, ovalCy, ovalRxL, ovalRxR;
        float ovalRy, ovalSideSpan, ovalKSmooth, boxR;
    };
    static_assert(sizeof(Params) == 160);
    ComPtr<ID3DBlob> vsBlob, psBlob;
    ComPtr<ID3D11VertexShader> vertex;
    ComPtr<ID3D11PixelShader> shader;
    ComPtr<ID3D11SamplerState> sampler;
    ComPtr<ID3D11Buffer> constants;
    ComPtr<ID3D11Texture2D> input, output;
    ComPtr<ID3D11ShaderResourceView> view;
    ComPtr<ID3D11RenderTargetView> target;
    int sw = 0, sh = 0, smips = 0, wantMips = 2;

    HRESULT ensureInput(ID3D11Device* dev, int width, int height) {
        const int mips = std::clamp(wantMips, 1, 6);
        if (sw == width && sh == height && smips == mips && input && view) return S_OK;
        view.Reset(); input.Reset();
        D3D11_TEXTURE2D_DESC tex{};
        tex.Width = width; tex.Height = height;
        tex.MipLevels = UINT(mips);
        tex.ArraySize = tex.SampleDesc.Count = 1;
        tex.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        tex.BindFlags = (mips > 1)
            ? (D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE)
            : D3D11_BIND_SHADER_RESOURCE;
        tex.MiscFlags = (mips > 1) ? D3D11_RESOURCE_MISC_GENERATE_MIPS : 0;
        CHECK_HR(dev->CreateTexture2D(&tex, nullptr, &input));
        CHECK_HR(dev->CreateShaderResourceView(input.Get(), nullptr, &view));
        sw = width; sh = height; smips = mips;
        return S_OK;
    }

public:
    void setMaxMips(int mips) { wantMips = std::clamp(mips, 1, 6); }
    void releaseDevice() {
        vertex.Reset(); shader.Reset(); sampler.Reset(); constants.Reset();
        input.Reset(); output.Reset(); view.Reset(); target.Reset();
        sw = sh = smips = 0;
    }
    HRESULT init(ID3D11Device* dev) {
        if (!vsBlob || !psBlob) {
            ComPtr<ID3DBlob> vs, ps, error;
            auto compile = [&](const char* entry, const char* model, ID3DBlob** bytes) {
                HRESULT hr = D3DCompile(optics, sizeof(optics) - 1, "SABGlass", nullptr, nullptr,
                        entry, model, D3DCOMPILE_ENABLE_STRICTNESS | D3DCOMPILE_OPTIMIZATION_LEVEL3,
                        0, bytes, error.ReleaseAndGetAddressOf());
                if (FAILED(hr) && error) {
                    Wh_Log(L"Shader compilation failed: %S", static_cast<const char*>(error->GetBufferPointer()));
                }
                return hr;
            };
            CHECK_HR(compile("vs", "vs_4_0", &vs));
            CHECK_HR(compile("ps", "ps_4_0", &ps));
            vsBlob = vs;
            psBlob = ps;
        }
        CHECK_HR(dev->CreateVertexShader(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), nullptr, &vertex));
        CHECK_HR(dev->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, &shader));
        D3D11_SAMPLER_DESC sm{};
        sm.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        sm.AddressU = sm.AddressV = sm.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
        sm.MaxLOD = D3D11_FLOAT32_MAX;
        sm.ComparisonFunc = D3D11_COMPARISON_NEVER;
        CHECK_HR(dev->CreateSamplerState(&sm, &sampler));
        D3D11_BUFFER_DESC desc{};
        desc.ByteWidth = sizeof(Params);
        desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        return dev->CreateBuffer(&desc, nullptr, &constants);
    }
    HRESULT resize(ID3D11Device* dev, int width, int height) {
        target.Reset(); output.Reset();
        D3D11_TEXTURE2D_DESC tex{};
        tex.Width = width; tex.Height = height;
        tex.ArraySize = tex.MipLevels = tex.SampleDesc.Count = 1;
        tex.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        tex.BindFlags = D3D11_BIND_RENDER_TARGET;
        CHECK_HR(dev->CreateTexture2D(&tex, nullptr, &output));
        return dev->CreateRenderTargetView(output.Get(), nullptr, &target);
    }
    HRESULT feed(ID3D11Device* dev, ID3D11DeviceContext* dc,
                 const uint32_t* image, int width, int height) {
        if (!image || width < 1 || height < 1 || width > maxWidth || height > maxHeight) return E_INVALIDARG;
        CHECK_HR(ensureInput(dev, width, height));
        dc->UpdateSubresource(input.Get(), 0, nullptr, image, width * 4, 0);
        if (smips > 1) dc->GenerateMips(view.Get());
        return S_OK;
    }
    HRESULT feedFromGpu(ID3D11Device* dev, ID3D11DeviceContext* dc,
                        ID3D11Texture2D* srcTex, int srcX, int srcY, int width, int height) {
        if (!srcTex || width < 1 || height < 1 || width > maxWidth || height > maxHeight) return E_INVALIDARG;
        D3D11_TEXTURE2D_DESC sd{};
        srcTex->GetDesc(&sd);
        if (srcX < 0 || srcY < 0 || UINT(srcX + width) > sd.Width || UINT(srcY + height) > sd.Height) return E_BOUNDS;
        CHECK_HR(ensureInput(dev, width, height));
        D3D11_BOX box{UINT(srcX), UINT(srcY), 0, UINT(srcX + width), UINT(srcY + height), 1};
        dc->CopySubresourceRegion(input.Get(), 0, 0, 0, 0, srcTex, 0, &box);
        if (smips > 1) dc->GenerateMips(view.Get());
        return S_OK;
    }
    void render(ID3D11DeviceContext* dc, const Canvas& cv, const Segment& s, const Options& o,
                const MorphParams& mp, float cursorCanvasX, float glowWeight,
                bool darkTint, bool ready) {
        auto smoothstepF = [](float e0, float e1, float x) {
            const float t = std::clamp((x - e0) / std::max(1e-5f, e1 - e0), 0.f, 1.f);
            return t * t * (3.f - 2.f * t);
        };
        const float dpi = std::clamp(s.dpi / 96.f, 1.f, 5.f);
        const float radiusPx = std::min(o.radius * dpi, 0.5f * float(s.h));
        const float bx0 = float(cv.padL), by0 = float(cv.padT);
        const float bx1 = float(cv.padL + s.w), by1 = float(cv.padT + s.h);
        const float left = bx0 - mp.expandL;
        const float right = bx1 + mp.expandR;
        const float top = by0, bottom = by1;
        const float boxCx = 0.5f * (left + right);
        const float boxCy = 0.5f * (top + bottom);
        const float boxHx = std::max(2.f, 0.5f * (right - left));
        const float boxHy = std::max(2.f, 0.5f * (bottom - top));
        const float pillH = std::max(4.f, bottom - top);
        const float boxR = std::min(radiusPx, std::min(boxHx, boxHy));
        const float barScale = std::clamp(pillH / std::max(1.f, 56.f * dpi), 0.50f, 1.45f);

        float ovalBx = 0.f, ovalCy = 0.f, ovalRxL = 1.f, ovalRxR = 1.f;
        float ovalRy = 1.f, ovalSideSpan = 10.f * dpi * barScale, ovalKSmooth = -1.f;
        if (mp.bulgeH > 0.05f) {
            const float rEnd = 0.5f * (pillH + mp.bulgeH);
            const float span = right - left;
            if (span > 2.f * rEnd + 8.f * dpi * barScale) {
                const float mergeZone = std::max(48.f * dpi * barScale, rEnd * 1.35f);
                const float distL = std::max(0.f, mp.bulgeX - (left + rEnd));
                const float distR = std::max(0.f, (right - rEnd) - mp.bulgeX);
                const float mergeL = 1.f - smoothstepF(0.f, mergeZone, distL);
                const float mergeR = 1.f - smoothstepF(0.f, mergeZone, distR);
                const float endMerge = std::clamp(std::max(mergeL, mergeR), 0.f, 1.f);
                const float baseOffset = pillH * 0.40f;
                const float ryMid = baseOffset + mp.bulgeH;
                const float rxMid = ryMid * std::max(1.15f, mp.ovalAspect);
                const float cyMid = top + baseOffset;
                const float cyEnd = bottom - rEnd;
                ovalRy = std::lerp(ryMid, rEnd, endMerge);
                ovalCy = std::lerp(cyMid, cyEnd, endMerge);
                ovalBx = std::clamp(mp.bulgeX, left + rEnd, right - rEnd);
                ovalRxL = std::min(std::lerp(rxMid, rEnd, mergeL), std::max(rEnd * 0.65f, ovalBx - left));
                ovalRxR = std::min(std::lerp(rxMid, rEnd, mergeR), std::max(rEnd * 0.65f, right - ovalBx));
                ovalKSmooth = std::max(0.0001f, mp.smoothK * smoothstepF(0.f, 3.5f * dpi * barScale, mp.bulgeH) *
                                                std::lerp(1.f, 0.72f, endMerge));
            }
        }

        Params p{
            float(cv.w), float(cv.h), dpi, radiusPx,
            bx0, by0, bx1, by1,
            mp.expandL, mp.expandR, 0.f, mp.bulgeH,
            mp.bulgeX, mp.ovalAspect, mp.smoothK, mp.clickWave,
            o.refract * 0.01f, o.dispersion * 0.01f, o.rim * 0.01f, o.blur * 0.085f,
            o.tint * 0.01f, o.cool * 0.01f, darkTint ? 1.f : 0.f, (ready && view) ? 1.f : 0.f,
            cursorCanvasX, glowWeight, pillH, barScale,
            boxCx, boxCy, boxHx, boxHy,
            ovalBx, ovalCy, ovalRxL, ovalRxR,
            ovalRy, ovalSideSpan, ovalKSmooth, boxR
        };
        dc->UpdateSubresource(constants.Get(), 0, nullptr, &p, 0, 0);
        D3D11_VIEWPORT vp{0, 0, p.w, p.h, 0, 1};
        dc->RSSetViewports(1, &vp);
        dc->OMSetRenderTargets(1, target.GetAddressOf(), nullptr);
        dc->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        dc->VSSetShader(vertex.Get(), nullptr, 0);
        dc->PSSetShader(shader.Get(), nullptr, 0);
        dc->PSSetConstantBuffers(0, 1, constants.GetAddressOf());
        dc->PSSetSamplers(0, 1, sampler.GetAddressOf());
        dc->PSSetShaderResources(0, 1, view.GetAddressOf());
        dc->Draw(3, 0);
        dc->OMSetRenderTargets(0, nullptr, nullptr);
        ID3D11ShaderResourceView* blank = nullptr;
        dc->PSSetShaderResources(0, 1, &blank);
    }
    ID3D11Texture2D* result() const { return output.Get(); }
};

class SmartScreenCapture {
    HDC memDc{};
    HBITMAP dib{};
    HGDIOBJ old{};
    uint32_t* pixels{};
    std::unique_ptr<uint32_t[]> cropBuf;
    int cropCap = 0;
    int capX = 0, capY = 0, capW = 0, capH = 0;
    Canvas uploadedCv{};
    bool uploadedValid = false;
    uint64_t lastHash = 0;
    uint64_t capGen = 0;
    ULONGLONG lastCapture = 0;

    bool ensure(int w, int h) {
        if (pixels && capW == w && capH == h) return true;
        reset();
        HDC screen = GetDC(nullptr);
        if (!screen) return false;
        memDc = CreateCompatibleDC(screen);
        ReleaseDC(nullptr, screen);
        if (!memDc) return false;
        BITMAPINFO bmi{};
        bmi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
        void* bits = nullptr;
        dib = CreateDIBSection(memDc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!dib || !bits || !(old = SelectObject(memDc, dib))) { reset(); return false; }
        pixels = static_cast<uint32_t*>(bits);
        capW = w; capH = h;
        return true;
    }

    bool ensureCrop(int count) {
        if (cropBuf && cropCap >= count) return true;
        cropBuf.reset(new(std::nothrow) uint32_t[size_t(count)]);
        cropCap = cropBuf ? count : 0;
        return cropBuf != nullptr;
    }

public:
    bool hasLiveFrame = false;
    float avgLum = 64.f;

    ~SmartScreenCapture() { reset(); }
    void reset() {
        if (memDc && old) SelectObject(memDc, old);
        if (dib) DeleteObject(dib);
        if (memDc) DeleteDC(memDc);
        old = nullptr; dib = nullptr; memDc = nullptr; pixels = nullptr;
        cropBuf.reset(); cropCap = 0;
        capX = capY = capW = capH = 0;
        uploadedCv = {}; uploadedValid = false;
        lastHash = 0; hasLiveFrame = false; lastCapture = 0;
        capGen = 0;
    }

    void invalidate() {
        uploadedCv = {};
        uploadedValid = false;
        lastHash = 0;
        capGen = 0;
        hasLiveFrame = false;
        lastCapture = 0;
    }

    uint64_t generation() const { return capGen; }

    bool canServe(const Canvas& cv) const {
        return hasLiveFrame && pixels && cv.w >= 16 && cv.h >= 16 &&
               capY == cv.screenY && capH == cv.h &&
               cv.screenX >= capX && (cv.screenX + cv.w) <= (capX + capW);
    }

    bool hasUploadedCanvas(const Canvas& cv) const {
        return uploadedValid && uploadedCv == cv;
    }

    bool uploadCanvas(Lens& lens, ID3D11Device* dev, ID3D11DeviceContext* dc,
                      const Canvas& cv, bool force) {
        if (!canServe(cv)) return false;
        if (!force && uploadedValid && uploadedCv == cv) return false;
        const int count = cv.w * cv.h;
        if (!ensureCrop(count)) return false;
        const int offX = cv.screenX - capX;
        double lumSum = 0.0;
        int lumN = 0;
        for (int y = 0; y < cv.h; ++y) {
            const uint32_t* srcRow = pixels + size_t(y) * capW + offX;
            uint32_t* dstRow = cropBuf.get() + size_t(y) * cv.w;
            for (int x = 0; x < cv.w; ++x) {
                const uint32_t px = srcRow[x] | 0xFF000000u;
                dstRow[x] = px;
                if (((x + y) & 7) == 0) {
                    lumSum += 0.114 * (px & 0xFFu) + 0.587 * ((px >> 8) & 0xFFu) + 0.299 * ((px >> 16) & 0xFFu);
                    ++lumN;
                }
            }
        }
        if (lumN > 0) avgLum = float(lumSum / double(lumN));
        if (SUCCEEDED(lens.feed(dev, dc, cropBuf.get(), cv.w, cv.h))) {
            uploadedCv = cv;
            uploadedValid = true;
            return true;
        }
        return false;
    }

    bool copyCropInto(const Canvas& cv, uint32_t* dst) const {
        if (!dst || !canServe(cv)) return false;
        const int offX = cv.screenX - capX;
        for (int y = 0; y < cv.h; ++y) {
            const uint32_t* srcRow = pixels + size_t(y) * capW + offX;
            uint32_t* dstRow = dst + size_t(y) * cv.w;
            for (int x = 0; x < cv.w; ++x) dstRow[x] = srcRow[x] | 0xFF000000u;
        }
        return true;
    }

    bool captureIfDue(Lens& lens, ID3D11Device* dev, ID3D11DeviceContext* dc,
                      const Canvas& cv, HWND tray, bool force, DWORD intervalMs) {
        const ULONGLONG now = GetTickCount64();
        if (!force && lastCapture && (now - lastCapture) < intervalMs) return false;
        if (cv.w < 16 || cv.h < 16) return false;

        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        RECT monRc{0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
        if (HMONITOR hm = MonitorFromWindow(tray, MONITOR_DEFAULTTOPRIMARY)) {
            if (GetMonitorInfoW(hm, &mi)) monRc = mi.rcMonitor;
        }
        int stripX = monRc.left;
        int stripW = std::clamp(int(monRc.right - monRc.left), cv.w, maxWidth);
        if (cv.screenX < stripX || cv.screenX + cv.w > stripX + stripW) {
            stripX = cv.screenX;
            stripW = cv.w;
        }
        if (!ensure(stripW, cv.h)) return false;

        HDC screen = GetDC(nullptr);
        if (!screen) return false;
        BOOL ok = BitBlt(memDc, 0, 0, stripW, cv.h, screen, stripX, cv.screenY, SRCCOPY);
        ReleaseDC(nullptr, screen);
        if (!ok) return false;
        GdiFlush();
        capX = stripX;
        capY = cv.screenY;
        lastCapture = now;

        const int offX = cv.screenX - capX;
        uint64_t hash = 1469598103934665603ULL ^ (uint64_t(cv.w) << 32) ^ uint64_t(cv.h);
        for (int y = 0; y < cv.h; y += 2) {
            const uint32_t* row = pixels + size_t(y) * capW + offX;
            for (int x = 0; x < cv.w; x += 4) {
                const uint32_t px = row[x] | 0xFF000000u;
                hash = (hash ^ px) * 1099511628211ULL;
            }
        }
        hasLiveFrame = true;
        if (!force && uploadedValid && uploadedCv == cv && hash == lastHash) return false;
        lastHash = hash;
        ++capGen;
        return uploadCanvas(lens, dev, dc, cv, true);
    }
};

class LiveDuplicator {
    ComPtr<IDXGIOutputDuplication> dupl;
    HMONITOR boundMon{};
    RECT monRect{};
    ULONGLONG retryAfter = 0;

public:
    bool active = false;
    int idleTimeouts = 0;
    void reset() { dupl.Reset(); boundMon = nullptr; active = false; idleTimeouts = 0; }

    bool initForMonitor(ID3D11Device* dev, HMONITOR mon) {
        if (dupl && boundMon == mon) return true;
        reset();
        const ULONGLONG now = GetTickCount64();
        if (now < retryAfter) return false;
        retryAfter = now + 2000;

        ComPtr<IDXGIDevice> dxgiDev;
        ComPtr<IDXGIAdapter> adapter;
        if (FAILED(dev->QueryInterface(IID_PPV_ARGS(&dxgiDev))) ||
            FAILED(dxgiDev->GetAdapter(&adapter))) return false;

        for (UINT i = 0;; ++i) {
            ComPtr<IDXGIOutput> out;
            if (adapter->EnumOutputs(i, &out) == DXGI_ERROR_NOT_FOUND) break;
            DXGI_OUTPUT_DESC od{};
            if (SUCCEEDED(out->GetDesc(&od)) && od.Monitor == mon) {
                ComPtr<IDXGIOutput1> out1;
                if (SUCCEEDED(out.As(&out1)) && SUCCEEDED(out1->DuplicateOutput(dev, &dupl))) {
                    boundMon = mon;
                    monRect = od.DesktopCoordinates;
                    active = true;
                    idleTimeouts = 0;
                    retryAfter = 0;
                    return true;
                }
                break;
            }
        }
        return false;
    }

    bool grab(Lens& lens, ID3D11Device* dev, ID3D11DeviceContext* dc, const Canvas& cv, HMONITOR mon) {
        if (!initForMonitor(dev, mon)) return false;
        DXGI_OUTDUPL_FRAME_INFO info{};
        ComPtr<IDXGIResource> res;
        HRESULT hr = dupl->AcquireNextFrame(0, &info, &res);
        if (hr == DXGI_ERROR_WAIT_TIMEOUT) {
            if (idleTimeouts < 1000) ++idleTimeouts;
            return false;
        }
        if (FAILED(hr)) {
            if (hr == DXGI_ERROR_ACCESS_LOST) reset();
            return false;
        }
        idleTimeouts = 0;
        bool updated = false;
        ComPtr<ID3D11Texture2D> desktopTex;
        if (res && SUCCEEDED(res.As(&desktopTex))) {
            const int sx = cv.screenX - monRect.left;
            const int sy = cv.screenY - monRect.top;
            updated = SUCCEEDED(lens.feedFromGpu(dev, dc, desktopTex.Get(), sx, sy, cv.w, cv.h));
        }
        dupl->ReleaseFrame();
        return updated;
    }
};

struct EngineWindow {
    DWORD pid{};
    HWND wpeHwnd{};
    HWND captureHwnd{};
    RECT targetMon{};
    bool isWpe = false;

    static bool isWallpaperEngineProcess(DWORD targetPid) {
        if (!targetPid) return false;
        wchar_t exe[MAX_PATH]{};
        DWORD n = MAX_PATH;
        HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, targetPid);
        if (!proc) return false;
        BOOL ok = QueryFullProcessImageNameW(proc, 0, exe, &n);
        CloseHandle(proc);
        if (!ok || n >= MAX_PATH) return false;
        auto slash = wcsrchr(exe, L'\\');
        const wchar_t* name = slash ? slash + 1 : exe;
        return _wcsicmp(name, L"wallpaper64.exe") == 0 || _wcsicmp(name, L"wallpaper32.exe") == 0;
    }

    static bool isRunning() {
        return FindWindowW(L"WPETrayWindow", nullptr) != nullptr ||
               FindWindowW(L"WPEEventWindow", nullptr) != nullptr;
    }

    static BOOL CALLBACK child(HWND w, LPARAM arg) {
        auto* self = reinterpret_cast<EngineWindow*>(arg);
        if (!IsWindowVisible(w)) return TRUE;
        wchar_t cls[96]{};
        if (!GetClassNameW(w, cls, 96)) return TRUE;
        if (!wcscmp(cls, L"SHELLDLL_DefView") || !wcscmp(cls, L"SysListView32") ||
            !wcscmp(cls, L"SysHeader32") || !wcscmp(cls, L"ScrollBar") ||
            !wcscmp(cls, L"WorkerW") || !wcscmp(cls, L"Progman") ||
            !wcscmp(cls, L"Button")) return TRUE;
        DWORD wpid = 0;
        GetWindowThreadProcessId(w, &wpid);
        if (!wpid || wpid == GetCurrentProcessId()) return TRUE;
        const bool wpeClass = (wcsncmp(cls, L"WPE", 3) == 0);
        const bool wpeProc = wpeClass || isWallpaperEngineProcess(wpid);

        RECT r{};
        if (!GetWindowRect(w, &r)) return TRUE;
        const int rw = r.right - r.left;
        const int rh = r.bottom - r.top;
        const int mw = std::max(320, int(self->targetMon.right - self->targetMon.left));
        const int mh = std::max(240, int(self->targetMon.bottom - self->targetMon.top));
        if (rw < mw / 2 || rh < mh / 2) return TRUE;
        RECT inter{};
        if (!IntersectRect(&inter, &r, &self->targetMon)) return TRUE;
        if ((inter.right - inter.left) < mw / 2 || (inter.bottom - inter.top) < mh / 2) return TRUE;

        self->pid = wpid;
        self->wpeHwnd = w;
        self->isWpe = wpeProc;
        HWND par = GetParent(w);
        self->captureHwnd = (par && IsWindowVisible(par)) ? par : w;
        return FALSE;
    }
    static BOOL CALLBACK top(HWND w, LPARAM arg) {
        wchar_t cls[64]{};
        if (IsWindowVisible(w) && GetClassNameW(w, cls, 64) &&
            (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW")))
            EnumChildWindows(w, child, arg);
        return !reinterpret_cast<EngineWindow*>(arg)->pid;
    }
    bool find(const RECT& monRc) {
        pid = 0; wpeHwnd = nullptr; captureHwnd = nullptr; isWpe = false;
        targetMon = monRc;
        EnumWindows(top, reinterpret_cast<LPARAM>(this));
        return pid != 0;
    }
    HRESULT selected(wchar_t (&file)[MAX_PATH]) const {
        using namespace ABI::Windows::Data::Json;
        using Microsoft::WRL::Wrappers::HString;
        using Microsoft::WRL::Wrappers::HStringReference;
        wchar_t cfg[MAX_PATH]{}, user[260]{};
        DWORD n = MAX_PATH, len = 260;
        HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (!process) return E_ACCESSDENIED;
        BOOL ok = QueryFullProcessImageNameW(process, 0, cfg, &n);
        CloseHandle(process);
        if (!ok || n >= MAX_PATH || !GetUserNameW(user, &len)) return E_FAIL;
        auto slash = wcsrchr(cfg, L'\\');
        if (!slash || (_wcsicmp(slash + 1, L"wallpaper64.exe") && _wcsicmp(slash + 1, L"wallpaper32.exe"))) return E_FAIL;
        wcscpy(slash + 1, L"config.json");
        HANDLE in = CreateFileW(cfg, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (in == INVALID_HANDLE_VALUE) return E_FAIL;
        LARGE_INTEGER size{};
        bool sane = GetFileSizeEx(in, &size) && size.QuadPart >= 2 && size.QuadPart <= 8 * 1024 * 1024;
        std::unique_ptr<char[]> bytes(sane ? new(std::nothrow) char[size.LowPart] : nullptr);
        DWORD read = 0;
        ok = bytes && ReadFile(in, bytes.get(), size.LowPart, &read, nullptr) && read == size.LowPart;
        CloseHandle(in);
        if (!ok) return E_FAIL;
        std::unique_ptr<wchar_t[]> text(new(std::nothrow) wchar_t[read + 1]);
        if (!text) return E_OUTOFMEMORY;
        int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, bytes.get(), read, text.get(), read);
        if (count <= 0) return E_FAIL;
        text[count] = 0;
        int bom = text[0] == 0xfeff;
        HString json;
        CHECK_HR(json.Set(text.get() + bom, count - bom));
        ComPtr<IJsonValueStatics> parser;
        CHECK_HR(RoGetActivationFactory(HStringReference(L"Windows.Data.Json.JsonValue").Get(), IID_PPV_ARGS(&parser)));
        ComPtr<IJsonValue> root;
        CHECK_HR(parser->Parse(json.Get(), &root));
        ComPtr<IJsonObject> obj;
        CHECK_HR(root->GetObject(&obj));
        const wchar_t* keys[] = {user, L"general", L"wallpaperconfig", L"selectedwallpapers", L"Monitor0"};
        for (auto key : keys) {
            ComPtr<IJsonObject> child;
            CHECK_HR(obj->GetNamedObject(HStringReference(key, UINT32(wcslen(key))).Get(), &child));
            obj = child;
        }
        HString chosen;
        CHECK_HR(obj->GetNamedString(HStringReference(L"file").Get(), chosen.GetAddressOf()));
        UINT32 length = 0;
        auto src = WindowsGetStringRawBuffer(chosen.Get(), &length);
        if (length < 4 || length >= MAX_PATH || wcslen(src) != length) return E_FAIL;
        for (UINT32 i = 0; i < length; ++i) file[i] = src[i] == L'/' ? L'\\' : src[i];
        file[length] = 0;
        return S_OK;
    }
};

struct MediaScope {
    HRESULT hr = MFStartup(MF_VERSION, MFSTARTUP_LITE);
    ~MediaScope() { if (SUCCEEDED(hr)) MFShutdown(); }
};

HRESULT videoStill(const wchar_t* path, IWICImagingFactory* factory, IWICBitmapSource** source) {
    MediaScope scope;
    CHECK_HR(scope.hr);
    ComPtr<IMFAttributes> a;
    CHECK_HR(MFCreateAttributes(&a, 2));
    CHECK_HR(a->SetUINT32(MF_SOURCE_READER_ENABLE_VIDEO_PROCESSING, TRUE));
    CHECK_HR(a->SetUINT32(MF_READWRITE_DISABLE_CONVERTERS, FALSE));
    ComPtr<IMFSourceReader> reader;
    CHECK_HR(MFCreateSourceReaderFromURL(path, a.Get(), &reader));
    const DWORD video = MF_SOURCE_READER_FIRST_VIDEO_STREAM;
    CHECK_HR(reader->SetStreamSelection(MF_SOURCE_READER_ALL_STREAMS, FALSE));
    CHECK_HR(reader->SetStreamSelection(video, TRUE));
    ComPtr<IMFMediaType> type;
    CHECK_HR(reader->GetNativeMediaType(video, 0, &type));
    UINT32 w = 0, h = 0;
    CHECK_HR(MFGetAttributeSize(type.Get(), MF_MT_FRAME_SIZE, &w, &h));
    if (!w || !h || w > 8192 || h > 8192 || uint64_t(w) * h > 16777216) return E_BOUNDS;
    type.Reset();
    CHECK_HR(MFCreateMediaType(&type));
    CHECK_HR(type->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video));
    CHECK_HR(type->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_RGB32));
    CHECK_HR(reader->SetCurrentMediaType(video, nullptr, type.Get()));
    for (int i = 0; i < 8; ++i) {
        DWORD flags = 0;
        ComPtr<IMFSample> sample;
        CHECK_HR(reader->ReadSample(video, 0, nullptr, &flags, nullptr, &sample));
        if (flags & (MF_SOURCE_READERF_ERROR | MF_SOURCE_READERF_ENDOFSTREAM)) return E_FAIL;
        if (flags & MF_SOURCE_READERF_CURRENTMEDIATYPECHANGED) {
            ComPtr<IMFMediaType> updated;
            CHECK_HR(reader->GetCurrentMediaType(video, &updated));
            GUID format{};
            CHECK_HR(updated->GetGUID(MF_MT_SUBTYPE, &format));
            CHECK_HR(MFGetAttributeSize(updated.Get(), MF_MT_FRAME_SIZE, &w, &h));
            if (format != MFVideoFormat_RGB32 || !w || !h || w > 8192 || h > 8192 || uint64_t(w) * h > 16777216) return E_BOUNDS;
        }
        if (!sample) continue;
        ComPtr<IMFMediaBuffer> base;
        CHECK_HR(sample->ConvertToContiguousBuffer(&base));
        ComPtr<IMF2DBuffer> plane;
        base.As(&plane);
        BYTE* row = nullptr;
        LONG pitch = 0;
        if (plane) { CHECK_HR(plane->Lock2D(&row, &pitch)); }
        else {
            ComPtr<IMFMediaType> actual;
            CHECK_HR(reader->GetCurrentMediaType(video, &actual));
            UINT32 raw = 0;
            pitch = SUCCEEDED(actual->GetUINT32(MF_MT_DEFAULT_STRIDE, &raw)) ? LONG(raw) : -LONG(w * 4);
            const auto rowBytes = UINT64(std::abs(int64_t(pitch)));
            DWORD bytes = 0;
            CHECK_HR(base->Lock(&row, nullptr, &bytes));
            if (rowBytes * h > bytes || rowBytes < w * 4) { base->Unlock(); return E_BOUNDS; }
            if (pitch < 0) row += rowBytes * (h - 1);
        }
        HRESULT hr = E_FAIL;
        if (row && (pitch >= LONG(w * 4) || pitch <= -LONG(w * 4))) {
            ComPtr<IWICBitmap> bmp;
            hr = factory->CreateBitmap(w, h, GUID_WICPixelFormat32bppBGR, WICBitmapCacheOnLoad, &bmp);
            if (SUCCEEDED(hr)) {
                ComPtr<IWICBitmapLock> write;
                hr = bmp->Lock(nullptr, WICBitmapLockWrite, &write);
                UINT stride = 0, bytes = 0;
                BYTE* out = nullptr;
                if (SUCCEEDED(hr)) hr = write->GetStride(&stride);
                if (SUCCEEDED(hr)) hr = write->GetDataPointer(&bytes, &out);
                if (SUCCEEDED(hr) && (stride < w * 4 || uint64_t(stride) * (h - 1) + w * 4 > bytes)) hr = E_BOUNDS;
                if (SUCCEEDED(hr)) {
                    for (UINT y = 0; y < h; ++y) memcpy(out + size_t(stride) * y, row + ptrdiff_t(pitch) * y, w * 4);
                    write.Reset();
                    *source = bmp.Detach();
                }
            }
        }
        if (plane) plane->Unlock2D(); else base->Unlock();
        return hr;
    }
    return E_FAIL;
}

class LiveEngineSource {
    struct Buf {
        HDC dc{};
        HBITMAP dib{};
        HGDIOBJ old{};
        uint32_t* pixels{};
        int w = 0, h = 0;

        void free() {
            if (dc && old) SelectObject(dc, old);
            if (dib) DeleteObject(dib);
            if (dc) DeleteDC(dc);
            old = nullptr; dib = nullptr; dc = nullptr; pixels = nullptr;
            w = h = 0;
        }
        bool ensure(int wantW, int wantH) {
            if (pixels && w == wantW && h == wantH) return true;
            free();
            HDC screen = GetDC(nullptr);
            if (!screen) return false;
            dc = CreateCompatibleDC(screen);
            ReleaseDC(nullptr, screen);
            if (!dc) return false;
            BITMAPINFO bmi{};
            bmi.bmiHeader = {sizeof(BITMAPINFOHEADER), wantW, -wantH, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
            void* bits = nullptr;
            dib = CreateDIBSection(dc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
            if (!dib || !bits || !(old = SelectObject(dc, dib))) { free(); return false; }
            pixels = static_cast<uint32_t*>(bits);
            w = wantW; h = wantH;
            return true;
        }
    };

    static constexpr int kMaxRois = 8;
    struct Demand {
        bool active = false;
        bool allowStaticDesktop = false;
        RECT monRc{};
        RECT rois[kMaxRois]{};
        int roiCount = 0;
        DWORD minIntervalMs = 40;
        uint64_t roiSig = 0;
    };

    SRWLOCK frameLock = SRWLOCK_INIT;
    Buf bufs[2]{};
    int frontIdx = 0;
    int backIdx = 1;
    RECT frameRect{};
    int frameW = 0, frameH = 0;
    std::atomic<uint64_t> frameGen{0};
    std::atomic<bool> frameReady{false};
    std::atomic<bool> engineActive{false};

    SRWLOCK demandLock = SRWLOCK_INIT;
    Demand demand{};
    bool threadDemandActive = false;
    bool lastSetStaticDesktop = false;
    uint64_t lastSetSig = 0;
    RECT lastSetMon{};
    DWORD lastSetInterval = 40;
    ULONGLONG lastLazyScan = 0;

    HANDLE stopEvent{};
    HANDLE wakeEvent{};
    HANDLE thread{};

    void freeBuffersLocked() {
        bufs[0].free();
        bufs[1].free();
        frameW = frameH = 0;
        frameRect = {};
        frameReady.store(false, std::memory_order_release);
    }

    static bool captureHwndInto(HWND hwnd, Buf& b, RECT& outWr) {
        if (!hwnd || !IsWindow(hwnd)) return false;
        RECT wr{};
        if (!GetWindowRect(hwnd, &wr)) return false;
        const int ww = wr.right - wr.left;
        const int wh = wr.bottom - wr.top;
        if (ww < 64 || wh < 64 || ww > maxWidth || wh > 8192) return false;
        if (!b.ensure(ww, wh)) return false;

        const int stepY = std::max(1, wh / 32);
        const int stepX = std::max(1, ww / 32);
        for (int y = 0; y < wh; y += stepY) {
            uint32_t* row = b.pixels + size_t(y) * ww;
            for (int x = 0; x < ww; x += stepX) row[x] = 0;
        }
        if (!isWindowResponsive(hwnd)) return false;
        if (!PrintWindow(hwnd, b.dc, PW_RENDERFULLCONTENT)) return false;
        GdiFlush();

        bool anyInk = false;
        for (int y = 0; y < wh && !anyInk; y += stepY) {
            const uint32_t* row = b.pixels + size_t(y) * ww;
            for (int x = 0; x < ww; x += stepX) {
                if ((row[x] & 0x00FFFFFFu) != 0) { anyInk = true; break; }
            }
        }
        if (!anyInk) return false;
        outWr = wr;
        return true;
    }

    static uint64_t hashRois(const uint32_t* px, int ww, int wh, const RECT& wr,
                             const RECT (&rois)[kMaxRois], int roiCount) {
        uint64_t h = 14695981039346656037ULL ^ (uint64_t(ww) << 32) ^ uint64_t(wh);
        if (!px || ww <= 0 || wh <= 0) return h;
        for (int i = 0; i < roiCount; ++i) {
            const int x0 = std::clamp(int(rois[i].left - wr.left), 0, ww - 1);
            const int y0 = std::clamp(int(rois[i].top - wr.top), 0, wh - 1);
            const int x1 = std::clamp(int(rois[i].right - wr.left), x0, ww);
            const int y1 = std::clamp(int(rois[i].bottom - wr.top), y0, wh);
            if (x1 <= x0 || y1 <= y0) continue;
            const int sy = std::max(2, (y1 - y0) / 64);
            const int sx = std::max(4, (x1 - x0) / 128);
            for (int y = y0; y < y1; y += sy) {
                const uint32_t* row = px + size_t(y) * ww;
                for (int x = x0; x < x1; x += sx) {
                    h = (h ^ (row[x] & 0x00FFFFFFu)) * 1099511628211ULL;
                }
            }
        }
        return h;
    }

    static DWORD WINAPI threadProc(void* arg) {
        auto* self = static_cast<LiveEngineSource*>(arg);
        SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        const HANDLE events[2]{self->stopEvent, self->wakeEvent};

        EngineWindow eng{};
        RECT engMon{};
        HWND preferHwnd{};
        ULONGLONG lastScan = 0;
        ULONGLONG lastChangeAt = GetTickCount64();
        ULONGLONG prevPixelChangeAt = 0;
        float cadenceMs = 0.f;
        int sameStreak = 0;
        uint64_t lastHash = 0;
        uint64_t lastSig = 0;
        int failStreak = 0;

        for (;;) {
            if (WaitForSingleObject(self->stopEvent, 0) == WAIT_OBJECT_0) break;

            Demand d{};
            AcquireSRWLockShared(&self->demandLock);
            d = self->demand;
            ReleaseSRWLockShared(&self->demandLock);

            if (!d.active || d.roiCount <= 0) {
                const DWORD w = WaitForMultipleObjects(2, events, FALSE, INFINITE);
                if (w != WAIT_OBJECT_0 + 1) break;
                lastChangeAt = GetTickCount64();
                continue;
            }

            const ULONGLONG now = GetTickCount64();
            bool validEng = eng.pid && EqualRect(&engMon, &d.monRc) &&
                            eng.wpeHwnd && IsWindow(eng.wpeHwnd) && IsWindowVisible(eng.wpeHwnd) &&
                            eng.captureHwnd && IsWindow(eng.captureHwnd) && IsWindowVisible(eng.captureHwnd);
            if (!validEng) {
                eng = {};
                preferHwnd = nullptr;
                const bool wpeRun = EngineWindow::isRunning();
                const ULONGLONG scanGap = wpeRun ? 1500 : 5000;
                if (!lastScan || (now - lastScan) >= scanGap) {
                    lastScan = now;
                    if (eng.find(d.monRc)) {
                        engMon = d.monRc;
                        validEng = true;
                        lastChangeAt = now;
                        failStreak = 0;
                    }
                }
            }

            if (!validEng && !d.allowStaticDesktop) {
                const bool wasReady = self->frameReady.load(std::memory_order_acquire);
                self->engineActive.store(false, std::memory_order_release);
                if (wasReady || self->bufs[0].pixels || self->bufs[1].pixels) {
                    AcquireSRWLockExclusive(&self->frameLock);
                    self->freeBuffersLocked();
                    ReleaseSRWLockExclusive(&self->frameLock);
                    if (wasReady) wakeWorker();
                }
                lastHash = 0;
                const DWORD sleepMs = EngineWindow::isRunning() ? 1000 : 4000;
                const DWORD w = WaitForMultipleObjects(2, events, FALSE, sleepMs);
                if (w == WAIT_OBJECT_0) break;
                continue;
            }

            const bool staticFallback = !validEng;
            self->engineActive.store(!staticFallback, std::memory_order_release);
            const ULONGLONG t0 = GetTickCount64();
            Buf& dstBuf = self->bufs[self->backIdx];
            RECT wr{};
            bool ok = false;
            if (staticFallback) {
                HWND prog = FindWindowW(L"Progman", nullptr);
                if (prog && IsWindow(prog)) ok = captureHwndInto(prog, dstBuf, wr);
            } else {
                if (preferHwnd && IsWindow(preferHwnd)) {
                    ok = captureHwndInto(preferHwnd, dstBuf, wr);
                }
                if (!ok) {
                    ok = captureHwndInto(eng.captureHwnd, dstBuf, wr);
                    if (ok) {
                        preferHwnd = eng.captureHwnd;
                    } else if (eng.wpeHwnd && eng.wpeHwnd != eng.captureHwnd) {
                        ok = captureHwndInto(eng.wpeHwnd, dstBuf, wr);
                        if (ok) preferHwnd = eng.wpeHwnd;
                    }
                }
            }
            const ULONGLONG t1 = GetTickCount64();
            const ULONGLONG elapsed = t1 - t0;

            if (!ok) {
                ++failStreak;
                preferHwnd = nullptr;
                if (failStreak >= 4) eng = {};
                const DWORD waitMs = std::min<DWORD>(2000, 250u << std::min(failStreak, 3));
                const DWORD w = WaitForMultipleObjects(2, events, FALSE, waitMs);
                if (w == WAIT_OBJECT_0) break;
                continue;
            }
            failStreak = 0;

            const uint64_t roiHash = hashRois(dstBuf.pixels, dstBuf.w, dstBuf.h, wr, d.rois, d.roiCount);
            const bool sigChanged = (d.roiSig != lastSig);
            const bool pixelsChanged = !self->frameReady.load(std::memory_order_acquire) ||
                                       roiHash != lastHash || !EqualRect(&wr, &self->frameRect);

            if (pixelsChanged || sigChanged) {
                AcquireSRWLockExclusive(&self->frameLock);
                std::swap(self->frontIdx, self->backIdx);
                self->frameRect = wr;
                self->frameW = dstBuf.w;
                self->frameH = dstBuf.h;
                self->frameReady.store(true, std::memory_order_release);
                self->frameGen.fetch_add(1, std::memory_order_release);
                ReleaseSRWLockExclusive(&self->frameLock);
                lastHash = roiHash;
                lastSig = d.roiSig;
                if (pixelsChanged && !staticFallback) {
                    if (prevPixelChangeAt != 0 && t1 > prevPixelChangeAt) {
                        const ULONGLONG delta = t1 - prevPixelChangeAt;
                        if (delta >= 28 && delta <= 600) {
                            const float df = float(delta);
                            if (cadenceMs <= 0.f) cadenceMs = df;
                            else if (df < cadenceMs) cadenceMs = cadenceMs * 0.35f + df * 0.65f;
                            else cadenceMs = cadenceMs * 0.65f + df * 0.35f;
                            cadenceMs = std::clamp(cadenceMs, 33.f, 250.f);
                        }
                    }
                    prevPixelChangeAt = t1;
                    sameStreak = 0;
                }
                if (pixelsChanged) lastChangeAt = t1;
                wakeWorker();
            } else if (!staticFallback) {
                if (sameStreak < 1000) ++sameStreak;
            }

            const ULONGLONG idleMs = (t1 >= lastChangeAt) ? (t1 - lastChangeAt) : 0;
            const DWORD baseLive = std::max<DWORD>(d.minIntervalMs, 33u);
            DWORD periodMs = staticFallback ? 1200u : baseLive;
            if (!staticFallback) {
                if (pixelsChanged && cadenceMs >= 45.f) {
                    periodMs = DWORD(std::clamp(cadenceMs - 12.f, float(baseLive), 240.f));
                } else if (idleMs >= 8000) {
                    periodMs = 650;
                    cadenceMs = 0.f;
                } else if (idleMs >= 4000) {
                    periodMs = 380;
                    cadenceMs = 0.f;
                } else if (idleMs >= 1500 || sameStreak >= 4) {
                    periodMs = 200;
                } else if (sameStreak >= 3) {
                    periodMs = 130;
                } else if (sameStreak >= 2) {
                    periodMs = (cadenceMs >= 45.f)
                        ? DWORD(std::clamp(cadenceMs * 0.55f, 60.f, 110.f))
                        : 95u;
                } else if (sameStreak == 1) {
                    periodMs = (cadenceMs >= 45.f)
                        ? DWORD(std::clamp(cadenceMs * 0.45f, float(baseLive), 85.f))
                        : 55u;
                }
            }

            const DWORD minYield = (!staticFallback && sameStreak == 0) ? 8u : 16u;
            const DWORD sleepMs = (elapsed + minYield < periodMs) ? DWORD(periodMs - elapsed) : minYield;
            const DWORD w = WaitForMultipleObjects(2, events, FALSE, sleepMs);
            if (w == WAIT_OBJECT_0) break;
            if (w == WAIT_OBJECT_0 + 1) {
                if (!self->frameReady.load(std::memory_order_acquire)) {
                    sameStreak = 0;
                    lastChangeAt = GetTickCount64();
                } else if (sameStreak > 1) {
                    sameStreak = 1;
                    lastChangeAt = GetTickCount64();
                }
            }
        }

        AcquireSRWLockExclusive(&self->frameLock);
        self->freeBuffersLocked();
        ReleaseSRWLockExclusive(&self->frameLock);
        self->engineActive.store(false, std::memory_order_release);
        return 0;
    }

    void ensureStarted() {
        if (thread) return;
        stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (stopEvent && wakeEvent) {
            thread = CreateThread(nullptr, 0, threadProc, this, 0, nullptr);
        }
        if (!thread) {
            if (wakeEvent) { CloseHandle(wakeEvent); wakeEvent = nullptr; }
            if (stopEvent) { CloseHandle(stopEvent); stopEvent = nullptr; }
        }
    }

public:
    ~LiveEngineSource() { stop(); }

    void stop() {
        if (stopEvent) SetEvent(stopEvent);
        if (thread) {
            WaitForSingleObject(thread, INFINITE);
            CloseHandle(thread);
            thread = nullptr;
        }
        if (wakeEvent) { CloseHandle(wakeEvent); wakeEvent = nullptr; }
        if (stopEvent) { CloseHandle(stopEvent); stopEvent = nullptr; }
        AcquireSRWLockExclusive(&frameLock);
        freeBuffersLocked();
        ReleaseSRWLockExclusive(&frameLock);
        engineActive.store(false, std::memory_order_release);
        frameGen.store(0, std::memory_order_release);
        threadDemandActive = false;
        lastSetStaticDesktop = false;
        lastSetSig = 0;
        lastSetMon = {};
        lastLazyScan = 0;
    }

    uint64_t generation() const { return frameGen.load(std::memory_order_acquire); }
    bool hasFrame() const { return frameReady.load(std::memory_order_acquire) && generation() > 0; }
    bool isEngineActive() const { return engineActive.load(std::memory_order_acquire); }

    void setDemand(const RECT& monRc, const RECT* rois, int roiCount, DWORD minIntervalMs,
                   bool allowStaticDesktop = false) {
        const int n = std::clamp(roiCount, 0, kMaxRois);
        const bool active = n > 0 && (monRc.right > monRc.left) && (monRc.bottom > monRc.top);
        uint64_t sig = 14695981039346656037ULL;
        for (int i = 0; i < n; ++i) {
            const uint64_t v = (uint64_t(uint16_t(rois[i].left)) << 48) |
                               (uint64_t(uint16_t(rois[i].top)) << 32) |
                               (uint64_t(uint16_t(rois[i].right)) << 16) |
                               uint64_t(uint16_t(rois[i].bottom));
            sig = (sig ^ v) * 1099511628211ULL;
        }
        const DWORD clampedMs = std::clamp<DWORD>(minIntervalMs, 18, 66);

        if (!thread && active) {
            const ULONGLONG now = GetTickCount64();
            bool shouldStart = allowStaticDesktop || EngineWindow::isRunning();
            if (!shouldStart && (!lastLazyScan || (now - lastLazyScan) >= 5000)) {
                lastLazyScan = now;
                EngineWindow probe{};
                shouldStart = probe.find(monRc);
            }
            if (!shouldStart) return;
            ensureStarted();
        }
        if (!thread) return;

        const bool becameActive = active && !threadDemandActive;
        const bool changed = (active != threadDemandActive) ||
                             (active && (sig != lastSetSig || !EqualRect(&monRc, &lastSetMon) ||
                                         clampedMs != lastSetInterval ||
                                         allowStaticDesktop != lastSetStaticDesktop));
        if (!changed) return;

        AcquireSRWLockExclusive(&demandLock);
        demand.active = active;
        demand.allowStaticDesktop = allowStaticDesktop;
        demand.monRc = monRc;
        demand.roiCount = n;
        for (int i = 0; i < n; ++i) demand.rois[i] = rois[i];
        demand.minIntervalMs = clampedMs;
        demand.roiSig = sig;
        ReleaseSRWLockExclusive(&demandLock);

        threadDemandActive = active;
        lastSetStaticDesktop = allowStaticDesktop;
        lastSetSig = sig;
        lastSetMon = monRc;
        lastSetInterval = clampedMs;

        if ((becameActive || (active && sig != 0)) && wakeEvent) {
            SetEvent(wakeEvent);
        }
    }

    bool cropInto(int sx, int sy, int cw, int ch, std::unique_ptr<uint32_t[]>& dst, int& dstCap,
                  float& avgLum, bool smoothLum) {
        if (cw < 1 || ch < 1 || !hasFrame()) return false;
        const int need = cw * ch;
        if (!dst || dstCap < need) {
            dst.reset(new(std::nothrow) uint32_t[size_t(need)]);
            dstCap = dst ? need : 0;
            if (!dst) return false;
        }
        AcquireSRWLockShared(&frameLock);
        const Buf& src = bufs[frontIdx];
        if (!frameReady.load(std::memory_order_acquire) || !src.pixels || src.w <= 0 || src.h <= 0) {
            ReleaseSRWLockShared(&frameLock);
            return false;
        }
        const int ox = sx - int(frameRect.left);
        const int oy = sy - int(frameRect.top);
        const int sw = src.w;
        const int sh = src.h;
        double lumSum = 0.0;
        int lumN = 0;
        for (int y = 0; y < ch; ++y) {
            const int fy = std::clamp(oy + y, 0, sh - 1);
            const uint32_t* sRow = src.pixels + size_t(fy) * sw;
            uint32_t* dRow = dst.get() + size_t(y) * cw;
            for (int x = 0; x < cw; ++x) {
                const int fx = std::clamp(ox + x, 0, sw - 1);
                const uint32_t px = sRow[fx] | 0xFF000000u;
                dRow[x] = px;
                if (((x + y) & 7) == 0) {
                    lumSum += 0.114 * (px & 0xFFu) + 0.587 * ((px >> 8) & 0xFFu) + 0.299 * ((px >> 16) & 0xFFu);
                    ++lumN;
                }
            }
        }
        ReleaseSRWLockShared(&frameLock);
        if (lumN > 0) {
            const float measured = float(lumSum / double(lumN));
            avgLum = smoothLum ? (avgLum * 0.80f + measured * 0.20f) : measured;
        }
        return true;
    }

    bool compositeOwnerInto(int sx, int sy, int cw, int ch, const BYTE* ownerMap, uint32_t* dst) {
        if (!dst || !ownerMap || cw < 1 || ch < 1 || !hasFrame()) return false;
        AcquireSRWLockShared(&frameLock);
        const Buf& src = bufs[frontIdx];
        if (!frameReady.load(std::memory_order_acquire) || !src.pixels || src.w <= 0 || src.h <= 0) {
            ReleaseSRWLockShared(&frameLock);
            return false;
        }
        const int ox = sx - int(frameRect.left);
        const int oy = sy - int(frameRect.top);
        const int sw = src.w;
        const int sh = src.h;
        for (int y = 0; y < ch; ++y) {
            const int fy = std::clamp(oy + y, 0, sh - 1);
            const uint32_t* sRow = src.pixels + size_t(fy) * sw;
            const BYTE* mRow = ownerMap + size_t(y) * cw;
            uint32_t* dRow = dst + size_t(y) * cw;
            for (int x = 0; x < cw; ++x) {
                if (mRow[x] == 0) {
                    const int fx = std::clamp(ox + x, 0, sw - 1);
                    dRow[x] = sRow[fx] | 0xFF000000u;
                }
            }
        }
        ReleaseSRWLockShared(&frameLock);
        return true;
    }
};

constexpr int kMaxSceneOccluders = 48;

struct SceneOcc {
    HWND hwnd{};
    RECT extRect{};
    int cornerR = 0;
    bool liveApp = false;
    bool visibleInRoi = false;
    bool translucent = false;
};

bool isOpaquePrintableWindow(HWND w) {
    if (!w || !IsWindow(w) || !IsWindowVisible(w) || IsIconic(w)) return false;
    const LONG_PTR ex = GetWindowLongPtrW(w, GWL_EXSTYLE);
    if (ex & WS_EX_TRANSPARENT) return false;
    if (ex & WS_EX_LAYERED) {
        BYTE a = 255;
        DWORD fl = 0;
        if (!GetLayeredWindowAttributes(w, nullptr, &a, &fl)) return false;
        if (fl & LWA_COLORKEY) return false;
    }
    return true;
}

BYTE readWindowLwaAlpha(HWND w) {
    if (!w) return 255;
    const LONG_PTR ex = GetWindowLongPtrW(w, GWL_EXSTYLE);
    if (ex & WS_EX_LAYERED) {
        BYTE a = 255;
        DWORD fl = 0;
        if (GetLayeredWindowAttributes(w, nullptr, &a, &fl) && (fl & LWA_ALPHA)) return a;
    }
    return 255;
}

using GetWindowCompositionAttribute_t = BOOL(WINAPI*)(HWND, WinCompAttrData*);

GetWindowCompositionAttribute_t getWindowCompositionAttributeFn() {
    static const auto fn = []() -> GetWindowCompositionAttribute_t {
        if (HMODULE u = GetModuleHandleW(L"user32.dll")) {
            return reinterpret_cast<GetWindowCompositionAttribute_t>(GetProcAddress(u, "GetWindowCompositionAttribute"));
        }
        return nullptr;
    }();
    return fn;
}

bool tryReadWindowAccent(HWND w, AccentPolicy& out) {
    if (!w) return false;
    auto fn = getWindowCompositionAttributeFn();
    if (!fn) return false;
    AccentPolicy ap{};
    WinCompAttrData d{19, &ap, sizeof(ap)};
    if (!fn(w, &d)) return false;
    out = ap;
    return true;
}

bool isSystemLightTheme() {
    DWORD val = 0;
    DWORD cb = sizeof(val);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &val, &cb) == ERROR_SUCCESS) {
        return val != 0;
    }
    return false;
}

int windowBackdropBlurRadius(HWND w) {
    if (!w) return 4;
    const float dpi = std::clamp(GetDpiForWindow(w) / 96.f, 1.f, 4.f);
    DWORD bd = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_SYSTEMBACKDROP_TYPE, &bd, sizeof(bd)))) {
        if (bd == 2 || bd == 4) return std::clamp(int(std::round(14.f * dpi)), 6, 24);
        if (bd == 3) return std::clamp(int(std::round(8.f * dpi)), 4, 16);
    }
    AccentPolicy ap{};
    if (tryReadWindowAccent(w, ap) && (ap.accentState == 3 || ap.accentState == 4)) {
        return std::clamp(int(std::round(8.f * dpi)), 4, 16);
    }
    return std::clamp(int(std::round(4.f * dpi)), 2, 8);
}

bool hasExplicitDwmBackdrop(HWND w) {
    if (!w) return false;
    DWORD bd = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_SYSTEMBACKDROP_TYPE, &bd, sizeof(bd))) &&
        (bd == 2 || bd == 3 || bd == 4)) {
        return true;
    }
    AccentPolicy ap{};
    if (tryReadWindowAccent(w, ap) && (ap.accentState == 3 || ap.accentState == 4)) {
        return true;
    }
    return false;
}

int windowCornerRadius(HWND w) {
    if (!w || IsZoomed(w)) return 0;
    DWORD cp = 0;
    DwmGetWindowAttribute(w, DWMWA_WINDOW_CORNER_PREFERENCE, &cp, sizeof(cp));
    if (cp == 1) return 0;
    const float dpi = std::clamp(GetDpiForWindow(w) / 96.f, 1.f, 4.f);
    return int(std::round((cp == 3 ? 4.f : 8.f) * dpi));
}

inline bool insideRoundedBox(int x, int y, int wx0, int wy0, int wx1, int wy1, int cr) {
    if (cr <= 1) return true;
    const bool topC = (y < wy0 + cr);
    const bool botC = (y >= wy1 - cr);
    if (!topC && !botC) return true;
    if (x < wx0 + cr) {
        const int dx = wx0 + cr - 1 - x;
        const int dy = topC ? (wy0 + cr - 1 - y) : (y - (wy1 - cr));
        return dx * dx + dy * dy <= cr * cr;
    }
    if (x >= wx1 - cr) {
        const int dx = x - (wx1 - cr);
        const int dy = topC ? (wy0 + cr - 1 - y) : (y - (wy1 - cr));
        return dx * dx + dy * dy <= cr * cr;
    }
    return true;
}

void blurRgbRegion(const uint32_t* src, int stride, int srcW, int srcH,
                   int x0, int y0, int x1, int y1, int rad,
                   std::unique_ptr<uint32_t[]>& bufA, int& capA,
                   std::unique_ptr<uint32_t[]>& bufB, int& capB,
                   int& outPadX0, int& outPadY0, int& outW) {
    const int pad = std::clamp(rad * 2, 1, 32);
    const int px0 = std::clamp(x0 - pad, 0, srcW);
    const int py0 = std::clamp(y0 - pad, 0, srcH);
    const int px1 = std::clamp(x1 + pad, px0, srcW);
    const int py1 = std::clamp(y1 + pad, py0, srcH);
    const int bw = px1 - px0;
    const int bh = py1 - py0;
    outPadX0 = px0;
    outPadY0 = py0;
    outW = bw;
    if (bw < 2 || bh < 2 || rad <= 0) return;

    const int need = bw * bh;
    if (!bufA || capA < need) {
        bufA.reset(new(std::nothrow) uint32_t[size_t(need)]);
        capA = bufA ? need : 0;
    }
    if (!bufB || capB < need) {
        bufB.reset(new(std::nothrow) uint32_t[size_t(need)]);
        capB = bufB ? need : 0;
    }
    if (!bufA || !bufB) { outW = 0; return; }

    for (int y = 0; y < bh; ++y) {
        memcpy(bufA.get() + size_t(y) * bw, src + size_t(py0 + y) * stride + px0, size_t(bw) * sizeof(uint32_t));
    }

    const int diam = rad * 2 + 1;
    const int passes = (rad <= 5) ? 1 : 2;
    for (int pass = 0; pass < passes; ++pass) {
        for (int y = 0; y < bh; ++y) {
            const uint32_t* sRow = bufA.get() + size_t(y) * bw;
            uint32_t* dRow = bufB.get() + size_t(y) * bw;
            int sb = 0, sg = 0, sr = 0;
            for (int k = -rad; k <= rad; ++k) {
                const uint32_t p = sRow[std::clamp(k, 0, bw - 1)];
                sb += int(p & 255u);
                sg += int((p >> 8) & 255u);
                sr += int((p >> 16) & 255u);
            }
            for (int x = 0; x < bw; ++x) {
                dRow[x] = uint32_t(sb / diam) | (uint32_t(sg / diam) << 8) | (uint32_t(sr / diam) << 16) | 0xFF000000u;
                const uint32_t pOut = sRow[std::clamp(x - rad, 0, bw - 1)];
                const uint32_t pIn  = sRow[std::clamp(x + rad + 1, 0, bw - 1)];
                sb += int(pIn & 255u) - int(pOut & 255u);
                sg += int((pIn >> 8) & 255u) - int((pOut >> 8) & 255u);
                sr += int((pIn >> 16) & 255u) - int((pOut >> 16) & 255u);
            }
        }
        for (int x = 0; x < bw; ++x) {
            int sb = 0, sg = 0, sr = 0;
            for (int k = -rad; k <= rad; ++k) {
                const uint32_t p = bufB[size_t(std::clamp(k, 0, bh - 1)) * bw + x];
                sb += int(p & 255u);
                sg += int((p >> 8) & 255u);
                sr += int((p >> 16) & 255u);
            }
            for (int y = 0; y < bh; ++y) {
                bufA[size_t(y) * bw + x] = uint32_t(sb / diam) | (uint32_t(sg / diam) << 8) | (uint32_t(sr / diam) << 16) | 0xFF000000u;
                const uint32_t pOut = bufB[size_t(std::clamp(y - rad, 0, bh - 1)) * bw + x];
                const uint32_t pIn  = bufB[size_t(std::clamp(y + rad + 1, 0, bh - 1)) * bw + x];
                sb += int(pIn & 255u) - int(pOut & 255u);
                sg += int((pIn >> 8) & 255u) - int((pOut >> 8) & 255u);
                sr += int((pIn >> 16) & 255u) - int((pOut >> 16) & 255u);
            }
        }
    }
}

bool buildOwnerMap(std::unique_ptr<BYTE[]>& ownerBuf, int& ownerW, int& ownerH,
                   RECT& ownerRect, uint64_t& ownerOccHash,
                   const RECT& inRect, int w, int h, uint64_t occHash,
                   SceneOcc (&occs)[kMaxSceneOccluders], int occCount,
                   bool& hasDesktopGap, bool& hasLiveApp, bool& hasStaticOcc,
                   bool& hasTranslucentApp) {
    if (ownerBuf && ownerW == w && ownerH == h &&
        EqualRect(&ownerRect, &inRect) && ownerOccHash == occHash) {
        return false;
    }
    const size_t n = size_t(w) * h;
    if (!ownerBuf || ownerW * ownerH < int(n)) {
        ownerBuf.reset(new(std::nothrow) BYTE[n]);
    }
    if (!ownerBuf) {
        ownerW = ownerH = 0;
        hasDesktopGap = true;
        hasLiveApp = false;
        hasStaticOcc = false;
        hasTranslucentApp = false;
        return false;
    }
    BYTE* map = ownerBuf.get();
    memset(map, 0, n);
    const int capped = std::min(occCount, kMaxSceneOccluders);

    bool transAbove[kMaxSceneOccluders]{};
    bool seenTrans = false;
    for (int i = 0; i < capped; ++i) {
        transAbove[i] = seenTrans;
        if (occs[i].liveApp && occs[i].translucent) seenTrans = true;
    }

    for (int i = capped - 1; i >= 0; --i) {
        if (occs[i].liveApp && occs[i].translucent) continue;
        if (!occs[i].liveApp && transAbove[i]) continue;
        const RECT& o = occs[i].extRect;
        const int x0 = std::clamp(int(o.left - inRect.left), 0, w);
        const int y0 = std::clamp(int(o.top - inRect.top), 0, h);
        const int x1 = std::clamp(int(o.right - inRect.left), x0, w);
        const int y1 = std::clamp(int(o.bottom - inRect.top), y0, h);
        if (x1 <= x0 || y1 <= y0) continue;
        const BYTE id = BYTE(i + 1);
        const int cr = occs[i].cornerR;
        if (cr <= 1) {
            const size_t span = size_t(x1 - x0);
            for (int y = y0; y < y1; ++y) memset(map + size_t(y) * w + x0, id, span);
        } else {
            const int wx0 = int(o.left - inRect.left);
            const int wy0 = int(o.top - inRect.top);
            const int wx1 = int(o.right - inRect.left);
            const int wy1 = int(o.bottom - inRect.top);
            for (int y = y0; y < y1; ++y) {
                BYTE* row = map + size_t(y) * w;
                if (y >= wy0 + cr && y < wy1 - cr) {
                    memset(row + x0, id, size_t(x1 - x0));
                    continue;
                }
                for (int x = x0; x < x1; ++x) {
                    if (insideRoundedBox(x, y, wx0, wy0, wx1, wy1, cr)) row[x] = id;
                }
            }
        }
    }

    int counts[kMaxSceneOccluders + 1]{};
    for (int y = 0; y < h; y += 2) {
        const BYTE* row = map + size_t(y) * w;
        for (int x = 0; x < w; x += 2) {
            const BYTE v = row[x];
            if (v <= capped) ++counts[v];
        }
    }
    hasDesktopGap = (counts[0] >= 4);
    hasLiveApp = false;
    hasStaticOcc = false;
    hasTranslucentApp = false;
    for (int i = 0; i < capped; ++i) {
        bool vis = false;
        if (occs[i].liveApp && occs[i].translucent) {
            const RECT& o = occs[i].extRect;
            const int x0 = std::clamp(int(o.left - inRect.left), 0, w);
            const int y0 = std::clamp(int(o.top - inRect.top), 0, h);
            const int x1 = std::clamp(int(o.right - inRect.left), x0, w);
            const int y1 = std::clamp(int(o.bottom - inRect.top), y0, h);
            int unoccluded = 0;
            const BYTE myId = BYTE(i + 1);
            for (int y = y0; y < y1 && unoccluded < 4; y += 2) {
                const BYTE* row = map + size_t(y) * w;
                for (int x = x0; x < x1; x += 2) {
                    if (row[x] == 0 || row[x] > myId) {
                        if (++unoccluded >= 4) break;
                    }
                }
            }
            vis = (unoccluded >= 4);
        } else {
            vis = (counts[i + 1] >= 4);
        }
        occs[i].visibleInRoi = vis;
        if (vis) {
            if (occs[i].liveApp) {
                hasLiveApp = true;
                if (occs[i].translucent) hasTranslucentApp = true;
            } else {
                hasStaticOcc = true;
            }
        }
    }
    ownerW = w;
    ownerH = h;
    ownerRect = inRect;
    ownerOccHash = occHash;
    return true;
}

class LiveWindowSource {
public:
    static constexpr int kMaxApps = 4;
    struct AppReq {
        HWND hwnd{};
        RECT roi{};
    };
    struct DeltaBase {
        std::unique_ptr<uint32_t[]> basePw;
        int w = 0, h = 0;
        uint64_t occHash = 0;
        uint64_t capGen = 0;
        uint64_t transMask = 0;
        bool valid = false;
        void reset() {
            basePw.reset();
            w = h = 0;
            occHash = 0;
            capGen = 0;
            transMask = 0;
            valid = false;
        }
    };

private:
    struct Buf {
        HDC dc{};
        HBITMAP dib{};
        HGDIOBJ old{};
        uint32_t* pixels{};
        int w = 0, h = 0;

        void free() {
            if (dc && old) SelectObject(dc, old);
            if (dib) DeleteObject(dib);
            if (dc) DeleteDC(dc);
            old = nullptr; dib = nullptr; dc = nullptr; pixels = nullptr;
            w = h = 0;
        }
        bool ensure(int wantW, int wantH) {
            if (pixels && w == wantW && h == wantH) return true;
            free();
            HDC screen = GetDC(nullptr);
            if (!screen) return false;
            dc = CreateCompatibleDC(screen);
            ReleaseDC(nullptr, screen);
            if (!dc) return false;
            BITMAPINFO bmi{};
            bmi.bmiHeader = {sizeof(BITMAPINFOHEADER), wantW, -wantH, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
            void* bits = nullptr;
            dib = CreateDIBSection(dc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
            if (!dib || !bits || !(old = SelectObject(dc, dib))) { free(); return false; }
            pixels = static_cast<uint32_t*>(bits);
            w = wantW; h = wantH;
            return true;
        }
    };

    struct Slot {
        HWND hwnd{};
        Buf bufs[2]{};
        int frontIdx = 0;
        int backIdx = 1;
        RECT winRect{};
        RECT extRect{};
        uint64_t lastHash = 0;
        uint64_t gen = 0;
        bool ready = false;
        int blurRad = 0;
        BYTE lwaAlpha = 255;
        void clear() {
            bufs[0].free();
            bufs[1].free();
            hwnd = nullptr;
            winRect = {};
            extRect = {};
            lastHash = 0;
            gen = 0;
            ready = false;
            blurRad = 0;
            lwaAlpha = 255;
        }
    };

    struct Demand {
        AppReq apps[kMaxApps]{};
        int appCount = 0;
        DWORD minIntervalMs = 33;
        bool hasMenu = false;
        bool dockEngaged = false;
        uint64_t sig = 0;
    };

    mutable SRWLOCK frameLock = SRWLOCK_INIT;
    Slot slots[kMaxApps]{};
    mutable std::unique_ptr<uint32_t[]> blurTmpA;
    mutable std::unique_ptr<uint32_t[]> blurTmpB;
    mutable int blurCapA = 0;
    mutable int blurCapB = 0;

    SRWLOCK demandLock = SRWLOCK_INIT;
    Demand demand{};
    bool threadDemandActive = false;
    uint64_t lastSetSig = 0;
    DWORD lastSetInterval = 33;
    bool lastSetHasMenu = false;
    bool lastSetDockEngaged = false;

    HANDLE stopEvent{};
    HANDLE wakeEvent{};
    HANDLE thread{};

    void freeAllLocked() {
        for (auto& s : slots) s.clear();
    }

    static bool captureAppPrintWindow(HWND hwnd, Buf& b, RECT& outWr, RECT& outExt) {
        if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd)) return false;
        RECT wr{}, ext{};
        if (!GetWindowRect(hwnd, &wr)) return false;
        if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &ext, sizeof(ext)))) ext = wr;
        const int ww = wr.right - wr.left;
        const int wh = wr.bottom - wr.top;
        if (ww < 32 || wh < 32 || ww > maxWidth || wh > 8192) return false;
        if (!b.ensure(ww, wh)) return false;

        const int ix0 = std::clamp(int(ext.left - wr.left) + 2, 0, ww - 1);
        const int iy0 = std::clamp(int(ext.top - wr.top) + 2, 0, wh - 1);
        const int ix1 = std::clamp(int(ext.right - wr.left) - 2, ix0 + 1, ww);
        const int iy1 = std::clamp(int(ext.bottom - wr.top) - 2, iy0 + 1, wh);
        const int stepY = std::max(1, (iy1 - iy0) / 24);
        const int stepX = std::max(1, (ix1 - ix0) / 24);
        for (int y = iy0; y < iy1; y += stepY) {
            uint32_t* row = b.pixels + size_t(y) * ww;
            for (int x = ix0; x < ix1; x += stepX) row[x] = 0;
        }
        if (!isWindowResponsive(hwnd)) return false;
        if (!PrintWindow(hwnd, b.dc, PW_RENDERFULLCONTENT)) return false;
        GdiFlush();

        bool anyInk = false;
        for (int y = iy0; y < iy1 && !anyInk; y += stepY) {
            const uint32_t* row = b.pixels + size_t(y) * ww;
            for (int x = ix0; x < ix1; x += stepX) {
                if ((row[x] & 0x00FFFFFFu) != 0) { anyInk = true; break; }
            }
        }
        if (!anyInk) return false;
        outWr = wr;
        outExt = ext;
        return true;
    }

    static uint64_t hashAppRoi(const uint32_t* px, int ww, int wh, int originX, int originY, const RECT& roi) {
        uint64_t h = 14695981039346656037ULL ^ (uint64_t(ww) << 32) ^ uint64_t(wh);
        if (!px || ww <= 0 || wh <= 0) return h;
        const int x0 = std::clamp(int(roi.left) - originX, 0, ww - 1);
        const int y0 = std::clamp(int(roi.top) - originY, 0, wh - 1);
        const int x1 = std::clamp(int(roi.right) - originX, x0, ww);
        const int y1 = std::clamp(int(roi.bottom) - originY, y0, wh);
        if (x1 <= x0 || y1 <= y0) return h;
        const int sy = std::max(2, (y1 - y0) / 64);
        const int sx = std::max(4, (x1 - x0) / 128);
        for (int y = y0; y < y1; y += sy) {
            const uint32_t* row = px + size_t(y) * ww;
            for (int x = x0; x < x1; x += sx) {
                h = (h ^ row[x]) * 1099511628211ULL;
            }
        }
        return h;
    }

    static DWORD WINAPI threadProc(void* arg) {
        auto* self = static_cast<LiveWindowSource*>(arg);
        SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        const HANDLE events[2]{self->stopEvent, self->wakeEvent};

        ULONGLONG lastChangeAt = GetTickCount64();
        uint64_t lastSig = 0;
        int sameStreak = 0;

        for (;;) {
            if (WaitForSingleObject(self->stopEvent, 0) == WAIT_OBJECT_0) break;

            Demand d{};
            AcquireSRWLockShared(&self->demandLock);
            d = self->demand;
            ReleaseSRWLockShared(&self->demandLock);

            if (d.appCount <= 0) {
                AcquireSRWLockExclusive(&self->frameLock);
                self->freeAllLocked();
                ReleaseSRWLockExclusive(&self->frameLock);
                lastSig = 0;
                sameStreak = 0;
                const DWORD w = WaitForMultipleObjects(2, events, FALSE, INFINITE);
                if (w != WAIT_OBJECT_0 + 1) break;
                lastChangeAt = GetTickCount64();
                continue;
            }

            AcquireSRWLockExclusive(&self->frameLock);
            for (int s = 0; s < kMaxApps; ++s) {
                if (!self->slots[s].hwnd) continue;
                bool wanted = false;
                for (int a = 0; a < d.appCount; ++a) {
                    if (d.apps[a].hwnd == self->slots[s].hwnd) { wanted = true; break; }
                }
                if (!wanted) self->slots[s].clear();
            }
            int slotMap[kMaxApps]{-1, -1, -1, -1};
            for (int a = 0; a < d.appCount; ++a) {
                int idx = -1;
                for (int s = 0; s < kMaxApps; ++s) {
                    if (self->slots[s].hwnd == d.apps[a].hwnd) { idx = s; break; }
                }
                if (idx < 0) {
                    for (int s = 0; s < kMaxApps; ++s) {
                        if (!self->slots[s].hwnd) {
                            self->slots[s].clear();
                            self->slots[s].hwnd = d.apps[a].hwnd;
                            idx = s;
                            break;
                        }
                    }
                }
                slotMap[a] = idx;
            }
            ReleaseSRWLockExclusive(&self->frameLock);

            const ULONGLONG t0 = GetTickCount64();
            bool anyUpdated = false;
            const bool sigChanged = (d.sig != lastSig);

            for (int a = 0; a < d.appCount; ++a) {
                if (WaitForSingleObject(self->stopEvent, 0) == WAIT_OBJECT_0) break;
                const int sIdx = slotMap[a];
                if (sIdx < 0) continue;
                Slot& sl = self->slots[sIdx];
                HWND hwnd = d.apps[a].hwnd;

                Buf& dstBuf = sl.bufs[sl.backIdx];
                RECT wr{}, ext{};
                if (!captureAppPrintWindow(hwnd, dstBuf, wr, ext)) {
                    if (sl.ready) {
                        AcquireSRWLockExclusive(&self->frameLock);
                        sl.ready = false;
                        ReleaseSRWLockExclusive(&self->frameLock);
                    }
                    continue;
                }
                const BYTE lwa = readWindowLwaAlpha(hwnd);
                const int blurR = (lwa < 250) ? windowBackdropBlurRadius(hwnd) : 0;
                const uint64_t h = hashAppRoi(dstBuf.pixels, dstBuf.w, dstBuf.h,
                                              int(wr.left), int(wr.top), d.apps[a].roi);
                const bool changed = !sl.ready || h != sl.lastHash || lwa != sl.lwaAlpha ||
                                     !EqualRect(&wr, &sl.winRect) || !EqualRect(&ext, &sl.extRect);
                if (changed || sigChanged) {
                    AcquireSRWLockExclusive(&self->frameLock);
                    std::swap(sl.frontIdx, sl.backIdx);
                    sl.winRect = wr;
                    sl.extRect = ext;
                    sl.lastHash = h;
                    sl.blurRad = blurR;
                    sl.lwaAlpha = lwa;
                    sl.ready = true;
                    ++sl.gen;
                    ReleaseSRWLockExclusive(&self->frameLock);
                    anyUpdated = true;
                }
            }
            lastSig = d.sig;

            const ULONGLONG t1 = GetTickCount64();
            const ULONGLONG elapsed = t1 - t0;
            if (anyUpdated) {
                lastChangeAt = t1;
                sameStreak = 0;
                wakeWorker();
            } else if (sameStreak < 1000) {
                ++sameStreak;
            }

            const ULONGLONG idleMs = (t1 >= lastChangeAt) ? (t1 - lastChangeAt) : 0;
            DWORD periodMs = d.hasMenu ? std::max<DWORD>(d.minIntervalMs, 33u)
                                       : (d.dockEngaged ? std::max<DWORD>(d.minIntervalMs, 33u)
                                                        : std::max<DWORD>(d.minIntervalMs, 36u));
            if (d.hasMenu) {
                if (idleMs >= 4000) periodMs = 240;
                else if (idleMs >= 1500 || sameStreak >= 6) periodMs = 120;
                else if (sameStreak >= 3) periodMs = 65;
            } else if (d.dockEngaged) {
                if (idleMs >= 5000) periodMs = 220;
                else if (idleMs >= 2000 || sameStreak >= 6) periodMs = 110;
                else if (sameStreak >= 3) periodMs = 60;
            } else {
                if (idleMs >= 8000) periodMs = 300;
                else if (idleMs >= 3000) periodMs = 180;
                else if (idleMs >= 1200 || sameStreak >= 4) periodMs = 95;
                else if (sameStreak >= 2) periodMs = 60;
            }

            const DWORD minYield = 10u;
            const DWORD sleepMs = (elapsed + minYield < periodMs) ? DWORD(periodMs - elapsed) : minYield;
            const DWORD w = WaitForMultipleObjects(2, events, FALSE, sleepMs);
            if (w == WAIT_OBJECT_0) break;
            if (w == WAIT_OBJECT_0 + 1) {
                lastChangeAt = GetTickCount64();
                sameStreak = 0;
            }
        }

        AcquireSRWLockExclusive(&self->frameLock);
        self->freeAllLocked();
        ReleaseSRWLockExclusive(&self->frameLock);
        return 0;
    }

    void ensureStarted() {
        if (thread) return;
        stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (stopEvent && wakeEvent) {
            thread = CreateThread(nullptr, 0, threadProc, this, 0, nullptr);
        }
        if (!thread) {
            if (wakeEvent) { CloseHandle(wakeEvent); wakeEvent = nullptr; }
            if (stopEvent) { CloseHandle(stopEvent); stopEvent = nullptr; }
        }
    }

public:
    ~LiveWindowSource() { stop(); }

    void stop() {
        if (stopEvent) SetEvent(stopEvent);
        if (thread) {
            WaitForSingleObject(thread, INFINITE);
            CloseHandle(thread);
            thread = nullptr;
        }
        if (wakeEvent) { CloseHandle(wakeEvent); wakeEvent = nullptr; }
        if (stopEvent) { CloseHandle(stopEvent); stopEvent = nullptr; }
        AcquireSRWLockExclusive(&frameLock);
        freeAllLocked();
        ReleaseSRWLockExclusive(&frameLock);
        blurTmpA.reset(); blurCapA = 0;
        blurTmpB.reset(); blurCapB = 0;
        threadDemandActive = false;
        lastSetSig = 0;
        lastSetHasMenu = false;
        lastSetDockEngaged = false;
    }

    bool isTranslucent(HWND hwnd) const {
        if (!hwnd) return false;
        return readWindowLwaAlpha(hwnd) < 250;
    }

    void setDemand(const AppReq* apps, int appCount, DWORD minIntervalMs, bool hasMenu,
                   bool dockEngaged = false) {
        const int n = std::clamp(appCount, 0, kMaxApps);
        const bool active = (n > 0);
        uint64_t sig = 14695981039346656037ULL;
        for (int i = 0; i < n; ++i) {
            sig ^= uint64_t(reinterpret_cast<uintptr_t>(apps[i].hwnd));
            sig *= 1099511628211ULL;
            const uint64_t rv = (uint64_t(uint16_t(apps[i].roi.left)) << 48) |
                                (uint64_t(uint16_t(apps[i].roi.top)) << 32) |
                                (uint64_t(uint16_t(apps[i].roi.right)) << 16) |
                                uint64_t(uint16_t(apps[i].roi.bottom));
            sig = (sig ^ rv) * 1099511628211ULL;
        }
        const DWORD clampedMs = std::clamp<DWORD>(minIntervalMs, 16, 66);

        if (!thread && active) ensureStarted();
        if (!thread) return;

        const bool becameActive = active && !threadDemandActive;
        const bool changed = (active != threadDemandActive) ||
                             (active && (sig != lastSetSig || clampedMs != lastSetInterval ||
                                         hasMenu != lastSetHasMenu ||
                                         dockEngaged != lastSetDockEngaged));
        if (!changed) return;

        AcquireSRWLockExclusive(&demandLock);
        demand.appCount = n;
        for (int i = 0; i < n; ++i) demand.apps[i] = apps[i];
        demand.minIntervalMs = clampedMs;
        demand.hasMenu = hasMenu;
        demand.dockEngaged = dockEngaged;
        demand.sig = sig;
        ReleaseSRWLockExclusive(&demandLock);

        threadDemandActive = active;
        lastSetSig = sig;
        lastSetInterval = clampedMs;
        lastSetHasMenu = hasMenu;
        lastSetDockEngaged = dockEngaged;

        if ((becameActive || active) && wakeEvent) {
            SetEvent(wakeEvent);
        }
    }

    uint64_t generationFor(const SceneOcc* occs, int occCount, bool* allReadyOut = nullptr) const {
        uint64_t combined = 0;
        bool allReady = true;
        const int capped = std::min(occCount, kMaxSceneOccluders);
        AcquireSRWLockShared(&frameLock);
        for (int i = 0; i < capped; ++i) {
            if (!occs[i].visibleInRoi || !occs[i].liveApp || !occs[i].hwnd) continue;
            bool found = false;
            for (int s = 0; s < kMaxApps; ++s) {
                if (slots[s].hwnd == occs[i].hwnd && slots[s].ready && slots[s].gen > 0) {
                    combined = (combined ^ (slots[s].gen * 11400714819323198485ULL ^
                                uint64_t(reinterpret_cast<uintptr_t>(slots[s].hwnd)))) * 1099511628211ULL;
                    if (combined == 0) combined = 1;
                    found = true;
                    break;
                }
            }
            if (!found) allReady = false;
        }
        ReleaseSRWLockShared(&frameLock);
        if (allReadyOut) *allReadyOut = allReady;
        return combined;
    }

    bool compositeOwnerInto(int sx, int sy, int cw, int ch, const BYTE* ownerMap,
                            const SceneOcc* occs, int occCount, bool hasTranslucent,
                            uint32_t* dst, DeltaBase* delta = nullptr,
                            uint64_t baseCapGen = 0, uint64_t baseOccHash = 0) const {
        if (!dst || !ownerMap || !occs || cw < 1 || ch < 1) return false;
        const int capped = std::min(occCount, kMaxSceneOccluders);
        struct Bound {
            const uint32_t* px{};
            int sw{}, sh{};
            int offX{}, offY{};
            int blurRad = 0;
            BYTE lwaAlpha = 255;
        };
        Bound bound[kMaxSceneOccluders + 1]{};
        bool anyBound = false;
        bool allVisibleBound = true;

        AcquireSRWLockShared(&frameLock);
        for (int i = 0; i < capped; ++i) {
            if (!occs[i].visibleInRoi || !occs[i].liveApp || !occs[i].hwnd) continue;
            bool found = false;
            for (int s = 0; s < kMaxApps; ++s) {
                const Slot& sl = slots[s];
                if (sl.hwnd == occs[i].hwnd && sl.ready) {
                    const Buf& b = sl.bufs[sl.frontIdx];
                    if (b.pixels && b.w > 0 && b.h > 0) {
                        bound[i + 1] = {
                            b.pixels, b.w, b.h,
                            (sx - int(occs[i].extRect.left)) + (int(sl.extRect.left) - int(sl.winRect.left)),
                            (sy - int(occs[i].extRect.top)) + (int(sl.extRect.top) - int(sl.winRect.top)),
                            sl.blurRad, sl.lwaAlpha
                        };
                        anyBound = true;
                        found = true;
                    }
                    break;
                }
            }
            if (!found) allVisibleBound = false;
        }
        if (anyBound && !hasTranslucent) {
            const bool useDelta = (delta != nullptr && baseCapGen != 0);
            if (useDelta && (!delta->valid || delta->w != cw || delta->h != ch ||
                             delta->occHash != baseOccHash || delta->capGen != baseCapGen)) {
                if (allVisibleBound) {
                    const int total = cw * ch;
                    delta->basePw.reset(new(std::nothrow) uint32_t[size_t(total)]);
                    if (delta->basePw) {
                        int64_t sumPos[kMaxSceneOccluders + 1]{};
                        int64_t sumNeg[kMaxSceneOccluders + 1]{};
                        int negGt12[kMaxSceneOccluders + 1]{};
                        int sampleN[kMaxSceneOccluders + 1]{};
                        for (int y = 0; y < ch; ++y) {
                            const BYTE* mRow = ownerMap + size_t(y) * cw;
                            const uint32_t* sRow = dst + size_t(y) * cw;
                            uint32_t* bRow = delta->basePw.get() + size_t(y) * cw;
                            const bool sampleY = ((y & 1) == 0);
                            for (int x = 0; x < cw; ++x) {
                                const BYTE id = mRow[x];
                                if (id == 0 || id > capped || !bound[id].px) {
                                    bRow[x] = sRow[x];
                                    continue;
                                }
                                const Bound& b = bound[id];
                                const int fx = b.offX + x;
                                const int fy = b.offY + y;
                                if (fx >= 0 && fx < b.sw && fy >= 0 && fy < b.sh) {
                                    const uint32_t pw = b.px[size_t(fy) * b.sw + fx] | 0xFF000000u;
                                    bRow[x] = pw;
                                    if (sampleY && ((x & 1) == 0)) {
                                        const uint32_t sc = sRow[x];
                                        const int lP = int((pw >> 16) & 255u) * 3 + int((pw >> 8) & 255u) * 6 + int(pw & 255u);
                                        const int lS = int((sc >> 16) & 255u) * 3 + int((sc >> 8) & 255u) * 6 + int(sc & 255u);
                                        const int dl = (lS - lP) / 10;
                                        if (dl > 0) sumPos[id] += dl;
                                        else sumNeg[id] += -dl;
                                        if (dl < -12) ++negGt12[id];
                                        ++sampleN[id];
                                    }
                                } else {
                                    bRow[x] = sRow[x];
                                }
                            }
                        }
                        uint64_t tMask = 0;
                        for (int i = 0; i < capped; ++i) {
                            if (!bound[i + 1].px) continue;
                            bool isTrans = hasExplicitDwmBackdrop(occs[i].hwnd);
                            if (!isTrans && sampleN[i + 1] >= 24) {
                                const double n = double(sampleN[i + 1]);
                                const double avgPos = double(sumPos[i + 1]) / n;
                                const double avgNeg = double(sumNeg[i + 1]) / n;
                                const double negPct = double(negGt12[i + 1]) / n;
                                if (avgPos >= 1.8 && avgPos > avgNeg * 2.5 + 1.0 && negPct < 0.02) {
                                    isTrans = true;
                                }
                            }
                            if (isTrans) tMask |= (1ull << (i & 63));
                        }
                        delta->w = cw;
                        delta->h = ch;
                        delta->occHash = baseOccHash;
                        delta->capGen = baseCapGen;
                        delta->transMask = tMask;
                        delta->valid = true;
                    }
                } else {
                    ReleaseSRWLockShared(&frameLock);
                    return false;
                }
            }

            const bool haveDelta = useDelta && delta->valid && delta->basePw && delta->w == cw && delta->h == ch;
            const uint64_t tMask = haveDelta ? delta->transMask : 0ull;
            for (int y = 0; y < ch; ++y) {
                const BYTE* mRow = ownerMap + size_t(y) * cw;
                uint32_t* dRow = dst + size_t(y) * cw;
                const uint32_t* bpRow = haveDelta ? (delta->basePw.get() + size_t(y) * cw) : nullptr;
                for (int x = 0; x < cw; ++x) {
                    const BYTE id = mRow[x];
                    if (id == 0 || id > capped) continue;
                    const Bound& b = bound[id];
                    if (!b.px) continue;
                    const int fx = b.offX + x;
                    const int fy = b.offY + y;
                    if (fx < 0 || fx >= b.sw || fy < 0 || fy >= b.sh) continue;
                    const uint32_t pw1 = b.px[size_t(fy) * b.sw + fx] | 0xFF000000u;
                    if (bpRow && ((tMask >> ((id - 1) & 63)) & 1ull)) {
                        const uint32_t pw0 = bpRow[x];
                        if (pw1 == pw0) continue;
                        const uint32_t sc0 = dRow[x];
                        const int r0 = int((pw0 >> 16) & 255u), g0 = int((pw0 >> 8) & 255u), b0 = int(pw0 & 255u);
                        const int r1 = int((pw1 >> 16) & 255u), g1 = int((pw1 >> 8) & 255u), b1 = int(pw1 & 255u);
                        const int sr = int((sc0 >> 16) & 255u), sg = int((sc0 >> 8) & 255u), sb = int(sc0 & 255u);
                        const int dr = std::max(0, sr - r0);
                        const int dg = std::max(0, sg - g0);
                        const int db = std::max(0, sb - b0);
                        const int lum0 = (r0 * 3 + g0 * 6 + b0) / 10;
                        const int lum1 = (r1 * 3 + g1 * 6 + b1) / 10;
                        const int keep = (lum1 > lum0 + 20)
                            ? std::max(0, 256 - ((lum1 - lum0 - 20) * 256) / 180)
                            : 256;
                        const unsigned orC = unsigned(std::min(255, r1 + ((dr * keep) >> 8)));
                        const unsigned og = unsigned(std::min(255, g1 + ((dg * keep) >> 8)));
                        const unsigned ob = unsigned(std::min(255, b1 + ((db * keep) >> 8)));
                        dRow[x] = ob | (og << 8) | (orC << 16) | 0xFF000000u;
                    } else {
                        dRow[x] = pw1;
                    }
                }
            }
        } else if (anyBound) {
            for (int i = capped - 1; i >= 0; --i) {
                const Bound& b = bound[i + 1];
                if (!b.px) continue;
                const RECT& o = occs[i].extRect;
                const int x0 = std::clamp(int(o.left) - sx, 0, cw);
                const int y0 = std::clamp(int(o.top) - sy, 0, ch);
                const int x1 = std::clamp(int(o.right) - sx, x0, cw);
                const int y1 = std::clamp(int(o.bottom) - sy, y0, ch);
                if (x1 <= x0 || y1 <= y0) continue;

                const BYTE myId = BYTE(i + 1);
                const int cr = occs[i].cornerR;
                const int wx0 = int(o.left) - sx;
                const int wy0 = int(o.top) - sy;
                const int wx1 = int(o.right) - sx;
                const int wy1 = int(o.bottom) - sy;
                const unsigned lwa = b.lwaAlpha;

                if (lwa >= 250) {
                    for (int y = y0; y < y1; ++y) {
                        const int fy = b.offY + y;
                        if (fy < 0 || fy >= b.sh) continue;
                        const BYTE* mRow = ownerMap + size_t(y) * cw;
                        uint32_t* dRow = dst + size_t(y) * cw;
                        const uint32_t* sRow = b.px + size_t(fy) * b.sw;
                        for (int x = x0; x < x1; ++x) {
                            const BYTE om = mRow[x];
                            if (om != 0 && om < myId) continue;
                            if (cr > 1 && !insideRoundedBox(x, y, wx0, wy0, wx1, wy1, cr)) continue;
                            const int fx = b.offX + x;
                            if (fx >= 0 && fx < b.sw) dRow[x] = sRow[fx] | 0xFF000000u;
                        }
                    }
                } else {
                    int bPadX0 = 0, bPadY0 = 0, bW = 0;
                    if (b.blurRad > 0) {
                        blurRgbRegion(dst, cw, cw, ch, x0, y0, x1, y1, b.blurRad,
                                      blurTmpA, blurCapA, blurTmpB, blurCapB,
                                      bPadX0, bPadY0, bW);
                    }
                    const uint32_t* blurSrc = (bW > 0 && blurTmpA) ? blurTmpA.get() : nullptr;
                    const unsigned inv = 255u - lwa;
                    for (int y = y0; y < y1; ++y) {
                        const int fy = b.offY + y;
                        if (fy < 0 || fy >= b.sh) continue;
                        const BYTE* mRow = ownerMap + size_t(y) * cw;
                        uint32_t* dRow = dst + size_t(y) * cw;
                        const uint32_t* sRow = b.px + size_t(fy) * b.sw;
                        const uint32_t* bRow = blurSrc ? (blurSrc + size_t(y - bPadY0) * bW - bPadX0) : dRow;
                        for (int x = x0; x < x1; ++x) {
                            const BYTE om = mRow[x];
                            if (om != 0 && om < myId) continue;
                            if (cr > 1 && !insideRoundedBox(x, y, wx0, wy0, wx1, wy1, cr)) continue;
                            const int fx = b.offX + x;
                            if (fx < 0 || fx >= b.sw) continue;
                            const uint32_t fg = sRow[fx];
                            const uint32_t bg = bRow[x];
                            const unsigned ob = std::min(255u, (((fg & 255u) * lwa + (bg & 255u) * inv + 127u) / 255u));
                            const unsigned og = std::min(255u, ((((fg >> 8) & 255u) * lwa + ((bg >> 8) & 255u) * inv + 127u) / 255u));
                            const unsigned orC = std::min(255u, ((((fg >> 16) & 255u) * lwa + ((bg >> 16) & 255u) * inv + 127u) / 255u));
                            dRow[x] = ob | (og << 8) | (orC << 16) | 0xFF000000u;
                        }
                    }
                }
            }
        }
        ReleaseSRWLockShared(&frameLock);
        return anyBound;
    }
};

class Wallpaper {
    ComPtr<IWICBitmapSource> still;
    bool fromEngine = false;
    std::unique_ptr<uint32_t[]> data;
    int dataCap = 0;
    wchar_t path[MAX_PATH]{};
    FILETIME stamp{};
    ULONGLONG poll = 0;
    int screenW = 0, screenH = 0;

    HDC capDc{};
    HBITMAP capDib{};
    HGDIOBJ capOld{};
    uint32_t* capPixels{};
    int capW = 0, capH = 0;
    uint64_t lastLiveHash = 0;
    uint64_t lastEngineGen = 0;
    Canvas lastLiveCv{};
    Canvas dataCv{};
    EngineWindow cachedEngine{};
    RECT cachedMonRc{};
    ULONGLONG lastEngineScan = 0;

    void freeCap() {
        if (capDc && capOld) SelectObject(capDc, capOld);
        if (capDib) DeleteObject(capDib);
        if (capDc) DeleteDC(capDc);
        capOld = nullptr; capDib = nullptr; capDc = nullptr; capPixels = nullptr;
        capW = capH = 0;
    }

    bool ensureCap(int w, int h) {
        if (capPixels && capW == w && capH == h) return true;
        freeCap();
        HDC screen = GetDC(nullptr);
        if (!screen) return false;
        capDc = CreateCompatibleDC(screen);
        ReleaseDC(nullptr, screen);
        if (!capDc) return false;
        BITMAPINFO bmi{};
        bmi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
        void* bits = nullptr;
        capDib = CreateDIBSection(capDc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!capDib || !bits || !(capOld = SelectObject(capDc, capDib))) { freeCap(); return false; }
        capPixels = static_cast<uint32_t*>(bits);
        capW = w; capH = h;
        return true;
    }

    bool captureEngineWindow(HWND hwnd, Lens& lens, ID3D11Device* dev, ID3D11DeviceContext* dc,
                             const Canvas& cv, bool force, bool& uploaded) {
        uploaded = false;
        if (!hwnd || !IsWindow(hwnd) || cv.w < 16 || cv.h < 16) return false;
        RECT wr{};
        if (!GetWindowRect(hwnd, &wr)) return false;
        const int ww = wr.right - wr.left;
        const int wh = wr.bottom - wr.top;
        if (ww < cv.w || wh < cv.h || ww > maxWidth || wh > 8192) return false;
        if (!ensureCap(ww, wh)) return false;

        const int stepY = std::max(1, wh / 32);
        const int stepX = std::max(1, ww / 32);
        for (int y = 0; y < wh; y += stepY) {
            uint32_t* row = capPixels + size_t(y) * ww;
            for (int x = 0; x < ww; x += stepX) row[x] = 0;
        }
        if (!isWindowResponsive(hwnd)) return false;
        if (!PrintWindow(hwnd, capDc, PW_RENDERFULLCONTENT)) return false;
        GdiFlush();

        bool anyInk = false;
        for (int y = 0; y < wh && !anyInk; y += stepY) {
            const uint32_t* row = capPixels + size_t(y) * ww;
            for (int x = 0; x < ww; x += stepX) {
                if ((row[x] & 0x00FFFFFFu) != 0) { anyInk = true; break; }
            }
        }
        if (!anyInk) return false;

        const int ox = std::clamp(cv.screenX - int(wr.left), 0, ww - cv.w);
        const int oy = std::clamp(cv.screenY - int(wr.top), 0, wh - cv.h);

        uint64_t hash = 1469598103934665603ULL ^ (uint64_t(cv.w) << 32) ^ uint64_t(cv.h);
        for (int y = 0; y < cv.h; y += 2) {
            const uint32_t* row = capPixels + size_t(oy + y) * ww + ox;
            for (int x = 0; x < cv.w; x += 4) {
                hash = (hash ^ (row[x] | 0xFF000000u)) * 1099511628211ULL;
            }
        }
        if (!force && ready && fromEngine && hash == lastLiveHash && lastLiveCv == cv) {
            return true;
        }

        data.reset(new(std::nothrow) uint32_t[size_t(cv.w) * cv.h]);
        dataCap = data ? (cv.w * cv.h) : 0;
        if (!data) return false;
        double lumSum = 0.0;
        int lumN = 0;
        for (int y = 0; y < cv.h; ++y) {
            const uint32_t* srcRow = capPixels + size_t(oy + y) * ww + ox;
            uint32_t* dstRow = data.get() + size_t(y) * cv.w;
            for (int x = 0; x < cv.w; ++x) {
                const uint32_t px = srcRow[x] | 0xFF000000u;
                dstRow[x] = px;
                if (((x + y) & 7) == 0) {
                    lumSum += 0.114 * (px & 0xFFu) + 0.587 * ((px >> 8) & 0xFFu) + 0.299 * ((px >> 16) & 0xFFu);
                    ++lumN;
                }
            }
        }
        if (lumN > 0) avgLum = float(lumSum / double(lumN));
        const bool ok = SUCCEEDED(lens.feed(dev, dc, data.get(), cv.w, cv.h));
        if (ok) {
            dataCv = cv;
            lastLiveHash = hash;
            lastLiveCv = cv;
            uploaded = true;
        } else {
            data.reset();
            dataCv = {};
        }
        return ok;
    }

    HRESULT read(const wchar_t* file, const Canvas& cv, const RECT& monRc, bool video) {
        ComPtr<IWICImagingFactory> factory;
        CHECK_HR(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                  IID_PPV_ARGS(&factory)));
        ComPtr<IWICBitmapSource> frame;
        if (video) {
            if (!still) { CHECK_HR(videoStill(file, factory.Get(), &still)); }
            frame = still;
        } else {
            ComPtr<IWICBitmapDecoder> decoder;
            CHECK_HR(factory->CreateDecoderFromFilename(file, nullptr, GENERIC_READ,
                      WICDecodeMetadataCacheOnDemand, &decoder));
            ComPtr<IWICBitmapFrameDecode> image;
            CHECK_HR(decoder->GetFrame(0, &image));
            frame = image;
        }
        UINT w = 0, h = 0;
        CHECK_HR(frame->GetSize(&w, &h));
        if (!w || !h || w > 16384 || h > 16384 || uint64_t(w) * h > 64000000) return E_BOUNDS;
        const int dw = monRc.right - monRc.left;
        const int dh = monRc.bottom - monRc.top;
        const double fill = std::max(double(dw) / w, double(dh) / h);
        const double srcOriginX = (double(w) - double(dw) / fill) * 0.5;
        const double srcOriginY = (double(h) - double(dh) / fill) * 0.5;
        const int width = std::clamp(int(std::round(cv.w / fill)), 1, int(w));
        const int height = std::clamp(int(std::round(cv.h / fill)), 1, int(h));
        const int localX = cv.screenX - monRc.left;
        const int localY = cv.screenY - monRc.top;
        const int left = std::clamp(int(std::round(srcOriginX + localX / fill)), 0, int(w) - width);
        const int top = std::clamp(int(std::round(srcOriginY + localY / fill)), 0, int(h) - height);
        WICRect rect{left, top, width, height};
        ComPtr<IWICBitmapClipper> crop;
        CHECK_HR(factory->CreateBitmapClipper(&crop));
        CHECK_HR(crop->Initialize(frame.Get(), &rect));
        ComPtr<IWICBitmapScaler> scale;
        CHECK_HR(factory->CreateBitmapScaler(&scale));
        CHECK_HR(scale->Initialize(crop.Get(), cv.w, cv.h, WICBitmapInterpolationModeLinear));
        ComPtr<IWICFormatConverter> convert;
        CHECK_HR(factory->CreateFormatConverter(&convert));
        CHECK_HR(convert->Initialize(scale.Get(), GUID_WICPixelFormat32bppBGRA,
                 WICBitmapDitherTypeNone, nullptr, 0., WICBitmapPaletteTypeCustom));
        data.reset(new(std::nothrow) uint32_t[size_t(cv.w) * cv.h]);
        dataCap = data ? (cv.w * cv.h) : 0;
        if (!data) return E_OUTOFMEMORY;
        CHECK_HR(convert->CopyPixels(nullptr, cv.w * 4, cv.w * cv.h * 4, reinterpret_cast<BYTE*>(data.get())));

        double lumSum = 0.0;
        int lumN = 0;
        const size_t total = size_t(cv.w) * cv.h;
        for (size_t i = 0; i < total; i += 8) {
            uint32_t px = data[i];
            lumSum += 0.114 * (px & 0xFFu) + 0.587 * ((px >> 8) & 0xFFu) + 0.299 * ((px >> 16) & 0xFFu);
            ++lumN;
        }
        if (lumN > 0) avgLum = float(lumSum / double(lumN));
        return S_OK;
    }
public:
    bool ready = false;
    float avgLum = 64.f;
    ~Wallpaper() { freeCap(); }
    void reset() {
        freeCap();
        still.Reset();
        data.reset();
        dataCap = 0;
        dataCv = {};
        fromEngine = false;
        ready = false;
        poll = 0;
        screenW = screenH = 0;
        lastLiveHash = 0;
        lastEngineGen = 0;
        lastLiveCv = {};
        cachedEngine = {};
        cachedMonRc = {};
        lastEngineScan = 0;
        path[0] = 0;
        stamp = {};
    }
    bool hasNewLiveEngine(const LiveEngineSource& live, const Canvas& cv) const {
        const uint64_t gen = live.generation();
        return gen != 0 && live.hasFrame() && (!ready || !fromEngine || gen != lastEngineGen || dataCv != cv);
    }
    bool syncFromLiveEngine(LiveEngineSource& live, Lens& lens, ID3D11Device* dev,
                            ID3D11DeviceContext* dc, const Canvas& cv, bool force) {
        const uint64_t gen = live.generation();
        if (!gen || !live.hasFrame()) return false;
        if (!force && ready && fromEngine && gen == lastEngineGen && dataCv == cv) return false;
        const bool smoothLum = (!force && ready && fromEngine);
        if (!live.cropInto(cv.screenX, cv.screenY, cv.w, cv.h, data, dataCap, avgLum, smoothLum)) {
            return false;
        }
        if (FAILED(lens.feed(dev, dc, data.get(), cv.w, cv.h))) {
            data.reset();
            dataCap = 0;
            dataCv = {};
            return false;
        }
        dataCv = cv;
        lastEngineGen = gen;
        fromEngine = true;
        ready = true;
        return true;
    }
    bool refresh(Lens& lens, ID3D11Device* dev, ID3D11DeviceContext* dc,
                 const Canvas& cv, HWND tray, bool resize, bool skipEnginePrint = false) {
        const ULONGLONG now = GetTickCount64();
        if (!resize && now < poll) return false;
        poll = now + (ready ? 5000 : 2500);
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        RECT monRc{0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
        if (HMONITOR hm = MonitorFromWindow(tray, MONITOR_DEFAULTTOPRIMARY)) {
            if (GetMonitorInfoW(hm, &mi)) monRc = mi.rcMonitor;
        }
        const int dw = monRc.right - monRc.left, dh = monRc.bottom - monRc.top;
        const bool engineRunning = EngineWindow::isRunning();
        bool active = false;
        if (cachedEngine.pid && EqualRect(&cachedMonRc, &monRc) &&
            cachedEngine.wpeHwnd && IsWindow(cachedEngine.wpeHwnd) && IsWindowVisible(cachedEngine.wpeHwnd) &&
            cachedEngine.captureHwnd && IsWindow(cachedEngine.captureHwnd) && IsWindowVisible(cachedEngine.captureHwnd)) {
            active = true;
        } else {
            cachedEngine = {};
            const ULONGLONG scanInterval = engineRunning ? 2500 : 10000;
            if (resize || !lastEngineScan || (now - lastEngineScan) >= scanInterval) {
                lastEngineScan = now;
                if (cachedEngine.find(monRc)) {
                    cachedMonRc = monRc;
                    active = true;
                }
            }
        }
        const bool wpeActive = (active && cachedEngine.isWpe) || engineRunning;

        if (active && !skipEnginePrint) {
            bool uploaded = false;
            bool capOk = captureEngineWindow(cachedEngine.captureHwnd, lens, dev, dc, cv, resize, uploaded);
            if (!capOk && cachedEngine.wpeHwnd && cachedEngine.wpeHwnd != cachedEngine.captureHwnd) {
                capOk = captureEngineWindow(cachedEngine.wpeHwnd, lens, dev, dc, cv, resize, uploaded);
            }
            if (capOk) {
                fromEngine = true;
                ready = true;
                screenW = dw; screenH = dh;
                return uploaded;
            }
        }
        if (active && skipEnginePrint && !wpeActive) {
            poll = now + 500;
            return false;
        }

        wchar_t file[MAX_PATH]{};
        WIN32_FILE_ATTRIBUTE_DATA meta{};
        bool valid = false;
        if (wpeActive) {
            if (active && SUCCEEDED(cachedEngine.selected(file)) && file[0] && file[1] == L':' && file[2] == L'\\') {
                const auto ext = wcsrchr(file, L'.');
                if (ext && _wcsicmp(ext, L".pkg") == 0) {
                    auto slash = wcsrchr(file, L'\\');
                    if (slash && (slash - file) < MAX_PATH - 16) {
                        wcscpy(slash + 1, L"preview.jpg");
                        if (GetFileAttributesW(file) == INVALID_FILE_ATTRIBUTES) {
                            wcscpy(slash + 1, L"preview.png");
                        }
                    }
                }
                valid = (dw >= cv.w && dh >= cv.h);
            } else {
                poll = now + 1500;
                return false;
            }
        } else {
            valid = dw >= cv.w && dh >= cv.h &&
                    SystemParametersInfoW(SPI_GETDESKWALLPAPER, MAX_PATH, file, 0) != FALSE &&
                    file[0] && file[1] == L':' && file[2] == L'\\';
        }

        const auto ext = wcsrchr(file, L'.');
        const bool video = active && ext && (!_wcsicmp(ext, L".mp4") || !_wcsicmp(ext, L".m4v") ||
                                             !_wcsicmp(ext, L".wmv") || !_wcsicmp(ext, L".webm"));
        wchar_t root[]{file[0], L':', L'\\', 0};
        valid = valid && GetDriveTypeW(root) == DRIVE_FIXED && GetFileAttributesExW(file,
              GetFileExInfoStandard, &meta) && (video || (!meta.nFileSizeHigh && meta.nFileSizeLow <= 64000000)) &&
              !(meta.dwFileAttributes & (FILE_ATTRIBUTE_OFFLINE | FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DIRECTORY));
        const bool same = wpeActive == fromEngine && !wcscmp(path, file) &&
                          CompareFileTime(&stamp, &meta.ftLastWriteTime) == 0;
        if (!same || !valid) still.Reset();
        fromEngine = wpeActive;
        if (!resize && dw == screenW && dh == screenH && same && (ready || !valid)) return false;
        screenW = dw; screenH = dh;
        stamp = meta.ftLastWriteTime;
        memcpy(path, file, sizeof(path));
        const bool was = ready;
        ready = valid && SUCCEEDED(read(file, cv, monRc, video)) &&
                SUCCEEDED(lens.feed(dev, dc, data.get(), cv.w, cv.h));
        if (ready) {
            dataCv = cv;
        } else {
            data.reset();
            dataCv = {};
        }
        if (valid && !ready) poll = now + 15000;
        return was || ready;
    }
    bool hasCached(const Canvas& cv) const {
        return ready && data && dataCv == cv;
    }
    bool isFromEngine() const { return fromEngine; }
    bool uploadCached(Lens& lens, ID3D11Device* dev, ID3D11DeviceContext* dc, const Canvas& cv) {
        if (!hasCached(cv)) return false;
        return SUCCEEDED(lens.feed(dev, dc, data.get(), cv.w, cv.h));
    }
    bool copyCachedInto(const Canvas& cv, uint32_t* dst) const {
        if (!dst || !hasCached(cv)) return false;
        memcpy(dst, data.get(), size_t(cv.w) * cv.h * sizeof(uint32_t));
        return true;
    }
    bool copyCachedDesktopInto(const Canvas& cv, const BYTE* ownerMap, uint32_t* dst) const {
        if (!dst || !ownerMap || !hasCached(cv)) return false;
        const size_t n = size_t(cv.w) * cv.h;
        for (size_t i = 0; i < n; ++i) {
            if (ownerMap[i] == 0) dst[i] = data[i];
        }
        return true;
    }
};

bool traySegment(HWND tray, RECT& box) {
    RECT bounds{};
    if (!owned(tray) || !GetWindowRect(tray, &bounds)) return false;
    HRGN r = CreateRectRgn(0, 0, 0, 0);
    if (!r) return false;
    bool ok = readDockRegion(tray, r) >= SIMPLEREGION &&
              GetRgnBox(r, &box) >= SIMPLEREGION &&
              PtInRegion(r, (box.left + box.right) / 2, (box.top + box.bottom) / 2);
    DeleteObject(r);
    if (!ok) return false;
    OffsetRect(&box, bounds.left, bounds.top);
    return box.left > bounds.left && box.right < bounds.right &&
           box.top >= bounds.top && box.bottom <= bounds.bottom;
}

bool below(HWND upper, HWND lower) {
    if (!upper || !lower || upper == lower) return false;
    HWND up = lower, down = upper;
    for (int i = 0; i < 512 && (up || down); ++i) {
        if (up) up = GetWindow(up, GW_HWNDPREV);
        if (up == upper) return false;
        if (down) down = GetWindow(down, GW_HWNDPREV);
        if (down == lower) return true;
    }
    return false;
}

constexpr UINT orderFlags = SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE | SWP_NOOWNERZORDER;

void keepAbove(HWND upper, HWND lower) {
    if (!upper || !IsWindowVisible(upper) || !below(upper, lower)) return;
    HWND after = GetWindow(lower, GW_HWNDPREV);
    if (!after) after = (GetWindowLongPtrW(lower, GWL_EXSTYLE) & WS_EX_TOPMOST)
                            ? HWND_TOPMOST : HWND_TOP;
    if (after != upper) SetWindowPos(upper, after, 0, 0, 0, 0, orderFlags);
}

void placeJustAbove(HWND upper, HWND anchor, bool show) {
    if (!upper || !anchor) return;
    const bool visible = IsWindowVisible(upper) != FALSE;
    if (!visible && !show) return;
    HWND after = GetWindow(anchor, GW_HWNDPREV);
    if (after == upper) {
        if (visible) return;
        after = GetWindow(upper, GW_HWNDPREV);
    }
    if (!after) after = (GetWindowLongPtrW(anchor, GWL_EXSTYLE) & WS_EX_TOPMOST)
                            ? HWND_TOPMOST : HWND_TOP;
    if (after != upper) {
        SetWindowPos(upper, after, 0, 0, 0, 0, orderFlags | (show && !visible ? SWP_SHOWWINDOW : 0));
    }
}

void orderButtons(HWND tray, HWND start, HWND popup) {
    if (!owned(tray) || GetWindowThreadProcessId(tray, nullptr) != GetCurrentThreadId()) return;
    if (!start || !IsWindowVisible(start) || GetWindow(start, GW_OWNER) != tray) start = nullptr;
    if (start) keepAbove(start, tray);
    if (popup && GetWindowThreadProcessId(popup, nullptr) == GetCurrentThreadId())
        placeJustAbove(popup, start ? start : tray, false);
}

struct LayerFrame {
    Segment segment{};
    Canvas canvas{};
    int diameter{};
    bool show{};
    bool operator==(const LayerFrame&) const = default;
};

UINT layerOpen{}, layerUpdate{}, layerClose{};

class DockLayer {
    SRWLOCK lock = SRWLOCK_INIT;
    LayerFrame latest{};
    std::atomic<bool> queued{false};
    HWND attached{};

    HWND host{}, tray{}, start{}, crest{};
    bool busy = false;
    ULONGLONG lastAligned = 0;
    ULONGLONG lastStackCheck = 0;
    HRGN original{}, applied{};
    RECT originalBox{};
    LayerFrame last{};

    void post(HWND target) {
        if (!queued.exchange(true) && !PostMessageW(target, layerUpdate, 0, 0))
            queued.store(false);
    }

    static void drop(HRGN& r) {
        if (r) DeleteObject(r);
        r = nullptr;
    }

    static HRGN clone(HRGN r) {
        HRGN copy = CreateRectRgn(0, 0, 0, 0);
        if (copy && CombineRgn(copy, r, nullptr, RGN_COPY) == ERROR) drop(copy);
        return copy;
    }

    bool apply(HRGN region) {
        if (!region) return false;
        if (!host || GetWindowThreadProcessId(host, nullptr) != GetCurrentThreadId() ||
            !SetWindowRgn(host, region, FALSE)) {
            DeleteObject(region);
            return false;
        }
        RedrawWindow(host, nullptr, nullptr, RDW_INVALIDATE | RDW_NOERASE | RDW_NOCHILDREN);
        return true;
    }

    void syncLayerRgn(const LayerFrame& f) {
        const auto& s = f.segment;
        const RECT liveBox{s.x, s.y, s.x + s.w, s.y + s.h};
        HRGN live = CreateRectRgn(0, 0, 0, 0);
        if (!live || readDockRegion(host, live) < SIMPLEREGION) { drop(live); return; }
        const bool ours = applied && EqualRgn(live, applied);
        const auto& cv = f.canvas;
        const bool sameRgnGeom = cv.w == last.canvas.w && cv.h == last.canvas.h &&
                                 cv.padL == last.canvas.padL && cv.padT == last.canvas.padT;
        if (ours && f.diameter == last.diameter && sameRgnGeom &&
            EqualRect(&originalBox, &liveBox)) {
            drop(live);
            return;
        }
        if (!ours) {
            RECT box{};
            if (GetRgnBox(live, &box) < SIMPLEREGION || box.left != s.x ||
                box.right != s.x + s.w || box.top != s.y || box.bottom != s.y + s.h) {
                drop(live);
                return;
            }
            drop(original);
            original = live;
            live = nullptr;
            originalBox = liveBox;
        } else if (!EqualRect(&originalBox, &liveBox)) {
            drop(live);
            return;
        }
        drop(live);
        if (!crest || cv.w < s.w || cv.h < s.h) return;
        constexpr int inset = 2;
        const int diameter = std::max(2, f.diameter - 2 * inset);
        HRGN clipped = CreateRoundRectRgn(s.x + inset, s.y + inset,
            s.x + s.w - inset + 1, s.y + s.h - inset + 1, diameter, diameter);
        if (!clipped) return;
        HRGN copy = clone(clipped);
        HRGN outside = CreateRectRgn(0, 0, cv.w, cv.h);
        const int dx = cv.padL - s.x, dy = cv.padT - s.y;
        if (!copy || !outside || OffsetRgn(copy, dx, dy) == ERROR ||
            CombineRgn(outside, outside, copy, RGN_DIFF) == ERROR ||
            OffsetRgn(copy, -dx, -dy) == ERROR) {
            drop(outside); drop(copy); drop(clipped);
            return;
        }
        if (!SetWindowRgn(crest, outside, FALSE)) {
            drop(outside); drop(copy); drop(clipped);
            return;
        }
        if (!apply(clipped)) {
            drop(copy);
            return;
        }
        drop(applied);
        applied = copy;
        last = f;
    }

    static LRESULT CALLBACK watch(HWND w, UINT msg, WPARAM wp, LPARAM lp,
                                  UINT_PTR id, DWORD_PTR data) {
        auto& self = *reinterpret_cast<DockLayer*>(data);
        if (msg == WM_NCDESTROY) {
            RemoveWindowSubclass(w, watch, id);
            if (w == self.start) self.start = nullptr;
            if (w == self.tray) self.tray = nullptr;
        }
        const auto result = DefSubclassProc(w, msg, wp, lp);
        if (msg == WM_WINDOWPOSCHANGING && w == self.start && !self.busy) {
            HWND popup = g_stripPopup.load(std::memory_order_relaxed);
            if (popup && IsWindowVisible(popup) &&
                GetWindowThreadProcessId(popup, nullptr) == GetCurrentThreadId())
                guardBelow(reinterpret_cast<WINDOWPOS*>(lp), popup);
        }
        if (msg == WM_WINDOWPOSCHANGED || msg == WM_SHOWWINDOW) {
            if (!self.busy) {
                self.positionChanged();
                wakeWorker();
            }
        } else if (msg == WM_SETCURSOR || msg == WM_MOUSEMOVE) {
            const auto now = GetTickCount64();
            if (now - self.lastStackCheck >= 120) {
                self.lastStackCheck = now;
                self.checkStack();
            }
            wakeWorkerIfSleeping();
        }
        return result;
    }

    void trackStart() {
        if (start && GetWindow(start, GW_OWNER) == tray) return;
        if (start) RemoveWindowSubclass(start, watch, UINT_PTR(this));
        start = startButton(tray);
        if (start && !SetWindowSubclass(start, watch, UINT_PTR(this), DWORD_PTR(this))) start = nullptr;
    }

    static HWND nextVisible(HWND w) {
        HWND cur = GetWindow(w, GW_HWNDNEXT);
        for (int i = 0; cur && i < 32; ++i) {
            if (IsWindowVisible(cur)) return cur;
            cur = GetWindow(cur, GW_HWNDNEXT);
        }
        return nullptr;
    }

    static bool topmostDiffers(HWND a, HWND b) {
        return ((GetWindowLongPtrW(a, GWL_EXSTYLE) ^ GetWindowLongPtrW(b, GWL_EXSTYLE)) & WS_EX_TOPMOST) != 0;
    }

    void checkStack() {
        if (busy || !host || !tray || !IsWindowVisible(tray) || !IsWindowVisible(host)) return;
        HWND after = (crest && IsWindowVisible(crest)) ? crest : tray;
        if (nextVisible(after) != host || topmostDiffers(after, host) ||
            (after == crest && (nextVisible(tray) != crest || topmostDiffers(tray, crest)))) {
            busy = true;
            order();
            busy = false;
        }
    }

    void order() {
        if (!host || !tray || !IsWindowVisible(tray)) return;
        trackStart();
        orderButtons(tray, start, g_stripPopup.load(std::memory_order_relaxed));
        HWND after = tray;
        if (crest && IsWindowVisible(crest)) {
            if (nextVisible(tray) != crest || topmostDiffers(tray, crest)) {
                SetWindowPos(crest, tray, 0, 0, 0, 0, orderFlags);
            }
            after = crest;
        }
        if (IsWindowVisible(host) && (nextVisible(after) != host || topmostDiffers(after, host))) {
            SetWindowPos(host, after, 0, 0, 0, 0, orderFlags);
        }
    }

    static void guardBelow(WINDOWPOS* pos, HWND floor) {
        if (!pos || (pos->flags & SWP_NOZORDER)) return;
        const HWND after = pos->hwndInsertAfter;
        if (after == floor || after == HWND_BOTTOM) return;
        bool crosses = after == HWND_TOP || after == HWND_TOPMOST;
        if (after == HWND_NOTOPMOST) {
            crosses = !(GetWindowLongPtrW(floor, GWL_EXSTYLE) & WS_EX_TOPMOST);
        } else if (!crosses) {
            crosses = below(floor, after);
        }
        if (crosses) {
            pos->hwndInsertAfter = floor;
            pos->flags |= SWP_NOACTIVATE | SWP_NOOWNERZORDER;
        }
    }

    BYTE readHostAlpha() const {
        BYTE a = 255;
        DWORD fl = 0;
        if (host && GetLayeredWindowAttributes(host, nullptr, &a, &fl) && (fl & LWA_ALPHA)) return a;
        return 255;
    }

    void syncCrestAlpha(BYTE want) {
        if (!crest) return;
        if (want != g_crestAlpha.load(std::memory_order_acquire)) {
            if (SetLayeredWindowAttributes_Orig) SetLayeredWindowAttributes_Orig(crest, 0, want, LWA_ALPHA);
            else SetLayeredWindowAttributes(crest, 0, want, LWA_ALPHA);
            g_crestAlpha.store(want, std::memory_order_release);
        }
    }

    bool shouldHideCrest(BYTE hostA) const {
        if (!tray || !host || !IsWindowVisible(tray) || !IsWindowVisible(host) || hostA == 0)
            return true;
        const int edgeStrip = std::clamp(int(std::ceil(2.f * (GetDpiForWindow(tray) / 96.f))), 2, 6);
        const int bottom = monitorBottom(tray);
        RECT bar{};
        if (GetWindowRect(tray, &bar) && bar.top >= bottom - edgeStrip) return true;
        if (GetWindowRect(host, &bar) && bar.top >= bottom - edgeStrip) return true;
        DWORD layerCloaked = 0;
        if (SUCCEEDED(DwmGetWindowAttribute(host, DWMWA_CLOAKED, &layerCloaked, sizeof(layerCloaked))) &&
            layerCloaked != 0) return true;
        DWORD trayCloaked = 0;
        if (SUCCEEDED(DwmGetWindowAttribute(tray, DWMWA_CLOAKED, &trayCloaked, sizeof(trayCloaked))) &&
            trayCloaked != 0) {
            const ULONGLONG since = g_cloakSince.load(std::memory_order_acquire);
            const ULONGLONG elapsed = since ? (GetTickCount64() - since) : 9999;
            if (hostA < 255 && elapsed < 450) return false;
            if (hostA == 255 && elapsed < 55) return false;
            return true;
        }
        return false;
    }

    void syncCrestOnMove() {
        if (!crest || !host || !tray) return;
        const BYTE hostA = readHostAlpha();
        if (shouldHideCrest(hostA)) {
            if (IsWindowVisible(crest)) ShowWindow(crest, SW_HIDE);
            lastAligned = 0;
            return;
        }
        syncCrestAlpha(hostA);
        if (!applied || last.segment.host != host || last.segment.tray != tray ||
            last.canvas.w < 16 || last.canvas.h < 16 || last.canvas.padT <= 0) return;

        POINT origin{last.segment.x, last.segment.y};
        if (!ClientToScreen(host, &origin)) return;
        const int cx = origin.x - last.canvas.padL;
        const int cy = origin.y - last.canvas.padT;

        if (IsWindowVisible(crest)) {
            RECT cr{};
            if (!GetWindowRect(crest, &cr) || cr.left != cx || cr.top != cy) {
                SetWindowPos(crest, tray, cx, cy, 0, 0,
                             SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
            }
            return;
        }

        AcquireSRWLockShared(&lock);
        const bool allowShow = latest.show && latest.segment.host == host;
        ReleaseSRWLockShared(&lock);
        if (!allowShow) return;
        RECT layerRect{}, trayRect{}, box{};
        if (!GetWindowRect(host, &layerRect) || !GetWindowRect(tray, &trayRect) ||
            !EqualRect(&layerRect, &trayRect)) return;
        if (traySegment(tray, box) &&
            box.left == origin.x && box.top == origin.y &&
            (box.right - box.left) == last.segment.w &&
            (box.bottom - box.top) == last.segment.h) {
            lastAligned = GetTickCount64();
            SetWindowPos(crest, tray, cx, cy, last.canvas.w, last.canvas.h,
                         SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
        }
    }

    void positionChanged() {
        if (busy || !host || !tray) return;
        busy = true;
        syncCrestOnMove();
        order();
        busy = false;
        post(host);
    }

    void refresh() {
        queued.store(false);
        if (busy || !host || !tray) return;
        AcquireSRWLockShared(&lock);
        const LayerFrame f = latest;
        ReleaseSRWLockShared(&lock);
        busy = true;
        const auto& s = f.segment;
        const auto& cv = f.canvas;
        RECT box{}, layerRect{}, trayRect{};
        POINT origin{s.x, s.y};
        const bool aligned = s.host == host && s.tray == tray &&
            GetWindowRect(host, &layerRect) && GetWindowRect(tray, &trayRect) &&
            EqualRect(&layerRect, &trayRect) && ClientToScreen(host, &origin);
        const bool haveBox = aligned && traySegment(tray, box);
        const bool match = haveBox && box.left == origin.x && box.top == origin.y &&
            (box.right - box.left) == s.w && (box.bottom - box.top) == s.h;
        const BYTE hostA = readHostAlpha();
        const bool visible = crest && f.show && cv.padT > 0 && aligned && !shouldHideCrest(hostA);
        const auto now = GetTickCount64();
        if (match) syncLayerRgn(f);
        const bool hold = visible && !haveBox && lastAligned && now - lastAligned <= 45 &&
                          last.segment.host == s.host && last.segment.w == s.w &&
                          last.segment.h == s.h && IsWindowVisible(crest);
        if (match && visible) {
            syncCrestAlpha(hostA);
            lastAligned = now;
            const int cx = origin.x - cv.padL;
            const int cy = origin.y - cv.padT;
            RECT r{};
            if (!IsWindowVisible(crest) || !GetWindowRect(crest, &r) ||
                r.left != cx || r.top != cy ||
                r.right - r.left != cv.w || r.bottom - r.top != cv.h) {
                SetWindowPos(crest, tray, cx, cy, cv.w, cv.h,
                             SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
            }
        } else if (!hold && crest && IsWindowVisible(crest)) {
            lastAligned = 0;
            ShowWindow(crest, SW_HIDE);
        }
        order();
        busy = false;
    }

    void shutdown(bool restore) {
        busy = true;
        g_hookHost.store(nullptr, std::memory_order_release);
        g_activeLayer.store(nullptr, std::memory_order_release);
        g_hookCrest.store(nullptr, std::memory_order_release);
        g_hookTray.store(nullptr, std::memory_order_release);
        g_cloakSince.store(0, std::memory_order_release);
        g_hostAlpha.store(255, std::memory_order_release);
        g_crestAlpha.store(255, std::memory_order_release);
        if (start) RemoveWindowSubclass(start, watch, UINT_PTR(this));
        if (tray) RemoveWindowSubclass(tray, watch, UINT_PTR(this));
        if (crest) DestroyWindow(crest);
        crest = nullptr;
        RECT box{}, bounds{};
        if (restore && applied && original && traySegment(tray, box) && GetWindowRect(host, &bounds) &&
            OffsetRect(&box, -bounds.left, -bounds.top) && EqualRect(&box, &originalBox)) {
            HRGN live = CreateRectRgn(0, 0, 0, 0);
            if (live && readDockRegion(host, live) >= SIMPLEREGION &&
                EqualRgn(live, applied) && !EqualRgn(original, applied)) apply(clone(original));
            drop(live);
        }
        drop(original);
        drop(applied);
        host = tray = start = nullptr;
        busy = false;
    }

    static LRESULT CALLBACK proc(HWND w, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR data) {
        auto& self = *reinterpret_cast<DockLayer*>(data);
        if (msg == layerOpen) {
            if (self.host) return LRESULT(self.crest);
            HWND bar = FindWindowW(L"Shell_TrayWnd", nullptr);
            if (!owned(bar) || GetWindowThreadProcessId(bar, nullptr) != GetCurrentThreadId()) return 0;
            self.host = w;
            self.tray = bar;
            const BYTE initA = self.readHostAlpha();
            self.crest = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP | WS_EX_TRANSPARENT | WS_EX_LAYERED |
                WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TOPMOST, L"STATIC", L"",
                WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
            if (!self.crest || !SetLayeredWindowAttributes(self.crest, 0, initA, LWA_ALPHA) ||
                !SetWindowSubclass(bar, watch, UINT_PTR(&self), data)) {
                self.shutdown(false);
                return 0;
            }
            g_hostAlpha.store(initA, std::memory_order_release);
            g_crestAlpha.store(initA, std::memory_order_release);
            g_hookTray.store(self.tray, std::memory_order_release);
            g_hookCrest.store(self.crest, std::memory_order_release);
            g_activeLayer.store(&self, std::memory_order_release);
            g_hookHost.store(self.host, std::memory_order_release);
            self.positionChanged();
            return LRESULT(self.crest);
        }
        if (msg == layerUpdate) { self.refresh(); return 0; }
        if (msg == layerClose) { self.shutdown(true); return 0; }
        if (msg == WM_NCDESTROY) self.shutdown(false);
        auto result = DefSubclassProc(w, msg, wp, lp);
        if (msg == WM_WINDOWPOSCHANGING && !self.busy && self.tray && IsWindowVisible(self.tray)) {
            HWND floor = self.crest && IsWindowVisible(self.crest) ? self.crest : self.tray;
            guardBelow(reinterpret_cast<WINDOWPOS*>(lp), floor);
        }
        if (msg == WM_WINDOWPOSCHANGED || msg == WM_SHOWWINDOW || msg == WM_STYLECHANGED) {
            if (!self.busy) {
                self.positionChanged();
                wakeWorker();
            }
        } else if (msg == WM_SETCURSOR || msg == WM_MOUSEMOVE) {
            const auto now = GetTickCount64();
            if (now - self.lastStackCheck >= 120) {
                self.lastStackCheck = now;
                self.checkStack();
            }
            wakeWorkerIfSleeping();
        }
        return result;
    }

public:
    void onHostAlphaChanged(BYTE alpha) {
        if (busy || !crest || !host || !tray) return;
        if (alpha == 0) {
            if (IsWindowVisible(crest)) {
                busy = true;
                ShowWindow(crest, SW_HIDE);
                lastAligned = 0;
                busy = false;
            }
            return;
        }
        if (IsWindowVisible(crest)) return;
        busy = true;
        syncCrestOnMove();
        order();
        busy = false;
    }
    HWND attach(HWND w) {
        if (!owned(w) || !WindhawkUtils::SetWindowSubclassFromAnyThread(w, proc, DWORD_PTR(this)))
            return nullptr;
        attached = w;
        return HWND(SendMessageW(w, layerOpen, 0, 0));
    }
    void submit(const LayerFrame& f) {
        if (!attached) return;
        AcquireSRWLockExclusive(&lock);
        latest = f;
        ReleaseSRWLockExclusive(&lock);
        post(attached);
    }
    void detach() {
        if (attached && owned(attached)) {
            SendMessageW(attached, layerClose, 0, 0);
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(attached, proc);
        }
        attached = nullptr;
        queued.store(false);
        latest = {};
    }
};

BOOL WINAPI SetLayeredWindowAttributes_Hook(HWND hwnd, COLORREF crKey, BYTE bAlpha, DWORD dwFlags) {
    const BOOL ok = SetLayeredWindowAttributes_Orig(hwnd, crKey, bAlpha, dwFlags);
    if (ok && (dwFlags & LWA_ALPHA) && hwnd) {
        if (hwnd == g_hookHost.load(std::memory_order_relaxed)) {
            const BYTE prev = g_hostAlpha.exchange(bAlpha, std::memory_order_acq_rel);
            HWND crest = g_hookCrest.load(std::memory_order_acquire);
            if (crest && IsWindow(crest)) {
                SetLayeredWindowAttributes_Orig(crest, 0, bAlpha, LWA_ALPHA);
                g_crestAlpha.store(bAlpha, std::memory_order_release);
                if (GetWindowThreadProcessId(crest, nullptr) == GetCurrentThreadId()) {
                    if (DockLayer* dl = g_activeLayer.load(std::memory_order_acquire)) {
                        dl->onHostAlphaChanged(bAlpha);
                    }
                } else if (bAlpha == 0) {
                    if (IsWindowVisible(crest)) ShowWindowAsync(crest, SW_HIDE);
                    PostMessageW(hwnd, layerUpdate, 0, 0);
                } else if (prev == 0 || !IsWindowVisible(crest)) {
                    PostMessageW(hwnd, layerUpdate, 0, 0);
                }
            }
            if ((prev == 0) != (bAlpha == 0) || (prev == 255 && bAlpha < 255) || (prev < 255 && bAlpha == 255)) {
                wakeWorker();
            }
        } else {
            for (int k = 0; k < kMaxMenuSlots; ++k) {
                if (hwnd == g_menuHwndFast[k].load(std::memory_order_relaxed)) {
                    const BYTE prevA = g_menuLastAlpha[k].exchange(bAlpha, std::memory_order_acq_rel);
                    HWND gh = g_menuGlassFast[k].load(std::memory_order_acquire);
                    if (bAlpha == 0) {
                        g_menuFadingOut[k].store(true, std::memory_order_release);
                        if (gh && IsWindow(gh)) {
                            SetLayeredWindowAttributes_Orig(gh, 0, 0, LWA_ALPHA);
                            if (IsWindowVisible(gh)) {
                                if (GetWindowThreadProcessId(gh, nullptr) == GetCurrentThreadId())
                                    ShowWindow(gh, SW_HIDE);
                                else
                                    ShowWindowAsync(gh, SW_HIDE);
                            }
                        }
                    } else {
                        if (bAlpha >= 250 || bAlpha > prevA) {
                            g_menuFadingOut[k].store(false, std::memory_order_release);
                        } else if (bAlpha < prevA) {
                            g_menuFadingOut[k].store(true, std::memory_order_release);
                        }
                        if (gh && IsWindow(gh)) {
                            SetLayeredWindowAttributes_Orig(gh, 0, bAlpha, LWA_ALPHA);
                        }
                    }
                    break;
                }
            }
        }
    }
    return ok;
}

HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd, DWORD dwAttribute, LPCVOID pvAttribute, DWORD cbAttribute);
BOOL WINAPI SetWindowCompositionAttribute_Hook(HWND hwnd, WinCompAttrData* data);

constexpr char menuOptics[] = R"HLSL(
cbuffer MenuSettings : register(b0) {
    float2 canvasSize; float dpi; float radius;
    float4 boxRect;
    float4 optics1;
    float4 optics2;
    float4 pointer;
    float4 inputInfo;
};
Texture2D<float4> scene : register(t0);
Texture2D<float> labelMask : register(t1);
SamplerState linearClamp : register(s0);

float4 vs(uint n : SV_VertexID) : SV_Position {
    float2 uv = float2((n << 1) & 2, n & 2);
    return float4(uv * float2(2, -2) + float2(-1, 1), 0, 1);
}
float sdRoundBox(float2 p, float2 b, float r) {
    float2 q = abs(p) - b + r;
    return length(max(q, 0.0)) + min(max(q.x, q.y), 0.0) - r;
}
float3 sampleScene(float2 pxPos, float lod) {
    return scene.SampleLevel(linearClamp, (pxPos + inputInfo.zw) / inputInfo.xy, lod).rgb;
}
float3 sampleCrystalRGB(float2 pxPos, float2 dir, float dShift, float lod, float blurAmt) {
    float3 rgb;
    if (dShift > 0.05) {
        rgb.r = sampleScene(pxPos - dir * dShift, lod).r;
        rgb.g = sampleScene(pxPos, lod).g;
        rgb.b = sampleScene(pxPos + dir * dShift, lod).b;
    } else {
        rgb = sampleScene(pxPos, lod);
    }
    if (blurAmt < 0.65) {
        float3 soft = sampleScene(pxPos + float2(1.2, 1.2) * dpi, lod);
        rgb = lerp(rgb, soft, 0.14);
    }
    return rgb;
}
float4 ps(float4 pos : SV_Position) : SV_Target {
    float2 p = pos.xy;
    float2 center = 0.5 * (boxRect.xy + boxRect.zw);
    float2 halfSize = max(float2(4.0, 4.0), 0.5 * (boxRect.zw - boxRect.xy));
    float r = min(radius, min(halfSize.x, halfSize.y));
    float2 rel = p - center;
    float sd = sdRoundBox(rel, halfSize, r);

    if (sd >= 0.5) return float4(0.0, 0.0, 0.0, 0.0);

    bool darkTint = (optics2.z > 0.5);
    float refractScale = optics1.x;
    float dispScale = optics1.y;
    float rimScale = optics1.z;
    float blurLod = optics1.w;
    float tintAmt = optics2.x;
    bool labelsReady = optics2.y > 0.5;
    float sourceReady = optics2.w;

    float cov = saturate(0.5 - sd);

    float minHalf = min(halfSize.x, halfSize.y);
    float depth = max(0.0, -sd);
    float2 dPos = max(halfSize - rel, 0.25);
    float2 dNeg = max(halfSize + rel, 0.25);
    float2 pPos = minHalf / dPos; pPos *= pPos; pPos *= pPos;
    float2 pNeg = minHalf / dNeg; pNeg *= pNeg; pNeg *= pNeg;
    float2 rawField = pPos - pNeg;
    float fieldLen = length(rawField);
    float2 nSmooth = (fieldLen > 1e-6) ? (rawField / fieldLen) : float2(0.0, 0.0);
    float centerFade = fieldLen / sqrt(fieldLen * fieldLen + 1.25);
    float2 qC = abs(rel) - halfSize + r;
    float2 outC = max(qC, 0.0);
    float cLen = length(outC);
    float2 nCorner = (cLen > 0.001) ? (sign(rel) * (outC / cLen)) : nSmooth;
    float cornerW = smoothstep(0.0, max(1.0, r * 0.65), cLen);
    float2 n = (fieldLen > 1e-6 || cLen > 0.001) ? normalize(lerp(nSmooth, nCorner, cornerW)) : float2(0.0, -1.0);

    float rimThick = min(22.0 * dpi, minHalf * 0.44);
    float edge = saturate(1.0 - depth / max(1.0, rimThick));
    float bend = edge * edge * sqrt(edge);
    float maxRefract = min(25.0 * dpi, minHalf * 0.56) * refractScale;
    float dispDelta = 2.6 * dpi * refractScale * dispScale;

    float2 uVec = rel / halfSize;
    float r2 = dot(uVec, uVec);
    float u = saturate(depth / max(1.0, minHalf));
    float shoulder = 4.0 * u * (1.0 - u);
    shoulder = shoulder * sqrt(shoulder);
    float maxPull = min(46.0 * dpi, minHalf * 0.68);
    float innerPull = shoulder * centerFade * min(depth * 0.96, maxPull) * refractScale;
    float2 centerBow = uVec * (1.0 - saturate(r2 * 0.55)) * (min(22.0 * dpi, minHalf * 0.20) * refractScale);

    float2 deltaCur = (p - pointer.xy) / max(52.0 * dpi, 1.0);
    float focus = pointer.z * exp2(-dot(deltaCur, deltaCur) * 0.65);

    float2 samplePos = p + centerBow + n * innerPull - n * (bend * maxRefract)
                       - deltaCur * (focus * 5.0 * dpi * refractScale);

    float2 prismDir = normalize(n * (bend + 0.25 * shoulder * centerFade + 0.10) + uVec * 0.35 + float2(1e-5, 0.0));
    float dShift = (bend + 0.88 * shoulder * centerFade + 0.22 * saturate(r2)) * dispDelta;
    float effLod = max(0.0, blurLod * (1.0 - 0.55 * bend));

    float3 rgb;
    if (sourceReady > 0.5) {
        rgb = sampleCrystalRGB(samplePos, prismDir, dShift, effLod, blurLod);
        float luma = dot(rgb, float3(0.2126, 0.7152, 0.0722));
        rgb = saturate(lerp(luma.xxx, rgb, 1.18 + 0.08 * bend));
    } else {
        rgb = darkTint ? float3(0.09, 0.09, 0.09) : float3(0.88, 0.88, 0.88);
    }

    float keep = darkTint ? lerp(0.92, 0.56, tintAmt) : lerp(0.96, 0.72, tintAmt);
    rgb = rgb * keep + (darkTint ? 10.0 : 15.0) / 255.0;

    float dotTL = max(0.0, dot(n, float2(-0.64, -0.77)));
    float dotBR = max(0.0, dot(n, float2( 0.64,  0.77)));
    float rimWidth = 1.65 * dpi;
    float rimBand = saturate(1.0 - depth / max(1.0, rimWidth));
    float fresnel = (edge * edge * edge) * 0.075;
    float dotTL2 = dotTL * dotTL;
    float specTL = (dotTL2 * dotTL2) * rimBand * 0.58;
    float specBR = (dotBR * dotBR * dotBR) * rimBand * 0.26;

    float tirBand = saturate(1.0 - abs(depth - 2.2 * dpi) / max(1.0 * dpi, 1.8 * dpi));
    float darkRim = saturate(1.0 - depth / max(1.0 * dpi, 1.3 * dpi)) * max(0.0, n.y * 0.85) * 0.035
                  + tirBand * (darkTint ? 0.024 : 0.016);

    float ptrGlow = focus * (0.065 + 0.36 * rimBand + 0.08 * bend);
    float gloss = (specTL + specBR + fresnel + ptrGlow) * rimScale;
    float shade = darkRim * (90.0 / 255.0) * rimScale;
    float3 baseGlass = saturate(rgb + gloss.xxx - shade.xxx);

    if (labelsReady && sourceReady > 0.5) {
        float coverage = labelMask.Load(int3(int2(p - boxRect.xy), 0));
        float bgLuma = dot(baseGlass, float3(0.2126, 0.7152, 0.0722));
        float contrast = smoothstep(0.42, 0.85, bgLuma);
        baseGlass *= 1.0 - 0.78 * contrast * coverage;
    }

    float alpha = (sourceReady > 0.5) ? cov : (cov * 0.88);
    return float4(baseGlass * alpha, alpha);
}
)HLSL";

bool makeMenuLabelMask(const RGBQUAD* src, int sw, int sh, int x0, int y0,
                       BYTE* mask, int w, int h, UINT dpi, bool jumpList) {
    if (!src || !mask || w < 32 || h < 32 || w > 4096 || h > 2160 || w * h > 2097152 ||
        sw < 1 || sh < 1 || x0 < 0 || y0 < 0 || sw > w - x0 || sh > h - y0) return false;
    const auto dip = [dpi](int n) { return MulDiv(n, int(std::clamp(dpi, 96u, 384u)), 96); };
    const int radius = dip(2), offset = dip(1);
    const int edge = dip(4), maxStroke = dip(11), maxGap = dip(6);
    const int minWord = dip(10);
    const int count = w * h;
    memset(mask, 0, count);
    int clear = 0, strokes = 0;
    for (int y = 0; y < sh; ++y) {
        const RGBQUAD* line = src + y * sw;
        BYTE* dst = mask + (y + y0) * w + x0;
        if (y + y0 < edge || y + y0 >= h - edge) continue;
        for (int x = 0; x < sw; ++x) {
            const auto& p = line[x];
            const int a = p.rgbReserved;
            const int hi = std::max({p.rgbRed, p.rgbGreen, p.rgbBlue});
            if (hi > a + 4) continue;
            clear += a < 64;
            if (x + x0 < edge || x + x0 >= w - edge) continue;
            const int lo = std::min({p.rgbRed, p.rgbGreen, p.rgbBlue});
            if (lo >= 48 && lo * 4 >= a * 3 && hi - lo <= 38) dst[x] = BYTE(lo);
        }

        int first = -1, last = 0, runs = 0;
        auto finishWord = [&] {
            if (first < 0) return;
            const bool icon = jumpList && first + x0 >= dip(12) && first + x0 < dip(25);
            if (icon || runs < 2 || last - first < minWord) {
                memset(dst + first, 0, last - first);
            } else {
                strokes += runs;
            }
            first = -1;
            runs = 0;
        };
        for (int x = 0; x < sw;) {
            if (!dst[x]) { ++x; continue; }
            const int start = x;
            while (x < sw && dst[x]) ++x;
            if (x - start > maxStroke) {
                memset(dst + start, 0, x - start);
                continue;
            }
            if (first >= 0 && start - last > maxGap) finishWord();
            if (first < 0) first = start;
            last = x;
            ++runs;
        }
        finishWord();
    }
    if (strokes < 4 || clear < sw * sh / 32 || clear == 0) return false;

    std::unique_ptr<BYTE[]> temp(new (std::nothrow) BYTE[count]());
    if (!temp) return false;
    const int norm = (radius + 1) * (radius + 1);
    for (int y = edge; y < h - edge; ++y) {
        const BYTE* row = mask + y * w;
        for (int x = edge; x < w - edge; ++x) {
            int sum = 0;
            for (int k = -radius; k <= radius; ++k)
                sum += row[x + k] * (radius + 1 - std::abs(k));
            temp[y * w + x] = BYTE((sum + norm / 2) / norm);
        }
    }
    for (int y = edge; y < h - edge; ++y) {
        for (int x = edge; x < w - edge; ++x) {
            int sum = 0;
            for (int k = -radius - offset; k <= radius; ++k) {
                const int weight = std::max(0, radius + 1 - std::abs(k)) +
                                   std::max(0, radius + 1 - std::abs(k + offset));
                sum += temp[(y + k) * w + x] * weight;
            }
            mask[y * w + x] = BYTE(std::min(255, (sum * 3 + norm) / (2 * norm)));
        }
    }
    return true;
}

std::unique_ptr<BYTE[]> readMenuLabels(HWND menu, const RECT& mr, UINT dpi, bool jumpList) {
    const int w = mr.right - mr.left, h = mr.bottom - mr.top;
    RECT client{}, live{};
    POINT origin{};
    if (w < 32 || h < 32 || w > 4096 || h > 2160 || w * h > 2097152 ||
        !owned(menu) || !IsWindowVisible(menu) || !GetWindowRect(menu, &live) ||
        !EqualRect(&live, &mr) || !GetClientRect(menu, &client) || !ClientToScreen(menu, &origin))
        return {};
    const int sw = client.right, sh = client.bottom;
    const int x0 = origin.x - mr.left, y0 = origin.y - mr.top;
    if (sw < 1 || sh < 1 || x0 < 0 || y0 < 0 || sw > w - x0 || sh > h - y0) return {};

    HDC dc = GetDC(menu);
    if (!dc) return {};
    HDC mem = CreateCompatibleDC(dc);
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), sw, -sh, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
    void* bits = nullptr;
    HBITMAP bmp = mem ? CreateDIBSection(mem, &info, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
    HGDIOBJ old = bmp ? SelectObject(mem, bmp) : nullptr;
    const bool read = old && bits && BitBlt(mem, 0, 0, sw, sh, dc, 0, 0, SRCCOPY) && GdiFlush();
    ReleaseDC(menu, dc);
    std::unique_ptr<BYTE[]> result;
    if (read) {
        result.reset(new (std::nothrow) BYTE[w * h]);
        if (result && !makeMenuLabelMask(static_cast<const RGBQUAD*>(bits), sw, sh, x0, y0,
                                         result.get(), w, h, dpi, jumpList)) result.reset();
    }
    if (old) SelectObject(mem, old);
    if (bmp) DeleteObject(bmp);
    if (mem) DeleteDC(mem);
    return result;
}

struct MenuSlot {
    static constexpr int kJumpList = 0;
    static constexpr int kStartMenu = 1;
    static constexpr int kContextBase = 2;

    HWND menuHwnd{};
    HWND glassHwnd{};
    bool subclassed = false;
    HWND savedHwnd{};
    bool accentSaved = false;
    bool nativeGlassModified = false;
    AccentPolicy savedAccent{};
    bool visible = false;
    bool readyToShow = false;
    RECT menuRect{};
    UINT dpi = 96;
    UINT cornerPref = 0;
    int pad = 4;
    std::unique_ptr<uint32_t[]> capPixels;
    int capX{}, capY{}, capW{}, capH{};
    uint64_t capGen = 0;
    ULONGLONG capTime = 0;
    ULONGLONG armedTime = 0;

    std::atomic<uint64_t> labelPaint{0};
};

SRWLOCK g_menuLock = SRWLOCK_INIT;
MenuSlot g_menuSlots[kMaxMenuSlots];

bool isMenuKindEnabled(int slotIdx) {
    if (!g_menuRendererReady.load(std::memory_order_acquire)) return false;
    if (slotIdx == MenuSlot::kJumpList) return g_jumpListGlass.load(std::memory_order_acquire);
    if (slotIdx == MenuSlot::kStartMenu) return g_startMenuGlass.load(std::memory_order_acquire);
    if (slotIdx >= MenuSlot::kContextBase && slotIdx < kMaxMenuSlots)
        return g_contextMenuGlass.load(std::memory_order_acquire);
    return false;
}

int menuSlotForWindow(HWND hwnd, bool allowContextClaim) {
    if (!hwnd || !owned(hwnd)) return -1;
    wchar_t cls[48]{};
    if (!GetClassNameW(hwnd, cls, 48)) return -1;
    if (!wcscmp(cls, L"SIBJumpView")) return MenuSlot::kJumpList;
    if (!wcscmp(cls, L"DV2ControlHost")) return MenuSlot::kStartMenu;
    if (!wcscmp(cls, L"#32768")) {
        if (!allowContextClaim) return -1;
        AcquireSRWLockShared(&g_menuLock);
        int found = -1;
        int freeIdx = -1;
        for (int k = MenuSlot::kContextBase; k < kMaxMenuSlots; ++k) {
            if (g_menuSlots[k].menuHwnd == hwnd) { found = k; break; }
            if (freeIdx < 0 && (!g_menuSlots[k].menuHwnd || !IsWindow(g_menuSlots[k].menuHwnd))) {
                freeIdx = k;
            }
        }
        if (found < 0 && freeIdx < 0) {
            for (int k = MenuSlot::kContextBase; k < kMaxMenuSlots; ++k) {
                if (!g_menuSlots[k].visible) { freeIdx = k; break; }
            }
        }
        ReleaseSRWLockShared(&g_menuLock);
        return found >= 0 ? found : freeIdx;
    }
    return -1;
}

void setMenuNativeGlassDisabled(MenuSlot& slot, HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    bool needRead = false;
    AcquireSRWLockExclusive(&g_menuLock);
    if (slot.savedHwnd != hwnd) {
        slot.savedHwnd = hwnd;
        slot.accentSaved = false;
        slot.savedAccent = {};
    }
    needRead = !slot.accentSaved;
    slot.nativeGlassModified = true;
    ReleaseSRWLockExclusive(&g_menuLock);
    if (needRead) {
        AccentPolicy cur{};
        if (tryReadWindowAccent(hwnd, cur)) {
            AcquireSRWLockExclusive(&g_menuLock);
            if (slot.savedHwnd == hwnd && !slot.accentSaved) {
                slot.savedAccent = cur;
                slot.accentSaved = true;
            }
            ReleaseSRWLockExclusive(&g_menuLock);
        }
    }
    if (SetWindowCompositionAttribute_Orig) {
        AccentPolicy cleared{};
        cleared.accentState = 0;
        WinCompAttrData d{19, &cleared, sizeof(cleared)};
        SetWindowCompositionAttribute_Orig(hwnd, &d);
    }
    MARGINS m{-1, -1, -1, -1};
    DwmExtendFrameIntoClientArea(hwnd, &m);
    const COLORREF noneBorder = DWMWA_COLOR_NONE;
    const BOOL noTrans = TRUE;
    if (DwmSetWindowAttribute_Orig) {
        DwmSetWindowAttribute_Orig(hwnd, DWMWA_BORDER_COLOR, &noneBorder, sizeof(noneBorder));
        DwmSetWindowAttribute_Orig(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &noTrans, sizeof(noTrans));
    } else {
        DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &noneBorder, sizeof(noneBorder));
        DwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &noTrans, sizeof(noTrans));
    }
}

void clearMenuGlassFrameOnHide(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    MARGINS m{0, 0, 0, 0};
    DwmExtendFrameIntoClientArea(hwnd, &m);
}

void restoreMenuNativeGlass(HWND hwnd, bool modified, bool hadSaved, const AccentPolicy& saved) {
    if (!modified || !hwnd || !IsWindow(hwnd)) return;
    MARGINS m{0, 0, 0, 0};
    DwmExtendFrameIntoClientArea(hwnd, &m);
    if (SetWindowCompositionAttribute_Orig) {
        AccentPolicy ap = hadSaved ? saved : AccentPolicy{4, 2, isSystemLightTheme() ? 0xCCF3F3F3u : 0xCC1E1E1Eu, 0};
        WinCompAttrData d{19, &ap, sizeof(ap)};
        SetWindowCompositionAttribute_Orig(hwnd, &d);
    }
    const COLORREF defBorder = DWMWA_COLOR_DEFAULT;
    const BOOL noTrans = FALSE;
    if (DwmSetWindowAttribute_Orig) {
        DwmSetWindowAttribute_Orig(hwnd, DWMWA_BORDER_COLOR, &defBorder, sizeof(defBorder));
        DwmSetWindowAttribute_Orig(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &noTrans, sizeof(noTrans));
    } else {
        DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &defBorder, sizeof(defBorder));
        DwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &noTrans, sizeof(noTrans));
    }
}

bool rectsOverlapSubstantially(const RECT& a, const RECT& b) {
    RECT inter{};
    if (!IntersectRect(&inter, &a, &b)) return false;
    const int iw = inter.right - inter.left;
    const int ih = inter.bottom - inter.top;
    return iw > 24 && ih > 24;
}

void captureMenuBackdrop(MenuSlot& slot, int slotIdx, HWND hwnd, const RECT& targetRc) {
    const int mw = targetRc.right - targetRc.left;
    const int mh = targetRc.bottom - targetRc.top;
    if (mw < 32 || mh < 32 || mw > 3840 || mh > 2160) return;

    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    RECT monRc{0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
    if (HMONITOR hm = MonitorFromRect(&targetRc, MONITOR_DEFAULTTONEAREST)) {
        if (GetMonitorInfoW(hm, &mi)) monRc = mi.rcMonitor;
    }
    const int x0 = std::max(int(monRc.left), int(targetRc.left) - 180);
    const int y0 = std::max(int(monRc.top), int(targetRc.top) - 180);
    const int x1 = std::min(int(monRc.right), int(targetRc.right) + 180);
    const int y1 = std::min(int(monRc.bottom), int(targetRc.bottom) + 60);
    const int cw = x1 - x0;
    const int ch = y1 - y0;
    if (cw < 32 || ch < 32 || cw > 4096 || ch > 2160) return;

    auto setCloak = [](HWND w, BOOL on) {
        if (DwmSetWindowAttribute_Orig)
            DwmSetWindowAttribute_Orig(w, DWMWA_CLOAK, &on, sizeof(on));
        else
            DwmSetWindowAttribute(w, DWMWA_CLOAK, &on, sizeof(on));
    };

    HWND cloakedList[kMaxMenuSlots]{};
    int cloakedCount = 0;
    bool flushed = false;

    HWND selfGlass = g_menuGlassFast[slotIdx].load(std::memory_order_acquire);
    if (selfGlass && IsWindow(selfGlass) && IsWindowVisible(selfGlass)) {
        ShowWindow(selfGlass, SW_HIDE);
        flushed = true;
    }
    if (hwnd && IsWindow(hwnd) && IsWindowVisible(hwnd) && !isWindowCloaked(hwnd)) {
        setCloak(hwnd, TRUE);
        cloakedList[cloakedCount++] = hwnd;
        flushed = true;
    }
    for (int k = 0; k < kMaxMenuSlots; ++k) {
        if (k == slotIdx) continue;
        HWND om = g_menuHwndFast[k].load(std::memory_order_acquire);
        HWND og = g_menuGlassFast[k].load(std::memory_order_acquire);
        const bool sameContextGroup = (slotIdx >= MenuSlot::kContextBase && k >= MenuSlot::kContextBase);
        bool exclude = !sameContextGroup;
        if (sameContextGroup && om && IsWindow(om) && IsWindowVisible(om) && !isWindowCloaked(om)) {
            RECT orRc{};
            if (GetWindowRect(om, &orRc) && rectsOverlapSubstantially(orRc, targetRc)) {
                exclude = true;
            }
        }
        if (!exclude) continue;
        if (og && IsWindow(og) && IsWindowVisible(og)) {
            ShowWindow(og, SW_HIDE);
            flushed = true;
        }
        if (om && IsWindow(om) && IsWindowVisible(om) && !isWindowCloaked(om) && cloakedCount < kMaxMenuSlots) {
            setCloak(om, TRUE);
            cloakedList[cloakedCount++] = om;
            flushed = true;
        }
    }
    if (flushed) DwmFlush();

    HDC screen = GetDC(nullptr);
    HDC memDc = screen ? CreateCompatibleDC(screen) : nullptr;
    HBITMAP dib = nullptr;
    void* bits = nullptr;
    if (memDc) {
        BITMAPINFO bmi{};
        bmi.bmiHeader = {sizeof(BITMAPINFOHEADER), cw, -ch, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
        dib = CreateDIBSection(memDc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    }
    std::unique_ptr<uint32_t[]> buf;
    bool ok = false;
    if (memDc && dib && bits) {
        HGDIOBJ old = SelectObject(memDc, dib);
        if (BitBlt(memDc, 0, 0, cw, ch, screen, x0, y0, SRCCOPY)) {
            GdiFlush();
            buf.reset(new(std::nothrow) uint32_t[size_t(cw) * ch]);
            if (buf) {
                const auto* src = static_cast<const uint32_t*>(bits);
                const size_t n = size_t(cw) * ch;
                for (size_t i = 0; i < n; ++i) buf[i] = src[i] | 0xFF000000u;
                ok = true;
            }
        }
        SelectObject(memDc, old);
    }
    if (dib) DeleteObject(dib);
    if (memDc) DeleteDC(memDc);
    if (screen) ReleaseDC(nullptr, screen);

    for (int i = 0; i < cloakedCount; ++i) {
        if (IsWindow(cloakedList[i])) setCloak(cloakedList[i], FALSE);
    }

    if (ok) {
        AcquireSRWLockExclusive(&g_menuLock);
        if (slot.menuHwnd == hwnd) {
            slot.capPixels = std::move(buf);
            slot.capX = x0; slot.capY = y0; slot.capW = cw; slot.capH = ch;
            ++slot.capGen;
            slot.capTime = GetTickCount64();
        }
        ReleaseSRWLockExclusive(&g_menuLock);
    }
}

bool syncMenuGlassAlpha(HWND menuW, HWND glassW, int slotIdx);

void hideMenuGlassHwnd(HWND glassW) {
    if (!glassW || !IsWindow(glassW)) return;
    if (SetLayeredWindowAttributes_Orig)
        SetLayeredWindowAttributes_Orig(glassW, 0, 0, LWA_ALPHA);
    else
        SetLayeredWindowAttributes(glassW, 0, 0, LWA_ALPHA);
    if (IsWindowVisible(glassW)) ShowWindow(glassW, SW_HIDE);
}

LRESULT CALLBACK menuGlassWndProc(HWND glassW, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR uid, DWORD_PTR data) {
    if (msg == menuSyncMsg) {
        const int slotIdx = int(data);
        if (slotIdx >= 0 && slotIdx < kMaxMenuSlots) {
            MenuSlot& slot = g_menuSlots[slotIdx];
            AcquireSRWLockShared(&g_menuLock);
            HWND mh = slot.menuHwnd;
            const bool show = (slot.glassHwnd == glassW) && slot.visible && slot.readyToShow && isMenuKindEnabled(slotIdx);
            const int pad = slot.pad;
            ReleaseSRWLockShared(&g_menuLock);
            RECT r{};
            if (show && mh && IsWindow(mh) && IsWindowVisible(mh) && !isWindowCloaked(mh) &&
                !g_menuFadingOut[slotIdx].load(std::memory_order_acquire) && GetWindowRect(mh, &r)) {
                const int cw = (r.right - r.left) + pad * 2;
                const int ch = (r.bottom - r.top) + pad * 2;
                if (cw > 32 && ch > 32 && syncMenuGlassAlpha(mh, glassW, slotIdx)) {
                    SetWindowPos(glassW, mh, r.left - pad, r.top - pad, cw, ch,
                                 SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
                } else {
                    hideMenuGlassHwnd(glassW);
                }
            } else {
                hideMenuGlassHwnd(glassW);
            }
        }
        return 0;
    }
    if (msg == WM_CLOSE) {
        DestroyWindow(glassW);
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        RemoveWindowSubclass(glassW, menuGlassWndProc, uid);
    }
    return DefSubclassProc(glassW, msg, wp, lp);
}

void ensureMenuGlassHwndOnUi(MenuSlot& slot, int slotIdx) {
    if (slot.glassHwnd && IsWindow(slot.glassHwnd)) {
        g_menuGlassFast[slotIdx].store(slot.glassHwnd, std::memory_order_release);
        return;
    }
    slot.glassHwnd = CreateWindowExW(
        WS_EX_NOREDIRECTIONBITMAP | WS_EX_TRANSPARENT | WS_EX_LAYERED |
        WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
        L"STATIC", L"", WS_POPUP, 0, 0, 1, 1,
        nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    g_menuGlassFast[slotIdx].store(slot.glassHwnd, std::memory_order_release);
    if (slot.glassHwnd) {
        SetWindowSubclass(slot.glassHwnd, menuGlassWndProc, UINT_PTR(slotIdx + 1), DWORD_PTR(slotIdx));
        const BOOL noTrans = TRUE;
        if (DwmSetWindowAttribute_Orig)
            DwmSetWindowAttribute_Orig(slot.glassHwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &noTrans, sizeof(noTrans));
        else
            DwmSetWindowAttribute(slot.glassHwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &noTrans, sizeof(noTrans));
        if (SetLayeredWindowAttributes_Orig)
            SetLayeredWindowAttributes_Orig(slot.glassHwnd, 0, 0, LWA_ALPHA);
        else
            SetLayeredWindowAttributes(slot.glassHwnd, 0, 0, LWA_ALPHA);
    }
}

bool syncMenuGlassAlpha(HWND menuW, HWND glassW, int slotIdx) {
    if (!glassW || !IsWindow(glassW)) return false;
    BYTE a = 255;
    DWORD fl = 0;
    if (menuW && GetLayeredWindowAttributes(menuW, nullptr, &a, &fl) && (fl & LWA_ALPHA)) {
    } else {
        a = (slotIdx >= 0 && slotIdx < kMaxMenuSlots &&
             g_menuFadingOut[slotIdx].load(std::memory_order_acquire)) ? 0 : 255;
    }
    if (SetLayeredWindowAttributes_Orig)
        SetLayeredWindowAttributes_Orig(glassW, 0, a, LWA_ALPHA);
    else
        SetLayeredWindowAttributes(glassW, 0, a, LWA_ALPHA);
    return a > 0;
}

void armMenuOnUi(MenuSlot& slot, int slotIdx, HWND hwnd, const RECT& r, bool doCapture) {
    g_menuFadingOut[slotIdx].store(false, std::memory_order_release);
    g_menuLastAlpha[slotIdx].store(0, std::memory_order_release);
    setMenuNativeGlassDisabled(slot, hwnd);
    if (doCapture) captureMenuBackdrop(slot, slotIdx, hwnd, r);
    ensureMenuGlassHwndOnUi(slot, slotIdx);
    const UINT dpi = GetDpiForWindow(hwnd);
    UINT cp = 0;
    DwmGetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &cp, sizeof(cp));
    const int pad = std::clamp(int(std::round(4.f * std::clamp(dpi / 96.f, 1.f, 4.f))), 2, 12);
    AcquireSRWLockExclusive(&g_menuLock);
    if (slot.menuHwnd == hwnd) {
        slot.menuRect = r;
        slot.dpi = dpi ? dpi : 96;
        slot.cornerPref = cp;
        slot.pad = pad;
        slot.visible = true;
        slot.armedTime = GetTickCount64();
        if (doCapture) slot.readyToShow = false;
    }
    ReleaseSRWLockExclusive(&g_menuLock);
    g_menuVisibleMask.fetch_or(1 << slotIdx, std::memory_order_acq_rel);
    wakeWorker();
}

LRESULT CALLBACK menuProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR data) {
    const int slotIdx = int(data);
    if (slotIdx < 0 || slotIdx >= kMaxMenuSlots) return DefSubclassProc(hwnd, msg, wp, lp);
    MenuSlot& slot = g_menuSlots[slotIdx];

    if (msg == menuCloseMsg || msg == WM_NCDESTROY) {
        AcquireSRWLockExclusive(&g_menuLock);
        HWND glassW = slot.glassHwnd;
        const bool wasMod = (slot.savedHwnd == hwnd) && slot.nativeGlassModified;
        const bool hadAcc = (slot.savedHwnd == hwnd) && slot.accentSaved;
        const AccentPolicy savedAcc = slot.savedAccent;
        if (slot.savedHwnd == hwnd) slot.nativeGlassModified = false;
        if (slot.menuHwnd == hwnd) {
            slot.glassHwnd = nullptr;
            slot.visible = false;
            slot.readyToShow = false;
            slot.subclassed = false;
            slot.menuHwnd = nullptr;
            slot.capPixels.reset();
            slot.capW = slot.capH = 0;
            g_menuHwndFast[slotIdx].store(nullptr, std::memory_order_release);
            g_menuGlassFast[slotIdx].store(nullptr, std::memory_order_release);
        }
        ReleaseSRWLockExclusive(&g_menuLock);
        g_menuFadingOut[slotIdx].store(false, std::memory_order_release);
        g_menuLastAlpha[slotIdx].store(0, std::memory_order_release);
        g_menuVisibleMask.fetch_and(~(1 << slotIdx), std::memory_order_acq_rel);
        if (glassW && IsWindow(glassW)) DestroyWindow(glassW);
        if (msg == menuCloseMsg) {
            restoreMenuNativeGlass(hwnd, wasMod, hadAcc, savedAcc);
            return 0;
        }
        wakeWorker();
        return DefSubclassProc(hwnd, msg, wp, lp);
    }

    if (msg == menuSyncMsg) {
        if (wp == 1 && isMenuKindEnabled(slotIdx) && IsWindowVisible(hwnd) && !isWindowCloaked(hwnd)) {
            AcquireSRWLockShared(&g_menuLock);
            const bool alreadyArmed = (slot.menuHwnd == hwnd && slot.visible && slot.capPixels);
            ReleaseSRWLockShared(&g_menuLock);
            RECT r{};
            if (!alreadyArmed && GetWindowRect(hwnd, &r)) {
                armMenuOnUi(slot, slotIdx, hwnd, r, true);
                return 0;
            }
        }
        AcquireSRWLockShared(&g_menuLock);
        const bool show = slot.menuHwnd == hwnd && slot.visible && slot.readyToShow && isMenuKindEnabled(slotIdx);
        HWND glassW = slot.glassHwnd;
        const int pad = slot.pad;
        ReleaseSRWLockShared(&g_menuLock);
        if (glassW && IsWindow(glassW)) {
            RECT r{};
            if (show && IsWindowVisible(hwnd) && !isWindowCloaked(hwnd) &&
                !g_menuFadingOut[slotIdx].load(std::memory_order_acquire) && GetWindowRect(hwnd, &r)) {
                const int cw = (r.right - r.left) + pad * 2;
                const int ch = (r.bottom - r.top) + pad * 2;
                if (cw > 32 && ch > 32 && syncMenuGlassAlpha(hwnd, glassW, slotIdx)) {
                    SetWindowPos(glassW, hwnd, r.left - pad, r.top - pad, cw, ch,
                                 SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
                } else {
                    hideMenuGlassHwnd(glassW);
                }
            } else {
                hideMenuGlassHwnd(glassW);
            }
        }
        return 0;
    }

    if (msg == WM_WINDOWPOSCHANGING && lp && isMenuKindEnabled(slotIdx)) {
        const auto* pos = reinterpret_cast<const WINDOWPOS*>(lp);
        if ((pos->flags & SWP_SHOWWINDOW) && !IsWindowVisible(hwnd)) {
            RECT r{};
            GetWindowRect(hwnd, &r);
            if (!(pos->flags & SWP_NOMOVE)) {
                const int rw = r.right - r.left, rh = r.bottom - r.top;
                r.left = pos->x; r.top = pos->y;
                r.right = r.left + rw; r.bottom = r.top + rh;
            }
            if (!(pos->flags & SWP_NOSIZE)) {
                r.right = r.left + pos->cx;
                r.bottom = r.top + pos->cy;
            }
            armMenuOnUi(slot, slotIdx, hwnd, r, true);
        }
    }

    if (msg == WM_SHOWWINDOW) {
        if (!wp) {
            AcquireSRWLockExclusive(&g_menuLock);
            HWND glassW = (slot.menuHwnd == hwnd) ? slot.glassHwnd : nullptr;
            if (slot.menuHwnd == hwnd) {
                slot.visible = false;
                slot.readyToShow = false;
                slot.capPixels.reset();
                slot.capW = slot.capH = 0;
            }
            ReleaseSRWLockExclusive(&g_menuLock);
            g_menuFadingOut[slotIdx].store(false, std::memory_order_release);
            g_menuLastAlpha[slotIdx].store(0, std::memory_order_release);
            g_menuVisibleMask.fetch_and(~(1 << slotIdx), std::memory_order_acq_rel);
            hideMenuGlassHwnd(glassW);
            clearMenuGlassFrameOnHide(hwnd);
            wakeWorker();
        } else if (isMenuKindEnabled(slotIdx)) {
            AcquireSRWLockShared(&g_menuLock);
            const bool needCap = (slot.menuHwnd == hwnd) &&
                                 (!slot.capPixels || (GetTickCount64() - slot.capTime) > 150);
            ReleaseSRWLockShared(&g_menuLock);
            RECT r{};
            if (GetWindowRect(hwnd, &r)) {
                armMenuOnUi(slot, slotIdx, hwnd, r, needCap && !IsWindowVisible(hwnd));
            }
        }
    }

    const LRESULT res = DefSubclassProc(hwnd, msg, wp, lp);
    if (msg == WM_PAINT) slot.labelPaint.fetch_add(1, std::memory_order_release);

    if (msg == WM_WINDOWPOSCHANGED) {
        const bool vis = IsWindowVisible(hwnd) != FALSE && !isWindowCloaked(hwnd) && isMenuKindEnabled(slotIdx);
        RECT r{};
        const bool gotR = vis && GetWindowRect(hwnd, &r);
        HWND glassW = nullptr;
        bool ready = false;
        bool needArmCap = false;
        int pad = 4;
        bool sizeChanged = false;
        AcquireSRWLockExclusive(&g_menuLock);
        if (slot.menuHwnd == hwnd) {
            glassW = slot.glassHwnd;
            if (!vis || !gotR) {
                slot.visible = false;
                slot.readyToShow = false;
                slot.capPixels.reset();
                slot.capW = slot.capH = 0;
            } else {
                const int oldW = slot.menuRect.right - slot.menuRect.left;
                const int oldH = slot.menuRect.bottom - slot.menuRect.top;
                const int newW = r.right - r.left;
                const int newH = r.bottom - r.top;
                sizeChanged = (oldW != newW || oldH != newH ||
                               slot.menuRect.left != r.left || slot.menuRect.top != r.top);
                needArmCap = (!slot.capPixels && newW >= 32 && newH >= 32);
                slot.menuRect = r;
                slot.visible = true;
                ready = slot.readyToShow;
                pad = slot.pad;
            }
        }
        ReleaseSRWLockExclusive(&g_menuLock);
        if (!vis) {
            g_menuFadingOut[slotIdx].store(false, std::memory_order_release);
            g_menuLastAlpha[slotIdx].store(0, std::memory_order_release);
            g_menuVisibleMask.fetch_and(~(1 << slotIdx), std::memory_order_acq_rel);
            hideMenuGlassHwnd(glassW);
            clearMenuGlassFrameOnHide(hwnd);
            wakeWorker();
        } else if (gotR) {
            const bool fadingOut = g_menuFadingOut[slotIdx].load(std::memory_order_acquire);
            if (needArmCap && !fadingOut) {
                armMenuOnUi(slot, slotIdx, hwnd, r, true);
            } else {
                g_menuVisibleMask.fetch_or(1 << slotIdx, std::memory_order_acq_rel);
                if (glassW && IsWindow(glassW) && ready) {
                    const int cw = (r.right - r.left) + pad * 2;
                    const int ch = (r.bottom - r.top) + pad * 2;
                    if (cw > 32 && ch > 32 && syncMenuGlassAlpha(hwnd, glassW, slotIdx)) {
                        SetWindowPos(glassW, hwnd, r.left - pad, r.top - pad, cw, ch,
                                     SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
                    } else {
                        hideMenuGlassHwnd(glassW);
                    }
                }
                if (!fadingOut && (sizeChanged || !ready || (glassW && !IsWindowVisible(glassW)))) wakeWorker();
            }
        }
    }
    return res;
}

void trackMenuWindow(HWND hwnd, int slotIdx) {
    if (slotIdx < 0 || slotIdx >= kMaxMenuSlots || !hwnd || !owned(hwnd) || !IsWindow(hwnd)) return;
    if (!isMenuKindEnabled(slotIdx)) return;
    MenuSlot& slot = g_menuSlots[slotIdx];
    HWND prevHwnd = nullptr;
    bool needAttach = false;
    AcquireSRWLockExclusive(&g_menuLock);
    if (slot.menuHwnd != hwnd) {
        if (slot.menuHwnd && slot.subclassed) prevHwnd = slot.menuHwnd;
        slot.menuHwnd = hwnd;
        slot.subclassed = false;
        slot.visible = false;
        slot.readyToShow = false;
        if (slot.savedHwnd != hwnd) {
            slot.savedHwnd = hwnd;
            slot.accentSaved = false;
            slot.nativeGlassModified = false;
            slot.savedAccent = {};
        }
        slot.capPixels.reset();
        slot.capW = slot.capH = 0;
        g_menuHwndFast[slotIdx].store(hwnd, std::memory_order_release);
        needAttach = true;
    } else if (!slot.subclassed) {
        needAttach = true;
    }
    ReleaseSRWLockExclusive(&g_menuLock);

    if (prevHwnd && owned(prevHwnd) && IsWindow(prevHwnd)) {
        SendMessageW(prevHwnd, menuCloseMsg, 0, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(prevHwnd, menuProc);
    }
    if (needAttach) {
        if (WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, menuProc, DWORD_PTR(slotIdx))) {
            AcquireSRWLockExclusive(&g_menuLock);
            if (slot.menuHwnd == hwnd) slot.subclassed = true;
            ReleaseSRWLockExclusive(&g_menuLock);
        }
    }
}

BOOL WINAPI SetWindowCompositionAttribute_Hook(HWND hwnd, WinCompAttrData* data) {
    if (hwnd && data && data->attrib == 19 && data->pvData && data->cbData >= sizeof(AccentPolicy)) {
        const auto* ap = reinterpret_cast<const AccentPolicy*>(data->pvData);
        if (ap->accentState == 3 || ap->accentState == 4) {
            const int slotIdx = menuSlotForWindow(hwnd, true);
            if (slotIdx >= 0) {
                MenuSlot& slot = g_menuSlots[slotIdx];
                if (!isMenuKindEnabled(slotIdx)) {
                    if (slotIdx < MenuSlot::kContextBase) {
                        AcquireSRWLockExclusive(&g_menuLock);
                        slot.savedHwnd = hwnd;
                        slot.savedAccent = *ap;
                        slot.accentSaved = true;
                        ReleaseSRWLockExclusive(&g_menuLock);
                    }
                    return SetWindowCompositionAttribute_Orig(hwnd, data);
                }
                AcquireSRWLockExclusive(&g_menuLock);
                slot.savedHwnd = hwnd;
                slot.savedAccent = *ap;
                slot.accentSaved = true;
                slot.nativeGlassModified = true;
                ReleaseSRWLockExclusive(&g_menuLock);

                AccentPolicy cleared = *ap;
                cleared.accentState = 0;
                cleared.accentFlags = 0;
                cleared.gradientColor = 0;
                WinCompAttrData modData{19, &cleared, sizeof(cleared)};
                const BOOL ok = SetWindowCompositionAttribute_Orig(hwnd, &modData);
                MARGINS m{-1, -1, -1, -1};
                DwmExtendFrameIntoClientArea(hwnd, &m);
                const COLORREF noneBorder = DWMWA_COLOR_NONE;
                const BOOL noTrans = TRUE;
                if (DwmSetWindowAttribute_Orig) {
                    DwmSetWindowAttribute_Orig(hwnd, DWMWA_BORDER_COLOR, &noneBorder, sizeof(noneBorder));
                    DwmSetWindowAttribute_Orig(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &noTrans, sizeof(noTrans));
                }
                trackMenuWindow(hwnd, slotIdx);
                if (IsWindowVisible(hwnd)) {
                    if (GetWindowThreadProcessId(hwnd, nullptr) == GetCurrentThreadId()) {
                        RECT r{};
                        if (GetWindowRect(hwnd, &r)) armMenuOnUi(slot, slotIdx, hwnd, r, true);
                    } else {
                        PostMessageW(hwnd, menuSyncMsg, 1, 0);
                    }
                }
                if (slotIdx < MenuSlot::kContextBase) {
                    g_menuScanPending.store(true, std::memory_order_release);
                }
                wakeWorker();
                return ok;
            }
        }
    }
    return SetWindowCompositionAttribute_Orig(hwnd, data);
}

HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd, DWORD dwAttribute, LPCVOID pvAttribute, DWORD cbAttribute) {
    const HRESULT hr = DwmSetWindowAttribute_Orig(hwnd, dwAttribute, pvAttribute, cbAttribute);
    if (SUCCEEDED(hr) && dwAttribute == DWMWA_CLOAK && pvAttribute && cbAttribute >= sizeof(BOOL) &&
        hwnd && hwnd == g_hookTray.load(std::memory_order_relaxed)) {
        const BOOL cloaked = *reinterpret_cast<const BOOL*>(pvAttribute);
        if (cloaked) {
            g_cloakSince.store(GetTickCount64(), std::memory_order_release);
        } else {
            g_cloakSince.store(0, std::memory_order_release);
            HWND crest = g_hookCrest.load(std::memory_order_acquire);
            const BYTE hostA = g_hostAlpha.load(std::memory_order_acquire);
            if (crest && hostA > 0 && !IsWindowVisible(crest)) {
                if (GetWindowThreadProcessId(crest, nullptr) == GetCurrentThreadId()) {
                    if (DockLayer* dl = g_activeLayer.load(std::memory_order_acquire)) {
                        dl->onHostAlphaChanged(hostA);
                    }
                } else if (HWND host = g_hookHost.load(std::memory_order_acquire)) {
                    PostMessageW(host, layerUpdate, 0, 0);
                }
            }
        }
        wakeWorker();
    } else if (SUCCEEDED(hr) && dwAttribute == DWMWA_CLOAK && pvAttribute && cbAttribute >= sizeof(BOOL) && hwnd) {
        const BOOL cloaked = *reinterpret_cast<const BOOL*>(pvAttribute);
        for (int k = 0; k < kMaxMenuSlots; ++k) {
            if (hwnd == g_menuHwndFast[k].load(std::memory_order_relaxed)) {
                if (cloaked) {
                    g_menuFadingOut[k].store(false, std::memory_order_release);
                    g_menuLastAlpha[k].store(0, std::memory_order_release);
                    g_menuVisibleMask.fetch_and(~(1 << k), std::memory_order_acq_rel);
                    HWND gh = g_menuGlassFast[k].load(std::memory_order_acquire);
                    if (gh && IsWindow(gh)) {
                        if (SetLayeredWindowAttributes_Orig) SetLayeredWindowAttributes_Orig(gh, 0, 0, LWA_ALPHA);
                        if (IsWindowVisible(gh)) {
                            if (GetWindowThreadProcessId(gh, nullptr) == GetCurrentThreadId())
                                ShowWindow(gh, SW_HIDE);
                            else
                                ShowWindowAsync(gh, SW_HIDE);
                        }
                    }
                }
                wakeWorker();
                break;
            }
        }
    } else if (SUCCEEDED(hr) && (dwAttribute == DWMWA_WINDOW_CORNER_PREFERENCE || dwAttribute == DWMWA_SYSTEMBACKDROP_TYPE)) {
        const int slotIdx = menuSlotForWindow(hwnd, false);
        if (slotIdx >= 0 && isMenuKindEnabled(slotIdx)) {
            trackMenuWindow(hwnd, slotIdx);
            wakeWorker();
        }
    }
    return hr;
}

class MenuGlassRenderer {
    struct Params {
        float w, h, dpi, radius;
        float bx0, by0, bx1, by1;
        float refractScale, dispScale, rimScale, blurLod;
        float tint, labelsReady, darkTint, sourceReady;
        float cursorX, cursorY, glowAmt, pad0;
        float inW, inH, inOffX, inOffY;
    };
    static_assert(sizeof(Params) == 96);

    struct RenderSlot {
        ComPtr<ID3D11Texture2D> labelTex;
        ComPtr<ID3D11ShaderResourceView> labelView;
        HWND labelMenu{};
        RECT labelRect{};
        UINT labelDpi{};
        uint64_t labelEpoch{}, labelRequested{};
        ULONGLONG labelOpened{}, labelSettleAt{}, labelLastRead{};

        void resetLabels() {
            ++labelEpoch;
            labelView.Reset();
            labelTex.Reset();
            labelMenu = nullptr;
            labelSettleAt = labelLastRead = 0;
        }

        ComPtr<IDCompositionTarget> target;
        ComPtr<IDCompositionVisual> visual;
        ComPtr<IDCompositionSurface> surface;
        ComPtr<ID3D11Texture2D> inputTex, outputTex;
        ComPtr<ID3D11ShaderResourceView> inputView;
        ComPtr<ID3D11RenderTargetView> outputTarget;
        int surfW{}, surfH{}, inW{}, inH{}, inMips{};
        uint64_t uploadedCapGen = 0;
        ULONGLONG lastLiveUploadAt = 0;
        RECT uploadedMenuRect{};
        float avgLum = 64.f;
        float curX = 0.f, curY = 0.f, curGlow = 0.f;
        float lastCurX = -1.f, lastCurY = -1.f, lastGlow = -1.f;
        bool lastDark = true;
        Options lastOpt{};
        bool rendered = false;
        HWND boundGlassHwnd{};

        RECT lastLiveRect{};
        uint64_t lastLayoutHash = 0;
        uint64_t lastCapPixelHash = 0;
        ULONGLONG openedAt = 0;
        ULONGLONG lastProbeAt = 0;
        ULONGLONG lastLiveRefreshAt = 0;
        ULONGLONG pendingSettleAt = 0;
        bool openSettleDone = false;
        bool liveTrackInit = false;

        SceneOcc occs[kMaxSceneOccluders]{};
        int occCount = 0;
        std::unique_ptr<BYTE[]> pixelOwner;
        int ownerW = 0, ownerH = 0;
        RECT ownerRect{};
        uint64_t ownerOccHash = 0;
        uint64_t uploadedEngineGen = 0;
        uint64_t uploadedWinGen = 0;
        bool hasDesktopGap = false;
        bool hasLiveApp = false;
        bool hasStaticOcc = false;
        bool hasTranslucentApp = false;
        LiveWindowSource::DeltaBase deltaBase{};

        void releaseGpu() {
            resetLabels();
            if (target) target->SetRoot(nullptr);
            surface.Reset();
            visual.Reset();
            target.Reset();
            outputTarget.Reset();
            outputTex.Reset();
            inputView.Reset();
            inputTex.Reset();
            surfW = surfH = inW = inH = inMips = 0;
            uploadedCapGen = 0;
            lastLiveUploadAt = 0;
            uploadedMenuRect = {};
            rendered = false;
            boundGlassHwnd = nullptr;
            curGlow = 0.f;
            lastCurX = lastCurY = lastGlow = -1.f;
            lastLiveRect = {};
            lastLayoutHash = 0;
            lastCapPixelHash = 0;
            openedAt = lastProbeAt = lastLiveRefreshAt = pendingSettleAt = 0;
            openSettleDone = false;
            liveTrackInit = false;
            occCount = 0;
            pixelOwner.reset();
            ownerW = ownerH = 0;
            ownerRect = {};
            ownerOccHash = 0;
            uploadedEngineGen = 0;
            uploadedWinGen = 0;
            hasDesktopGap = false;
            hasLiveApp = false;
            hasStaticOcc = false;
            hasTranslucentApp = false;
            deltaBase.reset();
        }
    };

    RenderSlot renderSlots[kMaxMenuSlots];
    ComPtr<ID3DBlob> vsBlob, psBlob;
    ComPtr<ID3D11VertexShader> vertex;
    ComPtr<ID3D11PixelShader> shader;
    ComPtr<ID3D11SamplerState> sampler;
    ComPtr<ID3D11Buffer> constants;
    std::unique_ptr<uint32_t[]> cropBuf;
    int cropCap = 0;

    struct AsyncCapReq {
        bool pending = false;
        int slotIdx = -1;
        HWND mh{};
        HWND gh{};
        RECT mr{};
        uint64_t prevHash = 0;
        RECT uploadedRect{};
    };
    SRWLOCK capReqLock = SRWLOCK_INIT;
    AsyncCapReq capReq{};
    HANDLE capStopEvent{};
    HANDLE capWakeEvent{};
    HANDLE capThread{};

    struct LabelJob {
        HWND menu{};
        RECT rect{};
        UINT dpi{};
        uint64_t epoch{};
        uint64_t revision{};
    };
    struct LabelResult {
        LabelJob job{};
        std::unique_ptr<BYTE[]> mask;
    };
    LabelJob labelRequests[kMaxMenuSlots]{};
    LabelResult labelResults[kMaxMenuSlots]{};

    void serviceLabels() {
        for (int k = 0; k < kMaxMenuSlots; ++k) {
            if (WaitForSingleObject(capStopEvent, 0) != WAIT_TIMEOUT) return;
            AcquireSRWLockExclusive(&capReqLock);
            const auto job = labelRequests[k];
            labelRequests[k] = {};
            ReleaseSRWLockExclusive(&capReqLock);
            if (!job.menu || job.menu != g_menuHwndFast[k].load(std::memory_order_acquire)) continue;
            auto mask = readMenuLabels(job.menu, job.rect, job.dpi, k == MenuSlot::kJumpList);
            AcquireSRWLockExclusive(&capReqLock);
            const bool current = !labelRequests[k].menu &&
                job.menu == g_menuHwndFast[k].load(std::memory_order_acquire) &&
                (g_menuVisibleMask.load(std::memory_order_acquire) & (1 << k));
            if (current) labelResults[k] = {job, std::move(mask)};
            ReleaseSRWLockExclusive(&capReqLock);
            if (current) wakeWorker();
        }
    }

    bool updateLabels(ID3D11Device* dev, ID3D11DeviceContext* dc, int k, HWND menu,
                      const RECT& rect, UINT dpi, ULONGLONG opened, ULONGLONG now, DWORD& delay) {
        auto& slot = g_menuSlots[k];
        auto& rslot = renderSlots[k];
        bool changed = false;
        if (menu != rslot.labelMenu || opened != rslot.labelOpened || dpi != rslot.labelDpi ||
            !EqualRect(&rect, &rslot.labelRect)) {
            changed = rslot.labelView != nullptr;
            rslot.resetLabels();
            rslot.labelMenu = menu;
            rslot.labelOpened = opened;
            rslot.labelDpi = dpi;
            rslot.labelRect = rect;
            rslot.labelSettleAt = now + 160;
        }

        LabelResult result;
        AcquireSRWLockExclusive(&capReqLock);
        result = std::move(labelResults[k]);
        labelResults[k] = {};
        ReleaseSRWLockExclusive(&capReqLock);
        const auto revision = slot.labelPaint.load(std::memory_order_acquire);
        if (result.job.menu == menu && result.job.epoch == rslot.labelEpoch &&
            result.job.revision == revision) {
            const int w = rect.right - rect.left, h = rect.bottom - rect.top;
            if (!result.mask) {
                if (rslot.labelView) {
                    rslot.labelView.Reset();
                    rslot.labelTex.Reset();
                    changed = true;
                }
            } else {
                if (!rslot.labelView) {
                    D3D11_TEXTURE2D_DESC desc{};
                    desc.Width = w; desc.Height = h;
                    desc.MipLevels = desc.ArraySize = desc.SampleDesc.Count = 1;
                    desc.Format = DXGI_FORMAT_R8_UNORM;
                    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
                    if (SUCCEEDED(dev->CreateTexture2D(&desc, nullptr, rslot.labelTex.ReleaseAndGetAddressOf())) &&
                        FAILED(dev->CreateShaderResourceView(rslot.labelTex.Get(), nullptr, &rslot.labelView))) {
                        rslot.labelTex.Reset();
                    }
                }
                if (rslot.labelView) {
                    dc->UpdateSubresource(rslot.labelTex.Get(), 0, nullptr, result.mask.get(), w, 0);
                    changed = true;
                }
            }
        }

        const bool settle = rslot.labelSettleAt && now >= rslot.labelSettleAt;
        if (!rslot.labelLastRead || revision != rslot.labelRequested || settle) {
            constexpr DWORD minInterval = 48;
            if (rslot.labelLastRead && now - rslot.labelLastRead < minInterval) {
                delay = std::min(delay, DWORD(minInterval - (now - rslot.labelLastRead)));
            } else {
                ensureCapThread();
                if (capThread && capWakeEvent) {
                    AcquireSRWLockExclusive(&capReqLock);
                    labelRequests[k] = {menu, rect, dpi, rslot.labelEpoch, revision};
                    ReleaseSRWLockExclusive(&capReqLock);
                    SetEvent(capWakeEvent);
                    rslot.labelLastRead = now;
                    rslot.labelRequested = revision;
                    delay = std::min<DWORD>(delay, 8);
                    if (settle) rslot.labelSettleAt = 0;
                }
            }
        }
        return changed;
    }

    void ensureCapThread() {
        if (capThread) return;
        capStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        capWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (capStopEvent && capWakeEvent) {
            capThread = CreateThread(nullptr, 0, capThreadProc, this, 0, nullptr);
        }
        if (!capThread) {
            if (capWakeEvent) { CloseHandle(capWakeEvent); capWakeEvent = nullptr; }
            if (capStopEvent) { CloseHandle(capStopEvent); capStopEvent = nullptr; }
        }
    }

    void stopCapThread() {
        if (capStopEvent) SetEvent(capStopEvent);
        if (capThread) {
            WaitForSingleObject(capThread, INFINITE);
            CloseHandle(capThread);
            capThread = nullptr;
        }
        if (capWakeEvent) { CloseHandle(capWakeEvent); capWakeEvent = nullptr; }
        if (capStopEvent) { CloseHandle(capStopEvent); capStopEvent = nullptr; }
        AcquireSRWLockExclusive(&capReqLock);
        capReq = {};
        for (auto& job : labelRequests) job = {};
        for (auto& result : labelResults) result = {};
        ReleaseSRWLockExclusive(&capReqLock);
    }

    void queueAsyncRefresh(int slotIdx, HWND mh, HWND gh, const RECT& mr,
                           uint64_t prevHash, const RECT& uploadedRect) {
        ensureCapThread();
        if (!capThread || !capWakeEvent) return;
        AcquireSRWLockExclusive(&capReqLock);
        capReq = {true, slotIdx, mh, gh, mr, prevHash, uploadedRect};
        ReleaseSRWLockExclusive(&capReqLock);
        SetEvent(capWakeEvent);
    }

    static DWORD WINAPI capThreadProc(void* arg) {
        auto* self = static_cast<MenuGlassRenderer*>(arg);
        SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        const HANDLE events[2]{self->capStopEvent, self->capWakeEvent};
        for (;;) {
            const DWORD w = WaitForMultipleObjects(2, events, FALSE, INFINITE);
            if (w != WAIT_OBJECT_0 + 1) break;
            self->serviceLabels();
            AsyncCapReq req{};
            AcquireSRWLockExclusive(&self->capReqLock);
            req = self->capReq;
            self->capReq.pending = false;
            ReleaseSRWLockExclusive(&self->capReqLock);
            if (!req.pending || req.slotIdx < 0 || req.slotIdx >= kMaxMenuSlots) continue;
            if (self->refreshBackdropLive(g_menuSlots[req.slotIdx], req.slotIdx,
                                          req.mh, req.gh, req.mr, req.prevHash, req.uploadedRect)) {
                wakeWorker();
            }
        }
        return 0;
    }

    static uint64_t hashRegionPixels(const uint32_t* pixels, int stride, int x0, int y0, int w, int h) {
        uint64_t hash = 14695981039346656037ull;
        if (!pixels || w <= 0 || h <= 0) return hash;
        for (int y = 0; y < h; y += 6) {
            const uint32_t* row = pixels + size_t(y0 + y) * stride + x0;
            for (int x = 0; x < w; x += 6) {
                hash ^= row[x] & 0x00F8F8F8u;
                hash *= 1099511628211ull;
            }
        }
        return hash;
    }

    static void queryMenuOccluders(const RECT& target, int selfSlot, const RECT* dockSeg,
                                   HWND tray, SceneOcc (&outOccs)[kMaxSceneOccluders],
                                   int& outCount, uint64_t& outHash) {
        struct Query {
            RECT target;
            int selfSlot;
            HWND tray;
            DWORD trayTid;
            SceneOcc* occs;
            int count = 0;
            uint64_t hash = 14695981039346656037ull;
            int order = 0;
            static BOOL CALLBACK visit(HWND w, LPARAM lp) {
                auto* q = reinterpret_cast<Query*>(lp);
                bool isSiblingContext = false;
                for (int k = 0; k < kMaxMenuSlots; ++k) {
                    const HWND mh = g_menuHwndFast[k].load(std::memory_order_relaxed);
                    const HWND gh = g_menuGlassFast[k].load(std::memory_order_relaxed);
                    if (w == mh || w == gh) {
                        if (k == q->selfSlot) return TRUE;
                        const bool sameGroup = (q->selfSlot >= MenuSlot::kContextBase && k >= MenuSlot::kContextBase);
                        if (!sameGroup) return TRUE;
                        if (w == gh) return TRUE;
                        isSiblingContext = true;
                    }
                }
                if (!IsWindowVisible(w) || IsIconic(w)) return TRUE;
                DWORD clk = 0;
                if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_CLOAKED, &clk, sizeof(clk))) && clk != 0) return TRUE;
                const LONG_PTR ex = GetWindowLongPtrW(w, GWL_EXSTYLE);
                if (ex & WS_EX_TRANSPARENT) return TRUE;
                if (ex & WS_EX_LAYERED) {
                    BYTE a = 255;
                    DWORD fl = 0;
                    if (GetLayeredWindowAttributes(w, nullptr, &a, &fl) && (fl & LWA_ALPHA) && a < 16) return TRUE;
                }
                wchar_t cls[64]{};
                if (GetClassNameW(w, cls, 64)) {
                    if (!wcscmp(cls, L"SIBResizeLayer") || !wcscmp(cls, L"tooltips_class32") ||
                        !wcscmp(cls, L"TaskListThumbnailWnd") || !wcscmp(cls, L"Progman") ||
                        !wcscmp(cls, L"WorkerW") || !wcsncmp(cls, L"WPE", 3) ||
                        !wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd") ||
                        !wcscmp(cls, L"SIBTranslucentLayer") || !wcscmp(cls, L"Windows.UI.Core.CoreWindow") ||
                        !wcscmp(cls, L"EdgeUiInputTopWndClass") || !wcscmp(cls, L"EdgeUiInputWndClass") ||
                        !wcscmp(cls, L"DummyDwmListenerWindow") || !wcscmp(cls, L"MultitaskingViewFrame")) return TRUE;
                    if (q->tray && !wcscmp(cls, L"Button") && GetWindow(w, GW_OWNER) == q->tray &&
                        GetWindowThreadProcessId(w, nullptr) == q->trayTid) return TRUE;
                }
                RECT wr{};
                if (FAILED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &wr, sizeof(wr)))) {
                    if (!GetWindowRect(w, &wr)) return TRUE;
                }
                if ((wr.right - wr.left) < 16 || (wr.bottom - wr.top) < 16) return TRUE;
                RECT inter{};
                if (!IntersectRect(&inter, &wr, &q->target)) return TRUE;
                const bool live = !isSiblingContext && isOpaquePrintableWindow(w);
                if (q->count < kMaxSceneOccluders) {
                    q->occs[q->count++] = {w, wr, live ? windowCornerRadius(w) : 0, live, false};
                }
                const uint64_t v1 = uint64_t(reinterpret_cast<uintptr_t>(w)) ^ (uint64_t(++q->order) << 48) ^ (live ? 0x100000000ull : 0ull);
                const uint64_t v2 = (uint64_t(uint16_t(wr.left)) << 48) | (uint64_t(uint16_t(wr.top)) << 32) |
                                    (uint64_t(uint16_t(wr.right)) << 16) | uint64_t(uint16_t(wr.bottom));
                q->hash ^= v1; q->hash *= 1099511628211ull;
                q->hash ^= v2; q->hash *= 1099511628211ull;
                return TRUE;
            }
        } q{target, selfSlot, tray, tray ? GetWindowThreadProcessId(tray, nullptr) : 0u, outOccs};
        EnumWindows(Query::visit, reinterpret_cast<LPARAM>(&q));
        if (dockSeg && (dockSeg->right > dockSeg->left) && (dockSeg->bottom > dockSeg->top)) {
            RECT inter{};
            if (IntersectRect(&inter, dockSeg, &target)) {
                if (q.count < kMaxSceneOccluders) {
                    q.occs[q.count++] = {nullptr, *dockSeg, 0, false, false};
                }
                const uint64_t dv = (uint64_t(uint16_t(dockSeg->left)) << 48) |
                                    (uint64_t(uint16_t(dockSeg->top)) << 32) |
                                    (uint64_t(uint16_t(dockSeg->right)) << 16) |
                                    uint64_t(uint16_t(dockSeg->bottom));
                q.hash ^= dv ^ 0xD0C4D0C4ULL;
                q.hash *= 1099511628211ull;
            }
        }
        outCount = q.count;
        outHash = q.hash;
    }

    bool refreshBackdropLive(MenuSlot& slot, int slotIdx, HWND mh, HWND gh,
                             const RECT& mr, uint64_t prevHash, const RECT& uploadedRect) {
        if (!mh || !IsWindow(mh) || !IsWindowVisible(mh) || !gh || !IsWindow(gh)) return false;
        const int mw = mr.right - mr.left;
        const int mhPx = mr.bottom - mr.top;
        if (mw < 32 || mhPx < 32 || mw > 3840 || mhPx > 2160) return false;

        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        RECT monRc{0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
        if (HMONITOR hm = MonitorFromRect(&mr, MONITOR_DEFAULTTONEAREST)) {
            if (GetMonitorInfoW(hm, &mi)) monRc = mi.rcMonitor;
        }
        const int x0 = std::max(int(monRc.left), int(mr.left) - 64);
        const int y0 = std::max(int(monRc.top), int(mr.top) - 64);
        const int x1 = std::min(int(monRc.right), int(mr.right) + 64);
        const int y1 = std::min(int(monRc.bottom), int(mr.bottom) + 64);
        const int cw = x1 - x0;
        const int ch = y1 - y0;
        if (cw < 32 || ch < 32 || cw > 4096 || ch > 2160) return false;

        HWND excluded[kMaxMenuSlots * 2]{};
        int exCount = 0;
        auto addExclude = [&](HWND w) -> bool {
            if (!w || !IsWindow(w)) return false;
            if (!SetWindowDisplayAffinity(w, WDA_EXCLUDEFROMCAPTURE)) return false;
            if (exCount < kMaxMenuSlots * 2) excluded[exCount++] = w;
            return true;
        };
        auto restoreAll = [&]() {
            for (int i = 0; i < exCount; ++i) {
                if (IsWindow(excluded[i])) SetWindowDisplayAffinity(excluded[i], WDA_NONE);
            }
        };

        if (!addExclude(mh) || !addExclude(gh)) {
            restoreAll();
            return false;
        }
        for (int k = 0; k < kMaxMenuSlots; ++k) {
            if (k == slotIdx) continue;
            HWND om = g_menuHwndFast[k].load(std::memory_order_acquire);
            HWND og = g_menuGlassFast[k].load(std::memory_order_acquire);
            if (om && IsWindow(om) && IsWindowVisible(om)) {
                RECT orc{};
                if (GetWindowRect(om, &orc) && rectsOverlapSubstantially(orc, mr)) {
                    addExclude(om);
                    if (og && IsWindow(og) && IsWindowVisible(og)) addExclude(og);
                }
            }
        }

        DwmFlush();

        HDC screen = GetDC(nullptr);
        HDC memDc = screen ? CreateCompatibleDC(screen) : nullptr;
        HBITMAP dib = nullptr;
        void* bits = nullptr;
        if (memDc) {
            BITMAPINFO bmi{};
            bmi.bmiHeader = {sizeof(BITMAPINFOHEADER), cw, -ch, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
            dib = CreateDIBSection(memDc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        }
        std::unique_ptr<uint32_t[]> buf;
        bool ok = false;
        if (memDc && dib && bits) {
            HGDIOBJ old = SelectObject(memDc, dib);
            if (BitBlt(memDc, 0, 0, cw, ch, screen, x0, y0, SRCCOPY)) {
                GdiFlush();
                buf.reset(new(std::nothrow) uint32_t[size_t(cw) * ch]);
                if (buf) {
                    const auto* src = static_cast<const uint32_t*>(bits);
                    const size_t n = size_t(cw) * ch;
                    for (size_t i = 0; i < n; ++i) buf[i] = src[i] | 0xFF000000u;
                    ok = true;
                }
            }
            SelectObject(memDc, old);
        }
        if (dib) DeleteObject(dib);
        if (memDc) DeleteDC(memDc);
        if (screen) ReleaseDC(nullptr, screen);

        restoreAll();

        if (!ok || !buf) return false;
        const int rx0 = std::clamp(int(mr.left) - x0, 0, cw - 1);
        const int ry0 = std::clamp(int(mr.top) - y0, 0, ch - 1);
        const int rw = std::min(mw, cw - rx0);
        const int rh = std::min(mhPx, ch - ry0);
        const uint64_t pxHash = hashRegionPixels(buf.get(), cw, rx0, ry0, rw, rh);
        if (pxHash == prevHash && EqualRect(&mr, &uploadedRect)) {
            return false;
        }
        bool updated = false;
        AcquireSRWLockExclusive(&g_menuLock);
        if (slot.menuHwnd == mh && slot.visible) {
            slot.capPixels = std::move(buf);
            slot.capX = x0; slot.capY = y0; slot.capW = cw; slot.capH = ch;
            ++slot.capGen;
            slot.capTime = GetTickCount64();
            updated = true;
        }
        ReleaseSRWLockExclusive(&g_menuLock);
        return updated;
    }

    HRESULT ensurePipeline(ID3D11Device* dev) {
        if (vertex && shader && sampler && constants) return S_OK;
        if (!vsBlob || !psBlob) {
            ComPtr<ID3DBlob> vs, ps, err;
            auto compile = [&](const char* entry, const char* model, ID3DBlob** bytes) {
                HRESULT hr = D3DCompile(menuOptics, sizeof(menuOptics) - 1, "SABMenuGlass", nullptr, nullptr,
                                        entry, model, D3DCOMPILE_ENABLE_STRICTNESS | D3DCOMPILE_OPTIMIZATION_LEVEL3,
                                        0, bytes, err.ReleaseAndGetAddressOf());
                if (FAILED(hr) && err) {
                    Wh_Log(L"Menu shader failed: %S", static_cast<const char*>(err->GetBufferPointer()));
                }
                return hr;
            };
            CHECK_HR(compile("vs", "vs_4_0", &vs));
            CHECK_HR(compile("ps", "ps_4_0", &ps));
            vsBlob = vs; psBlob = ps;
        }
        CHECK_HR(dev->CreateVertexShader(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), nullptr, &vertex));
        CHECK_HR(dev->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, &shader));
        D3D11_SAMPLER_DESC sm{};
        sm.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        sm.AddressU = sm.AddressV = sm.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
        sm.MaxLOD = D3D11_FLOAT32_MAX;
        sm.ComparisonFunc = D3D11_COMPARISON_NEVER;
        CHECK_HR(dev->CreateSamplerState(&sm, &sampler));
        D3D11_BUFFER_DESC desc{};
        desc.ByteWidth = sizeof(Params);
        desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        return dev->CreateBuffer(&desc, nullptr, &constants);
    }

    void detachSlot(int kind) {
        MenuSlot& slot = g_menuSlots[kind];
        RenderSlot& rslot = renderSlots[kind];
        HWND mh = nullptr;
        HWND gh = nullptr;
        bool wasSub = false;
        bool wasMod = false;
        bool hadAcc = false;
        AccentPolicy savedAcc{};
        AcquireSRWLockShared(&g_menuLock);
        mh = slot.menuHwnd;
        gh = slot.glassHwnd;
        wasSub = slot.subclassed;
        wasMod = (mh && slot.savedHwnd == mh && slot.nativeGlassModified);
        hadAcc = (mh && slot.savedHwnd == mh && slot.accentSaved);
        savedAcc = slot.savedAccent;
        ReleaseSRWLockShared(&g_menuLock);
        if (mh && owned(mh) && IsWindow(mh)) {
            if (wasSub) {
                SendMessageW(mh, menuCloseMsg, 0, 0);
                WindhawkUtils::RemoveWindowSubclassFromAnyThread(mh, menuProc);
            } else if (wasMod) {
                restoreMenuNativeGlass(mh, true, hadAcc, savedAcc);
            }
        }
        if (gh && IsWindow(gh)) {
            SendMessageW(gh, WM_CLOSE, 0, 0);
        }
        rslot.releaseGpu();
        AcquireSRWLockExclusive(&g_menuLock);
        slot.menuHwnd = nullptr;
        slot.glassHwnd = nullptr;
        slot.subclassed = false;
        slot.nativeGlassModified = false;
        slot.visible = false;
        slot.readyToShow = false;
        slot.capPixels.reset();
        slot.capW = slot.capH = 0;
        g_menuHwndFast[kind].store(nullptr, std::memory_order_release);
        g_menuGlassFast[kind].store(nullptr, std::memory_order_release);
        ReleaseSRWLockExclusive(&g_menuLock);
        g_menuFadingOut[kind].store(false, std::memory_order_release);
        g_menuLastAlpha[kind].store(0, std::memory_order_release);
        g_menuVisibleMask.fetch_and(~(1 << kind), std::memory_order_acq_rel);
    }

public:
    ~MenuGlassRenderer() { stopCapThread(); }
    void scanExisting() {
        g_menuScanPending.store(false, std::memory_order_relaxed);
        const wchar_t* classes[2] = {L"SIBJumpView", L"DV2ControlHost"};
        for (int k = 0; k < 2; ++k) {
            if (!isMenuKindEnabled(k)) {
                detachSlot(k);
                continue;
            }
            HWND h = FindWindowExW(nullptr, nullptr, classes[k], nullptr);
            for (int n = 0; h && n < 8; ++n) {
                if (owned(h)) {
                    trackMenuWindow(h, k);
                    break;
                }
                h = FindWindowExW(nullptr, h, classes[k], nullptr);
            }
        }
    }

    void releaseDevice() {
        for (int k = 0; k < kMaxMenuSlots; ++k) renderSlots[k].releaseGpu();
        vertex.Reset(); shader.Reset(); sampler.Reset(); constants.Reset();
        cropBuf.reset(); cropCap = 0;
    }

    void clear() {
        stopCapThread();
        for (int k = 0; k < kMaxMenuSlots; ++k) detachSlot(k);
        releaseDevice();
    }

    void tick(ID3D11Device* dev, ID3D11DeviceContext* dc, IDCompositionDevice* comp,
              LiveEngineSource& liveEngine, LiveWindowSource& liveWindows,
              const RECT* dockSegRect, HWND tray,
              const Options& opt, float dtSec, DWORD& delay,
              RECT (&menuDemandOut)[kMaxMenuSlots], int& menuDemandCount,
              LiveWindowSource::AppReq (&winDemandOut)[LiveWindowSource::kMaxApps],
              int& winDemandCount, bool& needStaticDesktopOut) {
        menuDemandCount = 0;
        winDemandCount = 0;
        needStaticDesktopOut = false;
        if (g_menuScanPending.load(std::memory_order_acquire)) scanExisting();
        const int visMask = g_menuVisibleMask.load(std::memory_order_acquire);
        if (!visMask) {
            bool freed = false;
            for (int k = 0; k < kMaxMenuSlots; ++k) {
                HWND gh = g_menuGlassFast[k].load(std::memory_order_acquire);
                if (gh && IsWindow(gh) && IsWindowVisible(gh)) {
                    if (SetLayeredWindowAttributes_Orig) SetLayeredWindowAttributes_Orig(gh, 0, 0, LWA_ALPHA);
                    ShowWindowAsync(gh, SW_HIDE);
                }
                if (renderSlots[k].surface) {
                    renderSlots[k].releaseGpu();
                    freed = true;
                }
            }
            if (freed && comp) comp->Commit();
            return;
        }
        if (!dev || !dc || !comp) return;
        if (FAILED(ensurePipeline(dev))) return;

        auto pushWinDemand = [&](HWND hwnd, const RECT& roi) {
            if (!hwnd) return;
            for (int i = 0; i < winDemandCount; ++i) {
                if (winDemandOut[i].hwnd == hwnd) {
                    UnionRect(&winDemandOut[i].roi, &winDemandOut[i].roi, &roi);
                    return;
                }
            }
            if (winDemandCount < LiveWindowSource::kMaxApps) {
                winDemandOut[winDemandCount++] = {hwnd, roi};
            }
        };

        bool anyCommitted = false;
        const DWORD frameMs = DWORD(std::clamp(opt.frameMs, 8, 33));

        for (int k = 0; k < kMaxMenuSlots; ++k) {
            MenuSlot& slot = g_menuSlots[k];
            RenderSlot& rslot = renderSlots[k];
            if (!isMenuKindEnabled(k)) {
                if (slot.menuHwnd || slot.glassHwnd) detachSlot(k);
                continue;
            }
            HWND mh{}, gh{};
            RECT mr{};
            UINT dpi = 96;
            UINT cp = 0;
            int pad = 4;
            uint64_t capGen = 0;
            ULONGLONG armedTime = 0;
            bool vis = false;
            AcquireSRWLockShared(&g_menuLock);
            vis = slot.visible;
            mh = slot.menuHwnd;
            gh = slot.glassHwnd;
            mr = slot.menuRect;
            dpi = slot.dpi;
            cp = slot.cornerPref;
            pad = slot.pad;
            capGen = slot.capGen;
            armedTime = slot.armedTime;
            ReleaseSRWLockShared(&g_menuLock);

            const bool menuAlive = mh && IsWindow(mh);
            const bool menuVis = menuAlive && IsWindowVisible(mh) && !isWindowCloaked(mh);
            const bool armingGrace = vis && menuAlive && !menuVis && !isWindowCloaked(mh) &&
                                     (GetTickCount64() - armedTime) < 250;
            if (!vis || !menuAlive || (!menuVis && !armingGrace) || !gh || !IsWindow(gh)) {
                if (gh && IsWindow(gh) && IsWindowVisible(gh)) {
                    if (SetLayeredWindowAttributes_Orig) SetLayeredWindowAttributes_Orig(gh, 0, 0, LWA_ALPHA);
                    ShowWindowAsync(gh, SW_HIDE);
                }
                if (rslot.surface) {
                    rslot.releaseGpu();
                    anyCommitted = true;
                }
                if (vis && (!menuAlive || !menuVis)) {
                    AcquireSRWLockExclusive(&g_menuLock);
                    slot.visible = false;
                    slot.readyToShow = false;
                    ReleaseSRWLockExclusive(&g_menuLock);
                    g_menuFadingOut[k].store(false, std::memory_order_release);
                    g_menuLastAlpha[k].store(0, std::memory_order_release);
                    g_menuVisibleMask.fetch_and(~(1 << k), std::memory_order_acq_rel);
                }
                continue;
            }
            if (menuVis && g_menuFadingOut[k].load(std::memory_order_acquire)) {
                delay = std::min<DWORD>(delay, 25);
                continue;
            }

            const int mw = mr.right - mr.left;
            const int mhPx = mr.bottom - mr.top;
            const int cw = mw + pad * 2;
            const int ch = mhPx + pad * 2;
            if (mw < 32 || mhPx < 32 || cw > 4096 || ch > 2160) continue;

            const int inMargin = 56;
            const int inWantW = std::min(4096, mw + inMargin * 2);
            const int inWantH = std::min(2160, mhPx + inMargin * 2);
            const RECT inRect{mr.left - inMargin, mr.top - inMargin,
                              mr.left - inMargin + inWantW, mr.top - inMargin + inWantH};

            const ULONGLONG now = GetTickCount64();
            bool rectChanged = false;
            bool layoutChangedNow = false;
            if (menuVis) {
                if (!rslot.liveTrackInit) {
                    rslot.openedAt = now;
                    rslot.openSettleDone = false;
                    rslot.lastLiveRect = mr;
                    queryMenuOccluders(inRect, k, dockSegRect, tray, rslot.occs, rslot.occCount, rslot.lastLayoutHash);
                    rslot.lastProbeAt = now;
                    rslot.lastLiveRefreshAt = now;
                    rslot.pendingSettleAt = 0;
                    rslot.liveTrackInit = true;
                } else {
                    rectChanged = !EqualRect(&mr, &rslot.lastLiveRect);
                    if (rectChanged || now - rslot.lastProbeAt >= 110) {
                        SceneOcc probeOccs[kMaxSceneOccluders]{};
                        int probeCount = 0;
                        uint64_t lHash = 0;
                        queryMenuOccluders(inRect, k, dockSegRect, tray, probeOccs, probeCount, lHash);
                        if (lHash != rslot.lastLayoutHash) {
                            layoutChangedNow = true;
                            rslot.occCount = probeCount;
                            for (int i = 0; i < probeCount; ++i) rslot.occs[i] = probeOccs[i];
                            rslot.lastLayoutHash = lHash;
                        }
                        rslot.lastProbeAt = now;
                    }
                }
            }

            uint64_t transMask = 0;
            if (menuVis) {
                for (int i = 0; i < rslot.occCount; ++i) {
                    const bool tr = rslot.occs[i].liveApp && liveWindows.isTranslucent(rslot.occs[i].hwnd);
                    rslot.occs[i].translucent = tr;
                    if (tr) transMask |= (1ull << (i & 63));
                }
            }
            const uint64_t effOccHash = rslot.lastLayoutHash ^ (transMask * 0x9E3779B97F4A7C15ULL);
            const bool ownerRebuilt = menuVis && buildOwnerMap(
                rslot.pixelOwner, rslot.ownerW, rslot.ownerH, rslot.ownerRect, rslot.ownerOccHash,
                inRect, inWantW, inWantH, effOccHash, rslot.occs, rslot.occCount,
                rslot.hasDesktopGap, rslot.hasLiveApp, rslot.hasStaticOcc, rslot.hasTranslucentApp);

            if (menuVis && rslot.hasDesktopGap && menuDemandCount < kMaxMenuSlots) {
                menuDemandOut[menuDemandCount++] = inRect;
                if (rslot.hasTranslucentApp) needStaticDesktopOut = true;
            }
            if (menuVis && rslot.hasLiveApp) {
                for (int i = 0; i < rslot.occCount; ++i) {
                    if (rslot.occs[i].visibleInRoi && rslot.occs[i].liveApp && rslot.occs[i].hwnd) {
                        RECT inter{};
                        if (IntersectRect(&inter, &rslot.occs[i].extRect, &inRect)) {
                            pushWinDemand(rslot.occs[i].hwnd, inter);
                        }
                    }
                }
            }

            bool allLiveAppsReady = true;
            const uint64_t liveWinGen = (menuVis && rslot.hasLiveApp)
                                      ? liveWindows.generationFor(rslot.occs, rslot.occCount, &allLiveAppsReady) : 0;
            const uint64_t liveEngGen = (menuVis && rslot.hasDesktopGap && liveEngine.hasFrame())
                                      ? liveEngine.generation() : 0;

            if (menuVis && rslot.liveTrackInit) {
                const bool fullyLiveCovered = !rslot.hasStaticOcc &&
                                              (!rslot.hasDesktopGap || liveEngine.hasFrame()) &&
                                              (!rslot.hasLiveApp || allLiveAppsReady);
                const bool extraSettleDue = (rslot.pendingSettleAt != 0 && now >= rslot.pendingSettleAt);
                bool wantRefresh = false;
                if (rectChanged) {
                    rslot.lastLiveRect = mr;
                    rslot.pendingSettleAt = now + 150;
                    if (!fullyLiveCovered && now - rslot.lastLiveRefreshAt >= 60) wantRefresh = true;
                } else if (layoutChangedNow) {
                    rslot.pendingSettleAt = now + 180;
                    if (!fullyLiveCovered) wantRefresh = true;
                } else if (extraSettleDue) {
                    rslot.pendingSettleAt = 0;
                    if (!fullyLiveCovered) wantRefresh = true;
                }
                if (wantRefresh) {
                    rslot.lastLiveRefreshAt = now;
                    queueAsyncRefresh(k, mh, gh, mr, rslot.lastCapPixelHash, rslot.uploadedMenuRect);
                }
            }

            if (rslot.boundGlassHwnd != gh || !rslot.target) {
                rslot.releaseGpu();
                if (FAILED(comp->CreateTargetForHwnd(gh, TRUE, &rslot.target)) ||
                    FAILED(comp->CreateVisual(&rslot.visual)) ||
                    FAILED(rslot.target->SetRoot(rslot.visual.Get()))) {
                    rslot.releaseGpu();
                    continue;
                }
                rslot.boundGlassHwnd = gh;
            }

            const bool resize = (rslot.surfW != cw || rslot.surfH != ch || !rslot.surface || !rslot.outputTarget);
            if (resize) {
                rslot.outputTarget.Reset(); rslot.outputTex.Reset();
                D3D11_TEXTURE2D_DESC td{};
                td.Width = cw; td.Height = ch;
                td.ArraySize = td.MipLevels = td.SampleDesc.Count = 1;
                td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
                td.BindFlags = D3D11_BIND_RENDER_TARGET;
                if (FAILED(dev->CreateTexture2D(&td, nullptr, &rslot.outputTex)) ||
                    FAILED(dev->CreateRenderTargetView(rslot.outputTex.Get(), nullptr, &rslot.outputTarget)) ||
                    FAILED(comp->CreateSurface(cw, ch, DXGI_FORMAT_B8G8R8A8_UNORM,
                                               DXGI_ALPHA_MODE_PREMULTIPLIED, rslot.surface.ReleaseAndGetAddressOf())) ||
                    FAILED(rslot.visual->SetContent(rslot.surface.Get()))) {
                    rslot.releaseGpu();
                    continue;
                }
                rslot.surfW = cw; rslot.surfH = ch;
                rslot.rendered = false;
            }

            bool freshTex = false;
            const int wantMips = wantMipLevels(opt.blur);
            const bool engineChanged = (liveEngGen != rslot.uploadedEngineGen);
            const bool winChanged = (liveWinGen != rslot.uploadedWinGen);
            const bool baseChanged = !rslot.inputView || rslot.inW != inWantW || rslot.inH != inWantH ||
                                     rslot.inMips != wantMips || rslot.uploadedCapGen != capGen ||
                                     !EqualRect(&rslot.uploadedMenuRect, &mr);
            bool needUpload = baseChanged || engineChanged || winChanged ||
                              (ownerRebuilt && (liveEngGen != 0 || liveWinGen != 0));
            constexpr ULONGLONG kMenuLiveMinMs = 33;
            if (needUpload && !baseChanged && !ownerRebuilt && rslot.lastLiveUploadAt != 0) {
                const ULONGLONG elapsed = now - rslot.lastLiveUploadAt;
                if (elapsed < kMenuLiveMinMs) {
                    needUpload = false;
                    delay = std::min<DWORD>(delay, DWORD(kMenuLiveMinMs - elapsed));
                }
            }
            if (needUpload && capGen > 0) {
                const int needCount = inWantW * inWantH;
                if (cropCap < needCount) {
                    cropBuf.reset(new(std::nothrow) uint32_t[size_t(needCount)]);
                    cropCap = cropBuf ? needCount : 0;
                }
                bool copied = false;
                AcquireSRWLockShared(&g_menuLock);
                if (slot.capPixels && slot.capW > 0 && slot.capH > 0 && cropBuf) {
                    const int ox0 = mr.left - inMargin - slot.capX;
                    const int oy0 = mr.top - inMargin - slot.capY;
                    for (int y = 0; y < inWantH; ++y) {
                        const int sy = std::clamp(oy0 + y, 0, slot.capH - 1);
                        const uint32_t* sRow = slot.capPixels.get() + size_t(sy) * slot.capW;
                        uint32_t* dRow = cropBuf.get() + size_t(y) * inWantW;
                        for (int x = 0; x < inWantW; ++x) {
                            const int sx = std::clamp(ox0 + x, 0, slot.capW - 1);
                            dRow[x] = sRow[sx];
                        }
                    }
                    copied = true;
                }
                ReleaseSRWLockShared(&g_menuLock);
                if (copied) {
                    uint64_t appliedEngGen = 0;
                    uint64_t appliedWinGen = 0;
                    if (rslot.pixelOwner) {
                        if (liveEngGen != 0 &&
                            liveEngine.compositeOwnerInto(inRect.left, inRect.top, inWantW, inWantH,
                                                          rslot.pixelOwner.get(), cropBuf.get())) {
                            appliedEngGen = liveEngGen;
                        }
                        const bool desktopReadyForAlpha = !rslot.hasTranslucentApp || !rslot.hasDesktopGap || appliedEngGen != 0;
                        if (liveWinGen != 0 && desktopReadyForAlpha &&
                            liveWindows.compositeOwnerInto(inRect.left, inRect.top, inWantW, inWantH,
                                                           rslot.pixelOwner.get(), rslot.occs, rslot.occCount,
                                                           rslot.hasTranslucentApp, cropBuf.get(),
                                                           &rslot.deltaBase, capGen, effOccHash)) {
                            appliedWinGen = liveWinGen;
                        }
                    }
                    double lumSum = 0.0;
                    int lumN = 0;
                    const int xEnd = std::min(inWantW, inMargin + mw);
                    const int yEnd = std::min(inWantH, inMargin + mhPx);
                    for (int y = inMargin; y < yEnd; ++y) {
                        const uint32_t* row = cropBuf.get() + size_t(y) * inWantW;
                        for (int x = inMargin; x < xEnd; ++x) {
                            if (((x + y) & 15) == 0) {
                                const uint32_t px = row[x];
                                lumSum += 0.114 * (px & 255u) + 0.587 * ((px >> 8) & 255u) + 0.299 * ((px >> 16) & 255u);
                                ++lumN;
                            }
                        }
                    }
                    if (lumN > 0) {
                        const float measured = float(lumSum / double(lumN));
                        const bool smoothLum = !baseChanged && (rslot.uploadedEngineGen != 0 || rslot.uploadedWinGen != 0);
                        rslot.avgLum = smoothLum ? (rslot.avgLum * 0.80f + measured * 0.20f) : measured;
                    }
                    if (rslot.inW != inWantW || rslot.inH != inWantH || rslot.inMips != wantMips || !rslot.inputView) {
                        rslot.inputView.Reset(); rslot.inputTex.Reset();
                        D3D11_TEXTURE2D_DESC it{};
                        it.Width = inWantW; it.Height = inWantH;
                        it.MipLevels = UINT(wantMips);
                        it.ArraySize = it.SampleDesc.Count = 1;
                        it.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
                        it.BindFlags = (wantMips > 1)
                            ? (D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE)
                            : D3D11_BIND_SHADER_RESOURCE;
                        it.MiscFlags = (wantMips > 1) ? D3D11_RESOURCE_MISC_GENERATE_MIPS : 0;
                        if (SUCCEEDED(dev->CreateTexture2D(&it, nullptr, &rslot.inputTex)) &&
                            SUCCEEDED(dev->CreateShaderResourceView(rslot.inputTex.Get(), nullptr, &rslot.inputView))) {
                            rslot.inW = inWantW; rslot.inH = inWantH; rslot.inMips = wantMips;
                        }
                    }
                    if (rslot.inputTex && rslot.inputView) {
                        dc->UpdateSubresource(rslot.inputTex.Get(), 0, nullptr, cropBuf.get(), inWantW * 4, 0);
                        if (rslot.inMips > 1) dc->GenerateMips(rslot.inputView.Get());
                        rslot.uploadedCapGen = capGen;
                        rslot.uploadedMenuRect = mr;
                        rslot.uploadedEngineGen = appliedEngGen;
                        rslot.uploadedWinGen = appliedWinGen;
                        rslot.lastLiveUploadAt = now;
                        if (baseChanged) {
                            rslot.lastCapPixelHash = hashRegionPixels(cropBuf.get(), inWantW, inMargin, inMargin, mw, mhPx);
                        }
                        freshTex = true;
                    }
                }
            }

            const bool labelsChanged = menuVis && updateLabels(dev, dc, k, mh, mr, dpi, armedTime, now, delay);

            POINT pt{};
            bool inMenu = false;
            float aimX = float(cw) * 0.5f, aimY = float(ch) * 0.5f;
            if (GetCursorPos(&pt) && pt.x >= mr.left && pt.x < mr.right &&
                pt.y >= mr.top && pt.y < mr.bottom) {
                inMenu = true;
                aimX = float(pt.x - (mr.left - pad));
                aimY = float(pt.y - (mr.top - pad));
            }
            const float wantGlow = (opt.glow && inMenu) ? (opt.glow * 0.01f) : 0.f;
            const float follow = 1.f - std::exp(-24.f * dtSec);
            if (rslot.curGlow <= 0.005f && wantGlow > 0.005f) {
                rslot.curX = aimX; rslot.curY = aimY;
            } else {
                rslot.curX += (aimX - rslot.curX) * follow;
                rslot.curY += (aimY - rslot.curY) * follow;
            }
            rslot.curGlow += (wantGlow - rslot.curGlow) * follow;
            if (std::abs(wantGlow - rslot.curGlow) < 0.005f) rslot.curGlow = wantGlow;
            if (std::abs(aimX - rslot.curX) < 0.35f) rslot.curX = aimX;
            if (std::abs(aimY - rslot.curY) < 0.35f) rslot.curY = aimY;

            const bool darkTint = (opt.toneMode == GlassToneMode::Dark) ? true
                                : (opt.toneMode == GlassToneMode::Light) ? false
                                : (rslot.avgLum <= 148.f);
            const bool moving = (rslot.curGlow != wantGlow) ||
                                (inMenu && (std::abs(aimX - rslot.curX) > 0.35f || std::abs(aimY - rslot.curY) > 0.35f));
            const bool needDraw = !rslot.rendered || resize || freshTex || labelsChanged || opt != rslot.lastOpt ||
                                  darkTint != rslot.lastDark ||
                                  std::abs(rslot.curX - rslot.lastCurX) > 0.25f ||
                                  std::abs(rslot.curY - rslot.lastCurY) > 0.25f ||
                                  std::abs(rslot.curGlow - rslot.lastGlow) > 0.005f;

            if (needDraw) {
                const float dpiF = std::clamp(dpi / 96.f, 1.f, 5.f);
                const float menuRad = (k >= MenuSlot::kContextBase && cp == 3)
                    ? std::round(5.f * dpiF)
                    : std::round(8.f * dpiF);
                const float inOff = float(inMargin - pad);
                Params p{
                    float(cw), float(ch), dpiF, menuRad,
                    float(pad), float(pad), float(pad + mw), float(pad + mhPx),
                    opt.refract * 0.01f, opt.dispersion * 0.01f, opt.rim * 0.01f, opt.blur * 0.085f,
                    opt.tint * 0.01f, (menuVis && rslot.labelView) ? 1.f : 0.f,
                    darkTint ? 1.f : 0.f, rslot.inputView ? 1.f : 0.f,
                    rslot.curX, rslot.curY, rslot.curGlow, 0.f,
                    float(std::max(1, rslot.inW)), float(std::max(1, rslot.inH)), inOff, inOff
                };
                dc->UpdateSubresource(constants.Get(), 0, nullptr, &p, 0, 0);
                D3D11_VIEWPORT vp{0, 0, float(cw), float(ch), 0, 1};
                dc->RSSetViewports(1, &vp);
                dc->OMSetRenderTargets(1, rslot.outputTarget.GetAddressOf(), nullptr);
                dc->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
                dc->VSSetShader(vertex.Get(), nullptr, 0);
                dc->PSSetShader(shader.Get(), nullptr, 0);
                dc->PSSetConstantBuffers(0, 1, constants.GetAddressOf());
                dc->PSSetSamplers(0, 1, sampler.GetAddressOf());
                ID3D11ShaderResourceView* inputs[] = {rslot.inputView.Get(), rslot.labelView.Get()};
                dc->PSSetShaderResources(0, 2, inputs);
                dc->Draw(3, 0);
                dc->OMSetRenderTargets(0, nullptr, nullptr);
                ID3D11ShaderResourceView* blank[2]{};
                dc->PSSetShaderResources(0, 2, blank);

                POINT origin{};
                ComPtr<IDXGISurface> area;
                if (SUCCEEDED(rslot.surface->BeginDraw(nullptr, IID_PPV_ARGS(&area), &origin))) {
                    ComPtr<ID3D11Texture2D> dstTex;
                    if (SUCCEEDED(area.As(&dstTex))) {
                        D3D11_TEXTURE2D_DESC dd{};
                        dstTex->GetDesc(&dd);
                        if (origin.x >= 0 && origin.y >= 0 &&
                            UINT(origin.x + cw) <= dd.Width && UINT(origin.y + ch) <= dd.Height) {
                            dc->CopySubresourceRegion(dstTex.Get(), 0, origin.x, origin.y, 0,
                                                      rslot.outputTex.Get(), 0, nullptr);
                        }
                    }
                    dstTex.Reset();
                    area.Reset();
                    rslot.surface->EndDraw();
                    anyCommitted = true;
                    rslot.rendered = true;
                    rslot.lastCurX = rslot.curX; rslot.lastCurY = rslot.curY; rslot.lastGlow = rslot.curGlow;
                    rslot.lastDark = darkTint; rslot.lastOpt = opt;
                }
            }

            if (rslot.rendered && menuVis && !g_menuFadingOut[k].load(std::memory_order_acquire)) {
                bool needNotify = false;
                AcquireSRWLockExclusive(&g_menuLock);
                if (slot.menuHwnd == mh && slot.visible && IsWindowVisible(mh) && !isWindowCloaked(mh) &&
                    !g_menuFadingOut[k].load(std::memory_order_acquire) &&
                    (!slot.readyToShow || !IsWindowVisible(gh))) {
                    slot.readyToShow = true;
                    needNotify = true;
                }
                ReleaseSRWLockExclusive(&g_menuLock);
                if (needNotify) PostMessageW(gh, menuSyncMsg, 0, 0);
            } else if (armingGrace) {
                delay = std::min<DWORD>(delay, 8);
            }

            delay = std::min<DWORD>(delay, (moving || inMenu) ? frameMs : 80);
        }

        if (anyCommitted) comp->Commit();
    }
};

class HoverTracker {
    Hover last{};
    ULONGLONG lastHit = 0;
    HWND host{};
public:
    Hover sample(const Segment& s, const Options& opt, bool settling, ULONGLONG now,
                 float left, float right, float rise) {
        POINT pt{};
        if (host != s.host) { host = s.host; last = {}; }
        if (!s.host || s.hidden || settling) return last = {};
        constexpr ULONGLONG hitGraceMs = 55;
        if (!GetCursorPos(&pt)) {
            if (now - lastHit > hitGraceMs) last = {};
            return last;
        }
        const int x = pt.x - s.screenX, y = pt.y - s.screenY;
        const float dpi = std::clamp(s.dpi / 96.f, 1.f, 5.f);
        const int edge = int(std::ceil(3.f * dpi));
        const int lo = -std::max(0, int(std::round(left)));
        const int hi = s.w + std::max(0, int(std::round(right)));
        const bool inBody = x >= lo && x < hi && y >= 0 && y < s.h;
        bool direct = false;
        if (inBody) {
            const HWND hit = WindowFromPoint(pt);
            const HWND root = hit ? GetAncestor(hit, GA_ROOT) : nullptr;
            direct = root == s.tray || root == s.host;
            if (!direct && root && GetWindow(root, GW_OWNER) == s.tray &&
                GetWindowThreadProcessId(root, nullptr) == GetWindowThreadProcessId(s.tray, nullptr)) {
                wchar_t name[32]{};
                direct = GetClassNameW(root, name, 32) && !_wcsicmp(name, L"Button");
            }
        }
        const float bs = barHeightScale(s.h, dpi);
        const int reach = std::max(int(std::ceil(rise)),
            opt.maxScale > 100 ? int(std::round(opt.overflow * dpi * bs)) : 0);
        const bool raised = last.active && reach > 0 && y < 0 && y >= -reach - edge &&
                            x >= lo && x < hi && std::abs(x - last.x) <= s.h * 2;
        const bool onEnd = last.active && inBody && (x < 0 || x >= s.w) &&
            std::abs(x - last.x) <= s.h && y >= edge && y < s.h - edge;
        const bool briefMiss = last.active && now - lastHit <= hitGraceMs &&
            x >= lo - edge && x < hi + edge && y >= -edge && y < s.h + edge;
        if (direct || raised || onEnd) lastHit = now;
        last = {direct || raised || onEnd || briefMiss, std::clamp(x, 0, s.w - 1)};
        return last;
    }
};

class Glass {
    HoverTracker pointer;
    HWND crestWnd{};
    ComPtr<ID3D11Device> gpu;
    ComPtr<ID3D11DeviceContext> context;
    ComPtr<IDCompositionDevice> compositor;
    ComPtr<IDCompositionTarget> bodyTarget, crestTarget;
    ComPtr<IDCompositionVisual> bodyVisual, crestVisual;
    ComPtr<IDCompositionSurface> glassSurface;
    Lens lens;
    MenuGlassRenderer menus;
    SmartScreenCapture smartCap;
    LiveDuplicator liveDupl;
    LiveEngineSource liveEngine;
    LiveWindowSource liveWindows;
    Wallpaper wallpaper;

    Segment current{};
    Canvas canvas{};
    Options last{};
    DockLayer layer;
    LayerFrame pending{}, lastSubmitted{};
    bool crestVisible = false;
    bool excludeCaptureApplied = false;
    bool realtimeFrameReady = false;
    int locateMisses = 0;
    bool dockWantsLiveEngine = false;
    bool dockSegVisible = false;
    bool dockEngagedNow = false;
    RECT dockDemandRect{};
    RECT dockSegScreenRect{};
    RECT lastMonRc{};

    SceneOcc dockOccs[kMaxSceneOccluders]{};
    int dockOccCount = 0;
    uint64_t dockOccHash = 0;
    std::unique_ptr<BYTE[]> dockOwner;
    int dockOwnerW = 0, dockOwnerH = 0;
    RECT dockOwnerRect{};
    uint64_t dockOwnerOccHash = 0;
    bool dockHasDesktopGap = true;
    bool dockHasLiveApp = false;
    bool dockHasStaticOcc = false;
    bool dockHasTranslucentApp = false;
    std::unique_ptr<uint32_t[]> dockComposeBuf;
    int dockComposeCap = 0;
    uint64_t dockUploadedEngGen = 0;
    uint64_t dockUploadedWinGen = 0;
    ULONGLONG lastDockLiveUploadAt = 0;
    Canvas dockComposedCv{};
    float dockCompositeLum = 64.f;
    LiveWindowSource::DeltaBase dockDeltaBase{};
    LiveWindowSource::AppReq dockWinDemand[LiveWindowSource::kMaxApps]{};
    int dockWinDemandCount = 0;

    enum class ActiveSource { None, SmartCap, Wallpaper, Realtime, Composite };
    ActiveSource activeSource = ActiveSource::None;
    ULONGLONG fullyHiddenSince = 0;
    bool secondHideCapDone = false;
    HWND lastCapFg{};
    RECT lastCapFgRect{};
    BOOL lastCapZoomed = FALSE;
    ULONGLONG fgChangedAt = 0;
    ULONGLONG lastOcclCheck = 0;
    bool cachedWindowBehind = false;

    static void queryDockOccluders(const RECT& target, const Segment& s, HWND crest,
                                   SceneOcc (&outOccs)[kMaxSceneOccluders],
                                   int& outCount, uint64_t& outHash) {
        struct Query {
            RECT target;
            HWND tray, host, crest, pop;
            DWORD trayTid;
            SceneOcc* occs;
            int count = 0;
            uint64_t hash = 14695981039346656037ull;
            int order = 0;
            static BOOL CALLBACK visit(HWND w, LPARAM lp) {
                auto* q = reinterpret_cast<Query*>(lp);
                if (w == q->tray || w == q->host || w == q->crest || w == q->pop) return TRUE;
                for (int k = 0; k < kMaxMenuSlots; ++k) {
                    if (w == g_menuHwndFast[k].load(std::memory_order_relaxed) ||
                        w == g_menuGlassFast[k].load(std::memory_order_relaxed)) return TRUE;
                }
                if (!IsWindowVisible(w) || IsIconic(w)) return TRUE;
                DWORD clk = 0;
                if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_CLOAKED, &clk, sizeof(clk))) && clk != 0) return TRUE;
                const LONG_PTR ex = GetWindowLongPtrW(w, GWL_EXSTYLE);
                if (ex & WS_EX_TRANSPARENT) return TRUE;
                if (ex & WS_EX_LAYERED) {
                    BYTE a = 255;
                    DWORD fl = 0;
                    if (GetLayeredWindowAttributes(w, nullptr, &a, &fl) && (fl & LWA_ALPHA) && a < 16) return TRUE;
                }
                wchar_t cls[64]{};
                if (GetClassNameW(w, cls, 64)) {
                    if (!wcscmp(cls, L"SIBResizeLayer") || !wcscmp(cls, L"tooltips_class32") ||
                        !wcscmp(cls, L"TaskListThumbnailWnd") || !wcscmp(cls, L"Progman") ||
                        !wcscmp(cls, L"WorkerW") || !wcsncmp(cls, L"WPE", 3) ||
                        !wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd") ||
                        !wcscmp(cls, L"SIBTranslucentLayer") || !wcscmp(cls, L"Windows.UI.Core.CoreWindow") ||
                        !wcscmp(cls, L"EdgeUiInputTopWndClass") || !wcscmp(cls, L"EdgeUiInputWndClass") ||
                        !wcscmp(cls, L"DummyDwmListenerWindow") || !wcscmp(cls, L"MultitaskingViewFrame")) return TRUE;
                    if (q->tray && !wcscmp(cls, L"Button") && GetWindow(w, GW_OWNER) == q->tray &&
                        GetWindowThreadProcessId(w, nullptr) == q->trayTid) return TRUE;
                }
                RECT wr{};
                if (FAILED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &wr, sizeof(wr)))) {
                    if (!GetWindowRect(w, &wr)) return TRUE;
                }
                if ((wr.right - wr.left) < 48 || (wr.bottom - wr.top) < 48) return TRUE;
                RECT inter{};
                if (!IntersectRect(&inter, &wr, &q->target) ||
                    (inter.right - inter.left) < 4 || (inter.bottom - inter.top) < 4) return TRUE;
                const bool live = isOpaquePrintableWindow(w);
                if (!live && (ex & WS_EX_TOOLWINDOW)) return TRUE;
                if (q->count < kMaxSceneOccluders) {
                    q->occs[q->count++] = {w, wr, live ? windowCornerRadius(w) : 0, live, false};
                }
                const uint64_t v1 = uint64_t(reinterpret_cast<uintptr_t>(w)) ^ (uint64_t(++q->order) << 48) ^ (live ? 0x100000000ull : 0ull);
                const uint64_t v2 = (uint64_t(uint16_t(wr.left)) << 48) | (uint64_t(uint16_t(wr.top)) << 32) |
                                    (uint64_t(uint16_t(wr.right)) << 16) | uint64_t(uint16_t(wr.bottom));
                q->hash ^= v1; q->hash *= 1099511628211ull;
                q->hash ^= v2; q->hash *= 1099511628211ull;
                return TRUE;
            }
        } q{target, s.tray, s.host, crest, g_stripPopup.load(std::memory_order_relaxed),
            s.tray ? GetWindowThreadProcessId(s.tray, nullptr) : 0u, outOccs};
        EnumWindows(Query::visit, reinterpret_cast<LPARAM>(&q));
        outCount = q.count;
        outHash = q.hash;
    }

    Spring spL{}, spR{}, spBulge{}, spBulgeX{};
    float lightX = 0.f, strength = 0.f, ovalAspectCur = 1.55f;
    bool renderedValid = false;
    float lastExL = -1.f, lastExR = -1.f, lastBgH = -1.f, lastBgX = -1.f, lastLightX = -1.f, lastStrength = -1.f, lastAspect = 1.55f;
    bool lastDark = true, lastSrcReady = false;

    void setCaptureExclusion(bool exclude) {
        if (exclude == excludeCaptureApplied) return;
        const DWORD aff = exclude ? WDA_EXCLUDEFROMCAPTURE : WDA_NONE;
        if (current.tray && owned(current.tray)) SetWindowDisplayAffinity(current.tray, aff);
        if (current.host && owned(current.host)) SetWindowDisplayAffinity(current.host, aff);
        if (crestWnd && IsWindow(crestWnd)) SetWindowDisplayAffinity(crestWnd, aff);
        excludeCaptureApplied = exclude;
    }

    void hideCrest() { crestVisible = false; }

    void prepareLayer(const Segment& s, const Options& opt) {
        const float dpi = std::clamp(s.dpi / 96.f, 1.f, 5.f);
        const int diameter = std::min(int(std::round(opt.radius * dpi * 2.f)), s.h);
        pending = {s, {}, diameter, false};
    }

    HRESULT bind(HWND host) {
        crestWnd = layer.attach(host);
        if (!crestWnd) return E_FAIL;
        HRESULT hr = E_FAIL;
        for (auto driver : {D3D_DRIVER_TYPE_HARDWARE, D3D_DRIVER_TYPE_WARP}) {
            hr = D3D11CreateDevice(nullptr, driver, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                    nullptr, 0, D3D11_SDK_VERSION, gpu.ReleaseAndGetAddressOf(), nullptr,
                    context.ReleaseAndGetAddressOf());
            if (SUCCEEDED(hr)) break;
        }
        CHECK_HR(hr);
        CHECK_HR(lens.init(gpu.Get()));
        ComPtr<IDXGIDevice> dxgi;
        CHECK_HR(gpu.As(&dxgi));
        CHECK_HR(DCompositionCreateDevice(dxgi.Get(), IID_PPV_ARGS(&compositor)));

        CHECK_HR(compositor->CreateTargetForHwnd(host, TRUE, &bodyTarget));
        CHECK_HR(compositor->CreateVisual(&bodyVisual));
        CHECK_HR(bodyTarget->SetRoot(bodyVisual.Get()));

        CHECK_HR(compositor->CreateTargetForHwnd(crestWnd, TRUE, &crestTarget));
        CHECK_HR(compositor->CreateVisual(&crestVisual));
        CHECK_HR(crestTarget->SetRoot(crestVisual.Get()));
        g_menuRendererReady.store(true, std::memory_order_release);
        menus.scanExisting();
        return S_OK;
    }

    HRESULT upload(int w, int h) {
        auto* dst = glassSurface.Get();
        POINT origin{};
        ComPtr<IDXGISurface> area;
        CHECK_HR(dst->BeginDraw(nullptr, IID_PPV_ARGS(&area), &origin));
        ComPtr<ID3D11Texture2D> texture;
        HRESULT hr = area.As(&texture);
        if (SUCCEEDED(hr)) {
            D3D11_TEXTURE2D_DESC desc{};
            texture->GetDesc(&desc);
            if (origin.x < 0 || origin.y < 0 || UINT(origin.x + w) > desc.Width ||
                UINT(origin.y + h) > desc.Height) {
                hr = E_BOUNDS;
            } else {
                context->CopySubresourceRegion(texture.Get(), 0, origin.x, origin.y, 0,
                                               lens.result(), 0, nullptr);
            }
        }
        texture.Reset();
        area.Reset();
        const HRESULT end = dst->EndDraw();
        CHECK_HR(hr);
        return end;
    }

public:
    Hover sampleHover(const Segment& s, const Options& opt, bool settling, ULONGLONG now) {
        return pointer.sample(s, opt, settling, now, spL.x, spR.x, spBulge.x);
    }
    void submitLayer(const Segment& s) {
        if (!crestWnd) return;
        LayerFrame next{};
        if (s.host && s.host == pending.segment.host) {
            next = pending;
            next.show = renderedValid && canvas.padT > 0;
            next.canvas = canvas;
        }
        if (next == lastSubmitted) return;
        lastSubmitted = next;
        layer.submit(next);
    }
    void tickMenus(const Options& opt, float dtSec, DWORD& delay) {
        RECT menuDemand[kMaxMenuSlots]{};
        int menuDemandCount = 0;
        LiveWindowSource::AppReq menuWinDemand[LiveWindowSource::kMaxApps]{};
        int menuWinDemandCount = 0;
        bool menuWantsStaticDesktop = false;
        menus.tick(gpu.Get(), context.Get(), compositor.Get(), liveEngine, liveWindows,
                   dockSegVisible ? &dockSegScreenRect : nullptr, current.tray,
                   opt, dtSec, delay, menuDemand, menuDemandCount,
                   menuWinDemand, menuWinDemandCount, menuWantsStaticDesktop);

        RECT allDemand[1 + kMaxMenuSlots]{};
        int totalDemand = 0;
        if (dockWantsLiveEngine) allDemand[totalDemand++] = dockDemandRect;
        for (int i = 0; i < menuDemandCount && totalDemand < 1 + kMaxMenuSlots; ++i) {
            allDemand[totalDemand++] = menuDemand[i];
        }
        RECT monRc = lastMonRc;
        if (monRc.right <= monRc.left || monRc.bottom <= monRc.top) {
            monRc = {0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
        }
        const DWORD minLiveMs = (opt.frameMs <= 22) ? 33u : 45u;
        const bool allowStaticDesktop = menuWantsStaticDesktop || (dockWantsLiveEngine && dockHasTranslucentApp);
        liveEngine.setDemand(monRc, allDemand, totalDemand, minLiveMs, allowStaticDesktop);

        LiveWindowSource::AppReq allApps[LiveWindowSource::kMaxApps]{};
        int allAppCount = 0;
        auto addApp = [&](const LiveWindowSource::AppReq& req) {
            if (!req.hwnd) return;
            for (int i = 0; i < allAppCount; ++i) {
                if (allApps[i].hwnd == req.hwnd) {
                    UnionRect(&allApps[i].roi, &allApps[i].roi, &req.roi);
                    return;
                }
            }
            if (allAppCount < LiveWindowSource::kMaxApps) allApps[allAppCount++] = req;
        };
        for (int i = 0; i < menuWinDemandCount; ++i) addApp(menuWinDemand[i]);
        for (int i = 0; i < dockWinDemandCount; ++i) addApp(dockWinDemand[i]);
        liveWindows.setDemand(allApps, allAppCount, minLiveMs, menuWinDemandCount > 0, dockEngagedNow);
    }
    ~Glass() { clear(); }
    void clear() {
        g_menuRendererReady.store(false, std::memory_order_release);
        liveWindows.stop();
        liveEngine.stop();
        menus.clear();
        hideCrest();
        setCaptureExclusion(false);
        if (bodyTarget) bodyTarget->SetRoot(nullptr);
        if (crestTarget) crestTarget->SetRoot(nullptr);
        if (compositor) compositor->Commit();
        glassSurface.Reset();
        bodyVisual.Reset(); crestVisual.Reset();
        bodyTarget.Reset(); crestTarget.Reset();
        compositor.Reset();
        liveDupl.reset();
        smartCap.reset();
        lens.releaseDevice();
        wallpaper.reset();
        context.Reset(); gpu.Reset();
        layer.detach();
        pending = {};
        lastSubmitted = {};
        crestWnd = nullptr;
        current = {}; canvas = {};
        spL.reset(); spR.reset(); spBulge.reset(); spBulgeX.reset();
        realtimeFrameReady = false;
        locateMisses = 0;
        dockWantsLiveEngine = false;
        dockSegVisible = false;
        dockEngagedNow = false;
        dockDemandRect = {};
        dockSegScreenRect = {};
        lastMonRc = {};
        dockOccCount = 0;
        dockOccHash = 0;
        dockOwner.reset();
        dockOwnerW = dockOwnerH = 0;
        dockOwnerRect = {};
        dockOwnerOccHash = 0;
        dockHasDesktopGap = true;
        dockHasLiveApp = false;
        dockHasStaticOcc = false;
        dockHasTranslucentApp = false;
        dockComposeBuf.reset();
        dockComposeCap = 0;
        dockUploadedEngGen = 0;
        dockUploadedWinGen = 0;
        lastDockLiveUploadAt = 0;
        dockComposedCv = {};
        dockCompositeLum = 64.f;
        dockDeltaBase.reset();
        dockWinDemandCount = 0;
        activeSource = ActiveSource::None;
        fullyHiddenSince = 0;
        secondHideCapDone = false;
        lastCapFg = nullptr;
        lastCapFgRect = {};
        lastCapZoomed = FALSE;
        fgChangedAt = 0;
        lastOcclCheck = 0;
        cachedWindowBehind = false;
        renderedValid = false;
        strength = 0.f; ovalAspectCur = 1.55f; lastAspect = 1.55f;
    }

    HRESULT frame(const Segment& s, const Options& opt, const DockMotion& dm,
                  Hover hover, bool revealSettling, float dtSec, DWORD& delay) {
        dockWantsLiveEngine = false;
        dockSegVisible = false;
        dockEngagedNow = false;
        dockWinDemandCount = 0;
        dockHasTranslucentApp = false;
        if (!s.host) {
            if (current.host && owned(current.host) && IsWindow(current.host) && ++locateMisses < 25) {
                if (!IsWindowVisible(current.host)) hideCrest();
                delay = 35;
                return S_FALSE;
            }
            if (current.host) clear();
            hideCrest();
            delay = 1500;
            return S_FALSE;
        }
        locateMisses = 0;
        if (current.host && (current.host != s.host || current.tray != s.tray)) clear();
        const Canvas cv = computeCanvas(s, opt);
        if (cv.w < 16 || cv.h < 16) { if (current.host) clear(); hideCrest(); delay = 1500; return S_FALSE; }
        if (!bodyTarget) CHECK_HR(bind(s.host));
        lens.setMaxMips(wantMipLevels(opt.blur));

        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        lastMonRc = {0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
        if (HMONITOR hm = MonitorFromWindow(s.tray, MONITOR_DEFAULTTOPRIMARY)) {
            if (GetMonitorInfoW(hm, &mi)) lastMonRc = mi.rcMonitor;
        }

        const bool segGeomChanged = (s.x != current.x || s.y != current.y || s.w != current.w ||
                                     s.h != current.h || s.dpi != current.dpi ||
                                     s.screenX != current.screenX || s.screenY != current.screenY);
        const bool optChanged = opt != last;
        const bool modeChanged = opt.backdrop != last.backdrop;
        const bool mipsChanged = wantMipLevels(opt.blur) != wantMipLevels(last.blur);
        const bool resize = cv.w != canvas.w || cv.h != canvas.h || cv.padT != canvas.padT ||
                            s.h != current.h || !glassSurface;

        if (resize) {
            CHECK_HR(lens.resize(gpu.Get(), cv.w, cv.h));
            CHECK_HR(compositor->CreateSurface(cv.w, cv.h, DXGI_FORMAT_B8G8R8A8_UNORM,
                     DXGI_ALPHA_MODE_PREMULTIPLIED, glassSurface.ReleaseAndGetAddressOf()));
            CHECK_HR(bodyVisual->SetContent(glassSurface.Get()));
            CHECK_HR(crestVisual->SetContent(glassSurface.Get()));
            realtimeFrameReady = false;
        }
        if (resize || cv.hostX != canvas.hostX || cv.hostY != canvas.hostY || cv.padT != canvas.padT) {
            CHECK_HR(bodyVisual->SetOffsetX(float(cv.hostX)));
            CHECK_HR(bodyVisual->SetOffsetY(float(cv.hostY - cv.padT)));
        }

        if (opt.backdrop == BackdropMode::Realtime) {
            current.tray = s.tray;
            current.host = s.host;
            setCaptureExclusion(true);
        } else {
            if (excludeCaptureApplied) setCaptureExclusion(false);
            if (liveDupl.active) { liveDupl.reset(); realtimeFrameReady = false; }
        }

        if (s.hidden) {
            hideCrest();
            prepareLayer(s, opt);
            spL.reset(); spR.reset(); spBulge.reset();
            strength = 0.f;

            const ULONGLONG nowH = GetTickCount64();
            bool freshBackdrop = false;
            float avgLum = (activeSource == ActiveSource::SmartCap && smartCap.hasLiveFrame)
                         ? smartCap.avgLum : wallpaper.avgLum;
            if (opt.backdrop == BackdropMode::Smart) {
                if (isTrayVisibleForReveal(s.tray)) {
                    fullyHiddenSince = 0;
                    secondHideCapDone = false;
                    fgChangedAt = 0;
                    const bool canCap = smartCap.canServe(cv);
                    cachedWindowBehind = canCap ? hasWindowBehindDock(s, crestWnd) : false;
                    lastOcclCheck = nowH;
                    if (!cachedWindowBehind) {
                        smartCap.invalidate();
                        if (wallpaper.syncFromLiveEngine(liveEngine, lens, gpu.Get(), context.Get(), cv,
                                                         activeSource != ActiveSource::Wallpaper)) {
                            activeSource = ActiveSource::Wallpaper;
                            freshBackdrop = true;
                            avgLum = wallpaper.avgLum;
                        } else if (activeSource != ActiveSource::Wallpaper) {
                            if (wallpaper.uploadCached(lens, gpu.Get(), context.Get(), cv)) {
                                activeSource = ActiveSource::Wallpaper;
                                freshBackdrop = true;
                                avgLum = wallpaper.avgLum;
                            } else if (wallpaper.refresh(lens, gpu.Get(), context.Get(), cv, s.tray, true,
                                                         liveEngine.isEngineActive())) {
                                activeSource = ActiveSource::Wallpaper;
                                freshBackdrop = true;
                                avgLum = wallpaper.avgLum;
                            }
                        }
                    }
                    delay = 8;
                } else {
                    const bool fullyGone = isFullyHiddenForCapture(s.tray, s.host, crestWnd, crestVisible);
                    if (!fullyGone) {
                        fullyHiddenSince = 0;
                        secondHideCapDone = false;
                        fgChangedAt = 0;
                        delay = 25;
                    } else {
                        HWND fg = GetForegroundWindow();
                        RECT fgRc{};
                        if (fg) GetWindowRect(fg, &fgRc);
                        const BOOL fgZoomed = fg ? IsZoomed(fg) : FALSE;
                        if (fullyHiddenSince == 0) {
                            fullyHiddenSince = nowH;
                            secondHideCapDone = false;
                            fgChangedAt = 0;
                            lastCapFg = fg;
                            lastCapFgRect = fgRc;
                            lastCapZoomed = fgZoomed;
                        } else if (fg != lastCapFg || !EqualRect(&fgRc, &lastCapFgRect) || fgZoomed != lastCapZoomed) {
                            lastCapFg = fg;
                            lastCapFgRect = fgRc;
                            lastCapZoomed = fgZoomed;
                            fgChangedAt = nowH;
                        }
                        const ULONGLONG hiddenFor = nowH - fullyHiddenSince;
                        if (hiddenFor < 180) {
                            delay = 35;
                        } else {
                            POINT cp{};
                            const int monBot = monitorBottom(s.tray);
                            const bool nearBottom = GetCursorPos(&cp) && cp.y >= monBot - 220;
                            const bool secondCapDue = !secondHideCapDone && hiddenFor >= 440;
                            const bool fgCapDue = fgChangedAt != 0 && (nowH - fgChangedAt) >= 180;
                            const DWORD capInterval = nearBottom ? 110 : 1500;
                            const bool forceCap = secondCapDue || fgCapDue ||
                                                  segGeomChanged || resize || modeChanged ||
                                                  activeSource != ActiveSource::SmartCap ||
                                                  !smartCap.hasUploadedCanvas(cv);
                            freshBackdrop = smartCap.captureIfDue(lens, gpu.Get(), context.Get(), cv, s.tray,
                                                                  forceCap, capInterval);
                            if (secondCapDue) secondHideCapDone = true;
                            if (fgCapDue) fgChangedAt = 0;
                            if (freshBackdrop) {
                                activeSource = ActiveSource::SmartCap;
                                avgLum = smartCap.avgLum;
                            }
                            delay = nearBottom ? 50 : ((fgChangedAt || !secondHideCapDone) ? 45 : 220);
                        }
                    }
                }
            } else {
                fullyHiddenSince = 0;
                secondHideCapDone = false;
                fgChangedAt = 0;
                delay = isTrayVisibleForReveal(s.tray) ? 8 : 1000;
            }

            if (freshBackdrop || segGeomChanged || resize || optChanged || !renderedValid) {
                bool darkTint = (opt.toneMode == GlassToneMode::Dark) ? true
                              : (opt.toneMode == GlassToneMode::Light) ? false
                              : (avgLum <= 142.f);
                MorphParams restMp{};
                const bool srcReady = (activeSource == ActiveSource::SmartCap && smartCap.hasLiveFrame) || wallpaper.ready;
                lens.render(context.Get(), cv, s, opt, restMp, float(cv.padL) + float(s.w) * 0.5f,
                            0.f, darkTint, srcReady);
                CHECK_HR(upload(cv.w, cv.h));
                CHECK_HR(compositor->Commit());
                renderedValid = true;
                lastExL = lastExR = lastBgH = lastStrength = 0.f;
                lastBgX = lastLightX = float(cv.padL) + float(s.w) * 0.5f;
                lastDark = darkTint;
                lastSrcReady = srcReady;
            }
            current = s;
            canvas = cv;
            last = opt;
            return S_OK;
        }

        fullyHiddenSince = 0;
        secondHideCapDone = false;
        fgChangedAt = 0;
        const ULONGLONG now = GetTickCount64();

        const bool offBottom = (s.screenY + s.h > monitorBottom(s.tray) + 2);
        if (offBottom && renderedValid && !resize && !optChanged &&
            s.w == current.w && s.h == current.h && s.dpi == current.dpi &&
            s.x == current.x && s.y == current.y) {
            crestVisible = true;
            pending.segment.hidden = false;
            delay = 16;
            return S_FALSE;
        }

        dockSegVisible = true;
        dockSegScreenRect = {s.screenX, s.screenY, s.screenX + s.w, s.screenY + s.h};

        const bool overBar = hover.active;
        const bool engaged = !revealSettling && (overBar || dm.weight > 0.01f);
        dockEngagedNow = engaged;

        bool freshBackdrop = false;
        bool sourceReady = false;
        float avgLum = 64.f;
        DWORD dockLiveDeferMs = 0;
        const ULONGLONG dockLiveMinMs = engaged ? 22u : 33u;

        if (opt.backdrop == BackdropMode::Realtime) {
            HMONITOR hm = MonitorFromWindow(s.tray, MONITOR_DEFAULTTOPRIMARY);
            if (liveDupl.grab(lens, gpu.Get(), context.Get(), cv, hm)) {
                freshBackdrop = true;
                realtimeFrameReady = true;
                activeSource = ActiveSource::Realtime;
            }
            if (realtimeFrameReady) {
                sourceReady = true;
                avgLum = smartCap.hasLiveFrame ? smartCap.avgLum : wallpaper.avgLum;
            } else {
                const bool needWp = resize || segGeomChanged || modeChanged ||
                                    activeSource != ActiveSource::Wallpaper || !wallpaper.ready;
                if (needWp || !engaged) {
                    if (wallpaper.refresh(lens, gpu.Get(), context.Get(), cv, s.tray, needWp)) {
                        freshBackdrop = true;
                    }
                    if (wallpaper.ready) activeSource = ActiveSource::Wallpaper;
                }
                sourceReady = wallpaper.ready;
                avgLum = wallpaper.avgLum;
            }
        } else if (opt.backdrop == BackdropMode::Smart) {
            const RECT dockCvRect{cv.screenX, cv.screenY, cv.screenX + cv.w, cv.screenY + cv.h};
            const DWORD occlInterval = revealSettling ? 35 : (engaged ? 75 : 120);
            if (current.hidden || segGeomChanged || modeChanged || !lastOcclCheck ||
                (now - lastOcclCheck) >= occlInterval) {
                SceneOcc probeOccs[kMaxSceneOccluders]{};
                int probeCount = 0;
                uint64_t lHash = 0;
                queryDockOccluders(dockCvRect, s, crestWnd, probeOccs, probeCount, lHash);
                if (!lastOcclCheck || lHash != dockOccHash) {
                    dockOccCount = probeCount;
                    for (int i = 0; i < probeCount; ++i) dockOccs[i] = probeOccs[i];
                    dockOccHash = lHash;
                }
                cachedWindowBehind = (dockOccCount > 0);
                lastOcclCheck = now;
            }

            if (dockOccCount > 0) {
                uint64_t dockTransMask = 0;
                for (int i = 0; i < dockOccCount; ++i) {
                    const bool tr = dockOccs[i].liveApp && liveWindows.isTranslucent(dockOccs[i].hwnd);
                    dockOccs[i].translucent = tr;
                    if (tr) dockTransMask |= (1ull << (i & 63));
                }
                const uint64_t effDockHash = dockOccHash ^ (dockTransMask * 0x9E3779B97F4A7C15ULL);
                const bool ownerRebuilt = buildOwnerMap(
                    dockOwner, dockOwnerW, dockOwnerH, dockOwnerRect, dockOwnerOccHash,
                    dockCvRect, cv.w, cv.h, effDockHash, dockOccs, dockOccCount,
                    dockHasDesktopGap, dockHasLiveApp, dockHasStaticOcc, dockHasTranslucentApp);
                if (dockHasDesktopGap) {
                    dockWantsLiveEngine = true;
                    dockDemandRect = dockCvRect;
                }
                if (dockHasLiveApp) {
                    for (int i = 0; i < dockOccCount && dockWinDemandCount < LiveWindowSource::kMaxApps; ++i) {
                        if (dockOccs[i].visibleInRoi && dockOccs[i].liveApp && dockOccs[i].hwnd) {
                            RECT inter{};
                            if (IntersectRect(&inter, &dockOccs[i].extRect, &dockCvRect)) {
                                dockWinDemand[dockWinDemandCount++] = {dockOccs[i].hwnd, inter};
                            }
                        }
                    }
                }
                if (dockHasDesktopGap && !liveEngine.hasFrame() && !wallpaper.hasCached(cv)) {
                    wallpaper.refresh(lens, gpu.Get(), context.Get(), cv, s.tray, true,
                                      liveEngine.isEngineActive());
                }
                const uint64_t liveEngGen = (dockHasDesktopGap && liveEngine.hasFrame())
                                          ? liveEngine.generation() : 0;
                const uint64_t liveWinGen = dockHasLiveApp
                                          ? liveWindows.generationFor(dockOccs, dockOccCount) : 0;
                const bool hardCompose = resize || segGeomChanged || modeChanged || mipsChanged || ownerRebuilt ||
                                         activeSource != ActiveSource::Composite || dockComposedCv != cv;
                bool needCompose = hardCompose || liveEngGen != dockUploadedEngGen || liveWinGen != dockUploadedWinGen;
                if (needCompose && !hardCompose && lastDockLiveUploadAt != 0) {
                    const ULONGLONG elapsed = now - lastDockLiveUploadAt;
                    if (elapsed < dockLiveMinMs) {
                        needCompose = false;
                        dockLiveDeferMs = DWORD(dockLiveMinMs - elapsed);
                    }
                }
                if (needCompose) {
                    const int count = cv.w * cv.h;
                    if (!dockComposeBuf || dockComposeCap < count) {
                        dockComposeBuf.reset(new(std::nothrow) uint32_t[size_t(count)]);
                        dockComposeCap = dockComposeBuf ? count : 0;
                    }
                    if (dockComposeBuf && dockOwner) {
                        const bool haveSmartCap = smartCap.copyCropInto(cv, dockComposeBuf.get());
                        bool haveBase = haveSmartCap;
                        if (!haveBase) haveBase = wallpaper.copyCachedInto(cv, dockComposeBuf.get());
                        if (!haveBase) {
                            for (int i = 0; i < count; ++i) dockComposeBuf[i] = 0xFF14161Cu;
                        }
                        uint64_t appliedEngGen = 0;
                        uint64_t appliedWinGen = 0;
                        bool cleanDesktopReady = !dockHasDesktopGap;
                        if (dockHasDesktopGap) {
                            if (liveEngGen != 0 &&
                                liveEngine.compositeOwnerInto(cv.screenX, cv.screenY, cv.w, cv.h,
                                                              dockOwner.get(), dockComposeBuf.get())) {
                                appliedEngGen = liveEngGen;
                                haveBase = true;
                                cleanDesktopReady = true;
                            } else if (wallpaper.copyCachedDesktopInto(cv, dockOwner.get(), dockComposeBuf.get())) {
                                haveBase = true;
                                cleanDesktopReady = true;
                            }
                        }
                        if (liveWinGen != 0 && (!dockHasTranslucentApp || cleanDesktopReady) &&
                            liveWindows.compositeOwnerInto(cv.screenX, cv.screenY, cv.w, cv.h,
                                                           dockOwner.get(), dockOccs, dockOccCount,
                                                           dockHasTranslucentApp, dockComposeBuf.get(),
                                                           haveSmartCap ? &dockDeltaBase : nullptr,
                                                           haveSmartCap ? smartCap.generation() : 0, effDockHash)) {
                            appliedWinGen = liveWinGen;
                            haveBase = true;
                        }
                        double lumSum = 0.0;
                        int lumN = 0;
                        for (int y = cv.padT; y < cv.h; ++y) {
                            const uint32_t* row = dockComposeBuf.get() + size_t(y) * cv.w;
                            for (int x = cv.padL; x < cv.padL + s.w; ++x) {
                                if (((x + y) & 7) == 0) {
                                    const uint32_t px = row[x];
                                    lumSum += 0.114 * (px & 255u) + 0.587 * ((px >> 8) & 255u) + 0.299 * ((px >> 16) & 255u);
                                    ++lumN;
                                }
                            }
                        }
                        if (lumN > 0) {
                            const float measured = float(lumSum / double(lumN));
                            const bool smoothLum = (activeSource == ActiveSource::Composite && dockComposedCv == cv);
                            dockCompositeLum = smoothLum ? (dockCompositeLum * 0.80f + measured * 0.20f) : measured;
                        }
                        if (haveBase && SUCCEEDED(lens.feed(gpu.Get(), context.Get(), dockComposeBuf.get(), cv.w, cv.h))) {
                            freshBackdrop = true;
                            activeSource = ActiveSource::Composite;
                            dockComposedCv = cv;
                            dockUploadedEngGen = appliedEngGen;
                            dockUploadedWinGen = appliedWinGen;
                            lastDockLiveUploadAt = now;
                        }
                    }
                }
                sourceReady = (activeSource == ActiveSource::Composite) || smartCap.hasLiveFrame || wallpaper.ready;
                avgLum = (activeSource == ActiveSource::Composite) ? dockCompositeLum
                       : (smartCap.hasLiveFrame ? smartCap.avgLum : wallpaper.avgLum);
            } else {
                if (smartCap.hasLiveFrame) smartCap.invalidate();
                dockWantsLiveEngine = true;
                dockDemandRect = dockCvRect;
                const bool needWp = resize || segGeomChanged || modeChanged || mipsChanged ||
                                    activeSource != ActiveSource::Wallpaper || !wallpaper.ready;
                if (liveEngine.hasFrame()) {
                    const bool hasNewLive = needWp || wallpaper.hasNewLiveEngine(liveEngine, cv);
                    bool allowLive = hasNewLive;
                    if (allowLive && !needWp && lastDockLiveUploadAt != 0) {
                        const ULONGLONG elapsed = now - lastDockLiveUploadAt;
                        if (elapsed < dockLiveMinMs) {
                            allowLive = false;
                            dockLiveDeferMs = DWORD(dockLiveMinMs - elapsed);
                        }
                    }
                    if (allowLive && wallpaper.syncFromLiveEngine(liveEngine, lens, gpu.Get(), context.Get(), cv, needWp)) {
                        freshBackdrop = true;
                        activeSource = ActiveSource::Wallpaper;
                        lastDockLiveUploadAt = now;
                    } else if (activeSource != ActiveSource::Wallpaper &&
                               wallpaper.uploadCached(lens, gpu.Get(), context.Get(), cv)) {
                        freshBackdrop = true;
                        activeSource = ActiveSource::Wallpaper;
                    }
                } else if (activeSource != ActiveSource::Wallpaper && !resize && !segGeomChanged && !modeChanged &&
                           wallpaper.uploadCached(lens, gpu.Get(), context.Get(), cv)) {
                    freshBackdrop = true;
                    activeSource = ActiveSource::Wallpaper;
                } else if (needWp || (wallpaper.isFromEngine() && !liveEngine.isEngineActive() && !EngineWindow::isRunning()) ||
                           (!engaged && spBulge.x <= 0.05f)) {
                    const bool forceRefresh = needWp || (wallpaper.isFromEngine() && !liveEngine.isEngineActive() && !EngineWindow::isRunning());
                    if (wallpaper.refresh(lens, gpu.Get(), context.Get(), cv, s.tray, forceRefresh,
                                          liveEngine.isEngineActive())) {
                        freshBackdrop = true;
                    }
                    if (wallpaper.ready) activeSource = ActiveSource::Wallpaper;
                }
                sourceReady = wallpaper.ready;
                avgLum = wallpaper.avgLum;
            }
        } else {
            dockWantsLiveEngine = true;
            dockDemandRect = {cv.screenX, cv.screenY, cv.screenX + cv.w, cv.screenY + cv.h};
            const bool needWp = resize || segGeomChanged || modeChanged || mipsChanged ||
                                activeSource != ActiveSource::Wallpaper || !wallpaper.ready;
            if (liveEngine.hasFrame()) {
                const bool hasNewLive = needWp || wallpaper.hasNewLiveEngine(liveEngine, cv);
                bool allowLive = hasNewLive;
                if (allowLive && !needWp && lastDockLiveUploadAt != 0) {
                    const ULONGLONG elapsed = now - lastDockLiveUploadAt;
                    if (elapsed < dockLiveMinMs) {
                        allowLive = false;
                        dockLiveDeferMs = DWORD(dockLiveMinMs - elapsed);
                    }
                }
                if (allowLive && wallpaper.syncFromLiveEngine(liveEngine, lens, gpu.Get(), context.Get(), cv, needWp)) {
                    freshBackdrop = true;
                    activeSource = ActiveSource::Wallpaper;
                    lastDockLiveUploadAt = now;
                }
            } else if (needWp || (wallpaper.isFromEngine() && !liveEngine.isEngineActive() && !EngineWindow::isRunning()) ||
                       (!engaged && spBulge.x <= 0.05f)) {
                const bool forceRefresh = needWp || (wallpaper.isFromEngine() && !liveEngine.isEngineActive() && !EngineWindow::isRunning());
                if (wallpaper.refresh(lens, gpu.Get(), context.Get(), cv, s.tray, forceRefresh,
                                      liveEngine.isEngineActive())) {
                    freshBackdrop = true;
                }
                if (wallpaper.ready) activeSource = ActiveSource::Wallpaper;
            }
            sourceReady = wallpaper.ready;
            avgLum = wallpaper.avgLum;
        }

        const bool darkTint = (opt.toneMode == GlassToneMode::Dark) ? true
                            : (opt.toneMode == GlassToneMode::Light) ? false
                            : (avgLum <= 142.f);

        const float dpi = std::clamp(s.dpi / 96.f, 1.f, 5.f);

        float aimSegX = float(s.w) * 0.5f;
        if (dm.hoverList) aimSegX = dm.focusX;
        else if (overBar) aimSegX = float(hover.x);
        else aimSegX = std::clamp(lightX - float(cv.padL), 0.f, float(s.w));
        const float aimCanvasX = float(cv.padL) + std::clamp(aimSegX, 0.f, float(s.w));

        const float wantGlow = (opt.glow && overBar) ? (opt.glow * 0.01f) : 0.f;
        const float follow = 1.f - std::pow(0.015f, dtSec * (opt.speed / 22.f));
        if (strength == 0.f || std::abs(aimCanvasX - lightX) < 0.4f) lightX = aimCanvasX;
        else lightX += (aimCanvasX - lightX) * std::clamp(follow, 0.12f, 0.85f);
        strength += (wantGlow - strength) * std::clamp(follow * 0.85f, 0.10f, 0.75f);
        if (std::abs(wantGlow - strength) < 0.004f) strength = wantGlow;

        const float bs = barHeightScale(s.h, dpi);
        const float stretchScale = opt.stretch * 0.01f;
        const float bulgeScale = opt.bulge * 0.01f;
        const float normPos = std::clamp(aimSegX / std::max(1.f, float(s.w)), 0.f, 1.f);
        const float scaleExtra = std::max(0.18f, (opt.maxScale - 100) * 0.01f);
        const float iconFactor = std::max(dm.weight, overBar ? 0.72f : 0.f);

        float tgtL = 0.f, tgtR = 0.f, tgtBulge = 0.f;
        if (engaged && stretchScale > 0.f) {
            const float fallbackW = overBar ? (20.f * dpi * bs * scaleExtra) : 0.f;
            const float totalExtra = std::max(dm.extraWidthPx, fallbackW * 0.65f) * stretchScale
                                   + dm.clickWave * 4.5f * dpi * bs * stretchScale;
            const float half = totalExtra * 0.5f;
            const float biasL = 0.72f + 0.56f * (1.f - normPos);
            const float biasR = 0.72f + 0.56f * normPos;
            auto smooth01 = [](float t) { t = std::clamp(t, 0.f, 1.f); return t * t * (3.f - 2.f * t); };
            const float endPushL = 11.f * dpi * bs * smooth01((0.26f - normPos) / 0.26f) * iconFactor * stretchScale;
            const float endPushR = 11.f * dpi * bs * smooth01((normPos - 0.74f) / 0.26f) * iconFactor * stretchScale;
            tgtL = std::clamp(half * biasL + endPushL, 0.f, float(cv.padL));
            tgtR = std::clamp(half * biasR + endPushR, 0.f, float(cv.padR));
        }
        if (engaged && bulgeScale > 0.f && cv.padT > 8) {
            const float iconCover = dm.peakRisePx + 12.f * dpi * bs * iconFactor;
            const float minOvalRise = (17.f * dpi * bs * (0.60f + scaleExtra)) * iconFactor;
            const float clickPop = dm.clickWave * 5.5f * dpi * bs;
            const float maxBulge = std::min(std::max(0.f, float(cv.padT) - 10.f * dpi * bs), float(s.h) * 0.48f);
            tgtBulge = std::clamp((std::max(iconCover, minOvalRise) + clickPop) * bulgeScale,
                                  0.f, maxBulge);
        }

        float tgtOvalX = overBar ? aimCanvasX : spBulgeX.x;
        if (dm.hasSlotCenter) {
            tgtOvalX = float(cv.padL) + dm.slotCenterSegX;
        } else if (overBar) {
            const float startW = (dm.startWidthPx > 0.f) ? dm.startWidthPx : std::min(dm.pitchPx, float(s.h) * 1.25f);
            if (aimSegX < startW) tgtOvalX = float(cv.padL) + startW * 0.5f;
        }

        const float speedMul = std::clamp(opt.speed / 22.f, 0.4f, 2.4f);
        const float baseK = 260.f * speedMul * speedMul;
        const float kStiff = engaged ? baseK : (baseK * 2.35f);
        const float zeta = engaged ? std::lerp(0.95f, 0.48f, opt.elasticity * 0.01f) : 0.92f;
        const float damping = 2.f * zeta * std::sqrt(kStiff);

        if (spBulge.x <= 0.05f && tgtBulge > 0.05f) spBulgeX.reset(tgtOvalX);

        bool moving = false;
        moving |= spL.step(tgtL, dtSec, kStiff, damping);
        moving |= spR.step(tgtR, dtSec, kStiff, damping);
        moving |= spBulge.step(tgtBulge, dtSec, kStiff * 1.45f, damping * 1.04f);
        moving |= spBulgeX.followX(tgtOvalX, dtSec, dm.pitchPx, speedMul);

        const float targetAspect = std::lerp(1.55f, 1.95f, engaged ? dm.bridge : 0.f);
        ovalAspectCur += (targetAspect - ovalAspectCur) * (1.f - std::exp(-30.f * dtSec));
        if (std::abs(targetAspect - ovalAspectCur) < 0.004f) ovalAspectCur = targetAspect;
        else moving = true;

        const float exL = std::clamp(spL.x, 0.f, float(cv.padL));
        const float exR = std::clamp(spR.x, 0.f, float(cv.padR));
        const float bgH = std::clamp(spBulge.x, 0.f, std::max(0.f, float(cv.padT) - 2.f));
        prepareLayer(s, opt);

        const bool stateChanged = !renderedValid ||
            std::abs(exL - lastExL) > 0.06f || std::abs(exR - lastExR) > 0.06f ||
            std::abs(bgH - lastBgH) > 0.06f || std::abs(spBulgeX.x - lastBgX) > 0.12f ||
            std::abs(lightX - lastLightX) > 0.12f || std::abs(strength - lastStrength) > 0.004f ||
            std::abs(ovalAspectCur - lastAspect) > 0.008f ||
            darkTint != lastDark || sourceReady != lastSrcReady;

        const bool lightMoving = (wantGlow != strength) || (std::abs(aimCanvasX - lightX) > 0.4f);
        const bool anyMotion = moving || lightMoving || dm.clickWave > 0.001f || stateChanged;
        const bool realtimeActive = (opt.backdrop == BackdropMode::Realtime && liveDupl.active);
        const DWORD frameMs = DWORD(std::clamp(opt.frameMs, 8, 33));
        if (anyMotion) {
            delay = frameMs;
        } else if (realtimeActive) {
            delay = (liveDupl.idleTimeouts < 20) ? frameMs : ((liveDupl.idleTimeouts < 60) ? std::max<DWORD>(33, frameMs) : 120);
        } else if (engaged || revealSettling) {
            delay = std::max<DWORD>(20, frameMs);
        } else {
            delay = (opt.backdrop == BackdropMode::Smart) ? 120 : 350;
        }
        if (dockLiveDeferMs > 0) delay = std::min(delay, dockLiveDeferMs);

        if (!segGeomChanged && !optChanged && !resize && !anyMotion && !freshBackdrop && !current.hidden) {
            BOOL valid = FALSE;
            CHECK_HR(compositor->CheckDeviceState(&valid));
            return valid ? S_FALSE : DXGI_ERROR_DEVICE_REMOVED;
        }

        MorphParams mp{};
        mp.expandL = exL;
        mp.expandR = exR;
        mp.bulgeH = bgH;
        mp.bulgeX = spBulgeX.x;
        mp.ovalAspect = ovalAspectCur;
        mp.smoothK = std::clamp(18.f * dpi * bs, 8.f, 40.f);
        mp.clickWave = dm.clickWave;

        lens.render(context.Get(), cv, s, opt, mp, lightX, strength, darkTint, sourceReady);

        CHECK_HR(upload(cv.w, cv.h));
        crestVisible = true;
        CHECK_HR(compositor->Commit());

        renderedValid = true;
        lastExL = exL; lastExR = exR; lastBgH = bgH;
        lastBgX = spBulgeX.x; lastLightX = lightX; lastStrength = strength;
        lastAspect = ovalAspectCur;
        lastDark = darkTint; lastSrcReady = sourceReady;

        current = s;
        canvas = cv;
        last = opt;
        return S_OK;
    }
};
#undef CHECK_HR

struct Motion {
    int width{}, height{}, pitch{}, over{};
    float x{}, weight{}, scale{}, radius{}, lift{}, spread{}, bounce{};
    int clicked = -1;
    int offsetX{};
    int startOffset{};
    int segWidth{};
    int btnWidth{};
    ActiveStyle activeStyle = ActiveStyle::Glow;
    ActiveColor activeColor = ActiveColor::Icon;
    float activeStrength = 0.75f;
    float dockRadius = 21.f;
    float dpi = 1.f;
    uint32_t accentRgb = 0xFFFFFFu;
    bool operator==(const Motion&) const = default;
};
struct Pose {
    float shift, scale, lift;
};

Pose pose(const Motion& m, int k, int half, int top, int bottom) {
    const float bw = (m.btnWidth >= 16 && m.btnWidth <= m.pitch) ? float(m.btnWidth) : float(m.pitch);
    float center = float(k) * float(m.pitch) + 0.5f * bw;
    float distance = (center - m.x) / m.radius;
    float d = std::abs(distance);
    float wave = d < 1 ? .5f * (1.f + std::cos(3.14159265f * d)) : 0;
    float push = std::clamp(distance * 1.65f, -1.f, 1.f) *
                 std::max(0.f, 1.f - d * .29f);
    float shift = push * m.pitch * .39f * (m.scale - 1.f) * m.spread * m.weight;
    shift = std::clamp(shift, -.255f * m.pitch, .255f * m.pitch);
    const float ht = float(bottom - top);
    float zoom = 1.f + (m.scale - 1.f) * m.weight * wave;
    float lift = m.lift * m.weight * wave + (k == m.clicked ? m.bounce : 0.f);
    float room = float(top + m.over);
    lift = std::min(lift, room * .75f);
    zoom = std::min({zoom, 1.f + (room - lift) / ht,
                     std::max(1.f, (std::min(center, m.width - center) - .5f) / half)});
    float edge = std::max(0.f, std::min(center, m.width - center) - zoom * half - .5f);
    shift = std::clamp(shift, -edge, edge);
    return {shift, zoom, lift};
}
uint32_t blendPixel(uint32_t a, uint32_t b, unsigned t) {
    constexpr uint32_t mask = 0x00ff00ffu;
    auto pair = [t](uint32_t v, uint32_t w) {
        return (((v & mask) * (256 - t) + (w & mask) * t + 0x00800080u) >> 8) & mask;
    };
    return pair(a, b) | (pair(a >> 8, b >> 8) << 8);
}
uint32_t overPixel(uint32_t base, uint32_t front) {
    unsigned a = front >> 24;
    if (!a) return base;
    if (a == 255 || !base) return front;
    const unsigned remain = 255 - a;
    auto component = [&](unsigned n) {
        auto x = ((base >> n) & 255u) * remain;
        return std::min(255u, ((front >> n) & 255u) + (x + 127) / 255) << n;
    };
    return component(0) | component(8) | component(16) | component(24);
}
float sdRoundBoxCpu(float px, float py, float hx, float hy, float r) {
    float qx = std::abs(px) - hx + r;
    float qy = std::abs(py) - hy + r;
    float ox = std::max(qx, 0.f);
    float oy = std::max(qy, 0.f);
    return std::sqrt(ox * ox + oy * oy) + std::min(std::max(qx, qy), 0.f) - r;
}

uint32_t readWindowsAccentRgb() {
    DWORD argb = 0;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&argb, &opaque))) {
        return argb & 0x00FFFFFFu;
    }
    return 0x60A5FAu;
}

float fastExpNeg(float x) {
    static const auto lut = [] {
        struct Lut { float v[257]; } l{};
        for (int i = 0; i <= 256; ++i) l.v[i] = std::exp(-float(i) * (8.f / 256.f));
        return l;
    }();
    if (x <= 0.f) return 1.f;
    if (x >= 8.f) return 0.f;
    const float pos = x * (256.f / 8.f);
    const int i = int(pos);
    const float f = pos - float(i);
    return lut.v[i] + (lut.v[i + 1] - lut.v[i]) * f;
}

void drawActiveHighlight(uint32_t* base, int w, int h, int rows, int bw,
                         float cx, float cy, float iconScale,
                         float gR, float gG, float gB, const Motion& m) {
    if (m.activeStyle == ActiveStyle::Native || m.activeStyle == ActiveStyle::None ||
        m.activeStrength <= 0.01f) return;
    const float dockLeft = -float(m.startOffset);
    const float dockRight = float(m.segWidth > m.startOffset ? (m.segWidth - m.startOffset) : w);
    const float dockCx = 0.5f * (dockLeft + dockRight);
    const float dockCy = 0.5f * float(h);
    const float dockHx = 0.5f * (dockRight - dockLeft);
    const float dockHy = 0.5f * float(h);
    const float dockR = std::min(m.dockRadius, std::min(dockHx, dockHy));
    const float bs = barHeightScale(h, m.dpi);
    const float str = m.activeStrength;
    const float flatL = dockLeft + dockR;
    const float flatR = dockRight - dockR;

    if (m.activeStyle == ActiveStyle::Glow) {
        const float rx = float(bw) * (0.50f + 0.14f * std::max(0.f, iconScale - 1.f));
        const float ry = float(rows) * (0.48f + 0.10f * std::max(0.f, iconScale - 1.f));
        const int gx0 = std::max(0, int(std::floor(cx - rx)) - 1);
        const int gx1 = std::min(w, int(std::ceil(cx + rx)) + 1);
        const float invRx = 1.f / std::max(1.f, rx);
        const float invRy = 1.f / std::max(1.f, ry);
        const float invRxBot = 1.f / std::max(4.f, rx * 0.72f);

        for (int y = 0; y < rows; ++y) {
            const float py = float(y) + 0.5f;
            const float ny = (py - cy) * invRy;
            const float ny2 = ny * ny;
            if (ny2 >= 1.f) continue;
            const float dyBot = (py - float(rows - 3)) / std::max(4.f, float(rows) * 0.28f);
            const float dyBot2 = dyBot * dyBot;
            const bool yInside = (py >= 1.f && py <= float(h) - 1.f);
            uint32_t* dstRow = base + size_t(y) * w;

            for (int x = gx0; x < gx1; ++x) {
                const float px = float(x) + 0.5f;
                const float nx = (px - cx) * invRx;
                const float d2 = nx * nx + ny2;
                if (d2 >= 1.f) continue;

                float dockClip = 1.f;
                if (!yInside || px < flatL || px > flatR) {
                    const float sdDock = sdRoundBoxCpu(px - dockCx, py - dockCy, dockHx, dockHy, dockR);
                    dockClip = std::clamp(0.5f - sdDock, 0.f, 1.f);
                    if (dockClip <= 0.002f) continue;
                }

                const float edge = 1.f - d2;
                const float falloff = edge * edge;
                const float aura = fastExpNeg(2.6f * d2) * falloff;
                const float core = fastExpNeg(7.2f * d2) * falloff;
                const float dxBot = (px - cx) * invRxBot;
                const float bottomBloom = fastExpNeg((dxBot * dxBot + dyBot2) * 1.45f) * edge;

                const float alpha = std::clamp((aura * 0.48f + core * 0.30f + bottomBloom * 0.28f) * str * dockClip, 0.f, 0.85f);
                if (alpha < 0.003f) continue;

                const float wm = std::clamp(core * 0.52f + bottomBloom * 0.36f, 0.f, 0.65f);
                const float rr = gR + (255.f - gR) * wm;
                const float gg = gG + (255.f - gG) * wm;
                const float bb = gB + (255.f - gB) * wm;

                const uint32_t pb = uint32_t(std::clamp(bb * alpha + 0.5f, 0.f, 255.f));
                const uint32_t pg = uint32_t(std::clamp(gg * alpha + 0.5f, 0.f, 255.f));
                const uint32_t pr = uint32_t(std::clamp(rr * alpha + 0.5f, 0.f, 255.f));
                const uint32_t pa = uint32_t(std::clamp(alpha * 255.f + 0.5f, 0.f, 255.f));
                dstRow[x] = overPixel(dstRow[x], pb | (pg << 8) | (pr << 16) | (pa << 24));
            }
        }
    } else if (m.activeStyle == ActiveStyle::Pill) {
        const float hx = std::max(8.f, float(bw) * 0.44f);
        const float hy = std::max(8.f, float(rows) * 0.43f);
        const float pr = std::min(12.f * m.dpi * bs, std::min(hx, hy));
        const float pyCenter = float(rows) * 0.5f;
        const int px0 = std::max(0, int(std::floor(cx - hx)) - 1);
        const int px1 = std::min(w, int(std::ceil(cx + hx)) + 1);

        for (int y = 0; y < rows; ++y) {
            const float py = float(y) + 0.5f;
            const bool yInside = (py >= 1.f && py <= float(h) - 1.f);
            uint32_t* dstRow = base + size_t(y) * w;
            for (int x = px0; x < px1; ++x) {
                const float px = float(x) + 0.5f;
                const float sdPill = sdRoundBoxCpu(px - cx, py - pyCenter, hx, hy, pr);
                const float cov = std::clamp(0.5f - sdPill, 0.f, 1.f);
                if (cov <= 0.002f) continue;

                float dockClip = 1.f;
                if (!yInside || px < flatL || px > flatR) {
                    const float sdDock = sdRoundBoxCpu(px - dockCx, py - dockCy, dockHx, dockHy, dockR);
                    dockClip = std::clamp(0.5f - sdDock, 0.f, 1.f);
                    if (dockClip <= 0.002f) continue;
                }

                const float depth = std::max(0.f, -sdPill);
                const float rim = std::clamp(1.f - depth / (1.8f * m.dpi), 0.f, 1.f);
                const float topBias = std::clamp(0.55f - (py - pyCenter) / (hy * 1.6f), 0.15f, 1.f);
                const float alpha = std::clamp((0.20f + rim * topBias * 0.36f) * str * cov * dockClip, 0.f, 0.78f);
                const float wm = std::clamp(rim * 0.75f + 0.20f, 0.f, 0.90f);
                const float rr = gR + (255.f - gR) * wm;
                const float gg = gG + (255.f - gG) * wm;
                const float bb = gB + (255.f - gB) * wm;

                const uint32_t pb = uint32_t(std::clamp(bb * alpha + 0.5f, 0.f, 255.f));
                const uint32_t pg = uint32_t(std::clamp(gg * alpha + 0.5f, 0.f, 255.f));
                const uint32_t prc = uint32_t(std::clamp(rr * alpha + 0.5f, 0.f, 255.f));
                const uint32_t pa = uint32_t(std::clamp(alpha * 255.f + 0.5f, 0.f, 255.f));
                dstRow[x] = overPixel(dstRow[x], pb | (pg << 8) | (prc << 16) | (pa << 24));
            }
        }
    }
}

void sampleActiveGlowColor(const uint32_t* in, int stride, int a, int b, int t, int bt,
                           const Motion& m, float& gR, float& gG, float& gB) {
    gR = 238.f; gG = 244.f; gB = 255.f;
    if (m.activeColor == ActiveColor::Accent) {
        float ar = float((m.accentRgb >> 16) & 255u);
        float ag = float((m.accentRgb >> 8) & 255u);
        float ab = float(m.accentRgb & 255u);
        gR = ar * 0.72f + 255.f * 0.28f;
        gG = ag * 0.72f + 255.f * 0.28f;
        gB = ab * 0.72f + 255.f * 0.28f;
    } else if (m.activeColor == ActiveColor::Icon) {
        double sumR = 0.0, sumG = 0.0, sumB = 0.0, sumW = 0.0, satSum = 0.0;
        int satN = 0;
        for (int y = t; y < bt; y += 2) {
            const uint32_t* row = in + size_t(y) * stride;
            for (int x = a; x < b; x += 2) {
                uint32_t px = row[x];
                unsigned al = px >> 24;
                if (al < 180) continue;
                float invA = 255.f / float(al);
                float bl = std::min(255.f, float(px & 255u) * invA);
                float gr = std::min(255.f, float((px >> 8) & 255u) * invA);
                float rd = std::min(255.f, float((px >> 16) & 255u) * invA);
                float mx = std::max({rd, gr, bl});
                float mn = std::min({rd, gr, bl});
                float sat = mx - mn;
                satSum += sat;
                ++satN;
                if (sat > 24.f && mx > 45.f) {
                    double wt = double(sat) * double(sat) * (0.35 + 0.65 * double(mx) / 255.0);
                    sumR += rd * wt; sumG += gr * wt; sumB += bl * wt; sumW += wt;
                }
            }
        }
        if (sumW > 1.0 && satN > 0 && (satSum / double(satN)) > 16.0) {
            float avgR = float(sumR / sumW);
            float avgG = float(sumG / sumW);
            float avgB = float(sumB / sumW);
            float peak = std::max({avgR, avgG, avgB, 1.f});
            float boost = 255.f / peak;
            gR = std::min(255.f, avgR * boost * 0.74f + 255.f * 0.26f);
            gG = std::min(255.f, avgG * boost * 0.74f + 255.f * 0.26f);
            gB = std::min(255.f, avgB * boost * 0.74f + 255.f * 0.26f);
        }
    }
}

bool composeIcons(const uint32_t* in, int stride, uint32_t* out, const Motion& m) {
    const int w = m.width, h = m.height, rows = h - std::max(3, h / 16);
    const int n = w / m.pitch;
    auto base = out + size_t(w) * m.over;
    memset(out, 0, size_t(w) * m.over * 4);
    for (int y = 0; y < h; ++y) memcpy(base + size_t(y) * w, in + size_t(y) * stride, w * 4);
    struct Icon {
        int l, r, a, b, t, bt;
        int ix0, ix1, iy0, iy1;
        unsigned plateA;
        float plateB, plateG, plateR;
        bool hasPlate;
        bool moved;
        Pose p;
    };
    Icon icons[128]{};
    if (n < 1 || n > 128) return false;
    const bool customActive = (m.activeStyle != ActiveStyle::Native);
    const int bw = (m.btnWidth >= 16 && m.btnWidth <= m.pitch) ? m.btnWidth : m.pitch;
    bool found = false;

    for (int k = 0; k < n; ++k) {
        int l = k * m.pitch, r = l + bw;
        const int padX = std::clamp(bw / 16, 2, 4);
        const int padY = std::clamp(rows / 14, 2, 4);
        int sxL = std::min(l + padX, r - 1);
        int sxR = std::max(l, r - 1 - padX);
        int syT = std::min(padY, rows - 1);
        int syB = std::max(0, rows - 1 - padY);
        uint32_t samples[4] = {
            in[syT * stride + sxL], in[syT * stride + sxR],
            in[syB * stride + sxL], in[syB * stride + sxR]
        };
        unsigned alphas[4] = {
            samples[0] >> 24, samples[1] >> 24, samples[2] >> 24, samples[3] >> 24
        };
        std::sort(alphas, alphas + 4);
        unsigned bgAlpha = alphas[1];
        if (bgAlpha >= 145) bgAlpha = 0;

        float pB = 0.f, pG = 0.f, pR = 0.f;
        int pCnt = 0;
        if (bgAlpha >= 8) {
            for (uint32_t sv : samples) {
                unsigned sa = sv >> 24;
                if (sa >= 6 && std::abs(int(sa) - int(bgAlpha)) <= 16) {
                    pB += float(sv & 255u);
                    pG += float((sv >> 8) & 255u);
                    pR += float((sv >> 16) & 255u);
                    ++pCnt;
                }
            }
            if (pCnt > 0) {
                pB /= float(pCnt); pG /= float(pCnt); pR /= float(pCnt);
            }
        }
        const bool hasPlate = (bgAlpha >= 8 && pCnt > 0);
        unsigned boundThresh = std::max(125u, bgAlpha + 36u);

        int x0 = r, x1 = l, y0 = rows, y1 = 0;
        for (int y = 0; y < rows; ++y) for (int x = l; x < r; ++x) {
            if ((in[y * stride + x] >> 24) < boundThresh) continue;
            x0 = std::min(x0, x); x1 = std::max(x1, x + 1);
            y0 = std::min(y0, y); y1 = std::max(y1, y + 1);
        }
        if (y1 - y0 < 6 || x1 - x0 < 6) continue;
        found = true;

        int mid = (l + r) / 2;
        int half = std::max(mid - x0, x1 - mid);
        Pose p = (m.weight > 0.f) ? pose(m, k, half, y0, y1) : Pose{0.f, 1.f, 0.f};
        const bool moved = (std::abs(p.shift) >= .05f || p.lift >= .05f || p.scale >= 1.001f);
        if (!moved && !(customActive && hasPlate)) continue;

        auto& ic = icons[k];
        const int decompPad = (bw < 44) ? 1 : 2;
        ic.l = l; ic.r = r;
        ic.a = std::max(l, x0 - 1);
        ic.b = std::min(r, x1 + 1);
        ic.t = std::max(0, y0 - 1);
        ic.bt = std::min(rows, y1 + 1);
        ic.ix0 = std::max(l + decompPad, x0 - decompPad);
        ic.ix1 = std::min(r - decompPad, x1 + decompPad);
        ic.iy0 = std::max(decompPad, y0 - decompPad);
        ic.iy1 = std::min(rows - 1, y1 + decompPad);
        ic.plateA = hasPlate ? bgAlpha : 0;
        ic.plateB = pB; ic.plateG = pG; ic.plateR = pR;
        ic.hasPlate = hasPlate;
        ic.moved = moved;
        ic.p = p;

        for (int y = 0; y < rows; ++y) {
            uint32_t* row = base + size_t(y) * w;
            for (int x = l; x < r; ++x) row[x] = 0;
        }
    }

    if (customActive && m.activeStyle != ActiveStyle::None && m.activeStrength > 0.01f) {
        for (int k = 0; k < n; ++k) {
            const auto& ic = icons[k];
            if (ic.b <= ic.a || !ic.hasPlate) continue;
            float gR{}, gG{}, gB{};
            sampleActiveGlowColor(in, stride, ic.a, ic.b, ic.t, ic.bt, m, gR, gG, gB);
            const float cx = float(k) * float(m.pitch) + 0.5f * float(bw) + ic.p.shift;
            const float cy = 0.5f * float(ic.t + ic.bt) - ic.p.lift * 0.55f;
            drawActiveHighlight(base, w, h, rows, bw, cx, cy, ic.p.scale, gR, gG, gB, m);
        }
    }

    for (int k = 0; k < n; ++k) {
        const auto& ic = icons[k];
        if (ic.b <= ic.a) continue;

        auto texel = [&](int x, int y) -> uint32_t {
            if (x < ic.a || x >= ic.b || y < ic.t || y >= ic.bt) return 0;
            const uint32_t v = in[y * stride + x];
            const unsigned a = v >> 24;
            if (!ic.hasPlate) {
                return a > 35u ? v : 0;
            }
            if (a <= ic.plateA + 10u) return 0;
            if (x < ic.ix0 || x >= ic.ix1 || y < ic.iy0 || y >= ic.iy1) {
                return (a > ic.plateA + 48u) ? v : 0;
            }
            if (a >= 254u) return v;
            const float fa = float(a) / 255.f;
            const float fp = float(ic.plateA) / 255.f;
            const float ai = std::clamp((fa - fp) / std::max(0.05f, 1.f - fp), 0.f, 1.f);
            if (ai < 0.015f) return 0;
            const float rem = 1.f - ai;
            const float maxC = ai * 255.f;
            const uint32_t nb = uint32_t(std::clamp(float(v & 255u) - rem * ic.plateB, 0.f, maxC) + 0.5f);
            const uint32_t ng = uint32_t(std::clamp(float((v >> 8) & 255u) - rem * ic.plateG, 0.f, maxC) + 0.5f);
            const uint32_t nr = uint32_t(std::clamp(float((v >> 16) & 255u) - rem * ic.plateR, 0.f, maxC) + 0.5f);
            const uint32_t na = uint32_t(maxC + 0.5f);
            return nb | (ng << 8) | (nr << 16) | (na << 24);
        };

        if (!ic.moved) {
            for (int y = ic.t; y < ic.bt; ++y) {
                uint32_t* dstRow = base + size_t(y) * w;
                for (int x = ic.a; x < ic.b; ++x) {
                    const uint32_t rgba = texel(x, y);
                    if (rgba >> 24) dstRow[x] = overPixel(dstRow[x], rgba);
                }
            }
            continue;
        }

        const float cx = float(k) * float(m.pitch) + 0.5f * float(bw);
        const float anchor = ic.bt - 1.f;
        const float dest = cx + ic.p.shift;
        int left = std::max(0, int(std::floor(dest + (ic.a - cx) * ic.p.scale)) - 1);
        int right = std::min(w, int(std::ceil(dest + (ic.b - cx) * ic.p.scale)) + 1);
        int top = std::max(-m.over, int(std::floor(anchor + (ic.t - anchor) * ic.p.scale - ic.p.lift)) - 1);
        for (int y = top; y < rows; ++y) {
            float v = (y + .5f - anchor + ic.p.lift) / ic.p.scale + anchor - .5f;
            int iy = int(std::floor(v));
            if (iy >= ic.bt) break;
            unsigned fy = unsigned((v - iy) * 256);
            for (int x = left; x < right; ++x) {
                float u = (x + .5f - dest) / ic.p.scale + cx - .5f;
                int ix = int(std::floor(u));
                unsigned fx = unsigned((u - ix) * 256);
                auto rgba = blendPixel(blendPixel(texel(ix, iy), texel(ix + 1, iy), fx),
                                       blendPixel(texel(ix, iy + 1), texel(ix + 1, iy + 1), fx), fy);
                auto& px = out[(m.over + y) * w + x];
                px = overPixel(px, rgba);
            }
        }
    }
    return found;
}

enum class DragPhase { None, Dragging, Dropping };

struct DragRenderState {
    DragPhase phase = DragPhase::None;
    int count = 0;
    int grabSlot = -1;
    int targetSlot = -1;
    int grabOffX = 0;
    int startOffset = 0;
    float x = 0.f;
    float velX = 0.f;
    float lift = 0.f;
    ULONGLONG dropStarted = 0;
    float slotPos[128]{};
};

SRWLOCK motionLock = SRWLOCK_INIT;
Motion published;
DragRenderState dragState;
std::atomic<int> clickX{-1};
std::atomic<bool> draggingIcon{false};
std::atomic<ULONGLONG> dragSettleUntil{0};
std::atomic<bool> stripExcludeCapture{false};
UINT cleanupMessage{}, metricsMessage{};

inline bool isIconDragging(ULONGLONG now) {
    return draggingIcon.load(std::memory_order_acquire) ||
           dragSettleUntil.load(std::memory_order_acquire) > now;
}

struct DragIconSlice {
    int l{}, r{}, a{}, b{}, t{}, bt{};
    bool hasPlate = false;
    float gR = 238.f, gG = 244.f, gB = 255.f;
};

struct DragSnapshot {
    std::unique_ptr<uint32_t[]> raw;
    std::unique_ptr<uint32_t[]> deplated;
    DragIconSlice icons[128]{};
    int width{}, height{}, pitch{}, btnWidth{}, count{};
    uint64_t generation = UINT64_MAX;
    bool rawValid = false;
    bool parsed = false;
    void clear() {
        raw.reset();
        deplated.reset();
        width = height = pitch = btnWidth = count = 0;
        generation = UINT64_MAX;
        rawValid = parsed = false;
    }
} dragSnap;

bool parseDragSnapshot(const Motion& m) {
    if (!dragSnap.rawValid || !dragSnap.raw || dragSnap.width != m.width ||
        dragSnap.height != m.height || dragSnap.count < 1 || dragSnap.count > 128)
        return false;
    const int w = dragSnap.width, h = dragSnap.height;
    const int rows = h - std::max(3, h / 16);
    const int n = dragSnap.count;
    const int bw = (dragSnap.btnWidth >= 16 && dragSnap.btnWidth <= dragSnap.pitch)
                 ? dragSnap.btnWidth : dragSnap.pitch;
    dragSnap.deplated.reset(new(std::nothrow) uint32_t[size_t(w) * h]);
    if (!dragSnap.deplated) return false;
    memset(dragSnap.deplated.get(), 0, size_t(w) * h * sizeof(uint32_t));
    for (int y = rows; y < h; ++y) {
        memcpy(dragSnap.deplated.get() + size_t(y) * w,
               dragSnap.raw.get() + size_t(y) * w, size_t(w) * sizeof(uint32_t));
    }
    const uint32_t* in = dragSnap.raw.get();
    bool any = false;
    for (int k = 0; k < n; ++k) {
        const int l = k * dragSnap.pitch;
        const int r = std::min(w, l + bw);
        auto& dstIc = dragSnap.icons[k];
        dstIc = {};
        if (r - l < 12) continue;

        const int padX = std::clamp(bw / 10, 3, 6);
        const int padY = std::clamp(rows / 8, 3, 6);
        const int sxL = std::min(r - 1, l + padX);
        const int sxR = std::max(l, r - 1 - padX);
        const int syT = std::min(rows - 1, padY);
        const int syB = std::max(0, rows - 1 - padY);
        uint32_t samples[4] = {
            in[syT * w + sxL], in[syT * w + sxR],
            in[syB * w + sxL], in[syB * w + sxR]
        };
        unsigned alphas[4] = {
            samples[0] >> 24, samples[1] >> 24, samples[2] >> 24, samples[3] >> 24
        };
        std::sort(alphas, alphas + 4);
        unsigned bgAlpha = alphas[1];
        if (bgAlpha >= 145) bgAlpha = 0;

        float pB = 0.f, pG = 0.f, pR = 0.f;
        int pCnt = 0;
        if (bgAlpha >= 8) {
            for (uint32_t sv : samples) {
                unsigned sa = sv >> 24;
                if (sa >= 6 && std::abs(int(sa) - int(bgAlpha)) <= 16) {
                    pB += float(sv & 255u);
                    pG += float((sv >> 8) & 255u);
                    pR += float((sv >> 16) & 255u);
                    ++pCnt;
                }
            }
            if (pCnt > 0) { pB /= float(pCnt); pG /= float(pCnt); pR /= float(pCnt); }
        }
        const bool hasPlate = (bgAlpha >= 8 && pCnt > 0);
        const unsigned boundThresh = std::max(125u, bgAlpha + 36u);

        int x0 = r, x1 = l, y0 = rows, y1 = 0;
        for (int y = 0; y < rows; ++y) {
            for (int x = l; x < r; ++x) {
                if ((in[y * w + x] >> 24) < boundThresh) continue;
                x0 = std::min(x0, x); x1 = std::max(x1, x + 1);
                y0 = std::min(y0, y); y1 = std::max(y1, y + 1);
            }
        }
        if (y1 - y0 < 6 || x1 - x0 < 6) continue;
        any = true;

        const int decompPad = (bw < 44) ? 1 : 2;
        dstIc.l = l; dstIc.r = r;
        dstIc.a = std::max(l, x0 - 1);
        dstIc.b = std::min(r, x1 + 1);
        dstIc.t = std::max(0, y0 - 1);
        dstIc.bt = std::min(rows, y1 + 1);
        dstIc.hasPlate = hasPlate;
        if (hasPlate) {
            sampleActiveGlowColor(in, w, dstIc.a, dstIc.b, dstIc.t, dstIc.bt,
                                  m, dstIc.gR, dstIc.gG, dstIc.gB);
        }
        const int ix0 = std::max(l + decompPad, x0 - decompPad);
        const int ix1 = std::min(r - decompPad, x1 + decompPad);
        const int iy0 = std::max(decompPad, y0 - decompPad);
        const int iy1 = std::min(rows - 1, y1 + decompPad);
        for (int y = dstIc.t; y < dstIc.bt; ++y) {
            for (int x = dstIc.a; x < dstIc.b; ++x) {
                const uint32_t v = in[y * w + x];
                const unsigned a = v >> 24;
                uint32_t outPx = 0;
                if (!hasPlate) {
                    outPx = (a > 35u) ? v : 0;
                } else if (a > bgAlpha + 10u) {
                    if (x < ix0 || x >= ix1 || y < iy0 || y >= iy1) {
                        outPx = (a > bgAlpha + 48u) ? v : 0;
                    } else if (a >= 254u) {
                        outPx = v;
                    } else {
                        const float fa = float(a) / 255.f;
                        const float fp = float(bgAlpha) / 255.f;
                        const float ai = std::clamp((fa - fp) / std::max(0.05f, 1.f - fp), 0.f, 1.f);
                        if (ai >= 0.015f) {
                            const float rem = 1.f - ai;
                            const float maxC = ai * 255.f;
                            const uint32_t nb = uint32_t(std::clamp(float(v & 255u) - rem * pB, 0.f, maxC) + 0.5f);
                            const uint32_t ng = uint32_t(std::clamp(float((v >> 8) & 255u) - rem * pG, 0.f, maxC) + 0.5f);
                            const uint32_t nr = uint32_t(std::clamp(float((v >> 16) & 255u) - rem * pR, 0.f, maxC) + 0.5f);
                            const uint32_t na = uint32_t(maxC + 0.5f);
                            outPx = nb | (ng << 8) | (nr << 16) | (na << 24);
                        }
                    }
                }
                dragSnap.deplated[size_t(y) * w + x] = outPx;
            }
        }
    }
    dragSnap.parsed = any;
    return any;
}

bool composeDrag(uint32_t* out, const Motion& m, const DragRenderState& ds) {
    if (!dragSnap.parsed || !dragSnap.deplated || dragSnap.width != m.width ||
        dragSnap.height != m.height || dragSnap.count != ds.count ||
        ds.grabSlot < 0 || ds.grabSlot >= ds.count) return false;
    const int w = m.width, h = m.height, rows = h - std::max(3, h / 16);
    const int n = ds.count;
    const int bw = (m.btnWidth >= 16 && m.btnWidth <= m.pitch) ? m.btnWidth : m.pitch;
    memset(out, 0, size_t(w) * (h + m.over) * sizeof(uint32_t));
    uint32_t* base = out + size_t(w) * m.over;
    const uint32_t* src = dragSnap.deplated.get();
    const bool customActive = (m.activeStyle != ActiveStyle::Native);

    auto sampleIcon = [&](const DragIconSlice& ic, int x, int y) -> uint32_t {
        if (x < ic.a || x >= ic.b || y < ic.t || y >= ic.bt) return 0;
        return src[size_t(y) * w + x];
    };

    const float neighborScale = std::lerp(1.0f, 0.94f, ds.lift * 0.65f);
    for (int k = 0; k < n; ++k) {
        if (k == ds.grabSlot) continue;
        const auto& ic = dragSnap.icons[k];
        if (ic.b <= ic.a) continue;
        const float srcCx = float(k) * float(m.pitch) + 0.5f * float(bw);
        float dstCx = ds.slotPos[k] * float(m.pitch) + 0.5f * float(bw);
        const float distFromDrag = dstCx - ds.x;
        const float partRange = float(m.pitch) * 1.15f;
        if (std::abs(distFromDrag) < partRange && std::abs(distFromDrag) > 0.5f) {
            const float t = 1.f - std::abs(distFromDrag) / partRange;
            const float push = (distFromDrag > 0.f ? 1.f : -1.f) * (3.5f * m.dpi) * t * t * ds.lift;
            dstCx = std::clamp(dstCx + push, 0.5f * float(bw), float(w) - 0.5f * float(bw));
        }

        if (customActive && ic.hasPlate) {
            drawActiveHighlight(base, w, h, rows, bw, dstCx, 0.5f * float(ic.t + ic.bt),
                                neighborScale, ic.gR, ic.gG, ic.gB, m);
        }

        const int shiftI = int(std::round(dstCx - srcCx));
        for (int y = rows; y < h; ++y) {
            const uint32_t* sRow = src + size_t(y) * w;
            uint32_t* dRow = base + size_t(y) * w;
            for (int x = ic.l; x < ic.r; ++x) {
                const uint32_t px = sRow[x];
                if (!(px >> 24)) continue;
                const int dx = x + shiftI;
                if (dx >= 0 && dx < w) dRow[dx] = overPixel(dRow[dx], px);
            }
        }

        const float srcCy = 0.5f * float(ic.t + ic.bt);
        const int left = std::max(0, int(std::floor(dstCx + (ic.a - srcCx) * neighborScale)) - 1);
        const int right = std::min(w, int(std::ceil(dstCx + (ic.b - srcCx) * neighborScale)) + 1);
        const int top = std::max(0, int(std::floor(srcCy + (ic.t - srcCy) * neighborScale)) - 1);
        const int bot = std::min(rows, int(std::ceil(srcCy + (ic.bt - srcCy) * neighborScale)) + 1);
        for (int y = top; y < bot; ++y) {
            const float v = (float(y) + 0.5f - srcCy) / neighborScale + srcCy - 0.5f;
            const int iy = int(std::floor(v));
            const unsigned fy = unsigned((v - float(iy)) * 256.f);
            for (int x = left; x < right; ++x) {
                const float u = (float(x) + 0.5f - dstCx) / neighborScale + srcCx - 0.5f;
                const int ix = int(std::floor(u));
                const unsigned fx = unsigned((u - float(ix)) * 256.f);
                const uint32_t rgba = blendPixel(blendPixel(sampleIcon(ic, ix, iy), sampleIcon(ic, ix + 1, iy), fx),
                                                 blendPixel(sampleIcon(ic, ix, iy + 1), sampleIcon(ic, ix + 1, iy + 1), fx), fy);
                if (rgba >> 24) {
                    auto& dstPx = base[size_t(y) * w + x];
                    dstPx = overPixel(dstPx, rgba);
                }
            }
        }
    }

    const auto& gic = dragSnap.icons[ds.grabSlot];
    if (gic.b > gic.a) {
        const float srcCx = 0.5f * float(gic.a + gic.b);
        const float srcCy = 0.5f * float(gic.t + gic.bt);
        const float maxDragScale = std::clamp(m.scale * 1.02f, 1.24f, 1.52f);
        const float dragScale = std::lerp(1.0f, maxDragScale, ds.lift);
        const float roomTop = float(gic.t + m.over);
        const float wantLift = std::max(4.f * m.dpi, 7.f * m.dpi + float(m.over) * 0.38f);
        const float maxLift = std::max(0.f, roomTop - 0.5f * float(gic.bt - gic.t) * (dragScale - 1.f) - 2.f);
        const float liftPx = std::min(wantLift, maxLift) * ds.lift;
        const float dstCx = std::clamp(ds.x, 0.5f * float(bw) * 0.6f, float(w) - 0.5f * float(bw) * 0.6f);
        const float dstCy = srcCy - liftPx;

        if (customActive && gic.hasPlate) {
            drawActiveHighlight(base, w, h, rows, bw, dstCx, srcCy - liftPx * 0.35f,
                                dragScale, gic.gR, gic.gG, gic.gB, m);
        }

        const int grabOrigCx = int(std::round(float(ds.grabSlot) * float(m.pitch) + 0.5f * float(bw)));
        const int shiftI = int(std::round(dstCx)) - grabOrigCx;
        const unsigned indKeep = unsigned(std::clamp((1.f - 0.45f * ds.lift) * 256.f, 64.f, 256.f));
        for (int y = rows; y < h; ++y) {
            const uint32_t* sRow = src + size_t(y) * w;
            uint32_t* dRow = base + size_t(y) * w;
            for (int x = gic.l; x < gic.r; ++x) {
                uint32_t px = sRow[x];
                if (!(px >> 24)) continue;
                const int dx = x + shiftI;
                if (dx >= 0 && dx < w) {
                    px = blendPixel(0u, px, indKeep);
                    dRow[dx] = overPixel(dRow[dx], px);
                }
            }
        }

        if (ds.lift > 0.02f) {
            const float shCx = dstCx;
            const float shCy = std::min(float(rows - 3), srcCy + 5.f * m.dpi * ds.lift);
            const float shRx = std::max(8.f, 0.46f * float(gic.b - gic.a) * dragScale);
            const float shRy = std::max(5.f, 0.30f * float(gic.bt - gic.t) * dragScale);
            const int sx0 = std::max(0, int(std::floor(shCx - shRx)));
            const int sx1 = std::min(w, int(std::ceil(shCx + shRx)) + 1);
            const int sy0 = std::max(0, int(std::floor(shCy - shRy)));
            const int sy1 = std::min(rows, int(std::ceil(shCy + shRy)) + 1);
            const float invRx = 1.f / shRx, invRy = 1.f / shRy;
            for (int y = sy0; y < sy1; ++y) {
                const float ny = (float(y) + 0.5f - shCy) * invRy;
                const float ny2 = ny * ny;
                if (ny2 >= 1.f) continue;
                uint32_t* dRow = base + size_t(y) * w;
                for (int x = sx0; x < sx1; ++x) {
                    const float nx = (float(x) + 0.5f - shCx) * invRx;
                    const float d2 = nx * nx + ny2;
                    if (d2 >= 1.f) continue;
                    const float a = 0.28f * ds.lift * fastExpNeg(3.0f * d2) * (1.f - d2);
                    const uint32_t pa = uint32_t(std::clamp(a * 255.f + 0.5f, 0.f, 255.f));
                    if (pa) dRow[x] = overPixel(dRow[x], pa << 24);
                }
            }
        }

        const float tiltRad = std::clamp(ds.velX / 2200.f, -0.17f, 0.17f) * ds.lift;
        const float cosA = std::cos(tiltRad);
        const float sinA = std::sin(tiltRad);
        const float halfW = 0.5f * float(gic.b - gic.a);
        const float halfH = 0.5f * float(gic.bt - gic.t);
        const float rad = std::hypot(halfW, halfH) * dragScale + 2.f;
        const int left = std::max(0, int(std::floor(dstCx - rad)));
        const int right = std::min(w, int(std::ceil(dstCx + rad)) + 1);
        const int top = std::max(-m.over, int(std::floor(dstCy - rad)));
        const int bot = std::min(h, int(std::ceil(dstCy + rad)) + 1);
        const float invScale = 1.f / dragScale;
        for (int y = top; y < bot; ++y) {
            const float dy = (float(y) + 0.5f - dstCy) * invScale;
            uint32_t* dRow = out + size_t(m.over + y) * w;
            for (int x = left; x < right; ++x) {
                const float dx = (float(x) + 0.5f - dstCx) * invScale;
                const float u = srcCx + dx * cosA + dy * sinA - 0.5f;
                const float v = srcCy - dx * sinA + dy * cosA - 0.5f;
                const int ix = int(std::floor(u));
                const int iy = int(std::floor(v));
                if (ix < gic.a - 1 || ix >= gic.b || iy < gic.t - 1 || iy >= gic.bt) continue;
                const unsigned fx = unsigned((u - float(ix)) * 256.f);
                const unsigned fy = unsigned((v - float(iy)) * 256.f);
                const uint32_t rgba = blendPixel(blendPixel(sampleIcon(gic, ix, iy), sampleIcon(gic, ix + 1, iy), fx),
                                                 blendPixel(sampleIcon(gic, ix, iy + 1), sampleIcon(gic, ix + 1, iy + 1), fx), fy);
                if (rgba >> 24) dRow[x] = overPixel(dRow[x], rgba);
            }
        }
    }
    return true;
}

struct ListMetrics {
    int pitch{};
    int btnWidth{};
    int width{};
    int height{};
    int offsetX{};
    int startOffset{};
    int segWidth{};
    bool valid = false;
};

constexpr IID kIID_IAccessible = {0x618736e0, 0x3c3d, 0x11cf, {0x81, 0x0c, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71}};

bool queryListMetrics(HWND hwnd, ListMetrics& out) {
    out = {};
    RECT box{}, rc{};
    POINT first{};
    HWND tray = GetAncestor(hwnd, GA_ROOT);
    if (!traySegment(tray, box) || !ClientToScreen(hwnd, &first) ||
        !GetClientRect(hwnd, &rc)) return false;
    const int segW = box.right - box.left;
    const int segH = box.bottom - box.top;
    if (segH < 16 || segH > 256 || rc.bottom < 16 || rc.bottom > 256 ||
        std::abs(first.y - box.top) > 4 || rc.bottom > segH + 4) return false;

    ComPtr<IAccessible> acc;
    if (SUCCEEDED(AccessibleObjectFromWindow(hwnd, OBJID_CLIENT, kIID_IAccessible,
                  reinterpret_cast<void**>(acc.GetAddressOf()))) && acc) {
        long childCount = 0;
        if (SUCCEEDED(acc->get_accChildCount(&childCount)) && childCount > 0) {
            const long want = std::min<long>(childCount, 128);
            VARIANT vars[128]{};
            long got = 0;
            if (SUCCEEDED(AccessibleChildren(acc.Get(), 0, want, vars, &got)) && got > 0) {
                struct Btn { int left, width; };
                Btn btns[128]{};
                int nBtns = 0;
                for (long i = 0; i < got; ++i) {
                    long cl = 0, ct = 0, cw = 0, ch = 0;
                    HRESULT hr = E_FAIL;
                    if (vars[i].vt == VT_DISPATCH && vars[i].pdispVal) {
                        ComPtr<IAccessible> childAcc;
                        if (SUCCEEDED(vars[i].pdispVal->QueryInterface(kIID_IAccessible,
                                      reinterpret_cast<void**>(childAcc.GetAddressOf()))) && childAcc) {
                            VARIANT self{};
                            self.vt = VT_I4;
                            self.lVal = CHILDID_SELF;
                            hr = childAcc->accLocation(&cl, &ct, &cw, &ch, self);
                        }
                    } else if (vars[i].vt == VT_I4) {
                        hr = acc->accLocation(&cl, &ct, &cw, &ch, vars[i]);
                    }
                    VariantClear(&vars[i]);
                    if (SUCCEEDED(hr) && cw >= 16 && cw <= 4 * segH &&
                        ch >= 16 && ch <= segH + 4 &&
                        cl >= first.x - 4 && cl + cw <= box.right + 6) {
                        btns[nBtns++] = {int(cl), int(cw)};
                    }
                }
                if (nBtns >= 1) {
                    std::sort(btns, btns + nBtns, [](const Btn& a, const Btn& b) {
                        return a.left < b.left;
                    });
                    int uniq = 1;
                    for (int i = 1; i < nBtns; ++i) {
                        if (btns[i].left - btns[uniq - 1].left > 2) btns[uniq++] = btns[i];
                    }
                    nBtns = uniq;

                    int pitch = 0;
                    if (nBtns >= 2) {
                        int diffs[128]{};
                        for (int i = 0; i < nBtns - 1; ++i) diffs[i] = btns[i + 1].left - btns[i].left;
                        std::sort(diffs, diffs + (nBtns - 1));
                        pitch = diffs[(nBtns - 1) / 2];
                    } else {
                        pitch = btns[0].width;
                    }
                    int widths[128]{};
                    for (int i = 0; i < nBtns; ++i) widths[i] = btns[i].width;
                    std::sort(widths, widths + nBtns);
                    const int btnWidth = std::clamp(widths[nBtns / 2], 16, std::max(16, pitch));

                    bool uniform = (pitch >= 16 && pitch <= 4 * segH);
                    for (int i = 0; uniform && i < nBtns; ++i) {
                        if (std::abs((btns[i].left - btns[0].left) - i * pitch) > 2) uniform = false;
                    }
                    if (uniform) {
                        const int offsetX = std::max(0, btns[0].left - int(first.x));
                        const int width = nBtns * pitch;
                        const int usedSpan = (nBtns - 1) * pitch + btnWidth;
                        const int startOffset = (int(first.x) + offsetX) - int(box.left);
                        if (startOffset >= 0 && width >= pitch && offsetX + width <= rc.right &&
                            startOffset + usedSpan <= segW + 6) {
                            out = {pitch, btnWidth, width, rc.bottom, offsetX, startOffset, segW, true};
                            return true;
                        }
                    }
                }
            }
        }
    }

    const int startOffset = int(first.x) - int(box.left);
    const int remWidth = int(box.right) - int(first.x);
    if (startOffset >= 16 && startOffset <= 2 * segH && remWidth >= startOffset &&
        remWidth % startOffset == 0 && remWidth / startOffset <= 128 &&
        rc.right >= remWidth) {
        out = {startOffset, startOffset, remWidth, rc.bottom, 0, startOffset, segW, true};
        return true;
    }
    return false;
}

struct Strip {
    HDC dc{};
    HBITMAP dib{};
    HGDIOBJ old{};
    HDC srcDc{};
    HBITMAP srcDib{};
    HGDIOBJ srcOld{};
    HWND popup{};
    uint32_t* pixels{};
    uint32_t* srcPixels{};
    int width{}, height{};
    int srcW{}, srcH{};
    RECT paintedBounds{};
    ULONGLONG lastOrderCheck = 0;
    bool painting = false;
    bool retriedPaint = false;
    bool exclApplied = false;
    void hide() { if (popup && IsWindowVisible(popup)) ShowWindow(popup, SW_HIDE); }
    void freeSrc() {
        if (srcDc && srcOld) SelectObject(srcDc, srcOld);
        if (srcDib) DeleteObject(srcDib);
        if (srcDc) DeleteDC(srcDc);
        srcOld = nullptr; srcDc = nullptr; srcDib = nullptr; srcPixels = nullptr;
        srcW = srcH = 0;
    }
    void reset() {
        g_stripPopup.store(nullptr, std::memory_order_relaxed);
        if (popup) { DestroyWindow(popup); popup = nullptr; }
        if (dc && old) SelectObject(dc, old);
        if (dib) DeleteObject(dib);
        if (dc) DeleteDC(dc);
        old = nullptr; dc = nullptr; dib = nullptr; pixels = nullptr;
        width = height = 0; exclApplied = false; paintedBounds = {}; lastOrderCheck = 0;
        freeSrc();
    }
    bool ensure(int w, int h) {
        if (pixels && width == w && height == h) return true;
        reset();
        dc = CreateCompatibleDC(nullptr);
        if (!dc) return false;
        BITMAPINFO info{};
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
        void* bits = nullptr;
        dib = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!dib || !bits || !(old = SelectObject(dc, dib))) { reset(); return false; }
        pixels = static_cast<uint32_t*>(bits);
        width = w; height = h;
        return true;
    }
    bool ensureSrc(int w, int h) {
        if (srcPixels && srcW == w && srcH == h) return true;
        freeSrc();
        srcDc = CreateCompatibleDC(nullptr);
        if (!srcDc) return false;
        BITMAPINFO info{};
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
        void* bits = nullptr;
        srcDib = CreateDIBSection(srcDc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!srcDib || !bits || !(srcOld = SelectObject(srcDc, srcDib))) { freeSrc(); return false; }
        srcPixels = static_cast<uint32_t*>(bits);
        srcW = w; srcH = h;
        return true;
    }
    void showAboveTray(HWND tray) {
        if (!popup || !tray) return;
        HWND start = startButton(tray);
        if (!start || !IsWindowVisible(start) || GetWindow(start, GW_OWNER) != tray) start = nullptr;
        if (start) keepAbove(start, tray);
        placeJustAbove(popup, start ? start : tray, true);
    }
    bool update(HWND task, const Motion& m) {
        if (!m.over) { hide(); return true; }
        bool ink = false;
        for (int i = 0; i < m.over * m.width; ++i) if (pixels[i] >> 24) { ink = true; break; }
        if (!ink) { hide(); return true; }
        POINT origin{};
        if (!ClientToScreen(task, &origin) || !IsWindowVisible(task)) return false;
        origin.x += m.offsetX;
        origin.y -= m.over;
        const bool wasVisible = popup && IsWindowVisible(popup);
        if (!popup) popup = CreateWindowExW(WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_NOACTIVATE |
                     WS_EX_TOOLWINDOW | WS_EX_TOPMOST, L"STATIC", L"", WS_POPUP,
                     0, 0, 0, 0, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
        if (!popup) return false;
        g_stripPopup.store(popup, std::memory_order_relaxed);
        const bool wantExcl = stripExcludeCapture.load(std::memory_order_relaxed);
        if (wantExcl != exclApplied) {
            SetWindowDisplayAffinity(popup, wantExcl ? WDA_EXCLUDEFROMCAPTURE : WDA_NONE);
            exclApplied = wantExcl;
        }
        SIZE size{m.width, m.over};
        POINT src{};
        BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        if (!UpdateLayeredWindow(popup, nullptr, &origin, &size, dc, &src, 0, &bf, ULW_ALPHA))
            return false;
        const ULONGLONG now = GetTickCount64();
        if (!wasVisible || (now - lastOrderCheck) >= 200) {
            lastOrderCheck = now;
            showAboveTray(GetAncestor(task, GA_ROOT));
        }
        return true;
    }
} strip;

uint64_t layoutGeneration = 0;

void retireMotion() {
    AcquireSRWLockExclusive(&motionLock);
    ++layoutGeneration;
    published = {};
    dragState = {};
    ReleaseSRWLockExclusive(&motionLock);
    clickX.store(-1);
    draggingIcon.store(false, std::memory_order_release);
    dragSettleUntil.store(0, std::memory_order_release);
    dragSnap.clear();
    strip.retriedPaint = false;
    strip.hide();
    if (!strip.painting) strip.reset();
}

bool currentLayout(HWND hwnd, const Motion& m, uint64_t generation, RECT* bounds = nullptr) {
    const int bw = (m.btnWidth >= 16 && m.btnWidth <= m.pitch) ? m.btnWidth : m.pitch;
    if (m.width <= 0 || m.width > maxWidth || m.height < 16 || m.height > 256 ||
        m.over < 0 || m.over > 256 || m.offsetX < 0 || m.startOffset < 0 ||
        m.pitch < 16 || m.pitch > 4 * m.height ||
        m.width < m.pitch || m.width % m.pitch || m.width / m.pitch > 128) return false;
    RECT box{}, rc{};
    POINT first{};
    HWND tray = GetAncestor(hwnd, GA_ROOT);
    if (!traySegment(tray, box) || !ClientToScreen(hwnd, &first) ||
        !GetClientRect(hwnd, &rc)) return false;
    const int liveSegW = box.right - box.left;
    const int liveStart = (first.x - box.left) + m.offsetX;
    const int usedSpan = m.width - m.pitch + bw;
    if (m.segWidth != liveSegW || m.startOffset != liveStart ||
        std::abs(first.y - box.top) > 4 || rc.bottom != m.height ||
        rc.right < m.offsetX + m.width || liveStart + usedSpan > liveSegW + 6)
        return false;
    AcquireSRWLockShared(&motionLock);
    const bool valid = generation == layoutGeneration;
    ReleaseSRWLockShared(&motionLock);
    if (valid && bounds) {
        OffsetRect(&rc, first.x, first.y);
        *bounds = rc;
    }
    return valid;
}

bool hasIconPixels(const uint32_t* src, int stride, const Motion& m) {
    const uint32_t first = src[0];
    const int rows = m.height - std::max(3, m.height / 16);
    bool varied = false;
    int solid = 0;
    for (int y = 0; y < rows; ++y) {
        for (int x = 0; x < m.width; ++x) {
            const uint32_t px = src[size_t(y) * stride + x];
            varied |= px != first;
            solid += (px >> 24) >= 125u;
            if (varied && solid >= 12) return true;
        }
    }
    return false;
}

bool paintList(HWND hwnd, const Motion& m, uint64_t generation) {
    const int capW = m.offsetX + m.width;
    if (!currentLayout(hwnd, m, generation) || !GetUpdateRect(hwnd, nullptr, FALSE) ||
        capW <= 0 || capW > 32768 || !strip.ensure(m.width, m.height + m.over) ||
        !strip.ensureSrc(capW, m.height)) return false;

    AcquireSRWLockShared(&motionLock);
    const DragRenderState ds = dragState;
    ReleaseSRWLockShared(&motionLock);
    if (ds.phase != DragPhase::None) {
        if (!dragSnap.parsed || dragSnap.width != m.width || dragSnap.height != m.height ||
            dragSnap.count != ds.count) return false;
        bool done = false;
        if (composeDrag(strip.pixels, m, ds) &&
            currentLayout(hwnd, m, generation) && strip.update(hwnd, m) &&
            currentLayout(hwnd, m, generation)) {
            PAINTSTRUCT ps{};
            if (HDC screen = BeginPaint(hwnd, &ps)) {
                RECT bounds{};
                if (currentLayout(hwnd, m, generation, &bounds)) {
                    if (m.offsetX > 0) BitBlt(screen, 0, 0, m.offsetX, m.height, strip.srcDc, 0, 0, SRCCOPY);
                    done = BitBlt(screen, m.offsetX, 0, m.width, m.height, strip.dc, 0, m.over, SRCCOPY) != FALSE;
                }
                if (done) strip.paintedBounds = bounds;
                EndPaint(hwnd, &ps);
                if (!done) InvalidateRect(hwnd, nullptr, FALSE);
            }
        }
        return done;
    }

    if (dragSnap.parsed) dragSnap.clear();
    bool done = false;
    memset(strip.srcPixels, 0, size_t(capW) * m.height * sizeof(uint32_t));
    DefSubclassProc(hwnd, WM_PRINTCLIENT, reinterpret_cast<WPARAM>(strip.srcDc), PRF_CLIENT);
    GdiFlush();
    const uint32_t* pixels = strip.srcPixels + m.offsetX;
    if (hasIconPixels(pixels, capW, m) && composeIcons(pixels, capW, strip.pixels, m) &&
        currentLayout(hwnd, m, generation) && strip.update(hwnd, m) &&
        currentLayout(hwnd, m, generation)) {
        PAINTSTRUCT ps{};
        if (HDC screen = BeginPaint(hwnd, &ps)) {
            RECT bounds{};
            if (currentLayout(hwnd, m, generation, &bounds)) {
                if (m.offsetX > 0) BitBlt(screen, 0, 0, m.offsetX, m.height, strip.srcDc, 0, 0, SRCCOPY);
                done = BitBlt(screen, m.offsetX, 0, m.width, m.height, strip.dc, 0, m.over, SRCCOPY) != FALSE;
            }
            if (done) strip.paintedBounds = bounds;
            EndPaint(hwnd, &ps);
            if (!done) InvalidateRect(hwnd, nullptr, FALSE);
        }
    }
    return done;
}

LRESULT CALLBACK listProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR) {
    static bool dragArmed = false;
    static int dragDownX = 0, dragDownY = 0;
    auto endDrag = [&]() {
        dragArmed = false;
        if (draggingIcon.exchange(false, std::memory_order_acq_rel)) {
            const ULONGLONG now = GetTickCount64();
            AcquireSRWLockExclusive(&motionLock);
            if (dragState.phase == DragPhase::Dragging) {
                dragState.phase = DragPhase::Dropping;
                dragState.dropStarted = now;
            } else {
                dragSettleUntil.store(now + 260, std::memory_order_release);
            }
            ReleaseSRWLockExclusive(&motionLock);
            InvalidateRect(hwnd, nullptr, FALSE);
            wakeWorker();
        }
    };
    if (msg == cleanupMessage || msg == WM_NCDESTROY) {
        dragArmed = false;
        retireMotion();
        if (msg == cleanupMessage) return 0;
    }
    if (msg == metricsMessage && lp) {
        return queryListMetrics(hwnd, *reinterpret_cast<ListMetrics*>(lp)) ? 1 : 0;
    }
    if (msg == WM_SIZE || msg == WM_WINDOWPOSCHANGED) {
        if (!strip.painting && strip.pixels && IsWindowVisible(hwnd) &&
            !(msg == WM_SIZE && wp == SIZE_MINIMIZED) &&
            !(msg == WM_WINDOWPOSCHANGED && lp &&
              (reinterpret_cast<const WINDOWPOS*>(lp)->flags & SWP_HIDEWINDOW))) {
            AcquireSRWLockShared(&motionLock);
            const auto m = published;
            const auto generation = layoutGeneration;
            ReleaseSRWLockShared(&motionLock);
            RECT bounds{};
            if (currentLayout(hwnd, m, generation, &bounds) && EqualRect(&bounds, &strip.paintedBounds))
                return DefSubclassProc(hwnd, msg, wp, lp);
        }
        dragArmed = false;
        retireMotion();
        auto result = DefSubclassProc(hwnd, msg, wp, lp);
        InvalidateRect(hwnd, nullptr, FALSE);
        if (layoutChanged) SetEvent(layoutChanged);
        return result;
    }
    if (msg == WM_LBUTTONDOWN) {
        dragDownX = int(short(LOWORD(lp)));
        dragDownY = int(short(HIWORD(lp)));
        dragArmed = true;
        clickX.store(dragDownX);

        AcquireSRWLockShared(&motionLock);
        const auto m = published;
        const auto generation = layoutGeneration;
        ReleaseSRWLockShared(&motionLock);
        if (m.width > 0 && m.scale > 1.001f && currentLayout(hwnd, m, generation)) {
            const int capW = m.offsetX + m.width;
            bool haveSrc = strip.srcPixels && strip.srcW == capW && strip.srcH == m.height &&
                           hasIconPixels(strip.srcPixels + m.offsetX, capW, m);
            if (!haveSrc && capW > 0 && capW <= 32768 && strip.ensureSrc(capW, m.height)) {
                memset(strip.srcPixels, 0, size_t(capW) * m.height * sizeof(uint32_t));
                DefSubclassProc(hwnd, WM_PRINTCLIENT, reinterpret_cast<WPARAM>(strip.srcDc), PRF_CLIENT);
                GdiFlush();
                haveSrc = hasIconPixels(strip.srcPixels + m.offsetX, capW, m);
            }
            if (haveSrc) {
                dragSnap.raw.reset(new(std::nothrow) uint32_t[size_t(m.width) * m.height]);
                if (dragSnap.raw) {
                    for (int y = 0; y < m.height; ++y) {
                        memcpy(dragSnap.raw.get() + size_t(y) * m.width,
                               strip.srcPixels + size_t(y) * capW + m.offsetX,
                               size_t(m.width) * sizeof(uint32_t));
                    }
                    dragSnap.width = m.width;
                    dragSnap.height = m.height;
                    dragSnap.pitch = m.pitch;
                    dragSnap.btnWidth = m.btnWidth;
                    dragSnap.count = m.width / m.pitch;
                    dragSnap.generation = generation;
                    dragSnap.rawValid = true;
                    dragSnap.parsed = false;
                }
            }
        }
        wakeWorker();
    }
    if (msg == WM_MOUSEMOVE) {
        if (dragArmed) {
            if (wp & MK_LBUTTON) {
                const int mx = int(short(LOWORD(lp)));
                const int my = int(short(HIWORD(lp)));
                const int cxDrag = std::max(4, GetSystemMetrics(SM_CXDRAG));
                const int cyDrag = std::max(4, GetSystemMetrics(SM_CYDRAG));
                if (std::abs(mx - dragDownX) >= cxDrag || std::abs(my - dragDownY) >= cyDrag) {
                    if (!draggingIcon.exchange(true, std::memory_order_acq_rel)) {
                        AcquireSRWLockShared(&motionLock);
                        const auto m = published;
                        const auto generation = layoutGeneration;
                        ReleaseSRWLockShared(&motionLock);
                        const int bw = (m.btnWidth >= 16 && m.btnWidth <= m.pitch) ? m.btnWidth : m.pitch;
                        if (m.scale > 1.001f && dragSnap.rawValid && dragSnap.generation == generation &&
                            dragSnap.width == m.width && dragSnap.height == m.height &&
                            parseDragSnapshot(m)) {
                            const int n = dragSnap.count;
                            const int grab = std::clamp((dragDownX - m.offsetX) / m.pitch, 0, n - 1);
                            const float grabCenter = float(grab) * float(m.pitch) + 0.5f * float(bw);
                            AcquireSRWLockExclusive(&motionLock);
                            dragState = {};
                            dragState.phase = DragPhase::Dragging;
                            dragState.count = n;
                            dragState.grabSlot = grab;
                            dragState.targetSlot = grab;
                            dragState.grabOffX = dragDownX - m.offsetX - int(std::round(grabCenter));
                            dragState.startOffset = m.startOffset;
                            dragState.x = grabCenter;
                            dragState.velX = 0.f;
                            dragState.lift = 0.15f;
                            for (int k = 0; k < n; ++k) dragState.slotPos[k] = float(k);
                            ReleaseSRWLockExclusive(&motionLock);
                        } else {
                            strip.hide();
                        }
                        InvalidateRect(hwnd, nullptr, FALSE);
                        wakeWorker();
                    }
                }
            } else {
                endDrag();
            }
        }
        wakeWorkerIfSleeping();
    } else if (msg == WM_SETCURSOR) {
        wakeWorkerIfSleeping();
    }
    if (msg == WM_RBUTTONUP) {
        g_menuScanPending.store(true, std::memory_order_release);
        wakeWorker();
    }
    if (msg == WM_LBUTTONUP || msg == WM_CAPTURECHANGED || msg == WM_CANCELMODE) {
        endDrag();
    }
    if ((msg == WM_SHOWWINDOW && !wp) || msg == WM_CANCELMODE) strip.hide();
    if (msg == WM_SHOWWINDOW) wakeWorker();
    if (msg == WM_MOUSELEAVE && layoutChanged) SetEvent(layoutChanged);
    if (msg == WM_PAINT && !wp && !strip.painting) {
        if (!GetUpdateRect(hwnd, nullptr, FALSE)) return DefSubclassProc(hwnd, msg, wp, lp);
        AcquireSRWLockShared(&motionLock);
        auto m = published;
        auto generation = layoutGeneration;
        const auto dPhase = dragState.phase;
        ReleaseSRWLockShared(&motionLock);
        if (dPhase == DragPhase::None && isIconDragging(GetTickCount64())) {
            strip.hide();
            return DefSubclassProc(hwnd, msg, wp, lp);
        }
        if ((dPhase != DragPhase::None || m.weight > 0 ||
             (m.width > 0 && m.activeStyle != ActiveStyle::Native)) &&
            !GetPropW(hwnd, L"SabMacDockAnim")) {
            strip.painting = true;
            bool ok = paintList(hwnd, m, generation);
            strip.painting = false;
            AcquireSRWLockShared(&motionLock);
            const bool retired = generation != layoutGeneration;
            ReleaseSRWLockShared(&motionLock);
            if (retired) strip.reset();
            if (ok) { strip.retriedPaint = false; return 0; }
            if (!retired && m.weight > 0.f && !strip.retriedPaint) {
                strip.retriedPaint = true;
                strip.hide();
                const auto result = DefSubclassProc(hwnd, msg, wp, lp);
                if (IsWindow(hwnd)) InvalidateRect(hwnd, nullptr, FALSE);
                return result;
            }
        }
        strip.hide();
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

class TaskList {
    HWND list{};
    float x = 0, amount = 0;
    uint64_t sampledGeneration = 0;
    uint64_t metricsGeneration = UINT64_MAX;
    RECT metricsSeg{};
    POINT metricsOrigin{};
    ListMetrics cachedMetrics{};
    unsigned metricMisses = 0;
    ULONGLONG nextTry = 0, clickedAt = 0, accentPoll = 0;
    uint32_t cachedAccent = 0x60A5FAu;
    int clicked = -1;
    int locateMisses = 0;
    void publish(Motion m) {
        AcquireSRWLockExclusive(&motionLock);
        const bool stale = m.width && sampledGeneration != layoutGeneration;
        const bool changed = !stale && m != published;
        const int left = std::min(published.offsetX, m.offsetX);
        const int right = std::max(published.offsetX + published.width, m.offsetX + m.width);
        const int height = std::max(published.height, m.height);
        if (changed) published = m;
        ReleaseSRWLockExclusive(&motionLock);
        if (changed && list && owned(list)) {
            RECT r{left, 0, right, height};
            InvalidateRect(list, &r, FALSE);
        }
    }
    void detach() {
        publish({});
        if (list && owned(list)) {
            SendMessageW(list, cleanupMessage, 0, 0);
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(list, listProc);
            InvalidateRect(list, nullptr, TRUE);
        }
        list = nullptr; amount = 0; clicked = -1; locateMisses = 0; clickX.store(-1);
        cachedMetrics = {}; metricsGeneration = UINT64_MAX; metricsSeg = {}; metricsOrigin = {};
        metricMisses = 0;
    }
public:
    ~TaskList() { detach(); }
    DockMotion sync(const Segment& s, const Options& o, Hover hover,
                    bool revealSettling, float dtSec, DWORD& delay) {
        stripExcludeCapture.store(o.backdrop == BackdropMode::Realtime, std::memory_order_relaxed);
        const bool wantAnim = (o.maxScale > 100);
        const bool wantHighlight = (o.activeStyle != ActiveStyle::Native);
        if (!wantAnim && !wantHighlight) { if (list) detach(); return {}; }
        if (!s.host) {
            publish({});
            if (list && owned(list) && IsWindow(list) && ++locateMisses < 25) return {};
            if (list) detach();
            return {};
        }
        locateMisses = 0;
        if (s.hidden) {
            amount = 0; clicked = -1;
            if (wantHighlight && cachedMetrics.valid && list && owned(list)) {
                AcquireSRWLockExclusive(&motionLock);
                const bool keepRest = published.width > 0 && sampledGeneration == layoutGeneration &&
                                      published.over == 0;
                if (keepRest) {
                    published.weight = 0.f;
                    published.bounce = 0.f;
                    published.clicked = -1;
                } else {
                    published = {};
                }
                ReleaseSRWLockExclusive(&motionLock);
                if (!keepRest) {
                    if (HWND pop = g_stripPopup.load(std::memory_order_relaxed); pop && IsWindowVisible(pop)) {
                        ShowWindowAsync(pop, SW_HIDE);
                    }
                }
            } else {
                publish({});
            }
            return {};
        }
        HWND tray = s.tray;
        if (!owned(tray)) { detach(); return {}; }
        if (list && (!owned(list) || GetAncestor(list, GA_ROOT) != tray)) detach();
        const auto now = GetTickCount64();
        if (!list) {
            if (now < nextTry) return {};
            nextTry = now + 1500;
            auto bar = FindWindowExW(tray, nullptr, L"ReBarWindow32", nullptr);
            auto band = bar ? FindWindowExW(bar, nullptr, L"MSTaskSwWClass", nullptr) : nullptr;
            auto task = band ? FindWindowExW(band, nullptr, L"MSTaskListWClass", nullptr) : nullptr;
            if (!owned(task) || GetPropW(task, L"SabMacDockAnim") ||
                !WindhawkUtils::SetWindowSubclassFromAnyThread(task, listProc, 0)) return {};
            list = task;
            cachedMetrics = {};
            metricsGeneration = UINT64_MAX;
        }
        AcquireSRWLockShared(&motionLock);
        sampledGeneration = layoutGeneration;
        ReleaseSRWLockShared(&motionLock);
        POINT first{};
        if (!ClientToScreen(list, &first)) {
            publish({}); return {};
        }
        const RECT box{s.screenX, s.screenY, s.screenX + s.w, s.screenY + s.h};
        if (GetPropW(list, L"SabMacDockAnim")) {
            publish({}); amount = 0; return {};
        }
        if (!cachedMetrics.valid || metricsGeneration != sampledGeneration ||
            !EqualRect(&metricsSeg, &box) || metricsOrigin.x != first.x || metricsOrigin.y != first.y) {
            ListMetrics lm{};
            if (SendMessageW(list, metricsMessage, 0, reinterpret_cast<LPARAM>(&lm)) && lm.valid) {
                cachedMetrics = lm;
                metricMisses = 0;
                metricsGeneration = sampledGeneration;
                metricsSeg = box;
                metricsOrigin = first;
            } else {
                cachedMetrics = {};
                publish({});
                if (metricMisses < 2) {
                    ++metricMisses;
                    delay = std::min<DWORD>(delay, 7);
                } else {
                    amount = 0;
                    clicked = -1;
                }
                return {};
            }
        }
        const int pitch = cachedMetrics.pitch;
        const int btnWidth = cachedMetrics.btnWidth;
        const int width = cachedMetrics.width;
        const int listH = cachedMetrics.height;
        const int offsetX = cachedMetrics.offsetX;
        const int startOffset = cachedMetrics.startOffset;
        const int segWidth = cachedMetrics.segWidth;
        if (pitch < 16 || width < pitch || width % pitch || width / pitch > 128) {
            publish({}); amount = 0; return {};
        }
        const float dpi = std::clamp(s.dpi / 96.f, 1.f, 5.f);
        const float bs = barHeightScale(s.h, dpi);
        if (o.activeColor == ActiveColor::Accent && (!accentPoll || (now - accentPoll) >= 5000)) {
            cachedAccent = readWindowsAccentRgb();
            accentPoll = now;
        }
        const float dockR = std::min(o.radius * dpi, 0.5f * float(s.h));

        AcquireSRWLockExclusive(&motionLock);
        DragPhase curPhase = dragState.phase;
        const int nBtnsDrag = width / pitch;
        if (curPhase != DragPhase::None) {
            if (!wantAnim || dragState.count != nBtnsDrag ||
                dragState.grabSlot < 0 || dragState.grabSlot >= nBtnsDrag) {
                dragState = {};
                curPhase = DragPhase::None;
                draggingIcon.store(false, std::memory_order_release);
            } else {
                const float speedMul = std::clamp(o.speed / 22.f, 0.5f, 2.0f);
                if (curPhase == DragPhase::Dragging) {
                    if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) == 0) {
                        dragState.phase = DragPhase::Dropping;
                        dragState.dropStarted = now;
                        curPhase = DragPhase::Dropping;
                        draggingIcon.store(false, std::memory_order_release);
                    } else {
                        POINT pt{};
                        float targetX = dragState.x;
                        if (GetCursorPos(&pt)) {
                            targetX = float(pt.x - s.screenX - startOffset - dragState.grabOffX);
                        }
                        targetX = std::clamp(targetX, 0.5f * float(btnWidth), float(width) - 0.5f * float(btnWidth));
                        const float prevX = dragState.x;
                        dragState.x += (targetX - dragState.x) * (1.f - std::exp(-34.f * speedMul * dtSec));
                        const float instVel = (dragState.x - prevX) / std::max(0.004f, dtSec);
                        dragState.velX += (instVel - dragState.velX) * (1.f - std::exp(-18.f * dtSec));
                        dragState.lift += (1.f - dragState.lift) * (1.f - std::exp(-22.f * dtSec));
                        dragState.targetSlot = std::clamp(int(std::floor(dragState.x / float(pitch))), 0, nBtnsDrag - 1);
                    }
                }
                if (curPhase == DragPhase::Dropping) {
                    const float dropX = float(dragState.targetSlot * pitch) + 0.5f * float(btnWidth);
                    dragState.x += (dropX - dragState.x) * (1.f - std::exp(-26.f * dtSec));
                    dragState.velX *= std::exp(-24.f * dtSec);
                    dragState.lift += (0.f - dragState.lift) * (1.f - std::exp(-22.f * dtSec));
                    if ((std::abs(dragState.x - dropX) < 0.45f && dragState.lift < 0.02f) ||
                        (now - dragState.dropStarted) >= 260) {
                        dragState = {};
                        curPhase = DragPhase::None;
                    }
                }
                if (curPhase != DragPhase::None) {
                    const int g = dragState.grabSlot, t = dragState.targetSlot;
                    const float slideT = 1.f - std::exp(-20.f * speedMul * dtSec);
                    for (int k = 0; k < nBtnsDrag; ++k) {
                        if (k == g) continue;
                        int want = k;
                        if (g < t && k > g && k <= t) want = k - 1;
                        else if (g > t && k >= t && k < g) want = k + 1;
                        dragState.slotPos[k] += (float(want) - dragState.slotPos[k]) * slideT;
                    }
                }
            }
        }
        const DragRenderState dsSnap = dragState;
        ReleaseSRWLockExclusive(&motionLock);

        if (curPhase != DragPhase::None) {
            const DWORD frameMs = DWORD(std::clamp(o.frameMs, 8, 33));
            delay = std::min<DWORD>(delay, frameMs);
            clickX.store(-1);
            clicked = -1;
            x = dsSnap.x;
            amount = dsSnap.lift;
            const int overDrag = o.overflow > 0
                ? std::min(256, int(std::round(std::max(float(o.overflow), 18.f) * dpi * bs)))
                : 0;
            const float scaleDrag = o.maxScale * 0.01f;
            publish(Motion{width, listH, pitch, overDrag, dsSnap.x, std::max(0.05f, dsSnap.lift), scaleDrag,
                    o.wave * dpi * bs, o.lift * dpi * bs, o.spread * 0.01f, 0.f, -1,
                    offsetX, startOffset, segWidth, btnWidth,
                    o.activeStyle, o.activeColor, o.activeStrength * 0.01f,
                    dockR, dpi, cachedAccent});
            if (list && owned(list)) {
                RECT r{offsetX, 0, offsetX + width, listH};
                InvalidateRect(list, &r, FALSE);
            }
            DockMotion dm{};
            dm.hoverList = true;
            dm.weight = dsSnap.lift;
            dm.focusX = float(startOffset) + dsSnap.x;
            dm.extraWidthPx = 14.f * dpi * bs * dsSnap.lift;
            dm.peakRisePx = (float(listH) * 0.22f + float(o.overflow) * 0.42f * dpi * bs) * dsSnap.lift;
            dm.pitchPx = float(pitch);
            dm.startWidthPx = float(startOffset);
            dm.hasSlotCenter = true;
            dm.slotCenterSegX = float(startOffset) + dsSnap.x;
            dm.bridge = 0.25f * dsSnap.lift;
            return dm;
        }

        if (isIconDragging(now)) {
            publish({});
            amount = 0.f;
            clicked = -1;
            delay = std::min<DWORD>(delay, 25);
            return {};
        }

        const int pointerX = hover.x - startOffset;
        const bool on = wantAnim && !revealSettling && hover.active &&
                        pointerX >= 0 && pointerX < width;
        int pressed = clickX.exchange(-1);
        const int clickRel = pressed - offsetX;
        if (wantAnim && !revealSettling && pressed >= 0 && clickRel >= 0 && clickRel < width && o.bounce) {
            clicked = clickRel / pitch;
            clickedAt = now;
        }
        const float dt = dtSec * 60.f;
        const float dest = on ? 1.f : 0.f, aim = on ? float(pointerX) : x;
        if (revealSettling) {
            amount = 0.f;
            clicked = -1;
        } else {
            if (amount == 0 || std::abs(x - aim) < .45f) x = aim;
            else x += (1.f - std::pow(1.f - std::min(.89f, o.speed * .026f), dt)) * (aim - x);
            amount += (1.f - std::pow(1.f - o.speed * .01f, dt)) * (dest - amount);
            if (std::abs(dest - amount) < .006f) amount = dest;
        }
        float bounce = 0.f, clickWave = 0.f;
        if (clicked >= 0) {
            const float t = float(now - clickedAt) / 440.f;
            if (t >= 1.f || !on) clicked = -1;
            else {
                const float env = std::abs(std::sin(t * 5.7f)) * std::pow(1.f - t, 1.6f);
                bounce = o.bounce * dpi * bs * env;
                clickWave = env;
            }
        }
        const DWORD frameMs = DWORD(std::clamp(o.frameMs, 8, 33));
        if (amount != dest || x != aim || clicked >= 0) delay = std::min<DWORD>(delay, frameMs);
        else delay = std::min<DWORD>(delay, (on || revealSettling) ? std::max<DWORD>(20, frameMs) : 750);

        int over = amount > 0.f ? std::min(256, int(std::round(o.overflow * dpi * bs))) : 0;
        const float scale = wantAnim ? (o.maxScale * 0.01f) : 1.f;
        const float waveR = o.wave * dpi * bs;
        const float liftPx = o.lift * dpi * bs;
        if (amount > 0.f || wantHighlight) {
            publish(Motion{width, listH, pitch, over, x, amount, scale,
                    waveR, liftPx, o.spread * 0.01f, bounce, clicked,
                    offsetX, startOffset, segWidth, btnWidth,
                    o.activeStyle, o.activeColor, o.activeStrength * 0.01f,
                    dockR, dpi, cachedAccent});
        } else {
            publish({});
        }

        float totalExtra = 0.f, peakWave = 0.f;
        const int nBtns = width / pitch;
        if (amount > 0.f && waveR > 1.f) {
            const float spreadScale = std::clamp(o.spread / 150.f, 0.35f, 1.75f);
            for (int k = 0; k < nBtns; ++k) {
                const float center = float(k) * float(pitch) + 0.5f * float(btnWidth);
                const float d = std::abs(center - x) / waveR;
                if (d < 1.f) {
                    const float wv = 0.5f * (1.f + std::cos(3.14159265f * d));
                    totalExtra += (scale - 1.f) * amount * wv * float(pitch) * spreadScale;
                    peakWave = std::max(peakWave, wv);
                }
            }
        }
        const float iconH = float(listH) * 0.65f;
        const float peakRise = std::max(0.f, iconH * (scale - 1.f) * amount * peakWave
                                             + liftPx * amount * peakWave + bounce * 0.65f - float(listH) * 0.14f);

        const bool followSlot = wantAnim && hover.active && !revealSettling;
        float slotCenterSegX = float(startOffset) + x;
        float bridge = 0.f;
        if (followSlot) {
            Motion curM{width, listH, pitch, over, x, amount, scale,
                        waveR, liftPx, o.spread * 0.01f, bounce, clicked,
                        offsetX, startOffset, segWidth, btnWidth};
            int approxHalf = std::max(6, int(std::round(btnWidth * 0.34f)));
            int approxTop = std::max(2, int(std::round(listH * 0.17f)));
            int approxBot = std::max(approxTop + 6, int(std::round(listH * 0.82f)));
            const bool hasStart = (startOffset >= 16);
            auto btnCenter = [&](int idx) {
                Pose hp = pose(curM, idx, approxHalf, approxTop, approxBot);
                return float(startOffset) + float(idx) * float(pitch) + 0.5f * float(btnWidth) + hp.shift;
            };
            const float waveSegX = on ? (float(startOffset) + x)
                                      : std::lerp(float(hover.x) + 0.5f, float(startOffset) + x, amount * 0.45f);
            constexpr float moveBlend = 0.38f;
            const float scaleBlend = std::clamp((scale - 1.f) / 0.35f, 0.f, 1.f);
            if (hasStart) {
                auto center = [&](int k) {
                    return k == 0 ? 0.5f * float(startOffset) : btnCenter(k - 1);
                };
                float slot = 0.f;
                const float startMid = 0.5f * float(startOffset);
                const float firstBtnMid = float(startOffset) + 0.5f * float(btnWidth);
                if (waveSegX <= firstBtnMid) {
                    slot = std::clamp((waveSegX - startMid) / std::max(1.f, firstBtnMid - startMid), 0.f, 1.f);
                } else {
                    slot = 1.f + std::clamp((waveSegX - firstBtnMid) / float(pitch), 0.f, float(nBtns - 1));
                }
                const int a = int(slot), b = std::min(a + 1, nBtns);
                const float frac = slot - float(a);
                float t = std::clamp((frac - .12f) / .76f, 0.f, 1.f);
                t = t * t * (3.f - 2.f * t);
                const float snapped = std::lerp(center(a), center(b), t);
                slotCenterSegX = std::lerp(snapped, waveSegX, moveBlend);
                if (slot >= 1.f && a < nBtns) {
                    bridge = std::sin(3.14159265f * std::clamp(frac, 0.f, 1.f)) * amount * scaleBlend;
                }
            } else {
                const float firstBtnMid = 0.5f * float(btnWidth);
                const float slot = std::clamp((waveSegX - float(startOffset) - firstBtnMid) / float(pitch),
                                              0.f, float(std::max(0, nBtns - 1)));
                const int a = int(slot), b = std::min(a + 1, std::max(0, nBtns - 1));
                const float frac = slot - float(a);
                float t = std::clamp((frac - .12f) / .76f, 0.f, 1.f);
                t = t * t * (3.f - 2.f * t);
                const float snapped = std::lerp(btnCenter(a), btnCenter(b), t);
                slotCenterSegX = std::lerp(snapped, waveSegX, moveBlend);
                if (a < nBtns - 1) {
                    bridge = std::sin(3.14159265f * std::clamp(frac, 0.f, 1.f)) * amount * scaleBlend;
                }
            }
        }

        DockMotion dm{};
        dm.hoverList = on || (!hover.active && amount > 0.01f);
        dm.weight = amount;
        dm.focusX = float(startOffset) + x;
        dm.extraWidthPx = totalExtra;
        dm.peakRisePx = peakRise;
        dm.pitchPx = float(pitch);
        dm.startWidthPx = float(startOffset);
        dm.hasSlotCenter = followSlot;
        dm.slotCenterSegX = slotCenterSegX;
        dm.bridge = bridge;
        dm.clickWave = clickWave;
        return dm;
    }
};

HANDLE stopEvent{}, worker{};
SRWLOCK lock = SRWLOCK_INIT;
Options config;

void load() {
    Options o{};
    auto bd = WindhawkUtils::StringSetting::make(L"Backdrop");
    if (wcscmp(bd, L"realtime") == 0)       o.backdrop = BackdropMode::Realtime;
    else if (wcscmp(bd, L"wallpaper") == 0) o.backdrop = BackdropMode::Wallpaper;
    else                                    o.backdrop = BackdropMode::Smart;

    auto gm = WindhawkUtils::StringSetting::make(L"GlassMode");
    if (wcscmp(gm, L"dark") == 0)       o.toneMode = GlassToneMode::Dark;
    else if (wcscmp(gm, L"light") == 0) o.toneMode = GlassToneMode::Light;
    else                                o.toneMode = GlassToneMode::Auto;

    auto as = WindhawkUtils::StringSetting::make(L"ActiveStyle");
    if (wcscmp(as, L"pill") == 0)        o.activeStyle = ActiveStyle::Pill;
    else if (wcscmp(as, L"none") == 0)   o.activeStyle = ActiveStyle::None;
    else if (wcscmp(as, L"native") == 0) o.activeStyle = ActiveStyle::Native;
    else                                 o.activeStyle = ActiveStyle::Glow;

    auto ac = WindhawkUtils::StringSetting::make(L"ActiveColor");
    if (wcscmp(ac, L"white") == 0)       o.activeColor = ActiveColor::White;
    else if (wcscmp(ac, L"accent") == 0) o.activeColor = ActiveColor::Accent;
    else                                 o.activeColor = ActiveColor::Icon;

    auto fps = WindhawkUtils::StringSetting::make(L"MaxFps");
    if (wcscmp(fps, L"fps30") == 0)       o.frameMs = 33;
    else if (wcscmp(fps, L"fps45") == 0)  o.frameMs = 22;
    else if (wcscmp(fps, L"fps90") == 0)  o.frameMs = 11;
    else if (wcscmp(fps, L"fps120") == 0) o.frameMs = 8;
    else                                  o.frameMs = 16;

    o.activeStrength = std::clamp(Wh_GetIntSetting(L"ActiveStrength"), 0, 100);
    o.radius     = std::clamp(Wh_GetIntSetting(L"Radius"), 4, 64);
    o.refract    = std::clamp(Wh_GetIntSetting(L"Refract"), 0, 180);
    o.dispersion = std::clamp(Wh_GetIntSetting(L"Dispersion"), 0, 200);
    o.rim        = std::clamp(Wh_GetIntSetting(L"Rim"), 0, 150);
    o.glow       = std::clamp(Wh_GetIntSetting(L"Glow"), 0, 100);
    o.tint       = std::clamp(Wh_GetIntSetting(L"Tint"), 0, 65);
    o.cool       = std::clamp(Wh_GetIntSetting(L"Cool"), 0, 100);
    o.blur       = std::clamp(Wh_GetIntSetting(L"Blur"), 0, 50);
    o.stretch    = std::clamp(Wh_GetIntSetting(L"Stretch"), 0, 200);
    o.bulge      = std::clamp(Wh_GetIntSetting(L"Bulge"), 0, 160);
    o.elasticity = std::clamp(Wh_GetIntSetting(L"Elasticity"), 0, 100);
    o.maxScale   = std::clamp(Wh_GetIntSetting(L"MaxScale"), 100, 175);
    o.overflow   = std::clamp(Wh_GetIntSetting(L"Overflow"), 0, 80);
    o.spread     = std::clamp(Wh_GetIntSetting(L"Spread"), 0, 250);
    o.lift       = std::clamp(Wh_GetIntSetting(L"HoverLift"), 0, 16);
    o.wave       = std::clamp(Wh_GetIntSetting(L"WaveRadius"), 40, 240);
    o.speed      = std::clamp(Wh_GetIntSetting(L"Speed"), 5, 60);
    o.bounce     = std::clamp(Wh_GetIntSetting(L"Bounce"), 0, 24);
    o.jumpListGlass = Wh_GetIntSetting(L"JumpListGlass") != 0;
    o.startMenuGlass = Wh_GetIntSetting(L"StartMenuGlass") != 0;
    o.contextMenuGlass = Wh_GetIntSetting(L"ContextMenuGlass") != 0;
    g_jumpListGlass.store(o.jumpListGlass, std::memory_order_release);
    g_startMenuGlass.store(o.startMenuGlass, std::memory_order_release);
    g_contextMenuGlass.store(o.contextMenuGlass, std::memory_order_release);
    g_menuScanPending.store(true, std::memory_order_release);

    AcquireSRWLockExclusive(&lock);
    config = o;
    ReleaseSRWLockExclusive(&lock);
}

DWORD WINAPI run(void*) {
    if (HWND existingTray = FindWindowW(L"Shell_TrayWnd", nullptr);
        existingTray && !owned(existingTray)) {
        WaitForSingleObject(stopEvent, INFINITE);
        return 0;
    }
    const HRESULT init = RoInitialize(RO_INIT_MULTITHREADED);
    if (FAILED(init)) { Wh_Log(L"COM failed: %08X", unsigned(init)); return 1; }
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HRGN region = CreateRectRgn(0, 0, 0, 0);
    if (region) {
        Glass glass;
        TaskList tasks;
        Segment lastValidSeg{};
        DWORD delay = 0;
        HRESULT previous = S_FALSE;
        bool wasHidden = false;
        int lastScreenY = 0;
        ULONGLONG revealUntil = 0;
        int missingFrames = 0;
        int emptyStreak = 0;
        int failStreak = 0;
        uint32_t seenWake = g_wakeSeq.load(std::memory_order_acquire);
        using Clock = std::chrono::steady_clock;
        auto lastFrame = Clock::now();
        for (;;) {
            const bool longWait = delay >= 40;
            if (longWait) {
                workerSleeping.store(true, std::memory_order_release);
                if (g_wakeSeq.load(std::memory_order_acquire) != seenWake) {
                    workerSleeping.store(false, std::memory_order_relaxed);
                    delay = 0;
                }
            }
            const ULONGLONG deadline = GetTickCount64() + delay;
            bool stopped = false;
            for (;;) {
                const ULONGLONG now = GetTickCount64();
                const DWORD rem = now < deadline ? DWORD(deadline - now) : 0;
                const HANDLE events[]{stopEvent, layoutChanged};
                const DWORD wait = MsgWaitForMultipleObjects(2, events, FALSE, rem, QS_ALLINPUT);
                if (wait == WAIT_OBJECT_0) { stopped = true; break; }
                if (wait == WAIT_OBJECT_0 + 1) break;
                if (wait == WAIT_OBJECT_0 + 2) {
                    MSG msg{};
                    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                        TranslateMessage(&msg);
                        DispatchMessageW(&msg);
                    }
                    if (WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) { stopped = true; break; }
                    if (GetTickCount64() >= deadline) break;
                    continue;
                }
                break;
            }
            if (longWait) workerSleeping.store(false, std::memory_order_relaxed);
            if (stopped) break;

            seenWake = g_wakeSeq.load(std::memory_order_acquire);
            AcquireSRWLockShared(&lock);
            Options options = config;
            ReleaseSRWLockShared(&lock);
            auto s = locate(region);
            if (!s.host && lastValidSeg.host && owned(lastValidSeg.host) && IsWindow(lastValidSeg.host) &&
                lastValidSeg.tray && owned(lastValidSeg.tray) && IsWindow(lastValidSeg.tray)) {
                if (!IsWindowVisible(lastValidSeg.tray) || !IsWindowVisible(lastValidSeg.host) ||
                    isStartAllBackHidden(lastValidSeg.tray, lastValidSeg.host)) {
                    s = lastValidSeg;
                    s.hidden = true;
                }
            }
            if (s.host && s.hidden && lastValidSeg.host == s.host && lastValidSeg.tray == s.tray &&
                lastValidSeg.w == s.w && lastValidSeg.h == s.h) {
                s.x = lastValidSeg.x;
                s.y = lastValidSeg.y;
                s.screenX = lastValidSeg.screenX;
                s.screenY = lastValidSeg.screenY;
            } else if (s.host && !s.hidden && s.screenY + s.h <= monitorBottom(s.tray) + 2) {
                lastValidSeg = s;
            }
            const ULONGLONG loopNow = GetTickCount64();
            if (!s.host && !wasHidden && lastScreenY && missingFrames < 3) {
                ++missingFrames;
                delay = 7;
                continue;
            }
            missingFrames = 0;
            if (!s.host) {
                if (++emptyStreak >= 25) lastValidSeg = {};
            } else {
                emptyStreak = 0;
            }
            if (!s.host || s.hidden) {
                wasHidden = true;
                revealUntil = 0;
            } else {
                const bool moved = lastScreenY && s.screenY != lastScreenY &&
                    (loopNow < revealUntil || std::abs(s.screenY - lastScreenY) > 1);
                if (wasHidden || moved) {
                    revealUntil = loopNow + 190;
                    wasHidden = false;
                    lastScreenY = s.screenY;
                } else if (!lastScreenY) {
                    lastScreenY = s.screenY;
                }
            }
            AcquireSRWLockShared(&motionLock);
            const bool customDragging = (dragState.phase != DragPhase::None);
            const float dragSegX = float(dragState.startOffset) + dragState.x;
            ReleaseSRWLockShared(&motionLock);
            if (!customDragging && draggingIcon.load(std::memory_order_acquire) &&
                (GetAsyncKeyState(VK_LBUTTON) & 0x8000) == 0) {
                draggingIcon.store(false, std::memory_order_release);
                dragSettleUntil.store(loopNow + 260, std::memory_order_release);
            }
            const bool revealSettling = (revealUntil != 0 && loopNow < revealUntil);
            const bool pauseMagnify = revealSettling || (!customDragging && isIconDragging(loopNow));

            DWORD nextDelay = 1500;
            Hover hover = glass.sampleHover(s, options, pauseMagnify, loopNow);
            if (customDragging && s.host && !s.hidden && !revealSettling) {
                hover = {true, std::clamp(int(std::round(dragSegX)), 0, std::max(0, s.w - 1))};
            }
            const auto stamp = Clock::now();
            const float elapsed = std::chrono::duration<float>(stamp - lastFrame).count();
            lastFrame = stamp;
            const float dt = elapsed > 0.1f ? 1.f / 60.f : std::clamp(elapsed, 0.001f, 0.050f);
            auto dm = tasks.sync(s, options, hover, pauseMagnify, dt, nextDelay);
            DWORD glassDelay = 1500;
            auto hr = glass.frame(s, options, dm, hover, pauseMagnify, dt, glassDelay);
            if (FAILED(hr)) {
                if (hr != previous) Wh_Log(L"Glass failed: %08X", unsigned(hr));
                glass.clear();
                lastValidSeg = {};
                const int shift = std::min(failStreak, 5);
                delay = std::min<DWORD>(30000, 1000u << shift);
                ++failStreak;
            } else {
                failStreak = 0;
                if (hr == S_OK && previous != S_OK) {
                    Wh_Log(L"Active on %dx%d segment", s.w, s.h);
                }
                glass.submitLayer(s);
                glass.tickMenus(options, dt, glassDelay);
                delay = std::min(nextDelay, glassDelay);
            }
            if (hr != S_FALSE || !s.host) previous = hr;
        }
        DeleteObject(region);
    } else { Wh_Log(L"Could not create region"); }
    RoUninitialize();
    return 0;
}
}

BOOL Wh_ModInit() {
    cleanupMessage = RegisterWindowMessageW(L"SABLiquidGlass.ClearMotion");
    metricsMessage = RegisterWindowMessageW(L"SABLiquidGlass.ListMetrics");
    layerOpen = RegisterWindowMessageW(L"SABLiquidGlass.LayerOpen");
    layerUpdate = RegisterWindowMessageW(L"SABLiquidGlass.LayerUpdate");
    layerClose = RegisterWindowMessageW(L"SABLiquidGlass.LayerClose");
    menuSyncMsg = RegisterWindowMessageW(L"SABLiquidGlass.MenuSync");
    menuCloseMsg = RegisterWindowMessageW(L"SABLiquidGlass.MenuClose");
    if (!cleanupMessage || !metricsMessage || !layerOpen || !layerUpdate || !layerClose ||
        !menuSyncMsg || !menuCloseMsg) return FALSE;
    load();
    if (HWND existingTray = FindWindowW(L"Shell_TrayWnd", nullptr);
        !existingTray || owned(existingTray)) {
        WindhawkUtils::SetFunctionHook(SetLayeredWindowAttributes,
                                       SetLayeredWindowAttributes_Hook,
                                       &SetLayeredWindowAttributes_Orig);
        WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute,
                                       DwmSetWindowAttribute_Hook,
                                       &DwmSetWindowAttribute_Orig);
        if (HMODULE user32 = GetModuleHandleW(L"user32.dll")) {
            if (auto fn = reinterpret_cast<SetWindowCompositionAttribute_t>(
                    GetProcAddress(user32, "SetWindowCompositionAttribute"))) {
                WindhawkUtils::SetFunctionHook(fn,
                                               SetWindowCompositionAttribute_Hook,
                                               &SetWindowCompositionAttribute_Orig);
            }
        }
    }
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!stopEvent) return FALSE;
    layoutChanged = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!layoutChanged) { CloseHandle(stopEvent); stopEvent = nullptr; return FALSE; }
    worker = CreateThread(nullptr, 0, run, nullptr, 0, nullptr);
    if (!worker) {
        CloseHandle(layoutChanged);
        CloseHandle(stopEvent);
        layoutChanged = stopEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}
void Wh_ModSettingsChanged() {
    load();
    if (layoutChanged) SetEvent(layoutChanged);
}
void Wh_ModUninit() {
    if (!worker) return;
    SetEvent(stopEvent);
    WaitForSingleObject(worker, INFINITE);
    CloseHandle(worker);
    CloseHandle(layoutChanged);
    layoutChanged = nullptr;
    CloseHandle(stopEvent);
    worker = stopEvent = nullptr;
}

// ==WindhawkMod==
// @id              startallback-liquid-glass-dock
// @name            StartAllBack Liquid Glass Dock
// @description     Refractive liquid glass, spring hover swell, and icon magnification for StartAllBack's centered taskbar.
// @version         1.0.4
// @author          d00xy4b14n
// @github          https://github.com/upvalc
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ld3d11 -ldcomp -ldwmapi -lgdi32 -lole32 -loleacc -loleaut32 -luser32 -ld3dcompiler_47 -lwindowscodecs -lcomctl32 -luxtheme -lmfplat -lmfreadwrite -lmfuuid -lruntimeobject -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*

![StartAllBack Liquid Glass Preview](https://raw.githubusercontent.com/upvalc/startallback-liquid-glass-assets/main/Animation.gif)

# StartAllBack Liquid Glass

Replaces the background of StartAllBack's centered taskbar segment with a
Direct3D 11 / DirectComposition refractive glass surface that reacts to the
cursor and pairs with dock-style icon magnification.

## Requirements

- Windows 10 or Windows 11 (x64) with DirectX 11
- StartAllBack configured with:
  - **Enhanced classic taskbar**
  - **Centered task icons**
  - **Segments: Just central segment**
  - Primary monitor horizontal bottom taskbar

Disable separate taskbar dock animation mods (such as Mac Dock Animation) so
two paint handlers do not fight over `MSTaskListWClass`.

## Backdrop modes

- **Smart** (default): Captures the screen behind the taskbar while it is hidden
  by Auto-hide or StartAllBack Dynamic shyness, then switches back to Wallpaper
  Engine or the Windows wallpaper whenever no app window overlaps the dock.
  Keeps the taskbar visible in OBS and screenshots.
- **Realtime**: Uses DXGI Desktop Duplication while the bar is open for live
  refraction over moving windows and video. The taskbar is excluded from screen
  capture in this mode to prevent self-refraction.
- **Wallpaper**: Samples only the desktop wallpaper. Supports Wallpaper Engine
  scenes (`.pkg`), videos, web wallpapers, and standard Windows wallpapers.

## Notes

- Works with StartAllBack's native Auto-hide and Dynamic shyness without
  changing taskbar hide settings. The shadow stays visible while the bar is
  at rest. Hover follows the raised area until the pointer leaves it.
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
- GlassMode: Dark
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
  $name: Blue tint shift (0-100)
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
#include <uxtheme.h>
#include <wrl/client.h>
#include <algorithm>
#include <cmath>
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
#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif
#ifndef PW_RENDERFULLCONTENT
#define PW_RENDERFULLCONTENT 0x00000002
#endif

namespace {
using Microsoft::WRL::ComPtr;
constexpr int maxWidth = 8192, maxHeight = 384;
std::atomic<HWND> g_stripPopup{nullptr};
HANDLE layoutChanged{};
std::atomic<bool> workerSleeping{false};

inline void wakeWorker() {
    if (workerSleeping.exchange(false, std::memory_order_acq_rel) && layoutChanged) {
        SetEvent(layoutChanged);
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
    int x = 0;  // pixels from the unexpanded segment's left edge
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
    bool step(float target, float dtSec, float stiffness, float damping) {
        const float dt = std::clamp(dtSec, 0.001f, 0.033f);
        const float h = dt * 0.5f;
        for (int i = 0; i < 2; ++i) {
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

// Reference taskbar height is 56 DIP (StartAllBack XL). Scaling bulge, stretch,
// refraction bevel, and wave radius by barHeightScale keeps S/M/L/XL/XXL proportional.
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

bool isStartAllBackHidden(HWND tray, HWND layer) {
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(tray, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0) {
        return true;
    }
    // Auto-hide can leave a thin activation strip on the monitor. The
    // separate shadow window must disappear along with the taskbar body.
    RECT bar{};
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (GetWindowRect(tray, &bar) &&
        GetMonitorInfoW(MonitorFromWindow(tray, MONITOR_DEFAULTTONEAREST), &mi) &&
        bar.top >= mi.rcMonitor.bottom - 2) return true;
    BYTE alpha = 255;
    DWORD flags = 0;
    if (GetLayeredWindowAttributes(layer, nullptr, &alpha, &flags) && (flags & LWA_ALPHA) && alpha == 0) {
        return true;
    }
    return false;
}

// Matches StartAllBack's separate top-level Start button without depending on
// localized window text (e.g. "Start" vs non-English Windows).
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

// Require Shell_TrayWnd, SIBTranslucentLayer, StartAllBack's Start button,
// and our own popups to be off-screen or hidden before capturing the screen,
// avoiding taskbar icons bleeding into the backdrop during hide transitions.
bool isFullyHiddenForCapture(HWND tray, HWND layer, HWND crestWnd, bool crestVisible) {
    if (crestVisible || (crestWnd && IsWindowVisible(crestWnd))) return false;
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

    if (!windowGone(tray, true)) return false;
    if (!windowGone(layer, true)) return false;

    HWND startBtn = startButton(tray);
    if (startBtn && !windowGone(startBtn, true)) return false;
    return true;
}

// Returns true if any normal visible application window overlaps the dock rect.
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

// A region replacement can briefly return ERROR_INVALID_HANDLE while the
// HWND is still live. Retry once without waiting. Never reuse old bounds.
int readDockRegion(HWND window, HRGN out) {
    const int result = GetWindowRgn(window, out);
    if (result == ERROR && GetLastError() == ERROR_INVALID_HANDLE && owned(window))
        return GetWindowRgn(window, out);
    return result;
}

// Observed on StartAllBack 3.8.13. Shell_TrayWnd's region tracks the actual
// centered segment independently of SIBTranslucentLayer's stretched region.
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
    HWND fallbackLayer{};
    for (int n = 0; layer && n < 16; ++n) {
        RECT lr{};
        if (owned(layer) && IsWindowVisible(layer) && GetWindowRect(layer, &lr)) {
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
    return {};
}

#define CHECK_HR(call) do { HRESULT result_ = (call); if (FAILED(result_)) return result_; } while (0)

// SDF glass shader: convex edge refraction, RGB channel offset, rim speculars,
// internal shadow band, and cubic smooth-min hover swell with merged end caps.
constexpr char optics[] = R"HLSL(
cbuffer GlassSettings : register(b0) {
    float2 canvasSize; float dpi; float radius;
    float4 baseRect;     // x0, y0, x1, y1 of rest segment in canvas pixels
    float4 morph;        // expandL, expandR, pad0, bulgeH
    float4 dome;         // bulgeX, ovalAspect, smoothK, clickWave
    float4 optics1;      // refractScale, dispScale, rimScale, blurLod
    float4 optics2;      // tint, cool, darkTint, sourceReady
    float4 pointerLight; // cursorX, glowAmt, pad1, pad2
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
    float left = baseRect.x - morph.x;
    float right = baseRect.z + morph.y;
    float top = baseRect.y;
    float bottom = baseRect.w;
    float2 center = 0.5 * float2(left + right, top + bottom);
    float2 halfSize = max(float2(2.0, 2.0), 0.5 * float2(right - left, bottom - top));
    float pillH = max(4.0, bottom - top);
    float r = min(radius, min(halfSize.x, halfSize.y));
    float dRes = sdRoundBox(p - center, halfSize, r);

    float bulgeH = morph.w;
    if (bulgeH > 0.05) {
        // Horizontal oval over inner icons; blends into a tangent end-cap circle
        // of radius (pillH + bulgeH) / 2 near either edge so the outer corner stays flush.
        float barScale = clamp(pillH / max(1.0, 56.0 * dpi), 0.50, 1.45);
        float rEnd = 0.5 * (pillH + bulgeH);
        float span = right - left;
        if (span > 2.0 * rEnd + 8.0 * dpi * barScale) {
            float mergeZone = max(48.0 * dpi * barScale, rEnd * 1.35);
            float distL = max(0.0, dome.x - (left + rEnd));
            float distR = max(0.0, (right - rEnd) - dome.x);
            float mergeL = 1.0 - smoothstep(0.0, mergeZone, distL);
            float mergeR = 1.0 - smoothstep(0.0, mergeZone, distR);
            float endMerge = saturate(max(mergeL, mergeR));

            float baseOffset = pillH * 0.40;
            float ryMid = baseOffset + bulgeH;
            float rxMid = ryMid * max(1.15, dome.y);
            float cyMid = top + baseOffset;

            float ryEnd = rEnd;
            float cyEnd = bottom - rEnd;

            float ry = lerp(ryMid, ryEnd, endMerge);
            float cy = lerp(cyMid, cyEnd, endMerge);
            float bx = clamp(dome.x, left + rEnd, right - rEnd);

            float rxL = lerp(rxMid, rEnd, mergeL);
            float rxR = lerp(rxMid, rEnd, mergeR);
            rxL = min(rxL, max(rEnd * 0.65, bx - left));
            rxR = min(rxR, max(rEnd * 0.65, right - bx));

            float dx = p.x - bx;
            float sideT = smoothstep(-10.0 * dpi * barScale, 10.0 * dpi * barScale, dx);
            float rx = lerp(rxL, rxR, sideT);
            float dOval = sdEllipseApprox(float2(dx, p.y - cy), float2(rx, ry));

            float kSmooth = dome.z * smoothstep(0.0, 3.5 * dpi * barScale, bulgeH) * lerp(1.0, 0.72, endMerge);
            float d = sminCubic(dRes, dOval, kSmooth);
            dRes = max(d, p.y - bottom);
        }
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

    float pillH = max(1.0, baseRect.w - baseRect.y);
    float barScale = clamp(pillH / max(1.0, 56.0 * dpi), 0.50, 1.45);

    // Drop shadow above the top edge (rendered on crestWnd)
    if (sd >= 0.5) {
        float4 outCol = float4(0.0, 0.0, 0.0, 0.0);
        if (p.y < baseRect.y + 1.0) {
            float shSd = liquidSdf(p - float2(0.0, 4.0 * dpi * barScale));
            float shSpan = 14.0 * dpi * barScale;
            if (shSd > 0.0 && shSd < shSpan) {
                float t = 1.0 - (shSd / shSpan);
                float shA = t * t * (darkTint ? 0.32 : 0.20) * smoothstep(baseRect.y + 1.0, baseRect.y - 2.0, p.y);
                outCol = float4(0.0, 0.0, 0.0, shA);
            }
        }
        return outCol;
    }

    float cov = saturate(0.5 - sd);

    float eps = 0.75;
    float2 grad = float2(
        liquidSdf(p + float2(eps, 0.0)) - liquidSdf(p - float2(eps, 0.0)),
        liquidSdf(p + float2(0.0, eps)) - liquidSdf(p - float2(0.0, eps))
    );
    float2 n = grad / max(length(grad), 0.0001);

    float left = baseRect.x - morph.x;
    float right = baseRect.z + morph.y;
    float top = baseRect.y;
    float bottom = baseRect.w;
    float2 pillCenter = 0.5 * float2(left + right, top + bottom);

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
    float dShift = (edge > 0.04) ? (bend * dispDelta) : 0.0;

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

    // Fully opaque inside the capsule so the body/crest split at trayTop stays seamless.
    float alpha = (sourceReady > 0.5) ? cov : (cov * 0.88);
    return float4(baseGlass * alpha, alpha);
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

class Lens {
    struct Params {
        float w, h, dpi, radius;
        float bx0, by0, bx1, by1;
        float expandL, expandR, pad0, bulgeH;
        float bulgeX, ovalAspect, smoothK, clickWave;
        float refractScale, dispScale, rimScale, blurLod;
        float tint, cool, darkTint, sourceReady;
        float cursorX, glowAmt, pad1, pad2;
    };
    static_assert(sizeof(Params) == 112);
    ComPtr<ID3DBlob> vsBlob, psBlob;
    ComPtr<ID3D11VertexShader> vertex;
    ComPtr<ID3D11PixelShader> shader;
    ComPtr<ID3D11SamplerState> sampler;
    ComPtr<ID3D11Buffer> constants;
    ComPtr<ID3D11Texture2D> input, output;
    ComPtr<ID3D11ShaderResourceView> view;
    ComPtr<ID3D11RenderTargetView> target;
    int sw = 0, sh = 0;

    HRESULT ensureInput(ID3D11Device* dev, int width, int height) {
        if (sw == width && sh == height && input && view) return S_OK;
        view.Reset(); input.Reset();
        D3D11_TEXTURE2D_DESC tex{};
        tex.Width = width; tex.Height = height;
        tex.ArraySize = tex.SampleDesc.Count = 1;
        tex.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        tex.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        tex.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
        CHECK_HR(dev->CreateTexture2D(&tex, nullptr, &input));
        CHECK_HR(dev->CreateShaderResourceView(input.Get(), nullptr, &view));
        sw = width; sh = height;
        return S_OK;
    }

public:
    void releaseDevice() {
        vertex.Reset(); shader.Reset(); sampler.Reset(); constants.Reset();
        input.Reset(); output.Reset(); view.Reset(); target.Reset();
        sw = sh = 0;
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
        dc->GenerateMips(view.Get());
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
        dc->GenerateMips(view.Get());
        return S_OK;
    }
    void render(ID3D11DeviceContext* dc, const Canvas& cv, const Segment& s, const Options& o,
                const MorphParams& mp, float cursorCanvasX, float glowWeight,
                bool darkTint, bool ready) {
        const float dpi = std::clamp(s.dpi / 96.f, 1.f, 5.f);
        Params p{
            float(cv.w), float(cv.h), dpi, std::min(o.radius * dpi, 0.5f * float(s.h)),
            float(cv.padL), float(cv.padT), float(cv.padL + s.w), float(cv.padT + s.h),
            mp.expandL, mp.expandR, 0.f, mp.bulgeH,
            mp.bulgeX, mp.ovalAspect, mp.smoothK, mp.clickWave,
            o.refract * 0.01f, o.dispersion * 0.01f, o.rim * 0.01f, o.blur * 0.085f,
            o.tint * 0.01f, o.cool * 0.01f, darkTint ? 1.f : 0.f, (ready && view) ? 1.f : 0.f,
            cursorCanvasX, glowWeight, 0.f, 0.f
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

// Caches a monitor-wide bottom strip while the taskbar is hidden so segment
// width changes can re-crop directly without re-capturing.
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
    }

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

    // Returns true if a changed live frame was uploaded into lens.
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
        return uploadCanvas(lens, dev, dc, cv, true);
    }
};

// Optional DXGI Desktop Duplication path for Realtime backdrop mode.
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

    // Non-blocking GPU-to-GPU frame grab; returns true when a new frame was copied.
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

// Locates Wallpaper Engine's renderer window under Progman/WorkerW.
struct EngineWindow {
    DWORD pid{};
    HWND wpeHwnd{};
    HWND captureHwnd{};
    RECT targetMon{};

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
            !wcscmp(cls, L"SysHeader32") || !wcscmp(cls, L"ScrollBar")) return TRUE;
        DWORD wpid = 0;
        GetWindowThreadProcessId(w, &wpid);
        if (wpid == GetCurrentProcessId()) return TRUE;
        const bool wpeClass = (wcsncmp(cls, L"WPE", 3) == 0);
        if (!wpeClass && !isWallpaperEngineProcess(wpid)) return TRUE;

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
        pid = 0; wpeHwnd = nullptr; captureHwnd = nullptr;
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

class Wallpaper {
    ComPtr<IWICBitmapSource> still;
    bool fromEngine = false;
    std::unique_ptr<uint32_t[]> data;
    wchar_t path[MAX_PATH]{};
    FILETIME stamp{};
    ULONGLONG poll = 0;
    int screenW = 0, screenH = 0;

    // Cached DIB for capturing Wallpaper Engine via WorkerW PrintWindow.
    HDC capDc{};
    HBITMAP capDib{};
    HGDIOBJ capOld{};
    uint32_t* capPixels{};
    int capW = 0, capH = 0;
    uint64_t lastLiveHash = 0;
    Canvas lastLiveCv{};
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

        // Zero only the sparse probe grid instead of clearing the full monitor DIB.
        const int stepY = std::max(1, wh / 32);
        const int stepX = std::max(1, ww / 32);
        for (int y = 0; y < wh; y += stepY) {
            uint32_t* row = capPixels + size_t(y) * ww;
            for (int x = 0; x < ww; x += stepX) row[x] = 0;
        }
        if (!PrintWindow(hwnd, capDc, PW_RENDERFULLCONTENT)) return false;
        GdiFlush();

        // Reject all-zero output if PrintWindow did not capture rendered content.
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
        data.reset();
        if (ok) {
            lastLiveHash = hash;
            lastLiveCv = cv;
            uploaded = true;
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
        fromEngine = false;
        ready = false;
        poll = 0;
        screenW = screenH = 0;
        lastLiveHash = 0;
        lastLiveCv = {};
        cachedEngine = {};
        cachedMonRc = {};
        lastEngineScan = 0;
        path[0] = 0;
        stamp = {};
    }
    bool refresh(Lens& lens, ID3D11Device* dev, ID3D11DeviceContext* dc,
                 const Canvas& cv, HWND tray, bool resize) {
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
        const bool wpeActive = active || engineRunning;

        if (active) {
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

        // While Wallpaper Engine is running, fall back to its config file or
        // preview image rather than the underlying Windows wallpaper.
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
        data.reset();
        if (valid && !ready) poll = now + 15000;
        return was || ready;
    }
};

// Split-surface compositor: draws the main bar onto SIBTranslucentLayer so
// StartAllBack auto-hide works natively. The shadow and hover crest share a
// click-through surface behind Shell_TrayWnd for the entire visible interval.
// A region is local to its HWND. Keep all comparisons in screen coordinates.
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

// Only correct an observed inversion. Unrelated topmost windows (tooltips,
// previews, menus) can be interleaved with the five dock windows.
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

// Places upper immediately above anchor so it sits over Start/tray without
// jumping above TaskListThumbnailWnd, tooltips, or shell menus.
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
    int left{}, right{}, diameter{}, capL{}, capR{};
    bool show{};
    bool operator==(const LayerFrame&) const = default;
};

UINT layerOpen{}, layerUpdate{}, layerClose{};

// A single pending frame replaces older ones during re-centering. Messages
// carry no pointers. The worker owns the mailbox, the shell thread owns
// region handles, Start tracking, and the crest HWND.
class DockLayer {
    SRWLOCK lock = SRWLOCK_INIT;
    LayerFrame latest{};
    std::atomic<bool> queued{false};
    HWND attached{};  // worker only

    HWND host{}, tray{}, start{}, crest{};
    bool busy = false;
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
        // Ownership transferred to the window. Never recursively force WM_PAINT.
        RedrawWindow(host, nullptr, nullptr, RDW_INVALIDATE | RDW_NOERASE | RDW_NOCHILDREN);
        return true;
    }

    void syncLayerRgn(const LayerFrame& f) {
        const auto& s = f.segment;
        const RECT liveBox{s.x, s.y, s.x + s.w, s.y + s.h};
        HRGN live = CreateRectRgn(0, 0, 0, 0);
        if (!live || readDockRegion(host, live) < SIMPLEREGION) { drop(live); return; }
        const bool ours = applied && EqualRgn(live, applied);
        if (ours && f.left == last.left && f.right == last.right &&
            f.diameter == last.diameter && f.capL == last.capL && f.capR == last.capR &&
            s.y == last.segment.y && s.h == last.segment.h &&
            EqualRect(&originalBox, &liveBox)) {
            drop(live);
            return;
        }
        if (!ours) {
            RECT box{};
            if (GetRgnBox(live, &box) < SIMPLEREGION || box.left != s.x ||
                box.right != s.x + s.w || box.top != s.y || box.bottom != s.y + s.h) {
                drop(live);
                return;  // StartAllBack hasn't finished updating the layer yet.
            }
            drop(original);
            original = live;
            live = nullptr;
            originalBox = liveBox;
        } else if (!EqualRect(&originalBox, &liveBox)) {
            // The tray moved before the native layer caught up. Never restore
            // a saved region belonging to the previous segment.
            drop(live);
            return;
        }
        drop(live);
        const int bottom = s.y + s.h;
        HRGN clipped = CreateRoundRectRgn(f.left, s.y, f.right + 1, bottom + 1,
                                          f.diameter, f.diameter);
        if (!clipped) return;
        auto combine = [&](HRGN piece, int op) {
            if (!piece) return false;
            const bool ok = CombineRgn(clipped, clipped, piece, op) != ERROR;
            DeleteObject(piece);
            return ok;
        };
        if ((f.capL && !combine(CreateEllipticRgn(f.left, s.y - f.capL,
                f.left + s.h + f.capL + 1, bottom + 1), RGN_OR)) ||
            (f.capR && !combine(CreateEllipticRgn(f.right - s.h - f.capR, s.y - f.capR,
                f.right + 1, bottom + 1), RGN_OR)) ||
            ((f.capL || f.capR) && !combine(CreateRectRgn(f.left, s.y, f.right, bottom), RGN_AND))) {
            drop(clipped);
            return;
        }
        HRGN copy = clone(clipped);
        if (!copy) { drop(clipped); return; }
        if (!ours && original && EqualRgn(original, clipped)) {
            drop(clipped);
        } else if (!apply(clipped)) {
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
            self.positionChanged();
            wakeWorker();
        } else if (msg == WM_SETCURSOR || msg == WM_MOUSEMOVE) {
            self.checkStack();
            wakeWorker();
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
        // Preserve valid native moves and prevent crossings before a new
        // stacking order can briefly cover the raised icons or the tray.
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

    void positionChanged() {
        if (busy || !host || !tray) return;
        busy = true;
        order();
        busy = false;
        post(host);  // re-check geometry only after the native position messages finish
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
        const bool match = s.host == host && s.tray == tray &&
            traySegment(tray, box) && box.left == s.screenX && box.top == s.screenY &&
            box.right == s.screenX + s.w && box.bottom == s.screenY + s.h &&
            GetWindowRect(host, &layerRect) && GetWindowRect(tray, &trayRect) &&
            EqualRect(&layerRect, &trayRect) && ClientToScreen(host, &origin) &&
            origin.x == box.left && origin.y == box.top;
        if (match) syncLayerRgn(f);
        if (crest && match && f.show && cv.padT > 0 && !s.hidden &&
            IsWindowVisible(tray) && IsWindowVisible(host) && !isStartAllBackHidden(tray, host)) {
            RECT r{};
            if (!IsWindowVisible(crest) || !GetWindowRect(crest, &r) ||
                r.left != cv.screenX || r.top != cv.screenY ||
                r.right - r.left != cv.w || r.bottom - r.top != cv.padT) {
                SetWindowPos(crest, tray, cv.screenX, cv.screenY, cv.w, cv.padT,
                             SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
            }
        } else if (crest && IsWindowVisible(crest)) {
            ShowWindow(crest, SW_HIDE);
        }
        order();
        busy = false;
    }

    void shutdown(bool restore) {
        busy = true;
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
            // WS_EX_LAYERED + TRANSPARENT keeps even the idle shadow out of
            // input hit testing across application threads.
            self.crest = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP | WS_EX_TRANSPARENT | WS_EX_LAYERED |
                WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TOPMOST, L"STATIC", L"",
                WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
            if (!self.crest || !SetLayeredWindowAttributes(self.crest, 0, 255, LWA_ALPHA) ||
                !SetWindowSubclass(bar, watch, UINT_PTR(&self), data)) {
                self.shutdown(false);
                return 0;
            }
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
            self.positionChanged();
            wakeWorker();
        } else if (msg == WM_SETCURSOR || msg == WM_MOUSEMOVE) {
            self.checkStack();
            wakeWorker();
        }
        return result;
    }

public:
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


// One worker-side sample drives both magnification and the glass. The
// click-through raised area can retain hover, but cannot initiate it.
class HoverTracker {
    Hover last{};
    ULONGLONG lastHit = 0;
    HWND host{};
public:
    Hover sample(const Segment& s, const Options& opt, bool settling, ULONGLONG now,
                 float left, float right, float rise) {
        POINT pt{};
        if (!s.host || s.hidden || settling || !GetCursorPos(&pt)) {
            last = {};
            return last;
        }
        if (host != s.host) { host = s.host; last = {}; }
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
                // Avoid synchronous window-text requests from the render worker.
                wchar_t name[32]{};
                direct = GetClassNameW(root, name, 32) && !_wcsicmp(name, L"Button");
            }
        }
        // The popup passes input to the app behind it. Track only the raised
        // part near the last active icon, never the whole transparent window.
        const float bs = barHeightScale(s.h, dpi);
        const int reach = std::max(int(std::ceil(rise)),
            opt.maxScale > 100 ? int(std::round(opt.overflow * dpi * bs)) : 0);
        const bool raised = last.active && reach > 0 && y < 0 && y >= -reach - edge &&
                            x >= lo && x < hi && std::abs(x - last.x) <= s.h * 2;
        constexpr ULONGLONG hitGraceMs = 55;
        const bool briefMiss = last.active && now - lastHit <= hitGraceMs &&
            x >= lo - edge && x < hi + edge && y >= -edge && y < s.h + edge;
        if (direct || raised) lastHit = now;
        last = {direct || raised || briefMiss, std::clamp(x, 0, s.w - 1)};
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
    ComPtr<IDCompositionSurface> bodySurface, crestSurface;
    Lens lens;
    SmartScreenCapture smartCap;
    LiveDuplicator liveDupl;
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

    enum class ActiveSource { None, SmartCap, Wallpaper, Realtime };
    ActiveSource activeSource = ActiveSource::None;
    ULONGLONG fullyHiddenSince = 0;
    ULONGLONG lastOcclCheck = 0;
    bool cachedWindowBehind = false;

    Spring spL{}, spR{}, spBulge{}, spBulgeX{};
    float lightX = 0.f, strength = 0.f, ovalAspectCur = 1.55f;
    ULONGLONG lastTick = 0;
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

    void syncLayerRgn(const Segment& s, const Options& opt, float exL, float exR,
                      float bgH, float mergeL, float mergeR) {
        if (!s.host || !owned(s.host)) return;
        const int iL = std::max(0, int(std::round(exL)));
        const int iR = std::max(0, int(std::round(exR)));
        const int iCapL = (bgH > 0.5f && mergeL > 0.05f) ? std::max(0, int(std::round(bgH * mergeL))) : 0;
        const int iCapR = (bgH > 0.5f && mergeR > 0.05f) ? std::max(0, int(std::round(bgH * mergeR))) : 0;
        const int wantL = std::max(0, s.x - iL);
        const int wantR = std::min(s.barWidth, s.x + s.w + iR);
        const float dpi = std::clamp(s.dpi / 96.f, 1.f, 5.f);
        const int cornerDiam = std::min(int(std::round(opt.radius * dpi * 2.f)), s.h);

        pending = {s, {}, wantL, wantR, cornerDiam, iCapL, iCapR, false};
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
        return crestTarget->SetRoot(crestVisual.Get());
    }

    HRESULT copySlice(IDCompositionSurface* dst, int srcY, int w, int h) {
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
                D3D11_BOX box{0, UINT(srcY), 0, UINT(w), UINT(srcY + h), 1};
                context->CopySubresourceRegion(texture.Get(), 0, origin.x, origin.y, 0,
                                               lens.result(), 0, &box);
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
            next.show = crestVisible;
            next.canvas = canvas;
        }
        if (next == lastSubmitted) return;
        lastSubmitted = next;
        layer.submit(next);
    }
    ~Glass() { clear(); }
    void clear() {
        hideCrest();
        setCaptureExclusion(false);
        if (bodyTarget) bodyTarget->SetRoot(nullptr);
        if (crestTarget) crestTarget->SetRoot(nullptr);
        if (compositor) compositor->Commit();
        bodySurface.Reset(); crestSurface.Reset();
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
        activeSource = ActiveSource::None;
        fullyHiddenSince = 0;
        lastOcclCheck = 0;
        cachedWindowBehind = false;
        renderedValid = false;
        strength = 0.f; ovalAspectCur = 1.55f; lastAspect = 1.55f; lastTick = 0;
    }

    HRESULT frame(const Segment& s, const Options& opt, const DockMotion& dm,
                  Hover hover, bool revealSettling, DWORD& delay) {
        // Debounce transient StartAllBack region updates before tearing down DComp.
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
        if (cv.w < 16 || cv.h < 16) { hideCrest(); delay = 1500; return S_FALSE; }
        if (!bodyTarget) CHECK_HR(bind(s.host));

        const bool segGeomChanged = (s.x != current.x || s.y != current.y || s.w != current.w ||
                                     s.h != current.h || s.dpi != current.dpi ||
                                     s.screenX != current.screenX || s.screenY != current.screenY);
        const bool optChanged = opt != last;
        const bool modeChanged = opt.backdrop != last.backdrop;
        const bool resize = cv.w != canvas.w || cv.h != canvas.h || cv.padT != canvas.padT ||
                            s.h != current.h || !bodySurface;

        if (resize) {
            CHECK_HR(lens.resize(gpu.Get(), cv.w, cv.h));
            CHECK_HR(compositor->CreateSurface(cv.w, s.h, DXGI_FORMAT_B8G8R8A8_UNORM,
                     DXGI_ALPHA_MODE_PREMULTIPLIED, bodySurface.ReleaseAndGetAddressOf()));
            CHECK_HR(bodyVisual->SetContent(bodySurface.Get()));
            if (cv.padT > 0) {
                CHECK_HR(compositor->CreateSurface(cv.w, cv.padT, DXGI_FORMAT_B8G8R8A8_UNORM,
                         DXGI_ALPHA_MODE_PREMULTIPLIED, crestSurface.ReleaseAndGetAddressOf()));
                CHECK_HR(crestVisual->SetContent(crestSurface.Get()));
            } else {
                crestSurface.Reset();
            }
            realtimeFrameReady = false;
        }
        if (segGeomChanged || resize || cv != canvas) {
            CHECK_HR(bodyVisual->SetOffsetX(float(cv.hostX)));
            CHECK_HR(bodyVisual->SetOffsetY(float(cv.hostY)));
        }

        if (opt.backdrop == BackdropMode::Realtime) {
            current.tray = s.tray;
            current.host = s.host;
            setCaptureExclusion(true);
        } else {
            if (excludeCaptureApplied) setCaptureExclusion(false);
            if (liveDupl.active) { liveDupl.reset(); realtimeFrameReady = false; }
        }

        // Hidden state (Auto-hide or Dynamic shyness): wait 400 ms after all bar
        // windows are gone so DWM fade-out finishes before capturing the backdrop.
        if (s.hidden) {
            hideCrest();
            syncLayerRgn(s, opt, 0.f, 0.f, 0.f, 0.f, 0.f);
            spL.reset(); spR.reset(); spBulge.reset();
            strength = 0.f; lastTick = 0;

            const ULONGLONG nowH = GetTickCount64();
            bool freshBackdrop = false;
            float avgLum = (activeSource == ActiveSource::SmartCap && smartCap.hasLiveFrame)
                         ? smartCap.avgLum : wallpaper.avgLum;
            if (opt.backdrop == BackdropMode::Smart) {
                const bool fullyGone = isFullyHiddenForCapture(s.tray, s.host, crestWnd, crestVisible);
                if (!fullyGone) {
                    fullyHiddenSince = 0;
                    delay = 40;
                } else {
                    if (fullyHiddenSince == 0) fullyHiddenSince = nowH;
                    const ULONGLONG hiddenFor = nowH - fullyHiddenSince;
                    if (hiddenFor < 400) {
                        delay = 40;
                    } else {
                        POINT cp{};
                        const int screenH = GetSystemMetrics(SM_CYSCREEN);
                        const bool nearBottom = GetCursorPos(&cp) && cp.y >= screenH - 140;
                        const DWORD capInterval = nearBottom ? 150 : 2000;
                        freshBackdrop = smartCap.captureIfDue(lens, gpu.Get(), context.Get(), cv, s.tray,
                                                              segGeomChanged || resize || modeChanged || !smartCap.hasUploadedCanvas(cv),
                                                              capInterval);
                        if (freshBackdrop) {
                            activeSource = ActiveSource::SmartCap;
                            avgLum = smartCap.avgLum;
                        }
                        delay = nearBottom ? 80 : 800;
                    }
                }
            } else {
                fullyHiddenSince = 0;
                delay = 1000;
            }

            if (freshBackdrop || segGeomChanged || resize || optChanged || !renderedValid) {
                bool darkTint = (opt.toneMode == GlassToneMode::Dark) ? true
                              : (opt.toneMode == GlassToneMode::Light) ? false
                              : (avgLum <= 142.f);
                MorphParams restMp{};
                const bool srcReady = (activeSource == ActiveSource::SmartCap && smartCap.hasLiveFrame) || wallpaper.ready;
                lens.render(context.Get(), cv, s, opt, restMp, float(cv.padL) + float(s.w) * 0.5f,
                            0.f, darkTint, srcReady);
                CHECK_HR(copySlice(bodySurface.Get(), cv.padT, cv.w, s.h));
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

        // Visible taskbar state
        fullyHiddenSince = 0;
        const ULONGLONG now = GetTickCount64();

        const bool overBar = hover.active;
        const bool engaged = !revealSettling && (overBar || dm.weight > 0.01f);

        bool freshBackdrop = false;
        bool sourceReady = false;
        float avgLum = 64.f;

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
            const bool canCap = smartCap.canServe(cv);
            if (canCap) {
                const DWORD occlInterval = engaged ? 180 : 600;
                if (current.hidden || segGeomChanged || modeChanged || !lastOcclCheck ||
                    (now - lastOcclCheck) >= occlInterval) {
                    cachedWindowBehind = hasWindowBehindDock(s, crestWnd);
                    lastOcclCheck = now;
                }
            } else {
                cachedWindowBehind = false;
            }
            if (canCap && cachedWindowBehind) {
                const bool needCap = resize || modeChanged ||
                                     activeSource != ActiveSource::SmartCap || !smartCap.hasUploadedCanvas(cv);
                freshBackdrop = smartCap.uploadCanvas(lens, gpu.Get(), context.Get(), cv, needCap);
                activeSource = ActiveSource::SmartCap;
                sourceReady = true;
                avgLum = smartCap.avgLum;
            } else {
                const bool needWp = resize || segGeomChanged || modeChanged ||
                                    activeSource != ActiveSource::Wallpaper || !wallpaper.ready;
                if (needWp || (!engaged && spBulge.x <= 0.05f)) {
                    if (wallpaper.refresh(lens, gpu.Get(), context.Get(), cv, s.tray, needWp)) {
                        freshBackdrop = true;
                    }
                    if (wallpaper.ready) activeSource = ActiveSource::Wallpaper;
                }
                sourceReady = wallpaper.ready;
                avgLum = wallpaper.avgLum;
            }
        } else {
            const bool needWp = resize || segGeomChanged || modeChanged ||
                                activeSource != ActiveSource::Wallpaper || !wallpaper.ready;
            if (needWp || (!engaged && spBulge.x <= 0.05f)) {
                if (wallpaper.refresh(lens, gpu.Get(), context.Get(), cv, s.tray, needWp)) {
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
        const float dtSec = lastTick ? float(std::clamp<ULONGLONG>(now - lastTick, 1, 33)) * 0.001f : 0.016f;
        lastTick = now;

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

        // Horizontal stretch and top bulge targets (scaled proportionally to bar height)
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
            // Add extra end padding near the outer icons so the merged cap clears them.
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

        // Release in place. The highlight trails the pointer and must not
        // pull the shrinking oval back toward the previous icon.
        float tgtOvalX = overBar ? aimCanvasX : spBulgeX.x;
        if (dm.hasSlotCenter) {
            tgtOvalX = float(cv.padL) + dm.slotCenterSegX;
        } else if (overBar) {
            const float startW = (dm.startWidthPx > 0.f) ? dm.startWidthPx : std::min(dm.pitchPx, float(s.h) * 1.25f);
            if (aimSegX < startW) tgtOvalX = float(cv.padL) + startW * 0.5f;
        }

        // Slightly underdamped on hover, faster return on leave.
        const float speedMul = std::clamp(opt.speed / 22.f, 0.4f, 2.4f);
        const float baseK = 260.f * speedMul * speedMul;
        const float kStiff = engaged ? baseK : (baseK * 2.35f);
        const float zeta = engaged ? std::lerp(0.95f, 0.48f, opt.elasticity * 0.01f) : 0.92f;
        const float damping = 2.f * zeta * std::sqrt(kStiff);
        const float kX = baseK * 8.0f;
        const float dX = 2.f * 0.94f * std::sqrt(kX);

        if (spBulge.x <= 0.05f && tgtBulge > 0.05f) spBulgeX.reset(tgtOvalX);

        bool moving = false;
        moving |= spL.step(tgtL, dtSec, kStiff, damping);
        moving |= spR.step(tgtR, dtSec, kStiff, damping);
        moving |= spBulge.step(tgtBulge, dtSec, kStiff * 1.45f, damping * 1.04f);
        moving |= spBulgeX.step(tgtOvalX, dtSec, kX, dX);
        if (engaged && tgtBulge > 0.5f) {
            const float maxLag = std::max(10.f * dpi * bs, dm.pitchPx * 0.22f);
            if (std::abs(spBulgeX.x - tgtOvalX) > maxLag) {
                spBulgeX.x = tgtOvalX + std::copysign(maxLag, spBulgeX.x - tgtOvalX);
                spBulgeX.v *= 0.5f;
                moving = true;
            }
        }

        const float targetAspect = std::lerp(1.55f, 1.95f, engaged ? dm.bridge : 0.f);
        ovalAspectCur += (targetAspect - ovalAspectCur) * std::clamp(dtSec * 24.f, 0.16f, 0.85f);
        if (std::abs(targetAspect - ovalAspectCur) < 0.004f) ovalAspectCur = targetAspect;
        else moving = true;

        const float exL = std::clamp(spL.x, 0.f, float(cv.padL));
        const float exR = std::clamp(spR.x, 0.f, float(cv.padR));
        const float bgH = std::clamp(spBulge.x, 0.f, std::max(0.f, float(cv.padT) - 2.f));
        // liquidSdf still paints a soft shadow above the flat pill at zero
        // rise. Keep that slice through rest and reuse it on unchanged frames.
        const bool needCrest = cv.padT > 0 && crestSurface;

        // Mirror the shader's end-cap merge weights for SIBTranslucentLayer's window region.
        auto smoothstep01 = [](float e0, float e1, float v) {
            float t = std::clamp((v - e0) / std::max(0.001f, e1 - e0), 0.f, 1.f);
            return t * t * (3.f - 2.f * t);
        };
        const float leftEdge = float(cv.padL) - exL;
        const float rightEdge = float(cv.padL + s.w) + exR;
        const float rEnd = 0.5f * (float(s.h) + bgH);
        const float mergeZone = std::max(48.f * dpi * bs, rEnd * 1.35f);
        const float mergeL = 1.f - smoothstep01(0.f, mergeZone, std::max(0.f, spBulgeX.x - (leftEdge + rEnd)));
        const float mergeR = 1.f - smoothstep01(0.f, mergeZone, std::max(0.f, (rightEdge - rEnd) - spBulgeX.x));

        const bool stateChanged = !renderedValid ||
            std::abs(exL - lastExL) > 0.02f || std::abs(exR - lastExR) > 0.02f ||
            std::abs(bgH - lastBgH) > 0.02f || std::abs(spBulgeX.x - lastBgX) > 0.05f ||
            std::abs(lightX - lastLightX) > 0.05f || std::abs(strength - lastStrength) > 0.002f ||
            std::abs(ovalAspectCur - lastAspect) > 0.005f ||
            darkTint != lastDark || sourceReady != lastSrcReady;

        const bool lightMoving = (wantGlow != strength) || (std::abs(aimCanvasX - lightX) > 0.4f);
        const bool anyMotion = moving || lightMoving || dm.clickWave > 0.001f || stateChanged;
        const bool realtimeActive = (opt.backdrop == BackdropMode::Realtime && liveDupl.active);
        if (anyMotion) {
            delay = 7;
        } else if (realtimeActive) {
            delay = (liveDupl.idleTimeouts < 20) ? 7 : ((liveDupl.idleTimeouts < 60) ? 33 : 120);
        } else if (engaged || revealSettling) {
            delay = 16;
        } else {
            delay = 750;
        }

        // Keep the layer region synced while hovering still (StartAllBack resets it on repaint).
        syncLayerRgn(s, opt, exL, exR, bgH, mergeL, mergeR);

        if (!segGeomChanged && !optChanged && !resize && !anyMotion && !freshBackdrop && !current.hidden) {
            if (!needCrest) hideCrest();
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

        // Split upload: bottom s.h rows to SIBTranslucentLayer, top padT rows to crestWnd.
        CHECK_HR(copySlice(bodySurface.Get(), cv.padT, cv.w, s.h));
        if (needCrest) {
            CHECK_HR(copySlice(crestSurface.Get(), 0, cv.w, cv.padT));
            crestVisible = true;
        } else {
            hideCrest();
        }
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
        // Sample the 4 inner corners of the button slot to measure StartAllBack's
        // highlight plate without colliding with wide icons (scaled for S/M/L/XL/XXL).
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

        // Clear the slot body before drawing custom highlight and icon.
        for (int y = 0; y < rows; ++y) {
            uint32_t* row = base + size_t(y) * w;
            for (int x = l; x < r; ++x) row[x] = 0;
        }
    }

    // Pass 1: draw custom active/hover highlight behind the icon, clipped to the dock capsule.
    if (customActive && m.activeStyle != ActiveStyle::None && m.activeStrength > 0.01f) {
        const float dockLeft = -float(m.startOffset);
        const float dockRight = float(m.segWidth > m.startOffset ? (m.segWidth - m.startOffset) : w);
        const float dockCx = 0.5f * (dockLeft + dockRight);
        const float dockCy = 0.5f * float(h);
        const float dockHx = 0.5f * (dockRight - dockLeft);
        const float dockHy = 0.5f * float(h);
        const float dockR = std::min(m.dockRadius, std::min(dockHx, dockHy));
        const float bs = barHeightScale(h, m.dpi);

        for (int k = 0; k < n; ++k) {
            const auto& ic = icons[k];
            if (ic.b <= ic.a || !ic.hasPlate) continue;

            // Pick glow RGB from icon pixels, white glass, or Windows accent.
            float gR = 238.f, gG = 244.f, gB = 255.f;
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
                for (int y = ic.t; y < ic.bt; y += 2) {
                    const uint32_t* row = in + size_t(y) * stride;
                    for (int x = ic.a; x < ic.b; x += 2) {
                        uint32_t px = row[x];
                        unsigned a = px >> 24;
                        if (a < 180) continue;
                        float invA = 255.f / float(a);
                        float b = std::min(255.f, float(px & 255u) * invA);
                        float g = std::min(255.f, float((px >> 8) & 255u) * invA);
                        float r = std::min(255.f, float((px >> 16) & 255u) * invA);
                        float mx = std::max({r, g, b});
                        float mn = std::min({r, g, b});
                        float sat = mx - mn;
                        satSum += sat;
                        ++satN;
                        if (sat > 24.f && mx > 45.f) {
                            double wt = double(sat) * double(sat) * (0.35 + 0.65 * double(mx) / 255.0);
                            sumR += r * wt; sumG += g * wt; sumB += b * wt; sumW += wt;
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

            const float cx = float(k) * float(m.pitch) + 0.5f * float(bw) + ic.p.shift;
            const float cy = 0.5f * float(ic.t + ic.bt) - ic.p.lift * 0.55f;

            if (m.activeStyle == ActiveStyle::Glow) {
                const float rx = float(bw) * (0.50f + 0.14f * (ic.p.scale - 1.f));
                const float ry = float(rows) * (0.48f + 0.10f * (ic.p.scale - 1.f));
                const int gx0 = std::max(0, int(std::floor(cx - rx)) - 1);
                const int gx1 = std::min(w, int(std::ceil(cx + rx)) + 1);
                const float str = m.activeStrength;

                for (int y = 0; y < rows; ++y) {
                    const float py = float(y) + 0.5f;
                    const float ny = (py - cy) / std::max(1.f, ry);
                    const float ny2 = ny * ny;
                    if (ny2 >= 1.f) continue;
                    const float dyBot = (py - float(rows - 3)) / std::max(4.f, float(rows) * 0.28f);
                    uint32_t* dstRow = base + size_t(y) * w;

                    for (int x = gx0; x < gx1; ++x) {
                        const float px = float(x) + 0.5f;
                        const float nx = (px - cx) / std::max(1.f, rx);
                        const float d2 = nx * nx + ny2;
                        if (d2 >= 1.f) continue;

                        const float sdDock = sdRoundBoxCpu(px - dockCx, py - dockCy, dockHx, dockHy, dockR);
                        const float dockClip = std::clamp(0.5f - sdDock, 0.f, 1.f);
                        if (dockClip <= 0.002f) continue;

                        const float edge = 1.f - d2;
                        const float falloff = edge * edge;
                        const float aura = std::exp(-2.6f * d2) * falloff;
                        const float core = std::exp(-7.2f * d2) * falloff;
                        const float dxBot = (px - cx) / std::max(4.f, rx * 0.72f);
                        const float bottomBloom = std::exp(-(dxBot * dxBot + dyBot * dyBot) * 1.45f) * edge;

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
                const float str = m.activeStrength;

                for (int y = 0; y < rows; ++y) {
                    const float py = float(y) + 0.5f;
                    uint32_t* dstRow = base + size_t(y) * w;
                    for (int x = px0; x < px1; ++x) {
                        const float px = float(x) + 0.5f;
                        const float sdPill = sdRoundBoxCpu(px - cx, py - pyCenter, hx, hy, pr);
                        const float cov = std::clamp(0.5f - sdPill, 0.f, 1.f);
                        if (cov <= 0.002f) continue;

                        const float sdDock = sdRoundBoxCpu(px - dockCx, py - dockCy, dockHx, dockHy, dockR);
                        const float dockClip = std::clamp(0.5f - sdDock, 0.f, 1.f);
                        if (dockClip <= 0.002f) continue;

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
    }

    // Pass 2: composite cleanly de-plated icons (1:1 when idle, bilinear when scaled/shifted).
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

SRWLOCK motionLock = SRWLOCK_INIT;
Motion published;
std::atomic<int> clickX{-1};
std::atomic<bool> stripExcludeCapture{false};
UINT cleanupMessage{}, metricsMessage{};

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

// Queries actual button pitch and bounds on MSTaskListWClass's UI thread so
// every StartAllBack icon size (XS-XXL) and margin setting maps cleanly even
// when the Start button width differs from the taskbar button width.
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
                    // Collapse any duplicate accessible entries at the same horizontal slot.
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

    // Fallback when accessibility returns no children (matches Start == button pitch).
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
    HWND popup{};
    uint32_t* pixels{};
    int width{}, height{};
    RECT paintedBounds{};
    bool painting = false;
    bool exclApplied = false;
    void hide() { if (popup && IsWindowVisible(popup)) ShowWindow(popup, SW_HIDE); }
    void reset() {
        g_stripPopup.store(nullptr, std::memory_order_relaxed);
        if (popup) { DestroyWindow(popup); popup = nullptr; }
        if (dc && old) SelectObject(dc, old);
        if (dib) DeleteObject(dib);
        if (dc) DeleteDC(dc);
        old = nullptr; dc = nullptr; dib = nullptr; pixels = nullptr;
        width = height = 0; exclApplied = false; paintedBounds = {};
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
        showAboveTray(GetAncestor(task, GA_ROOT));
        return true;
    }
} strip;

// Position changes can arrive inside WM_PRINTCLIENT or BeginPaint. A sample
// taken before that transition must never be published for the new layout.
uint64_t layoutGeneration = 0;  // protected by motionLock

void retireMotion() {
    AcquireSRWLockExclusive(&motionLock);
    ++layoutGeneration;
    published = {};
    ReleaseSRWLockExclusive(&motionLock);
    clickX.store(-1);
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
    // Also reject a uniform opaque clear or RGB garbage with zero alpha.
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
    if (!currentLayout(hwnd, m, generation) || !GetUpdateRect(hwnd, nullptr, FALSE) ||
        !strip.ensure(m.width, m.height + m.over)) return false;
    const int capW = m.offsetX + m.width;
    RECT rc{0, 0, capW, m.height};
    if (FAILED(BufferedPaintInit())) return false;
    HDC dc = GetDC(hwnd), srcDc = nullptr;
    BP_PAINTPARAMS pp{sizeof(pp), BPPF_ERASE, nullptr, nullptr};
    auto buf = dc ? BeginBufferedPaint(dc, &rc, BPBF_TOPDOWNDIB, &pp, &srcDc) : nullptr;
    RGBQUAD* src = nullptr;
    int stride = 0;
    bool done = false;
    if (buf && srcDc && SUCCEEDED(GetBufferedPaintBits(buf, &src, &stride)) &&
        src && stride >= capW && stride <= 32768) {
        // WM_PRINTCLIENT's return value is not an indication of painted pixels.
        // Clear reused DIB rows, then require real icon bounds in the alpha data.
        GdiFlush();
        for (int y = 0; y < m.height; ++y)
            memset(src + size_t(y) * stride, 0, size_t(capW) * sizeof(*src));
        DefSubclassProc(hwnd, WM_PRINTCLIENT, reinterpret_cast<WPARAM>(srcDc), PRF_CLIENT);
        GdiFlush();
        const auto* pixels = reinterpret_cast<const uint32_t*>(src) + m.offsetX;
        if (hasIconPixels(pixels, stride, m) && composeIcons(pixels, stride, strip.pixels, m) &&
            currentLayout(hwnd, m, generation) && strip.update(hwnd, m) &&
            currentLayout(hwnd, m, generation)) {
            PAINTSTRUCT ps{};
            if (HDC screen = BeginPaint(hwnd, &ps)) {
                // BeginPaint can dispatch WM_ERASEBKGND and re-enter layout.
                RECT bounds{};
                if (currentLayout(hwnd, m, generation, &bounds)) {
                    if (m.offsetX > 0) BitBlt(screen, 0, 0, m.offsetX, m.height, srcDc, 0, 0, SRCCOPY);
                    done = BitBlt(screen, m.offsetX, 0, m.width, m.height, strip.dc, 0, m.over, SRCCOPY) != FALSE;
                }
                if (done) strip.paintedBounds = bounds;
                EndPaint(hwnd, &ps);
                if (!done) InvalidateRect(hwnd, nullptr, FALSE);
            }
        }
    }
    if (buf) EndBufferedPaint(buf, FALSE);
    if (dc) ReleaseDC(hwnd, dc);
    BufferedPaintUnInit();
    return done;
}

LRESULT CALLBACK listProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (msg == cleanupMessage || msg == WM_NCDESTROY) {
        retireMotion();
        if (msg == cleanupMessage) return 0;
    }
    if (msg == metricsMessage && lp) {
        return queryListMetrics(hwnd, *reinterpret_cast<ListMetrics*>(lp)) ? 1 : 0;
    }
    if (msg == WM_SIZE || msg == WM_WINDOWPOSCHANGED) {
        // A stack-only move can send a nested WM_SIZE. Only keep a frame
        // if the list AND live tray still match its last completed paint.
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
        retireMotion();
        auto result = DefSubclassProc(hwnd, msg, wp, lp);
        InvalidateRect(hwnd, nullptr, FALSE);
        if (layoutChanged) SetEvent(layoutChanged);
        return result;
    }
    if (msg == WM_LBUTTONDOWN) {
        clickX.store(int(short(LOWORD(lp))));
        wakeWorker();
    }
    if (msg == WM_MOUSEMOVE || msg == WM_SETCURSOR) wakeWorker();
    if ((msg == WM_SHOWWINDOW && !wp) || msg == WM_CANCELMODE) strip.hide();
    if (msg == WM_SHOWWINDOW) wakeWorker();
    // Leaving the native rectangle can mean entering the raised icon. Let
    // the worker ease out and the last nonempty overflow frame retire itself.
    if (msg == WM_MOUSELEAVE && layoutChanged) SetEvent(layoutChanged);
    if (msg == WM_PAINT && !wp && !strip.painting) {
        if (!GetUpdateRect(hwnd, nullptr, FALSE)) return DefSubclassProc(hwnd, msg, wp, lp);
        AcquireSRWLockShared(&motionLock);
        auto m = published;
        auto generation = layoutGeneration;
        ReleaseSRWLockShared(&motionLock);
        if ((m.weight > 0 || (m.width > 0 && m.activeStyle != ActiveStyle::Native)) &&
            !GetPropW(hwnd, L"SabMacDockAnim")) {
            strip.painting = true;
            bool ok = paintList(hwnd, m, generation);
            strip.painting = false;
            AcquireSRWLockShared(&motionLock);
            const bool retired = generation != layoutGeneration;
            ReleaseSRWLockShared(&motionLock);
            if (retired) strip.reset();
            if (ok) return 0;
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
    ULONGLONG nextTry = 0, clickedAt = 0, previous = 0, accentPoll = 0;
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
    }
public:
    ~TaskList() { detach(); }
    DockMotion sync(const Segment& s, const Options& o, Hover hover,
                    bool revealSettling, DWORD& delay) {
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
            publish({});
            amount = 0; clicked = -1;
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
        RECT box{};
        if (!traySegment(tray, box) || box.left != s.screenX || box.top != s.screenY ||
            box.right - box.left != s.w || box.bottom - box.top != s.h) {
            publish({});
            return {};
        }
        if (GetPropW(list, L"SabMacDockAnim")) {
            publish({}); amount = 0; return {};
        }
        if (!cachedMetrics.valid || metricsGeneration != sampledGeneration ||
            !EqualRect(&metricsSeg, &box) || metricsOrigin.x != first.x || metricsOrigin.y != first.y) {
            ListMetrics lm{};
            if (SendMessageW(list, metricsMessage, 0, reinterpret_cast<LPARAM>(&lm)) && lm.valid) {
                cachedMetrics = lm;
                metricsGeneration = sampledGeneration;
                metricsSeg = box;
                metricsOrigin = first;
            } else {
                cachedMetrics = {};
                publish({}); amount = 0; return {};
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

        // Wait for StartAllBack's slide-in animation to finish before raising
        // the overflow popup so magnified icons never detach above a rising bar.
        const int pointerX = hover.x - startOffset;
        const bool on = wantAnim && !revealSettling && hover.active &&
                        pointerX >= 0 && pointerX < width;
        int pressed = clickX.exchange(-1);
        const int clickRel = pressed - offsetX;
        if (wantAnim && !revealSettling && pressed >= 0 && clickRel >= 0 && clickRel < width && o.bounce) {
            clicked = clickRel / pitch;
            clickedAt = now;
        }
        const float dt = float(std::clamp<ULONGLONG>(now - previous, 1, 32)) / 16.67f;
        previous = now;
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
        if (amount != dest || x != aim || clicked >= 0) delay = std::min<DWORD>(delay, 7);
        else delay = std::min<DWORD>(delay, (on || revealSettling) ? 16 : 750);

        // Preserve the overflow allowance through the last eased frame.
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
            // Follow the icon wave's own x while over the task buttons so fast
            // swipes keep the glass dome locked to the rising icons.
            const float waveSegX = on ? (float(startOffset) + x)
                                      : std::lerp(float(hover.x) + 0.5f, float(startOffset) + x, amount * 0.45f);
            const float moveBlend = on ? std::clamp((std::abs(aim - x) - 4.f) / 18.f, 0.f, 1.f) : 0.f;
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

    AcquireSRWLockExclusive(&lock);
    config = o;
    ReleaseSRWLockExclusive(&lock);
}

DWORD WINAPI run(void*) {
    // Separate-process folder Explorer instances never own Shell_TrayWnd.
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
        DWORD delay = 0;
        HRESULT previous = S_FALSE;
        bool wasHidden = false;
        int lastScreenY = 0;
        ULONGLONG revealUntil = 0;
        int missingFrames = 0;
        int failStreak = 0;
        for (;;) {
            const bool longWait = delay >= 100;
            if (longWait) workerSleeping.store(true, std::memory_order_release);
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

            AcquireSRWLockShared(&lock);
            Options options = config;
            ReleaseSRWLockShared(&lock);
            auto s = locate(region);
            const ULONGLONG loopNow = GetTickCount64();
            // A region can be unavailable briefly between two native layout
            // writes. Retry without starting the full reveal lock or sending
            // an empty animation frame. Real hides still clear immediately.
            if (!s.host && !wasHidden && lastScreenY && missingFrames < 3) {
                ++missingFrames;
                delay = 7;
                continue;
            }
            missingFrames = 0;
            if (!s.host || s.hidden) {
                wasHidden = true;
                revealUntil = 0;
            } else {
                if (wasHidden || (lastScreenY && s.screenY != lastScreenY)) {
                    revealUntil = loopNow + 190;
                    wasHidden = false;
                }
                lastScreenY = s.screenY;
            }
            const bool revealSettling = (revealUntil != 0 && loopNow < revealUntil);

            DWORD nextDelay = 1500;
            const auto hover = glass.sampleHover(s, options, revealSettling, loopNow);
            auto dm = tasks.sync(s, options, hover, revealSettling, nextDelay);
            DWORD glassDelay = 1500;
            auto hr = glass.frame(s, options, dm, hover, revealSettling, glassDelay);
            if (FAILED(hr)) {
                if (hr != previous) Wh_Log(L"Glass failed: %08X", unsigned(hr));
                glass.clear();
                const int shift = std::min(failStreak, 5);
                delay = std::min<DWORD>(30000, 1000u << shift);
                ++failStreak;
            } else {
                failStreak = 0;
                if (hr == S_OK && previous != S_OK) {
                    Wh_Log(L"Active on %dx%d segment", s.w, s.h);
                }
                glass.submitLayer(s);
                delay = std::min(nextDelay, glassDelay);
            }
            if (hr != S_FALSE || !s.host) previous = hr;
        }
        DeleteObject(region);
    } else { Wh_Log(L"Could not create region"); }
    RoUninitialize();
    return 0;
}
} // namespace

BOOL Wh_ModInit() {
    cleanupMessage = RegisterWindowMessageW(L"SABLiquidGlass.ClearMotion");
    metricsMessage = RegisterWindowMessageW(L"SABLiquidGlass.ListMetrics");
    layerOpen = RegisterWindowMessageW(L"SABLiquidGlass.LayerOpen");
    layerUpdate = RegisterWindowMessageW(L"SABLiquidGlass.LayerUpdate");
    layerClose = RegisterWindowMessageW(L"SABLiquidGlass.LayerClose");
    if (!cleanupMessage || !metricsMessage || !layerOpen || !layerUpdate || !layerClose) return FALSE;
    load();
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

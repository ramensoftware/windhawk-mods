// ==WindhawkMod==
// @id              mac-volume-brightness-pill
// @name            Mac Volume & Brightness Pill
// @description     Interactive macOS-style glass pill for Volume and Brightness at the top of the screen that live-tracks visible top island pills, ignores collapsed/hidden pill areas, and suppresses stock Windows sliders.
// @version         2.7.0
// @author          aloodevs28
// @github          https://github.com/aloodevs28
// @include         explorer.exe
// @compilerOptions -lgdiplus -ldwmapi -lole32 -luuid -lgdi32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Mac Volume & Brightness Pill

An ultra-lightweight, interactive macOS-style glass pill OSD for Windows 11 **Volume** and **Brightness** that sits at the top-center of your primary display, suppresses the default Windows flyout sliders, and dynamically tracks live top island pills.

![Mac Volume & Brightness Pill](https://raw.githubusercontent.com/aloodevs28/windhawk-macpill-assets/main/demo.gif)

---

## Key Features

- **6 Optical Glass & Material Presets:**
  - **Liquid Glass:** Clear refractive lens that samples the live backdrop behind the pill with an upper specular dome, lower light bounce, and dual-rim bevels.
  - **Smoked Glass:** Deep obsidian charcoal pill with a dark outer border and crisp inner highlight.
  - **Acrylic:** Windows Fluent frosted slate with subtle micro-grain frost texture.
  - **Mica:** Windows 11 wallpaper-tinted soft matte surface with a low-contrast ambient rim.
  - **Window Glass:** Icy Aero crystal glass with a classic upper reflection band and cyan-tinted double border.
  - **Frosted Light:** Bright milky light-mode glass with dark vector icons and text.
- **Interactive Mouse Controls (Focus-Safe):**
  - **Click or Drag** anywhere along the track to set Volume or Brightness smoothly in real time without stealing focus from active games or apps.
  - **Mouse Wheel Scroll** over the pill for fine `4%` step adjustments.
  - **Click the Speaker Icon** to toggle Mute on and off.
- **Live Top-Island Tracking:**
  - Automatically shifts below a visible top island pill when expanded or revealed, and returns to your exact **Distance from Top Edge (px)** when the top pill is collapsed, hidden, or covered by an open window.
  - Supports negative pixel offsets for both **Distance from Top Edge (px)** and **Gap Below Top Pill (px)** to fine-tune tight layouts.
- **Full Hardware Key Response (`0%` and `100%`):**
  - Detects Volume and Brightness key presses even when the level is already maxed out at `100%` or floored at `0%`.
- **Native Windows 11 Flyout Suppression:**
  - Hides the stock Windows 11 Volume and Brightness sliders (`XamlExplorerHostIslandWindow`) across standard and high-DPI displays.

---

## Settings Overview

- **Pill Look & Glass Material:** Switch live between *Liquid Glass*, *Smoked Glass*, *Acrylic*, *Mica*, *Window Glass*, and *Frosted Light*.
- **Bar Accent Color:** Choose *macOS White*, *Lava Orange*, *Ice Cyan*, *Mint Green*, or any custom hex color (`#RRGGBB`).
- **Distance from Top Edge (px):** Exact vertical position (`-200` to `400 px`) when no top pill is showing or when Live-Track is turned off.
- **Gap Below Top Pill when Visible (px):** Spacing (`-200` to `200 px`) below the bottom edge of an active top island pill.
- **Live-Track Top Island Pill / Track Desktop Clock Pill:** Control whether the OSD shifts below active top pills and whether it reacts to desktop-level clock pills when all apps are minimized.

---

## Issues Resolved During Development

- **Logon Stability & Startup Reliability:** Uses native Win32 threads (`CreateThread`) and kernel `SRWLOCK`s inside `explorer.exe` hooks, defers COM/GDI+ initialization until shell startup settles, validates `GdiplusStartup()`, and filters out the initial logon `PBT_POWERSETTINGCHANGE` broadcast so Windows startup completes cleanly.
- **Boundary Key Triggers at `0%` and `100%`:** Combines `SHELLHOOK` (`HSHELL_APPCOMMAND`), raw HID Consumer Control (`0x006F` / `0x0070`) input detection, and native OSD uncloak interception so pressing Volume Up or Brightness Up at `100%` (or Down at `0%`) still displays the pill.
- **Collapsed & Occluded Top-Pill Detection:** Combines rendered pixel-row probing, `WS_EX_TRANSPARENT` state checks, Z-order occlusion walking, and negative offset support so collapsed thin top lines and occluded desktop clock pills do not push the OSD downward.
- **Single-Line `Mute` Label & High-DPI Native OSD Hiding:** Uses `GenericTypographic` with `StringFormatFlagsNoWrap` so `Mute` stays on a single line, and scales native `XamlExplorerHostIslandWindow` bounds checks by system DPI.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- lookStyle: liquid
  $name: Pill Look & Glass Material
  $options:
  - liquid: Liquid Glass (Clear Refractive Lens)
  - smoked: Smoked Glass (Deep Dark Obsidian)
  - acrylic: Acrylic (Textured Frosted Slate)
  - mica: Mica (Windows 11 Adaptive Matte)
  - window: Window Glass (Icy Aero Crystal)
  - frosted: Frosted Light (Bright Milky Glass)
- accentPreset: white
  $name: Bar Accent Color
  $options:
  - white: macOS White (#FFFFFF)
  - orange: Lava Orange (#FF5A1F)
  - cyan: Ice Cyan (#38BDF8)
  - green: Mint Green (#34D399)
  - custom: Custom Hex Color (below)
- customAccentHex: "#FFFFFF"
  $name: "[Custom] Accent Hex Color (e.g. #FF5A1F)"
- glassOpacity: 215
  $name: Glass Opacity (110-255)
- topDistancePx: 14
  $name: Distance from Top Edge (px)
  $description: Exact top offset when the top pill is collapsed/hidden or Live-Track is off. Supports negative values (e.g. -10).
- pillGapPx: 8
  $name: Gap Below Top Pill when Visible (px)
  $description: Offset below the rendered bottom edge of the top pill when visible. Supports negative values (e.g. -10).
- autoTrackTopIsland: true
  $name: Live-Track Top Island Pill
  $description: Shifts below the top pill only when it is actively visible on screen and returns to Distance from Top Edge when collapsed/hidden.
- trackDesktopClockPill: false
  $name: Track Desktop Clock Pill (When All Apps Minimized)
  $description: Off by default so the desktop clock pill is ignored; turn on if you want the slider to shift below it on Desktop Home.
- suppressStockOsd: true
  $name: Hide Stock Windows Volume & Brightness Sliders
- pillWidth: 276
  $name: Pill Width (px)
- pillHeight: 44
  $name: Pill Height (px)
- hideDelayMs: 1700
  $name: Auto-Hide Delay (ms)
- showPercentage: true
  $name: Show Percentage / Mute Label
- enableVolume: true
  $name: Show Pill on Volume Change
- enableBrightness: true
  $name: Show Pill on Brightness Change
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>
#include <dwmapi.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <gdiplus.h>
#include <winioctl.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwchar>

#ifndef DWMWA_EXTENDED_FRAME_BOUNDS
#define DWMWA_EXTENDED_FRAME_BOUNDS 9
#endif
#ifndef DWMWA_CLOAK
#define DWMWA_CLOAK 13
#endif
#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif
#ifndef PW_RENDERFULLCONTENT
#define PW_RENDERFULLCONTENT 0x00000002
#endif
#ifndef FILE_DEVICE_VIDEO
#define FILE_DEVICE_VIDEO 0x00000023
#endif
#ifndef IOCTL_VIDEO_QUERY_DISPLAY_BRIGHTNESS
#define IOCTL_VIDEO_QUERY_DISPLAY_BRIGHTNESS CTL_CODE(FILE_DEVICE_VIDEO, 0x126, METHOD_BUFFERED, FILE_ANY_ACCESS)
#endif
#ifndef IOCTL_VIDEO_SET_DISPLAY_BRIGHTNESS
#define IOCTL_VIDEO_SET_DISPLAY_BRIGHTNESS CTL_CODE(FILE_DEVICE_VIDEO, 0x127, METHOD_BUFFERED, FILE_ANY_ACCESS)
#endif

static const GUID kGuidVideoBrightness = {0xaded5e82, 0xb909, 0x4619, {0x99, 0x49, 0xf5, 0xd7, 0x1d, 0xac, 0x0b, 0xcb}};

struct DISPLAY_BRIGHTNESS_DATA {
    UCHAR ucDisplayPolicy;
    UCHAR ucACBrightness;
    UCHAR ucDCBrightness;
};

enum class LookStyle { Liquid, Smoked, Acrylic, Mica, Window, Frosted };
enum class OsdMode { Volume, Brightness };

struct ModSettings {
    LookStyle look = LookStyle::Liquid;
    bool suppressStockOsd = true;
    bool autoTrackTopIsland = true;
    bool trackDesktopClockPill = false;
    bool showPercentage = true;
    bool enableVolume = true;
    bool enableBrightness = true;
    int topDistancePx = 14;
    int pillGapPx = 8;
    int pillWidth = 276;
    int pillHeight = 44;
    int glassOpacity = 215;
    int hideDelayMs = 1700;
    COLORREF accentColor = RGB(255, 255, 255);
    bool isDefaultWhiteAccent = true;
};

static SRWLOCK g_settingsLock = SRWLOCK_INIT;
static SRWLOCK g_osdLock = SRWLOCK_INIT;
static ModSettings g_settings;

static OsdMode g_mode = OsdMode::Volume;
static float g_targetLevel = 0.5f;
static bool g_isMuted = false;
static ULONGLONG g_lastTriggerTick = 0;
static ULONGLONG g_modInitTick = 0;
static ULONGLONG g_uiStartTick = 0;

static std::atomic<ULONGLONG> g_lastVolumeTick{0};
static std::atomic<bool> g_osdActive{false};
static std::atomic<bool> g_unloading{false};
static std::atomic<int> g_lastPolledBrightness{-1};

static HANDLE g_wakeEvent = nullptr;
static HANDLE g_uiThreadHandle = nullptr;
static HANDLE g_brightnessThreadHandle = nullptr;

static HWND g_hwnd = nullptr;
static HWND g_nativeOsdHwnd = nullptr;
static HWND g_islandHwnd = nullptr;
static UINT g_wmShellHook = 0;
static HHOOK g_kbHook = nullptr;
static IAudioEndpointVolume* g_pVol = nullptr;

static bool g_isHovering = false;
static bool g_isDragging = false;
static float g_hoverAnim = 0.0f;
static COLORREF g_sampledBg = RGB(36, 40, 48);
static Gdiplus::Bitmap* g_noiseBmp = nullptr;
static const wchar_t* kPillClassName = L"WH_IslandPillOSD_v27";

static COLORREF ParseHexColor(PCWSTR hex, COLORREF fallback) {
    if (!hex) return fallback;
    if (hex[0] == L'#') hex++;
    if (wcslen(hex) != 6) return fallback;
    wchar_t* end = nullptr;
    unsigned long val = wcstoul(hex, &end, 16);
    return (end && *end == L'\0') ? RGB((val >> 16) & 0xFF, (val >> 8) & 0xFF, val & 0xFF) : fallback;
}

static void LoadSettings() {
    ModSettings s;
    s.suppressStockOsd = Wh_GetIntSetting(L"suppressStockOsd") != 0;
    s.topDistancePx = std::clamp<int>(Wh_GetIntSetting(L"topDistancePx"), -200, 400);
    s.pillGapPx = std::clamp<int>(Wh_GetIntSetting(L"pillGapPx"), -200, 200);
    s.autoTrackTopIsland = Wh_GetIntSetting(L"autoTrackTopIsland") != 0;
    s.trackDesktopClockPill = Wh_GetIntSetting(L"trackDesktopClockPill") != 0;
    s.pillWidth = std::clamp<int>(Wh_GetIntSetting(L"pillWidth"), 200, 460);
    s.pillHeight = std::clamp<int>(Wh_GetIntSetting(L"pillHeight"), 36, 72);
    s.glassOpacity = std::clamp<int>(Wh_GetIntSetting(L"glassOpacity"), 110, 255);
    s.hideDelayMs = std::clamp<int>(Wh_GetIntSetting(L"hideDelayMs"), 500, 5000);
    s.showPercentage = Wh_GetIntSetting(L"showPercentage") != 0;
    s.enableVolume = Wh_GetIntSetting(L"enableVolume") != 0;
    s.enableBrightness = Wh_GetIntSetting(L"enableBrightness") != 0;

    PCWSTR style = Wh_GetStringSetting(L"lookStyle");
    if (style) {
        if (wcscmp(style, L"smoked") == 0) s.look = LookStyle::Smoked;
        else if (wcscmp(style, L"acrylic") == 0) s.look = LookStyle::Acrylic;
        else if (wcscmp(style, L"mica") == 0) s.look = LookStyle::Mica;
        else if (wcscmp(style, L"window") == 0) s.look = LookStyle::Window;
        else if (wcscmp(style, L"frosted") == 0) s.look = LookStyle::Frosted;
        else s.look = LookStyle::Liquid;
        Wh_FreeStringSetting(style);
    }

    PCWSTR preset = Wh_GetStringSetting(L"accentPreset");
    s.isDefaultWhiteAccent = false;
    if (preset) {
        if (wcscmp(preset, L"orange") == 0) s.accentColor = RGB(255, 90, 31);
        else if (wcscmp(preset, L"cyan") == 0) s.accentColor = RGB(56, 189, 248);
        else if (wcscmp(preset, L"green") == 0) s.accentColor = RGB(52, 211, 153);
        else if (wcscmp(preset, L"custom") == 0) {
            PCWSTR hex = Wh_GetStringSetting(L"customAccentHex");
            s.accentColor = ParseHexColor(hex, RGB(255, 255, 255));
            if (hex) Wh_FreeStringSetting(hex);
        } else {
            s.accentColor = RGB(255, 255, 255);
            s.isDefaultWhiteAccent = true;
        }
        Wh_FreeStringSetting(preset);
    } else {
        s.accentColor = RGB(255, 255, 255);
        s.isDefaultWhiteAccent = true;
    }

    AcquireSRWLockExclusive(&g_settingsLock);
    g_settings = s;
    ReleaseSRWLockExclusive(&g_settingsLock);
}

static ModSettings GetSettingsCopy() {
    AcquireSRWLockShared(&g_settingsLock);
    ModSettings s = g_settings;
    ReleaseSRWLockShared(&g_settingsLock);
    return s;
}

// ============================================================================
// Stock Windows OSD Suppression & Brightness-at-100%/0% Detection
// ============================================================================
static int GetPrimaryDpi() {
    HDC sdc = GetDC(nullptr);
    int dpi = sdc ? GetDeviceCaps(sdc, LOGPIXELSX) : 96;
    if (sdc) ReleaseDC(nullptr, sdc);
    return dpi > 0 ? dpi : 96;
}

static bool IsWin11NativeOsd(HWND hWnd, int w, int h) {
    if (g_unloading.load() || !hWnd || !IsWindow(hWnd)) return false;
    if ((GetTickCount64() - g_modInitTick) < 2500) return false;
    wchar_t cls[64] = {};
    if (GetClassNameW(hWnd, cls, 64) == 0 || wcscmp(cls, L"XamlExplorerHostIslandWindow") != 0) return false;
    int dpi = GetPrimaryDpi();
    return (w > 0 && w <= MulDiv(480, dpi, 96) && h > 0 && h <= MulDiv(160, dpi, 96));
}

static void NotifyNativeOsdAttempt() {
    if (!g_unloading.load() && g_hwnd && (GetTickCount64() - g_lastVolumeTick.load()) > 180) {
        PostMessageW(g_hwnd, WM_APP + 2, 0, 0);
    }
}

using ShowWindow_t = decltype(&ShowWindow);
static ShowWindow_t ShowWindow_Original = nullptr;
using SetWindowPos_t = decltype(&SetWindowPos);
static SetWindowPos_t SetWindowPos_Original = nullptr;
using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
static DwmSetWindowAttribute_t DwmSetWindowAttribute_Original = nullptr;

static BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    if (!g_unloading.load() && nCmdShow != SW_HIDE) {
        RECT rc = {};
        if (GetWindowRect(hWnd, &rc) && IsWin11NativeOsd(hWnd, rc.right - rc.left, rc.bottom - rc.top)) {
            NotifyNativeOsdAttempt();
            if (GetSettingsCopy().suppressStockOsd) return ShowWindow_Original(hWnd, SW_HIDE);
        }
    }
    return ShowWindow_Original(hWnd, nCmdShow);
}

static BOOL WINAPI SetWindowPos_Hook(HWND hWnd, HWND hAfter, int X, int Y, int cx, int cy, UINT uFlags) {
    if (!g_unloading.load()) {
        RECT rc = {};
        if (GetWindowRect(hWnd, &rc)) {
            int w = (uFlags & SWP_NOSIZE) ? (rc.right - rc.left) : cx;
            int h = (uFlags & SWP_NOSIZE) ? (rc.bottom - rc.top) : cy;
            if (IsWin11NativeOsd(hWnd, w, h)) {
                if (uFlags & SWP_SHOWWINDOW) NotifyNativeOsdAttempt();
                if (GetSettingsCopy().suppressStockOsd) uFlags = (uFlags & ~SWP_SHOWWINDOW) | SWP_HIDEWINDOW;
            }
        }
    }
    return SetWindowPos_Original(hWnd, hAfter, X, Y, cx, cy, uFlags);
}

static HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd, DWORD attr, LPCVOID pv, DWORD cb) {
    if (!g_unloading.load() && attr == DWMWA_CLOAK && pv && cb >= sizeof(BOOL) && !(*reinterpret_cast<const BOOL*>(pv))) {
        RECT rc = {};
        if (GetWindowRect(hwnd, &rc) && IsWin11NativeOsd(hwnd, rc.right - rc.left, rc.bottom - rc.top)) {
            NotifyNativeOsdAttempt();
            if (GetSettingsCopy().suppressStockOsd) {
                BOOL forceCloak = TRUE;
                return DwmSetWindowAttribute_Original(hwnd, attr, &forceCloak, sizeof(forceCloak));
            }
        }
    }
    return DwmSetWindowAttribute_Original(hwnd, attr, pv, cb);
}

static void EnforceNativeOsdState(bool suppress) {
    if (!g_nativeOsdHwnd || !IsWindow(g_nativeOsdHwnd)) {
        g_nativeOsdHwnd = nullptr;
        HWND h = nullptr;
        while ((h = FindWindowExW(nullptr, h, L"NativeHWNDHost", nullptr)) != nullptr) {
            wchar_t t[16] = {};
            if (FindWindowExW(h, nullptr, L"DirectUIHWND", nullptr) && GetWindowTextW(h, t, 16) == 0) {
                g_nativeOsdHwnd = h;
                break;
            }
        }
    }
    if (!g_nativeOsdHwnd) return;
    WINDOWPLACEMENT wp = {};
    wp.length = sizeof(wp);
    if (!GetWindowPlacement(g_nativeOsdHwnd, &wp)) return;
    if (suppress && wp.showCmd != SW_SHOWMINIMIZED) {
        ShowWindowAsync(g_nativeOsdHwnd, SW_MINIMIZE);
    } else if (!suppress && wp.showCmd == SW_SHOWMINIMIZED) {
        ShowWindowAsync(g_nativeOsdHwnd, SW_RESTORE);
        ShowWindowAsync(g_nativeOsdHwnd, SW_HIDE);
    }
}

// ============================================================================
// Live Top Island Tracking (Rendered Pixel Probe + Z-Order Occlusion Check)
// ============================================================================
static bool GetExactWindowRect(HWND hwnd, RECT* outRc) {
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, outRc, sizeof(RECT)))) return true;
    return GetWindowRect(hwnd, outRc) != FALSE;
}

static bool IsIgnoredSystemClass(HWND hwnd) {
    wchar_t cls[64] = {};
    if (GetClassNameW(hwnd, cls, 64) == 0) return false;
    return !wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") ||
           !wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd") ||
           !wcscmp(cls, L"XamlExplorerHostIslandWindow");
}

static bool IsIslandHostProcess(DWORD pid) {
    if (!pid) return false;
    if (pid == GetCurrentProcessId()) return true;
    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProc) return false;
    wchar_t exePath[MAX_PATH] = {};
    DWORD sz = MAX_PATH;
    bool match = false;
    if (QueryFullProcessImageNameW(hProc, 0, exePath, &sz)) {
        const wchar_t* fn = wcsrchr(exePath, L'\\');
        fn = fn ? fn + 1 : exePath;
        match = (_wcsicmp(fn, L"windhawk.exe") == 0 || _wcsicmp(fn, L"explorer.exe") == 0);
    }
    CloseHandle(hProc);
    return match;
}

static bool IsDesktopHomeFocused() {
    HWND fg = GetForegroundWindow();
    if (!fg) return true;
    wchar_t cls[64] = {};
    if (GetClassNameW(fg, cls, 64) > 0) {
        return !wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") ||
               !wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd");
    }
    return false;
}

struct OcclusionCtx {
    HWND targetHwnd;
    HWND selfHwnd;
    RECT pillRect;
    int monCenterX;
    bool occluded;
};

static BOOL CALLBACK EnumOcclusionProc(HWND hwnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<OcclusionCtx*>(lParam);
    if (hwnd == ctx->targetHwnd) return FALSE;
    if (hwnd == ctx->selfHwnd || !IsWindowVisible(hwnd) || IsIconic(hwnd)) return TRUE;

    BOOL cloaked = FALSE;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked) return TRUE;

    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (ex & WS_EX_TRANSPARENT) return TRUE;
    if (IsIgnoredSystemClass(hwnd)) return TRUE;

    RECT rc = {};
    if (!GetExactWindowRect(hwnd, &rc)) return TRUE;
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w < 120 || h < 24) return TRUE;

    if (rc.left <= ctx->monCenterX - 30 && rc.right >= ctx->monCenterX + 30 &&
        rc.top <= ctx->pillRect.top + 12 && rc.bottom >= ctx->pillRect.bottom - 2) {
        ctx->occluded = true;
        return FALSE;
    }
    return TRUE;
}

static bool IsTopPillOccluded(HWND targetHwnd, HWND selfHwnd, const RECT& pillRect, int monCenterX) {
    HWND rootTarget = GetAncestor(targetHwnd, GA_ROOT);
    if (!rootTarget) rootTarget = targetHwnd;
    OcclusionCtx ctx = {rootTarget, selfHwnd, pillRect, monCenterX, false};
    EnumWindows(EnumOcclusionProc, reinterpret_cast<LPARAM>(&ctx));
    return ctx.occluded;
}

static bool IsValidTopIslandWindow(HWND hwnd, HWND selfHwnd, const RECT& monRect, RECT* outRect) {
    if (!hwnd || hwnd == selfHwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd)) return false;

    BOOL cloaked = FALSE;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked) return false;
    if (IsIgnoredSystemClass(hwnd)) return false;

    RECT rc = {};
    if (!GetExactWindowRect(hwnd, &rc)) return false;

    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    int monW = monRect.right - monRect.left;
    int monH = monRect.bottom - monRect.top;
    int monCenterX = (monRect.left + monRect.right) / 2;

    if (w >= monW - 4 && h >= monH - 4) return false;

    if (rc.top >= monRect.top - 10 && rc.top <= monRect.top + 35 &&
        h >= 1 && h <= 340 && w >= 40 &&
        rc.left <= monCenterX + 60 && rc.right >= monCenterX - 60) {
        if (outRect) *outRect = rc;
        return true;
    }
    return false;
}

struct IslandSearchCtx {
    HWND selfHwnd;
    RECT monRect;
    HWND foundWindhawkHwnd;
    HWND foundExplorerHwnd;
};

static BOOL CALLBACK EnumIslandWindowProc(HWND hwnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<IslandSearchCtx*>(lParam);
    RECT rc = {};
    if (!IsValidTopIslandWindow(hwnd, ctx->selfHwnd, ctx->monRect, &rc)) return TRUE;

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!IsIslandHostProcess(pid)) return TRUE;

    if (pid == GetCurrentProcessId()) {
        if (!ctx->foundExplorerHwnd) ctx->foundExplorerHwnd = hwnd;
        return TRUE;
    }

    ctx->foundWindhawkHwnd = hwnd;
    return FALSE;
}

// Inspects the island window's actual rendered RGB pixels (ignoring 0xFF000000 black/transparent canvas)
// so collapsed thin top lines and empty transparent shadow canvases are ignored.
static bool ProbeIslandVisualBottom(HWND hwnd, HWND selfHwnd, const RECT& monRect, bool allowDesktopClock, int* outVisualBottomFromTop) {
    if (g_unloading.load()) return false;

    RECT wndRc = {};
    if (!GetWindowRect(hwnd, &wndRc)) return false;

    int monCenterX = (monRect.left + monRect.right) / 2;
    if (IsTopPillOccluded(hwnd, selfHwnd, wndRc, monCenterX)) {
        return false;
    }

    int w = wndRc.right - wndRc.left;
    int h = wndRc.bottom - wndRc.top;
    if (w <= 0 || h <= 18 || w > 1200 || h > 400) return false;

    HDC sdc = GetDC(nullptr);
    if (!sdc) return false;
    HDC mdc = CreateCompatibleDC(sdc);
    if (!mdc) {
        ReleaseDC(nullptr, sdc);
        return false;
    }

    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    uint32_t* bits = nullptr;
    HBITMAP dib = CreateDIBSection(sdc, &bmi, DIB_RGB_COLORS, reinterpret_cast<void**>(&bits), nullptr, 0);
    if (!dib) {
        DeleteDC(mdc);
        ReleaseDC(nullptr, sdc);
        return false;
    }

    HGDIOBJ old = SelectObject(mdc, dib);
    BOOL captured = PrintWindow(hwnd, mdc, PW_RENDERFULLCONTENT);
    if (!captured) captured = PrintWindow(hwnd, mdc, 0);

    int lowestVisibleRow = -1;
    bool anyLitPixel = false;

    if (captured && bits) {
        for (int row = h - 1; row >= 0; --row) {
            const uint32_t* line = bits + row * w;
            int litCount = 0;
            for (int col = 0; col < w; ++col) {
                uint32_t px = line[col];
                uint8_t r = (px >> 16) & 0xFFu;
                uint8_t g = (px >> 8) & 0xFFu;
                uint8_t b = px & 0xFFu;
                if (r > 10 || g > 10 || b > 10) {
                    anyLitPixel = true;
                    if (++litCount >= 5) {
                        lowestVisibleRow = row;
                        break;
                    }
                }
            }
            if (lowestVisibleRow >= 0) break;
        }
    }

    SelectObject(mdc, old);
    DeleteObject(dib);
    DeleteDC(mdc);
    ReleaseDC(nullptr, sdc);

    int visualBottom = 0;
    if (anyLitPixel && lowestVisibleRow >= 0) {
        visualBottom = (wndRc.top + lowestVisibleRow + 1) - monRect.top;
    } else {
        LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        if (ex & WS_EX_TRANSPARENT) return false;
        RECT extRc = {};
        if (!GetExactWindowRect(hwnd, &extRc)) extRc = wndRc;
        visualBottom = extRc.bottom - monRect.top;
    }

    // Collapsed thin line at top edge (<= 18px) -> ignore completely so topDistancePx applies
    if (visualBottom <= 18) return false;

    // Desktop clock pill when all apps are minimized -> respect Track Desktop Clock Pill toggle
    if (!allowDesktopClock && visualBottom <= 56 && IsDesktopHomeFocused()) {
        return false;
    }

    RECT visRect = {wndRc.left, wndRc.top, wndRc.right, monRect.top + visualBottom};
    if (IsTopPillOccluded(hwnd, selfHwnd, visRect, monCenterX)) {
        return false;
    }

    *outVisualBottomFromTop = visualBottom;
    return true;
}

static float ComputeTargetTopY(HWND selfHwnd, const MONITORINFO& mi, const ModSettings& s) {
    if (!s.autoTrackTopIsland) {
        return static_cast<float>(s.topDistancePx);
    }

    static ULONGLONG s_lastScanTick = 0;
    static ULONGLONG s_lastProbeTick = 0;
    static bool s_cachedPillShowing = false;
    static int s_cachedVisualBottom = 0;

    ULONGLONG now = GetTickCount64();
    RECT islandRc = {};

    if (!IsValidTopIslandWindow(g_islandHwnd, selfHwnd, mi.rcMonitor, &islandRc)) {
        g_islandHwnd = nullptr;
        if (now - s_lastScanTick >= 200) {
            s_lastScanTick = now;
            IslandSearchCtx ctx = {selfHwnd, mi.rcMonitor, nullptr, nullptr};
            EnumWindows(EnumIslandWindowProc, reinterpret_cast<LPARAM>(&ctx));
            HWND best = ctx.foundWindhawkHwnd ? ctx.foundWindhawkHwnd : ctx.foundExplorerHwnd;
            if (best && IsValidTopIslandWindow(best, selfHwnd, mi.rcMonitor, &islandRc)) {
                g_islandHwnd = best;
                s_lastProbeTick = 0;
            }
        }
    }

    if (!g_islandHwnd) {
        return static_cast<float>(s.topDistancePx);
    }

    if (now - s_lastProbeTick >= 75) {
        s_lastProbeTick = now;
        int visBottom = 0;
        s_cachedPillShowing = ProbeIslandVisualBottom(g_islandHwnd, selfHwnd, mi.rcMonitor, s.trackDesktopClockPill, &visBottom);
        s_cachedVisualBottom = visBottom;
    }

    if (!s_cachedPillShowing) {
        return static_cast<float>(s.topDistancePx);
    }

    return static_cast<float>(s_cachedVisualBottom + s.pillGapPx);
}

// ============================================================================
// Triggers, Brightness I/O & Interactive Mouse Controls
// ============================================================================
static void TriggerOsd(OsdMode mode, float level, bool muted) {
    if (g_unloading.load()) return;
    ModSettings s = GetSettingsCopy();
    if ((mode == OsdMode::Volume && !s.enableVolume) || (mode == OsdMode::Brightness && !s.enableBrightness)) return;
    if (mode == OsdMode::Volume) g_lastVolumeTick.store(GetTickCount64());

    AcquireSRWLockExclusive(&g_osdLock);
    g_mode = mode;
    g_targetLevel = std::clamp<float>(level, 0.0f, 1.0f);
    g_isMuted = muted;
    g_lastTriggerTick = GetTickCount64();
    ReleaseSRWLockExclusive(&g_osdLock);

    g_osdActive.store(true);
    if (g_wakeEvent) SetEvent(g_wakeEvent);
}

static int QueryLaptopBrightness() {
    HANDLE h = CreateFileW(L"\\\\.\\LCD", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return -1;
    DISPLAY_BRIGHTNESS_DATA d = {};
    DWORD ret = 0;
    BOOL ok = DeviceIoControl(h, IOCTL_VIDEO_QUERY_DISPLAY_BRIGHTNESS, nullptr, 0, &d, sizeof(d), &ret, nullptr);
    CloseHandle(h);
    if (!ok) return -1;
    SYSTEM_POWER_STATUS sps = {};
    return (GetSystemPowerStatus(&sps) && sps.ACLineStatus == 0) ? d.ucDCBrightness : d.ucACBrightness;
}

static void SetLaptopBrightness(int pct) {
    pct = std::clamp<int>(pct, 0, 100);
    HANDLE h = CreateFileW(L"\\\\.\\LCD", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return;
    DISPLAY_BRIGHTNESS_DATA d = {3, static_cast<UCHAR>(pct), static_cast<UCHAR>(pct)};
    DWORD ret = 0;
    if (DeviceIoControl(h, IOCTL_VIDEO_SET_DISPLAY_BRIGHTNESS, &d, sizeof(d), nullptr, 0, &ret, nullptr)) {
        g_lastPolledBrightness.store(pct);
    }
    CloseHandle(h);
}

static DWORD WINAPI BrightnessThreadProc(LPVOID) {
    int last = QueryLaptopBrightness();
    if (last < 0) return 0;
    g_lastPolledBrightness.store(last);
    while (!g_unloading.load()) {
        Sleep(120);
        if (g_unloading.load()) break;
        int curr = QueryLaptopBrightness();
        if (curr >= 0 && curr != g_lastPolledBrightness.load()) {
            g_lastPolledBrightness.store(curr);
            TriggerOsd(OsdMode::Brightness, curr / 100.0f, false);
        }
    }
    return 0;
}

static void SetInteractiveLevel(float newLvl) {
    newLvl = std::clamp<float>(newLvl, 0.0f, 1.0f);
    AcquireSRWLockShared(&g_osdLock);
    OsdMode mode = g_mode;
    ReleaseSRWLockShared(&g_osdLock);

    if (mode == OsdMode::Volume && g_pVol) {
        BOOL muted = FALSE;
        g_pVol->GetMute(&muted);
        if (muted && newLvl > 0.01f) g_pVol->SetMute(FALSE, nullptr);
        g_pVol->SetMasterVolumeLevelScalar(newLvl, nullptr);
        TriggerOsd(OsdMode::Volume, newLvl, newLvl <= 0.005f && muted);
    } else if (mode == OsdMode::Brightness) {
        int pct = static_cast<int>(std::round(newLvl * 100.0f));
        SetLaptopBrightness(pct);
        TriggerOsd(OsdMode::Brightness, pct / 100.0f, false);
    }
}

static void ApplySliderClickX(int clientX) {
    ModSettings s = GetSettingsCopy();
    float bL = 44.0f;
    float bR = s.showPercentage ? (s.pillWidth - 60.0f) : (s.pillWidth - 18.0f);
    float bW = std::max<float>(20.0f, bR - bL);
    float frac = std::clamp<float>((static_cast<float>(clientX) - bL) / bW, 0.0f, 1.0f);
    SetInteractiveLevel(frac);
}

static LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) && !g_unloading.load()) {
        auto* kbd = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
        if (kbd->vkCode == VK_VOLUME_UP || kbd->vkCode == VK_VOLUME_DOWN || kbd->vkCode == VK_VOLUME_MUTE) {
            g_lastVolumeTick.store(GetTickCount64());
            if (g_hwnd) PostMessageW(g_hwnd, WM_APP + 1, 0, 0);
        }
    }
    return CallNextHookEx(g_kbHook, nCode, wParam, lParam);
}

static LRESULT CALLBACK PillWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_MOUSEACTIVATE) return MA_NOACTIVATE;

    if (msg == WM_SETCURSOR) {
        SetCursor(LoadCursorW(nullptr, IDC_HAND));
        return TRUE;
    }

    if (msg == WM_MOUSEMOVE) {
        if (!g_isHovering) {
            g_isHovering = true;
            TRACKMOUSEEVENT tme = {};
            tme.cbSize = sizeof(tme);
            tme.dwFlags = TME_LEAVE;
            tme.hwndTrack = hwnd;
            TrackMouseEvent(&tme);
        }
        AcquireSRWLockExclusive(&g_osdLock);
        g_lastTriggerTick = GetTickCount64();
        ReleaseSRWLockExclusive(&g_osdLock);
        if (g_isDragging) ApplySliderClickX(GET_X_LPARAM(lParam));
        return 0;
    }

    if (msg == WM_MOUSELEAVE) {
        g_isHovering = false;
        return 0;
    }

    if (msg == WM_LBUTTONDOWN) {
        int x = GET_X_LPARAM(lParam);
        AcquireSRWLockExclusive(&g_osdLock);
        OsdMode mode = g_mode;
        g_lastTriggerTick = GetTickCount64();
        ReleaseSRWLockExclusive(&g_osdLock);

        if (x < 40 && mode == OsdMode::Volume && g_pVol) {
            BOOL muted = FALSE;
            float lvl = 0.5f;
            g_pVol->GetMute(&muted);
            g_pVol->GetMasterVolumeLevelScalar(&lvl);
            g_pVol->SetMute(!muted, nullptr);
            TriggerOsd(OsdMode::Volume, lvl, !muted);
            return 0;
        }
        g_isDragging = true;
        SetCapture(hwnd);
        ApplySliderClickX(x);
        return 0;
    }

    if (msg == WM_LBUTTONUP || msg == WM_CAPTURECHANGED) {
        if (g_isDragging) {
            g_isDragging = false;
            if (msg == WM_LBUTTONUP) ReleaseCapture();
        }
        return 0;
    }

    if (msg == WM_MOUSEWHEEL) {
        int delta = GET_WHEEL_DELTA_WPARAM(wParam);
        AcquireSRWLockShared(&g_osdLock);
        float cur = g_targetLevel;
        ReleaseSRWLockShared(&g_osdLock);
        SetInteractiveLevel(cur + (delta > 0 ? 0.04f : -0.04f));
        return 0;
    }

    if (msg == WM_INPUT && lParam) {
        UINT sz = 0;
        GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, nullptr, &sz, sizeof(RAWINPUTHEADER));
        if (sz > 0 && sz <= 128) {
            BYTE buf[128];
            if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, buf, &sz, sizeof(RAWINPUTHEADER)) == sz) {
                auto* raw = reinterpret_cast<RAWINPUT*>(buf);
                if (raw->header.dwType == RIM_TYPEHID && raw->data.hid.dwSizeHid >= 2 && raw->data.hid.dwCount >= 1) {
                    uint16_t usage = *reinterpret_cast<const uint16_t*>(raw->data.hid.bRawData);
                    if (usage == 0x006F || usage == 0x0070) {
                        PostMessageW(hwnd, WM_APP + 2, 0, 0);
                    }
                }
            }
        }
        return 0;
    }

    if (msg == WM_APP + 1 && g_pVol) {
        float lvl = 0.0f;
        BOOL muted = FALSE;
        if (SUCCEEDED(g_pVol->GetMasterVolumeLevelScalar(&lvl))) {
            g_pVol->GetMute(&muted);
            TriggerOsd(OsdMode::Volume, lvl, muted != FALSE);
        }
        return 0;
    }

    if (msg == WM_APP + 2) {
        int curr = QueryLaptopBrightness();
        if (curr >= 0) {
            g_lastPolledBrightness.store(curr);
            TriggerOsd(OsdMode::Brightness, curr / 100.0f, false);
        }
        return 0;
    }

    if (msg == WM_APP + 3) {
        AcquireSRWLockShared(&g_osdLock);
        OsdMode m = g_mode;
        float l = g_targetLevel;
        bool mu = g_isMuted;
        ReleaseSRWLockShared(&g_osdLock);
        if (m == OsdMode::Volume && g_pVol) {
            BOOL bm = FALSE;
            g_pVol->GetMasterVolumeLevelScalar(&l);
            g_pVol->GetMute(&bm);
            mu = bm != FALSE;
        }
        TriggerOsd(m, l, mu);
        return 0;
    }

    if (g_wmShellHook != 0 && msg == g_wmShellHook && wParam == HSHELL_APPCOMMAND) {
        short cmd = GET_APPCOMMAND_LPARAM(lParam);
        if (cmd == APPCOMMAND_VOLUME_UP || cmd == APPCOMMAND_VOLUME_DOWN || cmd == APPCOMMAND_VOLUME_MUTE) {
            g_lastVolumeTick.store(GetTickCount64());
            PostMessageW(hwnd, WM_APP + 1, 0, 0);
        }
        return 0;
    }

    if (msg == WM_POWERBROADCAST && wParam == PBT_POWERSETTINGCHANGE && lParam) {
        if ((GetTickCount64() - g_uiStartTick) >= 1500) {
            auto* pbs = reinterpret_cast<const POWERBROADCAST_SETTING*>(lParam);
            if (IsEqualGUID(pbs->PowerSetting, kGuidVideoBrightness) && pbs->DataLength >= sizeof(DWORD)) {
                int val = std::clamp<int>(static_cast<int>(*reinterpret_cast<const DWORD*>(pbs->Data)), 0, 100);
                g_lastPolledBrightness.store(val);
                TriggerOsd(OsdMode::Brightness, val / 100.0f, false);
            }
        }
        return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

class VolumeCallback final : public IAudioEndpointVolumeCallback {
    std::atomic<LONG> m_ref{1};
public:
    ULONG STDMETHODCALLTYPE AddRef() override { return ++m_ref; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG r = --m_ref;
        if (r == 0) delete this;
        return r;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (riid == IID_IUnknown || riid == __uuidof(IAudioEndpointVolumeCallback)) {
            *ppv = static_cast<IAudioEndpointVolumeCallback*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA p) override {
        if (p && !g_unloading.load()) TriggerOsd(OsdMode::Volume, p->fMasterVolume, p->bMuted != FALSE);
        return S_OK;
    }
};

// ============================================================================
// 6-Material Glass Renderer
// ============================================================================
static COLORREF SampleBackdropColor(int x, int y, int w, int h, const RECT& monRect) {
    int sy = std::clamp<int>(y + h / 3, monRect.top, monRect.bottom - 4);
    HDC sdc = GetDC(nullptr);
    if (!sdc) return RGB(36, 40, 48);
    HDC mdc = CreateCompatibleDC(sdc);
    if (!mdc) {
        ReleaseDC(nullptr, sdc);
        return RGB(36, 40, 48);
    }
    HBITMAP bmp = CreateCompatibleBitmap(sdc, 4, 1);
    if (!bmp) {
        DeleteDC(mdc);
        ReleaseDC(nullptr, sdc);
        return RGB(36, 40, 48);
    }
    HGDIOBJ old = SelectObject(mdc, bmp);
    SetStretchBltMode(mdc, HALFTONE);
    StretchBlt(mdc, 0, 0, 4, 1, sdc, x + w / 6, sy, (w * 2) / 3, std::max<int>(2, h / 3), SRCCOPY);
    int r = 0;
    int g = 0;
    int b = 0;
    for (int i = 0; i < 4; ++i) {
        COLORREF c = GetPixel(mdc, i, 0);
        r += GetRValue(c);
        g += GetGValue(c);
        b += GetBValue(c);
    }
    SelectObject(mdc, old);
    DeleteObject(bmp);
    DeleteDC(mdc);
    ReleaseDC(nullptr, sdc);
    return RGB(r / 4, g / 4, b / 4);
}

static Gdiplus::Bitmap* CreateFrostGrainBitmap() {
    auto* bmp = new Gdiplus::Bitmap(64, 64, PixelFormat32bppARGB);
    if (!bmp || bmp->GetLastStatus() != Gdiplus::Ok) {
        delete bmp;
        return nullptr;
    }
    uint32_t seed = 0x9E3779B9u;
    for (int y = 0; y < 64; ++y) {
        for (int x = 0; x < 64; ++x) {
            seed ^= seed << 13;
            seed ^= seed >> 17;
            seed ^= seed << 5;
            BYTE v = (seed & 1) ? 255 : 0;
            bmp->SetPixel(x, y, Gdiplus::Color(static_cast<BYTE>((seed >> 8) % 16), v, v, v));
        }
    }
    return bmp;
}

static void AddPillPath(Gdiplus::GraphicsPath& p, float x, float y, float w, float h, float r) {
    float d = std::min({r * 2.0f, w, h});
    p.AddArc(x, y, d, d, 180.0f, 90.0f);
    p.AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
    p.AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    p.AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
    p.CloseFigure();
}

static void RenderPillFrame(HWND hwnd, int x, int y, int w, int h, OsdMode mode, float lvl, bool muted, float vis, float hoverAnim, const ModSettings& s) {
    HDC sdc = GetDC(nullptr);
    if (!sdc) return;
    HDC mdc = CreateCompatibleDC(sdc);
    if (!mdc) {
        ReleaseDC(nullptr, sdc);
        return;
    }

    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(sdc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib) {
        DeleteDC(mdc);
        ReleaseDC(nullptr, sdc);
        return;
    }
    HGDIOBJ old = SelectObject(mdc, dib);
    {
        Gdiplus::Graphics g(mdc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));

        BYTE a = static_cast<BYTE>(std::clamp<float>(vis * 255.0f, 0.0f, 255.0f));
        float pad = 1.5f;
        float pw = w - 3.0f;
        float ph = h - 3.0f;
        float rad = ph * 0.5f;
        Gdiplus::GraphicsPath bg;
        AddPillPath(bg, pad, pad, pw, ph, rad);

        bool lightTheme = (s.look == LookStyle::Frosted);
        int bgR = GetRValue(g_sampledBg);
        int bgG = GetGValue(g_sampledBg);
        int bgB = GetBValue(g_sampledBg);

        if (s.look == LookStyle::Liquid) {
            BYTE op = static_cast<BYTE>(vis * std::min<int>(s.glassOpacity, 152));
            int lr = (bgR * 48 + 16 * 52) / 100;
            int lg = (bgG * 48 + 22 * 52) / 100;
            int lb = (bgB * 48 + 32 * 52) / 100;
            Gdiplus::LinearGradientBrush base(Gdiplus::PointF(0, pad), Gdiplus::PointF(0, pad + ph),
                Gdiplus::Color(op, lr, lg, lb), Gdiplus::Color(static_cast<BYTE>(std::min<float>(255.0f, op * 1.12f)), lr / 2, lg / 2, lb / 2));
            g.FillPath(&base, &bg);
            g.SetClip(&bg);
            Gdiplus::LinearGradientBrush dome(Gdiplus::PointF(0, pad), Gdiplus::PointF(0, pad + ph * 0.50f),
                Gdiplus::Color(static_cast<BYTE>(vis * 95.0f), 255, 255, 255), Gdiplus::Color(0, 255, 255, 255));
            g.FillEllipse(&dome, pad + 6.0f, pad - ph * 0.25f, pw - 12.0f, ph * 0.85f);
            Gdiplus::LinearGradientBrush bounce(Gdiplus::PointF(0, pad + ph * 0.65f), Gdiplus::PointF(0, pad + ph),
                Gdiplus::Color(0, 210, 240, 255), Gdiplus::Color(static_cast<BYTE>(vis * 48.0f), 210, 240, 255));
            g.FillRectangle(&bounce, pad, pad + ph * 0.65f, pw, ph * 0.35f);
            g.ResetClip();
            Gdiplus::Pen outerRim(Gdiplus::Color(static_cast<BYTE>(vis * 165.0f), 255, 255, 255), 1.15f);
            g.DrawPath(&outerRim, &bg);
            Gdiplus::GraphicsPath inner;
            AddPillPath(inner, pad + 1.2f, pad + 1.2f, pw - 2.4f, ph - 2.4f, rad - 1.2f);
            Gdiplus::Pen innerRim(Gdiplus::Color(static_cast<BYTE>(vis * 52.0f), 200, 235, 255), 1.0f);
            g.DrawPath(&innerRim, &inner);
        } else if (s.look == LookStyle::Smoked) {
            BYTE op = static_cast<BYTE>(vis * std::max<int>(s.glassOpacity, 224));
            Gdiplus::LinearGradientBrush base(Gdiplus::PointF(0, pad), Gdiplus::PointF(0, pad + ph),
                Gdiplus::Color(op, 18, 19, 23), Gdiplus::Color(op, 10, 11, 14));
            g.FillPath(&base, &bg);
            Gdiplus::Pen darkOuter(Gdiplus::Color(static_cast<BYTE>(vis * 180.0f), 4, 4, 6), 1.2f);
            g.DrawPath(&darkOuter, &bg);
            Gdiplus::GraphicsPath inner;
            AddPillPath(inner, pad + 1.0f, pad + 1.0f, pw - 2.0f, ph - 2.0f, rad - 1.0f);
            Gdiplus::Pen innerBevel(Gdiplus::Color(static_cast<BYTE>(vis * 42.0f), 255, 255, 255), 1.0f);
            g.DrawPath(&innerBevel, &inner);
        } else if (s.look == LookStyle::Acrylic) {
            BYTE op = static_cast<BYTE>(vis * std::clamp<int>(s.glassOpacity - 15, 130, 220));
            Gdiplus::LinearGradientBrush base(Gdiplus::PointF(0, pad), Gdiplus::PointF(0, pad + ph),
                Gdiplus::Color(op, 48, 55, 68), Gdiplus::Color(op, 30, 35, 44));
            g.FillPath(&base, &bg);
            if (g_noiseBmp) {
                Gdiplus::TextureBrush grain(g_noiseBmp);
                g.FillPath(&grain, &bg);
            }
            Gdiplus::Pen rim(Gdiplus::Color(static_cast<BYTE>(vis * 92.0f), 225, 235, 255), 1.0f);
            g.DrawPath(&rim, &bg);
        } else if (s.look == LookStyle::Mica) {
            BYTE op = static_cast<BYTE>(vis * std::max<int>(s.glassOpacity, 222));
            Gdiplus::SolidBrush base(Gdiplus::Color(op, (bgR * 36 + 34 * 64) / 100, (bgG * 36 + 35 * 64) / 100, (bgB * 36 + 42 * 64) / 100));
            g.FillPath(&base, &bg);
            Gdiplus::Pen softRim(Gdiplus::Color(static_cast<BYTE>(vis * 46.0f), 255, 255, 255), 1.0f);
            g.DrawPath(&softRim, &bg);
        } else if (s.look == LookStyle::Window) {
            BYTE op = static_cast<BYTE>(vis * std::min<int>(s.glassOpacity, 142));
            Gdiplus::LinearGradientBrush base(Gdiplus::PointF(0, pad), Gdiplus::PointF(0, pad + ph),
                Gdiplus::Color(op, 38, 72, 108), Gdiplus::Color(op, 18, 36, 56));
            g.FillPath(&base, &bg);
            g.SetClip(&bg);
            Gdiplus::LinearGradientBrush aeroBand(Gdiplus::PointF(0, pad), Gdiplus::PointF(0, pad + ph * 0.47f),
                Gdiplus::Color(static_cast<BYTE>(vis * 65.0f), 230, 248, 255), Gdiplus::Color(static_cast<BYTE>(vis * 18.0f), 200, 238, 255));
            g.FillRectangle(&aeroBand, pad, pad, pw, ph * 0.47f);
            g.ResetClip();
            Gdiplus::Pen darkHairline(Gdiplus::Color(static_cast<BYTE>(vis * 140.0f), 8, 20, 34), 1.2f);
            g.DrawPath(&darkHairline, &bg);
            Gdiplus::GraphicsPath inner;
            AddPillPath(inner, pad + 1.1f, pad + 1.1f, pw - 2.2f, ph - 2.2f, rad - 1.1f);
            Gdiplus::Pen icyInner(Gdiplus::Color(static_cast<BYTE>(vis * 145.0f), 200, 242, 255), 1.0f);
            g.DrawPath(&icyInner, &inner);
        } else {
            BYTE op = static_cast<BYTE>(vis * std::max<int>(s.glassOpacity, 222));
            Gdiplus::LinearGradientBrush base(Gdiplus::PointF(0, pad), Gdiplus::PointF(0, pad + ph),
                Gdiplus::Color(op, 250, 251, 254), Gdiplus::Color(op, 232, 236, 243));
            g.FillPath(&base, &bg);
            if (g_noiseBmp) {
                Gdiplus::TextureBrush grain(g_noiseBmp);
                g.FillPath(&grain, &bg);
            }
            Gdiplus::Pen lightRim(Gdiplus::Color(static_cast<BYTE>(vis * 210.0f), 255, 255, 255), 1.1f);
            g.DrawPath(&lightRim, &bg);
        }

        float cy = h * 0.5f;
        Gdiplus::Color icCol = lightTheme ? Gdiplus::Color(a, 28, 30, 36) : Gdiplus::Color(a, 244, 245, 248);
        Gdiplus::SolidBrush icB(icCol);
        Gdiplus::Pen icP(icCol, 1.7f);
        icP.SetStartCap(Gdiplus::LineCapRound);
        icP.SetEndCap(Gdiplus::LineCapRound);

        if (mode == OsdMode::Volume) {
            Gdiplus::PointF pts[6] = {{16.5f, cy - 2.5f}, {20.0f, cy - 2.5f}, {23.5f, cy - 6.0f}, {23.5f, cy + 6.0f}, {20.0f, cy + 2.5f}, {16.5f, cy + 2.5f}};
            g.FillPolygon(&icB, pts, 6);
            if (muted || lvl <= 0.005f) {
                Gdiplus::Pen mp(Gdiplus::Color(a, 242, 75, 75), 1.8f);
                mp.SetStartCap(Gdiplus::LineCapRound);
                mp.SetEndCap(Gdiplus::LineCapRound);
                g.DrawLine(&mp, 26.5f, cy - 3.0f, 31.5f, cy + 3.0f);
                g.DrawLine(&mp, 31.5f, cy - 3.0f, 26.5f, cy + 3.0f);
            } else {
                if (lvl > 0.01f) g.DrawArc(&icP, 22.0f, cy - 3.5f, 6.5f, 7.0f, -50.0f, 100.0f);
                if (lvl > 0.45f) g.DrawArc(&icP, 20.5f, cy - 6.2f, 11.5f, 12.4f, -50.0f, 100.0f);
            }
        } else {
            g.FillEllipse(&icB, 20.6f, cy - 3.4f, 6.8f, 6.8f);
            for (int i = 0; i < 8; ++i) {
                float ang = i * 0.78539816f;
                g.DrawLine(&icP, 24.0f + std::cos(ang) * 5.4f, cy + std::sin(ang) * 5.4f, 24.0f + std::cos(ang) * 7.6f, cy + std::sin(ang) * 7.6f);
            }
        }

        float bL = 44.0f;
        float bR = s.showPercentage ? (w - 60.0f) : (w - 18.0f);
        float bW = std::max<float>(20.0f, bR - bL);
        float bH = 6.0f + hoverAnim * 2.0f;
        float bY = cy - bH * 0.5f;

        Gdiplus::GraphicsPath trk;
        AddPillPath(trk, bL, bY, bW, bH, bH * 0.5f);
        Gdiplus::SolidBrush trkB(lightTheme ? Gdiplus::Color(static_cast<BYTE>(vis * 42.0f), 0, 0, 0) : Gdiplus::Color(static_cast<BYTE>(vis * 58.0f), 255, 255, 255));
        g.FillPath(&trkB, &trk);

        float fillW = bW * ((mode == OsdMode::Volume && muted) ? 0.0f : std::clamp<float>(lvl, 0.0f, 1.0f));
        COLORREF ac = (lightTheme && s.isDefaultWhiteAccent) ? RGB(28, 30, 36) : s.accentColor;
        if (fillW >= 2.0f) {
            Gdiplus::GraphicsPath fl;
            AddPillPath(fl, bL, bY, std::max<float>(bH, fillW), bH, bH * 0.5f);
            Gdiplus::SolidBrush flB(Gdiplus::Color(a, GetRValue(ac), GetGValue(ac), GetBValue(ac)));
            g.FillPath(&flB, &fl);
            if (s.look == LookStyle::Liquid || s.look == LookStyle::Window) {
                g.SetClip(&fl);
                Gdiplus::SolidBrush gloss(Gdiplus::Color(static_cast<BYTE>(vis * 85.0f), 255, 255, 255));
                g.FillRectangle(&gloss, bL, bY, std::max<float>(bH, fillW), bH * 0.45f);
                g.ResetClip();
            }
        }

        if (hoverAnim > 0.05f) {
            float knobR = 5.5f + hoverAnim * 1.5f;
            float kx = bL + fillW;
            BYTE ka = static_cast<BYTE>(vis * hoverAnim * 255.0f);
            Gdiplus::SolidBrush kShadow(Gdiplus::Color(static_cast<BYTE>(ka * 0.35f), 0, 0, 0));
            g.FillEllipse(&kShadow, kx - knobR - 1.0f, cy - knobR, (knobR + 1.0f) * 2.0f, (knobR + 1.0f) * 2.0f);
            Gdiplus::SolidBrush kFill(lightTheme ? Gdiplus::Color(ka, 28, 30, 36) : Gdiplus::Color(ka, 255, 255, 255));
            g.FillEllipse(&kFill, kx - knobR, cy - knobR, knobR * 2.0f, knobR * 2.0f);
        }

        if (s.showPercentage) {
            wchar_t txt[16];
            bool isMuteTxt = (mode == OsdMode::Volume && muted);
            if (isMuteTxt) wcscpy_s(txt, L"Mute");
            else swprintf_s(txt, L"%d", static_cast<int>(std::round(lvl * 100.0f)));
            Gdiplus::Font font(L"Segoe UI", isMuteTxt ? 8.5f : 9.0f, Gdiplus::FontStyleBold, Gdiplus::UnitPoint);
            Gdiplus::SolidBrush txtB(lightTheme ? Gdiplus::Color(static_cast<BYTE>(vis * 235.0f), 24, 26, 32) : Gdiplus::Color(static_cast<BYTE>(vis * 235.0f), 242, 243, 247));
            Gdiplus::StringFormat fmt(Gdiplus::StringFormat::GenericTypographic());
            fmt.SetFormatFlags(fmt.GetFormatFlags() | Gdiplus::StringFormatFlagsNoWrap);
            fmt.SetAlignment(Gdiplus::StringAlignmentCenter);
            fmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
            Gdiplus::RectF tr(bR + 2.0f, 0.0f, (w - 6.0f) - (bR + 2.0f), static_cast<float>(h));
            g.DrawString(txt, -1, &font, tr, &fmt, &txtB);
        }
    }
    POINT dst = {x, y};
    POINT src = {0, 0};
    SIZE sz = {w, h};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(hwnd, sdc, &dst, &sz, mdc, &src, 0, &bf, ULW_ALPHA);
    SelectObject(mdc, old);
    DeleteObject(dib);
    DeleteDC(mdc);
    ReleaseDC(nullptr, sdc);
}

static DWORD WINAPI UiThreadProc(LPVOID) {
    for (int i = 0; i < 15 && !g_unloading.load(); ++i) {
        Sleep(100);
    }
    if (g_unloading.load()) return 0;

    g_uiStartTick = GetTickCount64();
    HRESULT hrCom = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    Gdiplus::GdiplusStartupInput gsi;
    ULONG_PTR tok = 0;
    if (Gdiplus::GdiplusStartup(&tok, &gsi, nullptr) != Gdiplus::Ok) {
        if (SUCCEEDED(hrCom)) CoUninitialize();
        return 0;
    }
    g_noiseBmp = CreateFrostGrainBitmap();

    IMMDeviceEnumerator* pEnum = nullptr;
    IMMDevice* pDev = nullptr;
    VolumeCallback* pCb = nullptr;
    if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&pEnum))) &&
        SUCCEEDED(pEnum->GetDefaultAudioEndpoint(eRender, eConsole, &pDev)) &&
        SUCCEEDED(pDev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&g_pVol)))) {
        pCb = new VolumeCallback();
        g_pVol->RegisterControlChangeNotify(pCb);
    }

    g_hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                             kPillClassName, L"", WS_POPUP, 0, 0, 276, 44, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    HPOWERNOTIFY hPwr = g_hwnd ? RegisterPowerSettingNotification(g_hwnd, &kGuidVideoBrightness, DEVICE_NOTIFY_WINDOW_HANDLE) : nullptr;
    if (g_hwnd) {
        if (RegisterShellHookWindow(g_hwnd)) g_wmShellHook = RegisterWindowMessageW(L"SHELLHOOK");
        RAWINPUTDEVICE rid = {0x0C, 0x01, RIDEV_INPUTSINK, g_hwnd};
        RegisterRawInputDevices(&rid, 1, sizeof(rid));
    }
    g_kbHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, GetModuleHandleW(nullptr), 0);

    float vis = 0.0f;
    float dispLvl = 0.5f;
    float curY = 14.0f;
    bool shown = false;
    EnforceNativeOsdState(GetSettingsCopy().suppressStockOsd);

    while (!g_unloading.load()) {
        if (!g_osdActive.load() && vis <= 0.005f && !g_isDragging) {
            if (shown) {
                ShowWindow(g_hwnd, SW_HIDE);
                shown = false;
                g_isHovering = false;
                g_hoverAnim = 0.0f;
            }
            MsgWaitForMultipleObjects(1, &g_wakeEvent, FALSE, INFINITE, QS_ALLINPUT);
        }
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (g_unloading.load()) break;

        AcquireSRWLockExclusive(&g_osdLock);
        if (g_isHovering || g_isDragging) g_lastTriggerTick = GetTickCount64();
        OsdMode mode = g_mode;
        float tgtLvl = g_targetLevel;
        bool muted = g_isMuted;
        ULONGLONG lastTick = g_lastTriggerTick;
        ReleaseSRWLockExclusive(&g_osdLock);

        ModSettings s = GetSettingsCopy();
        POINT origPt = {0, 0};
        HMONITOR hMon = MonitorFromPoint(origPt, MONITOR_DEFAULTTOPRIMARY);
        MONITORINFO mi = {};
        mi.cbSize = sizeof(mi);
        GetMonitorInfoW(hMon, &mi);

        if (s.suppressStockOsd) EnforceNativeOsdState(true);

        bool show = (GetTickCount64() - lastTick) < static_cast<ULONGLONG>(s.hideDelayMs) || g_isDragging;
        if (!show) g_osdActive.store(false);

        float tgtY = show ? ComputeTargetTopY(g_hwnd, mi, s) : static_cast<float>(s.topDistancePx);
        float tgtVis = show ? 1.0f : 0.0f;
        vis += (tgtVis - vis) * (show ? 0.30f : 0.22f);
        if (std::fabs(tgtVis - vis) < 0.01f) vis = tgtVis;

        float tgtHover = (g_isHovering || g_isDragging) ? 1.0f : 0.0f;
        g_hoverAnim += (tgtHover - g_hoverAnim) * 0.28f;

        int monW = mi.rcMonitor.right - mi.rcMonitor.left;
        int x = mi.rcMonitor.left + (monW - s.pillWidth) / 2;

        if (!shown && vis > 0.01f) {
            dispLvl = tgtLvl;
            curY = tgtY;
            g_sampledBg = SampleBackdropColor(x, mi.rcMonitor.top + static_cast<int>(std::round(tgtY)), s.pillWidth, s.pillHeight, mi.rcMonitor);
            ShowWindow(g_hwnd, SW_SHOWNOACTIVATE);
            shown = true;
        } else {
            dispLvl += (tgtLvl - dispLvl) * (g_isDragging ? 0.65f : 0.35f);
            curY += (tgtY - curY) * 0.28f;
        }

        if (shown && vis > 0.005f) {
            int y = mi.rcMonitor.top + static_cast<int>(std::round(curY)) - static_cast<int>(std::round((1.0f - vis) * 14.0f));
            RenderPillFrame(g_hwnd, x, y, s.pillWidth, s.pillHeight, mode, dispLvl, muted, vis, g_hoverAnim, s);
        }
        if (FAILED(DwmFlush())) Sleep(16);
    }

    if (g_kbHook) {
        UnhookWindowsHookEx(g_kbHook);
        g_kbHook = nullptr;
    }
    if (hPwr) UnregisterPowerSettingNotification(hPwr);
    if (g_hwnd) {
        DeregisterShellHookWindow(g_hwnd);
        DestroyWindow(g_hwnd);
        g_hwnd = nullptr;
    }
    EnforceNativeOsdState(false);
    if (g_pVol && pCb) {
        g_pVol->UnregisterControlChangeNotify(pCb);
        pCb->Release();
    }
    if (g_pVol) {
        g_pVol->Release();
        g_pVol = nullptr;
    }
    if (pDev) pDev->Release();
    if (pEnum) pEnum->Release();
    delete g_noiseBmp;
    g_noiseBmp = nullptr;
    Gdiplus::GdiplusShutdown(tok);
    if (SUCCEEDED(hrCom)) CoUninitialize();
    return 0;
}

BOOL Wh_ModInit() {
    g_modInitTick = GetTickCount64();
    LoadSettings();
    Wh_SetFunctionHook((void*)ShowWindow, (void*)ShowWindow_Hook, (void**)&ShowWindow_Original);
    Wh_SetFunctionHook((void*)SetWindowPos, (void*)SetWindowPos_Hook, (void**)&SetWindowPos_Original);
    Wh_SetFunctionHook((void*)DwmSetWindowAttribute, (void*)DwmSetWindowAttribute_Hook, (void**)&DwmSetWindowAttribute_Original);

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = PillWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kPillClassName;
    RegisterClassExW(&wc);

    g_unloading.store(false);
    g_osdActive.store(false);
    g_wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_uiThreadHandle = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, nullptr);
    g_brightnessThreadHandle = CreateThread(nullptr, 0, BrightnessThreadProc, nullptr, 0, nullptr);
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    EnforceNativeOsdState(GetSettingsCopy().suppressStockOsd);
    if (g_hwnd) PostMessageW(g_hwnd, WM_APP + 3, 0, 0);
}

void Wh_ModUninit() {
    g_unloading.store(true);
    if (g_wakeEvent) SetEvent(g_wakeEvent);

    if (g_brightnessThreadHandle) {
        WaitForSingleObject(g_brightnessThreadHandle, 500);
        CloseHandle(g_brightnessThreadHandle);
        g_brightnessThreadHandle = nullptr;
    }
    if (g_uiThreadHandle) {
        WaitForSingleObject(g_uiThreadHandle, 500);
        CloseHandle(g_uiThreadHandle);
        g_uiThreadHandle = nullptr;
    }
    if (g_wakeEvent) {
        CloseHandle(g_wakeEvent);
        g_wakeEvent = nullptr;
    }
    UnregisterClassW(kPillClassName, GetModuleHandleW(nullptr));
}

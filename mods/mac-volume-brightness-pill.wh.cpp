// ==WindhawkMod==
// @id              mac-volume-brightness-pill
// @name            Mac Volume & Brightness Pill
// @description     Interactive macOS-style glass pill for Volume and Brightness at the top of the screen that live-tracks visible top island pills, ignores hidden/click-through pill areas, and suppresses stock Windows sliders.
// @version         2.7.0
// @author          aloodevs28
// @github          https://github.com/aloodevs28
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdiplus -ldwmapi -lole32 -luuid -lgdi32 -luser32 -lshcore
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Mac Volume & Brightness Pill

An ultra-lightweight, interactive macOS-style glass pill OSD for Windows 11 **Volume** and **Brightness** that sits at the top-center of your primary display, suppresses the default Windows volume/brightness flyouts, and dynamically shifts below active top island pills.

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
  - Automatically shifts below a visible top island window/region when present, and returns to your exact **Distance from Top Edge (px)** when no top island is active, click-through (`WS_EX_TRANSPARENT`), or covered by an open window.
  - Supports negative pixel offsets for both **Distance from Top Edge (px)** and **Gap Below Top Pill (px)** to fine-tune tight layouts.
- **Selective Native Windows 11 Flyout Suppression:**
  - Hides the stock Windows 11 Volume and Brightness sliders (`HardwareConfirmator` OSD) across standard and high-DPI displays while leaving other indicators (such as Airplane Mode, Camera Privacy, Keyboard Backlight, Snap Layouts, and Task View) untouched.

---

## Settings Overview

- **Pill Look & Glass Material:** Switch live between *Liquid Glass*, *Smoked Glass*, *Acrylic*, *Mica*, *Window Glass*, and *Frosted Light*.
- **Bar Accent Color:** Choose *macOS White*, *Lava Orange*, *Ice Cyan*, *Mint Green*, or any custom hex color (`#RRGGBB`).
- **Distance from Top Edge (px):** Exact vertical position (`-200` to `400 px`) when no top pill is showing or when Live-Track is turned off.
- **Gap Below Top Pill when Visible (px):** Spacing (`-200` to `200 px`) below the bottom edge of an active top island pill.
- **Live-Track Top Island Pill / Track Desktop Clock Pill:** Control whether the OSD shifts below active top pills and whether it reacts to desktop-level clock pills when all apps are minimized.

---

## Known Notes

- **Brightness Keys at `0%` or `100%`:** To avoid hiding unrelated keyboard indicators (such as Airplane Mode or Camera Privacy), the native OSD is only suppressed when an actual volume or brightness level change occurs. Pressing Brightness Up when already at `100%` (or Down at `0%`) will display the stock Windows indicator.

---

## Comparison with Related Mods

- **Volume & Brightness OSD (`osd-custom-pill`):** Replaces the volume and brightness OSD with an animated pill at the bottom of the screen. **Mac Volume & Brightness Pill** is built around a top-center notch/island layout with focus-safe interactive mouse scrubbing, mouse-wheel fine control, clickable mute toggle, 6 backdrop-sampled optical glass materials, and live top-island window tracking.
- **Dynamic Island for Windows (`dynamic-island-for-windows`):** Replaces the top screen area with a persistent multi-widget island hub. This mod is an on-demand, auto-hiding Volume & Brightness OSD that stays completely hidden when idle and positions itself dynamically underneath active top-island mods without overlapping them.
- **macOS Volume HUD (`volu-macos-volume-hud`):** Supports center, top, or bottom placement, but handles audio volume only without brightness support, interactive slider scrubbing, or top-island collision tracking.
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
  $description: Exact top offset when no top pill is active or Live-Track is off. Supports negative values (e.g. -10).
- pillGapPx: 8
  $name: Gap Below Top Pill when Visible (px)
  $description: Offset below the bottom edge of the active top pill window when visible. Supports negative values (e.g. -10).
- autoTrackTopIsland: true
  $name: Live-Track Top Island Pill
  $description: Shifts below the top pill only when its window is actively visible on screen and returns to Distance from Top Edge otherwise.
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

#include <windhawk_utils.h>
#include <windows.h>
#include <windowsx.h>
#include <dwmapi.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <gdiplus.h>
#include <shellscalingapi.h>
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
#ifndef FILE_DEVICE_VIDEO
#define FILE_DEVICE_VIDEO 0x00000023
#endif
#ifndef IOCTL_VIDEO_QUERY_DISPLAY_BRIGHTNESS
#define IOCTL_VIDEO_QUERY_DISPLAY_BRIGHTNESS CTL_CODE(FILE_DEVICE_VIDEO, 0x126, METHOD_BUFFERED, FILE_ANY_ACCESS)
#endif
#ifndef IOCTL_VIDEO_SET_DISPLAY_BRIGHTNESS
#define IOCTL_VIDEO_SET_DISPLAY_BRIGHTNESS CTL_CODE(FILE_DEVICE_VIDEO, 0x127, METHOD_BUFFERED, FILE_ANY_ACCESS)
#endif

static const GUID kGuidVideoBrightness = {
    0xaded5e82, 0xb909, 0x4619, {0x99, 0x49, 0xf5, 0xd7, 0x1d, 0xac, 0x0b, 0xcb}
};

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
static std::atomic<ULONGLONG> g_lastBrightnessTick{0};
static std::atomic<int> g_lastKnownBrightness{-1};
static std::atomic<DWORD> g_confirmatorTid{0};
static std::atomic<HWND> g_nativeOsdHwnd{nullptr};
static std::atomic<bool> g_osdActive{false};
static std::atomic<bool> g_unloading{false};

static HANDLE g_stopEvent = nullptr;
static HANDLE g_wakeEvent = nullptr;
static HANDLE g_uiThreadHandle = nullptr;

static HWND g_hwnd = nullptr;
static HWND g_islandHwnd = nullptr;
static UINT g_wmShellHook = 0;
static IAudioEndpointVolume* g_pVol = nullptr;

static bool g_isHovering = false;
static bool g_isDragging = false;
static float g_hoverAnim = 0.0f;
static float g_dpiScale = 1.0f;
static COLORREF g_sampledBg = RGB(36, 40, 48);
static Gdiplus::Bitmap* g_noiseBmp = nullptr;
static const wchar_t* kPillClassName = L"WH_MacVolBrightPill_v27";

static COLORREF ParseHexColor(PCWSTR hex, COLORREF fallback) {
    if (!hex) return fallback;
    if (hex[0] == L'#') hex++;
    if (wcslen(hex) != 6) return fallback;
    wchar_t* end = nullptr;
    unsigned long val = wcstoul(hex, &end, 16);
    if (!end || *end != L'\0') return fallback;
    return RGB((val >> 16) & 0xFF, (val >> 8) & 0xFF, val & 0xFF);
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

    auto style = WindhawkUtils::StringSetting::make(L"lookStyle");
    PCWSTR styleStr = style.get();
    if (wcscmp(styleStr, L"smoked") == 0) s.look = LookStyle::Smoked;
    else if (wcscmp(styleStr, L"acrylic") == 0) s.look = LookStyle::Acrylic;
    else if (wcscmp(styleStr, L"mica") == 0) s.look = LookStyle::Mica;
    else if (wcscmp(styleStr, L"window") == 0) s.look = LookStyle::Window;
    else if (wcscmp(styleStr, L"frosted") == 0) s.look = LookStyle::Frosted;
    else s.look = LookStyle::Liquid;

    auto preset = WindhawkUtils::StringSetting::make(L"accentPreset");
    PCWSTR presetStr = preset.get();
    s.isDefaultWhiteAccent = false;
    if (wcscmp(presetStr, L"orange") == 0) {
        s.accentColor = RGB(255, 90, 31);
    } else if (wcscmp(presetStr, L"cyan") == 0) {
        s.accentColor = RGB(56, 189, 248);
    } else if (wcscmp(presetStr, L"green") == 0) {
        s.accentColor = RGB(52, 211, 153);
    } else if (wcscmp(presetStr, L"custom") == 0) {
        auto hex = WindhawkUtils::StringSetting::make(L"customAccentHex");
        s.accentColor = ParseHexColor(hex.get(), RGB(255, 255, 255));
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
// DPI Helpers & Laptop Backlight I/O
// ============================================================================
static int GetPrimaryDpi() {
    HDC sdc = GetDC(nullptr);
    int dpi = sdc ? GetDeviceCaps(sdc, LOGPIXELSX) : 96;
    if (sdc) ReleaseDC(nullptr, sdc);
    return dpi > 0 ? dpi : 96;
}

static int GetMonitorEffectiveDpi(HMONITOR hMon) {
    if (hMon) {
        UINT dpiX = 96;
        UINT dpiY = 96;
        if (SUCCEEDED(GetDpiForMonitor(hMon, MDT_EFFECTIVE_DPI, &dpiX, &dpiY)) && dpiX > 0) {
            return static_cast<int>(dpiX);
        }
    }
    return GetPrimaryDpi();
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

static bool SetLaptopBrightness(int pct) {
    pct = std::clamp<int>(pct, 0, 100);
    HANDLE h = CreateFileW(L"\\\\.\\LCD", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    DISPLAY_BRIGHTNESS_DATA d = {3, static_cast<UCHAR>(pct), static_cast<UCHAR>(pct)};
    DWORD ret = 0;
    BOOL ok = DeviceIoControl(h, IOCTL_VIDEO_SET_DISPLAY_BRIGHTNESS, &d, sizeof(d), nullptr, 0, &ret, nullptr);
    CloseHandle(h);
    return ok != FALSE;
}

// ============================================================================
// Selective Windows 11 Native OSD Suppression (Volume & Brightness Only)
// ============================================================================
static bool IsHardwareConfirmatorThread(DWORD tid) {
    if (!tid) return false;
    DWORD cached = g_confirmatorTid.load();
    if (cached != 0 && tid == cached) return true;

    HANDLE hThread = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, tid);
    if (!hThread) return false;
    PWSTR desc = nullptr;
    bool match = false;
    if (SUCCEEDED(GetThreadDescription(hThread, &desc)) && desc) {
        match = (wcscmp(desc, L"HardwareConfirmator") == 0);
        LocalFree(desc);
    }
    CloseHandle(hThread);
    if (match) {
        g_confirmatorTid.store(tid);
    }
    return match;
}

static bool IsWin11HardwareOsd(HWND hWnd, int w, int h) {
    if (g_unloading.load() || !hWnd || !IsWindow(hWnd)) return false;
    if ((GetTickCount64() - g_modInitTick) < 2500) return false;

    wchar_t cls[64] = {};
    if (GetClassNameW(hWnd, cls, 64) == 0 || wcscmp(cls, L"XamlExplorerHostIslandWindow") != 0) {
        return false;
    }

    int dpi = GetPrimaryDpi();
    int minW = MulDiv(180, dpi, 96);
    int maxW = MulDiv(460, dpi, 96);
    int minH = MulDiv(40, dpi, 96);
    int maxH = MulDiv(140, dpi, 96);
    if (w < minW || w > maxW || h < minH || h > maxH) {
        return false;
    }

    DWORD pid = 0;
    DWORD tid = GetWindowThreadProcessId(hWnd, &pid);
    if (pid != GetCurrentProcessId()) return false;
    if (!IsHardwareConfirmatorThread(tid)) return false;

    g_nativeOsdHwnd.store(hWnd);
    return true;
}

// Suppresses the native OSD only when a confirmed volume or brightness change occurred;
// unrelated indicators (airplane mode, camera privacy, keyboard backlight) remain visible.
static bool HandleNativeOsdAttempt() {
    if (g_unloading.load()) return false;
    ModSettings s = GetSettingsCopy();
    ULONGLONG now = GetTickCount64();

    bool recentVolume = (now - g_lastVolumeTick.load()) <= 250;
    if (recentVolume) {
        return s.suppressStockOsd && s.enableVolume;
    }

    bool recentBrightness = (now - g_lastBrightnessTick.load()) <= 250;
    if (!recentBrightness) {
        int curr = QueryLaptopBrightness();
        int prev = g_lastKnownBrightness.load();
        if (curr >= 0 && prev >= 0 && curr != prev) {
            g_lastKnownBrightness.store(curr);
            g_lastBrightnessTick.store(now);
            recentBrightness = true;
            if (g_hwnd && s.enableBrightness) {
                PostMessageW(g_hwnd, WM_APP + 2, static_cast<WPARAM>(curr), 0);
            }
        }
    }

    if (recentBrightness) {
        return s.suppressStockOsd && s.enableBrightness;
    }

    return false;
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
        if (GetWindowRect(hWnd, &rc) && IsWin11HardwareOsd(hWnd, rc.right - rc.left, rc.bottom - rc.top)) {
            if (HandleNativeOsdAttempt()) {
                return ShowWindow_Original(hWnd, SW_HIDE);
            }
        }
    }
    return ShowWindow_Original(hWnd, nCmdShow);
}

static BOOL WINAPI SetWindowPos_Hook(HWND hWnd, HWND hAfter, int X, int Y, int cx, int cy, UINT uFlags) {
    if (!g_unloading.load() && (uFlags & SWP_SHOWWINDOW)) {
        RECT rc = {};
        if (GetWindowRect(hWnd, &rc)) {
            int w = (uFlags & SWP_NOSIZE) ? (rc.right - rc.left) : cx;
            int h = (uFlags & SWP_NOSIZE) ? (rc.bottom - rc.top) : cy;
            if (IsWin11HardwareOsd(hWnd, w, h) && HandleNativeOsdAttempt()) {
                uFlags = (uFlags & ~SWP_SHOWWINDOW) | SWP_HIDEWINDOW;
            }
        }
    }
    return SetWindowPos_Original(hWnd, hAfter, X, Y, cx, cy, uFlags);
}

static HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd, DWORD attr, LPCVOID pv, DWORD cb) {
    if (!g_unloading.load() && attr == DWMWA_CLOAK && pv && cb >= sizeof(BOOL)) {
        BOOL cloakVal = *reinterpret_cast<const BOOL*>(pv);
        if (!cloakVal) {
            RECT rc = {};
            if (GetWindowRect(hwnd, &rc) && IsWin11HardwareOsd(hwnd, rc.right - rc.left, rc.bottom - rc.top)) {
                if (HandleNativeOsdAttempt()) {
                    BOOL forceCloak = TRUE;
                    return DwmSetWindowAttribute_Original(hwnd, attr, &forceCloak, sizeof(forceCloak));
                }
            }
        }
    }
    return DwmSetWindowAttribute_Original(hwnd, attr, pv, cb);
}

// ============================================================================
// Live Top Island Tracking (Non-Blocking Geometry + Z-Order Occlusion Check)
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

static bool ProbeIslandVisualBottom(HWND hwnd, HWND selfHwnd, const RECT& monRect, bool allowDesktopClock, float dpiScale, int* outVisualBottomFromTop) {
    if (g_unloading.load()) return false;

    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (ex & WS_EX_TRANSPARENT) return false;

    RECT extRc = {};
    if (!GetExactWindowRect(hwnd, &extRc)) return false;

    RECT rgnBox = {};
    int rgnType = GetWindowRgnBox(hwnd, &rgnBox);
    if (rgnType == NULLREGION) return false;
    if (rgnType == SIMPLEREGION || rgnType == COMPLEXREGION) {
        RECT wndRc = {};
        if (GetWindowRect(hwnd, &wndRc)) {
            extRc.left = wndRc.left + rgnBox.left;
            extRc.top = wndRc.top + rgnBox.top;
            extRc.right = wndRc.left + rgnBox.right;
            extRc.bottom = wndRc.top + rgnBox.bottom;
        }
    }

    int visualBottom = extRc.bottom - monRect.top;
    int minVisibleH = static_cast<int>(std::round(18.0f * dpiScale));
    int clockPillMaxH = static_cast<int>(std::round(56.0f * dpiScale));

    if (visualBottom <= minVisibleH) return false;
    if (!allowDesktopClock && visualBottom <= clockPillMaxH && IsDesktopHomeFocused()) return false;

    int monCenterX = (monRect.left + monRect.right) / 2;
    if (IsTopPillOccluded(hwnd, selfHwnd, extRc, monCenterX)) return false;

    *outVisualBottomFromTop = visualBottom;
    return true;
}

static float ComputeTargetTopY(HWND selfHwnd, const MONITORINFO& mi, const ModSettings& s, float dpiScale) {
    float baseTop = s.topDistancePx * dpiScale;
    if (!s.autoTrackTopIsland) return baseTop;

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

    if (!g_islandHwnd) return baseTop;

    if (now - s_lastProbeTick >= 75) {
        s_lastProbeTick = now;
        int visBottom = 0;
        s_cachedPillShowing = ProbeIslandVisualBottom(g_islandHwnd, selfHwnd, mi.rcMonitor, s.trackDesktopClockPill, dpiScale, &visBottom);
        s_cachedVisualBottom = visBottom;
    }

    if (!s_cachedPillShowing) return baseTop;
    return static_cast<float>(s_cachedVisualBottom) + (s.pillGapPx * dpiScale);
}

// ============================================================================
// Triggers, Interactive Mouse Controls & Audio Device Switch Notification
// ============================================================================
static void TriggerOsd(OsdMode mode, float level, bool muted) {
    if (g_unloading.load()) return;
    ModSettings s = GetSettingsCopy();
    if (mode == OsdMode::Volume && !s.enableVolume) return;
    if (mode == OsdMode::Brightness && !s.enableBrightness) return;

    ULONGLONG now = GetTickCount64();
    if (mode == OsdMode::Volume) {
        g_lastVolumeTick.store(now);
    } else {
        g_lastBrightnessTick.store(now);
    }

    if (s.suppressStockOsd) {
        HWND nativeHwnd = g_nativeOsdHwnd.load();
        if (nativeHwnd && IsWindow(nativeHwnd) && IsWindowVisible(nativeHwnd)) {
            ShowWindowAsync(nativeHwnd, SW_HIDE);
        }
    }

    AcquireSRWLockExclusive(&g_osdLock);
    g_mode = mode;
    g_targetLevel = std::clamp<float>(level, 0.0f, 1.0f);
    g_isMuted = muted;
    g_lastTriggerTick = now;
    ReleaseSRWLockExclusive(&g_osdLock);

    g_osdActive.store(true);
    if (g_wakeEvent) SetEvent(g_wakeEvent);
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
        if (SetLaptopBrightness(pct)) {
            g_lastKnownBrightness.store(pct);
            TriggerOsd(OsdMode::Brightness, pct / 100.0f, false);
        }
    }
}

static void ApplySliderClickX(int clientX) {
    ModSettings s = GetSettingsCopy();
    float scale = g_dpiScale;
    float scaledW = s.pillWidth * scale;
    float bL = 44.0f * scale;
    float bR = s.showPercentage ? (scaledW - 60.0f * scale) : (scaledW - 18.0f * scale);
    float bW = std::max<float>(20.0f * scale, bR - bL);
    float frac = std::clamp<float>((static_cast<float>(clientX) - bL) / bW, 0.0f, 1.0f);
    SetInteractiveLevel(frac);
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
        if (p && !g_unloading.load()) {
            TriggerOsd(OsdMode::Volume, p->fMasterVolume, p->bMuted != FALSE);
        }
        return S_OK;
    }
};

class DeviceNotificationClient final : public IMMNotificationClient {
    std::atomic<LONG> m_ref{1};
public:
    ULONG STDMETHODCALLTYPE AddRef() override { return ++m_ref; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG r = --m_ref;
        if (r == 0) delete this;
        return r;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (riid == IID_IUnknown || riid == __uuidof(IMMNotificationClient)) {
            *ppv = static_cast<IMMNotificationClient*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR) override {
        if (flow == eRender && role == eConsole && !g_unloading.load()) {
            if (g_hwnd) PostMessageW(g_hwnd, WM_APP + 4, 0, 0);
            if (g_wakeEvent) SetEvent(g_wakeEvent);
        }
        return S_OK;
    }
};

static IMMDeviceEnumerator* g_pEnum = nullptr;
static VolumeCallback* g_pVolCb = nullptr;

static void RebindDefaultAudioEndpoint(bool refreshIfActive) {
    if (g_pVol) {
        if (g_pVolCb) g_pVol->UnregisterControlChangeNotify(g_pVolCb);
        g_pVol->Release();
        g_pVol = nullptr;
    }
    if (!g_pEnum) return;

    IMMDevice* pDev = nullptr;
    if (SUCCEEDED(g_pEnum->GetDefaultAudioEndpoint(eRender, eConsole, &pDev)) && pDev) {
        if (SUCCEEDED(pDev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&g_pVol))) && g_pVol) {
            if (g_pVolCb) g_pVol->RegisterControlChangeNotify(g_pVolCb);
            if (refreshIfActive && g_osdActive.load()) {
                AcquireSRWLockShared(&g_osdLock);
                OsdMode m = g_mode;
                ReleaseSRWLockShared(&g_osdLock);
                if (m == OsdMode::Volume) {
                    float lvl = 0.0f;
                    BOOL muted = FALSE;
                    if (SUCCEEDED(g_pVol->GetMasterVolumeLevelScalar(&lvl))) {
                        g_pVol->GetMute(&muted);
                        TriggerOsd(OsdMode::Volume, lvl, muted != FALSE);
                    }
                }
            }
        }
        pDev->Release();
    }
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

        int iconHitMaxX = static_cast<int>(std::round(40.0f * g_dpiScale));
        if (x < iconHitMaxX && mode == OsdMode::Volume && g_pVol) {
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
        int curr = static_cast<int>(wParam);
        if (curr >= 0 && curr <= 100) {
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

    if (msg == WM_APP + 4) {
        RebindDefaultAudioEndpoint(true);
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
                g_lastKnownBrightness.store(val);
                TriggerOsd(OsdMode::Brightness, val / 100.0f, false);
            }
        }
        return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ============================================================================
// 6-Material DPI-Aware Glass Renderer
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

static void RenderPillFrame(
    HWND hwnd, int x, int y, int w, int h, float scale,
    OsdMode mode, float lvl, bool muted, float vis, float hoverAnim, const ModSettings& s
) {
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
        float pad = 1.5f * scale;
        float pw = w - 3.0f * scale;
        float ph = h - 3.0f * scale;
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
            Gdiplus::LinearGradientBrush base(
                Gdiplus::PointF(0, pad), Gdiplus::PointF(0, pad + ph),
                Gdiplus::Color(op, lr, lg, lb),
                Gdiplus::Color(static_cast<BYTE>(std::min<float>(255.0f, op * 1.12f)), lr / 2, lg / 2, lb / 2)
            );
            g.FillPath(&base, &bg);
            g.SetClip(&bg);
            Gdiplus::LinearGradientBrush dome(
                Gdiplus::PointF(0, pad), Gdiplus::PointF(0, pad + ph * 0.50f),
                Gdiplus::Color(static_cast<BYTE>(vis * 95.0f), 255, 255, 255),
                Gdiplus::Color(0, 255, 255, 255)
            );
            g.FillEllipse(&dome, pad + 6.0f * scale, pad - ph * 0.25f, pw - 12.0f * scale, ph * 0.85f);
            Gdiplus::LinearGradientBrush bounce(
                Gdiplus::PointF(0, pad + ph * 0.65f), Gdiplus::PointF(0, pad + ph),
                Gdiplus::Color(0, 210, 240, 255),
                Gdiplus::Color(static_cast<BYTE>(vis * 48.0f), 210, 240, 255)
            );
            g.FillRectangle(&bounce, pad, pad + ph * 0.65f, pw, ph * 0.35f);
            g.ResetClip();
            Gdiplus::Pen outerRim(Gdiplus::Color(static_cast<BYTE>(vis * 165.0f), 255, 255, 255), 1.15f * scale);
            g.DrawPath(&outerRim, &bg);
            Gdiplus::GraphicsPath inner;
            AddPillPath(inner, pad + 1.2f * scale, pad + 1.2f * scale, pw - 2.4f * scale, ph - 2.4f * scale, rad - 1.2f * scale);
            Gdiplus::Pen innerRim(Gdiplus::Color(static_cast<BYTE>(vis * 52.0f), 200, 235, 255), 1.0f * scale);
            g.DrawPath(&innerRim, &inner);
        } else if (s.look == LookStyle::Smoked) {
            BYTE op = static_cast<BYTE>(vis * std::max<int>(s.glassOpacity, 224));
            Gdiplus::LinearGradientBrush base(
                Gdiplus::PointF(0, pad), Gdiplus::PointF(0, pad + ph),
                Gdiplus::Color(op, 18, 19, 23), Gdiplus::Color(op, 10, 11, 14)
            );
            g.FillPath(&base, &bg);
            Gdiplus::Pen darkOuter(Gdiplus::Color(static_cast<BYTE>(vis * 180.0f), 4, 4, 6), 1.2f * scale);
            g.DrawPath(&darkOuter, &bg);
            Gdiplus::GraphicsPath inner;
            AddPillPath(inner, pad + 1.0f * scale, pad + 1.0f * scale, pw - 2.0f * scale, ph - 2.0f * scale, rad - 1.0f * scale);
            Gdiplus::Pen innerBevel(Gdiplus::Color(static_cast<BYTE>(vis * 42.0f), 255, 255, 255), 1.0f * scale);
            g.DrawPath(&innerBevel, &inner);
        } else if (s.look == LookStyle::Acrylic) {
            BYTE op = static_cast<BYTE>(vis * std::clamp<int>(s.glassOpacity - 15, 130, 220));
            Gdiplus::LinearGradientBrush base(
                Gdiplus::PointF(0, pad), Gdiplus::PointF(0, pad + ph),
                Gdiplus::Color(op, 48, 55, 68), Gdiplus::Color(op, 30, 35, 44)
            );
            g.FillPath(&base, &bg);
            if (g_noiseBmp) {
                Gdiplus::TextureBrush grain(g_noiseBmp);
                g.FillPath(&grain, &bg);
            }
            Gdiplus::Pen rim(Gdiplus::Color(static_cast<BYTE>(vis * 92.0f), 225, 235, 255), 1.0f * scale);
            g.DrawPath(&rim, &bg);
        } else if (s.look == LookStyle::Mica) {
            BYTE op = static_cast<BYTE>(vis * std::max<int>(s.glassOpacity, 222));
            Gdiplus::SolidBrush base(
                Gdiplus::Color(op, (bgR * 36 + 34 * 64) / 100, (bgG * 36 + 35 * 64) / 100, (bgB * 36 + 42 * 64) / 100)
            );
            g.FillPath(&base, &bg);
            Gdiplus::Pen softRim(Gdiplus::Color(static_cast<BYTE>(vis * 46.0f), 255, 255, 255), 1.0f * scale);
            g.DrawPath(&softRim, &bg);
        } else if (s.look == LookStyle::Window) {
            BYTE op = static_cast<BYTE>(vis * std::min<int>(s.glassOpacity, 142));
            Gdiplus::LinearGradientBrush base(
                Gdiplus::PointF(0, pad), Gdiplus::PointF(0, pad + ph),
                Gdiplus::Color(op, 38, 72, 108), Gdiplus::Color(op, 18, 36, 56)
            );
            g.FillPath(&base, &bg);
            g.SetClip(&bg);
            Gdiplus::LinearGradientBrush aeroBand(
                Gdiplus::PointF(0, pad), Gdiplus::PointF(0, pad + ph * 0.47f),
                Gdiplus::Color(static_cast<BYTE>(vis * 65.0f), 230, 248, 255),
                Gdiplus::Color(static_cast<BYTE>(vis * 18.0f), 200, 238, 255)
            );
            g.FillRectangle(&aeroBand, pad, pad, pw, ph * 0.47f);
            g.ResetClip();
            Gdiplus::Pen darkHairline(Gdiplus::Color(static_cast<BYTE>(vis * 140.0f), 8, 20, 34), 1.2f * scale);
            g.DrawPath(&darkHairline, &bg);
            Gdiplus::GraphicsPath inner;
            AddPillPath(inner, pad + 1.1f * scale, pad + 1.1f * scale, pw - 2.2f * scale, ph - 2.2f * scale, rad - 1.1f * scale);
            Gdiplus::Pen icyInner(Gdiplus::Color(static_cast<BYTE>(vis * 145.0f), 200, 242, 255), 1.0f * scale);
            g.DrawPath(&icyInner, &inner);
        } else {
            BYTE op = static_cast<BYTE>(vis * std::max<int>(s.glassOpacity, 222));
            Gdiplus::LinearGradientBrush base(
                Gdiplus::PointF(0, pad), Gdiplus::PointF(0, pad + ph),
                Gdiplus::Color(op, 250, 251, 254), Gdiplus::Color(op, 232, 236, 243)
            );
            g.FillPath(&base, &bg);
            if (g_noiseBmp) {
                Gdiplus::TextureBrush grain(g_noiseBmp);
                g.FillPath(&grain, &bg);
            }
            Gdiplus::Pen lightRim(Gdiplus::Color(static_cast<BYTE>(vis * 210.0f), 255, 255, 255), 1.1f * scale);
            g.DrawPath(&lightRim, &bg);
        }

        float cy = h * 0.5f;
        Gdiplus::Color icCol = lightTheme ? Gdiplus::Color(a, 28, 30, 36) : Gdiplus::Color(a, 244, 245, 248);
        Gdiplus::SolidBrush icB(icCol);
        Gdiplus::Pen icP(icCol, 1.7f * scale);
        icP.SetStartCap(Gdiplus::LineCapRound);
        icP.SetEndCap(Gdiplus::LineCapRound);

        if (mode == OsdMode::Volume) {
            Gdiplus::PointF pts[6] = {
                {16.5f * scale, cy - 2.5f * scale},
                {20.0f * scale, cy - 2.5f * scale},
                {23.5f * scale, cy - 6.0f * scale},
                {23.5f * scale, cy + 6.0f * scale},
                {20.0f * scale, cy + 2.5f * scale},
                {16.5f * scale, cy + 2.5f * scale}
            };
            g.FillPolygon(&icB, pts, 6);
            if (muted || lvl <= 0.005f) {
                Gdiplus::Pen mp(Gdiplus::Color(a, 242, 75, 75), 1.8f * scale);
                mp.SetStartCap(Gdiplus::LineCapRound);
                mp.SetEndCap(Gdiplus::LineCapRound);
                g.DrawLine(&mp, 26.5f * scale, cy - 3.0f * scale, 31.5f * scale, cy + 3.0f * scale);
                g.DrawLine(&mp, 31.5f * scale, cy - 3.0f * scale, 26.5f * scale, cy + 3.0f * scale);
            } else {
                if (lvl > 0.01f) {
                    g.DrawArc(&icP, 22.0f * scale, cy - 3.5f * scale, 6.5f * scale, 7.0f * scale, -50.0f, 100.0f);
                }
                if (lvl > 0.45f) {
                    g.DrawArc(&icP, 20.5f * scale, cy - 6.2f * scale, 11.5f * scale, 12.4f * scale, -50.0f, 100.0f);
                }
            }
        } else {
            g.FillEllipse(&icB, 20.6f * scale, cy - 3.4f * scale, 6.8f * scale, 6.8f * scale);
            for (int i = 0; i < 8; ++i) {
                float ang = i * 0.78539816f;
                float x1 = (24.0f + std::cos(ang) * 5.4f) * scale;
                float y1 = cy + std::sin(ang) * 5.4f * scale;
                float x2 = (24.0f + std::cos(ang) * 7.6f) * scale;
                float y2 = cy + std::sin(ang) * 7.6f * scale;
                g.DrawLine(&icP, x1, y1, x2, y2);
            }
        }

        float bL = 44.0f * scale;
        float bR = s.showPercentage ? (w - 60.0f * scale) : (w - 18.0f * scale);
        float bW = std::max<float>(20.0f * scale, bR - bL);
        float bH = (6.0f + hoverAnim * 2.0f) * scale;
        float bY = cy - bH * 0.5f;

        Gdiplus::GraphicsPath trk;
        AddPillPath(trk, bL, bY, bW, bH, bH * 0.5f);
        Gdiplus::SolidBrush trkB(
            lightTheme
                ? Gdiplus::Color(static_cast<BYTE>(vis * 42.0f), 0, 0, 0)
                : Gdiplus::Color(static_cast<BYTE>(vis * 58.0f), 255, 255, 255)
        );
        g.FillPath(&trkB, &trk);

        float fillW = bW * ((mode == OsdMode::Volume && muted) ? 0.0f : std::clamp<float>(lvl, 0.0f, 1.0f));
        COLORREF ac = (lightTheme && s.isDefaultWhiteAccent) ? RGB(28, 30, 36) : s.accentColor;
        if (fillW >= 2.0f * scale) {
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
            float knobR = (5.5f + hoverAnim * 1.5f) * scale;
            float kx = bL + fillW;
            BYTE ka = static_cast<BYTE>(vis * hoverAnim * 255.0f);
            Gdiplus::SolidBrush kShadow(Gdiplus::Color(static_cast<BYTE>(ka * 0.35f), 0, 0, 0));
            g.FillEllipse(&kShadow, kx - knobR - 1.0f * scale, cy - knobR, (knobR + 1.0f * scale) * 2.0f, (knobR + 1.0f * scale) * 2.0f);
            Gdiplus::SolidBrush kFill(lightTheme ? Gdiplus::Color(ka, 28, 30, 36) : Gdiplus::Color(ka, 255, 255, 255));
            g.FillEllipse(&kFill, kx - knobR, cy - knobR, knobR * 2.0f, knobR * 2.0f);
        }

        if (s.showPercentage) {
            wchar_t txt[16];
            bool isMuteTxt = (mode == OsdMode::Volume && muted);
            if (isMuteTxt) {
                wcscpy_s(txt, L"Mute");
            } else {
                swprintf_s(txt, L"%d", static_cast<int>(std::round(lvl * 100.0f)));
            }
            float fontPx = (isMuteTxt ? 11.5f : 12.0f) * scale;
            Gdiplus::Font font(L"Segoe UI", fontPx, Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
            Gdiplus::SolidBrush txtB(
                lightTheme
                    ? Gdiplus::Color(static_cast<BYTE>(vis * 235.0f), 24, 26, 32)
                    : Gdiplus::Color(static_cast<BYTE>(vis * 235.0f), 242, 243, 247)
            );
            Gdiplus::StringFormat fmt(Gdiplus::StringFormat::GenericTypographic());
            fmt.SetFormatFlags(fmt.GetFormatFlags() | Gdiplus::StringFormatFlagsNoWrap);
            fmt.SetAlignment(Gdiplus::StringAlignmentCenter);
            fmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
            Gdiplus::RectF tr(bR + 2.0f * scale, 0.0f, (w - 6.0f * scale) - (bR + 2.0f * scale), static_cast<float>(h));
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
    if (g_stopEvent) {
        if (WaitForSingleObject(g_stopEvent, 1500) == WAIT_OBJECT_0) return 0;
    }
    if (g_unloading.load()) return 0;

    g_uiStartTick = GetTickCount64();
    g_lastKnownBrightness.store(QueryLaptopBrightness());
    HRESULT hrCom = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    Gdiplus::GdiplusStartupInput gsi;
    ULONG_PTR tok = 0;
    if (Gdiplus::GdiplusStartup(&tok, &gsi, nullptr) != Gdiplus::Ok) {
        if (SUCCEEDED(hrCom)) CoUninitialize();
        return 0;
    }
    g_noiseBmp = CreateFrostGrainBitmap();

    DeviceNotificationClient* pDevNotify = nullptr;
    if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&g_pEnum))) && g_pEnum) {
        pDevNotify = new DeviceNotificationClient();
        g_pEnum->RegisterEndpointNotificationCallback(pDevNotify);
        g_pVolCb = new VolumeCallback();
        RebindDefaultAudioEndpoint(false);
    }

    g_hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kPillClassName, L"", WS_POPUP, 0, 0, 276, 44, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr
    );
    HPOWERNOTIFY hPwr = g_hwnd ? RegisterPowerSettingNotification(g_hwnd, &kGuidVideoBrightness, DEVICE_NOTIFY_WINDOW_HANDLE) : nullptr;
    if (g_hwnd && RegisterShellHookWindow(g_hwnd)) {
        g_wmShellHook = RegisterWindowMessageW(L"SHELLHOOK");
    }

    float vis = 0.0f;
    float dispLvl = 0.5f;
    float curY = 14.0f;
    bool shown = false;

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

        float scale = static_cast<float>(GetMonitorEffectiveDpi(hMon)) / 96.0f;
        g_dpiScale = scale;

        int scaledW = static_cast<int>(std::round(s.pillWidth * scale));
        int scaledH = static_cast<int>(std::round(s.pillHeight * scale));

        bool show = (GetTickCount64() - lastTick) < static_cast<ULONGLONG>(s.hideDelayMs) || g_isDragging;
        if (!show) g_osdActive.store(false);

        float tgtY = show ? ComputeTargetTopY(g_hwnd, mi, s, scale) : (s.topDistancePx * scale);
        float tgtVis = show ? 1.0f : 0.0f;
        vis += (tgtVis - vis) * (show ? 0.30f : 0.22f);
        if (std::fabs(tgtVis - vis) < 0.01f) vis = tgtVis;

        float tgtHover = (g_isHovering || g_isDragging) ? 1.0f : 0.0f;
        g_hoverAnim += (tgtHover - g_hoverAnim) * 0.28f;

        int monW = mi.rcMonitor.right - mi.rcMonitor.left;
        int x = mi.rcMonitor.left + (monW - scaledW) / 2;

        if (!shown && vis > 0.01f) {
            dispLvl = tgtLvl;
            curY = tgtY;
            g_sampledBg = SampleBackdropColor(
                x, mi.rcMonitor.top + static_cast<int>(std::round(tgtY)), scaledW, scaledH, mi.rcMonitor
            );
            ShowWindow(g_hwnd, SW_SHOWNOACTIVATE);
            shown = true;
        } else {
            dispLvl += (tgtLvl - dispLvl) * (g_isDragging ? 0.65f : 0.35f);
            curY += (tgtY - curY) * 0.28f;
        }

        if (shown && vis > 0.005f) {
            int y = mi.rcMonitor.top + static_cast<int>(std::round(curY)) - static_cast<int>(std::round((1.0f - vis) * 14.0f * scale));
            RenderPillFrame(g_hwnd, x, y, scaledW, scaledH, scale, mode, dispLvl, muted, vis, g_hoverAnim, s);
        }
        if (FAILED(DwmFlush())) Sleep(16);
    }

    if (hPwr) UnregisterPowerSettingNotification(hPwr);
    if (g_hwnd) {
        DeregisterShellHookWindow(g_hwnd);
        DestroyWindow(g_hwnd);
        g_hwnd = nullptr;
    }
    if (g_pVol) {
        if (g_pVolCb) g_pVol->UnregisterControlChangeNotify(g_pVolCb);
        g_pVol->Release();
        g_pVol = nullptr;
    }
    if (g_pVolCb) {
        g_pVolCb->Release();
        g_pVolCb = nullptr;
    }
    if (g_pEnum) {
        if (pDevNotify) g_pEnum->UnregisterEndpointNotificationCallback(pDevNotify);
        g_pEnum->Release();
        g_pEnum = nullptr;
    }
    if (pDevNotify) pDevNotify->Release();

    delete g_noiseBmp;
    g_noiseBmp = nullptr;
    Gdiplus::GdiplusShutdown(tok);
    if (SUCCEEDED(hrCom)) CoUninitialize();
    return 0;
}

BOOL Wh_ModInit() {
    g_modInitTick = GetTickCount64();
    LoadSettings();
    WindhawkUtils::SetFunctionHook(ShowWindow, ShowWindow_Hook, &ShowWindow_Original);
    WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook, &SetWindowPos_Original);
    WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute, DwmSetWindowAttribute_Hook, &DwmSetWindowAttribute_Original);

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = PillWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kPillClassName;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"RegisterClassExW failed: %u", GetLastError());
        return FALSE;
    }

    g_unloading.store(false);
    g_osdActive.store(false);
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_wakeEvent) {
        if (g_stopEvent) {
            CloseHandle(g_stopEvent);
            g_stopEvent = nullptr;
        }
        if (g_wakeEvent) {
            CloseHandle(g_wakeEvent);
            g_wakeEvent = nullptr;
        }
        UnregisterClassW(kPillClassName, GetModuleHandleW(nullptr));
        return FALSE;
    }

    g_uiThreadHandle = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, nullptr);
    if (!g_uiThreadHandle) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        CloseHandle(g_wakeEvent);
        g_wakeEvent = nullptr;
        UnregisterClassW(kPillClassName, GetModuleHandleW(nullptr));
        return FALSE;
    }
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (g_hwnd) PostMessageW(g_hwnd, WM_APP + 3, 0, 0);
}

void Wh_ModUninit() {
    g_unloading.store(true);
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_wakeEvent) SetEvent(g_wakeEvent);

    if (g_uiThreadHandle) {
        WaitForSingleObject(g_uiThreadHandle, INFINITE);
        CloseHandle(g_uiThreadHandle);
        g_uiThreadHandle = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_wakeEvent) {
        CloseHandle(g_wakeEvent);
        g_wakeEvent = nullptr;
    }
    UnregisterClassW(kPillClassName, GetModuleHandleW(nullptr));
}

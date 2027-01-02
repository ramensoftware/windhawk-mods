// ==WindhawkMod==
// @id              window-echo
// @name            Window Echo
// @description     Leaves short-lived translucent silhouettes behind windows as you drag them, without capturing screenshots or window contents.
// @version         1.0.0
// @author          metanoid18
// @github          https://github.com/Metanoid18
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -ldwmapi -lshcore -luser32 -lgdi32 -ladvapi32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Window Echo

Window Echo leaves short-lived translucent silhouettes behind a window as you drag
it. The window you are moving stays live, responsive, and in front of its trail.

It runs inside Windhawk's own background process instead of modifying apps, File
Explorer, or Windows itself. Each echo is drawn from the window's outline alone,
so it never takes screenshots or reads what is behind your windows.

![Window Echo showing translucent Satin afterimages trailing behind a dragged window](https://raw.githubusercontent.com/Metanoid18/windhawk-mods/window-echo-shots/screenshots/window-echo-1.0-display.png)

## Appearance

- **Satin (default):** Balanced light and dark edges with a faint fill that stays
  easy to see on both dark and light backgrounds.
- **Frosted:** A slightly fuller, milky silhouette with a soft grainy texture.
- **Clear Contour:** Almost no fill, leaving just the crisp light-and-dark border.

When **Motion emphasis** is on, the trailing edge of each echo gets a gentle
highlight based on drag direction and the inside fades before the border.
Echo spacing adjusts naturally to drag speed—closer for slow drags and wider
for fast ones—and resizing a window does not leave echoes.

## Excluded windows

Always-on-top windows, windows running as administrator, minimized or hidden
windows, and Windows shell surfaces such as the desktop, taskbar, and Start or
multitasking views are skipped.

## Surface memory limit

Window Echo caps its drawing surface at 16 MB. If a combined trail exceeds that
limit, older echoes are dropped so newer ones keep rendering. If a single
window silhouette alone exceeds the limit (for example, a very large window on
a high-resolution monitor), that echo is skipped.

For very large windows, **Outline only** uses less processing power than the
filled styles.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Appearance:
  - materialPreset: satin
    $name: Material
    $description: Choose how each echo looks.
    $options:
    - satin: Satin (default)
    - frosted: Frosted
    - clear_contour: Clear Contour
  - renderStyle: both
    $name: Rendering style
    $description: Choose whether echoes show both the fill and border, just the border, or just the fill. Outline only is more efficient for very large windows.
    $options:
    - both: Filled + outline
    - outline: Outline only
    - filled: Filled only
  - colorMode: slate
    $name: Colour source
    $description: Balanced Steel-Slate works well on dark and light backgrounds. Windows accent uses your Windows accent colour. Custom uses the hex colour below.
    $options:
    - slate: Balanced Steel-Slate
    - accent: Windows accent colour
    - custom: Custom colour (hex)
  - customColor: "#8CA6CC"
    $name: Custom colour (hex)
    $description: Six-digit hex colour such as #8CA6CC (or 8CA6CC). Used when Colour source is set to Custom. Invalid values fall back to Balanced Steel-Slate.
  - intensity: 100
    $name: Material intensity (%)
    $description: Makes echoes fainter or stronger (50-150%).
  - outlineThickness: 1
    $name: Outline thickness (px)
    $description: Width of the border in pixels (1-4).
  - motionEmphasis: true
    $name: Motion emphasis
    $description: Slightly brightens the trailing edge based on drag direction and fades the inside before the border.
  $name: Appearance
- Motion:
  - echoLifetimeMs: 280
    $name: Echo lifetime (ms)
    $description: How long each echo stays visible before fading out (100-600 ms).
  - maxEchoes: 6
    $name: Maximum echoes
    $description: Most echoes shown at the same time (1-12).
  - fadeBehavior: smooth
    $name: Fade behaviour
    $description: Controls how quickly echoes fade over their lifetime.
    $options:
    - smooth: Smooth
    - linear: Linear
    - quick: Quick fade
  $name: Motion
*/
// ==/WindhawkModSettings==

// Windhawk 2 ships the tool mod launcher as a header. Windhawk 1.x does not,
// so it falls back to the launcher at the end of this file.
#if __has_include(<windhawk_tool_mod.h>)
#include <windhawk_tool_mod.h>
#endif

#include <windhawk_utils.h>

#include <dwmapi.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <windows.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <vector>

namespace {

// ---------------------------------------------------------------------------
// Internal limits and movement sampling settings
// ---------------------------------------------------------------------------
constexpr UINT kSampleIntervalMs = 16;          // ~60 Hz ceiling
constexpr float kMinSpacingDip = 8.0f;          // slow-drag floor (DIP)
constexpr float kBaseSpacingDip = 16.0f;        // normal-drag baseline (DIP)
constexpr float kMaxSpacingDip = 36.0f;         // fast-drag ceiling (DIP)
constexpr float kSlowSpeedDipPerSec = 150.0f;
constexpr float kNormalSpeedDipPerSec = 650.0f;
constexpr float kFastSpeedDipPerSec = 2200.0f;
constexpr float kMaxSpeedDipPerSec = 10000.0f;
constexpr float kSpeedEmaAlpha = 0.35f;
constexpr double kMinSampleDtSec = 0.008;
constexpr double kMaxSampleDtSec = 0.064;
constexpr float kCornerRadiusDip = 5.0f;
constexpr UINT kMaxZOrderRetries = 1;

constexpr int kSurfaceBucketStepPx = 128;
constexpr size_t kMaxSurfaceBytes = 16u * 1024u * 1024u;  // 16 MB hard cap
constexpr UINT kSurfaceIdleReleaseMs = 2000;

constexpr ULONGLONG kMissingEndUnfocusedTimeoutMs = 500;
constexpr ULONGLONG kMissingEndIdleTimeoutMs = 10000;

constexpr UINT WM_ECHO_MOVESIZE_START = WM_APP + 1;
constexpr UINT WM_ECHO_MOVESIZE_END = WM_APP + 2;
constexpr UINT WM_ECHO_SHUTDOWN = WM_APP + 3;
constexpr UINT WM_ECHO_SETTINGS_UPDATED = WM_APP + 4;

constexpr UINT_PTR kAnimTimerId = 0xEC01;
constexpr UINT_PTR kIdleTrimTimerId = 0xEC02;
constexpr PCWSTR kOverlayClassName = L"WindowEcho10Overlay";

// Fixed upper-left environmental light direction (never rotates with motion)
constexpr float kEnvLightX = -0.68f;
constexpr float kEnvLightY = -0.73f;

// Balanced Steel-Slate base colour
constexpr float kSlateBaseR = 0.56f, kSlateBaseG = 0.64f, kSlateBaseB = 0.76f;

enum class MaterialPreset {
    Satin,
    Frosted,
    ClearContour,
};

enum class RenderStyle {
    Both,
    OutlineOnly,
    FilledOnly,
};

enum class ColorMode {
    Slate,
    Accent,
    Custom,
};

enum class FadeBehavior {
    Smooth,
    Linear,
    Quick,
};

enum class SessionKind {
    None,
    Unknown,
    Move,
    Resize,
};

struct RgbFloat {
    float r;
    float g;
    float b;
};

struct MaterialParams {
    float fillOpacity;
    float darkEdgeBase;
    float darkEdgeShade;
    float rimBase;
    float rimLitBoost;
    float bevelBase;
    float bevelWidthPx;
    float shadowOpacity;
    float grainStrength;
    float tintMix;
};

constexpr MaterialParams GetMaterialParams(MaterialPreset preset) {
    switch (preset) {
        case MaterialPreset::Frosted:
            return {
                /*fillOpacity=*/0.26f,
                /*darkEdgeBase=*/0.26f,
                /*darkEdgeShade=*/0.14f,
                /*rimBase=*/0.34f,
                /*rimLitBoost=*/0.24f,
                /*bevelBase=*/0.14f,
                /*bevelWidthPx=*/4.0f,
                /*shadowOpacity=*/0.14f,
                /*grainStrength=*/0.028f,
                /*tintMix=*/0.46f,
            };
        case MaterialPreset::ClearContour:
            return {
                /*fillOpacity=*/0.045f,
                /*darkEdgeBase=*/0.42f,
                /*darkEdgeShade=*/0.08f,
                /*rimBase=*/0.54f,
                /*rimLitBoost=*/0.10f,
                /*bevelBase=*/0.0f,
                /*bevelWidthPx=*/0.0f,
                /*shadowOpacity=*/0.0f,
                /*grainStrength=*/0.0f,
                /*tintMix=*/0.38f,
            };
        case MaterialPreset::Satin:
        default:
            return {
                /*fillOpacity=*/0.095f,
                /*darkEdgeBase=*/0.34f,
                /*darkEdgeShade=*/0.18f,
                /*rimBase=*/0.30f,
                /*rimLitBoost=*/0.42f,
                /*bevelBase=*/0.12f,
                /*bevelWidthPx=*/3.5f,
                /*shadowOpacity=*/0.16f,
                /*grainStrength=*/0.0f,
                /*tintMix=*/0.68f,
            };
    }
}

struct EchoConfig {
    MaterialPreset materialPreset = MaterialPreset::Satin;
    RenderStyle renderStyle = RenderStyle::Both;
    ColorMode colorMode = ColorMode::Slate;
    FadeBehavior fadeBehavior = FadeBehavior::Smooth;
    RgbFloat baseRgb{kSlateBaseR, kSlateBaseG, kSlateBaseB};
    float intensity = 1.0f;
    int outlineThicknessPx = 1;
    bool motionEmphasis = true;
    DWORD echoLifetimeMs = 280;
    size_t maxEchoes = 6;
};

struct EchoStamp {
    RECT rect;
    ULONGLONG bornTick;
    UINT dpi;
    float dirX;  // Unit movement vector captured when stamp is created
    float dirY;
};

int BucketUp(int v) {
    return ((v + kSurfaceBucketStepPx - 1) / kSurfaceBucketStepPx) *
           kSurfaceBucketStepPx;
}

// ---------------------------------------------------------------------------
// Settings parsing & colour helpers
// ---------------------------------------------------------------------------
bool ParseHexColor(PCWSTR raw, RgbFloat* out) {
    if (!raw || !out) return false;
    while (*raw && iswspace(*raw)) ++raw;
    if (*raw == L'#') ++raw;
    WCHAR hex[6]{};
    int count = 0;
    while (*raw && count < 6) {
        if (!iswxdigit(*raw)) return false;
        hex[count++] = *raw++;
    }
    if (count != 6) return false;
    while (*raw) {
        if (!iswspace(*raw)) return false;
        ++raw;
    }
    auto hv = [](WCHAR c) -> int {
        if (c >= L'0' && c <= L'9') return c - L'0';
        if (c >= L'a' && c <= L'f') return 10 + (c - L'a');
        if (c >= L'A' && c <= L'F') return 10 + (c - L'A');
        return 0;
    };
    out->r = static_cast<float>((hv(hex[0]) << 4) | hv(hex[1])) / 255.0f;
    out->g = static_cast<float>((hv(hex[2]) << 4) | hv(hex[3])) / 255.0f;
    out->b = static_cast<float>((hv(hex[4]) << 4) | hv(hex[5])) / 255.0f;
    return true;
}

bool TryGetWindowsAccentColor(RgbFloat* out) {
    if (!out) return false;
    DWORD accent = 0;
    DWORD dataSize = sizeof(accent);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM",
                     L"AccentColor", RRF_RT_REG_DWORD, nullptr, &accent,
                     &dataSize) == ERROR_SUCCESS &&
        dataSize == sizeof(accent)) {
        out->r = static_cast<float>(accent & 0xFFu) / 255.0f;
        out->g = static_cast<float>((accent >> 8) & 0xFFu) / 255.0f;
        out->b = static_cast<float>((accent >> 16) & 0xFFu) / 255.0f;
        return true;
    }
    DWORD colorization = 0;
    BOOL opaqueBlend = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&colorization, &opaqueBlend))) {
        out->r = static_cast<float>((colorization >> 16) & 0xFFu) / 255.0f;
        out->g = static_cast<float>((colorization >> 8) & 0xFFu) / 255.0f;
        out->b = static_cast<float>(colorization & 0xFFu) / 255.0f;
        return true;
    }
    return false;
}

float ComputeBaseFade(float t, FadeBehavior behavior) {
    t = std::clamp(t, 0.0f, 1.0f);
    switch (behavior) {
        case FadeBehavior::Linear: return 1.0f - t;
        case FadeBehavior::Quick: return std::pow(1.0f - t, 2.20f);
        case FadeBehavior::Smooth:
        default: return std::pow(1.0f - t, 1.25f);
    }
}

EchoConfig LoadConfigFromWindhawk() {
    EchoConfig cfg;

    auto matStr = WindhawkUtils::StringSetting::make(L"Appearance.materialPreset");
    if (_wcsicmp(matStr, L"frosted") == 0) {
        cfg.materialPreset = MaterialPreset::Frosted;
    } else if (_wcsicmp(matStr, L"clear_contour") == 0) {
        cfg.materialPreset = MaterialPreset::ClearContour;
    } else {
        cfg.materialPreset = MaterialPreset::Satin;
    }

    auto styleStr = WindhawkUtils::StringSetting::make(L"Appearance.renderStyle");
    if (_wcsicmp(styleStr, L"outline") == 0) {
        cfg.renderStyle = RenderStyle::OutlineOnly;
    } else if (_wcsicmp(styleStr, L"filled") == 0) {
        cfg.renderStyle = RenderStyle::FilledOnly;
    } else {
        cfg.renderStyle = RenderStyle::Both;
    }

    auto colorModeStr = WindhawkUtils::StringSetting::make(L"Appearance.colorMode");
    if (_wcsicmp(colorModeStr, L"accent") == 0) {
        cfg.colorMode = ColorMode::Accent;
    } else if (_wcsicmp(colorModeStr, L"custom") == 0) {
        cfg.colorMode = ColorMode::Custom;
    } else {
        cfg.colorMode = ColorMode::Slate;
    }

    cfg.baseRgb = {kSlateBaseR, kSlateBaseG, kSlateBaseB};
    if (cfg.colorMode == ColorMode::Accent) {
        RgbFloat accent{};
        if (TryGetWindowsAccentColor(&accent)) {
            cfg.baseRgb = accent;
        } else {
            Wh_Log(L"Accent colour unavailable; falling back to Balanced Steel-Slate");
        }
    } else if (cfg.colorMode == ColorMode::Custom) {
        auto hexStr = WindhawkUtils::StringSetting::make(L"Appearance.customColor");
        RgbFloat custom{};
        if (ParseHexColor(hexStr, &custom)) {
            cfg.baseRgb = custom;
        } else {
            Wh_Log(L"Invalid custom hex colour '%s'; falling back to Balanced Steel-Slate",
                   hexStr.get());
        }
    }

    const int intensityPct = std::clamp(Wh_GetIntSetting(L"Appearance.intensity"), 50, 150);
    cfg.intensity = static_cast<float>(intensityPct) / 100.0f;
    cfg.outlineThicknessPx = std::clamp(Wh_GetIntSetting(L"Appearance.outlineThickness"), 1, 4);
    cfg.motionEmphasis = (Wh_GetIntSetting(L"Appearance.motionEmphasis") != 0);

    cfg.echoLifetimeMs = static_cast<DWORD>(
        std::clamp(Wh_GetIntSetting(L"Motion.echoLifetimeMs"), 100, 600));
    cfg.maxEchoes = static_cast<size_t>(
        std::clamp(Wh_GetIntSetting(L"Motion.maxEchoes"), 1, 12));

    auto fadeStr = WindhawkUtils::StringSetting::make(L"Motion.fadeBehavior");
    if (_wcsicmp(fadeStr, L"linear") == 0) {
        cfg.fadeBehavior = FadeBehavior::Linear;
    } else if (_wcsicmp(fadeStr, L"quick") == 0) {
        cfg.fadeBehavior = FadeBehavior::Quick;
    } else {
        cfg.fadeBehavior = FadeBehavior::Smooth;
    }

    return cfg;
}

// ---------------------------------------------------------------------------
// Capacity-bucketed 32-bpp top-down premultiplied DIB backing surface
// ---------------------------------------------------------------------------
struct OverlaySurface {
    HDC memDc = nullptr;
    HBITMAP dib = nullptr;
    HGDIOBJ oldBitmap = nullptr;
    uint32_t* bits = nullptr;
    int capW = 0;
    int capH = 0;
    size_t capBytes = 0;
    size_t peakBytes = 0;
    UINT reallocCount = 0;

    void Release() {
        if (memDc && oldBitmap) {
            SelectObject(memDc, oldBitmap);
            oldBitmap = nullptr;
        }
        if (dib) {
            DeleteObject(dib);
            dib = nullptr;
        }
        if (memDc) {
            DeleteDC(memDc);
            memDc = nullptr;
        }
        bits = nullptr;
        capW = 0;
        capH = 0;
        capBytes = 0;
    }

    bool EnsureCapacity(int w, int h) {
        if (w <= 0 || h <= 0) return false;
        if (static_cast<size_t>(w) > kMaxSurfaceBytes / 4u ||
            static_cast<size_t>(h) >
                kMaxSurfaceBytes / (4u * static_cast<size_t>(w))) {
            return false;
        }
        if (memDc && dib && bits && w <= capW && h <= capH) return true;

        int targetW = std::max(capW, BucketUp(w));
        int targetH = std::max(capH, BucketUp(h));
        size_t bytes =
            static_cast<size_t>(targetW) * static_cast<size_t>(targetH) * 4u;
        if (bytes > kMaxSurfaceBytes) {
            targetW = w;
            targetH = h;
            bytes = static_cast<size_t>(targetW) *
                    static_cast<size_t>(targetH) * 4u;
            if (bytes > kMaxSurfaceBytes) return false;
        }

        Release();
        HDC screenDc = GetDC(nullptr);
        if (!screenDc) return false;
        memDc = CreateCompatibleDC(screenDc);
        ReleaseDC(nullptr, screenDc);
        if (!memDc) return false;

        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = targetW;
        bmi.bmiHeader.biHeight = -targetH;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        void* raw = nullptr;
        dib = CreateDIBSection(memDc, &bmi, DIB_RGB_COLORS, &raw, nullptr, 0);
        if (!dib || !raw) {
            Release();
            return false;
        }
        oldBitmap = SelectObject(memDc, dib);
        if (!oldBitmap) {
            Release();
            return false;
        }
        bits = static_cast<uint32_t*>(raw);
        capW = targetW;
        capH = targetH;
        capBytes = bytes;
        if (bytes > peakBytes) peakBytes = bytes;
        ++reallocCount;
        return true;
    }
};

struct SessionMetrics {
    UINT frames = 0;
    double totalMs = 0.0;
    double maxMs = 0.0;
    UINT zFailures = 0;
    UINT reallocs = 0;

    void Reset() {
        frames = 0;
        totalMs = 0.0;
        maxMs = 0.0;
        zFailures = 0;
        reallocs = 0;
    }
};

struct EchoState {
    HWND overlayHwnd = nullptr;
    HWINEVENTHOOK winEventHook = nullptr;
    bool animTimerActive = false;
    bool idleTrimTimerActive = false;
    bool overlayVisible = false;

    SessionKind sessionKind = SessionKind::None;
    HWND targetHwnd = nullptr;
    DWORD cachedTargetPid = 0;
    bool cachedTargetElevated = false;
    UINT lastTargetDpi = 96;
    RECT initialRect{};
    RECT lastSampledRect{};
    RECT lastStampRect{};
    bool hasLastStamp = false;
    LONGLONG lastSampleQpc = 0;
    float smoothedSpeedDipPerSec = 0.0f;
    ULONGLONG lastActivityTick = 0;
    ULONGLONG lastForegroundTick = 0;
    UINT zOrderFailures = 0;

    EchoConfig config;
    std::vector<EchoStamp> stamps;
    OverlaySurface surface;
    // Retained for lightweight per-session frame pacing diagnostics logged on session end.
    SessionMetrics metrics;
};

SRWLOCK g_configLock = SRWLOCK_INIT;
EchoConfig g_sharedConfig;

HANDLE g_workerThread = nullptr;
DWORD g_workerThreadId = 0;
HANDLE g_readyEvent = nullptr;
EchoState* g_threadState = nullptr;
std::atomic<bool> g_stopping{false};
// Recovery guard in case posting WM_ECHO_MOVESIZE_END fails under queue saturation.
std::atomic<bool> g_pendingForceReset{false};
HMODULE g_moduleInstance = nullptr;

EchoConfig ReadSharedConfig() {
    AcquireSRWLockShared(&g_configLock);
    EchoConfig copy = g_sharedConfig;
    ReleaseSRWLockShared(&g_configLock);
    return copy;
}

void WriteSharedConfig(const EchoConfig& cfg) {
    AcquireSRWLockExclusive(&g_configLock);
    g_sharedConfig = cfg;
    ReleaseSRWLockExclusive(&g_configLock);
}

// ---------------------------------------------------------------------------
// QPC & geometry helpers
// ---------------------------------------------------------------------------
LONGLONG QpcNow() {
    LARGE_INTEGER li{};
    QueryPerformanceCounter(&li);
    return li.QuadPart;
}

LONGLONG QpcFreq() {
    static LONGLONG freq = []() {
        LARGE_INTEGER li{};
        QueryPerformanceFrequency(&li);
        return li.QuadPart;
    }();
    return freq;
}

double QpcToMs(LONGLONG delta) {
    return (static_cast<double>(delta) * 1000.0) / static_cast<double>(QpcFreq());
}

bool IsRectNonEmpty(const RECT& r) {
    return r.right > r.left && r.bottom > r.top;
}

bool GetVirtualScreenRect(RECT* out) {
    if (!out) return false;
    const int x = GetSystemMetrics(SM_XVIRTUALSCREEN);
    const int y = GetSystemMetrics(SM_YVIRTUALSCREEN);
    const int w = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    const int h = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (w <= 0 || h <= 0) return false;
    out->left = x;
    out->top = y;
    out->right = x + w;
    out->bottom = y + h;
    return true;
}

bool QueryWindowFrameRect(HWND hwnd, RECT* out) {
    if (!hwnd || !out || !IsWindow(hwnd)) return false;
    RECT dwmRect{};
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS,
                                        &dwmRect, sizeof(dwmRect))) &&
        IsRectNonEmpty(dwmRect)) {
        *out = dwmRect;
        return true;
    }
    RECT wr{};
    if (GetWindowRect(hwnd, &wr) && IsRectNonEmpty(wr)) {
        *out = wr;
        return true;
    }
    return false;
}

bool IsWindowCloaked(HWND hwnd) {
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked)))) {
        return cloaked != 0;
    }
    return false;
}

bool IsShellExcludedClass(HWND hwnd) {
    WCHAR cls[128]{};
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) == 0) return true;
    static constexpr PCWSTR kExcluded[] = {
        L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
        L"Windows.UI.Core.CoreWindow", L"MultitaskingViewFrame", L"ForegroundStaging",
    };
    for (PCWSTR name : kExcluded) {
        if (_wcsicmp(cls, name) == 0) return true;
    }
    return false;
}

bool IsProcessElevated(DWORD pid) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return true;

    HANDLE token = nullptr;
    if (!OpenProcessToken(process, TOKEN_QUERY, &token)) {
        CloseHandle(process);
        return true;
    }

    TOKEN_ELEVATION elevation{};
    DWORD returnLen = 0;
    const BOOL ok = GetTokenInformation(token, TokenElevation, &elevation,
                                        sizeof(elevation), &returnLen);
    CloseHandle(token);
    CloseHandle(process);
    if (!ok || returnLen != sizeof(elevation)) return true;
    return elevation.TokenIsElevated != 0;
}

bool IsEligibleTargetWindow(HWND hwnd, HWND overlayHwnd, EchoState* cache = nullptr) {
    if (!hwnd || hwnd == overlayHwnd || !IsWindow(hwnd)) return false;
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) return false;
    if (GetAncestor(hwnd, GA_ROOT) != hwnd) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == 0 || pid == GetCurrentProcessId()) return false;

    bool elevated = false;
    if (cache && cache->cachedTargetPid == pid) {
        elevated = cache->cachedTargetElevated;
    } else {
        elevated = IsProcessElevated(pid);
        if (cache) {
            cache->cachedTargetPid = pid;
            cache->cachedTargetElevated = elevated;
        }
    }
    if (elevated) return false;

    if (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST) return false;
    if (IsWindowCloaked(hwnd)) return false;
    if (IsShellExcludedClass(hwnd)) return false;
    RECT r{};
    return QueryWindowFrameRect(hwnd, &r);
}

UINT GetTargetWindowDpi(HWND hwnd) {
    if (hwnd && IsWindow(hwnd)) {
        const UINT dpi = GetDpiForWindow(hwnd);
        if (dpi > 0) return dpi;
    }
    return 96;
}

UINT GetMonitorDpiForRect(const RECT& rect) {
    // Called from Windhawk's Per-Monitor V2 tool process so MDT_EFFECTIVE_DPI
    // reflects the physical effective DPI of the monitor containing the stamp.
    HMONITOR hMon = MonitorFromRect(&rect, MONITOR_DEFAULTTONEAREST);
    if (hMon) {
        UINT dpiX = 96;
        UINT dpiY = 96;
        if (SUCCEEDED(GetDpiForMonitor(hMon, MDT_EFFECTIVE_DPI, &dpiX, &dpiY)) &&
            dpiX > 0) {
            return dpiX;
        }
    }
    return 96;
}

double RectDistancePx(const RECT& a, const RECT& b) {
    return std::hypot(static_cast<double>(a.left - b.left),
                      static_cast<double>(a.top - b.top));
}

float ComputeVelocitySpacingPx(float smoothedSpeedDipPerSec, UINT dpi) {
    const float dpiScale = (dpi > 0)
                               ? std::max(0.5f, static_cast<float>(dpi) / 96.0f)
                               : 1.0f;
    if (std::isnan(smoothedSpeedDipPerSec)) {
        return kBaseSpacingDip * dpiScale;
    }
    const float s = std::clamp(smoothedSpeedDipPerSec, 0.0f, kMaxSpeedDipPerSec);
    float spacingDip = kBaseSpacingDip;
    if (s <= kSlowSpeedDipPerSec) {
        spacingDip = kMinSpacingDip;
    } else if (s <= kNormalSpeedDipPerSec) {
        const float t = (s - kSlowSpeedDipPerSec) /
                        (kNormalSpeedDipPerSec - kSlowSpeedDipPerSec);
        spacingDip = kMinSpacingDip + t * (kBaseSpacingDip - kMinSpacingDip);
    } else if (s < kFastSpeedDipPerSec) {
        const float t = (s - kNormalSpeedDipPerSec) /
                        (kFastSpeedDipPerSec - kNormalSpeedDipPerSec);
        spacingDip = kBaseSpacingDip + t * (kMaxSpacingDip - kBaseSpacingDip);
    } else {
        spacingDip = kMaxSpacingDip;
    }
    return spacingDip * dpiScale;
}

bool SameSize(const RECT& a, const RECT& b) {
    return std::abs((a.right - a.left) - (b.right - b.left)) <= 2 &&
           std::abs((a.bottom - a.top) - (b.bottom - b.top)) <= 2;
}

enum class GeometryAction {
    Keep,
    Move,
    ResetBaselineToMove,
    LatchResize,
};

GeometryAction ClassifyGeometryChange(const RECT& prev, const RECT& cur,
                                      UINT prevDpi, UINT curDpi,
                                      SessionKind currentKind) {
    if (SameSize(prev, cur)) {
        const bool posChanged = (cur.left != prev.left || cur.top != prev.top);
        if (currentKind == SessionKind::Resize) return GeometryAction::Keep;
        if (posChanged && currentKind == SessionKind::Unknown) {
            return GeometryAction::Move;
        }
        return GeometryAction::Keep;
    }

    if (currentKind == SessionKind::Resize) {
        return GeometryAction::Keep;
    }

    // A genuine edge or corner resize keeps at least one edge anchored on each axis.
    // Maximized/snapped restores and cross-monitor DPI changes translate both edges on
    // at least one axis or change the target's DPI.
    const bool dpiChanged = (prevDpi != 0 && curDpi != 0 && prevDpi != curDpi);
    const bool leftAnchored = std::abs(cur.left - prev.left) <= 2;
    const bool rightAnchored = std::abs(cur.right - prev.right) <= 2;
    const bool topAnchored = std::abs(cur.top - prev.top) <= 2;
    const bool bottomAnchored = std::abs(cur.bottom - prev.bottom) <= 2;
    const bool xAnchored = leftAnchored || rightAnchored;
    const bool yAnchored = topAnchored || bottomAnchored;

    if (dpiChanged || !xAnchored || !yAnchored) {
        return GeometryAction::ResetBaselineToMove;
    }
    return GeometryAction::LatchResize;
}

bool VerifyOverlayBehindTarget(HWND target, HWND overlay) {
    if (!target || !overlay || !IsWindow(target) || !IsWindow(overlay)) return false;
    HWND cur = GetWindow(target, GW_HWNDNEXT);
    for (int steps = 0; cur && steps < 32; ++steps) {
        if (cur == overlay) return true;
        cur = GetWindow(cur, GW_HWNDNEXT);
    }
    return false;
}

// ---------------------------------------------------------------------------
// Exact /255 SWAR premultiplied BGRA32 Satin + Motion renderer
// (Non-capture, LUT-accelerated interior, unified SDF perimeter)
// ---------------------------------------------------------------------------
inline uint32_t PackPremulBGRA(float r, float g, float b, float a) {
    a = std::clamp(a, 0.0f, 1.0f);
    const uint32_t ai = static_cast<uint32_t>(a * 255.0f + 0.5f);
    const uint32_t ri = static_cast<uint32_t>(std::clamp(r * a, 0.0f, 1.0f) * 255.0f + 0.5f);
    const uint32_t gi = static_cast<uint32_t>(std::clamp(g * a, 0.0f, 1.0f) * 255.0f + 0.5f);
    const uint32_t bi = static_cast<uint32_t>(std::clamp(b * a, 0.0f, 1.0f) * 255.0f + 0.5f);
    return (ai << 24) | (ri << 16) | (gi << 8) | bi;
}

inline uint32_t BlendOverExactSWAR(uint32_t dst, uint32_t src, uint32_t inv) {
    if (dst == 0 || inv == 0) return src;
    if (inv == 255) return dst;
    const uint32_t d_ag = (dst >> 8) & 0x00FF00FFu;
    const uint32_t d_rb = dst & 0x00FF00FFu;
    const uint32_t s_ag = (src >> 8) & 0x00FF00FFu;
    const uint32_t s_rb = src & 0x00FF00FFu;
    const uint32_t t_ag = d_ag * inv + 0x00800080u;
    const uint32_t t_rb = d_rb * inv + 0x00800080u;
    const uint32_t r_ag = (((t_ag + ((t_ag >> 8) & 0x00FF00FFu)) >> 8) & 0x00FF00FFu) + s_ag;
    const uint32_t r_rb = (((t_rb + ((t_rb >> 8) & 0x00FF00FFu)) >> 8) & 0x00FF00FFu) + s_rb;
    return ((r_ag & 0x00FF00FFu) << 8) | (r_rb & 0x00FF00FFu);
}

inline float RoundedBoxSdf(float px, float py, float hx, float hy, float r,
                           float* outNx, float* outNy) {
    const float qx = std::abs(px) - (hx - r);
    const float qy = std::abs(py) - (hy - r);
    const float ox = std::max(qx, 0.0f);
    const float oy = std::max(qy, 0.0f);
    const float outLen = std::hypot(ox, oy);
    const float inside = std::min(std::max(qx, qy), 0.0f);
    const float dist = outLen + inside - r;

    if (outNx && outNy) {
        float nx = 0.0f, ny = 0.0f;
        if (outLen > 0.0001f) {
            nx = (ox / outLen) * (px >= 0.0f ? 1.0f : -1.0f);
            ny = (oy / outLen) * (py >= 0.0f ? 1.0f : -1.0f);
        } else if (qx > qy) {
            nx = (px >= 0.0f ? 1.0f : -1.0f);
        } else {
            ny = (py >= 0.0f ? 1.0f : -1.0f);
        }
        *outNx = nx;
        *outNy = ny;
    }
    return dist;
}

void DrawSatinStamp(uint32_t* bits, int stridePx, int surfW, int surfH,
                    const EchoStamp& stamp, int ox, int oy, float radius,
                    const EchoConfig& cfg, float ageT) {
    const float t = std::clamp(ageT, 0.0f, 1.0f);
    const bool useMotion = cfg.motionEmphasis;

    // Structured component-specific decay when motion emphasis is enabled:
    // interior fill recedes first -> shadow/bevel -> contour lingers longest.
    const float baseFade = ComputeBaseFade(t, cfg.fadeBehavior) * cfg.intensity;
    const float fadeContour = std::clamp(
        useMotion ? std::pow(1.0f - t, (cfg.fadeBehavior == FadeBehavior::Quick ? 1.95f : (cfg.fadeBehavior == FadeBehavior::Linear ? 1.0f : 1.15f))) * cfg.intensity
                  : baseFade, 0.0f, 1.5f);
    const float fadeBevel = std::clamp(
        useMotion ? std::pow(1.0f - t, 1.55f) * cfg.intensity : baseFade, 0.0f, 1.5f);
    const float fadeShadow = std::clamp(
        useMotion ? std::pow(1.0f - t, 1.65f) * cfg.intensity : baseFade, 0.0f, 1.5f);
    const float fadeFill = std::clamp(
        useMotion ? std::pow(1.0f - t, 2.20f) * cfg.intensity : baseFade, 0.0f, 1.5f);

    if (fadeContour <= 0.005f && fadeFill <= 0.005f) return;

    const MaterialParams m = GetMaterialParams(cfg.materialPreset);
    const bool hasFill = (cfg.renderStyle != RenderStyle::OutlineOnly);
    const bool hasStroke = (cfg.renderStyle != RenderStyle::FilledOnly);

    const int x0 = stamp.rect.left - ox;
    const int y0 = stamp.rect.top - oy;
    const int x1 = stamp.rect.right - ox;
    const int y1 = stamp.rect.bottom - oy;
    const int rw = x1 - x0;
    const int rh = y1 - y0;
    if (rw < 4 || rh < 4) return;

    const int shadowPad = (m.shadowOpacity > 0.0f && hasStroke) ? 4 : 2;
    const int cx0 = std::max(0, x0 - shadowPad + 1);
    const int cy0 = std::max(0, y0 - 2);
    const int cx1 = std::min(surfW, x1 + shadowPad);
    const int cy1 = std::min(surfH, y1 + shadowPad);
    if (cx0 >= cx1 || cy0 >= cy1) return;

    const float tr = cfg.baseRgb.r * m.tintMix + 0.90f * (1.0f - m.tintMix);
    const float tg = cfg.baseRgb.g * m.tintMix + 0.92f * (1.0f - m.tintMix);
    const float tb = cfg.baseRgb.b * m.tintMix + 0.96f * (1.0f - m.tintMix);

    const float r = std::clamp(radius, 0.0f, std::min(rw, rh) * 0.5f);
    const float hx = rw * 0.5f, hy = rh * 0.5f;
    const float midX = x0 + hx, midY = y0 + hy;
    const float strokeExtra = static_cast<float>(std::clamp(cfg.outlineThicknessPx, 1, 4) - 1);
    const float bevelW = m.bevelWidthPx;
    const float baseFillA = hasFill ? std::clamp(m.fillOpacity * fadeFill, 0.0f, 0.85f) : 0.0f;

    // Fast path margin: deep inside bevel/corner band where only interior gradient applies
    const int ri = static_cast<int>(std::ceil(std::max(r, bevelW + strokeExtra))) + 2;
    const int innerX0 = std::max(cx0, x0 + ri);
    const int innerX1 = std::min(cx1, x1 - ri);
    const int innerY0 = std::max(cy0, y0 + ri);
    const int innerY1 = std::min(cy1, y1 - ri);

    // Precompute 256-entry interior diagonal LUT to avoid per-pixel float math.
    uint32_t fillLut[256];
    uint32_t fillInvLut[256];
    if (hasFill && baseFillA > 0.004f) {
        for (int i = 0; i < 256; ++i) {
            const float u = static_cast<float>(i) / 255.0f;
            const float lift = 0.14f * (1.0f - u) - 0.05f * u;
            const uint32_t p = PackPremulBGRA(
                std::clamp(tr + lift, 0.f, 1.f),
                std::clamp(tg + lift, 0.f, 1.f),
                std::clamp(tb + lift, 0.f, 1.f),
                baseFillA);
            fillLut[i] = p;
            fillInvLut[i] = 255u - (p >> 24);
        }
    }

    int grainDelta[256];
    const bool useGrain = (hasFill && m.grainStrength > 0.0f);
    if (useGrain) {
        const int maxG = std::max(1, static_cast<int>(m.grainStrength * 180.0f));
        for (int i = 0; i < 256; ++i) {
            uint32_t h = static_cast<uint32_t>(i) * 2654435761u;
            h ^= (h >> 16);
            grainDelta[i] = (static_cast<int>(h & 0xFFu) % (maxG * 2 + 1)) - maxG;
        }
    }

    const int32_t stepX = static_cast<int32_t>((0.65f * 255.0f * 65536.0f) / static_cast<float>(rw));
    const int32_t stepY = static_cast<int32_t>((0.35f * 255.0f * 65536.0f) / static_cast<float>(rh));
    const float invW = 1.0f / static_cast<float>(rw);
    const float invH = 1.0f / static_cast<float>(rh);

    auto shadePerimeterPx = [&](uint32_t& dst, int x, int y) {
        const float px = (x + 0.5f) - midX;
        const float py = (y + 0.5f) - midY;
        float nx, ny;
        const float d = RoundedBoxSdf(px, py, hx, hy, r, &nx, &ny);

        float shadowW = 0.0f;
        if (m.shadowOpacity > 0.0f && hasStroke && d > 0.0f && d < 3.4f) {
            const float sd = RoundedBoxSdf(px - 0.6f, py - 1.0f, hx, hy, r, nullptr, nullptr);
            if (sd > -0.5f && sd < 2.8f) {
                const float st_ = 1.0f - std::clamp(sd / 2.8f, 0.0f, 1.0f);
                shadowW = m.shadowOpacity * (st_ * st_) * fadeShadow;
            }
        }
        if (d > 1.2f) {
            if (shadowW > 0.004f) {
                const uint32_t sp = PackPremulBGRA(0.03f, 0.04f, 0.06f, shadowW);
                dst = BlendOverExactSWAR(dst, sp, 255u - (sp >> 24));
            }
            return;
        }

        const float envDot = nx * kEnvLightX + ny * kEnvLightY;
        const float lit = std::clamp(envDot * 0.5f + 0.5f, 0.0f, 1.0f);

        float trailBoost = 0.0f;
        if (useMotion && hasStroke) {
            const float trailDot = -(nx * stamp.dirX + ny * stamp.dirY);
            trailBoost = std::pow(std::clamp(trailDot, 0.0f, 1.0f), 1.6f) * 0.28f;
        }

        float wDark = 0.0f, wRim = 0.0f, wBevel = 0.0f, wFill = 0.0f;
        float rimR = tr, rimG = tg, rimB = tb;
        float bevR = tr, bevG = tg, bevB = tb;

        if (hasStroke) {
            const float cDark = std::clamp(1.0f - std::abs(d - 0.45f), 0.0f, 1.0f);
            wDark = (m.darkEdgeBase + m.darkEdgeShade * (1.0f - lit) + trailBoost * 0.25f) * fadeContour * cDark;

            // Fine illuminated rim (expands inward if user sets outlineThickness > 1)
            const float rimInner = -(0.5f + strokeExtra);
            const float cRim = (d <= 0.0f && d >= rimInner)
                                   ? 1.0f
                                   : std::clamp(1.0f - std::max(d, rimInner - d), 0.0f, 1.0f);
            const float rimCov = std::clamp(cRim * (d < 0.05f ? 1.0f : std::clamp(0.55f - d, 0.0f, 1.0f)), 0.0f, 1.0f);
            wRim = (m.rimBase + m.rimLitBoost * lit + trailBoost * 0.55f) * fadeContour * rimCov;
            rimR = std::clamp(tr * 0.92f + 0.42f * lit, 0.f, 1.f);
            rimG = std::clamp(tg * 0.92f + 0.39f * lit, 0.f, 1.f);
            rimB = std::clamp(tb * 0.92f + 0.30f * lit, 0.f, 1.f);
        }

        if (hasFill && bevelW > 0.0f) {
            const float bStart = -(0.5f + strokeExtra);
            if (d < bStart && d > (bStart - bevelW)) {
                const float bt = 1.0f - ((bStart - d) / bevelW);
                const float smoothBt = bt * bt;
                const float bevBase = (lit > 0.5f)
                                          ? (m.bevelBase * (lit - 0.5f) * 2.0f)
                                          : (m.bevelBase * 0.92f * (0.5f - lit) * 2.0f);
                wBevel = (bevBase + trailBoost * 0.22f) * smoothBt * fadeBevel;
                if (lit > 0.5f) {
                    bevR = 0.86f; bevG = 0.90f; bevB = 0.97f;
                } else {
                    bevR = 0.14f; bevG = 0.17f; bevB = 0.24f;
                }
            }
        }

        float fR = tr, fG = tg, fB = tb;
        if (hasFill && baseFillA > 0.004f) {
            const float cFill = std::clamp(-0.6f - d, 0.0f, 1.0f);
            wFill = baseFillA * cFill;
            const float grad = 0.14f * (1.0f - ((px * invW) * 0.65f + (py * invH) * 0.35f + 0.5f));
            fR = std::clamp(tr + grad, 0.f, 1.f);
            fG = std::clamp(tg + grad, 0.f, 1.f);
            fB = std::clamp(tb + grad, 0.f, 1.f);
        }

        const float wSum = wDark + wRim + wBevel + wFill + shadowW;
        const float a = std::clamp(wSum, 0.0f, 1.0f);
        if (a <= 0.004f) return;
        const float invS = 1.0f / std::max(0.0001f, wSum);
        const float outR = (0.07f * wDark + rimR * wRim + bevR * wBevel + fR * wFill + 0.03f * shadowW) * invS;
        const float outG = (0.09f * wDark + rimG * wRim + bevG * wBevel + fG * wFill + 0.04f * shadowW) * invS;
        const float outB = (0.13f * wDark + rimB * wRim + bevB * wBevel + fB * wFill + 0.06f * shadowW) * invS;

        const uint32_t sp = PackPremulBGRA(outR, outG, outB, a);
        dst = BlendOverExactSWAR(dst, sp, 255u - (sp >> 24));
    };

    for (int y = cy0; y < cy1; ++y) {
        uint32_t* row = bits + y * stridePx;
        const bool isBodyY = (y >= innerY0 && y < innerY1 && innerX0 < innerX1);
        if (!isBodyY) {
            for (int x = cx0; x < cx1; ++x) shadePerimeterPx(row[x], x, y);
        } else {
            for (int x = cx0; x < innerX0; ++x) shadePerimeterPx(row[x], x, y);
            if (hasFill && baseFillA > 0.004f) {
                int32_t d = (y - y0) * stepY + (innerX0 - x0) * stepX;
                for (int x = innerX0; x < innerX1; ++x, d += stepX) {
                    const int idx = std::clamp(d >> 16, 0, 255);
                    uint32_t px = fillLut[idx];
                    uint32_t iv = fillInvLut[idx];
                    if (useGrain) {
                        const int gd = grainDelta[(x * 7 + y * 13) & 0xFFu];
                        const int a = static_cast<int>(px >> 24);
                        const int r_ = std::clamp(static_cast<int>((px >> 16) & 0xFFu) + gd, 0, a);
                        const int g_ = std::clamp(static_cast<int>((px >> 8) & 0xFFu) + gd, 0, a);
                        const int b_ = std::clamp(static_cast<int>(px & 0xFFu) + gd, 0, a);
                        px = (static_cast<uint32_t>(a) << 24) |
                             (static_cast<uint32_t>(r_) << 16) |
                             (static_cast<uint32_t>(g_) << 8) |
                             static_cast<uint32_t>(b_);
                    }
                    row[x] = (row[x] == 0) ? px : BlendOverExactSWAR(row[x], px, iv);
                }
            }
            for (int x = innerX1; x < cx1; ++x) shadePerimeterPx(row[x], x, y);
        }
    }
}

// ---------------------------------------------------------------------------
// Timer & overlay lifecycle (worker thread only)
// ---------------------------------------------------------------------------
void CancelIdleTrimTimer(EchoState& state) {
    if (state.idleTrimTimerActive && state.overlayHwnd) {
        KillTimer(state.overlayHwnd, kIdleTrimTimerId);
        state.idleTrimTimerActive = false;
    }
}

void ScheduleIdleTrimTimer(EchoState& state) {
    if (state.surface.capBytes > 0 && !state.idleTrimTimerActive &&
        state.overlayHwnd) {
        if (SetTimer(state.overlayHwnd, kIdleTrimTimerId, kSurfaceIdleReleaseMs,
                     nullptr) != 0) {
            state.idleTrimTimerActive = true;
        }
    }
}

void EnsureAnimTimerRunning(EchoState& state) {
    CancelIdleTrimTimer(state);
    if (!state.animTimerActive && state.overlayHwnd) {
        if (SetTimer(state.overlayHwnd, kAnimTimerId, kSampleIntervalMs,
                     nullptr) != 0) {
            state.animTimerActive = true;
        }
    }
}

void LogSessionSummaryIfAny(EchoState& state) {
    if (state.metrics.frames > 0) {
        Wh_Log(L"Session summary: frames=%u avg=%.2fms max=%.2fms zFail=%u reallocs=%u peakSurf=%lluKB",
               state.metrics.frames,
               state.metrics.totalMs / static_cast<double>(state.metrics.frames),
               state.metrics.maxMs, state.metrics.zFailures, state.metrics.reallocs,
               static_cast<unsigned long long>(state.surface.peakBytes / 1024u));
        state.metrics.Reset();
    }
}

void HideAndClearSession(EchoState& state, bool releaseSurfaceNow) {
    if (state.animTimerActive && state.overlayHwnd) {
        KillTimer(state.overlayHwnd, kAnimTimerId);
        state.animTimerActive = false;
    }
    LogSessionSummaryIfAny(state);

    state.stamps.clear();
    state.hasLastStamp = false;
    state.lastSampleQpc = 0;
    state.smoothedSpeedDipPerSec = 0.0f;
    state.sessionKind = SessionKind::None;
    state.targetHwnd = nullptr;
    state.cachedTargetPid = 0;
    state.cachedTargetElevated = false;
    state.lastTargetDpi = 96;
    state.zOrderFailures = 0;

    if (state.overlayHwnd && state.overlayVisible) {
        ShowWindow(state.overlayHwnd, SW_HIDE);
        state.overlayVisible = false;
    }
    if (releaseSurfaceNow) {
        CancelIdleTrimTimer(state);
        state.surface.Release();
    } else {
        ScheduleIdleTrimTimer(state);
    }
}

void StopAnimTimerIfIdle(EchoState& state) {
    if (state.sessionKind == SessionKind::None && state.stamps.empty()) {
        HideAndClearSession(state, false);
    }
}

void PruneExpiredStamps(EchoState& state, ULONGLONG now) {
    const DWORD lifetime = state.config.echoLifetimeMs;
    state.stamps.erase(
        std::remove_if(state.stamps.begin(), state.stamps.end(),
                       [now, lifetime](const EchoStamp& s) {
                           return now >= s.bornTick && (now - s.bornTick) >= lifetime;
                       }),
        state.stamps.end());
    while (state.stamps.size() > state.config.maxEchoes) {
        state.stamps.erase(state.stamps.begin());
    }
}

bool RenderStamps(EchoState& state, ULONGLONG now) {
    if (state.stamps.empty()) {
        if (state.overlayHwnd && state.overlayVisible) {
            ShowWindow(state.overlayHwnd, SW_HIDE);
            state.overlayVisible = false;
        }
        return true;
    }

    RECT virtualScreen{};
    if (!GetVirtualScreenRect(&virtualScreen)) {
        HideAndClearSession(state, true);
        return false;
    }

    const int pad = std::max(4, state.config.outlineThicknessPx + 3);
    RECT clampedBounds{};
    int width = 0;
    int height = 0;
    bool surfaceReady = false;
    const UINT prevReallocs = state.surface.reallocCount;

    // Gracefully degrade under the 16 MB surface cap by dropping the oldest stamps
    // first while keeping the active drag session alive.
    while (!state.stamps.empty()) {
        RECT unionRect = state.stamps[0].rect;
        for (size_t i = 1; i < state.stamps.size(); ++i) {
            UnionRect(&unionRect, &unionRect, &state.stamps[i].rect);
        }
        unionRect.left -= pad;
        unionRect.top -= pad;
        unionRect.right += pad;
        unionRect.bottom += pad;

        if (!IntersectRect(&clampedBounds, &unionRect, &virtualScreen) ||
            !IsRectNonEmpty(clampedBounds)) {
            if (state.overlayHwnd && state.overlayVisible) {
                ShowWindow(state.overlayHwnd, SW_HIDE);
                state.overlayVisible = false;
            }
            return true;
        }

        width = clampedBounds.right - clampedBounds.left;
        height = clampedBounds.bottom - clampedBounds.top;
        if (state.surface.EnsureCapacity(width, height)) {
            surfaceReady = true;
            break;
        }
        state.stamps.erase(state.stamps.begin());
    }

    state.metrics.reallocs += (state.surface.reallocCount - prevReallocs);
    if (!surfaceReady || state.stamps.empty()) {
        if (state.overlayHwnd && state.overlayVisible) {
            ShowWindow(state.overlayHwnd, SW_HIDE);
            state.overlayVisible = false;
        }
        return true;
    }

    const size_t rowBytes = static_cast<size_t>(width) * sizeof(uint32_t);
    for (int y = 0; y < height; ++y) {
        std::memset(state.surface.bits + y * state.surface.capW, 0, rowBytes);
    }

    const float lifeF = static_cast<float>(state.config.echoLifetimeMs);
    for (const EchoStamp& stamp : state.stamps) {
        const ULONGLONG ageMs = now >= stamp.bornTick ? (now - stamp.bornTick) : 0;
        const float ageT = static_cast<float>(ageMs) / lifeF;
        if (ageT >= 1.0f) continue;

        const float dpiScale = static_cast<float>(stamp.dpi) / 96.0f;
        DrawSatinStamp(state.surface.bits, state.surface.capW, width, height,
                       stamp, clampedBounds.left, clampedBounds.top,
                       kCornerRadiusDip * dpiScale, state.config, ageT);
    }

    if (state.targetHwnd && IsWindow(state.targetHwnd)) {
        const BOOL posOk = SetWindowPos(
            state.overlayHwnd, state.targetHwnd, clampedBounds.left,
            clampedBounds.top, width, height,
            SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_NOSENDCHANGING | SWP_NOREDRAW);
        if (!posOk || !VerifyOverlayBehindTarget(state.targetHwnd, state.overlayHwnd)) {
            ++state.zOrderFailures;
            ++state.metrics.zFailures;
            if (state.zOrderFailures > kMaxZOrderRetries) {
                HideAndClearSession(state, false);
                return false;
            }
        } else {
            state.zOrderFailures = 0;
        }
    }

    POINT ptDst = {clampedBounds.left, clampedBounds.top};
    POINT ptSrc = {0, 0};
    SIZE szWnd = {width, height};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    if (!UpdateLayeredWindow(state.overlayHwnd, nullptr, &ptDst, &szWnd,
                             state.surface.memDc, &ptSrc, 0, &blend, ULW_ALPHA)) {
        HideAndClearSession(state, true);
        return false;
    }

    if (!state.overlayVisible) {
        ShowWindow(state.overlayHwnd, SW_SHOWNOACTIVATE);
        if (state.targetHwnd && IsWindow(state.targetHwnd) &&
            !VerifyOverlayBehindTarget(state.targetHwnd, state.overlayHwnd)) {
            SetWindowPos(state.overlayHwnd, state.targetHwnd, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                             SWP_NOOWNERZORDER | SWP_NOSENDCHANGING);
            if (!VerifyOverlayBehindTarget(state.targetHwnd, state.overlayHwnd)) {
                HideAndClearSession(state, false);
                return false;
            }
        }
        state.overlayVisible = true;
    }
    return true;
}

// ---------------------------------------------------------------------------
// Move/Resize state machine and WinEvent hook
// ---------------------------------------------------------------------------
void RefreshAccentColorIfActive(EchoState& state) {
    EchoConfig cfg = ReadSharedConfig();
    if (cfg.colorMode != ColorMode::Accent) return;

    RgbFloat accent{kSlateBaseR, kSlateBaseG, kSlateBaseB};
    if (!TryGetWindowsAccentColor(&accent)) {
        Wh_Log(L"Accent colour unavailable during refresh; falling back to Balanced Steel-Slate");
    }

    AcquireSRWLockExclusive(&g_configLock);
    if (g_sharedConfig.colorMode == ColorMode::Accent) {
        g_sharedConfig.baseRgb = accent;
    }
    cfg = g_sharedConfig;
    ReleaseSRWLockExclusive(&g_configLock);

    state.config = cfg;
    if (!state.stamps.empty()) {
        const ULONGLONG now = GetTickCount64();
        PruneExpiredStamps(state, now);
        if (state.stamps.empty()) {
            StopAnimTimerIfIdle(state);
        } else {
            RenderStamps(state, now);
        }
    }
}

void OnMoveSizeStart(EchoState& state, HWND hwnd) {
    if (state.sessionKind != SessionKind::None && state.targetHwnd == hwnd) return;
    state.cachedTargetPid = 0;
    state.cachedTargetElevated = false;
    if (!IsEligibleTargetWindow(hwnd, state.overlayHwnd, &state)) return;

    RECT frame{};
    if (!QueryWindowFrameRect(hwnd, &frame)) return;

    state.config = ReadSharedConfig();
    const ULONGLONG now = GetTickCount64();
    state.stamps.clear();
    state.metrics.Reset();
    state.targetHwnd = hwnd;
    state.lastTargetDpi = GetTargetWindowDpi(hwnd);
    state.sessionKind = SessionKind::Unknown;
    state.initialRect = frame;
    state.lastSampledRect = frame;
    state.lastStampRect = frame;
    state.hasLastStamp = true;
    state.lastSampleQpc = QpcNow();
    state.smoothedSpeedDipPerSec = 0.0f;
    state.lastActivityTick = now;
    state.lastForegroundTick = now;
    state.zOrderFailures = 0;

    EnsureAnimTimerRunning(state);
}

void OnMoveSizeEnd(EchoState& state, HWND hwnd) {
    if (state.sessionKind == SessionKind::None) return;
    if (hwnd && state.targetHwnd && hwnd != state.targetHwnd) return;
    state.sessionKind = SessionKind::None;
    StopAnimTimerIfIdle(state);
}

void OnAnimTimerTick(EchoState& state) {
    const LONGLONG frameStart = QpcNow();
    const ULONGLONG now = GetTickCount64();

    if (g_pendingForceReset.exchange(false, std::memory_order_acq_rel)) {
        state.sessionKind = SessionKind::None;
    }

    if (state.sessionKind != SessionKind::None) {
        if (!IsEligibleTargetWindow(state.targetHwnd, state.overlayHwnd, &state)) {
            HideAndClearSession(state, false);
            return;
        }
        if (GetForegroundWindow() == state.targetHwnd) {
            state.lastForegroundTick = now;
        }
        RECT current{};
        if (!QueryWindowFrameRect(state.targetHwnd, &current)) {
            HideAndClearSession(state, false);
            return;
        }

        const UINT currentDpi = GetTargetWindowDpi(state.targetHwnd);
        const UINT monitorDpi = GetMonitorDpiForRect(current);
        const bool sizeChanged = !SameSize(current, state.lastSampledRect);
        const bool posChanged = (current.left != state.lastSampledRect.left ||
                                 current.top != state.lastSampledRect.top);
        if (sizeChanged || posChanged) state.lastActivityTick = now;

        // Update smoothed velocity in DPI-normalized DIP/s with clamped dt to
        // stay resilient to timer jitter and prevent burst echoes after stalls.
        const double rawDtSec = (state.lastSampleQpc > 0 && frameStart > state.lastSampleQpc)
                                    ? (QpcToMs(frameStart - state.lastSampleQpc) / 1000.0)
                                    : (static_cast<double>(kSampleIntervalMs) / 1000.0);
        const double clampedDtSec = std::clamp(rawDtSec, kMinSampleDtSec, kMaxSampleDtSec);
        state.lastSampleQpc = frameStart;
        const double stepDistPx = RectDistancePx(current, state.lastSampledRect);
        const float monitorDpiScale = std::max(0.5f, static_cast<float>(monitorDpi) / 96.0f);
        const float instSpeedDip = std::clamp(
            static_cast<float>((stepDistPx / monitorDpiScale) / clampedDtSec),
            0.0f, kMaxSpeedDipPerSec);
        state.smoothedSpeedDipPerSec =
            kSpeedEmaAlpha * instSpeedDip +
            (1.0f - kSpeedEmaAlpha) * state.smoothedSpeedDipPerSec;

        // Classify against initialRect so slow left/top edge resizes (<= 2 px per tick)
        // cannot accumulate and masquerade as ordinary movement.
        const GeometryAction action = ClassifyGeometryChange(
            state.initialRect, current, state.lastTargetDpi, currentDpi,
            state.sessionKind);
        state.lastTargetDpi = currentDpi;

        if (action == GeometryAction::LatchResize) {
            state.sessionKind = SessionKind::Resize;
            state.stamps.clear();
            state.lastStampRect = current;
            state.smoothedSpeedDipPerSec = 0.0f;
            if (state.overlayHwnd && state.overlayVisible) {
                ShowWindow(state.overlayHwnd, SW_HIDE);
                state.overlayVisible = false;
            }
        } else if (action == GeometryAction::ResetBaselineToMove) {
            state.sessionKind = SessionKind::Move;
            state.stamps.clear();
            state.initialRect = current;
            state.lastStampRect = current;
            state.hasLastStamp = true;
            state.smoothedSpeedDipPerSec = 0.0f;
            if (state.overlayHwnd && state.overlayVisible) {
                ShowWindow(state.overlayHwnd, SW_HIDE);
                state.overlayVisible = false;
            }
        } else if (state.sessionKind != SessionKind::Resize) {
            if (action == GeometryAction::Move) {
                state.sessionKind = SessionKind::Move;
            }
            const float spacingThresholdPx =
                ComputeVelocitySpacingPx(state.smoothedSpeedDipPerSec, monitorDpi);
            if (state.sessionKind == SessionKind::Move && state.hasLastStamp &&
                RectDistancePx(current, state.lastStampRect) >=
                    static_cast<double>(spacingThresholdPx)) {
                const float dx = static_cast<float>(current.left - state.lastStampRect.left);
                const float dy = static_cast<float>(current.top - state.lastStampRect.top);
                const float len = std::max(0.001f, std::hypot(dx, dy));

                EchoStamp stamp{};
                stamp.rect = state.lastStampRect;
                stamp.bornTick = now;
                stamp.dpi = GetMonitorDpiForRect(stamp.rect);
                stamp.dirX = dx / len;
                stamp.dirY = dy / len;
                state.stamps.push_back(stamp);
                while (state.stamps.size() > state.config.maxEchoes) {
                    state.stamps.erase(state.stamps.begin());
                }
                state.lastStampRect = current;
            }
        }
        state.lastSampledRect = current;

        const bool staleUnfocused =
            (now >= state.lastForegroundTick &&
             (now - state.lastForegroundTick) > kMissingEndUnfocusedTimeoutMs) &&
            (now >= state.lastActivityTick &&
             (now - state.lastActivityTick) > kMissingEndUnfocusedTimeoutMs);
        const bool staleIdle =
            (now >= state.lastActivityTick &&
             (now - state.lastActivityTick) > kMissingEndIdleTimeoutMs);
        if (staleUnfocused || staleIdle) state.sessionKind = SessionKind::None;
    }

    PruneExpiredStamps(state, now);
    if (state.stamps.empty()) {
        StopAnimTimerIfIdle(state);
        return;
    }

    RenderStamps(state, now);

    const double frameMs = QpcToMs(QpcNow() - frameStart);
    ++state.metrics.frames;
    state.metrics.totalMs += frameMs;
    if (frameMs > state.metrics.maxMs) state.metrics.maxMs = frameMs;
}

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd,
                           LONG idObject, LONG idChild, DWORD, DWORD) {
    if (g_stopping.load(std::memory_order_acquire)) return;
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd) return;
    EchoState* state = g_threadState;
    if (!state || !state->overlayHwnd) return;

    // Post private messages to serialize state transitions on the worker message loop.
    if (event == EVENT_SYSTEM_MOVESIZESTART) {
        PostMessageW(state->overlayHwnd, WM_ECHO_MOVESIZE_START,
                     reinterpret_cast<WPARAM>(hwnd), 0);
    } else if (event == EVENT_SYSTEM_MOVESIZEEND) {
        if (!PostMessageW(state->overlayHwnd, WM_ECHO_MOVESIZE_END,
                          reinterpret_cast<WPARAM>(hwnd), 0)) {
            g_pendingForceReset.store(true, std::memory_order_release);
        }
    }
}

LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    EchoState* state = reinterpret_cast<EchoState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    switch (msg) {
        case WM_CREATE: {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            state = reinterpret_cast<EchoState*>(cs->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(state));
            return 0;
        }
        case WM_NCHITTEST: return HTTRANSPARENT;
        case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
        case WM_TIMER:
            if (state) {
                if (wParam == kAnimTimerId) {
                    OnAnimTimerTick(*state);
                } else if (wParam == kIdleTrimTimerId) {
                    CancelIdleTrimTimer(*state);
                    if (state->sessionKind == SessionKind::None && state->stamps.empty()) {
                        state->surface.Release();
                    }
                }
            }
            return 0;
        case WM_ECHO_MOVESIZE_START:
            if (state) OnMoveSizeStart(*state, reinterpret_cast<HWND>(wParam));
            return 0;
        case WM_ECHO_MOVESIZE_END:
            if (state) OnMoveSizeEnd(*state, reinterpret_cast<HWND>(wParam));
            return 0;
        case WM_ECHO_SETTINGS_UPDATED:
            if (state) {
                state->config = ReadSharedConfig();
                if (!state->stamps.empty()) {
                    const ULONGLONG now = GetTickCount64();
                    PruneExpiredStamps(*state, now);
                    if (state->stamps.empty()) StopAnimTimerIfIdle(*state);
                    else RenderStamps(*state, now);
                }
            }
            return 0;
        case WM_DWMCOLORIZATIONCOLORCHANGED:
            if (state) RefreshAccentColorIfActive(*state);
            return 0;
        case WM_SETTINGCHANGE:
            if (state && lParam != 0 &&
                _wcsicmp(reinterpret_cast<PCWSTR>(lParam), L"ImmersiveColorSet") == 0) {
                RefreshAccentColorIfActive(*state);
            }
            return 0;
        case WM_DISPLAYCHANGE:
            if (state) HideAndClearSession(*state, true);
            return 0;
        case WM_ECHO_SHUTDOWN:
            if (state) HideAndClearSession(*state, true);
            PostQuitMessage(0);
            return 0;
        case WM_DESTROY: return 0;
        default: return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

DWORD WINAPI EchoWorkerThreadProc(LPVOID) {
    EchoState state;
    state.config = ReadSharedConfig();
    g_threadState = &state;

    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&OverlayWndProc), &module) ||
        !module) {
        g_threadState = nullptr;
        if (g_readyEvent) SetEvent(g_readyEvent);
        return 1;
    }
    g_moduleInstance = module;

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = OverlayWndProc;
    wc.hInstance = g_moduleInstance;
    wc.lpszClassName = kOverlayClassName;
    if (!RegisterClassExW(&wc)) {
        g_threadState = nullptr;
        if (g_readyEvent) SetEvent(g_readyEvent);
        return 1;
    }

    state.overlayHwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
        kOverlayClassName, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
        g_moduleInstance, &state);
    if (!state.overlayHwnd) {
        UnregisterClassW(kOverlayClassName, g_moduleInstance);
        g_threadState = nullptr;
        if (g_readyEvent) SetEvent(g_readyEvent);
        return 1;
    }

    state.winEventHook = SetWinEventHook(
        EVENT_SYSTEM_MOVESIZESTART, EVENT_SYSTEM_MOVESIZEEND, nullptr,
        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    if (!state.winEventHook) {
        DestroyWindow(state.overlayHwnd);
        state.overlayHwnd = nullptr;
        UnregisterClassW(kOverlayClassName, g_moduleInstance);
        g_threadState = nullptr;
        if (g_readyEvent) SetEvent(g_readyEvent);
        return 1;
    }

    if (g_readyEvent) SetEvent(g_readyEvent);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (state.winEventHook) {
        UnhookWinEvent(state.winEventHook);
        state.winEventHook = nullptr;
    }
    HideAndClearSession(state, true);
    if (state.overlayHwnd) {
        DestroyWindow(state.overlayHwnd);
        state.overlayHwnd = nullptr;
    }
    UnregisterClassW(kOverlayClassName, g_moduleInstance);
    g_threadState = nullptr;
    return 0;
}

void ShutdownWorker() {
    g_stopping.store(true, std::memory_order_release);
    if (g_workerThread) {
        EchoState* state = g_threadState;
        if (state && state->overlayHwnd) {
            if (!PostMessageW(state->overlayHwnd, WM_ECHO_SHUTDOWN, 0, 0) &&
                g_workerThreadId != 0) {
                PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
            }
        } else if (g_workerThreadId != 0) {
            PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
        }
        WaitForSingleObject(g_workerThread, 3000);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
        g_workerThreadId = 0;
    }
    if (g_readyEvent) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
    }
}

}  // namespace

BOOL WhTool_ModInit() {
    Wh_Log(L"Window Echo 1.0.0 initializing");
    g_stopping.store(false, std::memory_order_release);
    g_pendingForceReset.store(false, std::memory_order_release);

    WriteSharedConfig(LoadConfigFromWindhawk());

    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_readyEvent) return FALSE;

    g_workerThread = CreateThread(nullptr, 0, EchoWorkerThreadProc, nullptr, 0,
                                  &g_workerThreadId);
    if (!g_workerThread) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
        return FALSE;
    }

    WaitForSingleObject(g_readyEvent, 3000);
    CloseHandle(g_readyEvent);
    g_readyEvent = nullptr;

    if (!g_threadState || !g_threadState->overlayHwnd) {
        ShutdownWorker();
        return FALSE;
    }

    Wh_Log(L"Window Echo 1.0.0 initialized successfully");
    return TRUE;
}

void WhTool_ModUninit() {
    ShutdownWorker();
    Wh_Log(L"Window Echo 1.0.0 uninitialized");
}

void WhTool_ModSettingsChanged() {
    WriteSharedConfig(LoadConfigFromWindhawk());
    EchoState* state = g_threadState;
    if (state && state->overlayHwnd &&
        !g_stopping.load(std::memory_order_acquire)) {
        PostMessageW(state->overlayHwnd, WM_ECHO_SETTINGS_UPDATED, 0, 0);
    }
}

#if !__has_include(<windhawk_tool_mod.h>)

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

#endif

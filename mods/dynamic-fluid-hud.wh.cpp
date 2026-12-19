// ==WindhawkMod==
// @id              dynamic-fluid-hud
// @name            Dynamic Liquid Glass Volume & Brightness HUD
// @description     Apple iOS 26-style optical Liquid Glass Volume & Brightness HUD with live backdrop refraction, RGB dispersion, and interactive click-drag-scroll control.
// @version         1.0.0
// @author          neel0012-r
// @github          https://github.com/neel0012-r
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdiplus -lgdi32 -luser32 -lole32 -luuid -lwinmm
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Dynamic Liquid Glass Volume & Brightness HUD

![Dynamic Liquid Glass Volume & Brightness HUD Preview](https://raw.githubusercontent.com/neel0012-r/NotifyEnhanced/main/previews/Recording%202026-12-19%20184239.gif)

Brings true **Apple Liquid Glass** optical physics to Windows' native Volume &
Brightness HUD — compact Windows-native size, **clickable & draggable** without
stealing focus or changing the cursor, real live backdrop edge refraction, RGB
prism dispersion, and a floating Liquid Glass lens thumb that inflates and bends
the colored slider bar as you drag it.

### Highlights
- **Interactive Click, Drag & Scroll (Zero Focus Theft)**:
  - Click or drag anywhere on the slider to scrub volume/brightness fluidly.
  - While dragging, the **Liquid Glass lens thumb inflates**, becomes extra
    refractive, and stretches the pill elastically if you pull past 0% or 100%.
  - Click the **Speaker Icon** to toggle Mute with recoil shake.
  - Scroll mouse wheel over the HUD to fine-tune volume.
  - Keeps the normal system arrow cursor on hover and never steals focus.
- **Compact Windows-Native Proportions**: Sleek 250x48px capsule sized right
  alongside Windows' native OSD (scalable 70%–150% in Settings).
- **Dynamic Volume Glow**: Smoothly transitions from Liquid Blue into Warm
  Yellow-Gold starting at 80% volume, and Crimson when Muted.
- **Real Optical Edge Refraction + RGB Dispersion**: Live desktop capture via
  `WDA_EXCLUDEFROMCAPTURE` + real-time SDF convex lens refraction.

### Notes
- **Native OSD Suppression**: Enabling *Hide Default Windows OSD* hides the stock
  volume/brightness flyout (including elements that share the Windows 10 flyout,
  such as media controls).
- **Brightness Control**: Uses `\\.\LCD` IOCTLs, which apply to built-in laptop/internal
  displays.
- **Screenshots & Recording**: Excluded from screen capture by default for live
  refraction; enable *Allow Screenshots & Recording* in Settings to capture the HUD
  in OBS, Snipping Tool, or Game Bar.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- position: auto
  $name: HUD Position
  $description: Where the HUD appears on screen. Auto uses Windows native spot (Top-Left on Win10, Bottom-Center on Win11).
  $options:
  - auto: Auto (Native Windows Position)
  - bottom-center: Bottom Center (Windows 11 Style)
  - top-left: Top Left (Windows 10 Style)
  - top-center: Top Center
  - bottom-right: Bottom Right
- theme: auto
  $name: Glass Contrast Mode
  $description: Auto adapts ink and tint to the live wallpaper directly behind the glass.
  $options:
  - auto: Auto (Adaptive to Live Backdrop)
  - dark: Dark Smoked Glass
  - light: Crystal Clear Light Glass
- refractionStrength: 100
  $name: Liquid Refraction Strength (%)
  $description: Optical lens bending intensity at the curved glass edges (40 to 160).
- chromaticAberration: true
  $name: RGB Prism Dispersion
  $description: Subtle red and blue light splitting at the curved glass rim.
- hideNativeOsd: true
  $name: Hide Default Windows OSD
  $description: Automatically hides the stock Windows 10/11 volume and brightness overlay.
- enableBrightness: true
  $name: Track Brightness Changes
  $description: Shows the Liquid Glass HUD when screen brightness changes.
- autoHideMs: 1900
  $name: Auto-Hide Delay (ms)
  $description: How long the HUD stays visible after the last adjustment (600 to 6000 ms).
- scalePercent: 100
  $name: HUD Scale (%)
  $description: Size scaling percentage (70 to 150).
- enableOverscroll: true
  $name: iOS Rubber-Band Overscroll
  $description: Elastic liquid stretch animation when pushing or dragging past 0% or 100%.
- allowScreenCapture: false
  $name: Allow Screenshots & Recording
  $description: Makes the HUD visible to screen recorders (OBS, Snipping Tool, Game Bar). Snapshots the backdrop right before opening instead of updating continuously.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>
#include <objidl.h>
#include <gdiplus.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <winioctl.h>
#include <mmsystem.h>

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cwctype>
#include <memory>
#include <string>
#include <vector>

namespace {

// ============================================================================
// Constants & Custom Messages
// ============================================================================

constexpr UINT WM_APP_VOLUME_CHANGED     = WM_APP + 1;
constexpr UINT WM_APP_AUDIO_REBIND       = WM_APP + 2;
constexpr UINT WM_APP_RELOAD_SETTINGS    = WM_APP + 3;
constexpr UINT WM_APP_SHUTDOWN           = WM_APP + 4;

constexpr UINT_PTR TIMER_ANIMATION       = 1;
constexpr UINT_PTR TIMER_BRIGHTNESS_POLL = 2;

constexpr wchar_t kHudClassName[]        = L"DynamicLiquidGlassHud_WH_v100";
constexpr float kPi                      = 3.14159265358979323846f;

#ifndef WDA_NONE
#define WDA_NONE 0x00000000
#endif
#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif

#ifndef FILE_DEVICE_VIDEO
#define FILE_DEVICE_VIDEO 0x00000023
#endif
#ifndef IOCTL_VIDEO_QUERY_DISPLAY_BRIGHTNESS
#define IOCTL_VIDEO_QUERY_DISPLAY_BRIGHTNESS \
    CTL_CODE(FILE_DEVICE_VIDEO, 0x126, METHOD_BUFFERED, FILE_ANY_ACCESS)
#endif
#ifndef IOCTL_VIDEO_SET_DISPLAY_BRIGHTNESS
#define IOCTL_VIDEO_SET_DISPLAY_BRIGHTNESS \
    CTL_CODE(FILE_DEVICE_VIDEO, 0x127, METHOD_BUFFERED, FILE_ANY_ACCESS)
#endif

struct DisplayBrightnessIoctl {
    UCHAR ucDisplayPolicy;
    UCHAR ucACBrightness;
    UCHAR ucDCBrightness;
};

enum class HudPosition { Auto, BottomCenter, TopLeft, TopCenter, BottomRight };
enum class HudTheme    { Auto, Dark, Light };
enum class HudMode     { Volume, Brightness };

struct ModSettings {
    HudPosition position     = HudPosition::Auto;
    HudTheme theme           = HudTheme::Auto;
    int refractionStrength   = 100;
    bool chromaticAberration = true;
    bool hideNativeOsd       = true;
    bool enableBrightness    = true;
    int autoHideMs           = 1900;
    int scalePercent         = 100;
    bool enableOverscroll    = true;
    bool allowScreenCapture  = false;
};

// ============================================================================
// Damped Harmonic Spring Physics
// ============================================================================

struct Spring {
    float value    = 0.0f;
    float velocity = 0.0f;
    float target   = 0.0f;

    void Step(float dt, float stiffness, float damping) {
        if (dt <= 0.0f) return;
        const int steps = (dt > 0.014f) ? 2 : 1;
        const float h = dt / static_cast<float>(steps);
        for (int i = 0; i < steps; ++i) {
            float force = (target - value) * stiffness;
            float damp  = -velocity * damping;
            velocity += (force + damp) * h;
            value    += velocity * h;
        }
        if (std::isnan(value) || std::isinf(value)) {
            value = target;
            velocity = 0.0f;
        }
    }
};

// ============================================================================
// Global State & Hooks
// ============================================================================

std::atomic<bool> g_hideNativeOsd{true};
std::atomic<bool> g_shuttingDown{false};
std::atomic<HWND> g_hHudWnd{nullptr};
std::atomic<HWND> g_confirmedWin11Osd{nullptr};
HANDLE g_hHudThread  = nullptr;
HANDLE g_hReadyEvent = nullptr;

decltype(&ShowWindow)   ShowWindow_Original   = nullptr;
decltype(&SetWindowPos) SetWindowPos_Original = nullptr;

struct ScopeExitEvent {
    HANDLE hEvent;
    ~ScopeExitEvent() {
        if (hEvent) SetEvent(hEvent);
    }
};

// ============================================================================
// Math & Color Helpers
// ============================================================================

inline float ClampF(float v, float lo, float hi) {
    return (std::max)(lo, (std::min)(hi, v));
}

inline BYTE ClampByte(float v) {
    return static_cast<BYTE>(ClampF(v + 0.5f, 0.0f, 255.0f));
}

inline BYTE LerpByte(BYTE a, BYTE b, float t) {
    t = ClampF(t, 0.0f, 1.0f);
    return static_cast<BYTE>(a + (b - a) * t + 0.5f);
}

inline Gdiplus::Color LerpColor(const Gdiplus::Color& c1, const Gdiplus::Color& c2, float t) {
    return Gdiplus::Color(
        LerpByte(c1.GetA(), c2.GetA(), t),
        LerpByte(c1.GetR(), c2.GetR(), t),
        LerpByte(c1.GetG(), c2.GetG(), t),
        LerpByte(c1.GetB(), c2.GetB(), t));
}

inline float SdRoundedBox(float px, float py, float halfW, float halfH, float r) {
    float qx = std::fabs(px) - (halfW - r);
    float qy = std::fabs(py) - (halfH - r);
    float ox = (std::max)(qx, 0.0f);
    float oy = (std::max)(qy, 0.0f);
    return std::sqrt(ox * ox + oy * oy) + (std::min)((std::max)(qx, qy), 0.0f) - r;
}

inline void SampleBGRA(const uint8_t* src, int w, int h, float fx, float fy,
                       float& outR, float& outG, float& outB) {
    fx = ClampF(fx, 0.0f, static_cast<float>(w - 1) - 0.001f);
    fy = ClampF(fy, 0.0f, static_cast<float>(h - 1) - 0.001f);
    int x0 = static_cast<int>(fx);
    int y0 = static_cast<int>(fy);
    int x1 = (std::min)(x0 + 1, w - 1);
    int y1 = (std::min)(y0 + 1, h - 1);
    float tx = fx - x0;
    float ty = fy - y0;

    const uint8_t* p00 = src + (y0 * w + x0) * 4;
    const uint8_t* p10 = src + (y0 * w + x1) * 4;
    const uint8_t* p01 = src + (y1 * w + x0) * 4;
    const uint8_t* p11 = src + (y1 * w + x1) * 4;

    float w00 = (1.0f - tx) * (1.0f - ty);
    float w10 = tx * (1.0f - ty);
    float w01 = (1.0f - tx) * ty;
    float w11 = tx * ty;

    outB = p00[0] * w00 + p10[0] * w10 + p01[0] * w01 + p11[0] * w11;
    outG = p00[1] * w00 + p10[1] * w10 + p01[1] * w01 + p11[1] * w11;
    outR = p00[2] * w00 + p10[2] * w10 + p01[2] * w01 + p11[2] * w11;
}

bool IsWindows11OrNewer() {
    using RtlGetVersionFn = LONG(WINAPI*)(PRTL_OSVERSIONINFOW);
    HMODULE hNtDll = GetModuleHandleW(L"ntdll.dll");
    if (!hNtDll) return false;
    auto fn = reinterpret_cast<RtlGetVersionFn>(GetProcAddress(hNtDll, "RtlGetVersion"));
    if (!fn) return false;
    RTL_OSVERSIONINFOW rovi{};
    rovi.dwOSVersionInfoSize = sizeof(rovi);
    if (fn(&rovi) == 0) {
        return rovi.dwMajorVersion > 10 ||
               (rovi.dwMajorVersion == 10 && rovi.dwBuildNumber >= 22000);
    }
    return false;
}

void AddRoundedRectPath(Gdiplus::GraphicsPath& path, float x, float y, float w, float h, float r) {
    float maxR = (std::min)(w, h) * 0.5f;
    r = ClampF(r, 0.5f, maxR);
    float d = r * 2.0f;
    path.AddArc(x, y, d, d, 180.0f, 90.0f);
    path.AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
    path.AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    path.AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

// ============================================================================
// Dynamic DPI & Thread Description Helpers
// ============================================================================

float GetWindowDpiScale(HWND hWnd) {
    using GetDpiForWindowFn = UINT(WINAPI*)(HWND);
    static auto fn = reinterpret_cast<GetDpiForWindowFn>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    if (fn && hWnd) {
        UINT dpi = fn(hWnd);
        if (dpi >= 72 && dpi <= 480) {
            return static_cast<float>(dpi) / 96.0f;
        }
    }
    return 1.0f;
}

float GetMonitorDpiScale(HMONITOR hMon) {
    if (!hMon) return 1.0f;
    using GetDpiForMonitorFn = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static HMODULE hShcore = LoadLibraryW(L"shcore.dll");
    static auto fn = hShcore
        ? reinterpret_cast<GetDpiForMonitorFn>(GetProcAddress(hShcore, "GetDpiForMonitor"))
        : nullptr;
    if (fn) {
        UINT dpiX = 96, dpiY = 96;
        // MDT_EFFECTIVE_DPI == 0
        if (SUCCEEDED(fn(hMon, 0, &dpiX, &dpiY)) && dpiX >= 72 && dpiX <= 480) {
            return static_cast<float>(dpiX) / 96.0f;
        }
    }
    return 1.0f;
}

bool ContainsCaseInsensitive(const wchar_t* haystack, const wchar_t* needle) {
    if (!haystack || !needle || !*needle) return false;
    size_t nLen = wcslen(needle);
    for (const wchar_t* p = haystack; *p; ++p) {
        size_t i = 0;
        while (i < nLen && p[i] && std::towlower(p[i]) == std::towlower(needle[i])) {
            ++i;
        }
        if (i == nLen) return true;
    }
    return false;
}

bool IsKnownNonOsdFlyout(HWND hWnd) {
    using GetThreadDescriptionFn = HRESULT(WINAPI*)(HANDLE, PWSTR*);
    static auto fn = reinterpret_cast<GetThreadDescriptionFn>(
        GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetThreadDescription"));
    if (!fn) return false;

    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) return false;

    HANDLE hThread = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, tid);
    if (!hThread) return false;

    PWSTR desc = nullptr;
    bool nonOsd = false;
    if (SUCCEEDED(fn(hThread, &desc)) && desc) {
        static constexpr const wchar_t* kExcluded[] = {
            L"Snap", L"TaskView", L"VirtualDesktop", L"Multitasking",
            L"AltTab", L"StartMenu", L"Search", L"Notification",
            L"Widgets", L"Copilot", L"ActionCenter", L"QuickSettings",
            L"JumpList", L"Taskbar"
        };
        for (const wchar_t* kw : kExcluded) {
            if (ContainsCaseInsensitive(desc, kw)) {
                nonOsd = true;
                break;
            }
        }
        LocalFree(desc);
    }
    CloseHandle(hThread);
    return nonOsd;
}

// ============================================================================
// Native Windows 10 & 11 OSD Suppression Hooks
// ============================================================================

bool IsNativeOsdWindow(HWND hWnd, int overrideW = -1, int overrideH = -1,
                       int overrideX = 0, int overrideY = 0, bool hasOverridePos = false) {
    if (!hWnd || hWnd == g_hHudWnd.load()) return false;

    wchar_t cls[64] = {};
    if (GetClassNameW(hWnd, cls, 64) == 0) return false;

    RECT rc{};
    if (!GetWindowRect(hWnd, &rc)) return false;

    int w = (overrideW > 0) ? overrideW : (rc.right - rc.left);
    int h = (overrideH > 0) ? overrideH : (rc.bottom - rc.top);
    int x = hasOverridePos ? overrideX : rc.left;
    int y = hasOverridePos ? overrideY : rc.top;

    const float dpiScale = GetWindowDpiScale(hWnd);
    const float logicalW = static_cast<float>(w) / dpiScale;
    const float logicalH = static_cast<float>(h) / dpiScale;

    if (wcscmp(cls, L"NativeHWNDHost") == 0) {
        if (GetWindowTextLengthW(hWnd) == 0 &&
            FindWindowExW(hWnd, nullptr, L"DirectUIHWND", nullptr) != nullptr) {
            // Covers Win10 volume/brightness flyout (including media controls) across all DPIs
            if (logicalW > 0.0f && logicalW <= 700.0f &&
                logicalH > 0.0f && logicalH <= 260.0f) {
                return true;
            }
        }
    }

    if (wcscmp(cls, L"XamlExplorerHostIslandWindow") == 0) {
        if (hWnd == g_confirmedWin11Osd.load()) {
            return true;
        }

        LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
        if ((exStyle & WS_EX_TOPMOST) && (exStyle & WS_EX_NOACTIVATE)) {
            if (IsKnownNonOsdFlyout(hWnd)) {
                return false;
            }

            // Win11 native volume/brightness pill is compact (~200x52 logical px)
            // and sits in the lower half of the monitor, never at the top edge (Snap Assist bar).
            if (logicalW >= 100.0f && logicalW <= 380.0f &&
                logicalH >= 32.0f && logicalH <= 115.0f) {
                HMONITOR hMon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
                MONITORINFO mi{};
                mi.cbSize = sizeof(mi);
                if (GetMonitorInfoW(hMon, &mi)) {
                    const int monW = mi.rcMonitor.right - mi.rcMonitor.left;
                    const int monH = mi.rcMonitor.bottom - mi.rcMonitor.top;
                    const int winCenterX = x + w / 2;
                    const int monCenterX = mi.rcMonitor.left + monW / 2;
                    const bool nearHorizontalCenter =
                        std::abs(winCenterX - monCenterX) <= static_cast<int>(120.0f * dpiScale);
                    const bool inLowerHalf = y >= mi.rcMonitor.top + (monH / 2);
                    if (nearHorizontalCenter && inLowerHalf) {
                        g_confirmedWin11Osd.store(hWnd);
                        return true;
                    }
                }
            }
        }
    }

    return false;
}

BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    if (g_hideNativeOsd.load() && nCmdShow != SW_HIDE && IsNativeOsdWindow(hWnd)) {
        return ShowWindow_Original(hWnd, SW_HIDE);
    }
    return ShowWindow_Original(hWnd, nCmdShow);
}

BOOL WINAPI SetWindowPos_Hook(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) {
    if (g_hideNativeOsd.load() && (uFlags & SWP_SHOWWINDOW)) {
        int overrideW = (!(uFlags & SWP_NOSIZE) && cx > 0) ? cx : -1;
        int overrideH = (!(uFlags & SWP_NOSIZE) && cy > 0) ? cy : -1;
        bool hasPos = !(uFlags & SWP_NOMOVE);
        if (IsNativeOsdWindow(hWnd, overrideW, overrideH, X, Y, hasPos)) {
            uFlags = (uFlags & ~SWP_SHOWWINDOW) | SWP_HIDEWINDOW;
        }
    }
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

// ============================================================================
// Fast Non-Blocking Brightness Reader / Writer (Internal LCD Kernel IOCTL)
// ============================================================================

class BrightnessController {
public:
    BrightnessController() {
        m_hLcd = CreateFileW(
            L"\\\\.\\LCD", GENERIC_READ | GENERIC_WRITE,
            FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        if (m_hLcd == INVALID_HANDLE_VALUE) {
            m_hLcd = CreateFileW(
                L"\\\\.\\LCD", GENERIC_READ,
                FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        } else {
            m_canWrite = true;
        }
    }
    ~BrightnessController() {
        if (m_hLcd != INVALID_HANDLE_VALUE) CloseHandle(m_hLcd);
    }

    bool IsSupported() const { return m_hLcd != INVALID_HANDLE_VALUE; }

    bool Query(int& outPercent, bool* outPowerSourceChanged = nullptr) {
        if (outPowerSourceChanged) *outPowerSourceChanged = false;
        if (m_hLcd == INVALID_HANDLE_VALUE) return false;
        DisplayBrightnessIoctl db{};
        DWORD bytesReturned = 0;
        if (DeviceIoControl(m_hLcd, IOCTL_VIDEO_QUERY_DISPLAY_BRIGHTNESS,
                            nullptr, 0, &db, sizeof(db), &bytesReturned, nullptr)) {
            SYSTEM_POWER_STATUS sps{};
            BYTE acLine = 1;
            int val = db.ucACBrightness;
            if (GetSystemPowerStatus(&sps)) {
                acLine = sps.ACLineStatus;
                if (acLine == 0) val = db.ucDCBrightness;
            }
            if (m_lastACLine != 255 && m_lastACLine != acLine && outPowerSourceChanged) {
                *outPowerSourceChanged = true;
            }
            m_lastACLine = acLine;
            outPercent = (std::max)(0, (std::min)(100, val));
            return true;
        }
        return false;
    }

    bool Set(int percent) {
        if (m_hLcd == INVALID_HANDLE_VALUE || !m_canWrite) return false;
        UCHAR v = static_cast<UCHAR>((std::max)(0, (std::min)(100, percent)));
        DisplayBrightnessIoctl db{};
        db.ucDisplayPolicy = 3; // AC + DC
        db.ucACBrightness  = v;
        db.ucDCBrightness  = v;
        DWORD bytesReturned = 0;
        return DeviceIoControl(m_hLcd, IOCTL_VIDEO_SET_DISPLAY_BRIGHTNESS,
                               &db, sizeof(db), nullptr, 0, &bytesReturned, nullptr) != FALSE;
    }

private:
    HANDLE m_hLcd = INVALID_HANDLE_VALUE;
    bool m_canWrite = false;
    BYTE m_lastACLine = 255;
};

// ============================================================================
// WASAPI Volume & Audio Device Listener
// ============================================================================

class AudioVolumeCallback final : public IAudioEndpointVolumeCallback {
public:
    explicit AudioVolumeCallback(HWND hTarget) : m_hTarget(hTarget) {}
    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&m_ref); }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG r = InterlockedDecrement(&m_ref);
        if (r == 0) delete this;
        return r;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, VOID** ppv) override {
        if (!ppv) return E_POINTER;
        if (riid == IID_IUnknown || riid == __uuidof(IAudioEndpointVolumeCallback)) {
            AddRef();
            *ppv = this;
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA pNotify) override {
        if (!pNotify || !m_hTarget || g_shuttingDown.load()) return S_OK;
        int volInt = static_cast<int>(ClampF(pNotify->fMasterVolume, 0.0f, 1.0f) * 1000.0f + 0.5f);
        PostMessageW(m_hTarget, WM_APP_VOLUME_CHANGED,
                     static_cast<WPARAM>(volInt),
                     static_cast<LPARAM>(pNotify->bMuted ? 1 : 0));
        return S_OK;
    }
private:
    LONG m_ref = 1;
    HWND m_hTarget = nullptr;
};

class AudioDeviceNotifier final : public IMMNotificationClient {
public:
    explicit AudioDeviceNotifier(HWND hTarget) : m_hTarget(hTarget) {}
    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&m_ref); }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG r = InterlockedDecrement(&m_ref);
        if (r == 0) delete this;
        return r;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, VOID** ppv) override {
        if (!ppv) return E_POINTER;
        if (riid == IID_IUnknown || riid == __uuidof(IMMNotificationClient)) {
            AddRef();
            *ppv = this;
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR) override {
        if (flow == eRender && role == eConsole && m_hTarget && !g_shuttingDown.load()) {
            PostMessageW(m_hTarget, WM_APP_AUDIO_REBIND, 0, 0);
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override { return S_OK; }
private:
    LONG m_ref = 1;
    HWND m_hTarget = nullptr;
};

// ============================================================================
// Interactive Optical Liquid Glass HUD Controller
// ============================================================================

class LiquidGlassHudController {
public:
    explicit LiquidGlassHudController(HWND hWnd) : m_hWnd(hWnd) {
        QueryPerformanceFrequency(&m_qpcFreq);
        QueryPerformanceCounter(&m_lastFrameTime);
        m_isWin11 = IsWindows11OrNewer();

        ReloadSettings();
        InitAudio();
        InitBrightness();
    }

    ~LiquidGlassHudController() {
        SetHighResTimer(false);
        CleanupAudio();
        DestroyBuffers();
    }

    void ReloadSettings() {
        auto pos = WindhawkUtils::StringSetting::make(L"position");
        if (wcscmp(pos, L"bottom-center") == 0)     m_settings.position = HudPosition::BottomCenter;
        else if (wcscmp(pos, L"top-left") == 0)     m_settings.position = HudPosition::TopLeft;
        else if (wcscmp(pos, L"top-center") == 0)   m_settings.position = HudPosition::TopCenter;
        else if (wcscmp(pos, L"bottom-right") == 0) m_settings.position = HudPosition::BottomRight;
        else                                        m_settings.position = HudPosition::Auto;

        auto th = WindhawkUtils::StringSetting::make(L"theme");
        if (wcscmp(th, L"dark") == 0)       m_settings.theme = HudTheme::Dark;
        else if (wcscmp(th, L"light") == 0) m_settings.theme = HudTheme::Light;
        else                                m_settings.theme = HudTheme::Auto;

        m_settings.refractionStrength  = (std::max)(40, (std::min)(160, Wh_GetIntSetting(L"refractionStrength")));
        m_settings.chromaticAberration = Wh_GetIntSetting(L"chromaticAberration") != 0;
        m_settings.hideNativeOsd       = Wh_GetIntSetting(L"hideNativeOsd") != 0;
        m_settings.enableBrightness    = Wh_GetIntSetting(L"enableBrightness") != 0;
        m_settings.autoHideMs          = (std::max)(600, (std::min)(6000, Wh_GetIntSetting(L"autoHideMs")));
        m_settings.scalePercent        = (std::max)(70, (std::min)(150, Wh_GetIntSetting(L"scalePercent")));
        m_settings.enableOverscroll    = Wh_GetIntSetting(L"enableOverscroll") != 0;
        m_settings.allowScreenCapture  = Wh_GetIntSetting(L"allowScreenCapture") != 0;

        if (m_settings.allowScreenCapture) {
            SetWindowDisplayAffinity(m_hWnd, WDA_NONE);
            m_excludeCaptureOk = false;
        } else {
            m_excludeCaptureOk = (SetWindowDisplayAffinity(m_hWnd, WDA_EXCLUDEFROMCAPTURE) != FALSE);
        }

        g_hideNativeOsd.store(m_settings.hideNativeOsd);

        KillTimer(m_hWnd, TIMER_BRIGHTNESS_POLL);
        if (m_settings.enableBrightness && m_brightness.IsSupported()) {
            SetTimer(m_hWnd, TIMER_BRIGHTNESS_POLL, 120, nullptr);
        }

        RefreshDpiAndOrigin(true);
    }

    LRESULT OnNcHitTest(int screenX, int screenY) const {
        if (!m_visible && m_opacity.value < 0.05f) return HTTRANSPARENT;
        POINT pt{screenX, screenY};
        ScreenToClient(m_hWnd, &pt);
        float dx = static_cast<float>(pt.x) - m_lastCx;
        float dy = static_cast<float>(pt.y) - m_lastCy;
        float sd = SdRoundedBox(dx, dy, m_lastPillW * 0.5f, m_lastPillH * 0.5f, m_lastPillH * 0.5f);
        return (sd <= 2.0f) ? HTCLIENT : HTTRANSPARENT;
    }

    void OnMouseMove(int x, int y) {
        (void)y;
        if (!m_hovering) {
            m_hovering = true;
            TRACKMOUSEEVENT tme{};
            tme.cbSize = sizeof(tme);
            tme.dwFlags = TME_LEAVE;
            tme.hwndTrack = m_hWnd;
            TrackMouseEvent(&tme);
        }
        m_lastActivityMs = GetTickCount64();

        if (m_isDragging) {
            ApplyDragFromX(static_cast<float>(x));
        }
    }

    void OnMouseLeave() {
        m_hovering = false;
        m_lastActivityMs = GetTickCount64();
    }

    void OnLButtonDown(int x, int y) {
        (void)y;
        m_lastActivityMs = GetTickCount64();

        if (m_mode == HudMode::Volume && static_cast<float>(x) < m_lastTrackX - 4.0f) {
            if (m_pEndpointVol) {
                BOOL curMute = FALSE;
                if (SUCCEEDED(m_pEndpointVol->GetMute(&curMute))) {
                    m_pEndpointVol->SetMute(!curMute, nullptr);
                }
            }
            return;
        }

        const float s = m_effectiveScale;
        if (static_cast<float>(x) > m_lastTrackX + m_lastTrackW + 12.0f * s) {
            return;
        }

        m_isDragging = true;
        m_dragHold.target = 1.0f;
        SetCapture(m_hWnd);
        ApplyDragFromX(static_cast<float>(x));
    }

    void OnLButtonUp() {
        EndDrag();
    }

    void OnCaptureChanged() {
        EndDrag();
    }

    void OnMouseWheel(int delta) {
        if (delta == 0) return;
        m_lastActivityMs = GetTickCount64();
        m_wheelAccum += delta;
        int notches = m_wheelAccum / WHEEL_DELTA;
        if (notches == 0) return;
        m_wheelAccum -= notches * WHEEL_DELTA;

        float step = static_cast<float>(notches) * 0.02f;

        if (m_mode == HudMode::Volume && m_pEndpointVol) {
            float cur = m_lastVol;
            m_pEndpointVol->GetMasterVolumeLevelScalar(&cur);
            float next = ClampF(cur + step, 0.0f, 1.0f);
            if (m_muted && step > 0.0f) {
                m_pEndpointVol->SetMute(FALSE, nullptr);
            }
            m_pEndpointVol->SetMasterVolumeLevelScalar(next, nullptr);
            if (m_settings.enableOverscroll) {
                if (next >= 0.999f && cur >= 0.999f && step > 0.0f) {
                    m_overscroll.velocity = (std::min)(m_overscroll.velocity + 10.0f, 15.0f);
                } else if (next <= 0.001f && cur <= 0.001f && step < 0.0f) {
                    m_overscroll.velocity = (std::max)(m_overscroll.velocity - 10.0f, -15.0f);
                }
            }
        } else if (m_mode == HudMode::Brightness && m_brightness.IsSupported()) {
            int nextB = (std::max)(0, (std::min)(100, m_lastBrightness + notches * 4));
            if (m_brightness.Set(nextB)) {
                m_lastBrightness = nextB;
                m_level.target = nextB / 100.0f;
                m_sunAngle.target = m_level.target * 240.0f;
                m_thumbExpand.velocity = 7.0f;
            }
        }
    }

    void OnVolumeChanged(int volMilli, bool muted) {
        float newVol = ClampF(volMilli / 1000.0f, 0.0f, 1.0f);

        if (!m_isDragging) {
            if (m_settings.enableOverscroll && m_visible && m_mode == HudMode::Volume && muted == m_muted) {
                if (newVol >= 0.999f && m_lastVol >= 0.999f) {
                    m_overscroll.velocity = (std::min)(m_overscroll.velocity + 12.0f, 16.0f);
                } else if (newVol <= 0.001f && m_lastVol <= 0.001f) {
                    m_overscroll.velocity = (std::max)(m_overscroll.velocity - 12.0f, -16.0f);
                }
            }
            m_thumbExpand.velocity = 8.0f;
            m_iconPop.velocity = 8.5f;
        }

        if (muted != m_muted) {
            m_muteShake.velocity = muted ? 22.0f : -14.0f;
        }

        m_mode = HudMode::Volume;
        m_muted = muted;
        m_lastVol = newVol;
        m_level.target = muted ? 0.0f : newVol;

        TriggerShow();
    }

    void OnAudioRebind() {
        CleanupAudio();
        InitAudio();
    }

    void OnBrightnessPoll() {
        if (!m_settings.enableBrightness || m_isDragging) return;
        int cur = 0;
        bool powerChanged = false;
        if (!m_brightness.Query(cur, &powerChanged)) return;

        if (!m_hasBrightnessBaseline || powerChanged) {
            m_lastBrightness = cur;
            m_hasBrightnessBaseline = true;
            return;
        }

        if (cur != m_lastBrightness) {
            float norm = ClampF(cur / 100.0f, 0.0f, 1.0f);
            m_lastBrightness = cur;
            m_mode = HudMode::Brightness;
            m_muted = false;
            m_level.target = norm;
            m_sunAngle.target = norm * 240.0f;
            m_thumbExpand.velocity = 8.0f;
            m_iconPop.velocity = 8.0f;
            TriggerShow();
        }
    }

    void OnAnimationTick() {
        LARGE_INTEGER now{};
        QueryPerformanceCounter(&now);
        float dt = static_cast<float>(now.QuadPart - m_lastFrameTime.QuadPart) /
                   static_cast<float>(m_qpcFreq.QuadPart);
        m_lastFrameTime = now;
        dt = ClampF(dt, 0.001f, 0.035f);

        ULONGLONG tickNow = GetTickCount64();
        if (m_hovering && !m_isDragging) {
            POINT pt{};
            if (GetCursorPos(&pt)) {
                if (OnNcHitTest(pt.x, pt.y) != HTCLIENT) {
                    m_hovering = false;
                }
            }
        }
        if (m_hovering || m_isDragging) {
            m_lastActivityMs = tickNow;
        } else if (m_visible && (tickNow - m_lastActivityMs) >= static_cast<ULONGLONG>(m_settings.autoHideMs)) {
            m_visible = false;
            m_morph.target = 0.0f;
            m_opacity.target = 0.0f;
        }

        m_morph.Step(dt, m_visible ? 310.0f : 340.0f, m_visible ? 21.0f : 29.0f);
        m_opacity.Step(dt, m_visible ? 320.0f : 310.0f, m_visible ? 28.0f : 29.0f);
        m_level.Step(dt, m_isDragging ? 460.0f : 310.0f, m_isDragging ? 34.0f : 24.0f);
        m_overscroll.Step(dt, 360.0f, 18.0f);
        m_dragHold.Step(dt, 340.0f, 22.0f);
        m_thumbExpand.Step(dt, 280.0f, 16.0f);
        m_iconPop.Step(dt, 340.0f, 19.0f);
        m_muteShake.Step(dt, 520.0f, 16.0f);
        m_sunAngle.Step(dt, 180.0f, 18.0f);

        if (!m_visible && m_opacity.value < 0.008f && m_morph.value < 0.02f) {
            m_opacity.value = 0.0f;
            m_morph.value = 0.0f;
            m_hovering = false;
            m_wheelAccum = 0;
            EndDrag();
            ShowWindow(m_hWnd, SW_HIDE);
            KillTimer(m_hWnd, TIMER_ANIMATION);
            SetHighResTimer(false);
            m_animating = false;
            return;
        }

        auto isSettled = [](const Spring& sp, float eps) {
            return std::fabs(sp.target - sp.value) < eps && std::fabs(sp.velocity) < eps * 8.0f;
        };
        bool springsIdle = m_visible && !m_isDragging &&
            isSettled(m_morph, 0.002f) &&
            isSettled(m_opacity, 0.002f) &&
            isSettled(m_level, 0.001f) &&
            isSettled(m_overscroll, 0.002f) &&
            isSettled(m_dragHold, 0.002f) &&
            isSettled(m_thumbExpand, 0.005f) &&
            isSettled(m_iconPop, 0.005f) &&
            isSettled(m_muteShake, 0.005f) &&
            isSettled(m_sunAngle, 0.05f);

        if (springsIdle && (tickNow - m_lastRenderMs) < 66) {
            return;
        }
        m_lastRenderMs = tickNow;
        RenderFrame();
    }

private:
    void EndDrag() {
        if (!m_isDragging) return;
        m_isDragging = false;
        m_dragHold.target = 0.0f;
        m_overscroll.target = 0.0f;
        m_lastActivityMs = GetTickCount64();
        if (GetCapture() == m_hWnd) {
            ReleaseCapture();
        }
    }

    void ApplyDragFromX(float x) {
        if (m_lastTrackW < 10.0f) return;
        float rawT = (x - m_lastTrackX) / m_lastTrackW;
        float clampedT = ClampF(rawT, 0.0f, 1.0f);

        if (m_settings.enableOverscroll) {
            if (rawT > 1.0f) {
                float extra = rawT - 1.0f;
                m_overscroll.target = ClampF(std::tanh(extra * 2.2f) * 0.72f, 0.0f, 0.75f);
            } else if (rawT < 0.0f) {
                float extra = -rawT;
                m_overscroll.target = -ClampF(std::tanh(extra * 2.2f) * 0.72f, 0.0f, 0.75f);
            } else {
                m_overscroll.target = 0.0f;
            }
        }

        m_level.target = clampedT;
        m_lastActivityMs = GetTickCount64();

        if (m_mode == HudMode::Volume && m_pEndpointVol) {
            if (m_muted && clampedT > 0.005f) {
                m_pEndpointVol->SetMute(FALSE, nullptr);
                m_muted = false;
            }
            if (std::fabs(clampedT - m_lastVol) > 0.004f || clampedT == 0.0f || clampedT == 1.0f) {
                m_lastVol = clampedT;
                m_pEndpointVol->SetMasterVolumeLevelScalar(clampedT, nullptr);
            }
        } else if (m_mode == HudMode::Brightness) {
            int newB = static_cast<int>(clampedT * 100.0f + 0.5f);
            m_sunAngle.target = clampedT * 240.0f;
            if (newB != m_lastBrightness && m_brightness.Set(newB)) {
                m_lastBrightness = newB;
            }
        }
    }

    void TriggerShow() {
        m_lastActivityMs = GetTickCount64();

        if (!m_visible) {
            RefreshDpiAndOrigin(false);
            m_visible = true;
            m_morph.target = 1.0f;
            m_opacity.target = 1.0f;
            m_level.value = m_level.target;
            m_level.velocity = 0.0f;
            m_sunAngle.value = m_level.target * 240.0f;
            m_sunAngle.target = m_sunAngle.value;
            QueryPerformanceCounter(&m_lastFrameTime);

            if (!m_excludeCaptureOk && !IsWindowVisible(m_hWnd)) {
                CaptureBackdrop(m_cachedOrigin);
            }
        }

        if (!IsWindowVisible(m_hWnd)) {
            SetWindowPos(m_hWnd, HWND_TOPMOST, m_cachedOrigin.x, m_cachedOrigin.y,
                         m_canvasW, m_canvasH, SWP_NOACTIVATE | SWP_SHOWWINDOW);
        }

        m_lastBackdropCaptureMs = 0;
        if (!m_animating) {
            m_animating = true;
            SetHighResTimer(true);
            SetTimer(m_hWnd, TIMER_ANIMATION, 8, nullptr);
        }

        RenderFrame();
    }

    void SetHighResTimer(bool enable) {
        if (enable && !m_highResTimerActive) {
            timeBeginPeriod(1);
            m_highResTimerActive = true;
        } else if (!enable && m_highResTimerActive) {
            timeEndPeriod(1);
            m_highResTimerActive = false;
        }
    }

    void CaptureBackdrop(POINT origin) {
        if (!m_hBgDC || !m_pBgBits) return;
        HDC hScreen = GetDC(nullptr);
        if (!hScreen) return;
        BitBlt(m_hBgDC, 0, 0, m_canvasW, m_canvasH, hScreen, origin.x, origin.y, SRCCOPY);
        GdiFlush();
        ReleaseDC(nullptr, hScreen);

        const uint8_t* p = static_cast<const uint8_t*>(m_pBgBits);
        double lumSum = 0.0;
        int samples = 0;
        for (int y = m_canvasH / 4; y < (m_canvasH * 3) / 4; y += 5) {
            for (int x = m_canvasW / 6; x < (m_canvasW * 5) / 6; x += 7) {
                const uint8_t* px = p + (y * m_canvasW + x) * 4;
                lumSum += 0.114 * px[0] + 0.587 * px[1] + 0.299 * px[2];
                ++samples;
            }
        }
        m_backdropLuma = (samples > 0) ? static_cast<float>(lumSum / (samples * 255.0)) : 0.3f;
    }

    void InitAudio() {
        HRESULT hr = CoCreateInstance(
            __uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
            __uuidof(IMMDeviceEnumerator), reinterpret_cast<void**>(&m_pEnumerator));
        if (FAILED(hr) || !m_pEnumerator) return;

        m_pDeviceNotifier = new AudioDeviceNotifier(m_hWnd);
        m_pEnumerator->RegisterEndpointNotificationCallback(m_pDeviceNotifier);

        IMMDevice* pDevice = nullptr;
        hr = m_pEnumerator->GetDefaultAudioEndpoint(eRender, eConsole, &pDevice);
        if (SUCCEEDED(hr) && pDevice) {
            hr = pDevice->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL,
                                   nullptr, reinterpret_cast<void**>(&m_pEndpointVol));
            pDevice->Release();
        }

        if (SUCCEEDED(hr) && m_pEndpointVol) {
            float curVol = 0.5f;
            BOOL curMute = FALSE;
            m_pEndpointVol->GetMasterVolumeLevelScalar(&curVol);
            m_pEndpointVol->GetMute(&curMute);
            m_lastVol = curVol;
            m_muted = (curMute != FALSE);
            m_level.value = m_muted ? 0.0f : curVol;
            m_level.target = m_level.value;

            m_pVolCallback = new AudioVolumeCallback(m_hWnd);
            m_pEndpointVol->RegisterControlChangeNotify(m_pVolCallback);
        }
    }

    void CleanupAudio() {
        if (m_pEndpointVol && m_pVolCallback) {
            m_pEndpointVol->UnregisterControlChangeNotify(m_pVolCallback);
        }
        if (m_pVolCallback) { m_pVolCallback->Release(); m_pVolCallback = nullptr; }
        if (m_pEndpointVol) { m_pEndpointVol->Release(); m_pEndpointVol = nullptr; }
        if (m_pEnumerator && m_pDeviceNotifier) {
            m_pEnumerator->UnregisterEndpointNotificationCallback(m_pDeviceNotifier);
        }
        if (m_pDeviceNotifier) { m_pDeviceNotifier->Release(); m_pDeviceNotifier = nullptr; }
        if (m_pEnumerator) { m_pEnumerator->Release(); m_pEnumerator = nullptr; }
    }

    void InitBrightness() {
        int cur = 0;
        if (m_brightness.Query(cur)) {
            m_lastBrightness = cur;
            m_hasBrightnessBaseline = true;
            m_sunAngle.value = (cur / 100.0f) * 240.0f;
            m_sunAngle.target = m_sunAngle.value;
        }
    }

    void RebuildCachedFont() {
        m_pctFontFamily = std::make_unique<Gdiplus::FontFamily>(L"Segoe UI Semibold");
        const bool hasSemi = m_pctFontFamily->IsAvailable();
        if (!hasSemi) {
            m_pctFontFamily = std::make_unique<Gdiplus::FontFamily>(L"Segoe UI");
        }
        m_pctFont = std::make_unique<Gdiplus::Font>(
            m_pctFontFamily.get(),
            13.5f * m_effectiveScale,
            hasSemi ? Gdiplus::FontStyleRegular : Gdiplus::FontStyleBold,
            Gdiplus::UnitPixel);
    }

    void UpdateCanvasSize() {
        m_canvasW = (std::max)(64, static_cast<int>(std::round(332.0f * m_effectiveScale)));
        m_canvasH = (std::max)(32, static_cast<int>(std::round(106.0f * m_effectiveScale)));
        DestroyBuffers();
        CreateBuffers();
        RebuildCachedFont();
        m_lastBufferScale = m_effectiveScale;
    }

    void RefreshDpiAndOrigin(bool forceRebuild) {
        HWND hFg = GetForegroundWindow();
        HMONITOR hMon = hFg
            ? MonitorFromWindow(hFg, MONITOR_DEFAULTTOPRIMARY)
            : MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
        m_monitorDpiScale = GetMonitorDpiScale(hMon);
        m_effectiveScale  = (m_settings.scalePercent / 100.0f) * m_monitorDpiScale;

        if (forceRebuild || !m_hMemDC || std::fabs(m_effectiveScale - m_lastBufferScale) > 0.01f) {
            UpdateCanvasSize();
        }
        m_cachedOrigin = ComputeWindowOrigin(hMon, m_monitorDpiScale);
    }

    void CreateBuffers() {
        HDC hScreen = GetDC(nullptr);
        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = m_canvasW;
        bmi.bmiHeader.biHeight = -m_canvasH;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        m_hMemDC = CreateCompatibleDC(hScreen);
        m_hBitmap = CreateDIBSection(hScreen, &bmi, DIB_RGB_COLORS, &m_pBits, nullptr, 0);
        m_hOldBitmap = SelectObject(m_hMemDC, m_hBitmap);

        m_hBgDC = CreateCompatibleDC(hScreen);
        m_hBgBitmap = CreateDIBSection(hScreen, &bmi, DIB_RGB_COLORS, &m_pBgBits, nullptr, 0);
        m_hOldBgBitmap = SelectObject(m_hBgDC, m_hBgBitmap);

        m_thumbScratch.resize(static_cast<size_t>(m_canvasW) * m_canvasH * 4);
        ReleaseDC(nullptr, hScreen);
    }

    void DestroyBuffers() {
        if (m_hMemDC) {
            if (m_hOldBitmap) SelectObject(m_hMemDC, m_hOldBitmap);
            if (m_hBitmap) DeleteObject(m_hBitmap);
            DeleteDC(m_hMemDC);
            m_hMemDC = nullptr; m_hBitmap = nullptr; m_hOldBitmap = nullptr; m_pBits = nullptr;
        }
        if (m_hBgDC) {
            if (m_hOldBgBitmap) SelectObject(m_hBgDC, m_hOldBgBitmap);
            if (m_hBgBitmap) DeleteObject(m_hBgBitmap);
            DeleteDC(m_hBgDC);
            m_hBgDC = nullptr; m_hBgBitmap = nullptr; m_hOldBgBitmap = nullptr; m_pBgBits = nullptr;
        }
    }

    POINT ComputeWindowOrigin(HMONITOR hMon, float dpiScale) const {
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        GetMonitorInfoW(hMon, &mi);
        RECT wa = mi.rcWork;

        auto sc = [dpiScale](int px) -> int {
            return static_cast<int>(std::round(px * dpiScale));
        };

        HudPosition effectivePos = m_settings.position;
        if (effectivePos == HudPosition::Auto) {
            effectivePos = m_isWin11 ? HudPosition::BottomCenter : HudPosition::TopLeft;
        }

        switch (effectivePos) {
            case HudPosition::BottomCenter:
                return {wa.left + ((wa.right - wa.left) - m_canvasW) / 2, wa.bottom - m_canvasH - sc(4)};
            case HudPosition::TopLeft:
                return {wa.left + sc(14), wa.top + sc(14)};
            case HudPosition::TopCenter:
                return {wa.left + ((wa.right - wa.left) - m_canvasW) / 2, wa.top + sc(12)};
            case HudPosition::BottomRight:
                return {wa.right - m_canvasW - sc(12), wa.bottom - m_canvasH - sc(6)};
            default:
                return {wa.left + sc(14), wa.top + sc(14)};
        }
    }

    // ========================================================================
    // Core Real-Time SDF Optical Liquid Glass Pass
    // ========================================================================
    void RenderLiquidGlassCapsule(
        uint8_t* dst, const uint8_t* bg, int w, int h,
        float cx, float cy, float pillW, float pillH,
        float refractScale, bool useChromatic, bool darkTint, float s) const
    {
        const float halfW = pillW * 0.5f;
        const float halfH = pillH * 0.5f;
        const float radius = halfH;
        const float rimThick = 14.5f * s;
        const float maxRefract = 16.5f * s * refractScale;
        const float dispDelta = useChromatic ? (2.2f * s * refractScale) : 0.0f;

        const float shadowPad = 15.0f * s;
        const int xMin = (std::max)(0, static_cast<int>(cx - halfW - shadowPad));
        const int xMax = (std::min)(w - 1, static_cast<int>(cx + halfW + shadowPad));
        const int yMin = (std::max)(0, static_cast<int>(cy - halfH - shadowPad));
        const int yMax = (std::min)(h - 1, static_cast<int>(cy + halfH + shadowPad + 7.0f * s));

        for (int y = yMin; y <= yMax; ++y) {
            uint8_t* row = dst + (y * w) * 4;
            const float dy = static_cast<float>(y) + 0.5f - cy;

            for (int x = xMin; x <= xMax; ++x) {
                const float dx = static_cast<float>(x) + 0.5f - cx;
                const float sd = SdRoundedBox(dx, dy, halfW, halfH, radius);

                if (sd >= 0.5f) {
                    const float shSd = SdRoundedBox(dx, dy - 4.0f * s, halfW, halfH, radius);
                    if (shSd > 0.0f && shSd < 14.0f * s) {
                        float t = 1.0f - (shSd / (14.0f * s));
                        float shAlpha = t * t * (darkTint ? 0.30f : 0.19f);
                        uint8_t a = ClampByte(shAlpha * 255.0f);
                        uint8_t* p = row + x * 4;
                        p[0] = 0; p[1] = 0; p[2] = 0; p[3] = a;
                    }
                    continue;
                }

                const float cov = ClampF(0.5f - sd, 0.0f, 1.0f);
                const float eps = 0.75f;
                float gx = SdRoundedBox(dx + eps, dy, halfW, halfH, radius) -
                           SdRoundedBox(dx - eps, dy, halfW, halfH, radius);
                float gy = SdRoundedBox(dx, dy + eps, halfW, halfH, radius) -
                           SdRoundedBox(dx, dy - eps, halfW, halfH, radius);
                float gLen = std::sqrt(gx * gx + gy * gy) + 1e-5f;
                float nx = gx / gLen;
                float ny = gy / gLen;

                float depth = -sd;
                float edge = ClampF(1.0f - depth / rimThick, 0.0f, 1.0f);
                float bend = edge * edge * std::sqrt(edge);
                float mag  = 0.048f;

                float fx = static_cast<float>(x) + dx * (-mag) - nx * (bend * maxRefract);
                float fy = static_cast<float>(y) + dy * (-mag) - ny * (bend * maxRefract);

                float rC, gC, bC, tmp1, tmp2;
                if (useChromatic && edge > 0.06f) {
                    float dShift = bend * dispDelta;
                    SampleBGRA(bg, w, h, fx - nx * dShift, fy - ny * dShift, rC, tmp1, tmp2);
                    SampleBGRA(bg, w, h, fx,               fy,               tmp1, gC, tmp2);
                    SampleBGRA(bg, w, h, fx + nx * dShift, fy + ny * dShift, tmp1, tmp2, bC);
                } else {
                    SampleBGRA(bg, w, h, fx, fy, rC, gC, bC);
                }

                // Subtle crystal optical smoothing (keeps refracted detail crisp)
                float br, bgC, bb;
                SampleBGRA(bg, w, h, fx + 1.3f * s, fy + 1.3f * s, br, bgC, bb);
                rC = rC * 0.86f + br  * 0.14f;
                gC = gC * 0.86f + bgC * 0.14f;
                bC = bC * 0.86f + bb  * 0.14f;

                // Clean crystal glass tint (minimal milky wash so backdrop stays vivid)
                if (darkTint) {
                    rC = rC * 0.85f + 7.0f;
                    gC = gC * 0.85f + 9.0f;
                    bC = bC * 0.86f + 13.0f;
                } else {
                    rC = rC * 0.93f + 9.0f;
                    gC = gC * 0.93f + 10.0f;
                    bC = bC * 0.94f + 13.0f;
                }

                // Sharp iOS 26 specular catchlights + subtle TIR dark glass depth rim
                float dotTL = (std::max)(0.0f, nx * (-0.64f) + ny * (-0.77f));
                float dotBR = (std::max)(0.0f, nx * ( 0.64f) + ny * ( 0.77f));
                float rimBand = ClampF(1.0f - depth / (1.65f * s), 0.0f, 1.0f);
                float fresnel = (edge * edge * edge) * 0.055f;
                float dotTL2  = dotTL * dotTL;
                float specTL  = (dotTL2 * dotTL2) * rimBand * 0.50f;
                float specBR  = (dotBR * dotBR * dotBR) * rimBand * 0.18f;

                // Subtle inner Total Internal Reflection (TIR) glass thickness shadow
                float tirBand = ClampF(1.0f - std::fabs(depth - 2.6f * s) / (2.2f * s), 0.0f, 1.0f);
                float darkRim = ClampF(1.0f - depth / (1.5f * s), 0.0f, 1.0f) *
                                (std::max)(0.0f, ny * 0.85f) * 0.16f +
                                tirBand * (darkTint ? 0.08f : 0.06f);

                float gloss = (specTL + specBR + fresnel) * 255.0f;
                float shade = darkRim * 115.0f;
                rC = ClampF(rC + gloss - shade, 0.0f, 255.0f);
                gC = ClampF(gC + gloss - shade, 0.0f, 255.0f);
                bC = ClampF(bC + gloss - shade * 0.92f, 0.0f, 255.0f);

                uint8_t* p = row + x * 4;
                p[0] = ClampByte(bC * cov);
                p[1] = ClampByte(gC * cov);
                p[2] = ClampByte(rC * cov);
                p[3] = ClampByte(cov * 255.0f);
            }
        }
    }

    // ========================================================================
    // Floating Interactive Liquid Glass Slider Lens (Inflates on Drag!)
    // ========================================================================
    void RenderSliderGlassLens(
        uint8_t* dst, const uint8_t* compositeSnap, int w, int h,
        float cx, float cy, float lensW, float lensH, float dragAmount, float s) const
    {
        const float halfW = lensW * 0.5f;
        const float halfH = lensH * 0.5f;
        const float radius = halfH;
        const float rimThick = (6.4f + dragAmount * 2.6f) * s;
        const float maxRefract = (8.5f + dragAmount * 4.5f) * s;

        const int xMin = (std::max)(0, static_cast<int>(cx - halfW - 6.0f * s));
        const int xMax = (std::min)(w - 1, static_cast<int>(cx + halfW + 6.0f * s));
        const int yMin = (std::max)(0, static_cast<int>(cy - halfH - 4.0f * s));
        const int yMax = (std::min)(h - 1, static_cast<int>(cy + halfH + 8.0f * s));

        for (int y = yMin; y <= yMax; ++y) {
            uint8_t* row = dst + (y * w) * 4;
            const float dy = static_cast<float>(y) + 0.5f - cy;

            for (int x = xMin; x <= xMax; ++x) {
                const float dx = static_cast<float>(x) + 0.5f - cx;
                const float sd = SdRoundedBox(dx, dy, halfW, halfH, radius);

                if (sd >= 0.5f) {
                    const float shSd = SdRoundedBox(dx, dy - (2.0f + dragAmount * 1.4f) * s, halfW, halfH, radius);
                    if (shSd > 0.0f && shSd < 6.0f * s) {
                        float t = 1.0f - shSd / (6.0f * s);
                        float dim = 1.0f - (t * t * (0.22f + dragAmount * 0.12f));
                        uint8_t* p = row + x * 4;
                        p[0] = ClampByte(p[0] * dim);
                        p[1] = ClampByte(p[1] * dim);
                        p[2] = ClampByte(p[2] * dim);
                    }
                    continue;
                }

                const float cov = ClampF(0.5f - sd, 0.0f, 1.0f);
                const float eps = 0.6f;
                float gx = SdRoundedBox(dx + eps, dy, halfW, halfH, radius) -
                           SdRoundedBox(dx - eps, dy, halfW, halfH, radius);
                float gy = SdRoundedBox(dx, dy + eps, halfW, halfH, radius) -
                           SdRoundedBox(dx, dy - eps, halfW, halfH, radius);
                float gLen = std::sqrt(gx * gx + gy * gy) + 1e-5f;
                float nx = gx / gLen;
                float ny = gy / gLen;

                float depth = -sd;
                float edge = ClampF(1.0f - depth / rimThick, 0.0f, 1.0f);
                float bend = edge * edge * std::sqrt(edge);

                float mag = 0.16f + dragAmount * 0.10f;
                float fx = static_cast<float>(x) - nx * (bend * maxRefract) - dx * mag;
                float fy = static_cast<float>(y) - ny * (bend * maxRefract) - dy * mag;

                float rC, gC, bC, t1, t2;
                float dShift = bend * (1.25f + dragAmount * 0.85f) * s;
                SampleBGRA(compositeSnap, w, h, fx - nx * dShift, fy - ny * dShift, rC, t1, t2);
                SampleBGRA(compositeSnap, w, h, fx,               fy,               t1, gC, t2);
                SampleBGRA(compositeSnap, w, h, fx + nx * dShift, fy + ny * dShift, t1, t2, bC);

                float rimBand = ClampF(1.0f - depth / (1.5f * s), 0.0f, 1.0f);
                float dotTL = (std::max)(0.0f, nx * (-0.55f) + ny * (-0.83f));
                float dotBR = (std::max)(0.0f, nx * ( 0.55f) + ny * ( 0.83f));
                float tirLens = ClampF(1.0f - std::fabs(depth - 1.8f * s) / (1.5f * s), 0.0f, 1.0f) * 14.0f;
                float gloss = ((dotTL * dotTL * dotTL) * rimBand * (0.58f + dragAmount * 0.12f) +
                               (dotBR * dotBR) * rimBand * 0.22f +
                               (edge * edge * edge) * (0.07f + dragAmount * 0.05f)) * 255.0f;

                rC = ClampF(rC * 0.98f + 5.0f + gloss - tirLens, 0.0f, 255.0f);
                gC = ClampF(gC * 0.98f + 6.0f + gloss - tirLens, 0.0f, 255.0f);
                bC = ClampF(bC * 0.98f + 8.0f + gloss - tirLens * 0.9f, 0.0f, 255.0f);

                uint8_t* p = row + x * 4;
                p[0] = ClampByte(p[0] * (1.0f - cov) + bC * cov);
                p[1] = ClampByte(p[1] * (1.0f - cov) + gC * cov);
                p[2] = ClampByte(p[2] * (1.0f - cov) + rC * cov);
                p[3] = (std::max)(p[3], ClampByte(cov * 255.0f));
            }
        }
    }

    Gdiplus::Color ComputeBarColor(float lvl) const {
        if (m_mode == HudMode::Brightness) {
            return LerpColor(Gdiplus::Color(255, 255, 178, 36), Gdiplus::Color(255, 255, 224, 96), lvl);
        }
        if (m_muted) {
            return Gdiplus::Color(255, 255, 69, 84);
        }
        if (lvl > 0.80f) {
            float t = ClampF((lvl - 0.80f) / 0.20f, 0.0f, 1.0f);
            return LerpColor(Gdiplus::Color(255, 16, 148, 255), Gdiplus::Color(255, 255, 196, 20), t);
        }
        return Gdiplus::Color(255, 10, 132, 255);
    }

    void DrawVolumeIcon(Gdiplus::Graphics& g, float cx, float cy, float s,
                        float lvl, const Gdiplus::Color& fg, const Gdiplus::Color& accent) {
        float k = s * 0.84f;
        float pop = 1.0f + ClampF(m_iconPop.value * 0.065f, -0.08f, 0.15f);
        float shakeX = m_muteShake.value * 1.15f * k;

        Gdiplus::GraphicsState st = g.Save();
        g.TranslateTransform(cx + shakeX, cy);
        g.ScaleTransform(pop, pop);

        Gdiplus::PointF cone[6] = {
            {-9.0f * k, -3.4f * k}, {-4.8f * k, -3.4f * k}, {0.5f * k, -7.8f * k},
            { 0.5f * k,  7.8f * k}, {-4.8f * k,  3.4f * k}, {-9.0f * k,  3.4f * k}
        };
        Gdiplus::SolidBrush coneBrush(m_muted ? accent : fg);
        g.FillPolygon(&coneBrush, cone, 6);

        if (!m_muted) {
            const float thresholds[3] = {0.01f, 0.34f, 0.67f};
            const float radii[3]      = {4.6f * k, 7.9f * k, 11.2f * k};
            for (int i = 0; i < 3; ++i) {
                float waveVis = ClampF((lvl - thresholds[i]) / 0.22f, 0.0f, 1.0f);
                if (waveVis > 0.01f) {
                    Gdiplus::Color wc(static_cast<BYTE>(waveVis * 245.0f), fg.GetR(), fg.GetG(), fg.GetB());
                    Gdiplus::Pen pen(wc, 1.9f * k);
                    pen.SetStartCap(Gdiplus::LineCapRound);
                    pen.SetEndCap(Gdiplus::LineCapRound);
                    float r = radii[i] * (0.88f + 0.12f * waveVis);
                    g.DrawArc(&pen, -r + 0.5f * k, -r, r * 2.0f, r * 2.0f, -44.0f, 88.0f);
                }
            }
        } else {
            Gdiplus::Pen slashPen(accent, 2.2f * k);
            slashPen.SetStartCap(Gdiplus::LineCapRound);
            slashPen.SetEndCap(Gdiplus::LineCapRound);
            g.DrawLine(&slashPen, 3.6f * k, -4.0f * k, 10.2f * k,  4.0f * k);
            g.DrawLine(&slashPen, 10.2f * k, -4.0f * k, 3.6f * k,  4.0f * k);
        }
        g.Restore(st);
    }

    void DrawBrightnessIcon(Gdiplus::Graphics& g, float cx, float cy, float s,
                            float lvl, const Gdiplus::Color& fg) {
        float k = s * 0.84f;
        float pop = 1.0f + ClampF(m_iconPop.value * 0.065f, -0.08f, 0.15f);
        Gdiplus::GraphicsState st = g.Save();
        g.TranslateTransform(cx, cy);
        g.ScaleTransform(pop, pop);
        g.RotateTransform(m_sunAngle.value);

        float coreR = (3.9f + lvl * 1.3f) * k;
        Gdiplus::SolidBrush coreBrush(fg);
        g.FillEllipse(&coreBrush, -coreR, -coreR, coreR * 2.0f, coreR * 2.0f);

        Gdiplus::Pen rayPen(fg, 1.9f * k);
        rayPen.SetStartCap(Gdiplus::LineCapRound);
        rayPen.SetEndCap(Gdiplus::LineCapRound);
        float innerR = coreR + 2.3f * k;
        float outerR = innerR + (2.0f + lvl * 2.1f) * k;

        for (int i = 0; i < 8; ++i) {
            float rad = i * (kPi / 4.0f);
            g.DrawLine(&rayPen, std::cos(rad) * innerR, std::sin(rad) * innerR,
                       std::cos(rad) * outerR, std::sin(rad) * outerR);
        }
        g.Restore(st);
    }

    void RenderFrame() {
        if (!m_hMemDC || !m_pBits || !m_pBgBits) return;

        if (m_excludeCaptureOk && m_visible) {
            ULONGLONG nowMs = GetTickCount64();
            if (m_lastBackdropCaptureMs == 0 || (nowMs - m_lastBackdropCaptureMs) >= 32) {
                CaptureBackdrop(m_cachedOrigin);
                m_lastBackdropCaptureMs = nowMs;
            }
        }

        std::memset(m_pBits, 0, static_cast<size_t>(m_canvasW) * m_canvasH * 4);

        const float s        = m_effectiveScale;
        const float morph    = ClampF(m_morph.value, 0.0f, 1.25f);
        const float alpha    = ClampF(m_opacity.value, 0.0f, 1.0f);
        const float lvl      = ClampF(m_level.value, 0.0f, 1.0f);
        const float over     = ClampF(m_overscroll.value, -1.2f, 1.2f);
        const float dragHold = ClampF(m_dragHold.value, 0.0f, 1.2f);

        float morphClamped = ClampF(morph, 0.0f, 1.12f);
        float jelly = ClampF(m_morph.velocity * 0.013f, -0.07f, 0.09f);
        float baseH = (38.0f + 10.0f * ClampF(morph, 0.0f, 1.05f)) * s;
        float baseW = baseH + (202.0f * morphClamped) * s;

        float pillW = baseW + std::fabs(over) * 12.0f * s + jelly * 14.0f * s;
        float pillH = (std::max)(32.0f * s, baseH - std::fabs(over) * 2.5f * s - jelly * 6.0f * s);

        float cx = m_canvasW * 0.5f + over * 8.0f * s;
        float cy = m_canvasH * 0.5f + (1.0f - ClampF(morph, 0.0f, 1.0f)) * 8.0f * s;

        m_lastCx = cx; m_lastCy = cy; m_lastPillW = pillW; m_lastPillH = pillH;

        bool darkTint = (m_settings.theme == HudTheme::Dark) ||
                        (m_settings.theme == HudTheme::Auto && m_backdropLuma < 0.52f);

        // PASS 1: Optical Liquid Glass Capsule
        RenderLiquidGlassCapsule(
            static_cast<uint8_t*>(m_pBits),
            static_cast<const uint8_t*>(m_pBgBits),
            m_canvasW, m_canvasH,
            cx, cy, pillW, pillH,
            m_settings.refractionStrength / 100.0f,
            m_settings.chromaticAberration,
            darkTint, s);

        // PASS 2: Crisp Vector Icon, Track, Colored Fill & Percentage
        float px = cx - pillW * 0.5f;
        float py = cy - pillH * 0.5f;
        float contentAlpha = ClampF((morph - 0.30f) / 0.55f, 0.0f, 1.0f);

        Gdiplus::Color fgColor = darkTint
            ? Gdiplus::Color(245, 250, 252, 255)
            : Gdiplus::Color(240, 18, 20, 26);
        Gdiplus::Color barColor = ComputeBarColor(lvl);

        float trackX     = px + 44.0f * s;
        float trackRight = px + pillW - 56.0f * s;
        float trackW     = (std::max)(20.0f * s, trackRight - trackX);
        float trackH     = (6.0f + ClampF(std::fabs(over), 0.0f, 1.0f) * 1.2f + dragHold * 0.8f) * s;
        float trackY     = cy - trackH * 0.5f;
        float fillW      = trackW * lvl;

        m_lastTrackX = trackX;
        m_lastTrackW = trackW;

        {
            Gdiplus::Bitmap bmp(m_canvasW, m_canvasH, m_canvasW * 4,
                                PixelFormat32bppPARGB, static_cast<BYTE*>(m_pBits));
            Gdiplus::Graphics g(&bmp);
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
            g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);

            float iconX = px + 24.0f * s;
            if (m_mode == HudMode::Volume) {
                DrawVolumeIcon(g, iconX, cy, s, lvl, fgColor, barColor);
            } else {
                DrawBrightnessIcon(g, iconX, cy, s, lvl, fgColor);
            }

            if (contentAlpha > 0.02f) {
                Gdiplus::GraphicsPath trackPath;
                AddRoundedRectPath(trackPath, trackX, trackY, trackW, trackH, trackH * 0.5f);
                Gdiplus::SolidBrush trackBg(Gdiplus::Color(
                    static_cast<BYTE>(contentAlpha * (darkTint ? 64 : 42)),
                    darkTint ? 255 : 0, darkTint ? 255 : 0, darkTint ? 255 : 0));
                g.FillPath(&trackBg, &trackPath);

                if (fillW > 1.5f * s) {
                    Gdiplus::GraphicsPath fillPath;
                    AddRoundedRectPath(fillPath, trackX, trackY, (std::max)(trackH, fillW), trackH, trackH * 0.5f);
                    Gdiplus::SolidBrush fillBrush(Gdiplus::Color(
                        static_cast<BYTE>(contentAlpha * 245),
                        barColor.GetR(), barColor.GetG(), barColor.GetB()));
                    g.FillPath(&fillBrush, &fillPath);
                }

                int pct = (std::max)(0, (std::min)(100, static_cast<int>(lvl * 100.0f + 0.5f)));
                std::wstring pctStr = m_muted ? L"0%" : (std::to_wstring(pct) + L"%");

                if (m_pctFont) {
                    Gdiplus::StringFormat sf(Gdiplus::StringFormat::GenericTypographic());
                    sf.SetAlignment(Gdiplus::StringAlignmentFar);
                    sf.SetLineAlignment(Gdiplus::StringAlignmentCenter);
                    sf.SetFormatFlags(sf.GetFormatFlags() | Gdiplus::StringFormatFlagsNoWrap | Gdiplus::StringFormatFlagsNoClip);
                    sf.SetTrimming(Gdiplus::StringTrimmingNone);

                    Gdiplus::RectF pctRect(trackRight + 3.0f * s, py - 0.5f * s, 43.0f * s, pillH);
                    if (darkTint) {
                        Gdiplus::SolidBrush shadowBrush(Gdiplus::Color(
                            static_cast<BYTE>(contentAlpha * 55), 0, 0, 0));
                        Gdiplus::RectF shadowRect(pctRect.X, pctRect.Y + 0.8f * s, pctRect.Width, pctRect.Height);
                        g.DrawString(pctStr.c_str(), -1, m_pctFont.get(), shadowRect, &sf, &shadowBrush);
                    }
                    Gdiplus::SolidBrush pctBrush(Gdiplus::Color(
                        static_cast<BYTE>(contentAlpha * 248),
                        fgColor.GetR(), fgColor.GetG(), fgColor.GetB()));
                    g.DrawString(pctStr.c_str(), -1, m_pctFont.get(), pctRect, &sf, &pctBrush);
                }
            }
            g.Flush(Gdiplus::FlushIntentionSync);
        }

        // PASS 3: Floating Interactive Liquid Glass Slider Lens (inflates & refracts while dragging!)
        if (contentAlpha > 0.35f) {
            std::memcpy(m_thumbScratch.data(), m_pBits, m_thumbScratch.size());
            float pulse      = ClampF(m_thumbExpand.value * 0.12f, 0.0f, 0.30f);
            float dragGlow   = ClampF(dragHold, 0.0f, 1.0f);
            float velStretch = ClampF(std::fabs(m_level.velocity) * 0.9f, 0.0f, 4.5f);
            float lensW      = (20.0f + pulse * 7.0f + dragGlow * 8.0f + velStretch) * s;
            float lensH      = (14.5f + pulse * 3.5f + dragGlow * 5.0f) * s;
            float thumbX     = ClampF(trackX + fillW, trackX + lensW * 0.35f, trackX + trackW - lensW * 0.35f);

            RenderSliderGlassLens(
                static_cast<uint8_t*>(m_pBits),
                m_thumbScratch.data(),
                m_canvasW, m_canvasH,
                thumbX, cy, lensW, lensH, dragGlow, s);
        }

        // PASS 4: Present via UpdateLayeredWindow
        POINT ptSrc = {0, 0};
        SIZE szWnd  = {m_canvasW, m_canvasH};
        BLENDFUNCTION bf{};
        bf.BlendOp = AC_SRC_OVER;
        bf.SourceConstantAlpha = static_cast<BYTE>(alpha * 255.0f);
        bf.AlphaFormat = AC_SRC_ALPHA;

        UpdateLayeredWindow(m_hWnd, nullptr, &m_cachedOrigin, &szWnd, m_hMemDC, &ptSrc, 0, &bf, ULW_ALPHA);
    }

    HWND m_hWnd = nullptr;
    ModSettings m_settings{};
    bool m_isWin11 = false;
    bool m_excludeCaptureOk = false;
    float m_backdropLuma = 0.3f;
    float m_monitorDpiScale = 1.0f;
    float m_effectiveScale = 1.0f;
    float m_lastBufferScale = 0.0f;
    POINT m_cachedOrigin{0, 0};
    std::unique_ptr<Gdiplus::FontFamily> m_pctFontFamily;
    std::unique_ptr<Gdiplus::Font> m_pctFont;

    // Interactive state & cached geometry
    bool m_hovering = false;
    bool m_isDragging = false;
    float m_lastCx = 166.0f;
    float m_lastCy = 53.0f;
    float m_lastPillW = 250.0f;
    float m_lastPillH = 48.0f;
    float m_lastTrackX = 85.0f;
    float m_lastTrackW = 150.0f;
    int m_wheelAccum = 0;

    // Buffers
    int m_canvasW = 332;
    int m_canvasH = 106;
    HDC m_hMemDC = nullptr;
    HBITMAP m_hBitmap = nullptr;
    HGDIOBJ m_hOldBitmap = nullptr;
    void* m_pBits = nullptr;

    HDC m_hBgDC = nullptr;
    HBITMAP m_hBgBitmap = nullptr;
    HGDIOBJ m_hOldBgBitmap = nullptr;
    void* m_pBgBits = nullptr;
    std::vector<uint8_t> m_thumbScratch;

    // Audio & Brightness
    IMMDeviceEnumerator* m_pEnumerator = nullptr;
    IAudioEndpointVolume* m_pEndpointVol = nullptr;
    AudioVolumeCallback* m_pVolCallback = nullptr;
    AudioDeviceNotifier* m_pDeviceNotifier = nullptr;
    BrightnessController m_brightness;
    int m_lastBrightness = 50;
    bool m_hasBrightnessBaseline = false;

    // Animation state
    HudMode m_mode = HudMode::Volume;
    bool m_visible = false;
    bool m_animating = false;
    bool m_muted = false;
    float m_lastVol = 0.5f;
    ULONGLONG m_lastActivityMs = 0;
    ULONGLONG m_lastRenderMs = 0;
    ULONGLONG m_lastBackdropCaptureMs = 0;
    bool m_highResTimerActive = false;
    LARGE_INTEGER m_qpcFreq{};
    LARGE_INTEGER m_lastFrameTime{};

    Spring m_morph{};
    Spring m_opacity{};
    Spring m_level{};
    Spring m_overscroll{};
    Spring m_dragHold{};
    Spring m_thumbExpand{};
    Spring m_iconPop{};
    Spring m_muteShake{};
    Spring m_sunAngle{};
};

// ============================================================================
// Window Procedure & Dedicated Thread
// ============================================================================

LRESULT CALLBACK HudWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* ctrl = reinterpret_cast<LiquidGlassHudController*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_NCHITTEST:
            if (ctrl) return ctrl->OnNcHitTest(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            return HTTRANSPARENT;

        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT) {
                SetCursor(LoadCursorW(nullptr, IDC_ARROW));
                return TRUE;
            }
            break;

        case WM_MOUSEMOVE:
            if (ctrl) ctrl->OnMouseMove(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            return 0;

        case WM_MOUSELEAVE:
            if (ctrl) ctrl->OnMouseLeave();
            return 0;

        case WM_LBUTTONDOWN:
            if (ctrl) ctrl->OnLButtonDown(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            return 0;

        case WM_LBUTTONUP:
            if (ctrl) ctrl->OnLButtonUp();
            return 0;

        case WM_CAPTURECHANGED:
            if (ctrl) ctrl->OnCaptureChanged();
            return 0;

        case WM_MOUSEWHEEL:
            if (ctrl) ctrl->OnMouseWheel(GET_WHEEL_DELTA_WPARAM(wParam));
            return 0;

        case WM_APP_VOLUME_CHANGED:
            if (ctrl) ctrl->OnVolumeChanged(static_cast<int>(wParam), lParam != 0);
            return 0;

        case WM_APP_AUDIO_REBIND:
            if (ctrl) ctrl->OnAudioRebind();
            return 0;

        case WM_APP_RELOAD_SETTINGS:
            if (ctrl) ctrl->ReloadSettings();
            return 0;

        case WM_APP_SHUTDOWN:
            DestroyWindow(hWnd);
            return 0;

        case WM_TIMER:
            if (ctrl) {
                if (wParam == TIMER_ANIMATION)            ctrl->OnAnimationTick();
                else if (wParam == TIMER_BRIGHTNESS_POLL) ctrl->OnBrightnessPoll();
            }
            return 0;

        case WM_DESTROY:
            KillTimer(hWnd, TIMER_ANIMATION);
            KillTimer(hWnd, TIMER_BRIGHTNESS_POLL);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

DWORD WINAPI HudThreadProc(LPVOID) {
    ScopeExitEvent readyGuard{g_hReadyEvent};
    HRESULT coHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    Gdiplus::GdiplusStartupInput gdipInput{};
    ULONG_PTR gdipToken = 0;
    if (Gdiplus::GdiplusStartup(&gdipToken, &gdipInput, nullptr) != Gdiplus::Ok) {
        if (SUCCEEDED(coHr)) CoUninitialize();
        return 0;
    }

    HMODULE hMod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&HudWndProc), &hMod);

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = HudWndProc;
    wc.hInstance = hMod;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kHudClassName;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"RegisterClassExW failed: %lu", GetLastError());
        Gdiplus::GdiplusShutdown(gdipToken);
        if (SUCCEEDED(coHr)) CoUninitialize();
        return 0;
    }

    HWND hWnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED,
        kHudClassName, L"", WS_POPUP,
        0, 0, 332, 106, nullptr, nullptr, hMod, nullptr);

    if (hWnd) {
        LiquidGlassHudController controller(hWnd);
        SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(&controller));
        g_hHudWnd.store(hWnd);
        if (g_hReadyEvent) SetEvent(g_hReadyEvent);

        MSG msg{};
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        SetWindowLongPtrW(hWnd, GWLP_USERDATA, 0);
        g_hHudWnd.store(nullptr);
    }

    UnregisterClassW(kHudClassName, hMod);
    Gdiplus::GdiplusShutdown(gdipToken);
    if (SUCCEEDED(coHr)) CoUninitialize();
    return 0;
}

} // namespace

// ============================================================================
// Windhawk Entry Points
// ============================================================================

BOOL Wh_ModInit() {
    // Only run inside the primary desktop shell explorer.exe process
    const wchar_t* cmdLine = GetCommandLineW();
    if (ContainsCaseInsensitive(cmdLine, L"/factory") ||
        ContainsCaseInsensitive(cmdLine, L"-Embedding")) {
        return FALSE;
    }
    if (HWND hTray = FindWindowW(L"Shell_TrayWnd", nullptr)) {
        DWORD trayPid = 0;
        GetWindowThreadProcessId(hTray, &trayPid);
        if (trayPid != 0 && trayPid != GetCurrentProcessId()) {
            return FALSE;
        }
    }

    Wh_Log(L"Initializing Dynamic Liquid Glass HUD v%s", WH_MOD_VERSION);
    g_shuttingDown.store(false);
    g_confirmedWin11Osd.store(nullptr);

    if (!WindhawkUtils::SetFunctionHook(ShowWindow, ShowWindow_Hook, &ShowWindow_Original)) {
        Wh_Log(L"Failed to hook ShowWindow");
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook, &SetWindowPos_Original)) {
        Wh_Log(L"Failed to hook SetWindowPos");
        return FALSE;
    }

    g_hReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_hReadyEvent) {
        Wh_Log(L"Failed to create ready event");
        return FALSE;
    }

    g_hHudThread = CreateThread(nullptr, 0, HudThreadProc, nullptr, 0, nullptr);
    if (!g_hHudThread) {
        Wh_Log(L"Failed to create HUD thread");
        CloseHandle(g_hReadyEvent);
        g_hReadyEvent = nullptr;
        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Uninitializing Dynamic Liquid Glass HUD v%s", WH_MOD_VERSION);
    g_shuttingDown.store(true);

    if (g_hReadyEvent) {
        WaitForSingleObject(g_hReadyEvent, INFINITE);
    }

    if (HWND hWnd = g_hHudWnd.load()) {
        PostMessageW(hWnd, WM_APP_SHUTDOWN, 0, 0);
    }

    if (g_hHudThread) {
        WaitForSingleObject(g_hHudThread, INFINITE);
        CloseHandle(g_hHudThread);
        g_hHudThread = nullptr;
    }

    if (g_hReadyEvent) {
        CloseHandle(g_hReadyEvent);
        g_hReadyEvent = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    HWND hWnd = g_hHudWnd.load();
    if (hWnd) {
        PostMessageW(hWnd, WM_APP_RELOAD_SETTINGS, 0, 0);
    }
}

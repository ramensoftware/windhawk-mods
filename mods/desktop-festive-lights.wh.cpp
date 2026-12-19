// ==WindhawkMod==
// @id              desktop-festive-lights
// @name            Desktop Festive Lights
// @description     Animated festive lights around all monitors, sitting behind desktop icons or on top of all windows.
// @version         1.0.1
// @author          mwalker212
// @github          https://github.com/mwalker212
// @include         windhawk.exe
// @compilerOptions -ld2d1 -ld3d11 -ldcomp -ldwmapi -luser32 -lshell32 -lwtsapi32 -lshcore
// ==/WindhawkMod==
// ==WindhawkModReadme==
/*
# Desktop Festive Lights
Simple desktop fairy lights with options for pattern, opacity, spacing, animation speed, reflection and intensity.
You can also choose to show at the desktop level, behind icons and open windows, or always-on-top, 
which will show on top of open windows but won't interfere with any mouse actions.

![Screenshot](https://raw.githubusercontent.com/mwalker212/windhawk-assets/refs/heads/main/christmas-lights.gif)

Tested on Windows 11 26H2 build 26300.10075.

## Credits
Desktop wallpaper layer discovery and DirectComposition multi-monitor overlay architecture inspired by [Desktop Weather](https://github.com/mikybuilds/desktop-snowfall) by [mikybuilds](https://github.com/mikybuilds).
*/
// ==/WindhawkModReadme==
// ==WindhawkModSettings==
/*
- displayLayer: desktop
  $name: Display Layer
  $description: Choose whether the lights sit strictly behind desktop icons or float above all open windows.
  $options:
  - desktop: Behind Desktop Icons (Wallpaper Layer)
  - topmost: Always on Top of All Windows
- opacity: 90
  $name: Overall Opacity (%)
  $description: Master opacity of the bulbs and wires (10 to 100).
- pattern: twinkle
  $name: Twinkle Pattern
  $description: Animation style for the lights.
  $options:
  - steady: Steady Glow
  - twinkle: Gentle Random Twinkle
  - wave: Traveling Color Wave
  - alternate: Alternating Even/Odd
  - sparkle: Fast Festive Sparkle
- frequency: 50
  $name: Animation Speed / Frequency (%)
  $description: Controls how fast the twinkle or wave animation runs (1 to 100).
- bulbSpacing: 80
  $name: Bulb Spacing (px)
  $description: Distance in pixels between each light bulb along monitor edges (24 to 150).
- showShadowReflection: true
  $name: Wallpaper Shadow & Reflection
  $description: Casts a subtle wire shadow and soft colored glow onto the background.
- reflectionIntensity: 80
  $name: Reflection Intensity (%)
  $description: Subtlety of the colored light reflection (5 to 100).
- avoidTaskbar: true
  $name: Avoid Taskbar
  $description: Keep the light string inside the desktop work area so no edge is hidden behind or drawn over the taskbar.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <d2d1_1.h>
#include <d2d1_1helper.h>
#include <d3d11.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <dxgi1_3.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <wtsapi32.h>
#include <wrl/client.h>

#include <windhawk_utils.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <random>
#include <vector>

using Microsoft::WRL::ComPtr;

struct {
    std::atomic<bool> alwaysOnTop{false};
    std::atomic<int> opacity{90};
    std::atomic<int> pattern{1};
    std::atomic<int> frequency{50};
    std::atomic<int> bulbSpacing{80};
    std::atomic<bool> showShadowReflection{true};
    std::atomic<int> reflectionIntensity{80};
    std::atomic<int> settingsVersion{0};
    std::atomic<bool> avoidTaskbar{true};
} g_settings;

static HANDLE g_stopEvent = nullptr;
static HANDLE g_mainThread = nullptr;
static std::atomic<bool> g_locked{false};
static std::atomic<bool> g_displayOff{false};

constexpr wchar_t kOverlayClass[] = L"WH_FestiveLightsDCompOverlay";
constexpr wchar_t kListenerClass[] = L"WH_FestiveLightsListener";

constexpr GUID kGuidConsoleDisplayState = {
    0x6fe69556, 0x704a, 0x47a0, {0x8f, 0x24, 0xc2, 0x8d, 0x93, 0x6f, 0xda, 0x47}
};

struct ColorRGB {
    float r, g, b;
};

static const ColorRGB kBulbPalette[] = {
    {1.00f, 0.16f, 0.16f}, // Ruby Red
    {0.13f, 0.88f, 0.33f}, // Emerald Green
    {1.00f, 0.76f, 0.10f}, // Warm Gold
    {0.18f, 0.61f, 1.00f}, // Sapphire Blue
    {1.00f, 0.43f, 0.08f}, // Warm Amber/Orange
    {0.84f, 0.27f, 1.00f}  // Magenta/Violet
};
static const int kPaletteCount = sizeof(kBulbPalette) / sizeof(kBulbPalette[0]);

void LoadSettings() {
    auto layerStr = WindhawkUtils::StringSetting::make(L"displayLayer");
    g_settings.alwaysOnTop = (wcscmp(layerStr.get(), L"topmost") == 0);

    g_settings.opacity = std::clamp(Wh_GetIntSetting(L"opacity"), 10, 100);
    g_settings.frequency = std::clamp(Wh_GetIntSetting(L"frequency"), 1, 100);
    g_settings.bulbSpacing = std::clamp(Wh_GetIntSetting(L"bulbSpacing"), 24, 150);
    g_settings.showShadowReflection = (Wh_GetIntSetting(L"showShadowReflection") != 0);
    g_settings.reflectionIntensity = std::clamp(Wh_GetIntSetting(L"reflectionIntensity"), 5, 100);
    g_settings.avoidTaskbar = (Wh_GetIntSetting(L"avoidTaskbar") != 0);

    auto patternStr = WindhawkUtils::StringSetting::make(L"pattern");
    if (wcscmp(patternStr.get(), L"steady") == 0) g_settings.pattern = 0;
    else if (wcscmp(patternStr.get(), L"wave") == 0) g_settings.pattern = 2;
    else if (wcscmp(patternStr.get(), L"alternate") == 0) g_settings.pattern = 3;
    else if (wcscmp(patternStr.get(), L"sparkle") == 0) g_settings.pattern = 4;
    else g_settings.pattern = 1;

    g_settings.settingsVersion++;
}

struct DesktopLayer {
    HWND parent;
    HWND icons;
};

static bool FindDesktopLayer(DesktopLayer* layer) {
    HWND progman = FindWindowW(L"Progman", nullptr);
    if (!progman) {
        Wh_Log(L"FindDesktopLayer: Progman window not found");
        return false;
    }

    SendMessageTimeoutW(progman, 0x052C, 0xD, 0x1, SMTO_ABORTIFHUNG, 1000, nullptr);
    SendMessageTimeoutW(progman, 0x052C, 0, 0, SMTO_ABORTIFHUNG, 1000, nullptr);

    HWND icons = FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr);
    if (icons && FindWindowExW(progman, nullptr, L"WorkerW", nullptr)) {
        *layer = { progman, icons };
        return true;
    }

    HWND wallpaper = nullptr;
    EnumWindows(
        [](HWND hwnd, LPARAM lParam) WINAPI -> BOOL {
            if (!FindWindowExW(hwnd, nullptr, L"SHELLDLL_DefView", nullptr)) {
                return TRUE;
            }
            *reinterpret_cast<HWND*>(lParam) = FindWindowExW(nullptr, hwnd, L"WorkerW", nullptr);
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&wallpaper)
    );

    if (!wallpaper) {
        Wh_Log(L"FindDesktopLayer: WorkerW wallpaper layer not found; falling back to popup window");
        return false;
    }
    *layer = { wallpaper, nullptr };
    return true;
}

struct Bulb {
    float x;
    float y;
    float angleDeg;
    float cosA;
    float sinA;
    int colorIndex;
    float phase;
    float speedMult;
};

class MonitorLightsOverlay {
public:
    MonitorLightsOverlay(HMONITOR monitor, const RECT& area, const RECT& work, HANDLE stopEvent)
        : m_monitor(monitor), m_area(area), m_work(work), m_stop(stopEvent) {}
    ~MonitorLightsOverlay() {
        ReleaseDeviceResources();
        if (m_hwnd && IsWindow(m_hwnd)) {
            RemovePropW(m_hwnd, L"NonRudeHWND");
            DestroyWindow(m_hwnd);
        }
    }

    bool Create();
    int Run();

private:
    bool CreateDeviceResources();
    void ReleaseDeviceResources();
    bool BuildSprites();
    void RebuildBulbs();
    void Restack();
    void UpdateRefreshRate();
    UINT SyncIntervalFor30Fps() const;
    bool IsMonitorOccluded() const;
    float ComputeBrightness(const Bulb& b, int index, double timeSec) const;
    bool Render(double timeSec, UINT syncInterval);

    HMONITOR m_monitor;
    RECT m_area;
    RECT m_work;
    HANDLE m_stop;
    int m_width = 0;
    int m_height = 0;
    float m_scale = 1.0f;
    double m_refreshRate = 60.0;

    HWND m_hwnd = nullptr;
    bool m_topmost = false;
    bool m_behind = false;
    bool m_visible = true;
    DesktopLayer m_layer = {};

    int m_lastSpacing = -1;
    bool m_lastAvoidTaskbar = true;
    int m_renderedVersion = -1;
    std::vector<Bulb> m_bulbs;
    ComPtr<ID2D1PathGeometry> m_wireGeometry;

    ComPtr<ID3D11Device> m_d3dDevice;
    ComPtr<ID2D1Factory1> m_d2dFactory;
    ComPtr<ID2D1Device> m_d2dDevice;
    ComPtr<ID2D1DeviceContext> m_ctx;
    ComPtr<IDXGISwapChain1> m_swapChain;
    HANDLE m_frameWait = nullptr;
    ComPtr<IDCompositionDevice> m_dcompDevice;
    ComPtr<IDCompositionTarget> m_dcompTarget;
    ComPtr<IDCompositionVisual> m_dcompVisual;
    ComPtr<ID2D1Bitmap1> m_targetBitmap;

    ComPtr<ID2D1Bitmap1> m_haloSprites[kPaletteCount];
    ComPtr<ID2D1Bitmap1> m_bulbDimSprites[kPaletteCount];
    ComPtr<ID2D1Bitmap1> m_bulbLitSprites[kPaletteCount];
    ComPtr<ID2D1SolidColorBrush> m_wireBrush;
    ComPtr<ID2D1SolidColorBrush> m_shadowBrush;
};

void MonitorLightsOverlay::UpdateRefreshRate() {
    MONITORINFOEXW mi = {};
    mi.cbSize = sizeof(mi);
    DEVMODEW dm = {};
    dm.dmSize = sizeof(dm);
    if (GetMonitorInfoW(m_monitor, &mi) &&
        EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm) &&
        dm.dmDisplayFrequency > 1) {
        m_refreshRate = static_cast<double>(dm.dmDisplayFrequency);
    }
}

UINT MonitorLightsOverlay::SyncIntervalFor30Fps() const {
    int interval = static_cast<int>(std::lround(m_refreshRate / 30.0));
    return static_cast<UINT>(std::clamp(interval, 1, 4));
}

bool MonitorLightsOverlay::IsMonitorOccluded() const {
    MONITORINFO mi = { sizeof(mi) };
    if (!GetMonitorInfoW(m_monitor, &mi)) return false;

    auto covers = [](const RECT& a, const RECT& b) {
        return a.left <= b.left && a.top <= b.top &&
               a.right >= b.right && a.bottom >= b.bottom;
    };

    HWND fg = GetForegroundWindow();
    if (fg && !IsIconic(fg) && MonitorFromWindow(fg, MONITOR_DEFAULTTONULL) == m_monitor) {
        wchar_t cls[64];
        RECT rc;
        if (GetClassNameW(fg, cls, ARRAYSIZE(cls)) &&
            wcscmp(cls, kOverlayClass) != 0 &&
            wcscmp(cls, L"Progman") != 0 &&
            wcscmp(cls, L"WorkerW") != 0 &&
            wcscmp(cls, L"Shell_TrayWnd") != 0 &&
            wcscmp(cls, L"Shell_SecondaryTrayWnd") != 0 &&
            GetWindowRect(fg, &rc) && covers(rc, mi.rcMonitor)) {
            LONG style = GetWindowLongW(fg, GWL_STYLE);
            bool standardMaximized = IsZoomed(fg) && ((style & WS_CAPTION) == WS_CAPTION);
            if (!standardMaximized) {
                QUERY_USER_NOTIFICATION_STATE state;
                if (SUCCEEDED(SHQueryUserNotificationState(&state)) &&
                    (state == QUNS_BUSY || state == QUNS_RUNNING_D3D_FULL_SCREEN)) {
                    return true;
                }
            }
        }
    }

    struct Search {
        RECT monitor;
        RECT work;
        bool checkMaximized;
        bool occluded;
    } search = { mi.rcMonitor, mi.rcWork, !m_topmost, false };

    EnumWindows(
        [](HWND hwnd, LPARAM lParam) WINAPI -> BOOL {
            auto* s = reinterpret_cast<Search*>(lParam);
            if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) return TRUE;

            wchar_t cls[64];
            if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) ||
                wcscmp(cls, kOverlayClass) == 0 ||
                wcscmp(cls, L"Progman") == 0 ||
                wcscmp(cls, L"WorkerW") == 0 ||
                wcscmp(cls, L"Shell_TrayWnd") == 0 ||
                wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
                return TRUE;
            }

            LONG exStyle = GetWindowLongW(hwnd, GWL_EXSTYLE);
            if (exStyle & (WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) {
                return TRUE;
            }

            DWORD cloaked = 0;
            if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked) {
                return TRUE;
            }

            RECT rc;
            if (!GetWindowRect(hwnd, &rc)) return TRUE;

            if (rc.left <= s->monitor.left && rc.top <= s->monitor.top &&
                rc.right >= s->monitor.right && rc.bottom >= s->monitor.bottom) {
                LONG style = GetWindowLongW(hwnd, GWL_STYLE);
                bool zoomed = IsZoomed(hwnd) && ((style & WS_CAPTION) == WS_CAPTION);
                s->occluded = zoomed ? s->checkMaximized : true;
                return FALSE;
            }

            if (s->checkMaximized && IsZoomed(hwnd) &&
                rc.left <= s->work.left && rc.top <= s->work.top &&
                rc.right >= s->work.right && rc.bottom >= s->work.bottom) {
                s->occluded = true;
                return FALSE;
            }

            return TRUE;
        },
        reinterpret_cast<LPARAM>(&search)
    );

    return search.occluded;
}

bool MonitorLightsOverlay::Create() {
    m_width = m_area.right - m_area.left;
    m_height = m_area.bottom - m_area.top;
    if (m_width <= 0 || m_height <= 0) return false;

    UINT dpiX = 96, dpiY = 96;
    if (SUCCEEDED(GetDpiForMonitor(m_monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY))) {
        m_scale = std::max(dpiX, 96u) / 96.0f;
    }

    HINSTANCE instance = GetModuleHandleW(nullptr);
    m_topmost = g_settings.alwaysOnTop.load();

    if (!m_topmost) {
        m_behind = FindDesktopLayer(&m_layer);
    }

    if (m_behind) {
        POINT origin = { m_area.left, m_area.top };
        ScreenToClient(m_layer.parent, &origin);

        m_hwnd = CreateWindowExW(
            WS_EX_NOREDIRECTIONBITMAP | WS_EX_NOACTIVATE | WS_EX_NOPARENTNOTIFY | WS_EX_LAYERED,
            kOverlayClass, L"DesktopFestiveLights",
            WS_CHILD | WS_DISABLED | WS_CLIPSIBLINGS,
            origin.x, origin.y, m_width, m_height,
            m_layer.parent, nullptr, instance, nullptr
        );
        if (m_hwnd) {
            SetLayeredWindowAttributes(m_hwnd, 0, 255, LWA_ALPHA);
        }
    } else {
        DWORD exStyle = WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW |
                        WS_EX_NOACTIVATE | WS_EX_NOREDIRECTIONBITMAP;
        if (m_topmost) {
            exStyle |= WS_EX_TOPMOST;
        }
        m_hwnd = CreateWindowExW(
            exStyle,
            kOverlayClass, L"DesktopFestiveLights",
            WS_POPUP,
            m_area.left, m_area.top, m_width, m_height,
            nullptr, nullptr, instance, nullptr
        );
        if (m_hwnd) {
            SetLayeredWindowAttributes(m_hwnd, 0, 255, LWA_ALPHA);
            SetPropW(m_hwnd, L"NonRudeHWND", reinterpret_cast<HANDLE>(TRUE));
        }
    }

    if (!m_hwnd) {
        Wh_Log(L"CreateWindowExW failed (behind=%d, err=%lu)", m_behind, GetLastError());
        return false;
    }
    if (!CreateDeviceResources()) {
        return false;
    }

    UpdateRefreshRate();
    RebuildBulbs();
    ShowWindow(m_hwnd, SW_SHOWNOACTIVATE);
    Restack();
    m_visible = true;
    return true;
}

static HWND LowestOpenPopup(HWND excludeHwnd) {
    struct Search {
        HWND exclude;
        HWND lowest;
    } search = { excludeHwnd, nullptr };

    EnumWindows(
        [](HWND hwnd, LPARAM lParam) WINAPI -> BOOL {
            auto* s = reinterpret_cast<Search*>(lParam);
            if (hwnd == s->exclude || !IsWindowVisible(hwnd) || IsIconic(hwnd)) {
                return TRUE;
            }

            LONG exStyle = GetWindowLongW(hwnd, GWL_EXSTYLE);
            if (!(exStyle & WS_EX_TOPMOST)) {
                // Topmost windows precede non-topmost windows in EnumWindows order
                return FALSE;
            }

            wchar_t cls[64];
            if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) ||
                wcscmp(cls, kOverlayClass) == 0 ||
                wcscmp(cls, L"Shell_TrayWnd") == 0 ||
                wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
                return TRUE;
            }

            LONG style = GetWindowLongW(hwnd, GWL_STYLE);
            bool isMenuOrTooltip = (wcscmp(cls, L"#32768") == 0) ||
                                   (wcscmp(cls, L"tooltips_class32") == 0) ||
                                   (wcsstr(cls, L"Xaml_WindowedPopupClass") != nullptr);
            bool isPopup = ((style & WS_POPUP) != 0) &&
                           ((exStyle & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) != 0);

            if (isMenuOrTooltip || isPopup) {
                s->lowest = hwnd;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&search)
    );

    return search.lowest;
}

static HWND WindowAboveOverlay(HWND hwnd) {
    wchar_t cls[64];
    for (HWND cur = GetWindow(hwnd, GW_HWNDPREV); cur; cur = GetWindow(cur, GW_HWNDPREV)) {
        if (GetClassNameW(cur, cls, ARRAYSIZE(cls)) && wcscmp(cls, kOverlayClass) == 0) {
            continue;
        }
        return cur;
    }
    return nullptr;
}

void MonitorLightsOverlay::Restack() {
    if (!m_hwnd || !m_visible) return;

    if (m_behind) {
        HWND after = m_layer.icons ? m_layer.icons : HWND_TOP;
        HWND above = WindowAboveOverlay(m_hwnd);
        bool correctlyPlaced = m_layer.icons ? (above == m_layer.icons) : (above == nullptr);
        if (!correctlyPlaced) {
            SetWindowPos(m_hwnd, after, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
        }
    } else if (m_topmost) {
        HWND popup = LowestOpenPopup(m_hwnd);
        HWND above = WindowAboveOverlay(m_hwnd);
        if (popup) {
            if (above != popup) {
                SetWindowPos(m_hwnd, popup, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            }
        } else {
            LONG exStyle = GetWindowLongW(m_hwnd, GWL_EXSTYLE);
            if (!(exStyle & WS_EX_TOPMOST) || above != nullptr) {
                SetWindowPos(m_hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            }
        }
    } else {
        HWND progman = FindWindowW(L"Progman", nullptr);
        if (progman && WindowAboveOverlay(m_hwnd) != progman) {
            SetWindowPos(m_hwnd, progman, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
    }
}

bool MonitorLightsOverlay::CreateDeviceResources() {
    UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
    HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                                   flags, nullptr, 0, D3D11_SDK_VERSION,
                                   &m_d3dDevice, nullptr, nullptr);
    if (FAILED(hr)) {
        Wh_Log(L"Hardware D3D11CreateDevice failed (0x%08X), trying WARP", hr);
        hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, flags,
                               nullptr, 0, D3D11_SDK_VERSION, &m_d3dDevice,
                               nullptr, nullptr);
    }
    if (FAILED(hr)) {
        Wh_Log(L"WARP D3D11CreateDevice failed (0x%08X)", hr);
        return false;
    }

    ComPtr<IDXGIDevice> dxgiDevice;
    ComPtr<IDXGIAdapter> adapter;
    ComPtr<IDXGIFactory2> dxgiFactory;
    if (FAILED(hr = m_d3dDevice.As(&dxgiDevice)) ||
        FAILED(hr = dxgiDevice->GetAdapter(&adapter)) ||
        FAILED(hr = adapter->GetParent(IID_PPV_ARGS(&dxgiFactory)))) {
        Wh_Log(L"DXGI factory acquisition failed (0x%08X)", hr);
        return false;
    }

    D2D1_FACTORY_OPTIONS options = {};
    if (FAILED(hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                      __uuidof(ID2D1Factory1), &options,
                                      reinterpret_cast<void**>(m_d2dFactory.GetAddressOf()))) ||
        FAILED(hr = m_d2dFactory->CreateDevice(dxgiDevice.Get(), &m_d2dDevice)) ||
        FAILED(hr = m_d2dDevice->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &m_ctx))) {
        Wh_Log(L"Direct2D device context creation failed (0x%08X)", hr);
        return false;
    }

    DXGI_SWAP_CHAIN_DESC1 desc = {};
    desc.Width = m_width;
    desc.Height = m_height;
    desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.BufferCount = 2;
    desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
    desc.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
    desc.Flags = DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT;

    hr = dxgiFactory->CreateSwapChainForComposition(m_d3dDevice.Get(), &desc, nullptr, &m_swapChain);
    if (FAILED(hr)) {
        Wh_Log(L"CreateSwapChainForComposition failed (0x%08X)", hr);
        return false;
    }

    ComPtr<IDXGISwapChain2> swapChain2;
    if (SUCCEEDED(m_swapChain.As(&swapChain2))) {
        swapChain2->SetMaximumFrameLatency(1);
        m_frameWait = swapChain2->GetFrameLatencyWaitableObject();
    }

    if (FAILED(hr = DCompositionCreateDevice(dxgiDevice.Get(), IID_PPV_ARGS(&m_dcompDevice))) ||
        FAILED(hr = m_dcompDevice->CreateTargetForHwnd(m_hwnd, TRUE, &m_dcompTarget)) ||
        FAILED(hr = m_dcompDevice->CreateVisual(&m_dcompVisual)) ||
        FAILED(hr = m_dcompVisual->SetContent(m_swapChain.Get())) ||
        FAILED(hr = m_dcompTarget->SetRoot(m_dcompVisual.Get())) ||
        FAILED(hr = m_dcompDevice->Commit())) {
        Wh_Log(L"DirectComposition initialization failed (0x%08X)", hr);
        return false;
    }

    ComPtr<IDXGISurface> surface;
    if (FAILED(hr = m_swapChain->GetBuffer(0, IID_PPV_ARGS(&surface)))) {
        Wh_Log(L"SwapChain GetBuffer failed (0x%08X)", hr);
        return false;
    }

    D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
        D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)
    );
    if (FAILED(hr = m_ctx->CreateBitmapFromDxgiSurface(surface.Get(), &props, &m_targetBitmap))) {
        Wh_Log(L"CreateBitmapFromDxgiSurface failed (0x%08X)", hr);
        return false;
    }

    if (FAILED(hr = m_ctx->CreateSolidColorBrush(D2D1::ColorF(0.09f, 0.21f, 0.12f, 0.92f), &m_wireBrush)) ||
        FAILED(hr = m_ctx->CreateSolidColorBrush(D2D1::ColorF(0.03f, 0.04f, 0.06f, 0.22f), &m_shadowBrush))) {
        Wh_Log(L"CreateSolidColorBrush failed (0x%08X)", hr);
        return false;
    }

    if (!BuildSprites()) {
        Wh_Log(L"BuildSprites failed");
        return false;
    }

    return true;
}

void MonitorLightsOverlay::ReleaseDeviceResources() {
    if (m_ctx) m_ctx->SetTarget(nullptr);
    for (int i = 0; i < kPaletteCount; i++) {
        m_haloSprites[i].Reset();
        m_bulbDimSprites[i].Reset();
        m_bulbLitSprites[i].Reset();
    }
    m_wireBrush.Reset();
    m_shadowBrush.Reset();
    m_targetBitmap.Reset();
    m_dcompVisual.Reset();
    m_dcompTarget.Reset();
    m_dcompDevice.Reset();
    if (m_frameWait) {
        CloseHandle(m_frameWait);
        m_frameWait = nullptr;
    }
    m_swapChain.Reset();
    m_ctx.Reset();
    m_d2dDevice.Reset();
    m_d2dFactory.Reset();
    m_d3dDevice.Reset();
}

// Rasterizes cached halo and bulb bitmaps at the monitor's physical DPI scale
bool MonitorLightsOverlay::BuildSprites() {
    D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
        D2D1_BITMAP_OPTIONS_TARGET,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)
    );

    ComPtr<ID2D1SolidColorBrush> brush;
    if (FAILED(m_ctx->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), &brush))) return false;

    const float s = m_scale;
    const UINT32 haloPx = static_cast<UINT32>(std::lround(64.0f * s));
    const float haloHalf = haloPx / 2.0f;
    const UINT32 bulbW = static_cast<UINT32>(std::lround(32.0f * s));
    const UINT32 bulbH = static_cast<UINT32>(std::lround(24.0f * s));

    for (int i = 0; i < kPaletteCount; i++) {
        ColorRGB col = kBulbPalette[i];

        if (FAILED(m_ctx->CreateBitmap(D2D1::SizeU(haloPx, haloPx), nullptr, 0, &props, &m_haloSprites[i]))) {
            return false;
        }
        D2D1_GRADIENT_STOP stops[] = {
            {0.0f, D2D1::ColorF(col.r, col.g, col.b, 0.30f)},
            {0.55f, D2D1::ColorF(col.r, col.g, col.b, 0.10f)},
            {1.0f, D2D1::ColorF(col.r, col.g, col.b, 0.0f)},
        };
        ComPtr<ID2D1GradientStopCollection> stopColl;
        ComPtr<ID2D1RadialGradientBrush> radBrush;
        if (FAILED(m_ctx->CreateGradientStopCollection(stops, 3, &stopColl)) ||
            FAILED(m_ctx->CreateRadialGradientBrush(
                D2D1::RadialGradientBrushProperties({haloHalf, haloHalf}, {0, 0}, haloHalf, haloHalf),
                stopColl.Get(), &radBrush))) {
            return false;
        }
        m_ctx->SetTarget(m_haloSprites[i].Get());
        m_ctx->BeginDraw();
        m_ctx->Clear(D2D1::ColorF(0, 0, 0, 0));
        m_ctx->FillRectangle(D2D1::RectF(0, 0, static_cast<float>(haloPx), static_cast<float>(haloPx)), radBrush.Get());
        if (FAILED(m_ctx->EndDraw())) return false;

        auto renderBulbSprite = [&](ComPtr<ID2D1Bitmap1>& outBmp, bool lit) -> bool {
            if (FAILED(m_ctx->CreateBitmap(D2D1::SizeU(bulbW, bulbH), nullptr, 0, &props, &outBmp))) return false;
            m_ctx->SetTarget(outBmp.Get());
            m_ctx->BeginDraw();
            m_ctx->Clear(D2D1::ColorF(0, 0, 0, 0));

            brush->SetColor(D2D1::ColorF(0.11f, 0.23f, 0.14f, 0.96f));
            m_ctx->FillRectangle(D2D1::RectF(4.0f * s, 8.5f * s, 10.0f * s, 15.5f * s), brush.Get());

            brush->SetColor(D2D1::ColorF(col.r, col.g, col.b, lit ? 0.98f : 0.42f));
            m_ctx->FillEllipse(D2D1::Ellipse({16.5f * s, 12.0f * s}, 7.5f * s, 5.0f * s), brush.Get());

            if (lit) {
                brush->SetColor(D2D1::ColorF(1.0f, 0.98f, 0.92f, 0.92f));
                m_ctx->FillEllipse(D2D1::Ellipse({16.5f * s, 12.0f * s}, 4.2f * s, 2.2f * s), brush.Get());
            }

            brush->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.45f));
            m_ctx->FillEllipse(D2D1::Ellipse({14.5f * s, 9.4f * s}, 3.0f * s, 1.0f * s), brush.Get());

            return SUCCEEDED(m_ctx->EndDraw());
        };

        if (!renderBulbSprite(m_bulbDimSprites[i], false) ||
            !renderBulbSprite(m_bulbLitSprites[i], true)) {
            return false;
        }
    }

    m_ctx->SetTarget(m_targetBitmap.Get());
    return true;
}

void MonitorLightsOverlay::RebuildBulbs() {
    m_bulbs.clear();
    m_wireGeometry.Reset();

    const float s = m_scale;
    int spacingVal = g_settings.bulbSpacing.load();
    bool avoidTaskbar = g_settings.avoidTaskbar.load();
    m_lastSpacing = spacingVal;
    m_lastAvoidTaskbar = avoidTaskbar;
    float spacing = spacingVal * s;

    std::mt19937 rng(1337 ^ static_cast<uint32_t>(m_area.left * 31 + m_area.top));
    std::uniform_real_distribution<float> phaseDist(0.0f, 6.28318f);
    std::uniform_real_distribution<float> speedDist(0.75f, 1.35f);

    float left = avoidTaskbar ? static_cast<float>(m_work.left - m_area.left) : 0.0f;
    float top = avoidTaskbar ? static_cast<float>(m_work.top - m_area.top) : 0.0f;
    float right = avoidTaskbar ? static_cast<float>(m_work.right - m_area.left) : static_cast<float>(m_width);
    float bottom = avoidTaskbar ? static_cast<float>(m_work.bottom - m_area.top) : static_cast<float>(m_height);
    float margin = 12.0f * s;
    float sagAmp = 5.0f * s;
    float waveLen = 240.0f * s;
    int colorIdx = 0;

    auto addEdge = [&](float x1, float y1, float x2, float y2, float baseRad) {
        float dx = x2 - x1;
        float dy = y2 - y1;
        float len = std::hypot(dx, dy);
        int count = std::max(1, static_cast<int>(len / spacing));
        for (int i = 0; i < count; i++) {
            float t = (i + 0.5f) / count;
            float sag = std::sin(t * 3.14159f * std::max(1.0f, len / waveLen)) * sagAmp;
            Bulb b;
            b.x = x1 + dx * t + (baseRad == 0.0f ? sag : (baseRad == 3.14159f ? -sag : 0.0f));
            b.y = y1 + dy * t + (baseRad == 1.5708f ? sag : (baseRad == -1.5708f ? -sag : 0.0f));
            float ang = baseRad + ((i % 2 == 0) ? 0.22f : -0.22f);
            b.angleDeg = ang * 57.29578f;
            b.cosA = std::cos(ang);
            b.sinA = std::sin(ang);
            b.colorIndex = (colorIdx++) % kPaletteCount;
            b.phase = phaseDist(rng);
            b.speedMult = speedDist(rng);
            m_bulbs.push_back(b);
        }
    };

    addEdge(left + margin, top + margin, right - margin, top + margin, 1.5708f);
    addEdge(right - margin, top + margin, right - margin, bottom - margin, 3.14159f);
    addEdge(right - margin, bottom - margin, left + margin, bottom - margin, -1.5708f);
    addEdge(left + margin, bottom - margin, left + margin, top + margin, 0.0f);

    if (!m_bulbs.empty() && SUCCEEDED(m_d2dFactory->CreatePathGeometry(&m_wireGeometry))) {
        ComPtr<ID2D1GeometrySink> sink;
        if (SUCCEEDED(m_wireGeometry->Open(&sink))) {
            sink->BeginFigure({m_bulbs[0].x, m_bulbs[0].y}, D2D1_FIGURE_BEGIN_HOLLOW);
            for (size_t i = 1; i < m_bulbs.size(); i++) {
                sink->AddLine({m_bulbs[i].x, m_bulbs[i].y});
            }
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            sink->Close();
        }
    }
}

float MonitorLightsOverlay::ComputeBrightness(const Bulb& b, int index, double timeSec) const {
    int pattern = g_settings.pattern.load();
    int frequency = g_settings.frequency.load();
    float speed = 0.5f + (frequency / 100.0f) * 6.0f;

    switch (pattern) {
        case 0: return 1.0f;
        case 1: {
            float v = 0.5f + 0.5f * std::sin(static_cast<float>(timeSec * speed * b.speedMult) + b.phase);
            return 0.15f + 0.85f * (v * v);
        }
        case 2: {
            float v = 0.5f + 0.5f * std::sin(static_cast<float>(timeSec * speed * 1.4f) - index * 0.45f);
            return 0.10f + 0.90f * std::pow(v, 1.5f);
        }
        case 3: {
            float v = std::sin(static_cast<float>(timeSec * speed * 1.2f) + ((index % 2) * 3.14159f));
            return v > 0.0f ? (0.3f + 0.7f * v) : 0.08f;
        }
        case 4: {
            float v = std::sin(static_cast<float>(timeSec * speed * 2.5f * b.speedMult) + b.phase * 2.0f);
            return v > 0.72f ? 1.0f : (0.12f + 0.15f * std::max(0.0f, v));
        }
        default: return 1.0f;
    }
}

bool MonitorLightsOverlay::Render(double timeSec, UINT syncInterval) {
    if (g_settings.bulbSpacing.load() != m_lastSpacing ||
        g_settings.avoidTaskbar.load() != m_lastAvoidTaskbar) {
        RebuildBulbs();
    }

    const float s = m_scale;
    const float bulbW = static_cast<float>(std::lround(32.0f * s));
    const float bulbH = static_cast<float>(std::lround(24.0f * s));
    float masterAlpha = g_settings.opacity.load() / 100.0f;
    bool showRefl = g_settings.showShadowReflection.load();
    float reflScale = g_settings.reflectionIntensity.load() / 100.0f;

    m_ctx->SetTarget(m_targetBitmap.Get());
    m_ctx->BeginDraw();
    m_ctx->SetTransform(D2D1::Matrix3x2F::Identity());
    m_ctx->Clear(D2D1::ColorF(0, 0, 0, 0));

    // 1. Subtle wire drop shadow
    if (showRefl && m_wireGeometry) {
        m_shadowBrush->SetOpacity(masterAlpha);
        m_ctx->SetTransform(D2D1::Matrix3x2F::Translation(3.0f * s, 4.5f * s));
        m_ctx->DrawGeometry(m_wireGeometry.Get(), m_shadowBrush.Get(), 3.2f * s);
        m_ctx->SetTransform(D2D1::Matrix3x2F::Identity());
    }

    // 2. Green cable wire
    if (m_wireGeometry) {
        m_wireBrush->SetOpacity(masterAlpha);
        m_ctx->DrawGeometry(m_wireGeometry.Get(), m_wireBrush.Get(), 2.4f * s);
    }

    // 3. Stamp cached DPI-scaled GPU sprites for halos & bulbs
    for (size_t i = 0; i < m_bulbs.size(); i++) {
        m_ctx->SetTransform(D2D1::Matrix3x2F::Identity());

        const Bulb& b = m_bulbs[i];
        float brightness = ComputeBrightness(b, static_cast<int>(i), timeSec);

        // Subtle wallpaper reflection halo centered on the glass bulb tip
        if (showRefl && brightness > 0.20f) {
            float radius = (15.0f + brightness * 8.0f) * s;
            float hx = b.x + b.cosA * (12.5f * s);
            float hy = b.y + b.sinA * (12.5f * s);
            float haloAlpha = std::min(1.0f, brightness * reflScale * 2.0f) * masterAlpha;
            if (haloAlpha > 0.01f) {
                m_ctx->DrawBitmap(
                    m_haloSprites[b.colorIndex].Get(),
                    D2D1::RectF(hx - radius, hy - radius, hx + radius, hy + radius),
                    haloAlpha, D2D1_INTERPOLATION_MODE_LINEAR
                );
            }
        }

        // Rotate around scaled socket base (4 * s, 12 * s) in sprite space and translate to (b.x, b.y)
        m_ctx->SetTransform(
            D2D1::Matrix3x2F::Translation(-4.0f * s, -12.0f * s) *
            D2D1::Matrix3x2F::Rotation(b.angleDeg) *
            D2D1::Matrix3x2F::Translation(b.x, b.y)
        );

        m_ctx->DrawBitmap(
            m_bulbDimSprites[b.colorIndex].Get(),
            D2D1::RectF(0, 0, bulbW, bulbH),
            masterAlpha, D2D1_INTERPOLATION_MODE_LINEAR
        );

        if (brightness > 0.05f) {
            m_ctx->DrawBitmap(
                m_bulbLitSprites[b.colorIndex].Get(),
                D2D1::RectF(0, 0, bulbW, bulbH),
                brightness * masterAlpha, D2D1_INTERPOLATION_MODE_LINEAR
            );
        }
    }

    m_ctx->SetTransform(D2D1::Matrix3x2F::Identity());
    HRESULT hr = m_ctx->EndDraw();
    if (FAILED(hr)) {
        Wh_Log(L"ID2D1DeviceContext::EndDraw failed (0x%08X)", hr);
        return false;
    }

    hr = m_swapChain->Present(syncInterval, 0);
    if (FAILED(hr)) {
        Wh_Log(L"IDXGISwapChain::Present failed (0x%08X)", hr);
        return false;
    }

    return true;
}

int MonitorLightsOverlay::Run() {
    LARGE_INTEGER freq, start, now;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);

    double nextCheck = 0.0;
    double nextLayerSearch = 5.0;
    double nextFrameTime = 0.0;
    bool waitingForFrame = false;
    bool occluded = false;

    auto waitAndPump = [&](HANDLE extraHandle, DWORD timeoutMs) -> bool {
        HANDLE handles[2] = { m_stop, extraHandle };
        DWORD count = extraHandle ? 2 : 1;
        DWORD res = MsgWaitForMultipleObjects(count, handles, FALSE, timeoutMs, QS_ALLINPUT);
        if (res == WAIT_OBJECT_0) return false;
        if (extraHandle && (res == WAIT_OBJECT_0 + 1 || res == WAIT_TIMEOUT)) {
            waitingForFrame = false;
        }

        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        return true;
    };

    for (;;) {
        QueryPerformanceCounter(&now);
        double elapsed = static_cast<double>(now.QuadPart - start.QuadPart) / freq.QuadPart;

        if (waitingForFrame) {
            if (!waitAndPump(m_frameWait, 100)) return 0;
            continue;
        }

        if (elapsed >= nextCheck) {
            nextCheck = elapsed + 1.0;
            if (!IsWindow(m_hwnd) || (m_behind && !IsWindow(m_layer.parent))) {
                Wh_Log(L"Overlay or desktop parent window closed; recreating");
                return 2;
            }
            if (g_settings.alwaysOnTop.load() != m_topmost) {
                return 1;
            }
            if (!m_topmost && !m_behind && elapsed >= nextLayerSearch) {
                nextLayerSearch = elapsed + 5.0;
                DesktopLayer test;
                if (FindDesktopLayer(&test)) return 1;
            }
            UpdateRefreshRate();
            occluded = IsMonitorOccluded();
            Restack();
        }

        bool paused = g_locked.load() || g_displayOff.load() || occluded;
        if (paused != !m_visible) {
            m_visible = !paused;
            ShowWindow(m_hwnd, m_visible ? SW_SHOWNOACTIVATE : SW_HIDE);
            if (m_visible) {
                m_renderedVersion = -1;
                Restack();
            }
        }
        if (!m_visible) {
            if (!waitAndPump(nullptr, 250)) return 0;
            continue;
        }

        int currentVersion = g_settings.settingsVersion.load();
        bool isSteady = (g_settings.pattern.load() == 0);
        if (isSteady && m_renderedVersion == currentVersion) {
            // Static image: DirectComposition keeps displaying the last presented frame
            if (!waitAndPump(nullptr, 200)) return 0;
            continue;
        }

        if (!isSteady && elapsed < nextFrameTime) {
            DWORD waitMs = static_cast<DWORD>(std::max(1.0, (nextFrameTime - elapsed) * 1000.0));
            if (!waitAndPump(nullptr, waitMs)) return 0;
            continue;
        }

        UINT sync = SyncIntervalFor30Fps();
        if (!Render(elapsed, sync)) {
            Wh_Log(L"Render failed; recreating device resources");
            ReleaseDeviceResources();
            if (!CreateDeviceResources()) return 2;
            RebuildBulbs();
            m_renderedVersion = -1;
            continue;
        }

        m_renderedVersion = currentVersion;
        if (!isSteady) {
            nextFrameTime = elapsed + (1.0 / 30.0) - 0.002;
        }
        if (m_frameWait) {
            waitingForFrame = true;
        } else {
            if (!waitAndPump(nullptr, 33)) return 0;
        }
    }
}

LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_NCHITTEST: return HTTRANSPARENT;
        case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT CALLBACK ListenerWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_WTSSESSION_CHANGE) {
        if (wParam == WTS_SESSION_LOCK) g_locked = true;
        else if (wParam == WTS_SESSION_UNLOCK) g_locked = false;
        return 0;
    } else if (msg == WM_POWERBROADCAST && wParam == PBT_POWERSETTINGCHANGE) {
        auto* setting = reinterpret_cast<const POWERBROADCAST_SETTING*>(lParam);
        if (IsEqualGUID(setting->PowerSetting, kGuidConsoleDisplayState) &&
            setting->DataLength >= sizeof(DWORD)) {
            g_displayOff = (*reinterpret_cast<const DWORD*>(setting->Data) == 0);
        }
        return TRUE;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

struct MonitorInfoItem {
    HMONITOR monitor;
    RECT area;
    RECT work;
    UINT dpi;
    HANDLE stop;
};

static std::vector<MonitorInfoItem> ListMonitors() {
    std::vector<MonitorInfoItem> list;
    EnumDisplayMonitors(
        nullptr, nullptr,
        [](HMONITOR hMon, HDC, LPRECT, LPARAM lParam) WINAPI -> BOOL {
            auto* out = reinterpret_cast<std::vector<MonitorInfoItem>*>(lParam);
            MONITORINFO mi = { sizeof(mi) };
            if (GetMonitorInfoW(hMon, &mi)) {
                UINT dpiX = 96, dpiY = 96;
                GetDpiForMonitor(hMon, MDT_EFFECTIVE_DPI, &dpiX, &dpiY);
                out->push_back({ hMon, mi.rcMonitor, mi.rcWork, dpiX, nullptr });
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&list)
    );
    return list;
}

static bool SameMonitors(const std::vector<MonitorInfoItem>& a, const std::vector<MonitorInfoItem>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++) {
        if (a[i].monitor != b[i].monitor ||
            !EqualRect(&a[i].area, &b[i].area) ||
            !EqualRect(&a[i].work, &b[i].work) ||
            a[i].dpi != b[i].dpi) {
            return false;
        }
    }
    return true;
}

DWORD WINAPI MonitorWorkerThread(LPVOID param) {
    MonitorInfoItem item = *static_cast<MonitorInfoItem*>(param);
    for (;;) {
        int res = 2;
        {
            MonitorLightsOverlay overlay(item.monitor, item.area, item.work, item.stop);
            if (overlay.Create()) {
                res = overlay.Run();
            }
        }
        if (res == 0) break;
        if (WaitForSingleObject(item.stop, res == 2 ? 2000 : 0) == WAIT_OBJECT_0) break;
    }
    return 0;
}

DWORD WINAPI MainSupervisorThread(LPVOID) {
    HINSTANCE instance = GetModuleHandleW(nullptr);

    WNDCLASSEXW wc = { sizeof(wc) };
    wc.lpfnWndProc = OverlayWndProc;
    wc.hInstance = instance;
    wc.lpszClassName = kOverlayClass;
    RegisterClassExW(&wc);

    wc.lpfnWndProc = ListenerWndProc;
    wc.lpszClassName = kListenerClass;
    RegisterClassExW(&wc);

    HWND listener = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kListenerClass, L"",
        WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, instance, nullptr
    );
    HPOWERNOTIFY powerNotify = nullptr;
    if (listener) {
        WTSRegisterSessionNotification(listener, NOTIFY_FOR_THIS_SESSION);
        powerNotify = RegisterPowerSettingNotification(listener, &kGuidConsoleDisplayState, DEVICE_NOTIFY_WINDOW_HANDLE);
    }

    bool stopping = false;
    while (!stopping) {
        std::vector<MonitorInfoItem> monitors = ListMonitors();
        HANDLE batchStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        std::vector<HANDLE> threads;

        if (batchStop) {
            for (auto& m : monitors) {
                m.stop = batchStop;
                if (HANDLE th = CreateThread(nullptr, 0, MonitorWorkerThread, &m, 0, nullptr)) {
                    threads.push_back(th);
                }
            }
        }

        for (;;) {
            DWORD waitRes = MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, 1000, QS_ALLINPUT);
            if (waitRes == WAIT_OBJECT_0) {
                stopping = true;
                break;
            }
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            if (!SameMonitors(ListMonitors(), monitors)) {
                break;
            }
        }

        if (batchStop) SetEvent(batchStop);
        for (HANDLE th : threads) {
            while (MsgWaitForMultipleObjects(1, &th, FALSE, INFINITE, QS_ALLINPUT) != WAIT_OBJECT_0) {
                MSG msg;
                while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                    TranslateMessage(&msg);
                    DispatchMessageW(&msg);
                }
            }
            CloseHandle(th);
        }
        if (batchStop) CloseHandle(batchStop);
    }

    if (listener) {
        if (powerNotify) UnregisterPowerSettingNotification(powerNotify);
        WTSUnRegisterSessionNotification(listener);
        DestroyWindow(listener);
    }
    UnregisterClassW(kListenerClass, instance);
    UnregisterClassW(kOverlayClass, instance);
    return 0;
}

// ============================================================================
// Windhawk Tool Mod Boilerplate
// ============================================================================
BOOL WhTool_ModInit() {
    LoadSettings();
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) return FALSE;

    g_mainThread = CreateThread(nullptr, 0, MainSupervisorThread, nullptr, 0, nullptr);
    if (!g_mainThread) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
}

void WhTool_ModUninit() {
    SetEvent(g_stopEvent);
    WaitForSingleObject(g_mainThread, INFINITE);
    CloseHandle(g_mainThread);
    CloseHandle(g_stopEvent);
    g_mainThread = nullptr;
    g_stopEvent = nullptr;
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

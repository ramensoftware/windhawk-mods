// ==WindhawkMod==
// @id              desktop-christmas-lights
// @name            Desktop Christmas Lights
// @description     Animated Christmas lights around all monitors, sitting behind desktop icons or on top of all windows.
// @version         1.1
// @author          mwalker212
// @github          https://github.com/mwalker212
// @include         windhawk.exe
// @compilerOptions -ld2d1 -ld3d11 -ldcomp -ldwmapi -luser32 -lole32 -lshell32 -lwtsapi32
// ==/WindhawkMod==
// ==WindhawkModReadme==
/*
# Desktop Christmas Lights
Simple desktop Christmas lights with options for pattern, opacity, spacing, animation speed, reflection and intensity.
You can also choose to show at the desktop level, behind icons and open windows, or always-on-top, 
which will show on top of open windows but won't interfere with any mouse actions.

![Screenshot](https://raw.githubusercontent.com/mwalker212/windhawk-assets/refs/heads/main/christmas-lights.gif)

Windows 11 only. Tested on 26H2 build 26300.9711.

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
  $description: Animation style for the Christmas lights.
  $options:
  - steady: Steady Glow
  - twinkle: Gentle Random Twinkle
  - wave: Traveling Color Wave
  - alternate: Alternating Even/Odd
  - sparkle: Fast Festive Sparkle
- frequency: 50
  $name: Animation Speed / Frequency (%)
  $description: Controls how fast the twinkle or wave animation runs (1 to 100).
- bulbSpacing: 48
  $name: Bulb Spacing (px)
  $description: Distance in pixels between each light bulb along monitor edges.
- showShadowReflection: true
  $name: Wallpaper Shadow & Reflection
  $description: Casts a subtle wire shadow and soft colored glow onto the background.
- reflectionIntensity: 35
  $name: Reflection Intensity (%)
  $description: Subtlety of the colored light reflection (5 to 100).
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
#include <wtsapi32.h>
#include <wrl/client.h>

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
    std::atomic<int> bulbSpacing{48};
    std::atomic<bool> showShadowReflection{true};
    std::atomic<int> reflectionIntensity{35};
    std::atomic<int> settingsVersion{0};
} g_settings;

static HANDLE g_stopEvent = nullptr;
static HANDLE g_mainThread = nullptr;
static std::atomic<bool> g_locked{false};
static std::atomic<bool> g_displayOff{false};

constexpr wchar_t kOverlayClass[] = L"WH_ChristmasLightsDCompOverlay";
constexpr wchar_t kListenerClass[] = L"WH_ChristmasLightsListener";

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
    PCWSTR layerStr = Wh_GetStringSetting(L"displayLayer");
    if (layerStr) {
        g_settings.alwaysOnTop = (wcscmp(layerStr, L"topmost") == 0);
        Wh_FreeStringSetting(layerStr);
    }

    g_settings.opacity = std::clamp(Wh_GetIntSetting(L"opacity"), 10, 100);
    g_settings.frequency = std::clamp(Wh_GetIntSetting(L"frequency"), 1, 100);
    g_settings.bulbSpacing = std::clamp(Wh_GetIntSetting(L"bulbSpacing"), 24, 150);
    g_settings.showShadowReflection = (Wh_GetIntSetting(L"showShadowReflection") != 0);
    g_settings.reflectionIntensity = std::clamp(Wh_GetIntSetting(L"reflectionIntensity"), 5, 100);

    PCWSTR patternStr = Wh_GetStringSetting(L"pattern");
    if (patternStr) {
        if (wcscmp(patternStr, L"steady") == 0) g_settings.pattern = 0;
        else if (wcscmp(patternStr, L"wave") == 0) g_settings.pattern = 2;
        else if (wcscmp(patternStr, L"alternate") == 0) g_settings.pattern = 3;
        else if (wcscmp(patternStr, L"sparkle") == 0) g_settings.pattern = 4;
        else g_settings.pattern = 1;
        Wh_FreeStringSetting(patternStr);
    }

    g_settings.settingsVersion++;
}

struct DesktopLayer {
    HWND parent;
    HWND icons;
};

static bool FindDesktopLayer(DesktopLayer* layer) {
    HWND progman = FindWindowW(L"Progman", nullptr);
    if (!progman) return false;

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

    if (!wallpaper) return false;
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
    MonitorLightsOverlay(const RECT& area, HANDLE stopEvent)
        : m_area(area), m_stop(stopEvent) {}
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
    float ComputeBrightness(const Bulb& b, int index, double timeSec) const;
    bool Render(double timeSec);

    RECT m_area;
    HANDLE m_stop;
    int m_width = 0;
    int m_height = 0;

    HWND m_hwnd = nullptr;
    bool m_topmost = false;
    bool m_behind = false;
    DesktopLayer m_layer = {};

    int m_lastSpacing = -1;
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

bool MonitorLightsOverlay::Create() {
    m_width = m_area.right - m_area.left;
    m_height = m_area.bottom - m_area.top;
    if (m_width <= 0 || m_height <= 0) return false;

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
            kOverlayClass, L"DesktopChristmasLights",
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
            kOverlayClass, L"DesktopChristmasLights",
            WS_POPUP,
            m_area.left, m_area.top, m_width, m_height,
            nullptr, nullptr, instance, nullptr
        );
        if (m_hwnd) {
            SetLayeredWindowAttributes(m_hwnd, 0, 255, LWA_ALPHA);
            SetPropW(m_hwnd, L"NonRudeHWND", reinterpret_cast<HANDLE>(TRUE));
        }
    }

    if (!m_hwnd || !CreateDeviceResources()) {
        return false;
    }

    RebuildBulbs();
    ShowWindow(m_hwnd, SW_SHOWNOACTIVATE);
    Restack();
    return true;
}

void MonitorLightsOverlay::Restack() {
    if (!m_hwnd) return;
    if (m_behind) {
        HWND after = m_layer.icons ? m_layer.icons : HWND_TOP;
        if (GetWindow(m_hwnd, GW_HWNDPREV) != after) {
            SetWindowPos(m_hwnd, after, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
        }
    } else if (m_topmost) {
        SetWindowPos(m_hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    } else {
        HWND progman = FindWindowW(L"Progman", nullptr);
        if (progman) {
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
        hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, flags,
                               nullptr, 0, D3D11_SDK_VERSION, &m_d3dDevice,
                               nullptr, nullptr);
    }
    if (FAILED(hr)) return false;

    ComPtr<IDXGIDevice> dxgiDevice;
    ComPtr<IDXGIAdapter> adapter;
    ComPtr<IDXGIFactory2> dxgiFactory;
    if (FAILED(m_d3dDevice.As(&dxgiDevice)) ||
        FAILED(dxgiDevice->GetAdapter(&adapter)) ||
        FAILED(adapter->GetParent(IID_PPV_ARGS(&dxgiFactory)))) {
        return false;
    }

    D2D1_FACTORY_OPTIONS options = {};
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                 __uuidof(ID2D1Factory1), &options,
                                 reinterpret_cast<void**>(m_d2dFactory.GetAddressOf()))) ||
        FAILED(m_d2dFactory->CreateDevice(dxgiDevice.Get(), &m_d2dDevice)) ||
        FAILED(m_d2dDevice->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &m_ctx))) {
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

    if (FAILED(dxgiFactory->CreateSwapChainForComposition(m_d3dDevice.Get(), &desc, nullptr, &m_swapChain))) {
        return false;
    }

    ComPtr<IDXGISwapChain2> swapChain2;
    if (SUCCEEDED(m_swapChain.As(&swapChain2))) {
        swapChain2->SetMaximumFrameLatency(1);
        m_frameWait = swapChain2->GetFrameLatencyWaitableObject();
    }

    if (FAILED(DCompositionCreateDevice(dxgiDevice.Get(), IID_PPV_ARGS(&m_dcompDevice))) ||
        FAILED(m_dcompDevice->CreateTargetForHwnd(m_hwnd, TRUE, &m_dcompTarget)) ||
        FAILED(m_dcompDevice->CreateVisual(&m_dcompVisual)) ||
        FAILED(m_dcompVisual->SetContent(m_swapChain.Get())) ||
        FAILED(m_dcompTarget->SetRoot(m_dcompVisual.Get())) ||
        FAILED(m_dcompDevice->Commit())) {
        return false;
    }

    ComPtr<IDXGISurface> surface;
    if (FAILED(m_swapChain->GetBuffer(0, IID_PPV_ARGS(&surface)))) return false;

    D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
        D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)
    );
    if (FAILED(m_ctx->CreateBitmapFromDxgiSurface(surface.Get(), &props, &m_targetBitmap))) {
        return false;
    }

    if (FAILED(m_ctx->CreateSolidColorBrush(D2D1::ColorF(0.09f, 0.21f, 0.12f, 0.92f), &m_wireBrush)) ||
        FAILED(m_ctx->CreateSolidColorBrush(D2D1::ColorF(0.03f, 0.04f, 0.06f, 0.22f), &m_shadowBrush))) {
        return false;
    }

    return BuildSprites();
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

bool MonitorLightsOverlay::BuildSprites() {
    D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
        D2D1_BITMAP_OPTIONS_TARGET,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)
    );

    ComPtr<ID2D1SolidColorBrush> brush;
    if (FAILED(m_ctx->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), &brush))) return false;

    for (int i = 0; i < kPaletteCount; i++) {
        ColorRGB col = kBulbPalette[i];

        constexpr UINT32 kHaloSize = 64;
        if (FAILED(m_ctx->CreateBitmap(D2D1::SizeU(kHaloSize, kHaloSize), nullptr, 0, &props, &m_haloSprites[i]))) {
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
                D2D1::RadialGradientBrushProperties({32.0f, 32.0f}, {0, 0}, 32.0f, 32.0f),
                stopColl.Get(), &radBrush))) {
            return false;
        }
        m_ctx->SetTarget(m_haloSprites[i].Get());
        m_ctx->BeginDraw();
        m_ctx->Clear(D2D1::ColorF(0, 0, 0, 0));
        m_ctx->FillRectangle(D2D1::RectF(0, 0, 64, 64), radBrush.Get());
        if (FAILED(m_ctx->EndDraw())) return false;

        auto renderBulbSprite = [&](ComPtr<ID2D1Bitmap1>& outBmp, bool lit) -> bool {
            if (FAILED(m_ctx->CreateBitmap(D2D1::SizeU(32, 24), nullptr, 0, &props, &outBmp))) return false;
            m_ctx->SetTarget(outBmp.Get());
            m_ctx->BeginDraw();
            m_ctx->Clear(D2D1::ColorF(0, 0, 0, 0));

            brush->SetColor(D2D1::ColorF(0.11f, 0.23f, 0.14f, 0.96f));
            m_ctx->FillRectangle(D2D1::RectF(4.0f, 8.5f, 10.0f, 15.5f), brush.Get());

            brush->SetColor(D2D1::ColorF(col.r, col.g, col.b, lit ? 0.98f : 0.42f));
            m_ctx->FillEllipse(D2D1::Ellipse({16.5f, 12.0f}, 7.5f, 5.0f), brush.Get());

            if (lit) {
                brush->SetColor(D2D1::ColorF(1.0f, 0.98f, 0.92f, 0.92f));
                m_ctx->FillEllipse(D2D1::Ellipse({16.5f, 12.0f}, 4.2f, 2.2f), brush.Get());
            }

            brush->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.45f));
            m_ctx->FillEllipse(D2D1::Ellipse({14.5f, 9.4f}, 3.0f, 1.0f), brush.Get());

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

    int spacingVal = g_settings.bulbSpacing.load();
    m_lastSpacing = spacingVal;
    float spacing = static_cast<float>(spacingVal);

    std::mt19937 rng(1337 ^ static_cast<uint32_t>(m_area.left * 31 + m_area.top));
    std::uniform_real_distribution<float> phaseDist(0.0f, 6.28318f);
    std::uniform_real_distribution<float> speedDist(0.75f, 1.35f);

    float left = 0.0f;
    float top = 0.0f;
    float right = static_cast<float>(m_width);
    float bottom = static_cast<float>(m_height);
    float margin = 12.0f;
    int colorIdx = 0;

    auto addEdge = [&](float x1, float y1, float x2, float y2, float baseRad) {
        float dx = x2 - x1;
        float dy = y2 - y1;
        float len = std::hypot(dx, dy);
        int count = std::max(1, static_cast<int>(len / spacing));
        for (int i = 0; i < count; i++) {
            float t = (i + 0.5f) / count;
            float sag = std::sin(t * 3.14159f * std::max(1.0f, len / 240.0f)) * 5.0f;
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

bool MonitorLightsOverlay::Render(double timeSec) {
    if (g_settings.bulbSpacing.load() != m_lastSpacing) {
        RebuildBulbs();
    }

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
        m_ctx->SetTransform(D2D1::Matrix3x2F::Translation(3.0f, 4.5f));
        m_ctx->DrawGeometry(m_wireGeometry.Get(), m_shadowBrush.Get(), 3.2f);
        m_ctx->SetTransform(D2D1::Matrix3x2F::Identity());
    }

    // 2. Green cable wire
    if (m_wireGeometry) {
        m_wireBrush->SetOpacity(masterAlpha);
        m_ctx->DrawGeometry(m_wireGeometry.Get(), m_wireBrush.Get(), 2.4f);
    }

    // 3. Stamp cached GPU sprites for halos & bulbs
    for (size_t i = 0; i < m_bulbs.size(); i++) {
        // Reset transform before drawing each halo so previous bulb's rotation does not leak
        m_ctx->SetTransform(D2D1::Matrix3x2F::Identity());

        const Bulb& b = m_bulbs[i];
        float brightness = ComputeBrightness(b, static_cast<int>(i), timeSec);

        // Subtle wallpaper reflection halo centered on the glass bulb tip
        if (showRefl && brightness > 0.20f) {
            float radius = 15.0f + brightness * 8.0f;
            float hx = b.x + b.cosA * 12.5f;
            float hy = b.y + b.sinA * 12.5f;
            float haloAlpha = std::min(1.0f, brightness * reflScale * 2.0f) * masterAlpha;
            if (haloAlpha > 0.01f) {
                m_ctx->DrawBitmap(
                    m_haloSprites[b.colorIndex].Get(),
                    D2D1::RectF(hx - radius, hy - radius, hx + radius, hy + radius),
                    haloAlpha, D2D1_INTERPOLATION_MODE_LINEAR
                );
            }
        }

        // Rotate around socket base (4, 12) in sprite space and translate to (b.x, b.y)
        m_ctx->SetTransform(
            D2D1::Matrix3x2F::Translation(-4.0f, -12.0f) *
            D2D1::Matrix3x2F::Rotation(b.angleDeg) *
            D2D1::Matrix3x2F::Translation(b.x, b.y)
        );

        m_ctx->DrawBitmap(
            m_bulbDimSprites[b.colorIndex].Get(),
            D2D1::RectF(0, 0, 32.0f, 24.0f),
            masterAlpha, D2D1_INTERPOLATION_MODE_LINEAR
        );

        if (brightness > 0.05f) {
            m_ctx->DrawBitmap(
                m_bulbLitSprites[b.colorIndex].Get(),
                D2D1::RectF(0, 0, 32.0f, 24.0f),
                brightness * masterAlpha, D2D1_INTERPOLATION_MODE_LINEAR
            );
        }
    }

    m_ctx->SetTransform(D2D1::Matrix3x2F::Identity());
    if (FAILED(m_ctx->EndDraw())) return false;

    HRESULT hr = m_swapChain->Present(2, 0);
    return SUCCEEDED(hr) || hr == DXGI_STATUS_OCCLUDED;
}

int MonitorLightsOverlay::Run() {
    LARGE_INTEGER freq, start, now;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);

    double nextCheck = 0.0;
    bool waitingForFrame = false;

    for (;;) {
        QueryPerformanceCounter(&now);
        double elapsed = static_cast<double>(now.QuadPart - start.QuadPart) / freq.QuadPart;

        if (waitingForFrame) {
            HANDLE handles[2] = { m_stop, m_frameWait };
            DWORD res = MsgWaitForMultipleObjects(2, handles, FALSE, 100, QS_ALLINPUT);
            if (res == WAIT_OBJECT_0) return 0;
            waitingForFrame = false;

            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            continue;
        }

        if (elapsed >= nextCheck) {
            nextCheck = elapsed + 1.0;
            if (!IsWindow(m_hwnd) || (m_behind && !IsWindow(m_layer.parent))) {
                return 2;
            }
            if (g_settings.alwaysOnTop.load() != m_topmost) {
                return 1;
            }
            if (!m_topmost && !m_behind) {
                DesktopLayer test;
                if (FindDesktopLayer(&test)) return 1;
            }
            Restack();
        }

        if (g_locked.load() || g_displayOff.load()) {
            if (WaitForSingleObject(m_stop, 250) == WAIT_OBJECT_0) return 0;
            continue;
        }

        if (!Render(elapsed)) {
            ReleaseDeviceResources();
            if (!CreateDeviceResources()) return 2;
            RebuildBulbs();
            continue;
        }

        if (m_frameWait) {
            waitingForFrame = true;
        } else {
            if (WaitForSingleObject(m_stop, 33) == WAIT_OBJECT_0) return 0;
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
                out->push_back({ hMon, mi.rcMonitor, nullptr });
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
        if (a[i].monitor != b[i].monitor || !EqualRect(&a[i].area, &b[i].area)) return false;
    }
    return true;
}

DWORD WINAPI MonitorWorkerThread(LPVOID param) {
    MonitorInfoItem item = *static_cast<MonitorInfoItem*>(param);
    for (;;) {
        int res = 2;
        {
            MonitorLightsOverlay overlay(item.area, item.stop);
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

        for (auto& m : monitors) {
            m.stop = batchStop;
            if (HANDLE th = CreateThread(nullptr, 0, MonitorWorkerThread, &m, 0, nullptr)) {
                threads.push_back(th);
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
bool g_isToolModProcessLauncher = false;
HANDLE g_toolModProcessMutex = nullptr;

void WINAPI EntryPoint_Hook() {
    ExitThread(0);
}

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

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) && sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) return FALSE;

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

    if (isExcluded) return FALSE;

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex = CreateMutexW(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex || GetLastError() == ERROR_ALREADY_EXISTS) {
            ExitProcess(1);
        }
        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader = reinterpret_cast<IMAGE_DOS_HEADER*>(GetModuleHandleW(nullptr));
        IMAGE_NT_HEADERS* ntHeaders = reinterpret_cast<IMAGE_NT_HEADERS*>(reinterpret_cast<BYTE*>(dosHeader) + dosHeader->e_lfanew);
        void* entryPoint = reinterpret_cast<BYTE*>(dosHeader) + ntHeaders->OptionalHeader.AddressOfEntryPoint;
        Wh_SetFunctionHook(entryPoint, reinterpret_cast<void*>(EntryPoint_Hook), nullptr);
        return TRUE;
    }

    if (isToolModProcess) return FALSE;

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) return;

    WCHAR currentProcessPath[MAX_PATH];
    DWORD len = GetModuleFileNameW(nullptr, currentProcessPath, ARRAYSIZE(currentProcessPath));
    if (len == 0 || len == ARRAYSIZE(currentProcessPath)) return;

    WCHAR commandLine[MAX_PATH + 128];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath, WH_MOD_ID);

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES,
        BOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION, PHANDLE);
    auto pCreateProcessInternalW = reinterpret_cast<CreateProcessInternalW_t>(
        GetProcAddress(GetModuleHandleW(L"kernelbase.dll"), "CreateProcessInternalW"));
    if (!pCreateProcessInternalW) return;

    STARTUPINFOW si = { sizeof(si) };
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION pi;
    if (pCreateProcessInternalW(nullptr, currentProcessPath, commandLine, nullptr, nullptr,
                                FALSE, NORMAL_PRIORITY_CLASS, nullptr, nullptr, &si, &pi, nullptr)) {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}

void Wh_ModSettingsChanged() {
    if (!g_isToolModProcessLauncher) WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (!g_isToolModProcessLauncher) {
        WhTool_ModUninit();
        ExitProcess(0);
    }
}

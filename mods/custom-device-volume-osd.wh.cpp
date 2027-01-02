// ==WindhawkMod==
// @id              custom-device-volume-osd
// @name            Custom Audio Device Volume OSD
// @description     Shows a custom OSD for a selected audio output device and can hide Windows 11's volume popup.
// @version         1.0.0
// @author          Razrim
// @github          https://github.com/Razrim
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -luuid -lgdi32 -luser32 -lshcore
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Custom Audio Device Volume OSD

Shows a volume OSD for a specific audio output device (useful with Voicemeeter or virtual mixers) and can hide Windows 11's built-in volume indicator.

- **Target Audio Device Name:** Case-insensitive substring of the playback device name from Windows Sound settings. Leave empty to follow the default playback device.
- **Custom Display Label:** Optional title shown on the OSD.
- **Hide Windows 11 Volume OSD:** Hides Windows 11's built-in volume indicator while an audio endpoint is bound.

### Why a separate mod?
Existing volume OSD mods focus on repositioning or styling the active Windows default output. This mod targets a specific playback endpoint (such as Voicemeeter or a virtual mixer) independently while optionally suppressing Windows 11's built-in volume popup.

### How to find your device name
1. Press **Win + R**, run `mmsys.cpl`, and check the **Playback** tab.
2. Copy part of the device name into **Target Audio Device Name**, or enable mod logging and inspect the `Audio endpoint [...]` lines.

### Credits & License
- Windows 11 volume OSD suppression hook logic is adapted from **On-Screen Indicator Position** by mario0318 (GPL-3.0).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- deviceName: ""
  $name: Target Audio Device Name
  $description: "Case-insensitive part of the playback device name (empty follows the default playback device). See Playback tab in mmsys.cpl or mod logs."
- customLabel: ""
  $name: Custom Display Label (Optional)
  $description: Title shown on the OSD.
- barColorHex: "3B82F6"
  $name: Progress Bar Color (HEX)
- bgColorHex: "18181B"
  $name: Background Color (HEX)
- textColorHex: "FFFFFF"
  $name: Text Color (HEX)
- bottomOffset: 140
  $name: Distance from Bottom (px)
- osdWidth: 260
  $name: Width (px)
- durationMs: 1500
  $name: Display Duration (ms)
- hideWin11VolumeOsd: true
  $name: Hide Windows 11 Volume OSD
  $description: Hides Windows 11's built-in volume indicator while an audio endpoint is bound.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <shellscalingapi.h>
#include <atomic>
#include <cwchar>
#include <mutex>
#include <string>

namespace {

constexpr wchar_t kOsdClassName[] = L"WindhawkCustomAudioOsdWnd";
constexpr wchar_t kMsgClassName[] = L"WindhawkCustomAudioMsgWnd";
constexpr UINT_PTR kHideTimerId = 1;
constexpr UINT_PTR kRebindDebounceTimerId = 2;
constexpr UINT kMsgVolumeNotify = WM_APP + 1;
constexpr UINT kMsgRebindRequest = WM_APP + 2;

struct ModConfig {
    std::wstring deviceSubstr;
    std::wstring customLabel;
    COLORREF barColor = RGB(0x3B, 0x82, 0xF6);
    COLORREF bgColor = RGB(0x18, 0x18, 0x1B);
    COLORREF textColor = RGB(0xFF, 0xFF, 0xFF);
    int bottomOffset = 140;
    int width = 260;
    int durationMs = 1500;
};

ModConfig g_cfg;
std::mutex g_cfgMutex;
std::atomic<bool> g_hideWin11VolumeOsd{true};
std::atomic<bool> g_endpointBound{false};

std::atomic<bool> g_running{false};
std::atomic<bool> g_reloadRequested{false};
HWND g_osdHwnd = nullptr;
HWND g_msgHwnd = nullptr;
HANDLE g_thread = nullptr;
DWORD g_threadId = 0;
HMODULE g_hardwareConfirmatorModule = nullptr;

float g_lastVol = -1.0f;
BOOL g_lastMute = FALSE;
bool g_hasState = false;
UINT g_lastOsdDpi = 96;
std::wstring g_boundDeviceName;

IMMDeviceEnumerator* g_enumerator = nullptr;
IMMDevice* g_targetDevice = nullptr;
IAudioEndpointVolume* g_endpointVol = nullptr;

// --- Windows 11 Volume Indicator Suppression ---
using ShowVolumeThunk_t = int(WINAPI*)(void* pThis, int value);
ShowVolumeThunk_t ShowVolumeThunk_Original = nullptr;
int WINAPI ShowVolumeThunk_Hook(void* pThis, int value) {
    if (g_hideWin11VolumeOsd.load() && g_endpointBound.load()) {
        return S_OK;
    }
    return ShowVolumeThunk_Original ? ShowVolumeThunk_Original(pThis, value) : S_OK;
}

using ShowVolumeAsync_t = void*(WINAPI*)(void* pThis, void* retval, int value);
ShowVolumeAsync_t ShowVolumeAsync_Original = nullptr;
void* WINAPI ShowVolumeAsync_Hook(void* pThis, void* retval, int value) {
    if (g_hideWin11VolumeOsd.load() && g_endpointBound.load()) {
        return retval;
    }
    return ShowVolumeAsync_Original ? ShowVolumeAsync_Original(pThis, retval, value) : retval;
}

bool InitWin11VolumeHideHook() {
    if (g_hardwareConfirmatorModule) {
        return true;
    }
    g_hardwareConfirmatorModule = LoadLibraryExW(
        L"Windows.Internal.HardwareConfirmator.dll",
        nullptr,
        LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_hardwareConfirmatorModule) {
        Wh_Log(L"Failed to load Windows.Internal.HardwareConfirmator.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK hardwareConfirmatorDllHooks[] = {
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Windows::Internal::HardwareConfirmator::implementation::HardwareConfirmatorHost,struct winrt::Windows::Internal::HardwareConfirmator::IHardwareConfirmatorHost>::ShowVolume(int))"},
            &ShowVolumeThunk_Original,
            ShowVolumeThunk_Hook,
            true,
        },
        {
            {LR"(private: struct winrt::fire_and_forget __cdecl winrt::Windows::Internal::HardwareConfirmator::implementation::HardwareConfirmatorHost::ShowVolumeAsync(int))"},
            &ShowVolumeAsync_Original,
            ShowVolumeAsync_Hook,
            true,
        },
    };

    if (!HookSymbols(g_hardwareConfirmatorModule, hardwareConfirmatorDllHooks, ARRAYSIZE(hardwareConfirmatorDllHooks))) {
        Wh_Log(L"Failed to hook ShowVolume symbols");
        return false;
    }
    return true;
}

std::wstring ToLowerInvariantW(const std::wstring& s) {
    if (s.empty()) return {};
    int needed = LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_LOWERCASE,
                              s.c_str(), static_cast<int>(s.size()),
                              nullptr, 0, nullptr, nullptr, 0);
    if (needed <= 0) {
        std::wstring fallback = s;
        for (wchar_t& ch : fallback) {
            if (ch >= L'A' && ch <= L'Z') {
                ch = static_cast<wchar_t>(ch - L'A' + L'a');
            }
        }
        return fallback;
    }
    std::wstring out(static_cast<size_t>(needed), L'\0');
    int written = LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_LOWERCASE,
                                s.c_str(), static_cast<int>(s.size()),
                                out.data(), needed, nullptr, nullptr, 0);
    if (written <= 0) return s;
    out.resize(static_cast<size_t>(written));
    return out;
}

UINT GetMonitorDpiForPoint(POINT pt) {
    HMONITOR hMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    UINT dpiX = 96;
    UINT dpiY = 96;
    if (SUCCEEDED(GetDpiForMonitor(hMon, MDT_EFFECTIVE_DPI, &dpiX, &dpiY))) {
        return dpiX ? dpiX : 96;
    }
    return 96;
}

int ScaleForDpi(int px, UINT dpi) {
    return MulDiv(px, static_cast<int>(dpi), 96);
}

COLORREF ParseHexColor(PCWSTR hexStr, COLORREF fallback) {
    if (!hexStr || !*hexStr) return fallback;
    if (*hexStr == L'#') ++hexStr;
    wchar_t* endPtr = nullptr;
    unsigned long val = wcstoul(hexStr, &endPtr, 16);
    if (endPtr == hexStr) return fallback;
    return RGB((val >> 16) & 0xFF, (val >> 8) & 0xFF, val & 0xFF);
}

void LoadSettings() {
    PCWSTR dev = Wh_GetStringSetting(L"deviceName");
    PCWSTR lbl = Wh_GetStringSetting(L"customLabel");
    PCWSTR barHex = Wh_GetStringSetting(L"barColorHex");
    PCWSTR bgHex = Wh_GetStringSetting(L"bgColorHex");
    PCWSTR txtHex = Wh_GetStringSetting(L"textColorHex");

    {
        std::lock_guard<std::mutex> lock(g_cfgMutex);
        g_cfg.deviceSubstr = dev ? dev : L"";
        g_cfg.customLabel = lbl ? lbl : L"";
        g_cfg.barColor = ParseHexColor(barHex, RGB(0x3B, 0x82, 0xF6));
        g_cfg.bgColor = ParseHexColor(bgHex, RGB(0x18, 0x18, 0x1B));
        g_cfg.textColor = ParseHexColor(txtHex, RGB(0xFF, 0xFF, 0xFF));

        g_cfg.bottomOffset = Wh_GetIntSetting(L"bottomOffset");
        if (g_cfg.bottomOffset < 20) g_cfg.bottomOffset = 20;

        g_cfg.width = Wh_GetIntSetting(L"osdWidth");
        if (g_cfg.width < 160) g_cfg.width = 160;

        g_cfg.durationMs = Wh_GetIntSetting(L"durationMs");
        if (g_cfg.durationMs < 300) g_cfg.durationMs = 300;
    }

    g_hideWin11VolumeOsd.store(Wh_GetIntSetting(L"hideWin11VolumeOsd") != 0);

    Wh_FreeStringSetting(dev);
    Wh_FreeStringSetting(lbl);
    Wh_FreeStringSetting(barHex);
    Wh_FreeStringSetting(bgHex);
    Wh_FreeStringSetting(txtHex);
}

class EndpointCallback final : public IAudioEndpointVolumeCallback {
    LONG m_refs = 1;
public:
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IAudioEndpointVolumeCallback)) {
            *ppv = static_cast<IAudioEndpointVolumeCallback*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return InterlockedIncrement(&m_refs); }
    STDMETHODIMP_(ULONG) Release() override {
        ULONG r = InterlockedDecrement(&m_refs);
        if (r == 0) delete this;
        return r;
    }
    STDMETHODIMP OnNotify(AUDIO_VOLUME_NOTIFICATION_DATA* pNotify) override {
        if (!pNotify || !g_running.load()) return S_OK;
        HWND msgHwnd = g_msgHwnd;
        if (msgHwnd && IsWindow(msgHwnd)) {
            PostMessageW(msgHwnd, kMsgVolumeNotify, pNotify->bMuted ? 1 : 0,
                         static_cast<LPARAM>(pNotify->fMasterVolume * 10000.0f));
        }
        return S_OK;
    }
};

class DeviceNotificationClient final : public IMMNotificationClient {
    LONG m_refs = 1;
public:
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IMMNotificationClient)) {
            *ppv = static_cast<IMMNotificationClient*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return InterlockedIncrement(&m_refs); }
    STDMETHODIMP_(ULONG) Release() override {
        ULONG r = InterlockedDecrement(&m_refs);
        if (r == 0) delete this;
        return r;
    }

    void RequestRebind() {
        if (!g_running.load()) return;
        HWND msgHwnd = g_msgHwnd;
        if (msgHwnd && IsWindow(msgHwnd)) {
            PostMessageW(msgHwnd, kMsgRebindRequest, 0, 0);
        }
    }

    STDMETHODIMP OnDeviceStateChanged(LPCWSTR, DWORD) override {
        RequestRebind();
        return S_OK;
    }
    STDMETHODIMP OnDeviceAdded(LPCWSTR) override {
        RequestRebind();
        return S_OK;
    }
    STDMETHODIMP OnDeviceRemoved(LPCWSTR) override {
        RequestRebind();
        return S_OK;
    }
    STDMETHODIMP OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR) override {
        if (flow == eRender && (role == eConsole || role == eMultimedia)) {
            RequestRebind();
        }
        return S_OK;
    }
    STDMETHODIMP OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override {
        return S_OK;
    }
};

EndpointCallback* g_callback = nullptr;
DeviceNotificationClient* g_deviceClient = nullptr;

void ReleaseAudioBindings() {
    g_endpointBound.store(false);
    if (g_endpointVol && g_callback) {
        g_endpointVol->UnregisterControlChangeNotify(g_callback);
    }
    if (g_callback) {
        g_callback->Release();
        g_callback = nullptr;
    }
    if (g_endpointVol) {
        g_endpointVol->Release();
        g_endpointVol = nullptr;
    }
    if (g_targetDevice) {
        g_targetDevice->Release();
        g_targetDevice = nullptr;
    }
    g_boundDeviceName.clear();
    g_hasState = false;
}

std::wstring ReadFriendlyName(IMMDevice* dev) {
    if (!dev) return {};
    IPropertyStore* props = nullptr;
    std::wstring name;
    if (SUCCEEDED(dev->OpenPropertyStore(STGM_READ, &props)) && props) {
        PROPVARIANT var;
        PropVariantInit(&var);
        PROPERTYKEY keyFriendly{{0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};
        if (SUCCEEDED(props->GetValue(keyFriendly, &var)) && var.vt == VT_LPWSTR && var.pwszVal) {
            name = var.pwszVal;
        }
        PropVariantClear(&var);
        props->Release();
    }
    return name;
}

bool BindTargetEndpoint() {
    ReleaseAudioBindings();

    std::wstring wanted;
    {
        std::lock_guard<std::mutex> lock(g_cfgMutex);
        wanted = g_cfg.deviceSubstr;
    }

    if (!g_enumerator) {
        HRESULT hrEnum = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                          CLSCTX_ALL, IID_PPV_ARGS(&g_enumerator));
        if (FAILED(hrEnum)) {
            Wh_Log(L"CoCreateInstance(MMDeviceEnumerator) failed: 0x%08X", hrEnum);
            return false;
        }
        g_deviceClient = new DeviceNotificationClient();
        if (FAILED(g_enumerator->RegisterEndpointNotificationCallback(g_deviceClient))) {
            g_deviceClient->Release();
            g_deviceClient = nullptr;
        }
    }

    if (wanted.empty()) {
        IMMDevice* defDev = nullptr;
        HRESULT hrDef = g_enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &defDev);
        if (SUCCEEDED(hrDef) && defDev) {
            g_boundDeviceName = ReadFriendlyName(defDev);
            if (!g_boundDeviceName.empty()) {
                Wh_Log(L"Audio default endpoint: %s", g_boundDeviceName.c_str());
            }
            g_targetDevice = defDev;
            g_targetDevice->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL,
                                   nullptr, reinterpret_cast<void**>(&g_endpointVol));
        } else {
            Wh_Log(L"GetDefaultAudioEndpoint failed: 0x%08X", hrDef);
        }
    } else {
        IMMDeviceCollection* col = nullptr;
        if (FAILED(g_enumerator->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &col)) || !col) {
            return false;
        }

        UINT count = 0;
        col->GetCount(&count);
        std::wstring wantedLower = ToLowerInvariantW(wanted);

        for (UINT i = 0; i < count; ++i) {
            IMMDevice* dev = nullptr;
            if (FAILED(col->Item(i, &dev)) || !dev) continue;

            std::wstring name = ReadFriendlyName(dev);
            if (!name.empty()) {
                Wh_Log(L"Audio endpoint [%u]: %s", i, name.c_str());
                if (!g_endpointVol && ToLowerInvariantW(name).find(wantedLower) != std::wstring::npos) {
                    g_targetDevice = dev;
                    g_targetDevice->AddRef();
                    g_boundDeviceName = name;
                    g_targetDevice->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL,
                                           nullptr, reinterpret_cast<void**>(&g_endpointVol));
                }
            }
            dev->Release();
        }
        col->Release();
    }

    if (g_endpointVol) {
        g_callback = new EndpointCallback();
        g_endpointVol->RegisterControlChangeNotify(g_callback);
        float v = 0.0f;
        BOOL m = FALSE;
        if (SUCCEEDED(g_endpointVol->GetMasterVolumeLevelScalar(&v)) &&
            SUCCEEDED(g_endpointVol->GetMute(&m))) {
            g_lastVol = v;
            g_lastMute = m;
            g_hasState = true;
        }
        g_endpointBound.store(true);
        return true;
    }

    ReleaseAudioBindings();
    return false;
}

void DrawOsdToDc(HWND hwnd, HDC hdc, float vol01, bool muted, UINT dpi) {
    ModConfig cfg;
    {
        std::lock_guard<std::mutex> lock(g_cfgMutex);
        cfg = g_cfg;
    }

    RECT rc{};
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    HDC memDc = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ oldBmp = SelectObject(memDc, bmp);

    HBRUSH bgBrush = CreateSolidBrush(cfg.bgColor);
    RECT full{0, 0, w, h};
    FillRect(memDc, &full, bgBrush);
    DeleteObject(bgBrush);

    HBRUSH borderBrush = CreateSolidBrush(RGB(0x3F, 0x3F, 0x46));
    FrameRect(memDc, &full, borderBrush);
    DeleteObject(borderBrush);

    int pct = muted ? 0 : static_cast<int>(vol01 * 100.0f + 0.5f);
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;

    std::wstring title = !cfg.customLabel.empty()
                             ? cfg.customLabel
                             : (!g_boundDeviceName.empty()
                                    ? g_boundDeviceName
                                    : (!cfg.deviceSubstr.empty() ? cfg.deviceSubstr : L"Audio Device"));
    std::wstring label = muted
                             ? (title + L": MUTED")
                             : (title + L": " + std::to_wstring(pct) + L"%");

    int padX = ScaleForDpi(14, dpi);
    int barMarginX = ScaleForDpi(16, dpi);
    int fontHeight = -ScaleForDpi(15, dpi);

    SetBkMode(memDc, TRANSPARENT);
    SetTextColor(memDc, cfg.textColor);
    HFONT font = CreateFontW(fontHeight, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                             DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                             CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HGDIOBJ oldFont = SelectObject(memDc, font);
    RECT txtRect{padX, ScaleForDpi(8, dpi), w - padX, ScaleForDpi(30, dpi)};
    DrawTextW(memDc, label.c_str(), -1, &txtRect,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(memDc, oldFont);
    DeleteObject(font);

    RECT barBg{barMarginX, ScaleForDpi(36, dpi), w - barMarginX, ScaleForDpi(44, dpi)};
    HBRUSH barBgBrush = CreateSolidBrush(RGB(0x2E, 0x2E, 0x32));
    FillRect(memDc, &barBg, barBgBrush);
    DeleteObject(barBgBrush);

    int barWidth = (w - barMarginX * 2);
    int fillW = (barWidth > 0) ? ((barWidth * pct) / 100) : 0;
    if (fillW > 0) {
        RECT barFg{barMarginX, ScaleForDpi(36, dpi), barMarginX + fillW, ScaleForDpi(44, dpi)};
        HBRUSH barFgBrush = CreateSolidBrush(cfg.barColor);
        FillRect(memDc, &barFg, barFgBrush);
        DeleteObject(barFgBrush);
    }

    BitBlt(hdc, 0, 0, w, h, memDc, 0, 0, SRCCOPY);

    SelectObject(memDc, oldBmp);
    DeleteObject(bmp);
    DeleteDC(memDc);
}

void DrawOsd(HWND hwnd, float vol01, bool muted, UINT dpi) {
    HDC hdc = GetDC(hwnd);
    if (!hdc) return;
    DrawOsdToDc(hwnd, hdc, vol01, muted, dpi);
    ReleaseDC(hwnd, hdc);
}

void ShowCustomOsd(float vol01, bool muted) {
    if (!g_osdHwnd) return;
    ModConfig cfg;
    {
        std::lock_guard<std::mutex> lock(g_cfgMutex);
        cfg = g_cfg;
    }

    POINT cursorPt{};
    GetCursorPos(&cursorPt);
    HMONITOR hMon = MonitorFromPoint(cursorPt, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(hMon, &mi);

    UINT dpi = GetMonitorDpiForPoint(cursorPt);
    g_lastOsdDpi = dpi;
    int w = ScaleForDpi(cfg.width, dpi);
    int h = ScaleForDpi(58, dpi);
    int bottomGap = ScaleForDpi(cfg.bottomOffset, dpi);
    int x = mi.rcWork.left + (mi.rcWork.right - mi.rcWork.left - w) / 2;
    int y = mi.rcWork.bottom - bottomGap - h;
    if (y < mi.rcWork.top) y = mi.rcWork.top;

    SetWindowPos(g_osdHwnd, HWND_TOPMOST, x, y, w, h,
                 SWP_SHOWWINDOW | SWP_NOACTIVATE);
    DrawOsd(g_osdHwnd, vol01, muted, dpi);
    SetTimer(g_osdHwnd, kHideTimerId, static_cast<UINT>(cfg.durationMs), nullptr);
}

LRESULT CALLBACK OsdWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps{};
        HDC hdc = BeginPaint(hwnd, &ps);
        float vol = g_hasState ? g_lastVol : 0.0f;
        bool muted = g_hasState ? (g_lastMute != FALSE) : false;
        DrawOsdToDc(hwnd, hdc, vol, muted, g_lastOsdDpi);
        EndPaint(hwnd, &ps);
        return 0;
    }
    if (msg == WM_TIMER && wParam == kHideTimerId) {
        KillTimer(hwnd, kHideTimerId);
        ShowWindow(hwnd, SW_HIDE);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT CALLBACK MsgWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == kMsgVolumeNotify) {
        bool muted = (wParam != 0);
        float vol = static_cast<float>(lParam) / 10000.0f;
        if (!g_hasState || muted != (g_lastMute != FALSE) ||
            (vol - g_lastVol > 0.004f) || (g_lastVol - vol > 0.004f)) {
            g_hasState = true;
            g_lastMute = muted ? TRUE : FALSE;
            g_lastVol = vol;
            ShowCustomOsd(vol, muted);
        }
        return 0;
    }
    if (msg == kMsgRebindRequest) {
        SetTimer(hwnd, kRebindDebounceTimerId, 150, nullptr);
        return 0;
    }
    if (msg == WM_TIMER && wParam == kRebindDebounceTimerId) {
        KillTimer(hwnd, kRebindDebounceTimerId);
        if (g_reloadRequested.exchange(false)) {
            LoadSettings();
        }
        BindTargetEndpoint();
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI WorkerThread(LPVOID) {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    HINSTANCE hInst = GetModuleHandleW(nullptr);

    int initialWidth = 260;
    {
        std::lock_guard<std::mutex> lock(g_cfgMutex);
        initialWidth = g_cfg.width;
    }

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = OsdWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = kOsdClassName;
    bool osdClassRegistered = RegisterClassExW(&wc) != 0;
    if (!osdClassRegistered) {
        Wh_Log(L"Failed to register OSD window class");
    }

    WNDCLASSEXW mwc{};
    mwc.cbSize = sizeof(mwc);
    mwc.lpfnWndProc = MsgWndProc;
    mwc.hInstance = hInst;
    mwc.lpszClassName = kMsgClassName;
    bool msgClassRegistered = RegisterClassExW(&mwc) != 0;
    if (!msgClassRegistered) {
        Wh_Log(L"Failed to register message window class");
    }

    if (osdClassRegistered) {
        g_osdHwnd = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE,
            kOsdClassName, L"CustomAudioOSD", WS_POPUP,
            0, 0, initialWidth, 58, nullptr, nullptr, hInst, nullptr);
    }

    if (msgClassRegistered) {
        g_msgHwnd = CreateWindowExW(0, kMsgClassName, nullptr, 0,
                                  0, 0, 0, 0, HWND_MESSAGE, nullptr, hInst, nullptr);
        BindTargetEndpoint();

        MSG msg{};
        while (g_running.load() && GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        if (g_msgHwnd) {
            KillTimer(g_msgHwnd, kRebindDebounceTimerId);
            DestroyWindow(g_msgHwnd);
            g_msgHwnd = nullptr;
        }
    }

    if (g_osdHwnd) {
        DestroyWindow(g_osdHwnd);
        g_osdHwnd = nullptr;
    }
    ReleaseAudioBindings();
    if (g_enumerator) {
        if (g_deviceClient) {
            g_enumerator->UnregisterEndpointNotificationCallback(g_deviceClient);
            g_deviceClient->Release();
            g_deviceClient = nullptr;
        }
        g_enumerator->Release();
        g_enumerator = nullptr;
    }

    if (osdClassRegistered) {
        UnregisterClassW(kOsdClassName, hInst);
    }
    if (msgClassRegistered) {
        UnregisterClassW(kMsgClassName, hInst);
    }

    if (SUCCEEDED(hr)) CoUninitialize();
    return 0;
}

} // namespace

BOOL Wh_ModInit() {
    LoadSettings();
    InitWin11VolumeHideHook();
    g_running.store(true);
    g_thread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, &g_threadId);
    return g_thread != nullptr;
}

void Wh_ModUninit() {
    g_running.store(false);
    if (g_threadId != 0) {
        PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
    }
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
        g_threadId = 0;
    }
}

void Wh_ModSettingsChanged() {
    g_reloadRequested.store(true);
    HWND msgHwnd = g_msgHwnd;
    if (msgHwnd && IsWindow(msgHwnd)) {
        PostMessageW(msgHwnd, kMsgRebindRequest, 0, 0);
    }
}

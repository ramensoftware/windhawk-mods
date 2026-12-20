// ==WindhawkMod==
// @id              custom-device-volume-osd
// @name            Custom Audio Device Volume OSD
// @description     Shows a custom OSD for a selected audio output device and can hide Windows 11's volume popup.
// @version         1.2
// @author          Razrim
// @github          https://github.com/Razrim
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -luuid -lgdi32 -luser32 -lshcore -lshlwapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Custom Audio Device Volume OSD

Shows a volume OSD for a specific audio output device (useful with Voicemeeter or virtual mixers), falling back to the default playback device when no name is set, and optionally hiding Windows 11's built-in volume indicator.

### Why a separate mod?
Existing merged volume OSD mods primarily follow the default playback device or focus on OSD placement. This mod is geared toward pinning to a named output endpoint (with case-insensitive matching and automatic rebinding on device changes), while keeping default-device fallback and optional Windows 11 indicator suppression.

- **Target Audio Device Name:** Part of the playback device name (case-insensitive). Leave empty to follow the default playback device.
- **Custom Display Label:** Optional title shown on the OSD.
- **Hide Windows 11 Volume OSD:** Hides Windows 11's default volume popup while a target endpoint is bound.

### How to find your device name?
1. Press **Win + R**, type `mmsys.cpl`, and press **Enter** to open the **Playback** tab.
2. Copy part of the output device name and paste it into **Target Audio Device Name**.
3. Or enable mod logging in Windhawk and check **Output** (`Audio endpoint [...]`).

### Credits & License Note
- Windows 11 volume OSD suppression hook logic is adapted from **On-Screen Indicator Position** by mario0318 (GPL-3.0).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- deviceName: ""
  $name: Target Audio Device Name
  $description: "Part of the playback device name (case-insensitive). Leave empty to follow the default device."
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
  $description: "Hides Windows 11's built-in volume indicator while a target endpoint is bound."
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <functiondiscoverykeys_devpkey.h>
#include <shellscalingapi.h>
#include <shlwapi.h>
#include <atomic>
#include <cwchar>
#include <mutex>
#include <string>

namespace {

constexpr wchar_t kOsdClassName[] = L"WindhawkCustomAudioOsdWnd";
constexpr wchar_t kMsgClassName[] = L"WindhawkCustomAudioMsgWnd";
constexpr UINT_PTR kHideTimerId = 1;
constexpr UINT WM_REBIND_AUDIO = WM_APP + 2;
constexpr UINT WM_VOLUME_NOTIFY = WM_APP + 1;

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
std::atomic<bool> g_rebindPending{false};
std::atomic<bool> g_running{false};

HWND g_osdHwnd = nullptr;
HWND g_msgHwnd = nullptr;
HANDLE g_thread = nullptr;
DWORD g_threadId = 0;
HMODULE g_hardwareConfirmatorModule = nullptr;

float g_lastVol = -1.0f;
BOOL g_lastMute = FALSE;
bool g_hasState = false;
std::wstring g_boundFriendlyName;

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
    return ShowVolumeThunk_Original(pThis, value);
}

using ShowVolumeAsync_t = void*(WINAPI*)(void* pThis, void* retval, int value);
ShowVolumeAsync_t ShowVolumeAsync_Original = nullptr;
void* WINAPI ShowVolumeAsync_Hook(void* pThis, void* retval, int value) {
    if (g_hideWin11VolumeOsd.load() && g_endpointBound.load()) {
        return retval;
    }
    return ShowVolumeAsync_Original(pThis, retval, value);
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

COLORREF ParseHexColor(PCWSTR hexStr, COLORREF fallback) {
    if (!hexStr || !*hexStr) return fallback;
    if (*hexStr == L'#') ++hexStr;
    wchar_t* endPtr = nullptr;
    unsigned long val = wcstoul(hexStr, &endPtr, 16);
    if (endPtr == hexStr) return fallback;
    return RGB((val >> 16) & 0xFF, (val >> 8) & 0xFF, val & 0xFF);
}

UINT GetMonitorDpiForHwnd(HWND hwnd) {
    HMONITOR mon = MonitorFromWindow(hwnd ? hwnd : GetDesktopWindow(), MONITOR_DEFAULTTONEAREST);
    UINT dpiX = 96, dpiY = 96;
    if (SUCCEEDED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpiX, &dpiY))) {
        return dpiX;
    }
    return 96;
}

int ScaleDpi(int val, UINT dpi) {
    return MulDiv(val, static_cast<int>(dpi), 96);
}

void LoadSettings() {
    WindhawkUtils::StringSetting dev(L"deviceName");
    WindhawkUtils::StringSetting lbl(L"customLabel");
    WindhawkUtils::StringSetting barHex(L"barColorHex");
    WindhawkUtils::StringSetting bgHex(L"bgColorHex");
    WindhawkUtils::StringSetting txtHex(L"textColorHex");

    std::lock_guard<std::mutex> lock(g_cfgMutex);
    g_cfg.deviceSubstr = dev.get();
    g_cfg.customLabel = lbl.get();
    g_cfg.barColor = ParseHexColor(barHex.get(), RGB(0x3B, 0x82, 0xF6));
    g_cfg.bgColor = ParseHexColor(bgHex.get(), RGB(0x18, 0x18, 0x1B));
    g_cfg.textColor = ParseHexColor(txtHex.get(), RGB(0xFF, 0xFF, 0xFF));

    g_cfg.bottomOffset = Wh_GetIntSetting(L"bottomOffset");
    if (g_cfg.bottomOffset < 20) g_cfg.bottomOffset = 20;

    g_cfg.width = Wh_GetIntSetting(L"osdWidth");
    if (g_cfg.width < 160) g_cfg.width = 160;

    g_cfg.durationMs = Wh_GetIntSetting(L"durationMs");
    if (g_cfg.durationMs < 300) g_cfg.durationMs = 300;

    g_hideWin11VolumeOsd.store(Wh_GetIntSetting(L"hideWin11VolumeOsd") != 0);
}

void RequestRebind(bool reloadSettings) {
    if (!g_running.load() || g_threadId == 0) return;
    if (reloadSettings) {
        LoadSettings();
    }
    if (!g_rebindPending.exchange(true)) {
        PostThreadMessageW(g_threadId, WM_REBIND_AUDIO, 0, 0);
    }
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
        if (!pNotify || !g_running.load() || !g_msgHwnd) return S_OK;
        PostMessageW(g_msgHwnd, WM_VOLUME_NOTIFY, pNotify->bMuted ? 1 : 0,
                     static_cast<LPARAM>(pNotify->fMasterVolume * 10000.0f));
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
    STDMETHODIMP OnDeviceStateChanged(LPCWSTR, DWORD) override {
        RequestRebind(false);
        return S_OK;
    }
    STDMETHODIMP OnDeviceAdded(LPCWSTR) override {
        RequestRebind(false);
        return S_OK;
    }
    STDMETHODIMP OnDeviceRemoved(LPCWSTR) override {
        RequestRebind(false);
        return S_OK;
    }
    STDMETHODIMP OnDefaultDeviceChanged(EDataFlow flow, ERole, LPCWSTR) override {
        if (flow == eRender) {
            RequestRebind(false);
        }
        return S_OK;
    }
    STDMETHODIMP OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override { return S_OK; }
};

EndpointCallback* g_callback = nullptr;
DeviceNotificationClient* g_notifClient = nullptr;

std::wstring GetDeviceFriendlyName(IMMDevice* dev) {
    if (!dev) return L"";
    IPropertyStore* props = nullptr;
    std::wstring name;
    if (SUCCEEDED(dev->OpenPropertyStore(STGM_READ, &props)) && props) {
        PROPVARIANT var;
        PropVariantInit(&var);
        if (SUCCEEDED(props->GetValue(PKEY_Device_FriendlyName, &var)) && var.vt == VT_LPWSTR && var.pwszVal) {
            name = var.pwszVal;
        }
        PropVariantClear(&var);
        props->Release();
    }
    return name;
}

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
    g_boundFriendlyName.clear();
    g_hasState = false;
}

bool BindTargetEndpoint() {
    ReleaseAudioBindings();

    if (!g_enumerator) {
        if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                    CLSCTX_ALL, IID_PPV_ARGS(&g_enumerator)))) {
            return false;
        }
        if (!g_notifClient) {
            g_notifClient = new DeviceNotificationClient();
            g_enumerator->RegisterEndpointNotificationCallback(g_notifClient);
        }
    }

    std::wstring wanted;
    {
        std::lock_guard<std::mutex> lock(g_cfgMutex);
        wanted = g_cfg.deviceSubstr;
    }

    if (wanted.empty()) {
        if (SUCCEEDED(g_enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia, &g_targetDevice)) && g_targetDevice) {
            g_boundFriendlyName = GetDeviceFriendlyName(g_targetDevice);
            g_targetDevice->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL,
                                   nullptr, reinterpret_cast<void**>(&g_endpointVol));
        }
    } else {
        IMMDeviceCollection* col = nullptr;
        if (SUCCEEDED(g_enumerator->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &col)) && col) {
            UINT count = 0;
            col->GetCount(&count);
            for (UINT i = 0; i < count; ++i) {
                IMMDevice* dev = nullptr;
                if (FAILED(col->Item(i, &dev)) || !dev) continue;
                std::wstring name = GetDeviceFriendlyName(dev);
                Wh_Log(L"Audio endpoint [%u]: %s", i, name.c_str());
                if (!g_targetDevice && StrStrIW(name.c_str(), wanted.c_str()) != nullptr) {
                    g_targetDevice = dev;
                    g_targetDevice->AddRef();
                    g_boundFriendlyName = name;
                    g_targetDevice->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL,
                                           nullptr, reinterpret_cast<void**>(&g_endpointVol));
                }
                dev->Release();
            }
            col->Release();
        }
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
    return false;
}

void DrawOsd(HWND hwnd, float vol01, bool muted) {
    RECT rc{};
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    UINT dpi = GetMonitorDpiForHwnd(hwnd);

    ModConfig cfgCopy;
    std::wstring friendly;
    {
        std::lock_guard<std::mutex> lock(g_cfgMutex);
        cfgCopy = g_cfg;
        friendly = g_boundFriendlyName;
    }

    HDC hdc = GetDC(hwnd);
    HDC memDc = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ oldBmp = SelectObject(memDc, bmp);

    HBRUSH bgBrush = CreateSolidBrush(cfgCopy.bgColor);
    RECT full{0, 0, w, h};
    FillRect(memDc, &full, bgBrush);
    DeleteObject(bgBrush);

    HBRUSH borderBrush = CreateSolidBrush(RGB(0x3F, 0x3F, 0x46));
    FrameRect(memDc, &full, borderBrush);
    DeleteObject(borderBrush);

    int pct = muted ? 0 : static_cast<int>(vol01 * 100.0f + 0.5f);
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;

    std::wstring title = !cfgCopy.customLabel.empty()
                             ? cfgCopy.customLabel
                             : (!friendly.empty() ? friendly : (!cfgCopy.deviceSubstr.empty() ? cfgCopy.deviceSubstr : L"Audio Device"));
    std::wstring label = title + L": " + (muted ? L"MUTED" : (std::to_wstring(pct) + L"%"));

    SetBkMode(memDc, TRANSPARENT);
    SetTextColor(memDc, cfgCopy.textColor);
    HFONT font = CreateFontW(-ScaleDpi(15, dpi), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                             DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                             CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HGDIOBJ oldFont = SelectObject(memDc, font);
    RECT txtRect{ScaleDpi(14, dpi), ScaleDpi(8, dpi), w - ScaleDpi(14, dpi), ScaleDpi(30, dpi)};
    DrawTextW(memDc, label.c_str(), -1, &txtRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(memDc, oldFont);
    DeleteObject(font);

    int barTop = ScaleDpi(36, dpi);
    int barBot = ScaleDpi(44, dpi);
    int barPad = ScaleDpi(16, dpi);
    RECT barBg{barPad, barTop, w - barPad, barBot};
    HBRUSH barBgBrush = CreateSolidBrush(RGB(0x2E, 0x2E, 0x32));
    FillRect(memDc, &barBg, barBgBrush);
    DeleteObject(barBgBrush);

    int fillW = ((w - barPad * 2) * pct) / 100;
    if (fillW > 0) {
        RECT barFg{barPad, barTop, barPad + fillW, barBot};
        HBRUSH barFgBrush = CreateSolidBrush(cfgCopy.barColor);
        FillRect(memDc, &barFg, barFgBrush);
        DeleteObject(barFgBrush);
    }

    BitBlt(hdc, 0, 0, w, h, memDc, 0, 0, SRCCOPY);

    SelectObject(memDc, oldBmp);
    DeleteObject(bmp);
    DeleteDC(memDc);
    ReleaseDC(hwnd, hdc);
}

void ShowCustomOsd(float vol01, bool muted) {
    if (!g_osdHwnd) return;

    ModConfig cfgCopy;
    {
        std::lock_guard<std::mutex> lock(g_cfgMutex);
        cfgCopy = g_cfg;
    }

    UINT dpi = GetMonitorDpiForHwnd(g_osdHwnd);
    HMONITOR mon = MonitorFromWindow(g_osdHwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(mon, &mi);

    int w = ScaleDpi(cfgCopy.width, dpi);
    int h = ScaleDpi(58, dpi);
    int offset = ScaleDpi(cfgCopy.bottomOffset, dpi);
    int x = mi.rcWork.left + ((mi.rcWork.right - mi.rcWork.left) - w) / 2;
    int y = mi.rcWork.bottom - offset - h;

    SetWindowPos(g_osdHwnd, HWND_TOPMOST, x, y, w, h,
                 SWP_SHOWWINDOW | SWP_NOACTIVATE);
    InvalidateRect(g_osdHwnd, nullptr, FALSE);
    DrawOsd(g_osdHwnd, vol01, muted);
    SetTimer(g_osdHwnd, kHideTimerId, static_cast<UINT>(cfgCopy.durationMs), nullptr);
}

LRESULT CALLBACK OsdWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_TIMER && wParam == kHideTimerId) {
        KillTimer(hwnd, kHideTimerId);
        ShowWindow(hwnd, SW_HIDE);
        return 0;
    }
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps{};
        BeginPaint(hwnd, &ps);
        DrawOsd(hwnd, g_hasState ? g_lastVol : 0.0f, g_hasState ? (g_lastMute != FALSE) : false);
        EndPaint(hwnd, &ps);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT CALLBACK MsgWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_VOLUME_NOTIFY) {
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
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI WorkerThread(LPVOID) {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    HINSTANCE hInst = GetModuleHandleW(nullptr);

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = OsdWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = kOsdClassName;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"Failed to register OSD window class");
        if (SUCCEEDED(hr)) CoUninitialize();
        return 1;
    }

    WNDCLASSEXW mwc{};
    mwc.cbSize = sizeof(mwc);
    mwc.lpfnWndProc = MsgWndProc;
    mwc.hInstance = hInst;
    mwc.lpszClassName = kMsgClassName;
    if (!RegisterClassExW(&mwc)) {
        Wh_Log(L"Failed to register message window class");
        UnregisterClassW(kOsdClassName, hInst);
        if (SUCCEEDED(hr)) CoUninitialize();
        return 1;
    }

    g_osdHwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE,
        kOsdClassName, L"CustomAudioOSD", WS_POPUP,
        0, 0, 260, 58, nullptr, nullptr, hInst, nullptr);

    g_msgHwnd = CreateWindowExW(0, kMsgClassName, nullptr, 0,
                              0, 0, 0, 0, HWND_MESSAGE, nullptr, hInst, nullptr);

    BindTargetEndpoint();

    MSG msg{};
    while (g_running.load() && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.hwnd == nullptr && msg.message == WM_REBIND_AUDIO) {
            g_rebindPending.store(false);
            BindTargetEndpoint();
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_msgHwnd) {
        DestroyWindow(g_msgHwnd);
        g_msgHwnd = nullptr;
    }
    if (g_osdHwnd) {
        DestroyWindow(g_osdHwnd);
        g_osdHwnd = nullptr;
    }
    ReleaseAudioBindings();
    if (g_enumerator) {
        if (g_notifClient) {
            g_enumerator->UnregisterEndpointNotificationCallback(g_notifClient);
            g_notifClient->Release();
            g_notifClient = nullptr;
        }
        g_enumerator->Release();
        g_enumerator = nullptr;
    }

    UnregisterClassW(kOsdClassName, hInst);
    UnregisterClassW(kMsgClassName, hInst);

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
    if (g_hardwareConfirmatorModule) {
        FreeLibrary(g_hardwareConfirmatorModule);
        g_hardwareConfirmatorModule = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    RequestRebind(true);
}

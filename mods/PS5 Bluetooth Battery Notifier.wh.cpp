 ==WindhawkMod==
 @id              ps5-bt-battery-notify
 @name            PS5 Bluetooth Battery Notifier
 @description     Shows DualSense connection and battery level on connect or hotkey
 @version         0.18
 @author          kn-a11y-glitch
 @github          https://github.com/kn-a11y-glitch
 @include         explorer.exe
 @compilerOptions -lhid -lsetupapi -luser32 -lshell32 -lgdi32 -lole32 -ladvapi32
 @license         MIT
 ==WindhawkMod==

 ==WindhawkModSettings==

- labelName PS5 Controller
  $name Display name in notification
- statusHotkey F9
  $name Status check shortcut
  $description e.g. F9, Ctrl+1, Ctrl+Shift+P
- audioHotkey Ctrl+Shift+A
  $name Audio check shortcut
  $description Shows why headphones on the controller may be silent
- lightbarSync false
  $name Change controller light to match the screen
- lightbarSeconds 5
  $name Light update interval (seconds)
  $description Used only when screen matching is on
- lightbarBrightness 100
  $name Light brightness (%)
  $description Used only when screen matching is on
- showInTaskbar false
  $name Show battery percentage in the taskbar
  $description Adds a number icon near the volume and network icons while connected
- durationSeconds 5
  $name Notification duration (seconds)
  $description 1 to 60. Click the popup to close it early.

 ==WindhawkModSettings==

#include windows.h
#include shellapi.h
#include setupapi.h
#include hidsdi.h
#include dbt.h
#include wchar.h
#include math.h
#include mmdeviceapi.h
#include endpointvolume.h

namespace {
constexpr UINT WM_APP_RELOAD = WM_APP + 2;
constexpr int kHotkeyId = 1;
constexpr int kAudioHotkeyId = 2;
constexpr UINT kTrayIconId = 0x5053;
constexpr UINT_PTR kDeviceTimer = 1;
constexpr UINT_PTR kHideTimer = 2;
constexpr UINT_PTR kPollTimer = 3;
constexpr UINT_PTR kLightTimer = 4;

HANDLE g_thread = nullptr;
HANDLE g_stopEvent = nullptr;
volatile HWND g_hwnd = nullptr;
bool g_wasConnected = false;
int g_lastPercent = -1;
int g_trayState = -1;   what the taskbar icon currently shows
bool g_wasPlugged = false;
int g_misses = 0;
bool g_lightOn = false;
bool g_lightSetupDone = false;
HWND g_popup = nullptr;
WCHAR g_title[192] = L;
WCHAR g_body[256] = L;

struct Status {
    bool connected = false;
    int percent = -1;
    bool plugged = false;   charging, or full on the charger
    bool usb = false;
    bool headphones = false;
};

 Reads one input report from an opened DualSense and fills in the battery.
void ReadBattery(HANDLE dev, Status st) {
    PHIDP_PREPARSED_DATA prep = nullptr;
    if (!HidD_GetPreparsedData(dev, &prep)) return;
    HIDP_CAPS caps{};
    NTSTATUS ok = HidP_GetCaps(prep, &caps);
    HidD_FreePreparsedData(prep);

    BYTE buf[1024] = {};
    if (ok != HIDP_STATUS_SUCCESS  caps.InputReportByteLength  sizeof(buf) 
        caps.FeatureReportByteLength  sizeof(buf)) return;

    bool usb = caps.InputReportByteLength == 64;
    st-usb = usb;
    if (!usb) {
         Over Bluetooth, this request switches the controller to the
         full report (0x31), which contains the battery level.
        buf[0] = 0x05;
        if (!HidD_GetFeature(dev, buf, caps.FeatureReportByteLength)) {
            Wh_Log(LHidD_GetFeature failed %u, GetLastError());
        }
    }

    OVERLAPPED ov{};
    ov.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ov.hEvent) return;

     The first reports can have an empty (all zero) battery byte, which would
     read as 5%. Skip those, and only accept zero if it lasts a whole second.
    ULONGLONG start = GetTickCount64();
    int reports = 0;
    while (GetTickCount64() - start  1500) {
        ResetEvent(ov.hEvent);
        DWORD read = 0;
        if (!ReadFile(dev, buf, caps.InputReportByteLength, nullptr, &ov) &&
            GetLastError() != ERROR_IO_PENDING) break;
        if (WaitForSingleObject(ov.hEvent, 200) != WAIT_OBJECT_0) {
            CancelIo(dev);
            GetOverlappedResult(dev, &ov, &read, TRUE);
            break;
        }
        if (!GetOverlappedResult(dev, &ov, &read, FALSE)) break;

        int offset = 0;
        if (usb && buf[0] == 0x01) offset = 53;
        if (!usb && buf[0] == 0x31) offset = 54;
        if (!offset) continue;
        reports++;
        if (GetTickCount64() - start  1000 && (reports = 3  buf[offset] == 0)) {
            continue;
        }

        int level = buf[offset] & 0x0F;
        int state = buf[offset]  4;   0 discharging, 1 charging, 2 full
        if (state = 2) {
            st-percent = state == 2  100  (level = 10  100  level  10 + 5);
            st-plugged = state == 1  state == 2;
            st-headphones = buf[offset + 1] & 0x01;
        }
        break;
    }
    CloseHandle(ov.hEvent);
}

 USB only tells the controller to play through the headphone jack at full
 volume. Returns whether the command was accepted.
bool RouteAudioToJack(HANDLE dev) {
    PHIDP_PREPARSED_DATA prep = nullptr;
    if (!HidD_GetPreparsedData(dev, &prep)) return false;
    HIDP_CAPS caps{};
    NTSTATUS ok = HidP_GetCaps(prep, &caps);
    HidD_FreePreparsedData(prep);

    BYTE out[128] = {};
    if (ok != HIDP_STATUS_SUCCESS  caps.OutputReportByteLength  11 
        caps.OutputReportByteLength  sizeof(out)) return false;

    out[0] = 0x02;          USB output report
    out[1] = 0x10  0x80;   change headphone volume and audio routing
    out[2] = 0x02;          change mute  power save flags
    out[5] = 0x7F;          headphone volume maximum
    out[8] = 0x00;          output path stereo headphones
    out[10] = 0x00;         nothing muted or powered down
    bool sent = HidD_SetOutputReport(dev, out, caps.OutputReportByteLength);
    Wh_Log(LAudio route command sent=%d error=%u, sent, sent  0  GetLastError());
    return sent;
}

DWORD Crc32(DWORD crc, const BYTE data, size_t len) {
    while (len--) {
        crc ^= data++;
        for (int i = 0; i  8; i++) {
            crc = (crc  1) ^ (0xEDB88320 & (0 - (crc & 1)));
        }
    }
    return crc;
}

 Sends one lightbar report. With setup=true it ends the controller's own
 startup light effect, which is needed once before colors apply.
bool WriteLight(HANDLE dev, bool usb, DWORD length, COLORREF color, bool setup) {
    BYTE out[1024] = {};
    if (length  sizeof(out)  length  (usb  48u  78u)) return false;

    int base = usb  1  3;   where the common part of the report starts
    if (usb) {
        out[0] = 0x02;
    } else {
        out[0] = 0x31;
        out[2] = 0x10;
    }
    if (setup) {
        out[base + 38] = 0x02;
        out[base + 41] = 0x02;
    } else {
        out[base + 1] = 0x04;   change the lightbar color only
        out[base + 44] = GetRValue(color);
        out[base + 45] = GetGValue(color);
        out[base + 46] = GetBValue(color);
    }
    if (!usb) {   Bluetooth reports need a checksum
        const BYTE seed = 0xA2;
        DWORD crc = ~Crc32(Crc32(0xFFFFFFFF, &seed, 1), out, 74);
        memcpy(out + 74, &crc, 4);
    }

    OVERLAPPED ov{};
    ov.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ov.hEvent) return false;
    DWORD written = 0;
    bool ok = WriteFile(dev, out, length, nullptr, &ov)  GetLastError() == ERROR_IO_PENDING;
    if (ok) {
        if (WaitForSingleObject(ov.hEvent, 500) != WAIT_OBJECT_0) CancelIo(dev);
        ok = GetOverlappedResult(dev, &ov, &written, TRUE);
    }
    CloseHandle(ov.hEvent);
    return ok;
}

void SetLight(HANDLE dev, bool usb, COLORREF color) {
    PHIDP_PREPARSED_DATA prep = nullptr;
    if (!HidD_GetPreparsedData(dev, &prep)) return;
    HIDP_CAPS caps{};
    NTSTATUS ok = HidP_GetCaps(prep, &caps);
    HidD_FreePreparsedData(prep);
    if (ok != HIDP_STATUS_SUCCESS) return;

    if (!g_lightSetupDone) {
        g_lightSetupDone = WriteLight(dev, usb, caps.OutputReportByteLength, 0, true);
    }
    bool sent = WriteLight(dev, usb, caps.OutputReportByteLength, color, false);
    Wh_Log(LLight %u,%u,%u sent=%d, GetRValue(color), GetGValue(color),
           GetBValue(color), sent);
}

 Color of a small square in the middle of the main monitor.
bool ScreenColor(COLORREF color) {
    constexpr int N = 40;   square size in pixels
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = N;
    bi.bmiHeader.biHeight = -N;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;

    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    void bits = nullptr;
    HBITMAP bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    bool ok = false;
    if (mem && bmp) {
        HGDIOBJ old = SelectObject(mem, bmp);
        ok = BitBlt(mem, 0, 0, N, N, screen, (GetSystemMetrics(SM_CXSCREEN) - N)  2,
                    (GetSystemMetrics(SM_CYSCREEN) - N)  2, SRCCOPY);
        GdiFlush();
        if (ok) {
            const BYTE px = static_castconst BYTE(bits);
            unsigned int sum[3] = {};
            for (int i = 0; i  N  N; i++, px += 4) {
                for (int c = 0; c  3; c++) sum[c] += px[c];
            }
            int level = Wh_GetIntSetting(LlightbarBrightness);
            if (level = 0  level  100) level = 100;
             Monitors apply a gamma curve and LEDs don't, so correct for it.
             Without this, colors look pale and similar to each other.
            auto led = [&](unsigned int total) {
                double v = total  (255.0  N  N);
                return static_castint(pow(v, 2.2)  255  level  100 + 0.5);
            };
            color = RGB(led(sum[2]), led(sum[1]), led(sum[0]));
        }
        SelectObject(mem, old);
    }
    if (bmp) DeleteObject(bmp);
    if (mem) DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    return ok;
}

Status QueryController(bool routed = nullptr, const COLORREF light = nullptr) {
    Status st;
    GUID hidGuid;
    HidD_GetHidGuid(&hidGuid);
    HDEVINFO devs = SetupDiGetClassDevsW(&hidGuid, nullptr, nullptr,
                                         DIGCF_PRESENT  DIGCF_DEVICEINTERFACE);
    if (devs == INVALID_HANDLE_VALUE) return st;

    SP_DEVICE_INTERFACE_DATA ifData{};
    ifData.cbSize = sizeof(ifData);
    for (DWORD i = 0; st.percent  0 &&
         SetupDiEnumDeviceInterfaces(devs, nullptr, &hidGuid, i, &ifData); i++) {
        BYTE storage[2048] = {};
        auto detail = reinterpret_castSP_DEVICE_INTERFACE_DETAIL_DATA_W(storage);
        detail-cbSize = sizeof(detail);
        if (!SetupDiGetDeviceInterfaceDetailW(devs, &ifData, detail,
                                              sizeof(storage), nullptr, nullptr)) continue;

        HANDLE dev = CreateFileW(detail-DevicePath, GENERIC_READ  GENERIC_WRITE,
                                 FILE_SHARE_READ  FILE_SHARE_WRITE, nullptr,
                                 OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
        if (dev == INVALID_HANDLE_VALUE) continue;

        HIDD_ATTRIBUTES attr{};
        attr.Size = sizeof(attr);
         Sony DualSense (0CE6) and DualSense Edge (0DF2)
        if (HidD_GetAttributes(dev, &attr) && attr.VendorID == 0x054C &&
            (attr.ProductID == 0x0CE6  attr.ProductID == 0x0DF2)) {
            st.connected = true;
            ReadBattery(dev, &st);
            if (routed && st.usb) routed = RouteAudioToJack(dev);
            if (light) SetLight(dev, st.usb, light);
        }
        CloseHandle(dev);
    }
    SetupDiDestroyDeviceInfoList(devs);
    return st;
}

LRESULT CALLBACK PopupProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_LBUTTONUP) {
        ShowWindow(hwnd, SW_HIDE);
        return 0;
    }
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        RECT rc;
        GetClientRect(hwnd, &rc);
        int dpi = GetDpiForWindow(hwnd);

        HBRUSH back = CreateSolidBrush(RGB(32, 32, 32));
        FillRect(dc, &rc, back);
        DeleteObject(back);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));

        bool multi = wcschr(g_body, L'n') != nullptr;
        auto draw = [&](const WCHAR text, int points, int weight, int top, int bottom,
                        UINT flags) {
            HFONT font = CreateFontW(-MulDiv(points, dpi, 72), 0, 0, 0, weight,
                                     FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0,
                                     CLEARTYPE_QUALITY, 0, LSegoe UI);
            HGDIOBJ old = SelectObject(dc, font);
            RECT line = {MulDiv(16, dpi, 96), MulDiv(top, dpi, 96),
                         rc.right - MulDiv(16, dpi, 96), MulDiv(bottom, dpi, 96)};
            DrawTextW(dc, text, -1, &line,
                      flags  DT_NOPREFIX);
            SelectObject(dc, old);
            DeleteObject(font);
        };
        UINT one = DT_SINGLELINE  DT_VCENTER  DT_END_ELLIPSIS;
        draw(g_title, 11, FW_NORMAL, 10, 36, one);
        if (multi) {
            draw(g_body, 10, FW_NORMAL, 42, 190, DT_WORDBREAK);
        } else {
            draw(g_body, wcslen(g_body)  10  14  22, FW_SEMIBOLD, 36, 82, one);
        }
        EndPaint(hwnd, &ps);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void ShowPopup(HWND owner, const WCHAR title, const WCHAR body) {
    wcsncpy_s(g_title, title, _TRUNCATE);
    wcsncpy_s(g_body, body, _TRUNCATE);

    if (!g_popup) {
        WNDCLASSW wc{};
        wc.lpfnWndProc = PopupProc;
        wc.lpszClassName = LWhPs5PopupClass;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        RegisterClassW(&wc);
        g_popup = CreateWindowExW(WS_EX_TOPMOST  WS_EX_TOOLWINDOW  WS_EX_NOACTIVATE,
                                  wc.lpszClassName, L, WS_POPUP, 0, 0, 0, 0,
                                  nullptr, nullptr, wc.hInstance, nullptr);
    }
    if (!g_popup) return;

     Bottom-right corner, above the taskbar
    RECT work{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    int dpi = GetDpiForWindow(g_popup);
    bool multi = wcschr(body, L'n') != nullptr;
    int w = MulDiv(multi  420  300, dpi, 96);
    int h = MulDiv(multi  200  92, dpi, 96);
    int gap = MulDiv(16, dpi, 96);
    SetWindowPos(g_popup, HWND_TOPMOST, work.right - w - gap, work.bottom - h - gap,
                 w, h, SWP_NOACTIVATE  SWP_SHOWWINDOW);
    InvalidateRect(g_popup, nullptr, TRUE);

    int seconds = Wh_GetIntSetting(LdurationSeconds);
    if (seconds = 0) seconds = 5;
    if (seconds  60) seconds = 60;
    if (multi && seconds  15) seconds = 15;   time to read the audio check
    SetTimer(owner, kHideTimer, seconds  1000, nullptr);
    Wh_Log(L%ls  %ls  %d seconds, title, body, seconds);
}

void Report(HWND hwnd, const Status& st, const WCHAR event = nullptr) {
    PCWSTR setting = Wh_GetStringSetting(LlabelName);
    PCWSTR label = setting  setting  LPS5 Controller;

    int percent = st.percent;

    WCHAR title[192];
    swprintf_s(title, L%.100ls %ls, label,
               event  event  st.connected  Lconnected  Ldisconnected);

    WCHAR body[32];
    if (!st.connected) {
        wcscpy_s(body, LController is disconnected);   never a battery level
    } else if (percent = 0) {
        swprintf_s(body, L%d%%, percent);
    } else {
        wcscpy_s(body, L--%);
    }
    ShowPopup(hwnd, title, body);
    Wh_FreeStringSetting(setting);
}

 Reads the controller and notifies on connect, disconnect, plug-in or unplug.
void CheckForChange(HWND hwnd) {
    Status st = QueryController();

    if (!st.connected) {
         Switching from Bluetooth to USB can drop the controller briefly,
         so wait for two misses in a row before calling it disconnected.
        if (g_wasConnected && ++g_misses = 2) {
            Report(hwnd, st);
            g_wasConnected = false;
            g_wasPlugged = false;
            g_lastPercent = -1;
            g_lightSetupDone = false;
        }
        return;
    }
    g_misses = 0;

    bool readOk = st.percent = 0;
    if (readOk && st.plugged && !g_wasPlugged) {
        Report(hwnd, st, Lcharging);
    } else if (readOk && !st.plugged && g_wasPlugged) {
        Report(hwnd, st, Lunplugged);
    } else if (!g_wasConnected) {
        Report(hwnd, st);
    }
    g_wasConnected = true;
    if (readOk) {
        g_wasPlugged = st.plugged;
        g_lastPercent = st.percent;
    }
}

struct AudioInfo {
    bool found = false;
    bool isDefault = false;
    bool muted = false;
    int volume = 0;
};

 Looks for the controller among the active Windows playback devices.
AudioInfo QueryAudio() {
    AudioInfo info;
    IMMDeviceEnumerator devices = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                __uuidof(IMMDeviceEnumerator),
                                reinterpret_castvoid(&devices)))) return info;

    LPWSTR defaultId = nullptr;
    IMMDevice def = nullptr;
    if (SUCCEEDED(devices-GetDefaultAudioEndpoint(eRender, eConsole, &def))) {
        def-GetId(&defaultId);
        def-Release();
    }

    const PROPERTYKEY nameKey = {{0xa45c254e, 0xdf1c, 0x4efd,
        {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};
    IMMDeviceCollection list = nullptr;
    UINT count = 0;
    if (SUCCEEDED(devices-EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &list))) {
        list-GetCount(&count);
    }
    for (UINT i = 0; i  count && !info.found; i++) {
        IMMDevice dev = nullptr;
        if (FAILED(list-Item(i, &dev))) continue;
        IPropertyStore props = nullptr;
        if (SUCCEEDED(dev-OpenPropertyStore(STGM_READ, &props))) {
            PROPVARIANT name;
            PropVariantInit(&name);
            if (SUCCEEDED(props-GetValue(nameKey, &name)) && name.vt == VT_LPWSTR &&
                (wcsstr(name.pwszVal, LWireless Controller) 
                 wcsstr(name.pwszVal, LDualSense))) {
                info.found = true;
                LPWSTR id = nullptr;
                if (SUCCEEDED(dev-GetId(&id))) {
                    info.isDefault = defaultId && !wcscmp(id, defaultId);
                    CoTaskMemFree(id);
                }
                IAudioEndpointVolume vol = nullptr;
                if (SUCCEEDED(dev-Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL,
                                            nullptr, reinterpret_castvoid(&vol)))) {
                    BOOL mute = FALSE;
                    float level = 0;
                    vol-GetMute(&mute);
                    vol-GetMasterVolumeLevelScalar(&level);
                    info.muted = mute;
                    info.volume = static_castint(level  100 + 0.5f);
                    vol-Release();
                }
            }
            PropVariantClear(&name);
            props-Release();
        }
        dev-Release();
    }
    if (list) list-Release();
    if (defaultId) CoTaskMemFree(defaultId);
    devices-Release();
    return info;
}

void CheckAudio(HWND hwnd) {
    bool routed = false;
    Status st = QueryController(&routed);
    WCHAR text[256];
    if (!st.connected) {
        wcscpy_s(text, LController not found.nConnect it with a USB data cable.);
    } else if (!st.usb) {
        wcscpy_s(text, LConnected by Bluetooth.nThe headphone jack only works over USB on a PC. 
                       LPlug in a USB data cable.);
    } else {
        AudioInfo a = QueryAudio();
        const WCHAR fix =
            !a.found  LEnable the controller under Sound settings  All sound devices.
             !a.isDefault  LSelect Wireless Controller as the sound output.
             (a.muted  a.volume == 0)  LUnmute it and turn the volume up.
             st.percent = 0 && !st.headphones  LPush the headphone plug fully in.
             routed  LSent full volume to the jack. Play a test sound now.
             LCould not send the jack command. Close SteamDSX and retry.;
        swprintf_s(text, LUSB yes   Headphones %lsnAudio device %lsn
                         LDefault %ls   Volume %d%%%lsn%ls,
                   st.percent  0  Lunknown  st.headphones  Lyes  Lno,
                   a.found  Lfound  Lmissing, a.isDefault  Lyes  Lno,
                   a.volume, a.muted  L (muted)  L, fix);
    }
    ShowPopup(hwnd, LController audio check, text);
}

void ApplyHotkey(HWND hwnd, int id, PCWSTR settingName) {
    UnregisterHotKey(hwnd, id);

    PCWSTR setting = Wh_GetStringSetting(settingName);
    WCHAR text[128];
    wcsncpy_s(text, setting, _TRUNCATE);
    Wh_FreeStringSetting(setting);

    UINT mods = MOD_NOREPEAT;
    UINT vk = 0;
    WCHAR ctx = nullptr;
    for (WCHAR t = wcstok_s(text, L+ , &ctx); t; t = wcstok_s(nullptr, L+ , &ctx)) {
        int f = (towupper(t[0]) == L'F')  _wtoi(t + 1)  0;
        if (!_wcsicmp(t, LCTRL)) mods = MOD_CONTROL;
        else if (!_wcsicmp(t, LSHIFT)) mods = MOD_SHIFT;
        else if (!_wcsicmp(t, LALT)) mods = MOD_ALT;
        else if (!_wcsicmp(t, LWIN)) mods = MOD_WIN;
        else if (f = 1 && f = 24) vk = VK_F1 + f - 1;
        else if (!t[1] && iswalnum(t[0])) vk = towupper(t[0]);
    }
    if (!vk) return;   empty or unrecognized shortcut

    BOOL ok = RegisterHotKey(hwnd, id, mods, vk);
    Wh_Log(LRegisterHotKey vk=0x%X mods=0x%X ok=%d, vk, mods, ok);
}

void UpdateLight() {
    COLORREF color;
    if (g_wasConnected && ScreenColor(&color)) QueryController(nullptr, &color);
}

 Starts or stops the screen matching according to the settings.
void ApplyLight(HWND hwnd) {
    KillTimer(hwnd, kLightTimer);
    if (Wh_GetIntSetting(LlightbarSync)) {
        int seconds = Wh_GetIntSetting(LlightbarSeconds);
        if (seconds  1) seconds = 5;
        if (seconds  3600) seconds = 3600;
        g_lightOn = true;
        SetTimer(hwnd, kLightTimer, seconds  1000, nullptr);
        UpdateLight();
    } else if (g_lightOn) {
        g_lightOn = false;
        COLORREF blue = RGB(0, 0, 255);   back to a plain blue light
        QueryController(nullptr, &blue);
    }
}

 Draws the number as a small icon with a transparent background.
HICON MakeNumberIcon(int number, bool darkText) {
    int size = GetSystemMetricsForDpi(SM_CXSMICON, GetDpiForSystem());
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;

    void bits = nullptr;
    HDC dc = CreateCompatibleDC(nullptr);
    HBITMAP color = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HBITMAP mask = CreateBitmap(size, size, 1, 1, nullptr);
    HICON icon = nullptr;
    if (dc && color && mask) {
        HGDIOBJ oldBmp = SelectObject(dc, color);
        HFONT font = CreateFontW(-(number = 100  size  10  16  size  14  16),
                                 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                 DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0,
                                 LSegoe UI);
        HGDIOBJ oldFont = SelectObject(dc, font);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));
        WCHAR text[8];
        swprintf_s(text, L%d, number);
        RECT rc = {0, 0, size, size};
        DrawTextW(dc, text, -1, &rc, DT_SINGLELINE  DT_CENTER  DT_VCENTER  DT_NOCLIP);
        GdiFlush();

        BYTE px = static_castBYTE(bits);
        for (int i = 0; i  size  size; i++, px += 4) {
            BYTE coverage = px[1];
            px[0] = px[1] = px[2] = darkText  0  255;
            px[3] = coverage;
        }
        SelectObject(dc, oldFont);
        SelectObject(dc, oldBmp);
        DeleteObject(font);

        ICONINFO info{};
        info.fIcon = TRUE;
        info.hbmColor = color;
        info.hbmMask = mask;
        icon = CreateIconIndirect(&info);
    }
    if (color) DeleteObject(color);
    if (mask) DeleteObject(mask);
    if (dc) DeleteDC(dc);
    return icon;
}

 Adds, updates or removes the battery number in the taskbar.
void UpdateTray(HWND hwnd) {
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd = hwnd;
    nid.uID = kTrayIconId;

    if (!Wh_GetIntSetting(LshowInTaskbar)  !g_wasConnected  g_lastPercent  0) {
        if (g_trayState = 0) Shell_NotifyIconW(NIM_DELETE, &nid);
        g_trayState = -1;
        return;
    }

    DWORD light = 0, bytes = sizeof(light);
    RegGetValueW(HKEY_CURRENT_USER,
                 LSoftwareMicrosoftWindowsCurrentVersionThemesPersonalize,
                 LSystemUsesLightTheme, RRF_RT_REG_DWORD, nullptr, &light, &bytes);
    int state = g_lastPercent  2 + (light  1  0);
    if (state == g_trayState) return;

    nid.uFlags = NIF_ICON  NIF_TIP;
    nid.hIcon = MakeNumberIcon(g_lastPercent, light != 0);
    swprintf_s(nid.szTip, LPS5 Controller battery %d%%, g_lastPercent);
    if (nid.hIcon) {
        if (Shell_NotifyIconW(NIM_MODIFY, &nid)  Shell_NotifyIconW(NIM_ADD, &nid)) {
            g_trayState = state;
        }
        DestroyIcon(nid.hIcon);
    }
}

void ApplyHotkeys(HWND hwnd) {
    ApplyHotkey(hwnd, kHotkeyId, LstatusHotkey);
    ApplyHotkey(hwnd, kAudioHotkeyId, LaudioHotkey);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_HOTKEY {
            if (wParam == kAudioHotkeyId) {
                CheckAudio(hwnd);
                return 0;
            }
            Status st = QueryController();
            if (st.percent = 0) g_lastPercent = st.percent;
            Report(hwnd, st);
            UpdateTray(hwnd);
            return 0;
        }
        case WM_APP_RELOAD
            ApplyHotkeys(hwnd);
            ApplyLight(hwnd);
            UpdateTray(hwnd);
            return 0;
        case WM_DEVICECHANGE
            if (wParam == DBT_DEVICEARRIVAL  wParam == DBT_DEVICEREMOVECOMPLETE) {
                SetTimer(hwnd, kDeviceTimer, 2000, nullptr);   let it settle
            }
            return TRUE;
        case WM_TIMER
            if (wParam == kHideTimer) {
                KillTimer(hwnd, kHideTimer);
                ShowWindow(g_popup, SW_HIDE);
            } else if (wParam == kLightTimer) {
                UpdateLight();
            } else {
                if (wParam == kDeviceTimer) KillTimer(hwnd, kDeviceTimer);
                CheckForChange(hwnd);
                UpdateTray(hwnd);
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI WorkerMain(LPVOID) {
     Several explorer.exe processes may load the mod; only one should run it.
    HANDLE mutex = CreateMutexW(nullptr, FALSE, LLocalWhPs5BatteryNotify);
    if (!mutex) return 0;
    HANDLE waits[] = {g_stopEvent, mutex};
    DWORD r = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
    if (r != WAIT_OBJECT_0 + 1 && r != WAIT_ABANDONED_0 + 1) {
        CloseHandle(mutex);
        return 0;
    }

    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.lpszClassName = LWhPs5WatcherClass;
    wc.hInstance = GetModuleHandleW(nullptr);
    RegisterClassW(&wc);
    HWND hwnd = CreateWindowExW(0, wc.lpszClassName, L, 0, 0, 0, 0, 0,
                                HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
    if (hwnd) {
        DEV_BROADCAST_DEVICEINTERFACE_W filter{};
        filter.dbcc_size = sizeof(filter);
        filter.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
        HidD_GetHidGuid(&filter.dbcc_classguid);
        HDEVNOTIFY notify = RegisterDeviceNotificationW(hwnd, &filter,
                                                        DEVICE_NOTIFY_WINDOW_HANDLE);
        g_hwnd = hwnd;
        ApplyHotkeys(hwnd);
        CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        Status first = QueryController();
        g_wasConnected = first.connected;
        g_lastPercent = first.percent;
        g_wasPlugged = first.plugged;
        SetTimer(hwnd, kPollTimer, 3000, nullptr);   detects the charger
        ApplyLight(hwnd);
        UpdateTray(hwnd);

        MSG msg;
        while (MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, INFINITE,
                                         QS_ALLINPUT) == WAIT_OBJECT_0 + 1) {
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                DispatchMessageW(&msg);
            }
        }

        g_hwnd = nullptr;
        UnregisterHotKey(hwnd, kHotkeyId);
        UnregisterHotKey(hwnd, kAudioHotkeyId);
        CoUninitialize();
        if (notify) UnregisterDeviceNotification(notify);
        NOTIFYICONDATAW nid{};
        nid.cbSize = sizeof(nid);
        nid.hWnd = hwnd;
        nid.uID = kTrayIconId;
        Shell_NotifyIconW(NIM_DELETE, &nid);
        g_trayState = -1;
        DestroyWindow(hwnd);
        if (g_popup) {
            DestroyWindow(g_popup);
            g_popup = nullptr;
            UnregisterClassW(LWhPs5PopupClass, wc.hInstance);
        }
    }
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    ReleaseMutex(mutex);
    CloseHandle(mutex);
    return 0;
}
}   namespace

BOOL Wh_ModInit() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) return FALSE;
    g_thread = CreateThread(nullptr, 0, WorkerMain, nullptr, 0, nullptr);
    if (!g_thread) {
        CloseHandle(g_stopEvent);
        return FALSE;
    }
    return TRUE;
}

void Wh_ModUninit() {
    SetEvent(g_stopEvent);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    CloseHandle(g_stopEvent);
}

void Wh_ModSettingsChanged() {
    HWND hwnd = g_hwnd;
    if (hwnd) PostMessageW(hwnd, WM_APP_RELOAD, 0, 0);
}
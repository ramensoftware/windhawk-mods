// ==WindhawkMod==
// @id              duck-island
// @name            DuckIsland
// @description     A pixel duck with a native Windows quick settings panel.
// @description:ru-RU Уточка следит за курсором. Нажмите на неё, чтобы открыть быстрые настройки.
// @version         1.2.0
// @author          ggglebgrom-ai
// @github          https://github.com/ggglebgrom-ai
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -mcx16 -lgdi32 -luser32 -ldwmapi -lole32 -loleaut32 -luuid -lruntimeobject -ld2d1 -ldwrite -lpdh -ladvapi32 -lshell32 -lpropsys
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# DuckIsland

A small pixel duck watches your pointer from the top of the screen. Click the
duck to open quick settings. Click it again, click outside, or press Esc to
close the panel. The rest of the island lets clicks through.

The panel shows the local time and date, audio output and volume, media
controls, and CPU, GPU and memory usage. Click the output name to choose
another device. The tiles control Wi-Fi, Bluetooth, Do Not Disturb, Night light
and the Windows theme. If a control is unavailable, the mod can open the
corresponding page in Windows Settings.

Designed for Windows 11 x64. The panel and mod settings are in Russian.
The mod runs in the desktop shell instance of Explorer. Some controls use
undocumented Windows interfaces and may behave differently on other builds.

Monitor 0 follows the primary display. Use the DISPLAY number to choose a
specific monitor. Negative vertical offsets anchor the duck to the bottom.
Disable the background to show only the duck, or set the blink interval to
zero to stop blinking. Full-screen hiding also applies to videos and browsers.

## По-русски

Уточка живёт у верхнего края экрана. Нажатие на уточку открывает быстрые настройки.
Вверху меню показаны местное время и дата.
Повторное нажатие, щелчок снаружи или Esc закрывают меню. Для выбора
аудиовыхода нажмите на его название. Колёсико прокручивает список устройств.
Все размеры и смещения задаются для масштаба 100%. Физические пиксели спрайта
всегда целые. Панель при необходимости увеличивается, чтобы вместить утку.

Монитор 0 всегда означает основной. Номера остальных экранов соответствуют
именам DISPLAY1, DISPLAY2 и т. д. Если дисплей отключён, используется основной.

Автоскрытие работает для активных полноэкранных окон, включая игры без рамки,
видеоплееры и браузеры. Для изменения параметров откройте настройки мода.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- DuckSize: 48
  $name: Размер уточки
  $description: Высота от 24 до 144. Округляется до целого масштаба спрайта 26 × 24.
- PanelWidth: 144
  $name: Ширина панели
  $description: От 48 до 640.
- PanelHeight: 62
  $name: Высота панели
  $description: От 32 до 256.
- PanelColor: "#000000"
  $name: Цвет панели
  $description: 'Формат #RRGGBB, например #182433.'
- Opacity: 100
  $name: Непрозрачность панели, %
  $description: От 0 до 100. На уточку не влияет.
- Background: true
  $name: Показывать панель и тень
- Monitor: 0
  $name: Монитор
  $description: 0 — основной, 1 — DISPLAY1, 2 — DISPLAY2 и так далее.
- OffsetX: 0
  $name: Смещение от центра по горизонтали
  $description: Отрицательные значения сдвигают островок влево, положительные вправо.
- OffsetY: 12
  $name: Отступ от верхнего края
  $description: При отрицательном значении отсчёт идёт от нижнего края.
- BlinkSeconds: 4
  $name: Средний интервал между морганиями, с
  $description: От 1 до 60. Значение 0 отключает моргание.
- Sensitivity: 100
  $name: Чувствительность поворота головы, %
  $description: От 20 до 300. Чем выше значение, тем раньше уточка поворачивает голову.
- HideFullscreen: true
  $name: Скрывать в полноэкранных играх и приложениях
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cwchar>
#include <memory>
#include <new>
#include <inspectable.h>
#include <roapi.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <functiondiscoverykeys_devpkey.h>
#include <propvarutil.h>
#include <pdh.h>
#include <pdhmsg.h>
#include <d2d1.h>
#include <dwrite.h>
#include <shellapi.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Devices.Radios.h>
#include <winrt/Windows.Media.Control.h>
#include <array>
#include <string>
#include <vector>
#include <map>
#include <mutex>
#include <deque>
#include <atomic>

namespace duck {
using Pixel = uint32_t;
using std::clamp;
constexpr int W = 26, H = 24;
constexpr wchar_t ClassName[] = L"Windhawk.DuckIsland.1";
struct Settings {
    int size, width, height, opacity, monitor, x, y, blink, sensitivity;
    bool background, hide;
    Pixel color;
};

Pixel parseColor(PCWSTR s) {
    if (!s) return 0;
    if (*s == L'#') ++s;
    if (wcslen(s) != 6 || wcsspn(s, L"0123456789abcdefABCDEF") != 6) return 0;
    return wcstoul(s, nullptr, 16);
}

Settings readSettings() {
    PCWSTR color = Wh_GetStringSetting(L"PanelColor");
    Pixel rgb = parseColor(color);
    Wh_FreeStringSetting(color);
    return {
        clamp(Wh_GetIntSetting(L"DuckSize"), 24, 144),
        clamp(Wh_GetIntSetting(L"PanelWidth"), 48, 640),
        clamp(Wh_GetIntSetting(L"PanelHeight"), 32, 256),
        clamp(Wh_GetIntSetting(L"Opacity"), 0, 100),
        clamp(Wh_GetIntSetting(L"Monitor"), 0, 9999),
        clamp(Wh_GetIntSetting(L"OffsetX"), -65535, 65535),
        clamp(Wh_GetIntSetting(L"OffsetY"), -65535, 65535),
        clamp(Wh_GetIntSetting(L"BlinkSeconds"), 0, 60),
        clamp(Wh_GetIntSetting(L"Sensitivity"), 20, 300),
        Wh_GetIntSetting(L"Background") != 0,
        Wh_GetIntSetting(L"HideFullscreen") != 0, rgb};
}

// Rows are drawn back to front. The breast, wings and feet never move.
constexpr const char* Body[] = {
    ".......gggggggggggg.......",
    ".....gggggggggggggggg.....",
    "....gyyooooooooooooyyg....",
    "...gyyyggyyyyyyyyggyyyg...",
    "..gyyyygyyccccccyygyyyyg..",
    "..gyyygyccccccccccygyyyg..",
    "..gyyggccccccccccccggyyg..",
    "...gggyyccccccccccyyggg...",
    ".....ogyyyyyyyyyyyygo.....",
    ".....bbooggggggggoobb.....",
    "......bbbb......bbbb......"
};
constexpr const char* Head[] = {
    "........yy..y.......",
    ".........yyyyy......",
    "......yyyyyyyyy.....",
    "....yyhhhhyyyyyy....",
    "...yyhhhyyyyyyyyy...",
    "..yyhhyyyyyyyyyyyy..",
    ".yyhhyyyyyyyyyyyyyy.",
    ".yyhyyyyyyyyyyyyyyy.",
    "yyyyyyyyyyyyyyyyyyyg",
    "yyyyyyyyyyyyyyyyyyyg",
    "yyyyyyyyyyyyyyyyyyyg",
    "yyyyyyyyyyyyyyyyyyyg",
    "gyyyyyyyyyyyyyyyyygg",
    ".gyyyyyyyyyyyyyyygg.",
    "..ggyyyyyyyyyyyggg..",
    "....gggggggggggg...."
};
constexpr Pixel ink(char c) {
    switch (c) {
        case 'h': return 0xFFFFF6A2;
        case 'c': return 0xFFFFF0A0;
        case 'y': return 0xFFFFDF3B;
        case 'g': return 0xFFFFB523;
        case 'o': return 0xFFF18B16;
        case 'b': return 0xFFFF8121;
        case 's': return 0xFFFFA52B;
        case 'd': return 0xFFD95616;
        case 'p': return 0xFFFF9959;
        case 'k': return 0xFF21150F;
        case 'w': return 0xFFFFFFFF;
        default: return 0;
    }
}

struct Pose {
    int x, y, lid;
    bool operator==(const Pose&) const = default;
};

struct Sprite {
    Pixel pixels[H][W]{};
    void line(int x, int y, const char* row) {
        for (; *row; ++row, ++x)
            if (*row != '.' && unsigned(x) < W && unsigned(y) < H)
                pixels[y][x] = ink(*row);
    }
    void eye(int x, int y, int lid, bool narrow, int gaze, int pitch) {
        if (lid == 2) {
            line(x, y+2, narrow ? "kk" : "kkk");
        } else {
            if (!lid) line(x, y, narrow ? "kk" : "kkk");
            line(x, y+1, narrow ? "kk" : "kkk");
            line(x, y+2, narrow ? "kk" : "kkk");
            if (!lid) {
                line(x, y+3, narrow ? "kk" : "kkk");
                line(x + (narrow ? (gaze < 0) : 1), y+1+(pitch >= 2), "w");
            }
        }
    }
    explicit Sprite(Pose pose) {
        for (int i = 0; i < 11; ++i) line(0, 13+i, Body[i]);
        const int u = pose.x, v = pose.y; // -6..6 and -4..4
        const int hx = 3 + int(std::round(u / 3.0));
        const int hy = v >= 2 ? 2 : (v <= -2 ? 0 : 1);
        for (int i = 0; i < 16; ++i) line(hx, hy+i, Head[i]);
        const int eyeY = hy + 8 + int(std::round(v / 3.0));
        const int left = hx + 4 + int(std::round(u * (u < 0 ? .40 : .70)));
        const int right = hx + 13 + int(std::round(u * (u > 0 ? .40 : .70)));
        if (u > -4) line(left-1, eyeY+4, "ppp");
        if (u < 4) line(right+1, eyeY+4, "ppp");
        eye(left, eyeY, pose.lid, u <= -4, u, v);
        eye(right + (u >= 4), eyeY, pose.lid, u >= 4, u, v);
        const int bx = hx + 6 + u, by = hy + 11 + int(std::round(v * .5));
        line(bx, by, "..ssss..");
        line(bx, by+1, "bbbbbbbb");
        line(bx, by+2, ".dddddd.");
    }
};

// Circular response with a short upward range so even the thin strip
// above a top-aligned island is useful. Hysteresis prevents pixel chatter.
struct Gaze {
    double x = 0, y = 0;
    int ix = 0, iy = 0;
    static int quantize(double value, int old) {
        return std::abs(value-old) < .60 ? old : clamp(int(std::round(value)),old-1,old+1);
    }
    bool advance(double dx, double dy, double radius, double elapsed) {
        dy *= dy < 0 ? 5.0 : .78;
        const double scale = std::max(radius, std::sqrt(dx*dx+dy*dy));
        const double tx = dx * 6 / scale, ty = dy * 4 / scale;
        const double blend = 1 - std::exp(-std::min(elapsed, 32.) / 56.);
        x += clamp((tx-x)*blend, -1., 1.);
        y += clamp((ty-y)*blend, -1., 1.);
        ix = quantize(x, ix);
        iy = quantize(y, iy);
        return std::abs(tx-x) > .01 || std::abs(ty-y) > .01;
    }
};

struct Blink {
    uint32_t seed = GetTickCount() ^ (GetCurrentThreadId() << 8) ^ 0xACED1234;
    ULONGLONG next = 0;
    int phase = 0;
    void reset(ULONGLONG now, int seconds) {
        phase = 0;
        seed = 1664525u * seed + 1013904223u;
        next = now + seconds * (550 + (seed >> 16) % 901);
    }
    int advance(ULONGLONG now, int seconds) {
        if (!seconds) return 0;
        if (now >= next) {
            if (++phase == 4) reset(now, seconds);
            else next = now + (phase == 2 ? 72 : 32);
        }
        return phase == 3 ? 1 : phase;
    }
};

struct Display {
    RECT bounds{};
    int number;
    static BOOL CALLBACK find(HMONITOR monitor, HDC, LPRECT, LPARAM param) {
        auto& self = *reinterpret_cast<Display*>(param);
        MONITORINFOEXW info{};
        info.cbSize = sizeof(info);
        if (!GetMonitorInfoW(monitor, &info)) return TRUE;
        if (info.dwFlags & MONITORINFOF_PRIMARY) self.bounds = info.rcMonitor;
        if (self.number && wcslen(info.szDevice) > 11 &&
            _wtoi(info.szDevice + 11) == self.number) {
            self.bounds = info.rcMonitor;
            return FALSE;
        }
        return TRUE;
    }
    explicit Display(int number) : number(number) {
        EnumDisplayMonitors(nullptr, nullptr, find, reinterpret_cast<LPARAM>(this));
    }
};

struct Layout {
    POINT origin, center;
    SIZE size;
    int scale, dpi, width, height, margin;
    Layout(const Settings& s, RECT bounds, int dpi) : dpi(dpi) {
        auto dp = [dpi](int value) { return MulDiv(value, dpi, 96); };
        const int sw = bounds.right - bounds.left, sh = bounds.bottom - bounds.top;
        scale = clamp(MulDiv(s.size, dpi, H*96), 1, std::max(1, std::min(sw/W, sh/H)));
        const bool panel = s.background && s.opacity;
        width = panel ? std::min(sw, std::max(dp(s.width), W*scale+dp(18))) : W*scale;
        height = panel ? std::min(sh, std::max(dp(s.height), H*scale+dp(10))) : H*scale;
        const int x = clamp((sw-width)/2 + dp(s.x), 0, std::max(0,sw-width));
        const int y = clamp((s.y < 0 ? sh-height : 0) + dp(s.y), 0, std::max(0,sh-height));
        margin = panel ? dp(12) : 0;
        origin = {bounds.left+x-margin, bounds.top+y-margin};
        center = {bounds.left+x+width/2, bounds.top+y+height/2};
        size = {width+2*margin, height+2*margin};
    }
};

// A premultiplied BGRA DIB plus a static copy of the capsule and shadow.
// Only the sprite rectangle is restored on a pose change.
struct Surface {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ original = nullptr;
    Pixel* bits = nullptr;
    std::unique_ptr<Pixel[]> backdrop;
    ~Surface() {
        if (original) SelectObject(dc, original);
        if (bitmap) DeleteObject(bitmap);
        if (dc) DeleteDC(dc);
    }
    static double distance(double x, double y, int w, int h) {
        double r = std::min(w,h)*.5;
        double dx = std::max(0., std::abs(x)-(w*.5-r));
        double dy = std::max(0., std::abs(y)-(h*.5-r));
        return std::sqrt(dx*dx+dy*dy)-r;
    }
    bool create(const Layout& l, const Settings& s) {
        const int w = l.size.cx, h = l.size.cy;
        BITMAPINFO info{};
        auto& header = info.bmiHeader;
        header.biSize = sizeof(header);
        header.biWidth = w;
        header.biHeight = -h;
        header.biPlanes = 1;
        header.biBitCount = 32;
        header.biCompression = BI_RGB;
        dc = CreateCompatibleDC(nullptr);
        if (!dc) return false;
        void* data = nullptr;
        bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &data, nullptr, 0);
        if (!bitmap || !data) return false;
        bits = static_cast<Pixel*>(data);
        original = SelectObject(dc, bitmap);
        if (!original) return false;
        backdrop.reset(new(std::nothrow) Pixel[size_t(w)*h]{});
        if (!backdrop) return false;
        if (l.margin) {
            const double sigma = l.dpi / 96. * 3.2;
            for (int j=0; j<h; ++j) for (int i=0; i<w; ++i) {
                double x = i+.5-w*.5, y = j+.5-h*.5;
                double d = distance(x,y,l.width,l.height);
                double t = std::max(0., distance(x,y-sigma,l.width,l.height)/sigma);
                double cover = clamp(.5-d, 0., 1.);
                int a = int(255.*s.opacity/100.*cover+.5);
                int alpha = a + int((255-a)*.30*std::exp(-.5*t*t)*s.opacity/100.+.5);
                auto channel = [&](int shift) {
                    return ((((s.color >> shift) & 255)*a+127)/255) << shift;
                };
                backdrop[j*w+i] = (Pixel(alpha)<<24) | channel(16) | channel(8) | channel(0);
            }
        }
        std::copy_n(backdrop.get(), size_t(w)*h, bits);
        return true;
    }
    void draw(const Layout& l, Pose pose) {
        Sprite sprite(pose);
        const int w = l.size.cx, k = l.scale;
        const int x0 = (w-W*k)/2, y0 = (l.size.cy-H*k)/2;
        for (int y=0; y<H*k; ++y) {
            int offset = (y+y0)*w+x0;
            auto row = sprite.pixels[y/k];
            for (int x=0; x<W; ++x, offset+=k) {
                if (row[x]) std::fill_n(bits+offset, k, row[x]);
                else std::copy_n(backdrop.get()+offset, k, bits+offset);
            }
        }
    }
    bool present(HWND hwnd, Layout& l) {
        POINT src{};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        return UpdateLayeredWindow(hwnd, nullptr, &l.origin, &l.size, dc, &src,
                                   0, &blend, ULW_ALPHA);
    }
};

bool fullscreen(RECT bounds) {
    HWND fg = GetForegroundWindow();
    if (!fg || fg == GetShellWindow() || IsIconic(fg) || !IsWindowVisible(fg))
        return false;
    wchar_t cls[64]{};
    GetClassNameW(fg, cls, 64);
    for (auto ignore : {L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"})
        if (wcscmp(cls, ignore) == 0) return false;
    RECT r{};
    if (FAILED(DwmGetWindowAttribute(fg, DWMWA_EXTENDED_FRAME_BOUNDS, &r, sizeof(r))) &&
        !GetWindowRect(fg, &r)) return false;
    if (IsZoomed(fg) && (GetWindowLongPtrW(fg,GWL_STYLE) & WS_CAPTION) == WS_CAPTION)
        return false;
    return r.left <= bounds.left+1 && r.top <= bounds.top+1 &&
           r.right >= bounds.right-1 && r.bottom >= bounds.bottom-1;
}

HANDLE stopEvent, settingsEvent, worker;
HINSTANCE instance;
constexpr DWORD styles = WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW |
                         WS_EX_NOACTIVATE | WS_EX_TOPMOST;

LRESULT CALLBACK windowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
        case WM_NCHITTEST: return HTTRANSPARENT;
        case WM_DISPLAYCHANGE: case WM_DPICHANGED:
        case WM_DWMCOMPOSITIONCHANGED:
            SetEvent(settingsEvent);
            return 0;
        case WM_CLOSE: return 0;
        case WM_ENDSESSION:
            if (wp) SetEvent(stopEvent);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// BEGIN QUICK
namespace quick {
using winrt::com_ptr;
using std::wstring;
using namespace winrt::Windows::Devices::Radios;
using namespace winrt::Windows::Media::Control;
enum Action { Wifi, Bluetooth, Quiet, Night, Dark, Options, Output, Mute, Volume,
              Prev, Play, Next, Pick, None };
struct Command { Action action; int number = 0; wstring id{}; };
struct Device { wstring id, name; };
struct Data {
    int flags[5]{-1,-1,-1,-1,-1};
    int volume=-1, cpu=-1, gpu=-1, ram=-1;
    bool muted=false, playing=false;
    wstring title, artist, selected;
    std::vector<Device> devices;
    wstring output() const {
        for (auto& d: devices) if (selected==d.id) return d.name;
        return L"Устройства вывода";
    }
};
constexpr UINT refresh = WM_APP + 121, failed = WM_APP + 122;
constexpr PCWSTR uris[] = {L"ms-settings:network-wifi", L"ms-settings:bluetooth",
    L"ms-settings:notifications",L"ms-settings:nightlight",L"ms-settings:colors",
    L"ms-settings:",L"ms-settings:sound"};

// These Windows 11 interfaces aren't part of the stable SDK. Check their
// IIDs and returned types and fall back to the corresponding Settings page.
struct SettingItem : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE id(HSTRING*)=0;
    virtual HRESULT STDMETHODCALLTYPE type(int*)=0;
    virtual HRESULT STDMETHODCALLTYPE policy(BOOL*)=0;
    virtual HRESULT STDMETHODCALLTYPE enabled(BOOL*)=0;
    virtual HRESULT STDMETHODCALLTYPE applicable(BOOL*)=0;
    virtual HRESULT STDMETHODCALLTYPE description(HSTRING*)=0;
    virtual HRESULT STDMETHODCALLTYPE updating(BOOL*)=0;
    virtual HRESULT STDMETHODCALLTYPE get(HSTRING,::IInspectable**)=0;
    virtual HRESULT STDMETHODCALLTYPE set(HSTRING,::IInspectable*)=0;
};
struct BooleanSetting {
    HMODULE dll=nullptr;
    com_ptr<SettingItem> item;
    void load(PCWSTR library, PCWSTR name) {
        dll=LoadLibraryExW(library,nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!dll) return;
        using GetSetting=HRESULT(WINAPI*)(HSTRING,SettingItem**,UINT32);
        auto loadItem=reinterpret_cast<GetSetting>(GetProcAddress(dll,"GetSetting"));
        com_ptr<SettingItem> base;
        winrt::hstring n(name);
        const GUID iid{0x40c037cc,0xd8bf,0x489e,{0x86,0x97,0xd6,0x6b,0xaa,0x32,0x21,0xbf}};
        if (loadItem && SUCCEEDED(loadItem((HSTRING)winrt::get_abi(n),base.put(),0)) && base)
            base->QueryInterface(iid,item.put_void());
    }
    int read() {
        if (!item) return -1;
        winrt::hstring key(L"Value");
        winrt::Windows::Foundation::IInspectable value{nullptr};
        if (FAILED(item->get((HSTRING)winrt::get_abi(key),(::IInspectable**)winrt::put_abi(value))) || !value) return -1;
        auto p=value.try_as<winrt::Windows::Foundation::IPropertyValue>();
        if (!p || p.Type()!=winrt::Windows::Foundation::PropertyType::Boolean) return -1;
        return p.GetBoolean();
    }
    bool toggle() {
        int was=read();
        if (was<0) return false;
        winrt::hstring key(L"Value");
        auto value=winrt::box_value(!was);
        if (FAILED(item->set((HSTRING)winrt::get_abi(key),(::IInspectable*)winrt::get_abi(value)))) return false;
        for (int i=0;i<8;i++) {
            Sleep(65);
            if (read()==!was) return true;
        }
        return false;
    }
    ~BooleanSetting() {
        item=nullptr;
        if (dll) FreeLibrary(dll);
    }
};
constexpr PCWSTR themeKey=L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
int darkMode(PCWSTR name=L"AppsUseLightTheme") {
    DWORD light=1, size=sizeof(light);
    auto result=RegGetValueW(HKEY_CURRENT_USER,themeKey,name,RRF_RT_REG_DWORD,nullptr,&light,&size);
    return result==ERROR_FILE_NOT_FOUND ? 0 : result==ERROR_SUCCESS ? !light : -1;
}
bool changeTheme() {
    int old=darkMode();
    if (old<0 || darkMode(L"SystemUsesLightTheme")<0) return false;
    DWORD light=old;
    auto write=[](PCWSTR name,DWORD value) {
        return RegSetKeyValueW(HKEY_CURRENT_USER,themeKey,name,REG_DWORD,&value,sizeof(value))==ERROR_SUCCESS;
    };
    if (!write(L"AppsUseLightTheme",light)) return false;
    if (!write(L"SystemUsesLightTheme",light)) {
        write(L"AppsUseLightTheme",!light);
        return false;
    }
    SendMessageTimeoutW(HWND_BROADCAST,WM_SETTINGCHANGE,0,(LPARAM)L"ImmersiveColorSet",SMTO_ABORTIFHUNG,100,nullptr);
    return darkMode()==!old;
}

struct Policy : ::IUnknown {
    virtual HRESULT STDMETHODCALLTYPE mix(PCWSTR,void**)=0;
    virtual HRESULT STDMETHODCALLTYPE format(PCWSTR,int,void**)=0;
    virtual HRESULT STDMETHODCALLTYPE reset(PCWSTR)=0;
    virtual HRESULT STDMETHODCALLTYPE setFormat(PCWSTR,void*,void*)=0;
    virtual HRESULT STDMETHODCALLTYPE period(PCWSTR,int,void*,void*)=0;
    virtual HRESULT STDMETHODCALLTYPE setPeriod(PCWSTR,void*)=0;
    virtual HRESULT STDMETHODCALLTYPE share(PCWSTR,void*)=0;
    virtual HRESULT STDMETHODCALLTYPE setShare(PCWSTR,void*)=0;
    virtual HRESULT STDMETHODCALLTYPE property(PCWSTR,const PROPERTYKEY&,PROPVARIANT*)=0;
    virtual HRESULT STDMETHODCALLTYPE setProperty(PCWSTR,const PROPERTYKEY&,PROPVARIANT*)=0;
    virtual HRESULT STDMETHODCALLTYPE setDefault(PCWSTR,ERole)=0;
};
struct Sound {
    com_ptr<IMMDeviceEnumerator> devices;
    com_ptr<IAudioEndpointVolume> endpoint;
    static wstring id(IMMDevice* device) {
        PWSTR s=nullptr;
        if (FAILED(device->GetId(&s))) return {};
        wstring copy(s); CoTaskMemFree(s);
        return copy;
    }
    void read(Data& data) {
        if (!devices) CoCreateInstance(__uuidof(MMDeviceEnumerator),nullptr,CLSCTX_INPROC_SERVER,
                                        __uuidof(IMMDeviceEnumerator),devices.put_void());
        endpoint=nullptr;
        data.devices.clear();
        data.selected.clear();
        data.volume=-1;
        if (!devices) return;
        com_ptr<IMMDeviceCollection> list;
        UINT count=0;
        if (SUCCEEDED(devices->EnumAudioEndpoints(eRender,DEVICE_STATE_ACTIVE,list.put())))
            list->GetCount(&count);
        constexpr PROPERTYKEY friendly{{0xa45c254e,0xdf1c,0x4efd,{0x80,0x20,0x67,0xd1,0x46,0xa8,0x50,0xe0}},14};
        for (UINT i=0;i<count;i++) {
            com_ptr<IMMDevice> d;
            com_ptr<IPropertyStore> props;
            if (FAILED(list->Item(i,d.put())) || FAILED(d->OpenPropertyStore(STGM_READ,props.put()))) continue;
            PROPVARIANT var{};
            if (SUCCEEDED(props->GetValue(friendly,&var)) && var.vt==VT_LPWSTR && var.pwszVal)
                data.devices.push_back({id(d.get()),var.pwszVal});
            PropVariantClear(&var);
        }
        com_ptr<IMMDevice> current;
        if (FAILED(devices->GetDefaultAudioEndpoint(eRender,eMultimedia,current.put()))) return;
        data.selected=id(current.get());
        if (FAILED(current->Activate(__uuidof(IAudioEndpointVolume),CLSCTX_ALL,nullptr,endpoint.put_void()))) return;
        float volume=0; BOOL mute=FALSE;
        if (SUCCEEDED(endpoint->GetMasterVolumeLevelScalar(&volume)) && SUCCEEDED(endpoint->GetMute(&mute))) {
            data.volume=int(std::round(volume*100));
            data.muted=mute;
        }
    }
    bool select(const wstring& device) {
        constexpr GUID cls{0x870af99c,0x171d,0x4f9e,{0xaf,0x0d,0xe6,0x3d,0xf4,0x0c,0x2b,0xc9}};
        constexpr GUID iid{0xf8679f50,0x850a,0x41cf,{0x9c,0x72,0x43,0x0f,0x29,0x02,0x90,0xc8}};
        com_ptr<Policy> policy;
        if (device.empty() || FAILED(CoCreateInstance(cls,nullptr,CLSCTX_ALL,iid,policy.put_void()))) return false;
        if (FAILED(policy->setDefault(device.c_str(),eMultimedia))) return false;
        return SUCCEEDED(policy->setDefault(device.c_str(),eConsole));
    }
    bool change(Command cmd) {
        if (cmd.action==Pick) return select(cmd.id);
        if (!endpoint) return false;
        if (cmd.action==Volume)
            return SUCCEEDED(endpoint->SetMasterVolumeLevelScalar(clamp(cmd.number,0,100)*.01f,nullptr));
        BOOL muted=FALSE;
        return SUCCEEDED(endpoint->GetMute(&muted)) && SUCCEEDED(endpoint->SetMute(!muted,nullptr));
    }
};
struct Usage {
    PDH_HQUERY query=nullptr;
    PDH_HCOUNTER counter=nullptr;
    ULONGLONG idle=0, total=0;
    static ULONGLONG time(FILETIME t) { return (ULONGLONG(t.dwHighDateTime)<<32)|t.dwLowDateTime; }
    Usage() {
        if (PdhOpenQueryW(nullptr,0,&query)==ERROR_SUCCESS)
            PdhAddEnglishCounterW(query,L"\\GPU Engine(*)\\Utilization Percentage",0,&counter);
    }
    ~Usage(){ if (query) PdhCloseQuery(query); }
    int graphics() {
        if (!counter || PdhCollectQueryData(query)!=ERROR_SUCCESS) return -1;
        DWORD bytes=0,n=0;
        if (PdhGetFormattedCounterArrayW(counter,PDH_FMT_DOUBLE,&bytes,&n,nullptr)!=LONG(PDH_MORE_DATA) || !bytes) return -1;
        std::vector<BYTE> buffer(bytes);
        auto array=reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buffer.data());
        if (PdhGetFormattedCounterArrayW(counter,PDH_FMT_DOUBLE,&bytes,&n,array)!=ERROR_SUCCESS) return -1;
        // Sum process instances of one physical engine, then take the busiest engine.
        std::map<wstring,double> loads;
        double highest=-1;
        for (DWORD i=0;i<n;i++) {
            auto& v=array[i].FmtValue;
            if (v.CStatus!=PDH_CSTATUS_VALID_DATA && v.CStatus!=PDH_CSTATUS_NEW_DATA) continue;
            PCWSTR key=wcsstr(array[i].szName,L"luid_");
            if (key) highest=std::max(highest,loads[key]+=v.doubleValue);
        }
        return highest<0 ? -1 : clamp(int(std::round(highest)),0,100);
    }
    void read(Data& data) {
        FILETIME a{},b{},c{};
        if (GetSystemTimes(&a,&b,&c)) {
            auto sum=time(b)+time(c);
            if (total && sum>total) data.cpu=clamp(int(100.5-100.*(time(a)-idle)/(sum-total)),0,100);
            total=sum; idle=time(a);
        }
        MEMORYSTATUSEX m{}; m.dwLength=sizeof(m);
        if (GlobalMemoryStatusEx(&m)) data.ram=m.dwMemoryLoad;
        data.gpu=graphics();
    }
};

struct Services {
    Sound audio;
    Usage usage;
    BooleanSetting quiet,night;
    GlobalSystemMediaTransportControlsSessionManager player{nullptr};
    Radio radio[2]{nullptr,nullptr};
    Data data;
    void radios() {
        radio[0]=nullptr; radio[1]=nullptr;
        for (auto r: Radio::GetRadiosAsync().get()) {
            int k=r.Kind()==RadioKind::WiFi ? 0 : r.Kind()==RadioKind::Bluetooth ? 1 : -1;
            if (k>=0 && (!radio[k] || r.State()==RadioState::On)) radio[k]=r;
        }
    }
    void connect() {
        quiet.load(L"SettingsHandlers_Notifications.dll",L"SystemSettings_Notifications_DoNotDisturb_ToggleLegacy");
        night.load(L"SettingsHandlers_Display.dll",L"SystemSettings_Display_BlueLight_ManualToggleQuickAction");
        try { radios(); } catch (...) {}
        try { player=GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get(); } catch (...) {}
    }
    void update() {
        for(int i=0;i<2;i++) {
            data.flags[i]=-1;
            try {
                if (radio[i]) {
                    auto s=radio[i].State();
                    if (s==RadioState::On || s==RadioState::Off) data.flags[i]=s==RadioState::On;
                }
            } catch (...) { radio[i]=nullptr; }
        }
        data.flags[Quiet]=quiet.read();
        data.flags[Night]=night.read();
        data.flags[Dark]=darkMode();
        data.title.clear(); data.artist.clear(); data.playing=false;
        if (player) try {
            if (auto session=player.GetCurrentSession()) {
                auto info=session.GetPlaybackInfo();
                data.playing=info && info.PlaybackStatus()==GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
                auto track=session.TryGetMediaPropertiesAsync().get();
                if (track) { data.title=track.Title().c_str(); data.artist=track.Artist().c_str(); }
            }
        } catch (...) {}
    }
    bool perform(const Command& cmd) {
        switch(cmd.action) {
            case Wifi: case Bluetooth: {
                auto& r=radio[cmd.action];
                if (!r || Radio::RequestAccessAsync().get()!=RadioAccessStatus::Allowed) return false;
                auto desired=r.State()==RadioState::On ? RadioState::Off : RadioState::On;
                if (r.SetStateAsync(desired).get()!=RadioAccessStatus::Allowed) return false;
                for (int i=0;i<12 && r.State()!=desired;i++) Sleep(75);
                return r.State()==desired;
            }
            case Night: return night.toggle();
            case Quiet: return quiet.toggle();
            case Dark: return changeTheme();
            case Volume: case Mute: case Pick: return audio.change(cmd);
            case Prev: case Play: case Next: {
                if (player) if (auto session=player.GetCurrentSession()) {
                    if (cmd.action==Play) return session.TryTogglePlayPauseAsync().get();
                    if (cmd.action==Next) return session.TrySkipNextAsync().get();
                    return session.TrySkipPreviousAsync().get();
                }
                return false;
            }
            default: return false;
        }
    }
};

// The UI never waits for a device, driver or media session. Only the last
// slider position is needed if a new pointer message beats the audio service.
struct Backend {
    std::mutex guard;
    std::deque<Command> queue;
    Data latest;
    HWND panel=nullptr;
    HANDLE wake=CreateEventW(nullptr,FALSE,FALSE,nullptr);
    HANDLE thread=nullptr;
    std::atomic<bool> open=false, done=false;
    void start(HWND hwnd) {
        if (!thread) panel=hwnd;
        open=true;
        if (!thread && wake) thread=CreateThread(nullptr,0,entry,this,0,nullptr);
        if (wake) SetEvent(wake);
    }
    void pause() { open=false; if (wake) SetEvent(wake); }
    void request(Command cmd) {
        std::lock_guard lock(guard);
        if (cmd.action==Volume && !queue.empty() && queue.back().action==Volume)
            queue.back()=cmd;
        else if (queue.size()<32) queue.push_back(cmd);
        SetEvent(wake);
    }
    void publish(const Data& d) {
        { std::lock_guard lock(guard); latest=d; }
        PostMessageW(panel,refresh,0,0);
    }
    void process() {
        std::unique_ptr<Services> api;
        ULONGLONG next=0;
        while (!done) {
            Command cmd{None};
            {
                std::lock_guard lock(guard);
                if (!queue.empty()) { cmd=std::move(queue.front()); queue.pop_front(); }
            }
            if (!open && cmd.action==None) {
                api.reset();
                WaitForSingleObject(wake,INFINITE);
                continue;
            }
            if (!api) {
                api=std::make_unique<Services>();
                api->audio.read(api->data);
                publish(api->data);
                api->usage.read(api->data);
                api->connect();
                next=0;
            }
            if (cmd.action!=None) {
                bool success=false;
                try { success=api->perform(cmd); } catch (...) {}
                if (!success) PostMessageW(panel,failed,cmd.action,0);
                if (cmd.action==Volume || cmd.action==Mute) {
                    if (success) {
                        if (cmd.action==Volume) api->data.volume=cmd.number;
                        else api->data.muted=!api->data.muted;
                        publish(api->data);
                    } else next=0;
                } else {
                    if (cmd.action==Pick) Sleep(120);
                    api->audio.read(api->data);
                    api->update();
                    publish(api->data);
                }
                continue;
            }
            ULONGLONG now=GetTickCount64();
            if (now>=next) {
                if (next) api->usage.read(api->data);
                api->audio.read(api->data);
                api->update();
                publish(api->data);
                next=now+1200;
            }
            now=GetTickCount64();
            if (next>now) WaitForSingleObject(wake,DWORD(next-now));
        }
    }
    static DWORD WINAPI entry(void* p) {
        auto self=static_cast<Backend*>(p);
        HRESULT hr=RoInitialize(RO_INIT_MULTITHREADED);
        if (SUCCEEDED(hr)) {
            try { self->process(); } catch (...) { PostMessageW(self->panel,failed,Options,0); }
            // -mcx16 emits the native 128-bit CAS required by the WinRT cache on x64.
            winrt::clear_factory_cache();
            RoUninitialize();
        }
        return 0;
    }
    void stop() {
        if (thread) {
            done=true; SetEvent(wake);
            WaitForSingleObject(thread,INFINITE);
            CloseHandle(thread); thread=nullptr;
        }
    }
    ~Backend() { stop(); if (wake) CloseHandle(wake); }
};

constexpr float clockHeight=66;
constexpr float PW=372, PH=414+clockHeight;
constexpr unsigned gold=0xFFDC55, white=0xF9F9FB, muted=0xB6B7C2;
struct Box {
    float x,y,w,h;
    bool has(float a,float b) const { return a>=x && b>=y && a<x+w && b<y+h; }
    D2D1_RECT_F rect() const { return {x,y,x+w,y+h}; }
};
struct Painter {
    com_ptr<ID2D1Factory> factory;
    com_ptr<IDWriteFactory> write;
    com_ptr<ID2D1DCRenderTarget> rt;
    com_ptr<ID2D1SolidColorBrush> brush;
    std::map<int,com_ptr<IDWriteTextFormat>> fonts;
    bool begin(HDC dc,RECT rect,float scale,bool below,float panelHeight) {
        if (!factory && FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,factory.put()))) return false;
        if (!write && FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),
                            (IUnknown**)write.put_void()))) return false;
        if (!rt) {
            auto props=D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED),96,96);
            if (FAILED(factory->CreateDCRenderTarget(&props,rt.put()))) return false;
        }
        if (!brush && FAILED(rt->CreateSolidColorBrush(D2D1::ColorF(0),brush.put()))) return false;
        if (FAILED(rt->BindDC(dc,&rect))) return false;
        rt->BeginDraw();
        rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        rt->SetTransform(D2D1::Matrix3x2F(scale,0,0,scale,0,below ? rect.bottom-panelHeight*scale : 0));
        rt->Clear(D2D1::ColorF(0x101115,.63f));
        return true;
    }
    void end() {
        if (FAILED(rt->EndDraw())) { brush=nullptr; rt=nullptr; }
    }
    auto color(unsigned rgb,float alpha=1) {
        brush->SetColor(D2D1::ColorF(rgb,alpha)); return brush.get();
    }
    void fill(Box b,float rad,unsigned rgb,float alpha=1) {
        rt->FillRoundedRectangle({b.rect(),rad,rad},color(rgb,alpha));
    }
    void outline(Box b,float rad,unsigned rgb,float alpha=1) {
        rt->DrawRoundedRectangle({b.rect(),rad,rad},color(rgb,alpha),1);
    }
    void circle(float x,float y,float radius,unsigned rgb,float alpha=1) {
        rt->FillEllipse({{x,y},radius,radius},color(rgb,alpha));
    }
    void text(const wstring& str, Box b, int size, unsigned rgb, bool center=false, int kind=0) {
        if (str.empty()) return;
        auto& f=fonts[size+kind*100+(center?1000:0)];
        if (!f) {
            if (FAILED(write->CreateTextFormat(kind==2?L"Segoe MDL2 Assets":L"Segoe UI",nullptr,
                (kind==1 || kind==4)?DWRITE_FONT_WEIGHT_SEMI_BOLD:DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL,DWRITE_FONT_STRETCH_NORMAL,float(size),L"ru-RU",f.put()))) return;
            f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            f->SetTextAlignment(center?DWRITE_TEXT_ALIGNMENT_CENTER:
                                kind>=3?DWRITE_TEXT_ALIGNMENT_TRAILING:DWRITE_TEXT_ALIGNMENT_LEADING);
            f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            if (!center) {
                DWRITE_TRIMMING tr{DWRITE_TRIMMING_GRANULARITY_CHARACTER,0,0};
                com_ptr<IDWriteInlineObject> dots;
                if (SUCCEEDED(write->CreateEllipsisTrimmingSign(f.get(),dots.put()))) f->SetTrimming(&tr,dots.get());
            }
        }
        rt->DrawText(str.c_str(),UINT(str.size()),f.get(),b.rect(),color(rgb),D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
    void icon(wchar_t ch,Box b,int size,unsigned rgb) { text(wstring(1,ch),b,size,rgb,true,2); }
};
// The header shares the panel's normal refresh. No timer runs for the clock
// while the island is collapsed.
struct ClockFace {
    wchar_t time[6]{}, weekday[32]{}, date[64]{};
    float hours, minutes;
    explicit ClockFace(const SYSTEMTIME& local) {
        swprintf(time,6,L"%02d:%02d",int(local.wHour),int(local.wMinute));
        GetDateFormatEx(L"ru-RU",0,&local,L"dddd",weekday,32,nullptr);
        if (*weekday) CharUpperBuffW(weekday,1);
        GetDateFormatEx(L"ru-RU",0,&local,L"d MMMM",date,64,nullptr);
        minutes=local.wMinute/60.f;
        hours=(local.wHour%12+minutes)/12.f;
    }
    void draw(Painter& p) const {
        constexpr D2D1_POINT_2F center{43,39};
        auto point=[](float turn,float radius) -> D2D1_POINT_2F {
            float a=turn*6.28318530718f;
            return {43+std::sin(a)*radius,39-std::cos(a)*radius};
        };
        p.circle(center.x,center.y,21,gold);
        constexpr unsigned ink=0x292211;
        for(int i=0;i<12;i++) {
            auto mark=point(i/12.f,17);
            p.circle(mark.x,mark.y,i%3==0?1.35f:.85f,ink,i%3==0?.85f:.47f);
        }
        auto hand=[&](float turn,float length,float width) {
            auto end=point(turn,length);
            p.rt->DrawLine(center,end,p.color(ink),width);
            p.circle(end.x,end.y,width/2,ink);
        };
        hand(hours,9,3);
        hand(minutes,13,2);
        p.circle(center.x,center.y,2.25f,ink);
        p.text(time,{76,10,140,54},36,white,false,1);
        p.text(weekday,{208,15,140,22},13,muted,false,3);
        p.text(date,{208,35,140,25},17,white,false,4);
    }
};
constexpr wchar_t hitName[]=L"Windhawk.DuckIsland.Hit";
constexpr wchar_t panelName[]=L"Windhawk.DuckIsland.Controls";
constexpr Box sound{12,12,348,86}, chooser{66,18,282,36}, mute{22,33,38,40}, bar{72,50,235,32};
constexpr Box transport{12,260,348,70};
constexpr Box buttons[]={{222,275,37,40},{263,275,40,40},{307,275,37,40}};
constexpr int rows=7;
Box tile(int i) { return {12.f+(i%3)*119,108.f+(i/3)*76,110,67}; }
struct Controls {
    HWND hit=nullptr,panel=nullptr;
    Painter paint;
    Backend backend;
    Data data;
    float scale=1, progress=0;
    int x=0,y=0,width=0,height=0,scroll=0,pointed=-1;
    bool below=true, target=false, picking=false, dragging=false, focusPending=false;
    Action hover=None;
    static constexpr int fps=144;
    bool animating=false;
    HANDLE timer=nullptr;
    LONGLONG frequency=1,startTime=0;
    int nextFrame=0;
    float startFraction=0;
    HDC frameDC=nullptr;
    HBITMAP frameBitmap=nullptr;
    HGDIOBJ savedBitmap=nullptr;
    Controls() {
        LARGE_INTEGER freq{};
        QueryPerformanceFrequency(&freq);
        frequency=freq.QuadPart;
        timer=CreateWaitableTimerExW(nullptr,nullptr,CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                     TIMER_MODIFY_STATE|SYNCHRONIZE);
        if (!timer) timer=CreateWaitableTimerW(nullptr,FALSE,nullptr);
    }
    ~Controls() {
        discardFrame();
        if (timer) CloseHandle(timer);
    }
    RECT work{},anchor{};
    void redraw() { if (panel) InvalidateRect(panel,nullptr,FALSE); }
    void drawList() {
        auto& p=paint;
        p.icon(0xE72B,{14,12,36,36},16,white);
        p.text(L"Вывод звука",{58,10,242,40},17,white,false,1);
        p.icon(0xE713,{312,12,40,36},18,muted);
        if (data.devices.empty()) p.text(L"Нет доступных устройств",{20,88,332,42},14,muted,true);
        int n=(int)data.devices.size();
        scroll=clamp(scroll,0,std::max(0,n-rows));
        for(int i=0;i<rows && i+scroll<n;i++) {
            auto& d=data.devices[i+scroll];
            bool current=d.id==data.selected;
            float top=58.f+49*i;
            p.fill({12,top,343,44},11,current?gold:white,current?.16f:pointed==i?.14f:.05f);
            if(current) p.icon(0xE73E,{17,top,30,44},15,gold);
            p.text(d.name,{47,top,299,44},13,current?gold:white,false,1);
        }
        if(n>rows) p.fill({361,58+337.f*scroll/n,3,337.f*rows/n},1.5f,muted,.65f);
    }
    void drawMain() {
        auto& p=paint;
        p.fill(sound,16,white,.073f);
        if(hover==Mute) p.circle(41,53,19,white,.1f);
        p.icon(data.muted?0xE74F:data.volume>65?0xE995:data.volume>25?0xE994:0xE993,
               mute,22,data.muted?muted:gold);
        p.text(data.output(),{72,18,247,36},14,hover==Output?gold:white,false,1);
        p.icon(0xE76C,{317,19,28,34},12,muted);
        float extent=bar.w*std::max(0,data.volume)/100.f;
        p.fill({bar.x,63,bar.w,6},3,white,.17f);
        unsigned accent=data.muted?muted:gold;
        if(extent>0) p.fill({bar.x,63,extent,6},3,accent);
        p.circle(bar.x+extent,66,dragging||hover==Volume?8:6.5f,accent);
        p.text(data.volume<0?L"—":std::to_wstring(data.volume),{314,50,39,32},13,white,true,1);
        constexpr PCWSTR names[]={L"Wi-Fi",L"Bluetooth",L"Не беспокоить",L"Ночной свет",L"Тёмная тема",L"Параметры"};
        constexpr wchar_t glyphs[]={0xE701,0xE702,0xE7ED,0xE708,0xE790,0xE713};
        for(int i=0;i<6;i++) {
            Box b=tile(i);
            bool on=i<5 && data.flags[i]==1;
            p.fill(b,15,on?gold:white,on?.17f:.073f);
            if(hover==i) p.fill(b,15,white,.08f);
            if(on) {
                p.outline({b.x+.5f,b.y+.5f,b.w-1,b.h-1},14,gold,.28f);
                p.circle(b.x+94,b.y+15,2.5f,gold);
            }
            p.icon(glyphs[i],{b.x,b.y+6,b.w,31},20,on?gold:white);
            p.text(names[i],{b.x,b.y+35,b.w,24},13,on?gold:white,true,1);
        }
        p.fill(transport,16,white,.073f);
        p.text(data.title.empty()?L"Музыка":data.title,{28,270,188,25},14,white,false,1);
        p.text(data.artist.empty()?(data.playing?L"Воспроизведение":data.title.empty()?L"Нет активного плеера":L"На паузе"):data.artist,
               {28,294,186,23},12,muted);
        for(int i=0;i<3;i++) {
            Box b=buttons[i];
            if (i==1) p.circle(283,295,19,hover==Play?0xFFE992:gold);
            else if (hover==Prev+i) p.circle(b.x+b.w/2,295,17,white,.12f);
            p.icon(i==0?0xE892:i==2?0xE893:data.playing?0xE769:0xE768,b,i==1?17:15,i==1?0x1C1810:white);
        }
        int values[]={data.cpu,data.gpu,data.ram};
        constexpr PCWSTR labels[]={L"CPU",L"GPU",L"RAM"};
        constexpr unsigned colors[]={gold,0x91D8FC,0xB6A6FF};
        for(int i=0;i<3;i++) {
            float x=26.f+118*i;
            p.text(labels[i],{x,343,38,28},12,muted,false,1);
            p.text(values[i]<0?L"—":std::to_wstring(values[i])+L"%",{x+39,343,48,28},14,white,true,1);
            p.fill({x,379,84,5},2.5f,white,.14f);
            if(values[i]>0) p.fill({x,379,std::max(4.f,.84f*values[i]),5},2.5f,colors[i]);
        }
    }

    void drawContent() {
        SYSTEMTIME local{};
        GetLocalTime(&local);
        ClockFace(local).draw(paint);
        D2D1_MATRIX_3X2_F original{};
        paint.rt->GetTransform(&original);
        auto content=original;
        content.dy+=clockHeight*scale;
        paint.rt->SetTransform(content);
        if (picking) drawList(); else drawMain();
        paint.rt->SetTransform(original);
    }
    void render() {
        PAINTSTRUCT ps{};
        HDC dc=BeginPaint(panel,&ps);
        RECT rect{};
        GetClientRect(panel,&rect);
        if (frameDC) {
            BitBlt(dc,0,0,rect.right,rect.bottom,frameDC,0,below?height-rect.bottom:0,SRCCOPY);
        } else if (paint.begin(dc,rect,scale,below,PH)) {
            drawContent();
            paint.end();
        }
        EndPaint(panel,&ps);
    }
    void position() {
        int sw=work.right-work.left;
        int gap=int(std::round(8*scale));
        int bottom=work.bottom-anchor.bottom-gap;
        int top=anchor.top-work.top-gap;
        below=bottom>=PH*scale || bottom>=top;
        scale=std::min({scale,(sw-12)/PW,(std::max(top,bottom)-6)/PH});
        scale=std::max(.25f,scale);
        width=int(std::round(PW*scale)); height=int(std::round(PH*scale));
        x=clamp(int((anchor.left+anchor.right-width)/2),int(work.left+4),int(std::max(work.left+4,work.right-width-4)));
        y=below ? anchor.bottom+gap : anchor.top-gap;
    }
    // The animation is a clipped copy of one premultiplied surface. Text,
    // paths and icons are rasterized only once, outside the 6.94 ms budget.
    void prepareFrame() {
        discardFrame();
        frameDC=CreateCompatibleDC(nullptr);
        if (!frameDC) return;
        BITMAPINFO info{};
        auto& b=info.bmiHeader;
        b.biSize=sizeof(b); b.biBitCount=32; b.biPlanes=1;
        b.biWidth=width; b.biHeight=-height;
        void* bits=nullptr;
        frameBitmap=CreateDIBSection(frameDC,&info,DIB_RGB_COLORS,&bits,nullptr,0);
        if (frameBitmap) savedBitmap=SelectObject(frameDC,frameBitmap);
        if (!savedBitmap || !paint.begin(frameDC,{0,0,width,height},scale,false,PH)) {
            discardFrame(); return;
        }
        drawContent();
        paint.end();
    }
    void discardFrame() {
        if (savedBitmap) SelectObject(frameDC,savedBitmap);
        if (frameBitmap) DeleteObject(frameBitmap);
        if (frameDC) DeleteDC(frameDC);
        frameDC=nullptr; frameBitmap=nullptr; savedBitmap=nullptr;
    }
    static LONGLONG clockTicks() {
        LARGE_INTEGER time{};
        QueryPerformanceCounter(&time);
        return time.QuadPart;
    }
    void beginTransition() {
        KillTimer(panel,3);
        if (!frameDC) prepareFrame();
        startFraction=progress;
        startTime=clockTicks();
        nextFrame=1;
        animating=true;
        schedule();
    }
    void schedule() {
        // Absolute QPC deadlines prevent rounding 1000/144 to a fixed 7 ms
        // or adding rendering time to every interval. No global timeBeginPeriod.
        LONGLONG now=clockTicks();
        LARGE_INTEGER due{};
        auto ticks=startTime+(nextFrame*frequency+fps/2)/fps-now;
        due.QuadPart=-std::max<LONGLONG>(1,ticks*10000000/frequency);
        if (!timer || !SetWaitableTimer(timer,&due,0,nullptr,nullptr,FALSE))
            SetTimer(panel,1,10,nullptr);
    }
    void stopTransition() {
        animating=false;
        if (timer) CancelWaitableTimer(timer);
        KillTimer(panel,1);
        discardFrame();
    }
    void toggle() {
        if (target) { close(); return; }
        target=true; focusPending=true; picking=false; scroll=0; hover=None;
        backend.start(panel);
        SetTimer(panel,2,35,nullptr);
        beginTransition();
    }
    void close(bool instant=false) {
        if (!target && !instant) return;
        target=false;
        if (GetCapture()==panel) ReleaseCapture();
        dragging=false; backend.pause();
        KillTimer(panel,2);
        if (instant || progress==0) {
            progress=0;
            stopTransition();
            ShowWindow(panel,SW_HIDE);
        } else beginTransition();
    }
    void animate() {
        if (!animating) return;
        double frames=double(clockTicks()-startTime)*fps/frequency;
        // Correct a late wake without accelerating the rest of the animation.
        nextFrame=std::max(nextFrame+1,int(frames+.5)+1);
        progress=clamp(startFraction+float(frames)*(target?1.f/30:-1.f/24),0.f,1.f);
        if (target && progress>.999f) progress=1;
        if (!target && progress<.001f) progress=0;
        float t=progress*progress*(3-2*progress);
        int h=std::max(1,int(std::round(height*t)));
        bool finalFrame=target ? progress==1 : progress==0;
        if (!finalFrame) schedule();
        if (progress>0) {
            SetWindowPos(panel,HWND_TOPMOST,x,below?y:y-h,width,h,
                         SWP_SHOWWINDOW|SWP_NOACTIVATE|SWP_NOCOPYBITS);
            if (focusPending && target) { focusPending=false; SetForegroundWindow(panel); }
            RedrawWindow(panel,nullptr,nullptr,RDW_INVALIDATE|RDW_UPDATENOW|RDW_NOERASE);
        }
        if (finalFrame) {
            stopTransition();
            if (!progress) {
                ShowWindow(panel,SW_HIDE);
                SetTimer(panel,3,750,nullptr);
            } else redraw();
        }
    }

    void outside() {
        if (GetAsyncKeyState(VK_ESCAPE)&0x8000) { close(); return; }
        if ((GetAsyncKeyState(VK_LBUTTON)|GetAsyncKeyState(VK_RBUTTON)|
             GetAsyncKeyState(VK_MBUTTON))&0x8000) {
            if (dragging) return;
            POINT pt{};
            if (GetCursorPos(&pt)) {
                HWND w=WindowFromPoint(pt);
                if (w!=hit && w!=panel) close();
            }
        }
    }
    void settings(Action a) {
        close();
        ShellExecuteW(nullptr,L"open",uris[a<=Output?a:Output],nullptr,nullptr,SW_SHOWNORMAL);
    }
    void volume(float x) {
        int n=clamp(int(std::round(100*(x-bar.x)/bar.w)),0,100);
        if(n==data.volume) return;
        data.volume=n; backend.request({Volume,n}); redraw();
    }
    Action at(float a,float b) {
        if (b<0) return None;
        if (picking) {
            if (b<53) return a>300?Options:Output;
            if (a>=12 && a<=355 && b>=58 && b<58+49*rows) return Pick;
            return None;
        }
        if (chooser.has(a,b)) return Output;
        if (mute.has(a,b)) return Mute;
        if (a>=62 && a<=314 && b>=50 && b<87) return Volume;
        for(int i=0;i<6;i++) if (tile(i).has(a,b)) return Action(i);
        for(int i=0;i<3;i++) if(buttons[i].has(a,b)) return Action(Prev+i);
        return None;
    }
    void pointer(UINT msg, LPARAM lp) {
        if (!target) return;
        float a=short(LOWORD(lp))/scale,b=short(HIWORD(lp))/scale-clockHeight;
        if (dragging) {
            volume(a);
            if (msg==WM_LBUTTONUP) { dragging=false; ReleaseCapture(); redraw(); }
            return;
        }
        if (msg==WM_LBUTTONUP) return;
        auto act=at(a,b);
        int index=act==Pick?int((b-58)/49):-1;
        if (act!=hover || pointed!=index) { hover=act; pointed=index; redraw(); }
        SetCursor(LoadCursorW(nullptr,act==None?IDC_ARROW:IDC_HAND));
        if (msg==WM_MOUSEMOVE) {
            TRACKMOUSEEVENT track{sizeof(track),TME_LEAVE,panel,0};
            TrackMouseEvent(&track);
            return;
        }
        if (act==None) return;
        if (act==Options) settings(picking?Output:Options);
        else if (act==Output) {
            picking=!picking;
            scroll=0;
            if(picking) for (int i=0;i<int(data.devices.size());i++)
                if(data.devices[i].id==data.selected) scroll=std::max(0,i-rows+1);
            redraw();
        } else if (act==Pick) {
            if (index+scroll>=int(data.devices.size())) return;
            backend.request({Pick,0,data.devices[index+scroll].id});
            picking=false; redraw();
        } else if (act==Volume) {
            if (data.volume<0) { settings(Output); return; }
            dragging=true; SetCapture(panel); volume(a);
        } else backend.request({act});
    }
    LRESULT message(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
        if (hwnd==hit) {
            if (msg==WM_LBUTTONDOWN) { toggle(); return 0; }
            if (msg==WM_SETCURSOR) { SetCursor(LoadCursorW(nullptr,IDC_HAND)); return TRUE; }
        } else if (hwnd==panel) switch(msg) {
            case WM_ACTIVATE: if (LOWORD(wp)==WA_INACTIVE && target) close(); return 0;
            case WM_MOUSEACTIVATE: return MA_ACTIVATE;
            case WM_KEYDOWN: if (wp==VK_ESCAPE) close(); return 0;
            case WM_PAINT: render(); return 0;
            case WM_ERASEBKGND: return 1;
            case WM_TIMER:
                if(wp==1) animate();
                else if(wp==2) outside();
                else if(wp==3) {
                    KillTimer(panel,3);
                    if (!target && !animating) paint=Painter{};
                }
                return 0;
            case WM_MOUSEMOVE: case WM_LBUTTONDOWN: case WM_LBUTTONUP:
                pointer(msg,lp); return 0;
            case WM_CAPTURECHANGED: dragging=false; return 0;
            case WM_MOUSELEAVE: hover=None; pointed=-1; redraw(); return 0;
            case WM_TIMECHANGE: if (target) redraw(); return 0;
            case WM_MOUSEWHEEL: {
                POINT where{short(LOWORD(lp)),short(HIWORD(lp))};
                ScreenToClient(panel,&where);
                if (where.y<clockHeight*scale) return 0;
                if(picking) {
                    scroll=clamp(scroll-(short(HIWORD(wp))>0?1:-1),0,std::max(0,int(data.devices.size())-rows));
                    redraw();
                }
                else if(data.volume>=0) volume(bar.x+bar.w*(data.volume+(short(HIWORD(wp))>0?2:-2))/100);
                return 0;
            }
            case refresh: {
                std::lock_guard lock(backend.guard);
                int old=data.volume;
                data=backend.latest;
                if(dragging) data.volume=old;
                redraw(); return 0;
            }
            case failed:
                if (!target) return 0;
                if (wp>=Prev && wp<=Next) {
                    WORD key=wp==Prev?VK_MEDIA_PREV_TRACK:wp==Next?VK_MEDIA_NEXT_TRACK:VK_MEDIA_PLAY_PAUSE;
                    INPUT keys[2]{};
                    for(auto& k:keys) { k.type=INPUT_KEYBOARD; k.ki.wVk=key; k.ki.dwFlags=KEYEVENTF_EXTENDEDKEY; }
                    keys[1].ki.dwFlags|=KEYEVENTF_KEYUP;
                    SendInput(2,keys,sizeof(INPUT));
                } else settings(Action(wp));
                return 0;
        }
        if (msg==WM_MOUSEACTIVATE) return MA_NOACTIVATE;
        if (msg==WM_CLOSE) { close(); return 0; }
        return DefWindowProcW(hwnd,msg,wp,lp);
    }
    static LRESULT CALLBACK proc(HWND wnd,UINT msg,WPARAM wp,LPARAM lp) {
        if (msg==WM_NCCREATE) {
            auto ptr=reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams;
            SetWindowLongPtrW(wnd,GWLP_USERDATA,(LONG_PTR)ptr);
        }
        auto self=reinterpret_cast<Controls*>(GetWindowLongPtrW(wnd,GWLP_USERDATA));
        if (self) try { return self->message(wnd,msg,wp,lp); } catch (...) { return 0; }
        return DefWindowProcW(wnd,msg,wp,lp);
    }
    bool create(HWND owner) {
        if (panel && hit) return true;
        WNDCLASSEXW wc{};
        wc.cbSize=sizeof(wc); wc.hInstance=instance; wc.lpfnWndProc=proc;
        constexpr DWORD flags=WS_EX_TOOLWINDOW|WS_EX_TOPMOST|WS_EX_NOACTIVATE;
        if (!hit) {
            wc.lpszClassName=hitName;
            wc.hbrBackground=(HBRUSH)GetStockObject(BLACK_BRUSH);
            RegisterClassExW(&wc);
            hit=CreateWindowExW(flags|WS_EX_LAYERED,hitName,L"",WS_POPUP,0,0,1,1,owner,nullptr,instance,this);
            if (!hit) return false;
            SetLayeredWindowAttributes(hit,0,1,LWA_ALPHA);
        }
        if (!panel) {
            wc.hbrBackground=nullptr;
            wc.lpszClassName=panelName;
            RegisterClassExW(&wc);
            panel=CreateWindowExW(flags & ~WS_EX_NOACTIVATE,panelName,L"DuckIsland",WS_POPUP,0,0,1,1,owner,nullptr,instance,this);
            if (!panel) return false;
            BOOL dark=TRUE; int backdrop=3,rounded=2;
            DwmSetWindowAttribute(panel,20,&dark,sizeof(dark));
            DwmSetWindowAttribute(panel,33,&rounded,sizeof(rounded));
            DwmSetWindowAttribute(panel,38,&backdrop,sizeof(backdrop));
            MARGINS m{-1,-1,-1,-1};
            DwmExtendFrameIntoClientArea(panel,&m);
        }
        return true;
    }
    void place(const Layout& l,RECT screen) {
        close(true);
        anchor={l.origin.x+l.margin,l.origin.y+l.margin,l.origin.x+l.margin+l.width,l.origin.y+l.margin+l.height};
        work=screen; scale=l.dpi/96.f;
        MONITORINFO info{}; info.cbSize=sizeof(info);
        if (GetMonitorInfoW(MonitorFromPoint(l.center,MONITOR_DEFAULTTONEAREST),&info)) {
            work=info.rcWork;
            work.top=std::min(work.top,anchor.top); work.bottom=std::max(work.bottom,anchor.bottom);
        }
        position();
        int w=24*l.scale,h=24*l.scale;
        SetWindowPos(hit,HWND_TOPMOST,l.center.x-w/2,l.center.y-h/2,w,h,SWP_NOACTIVATE);
        HRGN r=CreateRoundRectRgn(0,0,w+1,h+1,w*2/3,h*2/3);
        if (r && !SetWindowRgn(hit,r,TRUE)) DeleteObject(r);
    }
    void show(bool on) {
        if (!on) close(true);
        ShowWindow(hit,on?SW_SHOWNOACTIVATE:SW_HIDE);
    }
    void destroy() {
        if (panel) stopTransition();
        backend.stop();
        if(panel) DestroyWindow(panel);
        if(hit) DestroyWindow(hit);
        UnregisterClassW(panelName,instance);
        UnregisterClassW(hitName,instance);
    }
};
} // namespace quick
// END QUICK
struct Island {
    quick::Controls controls;
    HWND hwnd = nullptr;
    bool visible = false;
    Settings settings{};
    RECT bounds{};
    std::unique_ptr<Layout> layout;
    std::unique_ptr<Surface> surface;
    Gaze gaze;
    Blink blink;
    Pose last{-99,0,0};
    ULONGLONG checkAt = 0, prev = 0;
    bool hidden = false;
    void show(bool on) {
        if (visible == on) return;
        if (on) SetWindowPos(hwnd, HWND_TOPMOST, 0,0,0,0,
                             SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_SHOWWINDOW);
        else ShowWindow(hwnd, SW_HIDE);
        controls.show(on);
        visible = on;
    }
    bool configure() {
        Settings s = readSettings();
        RECT screen = Display(s.monitor).bounds;
        if (IsRectEmpty(&screen)) return false;
        if (!hwnd || !EqualRect(&screen, &bounds)) {
            show(false);
            if (!hwnd) {
                hwnd = CreateWindowExW(styles, ClassName, L"", WS_POPUP, screen.left,
                    screen.top, 1,1, nullptr, nullptr, instance, nullptr);
            } else {
                SetWindowPos(hwnd,nullptr,screen.left,screen.top,1,1,
                             SWP_NOZORDER|SWP_NOACTIVATE);
            }
            if (!hwnd) return false;
        }
        int dpi = clamp(int(GetDpiForWindow(hwnd)),96,768);
        auto l = std::unique_ptr<Layout>(new(std::nothrow) Layout(s,screen,dpi));
        auto b = std::unique_ptr<Surface>(new(std::nothrow) Surface);
        if (!l || !b || !b->create(*l,s)) return false;
        if (!controls.create(hwnd)) return false;
        controls.place(*l,screen);
        settings = s;
        bounds = screen;
        layout = std::move(l);
        surface = std::move(b);
        blink.reset(GetTickCount64(),s.blink);
        last.x = -99;
        checkAt = 0;
        return true;
    }
    DWORD tick() {
        ULONGLONG now = GetTickCount64();
        if (now >= checkAt) {
            hidden = settings.hide && fullscreen(bounds);
            checkAt = now + 250;
        }
        if (hidden) {
            show(false);
            return 250;
        }
        POINT pt{};
        bool moving = false;
        if (GetCursorPos(&pt)) {
            moving = gaze.advance(pt.x-layout->center.x, pt.y-layout->center.y,
                180.*layout->dpi/96.*100./settings.sensitivity, double(now-prev));
        }
        prev = now;
        Pose pose{gaze.ix,gaze.iy,blink.advance(now,settings.blink)};
        if (pose != last) {
            surface->draw(*layout,pose);
            if (!surface->present(hwnd,*layout)) return 250;
            last = pose;
        }
        show(true);
        DWORD delay = moving ? 16 : 55;
        if (settings.blink && blink.next > now && blink.next-now < delay)
            delay = DWORD(blink.next-now);
        return delay;
    }
    ~Island() {
        controls.destroy();
        if (hwnd) DestroyWindow(hwnd);
    }
};

DWORD WINAPI run(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    // Explorer can start several processes. Only its desktop owner draws.
    for (;;) {
        DWORD owner = 0;
        if (HWND shell = GetShellWindow()) GetWindowThreadProcessId(shell,&owner);
        if (owner == GetCurrentProcessId()) break;
        if (owner || WaitForSingleObject(stopEvent,500) != WAIT_TIMEOUT) return 0;
    }
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.hInstance = instance;
    wc.lpfnWndProc = windowProc;
    wc.lpszClassName = ClassName;
    if (!RegisterClassExW(&wc)) return 1;
    {
        Island island;
        HANDLE events[] = {stopEvent, settingsEvent, island.controls.timer};
        const DWORD count=events[2] ? 3 : 2;
        bool reconfigure = true;
        for (;;) {
            DWORD delay = 1000;
            if (reconfigure) reconfigure = !island.configure();
            if (!reconfigure) delay = island.tick();
            DWORD result = MsgWaitForMultipleObjectsEx(count,events,delay,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
            if (result == WAIT_OBJECT_0 || result == WAIT_FAILED) break;
            if (result == WAIT_OBJECT_0+1) reconfigure = true;
            if (count==3 && result==WAIT_OBJECT_0+2) island.controls.animate();
            if (result == WAIT_OBJECT_0+count) {
                MSG msg;
                while (PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)) {
                    if (msg.message == WM_QUIT) SetEvent(stopEvent);
                    else DispatchMessageW(&msg);
                }
            }
        }
    }
    UnregisterClassW(ClassName,instance);
    return 0;
}

void shutdown() {
    if (worker) {
        SetEvent(stopEvent);
        WaitForSingleObject(worker,INFINITE);
        CloseHandle(worker);
        worker = nullptr;
    }
    if (settingsEvent) CloseHandle(settingsEvent);
    if (stopEvent) CloseHandle(stopEvent);
    settingsEvent = stopEvent = nullptr;
}
} // namespace duck

BOOL Wh_ModInit() {
    using namespace duck;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<PCWSTR>(&instance), &instance)) return FALSE;
    stopEvent = CreateEventW(nullptr,TRUE,FALSE,nullptr);
    settingsEvent = CreateEventW(nullptr,FALSE,FALSE,nullptr);
    if (stopEvent && settingsEvent)
        worker = CreateThread(nullptr,0,run,nullptr,0,nullptr);
    if (!worker) {
        duck::shutdown();
        return FALSE;
    }
    return TRUE;
}

void Wh_ModSettingsChanged() {
    SetEvent(duck::settingsEvent);
}

void Wh_ModUninit() {
    duck::shutdown();
}

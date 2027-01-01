// ==WindhawkMod==
// @id              liquid-glass-widgets
// @name            Liquid Glass Desktop Widgets
// @description     macOS-style desktop widgets with a real Liquid Glass effect that refracts the wallpaper, including Wallpaper Engine, with adjustable transparency
// @version         1.1.0
// @author          TNB
// @github          https://github.com/Tranngocbao231
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -ld2d1 -ld3d11 -ldwrite -lwinhttp -lruntimeobject -lole32 -loleaut32 -lgdi32 -lshell32 -lwindowscodecs -lsetupapi -liphlpapi -luuid -ladvapi32 -lpdh -lwtsapi32 -lshlwapi -lpsapi -ldwmapi -lcomctl32 -lversion
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Liquid Glass Desktop Widgets

Desktop widgets in the style of macOS on real **Liquid Glass**: the wallpaper is refracted at the edges of each card,
with a slight colour fringe, a rim light and a soft shadow. The transparency can be set for all widgets or for each one.

## Widgets
System, News, Notes, Reminders, Home (Home Assistant), CPU/GPU gauges, Photos, Weather, Stocks, Now playing, Clock,
Network, Calendar, Sunrise and sunset, Shortcuts, World clocks, Battery and Bluetooth, Screen time.

## Usage
- **Drag** a widget to move it; it snaps to the grid when released.
- **Ctrl + mouse wheel** over a widget changes the transparency of that widget.
- **Right click** for transparency presets, refresh, locking, resetting the layout and opening the data folder.
- **Notes** are `.txt` files and **Reminders** is the file `Reminders.txt`, both in `Documents\Liquid Widgets`.
- **Photos**: click to show another photo.

## Live wallpapers (Wallpaper Engine, Lively Wallpaper)
Choose between **off**, a **periodic snapshot** (default, light) and **moving**, where the glass follows the wallpaper.
Capturing stops while all widgets are covered, and nothing is redrawn while the wallpaper stands still.

## Performance
The glass is only computed again when a widget moves or the wallpaper or settings change. Widgets covered by other
windows are not redrawn, and all updates pause while the PC is locked or the display is off.

## Network access
Only widgets that are in the list load data: weather (open-meteo.com), stocks (Yahoo Finance), news (the RSS address
you set), and your own iCal and Home Assistant addresses. The location comes from the city name in the settings.

## Notes
- CPU and GPU temperatures come from Windows; `--` is shown when the PC doesn't provide them.
- In moving mode, desktop icons below a widget are faintly visible through the glass. While battery saver is on,
  this mode falls back to periodic snapshots. It needs Windows 11; Windows 10 uses snapshots.
- Turn off other widget mods, such as *MacOS Widgets*, so that they don't overlap.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- glass:
  - clear: 92
    $name: Transparency (0-100)
    $name:vi-VN: Độ trong suốt (0-100)
    $description: 0 is fully opaque, 100 is perfectly clear glass
    $description:vi-VN: 0 là đặc hoàn toàn, 100 là kính trong hoàn toàn
  - frost: 2
    $name: Background blur (0-40)
    $name:vi-VN: Độ mờ nền (0-40)
  - lens: 100
    $name: Edge refraction (0-100)
    $name:vi-VN: Khúc xạ ở mép (0-100)
  - dispersion: 20
    $name: Edge colour fringing (0-100)
    $name:vi-VN: Tách màu ở mép (0-100)
  - color: 110
    $name: Background saturation (0-200)
    $name:vi-VN: Độ rực màu nền (0-200)
  - rim: 70
    $name: Rim light (0-100)
    $name:vi-VN: Viền sáng (0-100)
  - shadow: 40
    $name: Shadow (0-100)
    $name:vi-VN: Đổ bóng (0-100)
  - corner: 30
    $name: Corner radius (0-60)
    $name:vi-VN: Bo góc (0-60)
  - text: white
    $name: Text colour
    $name:vi-VN: Màu chữ
    $options:
    - white: Always white (dark glass)
    - black: Always black (light glass)
    - auto: Follow the wallpaper brightness
    $options:vi-VN:
    - white: Luôn trắng (kính tối)
    - black: Luôn đen (kính sáng)
    - auto: Tự động theo độ sáng hình nền
  $name: Liquid Glass
  $name:vi-VN: Kính Liquid Glass
- livewall:
  - mode: snapshot
    $name: Live wallpaper behind the glass
    $name:vi-VN: Hình nền động trong kính
    $description: For Wallpaper Engine, Lively Wallpaper and similar. Without such an app the glass uses the Windows wallpaper.
    $description:vi-VN: Dùng cho Wallpaper Engine, Lively Wallpaper... Không có ứng dụng nào như vậy thì kính dùng ảnh nền của Windows.
    $options:
    - "off": Off (use the Windows wallpaper)
    - snapshot: Periodic snapshot (light)
    - live: Moving (uses more CPU and GPU)
    $options:vi-VN:
    - "off": Tắt (dùng ảnh nền của Windows)
    - snapshot: Ảnh chụp định kỳ (nhẹ)
    - live: Chuyển động (tốn CPU/GPU hơn)
  - interval: 5
    $name: Snapshot interval (seconds, 1-600)
    $name:vi-VN: Chụp lại sau (giây, 1-600)
  - fps: 15
    $name: Frames per second in moving mode (5-30)
    $name:vi-VN: Số khung hình mỗi giây khi chuyển động (5-30)
  $name: Live wallpaper (Wallpaper Engine)
  $name:vi-VN: Hình nền động (Wallpaper Engine)
- layout:
  - cell: 150
    $name: Cell size (100-260)
    $name:vi-VN: Kích thước ô (100-260)
  - gap: 16
    $name: Gap between cells (4-60)
    $name:vi-VN: Khoảng cách giữa các ô (4-60)
  - monitor: 1
    $name: Monitor number
    $name:vi-VN: Màn hình số
  - anchor: right
    $name: Arrange from
    $name:vi-VN: Xếp từ phía
    $options:
    - right: Right
    - left: Left
    $options:vi-VN:
    - right: Bên phải
    - left: Bên trái
  - locked: false
    $name: Lock positions (no dragging)
    $name:vi-VN: Khoá vị trí (không cho kéo)
  $name: Layout
  $name:vi-VN: Bố cục
- language: auto
  $name: Widget language
  $name:vi-VN: Ngôn ngữ của widget
  $options:
  - auto: Same as Windows
  - en: English
  - vi: Tiếng Việt
  $options:vi-VN:
  - auto: Theo Windows
  - en: English
  - vi: Tiếng Việt
- widgets:
  - - type: system
      $name: Type
      $name:vi-VN: Loại
      $options:
      - none: (not used)
      - system: System
      - news: News
      - notes: Notes
      - reminders: Reminders
      - home: Home (Home Assistant)
      - gauges: CPU/GPU gauges
      - photos: Photos
      - weather: Weather
      - stocks: Stocks
      - music: Now playing
      - clock: Clock
      - network: Network
      - calendar: Calendar
      - sun: Sunrise and sunset
      - shortcuts: Shortcuts
      - world: World clocks
      - battery: Battery and Bluetooth
      - screentime: Screen time
      $options:vi-VN:
      - none: (không dùng)
      - system: Hệ thống
      - news: Tin tức
      - notes: Ghi chú
      - reminders: Lời nhắc
      - home: Nhà (Home Assistant)
      - gauges: Đồng hồ đo CPU/GPU
      - photos: Ảnh
      - weather: Thời tiết
      - stocks: Chứng khoán
      - music: Đang phát
      - clock: Đồng hồ
      - network: Mạng
      - calendar: Lịch
      - sun: Mặt trời mọc và lặn
      - shortcuts: Lối tắt
      - world: Giờ thế giới
      - battery: Pin và Bluetooth
      - screentime: Thời gian dùng máy
    - transparency: -1
      $name: Own transparency
      $name:vi-VN: Độ trong suốt riêng
      $description: -1 uses the common value
      $description:vi-VN: -1 là dùng giá trị chung
  - - type: news
    - transparency: -1
  - - type: notes
    - transparency: -1
  - - type: reminders
    - transparency: -1
  - - type: home
    - transparency: -1
  - - type: gauges
    - transparency: -1
  - - type: photos
    - transparency: -1
  - - type: weather
    - transparency: -1
  - - type: stocks
    - transparency: -1
  - - type: music
    - transparency: -1
  - - type: clock
    - transparency: -1
  - - type: network
    - transparency: -1
  - - type: calendar
    - transparency: -1
  - - type: sun
    - transparency: -1
  - - type: shortcuts
    - transparency: -1
  - - type: world
    - transparency: -1
  - - type: battery
    - transparency: -1
  - - type: screentime
    - transparency: -1
  $name: Widgets
  $name:vi-VN: Danh sách widget
- city: London
  $name: City (weather, sunrise and sunset)
  $name:vi-VN: Thành phố (thời tiết, mặt trời mọc và lặn)
- fahrenheit: false
  $name: Show the weather in Fahrenheit
  $name:vi-VN: Dùng độ F cho thời tiết
- stocks: ["^GSPC", "AAPL", "MSFT"]
  $name: Stock symbols (up to 3)
  $name:vi-VN: Mã chứng khoán (tối đa 3)
  $description: Yahoo Finance symbols, for example AAPL, FPT.VN, BTC-USD
  $description:vi-VN: Mã theo Yahoo Finance, ví dụ AAPL, FPT.VN, BTC-USD
- news: https://feeds.bbci.co.uk/news/rss.xml
  $name: News RSS address
  $name:vi-VN: Địa chỉ RSS tin tức
- photos:
  - folder: ""
    $name: Photo folder
    $name:vi-VN: Thư mục ảnh
    $description: Leave empty for the Pictures folder
    $description:vi-VN: Để trống là thư mục Pictures
  - minutes: 30
    $name: Change the photo every (minutes)
    $name:vi-VN: Đổi ảnh sau (phút)
  $name: Photos
  $name:vi-VN: Ảnh
- ical: ""
  $name: iCal calendar address (.ics)
  $name:vi-VN: Địa chỉ lịch iCal (.ics)
  $description: Leave empty to show a month calendar
  $description:vi-VN: Để trống thì hiện lịch tháng
- ha:
  - url: ""
    $name: Address, for example http://homeassistant.local:8123
    $name:vi-VN: Địa chỉ, ví dụ http://homeassistant.local:8123
  - token: ""
    $name: Long-lived access token
    $name:vi-VN: Mã truy cập dài hạn (Long-lived access token)
  - entities: [""]
    $name: Entities (up to 4), for example light.living_room
    $name:vi-VN: Thực thể (tối đa 4), ví dụ light.living_room
  $name: Home Assistant
  $name:vi-VN: Home Assistant
- shortcuts:
  - - name: Explorer
      $name: Name
      $name:vi-VN: Tên
    - target: explorer.exe
      $name: File, folder, app or link
      $name:vi-VN: Tệp, thư mục, ứng dụng hoặc liên kết
  - - name: Settings
    - target: "ms-settings:"
  - - name: Downloads
    - target: "shell:Downloads"
  - - name: Music
    - target: "shell:My Music"
  $name: Shortcuts (up to 4)
  $name:vi-VN: Lối tắt (tối đa 4)
- clocks:
  - - name: London
      $name: Name
      $name:vi-VN: Tên
    - zone: GMT Standard Time
      $name: Windows time zone
      $name:vi-VN: Múi giờ Windows
      $description: Run "tzutil /l" for the list
      $description:vi-VN: Xem danh sách bằng lệnh "tzutil /l"
  - - name: New York
    - zone: Eastern Standard Time
  - - name: Tokyo
    - zone: Tokyo Standard Time
  - - name: Sydney
    - zone: AUS Eastern Standard Time
  $name: World clocks (up to 4)
  $name:vi-VN: Giờ thế giới (tối đa 4)
*/
// ==/WindhawkModSettings==

// The Windhawk API header has already included windows.h
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-W#warnings"
#include <winsock2.h>
#pragma clang diagnostic pop
#include <ws2ipdef.h>
#include <windows.h>
#include <windowsx.h>
#include <iphlpapi.h>
#include <netioapi.h>
#include <initguid.h>
#include <commctrl.h>
#include <d2d1.h>
#include <d3d11.h>
#include <d2d1helper.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <knownfolders.h>
#include <pdh.h>
#include <pdhmsg.h>
#include <psapi.h>
#include <setupapi.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <wincodec.h>
#include <winhttp.h>
#include <wtsapi32.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>
#include <tuple>
#include <vector>

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>

#include <windows.graphics.capture.interop.h>

// windows.graphics.directx.direct3d11.interop.h
extern "C" HRESULT WINAPI CreateDirect3D11DeviceFromDXGIDevice(IDXGIDevice*, ::IInspectable**);
namespace Windows::Graphics::DirectX::Direct3D11 {
MIDL_INTERFACE("A9B3D012-3DF2-4EE3-B8D1-8695F457D3C1")
IDirect3DDxgiInterfaceAccess : public ::IUnknown {
   public:
    virtual HRESULT WINAPI GetInterface(REFIID iid, void** p) = 0;
};
}  // namespace Windows::Graphics::DirectX::Direct3D11
__CRT_UUID_DECL(Windows::Graphics::DirectX::Direct3D11::IDirect3DDxgiInterfaceAccess, 0xA9B3D012, 0x3DF2, 0x4EE3, 0xB8, 0xD1, 0x86,
                0x95, 0xF4, 0x57, 0xD3, 0xC1)

using std::max;
using std::vector;
using std::min;
using std::string;
using std::wstring;

////////////////////////////////////////////////////////////////////////////////
// Common data types

enum Kind {
    K_SYSTEM, K_NEWS, K_NOTES, K_REMINDERS, K_HOME, K_GAUGES, K_PHOTOS, K_WEATHER, K_STOCKS,
    K_MUSIC, K_CLOCK, K_NETWORK, K_CALENDAR, K_SUN, K_SHORTCUTS, K_WORLD, K_BATTERY, K_SCREENTIME,
    K_COUNT
};
struct KindInfo { const wchar_t* id; int cw, ch; };
static const KindInfo kKinds[K_COUNT] = {
    {L"system", 2, 2}, {L"news", 2, 2}, {L"notes", 2, 1}, {L"reminders", 2, 1}, {L"home", 1, 1},
    {L"gauges", 1, 1}, {L"photos", 2, 2}, {L"weather", 2, 1}, {L"stocks", 2, 1}, {L"music", 2, 1},
    {L"clock", 1, 1}, {L"network", 1, 1}, {L"calendar", 2, 1}, {L"sun", 1, 1}, {L"shortcuts", 1, 1},
    {L"world", 2, 1}, {L"battery", 1, 1}, {L"screentime", 1, 1},
};
#define BIT(k) (1u << (k))

struct NamePair { wstring name, value; };
struct WidgetCfg { Kind kind; int tr; };

struct Settings {
    int transparency, blur, refraction, dispersion, saturation, rim, shadow, radius;
    int theme;  // 0 automatic, 1 dark, 2 light
    int cell, gap, monitor;
    bool right, locked, fahrenheit;
    std::vector<WidgetCfg> widgets;
    wstring city, rss, photoDir, ical, haUrl, haToken;
    int photoMin;
    int wallMode, wallEvery, wallFps;  // 0 off, 1 periodic snapshot, 2 moving
    std::vector<wstring> stocks, haEntities;
    std::vector<NamePair> shortcuts, clocks;
};
static Settings S;
static bool g_vi = true;
static unsigned g_kinds = 0;  // widget kinds in use

static const wchar_t* T(const wchar_t* vi, const wchar_t* en) { return g_vi ? vi : en; }

struct Pix { int w = 0, h = 0; std::vector<uint32_t> px; };  // premultiplied BGRA
using PixP = std::shared_ptr<Pix>;

struct Data {
    // System
    int cpu = -1, gpu = -1, mem = -1, disk = -1, cpuT = -1, gpuT = -1, procs = 0, cpus = 0;
    double memUsed = 0, memTot = 0, diskFree = 0, diskTot = 0;
    double down = 0, up = 0;
    std::deque<float> hd, hu;
    // Pin
    bool hasBat = false, charging = false;
    int bat = -1;
    struct Bt { wstring name; int bat; };
    std::vector<Bt> bt;
    // Screen time
    int stTotal = 0;
    std::vector<std::pair<wstring, int>> stTop;
    // Music
    bool music = false, playing = false;
    wstring title, artist, app;
    double pos = 0, dur = 0;
    ULONGLONG posTick = 0;
    PixP art;
    // Notes, reminders
    struct Note { wstring path, title, body; };
    std::vector<Note> notes;
    struct Rem { wstring text; bool done; };
    std::vector<Rem> rems;
    // Weather (local time of the city, in seconds)
    bool wx = false;
    wstring wxCity;
    double temp = 0, tmax = 0, tmin = 0;
    int wcode = 0;
    bool wday = true;
    int wxOff = 0;
    struct Hour { int64_t t; double temp; int code; bool day; };
    std::vector<Hour> hours;
    std::vector<int64_t> rise, set;
    // Stocks
    struct Stock { wstring sym, name; bool ok; double price, chg; std::vector<float> line; };
    std::vector<Stock> stocks;
    // News
    struct News { wstring title, link; PixP img; };
    std::vector<News> news;
    // Photos
    PixP photo;
    wstring photoCap, photoPath;
    bool photoNone = false;
    // Calendar
    struct Ev { int64_t t, e; bool allDay; wstring title; };  // seconds, local time
    std::vector<Ev> evs;
    bool evOk = false;
    // Home Assistant
    struct Ha { wstring id, name, state, unit; };
    std::vector<Ha> ha;
    bool haErr = false;
};
static Data g_d;
static std::mutex g_dMx;

#define WM_DATA (WM_APP + 1)       // wParam: mask of the widget kinds to redraw
#define WM_WALLPAPER (WM_APP + 2)
#define WM_ZORDER (WM_APP + 3)
#define WM_FRAME (WM_APP + 4)

static std::atomic<HWND> g_main{nullptr};
static HANDLE g_stopEv, g_sysWake, g_netWake, g_wallWake;
static std::atomic<unsigned> g_visible{0};  // kinds that are visible
static std::atomic<bool> g_paused{false};   // PC locked or display off
static std::atomic<unsigned> g_refresh{0};  // kinds to reload right away
static std::atomic<int> g_mediaCmd{0};
static float g_scale = 1;                    // pixels per drawing unit
static std::mutex g_haMx;
static std::vector<wstring> g_haToggle;

static bool Stopping() { return WaitForSingleObject(g_stopEv, 0) == WAIT_OBJECT_0; }
static void Notify(unsigned mask) {
    if (HWND h = g_main) PostMessageW(h, WM_DATA, mask, 0);
}

////////////////////////////////////////////////////////////////////////////////
// Settings

template <typename... A>
static wstring StrSetting(PCWSTR fmt, A... a) {
    PCWSTR p = Wh_GetStringSetting(fmt, a...);
    wstring r = p ? p : L"";
    Wh_FreeStringSetting(p);
    return r;
}

static void LoadSettings() {
    S = Settings{};
    auto I = [](PCWSTR n, int lo, int hi) { return std::clamp((int)Wh_GetIntSetting(n), lo, hi); };
    S.transparency = I(L"glass.clear", 0, 100);
    S.blur = I(L"glass.frost", 0, 40);
    S.refraction = I(L"glass.lens", 0, 100);
    S.dispersion = I(L"glass.dispersion", 0, 100);
    S.saturation = I(L"glass.color", 0, 200);
    S.rim = I(L"glass.rim", 0, 100);
    S.shadow = I(L"glass.shadow", 0, 100);
    S.radius = I(L"glass.corner", 0, 60);
    wstring t = StrSetting(L"glass.text");
    S.theme = t == L"auto" ? 0 : t == L"black" ? 2 : 1;
    S.cell = I(L"layout.cell", 100, 260);
    S.gap = I(L"layout.gap", 4, 60);
    S.monitor = I(L"layout.monitor", 1, 16);
    S.right = StrSetting(L"layout.anchor") != L"left";
    S.locked = Wh_GetIntSetting(L"layout.locked") != 0;
    S.fahrenheit = Wh_GetIntSetting(L"fahrenheit") != 0;
    wstring lang = StrSetting(L"language");
    g_vi = lang == L"vi" || (lang != L"en" && PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_VIETNAMESE);

    g_kinds = 0;
    for (int i = 0; i < 60; i++) {
        wstring type = StrSetting(L"widgets[%d].type", i);
        if (type.empty()) break;
        for (int k = 0; k < K_COUNT; k++)
            if (type == kKinds[k].id) {
                S.widgets.push_back({(Kind)k, std::clamp((int)Wh_GetIntSetting(L"widgets[%d].transparency", i), -1, 100)});
                g_kinds |= BIT(k);
            }
    }
    wstring wm = StrSetting(L"livewall.mode");
    S.wallMode = wm == L"off" ? 0 : wm == L"live" ? 2 : 1;
    S.wallEvery = I(L"livewall.interval", 1, 600);
    S.wallFps = I(L"livewall.fps", 5, 30);
    S.city = StrSetting(L"city");
    S.rss = StrSetting(L"news");
    S.photoDir = StrSetting(L"photos.folder");
    S.photoMin = I(L"photos.minutes", 1, 1440);
    S.ical = StrSetting(L"ical");
    if (S.ical.starts_with(L"webcal://")) S.ical = L"https" + S.ical.substr(6);
    S.haUrl = StrSetting(L"ha.url");
    while (S.haUrl.ends_with(L'/')) S.haUrl.pop_back();
    S.haToken = StrSetting(L"ha.token");
    auto list = [](PCWSTR fmt, size_t n) {
        std::vector<wstring> v;
        for (int i = 0; v.size() < n && i < 20; i++) {
            wstring s = StrSetting(fmt, i);
            if (s.empty()) break;
            v.push_back(s);
        }
        return v;
    };
    S.stocks = list(L"stocks[%d]", 3);
    S.haEntities = list(L"ha.entities[%d]", 4);
    for (int i = 0; i < 4; i++) {
        wstring v = StrSetting(L"shortcuts[%d].target", i);
        if (v.empty()) break;
        S.shortcuts.push_back({StrSetting(L"shortcuts[%d].name", i), v});
    }
    for (int i = 0; i < 4; i++) {
        wstring v = StrSetting(L"clocks[%d].zone", i);
        if (v.empty()) break;
        S.clocks.push_back({StrSetting(L"clocks[%d].name", i), v});
    }
}

////////////////////////////////////////////////////////////////////////////////
// Utilities

template <typename I>
struct Com {
    I* p = nullptr;
    Com() = default;
    Com(const Com& o) : p(o.p) { if (p) p->AddRef(); }
    Com(Com&& o) noexcept : p(o.p) { o.p = nullptr; }
    Com& operator=(Com o) noexcept { std::swap(p, o.p); return *this; }
    ~Com() { if (p) p->Release(); }
    I* operator->() const { return p; }
    operator I*() const { return p; }
    I** put() { reset(); return &p; }
    void** putv() { return (void**)put(); }
    void reset() { if (p) { p->Release(); p = nullptr; } }
};

template <typename... A>
static wstring Fmt(PCWSTR f, A... a) {
    wchar_t b[512];
    int n = _snwprintf_s(b, _TRUNCATE, f, a...);
    return n < 0 ? wstring(b) : wstring(b, n);
}
static wstring W8(std::string_view s) {
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    wstring r(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), r.data(), n);
    return r;
}
static string U8(std::wstring_view s) {
    int n = WideCharToMultiByte(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0, nullptr, nullptr);
    string r(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, s.data(), (int)s.size(), r.data(), n, nullptr, nullptr);
    return r;
}
static wstring UrlEnc(const wstring& w) {
    wstring r;
    for (unsigned char c : U8(w))
        if (isalnum(c) || strchr("-_.~", c)) r += (wchar_t)c;
        else r += Fmt(L"%%%02X", c);
    return r;
}
static wstring Trim(const wstring& s) {
    size_t a = s.find_first_not_of(L" \t\r\n\xFEFF\xA0"), b = s.find_last_not_of(L" \t\r\n\xA0");
    return a == wstring::npos ? L"" : s.substr(a, b - a + 1);
}
// Number with the decimal separator of the language
static wstring Num(double v, int dec, bool group = false) {
    wstring s = Fmt(L"%.*f", dec, v);
    if (group) {
        size_t dot = s.find(L'.');
        for (int i = (int)(dot == wstring::npos ? s.size() : dot) - 3; i > (s[0] == L'-' ? 1 : 0); i -= 3) s.insert(i, 1, L',');
    }
    if (g_vi) for (auto& c : s) c = c == L'.' ? L',' : c == L',' ? L'.' : c;
    return s;
}
static wstring KnownFolder(REFKNOWNFOLDERID id) {
    PWSTR p = nullptr;
    wstring r;
    if (SUCCEEDED(SHGetKnownFolderPath(id, 0, nullptr, &p))) r = p;
    CoTaskMemFree(p);
    return r;
}
static const wstring& DataDir() {
    static const wstring d = [] {
        wstring p = KnownFolder(FOLDERID_Documents) + L"\\Liquid Widgets";
        CreateDirectoryW(p.c_str(), nullptr);
        CreateDirectoryW((p + L"\\Notes").c_str(), nullptr);
        return p;
    }();
    return d;
}
static string ReadFileAll(const wstring& path, size_t maxSize) {
    string r;
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return r;
    LARGE_INTEGER sz{};
    GetFileSizeEx(h, &sz);
    r.resize((size_t)min<int64_t>(sz.QuadPart, maxSize));
    DWORD got = 0;
    if (!r.empty() && !ReadFile(h, r.data(), (DWORD)r.size(), &got, nullptr)) got = 0;
    r.resize(got);
    CloseHandle(h);
    return r;
}
static wstring DecodeText(const string& s) {
    if (s.size() >= 2 && (uint8_t)s[0] == 0xFF && (uint8_t)s[1] == 0xFE) return wstring((const wchar_t*)(s.data() + 2), (s.size() - 2) / 2);
    std::string_view v = s;
    if (v.starts_with("\xEF\xBB\xBF")) v.remove_prefix(3);
    return W8(v);
}
// Written through a temporary file so that a partial write loses nothing
static bool WriteFileSafe(const wstring& path, const string& s) {
    wstring tmp = path + L".tmp";
    HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    DWORD n = 0;
    bool ok = WriteFile(h, s.data(), (DWORD)s.size(), &n, nullptr) && n == s.size();
    CloseHandle(h);
    return ok && MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING);
}
static int64_t FtToUnix(FILETIME f) { return (int64_t)(((uint64_t)f.dwHighDateTime << 32 | f.dwLowDateTime) / 10000000) - 11644473600LL; }
static SYSTEMTIME UnixToSt(int64_t t) {
    uint64_t v = (uint64_t)(t + 11644473600LL) * 10000000;
    FILETIME f{(DWORD)v, (DWORD)(v >> 32)};
    SYSTEMTIME st{};
    FileTimeToSystemTime(&f, &st);
    return st;
}
static int64_t StToUnix(const SYSTEMTIME& st) {
    FILETIME f{};
    SystemTimeToFileTime(&st, &f);
    return FtToUnix(f);
}
static int64_t NowUtc() { FILETIME f; GetSystemTimeAsFileTime(&f); return FtToUnix(f); }
static int64_t NowLocal() { SYSTEMTIME st; GetLocalTime(&st); return StToUnix(st); }
static int64_t UtcToLocal(int64_t t) {
    SYSTEMTIME a = UnixToSt(t), b{};
    return SystemTimeToTzSpecificLocalTime(nullptr, &a, &b) ? StToUnix(b) : t;
}
static wstring HM(int64_t t) { SYSTEMTIME s = UnixToSt(t); return Fmt(L"%02d:%02d", s.wHour, s.wMinute); }
static const wchar_t* WeekDay(int d) {
    static const wchar_t* vi[] = {L"Chủ nhật", L"Thứ Hai", L"Thứ Ba", L"Thứ Tư", L"Thứ Năm", L"Thứ Sáu", L"Thứ Bảy"};
    static const wchar_t* en[] = {L"Sunday", L"Monday", L"Tuesday", L"Wednesday", L"Thursday", L"Friday", L"Saturday"};
    return (g_vi ? vi : en)[d % 7];
}
static const wchar_t* MonthEn(int m) {
    static const wchar_t* en[] = {L"January", L"February", L"March", L"April", L"May", L"June", L"July", L"August", L"September", L"October", L"November", L"December"};
    return en[(m + 11) % 12];
}
static wstring MonthName(int m) { return g_vi ? Fmt(L"Tháng %d", m) : wstring(MonthEn(m)); }
static wstring Dur(int64_t sec) {
    int64_t d = sec / 86400, h = sec / 3600 % 24, m = sec / 60 % 60;
    if (d) return Fmt(T(L"%d ngày %d giờ", L"%dd %dh"), (int)d, (int)h);
    if (h) return Fmt(T(L"%d giờ %d phút", L"%dh %dm"), (int)h, (int)m);
    return Fmt(T(L"%d phút", L"%dm"), (int)m);
}

// Decodes an image to fill tw x th (centre crop)
static Com<IWICImagingFactory> Wic() {
    Com<IWICImagingFactory> f;
    CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_IWICImagingFactory, f.putv());
    return f;
}
static PixP DecodeCover(IWICImagingFactory* f, IWICBitmapDecoder* dec, int tw, int th) {
    Com<IWICBitmapFrameDecode> fr;
    if (!dec || FAILED(dec->GetFrame(0, fr.put()))) return nullptr;
    int orient = 1;
    Com<IWICMetadataQueryReader> mq;
    if (SUCCEEDED(fr->GetMetadataQueryReader(mq.put()))) {
        PROPVARIANT v;
        PropVariantInit(&v);
        if (SUCCEEDED(mq->GetMetadataByName(L"/app1/ifd/{ushort=274}", &v)) && v.vt == VT_UI2) orient = v.uiVal;
        PropVariantClear(&v);
    }
    bool swap = orient >= 5;
    UINT iw = 0, ih = 0;
    fr->GetSize(&iw, &ih);
    if (!iw || !ih || iw > 30000 || ih > 30000) return nullptr;
    int bw = swap ? th : tw, bh = swap ? tw : th;
    double k = max((double)bw / iw, (double)bh / ih);
    int sw = max(bw, (int)ceil(iw * k)), sh = max(bh, (int)ceil(ih * k));
    if ((int64_t)sw * sh > 60000000) return nullptr;
    Com<IWICBitmapScaler> sc;
    Com<IWICBitmapClipper> cl;
    Com<IWICFormatConverter> cv;
    WICRect rc{(sw - bw) / 2, (sh - bh) / 2, bw, bh};
    if (FAILED(f->CreateBitmapScaler(sc.put())) || FAILED(sc->Initialize(fr, sw, sh, WICBitmapInterpolationModeFant)) ||
        FAILED(f->CreateBitmapClipper(cl.put())) || FAILED(cl->Initialize(sc, &rc)) || FAILED(f->CreateFormatConverter(cv.put())) ||
        FAILED(cv->Initialize(cl, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)))
        return nullptr;
    std::vector<uint32_t> b((size_t)bw * bh);
    if (FAILED(cv->CopyPixels(nullptr, bw * 4, (UINT)b.size() * 4, (BYTE*)b.data()))) return nullptr;
    auto r = std::make_shared<Pix>();
    r->w = tw;
    r->h = th;
    if (orient <= 1 || orient > 8) { r->px = std::move(b); return r; }
    r->px.resize((size_t)tw * th);
    for (int y = 0; y < th; y++)
        for (int x = 0; x < tw; x++) {
            int sx = x, sy = y;
            switch (orient) {
                case 2: sx = tw - 1 - x; break;
                case 3: sx = tw - 1 - x; sy = th - 1 - y; break;
                case 4: sy = th - 1 - y; break;
                case 5: sx = y; sy = x; break;
                case 6: sx = y; sy = tw - 1 - x; break;
                case 7: sx = th - 1 - y; sy = tw - 1 - x; break;
                case 8: sx = th - 1 - y; sy = x; break;
            }
            r->px[(size_t)y * tw + x] = b[(size_t)sy * bw + sx];
        }
    return r;
}
static PixP DecodeFile(IWICImagingFactory* f, const wstring& path, int w, int h) {
    Com<IWICBitmapDecoder> d;
    if (!f || FAILED(f->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, d.put()))) return nullptr;
    return DecodeCover(f, d, w, h);
}
static PixP DecodeMem(IWICImagingFactory* f, const string& s, int w, int h) {
    Com<IWICStream> st;
    Com<IWICBitmapDecoder> d;
    if (!f || s.empty() || FAILED(f->CreateStream(st.put())) || FAILED(st->InitializeFromMemory((BYTE*)s.data(), (DWORD)s.size())) ||
        FAILED(f->CreateDecoderFromStream(st, nullptr, WICDecodeMetadataCacheOnDemand, d.put())))
        return nullptr;
    return DecodeCover(f, d, w, h);
}

////////////////////////////////////////////////////////////////////////////////
// Wallpaper and the Liquid Glass effect

struct Hit { D2D1_RECT_F r; int id, arg; };

struct GlassMap;

struct Widget {
    Kind kind;
    int idx = 0;              // index among the same kind, part of the storage key
    int cfgTr = -1, tr = -1;  // own transparency: from the settings, in use
    int c = -1, r = -1, cw = 1, ch = 1;
    HWND hwnd = nullptr;
    int x = 0, y = 0, pw = 0, ph = 0;  // position and size of the card (px)
    std::vector<uint32_t> glass;  // the glass, without content
    std::vector<uint32_t> ink;    // text and images on a transparent background
    int inkKey = -1;
    ULONGLONG toneTick = 0;
    std::shared_ptr<GlassMap> map;
    int gx = INT_MIN, gy = INT_MIN;
    bool light = false, dirty = true, covered = false;
    std::vector<Hit> hits;
    int ax = 0, ay = 0;  // start point of the snap animation
};

static RECT g_mon{}, g_work{};
static std::atomic<bool> g_wallOn{false};  // the glass is showing a live wallpaper
static int g_pad = 16;
static int g_trOverride = -1;

struct Backdrop {
    int w = 0, h = 0, div = 1;
    std::vector<uint32_t> px;
    wstring key;
} static g_bd;

// One-dimensional box blur; the stride is in elements
static void BoxBlur(uint32_t* p, int n, int stride, int r, std::vector<uint32_t>& tmp) {
    if (r < 1 || n < 2) return;
    tmp.resize(n);
    for (int i = 0; i < n; i++) tmp[i] = p[(size_t)i * stride];
    int sb = 0, sg = 0, sr = 0, d = 2 * r + 1, mul = 65536 / d;
    auto add = [&](int i, int k) {
        uint32_t c = tmp[std::clamp(i, 0, n - 1)];
        sb += k * (int)(c & 255); sg += k * (int)(c >> 8 & 255); sr += k * (int)(c >> 16 & 255);
    };
    for (int i = -r; i <= r; i++) add(i, 1);
    for (int i = 0; i < n; i++) {
        p[(size_t)i * stride] = 0xFF000000u | (uint32_t)((sr * mul + 32768) >> 16) << 16 | (uint32_t)((sg * mul + 32768) >> 16) << 8 | (uint32_t)((sb * mul + 32768) >> 16);
        add(i + r + 1, 1);
        add(i - r, -1);
    }
}

// Scaling down by div already blurs a little
static int BlurRadius(float blur, int div) { return max(0, (int)lround(blur / div * 0.8f - (div > 1 ? 0.35f : 0))); }

static void BlurPixels(std::vector<uint32_t>& px, int W, int H, int r) {
    if (r < 1) return;
    std::vector<uint32_t> tmp;
    for (int pass = 0; pass < 3; pass++) {
        for (int y = 0; y < H; y++) BoxBlur(&px[(size_t)y * W], W, 1, r, tmp);
        for (int x = 0; x < W; x++) BoxBlur(&px[x], H, W, r, tmp);
    }
}

// Returns true if the backdrop changed
static bool LoadBackdrop(IWICImagingFactory* wic, bool force) {
    int mw = g_mon.right - g_mon.left, mh = g_mon.bottom - g_mon.top;
    wstring path;
    DESKTOP_WALLPAPER_POSITION pos = DWPOS_FILL;
    COLORREF bg = GetSysColor(COLOR_DESKTOP);
    Com<IDesktopWallpaper> dw;
    if (SUCCEEDED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL, IID_IDesktopWallpaper, dw.putv()))) {
        dw->GetPosition(&pos);
        dw->GetBackgroundColor(&bg);
        UINT n = 0;
        dw->GetMonitorDevicePathCount(&n);
        for (UINT i = 0; i < n; i++) {
            PWSTR id = nullptr, wp = nullptr;
            RECT r;
            if (SUCCEEDED(dw->GetMonitorDevicePathAt(i, &id)) && SUCCEEDED(dw->GetMonitorRECT(id, &r)) && r.left == g_mon.left &&
                r.top == g_mon.top && SUCCEEDED(dw->GetWallpaper(id, &wp)) && wp)
                path = wp;
            CoTaskMemFree(id);
            CoTaskMemFree(wp);
        }
    }
    if (path.empty()) {
        wchar_t b[MAX_PATH] = L"";
        SystemParametersInfoW(SPI_GETDESKWALLPAPER, MAX_PATH, b, 0);
        path = b;
    }
    WIN32_FILE_ATTRIBUTE_DATA fa{};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fa)) {
        path = KnownFolder(FOLDERID_RoamingAppData) + L"\\Microsoft\\Windows\\Themes\\TranscodedWallpaper";
        if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fa)) path.clear();
    }
    wstring key = path + Fmt(L"|%u|%u|%d|%x|%d|%d", fa.ftLastWriteTime.dwLowDateTime, fa.nFileSizeLow, (int)pos, (unsigned)bg, mw, mh);
    if (!force && key == g_bd.key) return false;

    float blur = S.blur * g_scale;
    int div = blur >= 1 ? 2 : 1;
    int W = (mw + div - 1) / div, H = (mh + div - 1) / div;
    std::vector<uint32_t> px((size_t)W * H, 0xFF000000u | GetRValue(bg) << 16 | GetGValue(bg) << 8 | GetBValue(bg));

    Com<IWICBitmapDecoder> dec;
    Com<IWICBitmapFrameDecode> fr;
    UINT iw = 0, ih = 0;
    if (!path.empty() && SUCCEEDED(wic->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, dec.put())) &&
        SUCCEEDED(dec->GetFrame(0, fr.put())) && SUCCEEDED(fr->GetSize(&iw, &ih)) && iw && ih) {
        // Target frame of the image relative to the monitor corner (real px)
        double fw = mw, fh = mh, ox = 0, oy = 0;
        if (pos == DWPOS_SPAN) {
            fw = GetSystemMetrics(SM_CXVIRTUALSCREEN);
            fh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
            ox = GetSystemMetrics(SM_XVIRTUALSCREEN) - g_mon.left;
            oy = GetSystemMetrics(SM_YVIRTUALSCREEN) - g_mon.top;
        }
        double kx = 1, ky = 1;
        if (pos == DWPOS_FILL || pos == DWPOS_SPAN) kx = ky = max(fw / iw, fh / ih);
        else if (pos == DWPOS_FIT) kx = ky = min(fw / iw, fh / ih);
        else if (pos == DWPOS_STRETCH) { kx = fw / iw; ky = fh / ih; }
        double dw_ = iw * kx, dh_ = ih * ky;
        bool tile = pos == DWPOS_TILE;
        int x0 = tile ? 0 : (int)lround((ox + (fw - dw_) / 2) / div), y0 = tile ? 0 : (int)lround((oy + (fh - dh_) / 2) / div);
        int sw = max(1, (int)lround(dw_ / div)), sh = max(1, (int)lround(dh_ / div));
        Com<IWICBitmapScaler> sc;
        Com<IWICFormatConverter> cv;
        if ((int64_t)sw * sh < 200000000 && SUCCEEDED(wic->CreateBitmapScaler(sc.put())) &&
            SUCCEEDED(sc->Initialize(fr, sw, sh, WICBitmapInterpolationModeFant)) && SUCCEEDED(wic->CreateFormatConverter(cv.put())) &&
            SUCCEEDED(cv->Initialize(sc, GUID_WICPixelFormat32bppBGR, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom))) {
            // Only read the part that is on the monitor
            int cx0 = max(0, -x0), cy0 = max(0, -y0), cx1 = min(sw, W - x0), cy1 = min(sh, H - y0);
            if (cx1 > cx0 && cy1 > cy0) {
                int cw = cx1 - cx0, ch = cy1 - cy0;
                std::vector<uint32_t> b((size_t)cw * ch);
                WICRect rc{cx0, cy0, cw, ch};
                if (SUCCEEDED(cv->CopyPixels(&rc, cw * 4, (UINT)b.size() * 4, (BYTE*)b.data()))) {
                    if (tile) {
                        for (int y = 0; y < H; y++)
                            for (int x = 0; x < W; x++)
                                if (y % sh < ch && x % sw < cw) px[(size_t)y * W + x] = b[(size_t)(y % sh) * cw + x % sw] | 0xFF000000u;
                    } else {
                        for (int y = 0; y < ch; y++)
                            for (int x = 0; x < cw; x++) px[(size_t)(y + y0 + cy0) * W + x + x0 + cx0] = b[(size_t)y * cw + x] | 0xFF000000u;
                    }
                }
            }
        }
    }
    BlurPixels(px, W, H, BlurRadius(blur, div));
    g_bd.w = W; g_bd.h = H; g_bd.div = div;
    g_bd.px = std::move(px);
    g_bd.key = key;
    return true;
}

struct RGB3 { float r, g, b; };
static inline RGB3 SampleBd(float x, float y) {  // px coordinates on the monitor
    x = std::clamp((x + 0.5f) / g_bd.div - 0.5f, 0.f, g_bd.w - 1.001f);
    y = std::clamp((y + 0.5f) / g_bd.div - 0.5f, 0.f, g_bd.h - 1.001f);
    int ix = (int)x, iy = (int)y, fx = (int)((x - ix) * 256), fy = (int)((y - iy) * 256);
    const uint32_t* p = &g_bd.px[(size_t)iy * g_bd.w + ix];
    uint32_t a = p[0], b = p[1], c = p[g_bd.w], d = p[g_bd.w + 1];
    int wa = (256 - fx) * (256 - fy), wb = fx * (256 - fy), wc = (256 - fx) * fy, wd = fx * fy;
    auto ch = [&](int s) {
        return (float)((a >> s & 255) * wa + (b >> s & 255) * wb + (c >> s & 255) * wc + (d >> s & 255) * wd) * (1 / 65536.f);
    };
    return {ch(16), ch(8), ch(0)};
}

// Refraction offset by distance from the edge (0: edge, 1: end of the bevel), normalised to 1.
// Convex bevel f(t) = (1-(1-t)^4)^(1/4), Snell's law with n = 1.5.
static const float* RefractLut() {
    static float lut[257];
    static bool once = [] {
        float mx = 0;
        for (int i = 0; i <= 256; i++) {
            float t = max(i / 256.f, 0.002f), u = 1 - t, f = powf(max(1 - u * u * u * u, 1e-6f), 0.25f);
            float slope = u * u * u / (f * f * f);
            float a1 = atanf(slope), a2 = asinf(sinf(a1) / 1.5f);
            lut[i] = (0.5f + 0.5f * f) * tanf(a1 - a2);
            mx = max(mx, lut[i]);
        }
        for (float& v : lut) v /= mx;
        return true;
    }();
    (void)once;
    return lut;
}

static int WidgetTr(const Widget& w) { return w.tr >= 0 ? w.tr : g_trOverride >= 0 ? g_trOverride : S.transparency; }

// Signed distance to the card edge with continuous corners as in macOS; also returns the normal
static inline float CardSdf(float x, float y, float hw, float hh, float R, float& nx, float& ny) {
    float ax = fabsf(x) - (hw - R), ay = fabsf(y) - (hh - R), d;
    if (ax > 0 && ay > 0) {
        const float n = 2.6f;
        float px = powf(ax, n - 1), py = powf(ay, n - 1), sum = px * ax + py * ay;
        float len = powf(sum, 1 / n);
        d = len - R;
        float l = sqrtf(px * px + py * py) + 1e-6f;
        nx = px / l; ny = py / l;
        // Divided by the gradient length to keep the rim even around corners
        d /= max(l / powf(len, n - 1), 0.5f);
    } else if (ax > ay) { d = ax - R; nx = 1; ny = 0; }
    else { d = ay - R; nx = 0; ny = 1; }
    if (x < 0) nx = -nx;
    if (y < 0) ny = -ny;
    return d;
}

// Glass map: all the geometry of a card, independent of its position and of the wallpaper.
// Shared by cards of the same size, which makes redrawing for every frame cheap.
struct GlassMap {
    struct Px { int16_t dx, dy; uint16_t q, t, w; uint8_t a, disp; };  // offset in 1/256 px; weights of backdrop, tint and white
    struct Row { int x0, x1; uint32_t first; uint16_t q, t, w; };       // [x0, x1): the flat part in the middle
    int gw = 0, gh = 0, pw = 0, ph = 0, tr = 0;
    bool light = false;
    std::vector<Row> rows;
    std::vector<Px> px;
};
static std::vector<std::weak_ptr<GlassMap>> g_maps;

static std::shared_ptr<GlassMap> GetGlassMap(int pw, int ph, bool light, int tr) {
    std::erase_if(g_maps, [](auto& m) { return m.expired(); });
    const float s = g_scale;
    const int P = g_pad, gw = pw + 2 * P, gh = ph + 2 * P;
    for (auto& wm : g_maps)
        if (auto m = wm.lock(); m && m->pw == pw && m->ph == ph && m->gw == gw && m->light == light && m->tr == tr) return m;

    auto m = std::make_shared<GlassMap>();
    m->pw = pw; m->ph = ph; m->gw = gw; m->gh = gh; m->light = light; m->tr = tr;
    m->rows.resize(gh);
    const float hw = pw / 2.f, hh = ph / 2.f, mn = min(hw, hh);
    const float R = std::clamp(S.radius * s * 1.12f, 1.f, mn);
    const float bez = min(mn * 0.42f, 26 * s), amp = S.refraction / 100.f * bez * 1.25f;
    const float rim = S.rim / 100.f, sh = S.shadow / 100.f * 0.55f, ta = 1 - tr / 100.f;
    const float* lut = RefractLut();
    const float shOff = 3.5f * s, shR = P - shOff - 1;

    for (int gy = 0; gy < gh; gy++) {
        auto& row = m->rows[gy];
        row.x0 = row.x1 = gw;
        row.first = (uint32_t)m->px.size();
        const float y = gy - P + 0.5f - hh, v = (gy - P + 0.5f) / ph;
        const float fade = max(0.f, 1 - v / 0.55f), sheen = (light ? 0.16f : 0.09f) * rim * fade * fade;
        auto coef = [&](float white, float cov, auto& o) {
            const float h = min(1.f, white);
            o.q = (uint16_t)((1 - ta) * (1 - h) * cov * 65535);
            o.t = (uint16_t)(ta * (1 - h) * cov * 65535);
            o.w = (uint16_t)(h * cov * 65535);
        };
        coef(sheen, 1, row);
        // The flat part is always one run, even if rounding leaves out a few pixels
        for (int gx = 0; gx < gw; gx++) {
            float nx, ny;
            if (-CardSdf(gx - P + 0.5f - hw, y, hw, hh, R, nx, ny) < bez) continue;
            if (row.x0 == gw) row.x0 = gx;
            row.x1 = gx + 1;
        }
        for (int gx = 0; gx < gw; gx++) {
            if (gx >= row.x0 && gx < row.x1) continue;
            const float x = gx - P + 0.5f - hw;
            float nx, ny;
            const float d = CardSdf(x, y, hw, hh, R, nx, ny), t = min(-d / bez, 1.f);
            const float cov = std::clamp(0.5f - d, 0.f, 1.f);
            float sa = 0;
            if (cov < 1 && sh > 0) {
                float a, b, ds = CardSdf(x, y - shOff, hw, hh, R, a, b), k = std::clamp(1 - ds / shR, 0.f, 1.f);
                sa = sh * k * k * k;
            }
            GlassMap::Px p{};
            p.a = (uint8_t)((cov + sa * (1 - cov)) * 255 + 0.5f);
            if (cov > 0) {
                const float t1 = max(t, 0.f), k = amp * lut[(int)(t1 * 256)];
                p.dx = (int16_t)std::clamp(-nx * k * 256, -32000.f, 32000.f);
                p.dy = (int16_t)std::clamp(-ny * k * 256, -32000.f, 32000.f);
                p.disp = S.dispersion > 0 && k > 0.4f;
                // Light from the top left, reflected at the bottom right
                const float nl = nx * -0.6f + ny * -0.8f, spec = 0.22f + 0.78f * nl * nl;
                const float edge = std::clamp(1 + d / (1.6f * s), 0.f, 1.f), g = 1 - t1;
                coef(rim * (spec * edge * 0.85f + g * g * g * (0.05f + 0.13f * spec)) + sheen, cov, p);
            }
            m->px.push_back(p);
        }
    }
    m->px.shrink_to_fit();
    g_maps.push_back(m);
    return m;
}

// Portable SIMD (Clang vector extensions): SSE2 on x86, NEON on ARM64
typedef uint8_t V8 __attribute__((vector_size(8)));
typedef uint16_t V16 __attribute__((vector_size(16)));
typedef int16_t S16 __attribute__((vector_size(16)));
typedef uint32_t V32 __attribute__((vector_size(32)));
typedef int32_t S32 __attribute__((vector_size(32)));

static inline V16 Splat(uint16_t v) { return V16{v, v, v, v, v, v, v, v}; }
static inline V16 Widen(const uint32_t* two) {
    V8 b;
    memcpy(&b, two, 8);
    return __builtin_convertvector(b, V16);
}
static inline V16 MulHi(V16 a, V16 b) {
    return __builtin_convertvector((__builtin_convertvector(a, V32) * __builtin_convertvector(b, V32)) >> 16, V16);
}
static inline S16 MulHiS(S16 a, S16 b) {
    return __builtin_convertvector((__builtin_convertvector(a, S32) * __builtin_convertvector(b, S32)) >> 16, S16);
}

static void BuildGlass(Widget& w) {
    const int P = g_pad, gw = w.pw + 2 * P, gh = w.ph + 2 * P;
    w.gx = w.x; w.gy = w.y;
    if (g_bd.px.empty() || g_bd.w < 2 || g_bd.h < 2) {
        w.glass.assign((size_t)gw * gh, 0);
        return;
    }
    const int ox = w.x - g_mon.left, oy = w.y - g_mon.top;
    float lum = 0;
    int cnt = 0;
    for (int y = 4; y < w.ph; y += 12)
        for (int x = 4; x < w.pw; x += 12, cnt++) {
            RGB3 c = SampleBd((float)(ox + x), (float)(oy + y));
            lum += (0.2126f * c.r + 0.7152f * c.g + 0.0722f * c.b) / 255;
        }
    lum /= max(cnt, 1);
    // Hysteresis keeps the text from flickering over a live wallpaper
    const float lim = !w.map ? 0.60f : w.light ? 0.50f : 0.70f;
    const bool light = S.theme == 2 || (S.theme == 0 && lum > lim);
    const ULONGLONG now = GetTickCount64();
    if (!w.map || light == w.light || !g_wallOn) {
        w.light = light;
        w.toneTick = now;
    } else if (now - w.toneTick > 5000) {  // live wallpaper: only after 5 seconds of clearly different brightness
        w.light = light;
        w.toneTick = now;
    }
    if (int tr = WidgetTr(w); !w.map || w.map->pw != w.pw || w.map->ph != w.ph || w.map->gw != gw || w.map->light != w.light || w.map->tr != tr)
        w.map = GetGlassMap(w.pw, w.ph, w.light, tr);
    const GlassMap& m = *w.map;
    w.glass.resize((size_t)gw * gh);

    const int dsp = S.dispersion * 90 / 100;  // 256 * 0.35 = 90
    const int bw = g_bd.w, lim_x = (bw - 1) * 256 - 1, lim_y = (g_bd.h - 1) * 256 - 1;
    const int shift = g_bd.div == 4 ? 2 : g_bd.div == 2 ? 1 : 0, half = (128 << shift) - 128;  // half a cell when scaling
    const uint32_t* bd = g_bd.px.data();
    const V16 sat = Splat((uint16_t)(S.saturation * 4096 / 100));
    const V16 tint = w.light ? V16{252 << 7, 250 << 7, 250 << 7} : V16{28 << 7, 22 << 7, 22 << 7};
    // Bilinear sample; the result is 16-bit B, G, R, x
    auto sample = [&](int x, int y) {
        x = std::clamp((x - half) >> shift, 0, lim_x);
        y = std::clamp((y - half) >> shift, 0, lim_y);
        const uint32_t* p = bd + (size_t)(y >> 8) * bw + (x >> 8);
        const uint16_t fx = x & 255, fy = y & 255, gx = 256 - fx;
        V16 t = (Widen(p) * Splat(256 - fy) + Widen(p + bw) * Splat(fy)) >> 8;
        t *= V16{gx, gx, gx, gx, fx, fx, fx, fx};
        return (t + __builtin_shufflevector(t, t, 4, 5, 6, 7, 4, 5, 6, 7)) >> 8;
    };
    // The part independent of the wallpaper: tint and light (1/128)
    auto base = [&](uint16_t t, uint16_t wh) { return MulHi(tint, Splat(t)) + MulHi(Splat(255 << 7), Splat(wh)) + 64; };
    auto shade = [&](V16 c, V16 q, V16 bs, uint32_t a) -> uint32_t {
        const V16 l = Splat((uint16_t)((c[0] * 19 + c[1] * 183 + c[2] * 54) >> 8));
        const S16 v = (S16)l + MulHiS((S16)((c - l) << 4), (S16)sat);
        c = (V16)__builtin_elementwise_min(__builtin_elementwise_max(v, S16{}), (S16)Splat(255)) << 7;
        c = __builtin_elementwise_min((MulHi(c, q) + bs) >> 7, Splat((uint16_t)a));
        const V8 o = __builtin_convertvector(c, V8);
        uint32_t px;
        memcpy(&px, &o, 4);
        return (px & 0xFFFFFF) | a << 24;
    };
    const V16 maskB{0xFFFF}, maskG{0, 0xFFFF}, maskR{0, 0, 0xFFFF};

    for (int gy = 0; gy < gh; gy++) {
        const auto& row = m.rows[gy];
        const GlassMap::Px* p = m.px.data() + row.first;
        uint32_t* out = &w.glass[(size_t)gy * gw];
        const int py = (oy + gy - P) * 256;
        auto edge = [&](int from, int to) {
            for (int gx = from; gx < to; gx++, p++) {
                if (!(p->q | p->t | p->w)) {
                    out[gx] = (uint32_t)p->a << 24;
                    continue;
                }
                const int px = (ox + gx - P) * 256;
                V16 c = sample(px + p->dx, py + p->dy);
                if (p->disp && dsp) {
                    const int ex = p->dx * dsp >> 8, ey = p->dy * dsp >> 8;
                    c = (c & maskG) | (sample(px + p->dx - ex, py + p->dy - ey) & maskR) |
                        (sample(px + p->dx + ex, py + p->dy + ey) & maskB);
                }
                out[gx] = shade(c, Splat(p->q), base(p->t, p->w), p->a);
            }
        };
        edge(0, row.x0);
        const V16 q = Splat(row.q), bs = base(row.t, row.w);
        for (int gx = row.x0; gx < row.x1; gx++) out[gx] = shade(sample((ox + gx - P) * 256, py), q, bs, 255);
        edge(row.x1, gw);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Live wallpapers (Wallpaper Engine, Lively...): the picture is taken from the app's window

static std::mutex g_wallMx;
static Backdrop g_wallNew;          // new frame, waiting for the UI thread (g_wallMx)
static bool g_wallPending = false;  // (g_wallMx)
static RECT g_wallMon{};            // monitor and scale in use (g_wallMx)
static float g_wallScale = 1;
static std::atomic<int> g_wallGen{0};         // incremented to resend even if the picture is the same

struct WallHost { HWND view = nullptr, print = nullptr, top = nullptr; };

// The wallpaper window that another app has put in WorkerW/Progman
static WallHost FindWallHost(const RECT& mon) {
    struct Ctx { DWORD shell; POINT mid; HWND found; } cx{0, {(mon.left + mon.right) / 2, (mon.top + mon.bottom) / 2}, nullptr};
    HWND prog = FindWindowW(L"Progman", nullptr);
    GetWindowThreadProcessId(prog, &cx.shell);
    auto look = [&](HWND root) {
        EnumChildWindows(root, [](HWND h, LPARAM l) WINAPI -> BOOL {
            auto& c = *(Ctx*)l;
            DWORD pid = 0;
            RECT r;
            GetWindowThreadProcessId(h, &pid);
            if (pid == c.shell || pid == GetCurrentProcessId() || !IsWindowVisible(h) || !GetWindowRect(h, &r) || !PtInRect(&r, c.mid) ||
                r.right - r.left < 640 || r.bottom - r.top < 400) return TRUE;
            c.found = h;
            return FALSE;
        }, (LPARAM)&cx);
        return cx.found != nullptr;
    };
    if (!prog || !look(prog))
        for (HWND w = nullptr; (w = FindWindowExW(nullptr, w, L"WorkerW", nullptr));)
            if (IsWindowVisible(w) && look(w)) break;
    WallHost h;
    if (!cx.found) return h;
    h.view = cx.found;
    h.top = GetAncestor(cx.found, GA_ROOT);
    // The nearest WorkerW doesn't contain the desktop icons
    for (HWND p = cx.found; p; p = GetAncestor(p, GA_PARENT)) {
        wchar_t c[16] = L"";
        GetClassNameW(p, c, 16);
        if (!wcscmp(c, L"WorkerW")) { h.print = p; break; }
        if (p == h.top) break;
    }
    if (!h.print) h.print = h.top;
    return h;
}

// Takes one frame with PrintWindow, scaled down by div
static bool ShotWall(const WallHost& host, const RECT& mon, int div, Backdrop& out) {
    RECT wr;
    if (!GetWindowRect(host.print, &wr)) return false;
    const int w = wr.right - wr.left, h = wr.bottom - wr.top, mw = mon.right - mon.left, mh = mon.bottom - mon.top;
    if (w < 16 || h < 16 || (int64_t)w * h > 100000000) return false;
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
    HDC dc = CreateCompatibleDC(nullptr);
    uint32_t* src = nullptr;
    HBITMAP bm = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, (void**)&src, nullptr, 0);
    bool ok = false;
    if (dc && bm) {
        HGDIOBJ old = SelectObject(dc, bm);
        ok = PrintWindow(host.print, dc, 2 /* PW_RENDERFULLCONTENT */);
        GdiFlush();
        SelectObject(dc, old);
    }
    if (ok) {
        out.div = div;
        out.w = mw / div;
        out.h = mh / div;
        out.px.resize((size_t)out.w * out.h);
        const int ox = mon.left - wr.left, oy = mon.top - wr.top, n = div * div;
        uint32_t first = 0;
        bool flat = true;
        for (int y = 0; y < out.h; y++)
            for (int x = 0; x < out.w; x++) {
                int r = 0, g = 0, b = 0;
                for (int j = 0; j < div; j++) {
                    const uint32_t* p = src + (size_t)std::clamp(oy + y * div + j, 0, h - 1) * w;
                    for (int i = 0; i < div; i++) {
                        uint32_t c = p[std::clamp(ox + x * div + i, 0, w - 1)];
                        r += c >> 16 & 255; g += c >> 8 & 255; b += c & 255;
                    }
                }
                uint32_t c = 0xFF000000u | (r / n) << 16 | (g / n) << 8 | (b / n);
                if (!x && !y) first = c;
                flat &= c == first;
                out.px[(size_t)y * out.w + x] = c;
            }
        ok = !flat;  // a single colour: the app can't be captured this way
    }
    if (bm) DeleteObject(bm);
    if (dc) DeleteDC(dc);
    return ok;
}

namespace wgc = winrt::Windows::Graphics::Capture;
namespace wgd = winrt::Windows::Graphics::DirectX;

// Continuous capture on the GPU; there's only a new frame when the wallpaper really changed
struct LiveWall {
    HWND top = nullptr;
    int fw = 0, fh = 0, level = 0;
    winrt::com_ptr<ID3D11Device> dev;
    winrt::com_ptr<ID3D11DeviceContext> ctx;
    winrt::com_ptr<ID3D11Texture2D> mip, stage;
    winrt::com_ptr<ID3D11ShaderResourceView> srv;
    wgc::Direct3D11CaptureFramePool pool{nullptr};
    wgc::GraphicsCaptureSession ses{nullptr};

    ~LiveWall() {
        try {
            if (ses) ses.Close();
            if (pool) pool.Close();
        } catch (...) {}
    }

    bool Open(HWND h, const RECT& mon, int div) {
        top = h;
        level = div == 4 ? 2 : div == 2 ? 1 : 0;
        try {
            winrt::check_hresult(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
                                                   D3D11_SDK_VERSION, dev.put(), nullptr, ctx.put()));
            winrt::com_ptr<::IInspectable> insp;
            winrt::check_hresult(CreateDirect3D11DeviceFromDXGIDevice(dev.as<IDXGIDevice>().get(), insp.put()));
            wgc::GraphicsCaptureItem item{nullptr};
            winrt::check_hresult(winrt::get_activation_factory<wgc::GraphicsCaptureItem, IGraphicsCaptureItemInterop>()->CreateForWindow(
                h, winrt::guid_of<wgc::GraphicsCaptureItem>(), winrt::put_abi(item)));
            fw = item.Size().Width;
            fh = item.Size().Height;
            pool = wgc::Direct3D11CaptureFramePool::CreateFreeThreaded(insp.as<wgd::Direct3D11::IDirect3DDevice>(),
                                                                       wgd::DirectXPixelFormat::B8G8R8A8UIntNormalized, 1, item.Size());
            ses = pool.CreateCaptureSession(item);
            // The yellow border can't be turned off before Windows 11: falls back to snapshots
            ses.IsCursorCaptureEnabled(false);
            ses.IsBorderRequired(false);

            D3D11_TEXTURE2D_DESC d{};
            d.Width = mon.right - mon.left;
            d.Height = mon.bottom - mon.top;
            d.MipLevels = level + 1;
            d.ArraySize = 1;
            d.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
            d.SampleDesc.Count = 1;
            d.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
            d.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
            winrt::check_hresult(dev->CreateTexture2D(&d, nullptr, mip.put()));
            winrt::check_hresult(dev->CreateShaderResourceView(mip.get(), nullptr, srv.put()));
            d.Width >>= level;
            d.Height >>= level;
            d.MipLevels = 1;
            d.BindFlags = 0;
            d.MiscFlags = 0;
            d.Usage = D3D11_USAGE_STAGING;
            d.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
            winrt::check_hresult(dev->CreateTexture2D(&d, nullptr, stage.put()));
            ses.StartCapture();
            return true;
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Live capture is not available: %08X", (unsigned)e.code());
        }
        return false;
    }

    // 1: new frame, 0: no change, -1: must be reopened
    int Next(const RECT& mon, Backdrop& out) {
        try {
            auto f = pool.TryGetNextFrame();
            if (!f) return 0;
            if (f.ContentSize().Width != fw || f.ContentSize().Height != fh) return -1;
            winrt::com_ptr<ID3D11Texture2D> tex;
            winrt::check_hresult(f.Surface().as<::Windows::Graphics::DirectX::Direct3D11::IDirect3DDxgiInterfaceAccess>()->GetInterface(
                IID_PPV_ARGS(tex.put())));
            RECT wr;
            if (!GetWindowRect(top, &wr)) return -1;
            const int ox = mon.left - wr.left, oy = mon.top - wr.top;
            if (ox < 0 || oy < 0) return -1;
            D3D11_BOX box{(UINT)ox, (UINT)oy, 0, (UINT)min(fw, ox + (int)(mon.right - mon.left)), (UINT)min(fh, oy + (int)(mon.bottom - mon.top)), 1};
            if (box.right <= box.left || box.bottom <= box.top) return -1;
            ctx->CopySubresourceRegion(mip.get(), 0, 0, 0, 0, tex.get(), 0, &box);
            if (level) ctx->GenerateMips(srv.get());
            ctx->CopySubresourceRegion(stage.get(), 0, 0, 0, 0, mip.get(), level, nullptr);
            D3D11_MAPPED_SUBRESOURCE mp;
            winrt::check_hresult(ctx->Map(stage.get(), 0, D3D11_MAP_READ, 0, &mp));
            out.div = 1 << level;
            out.w = (mon.right - mon.left) >> level;
            out.h = (mon.bottom - mon.top) >> level;
            out.px.resize((size_t)out.w * out.h);
            for (int y = 0; y < out.h; y++) memcpy(&out.px[(size_t)y * out.w], (BYTE*)mp.pData + (size_t)y * mp.RowPitch, (size_t)out.w * 4);
            ctx->Unmap(stage.get(), 0);
            return 1;
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Live capture stopped: %08X", (unsigned)e.code());
        }
        return -1;
    }
};

static void WallThread() {
    if (S.wallMode == 0) return;
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    winrt::init_apartment();
    {
        std::unique_ptr<LiveWall> live;
        WallHost host;
        RECT mon{};
        float scale = 1;
        bool noLive = false, sent = false;
        int gen = -1, div = 0;
        uint64_t last = 0;
        ULONGLONG hostDue = 0, due = 0;
        while (!Stopping()) {
            HANDLE hs[] = {g_stopEv, g_wallWake};
            if (!g_visible) {  // all widgets are covered or the display is off
                live.reset();
                WaitForMultipleObjects(2, hs, FALSE, INFINITE);
                due = hostDue = 0;
                continue;
            }
            ULONGLONG now = GetTickCount64();
            if (now < due) {
                WaitForMultipleObjects(2, hs, FALSE, (DWORD)(due - now));
                if (g_wallGen == gen) continue;
                now = GetTickCount64();
            }
            SYSTEM_POWER_STATUS ps{};
            const bool wantLive = S.wallMode == 2 && !noLive && !(GetSystemPowerStatus(&ps) && ps.SystemStatusFlag);
            const DWORD step = wantLive ? 1000 / S.wallFps : S.wallEvery * 1000;
            due = due + step > now ? due + step : now + step;
            if (g_wallGen != gen) {
                std::lock_guard lk(g_wallMx);
                gen = g_wallGen;
                mon = g_wallMon;
                scale = g_wallScale;
                live.reset();
                last = 0;
                hostDue = 0;
            }
            if (now >= hostDue || !IsWindow(host.view)) {
                hostDue = now + 5000;
                WallHost h = FindWallHost(mon);
                if (h.view != host.view || h.top != host.top) {
                    live.reset();
                    last = 0;
                }
                host = h;
            }
            if (!host.view) {
                live.reset();
                if (sent) {  // the wallpaper app was closed: back to the Windows wallpaper
                    sent = false;
                    g_wallOn = false;
                    if (HWND m = g_main) PostMessageW(m, WM_WALLPAPER, 0, 0);
                }
                due = now + 5000;
                continue;
            }
            {
                std::lock_guard lk(g_wallMx);
                if (g_wallPending) continue;  // the UI hasn't drawn the previous frame yet
            }
            const float blur = S.blur * scale;
            const int want = blur < 1 ? 1 : wantLive && blur >= 6 ? 4 : 2;
            Backdrop b;
            if (wantLive) {
                if (!live || div != want) {
                    live = std::make_unique<LiveWall>();
                    div = want;
                    if (!live->Open(host.top, mon, div)) {
                        live.reset();
                        noLive = true;
                        due = 0;
                        continue;
                    }
                }
                int r = live->Next(mon, b);
                if (r < 0) { live.reset(); due = now + 1000; }
                if (r <= 0) continue;
            } else {
                live.reset();
                if (!ShotWall(host, mon, want, b)) continue;
            }
            uint64_t hash = 14695981039346656037ull;
            for (uint32_t& p : b.px) hash = (hash ^ p) * 1099511628211ull;
            if (hash == last) continue;
            last = hash;
            BlurPixels(b.px, b.w, b.h, BlurRadius(blur, b.div));
            {
                std::lock_guard lk(g_wallMx);
                if (gen != g_wallGen) continue;
                g_wallNew = std::move(b);
                g_wallPending = true;
            }
            sent = true;
            if (HWND m = g_main) PostMessageW(m, WM_FRAME, 0, 0);
        }
    }
    winrt::uninit_apartment();
}

// The UI thread takes the new frame; returns false if there is none
static bool TakeWallFrame(Backdrop& old) {
    std::lock_guard lk(g_wallMx);
    if (!g_wallPending) return false;
    g_wallPending = false;
    if (g_wallNew.w != (g_mon.right - g_mon.left) / g_wallNew.div) return false;
    old = std::move(g_bd);
    g_bd = std::move(g_wallNew);
    g_bd.key.clear();
    g_wallOn = true;
    return true;
}

// Whether the backdrop below a card differs between two frames
static bool WallChanged(const Backdrop& a, const Widget& w) {
    const Backdrop& b = g_bd;
    if (a.w != b.w || a.h != b.h || a.div != b.div) return true;
    const int m = (int)(44 * g_scale);
    const int x0 = std::clamp((w.x - (int)g_mon.left - m) / b.div, 0, b.w), x1 = std::clamp((w.x - (int)g_mon.left + w.pw + m) / b.div + 2, 0, b.w);
    const int y0 = std::clamp((w.y - (int)g_mon.top - m) / b.div, 0, b.h), y1 = std::clamp((w.y - (int)g_mon.top + w.ph + m) / b.div + 2, 0, b.h);
    for (int y = y0; y < y1 && x1 > x0; y++)
        if (memcmp(&a.px[(size_t)y * a.w + x0], &b.px[(size_t)y * b.w + x0], (size_t)(x1 - x0) * 4)) return true;
    return false;
}

// Tells the capture thread which monitor is in use and asks for a new frame
static void RestartWall() {
    {
        std::lock_guard lk(g_wallMx);
        g_wallMon = g_mon;
        g_wallScale = g_scale;
        g_wallPending = false;
        g_wallGen++;
    }
    SetEvent(g_wallWake);
}

// ===========================================================================
// Drawing helpers (Direct2D into a shared WIC bitmap, then a layered window)
// ===========================================================================
static Com<ID2D1Factory> g_d2d;
static Com<IDWriteFactory> g_dw;
static Com<IWICImagingFactory> g_wic;
static Com<IWICBitmap> g_rtBmp;
static Com<ID2D1RenderTarget> g_rt;
static Com<ID2D1SolidColorBrush> g_br;
static Com<ID2D1StrokeStyle> g_round;
static HDC g_dibDc;
static HBITMAP g_dib;
static uint32_t* g_dibPx;
static int g_rtW, g_rtH;
static const wchar_t* g_font = L"Segoe UI";
static const wchar_t* g_iconFont = L"Segoe MDL2 Assets";
static std::map<unsigned, Com<IDWriteTextFormat>> g_fmts;
static vector<PixP> g_icons;
static bool g_light, g_textShadow;

enum { H_NEWS = 1, H_NOTE, H_NOTEADD, H_REM, H_REMADD, H_HA, H_PHOTO, H_PREV, H_PLAY, H_NEXT, H_SHORTCUT };
enum { AL = 0, AC = 1, AR = 2, VT = 0, VC = 1, WRAP = 1, ICON = 2 };

using Color = D2D1_COLOR_F;
static Color Col(unsigned rgb, float a = 1) { return D2D1::ColorF(rgb, a); }
static Color Fg(float a = 1) { return g_light ? Col(0x15151A, a) : Col(0xFFFFFF, a); }
static Color Dim() { return Fg(g_light ? .66f : g_textShadow ? .84f : .68f); }
static Color Track() { return Fg(g_light ? .13f : .18f); }
static Color Blue() { return Col(g_light ? 0x0068D9 : 0x3D9BFF); }
static Color Yellow() { return Col(g_light ? 0xA87400 : 0xFFD60A); }
static Color Red() { return Col(g_light ? 0xD92B21 : 0xFF5147); }
static Color Green() { return Col(g_light ? 0x1C8C3B : 0x30D158); }
static Color Orange() { return Col(g_light ? 0xC26A00 : 0xFF9F0A); }

static bool HasFont(const wchar_t* name) {
    Com<IDWriteFontCollection> fc;
    UINT32 i;
    BOOL ok = FALSE;
    if (FAILED(g_dw->GetSystemFontCollection(fc.put()))) return false;
    fc->FindFamilyName(name, &i, &ok);
    return ok;
}

static bool InitDraw() {
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory), nullptr, g_d2d.putv()))) return false;
    if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), (IUnknown**)g_dw.putv()))) return false;
    g_wic = Wic();
    if (!g_wic) return false;
    if (HasFont(L"Segoe UI Variable Display")) g_font = L"Segoe UI Variable Display";
    if (HasFont(L"Segoe Fluent Icons")) g_iconFont = L"Segoe Fluent Icons";
    g_d2d->CreateStrokeStyle(D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND),
                             nullptr, 0, g_round.put());
    return true;
}

static void FreeTarget() {
    g_br.reset();
    g_rt.reset();
    g_rtBmp.reset();
    if (g_dibDc) DeleteDC(g_dibDc);
    if (g_dib) DeleteObject(g_dib);
    g_dibDc = nullptr;
    g_dib = nullptr;
    g_dibPx = nullptr;
    g_rtW = g_rtH = 0;
}

static void FreeDraw() {
    FreeTarget();
    g_fmts.clear();
    g_icons.clear();
    g_round.reset();
    g_wic.reset();
    g_dw.reset();
    g_d2d.reset();
}

static bool EnsureTarget(int w, int h) {
    if (g_rt && w <= g_rtW && h <= g_rtH) return true;
    w = max(w, g_rtW);
    h = max(h, g_rtH);
    FreeTarget();
    if (FAILED(g_wic->CreateBitmap(w, h, GUID_WICPixelFormat32bppPBGRA, WICBitmapCacheOnLoad, g_rtBmp.put()))) return false;
    auto props = D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_SOFTWARE,
                                              D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96, 96);
    if (FAILED(g_d2d->CreateWicBitmapRenderTarget(g_rtBmp, props, g_rt.put()))) return false;
    g_rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    if (FAILED(g_rt->CreateSolidColorBrush(Col(0xFFFFFF), g_br.put()))) return false;
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    g_dibDc = CreateCompatibleDC(nullptr);
    g_dib = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, (void**)&g_dibPx, nullptr, 0);
    if (!g_dibDc || !g_dib) return false;
    SelectObject(g_dibDc, g_dib);
    g_rtW = w;
    g_rtH = h;
    return true;
}

static ID2D1Brush* Br(Color c) {
    g_br->SetColor(c);
    return g_br;
}

static IDWriteTextFormat* Format(float size, int weight, int ha, int va, int flags) {
    unsigned key = unsigned(size * 10) | unsigned(weight / 100) << 12 | ha << 16 | va << 18 | flags << 20;
    auto& f = g_fmts[key];
    if (f) return f;
    bool icon = flags & ICON;
    if (FAILED(g_dw->CreateTextFormat(icon ? g_iconFont : g_font, nullptr, (DWRITE_FONT_WEIGHT)weight, DWRITE_FONT_STYLE_NORMAL,
                                      DWRITE_FONT_STRETCH_NORMAL, size, g_vi ? L"vi-vn" : L"en-us", f.put())))
        return nullptr;
    f->SetTextAlignment(ha == AC ? DWRITE_TEXT_ALIGNMENT_CENTER : ha == AR ? DWRITE_TEXT_ALIGNMENT_TRAILING : DWRITE_TEXT_ALIGNMENT_LEADING);
    f->SetParagraphAlignment(va == VC ? DWRITE_PARAGRAPH_ALIGNMENT_CENTER : DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
    f->SetWordWrapping(flags & WRAP ? DWRITE_WORD_WRAPPING_WRAP : DWRITE_WORD_WRAPPING_NO_WRAP);
    if (!icon) {
        DWRITE_TRIMMING tr{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        Com<IDWriteInlineObject> dots;
        g_dw->CreateEllipsisTrimmingSign(f, dots.put());
        f->SetTrimming(&tr, dots);
    }
    return f;
}

static void Text(const wstring& s, float x, float y, float w, float h, float size, int weight, Color c, int ha = AL, int va = VT, int flags = 0) {
    if (s.empty()) return;
    auto f = Format(size, weight, ha, va, flags);
    if (!f) return;
    auto rc = D2D1::RectF(x, y, x + w, y + h);
    if (g_textShadow) {
        // A soft dark halo keeps white text readable on a light backdrop
        static const struct { float dx, dy, a; } k[] = {{0, 1.f, .26f}, {-1.f, .6f, .13f}, {1.f, .6f, .13f}, {0, -.6f, .10f}, {0, 2.f, .12f}};
        for (auto& o : k)
            g_rt->DrawText(s.c_str(), (UINT32)s.size(), f, D2D1::RectF(x + o.dx, y + o.dy, x + w + o.dx, y + h + o.dy), Br(Col(0, o.a * c.a)));
    }
    g_rt->DrawText(s.c_str(), (UINT32)s.size(), f, rc, Br(c), D2D1_DRAW_TEXT_OPTIONS_CLIP | D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
}

static float TextW(const wstring& s, float size, int weight) {
    Com<IDWriteTextLayout> l;
    auto f = Format(size, weight, AL, VT, 0);
    if (!f || FAILED(g_dw->CreateTextLayout(s.c_str(), (UINT32)s.size(), f, 2000, 200, l.put()))) return 0;
    DWRITE_TEXT_METRICS m{};
    l->GetMetrics(&m);
    return m.widthIncludingTrailingWhitespace;
}

static void Glyph(wchar_t g, float cx, float cy, float size, Color c) {
    Text(wstring(1, g), cx - size, cy - size, size * 2, size * 2, size, 400, c, AC, VC, ICON);
}

static void Fill(float x, float y, float w, float h, float r, Color c) {
    if (w <= 0 || h <= 0) return;
    r = min(r, min(w, h) / 2);
    g_rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x, y, x + w, y + h), r, r), Br(c));
}
static void Line(float x0, float y0, float x1, float y1, float w, Color c) {
    g_rt->DrawLine(D2D1::Point2F(x0, y0), D2D1::Point2F(x1, y1), Br(c), w, g_round);
}
static void Circle(float cx, float cy, float r, Color c, float stroke = 0) {
    auto e = D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r);
    if (stroke > 0) g_rt->DrawEllipse(e, Br(c), stroke);
    else g_rt->FillEllipse(e, Br(c));
}

// Open or closed polyline.
static void Path(const vector<D2D1_POINT_2F>& p, Color c, float stroke, bool fill = false) {
    if (p.size() < 2) return;
    Com<ID2D1PathGeometry> g;
    Com<ID2D1GeometrySink> s;
    if (FAILED(g_d2d->CreatePathGeometry(g.put())) || FAILED(g->Open(s.put()))) return;
    s->BeginFigure(p[0], fill ? D2D1_FIGURE_BEGIN_FILLED : D2D1_FIGURE_BEGIN_HOLLOW);
    s->AddLines(p.data() + 1, (UINT32)p.size() - 1);
    s->EndFigure(fill ? D2D1_FIGURE_END_CLOSED : D2D1_FIGURE_END_OPEN);
    s->Close();
    if (fill) g_rt->FillGeometry(g, Br(c));
    else g_rt->DrawGeometry(g, Br(c), stroke, g_round);
}

static void Ring(float cx, float cy, float r, float w, float frac, Color c) {
    Circle(cx, cy, r, Track(), w);
    frac = std::clamp(frac, 0.f, 1.f);
    if (frac <= 0) return;
    if (frac > .995f) return Circle(cx, cy, r, c, w);
    vector<D2D1_POINT_2F> p;
    int n = max(2, int(frac * 72));
    for (int i = 0; i <= n; i++) {
        float a = 6.2831853f * frac * i / n;
        p.push_back({cx + r * sinf(a), cy - r * cosf(a)});
    }
    Path(p, c, w);
}

static void Image(const PixP& img, float x, float y, float w, float h, float r) {
    if (!img || img->w <= 0) return Fill(x, y, w, h, r, Track());
    Com<ID2D1Bitmap> b;
    auto pf = D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
    if (FAILED(g_rt->CreateBitmap(D2D1::SizeU(img->w, img->h), img->px.data(), img->w * 4, pf, b.put()))) return;
    float k = max(w / img->w, h / img->h);
    Com<ID2D1BitmapBrush> bb;
    if (FAILED(g_rt->CreateBitmapBrush(b, D2D1::BitmapBrushProperties(D2D1_EXTEND_MODE_CLAMP, D2D1_EXTEND_MODE_CLAMP, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR), bb.put())))
        return;
    bb->SetTransform(D2D1::Matrix3x2F::Scale(k, k) * D2D1::Matrix3x2F::Translation(x + (w - img->w * k) / 2, y + (h - img->h * k) / 2));
    g_rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x, y, x + w, y + h), r, r), bb);
}

// Vertical gradient (transparent -> black) under captions.
static void Shade(float x, float y, float w, float h, float r, float from, float a) {
    D2D1_GRADIENT_STOP st[2] = {{0, Col(0, 0)}, {1, Col(0, a)}};
    Com<ID2D1GradientStopCollection> sc;
    Com<ID2D1LinearGradientBrush> lb;
    if (FAILED(g_rt->CreateGradientStopCollection(st, 2, sc.put()))) return;
    if (FAILED(g_rt->CreateLinearGradientBrush(D2D1::LinearGradientBrushProperties(D2D1::Point2F(0, y + h * from), D2D1::Point2F(0, y + h)), sc, lb.put()))) return;
    g_rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x, y, x + w, y + h), r, r), lb);
}

static void AddHit(Widget& w, float x, float y, float cw, float ch, int id, int arg = 0) {
    w.hits.push_back({D2D1::RectF(x, y, x + cw, y + ch), id, arg});
}

static void Spark(const vector<float>& v, float x, float y, float w, float h, Color c, bool fill) {
    if (v.size() < 2) return;
    auto [lo, hi] = std::minmax_element(v.begin(), v.end());
    float a = *lo, d = max(*hi - *lo, 1e-6f);
    vector<D2D1_POINT_2F> p;
    for (size_t i = 0; i < v.size(); i++) p.push_back({x + w * i / (v.size() - 1), y + h - h * (v[i] - a) / d});
    if (fill) {
        auto q = p;
        q.push_back({x + w, y + h});
        q.push_back({x, y + h});
        Color f = c;
        f.a *= .22f;
        Path(q, f, 0, true);
    }
    Path(p, c, 1.6f);
}

// ---------------------------------------------------------------------------
// Weather artwork (WMO codes)
// ---------------------------------------------------------------------------
static const wchar_t* WeatherText(int c) {
    if (c == 0) return T(L"Trời quang", L"Clear");
    if (c == 1) return T(L"Ít mây", L"Mostly clear");
    if (c == 2) return T(L"Có mây", L"Partly cloudy");
    if (c == 3) return T(L"Nhiều mây", L"Cloudy");
    if (c == 45 || c == 48) return T(L"Sương mù", L"Fog");
    if (c >= 51 && c <= 57) return T(L"Mưa phùn", L"Drizzle");
    if (c >= 61 && c <= 67) return T(L"Mưa", L"Rain");
    if ((c >= 71 && c <= 77) || c == 85 || c == 86) return T(L"Tuyết", L"Snow");
    if (c >= 80 && c <= 82) return T(L"Mưa rào", L"Showers");
    if (c >= 95) return T(L"Dông", L"Thunderstorm");
    return L"—";
}

static void Cloud(float cx, float cy, float r, Color c) {
    Circle(cx - r * .45f, cy + r * .12f, r * .36f, c);
    Circle(cx + r * .02f, cy - r * .14f, r * .48f, c);
    Circle(cx + r * .50f, cy + r * .14f, r * .34f, c);
    Fill(cx - r * .78f, cy + r * .06f, r * 1.60f, r * .42f, r * .21f, c);
}

static void WeatherIcon(int code, bool day, float cx, float cy, float r) {
    Color sun = Col(g_light ? 0xF0A000 : 0xFFCC2E), moon = Col(g_light ? 0x6B74B8 : 0xDDE3FF);
    Color cloud = g_light ? Col(0x7F8CA3) : Col(0xF2F5FA), dark = g_light ? Col(0x69758C) : Col(0xC9D1DE);
    Color rain = Col(g_light ? 0x1779E0 : 0x6EC1FF);
    auto body = [&](float x, float y, float q) {
        if (day) {
            Circle(x, y, q * .5f, sun);
            for (int i = 0; i < 8; i++) {
                float a = i * .785398f;
                Line(x + cosf(a) * q * .70f, y + sinf(a) * q * .70f, x + cosf(a) * q * .92f, y + sinf(a) * q * .92f, q * .13f, sun);
            }
        } else {
            vector<D2D1_POINT_2F> p;
            for (int i = 0; i <= 28; i++) {
                float a = -2.2f + 4.4f * i / 28;  // outer arc, left side
                p.push_back({x - cosf(a) * q * .72f, y + sinf(a) * q * .72f});
            }
            float ex = p.back().x, ey = p.back().y, sx = p[0].x, sy = p[0].y;
            for (int i = 1; i < 16; i++) {
                float t = i / 16.f, b = 4 * t * (1 - t);
                p.push_back({ex + (sx - ex) * t - b * q * .62f, ey + (sy - ey) * t});
            }
            Path(p, moon, 0, true);
        }
    };
    if (code <= 1 && code >= 0) return body(cx, cy, r);
    if (code == 2) {
        body(cx + r * .28f, cy - r * .30f, r * .72f);
        return Cloud(cx - r * .10f, cy + r * .22f, r * .88f, cloud);
    }
    if (code == 45 || code == 48) {
        for (int i = 0; i < 4; i++) Line(cx - r * (i % 2 ? .75f : .55f), cy - r * .5f + i * r * .36f, cx + r * (i % 2 ? .55f : .75f), cy - r * .5f + i * r * .36f, r * .15f, dark);
        return;
    }
    bool wet = (code >= 51 && code <= 67) || (code >= 80 && code <= 82), snow = (code >= 71 && code <= 77) || code == 85 || code == 86;
    bool storm = code >= 95;
    if (!wet && !snow && !storm) return Cloud(cx, cy, r, cloud);
    Cloud(cx, cy - r * .24f, r * .92f, dark);
    for (int i = -1; i <= 1; i++) {
        float x = cx + i * r * .42f, y = cy + r * .45f;
        if (snow) Circle(x, y + (i ? 0 : r * .22f), r * .11f, g_light ? Col(0x5B9BD5) : Col(0xFFFFFF));
        else if (!storm || i) Line(x + r * .08f, y, x - r * .08f, y + r * .36f, r * .13f, rain);
    }
    if (storm)
        Path({{cx + r * .12f, cy + r * .18f}, {cx - r * .20f, cy + r * .58f}, {cx, cy + r * .58f}, {cx - r * .10f, cy + r * .95f}, {cx + r * .26f, cy + r * .46f}, {cx + r * .05f, cy + r * .46f}},
             sun, 0, true);
}

// ---------------------------------------------------------------------------
// Time zones
// ---------------------------------------------------------------------------
static bool ZoneNow(const wstring& zone, SYSTEMTIME& out, int& offMin) {
    static std::map<wstring, DYNAMIC_TIME_ZONE_INFORMATION> cache;
    auto it = cache.find(zone);
    if (it == cache.end()) {
        DYNAMIC_TIME_ZONE_INFORMATION z{};
        bool found = false;
        for (DWORD i = 0; EnumDynamicTimeZoneInformation(i, &z) == ERROR_SUCCESS; i++)
            if (!_wcsicmp(z.TimeZoneKeyName, zone.c_str())) {
                found = true;
                break;
            }
        if (!found) z = {};
        it = cache.emplace(zone, z).first;
    }
    if (!it->second.TimeZoneKeyName[0]) return false;
    SYSTEMTIME utc;
    GetSystemTime(&utc);
    if (!SystemTimeToTzSpecificLocalTimeEx(&it->second, &utc, &out)) return false;
    offMin = int((StToUnix(out) - NowLocal() + (StToUnix(out) >= NowLocal() ? 30 : -30)) / 60);
    return true;
}

// ============================================================================
// Widget contents. Everything is drawn in logical units (1x1 card = 150x150).
// ============================================================================

static const float M = 14;  // inner padding

static wstring Pct(int v) {
    return v < 0 ? wstring(L"–") : Fmt(L"%d%%", v);
}

static wstring Temp(double c) {
    return Fmt(L"%d°", (int)std::lround(S.fahrenheit ? c * 9 / 5 + 32 : c));
}

static wstring Rate(double bytes) {
    if (bytes >= 1024.0 * 1024 * 1024) return Num(bytes / (1024.0 * 1024 * 1024), 1) + L" GB/s";
    if (bytes >= 1024.0 * 1024) return Num(bytes / (1024.0 * 1024), 1) + L" MB/s";
    return Num(bytes / 1024.0, bytes < 10240 ? 1 : 0) + L" KB/s";
}

static void AddButton(Widget& w, float cx, float cy, Color c, int id) {
    Circle(cx, cy, 10, Track());
    Glyph(0xE710, cx, cy, 10, c);
    AddHit(w, cx - 13, cy - 13, 26, 26, id);
}

static void Empty(wchar_t glyph, const wstring& s, float W, float y, float h) {
    Glyph(glyph, W / 2, y + h / 2 - 12, 24, Dim());
    Text(s, M, y + h / 2 + 6, W - 2 * M, 34, 11, 400, Dim(), AC, VT, WRAP);
}

static void DrawSystem(Widget&, float W, float H) {
    Data& d = g_d;
    Text(T(L"Hệ thống", L"System"), M, 12, 140, 24, 16, 600, Fg(), AL, VC);
    ULONGLONG up = GetTickCount64() / 60000;
    wstring ut = up >= 1440 ? Fmt(g_vi ? L"%d ngày %d giờ" : L"%dd %dh", (int)(up / 1440), (int)(up / 60 % 24))
                            : Fmt(g_vi ? L"%d giờ %d phút" : L"%dh %dm", (int)(up / 60), (int)(up % 60));
    Text(ut, W - M - 160, 12, 160, 24, 12, 400, Dim(), AR, VC);

    struct { const wchar_t* n; int v; } bars[] = {{L"CPU", d.cpu},
                                                  {L"GPU", d.gpu},
                                                  {T(L"Bộ nhớ", L"Memory"), d.mem},
                                                  {T(L"Ổ đĩa C:", L"Disk C:"), d.disk}};
    float y = 44;
    for (auto& b : bars) {
        Text(b.n, M, y, 160, 18, 13, 500, Fg(0.9f), AL, VC);
        Text(Pct(b.v), W - M - 80, y, 80, 18, 13, 600, Fg(), AR, VC);
        float bw = W - 2 * M;
        Fill(M, y + 21, bw, 6, 3, Track());
        float f = std::clamp(b.v, 0, 100) / 100.0f;
        if (b.v > 0) Fill(M, y + 21, max(6.0f, bw * f), 6, 3, b.v >= 90 ? Red() : b.v >= 75 ? Orange() : Blue());
        y += 35;
    }

    float ty = 190, tw = (W - 2 * M - 8) / 2, th = (H - ty - M - 8) / 2;
    wstring vals[4] = {
        Num(d.memUsed, 1) + L" / " + Num(d.memTot, 1) + L" GB",
        Num(d.diskFree, 1) + L" / " + Num(d.diskTot, 1) + L" GB",
        Fmt(L"%d", d.cpus),
        Fmt(L"%d", d.procs),
    };
    const wchar_t* names[4] = {T(L"Bộ nhớ đã dùng", L"Memory used"), T(L"Ổ đĩa còn trống", L"Disk free"),
                               T(L"Bộ xử lý logic", L"Logical processors"), T(L"Tiến trình đang chạy", L"Running processes")};
    for (int i = 0; i < 4; i++) {
        float x = M + (i % 2) * (tw + 8), yy = ty + (i / 2) * (th + 8);
        Fill(x, yy, tw, th, 11, Fg(0.07f));
        Text(names[i], x + 9, yy + 6, tw - 14, 15, 10.5f, 400, Dim(), AL, VC);
        Text(vals[i], x + 9, yy + 22, tw - 14, 20, 13, 600, Fg(), AL, VC);
    }
}

static void DrawNews(Widget& w, float W, float H) {
    auto& n = g_d.news;
    if (n.empty()) {
        Text(T(L"Tin tức", L"News"), M, 12, 200, 24, 16, 600, Fg(), AL, VC);
        Empty(0xE774, S.rss.empty() ? T(L"Thêm nguồn RSS trong cài đặt", L"Add an RSS feed in settings")
                                    : T(L"Đang tải tin…", L"Loading news…"), W, 40, H - 60);
        return;
    }
    float hh = H - 16 - 2 * 60 - 6;
    Image(n[0].img, 8, 8, W - 16, hh, 19);
    if (!n[0].img) Glyph(0xE774, W / 2, 8 + hh / 2 - 20, 34, Dim());
    Shade(8, 8, W - 16, hh, 19, 0.3f, 0.85f);
    Text(n[0].title, 20, 8 + hh - 70, W - 40, 62, 15, 600, Col(0xFFFFFF), AL, VT, WRAP);
    AddHit(w, 8, 8, W - 16, hh, H_NEWS, 0);
    for (size_t i = 1; i < 3 && i < n.size(); i++) {
        float y = 8 + hh + 6 + (float)(i - 1) * 60;
        Text(n[i].title, M, y + 3, W - 2 * M - 62, 52, 12.5f, 500, Fg(), AL, VC, WRAP);
        Image(n[i].img, W - 12 - 52, y + 3, 52, 52, 11);
        if (!n[i].img) Glyph(0xE774, W - 12 - 26, y + 29, 18, Dim());
        AddHit(w, 8, y, W - 16, 58, H_NEWS, (int)i);
    }
}

static void DrawNotes(Widget& w, float W, float H) {
    auto& n = g_d.notes;
    Text(T(L"Ghi chú", L"Notes"), M, 11, 200, 22, 15, 700, Yellow(), AL, VC);
    if (!n.empty()) Text(Fmt(L"%d", (int)n.size()), W - M - 74, 11, 42, 22, 13, 500, Dim(), AR, VC);
    AddButton(w, W - M - 9, 22, Yellow(), H_NOTEADD);
    if (n.empty()) {
        Empty(0xE70B, T(L"Chưa có ghi chú. Bấm + để tạo.", L"No notes yet. Press + to add one."), W, 34, H - 42);
        return;
    }
    float y = 38;
    for (size_t i = 0; i < 3 && i < n.size(); i++, y += 36) {
        if (i) Line(M, y, W - M, y, 0.7f, Fg(0.12f));
        Text(n[i].title, M, y + 2, W - 2 * M, 17, 12.5f, 600, Fg(), AL, VC);
        Text(n[i].body.empty() ? wstring(T(L"Không có nội dung", L"No additional text")) : n[i].body, M, y + 18, W - 2 * M,
             15, 11, 400, Dim(), AL, VC);
        AddHit(w, 6, y, W - 12, 36, H_NOTE, (int)i);
    }
}

static void DrawReminders(Widget& w, float W, float H) {
    auto& r = g_d.rems;
    int open = 0;
    for (auto& x : r) open += !x.done;
    Text(T(L"Lời nhắc", L"Reminders"), M, 11, 200, 22, 15, 700, Blue(), AL, VC);
    Text(Fmt(L"%d", open), W - M - 74, 11, 42, 22, 15, 700, Fg(), AR, VC);
    AddButton(w, W - M - 9, 22, Blue(), H_REMADD);
    if (r.empty()) {
        Empty(0xE73E, T(L"Không có lời nhắc", L"No reminders"), W, 34, H - 42);
        return;
    }
    float y = 42;
    int shown = 0;
    // Open items first, then the completed ones.
    for (int pass = 0; pass < 2; pass++)
        for (size_t i = 0; i < r.size() && shown < 4; i++) {
            if (r[i].done != (pass == 1)) continue;
            float cy = y + 12;
            if (r[i].done) {
                Circle(M + 8, cy, 7.5f, Blue());
                Glyph(0xE73E, M + 8, cy, 9, Col(0xFFFFFF));
            } else {
                Circle(M + 8, cy, 7, Dim(), 1.4f);
            }
            Text(r[i].text, M + 24, y, W - 2 * M - 24, 24, 12.5f, 500, r[i].done ? Dim() : Fg(), AL, VC);
            AddHit(w, 6, y, W - 12, 24, H_REM, (int)i);
            y += 25;
            shown++;
        }
}

static void DrawHome(Widget& w, float W, float H) {
    Text(T(L"Nhà", L"Home"), M, 11, 90, 20, 14, 700, Orange(), AL, VC);
    Glyph(0xE80F, W - M - 7, 21, 14, Orange());
    if (S.haUrl.empty() || S.haEntities.empty()) {
        Empty(0xE80F, T(L"Thiết lập Home Assistant trong cài đặt", L"Set up Home Assistant in settings"), W, 26, H - 38);
        return;
    }
    if (g_d.haErr || g_d.ha.empty()) {
        Empty(0xE80F, g_d.haErr ? T(L"Không kết nối được", L"Cannot connect") : T(L"Đang kết nối…", L"Connecting…"), W, 26, H - 38);
        return;
    }
    float y = 36;
    for (size_t i = 0; i < g_d.ha.size() && i < 4; i++, y += 26) {
        auto& e = g_d.ha[i];
        bool on = e.state == L"on" || e.state == L"open" || e.state == L"playing" || e.state == L"home";
        bool off = e.state == L"off" || e.state == L"closed" || e.state == L"unavailable";
        Circle(M + 4, y + 13, 4, on ? Yellow() : off ? Track() : Blue());
        wstring st = on && e.state == L"on" ? T(L"Bật", L"On") : off && e.state == L"off" ? T(L"Tắt", L"Off") : e.state + (e.unit.empty() ? L"" : L" " + e.unit);
        float sw = min(60.0f, TextW(st, 11, 500) + 4);
        Text(e.name, M + 14, y, W - 2 * M - 16 - sw, 26, 11.5f, 500, Fg(), AL, VC);
        Text(st, W - M - sw, y, sw, 26, 11, 500, Dim(), AR, VC);
        AddHit(w, 6, y, W - 12, 26, H_HA, (int)i);
    }
}

static void DrawGauges(Widget&, float W, float H) {
    Data& d = g_d;
    auto level = [](int v) { return v >= 85 ? Red() : v >= 65 ? Orange() : Green(); };
    struct { int v; const wchar_t* n; bool t; } g[] = {
        {d.cpuT, L"CPU °C", true}, {d.gpuT, L"GPU °C", true}, {d.cpu, L"CPU", false}, {d.gpu, L"GPU", false}};
    float ox = W / 2 - 31, oy = H / 2 - 31;
    for (int i = 0; i < 4; i++) {
        float cx = ox + (i % 2) * 62.0f, cy = oy + (i / 2) * 62.0f;
        Ring(cx, cy, 25, 5.5f, std::clamp(g[i].v, 0, 100) / 100.0f, g[i].t ? level(g[i].v) : Blue());
        wstring v = g[i].v < 0 ? wstring(L"–") : g[i].t ? Fmt(L"%d°", g[i].v) : Fmt(L"%d", g[i].v);
        Text(v, cx - 22, cy - 13, 44, 17, 14, 700, Fg(), AC, VC);
        Text(g[i].n, cx - 22, cy + 3, 44, 11, 7.5f, 600, Dim(), AC, VC);
    }
}

static void DrawPhotos(Widget& w, float W, float H) {
    if (!g_d.photo) {
        Empty(0xE8B9, g_d.photoNone ? T(L"Không tìm thấy ảnh. Chọn thư mục trong cài đặt.", L"No photos found. Choose a folder in settings.")
                                    : T(L"Đang tải ảnh…", L"Loading photo…"), W, 0, H);
        return;
    }
    Image(g_d.photo, 8, 8, W - 16, H - 16, 19);
    if (!g_d.photoCap.empty()) {
        Shade(8, 8, W - 16, H - 16, 19, 0.65f, 0.6f);
        Text(g_d.photoCap, 22, H - 46, W - 44, 26, 15, 600, Col(0xFFFFFF), AL, VC);
    }
    AddHit(w, 8, 8, W - 16, H - 16, H_PHOTO);
}

static void DrawWeather(Widget&, float W, float H) {
    Data& d = g_d;
    if (!d.wx) {
        Empty(0xE706, S.city.empty() ? T(L"Nhập thành phố trong cài đặt", L"Set a city in settings")
                                     : T(L"Đang tải thời tiết…", L"Loading weather…"), W, 0, H);
        return;
    }
    Text(d.wxCity, M, 10, 170, 20, 14, 600, Fg(), AL, VC);
    Text(Temp(d.temp), M - 2, 28, 130, 48, 40, 300, Fg(), AL, VC);
    WeatherIcon(d.wcode, d.wday, W - M - 12, 22, 10);
    Text(WeatherText(d.wcode), W - M - 170, 36, 170, 18, 12, 500, Fg(), AR, VC);
    Text(wstring(L"↑") + Temp(d.tmax) + L"  ↓" + Temp(d.tmin), W - M - 170, 54, 170, 18, 12, 400, Dim(), AR, VC);
    // The forecast starts at midnight: skip the hours that are over.
    const int64_t now = (int64_t)time(nullptr) + d.wxOff;
    size_t first = 0;
    while (first < d.hours.size() && d.hours[first].t + 3600 <= now) first++;
    int n = min(6, (int)(d.hours.size() - first));
    float cw = (W - 2 * 8) / 6;
    for (int i = 0; i < n; i++) {
        auto& h = d.hours[first + i];
        float cx = 8 + cw * (i + 0.5f);
        SYSTEMTIME st = UnixToSt(h.t);
        Text(i ? Fmt(g_vi ? L"%d giờ" : L"%02d:00", st.wHour) : wstring(T(L"Bây giờ", L"Now")), cx - 26, 80, 52, 14, 10, 500, Dim(), AC, VC);
        WeatherIcon(h.code, h.day, cx, 107, 8.5f);
        Text(Temp(h.temp), cx - 26, 122, 52, 17, 12.5f, 600, Fg(), AC, VC);
    }
}

static void DrawStocks(Widget&, float W, float H) {
    auto& s = g_d.stocks;
    if (s.empty()) {
        Empty(0xE9D2, S.stocks.empty() ? T(L"Thêm mã chứng khoán trong cài đặt", L"Add symbols in settings")
                                       : T(L"Đang tải bảng giá…", L"Loading quotes…"), W, 0, H);
        return;
    }
    float rh = (H - 16) / 3;
    for (size_t i = 0; i < s.size() && i < 3; i++) {
        float y = 8 + rh * i;
        auto& q = s[i];
        if (i) Line(M, y, W - M, y, 0.7f, Fg(0.12f));
        wstring sym = q.sym;  // hide Yahoo's index mark and exchange suffix
        if (sym[0] == L'^') sym.erase(0, 1);
        if (size_t e = sym.find_first_of(L".="); e != wstring::npos && e) sym.resize(e);
        Text(sym, M, y + 4, 92, 19, 13, 700, Fg(), AL, VC);
        Text(q.name, M, y + 22, 92, 15, 10, 400, Dim(), AL, VC);
        if (!q.ok) {
            Text(T(L"Không có dữ liệu", L"No data"), W - M - 150, y, 150, rh, 11, 400, Dim(), AR, VC);
            continue;
        }
        Color c = q.chg >= 0 ? Green() : Red();
        Spark(q.line, 112, y + 10, 78, rh - 20, c, true);
        double a = std::fabs(q.price);
        Text(Num(q.price, a >= 10000 ? 0 : a >= 1 ? 2 : 4, true), W - M - 104, y + 3, 104, 18, 13, 600, Fg(), AR, VC);
        wstring p = (q.chg >= 0 ? L"+" : L"−") + Num(std::fabs(q.chg), 2) + L"%";
        float pw = TextW(p, 10.5f, 600) + 12;
        Fill(W - M - pw, y + 23, pw, 16, 5, c);
        Text(p, W - M - pw, y + 23, pw, 16, 10.5f, 600, Col(0xFFFFFF), AC, VC);
    }
}

static double MusicPos() {
    double p = g_d.pos;
    if (g_d.playing) p += (GetTickCount64() - g_d.posTick) / 1000.0;
    return std::clamp(p, 0.0, max(g_d.dur, 0.0));
}

static void DrawMusic(Widget& w, float W, float H) {
    Data& d = g_d;
    float a = H - 28;
    Image(d.art, M, M, a, a, 14);
    if (!d.art) Glyph(0xEC4F, M + a / 2, M + a / 2, 38, Dim());
    float x = M + a + 13, rw = W - M - x;
    if (!d.music) {
        Text(T(L"Không phát nhạc", L"Not playing"), x, 0, rw, H, 13, 500, Dim(), AL, VC, WRAP);
        return;
    }
    wstring st = d.playing ? T(L"ĐANG PHÁT", L"PLAYING") : T(L"TẠM DỪNG", L"PAUSED");
    if (!d.app.empty()) {
        wstring up = d.app;
        CharUpperW(up.data());
        st += L" · " + up;
    }
    Text(st, x, 13, rw, 14, 9, 600, Dim(), AL, VC);
    Text(d.title, x, 28, rw, 20, 14, 600, Fg(), AL, VC);
    Text(d.artist, x, 47, rw, 17, 12, 400, Dim(), AL, VC);
    double p = MusicPos();
    Fill(x, 73, rw, 4, 2, Track());
    if (d.dur > 0) {
        Fill(x, 73, max(4.0f, (float)(rw * p / d.dur)), 4, 2, Fg());
        auto ms = [](double s) { return Fmt(L"%d:%02d", (int)s / 60, (int)s % 60); };
        Text(ms(p), x, 79, 60, 13, 9.5f, 400, Dim(), AL, VC);
        Text(ms(d.dur), x + rw - 60, 79, 60, 13, 9.5f, 400, Dim(), AR, VC);
    }
    float cx = x + rw / 2, cy = 114;
    Glyph(0xE892, cx - 42, cy, 17, Fg());
    Glyph(d.playing ? 0xE769 : 0xE768, cx, cy, 23, Fg());
    Glyph(0xE893, cx + 42, cy, 17, Fg());
    AddHit(w, cx - 60, cy - 17, 36, 34, H_PREV);
    AddHit(w, cx - 19, cy - 17, 38, 34, H_PLAY);
    AddHit(w, cx + 24, cy - 17, 36, 34, H_NEXT);
}

static void DrawClock(Widget&, float W, float H) {
    SYSTEMTIME st;
    GetLocalTime(&st);
    Text(WeekDay(st.wDayOfWeek), 6, H / 2 - 48, W - 12, 20, 13, 600, Red(), AC, VC);
    Text(Fmt(L"%02d:%02d", st.wHour, st.wMinute), 0, H / 2 - 30, W, 56, 46, 600, Fg(), AC, VC);
    wstring dt = g_vi ? Fmt(L"%d tháng %d", st.wDay, st.wMonth) : Fmt(L"%s %d", MonthEn(st.wMonth), st.wDay);
    Text(dt, 6, H / 2 + 27, W - 12, 20, 13, 500, Dim(), AC, VC);
}

static void DrawNetwork(Widget&, float W, float H) {
    Data& d = g_d;
    Text(T(L"Mạng", L"Network"), M, 10, W - 2 * M, 20, 13, 600, Dim(), AL, VC);
    auto row = [&](float y, wchar_t g, double v, const std::deque<float>& h, Color c) {
        Glyph(g, M + 6, y + 10, 12, c);
        Text(Rate(v), M + 18, y, W - 2 * M - 18, 20, 14, 600, Fg(), AL, VC);
        if (h.size() > 1) {
            vector<float> l(h.begin(), h.end());
            float mx = 1;
            for (float f : l) mx = max(mx, f);
            if (mx > 1024) Spark(l, M, y + 23, W - 2 * M, 21, c, true);
            else Line(M, y + 43, W - M, y + 43, 1.2f, c);
        }
    };
    row(33, 0xE74B, d.down, d.hd, Blue());
    row(H - 63, 0xE74A, d.up, d.hu, Orange());
}

static void MonthGrid(const SYSTEMTIME& st, float x, float y, float w, float h) {
    SYSTEMTIME f = st;
    f.wDay = 1;
    f.wHour = f.wMinute = f.wSecond = f.wMilliseconds = 0;
    int64_t t0 = StToUnix(f);
    int first = UnixToSt(t0).wDayOfWeek;
    if (g_vi) first = (first + 6) % 7;  // weeks start on Monday
    int next = st.wMonth == 12 ? 1 : st.wMonth + 1;
    int days = 28;
    while (days < 31 && UnixToSt(t0 + days * 86400LL).wMonth != next) days++;
    float cw = w / 7, ch = h / 7;
    static const wchar_t* vi[] = {L"2", L"3", L"4", L"5", L"6", L"7", L"CN"};
    static const wchar_t* en[] = {L"S", L"M", L"T", L"W", L"T", L"F", L"S"};
    for (int i = 0; i < 7; i++) Text(g_vi ? vi[i] : en[i], x + cw * i, y, cw, ch, 9, 600, Dim(), AC, VC);
    for (int d = 1; d <= days; d++) {
        int p = first + d - 1;
        float cx = x + cw * (p % 7 + 0.5f), cy = y + ch * (p / 7 + 1.5f);
        bool today = d == st.wDay;
        if (today) Circle(cx, cy, min(cw, ch) * 0.52f, Red());
        bool weekend = g_vi ? p % 7 >= 5 : (p % 7 == 0 || p % 7 == 6);
        Text(Fmt(L"%d", d), cx - cw / 2, cy - ch / 2, cw, ch, 10, today ? 700 : 500, today ? Col(0xFFFFFF) : weekend ? Dim() : Fg(), AC, VC);
    }
}

static void DrawCalendar(Widget&, float W, float H) {
    SYSTEMTIME st;
    GetLocalTime(&st);
    Text(WeekDay(st.wDayOfWeek), M, 14, 100, 18, 13, 700, Red(), AL, VC);
    Text(Fmt(L"%d", st.wDay), M - 2, 32, 100, 60, 50, 400, Fg(), AL, VC);
    Text(MonthName(st.wMonth), M, 94, 100, 18, 13, 500, Dim(), AL, VC);
    Text(Fmt(L"%d", st.wYear), M, 112, 100, 16, 11, 400, Dim(), AL, VC);
    float x = 122, rw = W - x - M;
    if (!g_d.evOk) {
        MonthGrid(st, x, 10, rw, H - 20);
        return;
    }
    int64_t now = NowLocal(), today = now - now % 86400;
    float y = 14;
    int n = 0;
    static const unsigned cols[] = {0x0A84FF, 0x30D158, 0xFF9F0A};
    for (auto& e : g_d.evs) {
        if (e.e <= now || n >= 3) continue;
        Fill(x, y + 2, 3.5f, 32, 1.7f, Col(cols[n % 3]));
        Text(e.title, x + 11, y, rw - 11, 18, 12.5f, 600, Fg(), AL, VC);
        int64_t day = (e.t - e.t % 86400 - today) / 86400;
        wstring when;
        if (day == 1) when = T(L"Ngày mai", L"Tomorrow");
        else if (day > 1) {
            SYSTEMTIME s = UnixToSt(e.t);
            when = g_vi ? Fmt(L"%d/%d", s.wDay, s.wMonth) : Fmt(L"%s %d", MonthEn(s.wMonth), s.wDay);
        }
        wstring hm = e.allDay ? wstring(T(L"Cả ngày", L"All day")) : HM(e.t % 86400) + (e.e > e.t ? L" – " + HM(e.e % 86400) : L"");
        Text(when.empty() ? hm : when + L", " + hm, x + 11, y + 18, rw - 11, 16, 11, 400, Dim(), AL, VC);
        y += 42;
        n++;
    }
    if (!n) Text(T(L"Không có sự kiện sắp tới", L"No upcoming events"), x, 0, rw, H, 13, 400, Dim(), AC, VC, WRAP);
}

static void DrawSun(Widget&, float W, float H) {
    Data& d = g_d;
    if (d.rise.empty() || d.set.empty()) {
        Empty(0xE706, S.city.empty() ? T(L"Nhập thành phố trong cài đặt", L"Set a city in settings") : T(L"Đang tải…", L"Loading…"), W, 0, H);
        return;
    }
    int64_t now = NowUtc() + d.wxOff;
    // Next event: sunrise or sunset.
    size_t di = 0;
    while (di + 1 < d.set.size() && now >= d.set[di]) di++;
    bool rising = now < d.rise[min(di, d.rise.size() - 1)];
    int64_t main = rising ? d.rise[min(di, d.rise.size() - 1)] : d.set[di];
    Glyph(rising ? 0xE74A : 0xE74B, M + 5, 21, 10, Orange());
    Text(rising ? T(L"Bình minh", L"Sunrise") : T(L"Hoàng hôn", L"Sunset"), M + 14, 11, W - 2 * M - 14, 20, 12.5f, 600, Orange(), AL, VC);
    Text(HM(main % 86400), M, 30, W - 2 * M, 34, 28, 500, Fg(), AL, VC);

    // Curve across today; the horizon sits at the sunrise/sunset height.
    int64_t day0 = now - now % 86400;
    double r = (double)(d.rise[0] % 86400) / 86400, s = (double)(d.set[0] % 86400) / 86400;
    double noon = (r + s) / 2;
    double hor = std::cos((s - noon) * 2 * 3.14159265);
    float x0 = M, cw = W - 2 * M, cy = 92, amp = 17;
    auto yOf = [&](double t) { return (float)(cy - std::cos((t - noon) * 2 * 3.14159265) * amp); };
    vector<D2D1_POINT_2F> pts;
    for (int i = 0; i <= 40; i++) pts.push_back({x0 + cw * i / 40, yOf(i / 40.0)});
    float hy = (float)(cy - hor * amp);
    Path(pts, Fg(0.35f), 2);
    Line(x0, hy, x0 + cw, hy, 0.8f, Fg(0.3f));
    double t = (double)(now - day0) / 86400;
    float sx = x0 + cw * (float)t, sy = yOf(t);
    bool up = t > r && t < s;
    if (up) Circle(sx, sy, 8, Col(0xFFD60A, 0.3f));
    Circle(sx, sy, 4.5f, up ? Yellow() : Fg(0.7f));
    int64_t other = rising ? d.set[di] : d.rise[min(di + 1, d.rise.size() - 1)];
    Text((rising ? T(L"Hoàng hôn: ", L"Sunset: ") : T(L"Bình minh: ", L"Sunrise: ")) + HM(other % 86400), M, 119, W - 2 * M, 18, 11, 400, Dim(), AL, VC);
}

static void DrawShortcuts(Widget& w, float W, float H) {
    float t = 58, g = 8, ox = (W - 2 * t - g) / 2, oy = (H - 2 * t - g) / 2;
    if (S.shortcuts.empty()) {
        Empty(0xE710, T(L"Thêm lối tắt trong cài đặt", L"Add shortcuts in settings"), W, 0, H);
        return;
    }
    for (size_t i = 0; i < S.shortcuts.size() && i < 4; i++) {
        float x = ox + (i % 2) * (t + g), y = oy + (i / 2) * (t + g);
        Fill(x, y, t, t, 14, Fg(0.09f));
        if (i < g_icons.size() && g_icons[i]) Image(g_icons[i], x + t / 2 - 14, y + 8, 28, 28, 0);
        else {
            wstring tg = S.shortcuts[i].value;
            CharLowerW(tg.data());
            wchar_t gl = tg.find(L"settings") != wstring::npos   ? 0xE713
                         : tg.find(L"download") != wstring::npos ? 0xE896
                         : tg.find(L"music") != wstring::npos    ? 0xEC4F
                                                                 : 0xE8B7;
            Glyph(gl, x + t / 2, y + 22, 22, Fg());
        }
        Text(S.shortcuts[i].name, x + 2, y + 39, t - 4, 14, 9, 500, Fg(0.85f), AC, VC);
        AddHit(w, x, y, t, t, H_SHORTCUT, (int)i);
    }
}

static void DrawWorld(Widget&, float W, float H) {
    size_t n = min<size_t>(4, S.clocks.size());
    if (!n) {
        Empty(0xE774, T(L"Thêm đồng hồ trong cài đặt", L"Add clocks in settings"), W, 0, H);
        return;
    }
    float cw = (W - 16) / 4, off = (W - cw * n) / 2;
    int64_t local = NowLocal();
    for (size_t i = 0; i < n; i++) {
        float cx = off + cw * (i + 0.5f), cy = 52, R = 30;
        SYSTEMTIME st;
        int om = 0;
        bool ok = ZoneNow(S.clocks[i].value, st, om);
        bool day = ok && st.wHour >= 6 && st.wHour < 18;
        Circle(cx, cy, R, day ? Col(0xFAFAFC) : Col(0x1C1C1E, 0.92f));
        Color ink = day ? Col(0x111111) : Col(0xF5F5F7);
        for (int k = 0; k < 12; k++) {
            float a = k * 3.14159265f / 6, sn = std::sin(a), cs = -std::cos(a);
            float r0 = k % 3 ? R - 5 : R - 7;
            Color c = ink;
            c.a = k % 3 ? 0.4f : 0.9f;
            Line(cx + sn * r0, cy + cs * r0, cx + sn * (R - 3), cy + cs * (R - 3), k % 3 ? 1 : 1.6f, c);
        }
        if (ok) {
            float mA = st.wMinute * 3.14159265f / 30, hA = (st.wHour % 12 + st.wMinute / 60.0f) * 3.14159265f / 6;
            Line(cx, cy, cx + std::sin(hA) * 14, cy - std::cos(hA) * 14, 2.8f, ink);
            Line(cx, cy, cx + std::sin(mA) * 22, cy - std::cos(mA) * 22, 1.9f, ink);
            Circle(cx, cy, 2.4f, Orange());
        }
        Text(S.clocks[i].name, cx - cw / 2 + 1, 88, cw - 2, 17, 11.5f, 600, Fg(), AC, VC);
        if (!ok) {
            Text(T(L"Sai múi giờ", L"Bad zone"), cx - cw / 2, 105, cw, 14, 9.5f, 400, Red(), AC, VC);
            continue;
        }
        int64_t zt = StToUnix(st), dd = zt / 86400 - local / 86400;
        int diff = (int)std::lround((zt - local) / 900.0) * 15;
        Text(dd == 0 ? T(L"Hôm nay", L"Today") : dd > 0 ? T(L"Ngày mai", L"Tomorrow") : T(L"Hôm qua", L"Yesterday"), cx - cw / 2, 105, cw, 14, 10, 400, Dim(), AC, VC);
        wstring o = diff % 60 ? Fmt(L"%s%d:%02d", diff < 0 ? L"−" : L"+", std::abs(diff) / 60, std::abs(diff) % 60)
                              : Fmt(L"%s%d", diff < 0 ? L"−" : L"+", std::abs(diff) / 60);
        Text(o + (g_vi ? L" giờ" : L"h"), cx - cw / 2, 119, cw, 14, 10, 400, Dim(), AC, VC);
    }
}

static void DrawBattery(Widget&, float W, float H) {
    Data& d = g_d;
    bool list = !d.bt.empty();
    float cx = W / 2, cy = list ? 43 : H / 2 - 8, R = list ? 28 : 40;
    Color c = !d.hasBat || d.charging || d.bat > 20 ? Green() : Red();
    Ring(cx, cy, R, list ? 6 : 8, d.hasBat ? d.bat / 100.0f : 1, c);
    if (d.hasBat) {
        Text(Fmt(L"%d%%", d.bat), cx - R, cy - 12, 2 * R, 24, list ? 14 : 19, 700, Fg(), AC, VC);
        if (d.charging) Glyph(0xE945, cx, cy + (list ? 14 : 21), list ? 9 : 12, c);
    } else {
        Glyph(0xE7E8, cx, cy, list ? 20 : 28, c);
    }
    if (!list) {
        Text(!d.hasBat ? T(L"Nguồn điện AC", L"AC power") : d.charging ? T(L"Đang sạc", L"Charging") : T(L"Pin", L"Battery"), 6, H - 32, W - 12, 18, 11.5f, 500, Dim(), AC, VC);
        return;
    }
    float y = 80;
    for (size_t i = 0; i < d.bt.size() && i < 3; i++, y += 20) {
        auto& b = d.bt[i];
        wstring lo = b.name;
        CharLowerW(lo.data());
        auto has = [&](const wchar_t* s) { return lo.find(s) != wstring::npos; };
        wchar_t g = has(L"mouse") || has(L"chuột") ? 0xE962
                    : has(L"key")                  ? 0xE765
                    : has(L"phone") && !has(L"head") && !has(L"ear") ? 0xE8EA
                    : has(L"buds") || has(L"pods") || has(L"head") || has(L"ear") || has(L"wh-") || has(L"wf-") ? 0xE7F6
                                                                                             : 0xE702;
        Glyph(g, M + 6, y + 10, 12, Dim());
        float pw = b.bat >= 0 ? 32 : 0;
        Text(b.name, M + 18, y, W - 2 * M - 18 - pw, 20, 11, 500, Fg(), AL, VC);
        if (b.bat >= 0) Text(Fmt(L"%d%%", b.bat), W - M - 32, y, 32, 20, 11, 600, b.bat > 20 ? Green() : Red(), AR, VC);
    }
}

static void DrawScreenTime(Widget&, float W, float H) {
    Data& d = g_d;
    Text(T(L"Thời gian sử dụng", L"Screen Time"), M, 10, W - 2 * M, 18, 11.5f, 600, Dim(), AL, VC);
    Text(Dur(d.stTotal), M, 27, W - 2 * M, 28, 21, 600, Fg(), AL, VC);
    static const unsigned cols[] = {0x0A84FF, 0xFF9F0A, 0x30D158};
    if (d.stTop.empty()) {
        Text(T(L"Đang ghi nhận…", L"Collecting…"), M, 60, W - 2 * M, H - 74, 11, 400, Dim(), AL, VC);
        return;
    }
    float y = 58, mx = (float)max(1, d.stTop[0].second);
    for (size_t i = 0; i < d.stTop.size() && i < 3; i++, y += 28) {
        wstring t = Dur(d.stTop[i].second);
        float tw = TextW(t, 10, 400) + 3;
        Text(d.stTop[i].first, M, y, W - 2 * M - tw - 3, 16, 11, 500, Fg(), AL, VC);
        Text(t, W - M - tw, y, tw, 16, 10, 400, Dim(), AR, VC);
        Fill(M, y + 18, W - 2 * M, 4, 2, Track());
        Fill(M, y + 18, max(4.0f, (W - 2 * M) * d.stTop[i].second / mx), 4, 2, Col(cols[i]));
    }
}

static void DrawContent(Widget& w) {
    float W = w.pw / g_scale, H = w.ph / g_scale;
    static void (*const fn[K_COUNT])(Widget&, float, float) = {
        DrawSystem, DrawNews,  DrawNotes,    DrawReminders, DrawHome, DrawGauges,    DrawPhotos, DrawWeather, DrawStocks,
        DrawMusic,  DrawClock, DrawNetwork,  DrawCalendar,  DrawSun,  DrawShortcuts, DrawWorld,  DrawBattery, DrawScreenTime};
    fn[w.kind](w, W, H);
}

// Draws the card into the shared DIB (g_dibPx, top-left aligned).
static bool Compose(Widget& w) {
    const int W = w.pw + 2 * g_pad, H = w.ph + 2 * g_pad;
    if (!EnsureTarget(W, H)) return false;
    if (w.glass.empty() || w.gx != w.x || w.gy != w.y) BuildGlass(w);
    if (w.glass.size() < (size_t)W * H) return false;

    g_light = w.light;
    g_textShadow = !w.light && WidgetTr(w) > 50;
    const int key = g_light | g_textShadow << 1;
    if (w.dirty || w.inkKey != key || w.ink.size() != (size_t)W * H) {
        g_rt->BeginDraw();
        g_rt->Clear(D2D1::ColorF(0, 0));
        g_rt->SetTransform(D2D1::Matrix3x2F::Scale(g_scale, g_scale) * D2D1::Matrix3x2F::Translation((float)g_pad, (float)g_pad));
        w.hits.clear();
        {
            std::lock_guard lk(g_dMx);
            DrawContent(w);
        }
        if (FAILED(g_rt->EndDraw())) {
            FreeTarget();
            return false;
        }
        w.ink.resize((size_t)W * H);
        WICRect rc{0, 0, W, H};
        if (FAILED(g_rtBmp->CopyPixels(&rc, W * 4, W * H * 4, (BYTE*)w.ink.data()))) return false;
        w.inkKey = key;
    }

    for (int y = 0; y < H; y++) {
        const uint32_t *g = &w.glass[(size_t)y * W], *k = &w.ink[(size_t)y * W];
        uint32_t* o = g_dibPx + (size_t)y * g_rtW;
        for (int x = 0; x < W; x++) {
            const uint32_t c = k[x], a = c >> 24;
            if (!a) { o[x] = g[x]; continue; }
            if (a == 255) { o[x] = c; continue; }
            const uint32_t q = 256 - a - (a >> 7);
            o[x] = c + (((g[x] & 0xFF00FF) * q >> 8 & 0xFF00FF) | ((g[x] >> 8 & 0xFF00FF) * q & 0xFF00FF00));
        }
    }
    return true;
}

static void Render(Widget& w) {
    if (!w.hwnd || !Compose(w)) return;
    w.dirty = false;
    POINT dst{w.x - g_pad, w.y - g_pad}, src{0, 0};
    SIZE sz{w.pw + 2 * g_pad, w.ph + 2 * g_pad};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(w.hwnd, nullptr, &dst, &sz, g_dibDc, &src, 0, &bf, ULW_ALPHA);
}

// ===========================================================================
// Network thread: weather, stocks, news, calendar, Home Assistant, photos
// ===========================================================================

struct Json {
    enum Type { Null, Bool, Number, String, Array, Object } type = Null;
    double num = 0;
    string str;
    vector<Json> arr;
    vector<std::pair<string, Json>> obj;

    static const Json& None() {
        static const Json none;
        return none;
    }
    const Json& operator[](std::string_view key) const {
        for (auto& [k, v] : obj)
            if (k == key) return v;
        return None();
    }
    const Json& at(size_t i) const { return i < arr.size() ? arr[i] : None(); }
    bool ok() const { return type != Null; }
    bool isNum() const { return type == Number; }
};

class JsonParser {
    const char *p_, *e_;
    bool bad_ = false;

    void Ws() {
        while (p_ < e_ && (*p_ == ' ' || *p_ == '\n' || *p_ == '\r' || *p_ == '\t')) p_++;
    }
    bool Lit(std::string_view s) {
        if ((size_t)(e_ - p_) < s.size() || std::string_view(p_, s.size()) != s) {
            bad_ = true;
            return false;
        }
        p_ += s.size();
        return true;
    }
    unsigned Hex4() {
        unsigned v = 0;
        for (int i = 0; i < 4; i++) {
            if (p_ >= e_) { bad_ = true; return 0; }
            char c = *p_++;
            v = v * 16 + (c >= '0' && c <= '9'   ? c - '0'
                          : c >= 'a' && c <= 'f' ? c - 'a' + 10
                          : c >= 'A' && c <= 'F' ? c - 'A' + 10
                                                 : 0);
        }
        return v;
    }
    static void Utf8(string& o, unsigned c) {
        if (c < 0x80) o += (char)c;
        else if (c < 0x800) { o += (char)(0xC0 | c >> 6); o += (char)(0x80 | (c & 63)); }
        else if (c < 0x10000) {
            o += (char)(0xE0 | c >> 12); o += (char)(0x80 | (c >> 6 & 63)); o += (char)(0x80 | (c & 63));
        } else {
            o += (char)(0xF0 | c >> 18); o += (char)(0x80 | (c >> 12 & 63));
            o += (char)(0x80 | (c >> 6 & 63)); o += (char)(0x80 | (c & 63));
        }
    }
    string Str() {
        string o;
        p_++;
        while (p_ < e_ && *p_ != '"') {
            if (*p_ != '\\') { o += *p_++; continue; }
            if (++p_ >= e_) break;
            char c = *p_++;
            switch (c) {
                case 'n': o += '\n'; break;
                case 't': o += '\t'; break;
                case 'r': o += '\r'; break;
                case 'b': case 'f': break;
                case 'u': {
                    unsigned v = Hex4();
                    if (v >= 0xD800 && v < 0xDC00 && e_ - p_ > 5 && p_[0] == '\\' && p_[1] == 'u') {
                        p_ += 2;
                        v = 0x10000 + ((v - 0xD800) << 10) + ((Hex4() - 0xDC00) & 0x3FF);
                    }
                    Utf8(o, v);
                    break;
                }
                default: o += c;
            }
        }
        if (p_ < e_) p_++; else bad_ = true;
        return o;
    }
    Json Val(int depth) {
        Json j;
        Ws();
        if (p_ >= e_ || depth > 40 || bad_) { bad_ = true; return j; }
        char c = *p_;
        if (c == '{') {
            j.type = Json::Object;
            p_++;
            for (Ws(); p_ < e_ && *p_ != '}' && !bad_; Ws()) {
                if (*p_ == ',') { p_++; continue; }
                if (*p_ != '"') { bad_ = true; break; }
                string k = Str();
                Ws();
                if (p_ >= e_ || *p_ != ':') { bad_ = true; break; }
                p_++;
                j.obj.emplace_back(std::move(k), Val(depth + 1));
            }
            p_++;
        } else if (c == '[') {
            j.type = Json::Array;
            p_++;
            for (Ws(); p_ < e_ && *p_ != ']' && !bad_; Ws()) {
                if (*p_ == ',') { p_++; continue; }
                j.arr.push_back(Val(depth + 1));
            }
            p_++;
        } else if (c == '"') {
            j.type = Json::String;
            j.str = Str();
        } else if (c == 't') {
            if (Lit("true")) { j.type = Json::Bool; j.num = 1; }
        } else if (c == 'f') {
            if (Lit("false")) j.type = Json::Bool;
        } else if (c == 'n') {
            Lit("null");
        } else {
            string t;
            while (p_ < e_ && (isdigit((unsigned char)*p_) || strchr("+-.eE", *p_)) && *p_) t += *p_++;
            if (t.empty()) { bad_ = true; return j; }
            j.type = Json::Number;
            j.num = strtod(t.c_str(), nullptr);
        }
        return j;
    }

public:
    explicit JsonParser(const string& s) : p_(s.data()), e_(s.data() + s.size()) {}
    Json Parse() {
        Json j = Val(0);
        return bad_ ? Json{} : j;
    }
};

// --------------------------------------------------------------- HTTP client

static std::mutex g_httpMx;
static HINTERNET g_curReq = nullptr;
static HINTERNET g_session = nullptr;

// Called while stopping: unblocks a request in flight.
static void CancelHttp() {
    std::lock_guard lk(g_httpMx);
    if (g_curReq) {
        WinHttpCloseHandle(g_curReq);
        g_curReq = nullptr;
    }
}

static int Http(const wstring& url, string& out, size_t maxSize, const wstring& headers = {},
                const string* post = nullptr) {
    out.clear();
    if (Stopping()) return 0;
    if (!g_session) {
        g_session = WinHttpOpen(L"Mozilla/5.0", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, nullptr, nullptr, 0);
        if (!g_session) return 0;
        WinHttpSetTimeouts(g_session, 8000, 8000, 8000, 8000);
        DWORD dec = WINHTTP_DECOMPRESSION_FLAG_GZIP;  // open-meteo sends a deflate stream WinHTTP rejects
        WinHttpSetOption(g_session, WINHTTP_OPTION_DECOMPRESSION, &dec, sizeof(dec));
    }
    wchar_t host[256] = L"";
    URL_COMPONENTS uc{sizeof(uc)};
    uc.lpszHostName = host;
    uc.dwHostNameLength = ARRAYSIZE(host);
    uc.dwUrlPathLength = uc.dwExtraInfoLength = (DWORD)-1;
    if (!WinHttpCrackUrl(url.c_str(), 0, 0, &uc)) return 0;
    if (uc.nScheme != INTERNET_SCHEME_HTTP && uc.nScheme != INTERNET_SCHEME_HTTPS) return 0;
    wstring path = uc.lpszUrlPath ? uc.lpszUrlPath : L"/";
    if (size_t h = path.find(L'#'); h != wstring::npos) path.resize(h);
    if (path.empty() || path[0] != L'/') path.insert(0, L"/");

    HINTERNET con = WinHttpConnect(g_session, host, uc.nPort, 0);
    if (!con) return 0;
    HINTERNET req = WinHttpOpenRequest(con, post ? L"POST" : L"GET", path.c_str(), nullptr,
                                       WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                       uc.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0);
    if (!req) {
        WinHttpCloseHandle(con);
        return 0;
    }
    {
        std::lock_guard lk(g_httpMx);
        g_curReq = req;
    }
    // A stop that arrived before g_curReq was published would be missed.
    DWORD code = 0, err = 0;
    if (!Stopping()) {
        DWORD len = post ? (DWORD)post->size() : 0;
        if (WinHttpSendRequest(req, headers.empty() ? nullptr : headers.c_str(),
                               headers.empty() ? 0 : (DWORD)-1, post ? (void*)post->data() : nullptr, len,
                               len, 0) &&
            WinHttpReceiveResponse(req, nullptr)) {
            DWORD cb = sizeof(code);
            WinHttpQueryHeaders(req, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, nullptr, &code,
                                &cb, nullptr);
            char buf[16384];
            DWORD got = 0;
            for (;;) {
                if (!WinHttpReadData(req, buf, sizeof(buf), &got)) { code = 0; break; }
                if (!got) break;
                if (out.size() + got > maxSize) { code = 0; break; }
                out.append(buf, got);
            }
        }
        if (!code) err = GetLastError();
    }
    {
        std::lock_guard lk(g_httpMx);
        if (g_curReq == req) {
            WinHttpCloseHandle(req);
            g_curReq = nullptr;
        }
    }
    WinHttpCloseHandle(con);
    if (code != 200 && code != 201 && !Stopping()) Wh_Log(L"HTTP %u (error %u) from %s", code, err, host);
    return (int)code;
}

static Json GetJson(const wstring& url, const wstring& headers = {}) {
    string body;
    if (Http(url, body, 4 << 20, headers) != 200) return {};
    return JsonParser(body).Parse();
}

// ------------------------------------------------------------------ Weather

static bool FetchWeather() {
    static wstring s_city, s_name;
    static double s_lat, s_lon;
    if (S.city.empty()) return true;
    if (s_city != S.city) {
        Json g = GetJson(L"https://geocoding-api.open-meteo.com/v1/search?count=1&language=" +
                         wstring(g_vi ? L"vi" : L"en") + L"&name=" + UrlEnc(S.city));
        const Json& r = g["results"].at(0);
        if (!r["latitude"].isNum()) return false;
        s_lat = r["latitude"].num;
        s_lon = r["longitude"].num;
        s_name = W8(r["name"].str);
        s_city = S.city;
    }
    char q[512];
    snprintf(q, sizeof(q),
             "https://api.open-meteo.com/v1/forecast?latitude=%.4f&longitude=%.4f"
             "&current=temperature_2m,weather_code,is_day&hourly=temperature_2m,weather_code,is_day"
             "&daily=temperature_2m_max,temperature_2m_min,sunrise,sunset&timezone=auto"
             "&forecast_days=2&timeformat=unixtime%s",
             s_lat, s_lon, S.fahrenheit ? "&temperature_unit=fahrenheit" : "");
    Json j = GetJson(W8(q));
    if (!j["current"]["temperature_2m"].isNum()) return false;
    int off = (int)j["utc_offset_seconds"].num;
    const Json &c = j["current"], &h = j["hourly"], &d = j["daily"];
    vector<Data::Hour> hours;
    for (size_t i = 0; i < h["time"].arr.size(); i++) {
        Data::Hour x{};
        x.t = (int64_t)h["time"].at(i).num + off;
        x.temp = h["temperature_2m"].at(i).num;
        x.code = (int)h["weather_code"].at(i).num;
        x.day = h["is_day"].at(i).num != 0;
        hours.push_back(x);
    }
    vector<int64_t> rise, set;
    for (auto& v : d["sunrise"].arr) rise.push_back((int64_t)v.num + off);
    for (auto& v : d["sunset"].arr) set.push_back((int64_t)v.num + off);

    std::lock_guard lk(g_dMx);
    g_d.wxCity = s_name;
    g_d.temp = c["temperature_2m"].num;
    g_d.wcode = (int)c["weather_code"].num;
    g_d.wday = c["is_day"].num != 0;
    g_d.tmax = d["temperature_2m_max"].at(0).num;
    g_d.tmin = d["temperature_2m_min"].at(0).num;
    g_d.wxOff = off;
    g_d.hours = std::move(hours);
    g_d.rise = std::move(rise);
    g_d.set = std::move(set);
    g_d.wx = true;
    return true;
}

// ------------------------------------------------------------------- Stocks

static bool FetchStocks() {
    vector<Data::Stock> v;
    bool all = true;
    for (auto& sym : S.stocks) {
        Json j = GetJson(L"https://query1.finance.yahoo.com/v8/finance/chart/" + UrlEnc(sym) +
                         L"?range=1d&interval=5m");
        if (Stopping()) return false;
        const Json& r = j["chart"]["result"].at(0);
        const Json& m = r["meta"];
        Data::Stock s{};
        s.sym = sym;
        if (m["regularMarketPrice"].isNum()) {
            s.ok = true;
            s.price = m["regularMarketPrice"].num;
            double prev = m["chartPreviousClose"].isNum() ? m["chartPreviousClose"].num
                                                          : m["previousClose"].num;
            s.chg = prev > 0 ? (s.price - prev) / prev * 100 : 0;
            s.name = W8(m["shortName"].ok() ? m["shortName"].str : m["longName"].str);
            for (auto& p : r["indicators"]["quote"].at(0)["close"].arr)
                if (p.isNum()) s.line.push_back((float)p.num);
        } else {
            all = false;
        }
        v.push_back(std::move(s));
    }
    std::lock_guard lk(g_dMx);
    // Keep the last good quote when one symbol fails.
    for (auto& s : v)
        if (!s.ok)
            for (auto& o : g_d.stocks)
                if (o.sym == s.sym && o.ok) s = o;
    g_d.stocks = std::move(v);
    return all;
}

// ---------------------------------------------------------------- News (RSS)

static wstring Entities(const wstring& s) {
    wstring o;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == L'&') {
            size_t e = s.find(L';', i);
            if (e != wstring::npos && e - i <= 9) {
                wstring n = s.substr(i + 1, e - i - 1);
                static const struct { const wchar_t* n; wchar_t c; } kMap[] = {
                    {L"amp", L'&'}, {L"lt", L'<'}, {L"gt", L'>'}, {L"quot", L'"'},
                    {L"apos", L'\''}, {L"nbsp", L' '}, {L"ldquo", 0x201C}, {L"rdquo", 0x201D},
                    {L"lsquo", 0x2018}, {L"rsquo", 0x2019}, {L"ndash", 0x2013},
                    {L"mdash", 0x2014}, {L"hellip", 0x2026}};
                unsigned c = 0;
                if (n.size() > 1 && n[0] == L'#')
                    c = (n[1] | 32) == L'x' ? wcstoul(n.c_str() + 2, nullptr, 16)
                                            : wcstoul(n.c_str() + 1, nullptr, 10);
                else
                    for (auto& m : kMap)
                        if (n == m.n) c = m.c;
                if (c) {
                    if (c < 0x10000) o += (wchar_t)c;
                    else if (c < 0x110000) {
                        o += (wchar_t)(0xD7C0 + (c >> 10));
                        o += (wchar_t)(0xDC00 + (c & 0x3FF));
                    }
                    i = e;
                    continue;
                }
            }
        }
        o += s[i];
    }
    return o;
}

static wstring TagText(const wstring& x, const wchar_t* tag) {
    wstring open = wstring(L"<") + tag;
    for (size_t p = 0; (p = x.find(open, p)) != wstring::npos; p += open.size()) {
        size_t n = p + open.size();
        if (n >= x.size() || !wcschr(L"> \t\r\n", x[n])) continue;
        size_t g = x.find(L'>', n);
        if (g == wstring::npos) return {};
        size_t e = x.find(wstring(L"</") + tag, g);
        if (e == wstring::npos) return {};
        wstring s = Trim(x.substr(g + 1, e - g - 1));
        if (s.starts_with(L"<![CDATA[")) {
            size_t c = s.find(L"]]>");
            return Trim(s.substr(9, c == wstring::npos ? wstring::npos : c - 9));
        }
        return Entities(s);
    }
    return {};
}

static wstring Attr(const wstring& x, size_t tagPos, const wchar_t* name) {
    size_t end = x.find(L'>', tagPos);
    if (end == wstring::npos) return {};
    wstring key = wstring(L" ") + name + L"=";
    size_t p = x.find(key, tagPos);
    if (p == wstring::npos || p > end) return {};
    p += key.size();
    if (p >= x.size()) return {};
    wchar_t q = x[p];
    if (q != L'"' && q != L'\'') return {};
    size_t e = x.find(q, p + 1);
    return e == wstring::npos ? wstring{} : Entities(x.substr(p + 1, e - p - 1));
}

static wstring StripTags(const wstring& s) {
    wstring o;
    bool in = false;
    for (wchar_t c : s) {
        if (c == L'<') in = true;
        else if (c == L'>' && in) in = false;
        else if (!in) o += c;
    }
    return Trim(o);
}

static bool FetchNews(IWICImagingFactory* wic) {
    if (S.rss.empty()) return true;
    string body;
    if (Http(S.rss, body, 6 << 20) != 200) return false;
    wstring x = DecodeText(body);
    bool atom = x.find(L"<item") == wstring::npos;
    const wchar_t* tag = atom ? L"<entry" : L"<item";
    const wchar_t* close = atom ? L"</entry>" : L"</item>";
    vector<Data::News> v;
    vector<wstring> imgs;
    for (size_t p = 0; v.size() < 5 && (p = x.find(tag, p)) != wstring::npos;) {
        size_t e = x.find(close, p);
        if (e == wstring::npos) break;
        wstring it = x.substr(p, e - p);
        p = e;
        Data::News n;
        n.title = StripTags(Entities(TagText(it, L"title")));
        n.link = atom ? Attr(it, it.find(L"<link") == wstring::npos ? 0 : it.find(L"<link"), L"href")
                      : TagText(it, L"link");
        if (n.title.empty()) continue;
        wstring img;
        for (auto t : {L"<enclosure", L"<media:content", L"<media:thumbnail"}) {
            size_t q = it.find(t);
            if (q != wstring::npos && img.empty()) {
                wstring type = Attr(it, q, L"type");
                if (type.empty() || type.starts_with(L"image")) img = Attr(it, q, L"url");
            }
        }
        if (img.empty()) {
            wstring d = TagText(it, atom ? L"content" : L"description");
            size_t q = d.find(L"<img");
            if (q != wstring::npos) img = Attr(d, q, L"src");
        }
        v.push_back(std::move(n));
        imgs.push_back(std::move(img));
    }
    if (v.empty()) return false;
    {
        // Reuse pictures that were already decoded.
        std::lock_guard lk(g_dMx);
        for (size_t i = 0; i < v.size(); i++)
            for (size_t k = 0; k < g_d.news.size(); k++)
                if (g_d.news[k].link == v[i].link && (i == 0) == (k == 0)) v[i].img = g_d.news[k].img;
    }
    for (size_t i = 0; i < v.size(); i++) {
        if (v[i].img || imgs[i].empty()) continue;
        string data;
        if (Http(imgs[i], data, 3 << 20) == 200) {
            int w = (int)((i ? 52 : 320) * g_scale), h = (int)((i ? 52 : 160) * g_scale);
            v[i].img = DecodeMem(wic, data, max(1, w), max(1, h));
        }
        if (Stopping()) return false;
    }
    std::lock_guard lk(g_dMx);
    g_d.news = std::move(v);
    return true;
}

// ----------------------------------------------------------- Calendar (iCal)

static int64_t IcalTime(const string& params, const string& v, bool& allDay) {
    if (v.size() < 8) return 0;
    auto n = [&](size_t o, size_t l) { return (WORD)(o + l <= v.size() ? atoi(v.substr(o, l).c_str()) : 0); };
    SYSTEMTIME st{};
    st.wYear = n(0, 4);
    st.wMonth = n(4, 2);
    st.wDay = n(6, 2);
    if (st.wYear < 1700 || !st.wMonth || st.wMonth > 12 || !st.wDay || st.wDay > 31) return 0;
    allDay = v.size() < 15 || params.find("VALUE=DATE;") != string::npos;
    if (!allDay) {
        st.wHour = n(9, 2);
        st.wMinute = n(11, 2);
        st.wSecond = min<WORD>(n(13, 2), 59);
    }
    int64_t t = StToUnix(st);
    return !allDay && v.back() == 'Z' ? UtcToLocal(t) : t;
}

static bool FetchCalendar() {
    if (S.ical.empty()) return true;
    wstring url = S.ical;
    if (url.starts_with(L"webcal://")) url.replace(0, 6, L"https");
    string b;
    if (Http(url, b, 16 << 20) != 200 || b.find("BEGIN:VCALENDAR") == string::npos) return false;

    const int64_t kDay = 86400;
    int64_t now = NowLocal(), from = now / kDay * kDay - 31 * kDay, to = now + 62 * kDay;
    struct Item {
        int64_t s = 0, e = 0;
        bool allDay = false;
        string rule, uid, title;
        vector<int64_t> ex;
        int64_t recId = 0;
    };
    vector<Item> items;
    Item cur;
    bool in = false;
    int nested = 0;
    for (size_t p = 0; p < b.size();) {
        string line;
        for (;;) {  // unfold continuation lines
            size_t e = b.find('\n', p);
            if (e == string::npos) e = b.size();
            size_t l = e - p;
            if (l && b[p + l - 1] == '\r') l--;
            line.append(b, p, l);
            p = e + 1;
            if (p < b.size() && (b[p] == ' ' || b[p] == '\t')) p++;
            else break;
        }
        if (line == "BEGIN:VEVENT") { in = true; nested = 0; cur = {}; continue; }
        if (!in) continue;
        if (line.starts_with("BEGIN:")) { nested++; continue; }
        if (line == "END:VEVENT") {
            in = false;
            if (cur.s) items.push_back(std::move(cur));
            continue;
        }
        if (line.starts_with("END:")) { nested--; continue; }
        if (nested) continue;
        size_t c = 0;
        for (bool q = false; c < line.size() && (q || line[c] != ':'); c++)
            if (line[c] == '"') q = !q;
        if (c >= line.size()) continue;
        string key = line.substr(0, c), val = line.substr(c + 1), par;
        if (size_t s = key.find(';'); s != string::npos) {
            par = key.substr(s + 1) + ";";
            key.resize(s);
        }
        bool ad = false;
        if (key == "DTSTART") { cur.s = IcalTime(par, val, ad); cur.allDay = ad; }
        else if (key == "DTEND") cur.e = IcalTime(par, val, ad);
        else if (key == "RRULE") cur.rule = val;
        else if (key == "UID") cur.uid = val;
        else if (key == "RECURRENCE-ID") cur.recId = IcalTime(par, val, ad);
        else if (key == "STATUS" && val == "CANCELLED") cur.title = "\x01";
        else if (key == "SUMMARY" && cur.title != "\x01") {
            for (size_t i = 0; i < val.size(); i++) {
                if (val[i] == '\\' && i + 1 < val.size()) {
                    i++;
                    cur.title += (val[i] | 32) == 'n' ? ' ' : val[i];
                } else cur.title += val[i];
            }
        } else if (key == "EXDATE") {
            for (size_t s = 0; s < val.size();) {
                size_t e = min(val.find(',', s), val.size());
                cur.ex.push_back(IcalTime(par, val.substr(s, e - s), ad));
                s = e + 1;
            }
        }
    }
    // Moved or edited single occurrences replace the generated ones.
    std::map<string, vector<int64_t>> moved;
    for (auto& i : items)
        if (i.recId) moved[i.uid].push_back(i.recId);

    vector<Data::Ev> out;
    auto add = [&](const Item& i, int64_t t) {
        int64_t len = i.e > i.s ? i.e - i.s : i.allDay ? kDay : 0;
        if (t + len >= from && t <= to && out.size() < 1000) out.push_back({t, t + len, i.allDay, W8(i.title)});
    };
    for (auto& i : items) {
        if (i.title == "\x01") continue;
        if (i.rule.empty() || i.recId) { add(i, i.s); continue; }
        auto part = [&](const char* k) {
            string r = ";" + i.rule + ";", f = string(";") + k + "=";
            size_t a = r.find(f);
            if (a == string::npos) return string{};
            a += f.size();
            return r.substr(a, r.find(';', a) - a);
        };
        string freq = part("FREQ"), by = part("BYDAY"), un = part("UNTIL");
        int step = max(1, atoi(part("INTERVAL").c_str())), count = atoi(part("COUNT").c_str());
        int64_t until = to;
        if (!un.empty()) {
            bool ad = false;
            int64_t u = IcalTime("", un, ad);
            if (u) until = min(until, ad ? u + kDay - 1 : u);
        }
        int made = 0;
        auto emit = [&](int64_t t) {
            if (t < i.s) return true;
            if (t > until || (count && made >= count)) return false;
            made++;
            auto& mv = moved[i.uid];
            if (std::find(i.ex.begin(), i.ex.end(), t) == i.ex.end() &&
                std::find(mv.begin(), mv.end(), t) == mv.end())
                add(i, t);
            return true;
        };
        // Days since 1970-01-01 (a Thursday); 0 = Sunday.
        auto dow = [&](int64_t t) { return (int)((t / kDay + 4) % 7); };
        static const char* kDays[] = {"SU", "MO", "TU", "WE", "TH", "FR", "SA"};
        if (freq == "DAILY" || freq == "WEEKLY") {
            bool days[7]{};
            bool any = false;
            for (int k = 0; k < 7; k++)
                if (by.find(kDays[k]) != string::npos) days[k] = any = true;
            if (!any)
                for (int k = 0; k < 7; k++) days[k] = freq == "DAILY" || k == dow(i.s);
            int64_t t0 = i.s, week0 = i.s - (dow(i.s) + 6) % 7 * kDay;  // weeks start on Monday
            for (int n = 0; n < 40000; n++) {
                int64_t t = t0 + n * kDay;
                if (t > until) break;
                bool hit = freq == "DAILY" ? n % step == 0 : (t - week0) / kDay / 7 % step == 0;
                if (hit && days[dow(t)] && !emit(t)) break;
            }
        } else if (freq == "MONTHLY" || freq == "YEARLY") {
            SYSTEMTIME s0 = UnixToSt(i.s);
            int inc = freq == "YEARLY" ? 12 * step : step;
            int nth = 0, wd = -1;
            if (!by.empty() && by.find(',') == string::npos) {
                nth = atoi(by.c_str());
                for (int k = 0; k < 7; k++)
                    if (by.find(kDays[k]) != string::npos) wd = k;
            }
            for (int n = 0; n < 3000; n++) {
                int m = s0.wYear * 12 + s0.wMonth - 1 + n * inc;
                SYSTEMTIME st = s0;
                st.wYear = (WORD)(m / 12);
                st.wMonth = (WORD)(m % 12 + 1);
                st.wDay = 1;
                int64_t first = StToUnix(st);
                SYSTEMTIME nx = st;
                nx.wYear = (WORD)((m + 1) / 12);
                nx.wMonth = (WORD)((m + 1) % 12 + 1);
                int len = (int)((StToUnix(nx) - first) / kDay), day = s0.wDay;
                if (first > until) break;
                if (nth && wd >= 0) {
                    if (nth > 0) day = 1 + (wd - dow(first) + 7) % 7 + (nth - 1) * 7;
                    else day = len - (dow(first + (len - 1) * kDay) - wd + 7) % 7 + (nth + 1) * 7;
                }
                if (day < 1 || day > len) continue;
                if (!emit(first + (day - 1) * kDay)) break;
            }
        } else {
            add(i, i.s);
        }
    }
    std::sort(out.begin(), out.end(), [](auto& a, auto& c) { return a.t < c.t; });
    std::lock_guard lk(g_dMx);
    g_d.evs = std::move(out);
    g_d.evOk = true;
    return true;
}

// ----------------------------------------------------------- Home Assistant

static wstring HaUrl(const wchar_t* path) {
    wstring u = S.haUrl;
    while (!u.empty() && u.back() == L'/') u.pop_back();
    return u + path;
}

static wstring HaHeaders() {
    return L"Authorization: Bearer " + S.haToken + L"\r\nContent-Type: application/json";
}

static bool FetchHa() {
    if (S.haUrl.empty() || S.haToken.empty()) return true;
    vector<Data::Ha> v;
    bool err = false;
    for (auto& id : S.haEntities) {
        Json j = GetJson(HaUrl(L"/api/states/") + UrlEnc(id), HaHeaders());
        if (Stopping()) return false;
        Data::Ha h;
        h.id = id;
        if (j["state"].ok()) {
            h.state = W8(j["state"].str);
            h.name = W8(j["attributes"]["friendly_name"].str);
            h.unit = W8(j["attributes"]["unit_of_measurement"].str);
        } else {
            err = true;
        }
        if (h.name.empty()) h.name = id;
        v.push_back(std::move(h));
    }
    std::lock_guard lk(g_dMx);
    g_d.ha = std::move(v);
    g_d.haErr = err;
    return !err;
}

static void HaToggles() {
    vector<wstring> q;
    {
        std::lock_guard lk(g_haMx);
        q.swap(g_haToggle);
    }
    for (auto& id : q) {
        string out, body = "{\"entity_id\":\"" + U8(id) + "\"}";
        Http(HaUrl(L"/api/services/homeassistant/toggle"), out, 1 << 20, HaHeaders(), &body);
    }
    if (!q.empty()) {
        WaitForSingleObject(g_stopEv, 400);  // let the state settle
        g_refresh |= BIT(K_HOME);
    }
}

// ------------------------------------------------------------------- Photos

static void ScanPhotos(const wstring& dir, int depth, vector<wstring>& out) {
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileExW((dir + L"\\*").c_str(), FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr,
                                FIND_FIRST_EX_LARGE_FETCH);
    if (h == INVALID_HANDLE_VALUE) return;
    vector<wstring> subs;
    do {
        if (fd.cFileName[0] == L'.' || (fd.dwFileAttributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)))
            continue;
        wstring p = dir + L"\\" + fd.cFileName;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) || depth > 0) subs.push_back(p);
            continue;
        }
        // Skip online-only files: opening them would trigger a download.
        if (fd.dwFileAttributes & (FILE_ATTRIBUTE_OFFLINE | FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS)) continue;
        const wchar_t* ext = PathFindExtensionW(fd.cFileName);
        for (auto e : {L".jpg", L".jpeg", L".png", L".bmp", L".webp", L".heic"})
            if (!_wcsicmp(ext, e)) { out.push_back(p); break; }
    } while (out.size() < 3000 && !Stopping() && FindNextFileW(h, &fd));
    FindClose(h);
    if (depth > 0)
        for (auto& s : subs)
            if (out.size() < 3000 && !Stopping()) ScanPhotos(s, depth - 1, out);
}

static bool NextPhoto(IWICImagingFactory* wic) {
    static wstring s_dir;
    static vector<wstring> s_list;
    static size_t s_pos;
    wstring dir = S.photoDir.empty() ? KnownFolder(FOLDERID_Pictures) : S.photoDir;
    if (dir != s_dir || s_pos >= s_list.size()) {
        s_dir = dir;
        s_pos = 0;
        s_list.clear();
        ScanPhotos(dir, 3, s_list);
        unsigned long long seed = GetTickCount64() * 6364136223846793005ull + 1442695040888963407ull;
        for (size_t i = s_list.size(); i > 1; i--) {
            seed = seed * 6364136223846793005ull + 1442695040888963407ull;
            std::swap(s_list[i - 1], s_list[(seed >> 33) % i]);
        }
    }
    PixP pic;
    wstring path;
    int side = max(1, (int)((300 + 150.f * S.gap / S.cell) * g_scale));
    for (int tries = 0; tries < 8 && s_pos < s_list.size() && !pic && !Stopping(); tries++) {
        path = s_list[s_pos++];
        pic = DecodeFile(wic, path, side, side);
    }
    wstring cap;
    if (pic) {
        WIN32_FILE_ATTRIBUTE_DATA fa;
        if (GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fa)) {
            SYSTEMTIME st = UnixToSt(UtcToLocal(FtToUnix(fa.ftLastWriteTime)));
            cap = MonthName(st.wMonth) + Fmt(L" %d", st.wYear);
        }
    }
    std::lock_guard lk(g_dMx);
    g_d.photoNone = !pic && !g_d.photo;
    if (pic) {
        g_d.photo = pic;
        g_d.photoPath = path;
        g_d.photoCap = cap;
    }
    return pic != nullptr;
}

// -------------------------------------------------------------------- Loop

static void NetThread() {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    {
        Com<IWICImagingFactory> wic = Wic();
        struct Job {
            unsigned kinds;
            int everySec;
            std::function<bool()> run;
            ULONGLONG due = 0;
        };
        Job jobs[] = {
            {BIT(K_WEATHER) | BIT(K_SUN), 1800, FetchWeather},
            {BIT(K_STOCKS), 300, FetchStocks},
            {BIT(K_NEWS), 1200, [&] { return FetchNews(wic); }},
            {BIT(K_CALENDAR), 900, FetchCalendar},
            {BIT(K_HOME), 20, FetchHa},
            {BIT(K_PHOTOS), max(1, S.photoMin) * 60, [&] { return NextPhoto(wic); }},
        };
        HANDLE evs[] = {g_stopEv, g_netWake};
        while (!Stopping()) {
            HaToggles();
            ULONGLONG next = GetTickCount64() + 3600'000;
            for (auto& j : jobs) {
                if (!(g_kinds & j.kinds) || Stopping()) continue;
                bool force = g_refresh.fetch_and(~j.kinds) & j.kinds;
                // Hidden widgets are not refreshed; the UI wakes this thread
                // when they become visible again.
                if (!force && j.due && (g_paused || !(g_visible & j.kinds))) continue;
                if (force || GetTickCount64() >= j.due) {
                    bool ok = false;
                    try {
                        ok = j.run();
                    } catch (...) {
                        Wh_Log(L"Unexpected error in a network job");
                    }
                    j.due = GetTickCount64() + 1000ull * (ok ? j.everySec : 60);
                    if (!Stopping()) Notify(j.kinds);
                }
                next = min(next, j.due);
            }
            if (g_refresh & g_kinds) {
                unsigned net = 0;
                for (auto& j : jobs) net |= j.kinds;
                if (g_refresh & g_kinds & net) continue;
            }
            ULONGLONG t = GetTickCount64();
            WaitForMultipleObjects(2, evs, FALSE, next > t ? (DWORD)min<ULONGLONG>(next - t + 50, INFINITE - 1) : 50);
        }
        if (g_session) {
            WinHttpCloseHandle(g_session);
            g_session = nullptr;
        }
    }
    CoUninitialize();
}

// ===========================================================================
// System thread: load, temperatures, network, battery, media, screen time,
// notes and reminders
// ===========================================================================

// --------------------------------------------------------- Notes, reminders

static wstring NotesDir() { return DataDir() + L"\\Notes"; }
static wstring RemFile() { return DataDir() + L"\\Reminders.txt"; }

static vector<Data::Rem> ReadRems() {
    vector<Data::Rem> v;
    wstring s = DecodeText(ReadFileAll(RemFile(), 1 << 20));
    for (size_t p = 0; p < s.size();) {
        size_t e = min(s.find(L'\n', p), s.size());
        wstring l = Trim(s.substr(p, e - p));
        p = e + 1;
        Data::Rem r{};
        if (l.starts_with(L"- ")) l = Trim(l.substr(2));
        if (l.size() >= 3 && l[0] == L'[' && l[2] == L']') {
            r.done = l[1] != L' ';
            l = Trim(l.substr(3));
        }
        if (l.empty()) continue;
        r.text = l;
        v.push_back(std::move(r));
    }
    return v;
}

static void WriteRems(vector<Data::Rem> v) {
    string s;
    for (auto& r : v) s += (r.done ? "[x] " : "[ ] ") + U8(r.text) + "\r\n";
    CreateDirectoryW(DataDir().c_str(), nullptr);
    if (!WriteFileSafe(RemFile(), s)) {
        Wh_Log(L"Cannot write %s", RemFile().c_str());
        return;
    }
    {
        std::lock_guard lk(g_dMx);
        g_d.rems = std::move(v);
    }
    Notify(BIT(K_REMINDERS));
}

static void LoadRems() {
    auto v = ReadRems();
    std::lock_guard lk(g_dMx);
    g_d.rems = std::move(v);
}

static void LoadNotes() {
    struct F { wstring name; uint64_t t; };
    vector<F> files;
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((NotesDir() + L"\\*.txt").c_str(), &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (!(fd.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_HIDDEN)))
                files.push_back({fd.cFileName, (uint64_t)fd.ftLastWriteTime.dwHighDateTime << 32 |
                                                   fd.ftLastWriteTime.dwLowDateTime});
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    std::sort(files.begin(), files.end(), [](auto& a, auto& b) { return a.t > b.t; });
    if (files.size() > 6) files.resize(6);
    vector<Data::Note> v;
    for (auto& f : files) {
        Data::Note n;
        n.path = NotesDir() + L"\\" + f.name;
        n.title = f.name.substr(0, f.name.size() - 4);
        n.body = Trim(DecodeText(ReadFileAll(n.path, 4096))).substr(0, 600);
        v.push_back(std::move(n));
    }
    std::lock_guard lk(g_dMx);
    g_d.notes = std::move(v);
}

// ------------------------------------------------------------- Load sampler

class Stats {
    uint64_t idle_ = 0, total_ = 0, rx_ = 0, tx_ = 0;
    ULONGLONG netTick_ = 0;
    PDH_HQUERY q_ = nullptr;
    PDH_HCOUNTER gpu_ = nullptr, zone_ = nullptr;

    struct KmtAdapter { UINT h; LUID luid; ULONG sources; BOOL precise; };
    struct KmtEnum { ULONG n; KmtAdapter* a; };
    struct KmtQuery { UINT h; UINT type; void* data; UINT size; };
    struct KmtPerf {
        UINT32 index;
        ULONGLONG memFreq, memMax, memMaxOc, memBw, pcieBw;
        ULONG fan, power, temp;
        UCHAR state;
    };
    using KmtFn = LONG(WINAPI*)(void*);
    KmtFn kQuery_ = nullptr, kClose_ = nullptr;
    vector<KmtAdapter> kmt_;

    vector<BYTE> buf_;
    template <class F>
    void Each(PDH_HCOUNTER c, F f) {
        DWORD cb = 0, n = 0;
        if (!c || PdhGetFormattedCounterArrayW(c, PDH_FMT_DOUBLE, &cb, &n, nullptr) != (PDH_STATUS)PDH_MORE_DATA)
            return;
        buf_.resize(cb);
        auto* it = (PDH_FMT_COUNTERVALUE_ITEM_W*)buf_.data();
        if (PdhGetFormattedCounterArrayW(c, PDH_FMT_DOUBLE, &cb, &n, it) != ERROR_SUCCESS) return;
        for (DWORD i = 0; i < n; i++)
            if (it[i].FmtValue.CStatus == ERROR_SUCCESS) f(it[i].szName, it[i].FmtValue.doubleValue);
    }

public:
    Stats() {
        HMODULE gdi = GetModuleHandleW(L"gdi32.dll");
        auto en = (KmtFn)(void*)GetProcAddress(gdi, "D3DKMTEnumAdapters2");
        kQuery_ = (KmtFn)(void*)GetProcAddress(gdi, "D3DKMTQueryAdapterInfo");
        kClose_ = (KmtFn)(void*)GetProcAddress(gdi, "D3DKMTCloseAdapter");
        if (en && kQuery_ && kClose_ && (g_kinds & (BIT(K_SYSTEM) | BIT(K_GAUGES)))) {
            KmtAdapter a[16]{};
            KmtEnum e{16, a};
            if (en(&e) >= 0) kmt_.assign(a, a + min<ULONG>(e.n, 16));
        }
    }
    ~Stats() {
        if (q_) PdhCloseQuery(q_);
        for (auto& a : kmt_) kClose_(&a.h);
    }

    void Load(Data& o) {
        FILETIME fi, fk, fu;
        if (GetSystemTimes(&fi, &fk, &fu)) {
            auto u = [](FILETIME f) { return (uint64_t)f.dwHighDateTime << 32 | f.dwLowDateTime; };
            uint64_t idle = u(fi), total = u(fk) + u(fu);
            if (total_ && total > total_)
                o.cpu = std::clamp((int)std::lround(100.0 * (1 - double(idle - idle_) / double(total - total_))), 0, 100);
            idle_ = idle;
            total_ = total;
        }
        MEMORYSTATUSEX ms{sizeof(ms)};
        if (GlobalMemoryStatusEx(&ms)) {
            const double gb = 1 << 30;
            o.mem = (int)ms.dwMemoryLoad;
            o.memTot = ms.ullTotalPhys / gb;
            o.memUsed = (ms.ullTotalPhys - ms.ullAvailPhys) / gb;
        }
        wchar_t win[MAX_PATH];
        GetWindowsDirectoryW(win, MAX_PATH);
        win[3] = 0;
        ULARGE_INTEGER fr, tot;
        if (GetDiskFreeSpaceExW(win, nullptr, &tot, &fr) && tot.QuadPart) {
            const double gb = 1 << 30;
            o.diskFree = fr.QuadPart / gb;
            o.diskTot = tot.QuadPart / gb;
            o.disk = (int)std::lround(100 * (1 - o.diskFree / o.diskTot));
        }
        PERFORMANCE_INFORMATION pi{};
        if (K32GetPerformanceInfo(&pi, sizeof(pi))) o.procs = (int)pi.ProcessCount;
        o.cpus = (int)GetActiveProcessorCount(ALL_PROCESSOR_GROUPS);

        if (!q_ && PdhOpenQueryW(nullptr, 0, &q_) == ERROR_SUCCESS) {
            PdhAddEnglishCounterW(q_, L"\\GPU Engine(*engtype_3D)\\Utilization Percentage", 0, &gpu_);
            PdhAddEnglishCounterW(q_, L"\\Thermal Zone Information(*)\\Temperature", 0, &zone_);
        }
        if (q_ && PdhCollectQueryData(q_) == ERROR_SUCCESS) {
            std::map<wstring, double> eng;
            Each(gpu_, [&](const wchar_t* n, double v) {
                const wchar_t* l = wcsstr(n, L"luid");
                eng[l ? l : n] += v;
            });
            double g = -1, t = -1;
            for (auto& [k, v] : eng) g = max(g, v);
            if (g >= 0) o.gpu = std::clamp((int)std::lround(g), 0, 100);
            Each(zone_, [&](const wchar_t*, double v) {
                if (v > 283 && v < 398) t = max(t, v - 273.15);
            });
            o.cpuT = t > 0 ? (int)std::lround(t) : -1;
        }
        o.gpuT = -1;
        for (auto& a : kmt_) {
            KmtPerf p{};
            KmtQuery q{a.h, 62, &p, sizeof(p)};
            if (kQuery_(&q) >= 0 && p.temp > 100 && p.temp < 1300) o.gpuT = max(o.gpuT, (int)((p.temp + 5) / 10));
        }
    }

    void Network(Data& o) {
        MIB_IF_TABLE2* t = nullptr;
        if (GetIfTable2(&t) != NO_ERROR) return;
        uint64_t rx = 0, tx = 0;
        for (ULONG i = 0; i < t->NumEntries; i++) {
            auto& r = t->Table[i];
            if (r.OperStatus != IfOperStatusUp || !r.InterfaceAndOperStatusFlags.HardwareInterface ||
                r.InterfaceAndOperStatusFlags.FilterInterface || r.Type == IF_TYPE_SOFTWARE_LOOPBACK)
                continue;
            rx += r.InOctets;
            tx += r.OutOctets;
        }
        FreeMibTable(t);
        ULONGLONG now = GetTickCount64();
        if (netTick_ && now > netTick_) {
            double dt = (now - netTick_) / 1000.0;
            // An adapter going away makes the sums drop: treat that as zero.
            o.down = rx >= rx_ ? (rx - rx_) / dt : 0;
            o.up = tx >= tx_ ? (tx - tx_) / dt : 0;
            o.hd.push_back((float)o.down);
            o.hu.push_back((float)o.up);
            while (o.hd.size() > 40) o.hd.pop_front();
            while (o.hu.size() > 40) o.hu.pop_front();
        }
        rx_ = rx;
        tx_ = tx;
        netTick_ = now;
    }
};

static bool OnBatterySaver() {
    SYSTEM_POWER_STATUS ps;
    return GetSystemPowerStatus(&ps) && ps.SystemStatusFlag;
}

static void Battery(Data& o) {
    SYSTEM_POWER_STATUS ps;
    if (!GetSystemPowerStatus(&ps)) return;
    o.hasBat = !(ps.BatteryFlag & 128) && ps.BatteryLifePercent <= 100;
    o.bat = o.hasBat ? ps.BatteryLifePercent : 0;
    o.charging = o.hasBat && ps.ACLineStatus == 1;
}

// ------------------------------------------------------- Bluetooth batteries

// Finds the 12-digit Bluetooth address inside a device instance id.
static wstring BtAddress(const wstring& id) {
    for (size_t i = 0; i < id.size();) {
        size_t e = i;
        while (e < id.size() && iswxdigit(id[e])) e++;
        if (e - i == 12 && (i == 0 || id[i - 1] != L'-')) {
            wstring a = id.substr(i, 12);
            CharUpperW(a.data());
            return a;
        }
        i = e + 1;
    }
    return {};
}

static vector<Data::Bt> BluetoothBatteries() {
    static const DEVPROPKEY kBattery = {
        {0x104EA319, 0x6EE2, 0x4701, {0xBD, 0x47, 0x8D, 0xDB, 0xF4, 0x25, 0xBB, 0xE5}}, 2};
    static const DEVPROPKEY kConnected = {
        {0x83DA6326, 0x97A6, 0x4088, {0x94, 0x53, 0xA1, 0x92, 0x3F, 0x57, 0x3B, 0x29}}, 15};
    static const DEVPROPKEY kName = {
        {0xB725F130, 0x47EF, 0x101A, {0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC}}, 10};
    struct Dev { wstring name; int bat = -1; bool on = false; };
    std::map<wstring, Dev> m;
    for (auto en : {L"BTHENUM", L"BTHLE", L"BTHLEDEVICE"}) {
        HDEVINFO di = SetupDiGetClassDevsW(nullptr, en, nullptr, DIGCF_PRESENT | DIGCF_ALLCLASSES);
        if (di == INVALID_HANDLE_VALUE) continue;
        SP_DEVINFO_DATA dd{sizeof(dd)};
        for (DWORD i = 0; SetupDiEnumDeviceInfo(di, i, &dd); i++) {
            wchar_t id[400], name[200];
            if (!SetupDiGetDeviceInstanceIdW(di, &dd, id, ARRAYSIZE(id), nullptr)) continue;
            wstring addr = BtAddress(id);
            if (addr.empty()) continue;
            Dev& d = m[addr];
            DEVPROPTYPE ty;
            BYTE b = 0;
            signed char on = 0;
            if (SetupDiGetDevicePropertyW(di, &dd, &kBattery, &ty, &b, 1, nullptr, 0) && ty == DEVPROP_TYPE_BYTE &&
                b <= 100)
                d.bat = max(d.bat, (int)b);
            if (SetupDiGetDevicePropertyW(di, &dd, &kConnected, &ty, (BYTE*)&on, 1, nullptr, 0) &&
                ty == DEVPROP_TYPE_BOOLEAN && on)
                d.on = true;
            if (StrStrIW(id, L"\\DEV_") &&
                SetupDiGetDevicePropertyW(di, &dd, &kName, &ty, (BYTE*)name, sizeof(name), nullptr, 0) &&
                ty == DEVPROP_TYPE_STRING)
                d.name = name;
        }
        SetupDiDestroyDeviceInfoList(di);
    }
    vector<Data::Bt> v;
    for (auto& [a, d] : m)
        if (d.on && d.bat >= 0 && !d.name.empty()) v.push_back({d.name, d.bat});
    return v;
}

// -------------------------------------------------------------- Screen time

class ScreenTime {
    std::map<wstring, wstring> names_;  // exe path -> display name
    std::map<wstring, int> secs_;
    int total_ = 0;
    wstring day_;
    bool changed_ = false;

    static wstring Today() {
        SYSTEMTIME t;
        GetLocalTime(&t);
        return Fmt(L"%04d%02d%02d", t.wYear, t.wMonth, t.wDay);
    }

    static wstring ExePath(DWORD pid) {
        wchar_t p[1024] = L"";
        DWORD n = ARRAYSIZE(p);
        HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (!h) return {};
        if (!QueryFullProcessImageNameW(h, 0, p, &n)) p[0] = 0;
        CloseHandle(h);
        return p;
    }

    wstring NameOf(const wstring& path) {
        auto it = names_.find(path);
        if (it != names_.end()) return it->second;
        wstring name = PathFindFileNameW(path.c_str());
        if (size_t d = name.rfind(L'.'); d != wstring::npos) name.resize(d);
        DWORD z, cb = GetFileVersionInfoSizeW(path.c_str(), &z);
        if (cb) {
            vector<BYTE> b(cb);
            struct { WORD lang, cp; }* tr = nullptr;
            UINT n = 0;
            if (GetFileVersionInfoW(path.c_str(), 0, cb, b.data()) &&
                VerQueryValueW(b.data(), L"\\VarFileInfo\\Translation", (void**)&tr, &n) && n >= 4) {
                wchar_t* s = nullptr;
                wstring key = Fmt(L"\\StringFileInfo\\%04x%04x\\FileDescription", tr->lang, tr->cp);
                if (VerQueryValueW(b.data(), key.c_str(), (void**)&s, &n) && n > 1 && !Trim(s).empty()) name = Trim(s);
            }
        }
        for (auto& c : name)
            if (c == L';' || c == L'=') c = L' ';
        return names_[path] = name.substr(0, 60);
    }

public:
    ScreenTime() {
        day_ = Today();
        vector<wchar_t> b(8192);
        Wh_GetStringValue(L"screentime", b.data(), b.size());
        wstring s = b.data();
        if (!s.starts_with(day_ + L";")) return;
        for (size_t p = day_.size() + 1; p < s.size();) {
            size_t e = min(s.find(L';', p), s.size()), q = s.find(L'=', p);
            if (q < e) {
                int v = _wtoi(s.c_str() + q + 1);
                if (q == p) total_ = v;
                else secs_[s.substr(p, q - p)] = v;
            }
            p = e + 1;
        }
    }
    void Save() {
        if (!changed_) return;
        changed_ = false;
        vector<std::pair<wstring, int>> v(secs_.begin(), secs_.end());
        std::sort(v.begin(), v.end(), [](auto& a, auto& b) { return a.second > b.second; });
        wstring s = day_ + Fmt(L";=%d", total_);
        for (size_t i = 0; i < v.size() && i < 60; i++) s += L";" + v[i].first + Fmt(L"=%d", v[i].second);
        Wh_SetStringValue(L"screentime", s.c_str());
    }
    void Sample(int sec) {
        wstring d = Today();
        if (d != day_) {
            day_ = d;
            secs_.clear();
            total_ = 0;
            changed_ = true;
        }
        LASTINPUTINFO li{sizeof(li)};
        if (GetLastInputInfo(&li) && GetTickCount() - li.dwTime > 300'000) return;
        HWND w = GetForegroundWindow();
        DWORD pid = 0;
        if (!w || !GetWindowThreadProcessId(w, &pid) || !pid) return;
        wstring p = ExePath(pid);
        if (p.empty()) return;
        const wchar_t* exe = PathFindFileNameW(p.c_str());
        if (!_wcsicmp(exe, L"LockApp.exe")) return;
        if (!_wcsicmp(exe, L"ApplicationFrameHost.exe")) {
            // Store apps live in a child window of another process.
            DWORD ids[2] = {pid, 0};
            EnumChildWindows(w, [](HWND c, LPARAM l) WINAPI -> BOOL {
                auto* a = (DWORD*)l;
                DWORD q = 0;
                GetWindowThreadProcessId(c, &q);
                if (q && q != a[0]) { a[1] = q; return FALSE; }
                return TRUE;
            }, (LPARAM)ids);
            if (ids[1])
                if (wstring q = ExePath(ids[1]); !q.empty()) p = q;
        }
        total_ += sec;
        secs_[NameOf(p)] += sec;
        changed_ = true;
    }
    void Publish(bool force) {
        vector<std::pair<wstring, int>> v(secs_.begin(), secs_.end());
        std::sort(v.begin(), v.end(), [](auto& a, auto& b) { return a.second > b.second; });
        if (v.size() > 4) v.resize(4);
        bool diff;
        {
            std::lock_guard lk(g_dMx);
            diff = force || g_d.stTotal / 60 != total_ / 60 || g_d.stTop.size() != v.size();
            g_d.stTotal = total_;
            g_d.stTop = std::move(v);
        }
        if (diff) Notify(BIT(K_SCREENTIME));
    }
};

// -------------------------------------------------------------- Now playing

namespace wmc = winrt::Windows::Media::Control;

enum { M_SESSION = 1, M_PROPS = 2, M_INFO = 4 };
static std::atomic<unsigned> g_mediaDirty;

static void MediaChanged(unsigned what) {
    g_mediaDirty |= what;
    SetEvent(g_sysWake);
}

template <class Op>
static auto Await(Op op) {
    using namespace std::chrono_literals;
    if (op.wait_for(3s) != winrt::Windows::Foundation::AsyncStatus::Completed) {
        op.Cancel();
        throw winrt::hresult_error(E_ABORT);
    }
    return op.GetResults();
}

class Media {
    using Mgr = wmc::GlobalSystemMediaTransportControlsSessionManager;
    using Ses = wmc::GlobalSystemMediaTransportControlsSession;
    Mgr mgr_{nullptr};
    Ses ses_{nullptr};
    Mgr::CurrentSessionChanged_revoker rCur_;
    Ses::MediaPropertiesChanged_revoker rProps_;
    Ses::PlaybackInfoChanged_revoker rInfo_;
    Ses::TimelinePropertiesChanged_revoker rTime_;

    static wstring AppName(wstring id) {
        if (size_t b = id.rfind(L'!'); b != wstring::npos) id = id.substr(b + 1);
        if (id.size() > 4 && !_wcsicmp(id.c_str() + id.size() - 4, L".exe")) id.resize(id.size() - 4);
        if (size_t d = id.rfind(L'.'); d != wstring::npos) id = id.substr(d + 1);
        if (id == L"ZuneMusic") return L"Media Player";
        if (id == L"MSEdge") return L"Edge";
        // Firefox and some others report a bare hash.
        bool hex = id.size() >= 12;
        for (wchar_t c : id) hex = hex && iswxdigit(c);
        return hex || id == L"App" ? wstring{} : id;
    }

public:
    void Start() {
        try {
            mgr_ = Await(Mgr::RequestAsync());
            rCur_ = mgr_.CurrentSessionChanged(winrt::auto_revoke, [](auto&&, auto&&) { MediaChanged(M_SESSION); });
        } catch (...) {
            Wh_Log(L"Media sessions are not available");
        }
        g_mediaDirty = M_SESSION;
    }

    void Command(int c) {
        if (!ses_) return;
        try {
            if (c == 1) ses_.TrySkipPreviousAsync();
            else if (c == 2) ses_.TryTogglePlayPauseAsync();
            else if (c == 3) ses_.TrySkipNextAsync();
        } catch (...) {
        }
    }

    void Update(IWICImagingFactory* wic) {
        unsigned what = g_mediaDirty.exchange(0);
        if (!what || !mgr_) return;
        try {
            if (what & M_SESSION) {
                rProps_.revoke();
                rInfo_.revoke();
                rTime_.revoke();
                ses_ = mgr_.GetCurrentSession();
                if (ses_) {
                    rProps_ = ses_.MediaPropertiesChanged(winrt::auto_revoke, [](auto&&, auto&&) { MediaChanged(M_PROPS); });
                    rInfo_ = ses_.PlaybackInfoChanged(winrt::auto_revoke, [](auto&&, auto&&) { MediaChanged(M_INFO); });
                    rTime_ = ses_.TimelinePropertiesChanged(winrt::auto_revoke, [](auto&&, auto&&) { MediaChanged(M_INFO); });
                }
                what = ~0u;
            }
            if (!ses_) {
                std::lock_guard lk(g_dMx);
                g_d.music = g_d.playing = false;
                g_d.art = nullptr;
                g_d.title.clear();
                g_d.artist.clear();
            } else {
                if (what & M_PROPS) Props(wic);
                Info();
            }
        } catch (...) {
            // The player closed while it was being read; an event follows.
        }
        Notify(BIT(K_MUSIC));
    }

private:
    void Props(IWICImagingFactory* wic) {
        auto p = Await(ses_.TryGetMediaPropertiesAsync());
        PixP art;
        try {
            if (auto ref = p.Thumbnail()) {
                auto st = Await(ref.OpenReadAsync());
                uint32_t n = (uint32_t)min<uint64_t>(st.Size(), 8 << 20);
                winrt::Windows::Storage::Streams::Buffer b(n);
                auto r = Await(st.ReadAsync(b, n, winrt::Windows::Storage::Streams::InputStreamOptions::None));
                int a = max(1, (int)std::lround(122 * g_scale));
                art = DecodeMem(wic, string((const char*)r.data(), r.Length()), a, a);
            }
        } catch (...) {
        }
        wstring app = AppName(wstring(ses_.SourceAppUserModelId()));
        std::lock_guard lk(g_dMx);
        g_d.title = p.Title();
        g_d.artist = p.Artist();
        g_d.app = app;
        g_d.art = art;
        g_d.music = !g_d.title.empty();
    }

    void Info() {
        auto info = ses_.GetPlaybackInfo();
        auto t = ses_.GetTimelineProperties();
        bool playing = info.PlaybackStatus() == wmc::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
        auto sec = [](auto d) { return std::chrono::duration<double>(d).count(); };
        double pos = sec(t.Position() - t.StartTime()), dur = sec(t.EndTime() - t.StartTime());
        double age = sec(winrt::clock::now() - t.LastUpdatedTime());
        if (playing && age > 0 && age < 86400) pos += age;
        std::lock_guard lk(g_dMx);
        g_d.playing = playing;
        g_d.dur = max(0.0, dur);
        g_d.pos = dur > 0 ? std::clamp(pos, 0.0, dur) : 0;
        g_d.posTick = GetTickCount64();
    }
};

// -------------------------------------------------------------------- Loop

static void SysThread() {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    {
        Com<IWICImagingFactory> wic = Wic();
        Stats stats;
        std::unique_ptr<ScreenTime> screen;
        Media media;
        const unsigned kLoad = BIT(K_SYSTEM) | BIT(K_GAUGES), kFiles = BIT(K_NOTES) | BIT(K_REMINDERS);

        HANDLE dirW = INVALID_HANDLE_VALUE;
        if (g_kinds & kFiles) {
            SHCreateDirectoryExW(nullptr, NotesDir().c_str(), nullptr);
            dirW = FindFirstChangeNotificationW(DataDir().c_str(), TRUE,
                                                FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE);
            LoadNotes();
            LoadRems();
            Notify(kFiles);
        }
        if (g_kinds & BIT(K_SCREENTIME)) {
            screen = std::make_unique<ScreenTime>();
            screen->Publish(true);
        }
        if (g_kinds & BIT(K_MUSIC)) media.Start();

        HANDLE regW = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        HKEY key = nullptr;
        auto watch = [&] {
            RegNotifyChangeKeyValue(key, FALSE, REG_NOTIFY_CHANGE_LAST_SET, regW, TRUE);
        };
        if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Control Panel\\Desktop", 0, KEY_NOTIFY, &key) == ERROR_SUCCESS)
            watch();
        else
            key = nullptr;

        ULONGLONG statDue = 0, btDue = 0, scrDue = 0, scrSave = GetTickCount64() + 60'000, fileDue = 0;
        const ULONGLONG never = ~0ull;
        while (!Stopping()) {
            ULONGLONG now = GetTickCount64();
            unsigned vis = g_paused ? 0 : g_visible.load() & g_kinds;

            if (int c = g_mediaCmd.exchange(0)) media.Command(c);
            if (g_kinds & BIT(K_MUSIC)) media.Update(wic);

            const unsigned kStats = kLoad | BIT(K_NETWORK) | BIT(K_BATTERY);
            if ((vis & kStats) && now >= statDue) {
                Data n;
                {
                    std::lock_guard lk(g_dMx);
                    n.cpu = g_d.cpu; n.gpu = g_d.gpu;
                    n.hd = g_d.hd; n.hu = g_d.hu;
                }
                if (vis & kLoad) stats.Load(n);
                if (vis & BIT(K_NETWORK)) stats.Network(n);
                Battery(n);
                unsigned mask = 0;
                {
                    std::lock_guard lk(g_dMx);
                    Data& d = g_d;
                    if (vis & kLoad) {
                        if (n.cpu != d.cpu || n.gpu != d.gpu || n.mem != d.mem || n.disk != d.disk ||
                            n.cpuT != d.cpuT || n.gpuT != d.gpuT || n.procs != d.procs)
                            mask |= kLoad;
                        d.cpu = n.cpu; d.gpu = n.gpu; d.mem = n.mem; d.disk = n.disk;
                        d.cpuT = n.cpuT; d.gpuT = n.gpuT; d.procs = n.procs; d.cpus = n.cpus;
                        d.memUsed = n.memUsed; d.memTot = n.memTot;
                        d.diskFree = n.diskFree; d.diskTot = n.diskTot;
                    }
                    if (vis & BIT(K_NETWORK)) {
                        d.down = n.down; d.up = n.up;
                        d.hd = std::move(n.hd); d.hu = std::move(n.hu);
                        mask |= BIT(K_NETWORK);
                    }
                    if (n.hasBat != d.hasBat || n.bat != d.bat || n.charging != d.charging) mask |= BIT(K_BATTERY);
                    d.hasBat = n.hasBat; d.bat = n.bat; d.charging = n.charging;
                }
                if (mask &= g_kinds) Notify(mask);
                // The first load figure needs two samples: take the second soon.
                statDue = GetTickCount64() + (statDue == 0 ? 700
                          : !(vis & (kLoad | BIT(K_NETWORK))) ? 30'000
                          : OnBatterySaver() ? 10'000 : 2000);
            }
            if ((vis & BIT(K_BATTERY)) && now >= btDue) {
                auto v = BluetoothBatteries();
                bool diff;
                {
                    std::lock_guard lk(g_dMx);
                    diff = v.size() != g_d.bt.size();
                    for (size_t i = 0; !diff && i < v.size(); i++)
                        diff = v[i].name != g_d.bt[i].name || v[i].bat != g_d.bt[i].bat;
                    g_d.bt = std::move(v);
                }
                if (diff) Notify(BIT(K_BATTERY));
                btDue = now + 60'000;
            }
            if (screen && !g_paused && now >= scrDue) {
                if (scrDue) {
                    // A long gap means the PC slept or the screen was off.
                    if (now - scrDue < 5000) screen->Sample(5);
                    screen->Publish(false);
                }
                scrDue = now + 5000;
                if (now >= scrSave) {
                    screen->Save();
                    scrSave = now + 60'000;
                }
            }
            if (fileDue && now >= fileDue) {
                fileDue = 0;
                LoadNotes();
                LoadRems();
                Notify(kFiles);
            }

            ULONGLONG next = never;
            vis = g_paused ? 0 : g_visible.load() & g_kinds;
            if (vis & kStats) next = min(next, statDue);
            if (vis & BIT(K_BATTERY)) next = min(next, btDue);
            if (screen && !g_paused) next = min(next, scrDue);
            if (fileDue) next = min(next, fileDue);
            now = GetTickCount64();
            HANDLE hs[4] = {g_stopEv, g_sysWake, regW};
            DWORD n = 3;
            if (dirW != INVALID_HANDLE_VALUE) hs[n++] = dirW;
            DWORD r = WaitForMultipleObjects(n, hs, FALSE,
                                             next == never ? INFINITE : next > now ? (DWORD)(next - now) : 0);
            if (r == WAIT_OBJECT_0 + 2) {
                watch();
                if (HWND h = g_main) PostMessageW(h, WM_WALLPAPER, 0, 0);
            } else if (r == WAIT_OBJECT_0 + 3) {
                fileDue = GetTickCount64() + 300;  // editors write in several steps
                if (!FindNextChangeNotification(dirW)) {
                    FindCloseChangeNotification(dirW);
                    dirW = INVALID_HANDLE_VALUE;
                }
            } else if (r == WAIT_FAILED) {
                Wh_Log(L"Wait failed: %u", GetLastError());
                WaitForSingleObject(g_stopEv, 1000);
            }
        }
        if (screen) screen->Save();
        if (key) RegCloseKey(key);
        CloseHandle(regW);
        if (dirW != INVALID_HANDLE_VALUE) FindCloseChangeNotification(dirW);
    }
    winrt::uninit_apartment();
}

// ===========================================================================
// UI: grid layout, windows, z-order, dragging, menu, timers
// ===========================================================================

constexpr UINT_PTR TM_CLOCK = 1, TM_Z = 2, TM_WALL = 3, TM_COVER = 4,
                   TM_MUSIC = 5, TM_ANIM = 6, TM_LAYOUT = 7;
constexpr wchar_t kMainCls[] = L"LiquidGlassWidgetsMain";
constexpr wchar_t kCardCls[] = L"LiquidGlassWidgetsCard";
constexpr UINT kSwp = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE;

static vector<std::unique_ptr<Widget>> g_w;
static HWND g_wndMain, g_wndHole, g_wndEdit;
static int g_cellPx, g_gapPx, g_cols, g_rows, g_orgX, g_orgY;
static bool g_locked, g_ownZ, g_musicTimer;
static UINT g_msgTaskbar;
static ULONGLONG g_lastCover, g_animStart;

static struct {
    Widget* w;
    bool moved;
    POINT start;  // cursor, screen
    int x0, y0;   // card position when the button went down
    int c, r;     // target cell
} g_drag;

static wstring WKey(const Widget& w) {
    return Fmt(L"%s.%d", kKinds[w.kind].id, w.idx);
}

// ---- stored transparency ---------------------------------------------------

static int LoadOverride(const wstring& key, int setting) {
    wstring a = L"tr." + key, b = L"trs." + key;
    int v = Wh_GetIntValue(a.c_str(), 0) - 1;
    if (v < 0) return -1;
    if (Wh_GetIntValue(b.c_str(), -1000) != setting) {
        Wh_DeleteValue(a.c_str());
        Wh_DeleteValue(b.c_str());
        return -1;
    }
    return std::clamp(v, 0, 100);
}

static void SaveOverride(const wstring& key, int setting, int v) {
    wstring a = L"tr." + key, b = L"trs." + key;
    if (v < 0) {
        Wh_DeleteValue(a.c_str());
        Wh_DeleteValue(b.c_str());
    } else {
        Wh_SetIntValue(a.c_str(), v + 1);
        Wh_SetIntValue(b.c_str(), setting);
    }
}

// ---- metrics and grid ------------------------------------------------------

static void ComputeMetrics() {
    vector<HMONITOR> mons;
    EnumDisplayMonitors(
        nullptr, nullptr,
        [](HMONITOR m, HDC, LPRECT, LPARAM p) WINAPI -> BOOL {
            ((vector<HMONITOR>*)p)->push_back(m);
            return TRUE;
        },
        (LPARAM)&mons);
    std::stable_partition(mons.begin(), mons.end(), [](HMONITOR m) {
        MONITORINFO mi{sizeof(mi)};
        return GetMonitorInfoW(m, &mi) && (mi.dwFlags & MONITORINFOF_PRIMARY);
    });
    HMONITOR mon = mons.empty() ? MonitorFromPoint({}, MONITOR_DEFAULTTOPRIMARY)
                   : S.monitor >= 1 && S.monitor <= (int)mons.size()
                       ? mons[S.monitor - 1]
                       : mons[0];
    MONITORINFO mi{sizeof(mi)};
    if (GetMonitorInfoW(mon, &mi)) {
        g_mon = mi.rcMonitor;
        g_work = mi.rcWork;
    }
    UINT dx = 96, dy = 96;
    using GetDpi_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto getDpi = (GetDpi_t)(void*)GetProcAddress(
        LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32),
        "GetDpiForMonitor");
    if (getDpi) getDpi(mon, 0, &dx, &dy);
    g_cellPx = max(40, MulDiv(S.cell, dx, 96));
    g_gapPx = max(0, MulDiv(S.gap, dx, 96));
    g_scale = g_cellPx / 150.f;
    g_pad = (int)std::ceil(16 * g_scale);

    int W = g_work.right - g_work.left, H = g_work.bottom - g_work.top;
    int pitch = g_cellPx + g_gapPx;
    g_cols = max(1, (W + g_gapPx) / pitch);
    g_rows = max(1, (H + g_gapPx) / pitch);
    int freeX = max(0, W - (g_cols * pitch - g_gapPx));
    int freeY = max(0, H - (g_rows * pitch - g_gapPx));
    int mx = min(freeX / 2, g_gapPx);
    g_orgX = S.right ? g_work.left + freeX - mx : g_work.left + mx;
    g_orgY = g_work.top + freeY / 2;
}

static int CellX(int c) { return g_orgX + c * (g_cellPx + g_gapPx); }
static int CellY(int r) { return g_orgY + r * (g_cellPx + g_gapPx); }

struct Grid {
    vector<char> used = vector<char>((size_t)g_cols * g_rows);
    bool Free(int c, int r, int cw, int ch) const {
        if (c < 0 || r < 0 || c + cw > g_cols || r + ch > g_rows) return false;
        for (int y = r; y < r + ch; y++)
            for (int x = c; x < c + cw; x++)
                if (used[y * g_cols + x]) return false;
        return true;
    }
    void Put(const Widget& w) {
        for (int y = w.r; y < w.r + w.ch; y++)
            for (int x = w.c; x < w.c + w.cw; x++) used[y * g_cols + x] = 1;
    }
};

static void SavePositions() {
    for (auto& w : g_w) {
        if (w->c < 0) continue;
        int rel = S.right ? g_cols - w->c - w->cw : w->c;
        Wh_SetIntValue((L"pos." + WKey(*w)).c_str(), rel | w->r << 16);
    }
}

static void LayoutWidgets() {
    Grid grid;
    vector<Widget*> rest;
    for (auto& w : g_w) {
        w->c = w->r = -1;
        int v = Wh_GetIntValue((L"pos." + WKey(*w)).c_str(), -1);
        if (v >= 0) {
            int rel = v & 0xffff, r = v >> 16;
            int c = S.right ? g_cols - rel - w->cw : rel;
            if (grid.Free(c, r, w->cw, w->ch)) {
                w->c = c;
                w->r = r;
                grid.Put(*w);
                continue;
            }
        }
        rest.push_back(w.get());
    }
    // Smallest block of columns, on the anchored side, that takes everything.
    for (int k = min(4, g_cols); k <= g_cols && !rest.empty(); k++) {
        Grid g = grid;
        int c0 = S.right ? g_cols - k : 0;
        bool all = true;
        for (Widget* w : rest) {
            w->c = w->r = -1;
            for (int r = 0; r < g_rows && w->c < 0; r++)
                for (int c = c0; c + w->cw <= c0 + k; c++)
                    if (g.Free(c, r, w->cw, w->ch)) {
                        w->c = c;
                        w->r = r;
                        g.Put(*w);
                        break;
                    }
            all &= w->c >= 0;
        }
        if (all) break;
    }
    for (auto& w : g_w) {
        w->pw = w->cw * g_cellPx + (w->cw - 1) * g_gapPx;
        w->ph = w->ch * g_cellPx + (w->ch - 1) * g_gapPx;
        w->glass.clear();
        w->dirty = true;
        if (w->c < 0) {
            Wh_Log(L"No room for widget %s", WKey(*w).c_str());
            continue;
        }
        w->x = CellX(w->c);
        w->y = CellY(w->r);
    }
}

// ---- z-order: directly above the desktop, below every other window ---------

static HWND DesktopWindow() {
    HWND p = FindWindowW(L"Progman", nullptr);
    if (p && FindWindowExW(p, nullptr, L"SHELLDLL_DefView", nullptr)) return p;
    for (HWND w = nullptr; (w = FindWindowExW(nullptr, w, L"WorkerW", nullptr));)
        if (FindWindowExW(w, nullptr, L"SHELLDLL_DefView", nullptr)) return w;
    return p;
}

static bool IsOurs(HWND h) {
    if (h == g_wndHole) return true;
    for (auto& w : g_w)
        if (w->hwnd == h) return true;
    return false;
}

static int g_zRetry;  // re-checks left after a change

// Windows that may sit between the desktop and the widgets without harm: hidden,
// minimised or desktop-level ones (such as another widget app's).
static bool HarmlessZ(HWND h) {
    if (!IsWindowVisible(h) || IsIconic(h)) return true;
    if (GetWindowLongW(h, GWL_EXSTYLE) & WS_EX_NOACTIVATE) return true;
    if (h == GetForegroundWindow()) return false;  // still cloaked while it opens
    DWORD cloaked = 0;
    DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    return cloaked != 0;
}

static bool IsTopmost(HWND h) {
    return (GetWindowLongW(h, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
}

static void ApplyZ() {
    HWND desk = DesktopWindow();
    if (!desk) return;  // Explorer is restarting; TaskbarCreated follows
    const size_t total = g_w.size() + (g_wndHole ? 1 : 0);
    const bool dragging = g_drag.w && g_drag.moved;

    // Walk up from the desktop to the first application window.
    size_t near_ = 0;
    vector<HWND> anchors;  // from the desktop up
    bool app = false;
    for (HWND q = desk; (q = GetWindow(q, GW_HWNDPREV));) {
        if (IsOurs(q)) {
            if (!IsTopmost(q)) near_++;
            continue;
        }
        if (IsTopmost(q)) break;
        anchors.push_back(q);
        if (!HarmlessZ(q)) {
            app = true;
            break;
        }
    }

    auto each = [&](auto&& put) {
        g_ownZ = true;
        if (dragging) put(g_drag.w->hwnd);
        for (auto& w : g_w)
            if (!(dragging && g_drag.w == w.get())) put(w->hwnd);
        if (g_wndHole) put(g_wndHole);
        g_ownZ = false;
    };
    auto place = [](HWND h, HWND after) {
        return SetWindowPos(h, after, 0, 0, 0, 0, kSwp | SWP_NOOWNERZORDER) != 0;
    };

    if (!app) {
        // Nothing but the desktop is showing. Explorer raises it when it is
        // clicked, so only the topmost band keeps the widgets from vanishing
        // behind it until the next event.
        bool ok = !dragging;
        for (auto& w : g_w) ok = ok && IsTopmost(w->hwnd);
        if (g_wndHole) ok = ok && IsTopmost(g_wndHole);
        // A window that opens without taking the focus sends no event, so keep an
        // eye on it for as long as the widgets are topmost.
        if (ok) {
            if (g_zRetry > 0) g_zRetry--;
            SetCoalescableTimer(g_wndMain, TM_Z, g_zRetry > 0 ? 200 : 1000, nullptr, 50);
            return;
        }
        HWND after = HWND_TOPMOST;
        each([&](HWND h) {
            if (place(h, after)) after = h;
        });
    } else {
        if (near_ == total && !dragging) return;
        // Go right behind the application window. Windows refuses that when it
        // belongs to an elevated process, then any harmless one below will do.
        HWND after = nullptr;
        HWND first = dragging ? g_drag.w->hwnd : g_w.empty() ? nullptr : g_w[0]->hwnd;
        if (!first) return;
        g_ownZ = true;
        for (size_t i = anchors.size(); i-- && !after;)
            if (place(first, anchors[i])) after = first;
        g_ownZ = false;
        if (after) {
            each([&](HWND h) {
                if (h != first && place(h, after)) after = h;
            });
        } else {
            // Only elevated windows down there: go below the desktop and send
            // that to the bottom right away.
            each([&](HWND h) { place(h, HWND_BOTTOM); });
            SetWindowPos(desk, HWND_BOTTOM, 0, 0, 0, 0, kSwp);
        }
    }
    // The shell may still be moving windows: look again shortly.
    if (g_zRetry > 0) {
        g_zRetry--;
        SetTimer(g_wndMain, TM_Z, 300, nullptr);
    } else if (!app) {
        SetCoalescableTimer(g_wndMain, TM_Z, 1000, nullptr, 200);
    }
}

// ---- covered widgets are neither drawn nor fed with data -------------------

static bool g_uiPaused;

static void PaintDirty() {
    if (g_uiPaused) return;
    for (auto& w : g_w)
        if (w->dirty && !w->covered && w->c >= 0) Render(*w);
}

static void UpdateVisible() {
    unsigned mask = 0;
    bool anyCovered = false;
    for (auto& w : g_w) {
        if (w->c < 0) continue;
        if (w->covered) anyCovered = true;
        else mask |= BIT(w->kind);
    }
    if (g_uiPaused) mask = 0;
    unsigned old = g_visible.exchange(mask);
    if (mask & ~old) {
        SetEvent(g_sysWake);
        SetEvent(g_netWake);
    }
    if (!mask != !old) SetEvent(g_wallWake);
    if (anyCovered && !g_uiPaused)
        SetCoalescableTimer(g_wndMain, TM_COVER, 2000, nullptr, 500);
    else
        KillTimer(g_wndMain, TM_COVER);

    bool tick = false;
    if (mask & BIT(K_MUSIC)) {
        std::lock_guard lk(g_dMx);
        tick = g_d.music && g_d.playing;
    }
    if (tick != g_musicTimer) {
        g_musicTimer = tick;
        if (tick) SetCoalescableTimer(g_wndMain, TM_MUSIC, 1000, nullptr, 100);
        else KillTimer(g_wndMain, TM_MUSIC);
    }
}

static void CheckCovered() {
    g_lastCover = GetTickCount64();
    if (g_uiPaused) return;
    HWND desk = DesktopWindow();
    vector<RECT> tops;
    for (HWND h = GetTopWindow(nullptr); h && h != desk;
         h = GetWindow(h, GW_HWNDNEXT)) {
        if (!IsWindowVisible(h) || IsIconic(h)) continue;
        LONG ex = GetWindowLongW(h, GWL_EXSTYLE);
        if (ex & WS_EX_TRANSPARENT) continue;
        if (ex & WS_EX_LAYERED) {
            BYTE alpha = 0;
            DWORD how = 0;
            if (!GetLayeredWindowAttributes(h, nullptr, &alpha, &how) ||
                (how & LWA_COLORKEY) || ((how & LWA_ALPHA) && alpha < 255))
                continue;
        }
        RECT rgn;
        if (GetWindowRgnBox(h, &rgn) > NULLREGION)
            continue;
        DWORD cloaked = 0;
        DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
        if (cloaked) continue;
        RECT rc;
        if (FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &rc,
                                         sizeof(rc))) &&
            !GetWindowRect(h, &rc))
            continue;
        if (rc.right - rc.left > 60 && rc.bottom - rc.top > 60)
            tops.push_back(rc);
    }
    for (auto& w : g_w) {
        if (w->c < 0) continue;
        RECT card{w->x, w->y, w->x + w->pw, w->y + w->ph}, tmp;
        bool covered = false, touched = false;
        for (RECT& t : tops) touched |= !!IntersectRect(&tmp, &card, &t);
        if (touched && g_drag.w != w.get()) {
            HRGN a = CreateRectRgnIndirect(&card);
            for (RECT& t : tops) {
                HRGN b = CreateRectRgnIndirect(&t);
                covered = CombineRgn(a, a, b, RGN_DIFF) == NULLREGION;
                DeleteObject(b);
                if (covered) break;
            }
            DeleteObject(a);
        }
        w->covered = covered;
    }
    UpdateVisible();
    PaintDirty();
}

enum : unsigned { PAUSE_LOCK = 1, PAUSE_DISPLAY = 2 };
static unsigned g_pauseWhy;

static void SetPaused(unsigned why, bool on) {
    g_pauseWhy = on ? g_pauseWhy | why : g_pauseWhy & ~why;
    const bool p = g_pauseWhy != 0;
    if (g_uiPaused == p) return;
    g_uiPaused = p;
    g_paused = p;
    if (p) {
        UpdateVisible();
    } else {
        for (auto& w : g_w)
            if (BIT(w->kind) &
                (BIT(K_CLOCK) | BIT(K_WORLD) | BIT(K_CALENDAR) | BIT(K_SUN)))
                w->dirty = true;
        ApplyZ();
        CheckCovered();
    }
    SetEvent(g_sysWake);
    SetEvent(g_netWake);
}

// ---- clock -----------------------------------------------------------------

static void ArmClock() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    UINT ms = (60 - st.wSecond) * 1000 - st.wMilliseconds + 15;
    SetCoalescableTimer(g_wndMain, TM_CLOCK, ms, nullptr, 50);
}

static void MarkDirty(unsigned mask) {
    for (auto& w : g_w)
        if (mask & BIT(w->kind)) w->dirty = true;
}

static void ClockTick(bool all) {
    SYSTEMTIME st;
    GetLocalTime(&st);
    unsigned m = BIT(K_CLOCK) | BIT(K_WORLD) | BIT(K_SUN);
    if (all || st.wMinute % 5 == 0) m |= BIT(K_CALENDAR) | BIT(K_WEATHER);
    MarkDirty(m);
    PaintDirty();
    ArmClock();
}

// ---- drop placeholder ------------------------------------------------------

static void ShowHole(const Widget& w) {
    int W = w.pw, H = w.ph;
    if (!g_wndHole)
        g_wndHole = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
                WS_EX_TRANSPARENT,
            kCardCls, nullptr, WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
            GetModuleHandleW(nullptr), nullptr);
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), W, -H, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
    uint32_t* px = nullptr;
    HDC dc = CreateCompatibleDC(nullptr);
    HBITMAP bm = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void**)&px, nullptr, 0);
    if (bm) {
        HGDIOBJ old = SelectObject(dc, bm);
        float R = min(S.radius * g_scale, min(W, H) / 2.f);
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++) {
                float qx = std::fabs(x + .5f - W / 2.f) - W / 2.f + R;
                float qy = std::fabs(y + .5f - H / 2.f) - H / 2.f + R;
                float d = std::hypot(max(qx, 0.f), max(qy, 0.f)) +
                          min(max(qx, qy), 0.f) - R;
                float cov = std::clamp(.5f - d, 0.f, 1.f);
                float edge = std::clamp(d + 2.f, 0.f, 1.f);
                uint32_t a = (uint32_t)((.18f + .25f * edge) * cov * 255);
                px[y * W + x] = a * 0x01010101u;
            }
        POINT z{}, at{CellX(g_drag.c), CellY(g_drag.r)};
        SIZE sz{W, H};
        BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(g_wndHole, nullptr, &at, &sz, dc, &z, 0, &bf,
                            ULW_ALPHA);
        SelectObject(dc, old);
        DeleteObject(bm);
    }
    DeleteDC(dc);
    ShowWindow(g_wndHole, SW_SHOWNOACTIVATE);
}

static void HideHole() {
    if (g_wndHole) DestroyWindow(g_wndHole);
    g_wndHole = nullptr;
}

// ---- animation -------------------------------------------------------------

static void StartAnim() {
    for (auto& w : g_w) {
        w->ax = w->x;
        w->ay = w->y;
    }
    g_animStart = GetTickCount64();
    SetTimer(g_wndMain, TM_ANIM, 10, nullptr);
}

static void AnimTick(bool finish) {
    float t = finish ? 1.f : min(1.f, (GetTickCount64() - g_animStart) / 160.f);
    float e = 1 - (1 - t) * (1 - t) * (1 - t);
    for (auto& w : g_w) {
        if (w->c < 0 || (g_drag.w == w.get() && g_drag.moved)) continue;
        int tx = CellX(w->c), ty = CellY(w->r);
        if (w->x == tx && w->y == ty) continue;
        w->x = w->ax + (int)std::lround((tx - w->ax) * e);
        w->y = w->ay + (int)std::lround((ty - w->ay) * e);
        Render(*w);
    }
    if (t >= 1) {
        KillTimer(g_wndMain, TM_ANIM);
        CheckCovered();
    }
}

// ---- dragging --------------------------------------------------------------

static void DragTarget() {
    int pitch = g_cellPx + g_gapPx;
    Widget& w = *g_drag.w;
    auto cell = [&](int v) { return (int)std::lround((double)v / pitch); };
    g_drag.c = std::clamp(cell(w.x - g_orgX), 0, max(0, g_cols - w.cw));
    g_drag.r = std::clamp(cell(w.y - g_orgY), 0, max(0, g_rows - w.ch));
}

// Moves the dragged widget to the target; whatever is in the way goes to the
// nearest free place. Leaves everything untouched when that is impossible.
static bool DropAt(Widget& w, int c, int r) {
    vector<std::pair<int, int>> old;
    for (auto& o : g_w) old.push_back({o->c, o->r});
    w.c = c;
    w.r = r;
    Grid g;
    g.Put(w);
    vector<Widget*> moved;
    for (auto& o : g_w) {
        if (o.get() == &w || o->c < 0) continue;
        if (o->c < c + w.cw && c < o->c + o->cw && o->r < r + w.ch &&
            r < o->r + o->ch)
            moved.push_back(o.get());
        else
            g.Put(*o);
    }
    std::sort(moved.begin(), moved.end(), [](Widget* a, Widget* b) {
        return a->cw * a->ch > b->cw * b->ch;
    });
    for (Widget* o : moved) {
        int best = INT_MAX, bc = -1, br = -1;
        for (int y = 0; y + o->ch <= g_rows; y++)
            for (int x = 0; x + o->cw <= g_cols; x++) {
                int d = (x - o->c) * (x - o->c) + (y - o->r) * (y - o->r);
                if (d < best && g.Free(x, y, o->cw, o->ch)) {
                    best = d;
                    bc = x;
                    br = y;
                }
            }
        if (bc < 0) {
            for (size_t i = 0; i < g_w.size(); i++)
                std::tie(g_w[i]->c, g_w[i]->r) = old[i];
            return false;
        }
        o->c = bc;
        o->r = br;
        g.Put(*o);
    }
    return true;
}

static void EndDrag(bool drop) {
    Widget* w = g_drag.w;
    bool moved = g_drag.moved;
    if (!w) return;
    int c = g_drag.c, r = g_drag.r;
    g_drag = {};
    if (GetCapture() == w->hwnd) ReleaseCapture();
    if (!moved) return;
    HideHole();
    if (drop && DropAt(*w, c, r)) SavePositions();
    StartAnim();
    ApplyZ();
}

static void DragMove(POINT pt) {
    Widget& w = *g_drag.w;
    if (!g_drag.moved) {
        int lim = max(4, (int)(4 * g_scale));
        if (g_locked || (abs(pt.x - g_drag.start.x) < lim &&
                         abs(pt.y - g_drag.start.y) < lim))
            return;
        AnimTick(true);
        g_drag.moved = true;
        g_drag.c = w.c;
        g_drag.r = w.r;
        ShowHole(w);
        ApplyZ();
    }
    w.x = g_drag.x0 + pt.x - g_drag.start.x;
    w.y = g_drag.y0 + pt.y - g_drag.start.y;
    int c = g_drag.c, r = g_drag.r;
    DragTarget();
    if (c != g_drag.c || r != g_drag.r)
        SetWindowPos(g_wndHole, nullptr, CellX(g_drag.c), CellY(g_drag.r), 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    Render(w);
}

// ---- actions ---------------------------------------------------------------

static void Launch(wstring target) {
    if (target.empty()) return;
    std::thread([target = std::move(target)] {
        CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        wchar_t buf[2048];
        DWORD n = ExpandEnvironmentStringsW(target.c_str(), buf, 2048);
        const wchar_t* t = n && n <= 2048 ? buf : target.c_str();
        ShellExecuteW(nullptr, nullptr, t, nullptr, nullptr, SW_SHOWNORMAL);
        CoUninitialize();
    }).detach();
}

static void OpenLink(const wstring& url) {
    if (StrCmpNIW(url.c_str(), L"http://", 7) == 0 ||
        StrCmpNIW(url.c_str(), L"https://", 8) == 0)
        Launch(url);
}

static void ForceRefresh(unsigned mask) {
    g_refresh |= mask;
    SetEvent(g_netWake);
    SetEvent(g_sysWake);
}

static LRESULT CALLBACK EditProc(HWND h, UINT m, WPARAM wp, LPARAM lp, UINT_PTR,
                                 DWORD_PTR) {
    auto close = [&] {
        if (g_wndEdit == h) {
            g_wndEdit = nullptr;
            PostMessageW(h, WM_CLOSE, 0, 0);
        }
    };
    switch (m) {
        case WM_GETDLGCODE:
            return DLGC_WANTALLKEYS;
        case WM_CHAR:
            if (wp == VK_RETURN || wp == VK_ESCAPE) return 0;
            break;
        case WM_KEYDOWN:
            if (wp == VK_ESCAPE) {
                close();
                return 0;
            }
            if (wp == VK_RETURN) {
                wchar_t buf[256];
                GetWindowTextW(h, buf, 256);
                wstring s = Trim(buf);
                if (!s.empty()) {
                    auto rems = ReadRems();
                    rems.push_back({s, false});
                    WriteRems(std::move(rems));
                    SetWindowTextW(h, L"");
                } else {
                    close();
                }
                return 0;
            }
            break;
        case WM_KILLFOCUS:
            close();
            break;
        case WM_NCDESTROY:
            if (g_wndEdit == h) g_wndEdit = nullptr;
            DeleteObject((HFONT)SendMessageW(h, WM_GETFONT, 0, 0));
            RemoveWindowSubclass(h, EditProc, 1);
            break;
    }
    return DefSubclassProc(h, m, wp, lp);
}

static void ShowReminderEdit(const Widget& w) {
    if (g_wndEdit) return;
    int mx = (int)(14 * g_scale), h = (int)(30 * g_scale);
    HWND e = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_CLIENTEDGE, WC_EDITW, L"",
        WS_POPUP | ES_AUTOHSCROLL, w.x + mx, w.y + (int)(38 * g_scale),
        w.pw - 2 * mx, h, g_wndMain, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!e) return;
    HFONT f = CreateFontW(-(int)(14 * g_scale), 0, 0, 0, FW_NORMAL, 0, 0, 0,
                          DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0,
                          L"Segoe UI Variable Text");
    SendMessageW(e, WM_SETFONT, (WPARAM)f, FALSE);
    SendMessageW(e, EM_SETLIMITTEXT, 200, 0);
    SendMessageW(e, EM_SETCUEBANNER, TRUE,
                 (LPARAM)T(L"Việc cần làm, Enter để thêm", L"Reminder, Enter to add"));
    SetWindowSubclass(e, EditProc, 1, 0);
    ShowWindow(e, SW_SHOW);
    SetForegroundWindow(e);
    SetFocus(e);
    g_wndEdit = e;
}

static void NewNote() {
    SYSTEMTIME t;
    GetLocalTime(&t);
    wstring path = NotesDir() + Fmt(L"\\%s %04d-%02d-%02d %02d%02d%02d.txt",
                                    T(L"Ghi chú", L"Note"), t.wYear, t.wMonth,
                                    t.wDay, t.wHour, t.wMinute, t.wSecond);
    HANDLE f = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                           0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    CloseHandle(f);
    Launch(path);
}

static const Hit* HitAt(const Widget& w, int px, int py) {
    float x = (px - g_pad) / g_scale, y = (py - g_pad) / g_scale;
    for (size_t i = w.hits.size(); i-- > 0;) {
        const auto& r = w.hits[i].r;
        if (x >= r.left && x < r.right && y >= r.top && y < r.bottom)
            return &w.hits[i];
    }
    return nullptr;
}

static void OnClick(Widget& w, const Hit& hit) {
    size_t i = (size_t)hit.arg;
    std::unique_lock lk(g_dMx);
    switch (hit.id) {
        case H_NEWS:
            if (i < g_d.news.size()) OpenLink(g_d.news[i].link);
            break;
        case H_NOTE:
            if (i < g_d.notes.size()) Launch(g_d.notes[i].path);
            break;
        case H_REM:
            if (i < g_d.rems.size()) {
                wstring text = g_d.rems[i].text;
                bool done = g_d.rems[i].done;
                lk.unlock();
                auto rems = ReadRems();
                for (auto& r : rems)
                    if (r.text == text && r.done == done) {
                        r.done = !done;
                        break;
                    }
                WriteRems(std::move(rems));
            }
            break;
        case H_HA:
            if (i < g_d.ha.size()) {
                wstring id = g_d.ha[i].id;
                lk.unlock();
                {
                    std::lock_guard hl(g_haMx);
                    g_haToggle.push_back(id);
                }
                SetEvent(g_netWake);
            }
            break;
        case H_NOTEADD:
            lk.unlock();
            NewNote();
            break;
        case H_REMADD:
            lk.unlock();
            ShowReminderEdit(w);
            break;
        case H_PHOTO:
            ForceRefresh(BIT(K_PHOTOS));
            break;
        case H_PREV:
        case H_PLAY:
        case H_NEXT:
            g_mediaCmd = hit.id - H_PREV + 1;
            SetEvent(g_sysWake);
            break;
        case H_SHORTCUT:
            if (i < S.shortcuts.size()) Launch(S.shortcuts[i].value);
            break;
    }
}

// ---- transparency and context menu -----------------------------------------

static void SetWidgetTr(Widget& w, int v) {
    SaveOverride(WKey(w), w.cfgTr, v);
    w.tr = v >= 0 ? v : w.cfgTr;
    w.glass.clear();
    w.dirty = true;
    PaintDirty();
}

static void SetGlobalTr(int v) {
    SaveOverride(L"global", S.transparency, v);
    g_trOverride = v;
    for (auto& w : g_w) {
        w->glass.clear();
        w->dirty = true;
    }
    PaintDirty();
}

static void ShowMenu(Widget& w, POINT pt) {
    enum { C_REFRESH = 1, C_LOCK, C_RESET, C_FOLDER, C_CLEAR, C_ONE = 100, C_ALL = 300 };
    auto presets = [](int base, int cur, const wchar_t* def) {
        HMENU m = CreatePopupMenu();
        for (int v = 0; v <= 100; v += 20)
            AppendMenuW(m, MF_STRING | (cur == v ? MF_CHECKED : 0), base + v,
                        Fmt(L"%d%%", v).c_str());
        AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(m, MF_STRING | (cur < 0 ? MF_CHECKED : 0), base + 101, def);
        return m;
    };
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_POPUP, (UINT_PTR)presets(C_ONE, w.tr, T(L"Theo thiết lập chung", L"Use the common value")),
                T(L"Độ trong suốt của widget này", L"Transparency of this widget"));
    AppendMenuW(m, MF_POPUP, (UINT_PTR)presets(C_ALL, g_trOverride, T(L"Theo phần Settings của mod", L"Use the mod settings")),
                T(L"Độ trong suốt chung", L"Common transparency"));
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    if (w.kind == K_REMINDERS)
        AppendMenuW(m, MF_STRING, C_CLEAR, T(L"Xoá việc đã xong", L"Clear completed"));
    AppendMenuW(m, MF_STRING, C_REFRESH, T(L"Làm mới dữ liệu", L"Refresh data"));
    AppendMenuW(m, MF_STRING, C_FOLDER, T(L"Mở thư mục dữ liệu", L"Open data folder"));
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING | (g_locked ? MF_CHECKED : 0), C_LOCK, T(L"Khoá vị trí", L"Lock positions"));
    AppendMenuW(m, MF_STRING, C_RESET, T(L"Xếp lại từ đầu", L"Reset layout"));
    SetForegroundWindow(g_wndMain);
    int cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0,
                             g_wndMain, nullptr);
    PostMessageW(g_wndMain, WM_NULL, 0, 0);
    DestroyMenu(m);
    if (cmd >= C_ALL) {
        SetGlobalTr(cmd == C_ALL + 101 ? -1 : cmd - C_ALL);
    } else if (cmd >= C_ONE) {
        SetWidgetTr(w, cmd == C_ONE + 101 ? -1 : cmd - C_ONE);
    } else if (cmd == C_REFRESH) {
        ForceRefresh(BIT(w.kind));
    } else if (cmd == C_FOLDER) {
        SHCreateDirectoryExW(nullptr, DataDir().c_str(), nullptr);
        Launch(DataDir());
    } else if (cmd == C_CLEAR) {
        auto rems = ReadRems();
        std::erase_if(rems, [](auto& r) { return r.done; });
        WriteRems(std::move(rems));
    } else if (cmd == C_LOCK) {
        g_locked = !g_locked;
        Wh_SetIntValue(L"lock", g_locked);
        Wh_SetIntValue(L"lock.s", S.locked);
    } else if (cmd == C_RESET) {
        for (auto& o : g_w) Wh_DeleteValue((L"pos." + WKey(*o)).c_str());
        vector<POINT> was;
        for (auto& o : g_w) was.push_back({o->x, o->y});
        LayoutWidgets();
        for (size_t i = 0; i < g_w.size(); i++)
            if (g_w[i]->c >= 0 && IsWindowVisible(g_w[i]->hwnd)) {
                g_w[i]->x = was[i].x;
                g_w[i]->y = was[i].y;
            }
        for (auto& o : g_w)
            ShowWindow(o->hwnd, o->c >= 0 ? SW_SHOWNOACTIVATE : SW_HIDE);
        StartAnim();
        PaintDirty();
    }
}

// ---- card window -----------------------------------------------------------

static LRESULT CALLBACK CardProc(HWND h, UINT m, WPARAM wp, LPARAM lp) {
    auto* w = (Widget*)GetWindowLongPtrW(h, GWLP_USERDATA);
    if (!w) return DefWindowProcW(h, m, wp, lp);
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_WINDOWPOSCHANGING:
            if (!g_ownZ) ((WINDOWPOS*)lp)->flags |= SWP_NOZORDER;
            return 0;
        case WM_LBUTTONDOWN: {
            if (g_drag.w) return 0;
            g_drag = {};
            g_drag.w = w;
            GetCursorPos(&g_drag.start);
            // An unfinished snap animation ends here.
            g_drag.x0 = CellX(w->c);
            g_drag.y0 = CellY(w->r);
            SetCapture(h);
            return 0;
        }
        case WM_MOUSEMOVE:
            if (g_drag.w == w && (wp & MK_LBUTTON)) {
                POINT pt;
                GetCursorPos(&pt);
                DragMove(pt);
            }
            return 0;
        case WM_LBUTTONUP:
            if (g_drag.w == w) {
                bool moved = g_drag.moved;
                EndDrag(true);
                if (!moved)
                    if (const Hit* hit =
                            HitAt(*w, GET_X_LPARAM(lp), GET_Y_LPARAM(lp)))
                        OnClick(*w, Hit(*hit));
            }
            return 0;
        case WM_CAPTURECHANGED:
            if (g_drag.w == w && (HWND)lp != h) EndDrag(false);
            return 0;
        case WM_SETCURSOR: {
            POINT pt;
            GetCursorPos(&pt);
            const Hit* hit =
                HitAt(*w, pt.x - w->x + g_pad, pt.y - w->y + g_pad);
            SetCursor(LoadCursorW(nullptr, hit ? IDC_HAND : IDC_ARROW));
            return TRUE;
        }
        case WM_RBUTTONUP: {
            if (g_drag.w) return 0;
            POINT pt;
            GetCursorPos(&pt);
            ShowMenu(*w, pt);
            return 0;
        }
        case WM_MOUSEWHEEL:
            if (GET_KEYSTATE_WPARAM(wp) & MK_CONTROL) {
                int d = GET_WHEEL_DELTA_WPARAM(wp) > 0 ? 5 : -5;
                int v = std::clamp(WidgetTr(*w) + d, 0, 100);
                if (v != WidgetTr(*w)) SetWidgetTr(*w, v);
            }
            return 0;
    }
    return DefWindowProcW(h, m, wp, lp);
}

// ---- shortcut icons --------------------------------------------------------

static PixP LoadIconPix(const wstring& target, int size) {
    wchar_t path[2048], full[2048];
    DWORD n = ExpandEnvironmentStringsW(target.c_str(), path, 2048);
    if (!n || n > 2048) return nullptr;
    if (!wcschr(path, L'\\') && !wcschr(path, L':') &&
        SearchPathW(nullptr, path, L".exe", 2048, full, nullptr))
        wcscpy_s(path, full);
    if (StrCmpNIW(path, L"http", 4) == 0) return nullptr;
    Com<IShellItemImageFactory> f;
    if (FAILED(SHCreateItemFromParsingName(path, nullptr, IID_IShellItemImageFactory,
                                           f.putv())))
        return nullptr;
    HBITMAP bm = nullptr;
    if (FAILED(f->GetImage({size, size}, SIIGBF_ICONONLY | SIIGBF_RESIZETOFIT, &bm)))
        return nullptr;
    PixP out;
    BITMAP b;
    if (GetObjectW(bm, sizeof(b), &b) && b.bmWidth > 0 && b.bmHeight) {
        out = std::make_shared<Pix>();
        out->w = b.bmWidth;
        out->h = abs(b.bmHeight);
        out->px.resize((size_t)out->w * out->h);
        BITMAPINFO bi{};
        bi.bmiHeader = {sizeof(BITMAPINFOHEADER), out->w, -out->h, 1, 32, BI_RGB,
                        0, 0, 0, 0, 0};
        HDC dc = GetDC(nullptr);
        GetDIBits(dc, bm, 0, out->h, out->px.data(), &bi, DIB_RGB_COLORS);
        ReleaseDC(nullptr, dc);
        bool alpha = false;
        for (uint32_t p : out->px) alpha |= p >> 24 != 0;
        if (!alpha)
            for (uint32_t& p : out->px) p |= 0xff000000;
    }
    DeleteObject(bm);
    return out;
}

static void LoadIcons() {
    g_icons.clear();
    if (g_kinds & BIT(K_SHORTCUTS))
        for (auto& s : S.shortcuts)
            g_icons.push_back(LoadIconPix(s.value, (int)std::lround(28 * g_scale)));
}

// ---- main window -----------------------------------------------------------

static void Relayout() {
    EndDrag(false);
    KillTimer(g_wndMain, TM_ANIM);
    float old = g_scale;
    ComputeMetrics();
    if (old != g_scale) {
        FreeDraw();
        InitDraw();
        LoadIcons();
    }
    if (!g_wallOn) LoadBackdrop(g_wic, true);
    RestartWall();
    LayoutWidgets();
    for (auto& w : g_w)
        ShowWindow(w->hwnd, w->c >= 0 ? SW_SHOWNOACTIVATE : SW_HIDE);
    ApplyZ();
    CheckCovered();
}

static LRESULT CALLBACK MainProc(HWND h, UINT m, WPARAM wp, LPARAM lp) {
    if (m == g_msgTaskbar && m) {
        SetTimer(h, TM_LAYOUT, 1000, nullptr);
        return 0;
    }
    switch (m) {
        case WM_DATA:
            MarkDirty((unsigned)wp);
            if (GetTickCount64() - g_lastCover > 1000) {
                CheckCovered();
            } else {
                if (wp & BIT(K_MUSIC)) UpdateVisible();
                PaintDirty();
            }
            return 0;
        case WM_WALLPAPER:
            SetTimer(h, TM_WALL, 1500, nullptr);
            return 0;
        case WM_FRAME: {
            Backdrop old;
            if (!TakeWallFrame(old)) return 0;
            for (auto& w : g_w) {
                if (w->c < 0 || !WallChanged(old, *w)) continue;
                w->gx = INT_MIN;  // the glass is stale, the content is not
                if (w->covered || g_uiPaused) w->dirty = true;
                else Render(*w);
            }
            return 0;
        }
        case WM_ZORDER:
            // At once, or an opening window would show up behind the widgets.
            g_zRetry = 5;
            if (!g_uiPaused) ApplyZ();
            SetTimer(h, TM_Z, 60, nullptr);
            return 0;
        case WM_TIMER:
            switch (wp) {
                case TM_CLOCK:
                    ClockTick(false);
                    break;
                case TM_Z:
                    KillTimer(h, TM_Z);
                    if (!g_uiPaused) {
                        ApplyZ();
                        CheckCovered();
                    }
                    break;
                case TM_WALL:
                    KillTimer(h, TM_WALL);
                    if (!g_wallOn && LoadBackdrop(g_wic, false)) {
                        for (auto& w : g_w) {
                            w->glass.clear();
                            w->dirty = true;
                        }
                        PaintDirty();
                    }
                    break;
                case TM_COVER:
                    CheckCovered();
                    break;
                case TM_MUSIC:
                    MarkDirty(BIT(K_MUSIC));
                    PaintDirty();
                    break;
                case TM_ANIM:
                    AnimTick(false);
                    break;
                case TM_LAYOUT:
                    KillTimer(h, TM_LAYOUT);
                    Relayout();
                    break;
            }
            return 0;
        case WM_DISPLAYCHANGE:
            SetTimer(h, TM_LAYOUT, 500, nullptr);
            return 0;
        case WM_SETTINGCHANGE:
            if (wp == SPI_SETDESKWALLPAPER) SetTimer(h, TM_WALL, 1500, nullptr);
            else if (wp == SPI_SETWORKAREA) SetTimer(h, TM_LAYOUT, 500, nullptr);
            return 0;
        case WM_TIMECHANGE:
            ClockTick(true);
            return 0;
        case WM_WTSSESSION_CHANGE:
            if (wp == WTS_SESSION_LOCK) SetPaused(PAUSE_LOCK, true);
            else if (wp == WTS_SESSION_UNLOCK) SetPaused(PAUSE_LOCK, false);
            return 0;
        case WM_POWERBROADCAST:
            if (wp == PBT_POWERSETTINGCHANGE) {
                auto* p = (POWERBROADCAST_SETTING*)lp;
                if (p->PowerSetting == GUID_CONSOLE_DISPLAY_STATE &&
                    p->DataLength >= 4) {
                    SetPaused(PAUSE_DISPLAY, *(DWORD*)p->Data == 0);
                    ArmClock();
                }
            }
            return TRUE;
        case WM_CLOSE:
            EndMenu();
            return 0;
    }
    return DefWindowProcW(h, m, wp, lp);
}

static void CALLBACK OnWinEvent(HWINEVENTHOOK, DWORD, HWND, LONG obj, LONG, DWORD,
                                DWORD) {
    if (obj == OBJID_WINDOW) PostMessageW(g_main, WM_ZORDER, 0, 0);
}

static void UiMain() {
    HINSTANCE inst = GetModuleHandleW(nullptr);
    WNDCLASSW wc{};
    wc.lpfnWndProc = MainProc;
    wc.hInstance = inst;
    wc.lpszClassName = kMainCls;
    RegisterClassW(&wc);
    wc.lpfnWndProc = CardProc;
    wc.lpszClassName = kCardCls;
    RegisterClassW(&wc);
    g_msgTaskbar = RegisterWindowMessageW(L"TaskbarCreated");

    if (HMODULE ux = LoadLibraryExW(L"uxtheme.dll", nullptr,
                                    LOAD_LIBRARY_SEARCH_SYSTEM32))
        if (auto f = (int(WINAPI*)(int))(void*)GetProcAddress(ux, MAKEINTRESOURCEA(135)))
            f(1);

    ComputeMetrics();
    if (!InitDraw()) {
        Wh_Log(L"Direct2D is not available");
        return;
    }
    g_wndMain = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kMainCls,
                                L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, inst,
                                nullptr);
    if (!g_wndMain) return;
    g_main = g_wndMain;
    g_drag = {};
    g_uiPaused = false;
    g_paused = false;
    g_pauseWhy = 0;
    g_musicTimer = false;
    g_trOverride = LoadOverride(L"global", S.transparency);
    g_locked = Wh_GetIntValue(L"lock.s", -1) == (int)S.locked
                   ? Wh_GetIntValue(L"lock", S.locked) != 0
                   : S.locked;

    LoadIcons();
    g_wallOn = false;
    LoadBackdrop(g_wic, true);
    int count[K_COUNT]{};
    for (auto& cfg : S.widgets) {
        auto w = std::make_unique<Widget>();
        w->kind = cfg.kind;
        w->idx = count[cfg.kind]++;
        w->cfgTr = cfg.tr;
        w->tr = LoadOverride(WKey(*w), cfg.tr);
        if (w->tr < 0) w->tr = cfg.tr;
        w->cw = kKinds[cfg.kind].cw;
        w->ch = kKinds[cfg.kind].ch;
        w->hwnd = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kCardCls, L"",
            WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, inst, nullptr);
        if (!w->hwnd) continue;
        SetWindowLongPtrW(w->hwnd, GWLP_USERDATA, (LONG_PTR)w.get());
        g_w.push_back(std::move(w));
    }
    LayoutWidgets();
    for (auto& w : g_w)
        if (w->c >= 0) {
            Render(*w);
            ShowWindow(w->hwnd, SW_SHOWNOACTIVATE);
        }
    g_zRetry = 5;
    ApplyZ();
    CheckCovered();
    ArmClock();

    WTSRegisterSessionNotification(g_wndMain, NOTIFY_FOR_THIS_SESSION);
    HPOWERNOTIFY pn = RegisterPowerSettingNotification(
        g_wndMain, &GUID_CONSOLE_DISPLAY_STATE, DEVICE_NOTIFY_WINDOW_HANDLE);
    HWINEVENTHOOK hooks[3];
    DWORD evs[3][2] = {{EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND},
                       {EVENT_SYSTEM_MOVESIZEEND, EVENT_SYSTEM_MOVESIZEEND},
                       {EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND}};
    for (int i = 0; i < 3; i++)
        hooks[i] = SetWinEventHook(evs[i][0], evs[i][1], nullptr, OnWinEvent, 0, 0,
                                   WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);

    RestartWall();
    std::thread net(NetThread), sys(SysThread), wall(WallThread);

    // The stop event is tested on its own: with MWMO_INPUTAVAILABLE pending input
    // can win over a signalled event, which would spin forever.
    while (!Stopping()) {
        MsgWaitForMultipleObjectsEx(1, &g_stopEv, INFINITE, QS_ALLINPUT,
                                    MWMO_INPUTAVAILABLE);
        MSG msg;
        while (!Stopping() && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    g_main = nullptr;
    for (auto hk : hooks)
        if (hk) UnhookWinEvent(hk);
    if (pn) UnregisterPowerSettingNotification(pn);
    WTSUnRegisterSessionNotification(g_wndMain);
    if (g_wndEdit) DestroyWindow(g_wndEdit);
    HideHole();
    for (auto& w : g_w) {
        SetWindowLongPtrW(w->hwnd, GWLP_USERDATA, 0);
        DestroyWindow(w->hwnd);
    }
    g_w.clear();
    DestroyWindow(g_wndMain);
    g_wndMain = nullptr;
    net.join();
    sys.join();
    wall.join();
}

static void UiThread() {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    UiMain();
    FreeDraw();
    CoUninitialize();
}

// ===========================================================================
// Mod callbacks (dedicated windhawk.exe process)
// ===========================================================================

static std::thread g_uiThread;

static void Start() {
    ResetEvent(g_stopEv);
    g_uiThread = std::thread(UiThread);
}

static void Stop() {
    SetEvent(g_stopEv);
    CancelHttp();
    if (HWND h = g_main) PostMessageW(h, WM_CLOSE, 0, 0);
    if (g_uiThread.joinable()) g_uiThread.join();
}

BOOL WhTool_ModInit() {
    // C++/WinRT keeps activation factories for the life of the process. They would
    // dangle once the threads of a previous start (before a settings change) are
    // gone, so the multithreaded apartment is kept alive for good.
    if (HMODULE com = GetModuleHandleW(L"combase.dll"))
        if (auto keep = (HRESULT(WINAPI*)(void**))(void*)GetProcAddress(com, "CoIncrementMTAUsage")) {
            void* cookie;
            keep(&cookie);
        }
    g_stopEv = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_sysWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_netWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_wallWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    LoadSettings();
    Start();
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Stop();
    LoadSettings();
    Start();
}

void WhTool_ModUninit() {
    Stop();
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

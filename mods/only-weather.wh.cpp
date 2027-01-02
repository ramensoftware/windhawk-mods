// ==WindhawkMod==
// @id              only-weather
// @name            Only Weather — Native Taskbar Weather
// @description     Native Windows 11 taskbar weather button with a Fluent Design weather flyout — no Widgets, no WebView, no news clutter.
// @description:de  Nativer Windows 11 Taskleisten-Wetterbutton mit Fluent-Flyout — ohne Widgets, ohne WebView.
// @description:es  Botón de clima nativo en la barra de tareas de Windows 11 con panel Fluent — sin Widgets ni WebView.
// @description:fr  Bouton météo natif Windows 11 avec panneau Fluent — sans Widgets ni WebView.
// @description:id  Tombol cuaca asli di taskbar Windows 11 dengan panel Fluent — tanpa Widgets, tanpa WebView.
// @description:it  Pulsante meteo nativo sulla barra delle applicazioni di Windows 11 con pannello Fluent — senza Widget né WebView.
// @description:ja  Windows 11 タスクバー用のネイティブ Fluent 天気ボタンとフライアウト — Widgets・WebView 不要。
// @description:ko  Windows 11 작업 표시줄용 네이티브 Fluent 날씨 버튼 및 플라이아웃 — 위젯 및 WebView 불필요.
// @description:nl  Native Windows 11 taakbalk-weerknop met Fluent-paneel — zonder Widgets of WebView.
// @description:pl  Natywny przycisk pogody na pasku zadań Windows 11 z panelem Fluent — bez widżetów i WebView.
// @description:pt  Botão de clima nativo na barra de tarefas do Windows 11 com painel Fluent — sem Widgets nem WebView.
// @description:ru  Нативная кнопка погоды на панели задач Windows 11 с Fluent-панелью — без виджетов и WebView.
// @description:th  ปุ่มสภาพอากาศบน Taskbar Windows 11 แบบ Native Fluent แท้ พร้อมหน้าต่างรายงานอากาศ ไม่มี Widgets ไม่มี WebView
// @description:tr  Windows 11 görev çubuğu için yerel Fluent hava durumu düğmesi ve paneli — Widget ve WebView yok.
// @description:uk  Нативна кнопка погоди на панелі завдань Windows 11 з Fluent-панеллю — без віджетів та WebView.
// @description:vi  Nút thời tiết gốc trên thanh tác vụ Windows 11 với bảng Fluent — không Widgets, không WebView.
// @description:zh-CN 原生 Windows 11 任务栏天气按钮与 Fluent 风格天气浮窗 — 无需小组件，无需 WebView。
// @description:zh-TW 原生 Windows 11 工作列天氣按鈕與 Fluent 風格天氣浮窗 — 無需小工具，無需 WebView。
// @version         1.0.0
// @author          Donver Keve
// @github          https://github.com/TWISTTLE-1045
// @homepage        https://github.com/TWISTTLE-1045/only-weather
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lwinhttp -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Only Weather

Built to strip away Microsoft's bloated Widgets board, MSN news feed, and WebView2 clutter — replacing it with the clean, lightweight, 100% native Windows 11 taskbar weather it should have been from the start.

No Windows Widgets (`Widgets.exe`), no Edge/WebView2, no clickbait news — **only weather**.

## Preview
| Dark Mode | Light Mode |
| :---: | :---: |
| ![Only Weather Dark Mode](https://raw.githubusercontent.com/TWISTTLE-1045/only-weather/main/preview-dark.png) | ![Only Weather Light Mode](https://raw.githubusercontent.com/TWISTTLE-1045/only-weather/main/preview-light.png) |

## Features
- **Native Windows 11 Taskbar Button**: Injected directly into the XAML taskbar visual tree using native `ThemeResource` brushes, `ControlElevationBorderBrush` hover rim, `Segoe UI Variable` typography, automatic Light/Dark mode, and crisp pixel-aligned Fluent vector weather icons.
- **Native Fluent Weather Flyout**: Slides smoothly from the screen edge with exact Windows 11 `11px` spacing, `8px` corner radius, and automatically respects Windows' **Transparency effects** setting (Acrylic when ON, solid matte surface when OFF).
- **Zero WebView / Zero API Key**: Works even on debloated Windows without Edge or WebView2. Powered by [Open-Meteo](https://open-meteo.com/) via native WinHTTP.
- **Multi-language (Auto)**: Automatically follows your Windows display language across 18 languages (defaults to English), or choose manually in Settings.

## How it differs from existing weather mods
Unlike [Taskbar Weather](https://windhawk.net/mods/taskbar-weather) (a standalone tool mod with a custom-drawn label and hover card) and [Skyglass — Live Weather Taskbar](https://windhawk.net/mods/skyglass-live-weather) (an animated live-sky Direct2D renderer), **Only Weather** focuses strictly on being a **100% native Windows 11 WinUI XAML replacement** inside `explorer.exe`: it renders a stock-looking taskbar `Button` (`ControlElevationBorderBrush`) and native `Flyout` with Windows 11 `KeySpline` motion, respects Windows' `EnableTransparency` and `TaskbarAl` alignment automatically, and can hide the built-in Widgets button without running any WebView2 or animated sky effects.

## Privacy and network use
All network requests are HTTPS GET calls made via native WinHTTP on a background thread at mod startup, every `Refresh interval` (default 15 minutes, minimum 5 minutes), every minute while requests fail, on settings changes, and when clicking the flyout's Refresh button:
- **`api.open-meteo.com/v1/forecast`**: Receives coordinates rounded to 3 decimal places (~100 m) to fetch current, hourly, and 5-day weather JSON.
- **`geocoding-api.open-meteo.com/v1/search`**: Receives your manually entered city name and UI language code to resolve coordinates (cached until the city or language changes).
- **`api.bigdatacloud.net/data/reverse-geocode-client`**: Receives rounded coordinates (~100 m) and UI language code to display a localized city name when using Windows Location or manual coordinates (cached until the rounded coordinates or language change).
- **Windows Location Services**: When `Location source` is set to `Windows Location (Auto)`, the mod queries `Windows.Devices.Geolocation.Geolocator` each refresh cycle (Windows may show the location-in-use tray icon and list `explorer.exe` in Location privacy settings).
- **Stopping all network requests**: Set `Location source` to `Manual` with an empty `Manual location` field, or disable the mod.

## Acknowledgements
Inspired by **Taskbar Weather** by **DavidHiFi** and **Skyglass — Live Weather Taskbar** by **EvZem**. Special thanks to both creators for the great ideas and inspiration!
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- locationMode: windows
  $name: Location source
  $description: Use Windows Location Services automatically (requires "Let desktop apps access your location" in Windows Settings) or choose Manual to enter a location below.
  $options:
  - windows: Windows Location (Auto)
  - manual: Manual (enter location below)
- location: ""
  $name: Manual location (City or coordinates)
  $description: Used when Location source is set to "Manual" (or as a fallback if Windows Location is off). Enter a city name (e.g. New York, London, Tokyo) or "lat, lon" (e.g. 40.7128, -74.0060).
- unit: celsius
  $name: Temperature unit
  $options:
  - celsius: Celsius (°C)
  - fahrenheit: Fahrenheit (°F)
- position: auto
  $name: Taskbar position
  $description: Auto follows Windows 11 taskbar alignment (Left when centered, Right when taskbar is left-aligned). Choosing Left explicitly forces the left edge (may overlap Start if taskbar is left-aligned).
  $options:
  - auto: Auto (Follow Windows)
  - left: Left
  - right: Right (near System Tray)
- showConditionText: true
  $name: Show condition text
  $description: Show two-line native style (temperature + condition). Turn off for compact single-line temperature only.
- hideWidgetsButton: true
  $name: Hide native Widgets button
  $description: Automatically collapse the built-in Windows Widgets button so only Only Weather is shown.
- theme: auto
  $name: Flyout theme
  $description: Follow Windows Light/Dark mode automatically or force Dark/Light theme.
  $options:
  - auto: System default (Auto)
  - dark: Dark
  - light: Light
- language: auto
  $name: Language
  $description: Auto follows your Windows display language (defaults to English).
  $options:
  - auto: Auto (Windows display language / Default EN)
  - zh-CN: 简体中文 (Chinese Simplified)
  - zh-TW: 繁體中文 (Chinese Traditional)
  - nl: Nederlands (Dutch)
  - en: English
  - fr: Français (French)
  - de: Deutsch (German)
  - id: Bahasa Indonesia (Indonesian)
  - it: Italiano (Italian)
  - ja: 日本語 (Japanese)
  - ko: 한국어 (Korean)
  - pl: Polski (Polish)
  - pt: Português (Portuguese)
  - ru: Русский (Russian)
  - es: Español (Spanish)
  - th: ไทย (Thai)
  - tr: Türkçe (Turkish)
  - uk: Українська (Ukrainian)
  - vi: Tiếng Việt (Vietnamese)
- fontFamily: ""
  $name: Font family (optional)
  $description: Custom font name (e.g. Inter, Roboto). Leave empty to use the native Windows 11 font (Segoe UI Variable).
- fontSize: 12
  $name: Taskbar font size
  $description: Base font size in px on the taskbar (default 12; condition line scales automatically).
- refreshMinutes: 15
  $name: Refresh interval (minutes)
  $description: How often to automatically refresh weather data (minimum 5 minutes).
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#undef GetCurrentTime

#include <shellapi.h>
#include <winhttp.h>

#include <winrt/Windows.Devices.Geolocation.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdint>
#include <ctime>
#include <iomanip>
#include <memory>
#include <mutex>
#include <optional>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

using namespace winrt::Windows::Foundation;
using namespace winrt::Windows::UI::Core;
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Automation;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Controls::Primitives;
using namespace winrt::Windows::UI::Xaml::Markup;
using namespace winrt::Windows::UI::Xaml::Media;
using namespace winrt::Windows::UI::Xaml::Media::Animation;

// ============================================================================
// Settings & Data Models
// ============================================================================

enum class AppLang {
    En,
    Th,
    Ja,
    ZhCN,
    ZhTW,
    Ko,
    De,
    Fr,
    Es,
    Pt,
    It,
    Ru,
    Uk,
    Pl,
    Nl,
    Tr,
    Vi,
    Id
};

struct ModSettings {
    bool useWindowsLocation = true;
    std::wstring location;
    bool useFahrenheit = false;
    int positionMode = 0;  // 0 = auto (follow Windows TaskbarAl), 1 = left, 2 = right
    bool showConditionText = true;
    AppLang lang = AppLang::En;
    int refreshMinutes = 15;
    bool hideWidgetsButton = true;
    int themeMode = 0;  // 0 = auto (system), 1 = dark, 2 = light
    std::wstring fontFamily;
    int fontSize = 12;
};

struct HourlyForecastItem {
    std::wstring timeLabel;
    double temp = 0.0;
    int weatherCode = 0;
    int precipProb = 0;
    bool isDay = true;
};

struct DailyForecastItem {
    std::wstring dayLabel;
    int weatherCode = 0;
    double tempMax = 0.0;
    double tempMin = 0.0;
    int precipProbMax = 0;
};

struct WeatherData {
    bool valid = false;
    bool loading = true;
    bool needsLocationSetup = false;
    bool locationAccessDenied = false;
    bool usingWindowsLocation = false;
    std::wstring errorMsg;
    std::wstring cityName;
    std::wstring updatedTime;

    double currentTemp = 0.0;
    double feelsLike = 0.0;
    int humidity = 0;
    double windSpeed = 0.0;
    int windDirectionDeg = 0;
    int precipProb = 0;
    int weatherCode = 0;
    bool isDay = true;

    double todayMax = 0.0;
    double todayMin = 0.0;

    std::vector<HourlyForecastItem> hourly;
    std::vector<DailyForecastItem> daily;
};

struct TaskbarInstance {
    winrt::weak_ref<Grid> rootGrid;
    winrt::weak_ref<FrameworkElement> weatherHost;
    winrt::weak_ref<Button> weatherButton;
    winrt::weak_ref<Flyout> weatherFlyout;
    winrt::weak_ref<FrameworkElement> widgetsButton;
    Visibility widgetsOriginalVisibility = Visibility::Visible;
    bool hasWidgetsOriginalVisibility = false;
    bool widgetsHiddenByUs = false;
    std::shared_ptr<winrt::weak_ref<Storyboard>> activeCloseStoryboard;
    winrt::event_token buttonClickToken{};
    winrt::event_token flyoutOpeningToken{};
    winrt::event_token flyoutClosingToken{};
    winrt::event_token flyoutClosedToken{};
};

// ============================================================================
// Global State
// ============================================================================

std::mutex g_settingsMutex;
ModSettings g_settings;

std::mutex g_weatherMutex;
WeatherData g_weather;

std::mutex g_instancesMutex;
std::vector<TaskbarInstance> g_instances;

std::atomic<bool> g_uninitializing{false};
std::atomic<bool> g_taskbarViewHooked{false};
std::mutex g_fetchWakeMutex;
std::condition_variable g_fetchWakeCv;
bool g_forceRefreshRequested = false;

std::mutex g_httpMutex;
HINTERNET g_activeHttpSession = nullptr;
HINTERNET g_activeHttpRequest = nullptr;

[[clang::no_destroy]] std::optional<std::thread> g_workerThread;

// Geocode / Reverse-geocode cache (worker thread only)
struct GeoCache {
    std::wstring manualKey;
    double manualLat = 0.0;
    double manualLon = 0.0;
    std::wstring manualResolvedName;
    bool manualValid = false;

    std::wstring reverseKey;
    std::wstring reverseCityName;
    bool reverseValid = false;
};
GeoCache g_geoCache;

// ============================================================================
// String & Utility Helpers
// ============================================================================

std::wstring Utf8ToWide(const std::string& utf8) {
    if (utf8.empty()) {
        return {};
    }
    int len = MultiByteToWideChar(CP_UTF8, 0, utf8.data(), (int)utf8.size(),
                                  nullptr, 0);
    if (len <= 0) {
        return {};
    }
    std::wstring out(len, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.data(), (int)utf8.size(), out.data(),
                        len);
    return out;
}

std::string WideToUtf8(const std::wstring& wide) {
    if (wide.empty()) {
        return {};
    }
    int len = WideCharToMultiByte(CP_UTF8, 0, wide.data(), (int)wide.size(),
                                  nullptr, 0, nullptr, nullptr);
    if (len <= 0) {
        return {};
    }
    std::string out(len, '\0');
    WideCharToMultiByte(CP_UTF8, 0, wide.data(), (int)wide.size(), out.data(),
                        len, nullptr, nullptr);
    return out;
}

std::wstring UrlEncodeWide(const std::wstring& input) {
    std::string utf8 = WideToUtf8(input);
    std::wostringstream oss;
    for (unsigned char c : utf8) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' ||
            c == '~') {
            oss << (wchar_t)c;
        } else {
            oss << L'%' << std::uppercase << std::hex << std::setw(2)
                << std::setfill(L'0') << (int)c << std::dec;
        }
    }
    return oss.str();
}

std::wstring XmlEscape(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size() + 8);
    for (wchar_t c : s) {
        switch (c) {
            case L'&':
                out += L"&amp;";
                break;
            case L'<':
                out += L"&lt;";
                break;
            case L'>':
                out += L"&gt;";
                break;
            case L'"':
                out += L"&quot;";
                break;
            case L'\'':
                out += L"&apos;";
                break;
            default:
                out += c;
                break;
        }
    }
    return out;
}

std::wstring FormatTemp(double tempC, bool useFahrenheit, bool includeUnit) {
    double val = useFahrenheit ? (tempC * 9.0 / 5.0 + 32.0) : tempC;
    int rounded = (int)std::lround(val);
    std::wstring s = std::to_wstring(rounded) + L"\u00B0";
    if (includeUnit) {
        s += useFahrenheit ? L"F" : L"C";
    }
    return s;
}

std::wstring FormatWindDirection(int degrees) {
    static const wchar_t* kDirs[] = {L"N", L"NE", L"E", L"SE",
                                     L"S", L"SW", L"W", L"NW"};
    int idx = ((degrees % 360 + 360) % 360 + 22) / 45 % 8;
    return kDirs[idx];
}

std::wstring GetCurrentTimeString() {
    SYSTEMTIME st{};
    GetLocalTime(&st);
    wchar_t buf[16];
    swprintf_s(buf, L"%02d:%02d", st.wHour, st.wMinute);
    return buf;
}

struct UiStrings {
    const wchar_t* isoCode;
    const wchar_t* today;
    const wchar_t* tomorrow;
    const wchar_t* days[7];
    const wchar_t* feelsLike;
    const wchar_t* humidity;
    const wchar_t* wind;
    const wchar_t* rain;
    const wchar_t* hourly;
    const wchar_t* daily5;
    const wchar_t* updated;
    const wchar_t* loading;
    const wchar_t* setLocation;
    const wchar_t* offline;
    const wchar_t* currentLocation;
    const wchar_t* locationNotSet;
    const wchar_t* enableWinLocMsg;
    const wchar_t* enterCityMsg;
    const wchar_t* locBannerMsg;
    const wchar_t* openSettings;
    const wchar_t* fetchError;
    // Weather codes: clearDay, clearNight, mostlyClear, partlyCloudy, overcast,
    // foggy, drizzle, rain, heavyRain, snow, thunderstorm, fallback
    const wchar_t* wClearDay;
    const wchar_t* wClearNight;
    const wchar_t* wMostlyClear;
    const wchar_t* wPartlyCloudy;
    const wchar_t* wOvercast;
    const wchar_t* wFoggy;
    const wchar_t* wDrizzle;
    const wchar_t* wRain;
    const wchar_t* wHeavyRain;
    const wchar_t* wSnow;
    const wchar_t* wThunder;
    const wchar_t* wDefault;
};

const UiStrings& GetUiStrings(AppLang lang) {
    static const UiStrings kEn = {
        L"en", L"Today", L"Tomorrow",
        {L"Sun", L"Mon", L"Tue", L"Wed", L"Thu", L"Fri", L"Sat"},
        L"Feels like ", L"Humidity", L"Wind", L"Rain", L"Hourly",
        L"5-Day Forecast", L"Updated ", L"Loading...", L"Set location",
        L"Offline", L"Current location", L"Location not set",
        L"Enable Windows Location or set a city in Settings",
        L"Enter a city in Windhawk Settings",
        L"Enable \"Let desktop apps access your location\" for auto location",
        L"Open Settings", L"Unable to fetch weather",
        L"Clear sky", L"Clear night", L"Mostly clear", L"Partly cloudy",
        L"Overcast", L"Foggy", L"Drizzle", L"Rain", L"Heavy rain", L"Snow",
        L"Thunderstorm", L"Weather"};

    static const UiStrings kTh = {
        L"th", L"วันนี้", L"พรุ่งนี้",
        {L"อา.", L"จ.", L"อ.", L"พ.", L"พฤ.", L"ศ.", L"ส."},
        L"รู้สึกเหมือน ", L"ความชื้น", L"ลม", L"โอกาสฝน", L"รายชั่วโมง",
        L"พยากรณ์ 5 วัน", L"อัปเดต ", L"กำลังโหลด...", L"ตั้งตำแหน่ง",
        L"ออฟไลน์", L"ตำแหน่งปัจจุบัน", L"ยังไม่ได้ตั้งตำแหน่ง",
        L"เปิด Windows Location หรือตั้งชื่อเมืองใน Settings",
        L"กรุณาใส่ชื่อเมืองใน Windhawk Settings",
        L"เปิด \"Let desktop apps access your location\" เพื่อใช้ตำแหน่งอัตโนมัติ",
        L"เปิดตั้งค่า", L"ไม่สามารถโหลดข้อมูลอากาศได้",
        L"ท้องฟ้าแจ่มใส", L"ฟ้าโปร่ง", L"แจ่มใสเป็นส่วนใหญ่", L"เมฆบางส่วน",
        L"มีเมฆมาก", L"มีหมอก", L"ฝนปรอยๆ", L"ฝนตก", L"ฝนตกหนัก", L"หิมะตก",
        L"พายุฝนฟ้าคะนอง", L"อากาศปกติ"};

    static const UiStrings kJa = {
        L"ja", L"今日", L"明日",
        {L"日", L"月", L"火", L"水", L"木", L"金", L"土"},
        L"体感 ", L"湿度", L"風", L"降水確率", L"時間ごとの予報",
        L"5日間の予報", L"更新 ", L"読み込み中...", L"場所を設定",
        L"オフライン", L"現在地", L"場所が未設定",
        L"Windows の位置情報をオンにするか都市を設定してください",
        L"Windhawk の設定で都市名を入力してください",
        L"自動位置情報にはデスクトップアプリの位置情報アクセスをオンにしてください",
        L"設定を開く", L"天気を取得できませんでした",
        L"快晴", L"晴れ", L"おおむね晴れ", L"晴れ時々曇り",
        L"曇り", L"霧", L"霧雨", L"雨", L"大雨", L"雪",
        L"雷雨", L"天気"};

    static const UiStrings kZhCN = {
        L"zh", L"今天", L"明天",
        {L"周日", L"周一", L"周二", L"周三", L"周四", L"周五", L"周六"},
        L"体感 ", L"湿度", L"风速", L"降水概率", L"逐小时预报",
        L"5天预报", L"更新于 ", L"加载中...", L"设置位置",
        L"离线", L"当前位置", L"未设置位置",
        L"请开启 Windows 定位或在设置中输入城市",
        L"请在 Windhawk 设置中输入城市名",
        L"请开启“允许桌面应用访问你的位置”以启用自动定位",
        L"打开设置", L"无法获取天气数据",
        L"晴朗", L"晴夜", L"大部晴朗", L"局部多云",
        L"阴天", L"有雾", L"毛毛雨", L"降雨", L"大雨", L"降雪",
        L"雷暴", L"天气"};

    static const UiStrings kZhTW = {
        L"zh-Hant", L"今天", L"明天",
        {L"週日", L"週一", L"週二", L"週三", L"週四", L"週五", L"週六"},
        L"體感 ", L"濕度", L"風速", L"降雨機率", L"逐小時預報",
        L"5天預報", L"更新於 ", L"載入中...", L"設定位置",
        L"離線", L"目前位置", L"尚未設定位置",
        L"請開啟 Windows 定位或在設定中輸入城市",
        L"請在 Windhawk 設定中輸入城市名稱",
        L"請開啟「允許傳統型應用程式存取您的位置」以啟用自動定位",
        L"開啟設定", L"無法取得天氣資料",
        L"晴朗", L"晴夜", L"大致晴朗", L"局部多雲",
        L"陰天", L"有霧", L"毛毛雨", L"降雨", L"大雨", L"降雪",
        L"雷雨", L"天氣"};

    static const UiStrings kKo = {
        L"ko", L"오늘", L"내일",
        {L"일", L"월", L"화", L"수", L"목", L"금", L"토"},
        L"체감 ", L"습도", L"바람", L"강수확률", L"시간별 예보",
        L"5일 예보", L"업데이트 ", L"불러오는 중...", L"위치 설정",
        L"오프라인", L"현재 위치", L"위치 미설정",
        L"Windows 위치를 켜거나 설정에서 도시를 입력하세요",
        L"Windhawk 설정에서 도시를 입력하세요",
        L"자동 위치를 위해 데스크톱 앱 위치 액세스를 켜주세요",
        L"설정 열기", L"날씨를 가져올 수 없습니다",
        L"맑음", L"맑은 밤", L"대체로 맑음", L"구름 조금",
        L"흐림", L"안개", L"이슬비", L"비", L"폭우", L"눈",
        L"뇌우", L"날씨"};

    static const UiStrings kDe = {
        L"de", L"Heute", L"Morgen",
        {L"So", L"Mo", L"Di", L"Mi", L"Do", L"Fr", L"Sa"},
        L"Gefühlt ", L"Luftfeuchte", L"Wind", L"Regen", L"Stündlich",
        L"5-Tage-Vorhersage", L"Aktualisiert ", L"Laden...", L"Ort festlegen",
        L"Offline", L"Aktueller Ort", L"Kein Ort festgelegt",
        L"Windows-Standort aktivieren oder Stadt in den Einstellungen angeben",
        L"Stadt in den Windhawk-Einstellungen eingeben",
        L"\"Desktop-Apps Zugriff auf Standort erlauben\" für Auto-Standort aktivieren",
        L"Einstellungen", L"Wetter konnte nicht geladen werden",
        L"Klar", L"Klare Nacht", L"Meist klar", L"Teilweise bewölkt",
        L"Bedeckt", L"Neblig", L"Nieselregen", L"Regen", L"Starkregen",
        L"Schnee", L"Gewitter", L"Wetter"};

    static const UiStrings kFr = {
        L"fr", L"Aujourd'hui", L"Demain",
        {L"Dim", L"Lun", L"Mar", L"Mer", L"Jeu", L"Ven", L"Sam"},
        L"Ressenti ", L"Humidité", L"Vent", L"Pluie", L"Par heure",
        L"Prévisions 5 jours", L"Mis à jour ", L"Chargement...", L"Définir lieu",
        L"Hors ligne", L"Position actuelle", L"Lieu non défini",
        L"Activez la localisation Windows ou définissez une ville",
        L"Entrez une ville dans les paramètres Windhawk",
        L"Activez l'accès à la localisation pour les apps de bureau",
        L"Paramètres", L"Impossible de charger la météo",
        L"Ciel dégagé", L"Nuit claire", L"Plutôt dégagé", L"Partiellement nuageux",
        L"Couvert", L"Brouillard", L"Bruine", L"Pluie", L"Forte pluie",
        L"Neige", L"Orage", L"Météo"};

    static const UiStrings kEs = {
        L"es", L"Hoy", L"Mañana",
        {L"Dom", L"Lun", L"Mar", L"Mié", L"Jue", L"Vie", L"Sáb"},
        L"Sensación ", L"Humedad", L"Viento", L"Lluvia", L"Por horas",
        L"Pronóstico 5 días", L"Actualizado ", L"Cargando...", L"Fijar ubicación",
        L"Sin conexión", L"Ubicación actual", L"Sin ubicación",
        L"Activa la ubicación de Windows o define una ciudad en Ajustes",
        L"Introduce una ciudad en los ajustes de Windhawk",
        L"Activa el acceso a ubicación para aplicaciones de escritorio",
        L"Abrir ajustes", L"No se pudo obtener el clima",
        L"Despejado", L"Noche despejada", L"Mayormente claro",
        L"Parcialmente nublado", L"Nublado", L"Niebla", L"Llovizna",
        L"Lluvia", L"Lluvia fuerte", L"Nieve", L"Tormenta", L"Clima"};

    static const UiStrings kPt = {
        L"pt", L"Hoje", L"Amanhã",
        {L"Dom", L"Seg", L"Ter", L"Qua", L"Qui", L"Sex", L"Sáb"},
        L"Sensação ", L"Umidade", L"Vento", L"Chuva", L"Por hora",
        L"Previsão 5 dias", L"Atualizado ", L"Carregando...", L"Definir local",
        L"Offline", L"Local atual", L"Local não definido",
        L"Ative a localização do Windows ou defina uma cidade nas Configurações",
        L"Digite uma cidade nas configurações do Windhawk",
        L"Ative o acesso à localização para apps da área de trabalho",
        L"Configurações", L"Não foi possível obter o clima",
        L"Céu limpo", L"Noite limpa", L"Predom. limpo", L"Parcial. nublado",
        L"Nublado", L"Nevoeiro", L"Garoa", L"Chuva", L"Chuva forte",
        L"Neve", L"Tempestade", L"Clima"};

    static const UiStrings kIt = {
        L"it", L"Oggi", L"Domani",
        {L"Dom", L"Lun", L"Mar", L"Mer", L"Gio", L"Ven", L"Sab"},
        L"Percepita ", L"Umidità", L"Vento", L"Pioggia", L"Orario",
        L"Previsioni 5 giorni", L"Aggiornato ", L"Caricamento...", L"Imposta luogo",
        L"Offline", L"Posizione attuale", L"Luogo non impostato",
        L"Attiva la posizione di Windows o imposta una città nelle Impostazioni",
        L"Inserisci una città nelle impostazioni di Windhawk",
        L"Attiva l'accesso alla posizione per le app desktop",
        L"Impostazioni", L"Impossibile caricare il meteo",
        L"Sereno", L"Notte serena", L"Preval. sereno", L"Parz. nuvoloso",
        L"Nuvoloso", L"Nebbia", L"Pioviggine", L"Pioggia", L"Pioggia forte",
        L"Neve", L"Temporale", L"Meteo"};

    static const UiStrings kRu = {
        L"ru", L"Сегодня", L"Завтра",
        {L"Вс", L"Пн", L"Вт", L"Ср", L"Чт", L"Пт", L"Сб"},
        L"Ощущается ", L"Влажность", L"Ветер", L"Осадки", L"По часам",
        L"Прогноз на 5 дней", L"Обновлено ", L"Загрузка...", L"Указать место",
        L"Нет сети", L"Текущее место", L"Место не задано",
        L"Включите геолокацию Windows или укажите город в настройках",
        L"Введите город в настройках Windhawk",
        L"Разрешите классическим приложениям доступ к местоположению",
        L"Параметры", L"Не удалось загрузить погоду",
        L"Ясно", L"Ясная ночь", L"Малооблачно", L"Перем. облачность",
        L"Пасмурно", L"Туман", L"Морось", L"Дождь", L"Сильный дождь",
        L"Снег", L"Гроза", L"Погода"};

    static const UiStrings kUk = {
        L"uk", L"Сьогодні", L"Завтра",
        {L"Нд", L"Пн", L"Вт", L"Ср", L"Чт", L"Пт", L"Сб"},
        L"Відчувається ", L"Вологість", L"Вітер", L"Опади", L"Погодинно",
        L"Прогноз на 5 днів", L"Оновлено ", L"Завантаження...", L"Вказати місце",
        L"Офлайн", L"Поточне місце", L"Місце не задано",
        L"Увімкніть геолокацію Windows або вкажіть місто в налаштуваннях",
        L"Введіть місто в налаштуваннях Windhawk",
        L"Дозвольте класичним програмам доступ до розташування",
        L"Параметри", L"Не вдалося завантажити погоду",
        L"Ясно", L"Ясна ніч", L"Малохмарно", L"Мінлива хмарність",
        L"Хмарно", L"Туман", L"Мряка", L"Дощ", L"Сильний дощ",
        L"Сніг", L"Гроза", L"Погода"};

    static const UiStrings kPl = {
        L"pl", L"Dziś", L"Jutro",
        {L"Nd", L"Pn", L"Wt", L"Śr", L"Cz", L"Pt", L"So"},
        L"Odczuwalna ", L"Wilgotność", L"Wiatr", L"Opady", L"Godzinowo",
        L"Prognoza 5-dniowa", L"Zaktualizowano ", L"Ładowanie...", L"Ustaw miejsce",
        L"Offline", L"Bieżąca lokalizacja", L"Brak lokalizacji",
        L"Włącz lokalizację Windows lub podaj miasto w ustawieniach",
        L"Wpisz miasto w ustawieniach Windhawk",
        L"Zezwól aplikacjom klasycznym na dostęp do lokalizacji",
        L"Ustawienia", L"Nie udało się pobrać pogody",
        L"Bezchmurnie", L"Bezchmurna noc", L"Przeważnie jasno",
        L"Częściowo pochmurno", L"Pochmurno", L"Mgła", L"Mżawka",
        L"Deszcz", L"Ulewa", L"Śnieg", L"Burza", L"Pogoda"};

    static const UiStrings kNl = {
        L"nl", L"Vandaag", L"Morgen",
        {L"Zo", L"Ma", L"Di", L"Wo", L"Do", L"Vr", L"Za"},
        L"Gevoels ", L"Luchtvocht.", L"Wind", L"Regen", L"Per uur",
        L"5-daagse verwachting", L"Bijgewerkt ", L"Laden...", L"Locatie instellen",
        L"Offline", L"Huidige locatie", L"Geen locatie",
        L"Schakel Windows-locatie in of stel een stad in",
        L"Voer een stad in bij Windhawk-instellingen",
        L"Sta bureaublad-apps toegang tot uw locatie toe",
        L"Instellingen", L"Kan weer niet ophalen",
        L"Helder", L"Heldere nacht", L"Meestal helder", L"Deels bewolkt",
        L"Bewolkt", L"Mist", L"Motregen", L"Regen", L"Zware regen",
        L"Sneeuw", L"Onweer", L"Weer"};

    static const UiStrings kTr = {
        L"tr", L"Bugün", L"Yarın",
        {L"Paz", L"Pzt", L"Sal", L"Çar", L"Per", L"Cum", L"Cmt"},
        L"Hissedilen ", L"Nem", L"Rüzgar", L"Yağış", L"Saatlik",
        L"5 Günlük Tahmin", L"Güncellendi ", L"Yükleniyor...", L"Konum ayarla",
        L"Çevrimdışı", L"Mevcut konum", L"Konum ayarlı değil",
        L"Windows konumunu açın veya ayarlardan şehir girin",
        L"Windhawk ayarlarından bir şehir girin",
        L"Otomatik konum için masaüstü uygulamalarına konum izni verin",
        L"Ayarları Aç", L"Hava durumu alınamadı",
        L"Açık", L"Açık gece", L"Az bulutlu", L"Parçalı bulutlu",
        L"Kapalı", L"Sisli", L"Çiseleme", L"Yağmurlu", L"Sağanak",
        L"Karlı", L"Gök gürültülü", L"Hava"};

    static const UiStrings kVi = {
        L"vi", L"Hôm nay", L"Ngày mai",
        {L"CN", L"T2", L"T3", L"T4", L"T5", L"T6", L"T7"},
        L"Cảm giác ", L"Độ ẩm", L"Gió", L"Mưa", L"Theo giờ",
        L"Dự báo 5 ngày", L"Cập nhật ", L"Đang tải...", L"Đặt vị trí",
        L"Ngoại tuyến", L"Vị trí hiện tại", L"Chưa đặt vị trí",
        L"Bật Vị trí Windows hoặc nhập thành phố trong Cài đặt",
        L"Nhập tên thành phố trong cài đặt Windhawk",
        L"Bật quyền truy cập vị trí cho ứng dụng máy tính",
        L"Mở Cài đặt", L"Không thể tải thời tiết",
        L"Trời quang", L"Đêm quang", L"Ít mây", L"Có mây",
        L"Nhiều mây", L"Sương mù", L"Mưa phùn", L"Mưa", L"Mưa to",
        L"Tuyết", L"Giông bão", L"Thời tiết"};

    static const UiStrings kId = {
        L"id", L"Hari ini", L"Besok",
        {L"Min", L"Sen", L"Sel", L"Rab", L"Kam", L"Jum", L"Sab"},
        L"Terasa ", L"Kelembapan", L"Angin", L"Hujan", L"Per jam",
        L"Prakiraan 5 Hari", L"Diperbarui ", L"Memuat...", L"Atur lokasi",
        L"Offline", L"Lokasi saat ini", L"Lokasi belum diatur",
        L"Aktifkan Lokasi Windows atau atur kota di Pengaturan",
        L"Masukkan nama kota di pengaturan Windhawk",
        L"Izinkan aplikasi desktop mengakses lokasi Anda",
        L"Buka Pengaturan", L"Gagal memuat cuaca",
        L"Cerah", L"Malam cerah", L"Cerah berawan", L"Berawan sebagian",
        L"Mendung", L"Berkabut", L"Gerimis", L"Hujan", L"Hujan lebat",
        L"Salju", L"Badai petir", L"Cuaca"};

    switch (lang) {
        case AppLang::Th: return kTh;
        case AppLang::Ja: return kJa;
        case AppLang::ZhCN: return kZhCN;
        case AppLang::ZhTW: return kZhTW;
        case AppLang::Ko: return kKo;
        case AppLang::De: return kDe;
        case AppLang::Fr: return kFr;
        case AppLang::Es: return kEs;
        case AppLang::Pt: return kPt;
        case AppLang::It: return kIt;
        case AppLang::Ru: return kRu;
        case AppLang::Uk: return kUk;
        case AppLang::Pl: return kPl;
        case AppLang::Nl: return kNl;
        case AppLang::Tr: return kTr;
        case AppLang::Vi: return kVi;
        case AppLang::Id: return kId;
        default: return kEn;
    }
}

std::wstring GetDayNameFromIsoDate(const std::string& isoDate, int dayIndex,
                                   AppLang lang) {
    const auto& tr = GetUiStrings(lang);
    if (dayIndex == 0) {
        return tr.today;
    }
    if (dayIndex == 1) {
        return tr.tomorrow;
    }
    if (isoDate.size() < 10) {
        return Utf8ToWide(isoDate);
    }
    std::tm tmVal{};
    tmVal.tm_year = std::atoi(isoDate.substr(0, 4).c_str()) - 1900;
    tmVal.tm_mon = std::atoi(isoDate.substr(5, 2).c_str()) - 1;
    tmVal.tm_mday = std::atoi(isoDate.substr(8, 2).c_str());
    tmVal.tm_hour = 12;
    std::mktime(&tmVal);

    int wday = (tmVal.tm_wday >= 0 && tmVal.tm_wday <= 6) ? tmVal.tm_wday : 0;
    return tr.days[wday];
}

// ============================================================================
// WMO Weather Code -> Localized Text & Fluent Vector XAML Icon
// ============================================================================

std::wstring GetWeatherDescription(int code, bool isDay, AppLang lang) {
    const auto& tr = GetUiStrings(lang);
    switch (code) {
        case 0:
            return isDay ? tr.wClearDay : tr.wClearNight;
        case 1:
            return tr.wMostlyClear;
        case 2:
            return tr.wPartlyCloudy;
        case 3:
            return tr.wOvercast;
        case 45:
        case 48:
            return tr.wFoggy;
        case 51:
        case 53:
        case 55:
        case 56:
        case 57:
            return tr.wDrizzle;
        case 61:
        case 63:
        case 80:
        case 81:
            return tr.wRain;
        case 65:
        case 66:
        case 67:
        case 82:
            return tr.wHeavyRain;
        case 71:
        case 73:
        case 75:
        case 77:
        case 85:
        case 86:
            return tr.wSnow;
        case 95:
        case 96:
        case 99:
            return tr.wThunder;
        default:
            return tr.wDefault;
    }
}

// Returns native XAML Viewbox containing a pixel-aligned 24x24 Fluent-colored vector weather icon
// (1:1 pixel grid at 24px taskbar size for razor-sharp rendering with UseLayoutRounding).
std::wstring BuildWeatherIconXaml(int code, bool isDay, int sizePx) {
    std::wostringstream xaml;
    xaml << L"<Viewbox Width='" << sizePx << L"' Height='" << sizePx
         << L"' Stretch='Uniform' UseLayoutRounding='True'>"
         << L"<Canvas Width='24' Height='24' UseLayoutRounding='True'>";

    // Crisp 24x24 pixel-aligned Fluent vector pieces
    const wchar_t* kSunFull =
        L"<Ellipse Canvas.Left='3' Canvas.Top='3' Width='18' Height='18' "
        L"Stroke='#44FFF8DC' StrokeThickness='0.75'>"
        L"<Ellipse.Fill>"
        L"<LinearGradientBrush StartPoint='0.15,0.05' EndPoint='0.85,0.95'>"
        L"<GradientStop Color='#FFFFEC75' Offset='0.0'/>"
        L"<GradientStop Color='#FFFFB82E' Offset='0.55'/>"
        L"<GradientStop Color='#FFF7931A' Offset='1.0'/>"
        L"</LinearGradientBrush>"
        L"</Ellipse.Fill>"
        L"</Ellipse>";

    const wchar_t* kSunSmall =
        L"<Ellipse Canvas.Left='11' Canvas.Top='2' Width='11' Height='11' "
        L"Stroke='#44FFF8DC' StrokeThickness='0.6'>"
        L"<Ellipse.Fill>"
        L"<LinearGradientBrush StartPoint='0.15,0.05' EndPoint='0.85,0.95'>"
        L"<GradientStop Color='#FFFFEC75' Offset='0.0'/>"
        L"<GradientStop Color='#FFFFAE24' Offset='1.0'/>"
        L"</LinearGradientBrush>"
        L"</Ellipse.Fill>"
        L"</Ellipse>";

    const wchar_t* kMoonFull =
        L"<Path Data='M 15.5,4 A 8,8 0 1 0 20.5,17.2 A 6.5,6.5 0 1 1 15.5,4 Z' "
        L"Stroke='#33FFFFFF' StrokeThickness='0.6'>"
        L"<Path.Fill>"
        L"<LinearGradientBrush StartPoint='0,0' EndPoint='1,1'>"
        L"<GradientStop Color='#FFEBF2FF' Offset='0.0'/>"
        L"<GradientStop Color='#FF8FB4FA' Offset='1.0'/>"
        L"</LinearGradientBrush>"
        L"</Path.Fill>"
        L"</Path>"
        L"<Ellipse Canvas.Left='17' Canvas.Top='6' Width='2' Height='2' Fill='#FFDCE8FF'/>";

    const wchar_t* kMoonSmall =
        L"<Path Data='M 16.5,2.5 A 5.2,5.2 0 1 0 20.5,11 A 4.2,4.2 0 1 1 16.5,2.5 Z' "
        L"Stroke='#33FFFFFF' StrokeThickness='0.5'>"
        L"<Path.Fill>"
        L"<LinearGradientBrush StartPoint='0,0' EndPoint='1,1'>"
        L"<GradientStop Color='#FFEBF2FF' Offset='0.0'/>"
        L"<GradientStop Color='#FF8FB4FA' Offset='1.0'/>"
        L"</LinearGradientBrush>"
        L"</Path.Fill>"
        L"</Path>";

    const wchar_t* kCloudTiny =
        L"<Path Data='M 11,21 H 19.5 A 2.6,2.6 0 0 0 19.8,15.8 A 3.6,3.6 0 0 0 12.7,14.8 A 3,3 0 0 0 11,21 Z' "
        L"Stroke='#38FFFFFF' StrokeThickness='0.5'>"
        L"<Path.Fill>"
        L"<LinearGradientBrush StartPoint='0,0' EndPoint='0,1'>"
        L"<GradientStop Color='#FFFFFFFF' Offset='0.0'/>"
        L"<GradientStop Color='#FFD0E2F8' Offset='1.0'/>"
        L"</LinearGradientBrush>"
        L"</Path.Fill>"
        L"</Path>";

    const wchar_t* kCloudLight =
        L"<Path Data='M 6.5,19 H 18 A 3.8,3.8 0 0 0 18.4,11.45 A 5.4,5.4 0 0 0 7.9,9.9 A 4.3,4.3 0 0 0 6.5,19 Z' "
        L"Stroke='#38FFFFFF' StrokeThickness='0.6'>"
        L"<Path.Fill>"
        L"<LinearGradientBrush StartPoint='0,0' EndPoint='0,1'>"
        L"<GradientStop Color='#FFFFFFFF' Offset='0.0'/>"
        L"<GradientStop Color='#FFD0E2F8' Offset='1.0'/>"
        L"</LinearGradientBrush>"
        L"</Path.Fill>"
        L"</Path>";

    const wchar_t* kCloudDark =
        L"<Path Data='M 6.5,17 H 18 A 3.8,3.8 0 0 0 18.4,9.45 A 5.4,5.4 0 0 0 7.9,7.9 A 4.3,4.3 0 0 0 6.5,17 Z' "
        L"Stroke='#2EFFFFFF' StrokeThickness='0.6'>"
        L"<Path.Fill>"
        L"<LinearGradientBrush StartPoint='0,0' EndPoint='0,1'>"
        L"<GradientStop Color='#FFE4ECF7' Offset='0.0'/>"
        L"<GradientStop Color='#FF9BB2CF' Offset='1.0'/>"
        L"</LinearGradientBrush>"
        L"</Path.Fill>"
        L"</Path>";

    const wchar_t* kDrizzleDrops =
        L"<Path Data='M 9.5,18.8 L 8.8,21.2 M 14.5,18.8 L 13.8,21.2' "
        L"Stroke='#FF64D2FF' StrokeThickness='1.5' StrokeStartLineCap='Round' StrokeEndLineCap='Round'/>";

    const wchar_t* kRainDrops =
        L"<Path Data='M 8,18.5 L 6.8,22 M 12.2,18.5 L 11,22.5 M 16.4,18.5 L 15.2,22' "
        L"Stroke='#FF4FC3F7' StrokeThickness='1.8' StrokeStartLineCap='Round' StrokeEndLineCap='Round'/>";

    const wchar_t* kSnowFlakes =
        L"<Ellipse Canvas.Left='7' Canvas.Top='18.5' Width='2.5' Height='2.5' Fill='#FFE8F7FF'/>"
        L"<Ellipse Canvas.Left='11' Canvas.Top='20' Width='2.5' Height='2.5' Fill='#FFB3E5FC'/>"
        L"<Ellipse Canvas.Left='15' Canvas.Top='18.5' Width='2.5' Height='2.5' Fill='#FFE8F7FF'/>";

    const wchar_t* kLightning =
        L"<Path Data='M 13,14.5 L 9.8,19.2 H 12.4 L 11,23 L 16,17.8 H 13.3 Z' Fill='#FFFFD54F'/>";

    const wchar_t* kFogLines =
        L"<Path Data='M 4.5,19 H 19.5 M 6,22 H 18' Stroke='#FFB0BEC5' StrokeThickness='1.8' "
        L"StrokeStartLineCap='Round' StrokeEndLineCap='Round'/>";

    if (code == 0) {
        xaml << (isDay ? kSunFull : kMoonFull);
    } else if (code == 1) {
        xaml << (isDay ? kSunFull : kMoonFull) << kCloudTiny;
    } else if (code == 2) {
        xaml << (isDay ? kSunSmall : kMoonSmall) << kCloudLight;
    } else if (code == 3) {
        xaml << kCloudDark;
    } else if (code == 45 || code == 48) {
        xaml << kCloudDark << kFogLines;
    } else if (code >= 51 && code <= 57) {
        xaml << kCloudLight << kDrizzleDrops;
    } else if ((code >= 61 && code <= 67) || (code >= 80 && code <= 82)) {
        xaml << kCloudDark << kRainDrops;
    } else if ((code >= 71 && code <= 77) || (code >= 85 && code <= 86)) {
        xaml << kCloudDark << kSnowFlakes;
    } else if (code >= 95) {
        xaml << kCloudDark << kLightning << kRainDrops;
    } else {
        xaml << (isDay ? kSunSmall : kMoonSmall) << kCloudLight;
    }

    xaml << L"</Canvas></Viewbox>";
    return xaml.str();
}

// ============================================================================
// Lightweight Zero-Dependency JSON Extraction Helpers (for Open-Meteo)
// ============================================================================

namespace MiniJson {

size_t FindKeyValueStart(const std::string& json, const std::string& key,
                         size_t fromPos = 0) {
    std::string pattern = "\"" + key + "\"";
    size_t pos = json.find(pattern, fromPos);
    if (pos == std::string::npos) {
        return std::string::npos;
    }
    pos = json.find(':', pos + pattern.size());
    if (pos == std::string::npos) {
        return std::string::npos;
    }
    pos++;
    while (pos < json.size() &&
           (json[pos] == ' ' || json[pos] == '\t' || json[pos] == '\r' ||
            json[pos] == '\n')) {
        pos++;
    }
    return pos;
}

bool ExtractObjectSection(const std::string& json, const std::string& key,
                          std::string& outSection) {
    size_t pos = FindKeyValueStart(json, key);
    if (pos == std::string::npos || pos >= json.size() || json[pos] != '{') {
        return false;
    }
    int depth = 0;
    bool inStr = false;
    for (size_t i = pos; i < json.size(); ++i) {
        char c = json[i];
        if (c == '"' && (i == 0 || json[i - 1] != '\\')) {
            inStr = !inStr;
        } else if (!inStr) {
            if (c == '{') {
                depth++;
            } else if (c == '}') {
                depth--;
                if (depth == 0) {
                    outSection = json.substr(pos, i - pos + 1);
                    return true;
                }
            }
        }
    }
    return false;
}

bool ExtractDouble(const std::string& json, const std::string& key,
                   double& outVal, size_t fromPos = 0) {
    size_t pos = FindKeyValueStart(json, key, fromPos);
    if (pos == std::string::npos || pos >= json.size()) {
        return false;
    }
    char* endPtr = nullptr;
    double val = std::strtod(json.c_str() + pos, &endPtr);
    if (endPtr == json.c_str() + pos) {
        return false;
    }
    outVal = val;
    return true;
}

bool ExtractInt(const std::string& json, const std::string& key, int& outVal,
                size_t fromPos = 0) {
    double d = 0.0;
    if (!ExtractDouble(json, key, d, fromPos)) {
        return false;
    }
    outVal = (int)std::lround(d);
    return true;
}

bool ExtractString(const std::string& json, const std::string& key,
                   std::string& outVal, size_t fromPos = 0) {
    size_t pos = FindKeyValueStart(json, key, fromPos);
    if (pos == std::string::npos || pos >= json.size() || json[pos] != '"') {
        return false;
    }
    pos++;
    std::string res;
    for (size_t i = pos; i < json.size(); ++i) {
        char c = json[i];
        if (c == '\\' && i + 1 < json.size()) {
            char next = json[++i];
            res.push_back(next);
        } else if (c == '"') {
            outVal = res;
            return true;
        } else {
            res.push_back(c);
        }
    }
    return false;
}

bool ExtractArraySection(const std::string& json, const std::string& key,
                         std::string& outArray) {
    size_t pos = FindKeyValueStart(json, key);
    if (pos == std::string::npos || pos >= json.size() || json[pos] != '[') {
        return false;
    }
    int depth = 0;
    bool inStr = false;
    for (size_t i = pos; i < json.size(); ++i) {
        char c = json[i];
        if (c == '"' && (i == 0 || json[i - 1] != '\\')) {
            inStr = !inStr;
        } else if (!inStr) {
            if (c == '[') {
                depth++;
            } else if (c == ']') {
                depth--;
                if (depth == 0) {
                    outArray = json.substr(pos + 1, i - pos - 1);
                    return true;
                }
            }
        }
    }
    return false;
}

std::vector<double> ExtractDoubleArray(const std::string& json,
                                       const std::string& key) {
    std::vector<double> vals;
    std::string arr;
    if (!ExtractArraySection(json, key, arr)) {
        return vals;
    }
    const char* p = arr.c_str();
    while (*p) {
        while (*p && (*p == ' ' || *p == ',' || *p == '\t' || *p == '\r' ||
                      *p == '\n')) {
            p++;
        }
        if (!*p) {
            break;
        }
        char* endPtr = nullptr;
        double v = std::strtod(p, &endPtr);
        if (endPtr == p) {
            // Skip "null" or unexpected token
            while (*p && *p != ',') {
                p++;
            }
            vals.push_back(0.0);
        } else {
            vals.push_back(v);
            p = endPtr;
        }
    }
    return vals;
}

std::vector<std::string> ExtractStringArray(const std::string& json,
                                            const std::string& key) {
    std::vector<std::string> vals;
    std::string arr;
    if (!ExtractArraySection(json, key, arr)) {
        return vals;
    }
    size_t i = 0;
    while (i < arr.size()) {
        size_t q1 = arr.find('"', i);
        if (q1 == std::string::npos) {
            break;
        }
        size_t q2 = arr.find('"', q1 + 1);
        if (q2 == std::string::npos) {
            break;
        }
        vals.push_back(arr.substr(q1 + 1, q2 - q1 - 1));
        i = q2 + 1;
    }
    return vals;
}

}  // namespace MiniJson

// ============================================================================
// Native WinHTTP GET Helper (No WebView / No External Dependencies)
// ============================================================================

void AbortActiveHttpRequests() {
    HINTERNET hReqToClose = nullptr;
    HINTERNET hSessToClose = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_httpMutex);
        hReqToClose = g_activeHttpRequest;
        g_activeHttpRequest = nullptr;
        hSessToClose = g_activeHttpSession;
        g_activeHttpSession = nullptr;
    }
    if (hReqToClose) {
        WinHttpCloseHandle(hReqToClose);
    }
    if (hSessToClose) {
        WinHttpCloseHandle(hSessToClose);
    }
}

bool HttpGetUtf8(const std::wstring& host, const std::wstring& path,
                 std::string& outResponse) {
    outResponse.clear();
    if (g_uninitializing.load()) {
        return false;
    }
    HINTERNET hSession =
        WinHttpOpen(L"OnlyWeather-Windhawk/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                    WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) {
        return false;
    }

    {
        std::lock_guard<std::mutex> lock(g_httpMutex);
        if (g_uninitializing.load()) {
            WinHttpCloseHandle(hSession);
            return false;
        }
        g_activeHttpSession = hSession;
    }

    WinHttpSetTimeouts(hSession, 8000, 8000, 8000, 10000);

    HINTERNET hConnect =
        WinHttpConnect(hSession, host.c_str(), INTERNET_DEFAULT_HTTPS_PORT, 0);
    HINTERNET hRequest = nullptr;
    bool ok = false;
    if (hConnect) {
        hRequest = WinHttpOpenRequest(
            hConnect, L"GET", path.c_str(), nullptr, WINHTTP_NO_REFERER,
            WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
        if (hRequest) {
            std::lock_guard<std::mutex> lock(g_httpMutex);
            if (g_uninitializing.load()) {
                WinHttpCloseHandle(hRequest);
                hRequest = nullptr;
            } else {
                g_activeHttpRequest = hRequest;
            }
        }
        if (hRequest &&
            WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                               WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
            WinHttpReceiveResponse(hRequest, nullptr)) {
            DWORD statusCode = 0;
            DWORD statusSize = sizeof(statusCode);
            WinHttpQueryHeaders(
                hRequest, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                WINHTTP_HEADER_NAME_BY_INDEX, &statusCode, &statusSize,
                WINHTTP_NO_HEADER_INDEX);

            if (statusCode >= 200 && statusCode < 300) {
                DWORD avail = 0;
                while (!g_uninitializing.load() &&
                       WinHttpQueryDataAvailable(hRequest, &avail) &&
                       avail > 0) {
                    std::string chunk(avail, '\0');
                    DWORD read = 0;
                    if (WinHttpReadData(hRequest, chunk.data(), avail, &read) &&
                        read > 0) {
                        outResponse.append(chunk.data(), read);
                    } else {
                        break;
                    }
                }
                ok = !outResponse.empty() && !g_uninitializing.load();
            }
        }
    }

    HINTERNET hReqToClose = nullptr;
    HINTERNET hSessionToClose = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_httpMutex);
        if (hRequest && g_activeHttpRequest == hRequest) {
            g_activeHttpRequest = nullptr;
            hReqToClose = hRequest;
        }
        if (g_activeHttpSession == hSession) {
            g_activeHttpSession = nullptr;
            hSessionToClose = hSession;
        }
    }
    if (hReqToClose) {
        WinHttpCloseHandle(hReqToClose);
    }
    if (hConnect) {
        WinHttpCloseHandle(hConnect);
    }
    if (hSessionToClose) {
        WinHttpCloseHandle(hSessionToClose);
    }
    return ok;
}

// ============================================================================
// Windows Location Services & Open-Meteo Weather Fetcher
// ============================================================================

bool TryGetWindowsLocation(double& outLat, double& outLon,
                           bool& outAccessDenied) {
    outAccessDenied = false;
    try {
        winrt::Windows::Devices::Geolocation::Geolocator locator;
        locator.DesiredAccuracyInMeters(1000);
        auto op = locator.GetGeopositionAsync(std::chrono::minutes(10),
                                              std::chrono::seconds(8));
        auto pos = op.get();
        if (pos && pos.Coordinate() && pos.Coordinate().Point()) {
            auto pt = pos.Coordinate().Point().Position();
            outLat = pt.Latitude;
            outLon = pt.Longitude;
            return true;
        }
    } catch (winrt::hresult_access_denied const&) {
        outAccessDenied = true;
        Wh_Log(L"Windows Location access denied (enable 'Let desktop apps access your location')");
    } catch (winrt::hresult_error const& e) {
        if (e.code() == E_ACCESSDENIED ||
            e.code().value == (int32_t)0x80070005) {
            outAccessDenied = true;
        }
        Wh_Log(L"Windows Location error: %08X %s", e.code().value,
               e.message().c_str());
    } catch (...) {
    }
    return false;
}

std::wstring ReverseGeocodeCityName(double lat, double lon, AppLang lang) {
    const auto& tr = GetUiStrings(lang);
    double rLat = std::round(lat * 1000.0) / 1000.0;
    double rLon = std::round(lon * 1000.0) / 1000.0;
    std::wostringstream keyOss;
    keyOss << std::fixed << std::setprecision(3) << rLat << L"," << rLon << L"|"
           << tr.isoCode;
    std::wstring cacheKey = keyOss.str();
    if (g_geoCache.reverseValid && g_geoCache.reverseKey == cacheKey) {
        return g_geoCache.reverseCityName;
    }

    std::wostringstream path;
    path << L"/data/reverse-geocode-client?latitude=" << std::fixed
         << std::setprecision(3) << rLat << L"&longitude=" << rLon
         << L"&localityLanguage=" << tr.isoCode;

    std::string json;
    if (HttpGetUtf8(L"api.bigdatacloud.net", path.str(), json)) {
        std::string city;
        std::wstring result;
        if (MiniJson::ExtractString(json, "city", city) && !city.empty()) {
            result = Utf8ToWide(city);
        } else if (MiniJson::ExtractString(json, "locality", city) &&
                   !city.empty()) {
            result = Utf8ToWide(city);
        } else if (MiniJson::ExtractString(json, "principalSubdivision",
                                           city) &&
                   !city.empty()) {
            result = Utf8ToWide(city);
        }
        if (!result.empty()) {
            g_geoCache.reverseKey = cacheKey;
            g_geoCache.reverseCityName = result;
            g_geoCache.reverseValid = true;
            return result;
        }
    }
    return tr.currentLocation;
}

bool TryParseLatLonString(const std::wstring& input, double& outLat,
                          double& outLon) {
    size_t comma = input.find(L',');
    if (comma == std::wstring::npos) {
        return false;
    }
    const wchar_t* s1 = input.c_str();
    wchar_t* end1 = nullptr;
    double lat = std::wcstod(s1, &end1);
    if (end1 == s1) {
        return false;
    }
    const wchar_t* s2 = input.c_str() + comma + 1;
    wchar_t* end2 = nullptr;
    double lon = std::wcstod(s2, &end2);
    if (end2 == s2) {
        return false;
    }
    if (lat < -90.0 || lat > 90.0 || lon < -180.0 || lon > 180.0) {
        return false;
    }
    outLat = lat;
    outLon = lon;
    return true;
}

WeatherData FetchWeatherFromOpenMeteo(const ModSettings& cfg) {
    WeatherData data;
    data.loading = false;

    double lat = 0.0;
    double lon = 0.0;
    bool hasCoords = false;
    std::wstring resolvedCity = cfg.location;

    if (cfg.useWindowsLocation) {
        double winLat = 0.0, winLon = 0.0;
        bool denied = false;
        if (TryGetWindowsLocation(winLat, winLon, denied)) {
            lat = winLat;
            lon = winLon;
            resolvedCity = ReverseGeocodeCityName(lat, lon, cfg.lang);
            hasCoords = true;
            data.usingWindowsLocation = true;
        } else {
            data.locationAccessDenied = denied;
        }
    }

    const auto& tr = GetUiStrings(cfg.lang);
    if (!hasCoords && !resolvedCity.empty()) {
        if (TryParseLatLonString(resolvedCity, lat, lon)) {
            hasCoords = true;
            resolvedCity = ReverseGeocodeCityName(lat, lon, cfg.lang);
        } else {
            std::wstring manualKey = resolvedCity + L"|" + tr.isoCode;
            if (g_geoCache.manualValid && g_geoCache.manualKey == manualKey) {
                lat = g_geoCache.manualLat;
                lon = g_geoCache.manualLon;
                resolvedCity = g_geoCache.manualResolvedName;
                hasCoords = true;
            } else {
                const wchar_t* openMeteoLang =
                    (cfg.lang == AppLang::ZhTW) ? L"zh" : tr.isoCode;
                std::wstring geoPath = L"/v1/search?name=" +
                                       UrlEncodeWide(resolvedCity) +
                                       L"&count=1&language=" + openMeteoLang +
                                       L"&format=json";
                std::string geoJson;
                if (HttpGetUtf8(L"geocoding-api.open-meteo.com", geoPath,
                                geoJson)) {
                    double gLat = 0.0, gLon = 0.0;
                    std::string gName;
                    if (MiniJson::ExtractDouble(geoJson, "latitude", gLat) &&
                        MiniJson::ExtractDouble(geoJson, "longitude", gLon)) {
                        lat = gLat;
                        lon = gLon;
                        hasCoords = true;
                        if (MiniJson::ExtractString(geoJson, "name", gName) &&
                            !gName.empty()) {
                            resolvedCity = Utf8ToWide(gName);
                        }
                        g_geoCache.manualKey = manualKey;
                        g_geoCache.manualLat = lat;
                        g_geoCache.manualLon = lon;
                        g_geoCache.manualResolvedName = resolvedCity;
                        g_geoCache.manualValid = true;
                    }
                }
            }
        }
    }

    if (!hasCoords) {
        data.valid = false;
        data.needsLocationSetup = true;
        data.cityName = tr.locationNotSet;
        data.errorMsg =
            cfg.useWindowsLocation ? tr.enableWinLocMsg : tr.enterCityMsg;
        return data;
    }

    // Round coordinates to 3 decimals (~100m) for privacy before sending to API
    double roundedLat = std::round(lat * 1000.0) / 1000.0;
    double roundedLon = std::round(lon * 1000.0) / 1000.0;

    std::wostringstream path;
    path << L"/v1/forecast?latitude=" << std::fixed << std::setprecision(3)
         << roundedLat << L"&longitude=" << roundedLon
         << L"&current=temperature_2m,relative_humidity_2m,apparent_temperature,"
            L"is_day,weather_code,wind_speed_10m,wind_direction_10m,precipitation_probability"
         << L"&hourly=temperature_2m,weather_code,precipitation_probability,is_day"
         << L"&forecast_hours=8"
         << L"&daily=weather_code,temperature_2m_max,temperature_2m_min,"
            L"precipitation_probability_max"
         << L"&forecast_days=5&timezone=auto";

    std::string json;
    if (!HttpGetUtf8(L"api.open-meteo.com", path.str(), json)) {
        data.valid = false;
        data.errorMsg = tr.fetchError;
        data.cityName = resolvedCity;
        return data;
    }

    std::string currentSec;
    if (!MiniJson::ExtractObjectSection(json, "current", currentSec)) {
        data.valid = false;
        data.errorMsg = tr.fetchError;
        data.cityName = resolvedCity;
        return data;
    }

    int isDayInt = 1;
    MiniJson::ExtractDouble(currentSec, "temperature_2m", data.currentTemp);
    MiniJson::ExtractDouble(currentSec, "apparent_temperature", data.feelsLike);
    MiniJson::ExtractInt(currentSec, "relative_humidity_2m", data.humidity);
    MiniJson::ExtractDouble(currentSec, "wind_speed_10m", data.windSpeed);
    MiniJson::ExtractInt(currentSec, "wind_direction_10m",
                         data.windDirectionDeg);
    MiniJson::ExtractInt(currentSec, "precipitation_probability",
                         data.precipProb);
    MiniJson::ExtractInt(currentSec, "weather_code", data.weatherCode);
    MiniJson::ExtractInt(currentSec, "is_day", isDayInt);
    data.isDay = (isDayInt != 0);

    // Hourly section
    std::string hourlySec;
    if (MiniJson::ExtractObjectSection(json, "hourly", hourlySec)) {
        auto times = MiniJson::ExtractStringArray(hourlySec, "time");
        auto temps = MiniJson::ExtractDoubleArray(hourlySec, "temperature_2m");
        auto codes = MiniJson::ExtractDoubleArray(hourlySec, "weather_code");
        auto probs = MiniJson::ExtractDoubleArray(hourlySec,
                                                  "precipitation_probability");
        auto days = MiniJson::ExtractDoubleArray(hourlySec, "is_day");

        size_t count = std::min<size_t>({times.size(), temps.size(),
                                         codes.size(), (size_t)6});
        for (size_t i = 0; i < count; ++i) {
            HourlyForecastItem item;
            const std::string& t = times[i];
            if (t.size() >= 16) {
                item.timeLabel = Utf8ToWide(t.substr(11, 5));
            } else {
                item.timeLabel = Utf8ToWide(t);
            }
            item.temp = temps[i];
            item.weatherCode = (int)std::lround(codes[i]);
            item.precipProb =
                (i < probs.size()) ? (int)std::lround(probs[i]) : 0;
            item.isDay = (i < days.size()) ? (days[i] > 0.5) : data.isDay;
            data.hourly.push_back(item);
        }
    }

    // Daily section
    std::string dailySec;
    if (MiniJson::ExtractObjectSection(json, "daily", dailySec)) {
        auto dates = MiniJson::ExtractStringArray(dailySec, "time");
        auto codes = MiniJson::ExtractDoubleArray(dailySec, "weather_code");
        auto maxes =
            MiniJson::ExtractDoubleArray(dailySec, "temperature_2m_max");
        auto mins =
            MiniJson::ExtractDoubleArray(dailySec, "temperature_2m_min");
        auto probs = MiniJson::ExtractDoubleArray(
            dailySec, "precipitation_probability_max");

        size_t count = std::min<size_t>({dates.size(), codes.size(),
                                         maxes.size(), mins.size(), (size_t)5});
        for (size_t i = 0; i < count; ++i) {
            DailyForecastItem item;
            item.dayLabel =
                GetDayNameFromIsoDate(dates[i], (int)i, cfg.lang);
            item.weatherCode = (int)std::lround(codes[i]);
            item.tempMax = maxes[i];
            item.tempMin = mins[i];
            item.precipProbMax =
                (i < probs.size()) ? (int)std::lround(probs[i]) : 0;
            data.daily.push_back(item);
        }
        if (!data.daily.empty()) {
            data.todayMax = data.daily[0].tempMax;
            data.todayMin = data.daily[0].tempMin;
        }
    }

    data.cityName = resolvedCity;
    data.updatedTime = GetCurrentTimeString();
    data.valid = true;
    return data;
}

// ============================================================================
// XAML Visual Tree Helpers & Native Fluent UI Builders
// ============================================================================

FrameworkElement FindChildByName(FrameworkElement parent, PCWSTR name) {
    if (!parent) {
        return nullptr;
    }
    int count = VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        auto child = VisualTreeHelper::GetChild(parent, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            continue;
        }
        if (child.Name() == name) {
            return child;
        }
    }
    return nullptr;
}

FrameworkElement FindDescendantByName(FrameworkElement parent, PCWSTR name,
                                      int maxDepth = 4) {
    if (!parent || maxDepth <= 0) {
        return nullptr;
    }
    int count = VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        auto child = VisualTreeHelper::GetChild(parent, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            continue;
        }
        if (child.Name() == name) {
            return child;
        }
        auto nested = FindDescendantByName(child, name, maxDepth - 1);
        if (nested) {
            return nested;
        }
    }
    return nullptr;
}

FrameworkElement FindWidgetsButton(FrameworkElement parent, int maxDepth = 5) {
    if (!parent || maxDepth <= 0) {
        return nullptr;
    }
    int count = VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        auto child = VisualTreeHelper::GetChild(parent, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            continue;
        }
        try {
            if (AutomationProperties::GetAutomationId(child) ==
                    L"WidgetsButton" ||
                child.Name() == L"WidgetsButton") {
                return child;
            }
        } catch (...) {
        }
        auto nested = FindWidgetsButton(child, maxDepth - 1);
        if (nested) {
            return nested;
        }
    }
    return nullptr;
}

void RequestImmediateRefresh() {
    {
        std::lock_guard<std::mutex> lock(g_fetchWakeMutex);
        g_forceRefreshRequested = true;
    }
    g_fetchWakeCv.notify_all();
}

bool IsWindowsTaskbarLeftAligned() {
    DWORD val = 1;  // Windows 11 default is 1 (Center)
    DWORD size = sizeof(val);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
            L"TaskbarAl", RRF_RT_REG_DWORD, nullptr, &val,
            &size) == ERROR_SUCCESS) {
        return val == 0;
    }
    return false;
}

bool ShouldPlaceOnRight(const ModSettings& cfg) {
    if (cfg.positionMode == 1) {
        return false;  // Explicit Left override
    }
    if (cfg.positionMode == 2) {
        return true;  // Explicit Right override
    }
    // Auto: follow Windows 11 taskbar alignment (Right when left-aligned, Left when centered)
    return IsWindowsTaskbarLeftAligned();
}

bool IsWindowsTransparencyEnabled() {
    DWORD val = 1;
    DWORD size = sizeof(val);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"EnableTransparency", RRF_RT_REG_DWORD, nullptr, &val,
            &size) == ERROR_SUCCESS) {
        return val != 0;
    }
    return true;
}

std::wstring GetUiFontFamily(const ModSettings& cfg, bool display = false) {
    const std::wstring nativeFont =
        display ? L"Segoe UI Variable Display, Segoe UI"
                : L"Segoe UI Variable Text, Segoe UI";
    if (cfg.fontFamily.empty()) {
        return nativeFont;
    }
    return cfg.fontFamily + L", " + nativeFont;
}

// Builds the content inside the native Taskbar Button (icon + temp + optional condition)
UIElement BuildTaskbarButtonContent(const WeatherData& w,
                                    const ModSettings& cfg) {
    std::wstring fontText = GetUiFontFamily(cfg, false);
    int tempSize = std::clamp(cfg.fontSize, 8, 22);
    int condSize = std::max(8, tempSize - 1);

    const auto& tr = GetUiStrings(cfg.lang);
    std::wstring tempText =
        w.valid ? FormatTemp(w.currentTemp, cfg.useFahrenheit, true)
                : L"--\u00B0";
    std::wstring condText =
        w.valid ? GetWeatherDescription(w.weatherCode, w.isDay, cfg.lang)
                : (w.loading ? tr.loading
                             : (w.needsLocationSetup ? tr.setLocation
                                                     : tr.offline));

    std::wostringstream xaml;
    xaml << L"<StackPanel xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' "
         << L"Orientation='Horizontal' Spacing='10' VerticalAlignment='Center' IsHitTestVisible='False'>";
    xaml << BuildWeatherIconXaml(w.valid ? w.weatherCode : 2, w.isDay, 24);

    if (cfg.showConditionText) {
        xaml << L"<StackPanel Orientation='Vertical' VerticalAlignment='Center' Spacing='1'>"
             << L"<TextBlock Text='" << XmlEscape(tempText)
             << L"' FontFamily='" << XmlEscape(fontText)
             << L"' FontSize='" << tempSize << L"' FontWeight='SemiBold' HorizontalAlignment='Left' "
             << L"Foreground='{ThemeResource TextFillColorPrimaryBrush}'/>"
             << L"<TextBlock Text='" << XmlEscape(condText)
             << L"' FontFamily='" << XmlEscape(fontText)
             << L"' FontSize='" << condSize << L"' HorizontalAlignment='Left' "
             << L"Foreground='{ThemeResource TextFillColorSecondaryBrush}' "
             << L"MaxWidth='96' TextTrimming='CharacterEllipsis'/>"
             << L"</StackPanel>";
    } else {
        xaml << L"<TextBlock Text='" << XmlEscape(tempText)
             << L"' FontFamily='" << XmlEscape(fontText)
             << L"' FontSize='" << (tempSize + 1) << L"' FontWeight='SemiBold' "
             << L"VerticalAlignment='Center' Foreground='{ThemeResource TextFillColorPrimaryBrush}'/>";
    }

    xaml << L"</StackPanel>";
    return XamlReader::Load(xaml.str()).as<UIElement>();
}

// Builds the Fluent Design weather report content inside the native WinUI Flyout
FrameworkElement BuildFluentFlyoutContent(const WeatherData& w,
                                          const ModSettings& cfg) {
    const auto& tr = GetUiStrings(cfg.lang);
    const std::wstring fontText = XmlEscape(GetUiFontFamily(cfg, false));
    const std::wstring fontDisplay = XmlEscape(GetUiFontFamily(cfg, true));
    std::wstring lblFeels = tr.feelsLike;
    std::wstring lblHumidity = tr.humidity;
    std::wstring lblWind = tr.wind;
    std::wstring lblRain = tr.rain;
    std::wstring lblHourly = tr.hourly;
    std::wstring lblDaily = tr.daily5;

    std::wstring city = w.cityName.empty() ? cfg.location : w.cityName;
    std::wstring tempBig =
        w.valid ? FormatTemp(w.currentTemp, cfg.useFahrenheit, false)
                : L"--\u00B0";
    std::wstring cond =
        w.valid ? GetWeatherDescription(w.weatherCode, w.isDay, cfg.lang)
                : (w.errorMsg.empty() ? tr.loading : w.errorMsg);

    std::wstring subLine;
    if (w.valid) {
        subLine = lblFeels + FormatTemp(w.feelsLike, cfg.useFahrenheit, false) +
                  L"  \u2022  H: " +
                  FormatTemp(w.todayMax, cfg.useFahrenheit, false) + L"  L: " +
                  FormatTemp(w.todayMin, cfg.useFahrenheit, false);
    }

    double windVal =
        cfg.useFahrenheit ? (w.windSpeed * 0.621371) : w.windSpeed;
    int windRounded = (int)std::lround(windVal);
    std::wstring windStr = std::to_wstring(windRounded) +
                           (cfg.useFahrenheit ? L" mph " : L" km/h ") +
                           FormatWindDirection(w.windDirectionDeg);
    std::wstring humStr = std::to_wstring(w.humidity) + L"%";
    std::wstring rainStr = std::to_wstring(w.precipProb) + L"%";

    // Respect Windows' "Transparency effects" setting (EnableTransparency)
    const bool transparencyOn = IsWindowsTransparencyEnabled();
    const wchar_t* panelBgBrush =
        transparencyOn
            ? L"{ThemeResource AcrylicBackgroundFillColorDefaultBrush}"
            : L"{ThemeResource SolidBackgroundFillColorBaseBrush}";

    // Exact Windows 11 system panel geometry: CornerRadius="8" (OverlayCornerRadius),
    // visible 1px SurfaceStrokeColorDefaultBrush rim.
    // Side margin = 11px; Bottom margin = 7px (+ WinUI's built-in 4px Flyout gap = exact 11px above taskbar).
    const bool onRight = ShouldPlaceOnRight(cfg);
    const wchar_t* cardMargin = onRight ? L"0,0,11,7" : L"11,0,0,7";
    std::wostringstream xaml;
    xaml << L"<Border xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' "
         << L"xmlns:x='http://schemas.microsoft.com/winfx/2006/xaml' "
         << L"x:Name='OnlyWeatherCard' Width='368' Padding='16' Margin='" << cardMargin
         << L"' CornerRadius='8' "
         << L"Background='" << panelBgBrush << L"' "
         << L"BorderBrush='{ThemeResource SurfaceStrokeColorDefaultBrush}' BorderThickness='1'>"
         << L"<Border.Resources>"
         << L"<Style TargetType='TextBlock'>"
         << L"<Setter Property='FontFamily' Value='" << fontText << L"'/>"
         << L"</Style>"
         << L"</Border.Resources>"
         << L"<Border.RenderTransform>"
         << L"<TranslateTransform x:Name='OnlyWeatherSlideTransform'/>"
         << L"</Border.RenderTransform>"
         << L"<StackPanel Spacing='12'>";

    // Header: Location + Updated time + Native Refresh button
    xaml << L"<Grid>"
         << L"<Grid.ColumnDefinitions>"
         << L"<ColumnDefinition Width='*'/>"
         << L"<ColumnDefinition Width='Auto'/>"
         << L"</Grid.ColumnDefinitions>"
         << L"<StackPanel Grid.Column='0' Orientation='Vertical' Spacing='1'>"
         << L"<StackPanel Orientation='Horizontal' Spacing='6' VerticalAlignment='Center'>"
         << L"<FontIcon Glyph='&#xE707;' FontFamily='Segoe Fluent Icons, Segoe MDL2 Assets' FontSize='12' "
         << L"Foreground='{ThemeResource TextFillColorSecondaryBrush}'/>"
         << L"<TextBlock Text='" << XmlEscape(city)
         << L"' FontFamily='" << fontText
         << L"' FontSize='14' FontWeight='SemiBold' "
         << L"Foreground='{ThemeResource TextFillColorPrimaryBrush}'/>"
         << L"</StackPanel>";
    if (!w.updatedTime.empty()) {
        xaml << L"<TextBlock Text='"
             << XmlEscape(std::wstring(tr.updated) + w.updatedTime)
             << L"' FontFamily='" << fontText << L"' FontSize='11' "
             << L"Foreground='{ThemeResource TextFillColorTertiaryBrush}' Margin='18,0,0,0'/>";
    }
    xaml << L"</StackPanel>"
         << L"<Button x:Name='OnlyWeatherRefreshBtn' Grid.Column='1' "
         << L"Width='32' Height='32' Padding='0' CornerRadius='6' "
         << L"Background='Transparent' BorderThickness='0' VerticalAlignment='Center'>"
         << L"<FontIcon Glyph='&#xE72C;' FontFamily='Segoe Fluent Icons, Segoe MDL2 Assets' FontSize='13' "
         << L"Foreground='{ThemeResource TextFillColorPrimaryBrush}'/>"
         << L"</Button>"
         << L"</Grid>";

    // Helpful Fluent banner if Windows Location mode is on but permission is off
    if (cfg.useWindowsLocation && w.locationAccessDenied) {
        std::wstring noticeText = tr.locBannerMsg;
        std::wstring btnLabel = tr.openSettings;
        xaml << L"<Border CornerRadius='8' Padding='10,8' "
             << L"Background='{ThemeResource CardBackgroundFillColorDefaultBrush}' "
             << L"BorderBrush='{ThemeResource ControlElevationBorderBrush}' BorderThickness='1'>"
             << L"<Grid ColumnSpacing='8'>"
             << L"<Grid.ColumnDefinitions>"
             << L"<ColumnDefinition Width='*'/>"
             << L"<ColumnDefinition Width='Auto'/>"
             << L"</Grid.ColumnDefinitions>"
             << L"<TextBlock Grid.Column='0' Text='" << XmlEscape(noticeText)
             << L"' FontSize='11' TextWrapping='Wrap' VerticalAlignment='Center' "
             << L"Foreground='{ThemeResource TextFillColorSecondaryBrush}'/>"
             << L"<Button x:Name='OnlyWeatherLocationSettingsBtn' Grid.Column='1' "
             << L"Content='" << XmlEscape(btnLabel)
             << L"' FontSize='11' Padding='8,4' CornerRadius='4' VerticalAlignment='Center'/>"
             << L"</Grid></Border>";
    }

    // Hero Section: Icon + Big Temp + Condition + Feels like / H-L
    xaml << L"<Grid Margin='2,2,2,0'>"
         << L"<Grid.ColumnDefinitions>"
         << L"<ColumnDefinition Width='Auto'/>"
         << L"<ColumnDefinition Width='*'/>"
         << L"</Grid.ColumnDefinitions>"
         << L"<Grid Grid.Column='0' Margin='0,0,14,0' VerticalAlignment='Center'>"
         << BuildWeatherIconXaml(w.valid ? w.weatherCode : 2, w.isDay, 56)
         << L"</Grid>"
         << L"<StackPanel Grid.Column='1' VerticalAlignment='Center' Spacing='1'>"
         << L"<StackPanel Orientation='Horizontal' Spacing='10' VerticalAlignment='Bottom'>"
         << L"<TextBlock Text='" << XmlEscape(tempBig)
         << L"' FontFamily='" << fontDisplay
         << L"' FontSize='42' FontWeight='SemiBold' "
         << L"LineHeight='46' Foreground='{ThemeResource TextFillColorPrimaryBrush}'/>"
         << L"<TextBlock Text='" << XmlEscape(cond)
         << L"' FontFamily='" << fontText
         << L"' FontSize='14' FontWeight='SemiBold' "
         << L"VerticalAlignment='Bottom' Margin='0,0,0,6' TextWrapping='Wrap' MaxWidth='150' "
         << L"Foreground='{ThemeResource TextFillColorPrimaryBrush}'/>"
         << L"</StackPanel>";
    if (!subLine.empty()) {
        xaml << L"<TextBlock Text='" << XmlEscape(subLine)
             << L"' FontFamily='" << fontText << L"' FontSize='12' "
             << L"Foreground='{ThemeResource TextFillColorSecondaryBrush}'/>";
    }
    xaml << L"</StackPanel></Grid>";

    // Quick Metrics Cards (Humidity / Wind / Rain)
    if (w.valid) {
        xaml << L"<Grid ColumnSpacing='8'>"
             << L"<Grid.ColumnDefinitions>"
             << L"<ColumnDefinition Width='*'/>"
             << L"<ColumnDefinition Width='*'/>"
             << L"<ColumnDefinition Width='*'/>"
             << L"</Grid.ColumnDefinitions>";

        auto addMetricCard = [&](int col, const wchar_t* glyph,
                                 const std::wstring& label,
                                 const std::wstring& val) {
            xaml << L"<Border Grid.Column='" << col
                 << L"' CornerRadius='8' Padding='10,8' "
                 << L"Background='{ThemeResource CardBackgroundFillColorDefaultBrush}' "
                 << L"BorderBrush='{ThemeResource ControlElevationBorderBrush}' BorderThickness='1'>"
                 << L"<StackPanel Spacing='2'>"
                 << L"<StackPanel Orientation='Horizontal' Spacing='5'>"
                 << L"<FontIcon Glyph='" << glyph
                 << L"' FontFamily='Segoe Fluent Icons, Segoe MDL2 Assets' FontSize='11' "
                 << L"Foreground='{ThemeResource TextFillColorSecondaryBrush}'/>"
                 << L"<TextBlock Text='" << XmlEscape(label)
                 << L"' FontSize='11' Foreground='{ThemeResource TextFillColorSecondaryBrush}'/>"
                 << L"</StackPanel>"
                 << L"<TextBlock Text='" << XmlEscape(val)
                 << L"' FontSize='14' FontWeight='SemiBold' Foreground='{ThemeResource TextFillColorPrimaryBrush}'/>"
                 << L"</StackPanel></Border>";
        };

        addMetricCard(0, L"&#xEB42;", lblHumidity, humStr);
        addMetricCard(1, L"&#xEBE7;", lblWind, windStr);
        addMetricCard(2, L"&#xE753;", lblRain, rainStr);
        xaml << L"</Grid>";
    }

    // Hourly Forecast Card
    if (w.valid && !w.hourly.empty()) {
        xaml << L"<Border CornerRadius='8' Padding='12,10' "
             << L"Background='{ThemeResource CardBackgroundFillColorDefaultBrush}' "
             << L"BorderBrush='{ThemeResource ControlElevationBorderBrush}' BorderThickness='1'>"
             << L"<StackPanel Spacing='8'>"
             << L"<TextBlock Text='" << XmlEscape(lblHourly)
             << L"' FontSize='12' FontWeight='SemiBold' Foreground='{ThemeResource TextFillColorSecondaryBrush}'/>"
             << L"<Grid>";
        xaml << L"<Grid.ColumnDefinitions>";
        for (size_t i = 0; i < w.hourly.size(); ++i) {
            xaml << L"<ColumnDefinition Width='*'/>";
        }
        xaml << L"</Grid.ColumnDefinitions>";

        for (size_t i = 0; i < w.hourly.size(); ++i) {
            const auto& h = w.hourly[i];
            xaml << L"<StackPanel Grid.Column='" << i
                 << L"' HorizontalAlignment='Center' Spacing='4'>"
                 << L"<TextBlock Text='" << XmlEscape(h.timeLabel)
                 << L"' FontSize='11' HorizontalAlignment='Center' "
                 << L"Foreground='{ThemeResource TextFillColorSecondaryBrush}'/>"
                 << BuildWeatherIconXaml(h.weatherCode, h.isDay, 22)
                 << L"<TextBlock Text='"
                 << XmlEscape(FormatTemp(h.temp, cfg.useFahrenheit, false))
                 << L"' FontSize='12' FontWeight='SemiBold' HorizontalAlignment='Center' "
                 << L"Foreground='{ThemeResource TextFillColorPrimaryBrush}'/>"
                 << L"</StackPanel>";
        }
        xaml << L"</Grid></StackPanel></Border>";
    }

    // 5-Day Forecast Card
    if (w.valid && !w.daily.empty()) {
        xaml << L"<Border CornerRadius='8' Padding='12,10' "
             << L"Background='{ThemeResource CardBackgroundFillColorDefaultBrush}' "
             << L"BorderBrush='{ThemeResource ControlElevationBorderBrush}' BorderThickness='1'>"
             << L"<StackPanel Spacing='6'>"
             << L"<TextBlock Text='" << XmlEscape(lblDaily)
             << L"' FontSize='12' FontWeight='SemiBold' Foreground='{ThemeResource TextFillColorSecondaryBrush}'/>";

        for (const auto& d : w.daily) {
            xaml << L"<Grid Margin='0,2,0,2'>"
                 << L"<Grid.ColumnDefinitions>"
                 << L"<ColumnDefinition Width='64'/>"
                 << L"<ColumnDefinition Width='30'/>"
                 << L"<ColumnDefinition Width='*'/>"
                 << L"<ColumnDefinition Width='Auto'/>"
                 << L"</Grid.ColumnDefinitions>"
                 << L"<TextBlock Grid.Column='0' Text='" << XmlEscape(d.dayLabel)
                 << L"' FontSize='12' VerticalAlignment='Center' "
                 << L"Foreground='{ThemeResource TextFillColorPrimaryBrush}'/>"
                 << L"<Grid Grid.Column='1' HorizontalAlignment='Left' VerticalAlignment='Center'>"
                 << BuildWeatherIconXaml(d.weatherCode, true, 18)
                 << L"</Grid>"
                 << L"<TextBlock Grid.Column='2' Text='"
                 << XmlEscape(GetWeatherDescription(d.weatherCode, true, cfg.lang))
                 << L"' FontSize='11' VerticalAlignment='Center' TextTrimming='CharacterEllipsis' "
                 << L"Foreground='{ThemeResource TextFillColorSecondaryBrush}' Margin='4,0,8,0'/>"
                 << L"<StackPanel Grid.Column='3' Orientation='Horizontal' Spacing='8' VerticalAlignment='Center'>"
                 << L"<TextBlock Text='"
                 << XmlEscape(FormatTemp(d.tempMin, cfg.useFahrenheit, false))
                 << L"' FontSize='12' Foreground='{ThemeResource TextFillColorSecondaryBrush}'/>"
                 << L"<TextBlock Text='"
                 << XmlEscape(FormatTemp(d.tempMax, cfg.useFahrenheit, false))
                 << L"' FontSize='12' FontWeight='SemiBold' Foreground='{ThemeResource TextFillColorPrimaryBrush}'/>"
                 << L"</StackPanel></Grid>";
        }
        xaml << L"</StackPanel></Border>";
    }

    // Subtle footer attribution
    xaml << L"<TextBlock Text='Open-Meteo' FontSize='10' HorizontalAlignment='Right' "
         << L"Foreground='{ThemeResource TextFillColorTertiaryBrush}' Margin='0,-4,2,0'/>";

    xaml << L"</StackPanel></Border>";

    auto root = XamlReader::Load(xaml.str()).as<FrameworkElement>();
    if (cfg.themeMode == 1) {
        root.RequestedTheme(ElementTheme::Dark);
    } else if (cfg.themeMode == 2) {
        root.RequestedTheme(ElementTheme::Light);
    } else {
        root.RequestedTheme(ElementTheme::Default);
    }
    if (auto refreshBtn =
            root.FindName(L"OnlyWeatherRefreshBtn").try_as<Button>()) {
        refreshBtn.Click([](IInspectable const&, RoutedEventArgs const&) {
            RequestImmediateRefresh();
        });
    }
    if (auto locBtn = root.FindName(L"OnlyWeatherLocationSettingsBtn")
                          .try_as<Button>()) {
        locBtn.Click([](IInspectable const&, RoutedEventArgs const&) {
            ShellExecuteW(nullptr, L"open", L"ms-settings:privacy-location",
                          nullptr, nullptr, SW_SHOWNORMAL);
        });
    }

    // Smooth Windows 11 panel slide-in as one unified GPU-composited panel:
    // - Left side: slides horizontally from the left screen edge (X: -380 -> 0)
    // - Right side (next to System Tray): slides vertically up from the taskbar (Y: +480 -> 0)
    bool slideFromBottom = onRight;
    root.Loaded([slideFromBottom](IInspectable const& sender,
                                  RoutedEventArgs const&) {
        auto card = sender.try_as<FrameworkElement>();
        if (!card) {
            return;
        }
        try {
            auto transform =
                card.FindName(L"OnlyWeatherSlideTransform")
                    .try_as<TranslateTransform>();
            if (!transform) {
                return;
            }

            double startVal = slideFromBottom ? 480.0 : -380.0;
            const wchar_t* propName = slideFromBottom ? L"Y" : L"X";
            if (slideFromBottom) {
                transform.X(0.0);
                transform.Y(startVal);
            } else {
                transform.X(startVal);
                transform.Y(0.0);
            }

            // Exact Microsoft WinUI ControlNormalAnimationDuration (250ms)
            // + ControlFastOutSlowInKeySpline (0,0 -> 0,1)
            KeySpline spline;
            spline.ControlPoint1(Point{0.0f, 0.0f});
            spline.ControlPoint2(Point{0.0f, 1.0f});

            DiscreteDoubleKeyFrame kfStart;
            kfStart.KeyTime(KeyTimeHelper::FromTimeSpan(
                std::chrono::milliseconds(0)));
            kfStart.Value(startVal);

            SplineDoubleKeyFrame kfEnd;
            kfEnd.KeyTime(KeyTimeHelper::FromTimeSpan(
                std::chrono::milliseconds(250)));
            kfEnd.Value(0.0);
            kfEnd.KeySpline(spline);

            DoubleAnimationUsingKeyFrames slideAnim;
            slideAnim.KeyFrames().Append(kfStart);
            slideAnim.KeyFrames().Append(kfEnd);
            Storyboard::SetTarget(slideAnim, transform);
            Storyboard::SetTargetProperty(slideAnim, propName);

            Storyboard sb;
            sb.Children().Append(slideAnim);
            sb.Begin();
        } catch (...) {
        }
    });

    return root;
}

Style CreateNativeFluentFlyoutPresenterStyle() {
    // Transparent shell anchored at X=0; 11px screen-edge & taskbar margins live on OnlyWeatherCard
    const wchar_t* styleXaml =
        L"<Style xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' "
        L"TargetType='FlyoutPresenter'>"
        L"<Setter Property='Background' Value='Transparent'/>"
        L"<Setter Property='BorderBrush' Value='Transparent'/>"
        L"<Setter Property='BorderThickness' Value='0'/>"
        L"<Setter Property='Padding' Value='0'/>"
        L"<Setter Property='Margin' Value='0'/>"
        L"<Setter Property='MinWidth' Value='379'/>"
        L"<Setter Property='MaxWidth' Value='392'/>"
        L"<Setter Property='ScrollViewer.HorizontalScrollBarVisibility' Value='Disabled'/>"
        L"<Setter Property='ScrollViewer.VerticalScrollBarVisibility' Value='Disabled'/>"
        L"</Style>";
    return XamlReader::Load(styleXaml).as<Style>();
}

BOOL CALLBACK NudgeTaskbarEnumProc(HWND hWnd, LPARAM lParam) {
    DWORD pid = 0;
    WCHAR className[32]{};
    if (GetWindowThreadProcessId(hWnd, &pid) &&
        pid == static_cast<DWORD>(lParam) &&
        GetClassNameW(hWnd, className, ARRAYSIZE(className)) &&
        (_wcsicmp(className, L"Shell_TrayWnd") == 0 ||
         _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0)) {
        InvalidateRect(hWnd, nullptr, FALSE);
        PostMessageW(hWnd, WM_SIZE, SIZE_RESTORED, 0);
    }
    return TRUE;
}

BOOL CALLBACK FindTaskbarEnumProc(HWND hWnd, LPARAM lParam) {
    DWORD pid = 0;
    WCHAR className[32]{};
    if (GetWindowThreadProcessId(hWnd, &pid) && pid == GetCurrentProcessId() &&
        GetClassNameW(hWnd, className, ARRAYSIZE(className)) &&
        _wcsicmp(className, L"Shell_TrayWnd") == 0) {
        *reinterpret_cast<HWND*>(lParam) = hWnd;
        return FALSE;
    }
    return TRUE;
}

HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;
    EnumWindows(FindTaskbarEnumProc, reinterpret_cast<LPARAM>(&hTaskbarWnd));
    return hTaskbarWnd;
}

// Runs a function synchronously on the UI thread of hWnd (same pattern as Windhawk taskbar mods).
using RunFromWindowThreadProc_t = void (*)(PVOID parameter);

struct RunFromWindowThreadParam {
    RunFromWindowThreadProc_t proc;
    PVOID procParam;
};

UINT g_runFromWindowThreadMsg = 0;

LRESULT CALLBACK RunFromWindowThreadHookProc(int nCode, WPARAM wParam,
                                             LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const CWPSTRUCT* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (cwp->message == g_runFromWindowThreadMsg) {
            auto* param =
                reinterpret_cast<RunFromWindowThreadParam*>(cwp->lParam);
            param->proc(param->procParam);
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

bool RunFromWindowThread(HWND hWnd, RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    if (g_runFromWindowThreadMsg == 0) {
        g_runFromWindowThreadMsg =
            RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    }

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunFromWindowThreadHookProc,
                                   nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RunFromWindowThreadParam param{proc, procParam};
    SendMessageW(hWnd, g_runFromWindowThreadMsg, 0,
                 reinterpret_cast<LPARAM>(&param));

    UnhookWindowsHookEx(hook);
    return true;
}

void NudgeAllTaskbars() {
    EnumWindows(NudgeTaskbarEnumProc,
                static_cast<LPARAM>(GetCurrentProcessId()));
}

double GetSystemTrayWidthDips(FrameworkElement const& rootGrid) {
    // 1. Try finding SystemTrayFrame in the XAML visual tree (parent or descendants)
    try {
        DependencyObject cur = rootGrid;
        for (int up = 0; up < 3 && cur; ++up) {
            if (auto fe = cur.try_as<FrameworkElement>()) {
                if (auto tray = FindDescendantByName(fe, L"SystemTrayFrame", 4)) {
                    double w = tray.ActualWidth();
                    if (w > 40.0) {
                        return w;
                    }
                }
            }
            cur = VisualTreeHelper::GetParent(cur);
        }
    } catch (...) {
    }

    // 2. Fallback: measure Win32 TrayNotifyWnd width converted to DIPs
    HWND hTaskbar = FindCurrentProcessTaskbarWnd();
    if (hTaskbar) {
        HWND hTray = FindWindowExW(hTaskbar, nullptr, L"TrayNotifyWnd", nullptr);
        if (hTray) {
            RECT rc{};
            if (GetWindowRect(hTray, &rc) && rc.right > rc.left) {
                UINT dpi = 96;
                if (auto pGetDpiForWindow =
                        reinterpret_cast<UINT(WINAPI*)(HWND)>(GetProcAddress(
                            GetModuleHandleW(L"user32.dll"),
                            "GetDpiForWindow"))) {
                    UINT d = pGetDpiForWindow(hTaskbar);
                    if (d >= 96) {
                        dpi = d;
                    }
                }
                return static_cast<double>(rc.right - rc.left) * 96.0 /
                       static_cast<double>(dpi);
            }
        }
    }
    return 290.0;
}

void UpdateButtonVisualOnUiThread(Grid const& rootGrid, Button const& btn,
                                  FrameworkElement const& host,
                                  Flyout const& flyout,
                                  FrameworkElement const& widgetsBtn,
                                  Visibility widgetsOrigVis,
                                  bool hasWidgetsOrigVis,
                                  bool& widgetsHiddenByUs) {
    if (!btn || !host) {
        return;
    }

    ModSettings cfg;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        cfg = g_settings;
    }
    WeatherData w;
    {
        std::lock_guard<std::mutex> lock(g_weatherMutex);
        w = g_weather;
    }

    try {
        // Ensure our host is still attached & visible inside RootGrid after any settings/layout change
        if (rootGrid) {
            uint32_t idx = 0;
            if (!rootGrid.Children().IndexOf(host, idx)) {
                rootGrid.Children().Append(host);
            }
        }
        host.Visibility(Visibility::Visible);
        btn.Visibility(Visibility::Visible);

        const bool onRight = ShouldPlaceOnRight(cfg);
        host.HorizontalAlignment(onRight ? HorizontalAlignment::Right
                                         : HorizontalAlignment::Left);
        if (onRight) {
            double trayW = GetSystemTrayWidthDips(rootGrid);
            host.Margin(Thickness{4, 4, trayW + 8.0, 4});
            btn.Margin(Thickness{0, 0, 0, 0});
        } else {
            host.Margin(Thickness{0, 4, 4, 4});
            btn.Margin(Thickness{12, 0, 0, 0});
        }

        btn.Content(BuildTaskbarButtonContent(w, cfg));

        if (flyout) {
            flyout.Placement(onRight
                                 ? FlyoutPlacementMode::TopEdgeAlignedRight
                                 : FlyoutPlacementMode::TopEdgeAlignedLeft);
            if (flyout.IsOpen()) {
                flyout.Content(BuildFluentFlyoutContent(w, cfg));
            }
        }

        if (widgetsBtn) {
            if (cfg.hideWidgetsButton) {
                widgetsBtn.Visibility(Visibility::Collapsed);
                widgetsHiddenByUs = true;
            } else if (widgetsHiddenByUs && hasWidgetsOrigVis) {
                widgetsBtn.Visibility(widgetsOrigVis);
                widgetsHiddenByUs = false;
            }
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"UpdateButtonVisualOnUiThread error: %08X %s", e.code().value,
               e.message().c_str());
    }
}

void NotifyAllTaskbarInstancesOnUiThread() {
    if (g_uninitializing.load()) {
        return;
    }

    std::vector<TaskbarInstance> snapshot;
    bool hasLiveInstance = false;
    {
        std::lock_guard<std::mutex> lock(g_instancesMutex);
        g_instances.erase(
            std::remove_if(g_instances.begin(), g_instances.end(),
                           [](TaskbarInstance const& inst) {
                               return !inst.weatherButton.get() ||
                                      !inst.weatherHost.get();
                           }),
            g_instances.end());
        snapshot = g_instances;
        hasLiveInstance = !snapshot.empty();
    }

    if (!hasLiveInstance) {
        NudgeAllTaskbars();
        return;
    }

    for (auto& inst : snapshot) {
        auto grid = inst.rootGrid.get();
        auto btn = inst.weatherButton.get();
        auto host = inst.weatherHost.get();
        auto flyout = inst.weatherFlyout.get();
        auto widgets = inst.widgetsButton.get();
        if (btn && host) {
            bool hiddenByUs = inst.widgetsHiddenByUs;
            UpdateButtonVisualOnUiThread(grid, btn, host, flyout, widgets,
                                         inst.widgetsOriginalVisibility,
                                         inst.hasWidgetsOriginalVisibility,
                                         hiddenByUs);
            if (hiddenByUs != inst.widgetsHiddenByUs) {
                std::lock_guard<std::mutex> lock(g_instancesMutex);
                for (auto& live : g_instances) {
                    if (live.weatherHost.get() == host) {
                        live.widgetsHiddenByUs = hiddenByUs;
                        break;
                    }
                }
            }
        }
    }
}

void NotifyAllTaskbarInstances() {
    if (g_uninitializing.load()) {
        return;
    }
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd) {
        RunFromWindowThread(
            hTaskbarWnd,
            [](PVOID) { NotifyAllTaskbarInstancesOnUiThread(); }, nullptr);
    }
}

void SetButtonActiveHighlight(Button const& btn, bool active) {
    if (!btn) {
        return;
    }
    try {
        if (active) {
            auto res = Application::Current().Resources();
            if (auto bg = res.TryLookup(
                                 winrt::box_value(
                                     L"ControlFillColorSecondaryBrush"))
                              .try_as<Brush>()) {
                btn.Background(bg);
            }
            bool isLight = (btn.ActualTheme() == ElementTheme::Light);
            LinearGradientBrush border;
            border.StartPoint(Point{0.0f, 0.0f});
            border.EndPoint(Point{0.0f, 1.0f});
            GradientStop s1, s2, s3;
            if (isLight) {
                s1.Color(winrt::Windows::UI::Color{0x14, 0x00, 0x00, 0x00});
                s1.Offset(0.0);
                s2.Color(winrt::Windows::UI::Color{0x14, 0x00, 0x00, 0x00});
                s2.Offset(0.86);
                s3.Color(winrt::Windows::UI::Color{0x28, 0x00, 0x00, 0x00});
                s3.Offset(1.0);
            } else {
                s1.Color(winrt::Windows::UI::Color{0x2A, 0xFF, 0xFF, 0xFF});
                s1.Offset(0.0);
                s2.Color(winrt::Windows::UI::Color{0x12, 0xFF, 0xFF, 0xFF});
                s2.Offset(0.14);
                s3.Color(winrt::Windows::UI::Color{0x0C, 0xFF, 0xFF, 0xFF});
                s3.Offset(1.0);
            }
            border.GradientStops().Append(s1);
            border.GradientStops().Append(s2);
            border.GradientStops().Append(s3);
            btn.BorderBrush(border);
        } else {
            SolidColorBrush transparent(winrt::Windows::UI::Colors::Transparent());
            btn.Background(transparent);
            btn.BorderBrush(transparent);
        }
    } catch (...) {
    }
}

// Injects the native Only Weather button + Fluent Flyout into TaskbarFrame's RootGrid
void EnsureInjectedInTaskbarFrame(FrameworkElement const& taskbarFrame) {
    if (!taskbarFrame || g_uninitializing.load()) {
        return;
    }

    try {
        auto rootGrid =
            FindDescendantByName(taskbarFrame, L"RootGrid", 3).try_as<Grid>();
        if (!rootGrid) {
            return;
        }

        if (auto existingHost = FindChildByName(rootGrid, L"OnlyWeatherHost")) {
            // Keep alignment & right margin synced if Windows taskbar alignment or System Tray changed
            ModSettings cfg;
            {
                std::lock_guard<std::mutex> lock(g_settingsMutex);
                cfg = g_settings;
            }
            const bool onRight = ShouldPlaceOnRight(cfg);
            auto desiredAlign =
                onRight ? HorizontalAlignment::Right : HorizontalAlignment::Left;
            if (existingHost.HorizontalAlignment() != desiredAlign) {
                existingHost.HorizontalAlignment(desiredAlign);
                if (auto btn = existingHost.FindName(L"OnlyWeatherButton")
                                   .try_as<Button>()) {
                    btn.Margin(onRight ? Thickness{0, 0, 0, 0}
                                       : Thickness{12, 0, 0, 0});
                }
            }
            if (onRight) {
                double trayW = GetSystemTrayWidthDips(rootGrid);
                double targetRight = trayW + 8.0;
                Thickness cur = existingHost.Margin();
                if (std::abs(cur.Right - targetRight) > 1.0 || cur.Left != 4.0) {
                    existingHost.Margin(Thickness{4, 4, targetRight, 4});
                }
            } else {
                Thickness cur = existingHost.Margin();
                if (cur.Left != 0.0 || cur.Right != 4.0) {
                    existingHost.Margin(Thickness{0, 4, 4, 4});
                }
            }
            return;  // Already injected
        }

        // Locate native Widgets button via AutomationId and preserve its original visibility
        FrameworkElement widgetsBtn = FindWidgetsButton(rootGrid, 6);
        Visibility widgetsOrigVis = Visibility::Visible;
        bool hasWidgetsOrigVis = false;
        if (widgetsBtn) {
            widgetsOrigVis = widgetsBtn.Visibility();
            hasWidgetsOrigVis = true;
        }

        // Create native Windows 11 taskbar-styled Button using ThemeResource brushes
        const wchar_t* hostXaml =
            L"<Grid xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' "
            L"xmlns:x='http://schemas.microsoft.com/winfx/2006/xaml' "
            L"x:Name='OnlyWeatherHost' VerticalAlignment='Stretch' "
            L"HorizontalAlignment='Left' Margin='12,4,4,4'>"
            L"<Button x:Name='OnlyWeatherButton' Height='40' Padding='10,0,12,0' "
            L"CornerRadius='4' BorderThickness='1' BorderBrush='Transparent' "
            L"Background='Transparent' VerticalAlignment='Center'>"
            L"<Button.Resources>"
            L"<ResourceDictionary>"
            L"<ResourceDictionary.ThemeDictionaries>"
            L"<ResourceDictionary x:Key='Dark'>"
            L"<StaticResource x:Key='ButtonBackgroundPointerOver' ResourceKey='ControlFillColorSecondaryBrush'/>"
            L"<StaticResource x:Key='ButtonBackgroundPressed' ResourceKey='ControlFillColorTertiaryBrush'/>"
            L"<LinearGradientBrush x:Key='ButtonBorderBrushPointerOver' StartPoint='0,0' EndPoint='0,1'>"
            L"<GradientStop Color='#2AFFFFFF' Offset='0.0'/>"
            L"<GradientStop Color='#12FFFFFF' Offset='0.14'/>"
            L"<GradientStop Color='#0CFFFFFF' Offset='1.0'/>"
            L"</LinearGradientBrush>"
            L"<StaticResource x:Key='ButtonBorderBrushPressed' ResourceKey='ControlStrokeColorDefaultBrush'/>"
            L"</ResourceDictionary>"
            L"<ResourceDictionary x:Key='Light'>"
            L"<StaticResource x:Key='ButtonBackgroundPointerOver' ResourceKey='ControlFillColorSecondaryBrush'/>"
            L"<StaticResource x:Key='ButtonBackgroundPressed' ResourceKey='ControlFillColorTertiaryBrush'/>"
            L"<LinearGradientBrush x:Key='ButtonBorderBrushPointerOver' StartPoint='0,0' EndPoint='0,1'>"
            L"<GradientStop Color='#14000000' Offset='0.0'/>"
            L"<GradientStop Color='#14000000' Offset='0.86'/>"
            L"<GradientStop Color='#28000000' Offset='1.0'/>"
            L"</LinearGradientBrush>"
            L"<StaticResource x:Key='ButtonBorderBrushPressed' ResourceKey='ControlStrokeColorDefaultBrush'/>"
            L"</ResourceDictionary>"
            L"</ResourceDictionary.ThemeDictionaries>"
            L"</ResourceDictionary>"
            L"</Button.Resources>"
            L"</Button>"
            L"</Grid>";

        auto host = XamlReader::Load(hostXaml).as<Grid>();
        auto btn = host.FindName(L"OnlyWeatherButton").as<Button>();

        // Native WinUI Flyout (disable built-in vertical pop-up so our pure horizontal slide-in plays cleanly)
        Flyout flyout;
        flyout.ShouldConstrainToRootBounds(false);
        flyout.AreOpenCloseAnimationsEnabled(false);
        flyout.FlyoutPresenterStyle(CreateNativeFluentFlyoutPresenterStyle());

        auto isClosingAnimDone = std::make_shared<bool>(false);
        auto isClosingAnimRunning = std::make_shared<bool>(false);
        auto activeCloseSb = std::make_shared<winrt::weak_ref<Storyboard>>();
        auto weakBtnForFlyout = winrt::make_weak(btn);

        winrt::event_token openingToken = flyout.Opening(
            [weakBtnForFlyout, isClosingAnimDone, isClosingAnimRunning](
                IInspectable const& sender, IInspectable const&) {
                if (g_uninitializing.load()) {
                    return;
                }
                *isClosingAnimDone = false;
                *isClosingAnimRunning = false;
                if (auto b = weakBtnForFlyout.get()) {
                    SetButtonActiveHighlight(b, true);
                }
                auto f = sender.try_as<Flyout>();
                if (!f) {
                    return;
                }
                ModSettings cfg;
                {
                    std::lock_guard<std::mutex> lock(g_settingsMutex);
                    cfg = g_settings;
                }
                WeatherData w;
                {
                    std::lock_guard<std::mutex> lock(g_weatherMutex);
                    w = g_weather;
                }
                try {
                    f.Content(BuildFluentFlyoutContent(w, cfg));
                } catch (winrt::hresult_error const& e) {
                    Wh_Log(L"Flyout Opening error: %08X %s", e.code().value,
                           e.message().c_str());
                }
            });

        winrt::event_token closedToken = flyout.Closed(
            [weakBtnForFlyout](IInspectable const&, IInspectable const&) {
                if (auto b = weakBtnForFlyout.get()) {
                    SetButtonActiveHighlight(b, false);
                }
            });

        winrt::event_token closingToken = flyout.Closing(
            [isClosingAnimDone, isClosingAnimRunning, activeCloseSb](
                FlyoutBase const& sender,
                FlyoutBaseClosingEventArgs const& args) {
                if (g_uninitializing.load() || *isClosingAnimDone) {
                    *isClosingAnimDone = false;
                    *isClosingAnimRunning = false;
                    return;
                }
                if (*isClosingAnimRunning) {
                    args.Cancel(true);
                    return;
                }

                auto f = sender.try_as<Flyout>();
                auto card = f ? f.Content().try_as<FrameworkElement>() : nullptr;
                auto transform =
                    card ? card.FindName(L"OnlyWeatherSlideTransform")
                               .try_as<TranslateTransform>()
                         : nullptr;
                if (!f || !transform) {
                    return;
                }

                args.Cancel(true);
                *isClosingAnimRunning = true;

                bool slideToBottom = false;
                {
                    std::lock_guard<std::mutex> lock(g_settingsMutex);
                    slideToBottom = ShouldPlaceOnRight(g_settings);
                }
                double startVal =
                    slideToBottom ? transform.Y() : transform.X();
                double endVal = slideToBottom ? 480.0 : -380.0;
                const wchar_t* propName = slideToBottom ? L"Y" : L"X";

                try {
                    // Exact Microsoft WinUI ControlFastAnimationDuration (167ms)
                    // with Fluent accelerate-out spline (0.7,0 -> 1,1)
                    KeySpline spline;
                    spline.ControlPoint1(Point{0.7f, 0.0f});
                    spline.ControlPoint2(Point{1.0f, 1.0f});

                    DiscreteDoubleKeyFrame kfStart;
                    kfStart.KeyTime(KeyTimeHelper::FromTimeSpan(
                        std::chrono::milliseconds(0)));
                    kfStart.Value(startVal);

                    SplineDoubleKeyFrame kfEnd;
                    kfEnd.KeyTime(KeyTimeHelper::FromTimeSpan(
                        std::chrono::milliseconds(167)));
                    kfEnd.Value(endVal);
                    kfEnd.KeySpline(spline);

                    DoubleAnimationUsingKeyFrames slideOut;
                    slideOut.KeyFrames().Append(kfStart);
                    slideOut.KeyFrames().Append(kfEnd);
                    Storyboard::SetTarget(slideOut, transform);
                    Storyboard::SetTargetProperty(slideOut, propName);

                    Storyboard sb;
                    sb.Children().Append(slideOut);
                    *activeCloseSb = winrt::make_weak(sb);
                    auto weakFlyout = winrt::make_weak(f);
                    sb.Completed([weakFlyout, isClosingAnimDone,
                                  isClosingAnimRunning, activeCloseSb](
                                     IInspectable const&,
                                     IInspectable const&) {
                        *activeCloseSb = {};
                        *isClosingAnimRunning = false;
                        *isClosingAnimDone = true;
                        if (g_uninitializing.load()) {
                            return;
                        }
                        if (auto strongF = weakFlyout.get()) {
                            strongF.Hide();
                        }
                    });
                    sb.Begin();
                } catch (...) {
                    *isClosingAnimRunning = false;
                    *isClosingAnimDone = true;
                    f.Hide();
                }
            });

        // Attach Flyout to host and show anchored to rootGrid so BOTH left and right modes
        // align cleanly to the exact 11px screen edge (matching Windows 11 Widgets / Quick Settings)
        FlyoutBase::SetAttachedFlyout(host, flyout);
        auto weakGridForClick = winrt::make_weak(rootGrid.as<FrameworkElement>());
        auto weakFlyoutForClick = winrt::make_weak(flyout);
        winrt::event_token clickToken = btn.Click(
            [weakGridForClick, weakFlyoutForClick, isClosingAnimRunning](
                IInspectable const&, RoutedEventArgs const&) {
                if (g_uninitializing.load() || *isClosingAnimRunning) {
                    return;
                }
                auto g = weakGridForClick.get();
                auto f = weakFlyoutForClick.get();
                if (!g || !f) {
                    return;
                }
                try {
                    if (f.IsOpen()) {
                        f.Hide();
                    } else {
                        ModSettings cfg;
                        {
                            std::lock_guard<std::mutex> lock(g_settingsMutex);
                            cfg = g_settings;
                        }
                        f.Placement(ShouldPlaceOnRight(cfg)
                                        ? FlyoutPlacementMode::TopEdgeAlignedRight
                                        : FlyoutPlacementMode::TopEdgeAlignedLeft);
                        f.ShowAt(g);
                    }
                } catch (...) {
                }
            });

        rootGrid.Children().Append(host);

        bool widgetsHiddenByUs = false;
        UpdateButtonVisualOnUiThread(rootGrid, btn, host, flyout, widgetsBtn,
                                     widgetsOrigVis, hasWidgetsOrigVis,
                                     widgetsHiddenByUs);

        TaskbarInstance inst;
        inst.rootGrid = winrt::make_weak(rootGrid);
        inst.weatherHost = winrt::make_weak(host.as<FrameworkElement>());
        inst.weatherButton = winrt::make_weak(btn);
        inst.weatherFlyout = winrt::make_weak(flyout);
        if (widgetsBtn) {
            inst.widgetsButton = winrt::make_weak(widgetsBtn);
            inst.widgetsOriginalVisibility = widgetsOrigVis;
            inst.hasWidgetsOriginalVisibility = hasWidgetsOrigVis;
            inst.widgetsHiddenByUs = widgetsHiddenByUs;
        }
        inst.activeCloseStoryboard = activeCloseSb;
        inst.buttonClickToken = clickToken;
        inst.flyoutOpeningToken = openingToken;
        inst.flyoutClosingToken = closingToken;
        inst.flyoutClosedToken = closedToken;

        bool abortedUninit = false;
        {
            std::lock_guard<std::mutex> lock(g_instancesMutex);
            if (g_uninitializing.load()) {
                abortedUninit = true;
            } else {
                g_instances.push_back(std::move(inst));
            }
        }

        if (abortedUninit) {
            btn.Click(clickToken);
            flyout.Opening(openingToken);
            flyout.Closing(closingToken);
            flyout.Closed(closedToken);
            FlyoutBase::SetAttachedFlyout(host, nullptr);
            uint32_t idx = 0;
            if (rootGrid.Children().IndexOf(host, idx)) {
                rootGrid.Children().RemoveAt(idx);
            }
            if (widgetsBtn && hasWidgetsOrigVis) {
                widgetsBtn.Visibility(widgetsOrigVis);
            }
            return;
        }

        Wh_Log(L"Injected Only Weather into TaskbarFrame RootGrid");
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"EnsureInjectedInTaskbarFrame error: %08X %s", e.code().value,
               e.message().c_str());
    }
}

void RemoveAllInjectedElementsOnUiThread() {
    std::vector<TaskbarInstance> snapshot;
    {
        std::lock_guard<std::mutex> lock(g_instancesMutex);
        snapshot.swap(g_instances);
    }

    for (auto& inst : snapshot) {
        try {
            if (inst.activeCloseStoryboard) {
                if (auto sb = inst.activeCloseStoryboard->get()) {
                    sb.Stop();
                }
            }
            if (auto btn = inst.weatherButton.get()) {
                btn.Click(inst.buttonClickToken);
            }
            if (auto flyout = inst.weatherFlyout.get()) {
                flyout.Opening(inst.flyoutOpeningToken);
                flyout.Closing(inst.flyoutClosingToken);
                flyout.Closed(inst.flyoutClosedToken);
                if (flyout.IsOpen()) {
                    flyout.Hide();
                }
                flyout.Content(nullptr);
            }
            auto grid = inst.rootGrid.get();
            auto host = inst.weatherHost.get();
            if (host) {
                FlyoutBase::SetAttachedFlyout(host, nullptr);
            }
            if (grid && host) {
                uint32_t idx = 0;
                if (grid.Children().IndexOf(host, idx)) {
                    grid.Children().RemoveAt(idx);
                }
            } else if (grid) {
                if (auto leftover = FindChildByName(grid, L"OnlyWeatherHost")) {
                    uint32_t idx = 0;
                    if (grid.Children().IndexOf(leftover, idx)) {
                        grid.Children().RemoveAt(idx);
                    }
                }
            }
            if (auto widgets = inst.widgetsButton.get()) {
                if (inst.widgetsHiddenByUs &&
                    inst.hasWidgetsOriginalVisibility) {
                    widgets.Visibility(inst.widgetsOriginalVisibility);
                }
            }
        } catch (...) {
        }
    }
}

void RemoveAllInjectedElementsSync() {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd) {
        RunFromWindowThread(
            hTaskbarWnd,
            [](PVOID) { RemoveAllInjectedElementsOnUiThread(); }, nullptr);
    }
}

// ============================================================================
// Background Weather Worker Thread
// ============================================================================

void WeatherWorkerProc() {
    bool apartmentInited = false;
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        apartmentInited = true;
    } catch (...) {
    }

    while (!g_uninitializing.load()) {
        // Clear pending refresh flag before reading settings so requests during a fetch aren't lost
        {
            std::lock_guard<std::mutex> lock(g_fetchWakeMutex);
            g_forceRefreshRequested = false;
        }

        ModSettings cfg;
        {
            std::lock_guard<std::mutex> lock(g_settingsMutex);
            cfg = g_settings;
        }

        WeatherData fresh = FetchWeatherFromOpenMeteo(cfg);
        if (g_uninitializing.load()) {
            break;
        }

        bool fetchFailed = !fresh.valid && !fresh.needsLocationSetup;
        bool keptPrevious = false;
        {
            std::lock_guard<std::mutex> lock(g_weatherMutex);
            // Keep the last valid reading on transient network errors (unless location needs setup)
            if (fetchFailed && g_weather.valid) {
                keptPrevious = true;
            } else {
                g_weather = std::move(fresh);
            }
        }

        if (!keptPrevious) {
            NotifyAllTaskbarInstances();
        }

        int waitMins = fetchFailed ? 1 : std::max(5, cfg.refreshMinutes);
        std::unique_lock<std::mutex> lock(g_fetchWakeMutex);
        g_fetchWakeCv.wait_for(lock, std::chrono::minutes(waitMins), []() {
            return g_uninitializing.load() || g_forceRefreshRequested;
        });
    }

    if (apartmentInited) {
        winrt::uninit_apartment();
    }
}

// ============================================================================
// Taskbar.View.dll Hooks
// ============================================================================

using TaskbarFrame_MeasureOverride_t =
    int32_t(WINAPI*)(void* pThis, Size availableSize, Size* returnValue);
TaskbarFrame_MeasureOverride_t TaskbarFrame_MeasureOverride_Original = nullptr;

int32_t WINAPI TaskbarFrame_MeasureOverride_Hook(void* pThis,
                                                 Size availableSize,
                                                 Size* returnValue) {
    int32_t hr = TaskbarFrame_MeasureOverride_Original(pThis, availableSize,
                                                       returnValue);
    if (SUCCEEDED(hr) && pThis && !g_uninitializing.load()) {
        FrameworkElement frame = nullptr;
        if (SUCCEEDED(reinterpret_cast<::IUnknown*>(pThis)->QueryInterface(
                winrt::guid_of<FrameworkElement>(), winrt::put_abi(frame))) &&
            frame) {
            EnsureInjectedInTaskbarFrame(frame);
        }
    }
    return hr;
}

using TaskbarFrame_ArrangeOverride_t =
    int32_t(WINAPI*)(void* pThis, Size finalSize, Size* returnValue);
TaskbarFrame_ArrangeOverride_t TaskbarFrame_ArrangeOverride_Original = nullptr;

int32_t WINAPI TaskbarFrame_ArrangeOverride_Hook(void* pThis, Size finalSize,
                                                 Size* returnValue) {
    int32_t hr =
        TaskbarFrame_ArrangeOverride_Original(pThis, finalSize, returnValue);
    if (SUCCEEDED(hr) && pThis && !g_uninitializing.load()) {
        FrameworkElement frame = nullptr;
        if (SUCCEEDED(reinterpret_cast<::IUnknown*>(pThis)->QueryInterface(
                winrt::guid_of<FrameworkElement>(), winrt::put_abi(frame))) &&
            frame) {
            EnsureInjectedInTaskbarFrame(frame);
        }
    }
    return hr;
}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandleW(L"Taskbar.View.dll");
    if (!module) {
        module = GetModuleHandleW(L"ExplorerExtensions.dll");
    }
    return module;
}

bool HookTaskbarViewDllSymbols(HMODULE module) {
    if (g_taskbarViewHooked.exchange(true)) {
        return true;
    }

    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &TaskbarFrame_MeasureOverride_Original,
            TaskbarFrame_MeasureOverride_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::ArrangeOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &TaskbarFrame_ArrangeOverride_Original,
            TaskbarFrame_ArrangeOverride_Hook,
            true,
        },
    };

    if (!WindhawkUtils::HookSymbols(module, symbolHooks,
                                    ARRAYSIZE(symbolHooks)) ||
        (!TaskbarFrame_MeasureOverride_Original &&
         !TaskbarFrame_ArrangeOverride_Original)) {
        Wh_Log(L"Failed to hook TaskbarFrame symbols");
        g_taskbarViewHooked.store(false);
        return false;
    }

    Wh_Log(L"Successfully hooked TaskbarFrame symbols");
    return true;
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE mod = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (mod && !g_taskbarViewHooked.load() &&
        mod == GetTaskbarViewModuleHandle()) {
        if (HookTaskbarViewDllSymbols(mod)) {
            Wh_ApplyHookOperations();
        }
    }
    return mod;
}

// ============================================================================
// Windhawk Lifecycle & Settings
// ============================================================================

AppLang DetectWindowsLanguage() {
    // Follow Windows display language; default fallback is English
    LANGID uiLang = GetUserDefaultUILanguage();
    switch (PRIMARYLANGID(uiLang)) {
        case LANG_THAI: return AppLang::Th;
        case LANG_JAPANESE: return AppLang::Ja;
        case LANG_CHINESE:
            return (SUBLANGID(uiLang) == SUBLANG_CHINESE_TRADITIONAL ||
                    SUBLANGID(uiLang) == SUBLANG_CHINESE_HONGKONG)
                       ? AppLang::ZhTW
                       : AppLang::ZhCN;
        case LANG_KOREAN: return AppLang::Ko;
        case LANG_GERMAN: return AppLang::De;
        case LANG_FRENCH: return AppLang::Fr;
        case LANG_SPANISH: return AppLang::Es;
        case LANG_PORTUGUESE: return AppLang::Pt;
        case LANG_ITALIAN: return AppLang::It;
        case LANG_RUSSIAN: return AppLang::Ru;
        case LANG_UKRAINIAN: return AppLang::Uk;
        case LANG_POLISH: return AppLang::Pl;
        case LANG_DUTCH: return AppLang::Nl;
        case LANG_TURKISH: return AppLang::Tr;
        case LANG_VIETNAMESE: return AppLang::Vi;
        case LANG_INDONESIAN: return AppLang::Id;
        default: return AppLang::En;
    }
}

void LoadSettings() {
    ModSettings cfg;

    PCWSTR locMode = Wh_GetStringSetting(L"locationMode");
    cfg.useWindowsLocation = (!locMode || wcscmp(locMode, L"manual") != 0);
    Wh_FreeStringSetting(locMode);

    PCWSTR loc = Wh_GetStringSetting(L"location");
    cfg.location = loc ? loc : L"";
    Wh_FreeStringSetting(loc);

    PCWSTR unit = Wh_GetStringSetting(L"unit");
    cfg.useFahrenheit = (unit && wcscmp(unit, L"fahrenheit") == 0);
    Wh_FreeStringSetting(unit);

    PCWSTR pos = Wh_GetStringSetting(L"position");
    if (pos && wcscmp(pos, L"left") == 0) {
        cfg.positionMode = 1;
    } else if (pos && wcscmp(pos, L"right") == 0) {
        cfg.positionMode = 2;
    } else {
        cfg.positionMode = 0;  // auto (follow Windows taskbar alignment)
    }
    Wh_FreeStringSetting(pos);

    PCWSTR lang = Wh_GetStringSetting(L"language");
    if (lang && wcscmp(lang, L"en") == 0) {
        cfg.lang = AppLang::En;
    } else if (lang && wcscmp(lang, L"th") == 0) {
        cfg.lang = AppLang::Th;
    } else if (lang && wcscmp(lang, L"ja") == 0) {
        cfg.lang = AppLang::Ja;
    } else if (lang && (wcscmp(lang, L"zh-CN") == 0 || wcscmp(lang, L"zh") == 0)) {
        cfg.lang = AppLang::ZhCN;
    } else if (lang && wcscmp(lang, L"zh-TW") == 0) {
        cfg.lang = AppLang::ZhTW;
    } else if (lang && wcscmp(lang, L"ko") == 0) {
        cfg.lang = AppLang::Ko;
    } else if (lang && wcscmp(lang, L"de") == 0) {
        cfg.lang = AppLang::De;
    } else if (lang && wcscmp(lang, L"fr") == 0) {
        cfg.lang = AppLang::Fr;
    } else if (lang && wcscmp(lang, L"es") == 0) {
        cfg.lang = AppLang::Es;
    } else if (lang && wcscmp(lang, L"pt") == 0) {
        cfg.lang = AppLang::Pt;
    } else if (lang && wcscmp(lang, L"it") == 0) {
        cfg.lang = AppLang::It;
    } else if (lang && wcscmp(lang, L"ru") == 0) {
        cfg.lang = AppLang::Ru;
    } else if (lang && wcscmp(lang, L"uk") == 0) {
        cfg.lang = AppLang::Uk;
    } else if (lang && wcscmp(lang, L"pl") == 0) {
        cfg.lang = AppLang::Pl;
    } else if (lang && wcscmp(lang, L"nl") == 0) {
        cfg.lang = AppLang::Nl;
    } else if (lang && wcscmp(lang, L"tr") == 0) {
        cfg.lang = AppLang::Tr;
    } else if (lang && wcscmp(lang, L"vi") == 0) {
        cfg.lang = AppLang::Vi;
    } else if (lang && wcscmp(lang, L"id") == 0) {
        cfg.lang = AppLang::Id;
    } else {
        cfg.lang = DetectWindowsLanguage();
    }
    Wh_FreeStringSetting(lang);

    cfg.showConditionText = Wh_GetIntSetting(L"showConditionText") != 0;
    cfg.refreshMinutes = std::max(5, Wh_GetIntSetting(L"refreshMinutes"));
    cfg.hideWidgetsButton = Wh_GetIntSetting(L"hideWidgetsButton") != 0;

    PCWSTR theme = Wh_GetStringSetting(L"theme");
    if (theme && wcscmp(theme, L"dark") == 0) {
        cfg.themeMode = 1;
    } else if (theme && wcscmp(theme, L"light") == 0) {
        cfg.themeMode = 2;
    } else {
        cfg.themeMode = 0;
    }
    Wh_FreeStringSetting(theme);

    PCWSTR font = Wh_GetStringSetting(L"fontFamily");
    cfg.fontFamily = font ? font : L"";
    Wh_FreeStringSetting(font);

    int fs = Wh_GetIntSetting(L"fontSize");
    cfg.fontSize = (fs > 0) ? fs : 12;

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = std::move(cfg);
    }
}

BOOL Wh_ModInit() {
    Wh_Log(L"Only Weather initializing...");
    g_uninitializing.store(false);
    LoadSettings();

    bool hookReady = false;
    HMODULE taskbarViewMod = GetTaskbarViewModuleHandle();
    if (taskbarViewMod) {
        hookReady = HookTaskbarViewDllSymbols(taskbarViewMod);
    } else {
        Wh_Log(L"Taskbar.View.dll/ExplorerExtensions.dll not yet loaded; hooking LoadLibraryExW");
        HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
        if (kernelBase) {
            auto pLoadLibraryExW = reinterpret_cast<LoadLibraryExW_t>(
                GetProcAddress(kernelBase, "LoadLibraryExW"));
            if (pLoadLibraryExW) {
                hookReady = WindhawkUtils::SetFunctionHook(
                    pLoadLibraryExW, LoadLibraryExW_Hook,
                    &LoadLibraryExW_Original);
            }
        }
    }

    if (!hookReady) {
        Wh_Log(L"Failed to set required taskbar hooks");
        return FALSE;
    }

    g_workerThread.emplace(WeatherWorkerProc);
    return TRUE;
}

void Wh_ModAfterInit() {
    NudgeAllTaskbars();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Only Weather settings changed");
    LoadSettings();
    NotifyAllTaskbarInstances();
    RequestImmediateRefresh();
}

void Wh_ModBeforeUninit() {
    Wh_Log(L"Only Weather preparing to uninitialize...");
    {
        std::lock_guard<std::mutex> lock(g_fetchWakeMutex);
        g_uninitializing.store(true);
    }
    g_fetchWakeCv.notify_all();
    AbortActiveHttpRequests();

    if (g_workerThread && g_workerThread->joinable()) {
        g_workerThread->join();
    }
    g_workerThread.reset();

    RemoveAllInjectedElementsSync();
}

void Wh_ModUninit() {
    Wh_Log(L"Only Weather uninitializing...");
    {
        std::lock_guard<std::mutex> lock(g_fetchWakeMutex);
        g_uninitializing.store(true);
    }
    g_fetchWakeCv.notify_all();
    AbortActiveHttpRequests();

    if (g_workerThread && g_workerThread->joinable()) {
        g_workerThread->join();
    }
    g_workerThread.reset();
}

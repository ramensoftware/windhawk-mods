// ==WindhawkMod==
// @id              skyglass-live-weather
// @name            Skyglass — Live Weather Taskbar
// @name:ru-RU      Skyglass — живая погода на панели задач
// @description     A living sky in your taskbar: real-time weather, sun and moon behind your icons, and a beautiful forecast panel
// @description:ru-RU Живое небо в панели задач: погода в реальном времени, солнце и луна за значками и красивая панель прогноза
// @version         1.0.0
// @author          EvZem
// @github          https://github.com/EvZem1
// @include         explorer.exe
// @architecture    x86-64
// @license         MIT
// @compilerOptions -ld2d1 -ldwrite -ldcomp -ld3d11 -ldxgi -ldwmapi -lole32 -lruntimeobject -lwindowsapp -luser32 -lgdi32 -lpowrprof
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Skyglass — Live Weather Taskbar

Your taskbar becomes a window to the real sky outside.

![Forecast panel](https://raw.githubusercontent.com/EvZem1/skyglass/main/images/panel.png)

* **Weather capsule** on the taskbar: the sky as it is right now. The sun and
  the moon move along their real arcs, the moon shows its real phase, clouds
  drift, rain and snow fall. Temperature digits roll like a clock when they
  change.
* **Sky behind your icons**: the whole taskbar background follows the sky —
  dawn pink, day blue, sunset orange, night with stars. Rain, snow, fog,
  thunderstorms, hail, rainbows, auroras and meteor showers appear when they
  really happen. Text and icons stay readable.
* **Forecast panel** on click: feels-like, wind, humidity, pressure, UV,
  visibility, sunrise and sunset, hourly and 7-day forecast with animated
  icons. Keyboard: arrows, Page Up/Down, F5 to refresh, Esc to close.
* **Right-click the capsule** to refresh or to preview any effect for a minute.

![Effects on the taskbar: sunset, rain, snow, thunderstorm, aurora](https://raw.githubusercontent.com/EvZem1/skyglass/main/images/effects.png)

## Setup tips

* **Location.** "Automatic" uses the Windows location service. If it's off
  (Settings → Privacy & security → Location → "Let desktop apps access your
  location"), the capsule says "Set your city" — turn location on, or choose
  "City" in the mod settings and type a city name.
* **Capsule position.** The capsule sits at the left edge of the taskbar. If
  that place is taken (left-aligned icons, the Widgets button, elements of
  other mods), it moves to the free space next to the system tray. If there's
  no free space at all, it hides instead of covering your icons. "Capsule
  offset" sets the preferred distance from the left edge.
* **Another taskbar theme.** The sky is drawn on top of the taskbar background,
  so it replaces the look of background themes (for example, from Windows 11
  Taskbar Styler). To keep your theme, turn off "Sky behind icons" — the
  capsule stays, and its text color adapts to the background.
* **Battery.** By default the animation runs at 60 fps on AC power and 30 fps
  on battery. In Windows energy saver mode the sky behind the icons is hidden
  and only the capsule stays animated. Nothing is drawn while a fullscreen app
  covers the taskbar or the display is off.

## Compatibility

* **Windows 11** with the modern taskbar at the bottom of the screen, main
  monitor. Developed and tested on Windows 11 build 26300.
* **Does nothing** (safely) with a Windows 10 style taskbar (ExplorerPatcher,
  StartAllBack, "Windows 10 taskbar on Windows 11") and with a vertical taskbar
  (Vertical Taskbar mod). A taskbar at the top (Taskbar on top) isn't tested.
* **Tested together with:** Windows 11 Taskbar Styler, Taskbar Clock
  Customization, Taskbar System Info, Taskbar Dock Animation, Taskbar Volume
  Control, Taskbar Button Click.
* **Windows 11 Taskbar Styler themes.** Themes that hide the taskbar background
  (many dock themes) hide the sky too — the mod notices this and keeps only the
  capsule. With rounded or floating taskbar themes the sky stays rectangular;
  turn off "Sky behind icons" if you don't like it.
* **Windows over the taskbar.** Elements and child windows that other mods add
  to the taskbar are taken into account. Separate floating windows (some
  network or price meters) aren't — move the capsule with "Capsule offset".
* **TranslucentTB, RoundedTB:** the sky is drawn on top of the translucent
  effect and is cut along with a rounded taskbar.
* **Taskbar Weather** (another mod) shows the weather as text; Skyglass draws a
  sky. They can be used together; if both sit at the left edge, set "Capsule
  offset".
* No functions are hooked: the mod only reads the taskbar layout, so it doesn't
  interfere with mods that hook the taskbar code.

## Location, privacy and network

Coordinates are rounded to ~5 km (0.05°) before they leave your computer. No
API keys, no accounts. While the mod is enabled it makes these requests:

* [Open-Meteo](https://open-meteo.com) forecast (CC BY 4.0): sends the rounded
  coordinates. At start, every 10 minutes, after waking from sleep, on refresh
  (right-click menu or F5 in the panel), on a settings change and when the
  panel is opened with data older than 5 minutes; every 2 minutes while it
  fails. Always on — it's the weather itself.
* [NOAA SWPC](https://www.swpc.noaa.gov) geomagnetic Kp index (for auroras):
  sends nothing, a plain download. At most once an hour, together with a
  forecast request. Always on.
* [Open-Meteo](https://open-meteo.com) city search: sends the text of the
  "City" setting and the UI language. Only in "City" mode: at start, every 30
  minutes, on refresh, a settings change or waking from sleep.
* [BigDataCloud](https://www.bigdatacloud.com) city name: sends the rounded
  coordinates and the UI language. Only in "Automatic" mode with "Show city
  name" on, when the location changes. Turn off "Show city name" to stop it.

In "Automatic" mode the mod asks the Windows location service for the position
every 30 minutes, so Windows may show the location-in-use icon and list Windows
Explorer under recent location activity. Use "City" mode to avoid it.

The forecast is cached in the mod's storage folder so that the capsule shows
something right after Explorer starts.
## Languages and units

English and Russian, chosen from your Windows language by default. Units
(°C/°F, m/s · km/h · mph, mmHg · hPa · inHg) follow your region and can be
changed in the settings.

## Feedback

Bug reports and ideas: [github.com/EvZem1/skyglass/issues](https://github.com/EvZem1/skyglass/issues).

---

# Skyglass — живая погода на панели задач

Панель задач становится окном в настоящее небо: капсула погоды, небо за
значками (рассвет, день, закат, ночь со звёздами, дождь, снег, гроза, туман,
радуга, сияние, метеоры) и панель прогноза по клику. Правый клик по капсуле —
обновить погоду или показать любой эффект на минуту.

* **Место.** «Автоматически» — геолокация Windows (Параметры →
  Конфиденциальность и защита → Расположение → «Разрешить классическим
  приложениям доступ к расположению»). Если она выключена, капсула пишет
  «Укажите город» — включите геолокацию или выберите в настройках «Город».
* **Капсула** стоит у левого края, а если место занято (значки слева, кнопка
  виджетов, элементы других модов) — переезжает к области уведомлений. Места
  нет вовсе — прячется, а не закрывает значки.
* **Своя тема панели задач** (например, Windows 11 Taskbar Styler): небо
  рисуется поверх фона. Чтобы оставить тему, выключите «Небо за значками».
* **Батарея.** 60 к/с от сети, 30 от батареи; в режиме энергосбережения небо
  за значками скрыто, анимируется только капсула. Под полноэкранными
  приложениями и при выключенном экране ничего не рисуется.

Координаты округляются до ~5 км. Сервисы: Open-Meteo, NOAA SWPC, BigDataCloud.
Ошибки и идеи: [github.com/EvZem1/skyglass/issues](https://github.com/EvZem1/skyglass/issues).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- language: auto
  $name: Language
  $name:ru-RU: Язык
  $options:
  - auto: Same as Windows
  - en: English
  - ru: Русский
  $options:ru-RU:
  - auto: Как в Windows
  - en: English
  - ru: Русский
- locationMode: auto
  $name: Location
  $name:ru-RU: Местоположение
  $options:
  - auto: Automatic (Windows location)
  - city: City from the setting below
  $options:ru-RU:
  - auto: Автоматически (геолокация Windows)
  - city: Город из настройки ниже
- city: ""
  $name: City
  $name:ru-RU: Город
  $description: Used when Location is set to City, e.g. "Ho Chi Minh City" or "Москва"
  $description:ru-RU: Используется, если в «Местоположении» выбран город, например «Хошимин» или «Moscow»
- showCityName: true
  $name: Show city name
  $name:ru-RU: Показывать название города
  $description: For automatic location the name is looked up via BigDataCloud
  $description:ru-RU: При автоматическом месте название ищется через BigDataCloud
- temperatureUnit: auto
  $name: Temperature
  $name:ru-RU: Температура
  $options:
  - auto: By region
  - c: °C
  - f: °F
  $options:ru-RU:
  - auto: По региону
  - c: °C
  - f: °F
- windUnit: auto
  $name: Wind speed
  $name:ru-RU: Скорость ветра
  $options:
  - auto: By region
  - ms: m/s
  - kmh: km/h
  - mph: mph
  $options:ru-RU:
  - auto: По региону
  - ms: м/с
  - kmh: км/ч
  - mph: миль/ч
- pressureUnit: auto
  $name: Pressure
  $name:ru-RU: Давление
  $options:
  - auto: By region
  - mmhg: mmHg
  - hpa: hPa
  - inhg: inHg
  $options:ru-RU:
  - auto: По региону
  - mmhg: мм рт. ст.
  - hpa: гПа
  - inhg: дюймы рт. ст.
- skyBehindIcons: true
  $name: Sky behind icons
  $name:ru-RU: Небо за значками
  $description: Turn off if another mod themes the taskbar background
  $description:ru-RU: Выключите, если фон панели задач меняет другой мод
- capsuleOffset: 6
  $name: Capsule offset from the left edge (px)
  $name:ru-RU: Отступ капсулы от левого края (пикс.)
  $description: Preferred position. If that place is taken, the capsule moves to free space next to the system tray
  $description:ru-RU: Желаемое место. Если оно занято, капсула переезжает на свободное место у области уведомлений
- frameRateMode: auto
  $name: Animation frame rate
  $name:ru-RU: Частота анимации
  $description: In Windows energy saver mode the sky behind icons is hidden and only the capsule stays animated
  $description:ru-RU: В режиме энергосбережения Windows небо за значками скрывается, анимируется только капсула
  $options:
  - auto: 60 fps on power, 30 on battery
  - smooth: Always 60 fps
  - economy: Always 30 fps
  $options:ru-RU:
  - auto: 60 к/с от сети, 30 от батареи
  - smooth: Всегда 60 к/с
  - economy: Всегда 30 к/с
- debugLog: false
  $name: Debug log
  $name:ru-RU: Журнал отладки
  $description: Also writes skyglass.log to the mod storage folder, for bug reports
  $description:ru-RU: Дополнительно пишет skyglass.log в папку хранения мода — для сообщений об ошибках
*/
// ==/WindhawkModSettings==


#include <windhawk_utils.h>

#include <windows.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <d2d1_3.h>
#include <d2d1effects.h>
#include <dwrite_3.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <powrprof.h>
#include <windows.ui.composition.interop.h>

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Devices.Geolocation.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdarg>
#include <cstdio>
#include <ctime>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <vector>

using namespace winrt::Windows::UI::Xaml;
namespace wuc = winrt::Windows::UI::Composition;
namespace wf = winrt::Windows::Foundation;

// ============================================================================
// Log
// ============================================================================

static std::wstring g_storageDir;
static std::atomic<bool> g_debugLog{false};
static std::mutex g_logMutex;

static void LogMsg(const wchar_t* fmt, ...) {
    wchar_t buf[1024];
    va_list ap;
    va_start(ap, fmt);
    _vsnwprintf_s(buf, _countof(buf), _TRUNCATE, fmt, ap);
    va_end(ap);
    Wh_Log(L"%s", buf);
    if (!g_debugLog || g_storageDir.empty()) return;
    std::lock_guard lock(g_logMutex);
    std::wstring path = g_storageDir + L"\\skyglass.log";
    // Keep the log from growing forever: past 2 MB it moves to skyglass.old.log.
    WIN32_FILE_ATTRIBUTE_DATA fa{};
    if (GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fa) && (fa.nFileSizeHigh || fa.nFileSizeLow > 2 * 1024 * 1024))
        MoveFileExW(path.c_str(), (g_storageDir + L"\\skyglass.old.log").c_str(), MOVEFILE_REPLACE_EXISTING);
    FILE* f = nullptr;
    if (_wfopen_s(&f, path.c_str(), L"a, ccs=UTF-8") == 0 && f) {
        SYSTEMTIME st;
        GetLocalTime(&st);
        fwprintf(f, L"%02d:%02d:%02d.%03d [%lu] %s\n", st.wHour, st.wMinute, st.wSecond,
                 st.wMilliseconds, GetCurrentThreadId(), buf);
        fclose(f);
    }
}

#define LOG(...) LogMsg(__VA_ARGS__)


// No exception may escape: we are running inside Explorer.
template <typename F>
static bool Guard(const wchar_t* where, F&& fn) {
    try {
        fn();
        return true;
    } catch (winrt::hresult_error const& e) {
        LOG(L"%s: hresult %08X %s", where, (unsigned)e.code(), e.message().c_str());
    } catch (std::exception const& e) {
        LOG(L"%s: std::exception %S", where, e.what());
    } catch (...) {
        LOG(L"%s: unknown exception", where);
    }
    return false;
}

// ============================================================================
// Settings
// ============================================================================

struct Settings {
    std::wstring language = L"auto";
    std::wstring locationMode = L"auto";
    std::wstring city;
    bool showCityName = true;
    std::wstring temperatureUnit = L"auto";
    std::wstring windUnit = L"auto";
    std::wstring pressureUnit = L"auto";
    bool skyBehindIcons = true;
    int capsuleOffset = 6;
    int frameRate = 0;  // 0 = auto, based on the power source
    bool debugLog = false;
};

static Settings g_settings;
static std::mutex g_settingsMutex;
static std::atomic<bool> g_russian{false};

static std::wstring ReadStr(const wchar_t* name) {
    return WindhawkUtils::StringSetting::make(name).get();
}

static void LoadSettings() {
    Settings s;
    s.language = ReadStr(L"language");
    s.locationMode = ReadStr(L"locationMode");
    s.city = ReadStr(L"city");
    s.showCityName = Wh_GetIntSetting(L"showCityName") != 0;
    s.temperatureUnit = ReadStr(L"temperatureUnit");
    s.windUnit = ReadStr(L"windUnit");
    s.pressureUnit = ReadStr(L"pressureUnit");
    s.skyBehindIcons = Wh_GetIntSetting(L"skyBehindIcons") != 0;
    s.capsuleOffset = std::clamp(Wh_GetIntSetting(L"capsuleOffset"), 0, 400);
    // auto: 60 fps on AC power, 30 on battery; smooth: always 60; economy: always 30.
    auto fr = ReadStr(L"frameRateMode");
    s.frameRate = fr == L"smooth" ? 60 : fr == L"economy" ? 30 : 0;
    s.debugLog = Wh_GetIntSetting(L"debugLog") != 0;
    if (s.language.empty()) s.language = L"auto";
    if (s.locationMode.empty()) s.locationMode = L"auto";
    g_russian = s.language == L"ru" || (s.language != L"en" && PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_RUSSIAN);
    std::lock_guard lock(g_settingsMutex);
    g_settings = s;
    g_debugLog = s.debugLog || GetFileAttributesW((g_storageDir + L"\\debug.flag").c_str()) != INVALID_FILE_ATTRIBUTES;
}

// Debug switches: a dev-<name>.flag file in the mod's storage folder.
// Only when the debug log is enabled, so for regular users the mod doesn't
// check files on disk twice a second.
static bool DevFlag(const wchar_t* name) {
    if (!g_debugLog || g_storageDir.empty()) return false;
    return GetFileAttributesW((g_storageDir + L"\\dev-" + name + L".flag").c_str()) != INVALID_FILE_ATTRIBUTES;
}

static bool g_perfLog = false;  // frame timings to the log (dev-perf flag)

static Settings CurrentSettings() {
    std::lock_guard lock(g_settingsMutex);
    return g_settings;
}

// ============================================================================
// Language and units
// ============================================================================

// Computed in LoadSettings: the panel asks for every string, dozens of times
// per frame. "Same as Windows" follows the Windows display language only;
// anything other than Russian gets English.
static bool IsRussian() { return g_russian; }

static std::wstring RegionCountry() {
    wchar_t name[LOCALE_NAME_MAX_LENGTH]{};
    GetUserDefaultLocaleName(name, LOCALE_NAME_MAX_LENGTH);
    std::wstring s = name;
    auto dash = s.find(L'-');
    return dash == std::wstring::npos ? L"" : s.substr(dash + 1);
}

enum class TempUnit { C, F };
enum class WindUnit { Ms, Kmh, Mph };
enum class PressUnit { MmHg, HPa, InHg };

static TempUnit CurTempUnit() {
    auto s = CurrentSettings();
    if (s.temperatureUnit == L"c") return TempUnit::C;
    if (s.temperatureUnit == L"f") return TempUnit::F;
    auto c = RegionCountry();
    return (c == L"US" || c == L"LR" || c == L"MM" || c == L"BS" || c == L"KY" || c == L"PW") ? TempUnit::F : TempUnit::C;
}

static WindUnit CurWindUnit() {
    auto s = CurrentSettings();
    if (s.windUnit == L"ms") return WindUnit::Ms;
    if (s.windUnit == L"kmh") return WindUnit::Kmh;
    if (s.windUnit == L"mph") return WindUnit::Mph;
    auto c = RegionCountry();
    if (c == L"US" || c == L"GB") return WindUnit::Mph;
    if (c == L"RU" || c == L"BY" || c == L"KZ" || c == L"UA" || c == L"" ) return WindUnit::Ms;
    return IsRussian() ? WindUnit::Ms : WindUnit::Kmh;
}

static PressUnit CurPressUnit() {
    auto s = CurrentSettings();
    if (s.pressureUnit == L"mmhg") return PressUnit::MmHg;
    if (s.pressureUnit == L"hpa") return PressUnit::HPa;
    if (s.pressureUnit == L"inhg") return PressUnit::InHg;
    auto c = RegionCountry();
    if (c == L"US") return PressUnit::InHg;
    if (c == L"RU" || c == L"BY" || c == L"KZ" || c == L"UA") return PressUnit::MmHg;
    return IsRussian() ? PressUnit::MmHg : PressUnit::HPa;
}

// UI strings: [English, Russian]
enum StrId {
    S_FEELS, S_WIND, S_HUMIDITY, S_PRESSURE, S_UV, S_VISIBILITY, S_SUN, S_HOURLY, S_WEEK,
    S_NOW, S_TODAY, S_TOMORROW, S_UPDATED, S_NO_CONNECTION, S_LOADING, S_GUSTS, S_SUNSET,
    S_VERY_HUMID, S_DRY, S_COMFORT, S_POOR, S_MEDIUM, S_EXCELLENT, S_KM, S_REFRESH,
    S_SHOW_EFFECTS, S_REAL_WEATHER, S_PREVIEW, S_RAINBOW, S_AURORA, S_METEORS, S_HAIL, S_BLIZZARD,
    S_HERE, S_UV_LOW, S_UV_MOD, S_UV_HIGH, S_UV_VHIGH, S_UV_EXT, S_SETTINGS_HINT, S_SET_CITY,
    S_E_RAIN, S_E_SHOWER, S_E_THUNDER, S_E_HAIL, S_E_SNOW, S_E_BLIZZARD, S_E_FOG, S_E_RAINBOW,
    S_E_SUNSET, S_E_SUNRISE, S_E_NIGHT, S_E_AURORA, S_E_METEORS, S_COUNT
};

static const wchar_t* kStrings[S_COUNT][2] = {
    {L"Feels like", L"Ощущается как"},
    {L"Wind", L"Ветер"},
    {L"Humidity", L"Влажность"},
    {L"Pressure", L"Давление"},
    {L"UV index", L"УФ-индекс"},
    {L"Visibility", L"Видимость"},
    {L"Sun", L"Солнце"},
    {L"HOURLY FORECAST", L"ПОЧАСОВОЙ ПРОГНОЗ"},
    {L"7-DAY FORECAST", L"НА НЕДЕЛЮ"},
    {L"Now", L"Сейчас"},
    {L"Today", L"Сегодня"},
    {L"Tomorrow", L"Завтра"},
    {L"Updated at", L"Обновлено в"},
    {L"No connection", L"Нет связи"},
    {L"Loading…", L"Загрузка…"},
    {L"gusts", L"порывы"},
    {L"sunset", L"закат"},
    {L"Very humid", L"Очень влажно"},
    {L"Dry", L"Сухо"},
    {L"Comfortable", L"Комфортно"},
    {L"Poor", L"Плохая"},
    {L"Moderate", L"Средняя"},
    {L"Excellent", L"Отличная"},
    {L"km", L"км"},
    {L"Refresh weather", L"Обновить погоду"},
    {L"Preview effects (1 min)", L"Показать эффекты (на минуту)"},
    {L"Back to real weather", L"Вернуть настоящую погоду"},
    {L"Preview", L"Показ эффекта"},
    {L"Rainbow", L"Радуга"},
    {L"Northern lights", L"Северное сияние"},
    {L"Meteors", L"Метеоры"},
    {L"Hail", L"Град"},
    {L"Blizzard", L"Метель"},
    {L"Here", L"Здесь"},
    {L"low", L"низкий"},
    {L"moderate", L"умеренный"},
    {L"high", L"высокий"},
    {L"very high", L"очень высокий"},
    {L"extreme", L"экстремальный"},
    {L"Settings: Windhawk → Skyglass", L"Настройки: Windhawk → Skyglass"},
    {L"Set your city", L"Укажите город"},
    {L"Rain", L"Дождь"},
    {L"Downpour", L"Ливень"},
    {L"Thunderstorm", L"Гроза"},
    {L"Hail", L"Град"},
    {L"Snow", L"Снег"},
    {L"Blizzard", L"Метель"},
    {L"Fog", L"Туман"},
    {L"Rainbow", L"Радуга"},
    {L"Sunset", L"Закат"},
    {L"Sunrise", L"Рассвет"},
    {L"Starry night", L"Ночь со звёздами"},
    {L"Northern lights", L"Северное сияние"},
    {L"Meteors", L"Метеоры"},
};

static const wchar_t* T(StrId id) { return kStrings[id][IsRussian() ? 1 : 0]; }

// ============================================================================
// Sky: sun, moon, color (port of sky-core.js from SkyWidget)
// ============================================================================

static constexpr double PI = 3.14159265358979323846;
static constexpr double D2R = PI / 180.0;
static constexpr double HOUR_MS = 3600000.0;

static double Clamp01(double v) { return v < 0 ? 0 : v > 1 ? 1 : v; }
static double Smooth(double k) { return k * k * (3 - 2 * k); }

struct RGBf {
    double r = 0, g = 0, b = 0;
};
static RGBf Mix(RGBf a, RGBf b, double k) { return {a.r + (b.r - a.r) * k, a.g + (b.g - a.g) * k, a.b + (b.b - a.b) * k}; }
static D2D1_COLOR_F Col(RGBf c, double a = 1) { return D2D1::ColorF((float)(c.r / 255), (float)(c.g / 255), (float)(c.b / 255), (float)a); }
static D2D1_COLOR_F Col(int r, int g, int b, double a = 1) { return D2D1::ColorF(r / 255.f, g / 255.f, b / 255.f, (float)a); }

static const RGBf NIGHT{24, 31, 58}, DAWN{236, 176, 180}, DAYC{150, 198, 240}, DUSK{243, 168, 120};

// Milliseconds of UNIX time.
static double NowMs() {
    using namespace std::chrono;
    return (double)duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count();
}

// For animations and intervals: doesn't jump when Windows sets the clock back
// (otherwise the animation would freeze for the same number of seconds).
static double MonoMs() {
    using namespace std::chrono;
    return duration<double, std::milli>(steady_clock::now().time_since_epoch()).count();
}

struct SunTimes {
    bool polar = false;
    bool polarDay = false;
    double rise = 0, set = 0;  // ms
};

static SunTimes SunTimesAt(double nowMs, double lat, double lon) {
    const double R2D = 180.0 / PI;
    double jd = nowMs / 86400000.0 + 2440587.5;
    double n = std::round(jd - 2451545.0 + 0.0008 + lon / 360);
    double jStar = n + 0.0009 - lon / 360;
    double m = std::fmod(357.5291 + 0.98560028 * jStar, 360);
    double mr = m * D2R;
    double c = 1.9148 * std::sin(mr) + 0.02 * std::sin(2 * mr) + 0.0003 * std::sin(3 * mr);
    double lambda = std::fmod(m + c + 180 + 102.9372, 360);
    double lr = lambda * D2R;
    double jTransit = 2451545.0 + jStar + 0.0053 * std::sin(mr) - 0.0069 * std::sin(2 * lr);
    double sinDec = std::sin(lr) * std::sin(23.4397 * D2R);
    double cosDec = std::cos(std::asin(sinDec));
    double cosOmega = (std::sin(-0.833 * D2R) - std::sin(lat * D2R) * sinDec) / (std::cos(lat * D2R) * cosDec);
    SunTimes t;
    if (cosOmega >= 1) { t.polar = true; t.polarDay = false; return t; }
    if (cosOmega <= -1) { t.polar = true; t.polarDay = true; return t; }
    double omega = std::acos(cosOmega) * R2D;
    auto toMs = [](double j) { return (j - 2440587.5) * 86400000.0; };
    t.rise = toMs(jTransit - omega / 360);
    t.set = toMs(jTransit + omega / 360);
    return t;
}

struct SunEvent {
    bool valid = false;
    bool rise = false;
    double minutes = 0;  // negative = still ahead
};

static SunEvent NearestSunEvent(double nowMs, double lat, double lon) {
    auto t = SunTimesAt(nowMs, lat, lon);
    SunEvent e;
    if (t.polar) return e;
    double r = (nowMs - t.rise) / 60000.0, s = (nowMs - t.set) / 60000.0;
    e.valid = true;
    if (std::abs(r) < std::abs(s)) { e.rise = true; e.minutes = r; }
    else { e.rise = false; e.minutes = s; }
    return e;
}

static double SunElevation(double nowMs, double lat, double lon) {
    time_t secs = (time_t)(nowMs / 1000);
    tm g{};
    gmtime_s(&g, &secs);
    tm jan1{};
    jan1.tm_year = g.tm_year;
    jan1.tm_mday = 1;
    double yearStart = (double)_mkgmtime(&jan1) * 1000.0;
    double day = (nowMs - yearStart) / 86400000.0;
    double dec = -23.44 * std::cos(2 * PI * (day + 10) / 365) * D2R;
    double b = 2 * PI * (day - 81) / 364;
    double eotMin = 9.87 * std::sin(2 * b) - 7.53 * std::cos(b) - 1.5 * std::sin(b);
    double hour = (g.tm_hour + (g.tm_min + eotMin) / 60.0 + lon / 15 - 12) * 15 * D2R;
    return std::asin(std::sin(lat * D2R) * std::sin(dec) + std::cos(lat * D2R) * std::cos(dec) * std::cos(hour)) / D2R;
}

// Moon phase 0..1 (0 = new moon, 0.5 = full moon) from the Moon's elongation from
// the Sun: main terms of the lunar theory from Meeus, "Astronomical Algorithms", ch. 47.
// Checked against the new and full moons of 2026: the error is at most 6 minutes
// (the mean synodic month is off by up to 15 hours).
static double MoonPhase(double nowMs) {
    auto norm = [](double d) { d = std::fmod(d, 360.0); return d < 0 ? d + 360 : d; };
    auto sn = [](double d) { return std::sin(d * PI / 180); };
    double T = (nowMs / 86400000.0 + 2440587.5 - 2451545.0) / 36525;
    double D = norm(297.8501921 + 445267.1114034 * T), M = norm(357.5291092 + 35999.0502909 * T);
    double Mp = norm(134.9633964 + 477198.8675055 * T), F = norm(93.2720950 + 483202.0175233 * T);
    double sun = 280.46646 + 36000.76983 * T + (1.914602 - 0.004817 * T) * sn(M) + 0.019993 * sn(2 * M);
    double moon = 218.3164477 + 481267.88123421 * T + 6.288774 * sn(Mp) + 1.274027 * sn(2 * D - Mp) + 0.658314 * sn(2 * D) +
                  0.213618 * sn(2 * Mp) - 0.185116 * sn(M) - 0.114332 * sn(2 * F) + 0.058793 * sn(2 * D - 2 * Mp) +
                  0.057066 * sn(2 * D - M - Mp) + 0.053322 * sn(2 * D + Mp) + 0.045758 * sn(2 * D - M) -
                  0.040923 * sn(M - Mp) - 0.034720 * sn(D) - 0.030383 * sn(M + Mp);
    return norm(moon - sun) / 360;
}

struct Sky {
    bool night = true;
    RGBf color = NIGHT;
    double phase = 0;
    std::optional<double> sun, moon;  // 0 = sunrise, 1 = sunset
    double glow = 0;
    bool glowLeft = false;
    double stars = 0;
    SunEvent event;
    double sunrise = 0, sunset = 0;
};

static Sky SkyAt(double nowMs, double lat, double lon) {
    Sky s;
    s.phase = MoonPhase(nowMs);
    auto t = SunTimesAt(nowMs, lat, lon);
    if (t.polar) {
        s.night = !t.polarDay;
        s.color = s.night ? NIGHT : DAYC;
        if (s.night) s.moon = 0.5; else s.sun = 0.5;
        s.stars = s.night ? 1 : 0;
        return s;
    }
    double ms = nowMs, rise = t.rise, set = t.set;
    s.night = ms < rise || ms >= set;
    struct Stop { double at; RGBf c; };
    const Stop stops[] = {
        {rise - 0.9 * HOUR_MS, NIGHT}, {rise - 0.4 * HOUR_MS, {96, 82, 130}}, {rise, DAWN},
        {rise + 0.35 * HOUR_MS, {206, 200, 228}}, {rise + 0.8 * HOUR_MS, DAYC},
        {set - 0.8 * HOUR_MS, DAYC}, {set - 0.3 * HOUR_MS, {214, 186, 206}}, {set, DUSK},
        {set + 0.4 * HOUR_MS, {92, 72, 118}}, {set + 0.9 * HOUR_MS, NIGHT},
    };
    s.color = NIGHT;
    if (ms > stops[4].at && ms < stops[5].at) s.color = DAYC;
    for (int i = 1; i < 10; i++) {
        if (ms >= stops[i - 1].at && ms <= stops[i].at) {
            s.color = Mix(stops[i - 1].c, stops[i].c, Smooth((ms - stops[i - 1].at) / (stops[i].at - stops[i - 1].at)));
            break;
        }
    }
    double dayLen = set - rise;
    double moonLen = dayLen + ((24 * HOUR_MS - 2 * dayLen) * (1 - std::cos(2 * PI * s.phase))) / 2;
    double transit = (rise + set) / 2 + s.phase * 24 * HOUR_MS;
    double since = std::fmod(std::fmod(ms - (transit - moonLen / 2), 24 * HOUR_MS) + 48 * HOUR_MS, 24 * HOUR_MS);
    if (since > 12 * HOUR_MS + moonLen / 2) since -= 24 * HOUR_MS;
    auto nearE = [&](double e) { return Smooth(Clamp01(1 - std::abs(ms - e) / (0.75 * HOUR_MS))); };
    s.sun = (ms - rise) / dayLen;
    s.moon = since / moonLen;
    s.glow = std::max(nearE(rise), nearE(set));
    s.glowLeft = std::abs(ms - rise) < std::abs(ms - set);
    s.stars = s.night ? Clamp01((ms < rise ? rise - ms : ms - set) / (0.6 * HOUR_MS)) : 0;
    s.event = NearestSunEvent(nowMs, lat, lon);
    s.sunrise = rise;
    s.sunset = set;
    return s;
}

// ============================================================================
// Weather
// ============================================================================

struct SkyWeather {
    double cover = 0, rain = 0, snow = 0, fog = 0, haze = 0, wind = 0, windFrom = 270;
    bool drizzle = false, freezing = false, thunder = false, hail = false, blizzard = false, rainbow = false;
    double aurora = 0, meteors = 0;
    bool operator==(const SkyWeather& o) const {
        return std::abs(cover - o.cover) < 1e-6 && std::abs(rain - o.rain) < 1e-6 && std::abs(snow - o.snow) < 1e-6 &&
               std::abs(fog - o.fog) < 1e-6 && std::abs(haze - o.haze) < 1e-6 && std::abs(wind - o.wind) < 1e-6 &&
               std::abs(windFrom - o.windFrom) < 1e-6 && drizzle == o.drizzle && freezing == o.freezing &&
               thunder == o.thunder && hail == o.hail && blizzard == o.blizzard && rainbow == o.rainbow &&
               std::abs(aurora - o.aurora) < 1e-6 && std::abs(meteors - o.meteors) < 1e-6;
    }
};

// Same kind of weather? Same phenomena and nearly the same cloud cover: then the scene
// is adjusted on the fly; otherwise the old sky dissolves into the new one.
static bool SameKind(const SkyWeather& a, const SkyWeather& b) {
    auto flags = [](const SkyWeather& w) {
        return std::to_string(w.rain > 0) + std::to_string(w.drizzle) + std::to_string(w.snow > 0) +
               std::to_string(w.fog > 0) + std::to_string(w.haze > 0) + std::to_string(w.thunder) +
               std::to_string(w.hail) + std::to_string(w.blizzard) + std::to_string(w.freezing) +
               std::to_string(w.rainbow) + std::to_string(w.aurora > 0) + std::to_string(w.meteors > 0);
    };
    return flags(a) == flags(b) && std::abs(a.cover - b.cover) < 0.25 && std::abs(a.rain - b.rain) < 0.3 &&
           std::abs(a.snow - b.snow) < 0.3;
}

struct CurrentW {
    double temp = NAN, feels = NAN, humidity = NAN, pressure = NAN, wind = 0, gusts = 0, windFrom = 0, cloud = 0,
           visibility = 20000, uv = 0, precipitation = 0, rain = 0, showers = 0, snowfall = 0;
    int code = 0;
    bool isDay = true;
};

struct HourW {
    double t = 0, temp = 0;
    int code = 0, pop = -1;
    bool isDay = true;
};

struct DayW {
    double t = 0, max = 0, min = 0, sunrise = 0, sunset = 0, uv = 0;
    int code = 0, pop = -1;
};

struct Place {
    double lat = NAN, lon = NAN;
    std::wstring name;
    bool valid() const { return !std::isnan(lat) && !std::isnan(lon); }
};

struct WeatherData {
    bool valid = false;
    double fetchedAt = 0;
    Place place;
    CurrentW cur;
    std::vector<HourW> hourly;
    std::vector<DayW> daily;
    SkyWeather sky;
    double kp = 0;
    bool error = false;
    double utcOffset = NAN;  // the place's offset from UTC in seconds (from the Open-Meteo response)
    bool noPlace = false;  // place unknown (geolocation off, city not found)
    // Effect preview
    bool demo = false;
    double timeShiftMs = 0;
};

static SkyWeather WeatherFromCurrent(const CurrentW& c) {
    SkyWeather w;
    int code = c.code;
    w.cover = Clamp01(c.cloud / 100);
    w.wind = std::max(c.wind, c.gusts * 0.6);
    w.windFrom = c.windFrom;
    double rainMm = c.rain + c.showers;
    if (code == 45 || code == 48) w.fog = 1;
    if (code >= 51 && code <= 57) {
        w.drizzle = true;
        w.rain = (code == 51 || code == 56) ? 0.3 : code == 53 ? 0.5 : 0.75;
        w.freezing = code >= 56;
    }
    if ((code >= 61 && code <= 67) || (code >= 80 && code <= 82)) {
        double strength = (code == 61 || code == 66 || code == 80) ? 0.4 : (code == 63 || code == 81) ? 0.65 : 1;
        w.rain = std::max(strength, Clamp01(rainMm / 6));
        w.freezing = code == 66 || code == 67;
    }
    if ((code >= 71 && code <= 77) || code == 85 || code == 86) {
        w.snow = (code == 71 || code == 77 || code == 85) ? 0.4 : code == 73 ? 0.65 : 1;
    }
    if (code >= 95) {
        w.thunder = true;
        w.rain = std::max(w.rain, 0.75);
    }
    if (c.snowfall > 0 && rainMm > 0) {
        w.snow = std::max(w.snow, 0.4);
        w.rain = std::max(w.rain, 0.35);
    }
    if (!w.fog && !w.rain && !w.snow && c.visibility < 5000) w.haze = Clamp01((5000 - c.visibility) / 4000);
    w.hail = code == 96 || code == 99;
    w.blizzard = w.snow > 0 && w.wind >= 10;
    return w;
}

static double GeomagLat(double lat, double lon) {
    double pLat = 80.8 * D2R, pLon = -72.7 * D2R;
    return std::asin(std::sin(lat * D2R) * std::sin(pLat) + std::cos(lat * D2R) * std::cos(pLat) * std::cos(lon * D2R - pLon)) / D2R;
}

static double AuroraStrength(double kp, double lat, double lon) {
    double over = std::abs(GeomagLat(lat, lon)) - (66.5 - 2.05 * kp);
    return over < 0 ? 0 : Clamp01(0.25 + over / 6);
}

static double MeteorRate(double nowMs) {
    const double showers[6][4] = {{1, 3, 80, 0.6}, {4, 22, 18, 1.5}, {8, 12, 100, 2.5},
                                  {10, 21, 20, 2}, {11, 17, 15, 1.5}, {12, 14, 150, 1.5}};
    time_t secs = (time_t)(nowMs / 1000);
    tm g{};
    gmtime_s(&g, &secs);
    double zhr = 0;
    for (auto& sh : showers) {
        for (int dy = -1; dy <= 1; dy++) {
            tm p{};
            p.tm_year = g.tm_year + dy;
            p.tm_mon = (int)sh[0] - 1;
            p.tm_mday = (int)sh[1];
            double peak = (double)_mkgmtime(&p) * 1000.0;
            double days = (nowMs - peak) / 86400000.0;
            zhr += sh[2] * std::exp(-(days * days) / (2 * sh[3] * sh[3]));
        }
    }
    double perHour = zhr * 0.3;
    return perHour >= 1 ? perHour : 0;
}

static SkyWeather WithSkyEvents(SkyWeather w, double lat, double lon, double nowMs, double kp, double rainLastHour) {
    double elevation = SunElevation(nowMs, lat, lon);
    double open = (w.fog > 0 || w.cover >= 0.7) ? 0 : 1 - w.cover;
    w.rainbow = elevation > 0 && elevation < 42 && rainLastHour > 0 && w.rain < 0.5 && w.snow == 0 && w.cover < 0.85;
    w.aurora = AuroraStrength(kp, lat, lon) * open;
    w.meteors = MeteorRate(nowMs) * open;
    return w;
}

// Presets for "Preview effects".
static SkyWeather Preset(const std::wstring& name, int* code) {
    SkyWeather w;
    int c = 0;
    if (name == L"rain") { w.cover = 0.9; w.rain = 0.6; c = 63; }
    else if (name == L"shower") { w.cover = 1; w.rain = 1; w.wind = 8; c = 82; }
    else if (name == L"thunder") { w.cover = 1; w.rain = 0.8; w.thunder = true; w.wind = 6; c = 95; }
    else if (name == L"hail") { w.cover = 1; w.rain = 0.4; w.thunder = true; w.hail = true; w.wind = 4; c = 96; }
    else if (name == L"snow") { w.cover = 0.85; w.snow = 0.7; c = 73; }
    else if (name == L"blizzard") { w.cover = 1; w.snow = 0.8; w.wind = 14; w.blizzard = true; c = 75; }
    else if (name == L"fog") { w.cover = 0.6; w.fog = 1; c = 45; }
    else if (name == L"rainbow") { w.cover = 0.3; w.rainbow = true; c = 1; }
    else if (name == L"sunset" || name == L"sunrise") { w.cover = 0.35; c = 1; }
    else if (name == L"aurora") { w.aurora = 0.7; c = 0; }
    else if (name == L"meteors") { w.meteors = 900; c = 0; }
    if (code) *code = c;
    return w;
}

// WMO weather code labels: [short en, full en, short ru, full ru]
static const wchar_t* WmoText(int code, bool full) {
    struct E { int c; const wchar_t* s[4]; };
    static const E table[] = {
        {0, {L"Clear", L"Clear sky", L"Ясно", L"Ясно"}},
        {1, {L"Mostly clear", L"Mostly clear", L"Малооблачно", L"Преимущественно ясно"}},
        {2, {L"Partly cloudy", L"Partly cloudy", L"Облачно", L"Переменная облачность"}},
        {3, {L"Overcast", L"Overcast", L"Пасмурно", L"Пасмурно"}},
        {45, {L"Fog", L"Fog", L"Туман", L"Туман"}},
        {48, {L"Fog", L"Rime fog", L"Туман", L"Туман с изморозью"}},
        {51, {L"Drizzle", L"Light drizzle", L"Морось", L"Слабая морось"}},
        {53, {L"Drizzle", L"Drizzle", L"Морось", L"Морось"}},
        {55, {L"Drizzle", L"Heavy drizzle", L"Морось", L"Сильная морось"}},
        {56, {L"Icy drizzle", L"Freezing drizzle", L"Гололёд", L"Ледяная морось"}},
        {57, {L"Icy drizzle", L"Heavy freezing drizzle", L"Гололёд", L"Сильная ледяная морось"}},
        {61, {L"Light rain", L"Light rain", L"Дождик", L"Небольшой дождь"}},
        {63, {L"Rain", L"Rain", L"Дождь", L"Дождь"}},
        {65, {L"Heavy rain", L"Heavy rain", L"Ливень", L"Сильный дождь"}},
        {66, {L"Icy rain", L"Freezing rain", L"Гололёд", L"Ледяной дождь"}},
        {67, {L"Icy rain", L"Heavy freezing rain", L"Гололёд", L"Сильный ледяной дождь"}},
        {71, {L"Light snow", L"Light snow", L"Снежок", L"Небольшой снег"}},
        {73, {L"Snow", L"Snow", L"Снег", L"Снег"}},
        {75, {L"Heavy snow", L"Heavy snow", L"Снегопад", L"Сильный снег"}},
        {77, {L"Snow grains", L"Snow grains", L"Крупа", L"Снежная крупа"}},
        {80, {L"Showers", L"Light showers", L"Ливень", L"Небольшой ливень"}},
        {81, {L"Showers", L"Showers", L"Ливень", L"Ливень"}},
        {82, {L"Downpour", L"Violent showers", L"Ливень", L"Сильный ливень"}},
        {85, {L"Snow", L"Snow showers", L"Снег", L"Снежный заряд"}},
        {86, {L"Snowstorm", L"Heavy snow showers", L"Снегопад", L"Сильный снегопад"}},
        {95, {L"Thunderstorm", L"Thunderstorm", L"Гроза", L"Гроза"}},
        {96, {L"Storm, hail", L"Thunderstorm with hail", L"Гроза, град", L"Гроза с градом"}},
        {99, {L"Storm, hail", L"Severe storm with hail", L"Гроза, град", L"Сильная гроза с градом"}},
    };
    int idx = (IsRussian() ? 2 : 0) + (full ? 1 : 0);
    for (auto& e : table)
        if (e.c == code) return e.s[idx];
    return L"—";
}

enum class Icon { ClearDay, ClearNight, PartlyDay, PartlyNight, Cloudy, Fog, Drizzle, Rain, HeavyRain, Sleet, Snow, Thunder, Hail };

static Icon WmoIcon(int code, bool isDay) {
    if (code == 0) return isDay ? Icon::ClearDay : Icon::ClearNight;
    if (code == 1 || code == 2) return isDay ? Icon::PartlyDay : Icon::PartlyNight;
    if (code == 3) return Icon::Cloudy;
    if (code == 45 || code == 48) return Icon::Fog;
    if (code >= 51 && code <= 57) return Icon::Drizzle;
    if (code == 66 || code == 67) return Icon::Sleet;
    if (code == 65 || code == 82) return Icon::HeavyRain;
    if ((code >= 61 && code <= 64) || code == 80 || code == 81) return Icon::Rain;
    if ((code >= 71 && code <= 77) || code == 85 || code == 86) return Icon::Snow;
    if (code == 96 || code == 99) return Icon::Hail;
    if (code >= 95) return Icon::Thunder;
    return Icon::Cloudy;
}

static std::wstring WindDir(double deg) {
    static const wchar_t* ru[] = {L"С", L"ССВ", L"СВ", L"ВСВ", L"В", L"ВЮВ", L"ЮВ", L"ЮЮВ", L"Ю", L"ЮЮЗ", L"ЮЗ", L"ЗЮЗ", L"З", L"ЗСЗ", L"СЗ", L"ССЗ"};
    static const wchar_t* en[] = {L"N", L"NNE", L"NE", L"ENE", L"E", L"ESE", L"SE", L"SSE", L"S", L"SSW", L"SW", L"WSW", L"W", L"WNW", L"NW", L"NNW"};
    int i = ((int)std::lround(std::fmod(std::fmod(deg, 360) + 360, 360) / 22.5)) % 16;
    return IsRussian() ? ru[i] : en[i];
}

static const wchar_t* UvLabel(double uv) {
    if (uv < 3) return T(S_UV_LOW);
    if (uv < 6) return T(S_UV_MOD);
    if (uv < 8) return T(S_UV_HIGH);
    if (uv < 11) return T(S_UV_VHIGH);
    return T(S_UV_EXT);
}

// "+28°", "−3°", "0°" in the selected units.
static std::wstring FmtTemp(double c) {
    if (std::isnan(c)) return L"—°";
    double v = CurTempUnit() == TempUnit::F ? c * 9 / 5 + 32 : c;
    long r = std::lround(v);
    if (r == 0) return L"0°";
    wchar_t buf[16];
    swprintf_s(buf, L"%s%ld°", r > 0 ? L"+" : L"−", std::labs(r));
    return buf;
}

static std::wstring FmtWind(double ms, const wchar_t** unit) {
    auto u = CurWindUnit();
    double v = u == WindUnit::Ms ? ms : u == WindUnit::Kmh ? ms * 3.6 : ms * 2.23694;
    if (unit) *unit = u == WindUnit::Ms ? (IsRussian() ? L"м/с" : L"m/s") : u == WindUnit::Kmh ? (IsRussian() ? L"км/ч" : L"km/h") : (IsRussian() ? L"миль/ч" : L"mph");
    return std::to_wstring(std::lround(v));
}

static std::wstring FmtPressure(double hpa, const wchar_t** unit) {
    auto u = CurPressUnit();
    if (unit) *unit = u == PressUnit::MmHg ? (IsRussian() ? L"мм рт. ст." : L"mmHg") : u == PressUnit::HPa ? (IsRussian() ? L"гПа" : L"hPa") : (IsRussian() ? L"дюйм рт. ст." : L"inHg");
    if (std::isnan(hpa)) return L"—";
    if (u == PressUnit::MmHg) return std::to_wstring(std::lround(hpa * 0.750062));
    if (u == PressUnit::HPa) return std::to_wstring(std::lround(hpa));
    wchar_t b[16];
    swprintf_s(b, L"%.2f", hpa * 0.02953);
    return b;
}

// offSec: the place's UTC offset, so this is the city's time, not this PC's clock (the city in
// settings may be in another time zone). NAN = use the PC clock.
static tm LocalTm(double ms, double offSec) {
    tm l{};
    if (std::isnan(offSec)) {
        time_t s = (time_t)(ms / 1000);
        localtime_s(&l, &s);
    } else {
        time_t s = (time_t)(ms / 1000 + offSec);
        gmtime_s(&l, &s);
    }
    return l;
}

static std::wstring FmtTime(double ms, double offSec = NAN) {
    tm l = LocalTm(ms, offSec);
    wchar_t b[8];
    swprintf_s(b, L"%02d:%02d", l.tm_hour, l.tm_min);
    return b;
}

static const wchar_t* Weekday(double ms, double offSec) {
    tm l = LocalTm(ms, offSec);
    static const wchar_t* ru[] = {L"Вс", L"Пн", L"Вт", L"Ср", L"Чт", L"Пт", L"Сб"};
    static const wchar_t* en[] = {L"Sun", L"Mon", L"Tue", L"Wed", L"Thu", L"Fri", L"Sat"};
    return IsRussian() ? ru[l.tm_wday] : en[l.tm_wday];
}

static std::wstring DayName(double ms, int index, double offSec = NAN) {
    if (index == 0) return T(S_TODAY);
    if (index == 1) return T(S_TOMORROW);
    return Weekday(ms, offSec);
}

// 12-hour time format in the Windows settings (h rather than H).
static bool Uses12h() {
    static int v = -1;
    if (v < 0) {
        wchar_t f[80]{};
        GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_STIMEFORMAT, f, 80);
        v = wcschr(f, L'h') && !wcschr(f, L'H') ? 1 : 0;
    }
    return v == 1;
}

// Hour label in the hourly forecast: "22:00" (in English with the 12-hour Windows
// format, "10 PM"); at midnight it shows the weekday instead, so you can see
// where the next day starts.
static std::wstring HourLabel(double ms, double offSec, bool* newDay) {
    tm l = LocalTm(ms, offSec);
    *newDay = l.tm_hour == 0;
    if (*newDay) return Weekday(ms, offSec);
    wchar_t b[16];
    if (!IsRussian() && Uses12h()) swprintf_s(b, L"%d %s", (l.tm_hour + 11) % 12 + 1, l.tm_hour < 12 ? L"AM" : L"PM");
    else swprintf_s(b, L"%02d:00", l.tm_hour);
    return b;
}

static std::wstring Utf8ToWide(const char* s, size_t n) {
    if (!s || !n) return L"";
    int len = MultiByteToWideChar(CP_UTF8, 0, s, (int)n, nullptr, 0);
    std::wstring w(len, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s, (int)n, w.data(), len);
    return w;
}

static std::string WideToUtf8(const std::wstring& w) {
    if (w.empty()) return "";
    int len = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s(len, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), s.data(), len, nullptr, nullptr);
    return s;
}

static std::wstring UrlEncode(const std::wstring& w) {
    std::string s = WideToUtf8(w);
    std::wstring out;
    for (unsigned char c : s) {
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') out += (wchar_t)c;
        else {
            wchar_t b[4];
            swprintf_s(b, L"%%%02X", c);
            out += b;
        }
    }
    return out;
}

// Random number in [a, b). No thread_local: the mod gets unloaded while Explorer's
// threads live on (the mod's TLS destructors on foreign threads hang the unload).
static double Rnd(double a, double b) {
    static std::atomic<uint64_t> state{0x9E3779B97F4A7C15ull ^ (uint64_t)GetTickCount64()};
    uint64_t z = state.fetch_add(0x9E3779B97F4A7C15ull) + 0x9E3779B97F4A7C15ull;  // splitmix64
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    z ^= z >> 31;
    return a + (b - a) * ((z >> 11) * (1.0 / 9007199254740992.0));
}



// ============================================================================
// Data: place, weather, cache. Own thread; network via Wh_GetUrlContent.
// ============================================================================

using winrt::Windows::Data::Json::JsonArray;
using winrt::Windows::Data::Json::JsonObject;
using winrt::Windows::Data::Json::JsonValueType;

static std::mutex g_dataMutex;
static WeatherData g_data;                 // real weather
static std::atomic<uint32_t> g_dataVersion{0};
static std::condition_variable g_dataWake;
static std::atomic<bool> g_dataStop{false};
static std::atomic<bool> g_refreshRequested{false};
static std::atomic<bool> g_placeRefreshRequested{false};
[[clang::no_destroy]] static std::thread g_dataThread;  // no destructor at process exit (would call terminate)

// Effect preview (capsule menu): for one minute we substitute the weather and the sky time.
static std::wstring g_demoKind;
static double g_demoUntil = 0;

static std::string FetchUrl(const std::wstring& url, int* status = nullptr) {
    const WH_URL_CONTENT* c = Wh_GetUrlContent(url.c_str(), nullptr);
    if (!c) {
        if (status) *status = 0;
        return {};
    }
    std::string body = c->data ? std::string(c->data, c->length) : std::string();
    if (status) *status = c->statusCode;
    Wh_FreeUrlContent(c);
    return body;
}

static double Num(JsonObject const& o, const wchar_t* key, double def = NAN) {
    if (!o.HasKey(key)) return def;
    auto v = o.GetNamedValue(key);
    return v.ValueType() == JsonValueType::Number ? v.GetNumber() : def;
}

static double ArrNum(JsonArray const& a, uint32_t i, double def = NAN) {
    if (i >= a.Size()) return def;
    auto v = a.GetAt(i);
    return v.ValueType() == JsonValueType::Number ? v.GetNumber() : def;
}

static std::wstring ArrStr(JsonArray const& a, uint32_t i) {
    if (i >= a.Size()) return L"";
    auto v = a.GetAt(i);
    return v.ValueType() == JsonValueType::String ? std::wstring(v.GetString()) : L"";
}

// "2026-11-27T03:00" in the place's local time → UNIX ms.
static double ParseLocalIso(const std::wstring& s, double offsetSec) {
    int y = 0, mo = 0, d = 0, h = 0, mi = 0;
    if (swscanf_s(s.c_str(), L"%d-%d-%dT%d:%d", &y, &mo, &d, &h, &mi) < 3) return 0;
    tm t{};
    t.tm_year = y - 1900;
    t.tm_mon = mo - 1;
    t.tm_mday = d;
    t.tm_hour = h;
    t.tm_min = mi;
    return ((double)_mkgmtime(&t) - offsetSec) * 1000.0;
}

static double Round05(double v) { return std::round(v / 0.05) * 0.05; }

// The pending location request, so that unloading can cancel it instead of
// waiting up to 15 s for it.
static std::mutex g_geoOpMutex;
[[clang::no_destroy]] static winrt::Windows::Foundation::IAsyncInfo g_geoOp{nullptr};

static void CancelLocationRequest() {
    std::lock_guard lk(g_geoOpMutex);
    if (g_geoOp) Guard(L"cancel location", [] { g_geoOp.Cancel(); });
}

static std::optional<Place> WindowsLocation() {
    std::optional<Place> result;
    Guard(L"Geolocator", [&] {
        using namespace winrt::Windows::Devices::Geolocation;
        Geolocator g;
        g.DesiredAccuracy(PositionAccuracy::Default);
        auto op = g.GetGeopositionAsync(std::chrono::minutes(10), std::chrono::seconds(15));
        {
            std::lock_guard lk(g_geoOpMutex);
            g_geoOp = op;
        }
        struct Clear {
            ~Clear() {
                std::lock_guard lk(g_geoOpMutex);
                g_geoOp = nullptr;
            }
        } clear;
        if (g_dataStop) op.Cancel();
        auto pos = op.get();
        auto p = pos.Coordinate().Point().Position();
        Place pl;
        pl.lat = Round05(p.Latitude);
        pl.lon = Round05(p.Longitude);
        result = pl;
    });
    return result;
}

static std::wstring ReverseName(const Place& p) {
    std::wstring name;
    Guard(L"ReverseName", [&] {
        wchar_t url[300];
        swprintf_s(url, L"https://api.bigdatacloud.net/data/reverse-geocode-client?latitude=%.2f&longitude=%.2f&localityLanguage=%s",
                   p.lat, p.lon, IsRussian() ? L"ru" : L"en");
        auto body = FetchUrl(url);
        if (body.empty()) return;
        auto o = JsonObject::Parse(Utf8ToWide(body.data(), body.size()));
        for (auto key : {L"city", L"locality", L"principalSubdivision"}) {
            if (o.HasKey(key) && o.GetNamedValue(key).ValueType() == JsonValueType::String) {
                std::wstring v = o.GetNamedString(key).c_str();
                if (!v.empty()) { name = v; return; }
            }
        }
    });
    return name;
}

// notFound: the service answered, but there is no such city (as opposed to a network failure).
static std::optional<Place> GeocodeCity(const std::wstring& city, bool* notFound) {
    std::optional<Place> result;
    *notFound = false;
    Guard(L"GeocodeCity", [&] {
        std::wstring url = L"https://geocoding-api.open-meteo.com/v1/search?count=1&format=json&language=" +
                           std::wstring(IsRussian() ? L"ru" : L"en") + L"&name=" + UrlEncode(city);
        int status = 0;
        auto body = FetchUrl(url, &status);
        if (status != 200 || body.empty()) return;
        auto o = JsonObject::Parse(Utf8ToWide(body.data(), body.size()));
        *notFound = !o.HasKey(L"results") || o.GetNamedArray(L"results").Size() == 0;
        if (*notFound) return;
        auto arr = o.GetNamedArray(L"results");
        auto r = arr.GetObjectAt(0);
        Place p;
        p.lat = Round05(r.GetNamedNumber(L"latitude"));
        p.lon = Round05(r.GetNamedNumber(L"longitude"));
        p.name = r.GetNamedString(L"name").c_str();
        result = p;
    });
    return result;
}

// NAN = could not be fetched.
static double LatestKp() {
    double kp = NAN;
    Guard(L"Kp", [&] {
        auto body = FetchUrl(L"https://services.swpc.noaa.gov/products/noaa-planetary-k-index-forecast.json");
        if (body.empty()) return;
        auto arr = JsonArray::Parse(Utf8ToWide(body.data(), body.size()));
        double now = NowMs();
        for (uint32_t i = 0; i < arr.Size(); i++) {
            auto v = arr.GetAt(i);
            std::wstring tag;
            double val = NAN;
            if (v.ValueType() == JsonValueType::Object) {
                auto o = v.GetObject();
                if (o.HasKey(L"time_tag")) tag = o.GetNamedString(L"time_tag").c_str();
                val = Num(o, L"kp");
            } else if (v.ValueType() == JsonValueType::Array) {
                auto a = v.GetArray();
                tag = ArrStr(a, 0);
                if (a.Size() > 1) {
                    auto x = a.GetAt(1);
                    if (x.ValueType() == JsonValueType::String) val = _wtof(x.GetString().c_str());
                    else if (x.ValueType() == JsonValueType::Number) val = x.GetNumber();
                }
            }
            if (tag.size() >= 16) {
                for (auto& ch : tag) if (ch == L' ') ch = L'T';
                double at = ParseLocalIso(tag, 0);
                if (at <= now && !std::isnan(val)) kp = val;
            }
        }
    });
    return kp;
}

// Parse the Open-Meteo response into our data.
static bool ParseWeather(const std::string& body, const Place& place, double kp, WeatherData& out) {
    return Guard(L"ParseWeather", [&] {
        auto o = JsonObject::Parse(Utf8ToWide(body.data(), body.size()));
        double off = Num(o, L"utc_offset_seconds", 0);
        auto c = o.GetNamedObject(L"current");
        CurrentW cur;
        cur.temp = Num(c, L"temperature_2m");
        cur.feels = Num(c, L"apparent_temperature");
        cur.humidity = Num(c, L"relative_humidity_2m");
        cur.pressure = Num(c, L"pressure_msl");
        cur.wind = Num(c, L"wind_speed_10m", 0);
        cur.gusts = Num(c, L"wind_gusts_10m", 0);
        cur.windFrom = Num(c, L"wind_direction_10m", 270);
        cur.code = (int)Num(c, L"weather_code", 0);
        cur.isDay = Num(c, L"is_day", 1) != 0;
        cur.cloud = Num(c, L"cloud_cover", 0);
        cur.visibility = Num(c, L"visibility", 20000);
        cur.uv = Num(c, L"uv_index", 0);
        cur.precipitation = Num(c, L"precipitation", 0);
        cur.rain = Num(c, L"rain", 0);
        cur.showers = Num(c, L"showers", 0);
        cur.snowfall = Num(c, L"snowfall", 0);

        double rainLastHour = 0;
        if (o.HasKey(L"minutely_15")) {
            auto m = o.GetNamedObject(L"minutely_15");
            if (m.HasKey(L"precipitation")) {
                auto a = m.GetNamedArray(L"precipitation");
                for (uint32_t i = 0; i < a.Size(); i++) {
                    double v = ArrNum(a, i, 0);
                    if (!std::isnan(v)) rainLastHour += v;
                }
            }
        }

        std::vector<HourW> hours;
        if (o.HasKey(L"hourly")) {
            auto h = o.GetNamedObject(L"hourly");
            auto times = h.GetNamedArray(L"time");
            auto temps = h.GetNamedArray(L"temperature_2m");
            auto codes = h.GetNamedArray(L"weather_code");
            JsonArray pops = h.HasKey(L"precipitation_probability") ? h.GetNamedArray(L"precipitation_probability") : JsonArray();
            JsonArray days = h.HasKey(L"is_day") ? h.GetNamedArray(L"is_day") : JsonArray();
            for (uint32_t i = 0; i < times.Size(); i++) {
                HourW hw;
                hw.t = ParseLocalIso(ArrStr(times, i), off);
                hw.temp = ArrNum(temps, i);  // missing value → "—°", not 0°
                hw.code = (int)ArrNum(codes, i, 0);
                double p = ArrNum(pops, i, -1);
                hw.pop = std::isnan(p) ? -1 : (int)p;
                hw.isDay = ArrNum(days, i, 1) != 0;
                hours.push_back(hw);
            }
        }

        std::vector<DayW> dailyV;
        if (o.HasKey(L"daily")) {
            auto d = o.GetNamedObject(L"daily");
            auto times = d.GetNamedArray(L"time");
            auto codes = d.GetNamedArray(L"weather_code");
            auto mx = d.GetNamedArray(L"temperature_2m_max");
            auto mn = d.GetNamedArray(L"temperature_2m_min");
            auto sr = d.GetNamedArray(L"sunrise");
            auto ss = d.GetNamedArray(L"sunset");
            JsonArray uv = d.HasKey(L"uv_index_max") ? d.GetNamedArray(L"uv_index_max") : JsonArray();
            JsonArray pp = d.HasKey(L"precipitation_probability_max") ? d.GetNamedArray(L"precipitation_probability_max") : JsonArray();
            for (uint32_t i = 0; i < times.Size(); i++) {
                DayW dw;
                dw.t = ParseLocalIso(ArrStr(times, i) + L"T12:00", off);
                dw.code = (int)ArrNum(codes, i, 0);
                dw.max = ArrNum(mx, i, 0);
                dw.min = ArrNum(mn, i, 0);
                dw.sunrise = ParseLocalIso(ArrStr(sr, i), off);
                dw.sunset = ParseLocalIso(ArrStr(ss, i), off);
                double u = ArrNum(uv, i, 0);
                dw.uv = std::isnan(u) ? 0 : u;
                double p = ArrNum(pp, i, -1);
                dw.pop = std::isnan(p) ? -1 : (int)p;
                dailyV.push_back(dw);
            }
        }

        out.valid = true;
        out.place = place;
        out.cur = cur;
        out.hourly = std::move(hours);
        out.daily = std::move(dailyV);
        out.kp = kp;
        out.utcOffset = o.HasKey(L"utc_offset_seconds") ? off : NAN;
        out.sky = WithSkyEvents(WeatherFromCurrent(cur), place.lat, place.lon, NowMs(), kp, rainLastHour);
    });
}

static std::wstring StoragePath(const wchar_t* name) { return g_storageDir + L"\\" + name; }

static bool WriteFileText(const std::wstring& path, const std::string& s) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    DWORD w = 0;
    BOOL ok = WriteFile(h, s.data(), (DWORD)s.size(), &w, nullptr);
    CloseHandle(h);
    return ok && w == s.size();
}

static std::string ReadFileText(const std::wstring& path, FILETIME* modified = nullptr) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return {};
    LARGE_INTEGER size{};
    GetFileSizeEx(h, &size);
    std::string s((size_t)size.QuadPart, '\0');
    DWORD r = 0;
    ReadFile(h, s.data(), (DWORD)s.size(), &r, nullptr);
    if (modified) GetFileTime(h, nullptr, nullptr, modified);
    CloseHandle(h);
    s.resize(r);
    return s;
}

static double FileTimeToMs(FILETIME ft) {
    ULARGE_INTEGER u;
    u.LowPart = ft.dwLowDateTime;
    u.HighPart = ft.dwHighDateTime;
    return (double)(u.QuadPart - 116444736000000000ULL) / 10000.0;
}

static void SavePlace(const Place& p) {
    JsonObject o;
    o.SetNamedValue(L"lat", winrt::Windows::Data::Json::JsonValue::CreateNumberValue(p.lat));
    o.SetNamedValue(L"lon", winrt::Windows::Data::Json::JsonValue::CreateNumberValue(p.lon));
    o.SetNamedValue(L"name", winrt::Windows::Data::Json::JsonValue::CreateStringValue(p.name));
    WriteFileText(StoragePath(L"place.json"), WideToUtf8(o.Stringify().c_str()));
}

static std::optional<Place> LoadPlace() {
    std::optional<Place> r;
    Guard(L"LoadPlace", [&] {
        auto s = ReadFileText(StoragePath(L"place.json"));
        if (s.empty()) return;
        auto o = JsonObject::Parse(Utf8ToWide(s.data(), s.size()));
        Place p;
        p.lat = Round05(o.GetNamedNumber(L"lat"));  // older versions may have saved more precise values
        p.lon = Round05(o.GetNamedNumber(L"lon"));
        p.name = o.GetNamedString(L"name").c_str();
        r = p;
    });
    return r;
}

static void Publish(const WeatherData& d) {
    {
        std::lock_guard lock(g_dataMutex);
        g_data = d;
    }
    g_dataVersion++;
}

// Animation debugging (dev-cycle flag): every 12 seconds the temperature,
// weather type and readings change, to test digit and word transitions.
static bool g_devCycle = false;
static int DevCyclePhase() { return (int)(NowMs() / 12000) % 4; }

static void ApplyDevCycle(WeatherData& d) {
    int k = DevCyclePhase();
    static const double dt[4] = {0, 3.4, -2.6, 7.2};
    static const int codes[4] = {3, 61, 0, 95};
    d.cur.temp += dt[k];
    d.cur.feels += dt[k];
    d.cur.code = codes[k];
    d.cur.humidity = std::clamp(d.cur.humidity - k * 17, 5.0, 100.0);
    d.cur.wind += k * 2.6;
    d.cur.pressure += k * 4;
    if (d.hourly.size() > 1) d.hourly[1].temp += dt[k];
    for (auto& day : d.daily) { day.max += dt[k] * 0.5; day.min -= dt[k] * 0.3; }
    d.sky = WeatherFromCurrent(d.cur);
}

// Snapshot for drawing, with the substitution applied during an effect preview.
static WeatherData Snapshot() {
    WeatherData d;
    std::wstring demo;
    double until;
    {
        std::lock_guard lock(g_dataMutex);
        d = g_data;
        demo = g_demoKind;
        until = g_demoUntil;
    }
    double now = NowMs();
    // Midnight at the place or a cache from yesterday: "today" is the first day that hasn't ended yet.
    while (d.daily.size() > 1 && d.daily[0].t + 12 * HOUR_MS <= now) d.daily.erase(d.daily.begin());
    if (!demo.empty() && now < until && d.valid) {
        int code = 0;
        d.sky = Preset(demo, &code);
        d.cur.code = code;
        d.demo = true;
        auto t = SunTimesAt(now, d.place.lat, d.place.lon);
        double noon = t.polar ? now : (t.rise + t.set) / 2;
        double midnight = t.polar ? now : t.set + 5 * HOUR_MS;
        double shiftTo = 0;
        if (demo == L"sunset") shiftTo = t.set - 10 * 60000;
        else if (demo == L"sunrise") shiftTo = t.rise + 10 * 60000;
        else if (demo == L"rainbow") shiftTo = t.set - 2.5 * HOUR_MS;
        else if (demo == L"night" || demo == L"aurora" || demo == L"meteors") shiftTo = midnight;
        else if (demo == L"snow" || demo == L"fog" || demo == L"blizzard") shiftTo = noon;
        if (shiftTo != 0 && !t.polar) d.timeShiftMs = shiftTo - now;
    }
    if (g_devCycle && d.valid && !d.demo) ApplyDevCycle(d);
    return d;
}

static void StartDemo(const std::wstring& kind) {
    {
        std::lock_guard lock(g_dataMutex);
        g_demoKind = kind;
        g_demoUntil = NowMs() + 60000;
    }
    g_dataVersion++;
}

static void StopDemo() {
    {
        std::lock_guard lock(g_dataMutex);
        g_demoKind.clear();
        g_demoUntil = 0;
    }
    g_dataVersion++;
}

// Wake-up flags change under this mutex; otherwise notify could slip in
// between the condition check and the wait (+20 s to "Refresh" and to mod unload).
static std::mutex g_dataWakeMutex;

static void RequestRefresh(bool place) {
    {
        std::lock_guard lk(g_dataWakeMutex);
        if (place) g_placeRefreshRequested = true;
        g_refreshRequested = true;
    }
    g_dataWake.notify_all();
}

static const wchar_t* kCurrentFields =
    L"temperature_2m,apparent_temperature,relative_humidity_2m,is_day,weather_code,cloud_cover,precipitation,rain,"
    L"showers,snowfall,visibility,pressure_msl,wind_speed_10m,wind_direction_10m,wind_gusts_10m,uv_index";

// Weather older than this means "no connection", not yesterday's rain posing as current.
static constexpr double kStaleMs = 3 * HOUR_MS;

static void DataThread() {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    LOG(L"data thread started");
    Place place;
    if (auto p = LoadPlace()) place = *p;

    // Cache first: the capsule comes alive right after startup, before the network.
    if (place.valid()) {
        FILETIME ft{};
        auto body = ReadFileText(StoragePath(L"weather.json"), &ft);
        WeatherData d;
        if (!body.empty() && NowMs() - FileTimeToMs(ft) < kStaleMs && ParseWeather(body, place, 0, d)) {
            d.fetchedAt = FileTimeToMs(ft);
            Publish(d);
            LOG(L"cache loaded: %s %.1f°", place.name.c_str(), d.cur.temp);
        }
    }

    double lastPlace = 0, lastWeather = 0, lastLoop = NowMs(), kp = 0, lastKp = 0;
    bool noPlace = false;
    std::wstring lastMode, lastCity;
    int lastRu = -1;
    while (!g_dataStop) {
        // An exception escaping a thread function means std::terminate and an Explorer crash.
        Guard(L"DataThread", [&] {
            double now = NowMs();
            // Effect preview ended: bump the data version, otherwise the capsule and
            // sky keep showing the preview weather until the next download.
            bool demoEnded = false;
            {
                std::lock_guard lock(g_dataMutex);
                if (!g_demoKind.empty() && now >= g_demoUntil) { g_demoKind.clear(); demoEnded = true; }
            }
            if (demoEnded) g_dataVersion++;
            // Time jumped by more than 2 minutes: resumed from sleep, refresh everything.
            bool resumed = now - lastLoop > 120000;
            auto s = CurrentSettings();
            // Language changed: request the place name again in the new language.
            // At startup, judge by the cached name itself: Cyrillic with English
            // selected (or vice versa) means it was saved in the other language.
            int ru = IsRussian() ? 1 : 0;
            bool cyr = std::any_of(place.name.begin(), place.name.end(), [](wchar_t c) { return c >= 0x400 && c <= 0x4FF; });
            bool langChanged = lastRu != -1 ? ru != lastRu : (!place.name.empty() && cyr != (ru == 1));
            lastRu = ru;
            if (langChanged) place.name.clear();
            bool settingsChanged = s.locationMode != lastMode || s.city != lastCity || langChanged;
            lastMode = s.locationMode;
            lastCity = s.city;

            bool needPlace = !place.valid() || g_placeRefreshRequested || settingsChanged || resumed ||
                             now - lastPlace > (noPlace ? 2 : 30) * 60000;
            if (needPlace) {
                g_placeRefreshRequested = false;
                std::optional<Place> np;
                bool notFound = false;
                if (s.locationMode == L"city" && !s.city.empty()) {
                    np = GeocodeCity(s.city, &notFound);
                } else {
                    np = WindowsLocation();
                    if (np) {
                        bool same = place.valid() && std::abs(place.lat - np->lat) < 1e-6 && std::abs(place.lon - np->lon) < 1e-6;
                        if (same && !place.name.empty()) np->name = place.name;
                        else if (s.showCityName) np->name = ReverseName(*np);
                        if (!s.showCityName) np->name.clear();
                    }
                }
                if (np && np->valid()) {
                    bool moved = noPlace || !place.valid() || std::abs(place.lat - np->lat) > 1e-6 || std::abs(place.lon - np->lon) > 1e-6;
                    place = *np;
                    noPlace = false;
                    SavePlace(place);
                    if (moved) lastWeather = 0;
                    LOG(L"place: %.2f, %.2f %s", place.lat, place.lon, place.name.c_str());
                } else if (notFound || noPlace || !place.valid()) {
                    // No place: draw the sky for the center of the time zone, but don't show
                    // weather for a made-up point; ask the user to set a city instead.
                    TIME_ZONE_INFORMATION tz{};
                    GetTimeZoneInformation(&tz);
                    place = Place{};
                    place.lat = 25;
                    place.lon = -tz.Bias / 60.0 * 15;
                    noPlace = true;
                    WeatherData d;
                    d.place = place;
                    d.noPlace = true;
                    Publish(d);
                    LOG(L"no place (%s), sky by time zone", notFound ? L"city not found" : L"location unavailable");
                }
                lastPlace = NowMs();
            }
            if (g_dataStop) return;

            if (place.valid() && !noPlace && (g_refreshRequested || resumed || NowMs() - lastWeather > 10 * 60000)) {
                g_refreshRequested = false;
                wchar_t url[1200];
                swprintf_s(url,
                           L"https://api.open-meteo.com/v1/forecast?latitude=%.2f&longitude=%.2f&current=%s"
                           L"&hourly=temperature_2m,weather_code,precipitation_probability,is_day"
                           L"&daily=weather_code,temperature_2m_max,temperature_2m_min,sunrise,sunset,uv_index_max,precipitation_probability_max"
                           L"&minutely_15=precipitation&past_minutely_15=4&forecast_minutely_15=0"
                           L"&wind_speed_unit=ms&timezone=auto&forecast_days=7&forecast_hours=25",
                           place.lat, place.lon, kCurrentFields);
                int status = 0;
                auto body = FetchUrl(url, &status);
                if (g_dataStop) return;
                // The Kp index changes slowly: once an hour; on failure the previous value stays.
                if (NowMs() - lastKp > HOUR_MS) {
                    double k = LatestKp();
                    if (!std::isnan(k)) { kp = k; lastKp = NowMs(); }
                }
                WeatherData d;
                if (status == 200 && ParseWeather(body, place, kp, d)) {
                    d.fetchedAt = NowMs();
                    WriteFileText(StoragePath(L"weather.json"), body);
                    Publish(d);
                    LOG(L"weather: %.1f° code %d cover %.2f kp %.1f", d.cur.temp, d.cur.code, d.sky.cover, kp);
                    lastWeather = NowMs();
                } else {
                    LOG(L"weather fetch failed, status %d", status);
                    {
                        std::lock_guard lock(g_dataMutex);
                        g_data.error = true;
                        if (NowMs() - g_data.fetchedAt > kStaleMs) g_data.valid = false;
                    }
                    g_dataVersion++;
                    lastWeather = NowMs() - 8 * 60000;  // retry in 2 minutes
                }
            }
        });

        // After the network, not before: long requests must not look like waking from sleep.
        lastLoop = NowMs();
        std::unique_lock lk(g_dataWakeMutex);
        auto wake = [] { return g_dataStop.load() || g_refreshRequested.load(); };
        if (g_devCycle) {
            static int lastPhase = -1;
            g_dataWake.wait_for(lk, std::chrono::seconds(1), wake);
            if (DevCyclePhase() != lastPhase) {
                lastPhase = DevCyclePhase();
                g_dataVersion++;
            }
            continue;
        }
        g_dataWake.wait_for(lk, std::chrono::seconds(20), wake);
    }
    LOG(L"data thread stopped");
    winrt::uninit_apartment();
}

static void StartDataThread() {
    g_dataStop = false;
    g_devCycle = DevFlag(L"cycle");
    // Debug: effect preview at startup (dev-demo.txt file containing the effect name).
    if (!g_storageDir.empty()) {
        auto raw = ReadFileText(g_storageDir + L"\\dev-demo.txt", nullptr);
        while (!raw.empty() && (raw.back() == '\n' || raw.back() == '\r' || raw.back() == ' ')) raw.pop_back();
        if (!raw.empty()) StartDemo(Utf8ToWide(raw.data(), raw.size()));
    }
    g_dataThread = std::thread(DataThread);
}

static void StopDataThread() {
    {
        std::lock_guard lk(g_dataWakeMutex);
        g_dataStop = true;
    }
    g_dataWake.notify_all();
    CancelLocationRequest();
    if (g_dataThread.joinable()) g_dataThread.join();
}



// ============================================================================
// Graphics: Direct2D / DirectWrite
// ============================================================================

using winrt::com_ptr;

// The mingw headers lack these two interfaces, so we declare them as in the Windows SDK
// (windows.ui.composition.interop.h).
namespace SkyInterop {
MIDL_INTERFACE("FD04E6E3-FE0C-4C3C-AB19-A07601A576EE")
ICompositionDrawingSurfaceInterop : public ::IUnknown {
    virtual HRESULT STDMETHODCALLTYPE BeginDraw(const RECT* updateRect, REFIID iid, void** updateObject, POINT* updateOffset) = 0;
    virtual HRESULT STDMETHODCALLTYPE EndDraw() = 0;
    virtual HRESULT STDMETHODCALLTYPE Resize(SIZE sizePixels) = 0;
    virtual HRESULT STDMETHODCALLTYPE Scroll(const RECT* scrollRect, const RECT* clipRect, int offsetX, int offsetY) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResumeDraw() = 0;
    virtual HRESULT STDMETHODCALLTYPE SuspendDraw() = 0;
};
MIDL_INTERFACE("A116FF71-F8BF-4C8A-9C98-70779A32A9C8")
ICompositionGraphicsDeviceInterop : public ::IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetRenderingDevice(::IUnknown** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetRenderingDevice(::IUnknown* value) = 0;
};
}  // namespace SkyInterop
__CRT_UUID_DECL(SkyInterop::ICompositionDrawingSurfaceInterop, 0xFD04E6E3, 0xFE0C, 0x4C3C, 0xAB, 0x19, 0xA0, 0x76, 0x01, 0xA5, 0x76, 0xEE)
__CRT_UUID_DECL(SkyInterop::ICompositionGraphicsDeviceInterop, 0xA116FF71, 0xF8BF, 0x4C8A, 0x9C, 0x98, 0x70, 0x77, 0x9A, 0x32, 0xA9, 0xC8)

// Shared objects: no destructors (DLL destructors run under the loader lock,
// where releasing D2D factories hung the Windhawk engine). They are released
// explicitly in Wh_ModUninit after all threads are joined (ReleaseSharedGraphics).
[[clang::no_destroy]] static com_ptr<ID2D1Factory1> g_d2dFactory;
[[clang::no_destroy]] static com_ptr<IDWriteFactory> g_dwFactory;
static std::mutex g_factoryMutex;

static bool EnsureFactories() {
    std::lock_guard lock(g_factoryMutex);
    if (g_d2dFactory && g_dwFactory) return true;
    D2D1_FACTORY_OPTIONS fo{};
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, __uuidof(ID2D1Factory1), &fo, g_d2dFactory.put_void()))) return false;
    if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), reinterpret_cast<::IUnknown**>(g_dwFactory.put())))) return false;
    return true;
}

// Cache of gradient stop collections. Each collection is a GPU texture;
// creating them every frame is expensive. Colors are rounded to 1/255, positions
// to 1/1000, so smoothly changing opacity yields only a few variants.
struct GradientCache {
    std::mutex m;
    std::map<std::pair<ID2D1Device*, std::vector<int>>, com_ptr<ID2D1GradientStopCollection>> sets;
    std::map<ID2D1Device*, com_ptr<ID2D1Device>> keep;  // the device stays alive while its collections are in the cache
};
[[clang::no_destroy]] static GradientCache g_gradCache;
static std::atomic<int> g_gradientCount{0};  // how many collections were created (for load measurements)

static void DropGradients(ID2D1Device* dev) {
    if (!dev) return;
    std::lock_guard lock(g_gradCache.m);
    std::erase_if(g_gradCache.sets, [&](auto& e) { return e.first.first == dev; });
    g_gradCache.keep.erase(dev);
}

static com_ptr<ID2D1GradientStopCollection> GradientStops(ID2D1DeviceContext* dc, std::initializer_list<D2D1_GRADIENT_STOP> stops) {
    com_ptr<ID2D1Device> dev;
    dc->GetDevice(dev.put());
    std::vector<int> key;
    key.reserve(stops.size() * 5);
    auto q = [](float v) { return (int)std::lround(std::clamp(v, 0.f, 1.f) * 255); };
    for (auto& s : stops) {
        key.push_back((int)std::lround(s.position * 1000));
        key.push_back(q(s.color.r));
        key.push_back(q(s.color.g));
        key.push_back(q(s.color.b));
        key.push_back(q(s.color.a));
    }
    std::lock_guard lock(g_gradCache.m);
    auto k = std::make_pair(dev.get(), std::move(key));
    auto it = g_gradCache.sets.find(k);
    if (it != g_gradCache.sets.end()) return it->second;
    if (g_gradCache.sets.size() > 600) {
        // Overflow (e.g. a long opacity animation): start over.
        g_gradCache.sets.clear();
        g_gradCache.keep.clear();
    }
    // Build the collection from the rounded values so it matches the key.
    std::vector<D2D1_GRADIENT_STOP> v;
    for (size_t i = 0; i < k.second.size(); i += 5)
        v.push_back({k.second[i] / 1000.f, D2D1::ColorF(k.second[i + 1] / 255.f, k.second[i + 2] / 255.f, k.second[i + 3] / 255.f, k.second[i + 4] / 255.f)});
    com_ptr<ID2D1GradientStopCollection> sc;
    dc->CreateGradientStopCollection(v.data(), (UINT32)v.size(), sc.put());
    if (!sc) return nullptr;  // don't cache a failure
    g_gradientCount++;
    g_gradCache.keep[dev.get()] = dev;
    g_gradCache.sets[k] = sc;
    return sc;
}

// Device per render thread: D3D11 → D2D. Sprite bitmaps live on it.
struct Gfx {
    com_ptr<ID3D11Device> d3d;
    com_ptr<ID2D1Device> d2d;
    com_ptr<ID2D1DeviceContext> dc;  // for preparing sprites
    std::map<uint32_t, com_ptr<ID2D1Bitmap1>> discs;
    std::map<std::wstring, com_ptr<IDWriteTextFormat>> formats;

    // On failure everything is reset: a half-created device (d2d present, dc missing)
    // would pass the "device exists" check and crash rendering.
    bool Create() {
        Reset();
        if (!CreateInner()) { Reset(); return false; }
        return true;
    }

    bool CreateInner() {
        if (!EnsureFactories()) return false;
        UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
        D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0};
        HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags, levels, 4, D3D11_SDK_VERSION, d3d.put(), nullptr, nullptr);
        if (FAILED(hr)) hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, flags, levels, 4, D3D11_SDK_VERSION, d3d.put(), nullptr, nullptr);
        if (FAILED(hr)) { LOG(L"D3D11CreateDevice failed %08X", (unsigned)hr); return false; }
        auto dxgi = d3d.as<IDXGIDevice>();
        {
            com_ptr<IDXGIAdapter> ad;
            DXGI_ADAPTER_DESC desc{};
            if (SUCCEEDED(dxgi->GetAdapter(ad.put())) && SUCCEEDED(ad->GetDesc(&desc)))
                LOG(L"gfx: adapter %s (feature level %X)", desc.Description, (unsigned)d3d->GetFeatureLevel());
        }
        hr = g_d2dFactory->CreateDevice(dxgi.get(), d2d.put());
        if (FAILED(hr)) { LOG(L"CreateDevice(D2D) failed %08X", (unsigned)hr); return false; }
        hr = d2d->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, dc.put());
        if (FAILED(hr)) return false;
        discs.clear();
        return true;
    }

    void Reset() {
        DropGradients(d2d.get());
        discs.clear();
        dc = nullptr;
        d2d = nullptr;
        d3d = nullptr;
    }

    // Soft 64×64 disc (like softDisc in SkyWidget): clouds, fog, light.
    ID2D1Bitmap1* Disc(int r, int g, int b, bool sharp = false) {
        uint32_t key = (r << 16) | (g << 8) | b | (sharp ? 0x1000000u : 0);
        auto it = discs.find(key);
        if (it != discs.end()) return it->second.get();
        com_ptr<ID2D1Bitmap1> bmp;
        D2D1_BITMAP_PROPERTIES1 bp = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        if (FAILED(dc->CreateBitmap(D2D1::SizeU(64, 64), nullptr, 0, &bp, bmp.put()))) return nullptr;
        com_ptr<ID2D1Image> old;
        dc->GetTarget(old.put());
        dc->SetTarget(bmp.get());
        dc->BeginDraw();
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        D2D1_GRADIENT_STOP st[3] = {{0, Col(r, g, b, 1)}, {sharp ? 0.7f : 0.45f, Col(r, g, b, sharp ? 0.9 : 0.75)}, {1, Col(r, g, b, 0)}};
        com_ptr<ID2D1GradientStopCollection> sc;
        dc->CreateGradientStopCollection(st, 3, sc.put());
        com_ptr<ID2D1RadialGradientBrush> br;
        dc->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties(D2D1::Point2F(32, 32), D2D1::Point2F(0, 0), 32, 32), sc.get(), br.put());
        dc->FillRectangle(D2D1::RectF(0, 0, 64, 64), br.get());
        dc->EndDraw();
        dc->SetTarget(old.get());
        discs[key] = bmp;
        return bmp.get();
    }

    IDWriteTextFormat* Format(const wchar_t* family, float size, DWRITE_FONT_WEIGHT w = DWRITE_FONT_WEIGHT_NORMAL) {
        wchar_t key[128];
        swprintf_s(key, L"%s|%.2f|%d", family, size, (int)w);
        auto it = formats.find(key);
        if (it != formats.end()) return it->second.get();
        com_ptr<IDWriteTextFormat> f;
        if (FAILED(g_dwFactory->CreateTextFormat(family, nullptr, w, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size, L"", f.put()))) {
            g_dwFactory->CreateTextFormat(L"Segoe UI", nullptr, w, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size, L"", f.put());
        }
        if (!f) return nullptr;  // text is skipped (CreateTextLayout fails on a null format)
        f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        formats[key] = f;
        return f.get();
    }
};

// Text: layout and metrics.
static com_ptr<IDWriteTextLayout> Layout(IDWriteTextFormat* f, const std::wstring& s, float maxW = 4000, float maxH = 400) {
    com_ptr<IDWriteTextLayout> l;
    g_dwFactory->CreateTextLayout(s.c_str(), (UINT32)s.size(), f, maxW, maxH, l.put());
    return l;
}


// Equal-width digits (like font-variant-numeric: tabular-nums).
static void Tabular(IDWriteTextLayout* l) {
    com_ptr<IDWriteTypography> t;
    if (SUCCEEDED(g_dwFactory->CreateTypography(t.put()))) {
        t->AddFontFeature({DWRITE_FONT_FEATURE_TAG_TABULAR_FIGURES, 1});
        l->SetTypography(t.get(), {0, 0xFFFF});
    }
}

struct Brushes {
    com_ptr<ID2D1SolidColorBrush> solid;
    ID2D1SolidColorBrush* Get(ID2D1DeviceContext* dc, D2D1_COLOR_F c) {
        if (!solid) dc->CreateSolidColorBrush(c, solid.put());
        else solid->SetColor(c);
        if (solid) solid->SetOpacity(1);
        return solid.get();
    }
};

// Text caches: string layouts and glyph positions. Text is drawn every frame but
// rarely changes. Each render thread has its own cache (DirectWrite layouts aren't
// thread-safe). Not thread_local: the taskbar thread isn't ours and outlives the
// mod unload, so ClearTextCaches() clears the caches on unload.
using TextKey = std::tuple<IDWriteTextFormat*, std::wstring, bool>;
struct TextCaches {
    std::map<TextKey, com_ptr<IDWriteTextLayout>> layouts;
    std::map<TextKey, std::vector<std::pair<float, float>>> boxes;
    std::map<std::tuple<IDWriteTextFormat*, std::wstring, float>, com_ptr<IDWriteTextLayout>> trimmed;  // with "…"
};
static std::mutex g_textCacheMutex;
[[clang::no_destroy]] static std::map<DWORD, std::unique_ptr<TextCaches>> g_textCaches;

static TextCaches& MyTextCaches() {
    std::lock_guard lock(g_textCacheMutex);
    auto& p = g_textCaches[GetCurrentThreadId()];
    if (!p) p = std::make_unique<TextCaches>();
    return *p;
}

// Caches of the current thread; freed on that same thread (on mod unload).
static void ClearTextCaches() {
    std::unique_ptr<TextCaches> mine;
    {
        std::lock_guard lock(g_textCacheMutex);
        auto it = g_textCaches.find(GetCurrentThreadId());
        if (it == g_textCaches.end()) return;
        mine = std::move(it->second);
        g_textCaches.erase(it);
    }
}



static IDWriteTextLayout* CachedLayout(IDWriteTextFormat* f, const std::wstring& s, bool tabular) {
    auto& cache = MyTextCaches().layouts;
    auto key = std::make_tuple(f, s, tabular);
    auto it = cache.find(key);
    if (it != cache.end()) return it->second.get();
    if (cache.size() > 1500) cache.clear();
    auto l = Layout(f, s);
    if (!l) return nullptr;
    if (tabular) Tabular(l.get());
    return (cache[key] = l).get();
}

static void DrawTextAt(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* br, IDWriteTextFormat* f, const std::wstring& s, float x, float y,
                       D2D1_COLOR_F c, bool tabular = false) {
    auto l = CachedLayout(f, s, tabular);
    if (!l || !br) return;
    br->SetColor(c);
    dc->DrawTextLayout(D2D1::Point2F(x, y), l, br, D2D1_DRAW_TEXT_OPTIONS_NONE);
}

static com_ptr<ID2D1LinearGradientBrush> LinearBrush(ID2D1DeviceContext* dc, D2D1_POINT_2F a, D2D1_POINT_2F b,
                                                     std::initializer_list<D2D1_GRADIENT_STOP> stops) {
    auto sc = GradientStops(dc, stops);
    com_ptr<ID2D1LinearGradientBrush> br;
    dc->CreateLinearGradientBrush(D2D1::LinearGradientBrushProperties(a, b), sc.get(), br.put());
    return br;
}

static com_ptr<ID2D1RadialGradientBrush> RadialBrush(ID2D1DeviceContext* dc, D2D1_POINT_2F c, float rx, float ry,
                                                     std::initializer_list<D2D1_GRADIENT_STOP> stops) {
    auto sc = GradientStops(dc, stops);
    com_ptr<ID2D1RadialGradientBrush> br;
    dc->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties(c, D2D1::Point2F(0, 0), rx, ry), sc.get(), br.put());
    return br;
}

static void FillCircle(ID2D1DeviceContext* dc, ID2D1Brush* br, float x, float y, float r) {
    if (!br) return;
    dc->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, y), r, r), br);
}

// Moon in today's phase (like the 40×40 SVG in SkyWidget): the lit part of the disc
// r=16 is the outer half-arc + terminator. angle: where the lit edge points
// (toward the sun), in radians; 0 = right.
static com_ptr<ID2D1PathGeometry> MoonGeometry(double p) {
    com_ptr<ID2D1PathGeometry> g;
    com_ptr<ID2D1GeometrySink> s;
    if (FAILED(g_d2dFactory->CreatePathGeometry(g.put())) || FAILED(g->Open(s.put()))) return nullptr;
    double k = std::cos(2 * PI * p);
    bool waxing = p < 0.5;
    float rx = (float)std::max(0.01, std::abs(k) * 16);
    bool outerCW = waxing;  // SVG sweep=1 → clockwise
    bool innerCW = waxing ? (k <= 0) : (k > 0);
    s->BeginFigure(D2D1::Point2F(20, 4), D2D1_FIGURE_BEGIN_FILLED);
    s->AddArc(D2D1::ArcSegment(D2D1::Point2F(20, 36), D2D1::SizeF(16, 16), 0,
                               outerCW ? D2D1_SWEEP_DIRECTION_CLOCKWISE : D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
    s->AddArc(D2D1::ArcSegment(D2D1::Point2F(20, 4), D2D1::SizeF(rx, 16), 0,
                               innerCW ? D2D1_SWEEP_DIRECTION_CLOCKWISE : D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
    s->EndFigure(D2D1_FIGURE_END_CLOSED);
    s->Close();
    return g;
}

static void DrawMoon(ID2D1DeviceContext* dc, Brushes& b, float cx, float cy, float size, double phase, float alpha, float angle) {
    if (alpha <= 0.01f) return;
    float k = size / 40;
    D2D1_MATRIX_3X2_F prev;
    dc->GetTransform(&prev);
    // The lit edge of a waxing moon faces right (0), of a waning one left (π).
    float base = phase < 0.5 ? 0.f : (float)PI;
    float rot = (angle - base) * 180.f / (float)PI;
    dc->SetTransform(D2D1::Matrix3x2F::Translation(-20, -20) * D2D1::Matrix3x2F::Rotation(rot) *
                     D2D1::Matrix3x2F::Scale(k, k) * D2D1::Matrix3x2F::Translation(cx, cy) * prev);
    auto br = b.Get(dc, Col(239, 238, 226, alpha * 0.14));
    auto geo = MoonGeometry(phase);
    if (!br || !geo) {
        dc->SetTransform(prev);
        return;
    }
    FillCircle(dc, br, 20, 20, 19);
    br->SetColor(Col(239, 238, 226, alpha * 0.12));
    FillCircle(dc, br, 20, 20, 16);
    br->SetColor(Col(239, 238, 226, alpha));
    dc->FillGeometry(geo.get(), br);
    // Craters only on the lit part.
    dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), geo.get()), nullptr);
    br->SetColor(Col(201, 198, 178, alpha));
    FillCircle(dc, br, 14, 15, 3.2f);
    FillCircle(dc, br, 25, 24, 2.4f);
    FillCircle(dc, br, 17, 27, 1.6f);
    dc->PopLayer();
    dc->SetTransform(prev);
}

static void DrawSun(ID2D1DeviceContext* dc, Gfx& gfx, Brushes& b, float x, float y, float r, RGBf c, float alpha, float glowPx) {
    if (alpha <= 0.01f) return;
    // Glow: a soft disc (instead of box-shadow / shadowBlur).
    auto disc = gfx.Disc((int)c.r, (int)c.g, (int)c.b);
    float g = r + glowPx * 1.6f;
    dc->DrawBitmap(disc, D2D1::RectF(x - g, y - g, x + g, y + g), alpha * 0.55f, D2D1_INTERPOLATION_MODE_LINEAR);
    auto br = RadialBrush(dc, D2D1::Point2F(x - r * 0.25f, y - r * 0.3f), r * 1.4f, r * 1.4f,
                          {{0, Col(Mix(c, {255, 255, 235}, 0.45), alpha)}, {1, Col(c, alpha)}});
    FillCircle(dc, br.get(), x, y, r);
}



// ============================================================================
// Sky scenes (port of scene.js / band-scene.js from SkyWidget to Direct2D)
// ============================================================================

// CLSID_D2D1GaussianBlur (not linked in mingw)
static const CLSID kGaussianBlur = {0x1feb6d69, 0x2fe6, 0x4ac9, {0x8c, 0x58, 0x1d, 0x7f, 0x93, 0xe7, 0xa6, 0xa5}};

static void Blit(ID2D1DeviceContext* dc, ID2D1Bitmap* bmp, float l, float t, float r, float b, float opacity) {
    if (!bmp || opacity <= 0.003f) return;
    D2D1_RECT_F rc = D2D1::RectF(l, t, r, b);
    dc->DrawBitmap(bmp, &rc, std::min(1.f, opacity), D2D1_INTERPOLATION_MODE_LINEAR, nullptr, nullptr);
}

static void FillRectC(ID2D1DeviceContext* dc, Brushes& b, float l, float t, float r, float bt, D2D1_COLOR_F c) {
    D2D1_RECT_F rc = D2D1::RectF(l, t, r, bt);
    dc->FillRectangle(&rc, b.Get(dc, c));
}

static ID2D1StrokeStyle* RoundStroke(bool dashed);  // 07-panel.cpp, shared and released on unload

static void FillRectBrush(ID2D1DeviceContext* dc, ID2D1Brush* br, float l, float t, float r, float b) {
    if (!br) return;  // brush creation failed (device lost, out of memory): skip, don't crash
    D2D1_RECT_F rc = D2D1::RectF(l, t, r, b);
    dc->FillRectangle(&rc, br);
}

// The aurora "glow" band and other sprites drawn once per device.
struct SceneSprites {
    com_ptr<ID2D1Bitmap1> auroraGreen, auroraRed, rainbow;
    float rainbowW = 0, rainbowH = 0, rainbowDpr = 0;
    bool rainbowLeft = false;
    std::map<uint32_t, com_ptr<ID2D1Bitmap1>> streaks;

    static com_ptr<ID2D1Bitmap1> Target(ID2D1DeviceContext* dc, UINT w, UINT h) {
        com_ptr<ID2D1Bitmap1> bmp;
        D2D1_BITMAP_PROPERTIES1 bp = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        dc->CreateBitmap(D2D1::SizeU(w, h), nullptr, 0, &bp, bmp.put());
        return bmp;
    }

    // Vertical gradient fading out at the sides (band() from SkyWidget).
    static com_ptr<ID2D1Bitmap1> Band(ID2D1DeviceContext* dc, std::initializer_list<D2D1_GRADIENT_STOP> stops) {
        auto bmp = Target(dc, 64, 64);
        if (!bmp) return nullptr;
        com_ptr<ID2D1Image> old;
        dc->GetTarget(old.put());
        dc->SetTarget(bmp.get());
        dc->BeginDraw();
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        auto v = LinearBrush(dc, D2D1::Point2F(0, 0), D2D1::Point2F(0, 64), stops);
        auto h = LinearBrush(dc, D2D1::Point2F(0, 0), D2D1::Point2F(64, 0),
                             {{0, D2D1::ColorF(0, 0, 0, 0)}, {0.3f, D2D1::ColorF(0, 0, 0, 1)}, {0.7f, D2D1::ColorF(0, 0, 0, 1)}, {1, D2D1::ColorF(0, 0, 0, 0)}});
        D2D1_LAYER_PARAMETERS1 lp = D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                           D2D1::IdentityMatrix(), 1.0f, h.get());
        dc->PushLayer(&lp, nullptr);
        FillRectBrush(dc, v.get(), 0, 0, 64, 64);
        dc->PopLayer();
        dc->EndDraw();
        dc->SetTarget(old.get());
        return bmp;
    }

    // Raindrop: a vertical stroke, transparent at the top, with soft edges.
    ID2D1Bitmap1* Streak(ID2D1DeviceContext* dc, int r, int g, int b) {
        uint32_t key = (r << 16) | (g << 8) | b;
        auto it = streaks.find(key);
        if (it != streaks.end()) return it->second.get();
        auto bmp = Target(dc, 8, 64);
        if (!bmp) return nullptr;
        com_ptr<ID2D1Image> old;
        dc->GetTarget(old.put());
        dc->SetTarget(bmp.get());
        dc->BeginDraw();
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        auto v = LinearBrush(dc, D2D1::Point2F(0, 0), D2D1::Point2F(0, 64), {{0, Col(r, g, b, 0)}, {1, Col(r, g, b, 1)}});
        auto h = LinearBrush(dc, D2D1::Point2F(0, 0), D2D1::Point2F(8, 0),
                             {{0, D2D1::ColorF(0, 0, 0, 0)}, {0.35f, D2D1::ColorF(0, 0, 0, 1)}, {0.65f, D2D1::ColorF(0, 0, 0, 1)}, {1, D2D1::ColorF(0, 0, 0, 0)}});
        D2D1_LAYER_PARAMETERS1 lp = D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                           D2D1::IdentityMatrix(), 1.0f, h.get());
        dc->PushLayer(&lp, nullptr);
        FillRectBrush(dc, v.get(), 0, 0, 8, 64);
        dc->PopLayer();
        dc->EndDraw();
        dc->SetTarget(old.get());
        streaks[key] = bmp;
        return bmp.get();
    }

    void Ensure(ID2D1DeviceContext* dc) {
        if (!auroraGreen)
            auroraGreen = Band(dc, {{0, Col(90, 235, 155, 0)}, {0.55f, Col(60, 190, 130, 0.4)}, {1, Col(90, 235, 155, 1)}});
        if (!auroraRed)
            auroraRed = Band(dc, {{0, Col(210, 60, 90, 0)}, {0.25f, Col(210, 60, 90, 1)}, {0.6f, Col(210, 60, 90, 0)}, {1, Col(210, 60, 90, 0)}});
    }

    // Rainbow, once per size: an arch rising from below the bottom edge, blurred.
    // left: arch on the left side; the rainbow is always opposite the sun.
    ID2D1Bitmap1* Rainbow(ID2D1DeviceContext* dc, float W, float H, float dpr, bool header, bool left) {
        if (rainbow && rainbowW == W && rainbowH == H && rainbowDpr == dpr && rainbowLeft == left) return rainbow.get();
        rainbowDpr = dpr;
        rainbowLeft = left;
        UINT pw = (UINT)std::ceil(W * dpr), ph = (UINT)std::ceil(H * dpr);
        auto arcs = Target(dc, pw, ph);
        rainbow = Target(dc, pw, ph);
        if (!arcs || !rainbow) return nullptr;
        com_ptr<ID2D1Image> old;
        dc->GetTarget(old.put());
        D2D1_MATRIX_3X2_F oldT;
        dc->GetTransform(&oldT);
        dc->SetTarget(arcs.get());
        dc->BeginDraw();
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        dc->SetTransform(D2D1::Matrix3x2F::Scale(dpr, dpr));
        float R = header ? 260.f : W * 0.62f;
        float cx = W * (left ? 0.4f : 0.6f), cy = header ? H + 230 : H + R * 0.42f;
        float lw = header ? 2.6f : 4.f, gap = header ? 2.2f : 3.4f;
        auto inner = RadialBrush(dc, D2D1::Point2F(cx, cy), R - lw * 5, R - lw * 5,
                                 {{0, D2D1::ColorF(1, 1, 1, 0)}, {0.8f, D2D1::ColorF(1, 1, 1, 0.35f)}, {1, D2D1::ColorF(1, 1, 1, 0)}});
        D2D1_ELLIPSE e = D2D1::Ellipse(D2D1::Point2F(cx, cy), R - lw * 5, R - lw * 5);
        if (inner) dc->FillEllipse(&e, inner.get());
        const int cols[7][3] = {{255, 70, 70}, {255, 150, 40}, {255, 225, 60}, {90, 200, 100}, {70, 150, 255}, {90, 90, 225}, {160, 90, 220}};
        com_ptr<ID2D1SolidColorBrush> sb;
        dc->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), sb.put());
        for (int i = 0; i < 7 && sb; i++) {  // no brush: an empty sprite, not a crash
            sb->SetColor(Col(cols[i][0], cols[i][1], cols[i][2]));
            D2D1_ELLIPSE ring = D2D1::Ellipse(D2D1::Point2F(cx, cy), R - i * gap, R - i * gap);
            dc->DrawEllipse(&ring, sb.get(), lw);
        }
        dc->EndDraw();
        // Blur once (like filter: blur in SkyWidget).
        dc->SetTarget(rainbow.get());
        dc->BeginDraw();
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        dc->SetTransform(D2D1::IdentityMatrix());
        com_ptr<ID2D1Effect> blur;
        if (SUCCEEDED(dc->CreateEffect(kGaussianBlur, blur.put()))) {
            blur->SetInput(0, arcs.get());
            blur->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, (header ? 1.4f : 2.f) * dpr);
            dc->DrawImage(blur.get());
        }
        dc->EndDraw();
        dc->SetTarget(old.get());
        dc->SetTransform(oldT);
        rainbowW = W;
        rainbowH = H;
        return rainbow.get();
    }
};

struct Cloud {
    double x, y, s;
    bool farL;
    double ph;
    double puffs[6][3];
    bool leaving = false, gone = false;
};
struct Drop { double x, y, v, l; };
struct Flake { double x, y, v, r, p, z; };
struct Splash { double x, y, vx, vy, t; };
struct Streak3 { double x, y, z; };
struct HailStone { double x, y, vx, vy, r; int bounces; };
struct IceBit { double x, r, life; };
struct Meteor { double x, y, vx, vy, age, life, len, w; bool big; };
struct TrainDot { double x, y, life; };
struct FogLayer { double y, h, a, s, off, wob; };
struct Star { double x, y, r, o, p, sp; };

class SkyScene {
   public:
    enum Mode { Hero, Band } mode = Hero;
    float W = 100, H = 50, dpr = 1;
    Sky sky;
    bool hasSky = false;
    Place place;
    SkyWeather w;
    bool hasW = false;
    bool dark = true;            // Windows theme (for the band)
    double cloudAlpha = 1;
    bool floor = true;
    std::vector<D2D1_RECT_F> rects;  // text on top: precipitation under it is paler
    std::function<void()> onLightning;
    D2D1_POINT_2F lightAt{46, 24};
    double ptr[2]{0, 0}, ptrT[2]{0, 0};
    double timeShiftMs = 0;

    // State
    bool day = true;
    double k = 1, S = 1.7, t = 0, fade = 1;
    std::vector<Cloud> clouds;
    std::vector<FogLayer> fog;
    std::vector<Drop> drops;
    std::vector<Flake> flakes;
    std::vector<Splash> splashes;
    std::vector<Streak3> streaks;
    std::vector<HailStone> hail;
    std::vector<IceBit> ice;
    std::vector<Meteor> meteors;
    std::vector<TrainDot> train;
    std::vector<Star> stars;
    double pile = 0, flash = 0, nextFlash = 3, nextMeteor = 1e18, bowT = 0;
    int flashCloud = -1;
    std::vector<D2D1_POINT_2F> bolt;
    double east = 1, ang = 0, drift = 4;
    double dusk = 0, underlight = 0, twClock = 2;
    bool warmGold = false;
    D2D1_POINT_2F lightPos{0, 0};
    bool hasLight = false;
    double scrim = 0;
    double sunDim = 1, moonDim = 1;

    void Resize(float w_, float h_, float dpr_) {
        if (std::abs(W - w_) < 0.5f && std::abs(H - h_) < 0.5f && dpr == dpr_) return;
        W = w_;
        H = h_;
        dpr = dpr_;
        if (hasW) Build();
    }

    void SetSky(const Sky& s, const Place& p) {
        bool changed = !hasSky || sky.night != s.night;
        sky = s;
        place = p;
        hasSky = true;
        if (changed && hasW) Build();
    }

    // true = the weather really changed (scene recreated, a transition is needed).
    bool SetWeather(const SkyWeather& nw) {
        if (hasW && w == nw) return false;
        bool same = hasW && SameKind(w, nw);
        w = nw;
        hasW = true;
        if (same) {
            Adjust();
            return false;
        }
        Build();
        fade = 0;
        return true;
    }

    double CloudY(bool farL) { return mode == Band ? Rnd(-10, farL ? 18 : 30) : Rnd(-10, H * (farL ? 0.32 : 0.55)); }

    void NewCloud(bool farL, double x) {
        Cloud c;
        c.x = x;
        c.y = CloudY(farL);
        c.s = Rnd(0.8, 1.6) * (farL ? (mode == Band ? 1.5 : 1.4) : 1) * S;
        c.farL = farL;
        c.ph = Rnd(0, 6);
        for (auto& p : c.puffs) {
            p[0] = Rnd(-6, 42);
            p[1] = Rnd(-2, 14);
            p[2] = Rnd(9, 18);
        }
        clouds.push_back(c);
    }

    int TargetClouds(bool farL) {
        int base = mode == Band ? (farL ? 8 : 12) : (farL ? 9 : 13);
        return (int)std::lround(w.cover * base * k);
    }

    void Build() {
        day = !sky.night;
        k = std::max(0.5, W / 600.0);
        S = mode == Band ? 1 : 1.7;
        clouds.clear();
        for (bool farL : {true, false}) {
            int n = TargetClouds(farL);
            for (int i = 0; i < n; i++) NewCloud(farL, Rnd(-80 * S, W));
        }
        fog.clear();
        if (mode == Band) {
            fog.push_back({0.29, 28, 0.22, 3, Rnd(0, 90), Rnd(0, 6)});
            fog.push_back({0.57, 32, 0.3, 7, Rnd(0, 90), Rnd(0, 6)});
            fog.push_back({0.86, 36, 0.42, 12, Rnd(0, 90), Rnd(0, 6)});
        } else {
            fog.push_back({0.35, 60, 0.22, 3, Rnd(0, 90), Rnd(0, 6)});
            fog.push_back({0.6, 70, 0.3, 7, Rnd(0, 90), Rnd(0, 6)});
            fog.push_back({0.86, 80, 0.42, 12, Rnd(0, 90), Rnd(0, 6)});
        }
        drops.clear();
        flakes.clear();
        splashes.clear();
        streaks.clear();
        hail.clear();
        ice.clear();
        meteors.clear();
        train.clear();
        pile = 0;
        flash = 0;
        nextFlash = Rnd(2, 5);
        flashCloud = -1;
        bolt.clear();
        nextMeteor = w.meteors > 0 ? std::min(4.0, MeteorGap()) : 1e18;
        bowT = 0;
        Wind();
        stars.clear();
        int ns = (int)std::lround(W * H / (mode == Band ? 1400.0 : 900.0));
        for (int i = 0; i < ns; i++)
            stars.push_back({Rnd(0, W), Rnd(0, H * (mode == Band ? 0.9 : 0.85)), Rnd(0.4, mode == Band ? 1.1 : 1.3), Rnd(0.25, 1), Rnd(0, 6), Rnd(1.5, 3.5)});
    }

    void Wind() {
        east = -std::sin(w.windFrom * PI / 180);
        ang = std::atan(w.wind * 0.07 * east);
        drift = (4 + w.wind * 3) * (east < 0 ? -1 : 1);
    }

    double MeteorGap() { return (-std::log(1 - Rnd(0, 0.999)) * 3600) / std::max(1.0, w.meteors); }

    // Soft adjustment (update every 10 min): wind, cloud count, without a reset.
    void Adjust() {
        Wind();
        for (bool farL : {true, false}) {
            int target = TargetClouds(farL);
            int have = 0;
            for (auto& c : clouds) if (c.farL == farL && !c.leaving) have++;
            for (int i = have; i < target; i++) NewCloud(farL, drift > 0 ? Rnd(-260 * S, -100 * S) : Rnd(W + 60, W + 220 * S));
            int extra = have - target;
            for (auto& c : clouds) {
                if (extra <= 0) break;
                if (c.farL == farL && !c.leaving) { c.leaving = true; extra--; }
            }
        }
    }

    bool Under(double x, double y) const {
        for (auto& r : rects) if (x > r.left && x < r.right && y > r.top && y < r.bottom) return true;
        return false;
    }

    double Light(double x, double y) const {
        if (!hasLight) return 0;
        if (mode == Band) return std::max(0.0, 1 - std::hypot(x - lightPos.x, (y - lightPos.y) * 2) / 170);
        return std::max(0.0, 1 - std::hypot(x - lightPos.x, (y - lightPos.y) * 1.5) / 230);
    }

    void Par(double depth, float& ox, float& oy) const {
        ox = (float)(-ptr[0] * depth);
        oy = (float)(-ptr[1] * depth * 0.5);
    }

    // Arc of the sun/moon across the whole sky: q 0 = rising at the left edge, 1 = setting at the right.
    D2D1_POINT_2F Arc(double q, double r) const {
        double x = W * 0.08 + q * W * 0.84;
        double y = H * 0.9 - std::sin(Clamp01(q) * PI) * H * 0.62;
        if (q < 0) y += -q * 900;
        if (q > 1) y += (q - 1) * 900;
        y += r * 0.6 * Clamp01((0.03 - std::min(q, 1 - q)) / 0.03);  // smoothly, without an 11 px jump
        return D2D1::Point2F((float)x, (float)y);
    }

    void ReadTwilight() {
        double now = NowMs() + timeShiftMs;
        auto ev = NearestSunEvent(now, place.lat, place.lon);
        double m = ev.valid ? ev.minutes : 999;
        dusk = (day && ev.valid && std::abs(m) < 45) ? Smooth(Clamp01(!ev.rise ? (m + 45) / 45 : (45 - m) / 45)) : 0;
        underlight = ev.valid ? Smooth(Clamp01(1 - std::abs(m - (!ev.rise ? 5 : -5)) / 50)) : 0;
        warmGold = ev.valid && ev.rise;
    }

    RGBf SkyBase() const {
        RGBf c = sky.color;
        bool night = sky.night;
        if (w.cover > 0.8) c = Mix(c, night ? RGBf{38, 42, 54} : RGBf{150, 160, 176}, 0.55);
        if ((w.rain > 0 || w.snow > 0 || w.thunder) && !night) c = Mix(c, mode == Band ? RGBf{120, 132, 150} : RGBf{140, 150, 166}, mode == Band ? 0.4 : 0.35);
        if (mode == Band && (w.rain > 0 || w.snow > 0 || w.thunder) && night) c = Mix(c, {30, 34, 46}, 0.4);
        return c;
    }

    // Estimated background brightness under a point (for adaptive dimming and text color).
    double EstimateLum(double y) const {
        auto lin = [](double c) { c /= 255; return c <= 0.04045 ? c / 12.92 : std::pow((c + 0.055) / 1.055, 2.4); };
        RGBf base = BackgroundAt(y);
        double L = 0.2126 * lin(base.r) + 0.7152 * lin(base.g) + 0.0722 * lin(base.b);
        // Clouds, fog and haze brighten the sky.
        double cloudL = day ? (w.rain > 0 || w.snow > 0 || w.thunder ? 0.5 : 1.0) : 0.08;
        double cov = std::min(1.0, w.cover * 1.1) * cloudAlpha * (mode == Band ? 0.55 : 0.75);
        L = L * (1 - cov) + cloudL * cov;
        if (w.fog > 0) L = L * (1 - 0.45 * (day ? 1 : 0.35)) + 0.85 * 0.45 * (day ? 1 : 0.35);
        if (w.haze > 0) L += 0.05 * w.haze;
        return std::clamp(L, 0.0, 1.0);
    }

    RGBf BackgroundAt(double y) const {
        RGBf c = SkyBase();
        double f = Clamp01(y / std::max(1.f, H));
        if (mode == Band) {
            RGBf base = dark ? RGBf{24, 26, 32} : RGBf{238, 240, 245};
            double kk = dark ? (sky.night ? 0.3 : 0.26) : 0.3;
            RGBf top = Mix(base, Mix(c, {0, 0, 0}, sky.night ? 0.3 : 0.1), kk);
            RGBf bottom = Mix(base, c, kk * 1.25);
            return Mix(top, bottom, f);
        }
        RGBf top = Mix(c, sky.night ? RGBf{6, 8, 20} : RGBf{40, 90, 170}, sky.night ? 0.45 : 0.28);
        RGBf bottom = Mix(c, {255, 255, 255}, sky.night ? 0.05 : 0.22);
        return Mix(top, bottom, f);
    }

    void DrawBackground(ID2D1DeviceContext* dc, Gfx& gfx, Brushes& b) {
        RGBf top = BackgroundAt(0), bottom = BackgroundAt(H);
        float a = mode == Band ? 0.9f : 1.f;
        auto g = LinearBrush(dc, D2D1::Point2F(0, 0), D2D1::Point2F(0, H), {{0, Col(top, a)}, {1, Col(bottom, a)}});
        FillRectBrush(dc, g.get(), 0, 0, W, H);
        // Dawn/dusk glow at the horizon: sunrise on the left, sunset on the right.
        double glow = sky.glow * (1 - w.cover * 0.6);
        if (glow > 0.01) {
            if (mode == Band) {
                float gx = sky.glowLeft ? 0 : W;
                auto gg = RadialBrush(dc, D2D1::Point2F(gx, H * 1.4f), W * 0.55f, W * 0.55f,
                                      {{0, Col(255, 120, 70, 0.55 * glow)}, {0.4f, Col(240, 140, 170, 0.22 * glow)}, {1, Col(255, 120, 70, 0)}});
                FillRectBrush(dc, gg.get(), 0, 0, W, H);
            } else {
                float gx = sky.glowLeft ? W * 0.1f : W * 0.9f;
                auto gg = RadialBrush(dc, D2D1::Point2F(gx, H), H * 1.1f, H * 1.1f,
                                      {{0, Col(255, 120, 70, 0.65 * glow)}, {0.5f, Col(255, 150, 120, 0.25 * glow)}, {1, Col(255, 120, 70, 0)}});
                FillRectBrush(dc, gg.get(), 0, 0, W, H);
            }
        }
        double starAlpha = sky.night ? sky.stars * (1 - w.cover * 0.9) * (w.fog > 0 ? 0.1 : 1) * (1 - w.haze * 0.6) : 0;
        if (mode == Band) starAlpha *= dark ? 0.8 : 0;
        if (starAlpha > 0.01) {
            float ox = 0, oy = 0;
            Par(4, ox, oy);
            auto br = b.Get(dc, D2D1::ColorF(1, 1, 1, 1));
            for (auto& s : stars) {
                br->SetOpacity((float)(starAlpha * s.o * (0.55 + 0.45 * std::sin(t * s.sp + s.p))));
                FillCircle(dc, br, (float)s.x + ox, (float)s.y + oy, (float)s.r);
            }
            br->SetOpacity(1);
        }
    }

    void DrawBodies(ID2D1DeviceContext* dc, Gfx& gfx, Brushes& b, double dt) {
        if (mode == Band) {
            lightPos = lightAt;
            hasLight = true;
            return;
        }
        double veil = w.cover > 0.8 ? 0.3 : 1 - w.cover * 0.35;
        float ox = 0, oy = 0;
        Par(7, ox, oy);
        // The sun/moon fades behind the taskbar text so it doesn't hinder reading.
        auto behindText = [&](D2D1_POINT_2F p, double r) {
            for (auto& rc : rects)
                if (p.x + r > rc.left && p.x - r < rc.right && p.y + r > rc.top && p.y - r < rc.bottom) return true;
            return false;
        };
        double de = std::min(1.0, dt * 3);
        std::optional<D2D1_POINT_2F> light, sunPt;
        if (sky.sun) {
            double q = *sky.sun;
            double low = 1 - Clamp01(std::sin(Clamp01(q) * PI) * 3);
            double r = 15 + low * 4;
            auto p = Arc(q, r);
            p.x += ox;
            p.y += oy;
            sunPt = p;
            if (q > -0.05 && q < 1.05) {
                sunDim += ((behindText(p, r) ? 0.4 : 1.0) - sunDim) * de;
                DrawSun(dc, gfx, b, p.x, p.y, (float)r, Mix({255, 210, 90}, {255, 110, 60}, low), (float)(veil * sunDim), (float)(22 + low * 10));
                light = p;
            }
        }
        if (sky.moon) {
            double q = *sky.moon;
            bool newMoon = sky.phase < 0.03 || sky.phase > 0.97;
            if (q > -0.08 && q < 1.08 && !newMoon) {
                auto p = Arc(q, 20);
                p.x += ox;
                p.y += oy;
                // The lit edge faces the sun (even when it is below the horizon).
                float angle = sunPt ? std::atan2(sunPt->y - p.y, sunPt->x - p.x) : (sky.phase < 0.5 ? 0.f : (float)PI);
                moonDim += ((behindText(p, 18) ? 0.35 : 1.0) - moonDim) * de;
                DrawMoon(dc, b, p.x, p.y, 44, sky.phase, (float)((sky.night ? 1 : 0.5) * veil * moonDim), angle);
                if (!light || sky.night) light = p;
            }
        }
        D2D1_POINT_2F target = light ? *light : D2D1::Point2F(W * 0.75f, -60);
        if (!hasLight) lightPos = target;
        double e = std::min(1.0, dt * 3);
        lightPos.x += (float)((target.x - lightPos.x) * e);
        lightPos.y += (float)((target.y - lightPos.y) * e);
        hasLight = true;
    }

    void DrawCloud(ID2D1DeviceContext* dc, Gfx& gfx, const Cloud& c) {
        bool wet = w.rain > 0 || w.snow > 0 || w.thunder;
        ID2D1Bitmap1* base;
        ID2D1Bitmap1* lit;
        if (mode == Band && dark) {
            base = gfx.Disc(day ? (wet ? 92 : 128) : 64, day ? (wet ? 100 : 136) : 72, day ? (wet ? 116 : 152) : 92);
            lit = day ? gfx.Disc(170, 170, 160) : gfx.Disc(120, 128, 156);
        } else {
            base = day ? (wet ? gfx.Disc(186, 195, 209) : gfx.Disc(255, 255, 255)) : gfx.Disc(74, 82, 102);
            lit = day ? gfx.Disc(255, 245, 225) : gfx.Disc(154, 162, 192);
        }
        auto duskD = gfx.Disc(222, 196, 216);
        auto warm = warmGold ? gfx.Disc(255, 190, 140) : gfx.Disc(255, 140, 130);
        double blur = (c.farL ? 13 : 8) * (mode == Band ? 1 : 1.5);
        double alpha = (day ? (c.farL ? 0.6 : 0.85) : (mode == Band ? (c.farL ? 0.35 : 0.5) : (c.farL ? 0.4 : 0.6))) * cloudAlpha;
        float ox = 0, oy = 0;
        Par(c.farL ? 12 : 24, ox, oy);
        for (int i = 0; i < 6; i++) {
            double cx = c.x + c.puffs[i][0] * c.s + ox, cy = c.y + c.puffs[i][1] * c.s + oy;
            double d = 2 * (c.puffs[i][2] * c.s * (1 + 0.08 * std::sin(c.ph + i)) + blur);
            float l = (float)(cx - d / 2), tp = (float)(cy - d / 2), r = (float)(cx + d / 2), bt = (float)(cy + d / 2);
            Blit(dc, base, l, tp, r, bt, (float)(alpha * (1 - dusk * 0.8)));
            if (dusk > 0.02) Blit(dc, duskD, l, tp, r, bt, (float)(alpha * dusk * 0.8));
            double under = underlight * (0.45 + 0.55 * cy / H) * (w.cover > 0.8 ? 0.5 : 1);
            if (under > 0.02) Blit(dc, warm, l, tp, r, bt, (float)(alpha * under * 0.9));
            double lk = Light(cx, cy);
            if (lk > 0.02) Blit(dc, lit, l, tp, r, bt, (float)(alpha * lk));
        }
    }

    void DrawAurora(ID2D1DeviceContext* dc, SceneSprites& sp) {
        // Aurora isn't visible in bright twilight: it fades in together with the stars.
        double pulse = (0.8 + 0.2 * std::sin(t * 0.4)) * sky.stars;
        int seg = 14;
        double sw = W / seg;
        dc->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_ADD);
        float top = mode == Band ? 0 : H * 0.25f;
        for (int s = 0; s <= seg; s++) {
            double v = 0.55 + 0.45 * std::sin(s * 0.9 + t * 0.22) * std::sin(s * 0.37 - t * 0.15);
            float l = (float)(s * sw - sw * 1.1), r = (float)(l + sw * 2.2);
            Blit(dc, sp.auroraGreen.get(), l, top, r, H + 6, (float)std::min(1.0, 0.45 * w.aurora * pulse * v));
            Blit(dc, sp.auroraRed.get(), l, top, r, H + 6, (float)std::min(1.0, 0.2 * w.aurora * w.aurora * pulse * v));
        }
        dc->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_SOURCE_OVER);
    }

    void DrawMeteors(ID2D1DeviceContext* dc, Gfx& gfx, Brushes& b, double dt) {
        nextMeteor -= dt;
        if (nextMeteor <= 0) {
            nextMeteor = MeteorGap();
            bool big = Rnd(0, 1) < 0.1;
            double a = Rnd(0.22, 0.42), sp = big ? 380 : Rnd(520, 720);
            meteors.push_back({Rnd(W * 0.25, W * 1.05), Rnd(-6, H * 0.35), -std::cos(a) * sp, std::sin(a) * sp, 0,
                               big ? 1.3 : Rnd(0.45, 0.75), big ? 0.16 : Rnd(0.08, 0.12), big ? 2.1 : Rnd(0.8, 1.3), big});
        }
        auto dot = gfx.Disc(190, 215, 235);
        for (auto it = train.begin(); it != train.end();) {
            it->life -= dt;
            it->x += 4 * dt;
            if (it->life <= 0) { it = train.erase(it); continue; }
            Blit(dc, dot, (float)it->x - 3, (float)it->y - 3, (float)it->x + 3, (float)it->y + 3, (float)(0.16 * it->life / 2.6 * sky.stars));
            ++it;
        }
        for (auto it = meteors.begin(); it != meteors.end();) {
            auto& m = *it;
            m.age += dt;
            if (m.age > m.life) { it = meteors.erase(it); continue; }
            m.x += m.vx * dt;
            m.y += m.vy * dt;
            double a = std::sin(PI * m.age / m.life) * sky.stars;  // not visible in bright twilight
            if (m.big) train.push_back({m.x, m.y, 2.6});
            float tx = (float)(m.x - m.vx * m.len), ty = (float)(m.y - m.vy * m.len);
            auto tail = LinearBrush(dc, D2D1::Point2F(tx, ty), D2D1::Point2F((float)m.x, (float)m.y),
                                    {{0, D2D1::ColorF(1, 1, 1, 0)}, {1, m.big ? Col(235, 255, 225, a) : Col(255, 255, 255, a * 0.9)}});
            if (tail) dc->DrawLine(D2D1::Point2F(tx, ty), D2D1::Point2F((float)m.x, (float)m.y), tail.get(), (float)m.w, RoundStroke(false));
            if (m.big) {
                auto head = gfx.Disc(220, 255, 210);
                Blit(dc, head, (float)m.x - 9, (float)m.y - 9, (float)m.x + 9, (float)m.y + 9, (float)(0.8 * a));
            }
            ++it;
        }
    }

    void DrawBlizzard(ID2D1DeviceContext* dc, Brushes& b, double dt, const char* snowTone) {
        int dir = east < 0 ? -1 : 1;
        int spawn = (int)(300 * k * std::max(0.6, w.snow) * dt + Rnd(0, 1));
        for (int i = 0; i < spawn; i++) streaks.push_back({dir > 0 ? Rnd(-320, W) : Rnd(0, W + 320), -4, Rnd(0, 1)});
        auto br = b.Get(dc, D2D1::ColorF(1, 1, 1, 1));
        RGBf tone = day ? RGBf{255, 255, 255} : RGBf{232, 237, 246};
        for (auto it = streaks.begin(); it != streaks.end();) {
            double vx = (w.wind * 20 + it->z * 200) * dir, vy = 70 + it->z * 70;
            it->x += vx * dt;
            it->y += vy * dt;
            if (it->y > H + 2 || (dir > 0 ? it->x > W + 30 : it->x < -30)) { it = streaks.erase(it); continue; }
            double a = (0.25 + 0.45 * it->z) * (1 + Light(it->x, it->y));
            if (Under(it->x, it->y)) a *= 0.3;
            br->SetColor(Col(tone, std::min(1.0, a)));
            dc->DrawLine(D2D1::Point2F((float)(it->x - vx * 0.035), (float)(it->y - vy * 0.035)), D2D1::Point2F((float)it->x, (float)it->y), br,
                         (float)(0.6 + it->z * 0.9));
            ++it;
        }
    }

    void DrawHail(ID2D1DeviceContext* dc, Brushes& b, double dt) {
        int spawn = (int)(50 * k * dt + Rnd(0, 1));
        for (int i = 0; i < spawn; i++)
            hail.push_back({Rnd(-20, W + 20), -4, (drift > 0 ? 1 : -1) * w.wind * 8 + Rnd(-10, 10), Rnd(380, 470), Rnd(1.3, 2.5), 0});
        auto fill = [&](double a) { return day ? Col(248, 251, 255, a) : Col(222, 232, 250, a * 0.85); };
        auto br = b.Get(dc, D2D1::ColorF(1, 1, 1, 1));
        for (auto it = hail.begin(); it != hail.end();) {
            auto& h = *it;
            h.vy += 900 * dt;
            h.x += h.vx * dt;
            h.y += h.vy * dt;
            if (h.y >= H - h.r) {
                if (h.bounces >= 2 || !floor) {
                    if (floor && ice.size() < 200) ice.push_back({h.x, h.r * 0.8, Rnd(5, 8)});
                    it = hail.erase(it);
                    continue;
                }
                h.y = H - h.r;
                h.vy = -std::abs(h.vy) * Rnd(0.25, 0.38);
                h.vx += Rnd(-45, 45);
                h.bounces++;
            }
            if (h.x < -30 || h.x > W + 30) { it = hail.erase(it); continue; }
            double a = 0.85 * (1 + Light(h.x, h.y) * 0.6);
            if (Under(h.x, h.y)) a *= 0.5;
            br->SetColor(fill(std::min(1.0, a)));
            FillCircle(dc, br, (float)h.x, (float)h.y, (float)h.r);
            if (day) {
                br->SetColor(Col(110, 140, 180, 0.55));
                D2D1_ELLIPSE e = D2D1::Ellipse(D2D1::Point2F((float)h.x, (float)h.y), (float)h.r, (float)h.r);
                dc->DrawEllipse(&e, br, 0.6f);
            }
            ++it;
        }
        for (auto it = ice.begin(); it != ice.end();) {
            it->life -= dt;
            if (it->life <= 0) { it = ice.erase(it); continue; }
            br->SetColor(fill(std::min(1.0, it->life / 3) * 0.9));
            FillCircle(dc, br, (float)it->x, (float)(H - it->r * 0.9), (float)it->r);
            ++it;
        }
    }

    void Draw(ID2D1DeviceContext* dc, Gfx& gfx, Brushes& b, SceneSprites& sp, double dt) {
        if (!hasSky || !hasW) return;
        sp.Ensure(gfx.dc.get());
        t += dt;
        double e = std::min(1.0, dt * 4);
        ptr[0] += (ptrT[0] - ptr[0]) * e;
        ptr[1] += (ptrT[1] - ptr[1]) * e;
        twClock += dt;
        if (twClock > 1) {
            twClock = 0;
            ReadTwilight();
        }
        fade = std::min(1.0, fade + dt / 1.2);
        DrawBackground(dc, gfx, b);
        DrawBodies(dc, gfx, b, dt);
        {
            float rad = mode == Band ? 200.f : 260.f;
            auto glow = RadialBrush(dc, lightPos, rad, rad,
                                    {{0, day ? Col(255, 214, 120, mode == Band ? 0.18 : 0.25) : Col(220, 225, 255, mode == Band ? 0.08 : 0.12)},
                                     {1, D2D1::ColorF(0, 0, 0, 0)}});
            FillRectBrush(dc, glow.get(), 0, 0, W, H);
        }
        if (w.haze > 0) FillRectC(dc, b, 0, 0, W, H, day ? Col(214, 190, 150, 0.3 * w.haze) : Col(120, 100, 70, 0.2 * w.haze));

        // The new weather fades in: everything below goes into a layer with opacity.
        D2D1_LAYER_PARAMETERS1 lp = D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                           D2D1::IdentityMatrix(), (float)fade, nullptr);
        bool layer = fade < 0.999;
        if (layer) dc->PushLayer(&lp, nullptr);

        if (day && w.rainbow) {
            bowT += dt;
            double ee = bowT < 4 ? bowT / 4 : bowT < 94 ? 1 : std::max(0.0, (100 - bowT) / 6);
            if (ee > 0) {
                ee = Smooth(ee);
                auto bow = sp.Rainbow(gfx.dc.get(), W, H, dpr, mode == Band, sky.sun && *sky.sun > 0.5);
                Blit(dc, bow, 0, 0, W, H, (float)((mode == Band ? 0.34 : 0.4) * ee));
            }
        }
        if (!day && w.aurora > 0) DrawAurora(dc, sp);
        if (!day && w.meteors > 0) DrawMeteors(dc, gfx, b, dt);

        for (auto& c : clouds) {
            c.x += drift * dt * (c.farL ? 0.45 : 0.8);
            c.ph += dt * 0.3;
            bool out = drift > 0 ? c.x > W + 90 * c.s : c.x < -140 * c.s;
            if (out && c.leaving) c.gone = true;
            else if (out) c.x = drift > 0 ? -140 * c.s : W + 90 * c.s;
            if (!c.gone) DrawCloud(dc, gfx, c);
        }
        clouds.erase(std::remove_if(clouds.begin(), clouds.end(), [](const Cloud& c) { return c.gone; }), clouds.end());

        if (flash > 0) flash -= dt;
        if (w.thunder && !clouds.empty()) {
            nextFlash -= dt;
            if (nextFlash <= 0) {
                flash = 0.22;
                nextFlash = Rnd(3, 7);
                flashCloud = (int)Rnd(0, (double)clouds.size() - 0.001);
                bolt.clear();
                if (Rnd(0, 1) < 0.5) {
                    auto& fc = clouds[flashCloud];
                    double px = fc.x + 18 * fc.s, py = fc.y + 12 * fc.s;
                    bolt.push_back(D2D1::Point2F((float)px, (float)py));
                    double step = mode == Band ? 7 : 12;
                    while (py < H) {
                        py += Rnd(step * 0.7, step * 1.4);
                        px += Rnd(-step, step);
                        bolt.push_back(D2D1::Point2F((float)px, (float)py));
                    }
                }
                if (onLightning) onLightning();
            }
        }

        if (w.fog > 0) {
            double fogAlpha = day ? 1 : 0.35;
            auto puff = day ? gfx.Disc(255, 255, 255) : gfx.Disc(160, 170, 188);
            double step = mode == Band ? 60 : 90, pw = mode == Band ? 150 : 220;
            for (auto& l : fog) {
                l.off = std::fmod(std::fmod(l.off + (drift > 0 ? 1 : -1) * l.s * dt * (1 + w.wind * 0.2), step) + step, step);
                for (int i = -3; i * step < W + pw; i++) {
                    double py = l.y * H + std::sin(i * 1.3 + l.wob + t * 0.15) * (mode == Band ? 4 : 6);
                    float x0 = (float)(i * step + l.off - pw / 2 - 10);
                    Blit(dc, puff, x0, (float)(py - l.h / 2), x0 + (float)pw, (float)(py + l.h / 2), (float)(l.a * fogAlpha * w.fog));
                }
            }
        }

        BeforeParticles(dc, b, dt);

        // Precipitation is the nearest layer: it shifts with the mouse more than anything else.
        float rx = 0, ry = 0;
        Par(34, rx, ry);
        D2D1_MATRIX_3X2_F baseT;
        dc->GetTransform(&baseT);
        dc->SetTransform(D2D1::Matrix3x2F::Translation(rx, ry) * baseT);

        double rainRate = w.rain * (w.drizzle ? (mode == Band ? 120 : 160) : (mode == Band ? 260 : 340)) * k;
        double snowRate = w.blizzard ? 0 : w.snow * (mode == Band ? 60 : 90) * k;
        int nr = (int)(rainRate * dt + Rnd(0, 1)), nsn = (int)(snowRate * dt + Rnd(0, 1));
        for (int i = 0; i < nr; i++)
            drops.push_back({Rnd(-40, W + 40), -8,
                             w.drizzle ? Rnd(mode == Band ? 120 : 140, mode == Band ? 170 : 190) : Rnd(mode == Band ? 330 : 420, mode == Band ? 440 : 540),
                             w.drizzle ? Rnd(2, mode == Band ? 4 : 5) : Rnd(mode == Band ? 7 : 10, mode == Band ? 12 : 16) * (1 + w.rain * 0.4)});
        for (int i = 0; i < nsn; i++)
            flakes.push_back({Rnd(-40, W + 40), -4, Rnd(mode == Band ? 14 : 18, mode == Band ? 26 : 34), Rnd(mode == Band ? 0.9 : 1, mode == Band ? 2.2 : 2.6), Rnd(0, 6), Rnd(0, 1)});

        bool nightTone = !day;
        auto streak = sp.Streak(gfx.dc.get(), nightTone ? 190 : 70, nightTone ? 210 : 105, nightTone ? 255 : 150);
        float angDeg = (float)(-ang * 180 / PI);
        float lw = w.drizzle ? 1.6f : 2.0f;
        D2D1_MATRIX_3X2_F partT;
        dc->GetTransform(&partT);
        for (auto it = drops.begin(); it != drops.end();) {
            auto& d = *it;
            d.y += d.v * dt;
            d.x += std::sin(ang) * d.v * dt;
            if (d.y >= H - 1) {
                if (floor && Rnd(0, 1) < 0.6) splashes.push_back({d.x, H - 1, Rnd(-30, 30), Rnd(-80, -40), 0});
                it = drops.erase(it);
                continue;
            }
            double a = (mode == Band ? 0.42 : 0.5) * (1 + Light(d.x, d.y) * 1.2);
            if (Under(d.x, d.y)) a *= 0.3;
            dc->SetTransform(D2D1::Matrix3x2F::Rotation(angDeg, D2D1::Point2F((float)d.x, (float)d.y)) * partT);
            Blit(dc, streak, (float)d.x - lw / 2, (float)(d.y - d.l), (float)d.x + lw / 2, (float)d.y, (float)std::min(0.85, a));
            ++it;
        }
        dc->SetTransform(partT);
        auto br = b.Get(dc, D2D1::ColorF(1, 1, 1, 1));
        RGBf tone = day ? RGBf{70, 105, 150} : RGBf{190, 210, 255};
        for (auto it = splashes.begin(); it != splashes.end();) {
            it->t += dt;
            if (it->t > 0.3) { it = splashes.erase(it); continue; }
            it->vy += 420 * dt;
            it->x += it->vx * dt;
            it->y += it->vy * dt;
            br->SetColor(Col(tone, 0.5 * (1 - it->t / 0.3)));
            FillCircle(dc, br, (float)it->x, (float)std::min((double)H - 1, it->y), 0.9f);
            ++it;
        }
        RGBf snowTone = day ? RGBf{255, 255, 255} : RGBf{232, 237, 246};
        if (mode == Band && dark) snowTone = {235, 240, 248};
        for (auto it = flakes.begin(); it != flakes.end();) {
            auto& f = *it;
            f.y += f.v * dt * (0.6 + f.z * 0.7);
            f.p += dt * 1.5;
            f.x += std::sin(f.p) * (mode == Band ? 12 : 14) * dt + std::sin(ang) * f.v * dt * 1.6;
            if (f.y >= H - 1) {
                if (floor) pile = std::min(mode == Band ? 2.0 : 4.0, pile + (mode == Band ? 0.003 : 0.004));
                it = flakes.erase(it);
                continue;
            }
            double a = (mode == Band ? 0.35 : 0.4) + f.z * (mode == Band ? 0.4 : 0.45);
            if (Under(f.x, f.y)) a *= 0.3;
            a = std::min(1.0, a * (1 + Light(f.x, f.y)));
            br->SetColor(Col(snowTone, a));
            FillCircle(dc, br, (float)f.x, (float)f.y, (float)(f.r * (0.6 + f.z * 0.6)));
            ++it;
        }
        if (pile > 0) FillRectC(dc, b, 0, (float)(H - pile), W, H + 1, Col(snowTone, 0.55));
        if (w.blizzard) DrawBlizzard(dc, b, dt, nullptr);
        if (w.hail) DrawHail(dc, b, dt);
        dc->SetTransform(baseT);

        if (w.freezing && floor) {
            FillRectC(dc, b, 0, H - 3, W, H, day ? Col(160, 200, 235, 0.45) : Col(160, 210, 255, 0.28));
            for (int i = 0; i < 8; i++) {
                float x = (float)std::fmod(i * W / 8 + t * 20, W);
                FillRectC(dc, b, x, H - 3.5f, x + 1.5f, H - 2, D2D1::ColorF(1, 1, 1, (float)(0.4 + 0.4 * std::sin(t * 4 + i))));
            }
        }

        if (flash > 0 && flashCloud >= 0 && flashCloud < (int)clouds.size()) {
            double f = flash / 0.22;
            auto& fc = clouds[flashCloud];
            float cx = (float)(fc.x + 18 * fc.s), cy = (float)(fc.y + 8 * fc.s);
            float rr = (float)(70 * fc.s);
            auto g = RadialBrush(dc, D2D1::Point2F(cx, cy), rr, rr, {{0, Col(255, 250, 235, 0.6 * f)}, {1, D2D1::ColorF(1, 1, 1, 0)}});
            FillRectBrush(dc, g.get(), 0, 0, W, H);
            FillRectC(dc, b, 0, 0, W, H, D2D1::ColorF(1, 1, 1, (float)(0.07 * f)));
            if (bolt.size() > 1) {
                auto bb = b.Get(dc, Col(221, 221, 238, 0.35 * f));
                for (size_t i = 1; i < bolt.size(); i++) dc->DrawLine(bolt[i - 1], bolt[i], bb, mode == Band ? 3.f : 4.5f);
                bb->SetColor(Col(255, 255, 240, 0.85 * f));
                for (size_t i = 1; i < bolt.size(); i++) dc->DrawLine(bolt[i - 1], bolt[i], bb, mode == Band ? 1.1f : 1.6f);
            }
        }
        if (layer) dc->PopLayer();
    }

    // Taskbar band: adaptive backing under the text (before raindrops and snow).
    void BeforeParticles(ID2D1DeviceContext* dc, Brushes& b, double dt) {
        if (mode != Band) return;
        double bright = std::max(EstimateLum(H * 0.3), EstimateLum(H * 0.7));
        double target;
        if (dark) target = bright > 0.07 ? std::min(0.65, 1 - 0.07 / bright) : 0;
        else {
            double darkL = std::min(EstimateLum(H * 0.3), EstimateLum(H * 0.7));
            target = darkL < 0.45 ? std::min(0.6, (0.45 - darkL) / (1 - darkL)) : 0;
        }
        scrim += (target - scrim) * std::min(1.0, dt * 1.5);
        if (scrim > 0.005) FillRectC(dc, b, 0, 0, W, H, dark ? Col(8, 10, 16, scrim) : Col(250, 251, 253, scrim));
    }
};

// ============================================================================
// Sky capsule (CapsuleScene from SkyWidget)
// ============================================================================

class CapsuleScene {
   public:
    float W = 71, HT = 28;  // logical capsule units (height 28, as in PlayHub)
    com_ptr<ID2D1RoundedRectangleGeometry> clip;  // rounded corners: recreated only when the width changes
    float clipW = -1;
    Sky sky;
    bool hasSky = false;
    std::optional<SkyWeather> w;
    double t = 0;
    std::optional<D2D1_POINT_2F> sunPos, moonPos;
    struct P { double x, y, v, p; };
    std::vector<P> drops, flakes;
    struct F { double x, y, w, s; };
    std::vector<F> fogs;
    double flashV = 0, nextFlash = 2;

    void SetWeather(const SkyWeather& nw) {
        w = nw;
        if (!drops.empty()) return;  // raindrops and snow keep falling
        drops.clear();
        flakes.clear();
        fogs.clear();
        for (int i = 0; i < 18; i++) drops.push_back({Rnd(0, W + 8), Rnd(0, 30), 30 + Rnd(0, 15), 0});
        for (int i = 0; i < 16; i++) flakes.push_back({Rnd(0, W + 8), Rnd(0, 30), 5 + Rnd(0, 4), Rnd(0, 6)});
        for (int i = 0; i < 8; i++) fogs.push_back({i * 12.0, i % 2 ? 18.0 : 11.0, 26 + Rnd(0, 10), 2.0 + (i % 3)});
    }

    D2D1_POINT_2F ArcPoint(double q, double r, double hi, double lo) const {
        double x = r + 3 + q * (W - 2 * r - 6);
        double y = HT * hi - std::sin(Clamp01(q) * PI) * HT * lo;
        double edge = q < 0.06 ? (0.06 - q) / 0.06 : q > 0.94 ? (q - 0.94) / 0.06 : 0;
        y += std::pow(std::min(1.0, edge), 2) * (HT - y + r);
        if (q < 0) y += -q * 220;
        if (q > 1) y += (q - 1) * 220;
        return D2D1::Point2F((float)x, (float)y);
    }

    static D2D1_POINT_2F Ease(std::optional<D2D1_POINT_2F>& prev, D2D1_POINT_2F next, double dt) {
        if (!prev) { prev = next; return next; }
        double k = 1 - std::exp(-dt * 4);
        prev->x += (float)((next.x - prev->x) * k);
        prev->y += (float)((next.y - prev->y) * k);
        return *prev;
    }

    void CloudShape(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* br, double cx, double cy, double s) {
        D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(D2D1::RectF((float)(cx - 6 * s), (float)(cy - 2.5 * s), (float)(cx + 6 * s), (float)(cy + 2.5 * s)),
                                                 (float)(2.5 * s), (float)(2.5 * s));
        dc->FillRoundedRectangle(&rr, br);
        FillCircle(dc, br, (float)(cx - 1.5 * s), (float)(cy - 2.5 * s), (float)(3.5 * s));
        FillCircle(dc, br, (float)(cx + 2.5 * s), (float)(cy - 1.5 * s), (float)(2.5 * s));
    }

    // Draws the capsule in the rectangle (x, y, width, height), in DIPs.
    void Draw(ID2D1DeviceContext* dc, Gfx& gfx, Brushes& b, float x0, float y0, float width, float height, double dt) {
        if (!hasSky) return;
        t += dt;
        float scale = height / HT;
        W = width / scale;
        D2D1_MATRIX_3X2_F prev;
        dc->GetTransform(&prev);
        dc->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale) * D2D1::Matrix3x2F::Translation(x0, y0) * prev);

        bool night = sky.night;
        double cover = w ? w->cover : 0;
        double veil = cover > 0.8 ? 0.35 : 1;
        double nk = sky.stars;  // smooth "nightness": the capsule doesn't flicker at sunset
        RGBf color = sky.color;
        if (cover > 0.8) color = Mix(color, Mix(RGBf{160, 170, 184}, RGBf{38, 42, 54}, nk), 0.55);
        if (w && (w->rain > 0 || w->snow > 0)) color = Mix(color, {150, 160, 176}, 0.3 * (1 - nk));

        D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(D2D1::RectF(0.5f, 0.5f, W - 0.5f, HT - 0.5f), HT / 2 - 0.5f, HT / 2 - 0.5f);
        if (!clip || clipW != W) {
            clip = nullptr;
            clipW = W;
            g_d2dFactory->CreateRoundedRectangleGeometry(&rr, clip.put());
        }
        D2D1_LAYER_PARAMETERS1 lp = D2D1::LayerParameters1(D2D1::InfiniteRect(), clip.get());
        dc->PushLayer(&lp, nullptr);

        auto bg = LinearBrush(dc, D2D1::Point2F(0, 0), D2D1::Point2F(0, HT),
                              {{0, Col(Mix(color, {0, 0, 0}, 0.08 + 0.17 * nk))}, {1, Col(Mix(color, {255, 255, 255}, 0.12 - 0.08 * nk))}});
        FillRectBrush(dc, bg.get(), 0, 0, W, HT);

        double glow = sky.glow * (1 - cover * 0.6);
        if (glow > 0.01) {
            float gx = sky.glowLeft ? 4 : W - 4;
            auto g = RadialBrush(dc, D2D1::Point2F(gx, HT), 36, 36, {{0, Col(255, 120, 70, 0.7 * glow)}, {1, Col(255, 120, 70, 0)}});
            FillRectBrush(dc, g.get(), 0, 0, W, HT);
        }

        double starAlpha = sky.stars * (1 - cover * 0.9);
        if (night && starAlpha > 0.01) {
            const double st[7][3] = {{0.18, 0.22, 0}, {0.7, 0.18, 0.9}, {0.82, 0.68, 1.7}, {0.26, 0.72, 0.5}, {0.5, 0.3, 1.2}, {0.92, 0.3, 2.2}, {0.06, 0.55, 1.4}};
            auto br = b.Get(dc, D2D1::ColorF(1, 1, 1, 1));
            for (auto& s : st) {
                double tw = 0.6 + 0.4 * std::cos((t + s[2]) / 2.8 * PI * 2);
                br->SetOpacity((float)(starAlpha * tw));
                FillCircle(dc, br, (float)(s[0] * W), (float)(s[1] * HT), 0.9f);
            }
            br->SetOpacity(1);
        }

        std::optional<D2D1_POINT_2F> sunPt;
        if (sky.sun) {
            double q = *sky.sun;
            bool up = q > -0.08 && q < 1.08;
            double low = up ? 1 - Clamp01(std::sin(Clamp01(q) * PI) * 3) : 0;
            double r = 5.5 + low;
            auto p = Ease(sunPos, up ? ArcPoint(q, r, 0.74, 0.36) : D2D1::Point2F(W / 2, HT + 12), dt);
            sunPt = ArcPoint(q, r, 0.74, 0.36);
            if (up) DrawSun(dc, gfx, b, p.x, p.y, (float)r, Mix({255, 204, 77}, {255, 110, 60}, low), (float)veil, (float)(7 + 4 * low));
        }
        if (sky.moon) {
            double q = *sky.moon;
            bool newMoon = sky.phase < 0.03 || sky.phase > 0.97;
            bool up = q > -0.1 && q < 1.1 && !newMoon;
            auto p = Ease(moonPos, up ? ArcPoint(q, 9, 0.62, 0.22) : D2D1::Point2F(W / 2, HT + 14), dt);
            float angle = sunPt ? std::atan2(sunPt->y - p.y, sunPt->x - p.x) : (sky.phase < 0.5 ? 0.f : (float)PI);
            if (up) DrawMoon(dc, b, p.x, p.y, 18, sky.phase, (float)((night ? 1 : 0.55) * veil), angle);
        }

        auto br = b.Get(dc, D2D1::ColorF(1, 1, 1, 1));
        if (w) {
            const double cc[6][3] = {{6, 12, 1}, {30, 8, 0.9}, {18, 17, 1.1}, {44, 15, 1}, {-2, 6, 1.1}, {60, 10, 1}};
            int count = w->cover > 0.8 ? 6 : w->cover > 0.05 ? std::max(1, (int)std::lround(w->cover * 4)) : 0;
            D2D1_COLOR_F cloudC = night ? Col(90, 98, 120) : (w->cover > 0.8 || w->rain > 0 || w->snow > 0) ? Col(212, 217, 225) : Col(255, 255, 255);
            double span = W + 24;
            br->SetColor(cloudC);
            br->SetOpacity(night ? 0.85f : 0.95f);
            for (int i = 0; i < count; i++) {
                double cx = std::fmod(std::fmod(cc[i][0] + t * (2 + i) + 12, span) + span, span) - 12;
                CloudShape(dc, br, cx, cc[i][1], cc[i][2]);
            }
            br->SetOpacity(1);
            if (w->fog > 0) {
                auto puff = night ? gfx.Disc(170, 178, 192) : gfx.Disc(255, 255, 255);
                for (auto& f : fogs) {
                    float fx = (float)(std::fmod(f.x + t * f.s, W + f.w) - f.w);
                    Blit(dc, puff, fx, (float)f.y - 5, fx + (float)f.w, (float)f.y + 5, (float)((night ? 0.45 : 0.8) * w->fog));
                }
            }
            if (w->rain > 0) {
                br->SetColor(night ? Col(190, 210, 255, 0.8) : Col(60, 100, 160, 0.75));
                size_t n = (size_t)std::lround(drops.size() * std::max(0.4, w->rain));
                for (size_t i = 0; i < n && i < drops.size(); i++) {
                    auto& d = drops[i];
                    d.y += d.v * dt;
                    d.x += 3 * dt;
                    if (d.y > 32) { d.y = -2; d.x = Rnd(0, W + 4); }
                    dc->DrawLine(D2D1::Point2F((float)(d.x - 0.6), (float)(d.y - 3)), D2D1::Point2F((float)d.x, (float)d.y), br, 0.7f);
                }
            }
            if (w->snow > 0 || w->hail) {
                br->SetColor(night ? Col(232, 237, 246, 0.9) : Col(255, 255, 255));
                for (auto& f : flakes) {
                    f.y += f.v * dt * (w->hail ? 5 : 1);
                    f.p += dt * 2;
                    f.x += (w->blizzard ? 14 : 0) * dt * (w->blizzard ? 3 : 1);
                    if (f.y > 30) { f.y = -2; f.x = Rnd(0, W + 2); }
                    if (f.x > W + 2) f.x = -2;
                    FillCircle(dc, br, (float)(f.x + std::sin(f.p) * 1.2), (float)f.y, w->hail ? 0.9f : 0.8f);
                }
            }
            if (w->thunder) {
                nextFlash -= dt;
                if (nextFlash <= 0) { flashV = 0.2; nextFlash = 2.5 + Rnd(0, 3); }
                if (flashV > 0) {
                    flashV -= dt;
                    FillRectC(dc, b, 0, 0, W, HT, Col(255, 255, 245, 0.55 * std::max(0.0, flashV) / 0.2));
                }
            }
            if (!night && w->rainbow) {
                const int cols[5][3] = {{255, 70, 70}, {255, 190, 60}, {90, 200, 100}, {70, 150, 255}, {160, 90, 220}};
                for (int i = 0; i < 5; i++) {
                    br->SetColor(Col(cols[i][0], cols[i][1], cols[i][2], 0.55));
                    D2D1_ELLIPSE e = D2D1::Ellipse(D2D1::Point2F(W * 0.62f, HT + 10), 22 - i * 1.1f, 22 - i * 1.1f);
                    dc->DrawEllipse(&e, br, 0.9f);
                }
            }
            if (night && w->aurora > 0) {
                auto g = LinearBrush(dc, D2D1::Point2F(0, HT), D2D1::Point2F(0, 0),
                                     {{0, Col(90, 235, 155, 0.45 * w->aurora * sky.stars * (0.8 + 0.2 * std::sin(t * 0.5)))}, {1, Col(90, 235, 155, 0)}});
                FillRectBrush(dc, g.get(), 0, 0, W, HT);
            }
        } else if (!night) {
            br->SetColor(D2D1::ColorF(1, 1, 1, 0.9f));
            CloudShape(dc, br, W * 0.62, HT * 0.62, 1);
        }
        dc->PopLayer();
        br->SetColor(night ? D2D1::ColorF(1, 1, 1, 0.16f) : D2D1::ColorF(1, 1, 1, 0.35f));
        dc->DrawRoundedRectangle(&rr, br, 1 / scale);
        dc->SetTransform(prev);
    }
};



// ============================================================================
// Text animations. Digits roll per position, like the iOS clock: only the digit
// that changed moves, with a little spring and motion blur. Words change with a
// wave across the letters: old letters fade and drift up, new ones rise from below
// one after another.
// ============================================================================

static double Spring(double p) {
    if (p <= 0) return 0;
    if (p >= 1) return 1;
    return 1 - std::exp(-6.5 * p) * std::cos(8.5 * p);
}

static double EaseOutBack(double p) {
    if (p <= 0) return 0;
    if (p >= 1) return 1;
    const double c1 = 1.70158, c3 = c1 + 1;
    return 1 + c3 * std::pow(p - 1, 3) + c1 * std::pow(p - 1, 2);
}

static double EaseOutCubic(double p) { return 1 - std::pow(1 - Clamp01(p), 3); }

// Character positions in a string (x of each character and its width).
static std::vector<std::pair<float, float>> CharBoxes(IDWriteTextFormat* f, const std::wstring& s, bool tabular) {
    auto& cache = MyTextCaches().boxes;
    auto key = std::make_tuple(f, s, tabular);
    if (auto it = cache.find(key); it != cache.end()) return it->second;
    if (cache.size() > 800) cache.clear();
    std::vector<std::pair<float, float>> r;
    auto l = CachedLayout(f, s, tabular);
    if (!l) return std::vector<std::pair<float, float>>(s.size(), {0.f, 0.f});  // callers index by character
    for (UINT32 i = 0; i < s.size(); i++) {
        float x = 0, y = 0;
        DWRITE_HIT_TEST_METRICS m{};
        l->HitTestTextPosition(i, FALSE, &x, &y, &m);
        r.push_back({x, m.width});
    }
    cache[key] = r;
    return r;
}

class RollingNumber {
   public:
    std::wstring cur, prev;
    double t0 = -1e9;
    bool up = true;

    void Set(const std::wstring& s, double now, double oldVal = NAN, double newVal = NAN) {
        if (s == cur) return;
        if (cur.empty()) { cur = s; return; }
        prev = cur;
        cur = s;
        t0 = now;
        up = std::isnan(oldVal) || std::isnan(newVal) ? true : newVal >= oldVal;
    }

    bool Animating(double now) const { return now - t0 < 1.2; }

    // x = left edge, y = top of the line, lineH = line height (clipped to it).
    void Draw(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* br, IDWriteTextFormat* f, float x, float y, float lineH, D2D1_COLOR_F c,
              double now, bool alignRight = false, float width = 0) {
        auto boxesNew = CharBoxes(f, cur, true);
        float wNew = boxesNew.empty() ? 0 : boxesNew.back().first + boxesNew.back().second;
        float baseNew = alignRight ? x + width - wNew : x;
        if (!Animating(now) || prev.empty()) {
            DrawTextAt(dc, br, f, cur, baseNew, y, c, true);
            return;
        }
        auto boxesOld = CharBoxes(f, prev, true);
        float wOld = boxesOld.empty() ? 0 : boxesOld.back().first + boxesOld.back().second;
        float baseOld = alignRight ? x + width - wOld : x;

        D2D1_RECT_F clip = D2D1::RectF(std::min(baseNew, baseOld) - 4, y - 2, std::max(baseNew + wNew, baseOld + wOld) + 4, y + lineH + 2);

        dc->PushAxisAlignedClip(&clip, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        // Match characters from the end: "°" and units stay put, the digits roll.
        size_t n = std::max(cur.size(), prev.size());
        float dist = lineH * 0.95f * (up ? 1 : -1);
        for (size_t j = 0; j < n; j++) {
            bool hasNew = j < cur.size(), hasOld = j < prev.size();
            wchar_t cn = hasNew ? cur[cur.size() - 1 - j] : 0;
            wchar_t co = hasOld ? prev[prev.size() - 1 - j] : 0;
            float xn = hasNew ? baseNew + boxesNew[cur.size() - 1 - j].first : 0;
            float xo = hasOld ? baseOld + boxesOld[prev.size() - 1 - j].first : 0;
            double p = Clamp01((now - t0 - 0.045 * j) / 0.6);
            if (hasNew && hasOld && cn == co) {
                // Same character: it just slides to its new position if the width changed.
                float xx = xo + (xn - xo) * (float)EaseOutCubic(p);
                DrawTextAt(dc, br, f, std::wstring(1, cn), xx, y, c, true);
                continue;
            }
            double e = Spring(p);
            if (hasOld) {
                float oy = (float)(-e * dist);
                D2D1_COLOR_F co2 = c;
                co2.a = c.a * (float)Clamp01(1 - p * 1.6);
                if (co2.a > 0.01f) {
                    DrawTextAt(dc, br, f, std::wstring(1, co), xo, y + oy, co2, true);
                    // Motion blur: a faint copy slightly behind.
                    D2D1_COLOR_F ghost = co2;
                    ghost.a *= 0.3f * (float)(1 - p);
                    DrawTextAt(dc, br, f, std::wstring(1, co), xo, y + oy + dist * 0.12f, ghost, true);
                }
            }
            if (hasNew) {
                float ny = (float)((1 - e) * dist);
                D2D1_COLOR_F cn2 = c;
                cn2.a = c.a * (float)Clamp01(p * 1.4);
                DrawTextAt(dc, br, f, std::wstring(1, cn), xn, y + ny, cn2, true);
                if (p < 0.6) {
                    D2D1_COLOR_F ghost = cn2;
                    ghost.a *= 0.3f * (float)(1 - p / 0.6);
                    DrawTextAt(dc, br, f, std::wstring(1, cn), xn, y + ny + dist * 0.12f, ghost, true);
                }
            }
        }
        dc->PopAxisAlignedClip();
    }
};

class WaveText {
   public:
    std::wstring cur, prev;
    double t0 = -1e9;

    void Set(const std::wstring& s, double now) {
        if (s == cur) return;
        if (cur.empty()) { cur = s; return; }
        prev = cur;
        cur = s;
        t0 = now;
    }

    bool Animating(double now) const { return now - t0 < 0.25 + 0.03 * std::max(cur.size(), prev.size()) + 0.6; }

    void Draw(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* br, IDWriteTextFormat* f, float x, float y, D2D1_COLOR_F c, double now,
              float maxW = 0) {
        if (!Animating(now) || prev.empty()) {
            DrawClipped(dc, br, f, cur, x, y, c, maxW);
            return;
        }
        double el = now - t0;
        // Old letters: in a wave from left to right they fade, lift and shrink.
        auto bo = CharBoxes(f, prev, false);
        for (size_t i = 0; i < prev.size(); i++) {
            double p = Clamp01((el - 0.016 * i) / 0.26);
            if (p >= 1) continue;
            D2D1_COLOR_F cc = c;
            cc.a = c.a * (float)(1 - EaseOutCubic(p));
            DrawTextAt(dc, br, f, std::wstring(1, prev[i]), x + bo[i].first, y - (float)(EaseOutCubic(p) * 5), cc, false);
        }
        // New letters: rise from below with a slight overshoot, one after another.
        auto bn = CharBoxes(f, cur, false);
        for (size_t i = 0; i < cur.size(); i++) {
            double p = Clamp01((el - 0.14 - 0.028 * i) / 0.42);
            if (p <= 0) continue;
            double e = EaseOutBack(p);
            D2D1_COLOR_F cc = c;
            cc.a = c.a * (float)Clamp01(p * 1.5);
            float xx = x + bn[i].first + (float)((1 - EaseOutCubic(p)) * 2.5);
            DrawTextAt(dc, br, f, std::wstring(1, cur[i]), xx, y + (float)((1 - e) * 7), cc, false);
        }
    }

    static void DrawClipped(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* br, IDWriteTextFormat* f, const std::wstring& s, float x, float y,
                            D2D1_COLOR_F c, float maxW) {
        if (maxW <= 0) {
            DrawTextAt(dc, br, f, s, x, y, c);
            return;
        }
        // Layout with "…" comes from the cache: the capsule description is drawn every frame.
        auto& cache = MyTextCaches().trimmed;
        auto key = std::make_tuple(f, s, maxW);
        auto it = cache.find(key);
        if (it == cache.end()) {
            if (cache.size() > 300) cache.clear();
            auto l = Layout(f, s, maxW);
            if (!l) return;
            DWRITE_TRIMMING tr{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
            com_ptr<IDWriteInlineObject> ell;
            g_dwFactory->CreateEllipsisTrimmingSign(f, ell.put());
            l->SetTrimming(&tr, ell.get());
            it = cache.emplace(key, l).first;
        }
        if (!br) return;
        br->SetColor(c);
        dc->DrawTextLayout(D2D1::Point2F(x, y), it->second.get(), br, D2D1_DRAW_TEXT_OPTIONS_NONE);
    }
};



// ============================================================================
// Taskbar: finding the XAML, capsule on the left, sky behind the icons, frame loop.
// ============================================================================

namespace Controls = winrt::Windows::UI::Xaml::Controls;
namespace Media = winrt::Windows::UI::Xaml::Media;
namespace Hosting = winrt::Windows::UI::Xaml::Hosting;

static void PanelToggle(RECT anchorPx);  // 07-panel
static void PanelNotify();

// --- taskbar.dll symbols: path from the taskbar window to its XAML ----------

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void* taskbarHostSharedPtr);
static CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;
using TaskbarHost_FrameHeight_t = int(WINAPI*)(void* pThis);
static TaskbarHost_FrameHeight_t TaskbarHost_FrameHeight_Original = nullptr;
using RefCountBase_Decref_t = void(WINAPI*)(void* pThis);
static RefCountBase_Decref_t RefCountBase_Decref_Original = nullptr;
static void* CTaskBand_ITaskListWndSite_vftable = nullptr;

static bool HookTaskbarSymbols() {
    HMODULE module = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        LOG(L"taskbar.dll not loaded");
        return false;
    }
    // Addresses only (no function hooks), so no conflict with mods that hook
    // the same taskbar.dll functions.
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"}, &CTaskBand_ITaskListWndSite_vftable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
         &CTaskBand_GetTaskbarHost_Original},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"}, &TaskbarHost_FrameHeight_Original},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"}, &RefCountBase_Decref_Original},
    };
    return WindhawkUtils::HookSymbols(module, taskbarDllHooks, std::size(taskbarDllHooks));
}

static HWND FindTaskbarWindow() {
    HWND h = nullptr;
    while ((h = FindWindowExW(nullptr, h, L"Shell_TrayWnd", nullptr)) != nullptr) {
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        if (pid == GetCurrentProcessId()) return h;
    }
    return nullptr;
}

static XamlRoot GetTaskbarXamlRoot(HWND taskbar) {
    if (!CTaskBand_GetTaskbarHost_Original || !TaskbarHost_FrameHeight_Original || !RefCountBase_Decref_Original ||
        !CTaskBand_ITaskListWndSite_vftable)
        return nullptr;
    HWND band = (HWND)GetPropW(taskbar, L"TaskbandHWND");
    if (!band) return nullptr;
    void* taskBand = (void*)GetWindowLongPtrW(band, 0);
    if (!taskBand) return nullptr;
    void* site = taskBand;
    for (int i = 0;; i++) {
        if (*(void**)site == CTaskBand_ITaskListWndSite_vftable) break;
        if (i == 20) return nullptr;
        site = (void**)site + 1;
    }
    void* hostPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(site, hostPtr);
    struct Release {
        void* r;
        ~Release() { if (r) RefCountBase_Decref_Original(r); }
    } rel{hostPtr[1]};
    if (!hostPtr[0]) return nullptr;
    // The offset of the taskbar element is read from TaskbarHost::FrameHeight's
    // code (same as XamlRootFromTaskbarHostSharedPtr in taskbar-multirow).
    size_t offset = 0;
#if defined(_M_X64)
    // 48:83EC XX | sub rsp,XX
    // 48:83C1 XX | add rcx,XX
    const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
    if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 && b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F)
        offset = b[7];
#elif defined(_M_ARM64)
    // 7f2303d5 pacibsp
    // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
    // fd030091 mov     fp, sp
    // 080c41f8 ldr     x8, [x0, #XX]!
    const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
    if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD && p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00)
        offset = (p[3] >> 12) & 0xFF;
#else
#error "Unsupported architecture"
#endif
    if (!offset) {
        static bool logged = false;
        if (!logged) LOG(L"unsupported TaskbarHost::FrameHeight code");
        logged = true;
        return nullptr;
    }
    auto unk = *(::IUnknown**)((BYTE*)hostPtr[0] + offset);
    if (!unk) return nullptr;
    FrameworkElement el{nullptr};
    unk->QueryInterface(winrt::guid_of<FrameworkElement>(), winrt::put_abi(el));
    return el ? el.XamlRoot() : nullptr;
}

// Run a function on the window's thread (XAML is accessible only from it).
// A message that timed out isn't cancelled: Windows will deliver it later. So
// the job lives here with a sequence number, not on the caller's stack; a late
// message with an old number finds nothing.
static UINT g_runMsg = 0;
static std::mutex g_runCallers;  // one at a time: two hooks would run the job twice
static std::mutex g_runState;
static std::shared_ptr<std::function<void()>> g_runJob;
static LPARAM g_runSeq = 0;

static LRESULT CALLBACK RunHookProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        auto cwp = (const CWPSTRUCT*)lParam;
        if (cwp->message == g_runMsg) {
            std::shared_ptr<std::function<void()>> job;
            {
                std::lock_guard lk(g_runState);
                if (cwp->lParam == g_runSeq) job = std::move(g_runJob);
            }
            if (job) (*job)();
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

static bool RunOnWindowThread(HWND hwnd, std::function<void()> fn) {
    if (!g_runMsg) g_runMsg = RegisterWindowMessageW(L"Skyglass_RunOnWindowThread");
    DWORD tid = GetWindowThreadProcessId(hwnd, nullptr);
    if (!tid) return false;
    if (tid == GetCurrentThreadId()) {
        fn();
        return true;
    }
    std::lock_guard callers(g_runCallers);
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunHookProc, nullptr, tid);
    if (!hook) return false;
    LPARAM seq;
    {
        std::lock_guard lk(g_runState);
        seq = ++g_runSeq;
        g_runJob = std::make_shared<std::function<void()>>(std::move(fn));
    }
    DWORD_PTR res = 0;
    LRESULT ok = SendMessageTimeoutW(hwnd, g_runMsg, 0, seq, SMTO_NORMAL, 4000, &res);
    UnhookWindowsHookEx(hook);
    std::lock_guard lk(g_runState);
    bool ran = !g_runJob;  // job was taken = done (or running right now)
    g_runJob = nullptr;
    return ok != 0 && ran;
}

// --- Finding elements ---------------------------------------------------------

static FrameworkElement FindChild(DependencyObject parent, std::function<bool(FrameworkElement const&)> pred, int depth = 0) {
    if (!parent || depth > 40) return nullptr;
    int n = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < n; i++) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i).try_as<FrameworkElement>();
        if (!child) continue;
        if (pred(child)) return child;
        if (auto r = FindChild(child, pred, depth + 1)) return r;
    }
    return nullptr;
}

static FrameworkElement FindDirect(DependencyObject parent, const wchar_t* name) {
    if (!parent) return nullptr;
    int n = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < n; i++) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i).try_as<FrameworkElement>();
        if (child && child.Name() == name) return child;
    }
    return nullptr;
}

// Debug: dump the taskbar element tree to the log (dev-dumptree.flag, one-shot).
static void DumpTree(FrameworkElement const& el, UIElement const& root, int depth) {
    if (!el || depth > 14 || el.Visibility() != Visibility::Visible || el.ActualWidth() < 1) return;
    wf::Point p{};
    try { p = el.TransformToVisual(root).TransformPoint({0, 0}); } catch (...) {}
    LOG(L"%*s%s '%s' x=%.0f y=%.0f w=%.0f h=%.0f", depth * 2, L"", winrt::get_class_name(el).c_str(), el.Name().c_str(),
        p.X, p.Y, el.ActualWidth(), el.ActualHeight());
    int n = Media::VisualTreeHelper::GetChildrenCount(el);
    for (int i = 0; i < n; i++)
        if (auto c = Media::VisualTreeHelper::GetChild(el, i).try_as<FrameworkElement>()) DumpTree(c, root, depth + 1);
}

// --- State on the taskbar thread ----------------------------------------------

// Render layer attached to a XAML element (SetElementChildVisual).
// The capsule is its own Grid (grid == anchor); the sky is a visual layer above the
// taskbar background (anchor is TaskbarBackground, no element of its own).
struct SurfaceHost {
    Controls::Grid grid{nullptr};
    FrameworkElement anchor{nullptr};
    wuc::SpriteVisual visual{nullptr};
    wuc::CompositionDrawingSurface surface{nullptr};
    float w = 0, h = 0, scale = 1;
};

// No destructor at process exit: XAML and composition objects must not be
// released under the loader lock. They are released on the taskbar thread on unload.
[[clang::no_destroy]] static struct TaskbarState {
    HWND taskbar = nullptr;
    bool injected = false;
    Gfx gfx;
    Brushes brushes;
    SceneSprites sprites;
    wuc::Compositor compositor{nullptr};
    wuc::CompositionGraphicsDevice graphics{nullptr};
    SurfaceHost cap, sky;
    Controls::Grid rootGrid{nullptr};

    winrt::event_token renderingToken{};
    bool rendering = false;
    DispatcherTimer timer{nullptr};
    int timerFps = 0;
    double lastFrame = 0, lastTick = 0;
    uint32_t seenVersion = ~0u;  // "nothing seen yet": even version 0 shows "Loading…"
    WeatherData data;
    Sky skyNow;
    double lastSkyCalc = 0;
    CapsuleScene capsule;
    SkyScene band, bandLeaving;
    double leavingAlpha = 0;
    RollingNumber tempText;
    WaveText descText;
    double hover = 0, hoverT = 0, press = 0, pressT = 0;
    bool darkTaskbar = true;
    double lastThemeCheck = 0;
    double lastLightCalc = 0;
    double appliedOffset = -1;
    double lastVisCheck = 0;
    bool skyMissing = false;  // no taskbar background (different build, another mod): no sky
    bool bgHidden = false;    // background hidden by another mod
    bool skyOff = false;      // sky not visible: energy saver or hidden background
    bool capShown = true;
    winrt::event_token deviceReplacedToken{};
    double nextFrame = 0;
    bool paused = false;
    bool saver = false;      // energy saver: no sky behind the icons, only the capsule is animated
    bool lightText = true;   // white capsule text (by theme or by background brightness)
    double lastSample = 0;
} g_tb;

static std::atomic<bool> g_unloading{false};

static bool SystemUsesDarkTheme(bool apps) {
    if (DevFlag(L"dark")) return true;  // test the dark theme without changing Windows settings
    DWORD v = 1, size = sizeof(v);
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 apps ? L"AppsUseLightTheme" : L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &size);
    return v == 0;
}

static bool EnsureGraphics() {
    if (g_tb.graphics) return true;
    if (!g_tb.gfx.d2d && !g_tb.gfx.Create()) return false;
    auto interop = g_tb.compositor.as<ABI::Windows::UI::Composition::ICompositorInterop>();
    winrt::check_hresult(interop->CreateGraphicsDevice(g_tb.gfx.d2d.get(),
        reinterpret_cast<ABI::Windows::UI::Composition::ICompositionGraphicsDevice**>(winrt::put_abi(g_tb.graphics))));
    // GPU "lost" (sleep, driver): recreate and keep drawing.
    g_tb.deviceReplacedToken = g_tb.graphics.RenderingDeviceReplaced([](auto&&, auto&&) {
        LOG(L"rendering device replaced");
        g_tb.sprites = SceneSprites{};
        g_tb.brushes = Brushes{};  // a brush from the old device can't draw on the new one
    });
    return true;
}

static void SizeHost(SurfaceHost& h) {
    if (!h.anchor) return;
    float w = (float)h.anchor.ActualWidth(), hh = (float)h.anchor.ActualHeight();
    float scale = 1;
    if (auto xr = h.anchor.XamlRoot()) scale = (float)xr.RasterizationScale();
    if (w < 1 || hh < 1) return;
    if (std::abs(w - h.w) < 0.5f && std::abs(hh - h.h) < 0.5f && scale == h.scale && h.surface) return;
    h.w = w;
    h.h = hh;
    h.scale = scale;
    h.visual.Size({w, hh});
    winrt::Windows::Graphics::SizeInt32 px{(int)std::ceil(w * scale), (int)std::ceil(hh * scale)};
    if (!h.surface) {
        h.surface = g_tb.graphics.CreateDrawingSurface2(px, winrt::Windows::Graphics::DirectX::DirectXPixelFormat::B8G8R8A8UIntNormalized,
                                                       winrt::Windows::Graphics::DirectX::DirectXAlphaMode::Premultiplied);
        auto brush = g_tb.compositor.CreateSurfaceBrush(h.surface);
        brush.Stretch(wuc::CompositionStretch::Fill);
        h.visual.Brush(brush);
    } else {
        h.surface.Resize(px);
    }
}

// New device after losing the GPU (sleep, driver update).
static bool RecreateDevice() {
    g_tb.sprites = SceneSprites{};
    g_tb.brushes = Brushes{};  // a brush from the old device can't draw on the new one
    if (!g_tb.gfx.Create()) return false;  // try again on the next frame
    auto gi = g_tb.graphics.as<SkyInterop::ICompositionGraphicsDeviceInterop>();
    gi->SetRenderingDevice(g_tb.gfx.d2d.get());
    return true;
}

template <typename F>
static void DrawOn(SurfaceHost& h, F&& draw) {
    if (!h.surface || h.w < 1) return;
    if (!g_tb.gfx.dc && !RecreateDevice()) return;
    auto interop = h.surface.as<SkyInterop::ICompositionDrawingSurfaceInterop>();
    com_ptr<ID2D1DeviceContext> dc;
    POINT off{};
    HRESULT hr = interop->BeginDraw(nullptr, __uuidof(ID2D1DeviceContext), dc.put_void(), &off);
    static int failures = 0;
    if (FAILED(hr) && failures++ < 5) LOG(L"BeginDraw failed %08X", (unsigned)hr);
    if (FAILED(hr)) {
        if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET || hr == D2DERR_RECREATE_TARGET) {
            LOG(L"device lost (%08X), recreating", (unsigned)hr);
            RecreateDevice();
        }
        return;
    }
    dc->SetTransform(D2D1::Matrix3x2F::Scale(h.scale, h.scale) * D2D1::Matrix3x2F::Translation((float)off.x, (float)off.y));
    D2D1_RECT_F clear = D2D1::RectF(0, 0, h.w, h.h);
    dc->PushAxisAlignedClip(&clear, D2D1_ANTIALIAS_MODE_ALIASED);
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    // The shared solid brush is created once; if that fails, skip the frame.
    if (g_tb.brushes.Get(dc.get(), D2D1::ColorF(0, 0, 0, 0))) draw(dc.get());
    dc->PopAxisAlignedClip();
    interop->EndDraw();
}

// --- Capsule ------------------------------------------------------------------

static const float kCapW = 182;

static void DrawCapsuleFrame(ID2D1DeviceContext* dc, double dt, double now) {
    auto& s = g_tb;
    float W = s.cap.w, H = s.cap.h;
    auto br = s.brushes.Get(dc, D2D1::ColorF(1, 1, 1, 1));
    // Hover highlight, like the taskbar buttons.
    s.hover += (s.hoverT - s.hover) * std::min(1.0, dt * 12);
    s.press += (s.pressT - s.press) * std::min(1.0, dt * 18);
    double bgA = s.hover * 0.075 - s.press * 0.03;
    if (bgA > 0.003) {
        D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(D2D1::RectF(0, 2, W, H - 2), 6, 6);
        br->SetColor(s.lightText ? D2D1::ColorF(1, 1, 1, (float)bgA) : D2D1::ColorF(0, 0, 0, (float)(bgA * 0.75)));
        dc->FillRoundedRectangle(&rr, br);
    }
    // Sky capsule: grows slightly with a spring on hover.
    float ch = 26, cw = 66;
    float sc = (float)(1 + 0.06 * s.hover - 0.03 * s.press);
    float cx = 6 + cw / 2, cy = H / 2;
    if (s.hover > 0.02) {
        auto glow = s.gfx.Disc(140, 180, 255);
        float gw = cw * 0.75f * sc, gh = ch * 1.1f * sc;
        Blit(dc, glow, cx - gw, cy - gh, cx + gw, cy + gh, (float)(0.22 * s.hover));
    }
    s.capsule.Draw(dc, s.gfx, s.brushes, cx - cw * sc / 2, cy - ch * sc / 2, cw * sc, ch * sc, dt);

    // Text: temperature (rolling digits) and description (letter wave).
    D2D1_COLOR_F fg = s.lightText ? D2D1::ColorF(1, 1, 1, 1) : Col(27, 27, 31);
    D2D1_COLOR_F fg2 = s.lightText ? D2D1::ColorF(1, 1, 1, 0.72f) : Col(0, 0, 0, 0.62);
    float tx = 6 + cw + 9;
    auto fTemp = s.gfx.Format(L"Segoe UI Variable Text", 14.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    auto fDesc = s.gfx.Format(L"Segoe UI Variable Text", 11.5f);
    float lineT = 19, lineD = 15;
    float top = (H - (lineT + lineD - 2)) / 2;
    br = s.brushes.Get(dc, fg);
    s.tempText.Draw(dc, br, fTemp, tx, top, lineT, fg, now);
    s.descText.Draw(dc, br, fDesc, tx, top + lineT - 2, fg2, now, W - tx - 6);
}

// --- Frame --------------------------------------------------------------------

// Tooltip on hover and name for Narrator: place, weather,
// "feels like", update time.
static void UpdateCapsuleTip(WeatherData const& d) {
    auto& g = g_tb.cap.grid;
    if (!g) return;
    std::wstring tip;
    if (!d.place.name.empty()) tip = d.place.name + L"\n";
    if (d.valid) {
        tip += std::wstring(WmoText(d.cur.code, false)) + L", " + FmtTemp(d.cur.temp);
        if (!std::isnan(d.cur.feels)) tip += L"\n" + std::wstring(T(S_FEELS)) + L" " + FmtTemp(d.cur.feels);
        tip += L"\n" + std::wstring(T(S_UPDATED)) + L" " + FmtTime(d.fetchedAt);
        if (d.error) tip += L" · " + std::wstring(T(S_NO_CONNECTION));
    } else {
        tip += d.noPlace ? T(S_SETTINGS_HINT) : d.error ? T(S_NO_CONNECTION) : T(S_LOADING);
    }
    Controls::ToolTipService::SetToolTip(g, winrt::box_value(tip));
    Automation::AutomationProperties::SetName(g, tip);
}

static void UpdateData(double now) {
    auto& s = g_tb;
    uint32_t v = g_dataVersion.load();
    bool fresh = v != s.seenVersion;
    if (fresh) {
        s.seenVersion = v;
        s.data = Snapshot();
        Guard(L"tip", [&] { UpdateCapsuleTip(s.data); });
        if (!s.data.valid) {  // before the place check: "Loading…" is needed even while there is no place
            s.tempText.Set(L"—°", now / 1000.0);
            s.descText.Set(s.data.noPlace ? T(S_SET_CITY) : s.data.error ? T(S_NO_CONNECTION) : T(S_LOADING), now / 1000.0);
        }
    }
    if (!s.data.valid && !s.data.place.valid()) return;
    if (fresh || now - s.lastSkyCalc > 30000) {
        s.lastSkyCalc = now;
        // Effect preview expired: return to the real weather.
        if (s.data.demo) {
            auto d = Snapshot();
            if (!d.demo) s.data = d;
        }
        double skyTime = NowMs() + s.data.timeShiftMs;
        s.skyNow = SkyAt(skyTime, s.data.place.lat, s.data.place.lon);
        s.capsule.sky = s.skyNow;
        s.capsule.hasSky = true;
        s.band.timeShiftMs = s.data.timeShiftMs;
        bool wasNight = s.band.hasSky && s.band.sky.night != s.skyNow.night;
        if (wasNight && s.band.hasW) {
            s.bandLeaving = s.band;
            s.leavingAlpha = 1;
        }
        s.band.SetSky(s.skyNow, s.data.place);
    }
    if (fresh && s.data.valid) {
        s.capsule.SetWeather(s.data.sky);
        SkyScene before = s.band;
        if (s.band.SetWeather(s.data.sky) && before.hasW) {
            s.bandLeaving = before;
            s.leavingAlpha = 1;
        }
        s.tempText.Set(FmtTemp(s.data.cur.temp), now / 1000.0, s.tempText.cur.empty() ? NAN : 0, NAN);
        s.descText.Set(WmoText(s.data.cur.code, false), now / 1000.0);
    }
}

// --- When not to draw ----------------------------------------------------------

// Screen off: from a power notification (arrives on a system thread).
static std::atomic<bool> g_displayOff{false};
static HPOWERNOTIFY g_displayNotify = nullptr;
// GUID_CONSOLE_DISPLAY_STATE (missing from the MinGW libraries).
static const GUID kDisplayState = {0x6fe69556, 0x704a, 0x47a0, {0x8f, 0x24, 0xc2, 0x8d, 0x93, 0x6f, 0xda, 0x47}};

static ULONG CALLBACK OnDisplayState(PVOID, ULONG type, PVOID setting) {
    auto* ps = (POWERBROADCAST_SETTING*)setting;
    if (type == PBT_POWERSETTINGCHANGE && ps && ps->PowerSetting == kDisplayState && ps->DataLength >= sizeof(DWORD))
        g_displayOff = *(DWORD*)ps->Data == 0;
    return 0;
}

static void WatchDisplayState(bool on) {
    // DEVICE_NOTIFY_SUBSCRIBE_PARAMETERS and DEVICE_NOTIFY_CALLBACK (2) are missing from the MinGW headers.
    struct { ULONG(CALLBACK* cb)(PVOID, ULONG, PVOID); PVOID ctx; } static params{OnDisplayState, nullptr};
    if (on && !g_displayNotify)
        PowerSettingRegisterNotification(&kDisplayState, 2, (HANDLE)&params, &g_displayNotify);
    if (!on && g_displayNotify) {
        PowerSettingUnregisterNotification(g_displayNotify);
        g_displayNotify = nullptr;
        g_displayOff = false;
    }
}

// Taskbar covered by a fullscreen window (game, video, presentation, F11)
// on its monitor. A maximized window doesn't count: with auto-hide it is also
// full-screen, and the taskbar slides out over it.
static bool TaskbarCovered(HWND taskbar) {
    HWND fg = GetForegroundWindow();
    if (!fg || fg == taskbar || IsZoomed(fg) || !IsWindowVisible(fg)) return false;
    wchar_t cls[64]{};
    GetClassNameW(fg, cls, 64);
    if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW")) return false;  // desktop
    HMONITOR mon = MonitorFromWindow(taskbar, MONITOR_DEFAULTTOPRIMARY);
    if (MonitorFromWindow(fg, MONITOR_DEFAULTTONULL) != mon) return false;
    MONITORINFO mi{sizeof(mi)};
    RECT r{};
    if (!GetMonitorInfoW(mon, &mi) || !GetWindowRect(fg, &r)) return false;
    return r.left <= mi.rcMonitor.left && r.top <= mi.rcMonitor.top && r.right >= mi.rcMonitor.right && r.bottom >= mi.rcMonitor.bottom;
}

// Auto-hide: the taskbar has slid off the screen edge, leaving a strip of a couple of pixels.
static bool TaskbarSlidAway(HWND taskbar) {
    RECT r{};
    MONITORINFO mi{sizeof(mi)};
    if (!GetWindowRect(taskbar, &r) || !GetMonitorInfoW(MonitorFromWindow(taskbar, MONITOR_DEFAULTTOPRIMARY), &mi)) return false;
    RECT vis{};
    if (!IntersectRect(&vis, &r, &mi.rcMonitor)) return true;
    return vis.bottom - vis.top < 6;
}

// Timer rate comes from settings; "auto" = 60 fps on AC power, 30 on battery.
// Windows energy saver: hide the sky behind the icons, only the capsule
// animates. Taskbar not visible (screen off or covered by a fullscreen window):
// no drawing, two checks per second.
static void SyncTimer() {
    auto& s = g_tb;
    SYSTEM_POWER_STATUS ps{};
    bool havePower = GetSystemPowerStatus(&ps) != 0;
    bool battery = DevFlag(L"battery") || (havePower && ps.ACLineStatus == 0);
    int fps = CurrentSettings().frameRate;
    if (fps == 0) fps = battery ? 30 : 60;
    bool saver = DevFlag(L"saver") || (havePower && (ps.SystemStatusFlag & 1));
    if (saver != s.saver) {
        s.saver = saver;
        LOG(L"energy saver %s", saver ? L"on: sky behind icons hidden" : L"off");
    }
    // Another mod's theme hid the taskbar background (Taskbar Styler, docks): our
    // sky layer is attached to it and invisible along with it, so don't draw it for nothing,
    // and pick the capsule text color from the actual background.
    bool bgHidden = false;
    if (s.sky.anchor)
        Guard(L"bg check", [&] {
            bgHidden = s.sky.anchor.Visibility() != Visibility::Visible || s.sky.anchor.Opacity() < 0.05 || s.sky.anchor.ActualWidth() < 1;
        });
    if (bgHidden != s.bgHidden) {
        s.bgHidden = bgHidden;
        LOG(L"taskbar background %s", bgHidden ? L"hidden by another mod: sky off" : L"visible");
    }
    bool skyOff = saver || bgHidden;
    if (skyOff != s.skyOff) {
        s.skyOff = skyOff;
        s.lastSample = 0;
        if (s.sky.visual) s.sky.visual.IsVisible(!skyOff);
    }
    bool paused = g_displayOff || TaskbarCovered(s.taskbar) || TaskbarSlidAway(s.taskbar);
    if (paused != s.paused) {
        s.paused = paused;
        wchar_t cls[64]{};
        if (paused && !g_displayOff) GetClassNameW(GetForegroundWindow(), cls, 64);
        LOG(L"taskbar %s %s", paused ? L"hidden, animation paused:" : L"visible, animation resumed", paused ? (g_displayOff ? L"display off" : cls) : L"");
    }
    if (paused) fps = 2;
    if (s.timer && s.timerFps != fps) {
        if (!paused) LOG(L"taskbar animation %d fps (%s)", fps, battery ? L"battery" : L"power");
        s.timerFps = fps;
        // The Windows timer fires in 15.6 ms steps and rounds the interval up:
        // 16 ms becomes 31 (32 fps), 33 ms becomes 47 (21 fps). So we tick
        // twice as often as needed and draw only once 0.6 of the period has passed (OnRendering).
        s.timer.Interval(std::chrono::milliseconds(std::max(1, 500 / fps)));
    }
}

static RECT CapsuleScreenRect();
static void ApplyCapsuleOffset();

// Average brightness (0..1) of a screen rectangle, from a sample of a few pixels.
static double ScreenLuma(int x, int y, int w, int h) {
    if (w < 1 || h < 1) return -1;
    HDC scr = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(scr);
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(mem, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    double luma = -1;
    if (bmp) {
        HGDIOBJ old = SelectObject(mem, bmp);
        if (BitBlt(mem, 0, 0, w, h, scr, x, y, SRCCOPY)) {
            double sum = 0;
            auto* px = (const uint8_t*)bits;
            for (int i = 0; i < w * h; i++) sum += 0.2126 * px[i * 4 + 2] + 0.7152 * px[i * 4 + 1] + 0.0722 * px[i * 4];
            luma = sum / (w * h) / 255;
        }
        SelectObject(mem, old);
        DeleteObject(bmp);
    }
    DeleteDC(mem);
    ReleaseDC(nullptr, scr);
    return luma;
}

// Capsule text color. With the sky behind the icons: from the Windows theme (the sky
// is drawn to match it). Without the sky the taskbar background can be anything (stylers, accent
// color, acrylic over the wallpaper), so we look at actual pixels: a strip above the capsule
// where we draw nothing, every 2 seconds, with hysteresis so the color doesn't flicker.
static void UpdateTextColor(double now) {
    auto& s = g_tb;
    bool skyShown = s.sky.anchor && !s.skyOff;
    if (skyShown) {
        s.lightText = s.darkTaskbar;
        return;
    }
    if (now - s.lastSample < 2000 || s.hover > 0.01) return;
    s.lastSample = now;
    RECT r = CapsuleScreenRect();
    int pad = (r.right - r.left) / 10;
    double l = ScreenLuma(r.left + pad, r.top + 1, r.right - r.left - 2 * pad, 2);
    if (l < 0) return;
    if (s.lightText && l > 0.58) s.lightText = false;
    else if (!s.lightText && l < 0.48) s.lightText = true;
    if (g_perfLog) LOG(L"taskbar luma %.2f -> %s text", l, s.lightText ? L"white" : L"dark");
}

static int g_frameCount = 0;

static void OnRendering() {
    auto& s = g_tb;
    if (!s.injected || g_unloading) return;
    double now = MonoMs();
    if (now - s.lastVisCheck > 500) {
        s.lastVisCheck = now;
        ApplyCapsuleOffset();  // both the frame rate and the capsule position (icons and tray change)
    }
    if (s.paused) return;
    if (g_frameCount < 3)
        LOG(L"frame %d: cap %.0fx%.0f@%.2f sky %.0fx%.0f data %d", g_frameCount, s.cap.w, s.cap.h, s.cap.scale, s.sky.w, s.sky.h, (int)s.data.valid);
    g_frameCount++;
    // Scheduled frames: the next one comes exactly one period after the scheduled time,
    // not the actual one, so the average rate is accurate at any timer granularity.
    double period = 1000.0 / std::max(1, s.timerFps);
    if (now + 2 < s.nextFrame) return;
    s.nextFrame = now - s.nextFrame > period ? now + period : s.nextFrame + period;
    double dt = std::min(0.05, (now - s.lastFrame) / 1000.0);
    if (s.lastFrame == 0) dt = 1 / 30.0;
    s.lastFrame = now;
    static double perfMs = 0;
    static int perfFrames = 0, perfGrad = 0;
    LARGE_INTEGER q0, q1, qf;
    QueryPerformanceCounter(&q0);
    int gr0 = g_gradientCount.load();
    struct PerfLog {
        LARGE_INTEGER& q0;
        int gr0;
        ~PerfLog() {
            LARGE_INTEGER q1, qf;
            QueryPerformanceCounter(&q1);
            QueryPerformanceFrequency(&qf);
            perfMs += (q1.QuadPart - q0.QuadPart) * 1000.0 / qf.QuadPart;
            perfGrad += g_gradientCount.load() - gr0;
            if (++perfFrames == 300) {
                if (g_perfLog) LOG(L"taskbar perf: %.2f ms, gradients %.1f per frame", perfMs / 300, perfGrad / 300.0);
                perfMs = 0;
                perfFrames = perfGrad = 0;
            }
        }
    } perfLog{q0, gr0};
    (void)q1; (void)qf;

    Guard(L"frame", [&] {
        if (now - s.lastThemeCheck > 2000) {
            s.lastThemeCheck = now;
            bool dark = SystemUsesDarkTheme(false);
            if (dark != s.darkTaskbar) {
                s.darkTaskbar = dark;
                s.band.dark = dark;
                if (s.band.hasW) s.band.Build();
            }
        }
        UpdateData(now);
        UpdateTextColor(now);
        SizeHost(s.cap);
        if (s.sky.anchor) SizeHost(s.sky);

        // Light on the band comes from the capsule; precipitation under the capsule is paler.
        if (s.sky.anchor && s.cap.grid && now - s.lastLightCalc > 1500) {
            s.lastLightCalc = now;
            Guard(L"light", [&] {
                auto tr = s.cap.grid.TransformToVisual(s.sky.anchor);
                auto p = tr.TransformPoint({0, 0});
                s.band.lightAt = D2D1::Point2F((float)p.X + 6 + 33, (float)p.Y + s.cap.h / 2);
                s.band.rects = {D2D1::RectF((float)p.X, (float)p.Y, (float)p.X + s.cap.w, (float)p.Y + s.cap.h)};
            });
        }

        double secs = now / 1000.0;
        static double capMs = 0, skyMs = 0;
        static int partFrames = 0;
        auto qms = [] { LARGE_INTEGER c, f; QueryPerformanceCounter(&c); QueryPerformanceFrequency(&f); return c.QuadPart * 1000.0 / f.QuadPart; };
        double c0 = qms();
        if (s.capShown) DrawOn(s.cap, [&](ID2D1DeviceContext* dc) { DrawCapsuleFrame(dc, dt, secs); });  // don't draw it while hidden
        double c1 = qms();
        capMs += c1 - c0;
        struct SkyTime { double& acc; double t0; decltype(qms)& q; int& n; double& cap;
            ~SkyTime() { acc += q() - t0; if (++n == 300) { if (g_perfLog) LOG(L"taskbar parts: capsule %.2f ms, sky %.2f ms", cap / 300, acc / 300); acc = cap = 0; n = 0; } } };
        SkyTime skyTime{skyMs, qms(), qms, partFrames, capMs};
        if (s.sky.anchor && !s.skyOff) {
            s.band.Resize(s.sky.w, s.sky.h, s.sky.scale);
            DrawOn(s.sky, [&](ID2D1DeviceContext* dc) {
                s.band.Draw(dc, s.gfx, s.brushes, s.sprites, dt);
                if (s.leavingAlpha > 0) {
                    s.leavingAlpha = std::max(0.0, s.leavingAlpha - dt / 2);
                    D2D1_LAYER_PARAMETERS1 lp = D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                                       D2D1::IdentityMatrix(), (float)Smooth(s.leavingAlpha), nullptr);
                    dc->PushLayer(&lp, nullptr);
                    s.bandLeaving.Draw(dc, s.gfx, s.brushes, s.sprites, dt);
                    dc->PopLayer();
                }
            });
        }
    });
}

static void ShowContextMenu(Controls::Grid const& anchor, wf::Point pos) {
    Controls::MenuFlyout menu;
    auto data = Snapshot();
    if (data.place.valid()) {
        Controls::MenuFlyoutItem place;
        std::wstring name = data.place.name.empty() ? std::wstring(T(S_HERE)) : data.place.name;
        place.Text(L"\U0001F4CD " + name);
        place.IsEnabled(false);
        menu.Items().Append(place);
        menu.Items().Append(Controls::MenuFlyoutSeparator());
    }
    Controls::MenuFlyoutItem refresh;
    refresh.Text(T(S_REFRESH));
    refresh.Click([](auto&&, auto&&) { RequestRefresh(true); });
    menu.Items().Append(refresh);

    Controls::MenuFlyoutSubItem effects;
    effects.Text(T(S_SHOW_EFFECTS));
    struct D { StrId s; const wchar_t* k; };
    static const D demos[] = {{S_E_RAIN, L"rain"}, {S_E_SHOWER, L"shower"}, {S_E_THUNDER, L"thunder"}, {S_E_HAIL, L"hail"},
                              {S_E_SNOW, L"snow"}, {S_E_BLIZZARD, L"blizzard"}, {S_E_FOG, L"fog"}, {S_E_RAINBOW, L"rainbow"},
                              {S_E_SUNSET, L"sunset"}, {S_E_SUNRISE, L"sunrise"}, {S_E_NIGHT, L"night"}, {S_E_AURORA, L"aurora"},
                              {S_E_METEORS, L"meteors"}};
    for (auto& d : demos) {
        Controls::MenuFlyoutItem it;
        it.Text(T(d.s));
        std::wstring kind = d.k;
        it.Click([kind](auto&&, auto&&) { StartDemo(kind); PanelNotify(); });
        effects.Items().Append(it);
    }
    effects.Items().Append(Controls::MenuFlyoutSeparator());
    Controls::MenuFlyoutItem back;
    back.Text(T(S_REAL_WEATHER));
    back.IsEnabled(data.demo);
    back.Click([](auto&&, auto&&) { StopDemo(); PanelNotify(); });
    effects.Items().Append(back);
    menu.Items().Append(effects);

    Controls::Primitives::FlyoutShowOptions opt;
    opt.Position(pos);
    opt.Placement(Controls::Primitives::FlyoutPlacementMode::TopEdgeAlignedLeft);
    menu.ShowAt(anchor, opt);
}

static RECT CapsuleScreenRect() {
    RECT r{};
    Guard(L"capsuleRect", [&] {
        auto& c = g_tb.cap;
        auto tr = c.grid.TransformToVisual(nullptr);
        auto p = tr.TransformPoint({0, 0});
        // XAML island coordinates → screen: relative to the taskbar window.
        RECT wr{};
        GetWindowRect(g_tb.taskbar, &wr);
        float s = c.scale;
        r.left = wr.left + (LONG)(p.X * s);
        r.top = wr.top + (LONG)(p.Y * s);
        r.right = r.left + (LONG)(c.w * s);
        r.bottom = r.top + (LONG)(c.h * s);
    });
    return r;
}

// Same XAML object? Different interfaces of one object have different
// pointers, so compare as IInspectable.
static bool SameObj(wf::IInspectable const& a, wf::IInspectable const& b) {
    return a && b && winrt::get_abi(a.as<wf::IInspectable>()) == winrt::get_abi(b.as<wf::IInspectable>());
}

// Where to place the capsule (DIPs from the taskbar's left edge). At the left edge with the
// margin from settings, if that spot is free. Otherwise (icons on the left, widgets button,
// other mods) on the right, just before the notification area and whatever
// adjoins it: that's where Windows puts widgets when icons are left-aligned. No room anywhere
// (taskbar packed with icons): NAN, and the capsule is hidden so it doesn't cover icons.
static double FindCapsuleX() {
    auto& s = g_tb;
    auto root = s.rootGrid;
    double W = root.ActualWidth();
    std::vector<std::pair<double, double>> busy;
    auto add = [&](FrameworkElement const& e) {
        if (!e || e.Visibility() != Visibility::Visible || e.ActualWidth() < 1 || e.Opacity() < 0.01) return;
        auto p = e.TransformToVisual(root).TransformPoint({0, 0});
        if (p.X < -1000 || p.X > W) return;  // recycled list items are parked off-screen
        busy.push_back({p.X, p.X + e.ActualWidth()});
    };
    auto kids = root.Children();
    for (uint32_t i = 0; i < kids.Size(); i++) {
        auto e = kids.GetAt(i).try_as<FrameworkElement>();
        if (!e || SameObj(e, s.cap.grid)) continue;
        auto name = e.Name();
        if (name == L"BackgroundControl" || name == L"GripperControl" || name == L"ScreenEdgeStroke") continue;
        if (name == L"TaskbarFrameRepeater") {  // icons: Start, Search, Widgets, apps
            int n = Media::VisualTreeHelper::GetChildrenCount(e);
            for (int j = 0; j < n; j++) add(Media::VisualTreeHelper::GetChild(e, j).try_as<FrameworkElement>());
            continue;
        }
        add(e);  // other mods' elements
    }
    // The notification area is a separate window on top of the taskbar.
    double scale = root.XamlRoot() ? root.XamlRoot().RasterizationScale() : 1;
    RECT tr{}, wr{};
    GetWindowRect(s.taskbar, &wr);
    HWND tray = FindWindowExW(s.taskbar, nullptr, L"TrayNotifyWnd", nullptr);
    if (tray && IsWindowVisible(tray) && GetWindowRect(tray, &tr) && tr.right > tr.left)
        busy.push_back({(tr.left - wr.left) / scale, W + 1});
    // Other mods' windows on top of the taskbar (e.g. Taskbar Weather) are child
    // windows of Shell_TrayWnd that aren't in the XAML. System ones are skipped.
    static const wchar_t* sys[] = {L"Windows.UI.Composition.DesktopWindowContentBridge", L"Windows.UI.Core.CoreWindow", L"Start",
                                   L"TrayDummySearchControl", L"TrayNotifyWnd", L"ReBarWindow32"};
    for (HWND c = nullptr; (c = FindWindowExW(s.taskbar, c, nullptr, nullptr)) != nullptr;) {
        wchar_t cls[96]{};
        GetClassNameW(c, cls, 96);
        if (!IsWindowVisible(c) || std::any_of(std::begin(sys), std::end(sys), [&](const wchar_t* n) { return !wcscmp(cls, n); })) continue;
        RECT cr{};
        if (GetWindowRect(c, &cr) && cr.right - cr.left > 2 && cr.bottom > wr.top && cr.top < wr.bottom)
            busy.push_back({(cr.left - wr.left) / scale, (cr.right - wr.left) / scale});
    }

    const double gap = 6;
    auto hit = [&](double x) -> const std::pair<double, double>* {
        for (auto& b : busy)
            if (x < b.second + gap && x + kCapW > b.first - gap) return &b;
        return nullptr;
    };
    double left = CurrentSettings().capsuleOffset;
    if (left + kCapW <= W && !hit(left)) return left;
    double x = W - kCapW;
    for (int i = 0; i < 64 && x >= 0; i++) {
        auto b = hit(x);
        if (!b) return x;
        x = b->first - gap - kCapW;
    }
    return NAN;
}

static void ApplyCapsuleOffset() {
    auto& s = g_tb;
    SyncTimer();
    if (!s.cap.grid || !s.rootGrid) return;
    double x = NAN;
    Guard(L"place", [&] { x = FindCapsuleX(); });
    bool show = !std::isnan(x);
    if (show != (s.cap.grid.Visibility() == Visibility::Visible)) {
        s.cap.grid.Visibility(show ? Visibility::Visible : Visibility::Collapsed);
        s.capShown = show;
        s.hoverT = s.pressT = 0;  // hidden under the cursor: PointerExited won't arrive
        LOG(L"capsule %s", show ? L"shown" : L"hidden: no free space on the taskbar");
    }
    if (show && std::abs(x - s.appliedOffset) > 0.5) {
        s.appliedOffset = x;
        s.cap.grid.Margin(ThicknessHelper::FromLengths(x, 0, 0, 0));
        s.lastLightCalc = 0;
        s.hoverT = s.pressT = 0;  // moved out from under the cursor: PointerExited won't arrive
        LOG(L"capsule at x=%.0f", x);
    }
}

static void RemoveInjected() {
    auto& s = g_tb;
    if (s.rendering) {
        Media::CompositionTarget::Rendering(s.renderingToken);
        s.rendering = false;
    }
    if (s.timer) {
        s.timer.Stop();
        s.timer = nullptr;
    }
    // Re-injection creates a new graphics device: drop the old handler (also on unload).
    if (s.graphics && s.deviceReplacedToken) s.graphics.RenderingDeviceReplaced(s.deviceReplacedToken);
    s.deviceReplacedToken = {};
    for (auto* h : {&s.cap, &s.sky}) {
        Guard(L"remove", [&] {
            if (h->grid) {
                if (auto parent = Media::VisualTreeHelper::GetParent(h->grid).try_as<Controls::Panel>()) {
                    uint32_t idx = 0;
                    if (parent.Children().IndexOf(h->grid, idx)) parent.Children().RemoveAt(idx);
                }
            }
            // Only clear the child visual if it is still ours: an element has one
            // child visual, and another mod may have set its own since.
            if (h->anchor && h->visual && SameObj(Hosting::ElementCompositionPreview::GetElementChildVisual(h->anchor), h->visual))
                Hosting::ElementCompositionPreview::SetElementChildVisual(h->anchor, nullptr);
        });
        *h = SurfaceHost{};
    }

    s.injected = false;
    s.rootGrid = nullptr;
}

static bool CreateHost(SurfaceHost& h, const wchar_t* name) {
    h.grid = Controls::Grid();
    h.grid.Name(name);
    h.anchor = h.grid;
    h.visual = g_tb.compositor.CreateSpriteVisual();
    Hosting::ElementCompositionPreview::SetElementChildVisual(h.grid, h.visual);
    h.grid.SizeChanged([](auto&&, auto&&) { g_tb.lastLightCalc = 0; });
    return true;
}

// Insert the capsule and sky (or make sure they are already inserted). Taskbar thread.
static void EnsureInjected() {
    auto& s = g_tb;
    if (g_unloading) return;
    HWND taskbar = FindTaskbarWindow();
    if (!taskbar) return;
    // Vertical taskbar (the Vertical Taskbar mod rotates its content):
    // the capsule would lie on its side, so we stay out.
    RECT tr{};
    static bool loggedVertical = false;
    if (GetWindowRect(taskbar, &tr) && tr.bottom - tr.top > tr.right - tr.left) {
        if (!loggedVertical) LOG(L"vertical taskbar: not supported, staying off");
        loggedVertical = true;
        if (s.injected) RemoveInjected();
        return;
    }
    loggedVertical = false;
    auto xamlRoot = GetTaskbarXamlRoot(taskbar);
    if (!xamlRoot) return;
    auto content = xamlRoot.Content().try_as<FrameworkElement>();
    auto frame = FindChild(content, [](FrameworkElement const& e) { return winrt::get_class_name(e) == L"Taskbar.TaskbarFrame"; });
    if (!frame) return;
    auto root = FindDirect(frame, L"RootGrid").try_as<Controls::Grid>();
    if (!root) return;
    if (DevFlag(L"dumptree")) {
        DeleteFileW((g_storageDir + L"\\dev-dumptree.flag").c_str());
        LOG(L"--- taskbar tree");
        DumpTree(frame, root, 0);
        LOG(L"--- end of tree");
    }

    auto st = CurrentSettings();
    // Compare as the same object (IInspectable): different interfaces of one object
    // have different pointers, and == for Grid and DependencyObject is always false.
    auto same = [](wf::IInspectable const& a, wf::IInspectable const& b) {
        return a && b && winrt::get_abi(a.as<wf::IInspectable>()) == winrt::get_abi(b.as<wf::IInspectable>());
    };
    bool capOk = s.cap.grid && same(Media::VisualTreeHelper::GetParent(s.cap.grid), root);
    bool skyWanted = st.skyBehindIcons && !DevFlag(L"nosky");
    auto findBackground = [&] {
        FrameworkElement bg{nullptr};
        auto kids = root.Children();
        for (uint32_t i = 0; i < kids.Size() && !bg; i++)
            if (winrt::get_class_name(kids.GetAt(i)) == L"Taskbar.TaskbarBackground") bg = kids.GetAt(i).try_as<FrameworkElement>();
        return bg;
    };
    // No background: don't rebuild everything every 3 seconds until it appears.
    bool skyOk = !skyWanted ? !s.sky.anchor
                 : s.sky.anchor ? Media::VisualTreeHelper::GetParent(s.sky.anchor) != nullptr
                                : s.skyMissing && !findBackground();
    if (s.injected && capOk && skyOk && same(s.rootGrid, root)) {
        ApplyCapsuleOffset();
        return;
    }
    if (s.injected) {
        LOG(L"reinject: cap %d sky %d root %d", (int)capOk, (int)skyOk, (int)same(s.rootGrid, root));
        RemoveInjected();
    }

    s.taskbar = taskbar;
    s.rootGrid = root;
    s.compositor = Hosting::ElementCompositionPreview::GetElementVisual(root).Compositor();
    s.graphics = nullptr;
    if (!EnsureGraphics()) return;
    s.darkTaskbar = SystemUsesDarkTheme(false);
    s.band.dark = s.darkTaskbar;
    s.band.mode = SkyScene::Band;
    s.band.cloudAlpha = 0.32;
    s.band.floor = false;

    // The sky is a visual layer above the taskbar background fill (TaskbarBackground),
    // under the icons. We don't add elements to the taskbar tree: any extra
    // stretched element in RootGrid or in the background template crashes Explorer's XAML.
    s.skyMissing = false;
    if (skyWanted) {
        FrameworkElement bg = findBackground();
        if (bg) {
            s.sky.anchor = bg;
            s.sky.visual = s.compositor.CreateSpriteVisual();
            s.sky.visual.IsVisible(!s.skyOff);
            Hosting::ElementCompositionPreview::SetElementChildVisual(bg, s.sky.visual);
        } else {
            s.skyMissing = true;
            LOG(L"TaskbarBackground not found");
        }
    }
    // The capsule goes on the left in RootGrid, on top.
    CreateHost(s.cap, L"SkyglassCapsule");
    s.cap.grid.Width(kCapW);
    s.cap.grid.HorizontalAlignment(HorizontalAlignment::Left);
    s.cap.grid.VerticalAlignment(VerticalAlignment::Stretch);
    s.capShown = true;
    s.appliedOffset = -1;
    ApplyCapsuleOffset();
    Media::SolidColorBrush transparent;
    transparent.Color(winrt::Windows::UI::ColorHelper::FromArgb(0, 0, 0, 0));
    s.cap.grid.Background(transparent);
    int cols = root.ColumnDefinitions().Size(), rows = root.RowDefinitions().Size();
    if (cols > 1) Controls::Grid::SetColumnSpan(s.cap.grid, cols);
    if (rows > 1) Controls::Grid::SetRowSpan(s.cap.grid, rows);
    s.cap.grid.PointerEntered([](auto&&, auto&&) { g_tb.hoverT = 1; });
    s.cap.grid.PointerExited([](auto&&, auto&&) { g_tb.hoverT = 0; g_tb.pressT = 0; });
    s.cap.grid.PointerPressed([](auto&&, auto&&) { g_tb.pressT = 1; });
    s.cap.grid.PointerReleased([](auto&&, auto&&) { g_tb.pressT = 0; });
    s.cap.grid.PointerCanceled([](auto&&, auto&&) { g_tb.pressT = 0; });
    s.cap.grid.Tapped([](auto&&, Input::TappedRoutedEventArgs const& e) {
        e.Handled(true);
        PanelToggle(CapsuleScreenRect());
    });
    s.cap.grid.RightTapped([](auto&& sender, Input::RightTappedRoutedEventArgs const& e) {
        e.Handled(true);
        Guard(L"menu", [&] { ShowContextMenu(g_tb.cap.grid, e.GetPosition(g_tb.cap.grid)); });
    });
    if (!DevFlag(L"nocap")) root.Children().Append(s.cap.grid);

    s.seenVersion = ~0u;
    s.lastSkyCalc = 0;
    s.lastLightCalc = 0;
    // Frames come from a dispatcher timer at the rate from settings. Not CompositionTarget::Rendering:
    // subscribing to it makes the taskbar XAML run at the display refresh rate
    // (up to 240 Hz), while we draw via Composition and don't need XAML frames.
    if (!s.timer) {
        s.timer = DispatcherTimer();
        s.timerFps = 0;
        s.timer.Interval(std::chrono::milliseconds(33));
        // An exception from a XAML handler crashes Explorer (stowed exception).
        s.timer.Tick([](auto&&, auto&&) { Guard(L"tick", OnRendering); });
        s.timer.Start();
        SyncTimer();  // the actual rate, from settings and power source
    }
    s.injected = true;
    LOG(L"injected (sky behind icons: %d)", (int)(bool)s.sky.anchor);
}

// Watchdog: every 3 seconds checks that the capsule and sky are in place.
[[clang::no_destroy]] static std::thread g_injectorThread;
static std::atomic<bool> g_injectorStop{false};
static std::condition_variable g_injectorWake;
static std::mutex g_injectorWakeMutex;  // shared with StopInjector, so a stop signal can't be missed

static void StartPanelThread();

static void InjectorThread() {
    bool started = false;
    while (!g_injectorStop) {
        if (HWND tb = FindTaskbarWindow()) {
            // The mod loads into every explorer.exe (folder windows, "open folder"
            // calls from other programs). Weather and the forecast window are only needed
            // in the process that hosts the taskbar.
            if (!started) {
                started = true;
                StartDataThread();
                StartPanelThread();
                WatchDisplayState(true);
            }
            RunOnWindowThread(tb, [] { Guard(L"EnsureInjected", [] { EnsureInjected(); }); });
        }
        std::unique_lock lk(g_injectorWakeMutex);
        g_injectorWake.wait_for(lk, std::chrono::seconds(3), [] { return g_injectorStop.load(); });
    }
}

static void StartInjector() {
    g_injectorStop = false;
    g_injectorThread = std::thread(InjectorThread);
}

static void StopInjector() {
    {
        std::lock_guard lk(g_injectorWakeMutex);
        g_injectorStop = true;
    }
    g_injectorWake.notify_all();
    if (g_injectorThread.joinable()) g_injectorThread.join();
    if (HWND tb = FindTaskbarWindow()) {
        // Everything created on the taskbar thread is released there too: during
        // DLL unload, destructors run under the loader lock, and releasing
        // composition objects from there hangs the Windhawk engine.
        // If that didn't get through (taskbar busy), retry: a timer left
        // ticking into an unloaded DLL is guaranteed to crash Explorer.
        auto release = [] {
            Guard(L"RemoveInjected", [] { RemoveInjected(); });
            Guard(L"release", [] {
                auto& s = g_tb;
                s.gfx.Reset();
                s = TaskbarState{};  // everything else, here on the taskbar thread
                ClearTextCaches();
            });
        };
        for (int i = 0; i < 5 && !RunOnWindowThread(tb, release); i++) LOG(L"release on taskbar thread timed out, retry");
    }
}



// ============================================================================
// Forecast panel: its own window on its own thread (DirectComposition + Direct2D),
// DWM acrylic background. Port of panel.html / panel.js / ambient.js / icons.js.
// ============================================================================

// --- Paths from SVG (icons use the same paths as in SkyWidget) --------------

// Parser for a subset of SVG path: M L H V A C S Q Z (and lowercase). SVG arcs
// map one-to-one to D2D arcs.
static com_ptr<ID2D1PathGeometry> ParseSvgPath(const wchar_t* d, bool filled) {
    com_ptr<ID2D1PathGeometry> g;
    if (!EnsureFactories() || FAILED(g_d2dFactory->CreatePathGeometry(g.put()))) return nullptr;
    com_ptr<ID2D1GeometrySink> s;
    g->Open(s.put());
    s->SetFillMode(D2D1_FILL_MODE_ALTERNATE);
    const wchar_t* p = d;
    auto skip = [&] { while (*p == L' ' || *p == L',' || *p == L'\n') p++; };
    auto num = [&]() -> float {
        skip();
        wchar_t* end = nullptr;
        double v = wcstod(p, &end);
        p = end;
        return (float)v;
    };
    auto flag = [&]() -> bool {
        skip();
        bool v = *p == L'1';
        p++;
        return v;
    };
    auto hasNum = [&] {
        skip();
        return (*p >= L'0' && *p <= L'9') || *p == L'-' || *p == L'.' || *p == L'+';
    };
    float cx = 0, cy = 0, sx = 0, sy = 0, lcx = 0, lcy = 0;  // current point, figure start, last control point
    bool open = false;
    wchar_t cmd = 0, prevCmd = 0;
    auto begin = [&](float x, float y) {
        if (open) s->EndFigure(D2D1_FIGURE_END_OPEN);
        s->BeginFigure(D2D1::Point2F(x, y), filled ? D2D1_FIGURE_BEGIN_FILLED : D2D1_FIGURE_BEGIN_HOLLOW);
        open = true;
        sx = x;
        sy = y;
    };
    while (*p) {
        skip();
        if (!*p) break;
        if ((*p >= L'A' && *p <= L'Z') || (*p >= L'a' && *p <= L'z')) cmd = *p++;
        else if (cmd == L'M') cmd = L'L';
        else if (cmd == L'm') cmd = L'l';
        bool rel = cmd >= L'a';
        float ox = rel ? cx : 0, oy = rel ? cy : 0;
        switch (cmd) {
            case L'M': case L'm': {
                float x = num() + ox, y = num() + oy;
                begin(x, y);
                cx = x; cy = y;
                break;
            }
            case L'L': case L'l': {
                float x = num() + ox, y = num() + oy;
                s->AddLine(D2D1::Point2F(x, y));
                cx = x; cy = y;
                break;
            }
            case L'H': case L'h': cx = num() + ox; s->AddLine(D2D1::Point2F(cx, cy)); break;
            case L'V': case L'v': cy = num() + oy; s->AddLine(D2D1::Point2F(cx, cy)); break;
            case L'A': case L'a': {
                float rx = num(), ry = num(), rot = num();
                bool large = flag(), sweep = flag();
                float x = num() + ox, y = num() + oy;
                s->AddArc(D2D1::ArcSegment(D2D1::Point2F(x, y), D2D1::SizeF(rx, ry), rot,
                                           sweep ? D2D1_SWEEP_DIRECTION_CLOCKWISE : D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE,
                                           large ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL));
                cx = x; cy = y;
                break;
            }
            case L'C': case L'c': {
                float x1 = num() + ox, y1 = num() + oy, x2 = num() + ox, y2 = num() + oy, x = num() + ox, y = num() + oy;
                s->AddBezier(D2D1::BezierSegment(D2D1::Point2F(x1, y1), D2D1::Point2F(x2, y2), D2D1::Point2F(x, y)));
                lcx = x2; lcy = y2; cx = x; cy = y;
                break;
            }
            case L'S': case L's': {
                bool smooth = prevCmd == L'C' || prevCmd == L'c' || prevCmd == L'S' || prevCmd == L's';
                float x1 = smooth ? 2 * cx - lcx : cx, y1 = smooth ? 2 * cy - lcy : cy;
                float x2 = num() + ox, y2 = num() + oy, x = num() + ox, y = num() + oy;
                s->AddBezier(D2D1::BezierSegment(D2D1::Point2F(x1, y1), D2D1::Point2F(x2, y2), D2D1::Point2F(x, y)));
                lcx = x2; lcy = y2; cx = x; cy = y;
                break;
            }
            case L'Q': case L'q': {
                float x1 = num() + ox, y1 = num() + oy, x = num() + ox, y = num() + oy;
                s->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(x1, y1), D2D1::Point2F(x, y)));
                cx = x; cy = y;
                break;
            }
            case L'Z': case L'z':
                if (open) s->EndFigure(D2D1_FIGURE_END_CLOSED);
                open = false;
                cx = sx; cy = sy;
                break;
            default: p++; break;
        }
        prevCmd = cmd;
        if (cmd == L'Z' || cmd == L'z') continue;
        if (!hasNum()) continue;
    }
    if (open) s->EndFigure(D2D1_FIGURE_END_OPEN);
    s->Close();
    return g;
}

// Shared D2D factory resources (paths, stroke styles), see g_d2dFactory.

static std::mutex g_geoMutex;
[[clang::no_destroy]] static std::map<std::pair<std::wstring, bool>, com_ptr<ID2D1PathGeometry>> g_svgCache;
[[clang::no_destroy]] static com_ptr<ID2D1StrokeStyle> g_strokeRound;
[[clang::no_destroy]] static com_ptr<ID2D1StrokeStyle> g_strokeDash;

static ID2D1PathGeometry* SvgPath(const wchar_t* d, bool filled) {
    auto& cache = g_svgCache;
    std::lock_guard lock(g_geoMutex);
    auto key = std::make_pair(std::wstring(d), filled);
    auto it = cache.find(key);
    if (it != cache.end()) return it->second.get();
    return (cache[key] = ParseSvgPath(d, filled)).get();
}

static ID2D1StrokeStyle* RoundStroke(bool dashed = false) {
    std::lock_guard lock(g_geoMutex);
    auto& r = dashed ? g_strokeDash : g_strokeRound;
    if (!r && EnsureFactories()) {
        float dashes[] = {2, 3};
        auto props = D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND, 10,
                                                 dashed ? D2D1_DASH_STYLE_CUSTOM : D2D1_DASH_STYLE_SOLID, 0);
        if (dashed) props.startCap = props.endCap = props.dashCap = D2D1_CAP_STYLE_FLAT;
        g_d2dFactory->CreateStrokeStyle(props, dashed ? dashes : nullptr, dashed ? 2 : 0, r.put());
    }
    return r.get();
}

// Wh_ModUninit, after all threads are joined. The D2D factory is
// multithreaded, so its resources may be released from this thread.
static void ReleaseSharedGraphics() {
    {
        std::lock_guard lock(g_geoMutex);
        g_svgCache.clear();
        g_strokeRound = nullptr;
        g_strokeDash = nullptr;
    }
    {
        std::lock_guard lock(g_gradCache.m);
        g_gradCache.sets.clear();
        g_gradCache.keep.clear();
    }
    {
        std::lock_guard lock(g_textCacheMutex);
        g_textCaches.clear();
    }
    std::lock_guard lock(g_factoryMutex);
    g_dwFactory = nullptr;
    g_d2dFactory = nullptr;
}

// Drawing in the icon's local coordinates: (x, y) is the top-left corner, size is the side.
struct LocalXf {
    ID2D1DeviceContext* dc;
    D2D1_MATRIX_3X2_F prev;
    LocalXf(ID2D1DeviceContext* d, float x, float y, float k) : dc(d) {
        dc->GetTransform(&prev);
        dc->SetTransform(D2D1::Matrix3x2F::Scale(k, k) * D2D1::Matrix3x2F::Translation(x, y) * prev);
    }
    ~LocalXf() { dc->SetTransform(prev); }
};

// Smooth "CSS animations" for icons: sine for swaying, linear cycles for drops.
static double Cyc(double t, double period, double delay = 0) {
    double v = std::fmod(t - delay, period) / period;
    return v < 0 ? v + 1 : v;
}

// --- Animated weather icons (icons.js) ----------------------------------------

static void IconSun(ID2D1DeviceContext* dc, Brushes& b, float cx, float cy, float r, double t, bool rays = true) {
    if (rays) {
        auto br = b.Get(dc, Col(255, 201, 77));
        double rot = Cyc(t, 14) * 2 * PI;
        for (int i = 0; i < 8; i++) {
            double a = i * PI / 4 + rot;
            dc->DrawLine(D2D1::Point2F(cx + (float)(std::cos(a) * (r + 3)), cy + (float)(std::sin(a) * (r + 3))),
                         D2D1::Point2F(cx + (float)(std::cos(a) * (r + 6)), cy + (float)(std::sin(a) * (r + 6))), br, 1.8f, RoundStroke());
        }
    }
    auto g = RadialBrush(dc, D2D1::Point2F(cx - r * 0.2f, cy - r * 0.3f), r * 1.4f, r * 1.4f, {{0, Col(255, 225, 138)}, {1, Col(255, 176, 32)}});
    FillCircle(dc, g.get(), cx, cy, r);
}

static void IconCloud(ID2D1DeviceContext* dc, float dx, float dy, float s, bool darkFill, double t, bool back) {
    // The cloud sways sideways (ease-in-out); the back one slower and in the other direction.
    double ph = back ? -std::sin(Cyc(t, 5.5) * 2 * PI) : std::sin(Cyc(t, 4) * 2 * PI);
    float bob = (float)(0.75 * (1 + ph));
    D2D1_MATRIX_3X2_F prev;
    dc->GetTransform(&prev);
    dc->SetTransform(D2D1::Matrix3x2F::Scale(s, s) * D2D1::Matrix3x2F::Translation(dx + bob, dy) * prev);
    auto g = darkFill ? LinearBrush(dc, D2D1::Point2F(0, 7.5f), D2D1::Point2F(0, 24), {{0, Col(170, 180, 198)}, {1, Col(118, 129, 154)}})
                      : LinearBrush(dc, D2D1::Point2F(0, 7.5f), D2D1::Point2F(0, 24), {{0, Col(255, 255, 255)}, {1, Col(207, 216, 230)}});
    dc->FillGeometry(SvgPath(L"M9 24h15a5.5 5.5 0 0 0 .6-10.97A7.5 7.5 0 0 0 10.2 15 4.6 4.6 0 0 0 9 24z", true), g.get());
    dc->SetTransform(prev);
}

static void IconDrops(ID2D1DeviceContext* dc, Brushes& b, int n, bool heavy, double t) {
    for (int i = 0; i < n; i++) {
        double p = Cyc(t, 1.1, i * 0.23);
        float x = 11 + i * (heavy ? 3.4f : 5.f);
        float off = (float)(-3 + p * 7);
        double a = p < 0.3 ? p / 0.3 : 1 - (p - 0.3) / 0.7;
        auto br = b.Get(dc, Col(127, 178, 255, a));
        dc->DrawLine(D2D1::Point2F(x, 25 + off), D2D1::Point2F(x - 1.2f, (heavy ? 29.5f : 28.5f) + off), br, 1.6f, RoundStroke());
    }
}

static void IconFlakes(ID2D1DeviceContext* dc, Brushes& b, int n, double t) {
    for (int i = 0; i < n; i++) {
        double p = Cyc(t, 2.2, i * 0.4);
        double a = p < 0.3 ? p / 0.3 : 1 - (p - 0.3) / 0.7;
        FillCircle(dc, b.Get(dc, Col(255, 255, 255, a)), 11 + i * 4.5f + (float)p, 26.5f - 3 + (float)(p * 7), 1.3f);
    }
}

static void IconBolt(ID2D1DeviceContext* dc, Brushes& b, double t) {
    // Flash: dim, double flicker, dim again.
    double p = Cyc(t, 3);
    double a = p < 0.08 ? 0.3 : p < 0.11 ? 1 : p < 0.14 ? 0.45 : p < 0.18 ? 1 : 0.3 + 0.7 * std::max(0.0, 1 - (p - 0.18) / 0.12);
    dc->FillGeometry(SvgPath(L"M17 19l-4 6h3.5l-2 5 5.5-7h-3.5l2-4z", true), b.Get(dc, Col(255, 213, 74, a)));
}

static void DrawWxIcon(ID2D1DeviceContext* dc, Brushes& b, Icon kind, float x, float y, float size, double t, double phase) {
    LocalXf xf(dc, x, y, size / 32);
    auto moon = [&](float cx, float cy, float sz) {
        DrawMoon(dc, b, cx, cy, sz, phase < 0.03 || phase > 0.97 ? 0.82 : phase, 1, phase < 0.5 ? 0.f : (float)PI);
    };
    switch (kind) {
        case Icon::ClearDay: IconSun(dc, b, 16, 16, 6.5f, t); break;
        case Icon::ClearNight: {
            moon(16, 16, 18);
            double a1 = 0.6 + 0.4 * std::cos(Cyc(t, 2.4) * 2 * PI), a2 = 0.6 + 0.4 * std::cos(Cyc(t, 2.4, 1.1) * 2 * PI);
            FillCircle(dc, b.Get(dc, Col(255, 255, 255, a1)), 25, 8, 0.9f);
            FillCircle(dc, b.Get(dc, Col(255, 255, 255, a2)), 7, 11, 0.7f);
            break;
        }
        case Icon::PartlyDay: IconSun(dc, b, 12, 12, 5, t); IconCloud(dc, 3, 2, 0.95f, false, t, false); break;
        case Icon::PartlyNight: moon(12, 11, 14); IconCloud(dc, 3, 2, 0.95f, false, t, false); break;
        case Icon::Cloudy: IconCloud(dc, -3, -3, 0.85f, true, t, true); IconCloud(dc, 2, 1, 1, false, t, false); break;
        case Icon::Fog: {
            IconCloud(dc, 1, -4, 0.95f, false, t, false);
            float fx = (float)(std::sin(Cyc(t, 3.5) * 2 * PI) + 1);
            auto br = b.Get(dc, Col(201, 209, 222));
            dc->DrawLine(D2D1::Point2F(6 + fx, 24), D2D1::Point2F(26 + fx, 24), br, 1.8f, RoundStroke());
            dc->DrawLine(D2D1::Point2F(9 + fx, 28), D2D1::Point2F(23 + fx, 28), br, 1.8f, RoundStroke());
            break;
        }
        case Icon::Drizzle: IconCloud(dc, 1, -4, 1, false, t, false); IconDrops(dc, b, 3, false, t); break;
        case Icon::Rain: IconCloud(dc, 1, -4, 1, true, t, false); IconDrops(dc, b, 4, false, t); break;
        case Icon::HeavyRain: IconCloud(dc, 1, -4, 1, true, t, false); IconDrops(dc, b, 5, true, t); break;
        case Icon::Sleet: IconCloud(dc, 1, -4, 1, true, t, false); IconDrops(dc, b, 2, false, t); IconFlakes(dc, b, 2, t + 0.5); break;
        case Icon::Snow: IconCloud(dc, 1, -4, 1, false, t, false); IconFlakes(dc, b, 4, t); break;
        case Icon::Thunder: IconCloud(dc, 1, -4, 1, true, t, false); IconBolt(dc, b, t); break;
        case Icon::Hail: IconCloud(dc, 1, -4, 1, true, t, false); IconBolt(dc, b, t); IconFlakes(dc, b, 2, t); break;
    }
}

// Small metric icons (24×24, stroke 2).
enum class StatIcon { Wind, Drop, Gauge, Uv, Eye, Sun };

static void DrawStatIcon(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* br, StatIcon k, float x, float y, float size) {
    LocalXf xf(dc, x, y, size / 24);
    auto st = [&](const wchar_t* d) { dc->DrawGeometry(SvgPath(d, false), br, 2, RoundStroke()); };
    switch (k) {
        case StatIcon::Wind: st(L"M3 8h11a3 3 0 1 0-3-3M3 12h16a3 3 0 1 1-3 3M3 16h7"); break;
        case StatIcon::Drop: st(L"M12 3s6 6.5 6 11a6 6 0 0 1-12 0c0-4.5 6-11 6-11z"); break;
        case StatIcon::Gauge: st(L"M4 16a8 8 0 1 1 16 0M12 16l4-5"); break;
        case StatIcon::Uv:
            dc->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(12, 12), 4, 4), br, 2);
            st(L"M12 2v2M12 20v2M2 12h2M20 12h2M5 5l1.5 1.5M17.5 17.5 19 19M5 19l1.5-1.5M17.5 6.5 19 5");
            break;
        case StatIcon::Eye:
            st(L"M2 12s3.5-7 10-7 10 7 10 7-3.5 7-10 7S2 12 2 12z");
            FillCircle(dc, br, 12, 12, 3);
            break;
        case StatIcon::Sun: st(L"M3 17h18M7 17a5 5 0 0 1 10 0M12 6v2M5.6 9.6 7 11M18.4 9.6 17 11"); break;
    }
}

// --- Panel-wide atmosphere (ambient.js: AmbientSky) ---------------------------

class AmbientSky {
   public:
    struct St { double x, y, r, p, sp, o; };
    struct Fg { double y, off, s, h; };
    std::vector<St> stars;
    std::vector<Fg> fog;
    float W = 0, H = 0;
    double t = 0, flash = 0;
    Sky sky;
    SkyWeather w;
    bool hasW = false, dark = true;

    void Resize(float w_, float h_) {
        if (W == w_ && H == h_) return;
        W = w_;
        H = h_;
        stars.clear();
        int n = (int)std::lround(W * H / 2600);
        for (int i = 0; i < n; i++) stars.push_back({Rnd(0, W), Rnd(0, H), Rnd(0.4, 1.1), Rnd(0, 6), Rnd(1, 3), Rnd(0.2, 0.8)});
        fog.clear();
        for (int i = 0; i < 5; i++) fog.push_back({0.25 + i * 0.17, Rnd(0, 200), Rnd(6, 14), Rnd(90, 140)});
    }

    void Step(ID2D1DeviceContext* dc, Brushes& b, double dt) {
        t += dt;
        bool night = sky.night;
        double nk = sky.stars;  // smooth "nightness": colors don't jump at sunset
        double cover = hasW ? w.cover : 0;
        RGBf c = sky.color;
        if (cover > 0.8) c = Mix(c, Mix(RGBf{150, 160, 176}, RGBf{38, 42, 54}, nk), 0.55);
        if (hasW && (w.rain > 0 || w.snow > 0 || w.thunder)) c = Mix(c, Mix(RGBf{120, 132, 150}, RGBf{30, 34, 46}, nk), 0.4);
        // Text must stay readable: in the dark theme the sky is muted toward dark, in the light theme toward light.
        RGBf base = dark ? RGBf{16, 18, 26} : RGBf{244, 246, 250};
        double k = dark ? 0.55 : 0.6;
        RGBf top = Mix(Mix(c, Mix(RGBf{40, 80, 160}, RGBf{4, 6, 18}, nk), 0.3), base, k);
        RGBf bottom = Mix(Mix(c, {255, 255, 255}, 0.1), base, k + 0.08);
        auto g = LinearBrush(dc, D2D1::Point2F(0, 0), D2D1::Point2F(0, H),
                             {{0, Col(top, 0.78)}, {0.55f, Col(Mix(top, bottom, 0.6), 0.72)}, {1, Col(bottom, 0.7)}});
        FillRectBrush(dc, g.get(), 0, 0, W, H);

        double glow = sky.glow * (1 - cover * 0.6);
        if (glow > 0.01) {
            float gx = sky.glowLeft ? 0 : W;
            auto gg = RadialBrush(dc, D2D1::Point2F(gx, H), H * 0.9f, H * 0.9f,
                                  {{0, Col(255, 120, 70, 0.42 * glow)}, {0.45f, Col(240, 140, 160, 0.18 * glow)}, {1, Col(255, 120, 70, 0)}});
            FillRectBrush(dc, gg.get(), 0, 0, W, H);
        }
        auto q = night ? sky.moon : sky.sun;
        if (q && *q > -0.05 && *q < 1.05) {
            float lx = (float)(Clamp01(*q) * W);
            auto lg = RadialBrush(dc, D2D1::Point2F(lx, -40), H * 0.75f, H * 0.75f,
                                  {{0, night ? Col(200, 210, 255, 0.12 * (1 - cover * 0.7)) : Col(255, 220, 140, 0.22 * (1 - cover * 0.7))},
                                   {1, D2D1::ColorF(0, 0, 0, 0)}});
            FillRectBrush(dc, lg.get(), 0, 0, W, H);
        }
        double starA = night ? sky.stars * (1 - cover * 0.9) * (hasW && w.fog > 0 ? 0.1 : 1) : 0;
        if (starA > 0.02 && dark) {
            auto br = b.Get(dc, D2D1::ColorF(1, 1, 1, 1));
            for (auto& s : stars) {
                br->SetOpacity((float)(starA * s.o * (0.5 + 0.5 * std::sin(t * s.sp + s.p))));
                FillCircle(dc, br, (float)s.x, (float)s.y, (float)s.r);
            }
            br->SetOpacity(1);
        }
        if (hasW && (w.fog > 0 || w.haze > 0)) {
            double a = (w.fog > 0 ? 0.16 : 0.08 * w.haze) * (night ? 0.6 : 1);
            for (auto& f : fog) {
                f.off = std::fmod(f.off + f.s * dt, W + 300);
                float y0 = (float)(f.y * H - f.h / 2 + std::sin(t * 0.2 + f.y * 9) * 10);
                auto fg = LinearBrush(dc, D2D1::Point2F(0, y0), D2D1::Point2F(0, y0 + (float)f.h),
                                      {{0, Col(220, 225, 232, 0)}, {0.5f, Col(220, 225, 232, a)}, {1, Col(220, 225, 232, 0)}});
                FillRectBrush(dc, fg.get(), (float)f.off - 300, y0, (float)f.off + W, y0 + (float)f.h);
            }
        }
        if (flash > 0) {
            flash -= dt;
            FillRectC(dc, b, 0, 0, W, H, Col(235, 240, 255, 0.35 * std::max(0.0, flash) / 0.3));
        }
    }
};

// --- Glass over the panel: drops, snow, frost, flash (GlassWeather) -----------

class GlassWeather {
   public:
    struct GDrop { double x, y, r, vy, life, a; };
    struct GTrail { double x, y, r, life; };
    struct GFlake { double x, y, v, r, p, z; };
    std::vector<GDrop> drops;
    std::vector<GTrail> trails;
    std::vector<GFlake> flakes;
    com_ptr<ID2D1Bitmap1> dropSprite, frost;
    float W = 0, H = 0, dpr = 1, frostW = 0, frostH = 0;
    double t = 0, flash = 0;
    SkyWeather w;
    bool hasW = false, night = false, cold = false;

    void Set(const SkyWeather& nw, bool isNight, double temp) {
        bool c = !std::isnan(temp) && temp < 1;
        if (hasW && nw == w && c == cold) return;
        w = nw;
        hasW = true;
        night = isNight;
        cold = c;
    }

    // Lens-like drop, made once: shadow at the bottom, highlight at the top.
    ID2D1Bitmap1* DropSprite(ID2D1DeviceContext* helper) {
        if (dropSprite) return dropSprite.get();
        dropSprite = SceneSprites::Target(helper, 64, 64);
        if (!dropSprite) return nullptr;
        com_ptr<ID2D1Image> old;
        helper->GetTarget(old.put());
        helper->SetTarget(dropSprite.get());
        helper->BeginDraw();
        helper->Clear(D2D1::ColorF(0, 0, 0, 0));
        helper->SetTransform(D2D1::IdentityMatrix());
        com_ptr<ID2D1GradientStopCollection> sc;
        D2D1_GRADIENT_STOP st[3] = {{0, Col(255, 255, 255, 0.55)}, {0.45f, Col(200, 220, 245, 0.16)}, {1, Col(20, 30, 50, 0.38)}};
        helper->CreateGradientStopCollection(st, 3, sc.put());
        com_ptr<ID2D1RadialGradientBrush> rb;
        helper->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties(D2D1::Point2F(32, 32), D2D1::Point2F(-9.6f, -11.2f), 32, 32), sc.get(), rb.put());
        if (rb) helper->FillEllipse(D2D1::Ellipse(D2D1::Point2F(32, 32), 29.4f, 32), rb.get());
        com_ptr<ID2D1SolidColorBrush> hb;
        helper->CreateSolidColorBrush(Col(255, 255, 255, 0.7), hb.put());
        helper->SetTransform(D2D1::Matrix3x2F::Rotation(-28.6f, D2D1::Point2F(21.8f, 19.8f)));
        if (hb) helper->FillEllipse(D2D1::Ellipse(D2D1::Point2F(21.8f, 19.8f), 7, 4.5f), hb.get());
        helper->SetTransform(D2D1::IdentityMatrix());
        helper->EndDraw();
        helper->SetTarget(old.get());
        return dropSprite.get();
    }

    ID2D1Bitmap1* FrostSprite(ID2D1DeviceContext* helper) {
        if (frost && frostW == W && frostH == H) return frost.get();
        frost = SceneSprites::Target(helper, (UINT)std::ceil(W * dpr), (UINT)std::ceil(H * dpr));
        if (!frost) return nullptr;
        frostW = W;
        frostH = H;
        com_ptr<ID2D1Image> old;
        helper->GetTarget(old.put());
        helper->SetTarget(frost.get());
        helper->BeginDraw();
        helper->Clear(D2D1::ColorF(0, 0, 0, 0));
        helper->SetTransform(D2D1::Matrix3x2F::Scale(dpr, dpr));
        auto edge = [&](float x0, float y0, float x1, float y1, float l, float tp, float r, float bt) {
            auto g = LinearBrush(helper, D2D1::Point2F(x0, y0), D2D1::Point2F(x1, y1), {{0, Col(235, 245, 255, 0.55)}, {1, Col(235, 245, 255, 0)}});
            FillRectBrush(helper, g.get(), l, tp, r, bt);
        };
        edge(0, 0, 0, 46, 0, 0, W, 46);
        edge(0, H, 0, H - 60, 0, H - 60, W, H);
        edge(0, 0, 38, 0, 0, 0, 38, H);
        edge(W, 0, W - 38, 0, W - 38, 0, W, H);
        com_ptr<ID2D1SolidColorBrush> br;
        helper->CreateSolidColorBrush(Col(255, 255, 255, 0.35), br.put());
        for (int i = 0; i < 140 && br; i++) {  // no brush: no frost lines, not a crash
            int side = i % 4;
            double px = side == 0 ? Rnd(0, W) : side == 1 ? Rnd(0, W) : side == 2 ? Rnd(0, 26) : Rnd(W - 26, W);
            double py = side == 0 ? Rnd(0, 26) : side == 1 ? Rnd(H - 34, H) : Rnd(0, H);
            double a = Rnd(0, 2 * PI);
            for (int s = 0; s < 5; s++) {
                a += Rnd(-0.7, 0.7);
                double nx = px + std::cos(a) * Rnd(3, 7), ny = py + std::sin(a) * Rnd(3, 7);
                helper->DrawLine(D2D1::Point2F((float)px, (float)py), D2D1::Point2F((float)nx, (float)ny), br.get(), 0.6f);
                px = nx;
                py = ny;
            }
        }
        helper->SetTransform(D2D1::IdentityMatrix());
        helper->EndDraw();
        helper->SetTarget(old.get());
        return frost.get();
    }

    void Step(ID2D1DeviceContext* dc, ID2D1DeviceContext* helper, Brushes& b, double dt) {
        if (!hasW) return;
        t += dt;
        double rain = w.rain;
        auto sprite = DropSprite(helper);
        if (rain > 0) {
            double rate = (w.drizzle ? 26 : 16) * (0.4 + rain);
            for (double i = 0; i < rate * dt || Rnd(0, 1) < rate * dt - std::floor(rate * dt); i++) {
                if (drops.size() > 260 || i >= rate * dt + 1) break;
                drops.push_back({Rnd(0, W), Rnd(0, H), w.drizzle ? Rnd(0.8, 1.8) : Rnd(1.2, 3.4), 0, Rnd(8, 20), 0});
            }
            for (auto& d : drops) {
                d.a = std::min(1.0, d.a + dt * 3);
                d.life -= dt;
                if (d.vy == 0 && d.r > 3.2 && Rnd(0, 1) < dt * 0.6) d.vy = Rnd(40, 90);
                if (d.vy > 0) {
                    d.vy = std::min(220.0, d.vy + 60 * dt);
                    d.y += d.vy * dt;
                    d.x += std::sin(d.y * 0.05 + d.r) * 0.35;
                    d.r = std::max(1.6, d.r - dt * 0.25);
                    if (Rnd(0, 1) < dt * 14) trails.push_back({d.x + Rnd(-0.6, 0.6), d.y - d.r, Rnd(0.5, 1.1), Rnd(2, 5)});
                }
            }
            // Merging: neighboring drops combine into one larger drop.
            if (drops.size() > 1 && Rnd(0, 1) < 0.5) {
                for (int i = 0; i < 18; i++) {
                    auto& a = drops[(size_t)Rnd(0, (double)drops.size() - 0.001)];
                    auto& c = drops[(size_t)Rnd(0, (double)drops.size() - 0.001)];
                    if (&a != &c && std::hypot(a.x - c.x, a.y - c.y) < a.r + c.r) {
                        a.r = std::min(6.0, std::sqrt(a.r * a.r + c.r * c.r));
                        c.life = 0;
                    }
                }
            }
        }
        std::erase_if(drops, [&](GDrop& d) { return d.life <= 0 || d.y > H + 10 || (rain <= 0 && (d.a -= dt * 0.5) <= 0); });
        std::erase_if(trails, [&](GTrail& p) { return (p.life -= dt) <= 0; });
        if (sprite) {
            for (auto& p : trails) {
                float r = (float)p.r;
                Blit(dc, sprite, (float)p.x - r * 0.92f, (float)p.y - r, (float)p.x + r * 0.92f, (float)p.y + r, (float)(std::min(1.0, p.life / 2) * 0.8));
            }
            for (auto& d : drops) {
                float r = (float)d.r;
                Blit(dc, sprite, (float)d.x - r * 0.92f, (float)d.y - r, (float)d.x + r * 0.92f, (float)d.y + r, (float)(d.a * std::min(1.0, d.life / 2)));
            }
        }
        if (rain > 0.5) {
            auto br = b.Get(dc, night ? Col(190, 210, 255, 0.12) : Col(255, 255, 255, 0.14));
            for (int i = 0; i < 26 * rain; i++) {
                double sx = std::fmod(i * 97 + t * 900, W + 60) - 30, sy = std::fmod(i * 53 + t * 1300, H + 60) - 30;
                dc->DrawLine(D2D1::Point2F((float)sx, (float)sy), D2D1::Point2F((float)sx - 3, (float)sy + 18), br, 1);
            }
        }
        if (w.snow > 0 || w.hail) {
            size_t n = (size_t)((w.hail ? 50 : 70) * std::max(0.4, w.snow > 0 ? w.snow : 0.5));
            while (flakes.size() < n) flakes.push_back({Rnd(-20, W + 20), Rnd(-H, 0), Rnd(18, 46), Rnd(0.8, 2.6), Rnd(0, 6), Rnd(0, 1)});
            double side = (w.blizzard ? 60 : 8) * (w.windFrom > 180 ? 1 : -1);
            auto br = b.Get(dc, D2D1::ColorF(1, 1, 1, 1));
            for (auto& f : flakes) {
                f.y += f.v * dt * (w.hail ? 4 : 1);
                f.p += dt * 1.4;
                f.x += (std::sin(f.p) * 10 + side * (0.5 + f.z)) * dt;
                if (f.y > H + 5) { f.y = Rnd(-30, -5); f.x = Rnd(-20, W + 20); }
                if (f.x > W + 25) f.x = -20;
                if (f.x < -25) f.x = W + 20;
                br->SetOpacity((float)(0.35 + f.z * 0.5));
                FillCircle(dc, br, (float)f.x, (float)f.y, (float)(f.r * (0.6 + f.z * 0.7)));
            }
            br->SetOpacity(1);
        } else {
            flakes.clear();
        }
        if ((w.snow > 0 || w.freezing) && cold) {
            if (auto fr = FrostSprite(helper)) Blit(dc, fr, 0, 0, W, H, 0.9f);
        }
        if (flash > 0) {
            flash -= dt;
            auto g = RadialBrush(dc, D2D1::Point2F(W * 0.6f, 0), H, H,
                                 {{0, Col(255, 255, 250, 0.3 * std::max(0.0, flash) / 0.25)}, {1, Col(255, 255, 250, 0)}});
            FillRectBrush(dc, g.get(), 0, 0, W, H);
        }
    }
};

// --- Panel --------------------------------------------------------------------

namespace {
constexpr float kPW = 420, kPad = 12, kGap = 8, kHeroH = 212, kInner = kPW - 2 * kPad;
constexpr float kStatRow1 = 69, kStatRow2 = 99, kHourCardH = 133, kDayRowH = 33, kFooterH = 14;
constexpr float kHourW = 50, kHourGap = 2;
constexpr UINT WM_PANEL_TOGGLE = WM_APP + 41, WM_PANEL_NOTIFY = WM_APP + 42;
}  // namespace

static D2D1_COLOR_F WithA(D2D1_COLOR_F c, double a) {
    c.a *= (float)a;
    return c;
}

static D2D1_COLOR_F LerpC(D2D1_COLOR_F a, D2D1_COLOR_F b, double k) {
    float f = (float)k;
    return D2D1::ColorF(a.r + (b.r - a.r) * f, a.g + (b.g - a.g) * f, a.b + (b.b - a.b) * f, a.a + (b.a - a.a) * f);
}

// Temperature color: from blue (frost) through green to red (heat).
static D2D1_COLOR_F TempColor(double t) {
    struct S { double t; RGBf c; };
    static const S stops[] = {{-20, {120, 140, 255}}, {0, {110, 200, 255}}, {12, {110, 220, 150}}, {22, {245, 215, 80}}, {30, {250, 150, 60}}, {38, {240, 80, 70}}};
    if (t <= stops[0].t) return Col(stops[0].c);
    for (int i = 1; i < 6; i++)
        if (t <= stops[i].t) return Col(Mix(stops[i - 1].c, stops[i].c, (t - stops[i - 1].t) / (stops[i].t - stops[i - 1].t)));
    return Col(stops[5].c);
}

// Smoothly easing value (week bars, scrolling).
struct Tween {
    double from = 0, to = 0, t0 = -1e9, dur = 0.8;
    bool init = false;
    void Set(double v, double now, double d = 0.8) {
        if (!init) { from = to = v; init = true; return; }
        if (std::abs(v - to) < 1e-9) return;
        from = Get(now);
        to = v;
        t0 = now;
        dur = d;
    }
    double Get(double now) const {
        double p = Clamp01((now - t0) / dur);
        double e = 1 - std::pow(1 - p, 3);
        return from + (to - from) * e;
    }
};

// No destructor at process exit; the panel thread releases its objects on unload.
[[clang::no_destroy]] static struct PanelState {
    std::thread thread;
    DWORD tid = 0;
    HWND hwnd = nullptr;
    std::atomic<bool> stop{false};
    // Graphics
    Gfx gfx;
    com_ptr<ID2D1DeviceContext> dc;
    Brushes b;
    SceneSprites sprites;
    com_ptr<IDXGISwapChain1> swap;
    com_ptr<ID2D1Bitmap1> target, heroBmp;
    com_ptr<IDCompositionDevice> dcomp;
    com_ptr<IDCompositionTarget> dtarget;
    com_ptr<IDCompositionVisual> visual;
    UINT pxW = 0, pxH = 0, heroPxW = 0, heroPxH = 0;
    float scale = 1.5f;
    int syncInterval = 1;
    // Visibility
    bool visible = false, activated = false, keepOpen = false;
    double shownAt = 0, hiddenAt = -1e9, openT = 0, lastFrame = 0;
    HWND fgAtShow = nullptr;
    // Data and scenes
    WeatherData data;
    uint32_t seen = 0;
    Sky sky;
    double lastSky = 0;
    SkyScene hero, heroLeaving;
    double leavingA = 0;
    AmbientSky amb;
    GlassWeather glass;
    bool dark = true;
    // Text
    RollingNumber bigTemp;
    WaveText desc, sub, place, badge, updated;
    RollingNumber statV[6];
    WaveText statS[6];
    std::vector<RollingNumber> hourT;
    std::vector<RollingNumber> dayLo, dayHi;
    std::vector<Tween> barA, barB;
    Tween nowDot;
    double heroTone = 0, heroToneT = 0;  // 0 = light text, 1 = dark
    // Layout and input
    float contentH = 860, viewH = 860;
    double scrollY = 0, scrollYT = 0, hourScroll = 0, hourScrollT = 0;
    float mx = -1, my = -1;
    bool mouseIn = false, dragging = false;
    float dragX0 = 0;
    double dragScroll0 = 0;
    bool dragMoved = false;
    double tiltX = 0, tiltY = 0, tiltA = 0;
    double refreshT0 = -1e9;
    double statHover[6]{}, hourHover[32]{};
    D2D1_RECT_F refreshRect{}, heroRect{}, hourlyRect{}, statRects[6]{};
} g_pn;

static void PanelRequestFrame() {
    if (g_pn.hwnd) PostMessageW(g_pn.hwnd, WM_NULL, 0, 0);
}

// Where the capsule is on screen (physical pixels): the panel opens above it.
static RECT g_panelAnchor{};

static void PanelToggle(RECT anchorPx) {
    g_panelAnchor = anchorPx;
    if (g_pn.hwnd) PostMessageW(g_pn.hwnd, WM_PANEL_TOGGLE, 0, 0);
}

static void PanelNotify() {
    if (g_pn.hwnd) PostMessageW(g_pn.hwnd, WM_PANEL_NOTIFY, 0, 0);
}

static void PanelReleaseGraphics() {
    auto& p = g_pn;
    p.dc = nullptr;
    p.target = nullptr;
    p.heroBmp = nullptr;
    p.swap = nullptr;
    p.visual = nullptr;
    p.dtarget = nullptr;
    p.dcomp = nullptr;
    p.sprites = SceneSprites{};
    p.b = Brushes{};
    p.glass.dropSprite = nullptr;
    p.glass.frost = nullptr;
    p.gfx.Reset();
    p.pxW = p.pxH = p.heroPxW = p.heroPxH = 0;
}

static bool PanelEnsureGraphics() {
    auto& p = g_pn;
    if (p.dc && p.swap) return true;
    PanelReleaseGraphics();
    if (!p.gfx.Create()) return false;
    if (FAILED(p.gfx.d2d->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, p.dc.put()))) return false;
    auto dxgiDev = p.gfx.d3d.as<IDXGIDevice>();
    com_ptr<IDXGIAdapter> adapter;
    dxgiDev->GetAdapter(adapter.put());
    com_ptr<IDXGIFactory2> factory;
    adapter->GetParent(__uuidof(IDXGIFactory2), factory.put_void());
    DXGI_SWAP_CHAIN_DESC1 d{};
    d.Width = std::max(1u, p.pxW);
    d.Height = std::max(1u, p.pxH);
    d.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    d.SampleDesc.Count = 1;
    d.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    d.BufferCount = 2;
    d.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
    d.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
    HRESULT hr = factory->CreateSwapChainForComposition(p.gfx.d3d.get(), &d, nullptr, p.swap.put());
    if (FAILED(hr)) { LOG(L"panel: swap chain failed %08X", (unsigned)hr); return false; }
    hr = DCompositionCreateDevice(dxgiDev.get(), __uuidof(IDCompositionDevice), p.dcomp.put_void());
    if (FAILED(hr)) { LOG(L"panel: dcomp failed %08X", (unsigned)hr); return false; }
    p.dcomp->CreateTargetForHwnd(p.hwnd, TRUE, p.dtarget.put());
    p.dcomp->CreateVisual(p.visual.put());
    p.visual->SetContent(p.swap.get());
    p.dtarget->SetRoot(p.visual.get());
    p.dcomp->Commit();
    p.pxW = d.Width;
    p.pxH = d.Height;
    return true;
}

static bool PanelResizeSwap(UINT w, UINT h) {
    auto& p = g_pn;
    if (w == p.pxW && h == p.pxH && p.target) return true;
    p.dc->SetTarget(nullptr);
    p.target = nullptr;
    if (w != p.pxW || h != p.pxH) {
        HRESULT hr = p.swap->ResizeBuffers(0, w, h, DXGI_FORMAT_UNKNOWN, 0);
        if (FAILED(hr)) { LOG(L"panel: resize failed %08X", (unsigned)hr); return false; }
        p.pxW = w;
        p.pxH = h;
    }
    com_ptr<IDXGISurface> surf;
    p.swap->GetBuffer(0, __uuidof(IDXGISurface), surf.put_void());
    auto bp = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
                                      D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
    return SUCCEEDED(p.dc->CreateBitmapFromDxgiSurface(surf.get(), &bp, p.target.put()));
}

// Panel position: above the taskbar on the left, sized to content, but no taller than the screen.
static RECT PanelPlace(float contentH) {
    auto& p = g_pn;
    HWND tb = FindTaskbarWindow();
    RECT tr{0, 0, 0, 0};
    if (tb) GetWindowRect(tb, &tr);
    HMONITOR mon = MonitorFromWindow(tb ? tb : p.hwnd, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(mon, &mi);
    UINT dpi = tb ? GetDpiForWindow(tb) : 144;
    p.scale = dpi / 96.f;
    int margin = (int)std::lround(12 * p.scale);
    int w = (int)std::lround(kPW * p.scale);
    int maxH = (mi.rcWork.bottom - mi.rcWork.top) - 2 * margin;
    int h = std::min((int)std::lround(contentH * p.scale), maxH);
    bool top = tb && tr.top <= mi.rcMonitor.top && tr.bottom < (mi.rcMonitor.bottom + mi.rcMonitor.top) / 2;
    int x = (tb ? tr.left : mi.rcWork.left) + margin;
    // Above the capsule: in the left half of the screen aligned to its left edge, in the right half to its right.
    RECT a = g_panelAnchor;
    bool anchored = a.right > a.left;
    if (anchored) x = (a.left + a.right) / 2 > (mi.rcMonitor.left + mi.rcMonitor.right) / 2 ? a.right - w : a.left;
    // Not std::clamp: on a screen narrower than the panel the bounds swap (UB).
    x = std::max((int)mi.rcWork.left + margin, std::min(x, (int)mi.rcWork.right - w - margin));
    // Auto-hide: the work area is the whole screen, but the taskbar has slid out,
    // and the forecast must not cover it.
    int bottom = anchored && !top ? std::min((int)mi.rcWork.bottom, (int)a.top) : (int)mi.rcWork.bottom;
    int topEdge = anchored && top ? std::max((int)mi.rcWork.top, (int)a.bottom) : (int)mi.rcWork.top;
    h = std::min(h, bottom - topEdge - 2 * margin);
    int y = top ? topEdge + margin : bottom - h - margin;
    return RECT{x, y, x + w, y + h};
}

static void PanelHide(const wchar_t* why) {
    auto& p = g_pn;
    if (!p.visible) return;
    LOG(L"panel hide: %s", why);
    p.visible = false;
    p.hiddenAt = NowMs();
    ShowWindow(p.hwnd, SW_HIDE);
    p.dragging = false;
    ReleaseCapture();
    // A closed panel is released from video memory after 2 minutes.
    SetTimer(p.hwnd, 1, 120000, nullptr);
}

static void PanelApplyData(double now, bool initial);

static void PanelShow() {
    auto& p = g_pn;
    KillTimer(p.hwnd, 1);
    if (!PanelEnsureGraphics()) return;
    p.dark = SystemUsesDarkTheme(true);
    BOOL darkMode = p.dark;
    DwmSetWindowAttribute(p.hwnd, 20 /*DWMWA_USE_IMMERSIVE_DARK_MODE*/, &darkMode, sizeof(darkMode));
    p.amb.dark = p.dark;
    p.seen = 0;
    PanelApplyData(NowMs() / 1000.0, true);
    RECT r = PanelPlace(p.contentH);
    p.viewH = (r.bottom - r.top) / p.scale;
    p.scrollY = p.scrollYT = 0;
    p.hourScroll = p.hourScrollT = 0;
    SetWindowPos(p.hwnd, HWND_TOPMOST, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_NOACTIVATE);
    PanelResizeSwap((UINT)(r.right - r.left), (UINT)(r.bottom - r.top));
    p.openT = NowMs() / 1000.0;
    p.lastFrame = 0;
    p.visible = true;
    p.activated = false;
    p.shownAt = NowMs();
    p.fgAtShow = GetForegroundWindow();
    ShowWindow(p.hwnd, SW_SHOW);
    SetForegroundWindow(p.hwnd);
    LOG(L"panel show %ldx%ld at %ld,%ld fg=%d", r.right - r.left, r.bottom - r.top, r.left, r.top, (int)(GetForegroundWindow() == p.hwnd));
    // Fresh weather if opened after 5+ minutes.
    if (!p.data.valid || NowMs() - p.data.fetchedAt > 5 * 60000) RequestRefresh(false);
}



// ============================================================================
// Forecast panel: data, layout, drawing, input, window thread.
// ============================================================================

#ifndef GET_X_LPARAM
#define GET_X_LPARAM(lp) ((int)(short)LOWORD(lp))
#define GET_Y_LPARAM(lp) ((int)(short)HIWORD(lp))
#endif

static float TW(IDWriteTextFormat* f, const std::wstring& s) {
    auto l = CachedLayout(f, s, false);
    if (!l) return 0;
    DWRITE_TEXT_METRICS m{};
    l->GetMetrics(&m);
    return m.widthIncludingTrailingWhitespace;
}

static IDWriteTextFormat* PF(float size, DWRITE_FONT_WEIGHT w = DWRITE_FONT_WEIGHT_NORMAL, bool display = false) {
    return g_pn.gfx.Format(display ? L"Segoe UI Variable Display" : L"Segoe UI Variable Text", size, w);
}

struct PanelColors {
    D2D1_COLOR_F fg, fg2, fg3, card, cardB, track, accent;
};

static PanelColors PanelPalette(bool dark) {
    if (dark)
        return {Col(244, 246, 251), Col(244, 246, 251, 0.66), Col(244, 246, 251, 0.42), Col(255, 255, 255, 0.055),
                Col(255, 255, 255, 0.08), Col(255, 255, 255, 0.1), Col(138, 180, 255)};
    return {Col(22, 24, 29), Col(22, 24, 29, 0.64), Col(22, 24, 29, 0.42), Col(255, 255, 255, 0.55),
            Col(0, 0, 0, 0.06), Col(0, 0, 0, 0.08), Col(47, 111, 224)};
}

static std::vector<HourW> PanelHours(const WeatherData& d) {
    std::vector<HourW> r;
    double now = NowMs();
    for (auto& h : d.hourly) {
        if (h.t > now - 3600000) r.push_back(h);
        if (r.size() >= 25) break;
    }
    return r;
}

static std::wstring VisText(double m) {
    wchar_t b[32];
    if (m >= 10000) swprintf_s(b, L"%ld %s", std::lround(m / 1000), T(S_KM));
    else {
        swprintf_s(b, L"%.1f %s", m / 1000, T(S_KM));
        if (IsRussian())
            for (auto& c : b) if (c == L'.') c = L',';
    }
    return b;
}

static void PanelLayoutHeight() {
    auto& p = g_pn;
    size_t days = std::max<size_t>(1, p.data.daily.size());
    float dailyH = 10 + 21 + days * kDayRowH + 8;
    float y = kPad + kHeroH + kGap + kStatRow1 + kGap + kStatRow2 + kGap + kHourCardH + kGap + dailyH + kGap + kFooterH + 10;
    p.contentH = y;
}

// Sunset or sunrise while the window is open: the scene is rebuilt (clouds, day/night),
// so the old one fades out on top, as on the taskbar.
static void PanelHeroSky(const Sky& sky, const Place& place, bool initial) {
    auto& p = g_pn;
    if (!initial && p.hero.hasSky && p.hero.hasW && p.hero.sky.night != sky.night) {
        p.heroLeaving = p.hero;
        p.leavingA = 1;
    }
    p.hero.SetSky(sky, place);
}

static void PanelApplyData(double now, bool initial) {
    auto& p = g_pn;
    uint32_t v = g_dataVersion.load();
    // New hour without new data: hourly temperatures shift by one slot.
    static int64_t seenHour = -1;
    int64_t hour = (int64_t)(NowMs() / HOUR_MS);
    if (v == p.seen && hour == seenHour && !initial) return;
    p.seen = v;
    seenHour = hour;
    p.data = Snapshot();
    auto& d = p.data;
    if (!d.place.valid()) {  // nothing known yet: show at least "Loading…" / "No connection"
        p.bigTemp.Set(L"—°", now);
        p.desc.Set(d.error ? T(S_NO_CONNECTION) : T(S_LOADING), now);
        return;
    }
    p.sky = SkyAt(NowMs() + d.timeShiftMs, d.place.lat, d.place.lon);
    p.lastSky = NowMs();
    p.hero.mode = SkyScene::Hero;
    p.hero.timeShiftMs = d.timeShiftMs;
    PanelHeroSky(p.sky, d.place, initial);
    p.amb.sky = p.sky;
    p.place.Set(d.noPlace ? std::wstring(T(S_SET_CITY)) : d.place.name.empty() ? std::wstring(T(S_HERE)) : d.place.name, now);
    if (!d.valid) {
        p.bigTemp.Set(L"—°", now);
        p.desc.Set(d.noPlace ? T(S_SETTINGS_HINT) : d.error ? T(S_NO_CONNECTION) : T(S_LOADING), now);
        PanelLayoutHeight();
        return;
    }
    SkyScene before = p.hero;
    if (p.hero.SetWeather(d.sky) && before.hasW && !initial) {
        p.heroLeaving = before;
        p.leavingA = 1;
    }
    p.amb.w = d.sky;
    p.amb.hasW = true;
    p.glass.Set(d.sky, p.sky.night, d.cur.temp);

    auto& c = d.cur;
    const DayW* today = d.daily.empty() ? nullptr : &d.daily[0];
    double oldT = p.bigTemp.cur.empty() ? NAN : 0;
    static double lastTemp = NAN;
    if (!std::isnan(lastTemp)) oldT = lastTemp;
    p.bigTemp.Set(FmtTemp(c.temp), now, oldT, c.temp);
    lastTemp = c.temp;
    p.desc.Set(WmoText(c.code, true), now);
    std::wstring sub = std::wstring(T(S_FEELS)) + L" " + FmtTemp(c.feels);
    if (today) sub += L" · ↑" + FmtTemp(today->max) + L" ↓" + FmtTemp(today->min);
    p.sub.Set(sub, now);

    std::wstring ev;
    if (d.sky.rainbow && !p.sky.night) ev = T(S_RAINBOW);
    else if (d.sky.aurora > 0.05 && p.sky.night) ev = T(S_AURORA);
    else if (d.sky.meteors > 0 && p.sky.night) ev = std::wstring(T(S_METEORS)) + L" · " + std::to_wstring(std::lround(d.sky.meteors)) + (IsRussian() ? L"/ч" : L"/h");
    else if (d.sky.hail) ev = T(S_HAIL);
    else if (d.sky.blizzard) ev = T(S_BLIZZARD);
    std::wstring badge = d.demo ? std::wstring(T(S_PREVIEW)) + (ev.empty() ? L"" : L" · " + ev) : ev;
    p.badge.Set(badge.empty() ? L" " : badge, now);

    // Readings
    const wchar_t* wu = nullptr;
    p.statV[0].Set(FmtWind(c.wind, &wu), now);
    const wchar_t* gu = nullptr;
    p.statS[0].Set(WindDir(c.windFrom) + L" · " + T(S_GUSTS) + L" " + FmtWind(c.gusts, &gu), now);
    bool noHum = std::isnan(c.humidity);
    p.statV[1].Set(noHum ? std::wstring(L"—") : std::to_wstring(std::lround(c.humidity)) + L"%", now);
    p.statS[1].Set(noHum ? L" " : c.humidity > 80 ? T(S_VERY_HUMID) : c.humidity < 30 ? T(S_DRY) : T(S_COMFORT), now);
    const wchar_t* pu = nullptr;
    p.statV[2].Set(FmtPressure(c.pressure, &pu), now);
    p.statS[2].Set(pu, now);
    double uv = c.uv;  // current value; the daily maximum was misleading at night
    p.statV[3].Set(std::to_wstring(std::lround(uv)), now);
    p.statS[3].Set(UvLabel(uv), now);
    p.statV[4].Set(VisText(c.visibility), now);
    p.statS[4].Set(c.visibility < 2000 ? T(S_POOR) : c.visibility < 8000 ? T(S_MEDIUM) : T(S_EXCELLENT), now);
    if (today) {
        p.statV[5].Set(FmtTime(today->sunrise, d.utcOffset), now);
        p.statS[5].Set(std::wstring(T(S_SUNSET)) + L" " + FmtTime(today->sunset, d.utcOffset), now);
    }

    // Hourly and week
    auto hours = PanelHours(d);
    if (p.hourT.size() != hours.size()) p.hourT.assign(hours.size(), RollingNumber{});
    for (size_t i = 0; i < hours.size(); i++) p.hourT[i].Set(FmtTemp(i == 0 ? c.temp : hours[i].temp), now);
    size_t n = d.daily.size();
    if (p.dayLo.size() != n) {
        p.dayLo.assign(n, RollingNumber{});
        p.dayHi.assign(n, RollingNumber{});
        p.barA.assign(n, Tween{});
        p.barB.assign(n, Tween{});
    }
    double lo = 1e9, hi = -1e9;
    for (auto& dd : d.daily) { lo = std::min(lo, dd.min); hi = std::max(hi, dd.max); }
    double span = std::max(1.0, hi - lo);
    for (size_t i = 0; i < n; i++) {
        p.dayLo[i].Set(FmtTemp(d.daily[i].min), now);
        p.dayHi[i].Set(FmtTemp(d.daily[i].max), now);
        p.barA[i].Set((d.daily[i].min - lo) / span, now);
        p.barB[i].Set((d.daily[i].max - lo) / span, now);
    }
    p.nowDot.Set(Clamp01((c.temp - lo) / span), now);
    p.updated.Set(std::wstring(T(S_UPDATED)) + L" " + FmtTime(d.fetchedAt) + (d.error ? std::wstring(L" · ") + T(S_NO_CONNECTION) : L""), now);
    PanelLayoutHeight();
}

// Section reveal on open (like .reveal in CSS): opacity and a 10 px rise.
struct Reveal {
    ID2D1DeviceContext* dc;
    bool layer = false;
    D2D1_MATRIX_3X2_F prev;
    Reveal(ID2D1DeviceContext* d, double now, int i) : dc(d) {
        double p = Clamp01((now - g_pn.openT - i * 0.06) / 0.55);
        double e = 1 - std::pow(1 - p, 3.2);
        dc->GetTransform(&prev);
        if (e < 0.999) {
            dc->SetTransform(D2D1::Matrix3x2F::Translation(0, (float)(10 * (1 - e))) * prev);
            D2D1_LAYER_PARAMETERS1 lp = D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                               D2D1::IdentityMatrix(), (float)e, nullptr);
            dc->PushLayer(&lp, nullptr);
            layer = true;
        }
    }
    ~Reveal() {
        if (layer) dc->PopLayer();
        dc->SetTransform(prev);
    }
};

static void FillRound(ID2D1DeviceContext* dc, ID2D1Brush* br, D2D1_RECT_F r, float rad) {
    if (!br) return;
    dc->FillRoundedRectangle(D2D1::RoundedRect(r, rad, rad), br);
}

static void Card(ID2D1DeviceContext* dc, const PanelColors& pc, D2D1_RECT_F r, float rad) {
    auto& b = g_pn.b;
    FillRound(dc, b.Get(dc, pc.card), r, rad);
    D2D1_RECT_F in = D2D1::RectF(r.left + 0.5f, r.top + 0.5f, r.right - 0.5f, r.bottom - 0.5f);
    dc->DrawRoundedRectangle(D2D1::RoundedRect(in, rad - 0.5f, rad - 0.5f), b.Get(dc, pc.cardB), 1);
}

static bool In(D2D1_RECT_F r, float x, float y) { return x >= r.left && x < r.right && y >= r.top && y < r.bottom; }

// --- Sky with text (drawn into a separate image so it can be tilted) ---------

static void DrawHeroContent(ID2D1DeviceContext* dc, double now, double dt) {
    auto& p = g_pn;
    auto& b = p.b;
    float W = kInner, H = kHeroH;
    p.hero.Resize(W, H, p.scale);
    // Text blocks: drops and snow under them are paler.
    p.hero.rects = {D2D1::RectF(8, 6, W - 6, 42), D2D1::RectF(12, H - 132, 250, H - 10)};
    p.hero.Draw(dc, p.gfx, b, p.sprites, dt);
    if (p.leavingA > 0) {
        p.leavingA = std::max(0.0, p.leavingA - dt / 2);
        D2D1_LAYER_PARAMETERS1 lp = D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                           D2D1::IdentityMatrix(), (float)Smooth(p.leavingA), nullptr);
        dc->PushLayer(&lp, nullptr);
        p.heroLeaving.Draw(dc, p.gfx, b, p.sprites, dt);
        dc->PopLayer();
    }
    // Glare on the glass following the mouse.
    if (p.tiltA > 0.01) {
        float gx = (float)((p.tiltY / 9 + 0.5) * W), gy = (float)((-p.tiltX / 7 + 0.5) * H);
        auto g = RadialBrush(dc, D2D1::Point2F(gx, gy), W * 0.55f, W * 0.55f, {{0, Col(255, 255, 255, 0.16 * p.tiltA)}, {1, Col(255, 255, 255, 0)}});
        FillRectBrush(dc, g.get(), 0, 0, W, H);
    }

    // Text color follows the sky brightness under it, with a smooth transition.
    double lum = std::max(p.hero.EstimateLum(H * 0.12), p.hero.EstimateLum(H * 0.75));
    p.heroToneT = lum > 0.56 ? 1 : lum < 0.48 ? 0 : p.heroToneT;
    p.heroTone += (p.heroToneT - p.heroTone) * std::min(1.0, dt * 7);
    D2D1_COLOR_F fg = LerpC(Col(255, 255, 255), Col(22, 32, 51), p.heroTone);
    D2D1_COLOR_F sh = LerpC(Col(0, 0, 0, 0.3), Col(255, 255, 255, 0.45), p.heroTone);
    auto br = b.Get(dc, fg);
    auto shadowed = [&](auto&& draw) {
        // Soft shadow: two offset copies under the text.
        D2D1_MATRIX_3X2_F m;
        dc->GetTransform(&m);
        dc->SetTransform(D2D1::Matrix3x2F::Translation(0, 1.2f) * m);
        draw(WithA(sh, 0.8));
        dc->SetTransform(D2D1::Matrix3x2F::Translation(0, 2.4f) * m);
        draw(WithA(sh, 0.35));
        dc->SetTransform(m);
        draw(fg);
    };
    float px = (float)(-p.hero.ptr[0] * 6), py = (float)(-p.hero.ptr[1] * 4);  // text is "closer" than the sky

    // Place and refresh button.
    auto fPlace = PF(13, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    shadowed([&](D2D1_COLOR_F c) {
        auto bb = b.Get(dc, c);
        LocalXf xf(dc, 14 + px, 16 + py, 13.f / 24);
        dc->FillGeometry(SvgPath(L"M12 2a7 7 0 0 0-7 7c0 5.2 7 13 7 13s7-7.8 7-13a7 7 0 0 0-7-7zm0 9.5A2.5 2.5 0 1 1 12 6.5a2.5 2.5 0 0 1 0 5z", true), bb);
    });
    shadowed([&](D2D1_COLOR_F c) { p.place.Draw(dc, b.Get(dc, c), fPlace, 32 + px, 13 + py, c, now, W - 90); });

    D2D1_RECT_F rb = D2D1::RectF(W - 38 + px, 10 + py, W - 10 + px, 38 + py);
    p.refreshRect = D2D1::RectF(kPad + rb.left, kPad + rb.top, kPad + rb.right, kPad + rb.bottom);
    bool hov = In(p.refreshRect, p.mx, p.my + (float)p.scrollY);
    D2D1_COLOR_F btn = LerpC(Col(255, 255, 255, hov ? 0.22 : 0.12), Col(22, 32, 51, hov ? 0.18 : 0.1), p.heroTone);
    FillRound(dc, b.Get(dc, btn), rb, 8);
    {
        double sp = Clamp01((now - p.refreshT0) / 0.5);
        float ang = (float)(EaseOutBack(sp) * 360);
        D2D1_MATRIX_3X2_F m;
        dc->GetTransform(&m);
        float cx = (rb.left + rb.right) / 2, cy = (rb.top + rb.bottom) / 2;
        dc->SetTransform(D2D1::Matrix3x2F::Scale(15.f / 24, 15.f / 24) * D2D1::Matrix3x2F::Translation(cx - 7.5f, cy - 7.5f) *
                         D2D1::Matrix3x2F::Rotation(ang, D2D1::Point2F(cx, cy)) * m);
        dc->DrawGeometry(SvgPath(L"M20 12a8 8 0 1 1-2.34-5.66M20 4v5h-5", false), b.Get(dc, fg), 2, RoundStroke());
        dc->SetTransform(m);
    }

    // Temperature, description, "feels like".
    float subY = H - 16 - 17 + py, descY = subY - 3 - 23, tempTop = descY - 2 - 64.6f - 12.7f;
    auto fBig = PF(68, DWRITE_FONT_WEIGHT_LIGHT, true);
    shadowed([&](D2D1_COLOR_F c) { p.bigTemp.Draw(dc, b.Get(dc, c), fBig, 16 + px, tempTop, 90, c, now); });
    auto fDesc = PF(17, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    shadowed([&](D2D1_COLOR_F c) { p.desc.Draw(dc, b.Get(dc, c), fDesc, 18 + px, descY, c, now, W - 40); });
    auto fSub = PF(12.5f);
    shadowed([&](D2D1_COLOR_F c) { p.sub.Draw(dc, b.Get(dc, c), fSub, 18 + px, subY, WithA(c, 0.85), now, W - 40); });

    // Badge for a rare phenomenon / effect preview.
    if (p.badge.cur != L" " || p.badge.Animating(now)) {
        auto fB = PF(11.5f);
        std::wstring s = p.badge.cur == L" " ? p.badge.prev : p.badge.cur;
        float tw = TW(fB, s);
        double vis = p.badge.cur == L" " ? 1 - Clamp01((now - p.badge.t0) / 0.3) : Clamp01((now - p.badge.t0) / 0.35);
        if (p.badge.prev.empty() && p.badge.cur != L" ") vis = 1;
        D2D1_RECT_F r = D2D1::RectF(W - 12 - tw - 18 + px, H - 14 - 22 + py, W - 12 + px, H - 14 + py);
        FillRound(dc, b.Get(dc, LerpC(Col(255, 255, 255, 0.16 * vis), Col(255, 255, 255, 0.4 * vis), p.heroTone)), r, 11);
        WaveText::DrawClipped(dc, br, fB, s, r.left + 9, r.top + 4, WithA(fg, vis), 0);
    }
}

// --- Readings ------------------------------------------------------------------

static void DrawStats(ID2D1DeviceContext* dc, const PanelColors& pc, float y0, double now, double dt) {
    auto& p = g_pn;
    auto& b = p.b;
    float cw = (kInner - 2 * kGap) / 3;
    static const StatIcon icons[6] = {StatIcon::Wind, StatIcon::Drop, StatIcon::Gauge, StatIcon::Uv, StatIcon::Eye, StatIcon::Sun};
    static const StrId names[6] = {S_WIND, S_HUMIDITY, S_PRESSURE, S_UV, S_VISIBILITY, S_SUN};
    auto fK = PF(11), fV = PF(16, DWRITE_FONT_WEIGHT_SEMI_BOLD), fS = PF(11);
    for (int i = 0; i < 6; i++) {
        int row = i / 3, col = i % 3;
        float x = kPad + col * (cw + kGap), y = y0 + (row ? kStatRow1 + kGap : 0), h = row ? kStatRow2 : kStatRow1;
        D2D1_RECT_F r = D2D1::RectF(x, y, x + cw, y + h);
        p.statRects[i] = r;
        bool hov = In(r, p.mx, p.my + (float)p.scrollY) && p.mouseIn;
        p.statHover[i] += ((hov ? 1 : 0) - p.statHover[i]) * std::min(1.0, dt * 12);
        float lift = (float)(-2 * p.statHover[i]);
        r.top += lift;
        r.bottom += lift;
        Card(dc, pc, r, 12);
        if (p.statHover[i] > 0.01) FillRound(dc, b.Get(dc, WithA(pc.card, p.statHover[i] * 0.8)), r, 12);
        float tx = r.left + 10, ty = r.top + 7;
        DrawStatIcon(dc, b.Get(dc, WithA(pc.fg2, 0.8)), icons[i], tx, ty + 1, 13);
        DrawTextAt(dc, b.Get(dc, pc.fg2), fK, T(names[i]), tx + 18, ty, pc.fg2);
        p.statV[i].Draw(dc, b.Get(dc, pc.fg), fV, tx, ty + 18, 22, pc.fg, now);
        if (i == 0) {
            const wchar_t* u = nullptr;
            FmtWind(0, &u);
            auto bx = CharBoxes(fV, p.statV[0].cur, true);
            float vw = bx.empty() ? 0 : bx.back().first + bx.back().second;
            DrawTextAt(dc, b.Get(dc, pc.fg2), PF(11, DWRITE_FONT_WEIGHT_SEMI_BOLD), u, tx + vw + 4, ty + 22.5f, pc.fg2);
        }
        p.statS[i].Draw(dc, b.Get(dc, pc.fg3), fS, tx, ty + 40, pc.fg3, now, cw - 20);
        if (i == 3) {
            // UV scale: green to purple, the dot is the current value.
            float bx0 = tx, bx1 = r.right - 10, by = ty + 60;
            auto g = LinearBrush(dc, D2D1::Point2F(bx0, 0), D2D1::Point2F(bx1, 0),
                                 {{0, Col(78, 201, 107)}, {0.25f, Col(242, 211, 60)}, {0.5f, Col(245, 155, 56)}, {0.75f, Col(234, 75, 70)}, {1, Col(164, 87, 214)}});
            FillRound(dc, g.get(), D2D1::RectF(bx0, by, bx1, by + 4), 2);
            double uv = p.data.valid && !std::isnan(p.data.cur.uv) ? p.data.cur.uv : 0;  // stod threw every frame when there was no data
            static Tween uvT;
            uvT.Set(Clamp01(uv / 11), now);
            float dx = bx0 + (float)(uvT.Get(now) * (bx1 - bx0));
            FillCircle(dc, b.Get(dc, Col(0, 0, 0, 0.25)), dx, by + 2, 6);
            FillCircle(dc, b.Get(dc, Col(255, 255, 255)), dx, by + 2, 4);
        }
        if (i == 5 && !p.data.daily.empty()) {
            // Sun arc: dashed from sunrise to sunset, the sun where it is now.
            auto& d0 = p.data.daily[0];
            float ax0 = tx - 4, aw = cw - 12, ay = ty + 56;
            auto px = [&](float u) { return ax0 + u / 100 * aw; };
            auto fgc = pc.fg;
            {
                com_ptr<ID2D1PathGeometry> g;
                com_ptr<ID2D1GeometrySink> s;
                if (SUCCEEDED(g_d2dFactory->CreatePathGeometry(g.put())) && SUCCEEDED(g->Open(s.put()))) {
                s->BeginFigure(D2D1::Point2F(px(6), ay + 22), D2D1_FIGURE_BEGIN_HOLLOW);
                s->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(px(50), ay - 14), D2D1::Point2F(px(94), ay + 22)));
                s->EndFigure(D2D1_FIGURE_END_OPEN);
                s->Close();
                dc->DrawGeometry(g.get(), b.Get(dc, WithA(fgc, 0.25)), 1, RoundStroke(true));
                }
            }
            dc->DrawLine(D2D1::Point2F(px(0), ay + 22), D2D1::Point2F(px(100), ay + 22), b.Get(dc, WithA(fgc, 0.2)), 1);
            double nowMs = NowMs();
            if (nowMs >= d0.sunrise && nowMs <= d0.sunset) {
                double q = Clamp01((nowMs - d0.sunrise) / (d0.sunset - d0.sunrise));
                // Point on the same Bezier curve as the dashes.
                double u = 1 - q;
                float sx = (float)(u * u * px(6) + 2 * u * q * px(50) + q * q * px(94));
                float sy = (float)(u * u * (ay + 22) + 2 * u * q * (ay - 14) + q * q * (ay + 22));
                auto glow = p.gfx.Disc(255, 201, 77);
                Blit(dc, glow, sx - 9, sy - 9, sx + 9, sy + 9, 0.55f);
                FillCircle(dc, b.Get(dc, Col(255, 201, 77)), sx, sy, 3.6f);
            }
        }
    }
}

// --- Hourly forecast ---------------------------------------------------------------

static void DrawHourly(ID2D1DeviceContext* dc, const PanelColors& pc, float y0, double now, double dt) {
    auto& p = g_pn;
    auto& b = p.b;
    D2D1_RECT_F card = D2D1::RectF(kPad, y0, kPad + kInner, y0 + kHourCardH);
    Card(dc, pc, card, 14);
    DrawTextAt(dc, b.Get(dc, pc.fg2), PF(11.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD), T(S_HOURLY), card.left + 12, y0 + 10, pc.fg2);
    auto hours = PanelHours(p.data);
    float ax = card.left + 12, aw = kInner - 24, ay = y0 + 31, ah = 90;
    p.hourlyRect = D2D1::RectF(ax, ay, ax + aw, ay + ah);
    float total = hours.size() * (kHourW + kHourGap) - kHourGap;
    double maxScroll = std::max(0.0, (double)(total - aw));
    p.hourScrollT = std::clamp(p.hourScrollT, 0.0, maxScroll);
    p.hourScroll += (p.hourScrollT - p.hourScroll) * std::min(1.0, dt * 14);
    D2D1_RECT_F clip = D2D1::RectF(ax - 2, ay - 2, ax + aw + 2, ay + ah + 2);
    dc->PushAxisAlignedClip(&clip, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    auto fH = PF(11.5f), fHn = PF(11.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD), fT = PF(14, DWRITE_FONT_WEIGHT_SEMI_BOLD), fP = PF(10.5f);
    for (size_t i = 0; i < hours.size() && i < 32; i++) {
        float x = ax + i * (kHourW + kHourGap) - (float)p.hourScroll;
        if (x > ax + aw + 4 || x + kHourW < ax - 4) continue;
        D2D1_RECT_F r = D2D1::RectF(x, ay, x + kHourW, ay + ah);
        bool hov = !p.dragMoved && p.mouseIn && In(r, p.mx, p.my + (float)p.scrollY) && In(p.hourlyRect, p.mx, p.my + (float)p.scrollY);
        p.hourHover[i] += ((hov ? 1 : 0) - p.hourHover[i]) * std::min(1.0, dt * 12);
        if (i == 0) FillRound(dc, b.Get(dc, Col(138, 180, 255, 0.14)), r, 10);
        if (p.hourHover[i] > 0.01) FillRound(dc, b.Get(dc, WithA(pc.card, p.hourHover[i] * 1.6)), r, 10);
        bool newDay = false;
        std::wstring label = i == 0 ? std::wstring(T(S_NOW)) : HourLabel(hours[i].t, p.data.utcOffset, &newDay);
        auto f = i == 0 || newDay ? fHn : fH;
        auto lc = i == 0 || newDay ? pc.accent : pc.fg2;
        DrawTextAt(dc, b.Get(dc, lc), f, label, x + (kHourW - TW(f, label)) / 2, ay + 5, lc);
        // "Now" uses the current weather, like the temperature and header, not the hourly forecast.
        auto icon = i == 0 ? WmoIcon(p.data.cur.code, p.data.cur.isDay) : WmoIcon(hours[i].code, hours[i].isDay);
        DrawWxIcon(dc, b, icon, x + 10, ay + 22, 30, now + i * 0.37, p.sky.phase);
        if (i < p.hourT.size()) {
            float tw = TW(fT, p.hourT[i].cur);
            p.hourT[i].Draw(dc, b.Get(dc, pc.fg), fT, x + (kHourW - tw) / 2, ay + 53, 19, pc.fg, now);
        }
        if (hours[i].pop >= 20) {
            std::wstring s = std::to_wstring(hours[i].pop) + L"%";
            DrawTextAt(dc, b.Get(dc, Col(127, 178, 255)), fP, s, x + (kHourW - TW(fP, s)) / 2, ay + 74, Col(127, 178, 255));
        }
    }
    dc->PopAxisAlignedClip();
}

// --- Week -----------------------------------------------------------------------------

static float DrawDaily(ID2D1DeviceContext* dc, const PanelColors& pc, float y0, double now) {
    auto& p = g_pn;
    auto& b = p.b;
    auto& days = p.data.daily;
    float h = 10 + 21 + std::max<size_t>(1, days.size()) * kDayRowH + 8;
    D2D1_RECT_F card = D2D1::RectF(kPad, y0, kPad + kInner, y0 + h);
    Card(dc, pc, card, 14);
    DrawTextAt(dc, b.Get(dc, pc.fg2), PF(11.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD), T(S_WEEK), card.left + 12, y0 + 10, pc.fg2);
    auto fN = PF(13, DWRITE_FONT_WEIGHT_SEMI_BOLD), fP = PF(11), fLo = PF(13), fHi = PF(13, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    float x0 = card.left + 12, rangeW = (kInner - 24) - 204 - 30;
    for (size_t i = 0; i < days.size(); i++) {
        auto& d = days[i];
        float ry = y0 + 31 + i * kDayRowH, cy = ry + kDayRowH / 2;
        if (i > 0) dc->DrawLine(D2D1::Point2F(x0, ry + 0.5f), D2D1::Point2F(x0 + kInner - 24, ry + 0.5f), b.Get(dc, pc.cardB), 1);
        DrawTextAt(dc, b.Get(dc, pc.fg), fN, DayName(d.t, (int)i, p.data.utcOffset), x0, cy - 9, pc.fg);
        DrawWxIcon(dc, b, WmoIcon(d.code, true), x0 + 70 + 3, cy - 14, 28, now + i * 0.53, p.sky.phase);
        if (d.pop >= 20) DrawTextAt(dc, b.Get(dc, Col(127, 178, 255)), fP, std::to_wstring(d.pop) + L"%", x0 + 110, cy - 8, Col(127, 178, 255));
        if (i < p.dayLo.size()) {
            p.dayLo[i].Draw(dc, b.Get(dc, pc.fg2), fLo, x0 + 154, cy - 9, 18, pc.fg2, now, true, 34);
            p.dayHi[i].Draw(dc, b.Get(dc, pc.fg), fHi, x0 + 338, cy - 9, 18, pc.fg, now, true, 34);
        }
        // Bar from min to max on a shared scale; grows from the left on open.
        float rx = x0 + 194, ryy = cy - 2.5f;
        FillRound(dc, b.Get(dc, pc.track), D2D1::RectF(rx, ryy, rx + rangeW, ryy + 5), 2.5f);
        if (i < p.barA.size()) {
            double a = p.barA[i].Get(now), bb = p.barB[i].Get(now);
            double grow = 1 - std::pow(1 - Clamp01((now - p.openT - 0.24 - i * 0.05) / 0.8), 3);
            float l = rx + (float)(a * rangeW), w = std::max(4.f, (float)((bb - a) * rangeW)) * (float)grow;
            auto g = LinearBrush(dc, D2D1::Point2F(l, 0), D2D1::Point2F(l + std::max(1.f, w), 0), {{0, TempColor(d.min)}, {1, TempColor(d.max)}});
            FillRound(dc, g.get(), D2D1::RectF(l, ryy, l + w, ryy + 5), 2.5f);
            if (i == 0) {
                float dx = rx + (float)(p.nowDot.Get(now) * rangeW);
                double appear = Clamp01((now - p.openT - 0.6) / 0.3);
                FillCircle(dc, b.Get(dc, Col(0, 0, 0, 0.3 * appear)), dx, cy, 7);
                FillCircle(dc, b.Get(dc, Col(255, 255, 255, appear)), dx, cy, 5);
            }
        }
    }
    return h;
}

// --- Frame --------------------------------------------------------------------------

// 4×4 matrix for tilting the sky (row vectors, as in D2D).
static D2D1_MATRIX_4X4_F M4Mul(const D2D1_MATRIX_4X4_F& a, const D2D1_MATRIX_4X4_F& b) {
    D2D1_MATRIX_4X4_F r{};
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            float s = 0;
            for (int k = 0; k < 4; k++) s += a.m[i][k] * b.m[k][j];
            r.m[i][j] = s;
        }
    return r;
}

static D2D1_MATRIX_4X4_F M4Id() {
    D2D1_MATRIX_4X4_F r{};
    for (int i = 0; i < 4; i++) r.m[i][i] = 1;
    return r;
}

static D2D1_MATRIX_4X4_F HeroTilt(float cx, float cy, double rxDeg, double ryDeg, double s) {
    auto t1 = M4Id();
    t1.m[3][0] = -cx;
    t1.m[3][1] = -cy;
    auto sc = M4Id();
    sc.m[0][0] = sc.m[1][1] = (float)s;
    double ax = rxDeg * D2R, ay = ryDeg * D2R;
    auto rx = M4Id();
    rx.m[1][1] = (float)std::cos(ax); rx.m[1][2] = (float)std::sin(ax);
    rx.m[2][1] = (float)-std::sin(ax); rx.m[2][2] = (float)std::cos(ax);
    auto ry = M4Id();
    ry.m[0][0] = (float)std::cos(ay); ry.m[0][2] = (float)-std::sin(ay);
    ry.m[2][0] = (float)std::sin(ay); ry.m[2][2] = (float)std::cos(ay);
    auto persp = M4Id();
    persp.m[2][3] = -1.f / 900;
    auto t2 = M4Id();
    t2.m[3][0] = cx;
    t2.m[3][1] = cy;
    return M4Mul(M4Mul(M4Mul(M4Mul(M4Mul(t1, sc), ry), rx), persp), t2);
}

static void PanelRecover(HRESULT hr) {
    LOG(L"panel: device lost (%08X), recreating", (unsigned)hr);
    PanelReleaseGraphics();
    RECT r;
    GetWindowRect(g_pn.hwnd, &r);
    // In locals: PanelEnsureGraphics zeroes pxW/pxH, and the swap chain would end up 1×1.
    UINT w = r.right - r.left, h = r.bottom - r.top;
    if (PanelEnsureGraphics()) PanelResizeSwap(w, h);
}

// Measurements: how many ms of CPU time each part of the frame takes.
struct FrameStats {
    double hero = 0, content = 0, present = 0;
    int frames = 0, gradients = 0;
    static double Ms() {
        LARGE_INTEGER c, f;
        QueryPerformanceCounter(&c);
        QueryPerformanceFrequency(&f);
        return c.QuadPart * 1000.0 / f.QuadPart;
    }
};
static FrameStats g_pnStats;

static void PanelFrame() {
    auto& p = g_pn;
    if (!p.dc || !p.target) return;
    double tA = FrameStats::Ms();
    int gr0 = g_gradientCount.load();
    double nowMs = NowMs(), now = nowMs / 1000;
    // Clock set back: dt must not go negative (flashes, vanished layers).
    double dt = p.lastFrame ? std::clamp((nowMs - p.lastFrame) / 1000, 0.0, 0.05) : 1 / 60.0;
    p.lastFrame = nowMs;

    // Focus moved to another window (click outside the panel): close.
    HWND fg = GetForegroundWindow();
    if (fg == p.hwnd) p.activated = true;
    else if (nowMs - p.shownAt > 400 && (p.activated || fg != p.fgAtShow) && !p.keepOpen) {
        PanelHide(L"focus");
        return;
    }
    if (nowMs - p.lastSky > 30000 && p.data.place.valid()) {
        p.lastSky = nowMs;
        p.sky = SkyAt(nowMs + p.data.timeShiftMs, p.data.place.lat, p.data.place.lon);
        PanelHeroSky(p.sky, p.data.place, false);
        p.amb.sky = p.sky;
    }
    PanelApplyData(now, false);

    // Window height from the content.
    RECT want = PanelPlace(p.contentH);
    RECT cur;
    GetWindowRect(p.hwnd, &cur);
    if (want.bottom - want.top != cur.bottom - cur.top || want.top != cur.top) {
        SetWindowPos(p.hwnd, nullptr, want.left, want.top, want.right - want.left, want.bottom - want.top, SWP_NOZORDER | SWP_NOACTIVATE);
        PanelResizeSwap((UINT)(want.right - want.left), (UINT)(want.bottom - want.top));
        p.viewH = (want.bottom - want.top) / p.scale;
    }
    double maxScrollY = std::max(0.0, (double)(p.contentH - p.viewH));
    p.scrollYT = std::clamp(p.scrollYT, 0.0, maxScrollY);
    p.scrollY += (p.scrollYT - p.scrollY) * std::min(1.0, dt * 14);

    // Sky tilt following the mouse.
    D2D1_RECT_F heroR = D2D1::RectF(kPad, kPad, kPad + kInner, kPad + kHeroH);
    float cmx = p.mx, cmy = p.my + (float)p.scrollY;
    bool overHero = p.mouseIn && !p.dragging && In(heroR, cmx, cmy);
    double tx = 0, ty = 0;
    if (overHero) {
        double ux = (cmx - heroR.left) / kInner - 0.5, uy = (cmy - heroR.top) / kHeroH - 0.5;
        tx = -uy * 7;
        ty = ux * 9;
        p.hero.ptrT[0] = ux;
        p.hero.ptrT[1] = uy;
    } else {
        p.hero.ptrT[0] = p.hero.ptrT[1] = 0;
    }
    double te = std::min(1.0, dt * (overHero ? 9 : 4));
    p.tiltX += (tx - p.tiltX) * te;
    p.tiltY += (ty - p.tiltY) * te;
    p.tiltA += ((overHero ? 1 : 0) - p.tiltA) * std::min(1.0, dt * 5);

    // 1. Sky with text into a separate image.
    UINT hw = (UINT)std::ceil(kInner * p.scale), hh = (UINT)std::ceil(kHeroH * p.scale);
    if (!p.heroBmp || p.heroPxW != hw || p.heroPxH != hh) {
        p.heroBmp = SceneSprites::Target(p.dc.get(), hw, hh);
        p.heroPxW = hw;
        p.heroPxH = hh;
    }
    if (!p.heroBmp) return;
    // The shared solid brush is created once; if that fails, skip the frame
    // (every drawing call below relies on it).
    if (!p.b.Get(p.dc.get(), D2D1::ColorF(0, 0, 0, 0))) return;
    p.dc->SetTarget(p.heroBmp.get());
    p.dc->BeginDraw();
    p.dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    p.dc->SetTransform(D2D1::Matrix3x2F::Scale(p.scale, p.scale));
    p.dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    {
        com_ptr<ID2D1RoundedRectangleGeometry> rr;
        g_d2dFactory->CreateRoundedRectangleGeometry(D2D1::RoundedRect(D2D1::RectF(0, 0, kInner, kHeroH), 14, 14), rr.put());
        p.dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), rr.get()), nullptr);
        Guard(L"hero", [&] { DrawHeroContent(p.dc.get(), now, dt); });
        p.dc->PopLayer();
    }
    HRESULT hr = p.dc->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) { PanelRecover(hr); return; }
    double tB = FrameStats::Ms();

    // 2. The whole window.
    p.dc->SetTarget(p.target.get());
    p.dc->BeginDraw();
    p.dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    p.dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    auto base = D2D1::Matrix3x2F::Scale(p.scale, p.scale);
    p.dc->SetTransform(base);
    p.amb.dark = p.dark;
    p.amb.Resize(kPW, p.viewH);
    Guard(L"ambient", [&] { p.amb.Step(p.dc.get(), p.b, dt); });
    auto pc = PanelPalette(p.dark);
    p.dc->SetTransform(D2D1::Matrix3x2F::Translation(0, (float)-p.scrollY) * base);
    Guard(L"content", [&] {
        auto* dc = p.dc.get();
        {
            Reveal rv(dc, now, 0);
            // Shadow under the sky: several soft layers, shifting with the tilt.
            float sx = (float)(-p.tiltY / 9 * 14 * p.tiltA), sy = (float)(6 + (p.tiltX / 7) * 6 * p.tiltA);
            for (int k = 0; k < 8; k++) {
                float g = 1.5f + k * 2.4f;
                FillRound(dc, p.b.Get(dc, Col(0, 0, 0, 0.02 * (1 + 0.4 * p.tiltA))),
                          D2D1::RectF(heroR.left - g * 0.6f + sx + 3, heroR.top + sy + 6 - g * 0.2f, heroR.right + g * 0.6f + sx - 3, heroR.bottom + g + sy - 4), 14 + g * 0.6f);
            }
            auto m4 = HeroTilt((heroR.left + heroR.right) / 2, (heroR.top + heroR.bottom) / 2, p.tiltX, p.tiltY, 1 + 0.012 * p.tiltA);
            dc->DrawBitmap(p.heroBmp.get(), &heroR, 1, D2D1_INTERPOLATION_MODE_LINEAR, nullptr, &m4);
        }
        float y = kPad + kHeroH + kGap;
        { Reveal rv(dc, now, 1); DrawStats(dc, pc, y, now, dt); }
        y += kStatRow1 + kGap + kStatRow2 + kGap;
        { Reveal rv(dc, now, 2); DrawHourly(dc, pc, y, now, dt); }
        y += kHourCardH + kGap;
        float dh = 0;
        { Reveal rv(dc, now, 3); dh = DrawDaily(dc, pc, y, now); }
        y += dh + kGap;
        {
            Reveal rv(dc, now, 4);
            auto fF = PF(10.5f);
            p.updated.Draw(dc, p.b.Get(dc, pc.fg3), fF, kPad + 4, y, pc.fg3, now);
            std::wstring src = L"Open-Meteo · NOAA";
            DrawTextAt(dc, p.b.Get(dc, pc.fg3), fF, src, kPW - kPad - 4 - TW(fF, src), y, pc.fg3);
        }
    });
    p.dc->SetTransform(base);
    p.glass.W = kPW;
    p.glass.H = p.viewH;
    p.glass.dpr = p.scale;
    Guard(L"glass", [&] { p.glass.Step(p.dc.get(), p.gfx.dc.get(), p.b, dt); });
    hr = p.dc->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) { PanelRecover(hr); return; }
    double tC = FrameStats::Ms();
    // Pacing comes from the thread timer (60 fps); Present doesn't wait for vsync:
    // on a variable-refresh display (240 Hz) "every Nth frame" gave 15–30 fps.
    hr = p.swap->Present(0, 0);
    if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) PanelRecover(hr);
    auto& st = g_pnStats;
    st.hero += tB - tA;
    st.content += tC - tB;
    st.present += FrameStats::Ms() - tC;
    st.gradients += g_gradientCount.load() - gr0;
    if (++st.frames == 240) {
        if (g_perfLog)
            LOG(L"panel perf: hero %.2f ms, content %.2f ms, present %.2f ms, gradients %.1f per frame", st.hero / 240, st.content / 240,
                st.present / 240, st.gradients / 240.0);
        st = FrameStats{};
    }
}

// --- Window and thread ----------------------------------------------------------

static LRESULT CALLBACK PanelWndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    auto& p = g_pn;
    switch (msg) {
        case WM_NCCALCSIZE:
            if (wp) return 0;
            break;
        case WM_NCHITTEST:
            return HTCLIENT;
        case WM_PANEL_TOGGLE:
            Guard(L"panel toggle", [&] {
                LOG(L"panel toggle: visible=%d sinceHide=%.0f", (int)p.visible, NowMs() - p.hiddenAt);
                if (p.visible) PanelHide(L"toggle");
                else if (NowMs() - p.hiddenAt > 300) PanelShow();
            });
            return 0;
        case WM_PANEL_NOTIFY:
            if (!p.visible) Guard(L"panel notify", [&] { PanelShow(); });
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE) {
                if (p.visible && NowMs() - p.shownAt > 400 && !p.keepOpen) PanelHide(L"blur");
            } else {
                p.activated = true;
                SetFocus(h);  // without focus, Esc doesn't arrive as WM_KEYDOWN
            }
            return 0;
        case WM_TIMER:
            if (wp == 2) {
                KillTimer(h, 2);
                Guard(L"panel dev open", [&] { PanelShow(); });
                return 0;
            }
            if (wp == 1) {
                KillTimer(h, 1);
                if (!p.visible) {
                    LOG(L"panel: releasing graphics");
                    PanelReleaseGraphics();
                }
            }
            return 0;
        case WM_KEYDOWN:
            // ↑↓ PgUp PgDn Home End scroll, ←→ hourly forecast, F5 refresh.
            switch (wp) {
                case VK_ESCAPE: PanelHide(L"esc"); break;
                case VK_UP: p.scrollYT -= 60; break;
                case VK_DOWN: p.scrollYT += 60; break;
                case VK_PRIOR: p.scrollYT -= p.viewH * 0.85; break;
                case VK_NEXT: p.scrollYT += p.viewH * 0.85; break;
                case VK_HOME: p.scrollYT = 0; break;
                case VK_END: p.scrollYT = 1e6; break;  // the frame will clamp it
                case VK_LEFT: p.hourScrollT -= 104; break;
                case VK_RIGHT: p.hourScrollT += 104; break;
                case VK_F5:
                    p.refreshT0 = NowMs() / 1000;
                    RequestRefresh(true);
                    break;
            }
            return 0;
        case WM_MOUSEMOVE: {
            p.mx = GET_X_LPARAM(lp) / p.scale;
            p.my = GET_Y_LPARAM(lp) / p.scale;
            if (!p.mouseIn) {
                p.mouseIn = true;
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, h, 0};
                TrackMouseEvent(&tme);
            }
            if (p.dragging) {
                if (std::abs(p.mx - p.dragX0) > 4) p.dragMoved = true;
                p.hourScrollT = p.dragScroll0 - (p.mx - p.dragX0);
                p.hourScroll = p.hourScrollT;
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            p.mouseIn = false;
            p.mx = p.my = -1000;
            return 0;
        case WM_LBUTTONDOWN: {
            float x = GET_X_LPARAM(lp) / p.scale, y = GET_Y_LPARAM(lp) / p.scale + (float)p.scrollY;
            if (In(p.refreshRect, x, y)) {
                p.refreshT0 = NowMs() / 1000;
                RequestRefresh(true);
            } else if (In(p.hourlyRect, x, y)) {
                p.dragging = true;
                p.dragMoved = false;
                p.dragX0 = x;
                p.dragScroll0 = p.hourScrollT;
                SetCapture(h);
            }
            return 0;
        }
        case WM_LBUTTONUP:
            if (p.dragging) {
                p.dragging = false;
                ReleaseCapture();
            }
            p.dragMoved = false;
            return 0;
        case WM_MOUSEWHEEL: {
            POINT pt{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            ScreenToClient(h, &pt);
            float x = pt.x / p.scale, y = pt.y / p.scale + (float)p.scrollY;
            double delta = GET_WHEEL_DELTA_WPARAM(wp) / 120.0;
            if (In(p.hourlyRect, x, y)) p.hourScrollT -= delta * 104;
            else p.scrollYT -= delta * 80;
            return 0;
        }
        case WM_MOUSEHWHEEL: {
            p.hourScrollT += GET_WHEEL_DELTA_WPARAM(wp) / 120.0 * 104;
            return 0;
        }
        case WM_SETCURSOR: {
            POINT pt;
            GetCursorPos(&pt);
            ScreenToClient(h, &pt);
            float x = pt.x / p.scale, y = pt.y / p.scale + (float)p.scrollY;
            SetCursor(LoadCursorW(nullptr, In(p.refreshRect, x, y) ? IDC_HAND : IDC_ARROW));
            return TRUE;
        }
        case WM_CLOSE:
            // Alt+F4 just hides; the window is destroyed only on mod unload,
            // otherwise the capsule could no longer open the forecast.
            if (!p.stop) {
                if (p.visible) PanelHide(L"close");
                return 0;
            }
            DestroyWindow(h);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

static void PanelThread() {
    auto& p = g_pn;
    HMODULE mod = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)&PanelWndProc, &mod);
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = PanelWndProc;
    wc.hInstance = mod;
    wc.lpszClassName = L"SkyglassPanel";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    if (!RegisterClassExW(&wc)) {
        LOG(L"panel: RegisterClassEx failed %lu", GetLastError());
        return;
    }
    p.hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOREDIRECTIONBITMAP, wc.lpszClassName, L"Skyglass",
                             WS_POPUP | WS_CAPTION, 0, 0, 420, 860, nullptr, nullptr, mod, nullptr);
    if (!p.hwnd) {
        LOG(L"panel: CreateWindow failed %lu", GetLastError());
        UnregisterClassW(wc.lpszClassName, mod);
        return;
    }
    // Unload started while the window was being created: StopPanelThread didn't know the hwnd.
    if (p.stop) PostMessageW(p.hwnd, WM_CLOSE, 0, 0);
    // Acrylic, rounded corners, no system window animation (we draw the appearance ourselves).
    MARGINS m{-1, -1, -1, -1};
    DwmExtendFrameIntoClientArea(p.hwnd, &m);
    int backdrop = 3;  // DWMSBT_TRANSIENTWINDOW: acrylic
    DwmSetWindowAttribute(p.hwnd, 38 /*DWMWA_SYSTEMBACKDROP_TYPE*/, &backdrop, sizeof(backdrop));
    int corner = 2;  // DWMWCP_ROUND
    DwmSetWindowAttribute(p.hwnd, 33 /*DWMWA_WINDOW_CORNER_PREFERENCE*/, &corner, sizeof(corner));
    BOOL noAnim = TRUE;
    DwmSetWindowAttribute(p.hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &noAnim, sizeof(noAnim));
    // A high-resolution timer drives 60 frames per second while the panel is open.
    HANDLE frameTimer = CreateWaitableTimerExW(nullptr, nullptr, 0x00000002 /*CREATE_WAITABLE_TIMER_HIGH_RESOLUTION*/, TIMER_ALL_ACCESS);
    if (!frameTimer) frameTimer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    p.keepOpen = DevFlag(L"keepopen");
    LOG(L"panel thread ready");
    if (DevFlag(L"openpanel")) SetTimer(p.hwnd, 2, 6000, nullptr);
    MSG msg;
    for (;;) {
        if (p.visible) {
            bool quit = false;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) { quit = true; break; }
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            if (quit) break;
            double t0 = NowMs();
            if (p.visible) Guard(L"panel frame", [] { PanelFrame(); });
            if (p.visible) {
                double wait = std::max(1.0, 1000.0 / 60 - (NowMs() - t0));
                LARGE_INTEGER due;
                due.QuadPart = -(LONGLONG)(wait * 10000);
                SetWaitableTimer(frameTimer, &due, 0, nullptr, nullptr, FALSE);
                MsgWaitForMultipleObjectsEx(1, &frameTimer, 100, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            }
        } else {
            BOOL r = GetMessageW(&msg, nullptr, 0, 0);
            if (r <= 0) break;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    if (frameTimer) CloseHandle(frameTimer);
    PanelReleaseGraphics();
    p.hero = SkyScene{};
    p.heroLeaving = SkyScene{};
    // PanelState has no destructor ([[clang::no_destroy]]): free what it holds.
    p.data = WeatherData{};
    p.amb = decltype(p.amb){};
    p.glass = decltype(p.glass){};
    p.hourT = {};
    p.dayLo = {};
    p.dayHi = {};
    p.barA = {};
    p.barB = {};
    p.gfx.formats.clear();
    ClearTextCaches();
    p.hwnd = nullptr;
    UnregisterClassW(wc.lpszClassName, mod);
    LOG(L"panel thread stopped");
}

static void StartPanelThread() {
    g_pn.visible = false;
    g_pn.stop = false;
    g_pn.thread = std::thread(PanelThread);
}

static void StopPanelThread() {
    g_pn.stop = true;
    if (g_pn.hwnd) PostMessageW(g_pn.hwnd, WM_CLOSE, 0, 0);
    if (g_pn.thread.joinable()) g_pn.thread.join();
}


// ============================================================================
// Mod entry points
// ============================================================================

BOOL Wh_ModInit() {
    wchar_t path[MAX_PATH]{};
    if (Wh_GetModStoragePath(path, MAX_PATH)) {
        g_storageDir = path;
        CreateDirectoryW(path, nullptr);
    }
    // Development kill switch: disable.flag in the mod storage folder keeps
    // a broken build from crash-looping Explorer while testing.
    if (!g_storageDir.empty() && GetFileAttributesW((g_storageDir + L"\\disable.flag").c_str()) != INVALID_FILE_ATTRIBUTES) {
        Wh_Log(L"disabled by disable.flag");
        return FALSE;
    }
    LoadSettings();
    g_perfLog = DevFlag(L"perf");
    LOG(L"init %s", WH_MOD_VERSION);
    if (!HookTaskbarSymbols()) {
        LOG(L"taskbar symbols unavailable");
        return FALSE;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    LOG(L"after init");
    g_unloading = false;
    // The data and panel threads and the display notification start only
    // when the taskbar is found in this process (see InjectorThread).
    StartInjector();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    LOG(L"settings changed");
    RequestRefresh(true);
    if (HWND tb = FindTaskbarWindow()) {
        RunOnWindowThread(tb, [] {
            Guard(L"settings", [] {
                // Sky on/off or capsule offset changed: the injector re-applies them.
                g_tb.appliedOffset = -1;
                g_tb.seenVersion = ~0u;
                if (g_tb.injected && (bool)g_tb.sky.anchor != CurrentSettings().skyBehindIcons) RemoveInjected();
            });
        });
    }
    g_injectorWake.notify_all();
    // The forecast panel picks up the new data by itself.
}

void Wh_ModBeforeUninit() {
    LOG(L"before uninit");
    g_unloading = true;
    StopInjector();
    WatchDisplayState(false);  // after the injector thread, which registers it
    StopPanelThread();
}

void Wh_ModUninit() {
    StopDataThread();
    // All threads are joined: release the shared Direct2D/DirectWrite objects
    // here, not in DLL destructors (which run under the loader lock).
    ReleaseSharedGraphics();
    LOG(L"uninit");
}

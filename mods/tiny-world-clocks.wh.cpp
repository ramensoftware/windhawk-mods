// ==WindhawkMod==
// @id              tiny-world-clocks
// @name            Tiny World Clocks
// @description     Adds up to four clocks for other time zones next to the Windows 11 taskbar clock, in the style of Micrographics Taskbar Clock, with a free choice of font
// @version         0.1
// @author          Rustam Galimyanov
// @github          https://github.com/rustamgk
// @homepage        https://github.com/rustamgk/tiny
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Tiny World Clocks

Adds one to four clocks for other time zones next to the taskbar clock of
Windows 11. They match the look of
[Micrographics Taskbar Clock](https://windhawk.net/mods/micrographics-taskbar-clock)
and work with or without it.

![The clocks with different fonts, colors and layouts](https://raw.githubusercontent.com/rustamgk/tiny/main/windhawk/images/preview.png)

* Every clock has its own time zone and an optional short name.
* The time format is free, for example `HH:mm`, `h:mm tt` or `ddd HH:mm`.
* Font family, size, weight, width and italics can be chosen.
* The weekday appears when it's another day there.
* The taskbar makes room for the clocks, so they don't cover anything.
* The text color follows the taskbar, on every monitor with a clock.

## Similar mods

* [Micrographics Taskbar Clock](https://windhawk.net/mods/micrographics-taskbar-clock)
  replaces the local clock with a Micrographics style one, and has no other time
  zones. This mod leaves the local clock as it is and adds separate clocks for
  other time zones next to it. The two can be used together.
* [Taskbar Clock Customization](https://windhawk.net/mods/taskbar-clock-customization)
  changes the text of the local clock, which can include the time in other time
  zones. It's the better choice for times as plain text inside the clock. With
  this mod, every time zone is a clock of its own, with a name, a weekday and
  its own layout, and the local clock stays unchanged.

## Time format

| Pattern | Shows |
| --- | --- |
| `H`, `HH` | Hour, 0-23 |
| `h`, `hh` | Hour, 1-12 |
| `mm` | Minutes |
| `ss` | Seconds |
| `tt` | AM/PM |
| `ddd`, `dddd` | Weekday, short or full |
| `d`, `dd` | Day of the month |
| `M`, `MM`, `MMM`, `MMMM` | Month |
| `yy`, `yyyy` | Year |

Text in single quotes is shown as it is.

## Fonts

Any installed font can be used. A font shows only the weights and widths it
has. Bahnschrift, which comes with Windows, has light to bold weights and
condensed widths.

## Limits

Only the first four clocks are shown. The clocks are hidden on a vertical
taskbar.

The time zones come from Windows. A clock shows `--:--` if its time zone doesn't
exist in the installed version of Windows, which can happen with recently added
ones.

## Credits

The access to the taskbar and the proportions of the pills are based on
Micrographics Taskbar Clock by SAM2WOW (MIT license).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- clocks:
  - - timeZone: Eastern Standard Time
      $name: Time zone
      $options:
      - local: Time zone of this PC
      - Dateline Standard Time: "(UTC-12:00) International Date Line West"
      - UTC-11: "(UTC-11:00) Coordinated Universal Time-11"
      - Aleutian Standard Time: "(UTC-10:00) Aleutian Islands"
      - Hawaiian Standard Time: "(UTC-10:00) Hawaii"
      - Marquesas Standard Time: "(UTC-09:30) Marquesas Islands"
      - Alaskan Standard Time: "(UTC-09:00) Alaska"
      - UTC-09: "(UTC-09:00) Coordinated Universal Time-09"
      - British Columbia Standard Time: "(UTC-07:00) Pacific Time (British Columbia)"
      - Pacific Standard Time (Mexico): "(UTC-08:00) Baja California"
      - UTC-08: "(UTC-08:00) Coordinated Universal Time-08"
      - Pacific Standard Time: "(UTC-08:00) Pacific Time (US & Canada)"
      - Alberta Standard Time: "(UTC-06:00) Mountain Time (Alberta)"
      - US Mountain Standard Time: "(UTC-07:00) Arizona"
      - Mountain Standard Time (Mexico): "(UTC-07:00) La Paz, Mazatlan"
      - Mountain Standard Time: "(UTC-07:00) Mountain Time (US & Canada)"
      - Yukon Standard Time: "(UTC-07:00) Yukon"
      - Manitoba Standard Time: "(UTC-05:00) Manitoba"
      - Central America Standard Time: "(UTC-06:00) Central America"
      - Central Standard Time: "(UTC-06:00) Central Time (US & Canada)"
      - Easter Island Standard Time: "(UTC-06:00) Easter Island"
      - Central Standard Time (Mexico): "(UTC-06:00) Guadalajara, Mexico City, Monterrey"
      - Canada Central Standard Time: "(UTC-06:00) Saskatchewan"
      - SA Pacific Standard Time: "(UTC-05:00) Bogota, Lima, Quito, Rio Branco"
      - Eastern Standard Time (Mexico): "(UTC-05:00) Chetumal"
      - Eastern Standard Time: "(UTC-05:00) Eastern Time (US & Canada)"
      - Haiti Standard Time: "(UTC-05:00) Haiti"
      - Cuba Standard Time: "(UTC-05:00) Havana"
      - US Eastern Standard Time: "(UTC-05:00) Indiana (East)"
      - Turks And Caicos Standard Time: "(UTC-05:00) Turks and Caicos"
      - Atlantic Standard Time: "(UTC-04:00) Atlantic Time (Canada)"
      - Venezuela Standard Time: "(UTC-04:00) Caracas"
      - Central Brazilian Standard Time: "(UTC-04:00) Cuiaba"
      - SA Western Standard Time: "(UTC-04:00) Georgetown, La Paz, Manaus, San Juan"
      - Pacific SA Standard Time: "(UTC-04:00) Santiago"
      - Newfoundland Standard Time: "(UTC-03:30) Newfoundland"
      - Tocantins Standard Time: "(UTC-03:00) Araguaina"
      - Paraguay Standard Time: "(UTC-03:00) Asuncion"
      - E. South America Standard Time: "(UTC-03:00) Brasilia"
      - SA Eastern Standard Time: "(UTC-03:00) Cayenne, Fortaleza"
      - Argentina Standard Time: "(UTC-03:00) City of Buenos Aires"
      - Montevideo Standard Time: "(UTC-03:00) Montevideo"
      - Magallanes Standard Time: "(UTC-03:00) Punta Arenas"
      - Saint Pierre Standard Time: "(UTC-03:00) Saint Pierre and Miquelon"
      - Bahia Standard Time: "(UTC-03:00) Salvador"
      - UTC-02: "(UTC-02:00) Coordinated Universal Time-02"
      - Greenland Standard Time: "(UTC-02:00) Greenland"
      - Mid-Atlantic Standard Time: "(UTC-02:00) Mid-Atlantic - Old"
      - Azores Standard Time: "(UTC-01:00) Azores"
      - Cape Verde Standard Time: "(UTC-01:00) Cabo Verde Is."
      - UTC: "(UTC) Coordinated Universal Time"
      - Morocco Standard Time: "(UTC+00:00) Casablanca"
      - GMT Standard Time: "(UTC+00:00) Dublin, Edinburgh, Lisbon, London"
      - Greenwich Standard Time: "(UTC+00:00) Monrovia, Reykjavik"
      - Sao Tome Standard Time: "(UTC+00:00) Sao Tome"
      - W. Europe Standard Time: "(UTC+01:00) Amsterdam, Berlin, Bern, Rome, Stockholm, Vienna"
      - Central Europe Standard Time: "(UTC+01:00) Belgrade, Bratislava, Budapest, Ljubljana, Prague"
      - Romance Standard Time: "(UTC+01:00) Brussels, Copenhagen, Madrid, Paris"
      - Central European Standard Time: "(UTC+01:00) Sarajevo, Skopje, Warsaw, Zagreb"
      - W. Central Africa Standard Time: "(UTC+01:00) West Central Africa"
      - GTB Standard Time: "(UTC+02:00) Athens, Bucharest"
      - Middle East Standard Time: "(UTC+02:00) Beirut"
      - Egypt Standard Time: "(UTC+02:00) Cairo"
      - E. Europe Standard Time: "(UTC+02:00) Chisinau"
      - West Bank Standard Time: "(UTC+02:00) Gaza, Hebron"
      - South Africa Standard Time: "(UTC+02:00) Harare, Pretoria"
      - FLE Standard Time: "(UTC+02:00) Helsinki, Kyiv, Riga, Sofia, Tallinn, Vilnius"
      - Israel Standard Time: "(UTC+02:00) Jerusalem"
      - South Sudan Standard Time: "(UTC+02:00) Juba"
      - Kaliningrad Standard Time: "(UTC+02:00) Kaliningrad"
      - Sudan Standard Time: "(UTC+02:00) Khartoum"
      - Libya Standard Time: "(UTC+02:00) Tripoli"
      - Namibia Standard Time: "(UTC+02:00) Windhoek"
      - Jordan Standard Time: "(UTC+03:00) Amman"
      - Arabic Standard Time: "(UTC+03:00) Baghdad"
      - Syria Standard Time: "(UTC+03:00) Damascus"
      - Turkey Standard Time: "(UTC+03:00) Istanbul"
      - Arab Standard Time: "(UTC+03:00) Kuwait, Riyadh"
      - Belarus Standard Time: "(UTC+03:00) Minsk"
      - Russian Standard Time: "(UTC+03:00) Moscow, St. Petersburg"
      - E. Africa Standard Time: "(UTC+03:00) Nairobi"
      - Volgograd Standard Time: "(UTC+03:00) Volgograd"
      - Iran Standard Time: "(UTC+03:30) Tehran"
      - Arabian Standard Time: "(UTC+04:00) Abu Dhabi, Muscat"
      - Astrakhan Standard Time: "(UTC+04:00) Astrakhan, Ulyanovsk"
      - Azerbaijan Standard Time: "(UTC+04:00) Baku"
      - Russia Time Zone 3: "(UTC+04:00) Izhevsk, Samara"
      - Mauritius Standard Time: "(UTC+04:00) Port Louis"
      - Saratov Standard Time: "(UTC+04:00) Saratov"
      - Georgian Standard Time: "(UTC+04:00) Tbilisi"
      - Caucasus Standard Time: "(UTC+04:00) Yerevan"
      - Afghanistan Standard Time: "(UTC+04:30) Kabul"
      - West Asia Standard Time: "(UTC+05:00) Ashgabat, Tashkent"
      - Qyzylorda Standard Time: "(UTC+05:00) Astana"
      - Ekaterinburg Standard Time: "(UTC+05:00) Ekaterinburg"
      - Pakistan Standard Time: "(UTC+05:00) Islamabad, Karachi"
      - India Standard Time: "(UTC+05:30) Chennai, Kolkata, Mumbai, New Delhi"
      - Sri Lanka Standard Time: "(UTC+05:30) Sri Jayawardenepura"
      - Nepal Standard Time: "(UTC+05:45) Kathmandu"
      - Central Asia Standard Time: "(UTC+06:00) Bishkek"
      - Bangladesh Standard Time: "(UTC+06:00) Dhaka"
      - Omsk Standard Time: "(UTC+06:00) Omsk"
      - Myanmar Standard Time: "(UTC+06:30) Yangon (Rangoon)"
      - SE Asia Standard Time: "(UTC+07:00) Bangkok, Hanoi, Jakarta"
      - Altai Standard Time: "(UTC+07:00) Barnaul, Gorno-Altaysk"
      - W. Mongolia Standard Time: "(UTC+07:00) Hovd"
      - North Asia Standard Time: "(UTC+07:00) Krasnoyarsk"
      - N. Central Asia Standard Time: "(UTC+07:00) Novosibirsk"
      - Tomsk Standard Time: "(UTC+07:00) Tomsk"
      - China Standard Time: "(UTC+08:00) Beijing, Chongqing, Hong Kong, Urumqi"
      - North Asia East Standard Time: "(UTC+08:00) Irkutsk"
      - Singapore Standard Time: "(UTC+08:00) Kuala Lumpur, Singapore"
      - W. Australia Standard Time: "(UTC+08:00) Perth"
      - Taipei Standard Time: "(UTC+08:00) Taipei"
      - Ulaanbaatar Standard Time: "(UTC+08:00) Ulaanbaatar"
      - Aus Central W. Standard Time: "(UTC+08:45) Eucla"
      - Transbaikal Standard Time: "(UTC+09:00) Chita"
      - Tokyo Standard Time: "(UTC+09:00) Osaka, Sapporo, Tokyo"
      - North Korea Standard Time: "(UTC+09:00) Pyongyang"
      - Korea Standard Time: "(UTC+09:00) Seoul"
      - Yakutsk Standard Time: "(UTC+09:00) Yakutsk"
      - Cen. Australia Standard Time: "(UTC+09:30) Adelaide"
      - AUS Central Standard Time: "(UTC+09:30) Darwin"
      - E. Australia Standard Time: "(UTC+10:00) Brisbane"
      - AUS Eastern Standard Time: "(UTC+10:00) Canberra, Melbourne, Sydney"
      - West Pacific Standard Time: "(UTC+10:00) Guam, Port Moresby"
      - Tasmania Standard Time: "(UTC+10:00) Hobart"
      - Vladivostok Standard Time: "(UTC+10:00) Vladivostok"
      - Lord Howe Standard Time: "(UTC+10:30) Lord Howe Island"
      - Bougainville Standard Time: "(UTC+11:00) Bougainville Island"
      - Russia Time Zone 10: "(UTC+11:00) Chokurdakh"
      - Magadan Standard Time: "(UTC+11:00) Magadan"
      - Norfolk Standard Time: "(UTC+11:00) Norfolk Island"
      - Sakhalin Standard Time: "(UTC+11:00) Sakhalin"
      - Central Pacific Standard Time: "(UTC+11:00) Solomon Is., New Caledonia"
      - Russia Time Zone 11: "(UTC+12:00) Anadyr, Petropavlovsk-Kamchatsky"
      - New Zealand Standard Time: "(UTC+12:00) Auckland, Wellington"
      - UTC+12: "(UTC+12:00) Coordinated Universal Time+12"
      - Fiji Standard Time: "(UTC+12:00) Fiji"
      - Kamchatka Standard Time: "(UTC+12:00) Petropavlovsk-Kamchatsky - Old"
      - Chatham Islands Standard Time: "(UTC+12:45) Chatham Islands"
      - UTC+13: "(UTC+13:00) Coordinated Universal Time+13"
      - Tonga Standard Time: "(UTC+13:00) Nuku'alofa"
      - Samoa Standard Time: "(UTC+13:00) Samoa"
      - Line Islands Standard Time: "(UTC+14:00) Kiritimati Island"
    - name: NYC
      $name: Short name
      $description: Leave empty to show only the time.
  $name: Clocks (one to four)
- timeFormat: HH:mm
  $name: Time format
  $description: >-
    For example HH:mm, HH:mm:ss, h:mm tt or ddd HH:mm. See the details page for
    all patterns.
- position: left
  $name: Position
  $options:
  - left: Left of the taskbar clock
  - right: Right of the taskbar clock
- layout: oneRow
  $name: Layout
  $options:
  - oneRow: One row
  - twoRows: Two rows of clocks
  - stacked: Name above time
- nameStyle: filled
  $name: Style of the short name
  $options:
  - filled: Filled pill
  - outlined: Outlined pill
  - plain: Plain text
- weekday: different
  $name: Weekday
  $description: Shown in an outlined pill.
  $options:
  - different: When it's another day than here
  - always: Always
  - never: Never
- fontFamily: Bahnschrift
  $name: Font family
  $description: >-
    Any installed font, for example Bahnschrift, Cascadia Mono or Segoe UI
    Variable.
- fontSize: 12
  $name: Font size
  $description: >-
    From 6 to 40. The clocks shrink automatically if they don't fit the taskbar
    height.
- fontWeight: normal
  $name: Font weight
  $options:
  - thin: Thin
  - extralight: Extra light
  - light: Light
  - semilight: Semi light
  - normal: Normal
  - medium: Medium
  - semibold: Semi bold
  - bold: Bold
  - extrabold: Extra bold
  - black: Black
- fontWidth: normal
  $name: Font width
  $options:
  - condensed: Condensed
  - semicondensed: Semi condensed
  - normal: Normal
  - semiexpanded: Semi expanded
  - expanded: Expanded
- italic: false
  $name: Italic
- uppercase: true
  $name: Uppercase weekdays, months and AM/PM
- textColor: ""
  $name: Text color
  $description: >-
    #RRGGBB or #AARRGGBB. Leave empty to follow the taskbar's text color.
- pillColor: ""
  $name: Pill color
  $description: Leave empty to use the text color.
*/
// ==/WindhawkModSettings==

// Parts of this mod are based on Micrographics Taskbar Clock:
//
// MIT License
// Copyright (c) 2026 SAM2WOW
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cwchar>
#include <limits>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <windows.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.h>
#include <winrt/base.h>

using namespace winrt::Windows::UI::Xaml;

////////////////////////////////////////////////////////////////////////////////
// Settings

constexpr int kMaxClocks = 4;

enum class ClockLayout { OneRow, TwoRows, Stacked };
enum class NameStyle { Filled, Outlined, Plain };
enum class WeekdayMode { Different, Always, Never };

struct Clock {
    std::wstring name;
    // Without a value, the clock shows the time of this PC.
    std::optional<DYNAMIC_TIME_ZONE_INFORMATION> timeZone;
    // The time zone doesn't exist in this version of Windows.
    bool unknownTimeZone = false;
};

struct Settings {
    std::vector<Clock> clocks;
    std::wstring timeFormat;
    bool atRight = false;
    ClockLayout layout = ClockLayout::OneRow;
    NameStyle nameStyle = NameStyle::Filled;
    WeekdayMode weekday = WeekdayMode::Different;
    std::wstring fontFamily;
    double fontSize = 12;
    uint16_t fontWeight = 400;
    winrt::Windows::UI::Text::FontStretch fontWidth =
        winrt::Windows::UI::Text::FontStretch::Normal;
    bool italic = false;
    bool uppercase = true;
    std::optional<winrt::Windows::UI::Color> textColor;
    std::optional<winrt::Windows::UI::Color> pillColor;
};

// Accessed from the taskbar UI thread once the mod is initialized.
Settings g_settings;
unsigned g_settingsGeneration = 0;

// Changed settings, until the taskbar UI thread picks them up.
std::mutex g_pendingSettingsMutex;
std::optional<Settings> g_pendingSettings;

std::atomic<bool> g_unloading;

std::wstring Trim(std::wstring_view s) {
    size_t begin = s.find_first_not_of(L" \t\r\n");
    if (begin == std::wstring_view::npos) {
        return {};
    }
    size_t end = s.find_last_not_of(L" \t\r\n");
    return std::wstring(s.substr(begin, end - begin + 1));
}

std::optional<winrt::Windows::UI::Color> ParseColor(std::wstring_view text) {
    std::wstring s = Trim(text);
    if (!s.empty() && s[0] == L'#') {
        s.erase(0, 1);
    }
    if ((s.size() != 6 && s.size() != 8) ||
        s.find_first_not_of(L"0123456789abcdefABCDEF") != std::wstring::npos) {
        return std::nullopt;
    }
    uint32_t value = wcstoul(s.c_str(), nullptr, 16);
    if (s.size() == 6) {
        value |= 0xFF000000;
    }
    return winrt::Windows::UI::Color{
        static_cast<uint8_t>(value >> 24), static_cast<uint8_t>(value >> 16),
        static_cast<uint8_t>(value >> 8), static_cast<uint8_t>(value)};
}

// The rules of a time zone come from Windows, including daylight saving time.
std::optional<DYNAMIC_TIME_ZONE_INFORMATION> FindTimeZone(
    const std::wstring& key) {
    DYNAMIC_TIME_ZONE_INFORMATION info{};
    for (DWORD i = 0; EnumDynamicTimeZoneInformation(i, &info) == ERROR_SUCCESS;
         i++) {
        if (_wcsicmp(info.TimeZoneKeyName, key.c_str()) == 0) {
            return info;
        }
    }
    return std::nullopt;
}

Settings LoadSettings() {
    using winrt::Windows::UI::Text::FontStretch;

    Settings s;

    auto str = [](PCWSTR name, auto... args) {
        return Trim(WindhawkUtils::StringSetting::make(name, args...).get());
    };

    for (int i = 0; i < kMaxClocks; i++) {
        std::wstring key = str(L"clocks[%d].timeZone", i);
        if (key.empty()) {
            break;
        }
        Clock clock;
        clock.name = str(L"clocks[%d].name", i);
        if (key != L"local") {
            clock.timeZone = FindTimeZone(key);
            if (!clock.timeZone) {
                Wh_Log(L"Unknown time zone: %s", key.c_str());
                clock.unknownTimeZone = true;
            }
        }
        s.clocks.push_back(std::move(clock));
    }

    s.timeFormat = str(L"timeFormat");
    if (s.timeFormat.empty()) {
        s.timeFormat = L"HH:mm";
    }

    s.atRight = str(L"position") == L"right";

    std::wstring layout = str(L"layout");
    s.layout = layout == L"twoRows"   ? ClockLayout::TwoRows
               : layout == L"stacked" ? ClockLayout::Stacked
                                      : ClockLayout::OneRow;

    std::wstring nameStyle = str(L"nameStyle");
    s.nameStyle = nameStyle == L"outlined" ? NameStyle::Outlined
                  : nameStyle == L"plain"  ? NameStyle::Plain
                                           : NameStyle::Filled;

    std::wstring weekday = str(L"weekday");
    s.weekday = weekday == L"always"  ? WeekdayMode::Always
                : weekday == L"never" ? WeekdayMode::Never
                                      : WeekdayMode::Different;

    s.fontFamily = str(L"fontFamily");
    if (s.fontFamily.empty()) {
        s.fontFamily = L"Bahnschrift";
    }
    s.fontSize = std::clamp(Wh_GetIntSetting(L"fontSize"), 6, 40);

    static constexpr std::pair<PCWSTR, uint16_t> kWeights[] = {
        {L"thin", 100},      {L"extralight", 200}, {L"light", 300},
        {L"semilight", 350}, {L"normal", 400},     {L"medium", 500},
        {L"semibold", 600},  {L"bold", 700},       {L"extrabold", 800},
        {L"black", 900},
    };
    std::wstring weight = str(L"fontWeight");
    for (auto [name, value] : kWeights) {
        if (weight == name) {
            s.fontWeight = value;
        }
    }

    static constexpr std::pair<PCWSTR, FontStretch> kWidths[] = {
        {L"condensed", FontStretch::Condensed},
        {L"semicondensed", FontStretch::SemiCondensed},
        {L"normal", FontStretch::Normal},
        {L"semiexpanded", FontStretch::SemiExpanded},
        {L"expanded", FontStretch::Expanded},
    };
    std::wstring width = str(L"fontWidth");
    for (auto [name, value] : kWidths) {
        if (width == name) {
            s.fontWidth = value;
        }
    }

    s.italic = Wh_GetIntSetting(L"italic");
    s.uppercase = Wh_GetIntSetting(L"uppercase");
    s.textColor = ParseColor(str(L"textColor"));
    s.pillColor = ParseColor(str(L"pillColor"));

    return s;
}

////////////////////////////////////////////////////////////////////////////////
// Time

// A name in the user's regional format, such as a weekday.
std::wstring GetLocaleText(LCTYPE type) {
    WCHAR buffer[80] = L"";
    GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, type, buffer, ARRAYSIZE(buffer));
    if (g_settings.uppercase) {
        WCHAR upper[80] = L"";
        if (LCMapStringEx(LOCALE_NAME_USER_DEFAULT,
                          LCMAP_UPPERCASE | LCMAP_LINGUISTIC_CASING, buffer, -1,
                          upper, ARRAYSIZE(upper), nullptr, nullptr, 0)) {
            return upper;
        }
    }
    return buffer;
}

std::wstring GetWeekday(const SYSTEMTIME& time, bool full) {
    // Windows counts the names from Monday, and the days from Sunday.
    LCTYPE first = full ? LOCALE_SDAYNAME1 : LOCALE_SABBREVDAYNAME1;
    return GetLocaleText(first + (time.wDayOfWeek + 6) % 7);
}

// Some languages use another form of the month next to the day of the month,
// such as "17 декабря" but "декабрь 2026" in Russian.
std::wstring GetMonth(const SYSTEMTIME& time, bool full, bool withDay) {
    LCTYPE first = full ? LOCALE_SMONTHNAME1 : LOCALE_SABBREVMONTHNAME1;
    return GetLocaleText((first + (time.wMonth + 11) % 12) |
                         (withDay ? LOCALE_RETURN_GENITIVE_NAMES : 0));
}

std::wstring GetHalfOfDay(const SYSTEMTIME& time) {
    bool am = time.wHour < 12;
    std::wstring text = GetLocaleText(am ? LOCALE_SAM : LOCALE_SPM);
    return !text.empty() ? text : am ? L"AM" : L"PM";
}

struct FormattedTime {
    std::wstring text;
    bool hasSeconds = false;
};

// Whether the pattern contains the day of the month, "d" or "dd".
bool HasDayOfMonth(std::wstring_view pattern) {
    bool quoted = false;
    for (size_t i = 0; i < pattern.size();) {
        wchar_t c = pattern[i];
        size_t count =
            std::min(pattern.find_first_not_of(c, i), pattern.size()) - i;
        if (c == L'\'') {
            quoted ^= count % 2;
        } else if (c == L'd' && !quoted && count <= 2) {
            return true;
        }
        i += count;
    }
    return false;
}

FormattedTime FormatTime(std::wstring_view pattern, const SYSTEMTIME& time) {
    FormattedTime result;
    bool hasDay = HasDayOfMonth(pattern);

    auto number = [](int value, size_t digits) {
        std::wstring s = std::to_wstring(value);
        return digits > 1 && s.size() < 2 ? L"0" + s : s;
    };

    for (size_t i = 0; i < pattern.size();) {
        wchar_t c = pattern[i];

        if (c == L'\'') {
            size_t end = std::min(pattern.find(L'\'', i + 1), pattern.size());
            result.text += pattern.substr(i + 1, end - i - 1);
            i = end + 1;
            continue;
        }

        size_t count =
            std::min(pattern.find_first_not_of(c, i), pattern.size()) - i;
        i += count;

        switch (c) {
            case L'H':
                result.text += number(time.wHour, count);
                break;
            case L'h':
                result.text +=
                    number(time.wHour % 12 ? time.wHour % 12 : 12, count);
                break;
            case L'm':
                result.text += number(time.wMinute, count);
                break;
            case L's':
                result.text += number(time.wSecond, count);
                result.hasSeconds = true;
                break;
            case L't':
                result.text += count > 1 ? GetHalfOfDay(time)
                                         : GetHalfOfDay(time).substr(0, 1);
                break;
            case L'd':
                result.text += count > 2 ? GetWeekday(time, count > 3)
                                         : number(time.wDay, count);
                break;
            case L'M':
                result.text += count > 2 ? GetMonth(time, count > 3, hasDay)
                                         : number(time.wMonth, count);
                break;
            case L'y':
                result.text +=
                    number(count > 2 ? time.wYear : time.wYear % 100, 2);
                break;
            default:
                result.text.append(count, c);
        }
    }

    return result;
}

struct ClockText {
    std::wstring name;
    std::wstring weekday;
    std::wstring time;
};

struct DisplayState {
    std::vector<ClockText> clocks;
    bool hasSeconds = false;
};

DisplayState GetDisplayState() {
    SYSTEMTIME utc;
    GetSystemTime(&utc);
    SYSTEMTIME here = utc;
    SystemTimeToTzSpecificLocalTimeEx(nullptr, &utc, &here);

    DisplayState state;
    for (const auto& clock : g_settings.clocks) {
        SYSTEMTIME time = here;
        if (clock.unknownTimeZone ||
            (clock.timeZone && !SystemTimeToTzSpecificLocalTimeEx(
                                   &*clock.timeZone, &utc, &time))) {
            // Better no time than a wrong one.
            state.clocks.push_back({clock.name, L"", L"--:--"});
            continue;
        }

        FormattedTime formatted = FormatTime(g_settings.timeFormat, time);
        state.hasSeconds |= formatted.hasSeconds;

        bool showWeekday = g_settings.weekday == WeekdayMode::Always ||
                           (g_settings.weekday == WeekdayMode::Different &&
                            time.wDay != here.wDay);
        state.clocks.push_back({clock.name,
                                showWeekday ? GetWeekday(time, false) : L"",
                                std::move(formatted.text)});
    }
    return state;
}

////////////////////////////////////////////////////////////////////////////////
// Taskbar XAML access

void* CTaskBand_ITaskListWndSite_vftable;
void* CSecondaryTaskBand_ITaskListWndSite_vftable;

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;

using CSecondaryTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis,
                                                           void** result);
CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original;

// Only read as code bytes, never called.
void* TaskbarHost_FrameHeight_Original;

using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;

bool IsReadableMemory(const void* address, size_t size) {
    MEMORY_BASIC_INFORMATION info{};
    if (!address || !VirtualQuery(address, &info, sizeof(info)) ||
        info.State != MEM_COMMIT ||
        (info.Protect & (PAGE_GUARD | PAGE_NOACCESS))) {
        return false;
    }
    auto start = reinterpret_cast<uintptr_t>(address);
    auto regionEnd =
        reinterpret_cast<uintptr_t>(info.BaseAddress) + info.RegionSize;
    return size <= regionEnd - start;
}

HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD processId = 0;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &processId) &&
                processId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));
    return hTaskbarWnd;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd, bool secondary) {
    HWND hTaskSwWnd =
        secondary
            ? FindWindowEx(hTaskbarWnd, nullptr, L"WorkerW", nullptr)
            : reinterpret_cast<HWND>(GetProp(hTaskbarWnd, L"TaskbandHWND"));
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtr(hTaskSwWnd, 0));
    void* expectedVftable = secondary
                                ? CSecondaryTaskBand_ITaskListWndSite_vftable
                                : CTaskBand_ITaskListWndSite_vftable;
    auto getTaskbarHost = secondary ? CSecondaryTaskBand_GetTaskbarHost_Original
                                    : CTaskBand_GetTaskbarHost_Original;
    if (!taskBand || !expectedVftable || !getTaskbarHost ||
        !TaskbarHost_FrameHeight_Original ||
        !std__Ref_count_base__Decref_Original) {
        return nullptr;
    }

    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0;; i++) {
        if (i == 20 ||
            !IsReadableMemory(taskBandForTaskListWndSite, sizeof(void*))) {
            return nullptr;
        }
        if (*static_cast<void**>(taskBandForTaskListWndSite) ==
            expectedVftable) {
            break;
        }
        taskBandForTaskListWndSite =
            static_cast<void**>(taskBandForTaskListWndSite) + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    getTaskbarHost(taskBandForTaskListWndSite, taskbarHostSharedPtr);
    if (!taskbarHostSharedPtr[0] && !taskbarHostSharedPtr[1]) {
        return nullptr;
    }

    XamlRoot result = nullptr;

    // The offset of the taskbar element in TaskbarHost, decoded from the start
    // of TaskbarHost::FrameHeight.
    std::optional<size_t> taskbarElementIUnknownOffset;
#if defined(_M_X64)
    {
        // 48:83EC 28 | sub rsp,28
        // 48:83C1 48 | add rcx,48
        const BYTE* b =
            static_cast<const BYTE*>(TaskbarHost_FrameHeight_Original);
        if (IsReadableMemory(b, 8) && b[0] == 0x48 && b[1] == 0x83 &&
            b[2] == 0xEC && b[4] == 0x48 && b[5] == 0x83 && b[6] == 0xC1 &&
            b[7] <= 0x7F) {
            taskbarElementIUnknownOffset = b[7];
        }
    }
#elif defined(_M_ARM64)
    {
        // 7f2303d5 pacibsp
        // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
        // fd030091 mov     fp, sp
        // 080c41f8 ldr     x8, [x0, #0x10]!
        const DWORD* p =
            static_cast<const DWORD*>(TaskbarHost_FrameHeight_Original);
        if (IsReadableMemory(p, sizeof(DWORD) * 4) && p[0] == 0xD503237F &&
            (p[1] & 0xFFC07FFF) == 0xA9807BFD && p[2] == 0x910003FD &&
            (p[3] & 0xFFF00FE0) == 0xF8400C00) {
            taskbarElementIUnknownOffset = (p[3] >> 12) & 0xFF;
        }
    }
#else
#error "Unsupported architecture"
#endif

    if (!taskbarElementIUnknownOffset) {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
    }

    if (taskbarHostSharedPtr[0] && taskbarElementIUnknownOffset) {
        void* slot = static_cast<BYTE*>(taskbarHostSharedPtr[0]) +
                     *taskbarElementIUnknownOffset;
        if (IsReadableMemory(slot, sizeof(IUnknown*))) {
            IUnknown* taskbarElementIUnknown = *static_cast<IUnknown**>(slot);
            if (taskbarElementIUnknown) {
                FrameworkElement taskbarElement = nullptr;
                taskbarElementIUnknown->QueryInterface(
                    winrt::guid_of<FrameworkElement>(),
                    winrt::put_abi(taskbarElement));
                if (taskbarElement) {
                    result = taskbarElement.XamlRoot();
                }
            }
        }
    }

    if (taskbarHostSharedPtr[1]) {
        std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
    }

    return result;
}

////////////////////////////////////////////////////////////////////////////////
// Clock face

constexpr WCHAR kRootName[] = L"TinyWorldClocksRoot";

// One per taskbar.
struct ClockInstance {
    HWND taskbarWnd = nullptr;
    // The container of the tray icons and the clock. It's a StackPanel in newer
    // versions of Windows 11, and a Grid in older ones.
    Controls::Panel tray{nullptr};
    // The taskbar clock, next to which the world clocks are placed.
    FrameworkElement anchor{nullptr};
    // The original margin of the anchor, and its local value. Only used with a
    // Grid, where the margin makes room for the world clocks.
    Thickness anchorMargin{};
    winrt::Windows::Foundation::IInspectable anchorLocalMargin{nullptr};
    // The text of the taskbar clock, used to follow the taskbar's text color.
    Controls::TextBlock colorSource{nullptr};
    int64_t colorChangedToken = 0;

    Controls::StackPanel root{nullptr};
    std::vector<Controls::TextBlock> timeTexts;

    std::wstring renderedKey;
    std::vector<std::wstring> renderedTimes;
};

// The following are only accessed from the taskbar UI thread. They hold XAML
// objects, which must not be released on another thread when the process exits,
// so they're never destroyed automatically. They're released in StopClockUi on
// unload.
[[clang::no_destroy]] std::optional<std::vector<ClockInstance>> g_instances{
    std::in_place};
[[clang::no_destroy]] DispatcherTimer g_timer{nullptr};
winrt::event_token g_timerTickToken;
int g_startupScansLeft;

FrameworkElement FindChildByName(DependencyObject const& parent,
                                 std::wstring_view name,
                                 int maxDepth) {
    if (maxDepth <= 0) {
        return nullptr;
    }
    int count = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i);
        if (auto element = child.try_as<FrameworkElement>()) {
            if (element.Name() == name) {
                return element;
            }
        }
        if (auto found = FindChildByName(child, name, maxDepth - 1)) {
            return found;
        }
    }
    return nullptr;
}

// Ticks soon instead of drawing right away, since this can be called in the
// middle of a theme change.
void OnTaskbarColorChanged(DependencyObject const&, DependencyProperty const&) {
    if (g_unloading || !g_timer) {
        return;
    }
    try {
        g_timer.Stop();
        g_timer.Interval(std::chrono::milliseconds(10));
        g_timer.Start();
    } catch (...) {
    }
}

void SetColorSource(ClockInstance& instance,
                    Controls::TextBlock const& colorSource) {
    auto property = Controls::TextBlock::ForegroundProperty();
    if (instance.colorSource) {
        instance.colorSource.UnregisterPropertyChangedCallback(
            property, instance.colorChangedToken);
    }
    instance.colorSource = colorSource;
    if (colorSource) {
        instance.colorChangedToken =
            colorSource.RegisterPropertyChangedCallback(property,
                                                        OnTaskbarColorChanged);
    }
}

struct Palette {
    winrt::Windows::UI::Color text;
    winrt::Windows::UI::Color pill;
    winrt::Windows::UI::Color pillText;
};

Palette GetPalette(ClockInstance& instance) {
    winrt::Windows::UI::Color text{0xFF, 0xFF, 0xFF, 0xFF};
    if (g_settings.textColor) {
        text = *g_settings.textColor;
    } else {
        if (!instance.colorSource || !instance.colorSource.IsLoaded()) {
            SetColorSource(instance, FindChildByName(instance.anchor,
                                                     L"TimeInnerTextBlock", 24)
                                         .try_as<Controls::TextBlock>());
        }
        // The text of the taskbar clock keeps following the taskbar theme, even
        // if another mod hides it.
        Media::SolidColorBrush brush = nullptr;
        if (instance.colorSource) {
            brush = instance.colorSource.Foreground()
                        .try_as<Media::SolidColorBrush>();
        }
        if (brush) {
            text = brush.Color();
            text.A = 0xFF;
        } else if (instance.tray.ActualTheme() == ElementTheme::Light) {
            text = {0xFF, 0x00, 0x00, 0x00};
        }
    }

    winrt::Windows::UI::Color pill =
        g_settings.pillColor ? *g_settings.pillColor : text;

    double luminance =
        (0.299 * pill.R + 0.587 * pill.G + 0.114 * pill.B) / 255.0;
    winrt::Windows::UI::Color pillText =
        luminance > 0.55 ? winrt::Windows::UI::Color{0xFF, 0x00, 0x00, 0x00}
                         : winrt::Windows::UI::Color{0xFF, 0xFF, 0xFF, 0xFF};

    return {text, pill, pillText};
}

// All sizes derive from the font size, with the proportions of Micrographics
// Taskbar Clock.
struct Metrics {
    double fontSize;
    double pillHeight;
    double pillPadding;
    double stroke;
};

constexpr double kRowGap = 2;

Metrics GetMetrics(double fontSize) {
    return {
        .fontSize = fontSize,
        .pillHeight = std::round(fontSize * 1.4),
        .pillPadding = std::round(fontSize * 0.55),
        .stroke = std::max(1.0, fontSize / 11),
    };
}

Metrics GetFittingMetrics(double taskbarHeight, int rows) {
    // The same room above and below as Micrographics Taskbar Clock leaves for
    // one row, and less for two.
    double available = taskbarHeight - (rows == 1 ? 10 : 4);
    double fontSize = g_settings.fontSize;
    while (fontSize > 6 &&
           GetMetrics(fontSize).pillHeight * rows + kRowGap * (rows - 1) >
               available) {
        fontSize -= 0.5;
    }
    return GetMetrics(fontSize);
}

struct BuildContext {
    Metrics metrics;
    Media::FontFamily fontFamily{nullptr};
    Media::SolidColorBrush textBrush{nullptr};
    Media::SolidColorBrush pillBrush{nullptr};
    Media::SolidColorBrush pillTextBrush{nullptr};
};

Controls::TextBlock MakeText(const BuildContext& context,
                             std::wstring_view text,
                             Media::SolidColorBrush const& brush) {
    using winrt::Windows::UI::Text::FontStyle;

    Controls::TextBlock block;
    block.Text(text);
    block.FontFamily(context.fontFamily);
    block.FontSize(context.metrics.fontSize);
    block.FontWeight({g_settings.fontWeight});
    block.FontStretch(g_settings.fontWidth);
    block.FontStyle(g_settings.italic ? FontStyle::Italic : FontStyle::Normal);
    block.Foreground(brush);
    // Trim the line box to the cap height, to center the text optically.
    block.TextLineBounds(TextLineBounds::Tight);
    block.IsTextScaleFactorEnabled(false);
    block.VerticalAlignment(VerticalAlignment::Center);
    block.HorizontalAlignment(HorizontalAlignment::Center);
    return block;
}

Controls::Border MakePill(const BuildContext& context,
                          std::wstring_view text,
                          bool filled) {
    const Metrics& m = context.metrics;
    double radius = m.pillHeight / 2;
    double stroke = filled ? 0 : m.stroke;
    double padding = m.pillPadding - stroke;

    Controls::Border pill;
    pill.Height(m.pillHeight);
    pill.CornerRadius({radius, radius, radius, radius});
    if (filled) {
        pill.Background(context.pillBrush);
    } else {
        pill.BorderBrush(context.textBrush);
        pill.BorderThickness({stroke, stroke, stroke, stroke});
    }
    pill.Padding({padding, 0, padding, 0});
    pill.VerticalAlignment(VerticalAlignment::Center);
    pill.Child(MakeText(context, text,
                        filled ? context.pillTextBrush : context.textBrush));
    return pill;
}

Controls::StackPanel MakeStack(Controls::Orientation orientation,
                               double spacing) {
    Controls::StackPanel stack;
    stack.Orientation(orientation);
    stack.Spacing(spacing);
    stack.HorizontalAlignment(HorizontalAlignment::Center);
    stack.VerticalAlignment(VerticalAlignment::Center);
    return stack;
}

// One clock, for example (NYC)(WED) 18:26
Controls::StackPanel MakeClock(ClockInstance& instance,
                               const BuildContext& context,
                               const ClockText& clock) {
    using Controls::Orientation;

    const Metrics& m = context.metrics;
    bool stacked = g_settings.layout == ClockLayout::Stacked;

    // The pills touch at their tips. Plain text needs a gap.
    bool plain = g_settings.nameStyle == NameStyle::Plain;
    auto labels =
        MakeStack(Orientation::Horizontal, plain ? m.fontSize * 0.38 : 0);
    if (!clock.name.empty()) {
        if (plain) {
            labels.Children().Append(
                MakeText(context, clock.name, context.textBrush));
        } else {
            labels.Children().Append(
                MakePill(context, clock.name,
                         g_settings.nameStyle == NameStyle::Filled));
        }
    }
    if (!clock.weekday.empty()) {
        labels.Children().Append(MakePill(context, clock.weekday, false));
    }

    auto time = MakeText(context, clock.time, context.textBrush);
    instance.timeTexts.push_back(time);

    auto face = stacked ? MakeStack(Orientation::Vertical, kRowGap)
                        : MakeStack(Orientation::Horizontal, m.fontSize * 0.45);
    if (labels.Children().Size()) {
        if (stacked) {
            labels.Height(m.pillHeight);
        }
        face.Children().Append(labels);
    }
    if (stacked && labels.Children().Size()) {
        // Give the time the height of a pill too, so that all clocks line up.
        Controls::Border box;
        box.Height(m.pillHeight);
        box.Child(time);
        face.Children().Append(box);
    } else {
        face.Children().Append(time);
    }
    return face;
}

void BuildClockFace(ClockInstance& instance,
                    const DisplayState& state,
                    const Palette& palette,
                    double taskbarHeight) {
    using Controls::Orientation;

    // A single clock needs only one of the two rows of clocks.
    size_t count = state.clocks.size();
    bool twoRows = g_settings.layout == ClockLayout::TwoRows && count > 1;
    bool stacked = g_settings.layout == ClockLayout::Stacked;

    BuildContext context;
    context.metrics =
        GetFittingMetrics(taskbarHeight, twoRows || stacked ? 2 : 1);
    context.fontFamily = Media::FontFamily(g_settings.fontFamily);
    context.textBrush = Media::SolidColorBrush(palette.text);
    context.pillBrush = Media::SolidColorBrush(palette.pill);
    context.pillTextBrush = Media::SolidColorBrush(palette.pillText);
    const Metrics& m = context.metrics;

    auto root = instance.root;
    root.Children().Clear();
    instance.timeTexts.clear();

    // With two rows, the clocks are in columns of two: 1 and 2, then 3 and 4.
    root.Spacing(m.fontSize * (stacked ? 0.9 : 1.1));
    for (size_t i = 0; i < count;) {
        if (!twoRows) {
            root.Children().Append(
                MakeClock(instance, context, state.clocks[i++]));
            continue;
        }
        auto column = MakeStack(Orientation::Vertical, kRowGap);
        for (size_t row = 0; row < 2 && i < count; row++) {
            auto clock = MakeClock(instance, context, state.clocks[i++]);
            clock.Height(m.pillHeight);
            clock.HorizontalAlignment(HorizontalAlignment::Left);
            column.Children().Append(clock);
        }
        root.Children().Append(column);
    }
}

// In a Grid, the world clocks share the cell of the taskbar clock, and its
// margin makes room for them. A StackPanel does this by itself.
void MakeRoom(ClockInstance& instance) {
    if (!instance.tray.try_as<Controls::Grid>()) {
        return;
    }

    double width = 0;
    if (instance.root.Visibility() == Visibility::Visible) {
        constexpr float kInfinity = std::numeric_limits<float>::infinity();
        instance.root.Measure({kInfinity, kInfinity});
        width = std::ceil(instance.root.DesiredSize().Width);
    }

    Thickness margin = instance.anchorMargin;
    (g_settings.atRight ? margin.Right : margin.Left) += width;
    instance.anchor.Margin(margin);
}

void UpdateInstance(ClockInstance& instance, const DisplayState& state) {
    auto xamlRoot = instance.tray.XamlRoot();
    if (!xamlRoot) {
        return;
    }

    auto size = xamlRoot.Size();
    bool vertical = size.Height > size.Width;
    Palette palette = GetPalette(instance);

    // Everything except the times, which change often and only need new text.
    std::wstring key = std::to_wstring(g_settingsGeneration) + L'|' +
                       std::to_wstring(std::lround(size.Height)) + L'|' +
                       std::to_wstring(vertical);
    for (auto c : {palette.text, palette.pill}) {
        key += L'|' + std::to_wstring(c.A << 24 | c.R << 16 | c.G << 8 | c.B);
    }
    std::vector<std::wstring> times;
    for (const auto& clock : state.clocks) {
        key += L'|' + clock.name + L'|' + clock.weekday;
        times.push_back(clock.time);
    }

    if (key != instance.renderedKey) {
        bool visible = !vertical && !state.clocks.empty();
        instance.root.Visibility(visible ? Visibility::Visible
                                         : Visibility::Collapsed);
        BuildClockFace(instance, state, palette, size.Height);
        instance.renderedKey = std::move(key);
    } else if (times != instance.renderedTimes) {
        for (size_t i = 0; i < times.size(); i++) {
            instance.timeTexts[i].Text(times[i]);
        }
    } else {
        return;
    }
    instance.renderedTimes = std::move(times);
    MakeRoom(instance);
}

void RemoveChild(Controls::Panel const& panel, UIElement const& child) {
    uint32_t index;
    if (panel.Children().IndexOf(child, index)) {
        panel.Children().RemoveAt(index);
    }
}

// Puts the (still empty) world clocks next to the taskbar clock.
void PlaceRoot(ClockInstance& instance) {
    bool atRight = g_settings.atRight;
    auto root = instance.root;
    auto children = instance.tray.Children();

    RemoveChild(instance.tray, root);
    root.Margin({8, 0, 8, 0});

    if (instance.tray.try_as<Controls::Grid>()) {
        Controls::Grid::SetColumn(root,
                                  Controls::Grid::GetColumn(instance.anchor));
        Controls::Grid::SetRow(root, Controls::Grid::GetRow(instance.anchor));
        root.HorizontalAlignment(atRight ? HorizontalAlignment::Right
                                         : HorizontalAlignment::Left);
        children.Append(root);
    } else {
        uint32_t index = children.Size();
        if (children.IndexOf(instance.anchor, index) && atRight) {
            index++;
        }
        children.InsertAt(index, root);
    }
}

void RestoreInstance(ClockInstance& instance) {
    try {
        SetColorSource(instance, nullptr);
        RemoveChild(instance.tray, instance.root);
        if (instance.tray.try_as<Controls::Grid>()) {
            auto property = FrameworkElement::MarginProperty();
            if (instance.anchorLocalMargin ==
                DependencyProperty::UnsetValue()) {
                instance.anchor.ClearValue(property);
            } else {
                instance.anchor.SetValue(property, instance.anchorLocalMargin);
            }
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"Failed to remove the clocks: %08X", e.code().value);
    }
}

// Adds the world clocks to the taskbar with this content. Returns false if its
// tray isn't there (yet).
bool AttachToTaskbar(HWND taskbarWnd, UIElement const& content) {
    auto frame = FindChildByName(content, L"SystemTrayFrameGrid", 32);
    auto tray = frame.try_as<Controls::Panel>();
    if (!tray) {
        return false;
    }

    ClockInstance instance;
    instance.taskbarWnd = taskbarWnd;
    instance.tray = tray;
    for (auto child : tray.Children()) {
        auto element = child.try_as<FrameworkElement>();
        if (element && element.Name() == L"NotificationCenterButton") {
            instance.anchor = element;
        }
    }
    if (!instance.anchor) {
        return false;
    }

    instance.anchorMargin = instance.anchor.Margin();
    instance.anchorLocalMargin =
        instance.anchor.ReadLocalValue(FrameworkElement::MarginProperty());

    Controls::StackPanel root;
    root.Name(kRootName);
    root.Orientation(Controls::Orientation::Horizontal);
    root.VerticalAlignment(VerticalAlignment::Center);
    // Clicks go to the taskbar.
    root.IsHitTestVisible(false);
    instance.root = root;
    PlaceRoot(instance);

    g_instances->push_back(std::move(instance));
    Wh_Log(L"Added the world clocks to a taskbar");
    return true;
}

// Adds the clocks to new taskbars, and drops those of taskbars that are gone,
// e.g. after a monitor was disconnected. Returns false if a taskbar has no
// clocks.
bool ScanTaskbars() {
    auto& instances = *g_instances;
    for (size_t i = instances.size(); i-- > 0;) {
        if (!instances[i].tray.IsLoaded()) {
            RestoreInstance(instances[i]);
            instances.erase(instances.begin() + i);
        }
    }

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        return false;
    }

    std::vector<HWND> taskbars{hTaskbarWnd};
    EnumThreadWindows(
        GetWindowThreadProcessId(hTaskbarWnd, nullptr),
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            WCHAR className[32];
            if (GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0) {
                reinterpret_cast<std::vector<HWND>*>(lParam)->push_back(hWnd);
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&taskbars));

    bool complete = true;
    for (HWND hWnd : taskbars) {
        if (std::any_of(instances.begin(), instances.end(),
                        [hWnd](const ClockInstance& instance) {
                            return instance.taskbarWnd == hWnd;
                        })) {
            continue;
        }
        XamlRoot xamlRoot = GetTaskbarXamlRoot(hWnd, hWnd != hTaskbarWnd);
        auto content = xamlRoot ? xamlRoot.Content() : nullptr;
        if (!content || !AttachToTaskbar(hWnd, content)) {
            complete = false;
        }
    }
    return complete;
}

// Must be called on the taskbar UI thread.
void ApplyPendingSettings() {
    {
        std::lock_guard<std::mutex> lock(g_pendingSettingsMutex);
        if (!g_pendingSettings) {
            return;
        }
        g_settings = std::move(*g_pendingSettings);
        g_pendingSettings.reset();
    }
    g_settingsGeneration++;

    for (auto& instance : *g_instances) {
        PlaceRoot(instance);
        // The room may have been on the other side.
        if (instance.tray.try_as<Controls::Grid>()) {
            instance.anchor.Margin(instance.anchorMargin);
        }
    }
}

void OnTimerTick() {
    if (g_unloading || !g_instances) {
        return;
    }

    bool complete = false;
    bool hasSeconds = false;
    try {
        ApplyPendingSettings();
        complete = ScanTaskbars();
        DisplayState state = GetDisplayState();
        hasSeconds = state.hasSeconds;
        for (auto& instance : *g_instances) {
            UpdateInstance(instance, state);
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"Update failed: %08X", e.code().value);
    } catch (...) {
        Wh_Log(L"Update failed");
    }

    // Tick again right after the time changes. Also look every few seconds, to
    // notice a new taskbar or time zone, or that the PC was asleep. Most
    // of these ticks find nothing to draw.
    SYSTEMTIME now;
    GetSystemTime(&now);
    int wait = 1000 - now.wMilliseconds;
    if (!hasSeconds && (complete || g_startupScansLeft <= 0)) {
        wait += 1000 * std::min(4, 59 - std::min<int>(now.wSecond, 59));
    } else if (!complete && g_startupScansLeft > 0) {
        g_startupScansLeft--;
    }

    try {
        g_timer.Stop();
        g_timer.Interval(std::chrono::milliseconds(wait + 10));
        g_timer.Start();
    } catch (...) {
    }
}

void StartClockUi() {
    if (g_unloading || g_timer) {
        return;
    }

    g_startupScansLeft = 30;

    try {
        DispatcherTimer timer;
        g_timerTickToken = timer.Tick([](auto&&, auto&&) { OnTimerTick(); });
        g_timer = timer;
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"Failed to start the timer: %08X", e.code().value);
        return;
    }

    OnTimerTick();
}

void StopClockUi() {
    if (g_timer) {
        try {
            g_timer.Stop();
            g_timer.Tick(g_timerTickToken);
        } catch (...) {
        }
        g_timer = nullptr;
    }

    if (g_instances) {
        for (auto& instance : *g_instances) {
            RestoreInstance(instance);
        }
        // Release the XAML objects here, on the taskbar thread.
        g_instances.reset();
    }
}

////////////////////////////////////////////////////////////////////////////////
// Hooks and entry points

using RunFromWindowThreadProc_t = void (*)(void* parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        void* procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp =
                    reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    auto* param =
                        reinterpret_cast<RUN_FROM_WINDOW_THREAD_PARAM*>(
                            cwp->lParam);
                    param->proc(param->procParam);
                }
            }

            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0,
                reinterpret_cast<LPARAM>(&param));

    UnhookWindowsHookEx(hook);

    return true;
}

using TrayUI_StartTaskbar_t = void(WINAPI*)(void* pThis);
TrayUI_StartTaskbar_t TrayUI_StartTaskbar_Original;
void WINAPI TrayUI_StartTaskbar_Hook(void* pThis) {
    Wh_Log(L">");

    TrayUI_StartTaskbar_Original(pThis);

    if (g_unloading) {
        return;
    }

    // Explorer has just created the taskbar, e.g. after signing in.
    if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) {
        RunFromWindowThread(
            hTaskbarWnd, [](void*) { StartClockUi(); }, nullptr);
    }
}

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
        {
            {LR"(public: virtual void __cdecl TrayUI::StartTaskbar(void))"},
            &TrayUI_StartTaskbar_Original,
            TrayUI_StartTaskbar_Hook,
        },
        // Only needed for the taskbars of other monitors.
        {
            {LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CSecondaryTaskBand_ITaskListWndSite_vftable,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
            &CSecondaryTaskBand_GetTaskbarHost_Original,
            nullptr,
            true,
        },
    };

    return WindhawkUtils::HookSymbols(module, taskbarDllHooks,
                                      ARRAYSIZE(taskbarDllHooks));
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    g_settings = LoadSettings();

    return HookTaskbarDllSymbols();
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    // If the taskbar doesn't exist yet, this is done once it's created.
    if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) {
        RunFromWindowThread(
            hTaskbarWnd, [](void*) { StartClockUi(); }, nullptr);
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");

    g_unloading = true;

    if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) {
        RunFromWindowThread(hTaskbarWnd, [](void*) { StopClockUi(); }, nullptr);
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    Settings settings = LoadSettings();
    {
        std::lock_guard<std::mutex> lock(g_pendingSettingsMutex);
        g_pendingSettings = std::move(settings);
    }

    // Otherwise, the settings are applied once the clocks are started.
    if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) {
        RunFromWindowThread(
            hTaskbarWnd,
            [](void*) {
                if (g_timer) {
                    OnTimerTick();
                }
            },
            nullptr);
    }
}

// ==WindhawkMod==
// @id              taskbar-weather-open-meteo
// @name            Taskbar Weather (Open-Meteo)
// @description     Current weather on the taskbar; click it for details, hourly and 7-day forecasts. Powered by Open-Meteo, no API key needed.
// @version         1.1.1
// @author          SH4DOWSIX
// @github          https://github.com/SH4DOWSIX
// @include         explorer.exe
// @compilerOptions -ld2d1 -ldwrite -ldwmapi -lgdi32 -lshlwapi -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Weather (Open-Meteo)

![Taskbar widget](https://raw.githubusercontent.com/SH4DOWSIX/windhawk-taskbar-weather/6b42178b77b02845f8326cc238443c495ecca541/screenshots/taskbar.png)

Shows the current temperature and conditions on the taskbar. Click it to open
a flyout with:

* Current conditions, "feels like" and today's high / low
* Wind, gusts, humidity, UV index, pressure, cloud cover, precipitation,
  sunrise and sunset
* The next 24 hours, hour by hour (scroll with the mouse wheel, the arrow
  keys or the scrollbar)
* A 7-day forecast with temperature range bars
* Air quality (AQI) with PM2.5

Right-click the widget to refresh immediately.

![Weather flyout](https://raw.githubusercontent.com/SH4DOWSIX/windhawk-taskbar-weather/6b42178b77b02845f8326cc238443c495ecca541/screenshots/flyout.png)

## Hiding the built-in Windows weather

Windows 11 can show its own weather on the taskbar through the Widgets button.
To hide it so only this mod's widget is shown, right-click an empty part of the
taskbar, choose **Taskbar settings**, and turn off **Widgets** under
"Taskbar items". This is optional, and you can turn it back on at any time.

Each part of the flyout (details, air quality, next 24 hours, 7-day forecast)
can be turned off under "Flyout sections" in the settings.

## Air quality

The air quality index comes from Open-Meteo's air-quality API (model data, not
local monitoring stations). The European and US indexes give very different
numbers for the same air: the European one tops out at 100+ ("Extremely poor"),
the US one goes to 500. "Automatic" (the default) uses the European index for
locations in Europe and the US index elsewhere, matching what most local apps
and sites show. The flyout always says which index it's using.

## Location

Enter a city name in the settings (for example `London`). If the name is
ambiguous, add a region or country after a comma: `Portland, Oregon`,
`Paris, France`, `Sydney, AU`. Alternatively, enter a latitude and longitude,
which take priority over the city name.

## Placement

The widget sits on the left (default) or right edge of the primary taskbar,
or of every monitor's taskbar with "Show on all monitors". Use the offset
setting to move it clear of the Start button, the built-in Widgets button or
tray icons. Vertical taskbars are not supported.

Each monitor can have its own offset under "Per-monitor offsets". Monitors are
numbered left to right: 1 is the leftmost, 2 the next one, and so on.

## Units

Temperature, wind speed, precipitation and pressure units can each be chosen
independently.

## Privacy and network use

The mod needs internet access and only contacts Open-Meteo:

* `geocoding-api.open-meteo.com` receives the city name from the Location
  setting (the part before any comma) to look up its coordinates. This happens
  once when the mod starts and again when you change the location. It's
  skipped when latitude and longitude are set.
* `api.open-meteo.com` (forecast) and `air-quality-api.open-meteo.com` (air
  quality) receive the coordinates, rounded to two decimals (about 1 km), and
  your chosen units. The air quality request is skipped while the flyout's
  Air quality section is turned off.

Requests are made when the taskbar first appears, at each refresh interval,
after a failed request (retrying after 1, 2, 4... minutes, up to the refresh
interval), shortly after the PC wakes from sleep, when you change the
location, units or turn Air quality back on, when you choose "Refresh now" or
the flyout's refresh button, and when you open the flyout before any weather
has loaded. If the location can't be found, automatic requests stop: nothing
more is sent until you change the location, refresh by hand or open the
flyout. Open-Meteo also sees your IP address. Nothing else is sent. To stop all requests, clear the location, latitude and
longitude.

## Other weather mods

[Taskbar Weather](https://windhawk.net/mods/taskbar-weather) also shows the
current weather on the taskbar using Open-Meteo, and is a good lighter choice
if that's all you need. This mod is built around the forecast flyout (next
24 hours, 7 days, air quality and more details), looks up your location from
a city name, and can show on the right side or on every monitor's taskbar. If
you run both, give them different positions or offsets so they don't overlap.

Other mods show weather elsewhere: [TopBar for
Windows](https://windhawk.net/mods/windhawk-topbar) has a weather flyout in its
own bar at the top of the screen, [Micrographics Taskbar
Clock](https://windhawk.net/mods/micrographics-taskbar-clock) and [Taskbar
Clock Customization](https://windhawk.net/mods/taskbar-clock-customization) add
a line of weather text to the taskbar clock, and [Desktop Clock &
Weather](https://windhawk.net/mods/desktop-clock-weather) shows a forecast on
the desktop. Use one of those if you'd rather keep weather in the clock, a top
bar or on the desktop; use this one for a standalone taskbar widget with a
detailed forecast flyout.

## Credits

Weather data by [Open-Meteo.com](https://open-meteo.com/) (CC BY 4.0).

Weather icons: [Meteocons](https://github.com/basmilius/meteocons) by Bas
Milius (MIT License).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- location: London
  $name: Location
  $description: >-
    City to look up with Open-Meteo geocoding. Add a region or country after a
    comma to disambiguate, e.g. "Portland, Oregon". Ignored when latitude and
    longitude are both set.
- latitude: ""
  $name: Latitude (optional)
  $description: Decimal degrees, e.g. 51.5074
- longitude: ""
  $name: Longitude (optional)
  $description: Decimal degrees, e.g. -0.1278
- units:
  - temperature: celsius
    $name: Temperature
    $options:
    - celsius: Celsius (°C)
    - fahrenheit: Fahrenheit (°F)
  - windSpeed: kmh
    $name: Wind speed
    $options:
    - kmh: Kilometres per hour (km/h)
    - mph: Miles per hour (mph)
    - ms: Metres per second (m/s)
    - kn: Knots (kn)
  - precipitation: mm
    $name: Precipitation
    $options:
    - mm: Millimetres (mm)
    - inch: Inches (in)
  - pressure: hPa
    $name: Pressure
    $options:
    - hPa: Hectopascals (hPa)
    - inHg: Inches of mercury (inHg)
    - mmHg: Millimetres of mercury (mmHg)
    - kPa: Kilopascals (kPa)
  $name: Units
- airQualityScale: auto
  $name: Air quality index
  $description: >-
    The two scales give very different numbers for the same air: the European
    index tops out at 100+ ("Extremely poor"), the US index goes to 500.
    Automatic matches what most local apps and sites use.
  $options:
  - auto: Automatic (European in Europe, US elsewhere)
  - european: European (EEA)
  - us: US (EPA)
- sections:
  - details: true
    $name: Details (wind, humidity, UV, pressure, sunrise...)
  - airQuality: true
    $name: Air quality
  - hourly: true
    $name: Next 24 hours
  - daily: true
    $name: 7-day forecast
  $name: Flyout sections
  $description: >-
    Choose which parts of the flyout to show. The current conditions at the top
    always show.
- refreshInterval: 15
  $name: Refresh interval (minutes)
  $description: Minimum 5
- position: left
  $name: Taskbar position
  $options:
  - left: Left edge
  - right: Right side, just left of the tray
- allMonitors: false
  $name: Show on all monitors
  $description: Also show the widget on the taskbars of secondary monitors
- offset: 8
  $name: Horizontal offset (pixels at 100% scaling)
  $description: Gap from the left edge, or from the tray when on the right side
- monitorOffsets:
  - - monitor: 0
      $name: Monitor number
      $description: 1 is the leftmost monitor, 2 the next one to its right, and so on
    - offset: 8
      $name: Offset (pixels at 100% scaling)
  $name: Per-monitor offsets
  $description: >-
    Override the horizontal offset on specific monitors. Monitors are numbered
    left to right starting at 1; monitors not listed use the offset above.
- showCondition: true
  $name: Show condition text
  $description: Show a second line such as "Partly cloudy" under the temperature
- fontSize: 12
  $name: Taskbar font size
- backdrop: acrylic
  $name: Flyout background
  $options:
  - acrylic: Acrylic (Windows 11 22H2+)
  - mica: Mica (Windows 11 22H2+)
  - solid: Solid
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <d2d1.h>
#include <d2d1_3.h>
#include <d2d1helper.h>
#include <dwrite.h>
#include <shlwapi.h>

#include <algorithm>
#include <atomic>
#include <climits>
#include <cmath>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// Minimal JSON parser
// ---------------------------------------------------------------------------

namespace json {

struct Value {
    enum class Type { Null, Bool, Number, String, Array, Object };
    Type type = Type::Null;
    bool b = false;
    double n = 0;
    std::string s;
    std::vector<Value> items;       // array elements or object values
    std::vector<std::string> keys;  // object keys (parallel to items)

    static const Value& Null() {
        static const Value v;
        return v;
    }
    const Value& operator[](const char* key) const {
        if (type == Type::Object) {
            for (size_t i = 0; i < keys.size(); i++) {
                if (keys[i] == key) {
                    return items[i];
                }
            }
        }
        return Null();
    }
    const Value& at(size_t i) const {
        return (type == Type::Array && i < items.size()) ? items[i] : Null();
    }
    size_t size() const { return type == Type::Array ? items.size() : 0; }
    double num(double def = NAN) const {
        if (type == Type::Number) return n;
        if (type == Type::Bool) return b ? 1 : 0;
        return def;
    }
    bool truthy() const {
        return (type == Type::Bool && b) || (type == Type::Number && n != 0);
    }
};

class Parser {
   public:
    Parser(const char* begin, const char* end) : p(begin), end(end) {}
    bool Parse(Value& out) {
        Ws();
        if (!ParseValue(out, 0)) return false;
        Ws();
        return p == end;
    }

   private:
    const char* p;
    const char* end;

    static bool IsDigit(char c) { return c >= '0' && c <= '9'; }
    void Ws() {
        while (p < end && (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r'))
            p++;
    }
    bool Lit(const char* s) {
        size_t l = strlen(s);
        if ((size_t)(end - p) < l || memcmp(p, s, l) != 0) return false;
        p += l;
        return true;
    }
    bool ParseValue(Value& v, int depth) {
        if (depth > 64 || p >= end) return false;
        switch (*p) {
            case '{':
                return ParseObject(v, depth);
            case '[':
                return ParseArray(v, depth);
            case '"':
                v.type = Value::Type::String;
                return ParseString(v.s);
            case 't':
                v.type = Value::Type::Bool;
                v.b = true;
                return Lit("true");
            case 'f':
                v.type = Value::Type::Bool;
                v.b = false;
                return Lit("false");
            case 'n':
                v.type = Value::Type::Null;
                return Lit("null");
            default:
                return ParseNumber(v);
        }
    }
    bool ParseObject(Value& v, int depth) {
        v.type = Value::Type::Object;
        p++;
        Ws();
        if (p < end && *p == '}') {
            p++;
            return true;
        }
        while (true) {
            Ws();
            if (p >= end || *p != '"') return false;
            std::string key;
            if (!ParseString(key)) return false;
            Ws();
            if (p >= end || *p != ':') return false;
            p++;
            Ws();
            Value child;
            if (!ParseValue(child, depth + 1)) return false;
            v.keys.push_back(std::move(key));
            v.items.push_back(std::move(child));
            Ws();
            if (p >= end) return false;
            if (*p == ',') {
                p++;
                continue;
            }
            if (*p == '}') {
                p++;
                return true;
            }
            return false;
        }
    }
    bool ParseArray(Value& v, int depth) {
        v.type = Value::Type::Array;
        p++;
        Ws();
        if (p < end && *p == ']') {
            p++;
            return true;
        }
        while (true) {
            Ws();
            Value child;
            if (!ParseValue(child, depth + 1)) return false;
            v.items.push_back(std::move(child));
            Ws();
            if (p >= end) return false;
            if (*p == ',') {
                p++;
                continue;
            }
            if (*p == ']') {
                p++;
                return true;
            }
            return false;
        }
    }
    bool Hex4(unsigned& out) {
        if (end - p < 4) return false;
        out = 0;
        for (int i = 0; i < 4; i++) {
            char c = *p++;
            out <<= 4;
            if (c >= '0' && c <= '9')
                out |= c - '0';
            else if (c >= 'a' && c <= 'f')
                out |= c - 'a' + 10;
            else if (c >= 'A' && c <= 'F')
                out |= c - 'A' + 10;
            else
                return false;
        }
        return true;
    }
    static void AppendUtf8(std::string& out, unsigned cp) {
        if (cp < 0x80) {
            out += (char)cp;
        } else if (cp < 0x800) {
            out += (char)(0xC0 | (cp >> 6));
            out += (char)(0x80 | (cp & 0x3F));
        } else if (cp < 0x10000) {
            out += (char)(0xE0 | (cp >> 12));
            out += (char)(0x80 | ((cp >> 6) & 0x3F));
            out += (char)(0x80 | (cp & 0x3F));
        } else {
            out += (char)(0xF0 | (cp >> 18));
            out += (char)(0x80 | ((cp >> 12) & 0x3F));
            out += (char)(0x80 | ((cp >> 6) & 0x3F));
            out += (char)(0x80 | (cp & 0x3F));
        }
    }
    bool ParseString(std::string& out) {
        p++;  // opening quote
        while (p < end) {
            char c = *p++;
            if (c == '"') return true;
            if (c != '\\') {
                out += c;
                continue;
            }
            if (p >= end) return false;
            char e = *p++;
            switch (e) {
                case '"': out += '"'; break;
                case '\\': out += '\\'; break;
                case '/': out += '/'; break;
                case 'b': out += '\b'; break;
                case 'f': out += '\f'; break;
                case 'n': out += '\n'; break;
                case 'r': out += '\r'; break;
                case 't': out += '\t'; break;
                case 'u': {
                    unsigned cp;
                    if (!Hex4(cp)) return false;
                    if (cp >= 0xD800 && cp < 0xDC00 && end - p >= 6 &&
                        p[0] == '\\' && p[1] == 'u') {
                        p += 2;
                        unsigned lo;
                        if (!Hex4(lo)) return false;
                        if (lo >= 0xDC00 && lo < 0xE000)
                            cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                    }
                    AppendUtf8(out, cp);
                    break;
                }
                default:
                    return false;
            }
        }
        return false;
    }
    bool ParseNumber(Value& v) {
        bool neg = false;
        if (p < end && *p == '-') {
            neg = true;
            p++;
        }
        if (p >= end || !IsDigit(*p)) return false;
        double val = 0;
        while (p < end && IsDigit(*p)) val = val * 10 + (*p++ - '0');
        if (p < end && *p == '.') {
            p++;
            if (p >= end || !IsDigit(*p)) return false;
            double f = 0.1;
            while (p < end && IsDigit(*p)) {
                val += (*p++ - '0') * f;
                f *= 0.1;
            }
        }
        if (p < end && (*p == 'e' || *p == 'E')) {
            p++;
            bool eneg = false;
            if (p < end && (*p == '+' || *p == '-')) {
                eneg = *p == '-';
                p++;
            }
            if (p >= end || !IsDigit(*p)) return false;
            int ex = 0;
            while (p < end && IsDigit(*p)) {
                if (ex < 1000) ex = ex * 10 + (*p - '0');
                p++;
            }
            val *= std::pow(10.0, eneg ? -ex : ex);
        }
        v.type = Value::Type::Number;
        v.n = neg ? -val : val;
        return true;
    }
};

}  // namespace json

// ---------------------------------------------------------------------------
// Weather icons: Meteocons v3 (fill style) by Bas Milius
// https://github.com/basmilius/meteocons
//
// MIT License
//
// Copyright (c) 2020-present Bas Milius
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
// ---------------------------------------------------------------------------

struct EmbeddedIcon {
    const char* name;
    const char* svg;
};

static const EmbeddedIcon kIcons[] = {
    {"clear-day",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g><g><circle cx="64" cy="64" r="19.5" fill="url(#i0)" stroke="#f8af18"/><g><path fill="#f8af18" d="M61 19a3 3 0 1 1 6 0v14a3 3 0 0 1-6 0zM93.699 30.059A3 3 0 1 1 97.94 34.3l-9.9 9.9a3 3 0 1 1-4.242-4.243zM109 61a3 3 0 1 1 0 6H95a3 3 0 1 1 0-6zM97.941 93.699a3 3 0 1 1-4.243 4.242l-9.899-9.9a3 3 0 1 1 4.243-4.242zM61 95a3 3 0 1 1 6 0v14a3 3 0 1 1-6 0zM39.958 83.799a3 3 0 1 1 4.243 4.243l-9.9 9.9a3 3 0 1 1-4.242-4.243zM33 61a3 3 0 1 1 0 6H19a3 3 0 0 1 0-6zM44.201 39.958a3 3 0 1 1-4.243 4.243l-9.9-9.9a3 3 0 1 1 4.243-4.242z"/></g></g></g><defs><linearGradient id="i0" x1="64" x2="64" y1="44" y2="84" gradientUnits="userSpaceOnUse"><stop stop-color="#fbbf24"/><stop offset="1" stop-color="#f8af18"/></linearGradient></defs></svg>)svg"},
    {"clear-night",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g><g><path fill="url(#i0)" stroke="#72b9d5" stroke-linecap="round" stroke-linejoin="round" d="M60.302 32.582C55.282 53.7 73.6 74.348 95.325 72.515 91.52 85.77 79.2 95.5 64.536 95.5 46.837 95.5 32.5 81.344 32.5 63.898c0-16.03 12.107-29.27 27.802-31.316"/></g></g><defs><linearGradient id="i0" x1="64" x2="64" y1="32" y2="96" gradientUnits="userSpaceOnUse"><stop stop-color="#86c3db"/><stop offset="1" stop-color="#72b9d5"/></linearGradient></defs></svg>)svg"},
    {"mostly-clear-day",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i2)"><g><g><circle cx="50" cy="62" r="12.5" fill="url(#i0)" stroke="#f8af18"/><g><path fill="#f8af18" d="M48 32a2 2 0 1 1 4 0v9.333a2 2 0 1 1-4 0zM69.799 39.373a2 2 0 1 1 2.828 2.828l-6.6 6.6a2 2 0 0 1-2.828-2.829zM80 60a2 2 0 1 1 0 4h-9.333a2 2 0 1 1 0-4zM72.627 81.799a2 2 0 1 1-2.828 2.828l-6.6-6.6a2 2 0 0 1 2.829-2.828zM48 82.667a2 2 0 1 1 4 0V92a2 2 0 1 1-4 0zM33.972 75.2a2 2 0 0 1 2.829 2.828l-6.6 6.6a2 2 0 1 1-2.828-2.829zM29.333 60a2 2 0 1 1 0 4H20a2 2 0 1 1 0-4zM36.8 45.972a2 2 0 0 1-2.828 2.829l-6.6-6.6a2 2 0 1 1 2.829-2.828z"/></g></g><g><g><path fill="url(#i1)" stroke="#e6effc" stroke-miterlimit="10" d="M58.014 59.889c3.322-5.529 10.351-7.921 16.294-5.364 5.984 2.575 9.206 9.392 7.678 15.698l-.156.647.665-.03c4.915-.22 9.005 3.93 9.005 8.82 0 4.737-3.855 8.839-8.617 8.839-12.371-.011-24.747.001-37.116.001-4.784.001-8.79-3.869-9.226-8.612-.437-4.752 2.796-9.317 7.5-10.23l.477-.094-.08-.48c-.558-3.337.853-6.826 3.625-8.764 2.735-1.911 6.422-2.019 9.26-.263l.43.265z"/></g></g></g></g><defs><linearGradient id="i0" x1="50" x2="50" y1="49" y2="75" gradientUnits="userSpaceOnUse"><stop stop-color="#fbbf24"/><stop offset="1" stop-color="#f8af18"/></linearGradient><linearGradient id="i1" x1="64.001" x2="64.001" y1="53" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><clipPath id="i2"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"mostly-clear-night",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i2)"><g><g><path fill="url(#i0)" stroke="#72b9d5" stroke-linecap="round" stroke-linejoin="round" d="M52.253 42.587c-3.315 14.614 9.42 28.515 24.068 27.44C73.652 78.963 65.298 85.5 55.368 85.5 43.285 85.5 33.5 75.835 33.5 63.93c0-10.863 8.147-19.85 18.753-21.343"/></g><g><g><path fill="url(#i1)" stroke="#e6effc" stroke-miterlimit="10" d="M58.014 59.889c3.322-5.529 10.351-7.921 16.294-5.364 5.984 2.575 9.206 9.392 7.678 15.698l-.156.647.665-.03c4.915-.22 9.005 3.93 9.005 8.82 0 4.737-3.855 8.839-8.617 8.839-12.371-.011-24.747.001-37.116.001-4.784.001-8.79-3.869-9.226-8.612-.437-4.752 2.796-9.317 7.5-10.23l.477-.094-.08-.48c-.558-3.337.853-6.826 3.625-8.764 2.735-1.911 6.422-2.019 9.26-.263l.43.265z"/></g></g></g></g><defs><linearGradient id="i0" x1="55" x2="55" y1="42" y2="86" gradientUnits="userSpaceOnUse"><stop stop-color="#86c3db"/><stop offset="1" stop-color="#72b9d5"/></linearGradient><linearGradient id="i1" x1="64.001" x2="64.001" y1="53" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><clipPath id="i2"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"partly-cloudy-day",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i2)"><g><g><circle cx="39" cy="51" r="8.5" fill="url(#i1)" stroke="#f8af18"/><g><path fill="#f8af18" d="M37.688 31.313a1.312 1.312 0 1 1 2.624 0v6.125a1.312 1.312 0 1 1-2.624 0zM51.993 36.15a1.312 1.312 0 1 1 1.856 1.857l-4.33 4.33a1.312 1.312 0 1 1-1.857-1.855zM58.688 49.688a1.312 1.312 0 1 1 0 2.624h-6.126a1.312 1.312 0 1 1 0-2.624zM53.85 63.993a1.312 1.312 0 1 1-1.857 1.856l-4.33-4.33a1.312 1.312 0 1 1 1.855-1.857zM37.688 64.563a1.312 1.312 0 1 1 2.624 0v6.124a1.312 1.312 0 1 1-2.624 0zM28.482 59.662a1.312 1.312 0 1 1 1.856 1.856l-4.331 4.331a1.312 1.312 0 1 1-1.856-1.856zM25.438 49.688a1.312 1.312 0 1 1 0 2.624h-6.125a1.312 1.312 0 1 1 0-2.624zM30.338 40.482a1.312 1.312 0 1 1-1.856 1.856l-4.331-4.331a1.312 1.312 0 1 1 1.856-1.856z"/></g></g><g><g><path fill="url(#i0)" stroke="#e6effc" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g></g><defs><linearGradient id="i1" x1="39" x2="39" y1="42" y2="60" gradientUnits="userSpaceOnUse"><stop stop-color="#fbbf24"/><stop offset="1" stop-color="#f8af18"/></linearGradient><linearGradient id="i0" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><clipPath id="i2"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"partly-cloudy-night",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i2)"><g><g><path fill="url(#i0)" stroke="#72b9d5" stroke-linecap="round" stroke-linejoin="round" d="M35.115 34.595c-1.737 8.568 5.638 16.62 14.198 16.188-1.64 5.05-6.424 8.717-12.095 8.717-7.03 0-12.718-5.621-12.718-12.541 0-6.214 4.588-11.375 10.615-12.364"/></g><g><g><path fill="url(#i1)" stroke="#e6effc" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g></g><defs><linearGradient id="i0" x1="37" x2="37" y1="34" y2="60" gradientUnits="userSpaceOnUse"><stop stop-color="#86c3db"/><stop offset="1" stop-color="#72b9d5"/></linearGradient><linearGradient id="i1" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><clipPath id="i2"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"overcast",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i2)"><g><g><g><path fill="url(#i0)" stroke="#94a3b8" stroke-miterlimit="10" d="M83.84 48.693c2.404-3.735 7.375-5.164 11.478-3.516 4.043 1.624 6.496 6.012 5.392 10.26l-.17.653.675-.029c3.281-.137 6.285 2.404 6.285 5.713 0 3.202-2.831 5.726-6.011 5.726H74.977c-3.21 0-6.132-2.382-6.448-5.593-.315-3.2 2.088-6.066 5.235-6.636l.491-.09-.088-.49c-.394-2.198.645-4.442 2.518-5.664 1.925-1.256 4.492-1.32 6.483-.17l.413.237z"/></g><g><path fill="url(#i1)" stroke="#e6effc" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g></g><defs><linearGradient id="i0" x1="88" x2="88" y1="44" y2="68" gradientUnits="userSpaceOnUse"><stop stop-color="#b0bccd"/><stop offset="1" stop-color="#94a3b8"/></linearGradient><linearGradient id="i1" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><clipPath id="i2"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"fog",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i1)"><g><g><g><path fill="url(#i0)" stroke="#e6effc" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><path stroke="#e2e8f0" stroke-linecap="round" stroke-miterlimit="10" stroke-width="3" d="M40 95h48"/><path stroke="#e2e8f0" stroke-linecap="round" stroke-miterlimit="10" stroke-width="3" d="M40 103h48"/></g></g><defs><linearGradient id="i0" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><clipPath id="i1"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"drizzle",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i1)"><g><g><g><path fill="url(#i0)" stroke="#e6effc" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M52 87v3" transform="translate(0 8)"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M64 87v3"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M76 87v3" transform="translate(0 8)"/></g></g></g><defs><linearGradient id="i0" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><clipPath id="i1"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"extreme-drizzle",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i2)"><g><g><g><path fill="url(#i1)" stroke="#94a3b8" stroke-miterlimit="10" d="M83.84 48.693c2.404-3.735 7.375-5.164 11.478-3.516 4.043 1.624 6.496 6.012 5.392 10.26l-.17.653.675-.029c3.281-.137 6.285 2.404 6.285 5.713 0 3.202-2.831 5.726-6.011 5.726H74.977c-3.21 0-6.132-2.382-6.448-5.593-.315-3.2 2.088-6.066 5.235-6.636l.491-.09-.088-.49c-.394-2.198.645-4.442 2.518-5.664 1.925-1.256 4.492-1.32 6.483-.17l.413.237z"/></g><g><path fill="url(#i0)" stroke="#64748b" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M52 87v3" transform="translate(0 8)"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M64 87v3"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M76 87v3" transform="translate(0 8)"/></g></g></g><defs><linearGradient id="i1" x1="88" x2="88" y1="44" y2="68" gradientUnits="userSpaceOnUse"><stop stop-color="#b0bccd"/><stop offset="1" stop-color="#94a3b8"/></linearGradient><linearGradient id="i0" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#7c8ca2"/><stop offset="1" stop-color="#64748b"/></linearGradient><clipPath id="i2"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"sleet",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i1)"><g><g><g><path fill="url(#i0)" stroke="#e6effc" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path fill="#86c3db" d="m52.578 90.366-1.205-.689a2.9 2.9 0 0 0-.002-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 48.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46"/><path fill="#86c3db" d="m67.578 90.366-1.204-.689a2.9 2.9 0 0 0-.003-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 63.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46" transform="translate(0 16)"/><path fill="#86c3db" d="m82.578 90.366-1.204-.689a2.9 2.9 0 0 0-.003-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 78.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46"/></g><g><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M52 88v3" transform="translate(0 16)"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M64 88v3"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M76 88v3" transform="translate(0 16)"/></g></g></g><defs><linearGradient id="i0" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><clipPath id="i1"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"extreme-sleet",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i2)"><g><g><g><path fill="url(#i0)" stroke="#94a3b8" stroke-miterlimit="10" d="M83.84 48.693c2.404-3.735 7.375-5.164 11.478-3.516 4.043 1.624 6.496 6.012 5.392 10.26l-.17.653.675-.029c3.281-.137 6.285 2.404 6.285 5.713 0 3.202-2.831 5.726-6.011 5.726H74.977c-3.21 0-6.132-2.382-6.448-5.593-.315-3.2 2.088-6.066 5.235-6.636l.491-.09-.088-.49c-.394-2.198.645-4.442 2.518-5.664 1.925-1.256 4.492-1.32 6.483-.17l.413.237z"/></g><g><path fill="url(#i1)" stroke="#64748b" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path fill="#86c3db" d="m52.578 90.366-1.205-.689a2.9 2.9 0 0 0-.002-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 48.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46"/><path fill="#86c3db" d="m67.578 90.366-1.204-.689a2.9 2.9 0 0 0-.003-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 63.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46" transform="translate(0 16)"/><path fill="#86c3db" d="m82.578 90.366-1.204-.689a2.9 2.9 0 0 0-.003-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 78.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46"/></g><g><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M52 88v3" transform="translate(0 16)"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M64 88v3"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M76 88v3" transform="translate(0 16)"/></g></g></g><defs><linearGradient id="i0" x1="88" x2="88" y1="44" y2="68" gradientUnits="userSpaceOnUse"><stop stop-color="#b0bccd"/><stop offset="1" stop-color="#94a3b8"/></linearGradient><linearGradient id="i1" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#7c8ca2"/><stop offset="1" stop-color="#64748b"/></linearGradient><clipPath id="i2"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"rain",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i1)"><g><g><g><path fill="url(#i0)" stroke="#e6effc" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M52 83v12" transform="translate(0 8)"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M64 83v12"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M76 83v12" transform="translate(0 8)"/></g></g></g><defs><linearGradient id="i0" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><clipPath id="i1"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"overcast-rain",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i2)"><g><g><g><path fill="url(#i0)" stroke="#94a3b8" stroke-miterlimit="10" d="M83.84 48.693c2.404-3.735 7.375-5.164 11.478-3.516 4.043 1.624 6.496 6.012 5.392 10.26l-.17.653.675-.029c3.281-.137 6.285 2.404 6.285 5.713 0 3.202-2.831 5.726-6.011 5.726H74.977c-3.21 0-6.132-2.382-6.448-5.593-.315-3.2 2.088-6.066 5.235-6.636l.491-.09-.088-.49c-.394-2.198.645-4.442 2.518-5.664 1.925-1.256 4.492-1.32 6.483-.17l.413.237z"/></g><g><path fill="url(#i1)" stroke="#e6effc" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M52 83v12" transform="translate(0 8)"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M64 83v12"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M76 83v12" transform="translate(0 8)"/></g></g></g><defs><linearGradient id="i0" x1="88" x2="88" y1="44" y2="68" gradientUnits="userSpaceOnUse"><stop stop-color="#b0bccd"/><stop offset="1" stop-color="#94a3b8"/></linearGradient><linearGradient id="i1" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><clipPath id="i2"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"extreme-rain",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i2)"><g><g><g><path fill="url(#i1)" stroke="#94a3b8" stroke-miterlimit="10" d="M83.84 48.693c2.404-3.735 7.375-5.164 11.478-3.516 4.043 1.624 6.496 6.012 5.392 10.26l-.17.653.675-.029c3.281-.137 6.285 2.404 6.285 5.713 0 3.202-2.831 5.726-6.011 5.726H74.977c-3.21 0-6.132-2.382-6.448-5.593-.315-3.2 2.088-6.066 5.235-6.636l.491-.09-.088-.49c-.394-2.198.645-4.442 2.518-5.664 1.925-1.256 4.492-1.32 6.483-.17l.413.237z"/></g><g><path fill="url(#i0)" stroke="#64748b" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M52 83v12" transform="translate(0 8)"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M64 83v12"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M76 83v12" transform="translate(0 8)"/></g></g></g><defs><linearGradient id="i1" x1="88" x2="88" y1="44" y2="68" gradientUnits="userSpaceOnUse"><stop stop-color="#b0bccd"/><stop offset="1" stop-color="#94a3b8"/></linearGradient><linearGradient id="i0" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#7c8ca2"/><stop offset="1" stop-color="#64748b"/></linearGradient><clipPath id="i2"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"snow",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i1)"><g><g><g><path fill="url(#i0)" stroke="#e6effc" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path fill="#86c3db" d="m52.578 90.366-1.205-.689a2.9 2.9 0 0 0-.002-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 48.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46" transform="translate(0 8)"/><path fill="#86c3db" d="m67.578 90.366-1.204-.689a2.9 2.9 0 0 0-.003-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 63.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46"/><path fill="#86c3db" d="m82.578 90.366-1.204-.689a2.9 2.9 0 0 0-.003-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 78.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46" transform="translate(0 8)"/></g></g></g><defs><linearGradient id="i0" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><clipPath id="i1"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"overcast-snow",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i2)"><g><g><g><path fill="url(#i0)" stroke="#94a3b8" stroke-miterlimit="10" d="M83.84 48.693c2.404-3.735 7.375-5.164 11.478-3.516 4.043 1.624 6.496 6.012 5.392 10.26l-.17.653.675-.029c3.281-.137 6.285 2.404 6.285 5.713 0 3.202-2.831 5.726-6.011 5.726H74.977c-3.21 0-6.132-2.382-6.448-5.593-.315-3.2 2.088-6.066 5.235-6.636l.491-.09-.088-.49c-.394-2.198.645-4.442 2.518-5.664 1.925-1.256 4.492-1.32 6.483-.17l.413.237z"/></g><g><path fill="url(#i1)" stroke="#e6effc" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path fill="#86c3db" d="m52.578 90.366-1.205-.689a2.9 2.9 0 0 0-.002-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 48.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46" transform="translate(0 8)"/><path fill="#86c3db" d="m67.578 90.366-1.204-.689a2.9 2.9 0 0 0-.003-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 63.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46"/><path fill="#86c3db" d="m82.578 90.366-1.204-.689a2.9 2.9 0 0 0-.003-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 78.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46" transform="translate(0 8)"/></g></g></g><defs><linearGradient id="i0" x1="88" x2="88" y1="44" y2="68" gradientUnits="userSpaceOnUse"><stop stop-color="#b0bccd"/><stop offset="1" stop-color="#94a3b8"/></linearGradient><linearGradient id="i1" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><clipPath id="i2"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"extreme-snow",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i2)"><g><g><g><path fill="url(#i0)" stroke="#94a3b8" stroke-miterlimit="10" d="M83.84 48.693c2.404-3.735 7.375-5.164 11.478-3.516 4.043 1.624 6.496 6.012 5.392 10.26l-.17.653.675-.029c3.281-.137 6.285 2.404 6.285 5.713 0 3.202-2.831 5.726-6.011 5.726H74.977c-3.21 0-6.132-2.382-6.448-5.593-.315-3.2 2.088-6.066 5.235-6.636l.491-.09-.088-.49c-.394-2.198.645-4.442 2.518-5.664 1.925-1.256 4.492-1.32 6.483-.17l.413.237z"/></g><g><path fill="url(#i1)" stroke="#64748b" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path fill="#86c3db" d="m52.578 90.366-1.205-.689a2.9 2.9 0 0 0-.002-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 48.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46" transform="translate(0 8)"/><path fill="#86c3db" d="m67.578 90.366-1.204-.689a2.9 2.9 0 0 0-.003-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 63.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46"/><path fill="#86c3db" d="m82.578 90.366-1.204-.689a2.9 2.9 0 0 0-.003-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 78.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46" transform="translate(0 8)"/></g></g></g><defs><linearGradient id="i0" x1="88" x2="88" y1="44" y2="68" gradientUnits="userSpaceOnUse"><stop stop-color="#b0bccd"/><stop offset="1" stop-color="#94a3b8"/></linearGradient><linearGradient id="i1" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#7c8ca2"/><stop offset="1" stop-color="#64748b"/></linearGradient><clipPath id="i2"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"partly-cloudy-day-rain",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i2)"><g><g><circle cx="39" cy="51" r="8.5" fill="url(#i0)" stroke="#f8af18"/><g><path fill="#f8af18" d="M37.688 31.313a1.312 1.312 0 1 1 2.624 0v6.125a1.312 1.312 0 1 1-2.624 0zM51.993 36.15a1.312 1.312 0 1 1 1.856 1.857l-4.33 4.33a1.312 1.312 0 1 1-1.857-1.855zM58.688 49.688a1.312 1.312 0 1 1 0 2.624h-6.126a1.312 1.312 0 1 1 0-2.624zM53.85 63.993a1.312 1.312 0 1 1-1.857 1.856l-4.33-4.33a1.312 1.312 0 1 1 1.855-1.857zM37.688 64.563a1.312 1.312 0 1 1 2.624 0v6.124a1.312 1.312 0 1 1-2.624 0zM28.482 59.662a1.312 1.312 0 1 1 1.856 1.856l-4.331 4.331a1.312 1.312 0 1 1-1.856-1.856zM25.438 49.688a1.312 1.312 0 1 1 0 2.624h-6.125a1.312 1.312 0 1 1 0-2.624zM30.338 40.482a1.312 1.312 0 1 1-1.856 1.856l-4.331-4.331a1.312 1.312 0 1 1 1.856-1.856z"/></g></g><g><g><path fill="url(#i1)" stroke="#e6effc" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M52 83v12" transform="translate(0 8)"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M64 83v12"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M76 83v12" transform="translate(0 8)"/></g></g></g><defs><linearGradient id="i0" x1="39" x2="39" y1="42" y2="60" gradientUnits="userSpaceOnUse"><stop stop-color="#fbbf24"/><stop offset="1" stop-color="#f8af18"/></linearGradient><linearGradient id="i1" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><clipPath id="i2"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"partly-cloudy-night-rain",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i2)"><g><g><path fill="url(#i1)" stroke="#72b9d5" stroke-linecap="round" stroke-linejoin="round" d="M35.115 34.595c-1.737 8.568 5.638 16.62 14.198 16.188-1.64 5.05-6.424 8.717-12.095 8.717-7.03 0-12.718-5.621-12.718-12.541 0-6.214 4.588-11.375 10.615-12.364"/></g><g><g><path fill="url(#i0)" stroke="#e6effc" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M52 83v12" transform="translate(0 8)"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M64 83v12"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M76 83v12" transform="translate(0 8)"/></g></g></g><defs><linearGradient id="i1" x1="37" x2="37" y1="34" y2="60" gradientUnits="userSpaceOnUse"><stop stop-color="#86c3db"/><stop offset="1" stop-color="#72b9d5"/></linearGradient><linearGradient id="i0" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><clipPath id="i2"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"overcast-day-rain",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i3)"><g><g><circle cx="39" cy="51" r="8.5" fill="url(#i2)" stroke="#f8af18"/><g><path fill="#f8af18" d="M37.688 31.313a1.312 1.312 0 1 1 2.624 0v6.125a1.312 1.312 0 1 1-2.624 0zM51.993 36.15a1.312 1.312 0 1 1 1.856 1.857l-4.33 4.33a1.312 1.312 0 1 1-1.857-1.855zM58.688 49.688a1.312 1.312 0 1 1 0 2.624h-6.126a1.312 1.312 0 1 1 0-2.624zM53.85 63.993a1.312 1.312 0 1 1-1.857 1.856l-4.33-4.33a1.312 1.312 0 1 1 1.855-1.857zM37.688 64.563a1.312 1.312 0 1 1 2.624 0v6.124a1.312 1.312 0 1 1-2.624 0zM28.482 59.662a1.312 1.312 0 1 1 1.856 1.856l-4.331 4.331a1.312 1.312 0 1 1-1.856-1.856zM25.438 49.688a1.312 1.312 0 1 1 0 2.624h-6.125a1.312 1.312 0 1 1 0-2.624zM30.338 40.482a1.312 1.312 0 1 1-1.856 1.856l-4.331-4.331a1.312 1.312 0 1 1 1.856-1.856z"/></g></g><g><g><path fill="url(#i0)" stroke="#94a3b8" stroke-miterlimit="10" d="M83.84 48.693c2.404-3.735 7.375-5.164 11.478-3.516 4.043 1.624 6.496 6.012 5.392 10.26l-.17.653.675-.029c3.281-.137 6.285 2.404 6.285 5.713 0 3.202-2.831 5.726-6.011 5.726H74.977c-3.21 0-6.132-2.382-6.448-5.593-.315-3.2 2.088-6.066 5.235-6.636l.491-.09-.088-.49c-.394-2.198.645-4.442 2.518-5.664 1.925-1.256 4.492-1.32 6.483-.17l.413.237z"/></g><g><path fill="url(#i1)" stroke="#e6effc" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M52 83v12" transform="translate(0 8)"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M64 83v12"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M76 83v12" transform="translate(0 8)"/></g></g></g><defs><linearGradient id="i2" x1="39" x2="39" y1="42" y2="60" gradientUnits="userSpaceOnUse"><stop stop-color="#fbbf24"/><stop offset="1" stop-color="#f8af18"/></linearGradient><linearGradient id="i0" x1="88" x2="88" y1="44" y2="68" gradientUnits="userSpaceOnUse"><stop stop-color="#b0bccd"/><stop offset="1" stop-color="#94a3b8"/></linearGradient><linearGradient id="i1" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><clipPath id="i3"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"overcast-night-rain",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i3)"><g><g><path fill="url(#i0)" stroke="#72b9d5" stroke-linecap="round" stroke-linejoin="round" d="M35.115 34.595c-1.737 8.568 5.638 16.62 14.198 16.188-1.64 5.05-6.424 8.717-12.095 8.717-7.03 0-12.718-5.621-12.718-12.541 0-6.214 4.588-11.375 10.615-12.364"/></g><g><g><path fill="url(#i1)" stroke="#94a3b8" stroke-miterlimit="10" d="M83.84 48.693c2.404-3.735 7.375-5.164 11.478-3.516 4.043 1.624 6.496 6.012 5.392 10.26l-.17.653.675-.029c3.281-.137 6.285 2.404 6.285 5.713 0 3.202-2.831 5.726-6.011 5.726H74.977c-3.21 0-6.132-2.382-6.448-5.593-.315-3.2 2.088-6.066 5.235-6.636l.491-.09-.088-.49c-.394-2.198.645-4.442 2.518-5.664 1.925-1.256 4.492-1.32 6.483-.17l.413.237z"/></g><g><path fill="url(#i2)" stroke="#e6effc" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M52 83v12" transform="translate(0 8)"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M64 83v12"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M76 83v12" transform="translate(0 8)"/></g></g></g><defs><linearGradient id="i0" x1="37" x2="37" y1="34" y2="60" gradientUnits="userSpaceOnUse"><stop stop-color="#86c3db"/><stop offset="1" stop-color="#72b9d5"/></linearGradient><linearGradient id="i1" x1="88" x2="88" y1="44" y2="68" gradientUnits="userSpaceOnUse"><stop stop-color="#b0bccd"/><stop offset="1" stop-color="#94a3b8"/></linearGradient><linearGradient id="i2" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><clipPath id="i3"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"extreme-day-rain",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i3)"><g><g><circle cx="39" cy="51" r="8.5" fill="url(#i2)" stroke="#f8af18"/><g><path fill="#f8af18" d="M37.688 31.313a1.312 1.312 0 1 1 2.624 0v6.125a1.312 1.312 0 1 1-2.624 0zM51.993 36.15a1.312 1.312 0 1 1 1.856 1.857l-4.33 4.33a1.312 1.312 0 1 1-1.857-1.855zM58.688 49.688a1.312 1.312 0 1 1 0 2.624h-6.126a1.312 1.312 0 1 1 0-2.624zM53.85 63.993a1.312 1.312 0 1 1-1.857 1.856l-4.33-4.33a1.312 1.312 0 1 1 1.855-1.857zM37.688 64.563a1.312 1.312 0 1 1 2.624 0v6.124a1.312 1.312 0 1 1-2.624 0zM28.482 59.662a1.312 1.312 0 1 1 1.856 1.856l-4.331 4.331a1.312 1.312 0 1 1-1.856-1.856zM25.438 49.688a1.312 1.312 0 1 1 0 2.624h-6.125a1.312 1.312 0 1 1 0-2.624zM30.338 40.482a1.312 1.312 0 1 1-1.856 1.856l-4.331-4.331a1.312 1.312 0 1 1 1.856-1.856z"/></g></g><g><g><path fill="url(#i0)" stroke="#94a3b8" stroke-miterlimit="10" d="M83.84 48.693c2.404-3.735 7.375-5.164 11.478-3.516 4.043 1.624 6.496 6.012 5.392 10.26l-.17.653.675-.029c3.281-.137 6.285 2.404 6.285 5.713 0 3.202-2.831 5.726-6.011 5.726H74.977c-3.21 0-6.132-2.382-6.448-5.593-.315-3.2 2.088-6.066 5.235-6.636l.491-.09-.088-.49c-.394-2.198.645-4.442 2.518-5.664 1.925-1.256 4.492-1.32 6.483-.17l.413.237z"/></g><g><path fill="url(#i1)" stroke="#64748b" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M52 83v12" transform="translate(0 8)"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M64 83v12"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M76 83v12" transform="translate(0 8)"/></g></g></g><defs><linearGradient id="i2" x1="39" x2="39" y1="42" y2="60" gradientUnits="userSpaceOnUse"><stop stop-color="#fbbf24"/><stop offset="1" stop-color="#f8af18"/></linearGradient><linearGradient id="i0" x1="88" x2="88" y1="44" y2="68" gradientUnits="userSpaceOnUse"><stop stop-color="#b0bccd"/><stop offset="1" stop-color="#94a3b8"/></linearGradient><linearGradient id="i1" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#7c8ca2"/><stop offset="1" stop-color="#64748b"/></linearGradient><clipPath id="i3"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"extreme-night-rain",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i3)"><g><g><path fill="url(#i0)" stroke="#72b9d5" stroke-linecap="round" stroke-linejoin="round" d="M35.115 34.595c-1.737 8.568 5.638 16.62 14.198 16.188-1.64 5.05-6.424 8.717-12.095 8.717-7.03 0-12.718-5.621-12.718-12.541 0-6.214 4.588-11.375 10.615-12.364"/></g><g><g><path fill="url(#i2)" stroke="#94a3b8" stroke-miterlimit="10" d="M83.84 48.693c2.404-3.735 7.375-5.164 11.478-3.516 4.043 1.624 6.496 6.012 5.392 10.26l-.17.653.675-.029c3.281-.137 6.285 2.404 6.285 5.713 0 3.202-2.831 5.726-6.011 5.726H74.977c-3.21 0-6.132-2.382-6.448-5.593-.315-3.2 2.088-6.066 5.235-6.636l.491-.09-.088-.49c-.394-2.198.645-4.442 2.518-5.664 1.925-1.256 4.492-1.32 6.483-.17l.413.237z"/></g><g><path fill="url(#i1)" stroke="#64748b" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M52 83v12" transform="translate(0 8)"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M64 83v12"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M76 83v12" transform="translate(0 8)"/></g></g></g><defs><linearGradient id="i0" x1="37" x2="37" y1="34" y2="60" gradientUnits="userSpaceOnUse"><stop stop-color="#86c3db"/><stop offset="1" stop-color="#72b9d5"/></linearGradient><linearGradient id="i2" x1="88" x2="88" y1="44" y2="68" gradientUnits="userSpaceOnUse"><stop stop-color="#b0bccd"/><stop offset="1" stop-color="#94a3b8"/></linearGradient><linearGradient id="i1" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#7c8ca2"/><stop offset="1" stop-color="#64748b"/></linearGradient><clipPath id="i3"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"partly-cloudy-day-snow",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i2)"><g><g><circle cx="39" cy="51" r="8.5" fill="url(#i0)" stroke="#f8af18"/><g><path fill="#f8af18" d="M37.688 31.313a1.312 1.312 0 1 1 2.624 0v6.125a1.312 1.312 0 1 1-2.624 0zM51.993 36.15a1.312 1.312 0 1 1 1.856 1.857l-4.33 4.33a1.312 1.312 0 1 1-1.857-1.855zM58.688 49.688a1.312 1.312 0 1 1 0 2.624h-6.126a1.312 1.312 0 1 1 0-2.624zM53.85 63.993a1.312 1.312 0 1 1-1.857 1.856l-4.33-4.33a1.312 1.312 0 1 1 1.855-1.857zM37.688 64.563a1.312 1.312 0 1 1 2.624 0v6.124a1.312 1.312 0 1 1-2.624 0zM28.482 59.662a1.312 1.312 0 1 1 1.856 1.856l-4.331 4.331a1.312 1.312 0 1 1-1.856-1.856zM25.438 49.688a1.312 1.312 0 1 1 0 2.624h-6.125a1.312 1.312 0 1 1 0-2.624zM30.338 40.482a1.312 1.312 0 1 1-1.856 1.856l-4.331-4.331a1.312 1.312 0 1 1 1.856-1.856z"/></g></g><g><g><path fill="url(#i1)" stroke="#e6effc" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path fill="#86c3db" d="m52.578 90.366-1.205-.689a2.9 2.9 0 0 0-.002-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 48.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46" transform="translate(0 8)"/><path fill="#86c3db" d="m67.578 90.366-1.204-.689a2.9 2.9 0 0 0-.003-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 63.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46"/><path fill="#86c3db" d="m82.578 90.366-1.204-.689a2.9 2.9 0 0 0-.003-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 78.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46" transform="translate(0 8)"/></g></g></g><defs><linearGradient id="i0" x1="39" x2="39" y1="42" y2="60" gradientUnits="userSpaceOnUse"><stop stop-color="#fbbf24"/><stop offset="1" stop-color="#f8af18"/></linearGradient><linearGradient id="i1" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><clipPath id="i2"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"partly-cloudy-night-snow",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i2)"><g><g><path fill="url(#i0)" stroke="#72b9d5" stroke-linecap="round" stroke-linejoin="round" d="M35.115 34.595c-1.737 8.568 5.638 16.62 14.198 16.188-1.64 5.05-6.424 8.717-12.095 8.717-7.03 0-12.718-5.621-12.718-12.541 0-6.214 4.588-11.375 10.615-12.364"/></g><g><g><path fill="url(#i1)" stroke="#e6effc" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path fill="#86c3db" d="m52.578 90.366-1.205-.689a2.9 2.9 0 0 0-.002-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 48.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46" transform="translate(0 8)"/><path fill="#86c3db" d="m67.578 90.366-1.204-.689a2.9 2.9 0 0 0-.003-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 63.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46"/><path fill="#86c3db" d="m82.578 90.366-1.204-.689a2.9 2.9 0 0 0-.003-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 78.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46" transform="translate(0 8)"/></g></g></g><defs><linearGradient id="i0" x1="37" x2="37" y1="34" y2="60" gradientUnits="userSpaceOnUse"><stop stop-color="#86c3db"/><stop offset="1" stop-color="#72b9d5"/></linearGradient><linearGradient id="i1" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><clipPath id="i2"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"extreme-day-snow",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i3)"><g><g><circle cx="39" cy="51" r="8.5" fill="url(#i1)" stroke="#f8af18"/><g><path fill="#f8af18" d="M37.688 31.313a1.312 1.312 0 1 1 2.624 0v6.125a1.312 1.312 0 1 1-2.624 0zM51.993 36.15a1.312 1.312 0 1 1 1.856 1.857l-4.33 4.33a1.312 1.312 0 1 1-1.857-1.855zM58.688 49.688a1.312 1.312 0 1 1 0 2.624h-6.126a1.312 1.312 0 1 1 0-2.624zM53.85 63.993a1.312 1.312 0 1 1-1.857 1.856l-4.33-4.33a1.312 1.312 0 1 1 1.855-1.857zM37.688 64.563a1.312 1.312 0 1 1 2.624 0v6.124a1.312 1.312 0 1 1-2.624 0zM28.482 59.662a1.312 1.312 0 1 1 1.856 1.856l-4.331 4.331a1.312 1.312 0 1 1-1.856-1.856zM25.438 49.688a1.312 1.312 0 1 1 0 2.624h-6.125a1.312 1.312 0 1 1 0-2.624zM30.338 40.482a1.312 1.312 0 1 1-1.856 1.856l-4.331-4.331a1.312 1.312 0 1 1 1.856-1.856z"/></g></g><g><g><path fill="url(#i2)" stroke="#94a3b8" stroke-miterlimit="10" d="M83.84 48.693c2.404-3.735 7.375-5.164 11.478-3.516 4.043 1.624 6.496 6.012 5.392 10.26l-.17.653.675-.029c3.281-.137 6.285 2.404 6.285 5.713 0 3.202-2.831 5.726-6.011 5.726H74.977c-3.21 0-6.132-2.382-6.448-5.593-.315-3.2 2.088-6.066 5.235-6.636l.491-.09-.088-.49c-.394-2.198.645-4.442 2.518-5.664 1.925-1.256 4.492-1.32 6.483-.17l.413.237z"/></g><g><path fill="url(#i0)" stroke="#64748b" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path fill="#86c3db" d="m52.578 90.366-1.205-.689a2.9 2.9 0 0 0-.002-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 48.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46" transform="translate(0 8)"/>)svg"
     R"svg(<path fill="#86c3db" d="m67.578 90.366-1.204-.689a2.9 2.9 0 0 0-.003-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 63.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46"/><path fill="#86c3db" d="m82.578 90.366-1.204-.689a2.9 2.9 0 0 0-.003-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 78.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46" transform="translate(0 8)"/></g></g></g><defs><linearGradient id="i1" x1="39" x2="39" y1="42" y2="60" gradientUnits="userSpaceOnUse"><stop stop-color="#fbbf24"/><stop offset="1" stop-color="#f8af18"/></linearGradient><linearGradient id="i2" x1="88" x2="88" y1="44" y2="68" gradientUnits="userSpaceOnUse"><stop stop-color="#b0bccd"/><stop offset="1" stop-color="#94a3b8"/></linearGradient><linearGradient id="i0" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#7c8ca2"/><stop offset="1" stop-color="#64748b"/></linearGradient><clipPath id="i3"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"extreme-night-snow",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i3)"><g><g><path fill="url(#i0)" stroke="#72b9d5" stroke-linecap="round" stroke-linejoin="round" d="M35.115 34.595c-1.737 8.568 5.638 16.62 14.198 16.188-1.64 5.05-6.424 8.717-12.095 8.717-7.03 0-12.718-5.621-12.718-12.541 0-6.214 4.588-11.375 10.615-12.364"/></g><g><g><path fill="url(#i2)" stroke="#94a3b8" stroke-miterlimit="10" d="M83.84 48.693c2.404-3.735 7.375-5.164 11.478-3.516 4.043 1.624 6.496 6.012 5.392 10.26l-.17.653.675-.029c3.281-.137 6.285 2.404 6.285 5.713 0 3.202-2.831 5.726-6.011 5.726H74.977c-3.21 0-6.132-2.382-6.448-5.593-.315-3.2 2.088-6.066 5.235-6.636l.491-.09-.088-.49c-.394-2.198.645-4.442 2.518-5.664 1.925-1.256 4.492-1.32 6.483-.17l.413.237z"/></g><g><path fill="url(#i1)" stroke="#64748b" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path fill="#86c3db" d="m52.578 90.366-1.205-.689a2.9 2.9 0 0 0-.002-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 48.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46" transform="translate(0 8)"/><path fill="#86c3db" d="m67.578 90.366-1.204-.689a2.9 2.9 0 0 0-.003-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 63.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46"/>)svg"
     R"svg(<path fill="#86c3db" d="m82.578 90.366-1.204-.689a2.9 2.9 0 0 0-.003-1.353l1.207-.69a.83.83 0 0 0 .309-1.141.85.85 0 0 0-1.153-.306l-1.206.69a2.9 2.9 0 0 0-1.184-.677v-1.38A.85.85 0 0 0 78.5 84a.843.843 0 0 0-.844.82v1.38a2.96 2.96 0 0 0-1.185.674l-1.205-.689a.848.848 0 0 0-1.259.616.83.83 0 0 0 .415.832l1.204.689c-.106.445-.105.909.003 1.353l-1.207.69a.83.83 0 0 0-.415.832.83.83 0 0 0 .62.7.85.85 0 0 0 .64-.084l1.205-.69c.334.318.74.55 1.184.675v1.382a.85.85 0 0 0 .844.82.843.843 0 0 0 .844-.82v-1.383c.441-.129.847-.36 1.184-.673l1.206.69a.847.847 0 0 0 1.259-.616.83.83 0 0 0-.415-.832m-4.712-.28a1.24 1.24 0 0 1-.622-1.25 1.25 1.25 0 0 1 .93-1.048 1.27 1.27 0 0 1 1.329.445 1.25 1.25 0 0 1 .093 1.393 1.28 1.28 0 0 1-1.73.46" transform="translate(0 8)"/></g></g></g><defs><linearGradient id="i0" x1="37" x2="37" y1="34" y2="60" gradientUnits="userSpaceOnUse"><stop stop-color="#86c3db"/><stop offset="1" stop-color="#72b9d5"/></linearGradient><linearGradient id="i2" x1="88" x2="88" y1="44" y2="68" gradientUnits="userSpaceOnUse"><stop stop-color="#b0bccd"/><stop offset="1" stop-color="#94a3b8"/></linearGradient><linearGradient id="i1" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#7c8ca2"/><stop offset="1" stop-color="#64748b"/></linearGradient><clipPath id="i3"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"thunderstorms-day-rain",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i3)"><g><g><circle cx="39" cy="51" r="8.5" fill="url(#i1)" stroke="#f8af18"/><g><path fill="#f8af18" d="M37.688 31.313a1.312 1.312 0 1 1 2.624 0v6.125a1.312 1.312 0 1 1-2.624 0zM51.993 36.15a1.312 1.312 0 1 1 1.856 1.857l-4.33 4.33a1.312 1.312 0 1 1-1.857-1.855zM58.688 49.688a1.312 1.312 0 1 1 0 2.624h-6.126a1.312 1.312 0 1 1 0-2.624zM53.85 63.993a1.312 1.312 0 1 1-1.857 1.856l-4.33-4.33a1.312 1.312 0 1 1 1.855-1.857zM37.688 64.563a1.312 1.312 0 1 1 2.624 0v6.124a1.312 1.312 0 1 1-2.624 0zM28.482 59.662a1.312 1.312 0 1 1 1.856 1.856l-4.331 4.331a1.312 1.312 0 1 1-1.856-1.856zM25.438 49.688a1.312 1.312 0 1 1 0 2.624h-6.125a1.312 1.312 0 1 1 0-2.624zM30.338 40.482a1.312 1.312 0 1 1-1.856 1.856l-4.331-4.331a1.312 1.312 0 1 1 1.856-1.856z"/></g></g><g><g><path fill="url(#i2)" stroke="#e6effc" stroke-miterlimit="10" d="M55.263 48.475c4.86-7.864 15.035-11.095 23.552-7.532 8.507 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.341-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M52 83v12" transform="translate(0 8)"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M64 83v12"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M76 83v12" transform="translate(0 8)"/></g></g><g><path fill="url(#i0)" stroke="#f6a823" stroke-miterlimit="10" d="m71.173 68.5-7.616 14.541-.384.731h11.829l-18.05 24.12 3.537-16.88.127-.603h-7.912L60.355 68.5z"/></g></g><defs><linearGradient id="i1" x1="39" x2="39" y1="42" y2="60" gradientUnits="userSpaceOnUse"><stop stop-color="#fbbf24"/><stop offset="1" stop-color="#f8af18"/></linearGradient><linearGradient id="i2" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><linearGradient id="i0" x1="64.528" x2="84.414" y1="66.038" y2="77.457" gradientUnits="userSpaceOnUse"><stop stop-color="#f7b23b"/><stop offset="1" stop-color="#f6a823"/></linearGradient><clipPath id="i3"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"thunderstorms-night-rain",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i3)"><g><g><path fill="url(#i2)" stroke="#72b9d5" stroke-linecap="round" stroke-linejoin="round" d="M35.115 34.595c-1.737 8.568 5.638 16.62 14.198 16.188-1.64 5.05-6.424 8.717-12.095 8.717-7.03 0-12.718-5.621-12.718-12.541 0-6.214 4.588-11.375 10.615-12.364"/></g><g><g><path fill="url(#i0)" stroke="#e6effc" stroke-miterlimit="10" d="M55.263 48.475c4.86-7.864 15.035-11.095 23.552-7.532 8.507 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.341-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M52 83v12" transform="translate(0 8)"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M64 83v12"/><path stroke="#0a5ad4" stroke-linecap="round" stroke-width="4" d="M76 83v12" transform="translate(0 8)"/></g></g><g><path fill="url(#i1)" stroke="#f6a823" stroke-miterlimit="10" d="m71.173 68.5-7.616 14.541-.384.731h11.829l-18.05 24.12 3.537-16.88.127-.603h-7.912L60.355 68.5z"/></g></g><defs><linearGradient id="i2" x1="37" x2="37" y1="34" y2="60" gradientUnits="userSpaceOnUse"><stop stop-color="#86c3db"/><stop offset="1" stop-color="#72b9d5"/></linearGradient><linearGradient id="i0" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><linearGradient id="i1" x1="64.528" x2="84.414" y1="66.038" y2="77.457" gradientUnits="userSpaceOnUse"><stop stop-color="#f7b23b"/><stop offset="1" stop-color="#f6a823"/></linearGradient><clipPath id="i3"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"thunderstorms-hail",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i2)"><g><g><g><path fill="url(#i0)" stroke="#e6effc" stroke-miterlimit="10" d="M55.263 48.475c4.86-7.864 15.035-11.095 23.552-7.532 8.507 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443 0 6.811-5.728 12.472-12.523 12.472H37.954c-6.826.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.341-2.86 13.475-.373l.423.255z"/></g></g></g><g><g><path fill="#86c3db" d="M52 86a3 3 0 1 0 0 5.999A3 3 0 0 0 52 86" transform="translate(0 8)"/><path fill="#86c3db" d="M64 86a3 3 0 1 0 0 5.999A3 3 0 0 0 64 86"/><path fill="#86c3db" d="M76 86a3 3 0 1 0 0 5.999A3 3 0 0 0 76 86" transform="translate(0 8)"/></g></g><g><path fill="url(#i1)" stroke="#f6a823" stroke-miterlimit="10" d="m71.173 68.5-7.616 14.541-.384.731h11.829l-18.05 24.12 3.537-16.88.127-.603h-7.912L60.355 68.5z"/></g></g><defs><linearGradient id="i0" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#f3f7fe"/><stop offset="1" stop-color="#e6effc"/></linearGradient><linearGradient id="i1" x1="64.528" x2="84.414" y1="66.038" y2="77.457" gradientUnits="userSpaceOnUse"><stop stop-color="#f7b23b"/><stop offset="1" stop-color="#f6a823"/></linearGradient><clipPath id="i2"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"thunderstorms-extreme-hail",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i3)"><g><g><g><path fill="url(#i0)" stroke="#94a3b8" stroke-miterlimit="10" d="M83.84 48.693c2.404-3.735 7.375-5.164 11.478-3.516 4.043 1.624 6.496 6.012 5.392 10.26l-.169.653.674-.029c3.281-.137 6.285 2.404 6.285 5.713 0 3.202-2.831 5.726-6.011 5.726H74.977c-3.209 0-6.132-2.382-6.448-5.593-.315-3.2 2.088-6.066 5.235-6.636l.491-.09-.087-.49c-.394-2.198.644-4.442 2.517-5.664 1.926-1.256 4.492-1.32 6.483-.17l.413.237z"/></g><g><path fill="url(#i2)" stroke="#64748b" stroke-miterlimit="10" d="M55.262 48.475c4.86-7.864 15.035-11.095 23.553-7.532 8.506 3.56 13.323 13.06 11.088 22.022l-.161.65.669-.03c7.01-.306 13.089 5.407 13.089 12.443-.001 6.811-5.728 12.472-12.523 12.472H37.954c-6.827.002-12.751-5.33-13.395-12.14-.643-6.808 4.178-13.148 10.884-14.415l.483-.092-.084-.484c-.816-4.745 1.284-9.652 5.263-12.356 3.99-2.712 9.34-2.86 13.475-.373l.422.255z"/></g></g></g><g><g><path fill="#86c3db" d="M52 86a3 3 0 1 0 0 5.999A3 3 0 0 0 52 86" transform="translate(0 8)"/><path fill="#86c3db" d="M64 86a3 3 0 1 0 0 5.999A3 3 0 0 0 64 86"/><path fill="#86c3db" d="M76 86a3 3 0 1 0 0 5.999A3 3 0 0 0 76 86" transform="translate(0 8)"/></g></g><g><path fill="url(#i1)" stroke="#f6a823" stroke-miterlimit="10" d="m71.173 68.5-7.616 14.541-.384.731h11.829l-18.05 24.12 3.537-16.88.127-.603h-7.912L60.355 68.5z"/></g></g><defs><linearGradient id="i0" x1="88" x2="88" y1="44" y2="68" gradientUnits="userSpaceOnUse"><stop stop-color="#b0bccd"/><stop offset="1" stop-color="#94a3b8"/></linearGradient><linearGradient id="i2" x1="64.001" x2="64.001" y1="39" y2="89" gradientUnits="userSpaceOnUse"><stop stop-color="#7c8ca2"/><stop offset="1" stop-color="#64748b"/></linearGradient><linearGradient id="i1" x1="64.528" x2="84.414" y1="66.038" y2="77.457" gradientUnits="userSpaceOnUse"><stop stop-color="#f7b23b"/><stop offset="1" stop-color="#f6a823"/></linearGradient><clipPath id="i3"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
    {"thermometer",
     R"svg(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 128 128"><g clip-path="url(#i1)"><g><circle cx="64" cy="83" r="9" fill="#dc2626"/><rect width="6" height="29" x="61" y="50" fill="#dc2626" rx="3"/></g><g><path fill="url(#i0)" stroke="#bfdbfe" stroke-linecap="round" stroke-linejoin="round" d="M50.5 83.191a13.05 13.05 0 0 1 1.523-6.14 13.5 13.5 0 0 1 4.261-4.776.5.5 0 0 0 .216-.41V38.778c0-1.926.786-3.776 2.191-5.142A7.62 7.62 0 0 1 64 31.5c1.993 0 3.903.77 5.309 2.137a7.17 7.17 0 0 1 2.191 5.142v3.268H65a.5.5 0 0 0 0 1h6.5v6.78H65a.5.5 0 1 0 0 1h6.5v6.778H65a.5.5 0 0 0 0 1h6.5V71.84a.5.5 0 0 0 .216.411 13.5 13.5 0 0 1 4.266 4.787A13.05 13.05 0 0 1 77.5 83.19v.002C77.5 90.543 71.48 96.5 64 96.5s-13.5-5.957-13.5-13.308z"/></g></g><defs><linearGradient id="i0" x1="64" x2="64" y1="31" y2="97.121" gradientUnits="userSpaceOnUse"><stop stop-color="#dbeafe" stop-opacity=".25"/><stop offset="1" stop-color="#bfdbfe" stop-opacity=".25"/></linearGradient><clipPath id="i1"><rect width="128" height="128" fill="#fff"/></clipPath></defs></svg>)svg"},
};

// ---------------------------------------------------------------------------
// Settings and data
// ---------------------------------------------------------------------------

enum class Backdrop { Acrylic, Mica, Solid };
enum class TempUnit { Celsius, Fahrenheit };
enum class WindUnit { Kmh, Mph, Ms, Knots };
enum class PrecipUnit { Mm, Inch };
enum class PressureUnit { HPa, InHg, MmHg, KPa };
enum class AqiScale { Auto, European, Us };

struct Units {
    TempUnit temp = TempUnit::Celsius;
    WindUnit wind = WindUnit::Kmh;
    PrecipUnit precip = PrecipUnit::Mm;
    PressureUnit pressure = PressureUnit::HPa;

    // Units that change what Open-Meteo returns (pressure is converted
    // locally from hPa).
    bool SameApiUnits(const Units& o) const {
        return temp == o.temp && wind == o.wind && precip == o.precip;
    }
};

struct Settings {
    std::wstring location;
    std::wstring latitude;
    std::wstring longitude;
    Units units;
    int refreshMinutes = 15;
    bool alignRight = false;
    bool allMonitors = false;
    int offset = 8;
    std::vector<std::pair<int, int>> monitorOffsets;  // {monitor number, offset}
    bool showCondition = true;
    int fontSize = 12;
    Backdrop backdrop = Backdrop::Acrylic;
    // Display-only (no refetch needed when they change).
    AqiScale aqiScale = AqiScale::Auto;
    bool showDetails = true;
    bool showAirQuality = true;
    bool showHourly = true;
    bool showDaily = true;
};

// Current air quality from the Open-Meteo air-quality API (CAMS model data).
// Both AQI scales are fetched; the setting picks which one is shown.
struct AirQuality {
    double europeanAqi = NAN, usAqi = NAN;
    double pm25 = NAN, pm10 = NAN;  // µg/m³
};

struct HourItem {
    std::string time;  // "YYYY-MM-DDTHH:MM" local
    double temp = NAN;
    int code = -1;
    double precipProb = NAN;
    bool isDay = true;
};

struct DayItem {
    std::string date;  // "YYYY-MM-DD"
    int code = -1;
    double tmax = NAN, tmin = NAN;
    double precipProb = NAN;
    double precipSum = NAN;
    double uvMax = NAN;
    std::string sunrise, sunset;
};

struct WeatherData {
    std::wstring locationName;
    Units units;  // units the values were fetched in
    SYSTEMTIME fetchedAt{};

    std::string currentTime;
    double temp = NAN, feelsLike = NAN, humidity = NAN, precip = NAN;
    double cloudCover = NAN, pressure = NAN;
    double windSpeed = NAN, windDir = NAN, windGusts = NAN;
    int code = -1;
    bool isDay = true;

    std::vector<HourItem> hours;
    std::vector<DayItem> days;

    std::string timezone;  // IANA zone of the location, e.g. "Europe/London"
    bool hasAir = false;   // false when the air-quality request failed
    AirQuality air;
};

struct FetchResult {
    bool ok = false;
    // The error can't be fixed by retrying (no location, invalid
    // coordinates, place not found): wait for a settings change instead.
    bool permanent = false;
    std::wstring error;
    std::shared_ptr<WeatherData> data;
};

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------

// Cross-thread messages to the controller window. Registered rather than
// WM_APP-based: the controller is a top-level window (it needs theme and power
// broadcasts), so it also receives HWND_BROADCAST posts from other programs.
static UINT g_msgData;      // fetch thread: a result is in g_pending
static UINT g_msgSettings;  // Wh_ModSettingsChanged
static UINT g_msgExit;      // Wh_ModUninit

constexpr UINT_PTR TIMER_POSITION = 1;
constexpr UINT_PTR TIMER_REFRESH = 2;
constexpr UINT_PTR TIMER_RETRY = 3;
constexpr UINT_PTR TIMER_RESUME = 4;

constexpr wchar_t kWidgetClass[] = L"WindhawkTaskbarWeatherWidget";
constexpr wchar_t kFlyoutClass[] = L"WindhawkTaskbarWeatherFlyout";
constexpr wchar_t kControllerClass[] = L"WindhawkTaskbarWeatherController";

constexpr float kFlyoutWidth = 360.0f;  // DIPs
constexpr int kHourlyColumns = 7;

// Threads are raw handles, not std::thread: Windhawk doesn't call
// Wh_ModUninit when a process exits, but global destructors still run, and
// destroying a joinable std::thread calls std::terminate(). Short-lived
// explorer.exe processes (e.g. "/separate" launchers, folder-window hosts)
// would abort on exit.
static HMODULE g_module;
static HANDLE g_uiThread;
static HANDLE g_readyEvent;
static std::atomic<HWND> g_hwndCtl{nullptr};  // hidden controller window
static std::atomic<bool> g_exiting{false};

// UI-thread state.
static Settings g_settings;
static HWND g_hwndFlyout;
static std::shared_ptr<WeatherData> g_data;
static std::wstring g_lastError;
// True from StartFetch until OnDataArrived has handled the result.
static bool g_fetching;
static bool g_fetchQueued;
// Minutes until the next retry after a failed request (doubles up to the
// refresh interval), and whether the last error was permanent.
static int g_retryMinutes;
static bool g_errorPermanent;
static bool g_fetchStarted;  // first fetch kicked off (taskbar found)

// Fetch thread state.
static HANDLE g_fetchThread;
static std::mutex g_pendingMutex;
static std::unique_ptr<FetchResult> g_pending;

// Only touched by the (single, serialized) fetch thread.
struct GeoCache {
    std::wstring query;
    double lat = 0, lon = 0;
    std::wstring name;
    bool valid = false;
};
static GeoCache g_geo;

// Rendering.
static ID2D1Factory* g_d2d;
static IDWriteFactory* g_dwrite;
static std::wstring g_fontText = L"Segoe UI";
static std::wstring g_fontDisplay = L"Segoe UI";
static DWORD g_windowsBuild;

struct WidgetFonts {
    IDWriteTextFormat* temp = nullptr;
    IDWriteTextFormat* cond = nullptr;
    IDWriteTextFormat* icon = nullptr;
};
struct FlyoutFonts {
    IDWriteTextFormat* header = nullptr;
    IDWriteTextFormat* small = nullptr;
    IDWriteTextFormat* hero = nullptr;
    IDWriteTextFormat* cond = nullptr;
    IDWriteTextFormat* label = nullptr;
    IDWriteTextFormat* value = nullptr;
    IDWriteTextFormat* section = nullptr;
    IDWriteTextFormat* body = nullptr;
    IDWriteTextFormat* bodyBold = nullptr;
    IDWriteTextFormat* tiny = nullptr;
    IDWriteTextFormat* emojiHero = nullptr;
    IDWriteTextFormat* emojiMid = nullptr;
    IDWriteTextFormat* emojiSmall = nullptr;
};
static WidgetFonts g_wf;
static FlyoutFonts g_ff;

// Maps a WMO weather code to a Meteocons icon name (see kIcons).
static const char* MeteoName(int c, bool day) {
    switch (c) {
        case 0: return day ? "clear-day" : "clear-night";
        case 1: return day ? "mostly-clear-day" : "mostly-clear-night";
        case 2: return day ? "partly-cloudy-day" : "partly-cloudy-night";
        case 3: return "overcast";
        case 45:
        case 48: return "fog";
        case 51:
        case 53: return "drizzle";
        case 55: return "extreme-drizzle";
        case 56:
        case 66: return "sleet";
        case 57:
        case 67: return "extreme-sleet";
        case 61: return "rain";
        case 63: return "overcast-rain";
        case 65: return "extreme-rain";
        case 71:
        case 77: return "snow";
        case 73: return "overcast-snow";
        case 75: return "extreme-snow";
        case 80: return day ? "partly-cloudy-day-rain" : "partly-cloudy-night-rain";
        case 81: return day ? "overcast-day-rain" : "overcast-night-rain";
        case 82: return day ? "extreme-day-rain" : "extreme-night-rain";
        case 85: return day ? "partly-cloudy-day-snow" : "partly-cloudy-night-snow";
        case 86: return day ? "extreme-day-snow" : "extreme-night-snow";
        case 95: return day ? "thunderstorms-day-rain" : "thunderstorms-night-rain";
        case 96: return "thunderstorms-hail";
        case 99: return "thunderstorms-extreme-hail";
        default: return "thermometer";  // no data yet / unknown code
    }
}

// Parsed SVG icons for one render target. SVG documents belong to the
// device context that created them, so each render target has its own cache;
// Reset() must run before the render target is released.
struct SvgCache {
    ID2D1DeviceContext5* dc = nullptr;  // null when SVG isn't supported
    bool probed = false;
    std::vector<std::pair<const char*, ID2D1SvgDocument*>> docs;

    void Bind(ID2D1RenderTarget* rt) {
        if (probed) return;
        probed = true;
        // Direct2D SVG needs Windows 10 1703+; otherwise we fall back to emoji.
        if (FAILED(rt->QueryInterface(__uuidof(ID2D1DeviceContext5),
                                      reinterpret_cast<void**>(&dc))))
            dc = nullptr;
    }

    ID2D1SvgDocument* Get(const char* name) {
        if (!dc) return nullptr;
        for (auto& d : docs) {
            if (strcmp(d.first, name) == 0) return d.second;
        }
        ID2D1SvgDocument* doc = nullptr;
        for (const EmbeddedIcon& icon : kIcons) {
            if (strcmp(icon.name, name) != 0) continue;
            IStream* stream = SHCreateMemStream(
                reinterpret_cast<const BYTE*>(icon.svg), (UINT)strlen(icon.svg));
            if (stream) {
                // Documents use their native 128x128 viewport; callers scale.
                if (FAILED(dc->CreateSvgDocument(stream, D2D1::SizeF(128, 128),
                                                 &doc)))
                    doc = nullptr;
                stream->Release();
            }
            break;
        }
        docs.push_back({name, doc});  // cache failures too
        return doc;
    }

    void Reset() {
        for (auto& d : docs) {
            if (d.second) d.second->Release();
        }
        docs.clear();
        if (dc) {
            dc->Release();
            dc = nullptr;
        }
        probed = false;
    }
};

// One widget per taskbar (primary, plus secondary monitors if enabled).
struct Widget {
    HWND taskbar = nullptr;
    HWND hwnd = nullptr;  // layered child of the taskbar
    bool hover = false;
    bool visible = false;
    UINT dpi = 96;
    int x = INT_MIN, y = INT_MIN, wpx = 0, hpx = 0;
    HDC memDC = nullptr;
    HBITMAP dib = nullptr;
    HGDIOBJ oldBitmap = nullptr;
    int dibW = 0, dibH = 0;
    ID2D1DCRenderTarget* rt = nullptr;
    SvgCache svg;
};
static std::vector<std::unique_ptr<Widget>> g_widgets;

struct GlobalState {
    HWINEVENTHOOK hookLocation = nullptr;
    HWINEVENTHOOK hookShowHide = nullptr;
    HWINEVENTHOOK hookForeground = nullptr;
    bool lightTaskbar = false;
    bool lightApps = false;
};
static GlobalState g_w;

struct FlyoutState {
    ID2D1HwndRenderTarget* rt = nullptr;
    SvgCache svg;
    D2D1_RECT_F refreshRect{};
    ULONGLONG shownAt = 0;
    ULONGLONG hiddenAt = 0;
    Widget* anchor = nullptr;  // widget the flyout was opened from
    UINT dpi = 96;

    // Hourly strip scrolling (DIPs).
    float scroll = 0;        // current (animated) offset
    float scrollTarget = 0;  // where the animation is heading
    float hourMaxScroll = 0;
    float hourStep = 40;     // width of one hour column
    D2D1_RECT_F hourView{};
    D2D1_RECT_F barTrack{};
    D2D1_RECT_F barThumb{};
    bool barHover = false;
    bool dragging = false;
    float dragStartX = 0;
    float dragStartScroll = 0;
};
static FlyoutState g_f;

template <typename T>
static void SafeRelease(T*& p) {
    if (p) {
        p->Release();
        p = nullptr;
    }
}

// ---------------------------------------------------------------------------
// String / formatting helpers
// ---------------------------------------------------------------------------

static std::wstring Utf8ToWide(const std::string& s) {
    if (s.empty()) return {};
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), w.data(), n);
    return w;
}

static std::string WideToUtf8(const std::wstring& w) {
    if (w.empty()) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), nullptr, 0,
                                nullptr, nullptr);
    std::string s(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), s.data(), n,
                        nullptr, nullptr);
    return s;
}

static std::wstring Trim(const std::wstring& s) {
    size_t b = s.find_first_not_of(L" \t\r\n");
    if (b == std::wstring::npos) return {};
    size_t e = s.find_last_not_of(L" \t\r\n");
    return s.substr(b, e - b + 1);
}

static std::wstring ToLower(std::wstring s) {
    if (!s.empty()) CharLowerBuffW(s.data(), (DWORD)s.size());
    return s;
}

static std::wstring UrlEncode(const std::wstring& w) {
    static const char hex[] = "0123456789ABCDEF";
    std::string u = WideToUtf8(w);
    std::wstring out;
    for (unsigned char c : u) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' ||
            c == '~') {
            out += (wchar_t)c;
        } else {
            out += L'%';
            out += (wchar_t)hex[c >> 4];
            out += (wchar_t)hex[c & 15];
        }
    }
    return out;
}

// Locale-independent fixed-point formatting.
static std::wstring FormatFixed(double v, int decimals) {
    if (!std::isfinite(v)) return L"--";
    long long m = 1;
    for (int i = 0; i < decimals; i++) m *= 10;
    long long x = llround(v * (double)m);
    bool neg = x < 0;
    if (neg) x = -x;
    std::wstring s = (neg ? L"-" : L"") + std::to_wstring(x / m);
    if (decimals > 0) {
        std::wstring f = std::to_wstring(x % m);
        while ((int)f.size() < decimals) f = L"0" + f;
        s += L"." + f;
    }
    return s;
}

static bool ParseDouble(const std::wstring& s, double& out) {
    if (s.empty()) return false;
    std::string a = WideToUtf8(s);
    for (char& c : a) {
        if (c == ',') c = '.';
    }
    json::Value v;
    json::Parser p(a.data(), a.data() + a.size());
    if (!p.Parse(v) || v.type != json::Value::Type::Number) return false;
    out = v.n;
    return true;
}

static std::wstring Deg(double t) {
    if (!std::isfinite(t)) return L"--°";
    long r = lround(t);
    if (r == 0) r = 0;  // avoid "-0"
    return std::to_wstring(r) + L"°";
}

static bool Is24HourClock() {
    wchar_t buf[4] = {};
    if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_ITIME, buf, 4) > 0)
        return buf[0] == L'1';
    return true;
}

static std::wstring FormatClock(int hour, int minute) {
    wchar_t buf[32];
    if (Is24HourClock()) {
        swprintf(buf, 32, L"%02d:%02d", hour, minute);
    } else {
        int h = hour % 12;
        if (h == 0) h = 12;
        swprintf(buf, 32, L"%d:%02d %ls", h, minute, hour < 12 ? L"AM" : L"PM");
    }
    return buf;
}

static std::wstring FormatHourLabel(int hour) {
    wchar_t buf[32];
    if (Is24HourClock()) {
        swprintf(buf, 32, L"%02d:00", hour);
    } else {
        int h = hour % 12;
        if (h == 0) h = 12;
        swprintf(buf, 32, L"%d %ls", h, hour < 12 ? L"AM" : L"PM");
    }
    return buf;
}

static int Digits(const std::string& s, size_t pos, size_t count) {
    if (s.size() < pos + count) return -1;
    int v = 0;
    for (size_t i = pos; i < pos + count; i++) {
        if (s[i] < '0' || s[i] > '9') return -1;
        v = v * 10 + (s[i] - '0');
    }
    return v;
}

// Parses "YYYY-MM-DD" or "YYYY-MM-DDTHH:MM".
static bool ParseIsoTime(const std::string& s, SYSTEMTIME& st) {
    st = {};
    int y = Digits(s, 0, 4), mo = Digits(s, 5, 2), d = Digits(s, 8, 2);
    if (y < 0 || mo < 1 || d < 1) return false;
    st.wYear = (WORD)y;
    st.wMonth = (WORD)mo;
    st.wDay = (WORD)d;
    if (s.size() >= 16) {
        int h = Digits(s, 11, 2), mi = Digits(s, 14, 2);
        if (h >= 0) st.wHour = (WORD)h;
        if (mi >= 0) st.wMinute = (WORD)mi;
    }
    // Round-trip through FILETIME to fill in wDayOfWeek.
    FILETIME ft;
    if (SystemTimeToFileTime(&st, &ft)) FileTimeToSystemTime(&ft, &st);
    return true;
}

static std::wstring FormatIsoClock(const std::string& s) {
    SYSTEMTIME st;
    if (!ParseIsoTime(s, st) || s.size() < 16) return L"--";
    return FormatClock(st.wHour, st.wMinute);
}

static std::wstring DayName(const std::string& date, bool today) {
    if (today) return L"Today";
    SYSTEMTIME st;
    if (!ParseIsoTime(date, st)) return L"--";
    wchar_t buf[32] = {};
    if (GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"ddd", buf, 32,
                        nullptr) > 0)
        return buf;
    return L"--";
}

static const wchar_t* Compass(double deg) {
    static const wchar_t* dirs[] = {L"N",  L"NNE", L"NE", L"ENE", L"E",  L"ESE",
                                    L"SE", L"SSE", L"S",  L"SSW", L"SW", L"WSW",
                                    L"W",  L"WNW", L"NW", L"NNW"};
    if (!std::isfinite(deg)) return L"";
    int i = (int)lround(deg / 22.5) % 16;
    if (i < 0) i += 16;
    return dirs[i];
}

static const wchar_t* UvCategory(double uv) {
    if (!std::isfinite(uv)) return L"";
    if (uv < 3) return L"Low";
    if (uv < 6) return L"Moderate";
    if (uv < 8) return L"High";
    if (uv < 11) return L"Very high";
    return L"Extreme";
}

// WMO weather interpretation codes, as used by Open-Meteo.
static const wchar_t* ConditionText(int c, bool day) {
    switch (c) {
        case 0: return day ? L"Sunny" : L"Clear";
        case 1: return day ? L"Mostly sunny" : L"Mostly clear";
        case 2: return L"Partly cloudy";
        case 3: return L"Cloudy";
        case 45: return L"Fog";
        case 48: return L"Freezing fog";
        case 51: return L"Light drizzle";
        case 53: return L"Drizzle";
        case 55: return L"Heavy drizzle";
        case 56:
        case 57: return L"Freezing drizzle";
        case 61: return L"Light rain";
        case 63: return L"Rain";
        case 65: return L"Heavy rain";
        case 66:
        case 67: return L"Freezing rain";
        case 71: return L"Light snow";
        case 73: return L"Snow";
        case 75: return L"Heavy snow";
        case 77: return L"Snow grains";
        case 80: return L"Light showers";
        case 81: return L"Showers";
        case 82: return L"Heavy showers";
        case 85: return L"Snow showers";
        case 86: return L"Heavy snow showers";
        case 95: return L"Thunderstorm";
        case 96:
        case 99: return L"Thunderstorm, hail";
        default: return L"Unknown";
    }
}

static const wchar_t* ConditionIcon(int c, bool day) {
    if (c == 0) return day ? L"☀️" : L"\U0001F319";
    if (c == 1) return day ? L"\U0001F324️" : L"\U0001F319";
    if (c == 2) return day ? L"⛅" : L"☁️";
    if (c == 3) return L"☁️";
    if (c == 45 || c == 48) return L"\U0001F32B️";
    if (c >= 51 && c <= 57) return day ? L"\U0001F326️" : L"\U0001F327️";
    if ((c >= 61 && c <= 67) || (c >= 80 && c <= 82)) return L"\U0001F327️";
    if ((c >= 71 && c <= 77) || c == 85 || c == 86) return L"\U0001F328️";
    if (c >= 95) return L"⛈️";
    return L"\U0001F321️";
}

// ---------------------------------------------------------------------------
// Unit formatting
// ---------------------------------------------------------------------------

static const wchar_t* TempSuffix(const Units& u) {
    return u.temp == TempUnit::Fahrenheit ? L"F" : L"C";
}

static double ToCelsius(const Units& u, double t) {
    return u.temp == TempUnit::Fahrenheit ? (t - 32.0) * 5.0 / 9.0 : t;
}

static std::wstring FormatWind(const Units& u, double v) {
    switch (u.wind) {
        case WindUnit::Mph: return FormatFixed(v, 0) + L" mph";
        case WindUnit::Ms: return FormatFixed(v, 1) + L" m/s";
        case WindUnit::Knots: return FormatFixed(v, 0) + L" kn";
        default: return FormatFixed(v, 0) + L" km/h";
    }
}

static std::wstring FormatPrecip(const Units& u, double v) {
    return u.precip == PrecipUnit::Inch ? FormatFixed(v, 2) + L" in"
                                        : FormatFixed(v, 1) + L" mm";
}

// Open-Meteo always returns pressure in hPa.
static std::wstring FormatPressure(const Units& u, double hPa) {
    switch (u.pressure) {
        case PressureUnit::InHg: return FormatFixed(hPa * 0.0295300, 2) + L" inHg";
        case PressureUnit::MmHg: return FormatFixed(hPa * 0.750062, 0) + L" mmHg";
        case PressureUnit::KPa: return FormatFixed(hPa / 10.0, 1) + L" kPa";
        default: return FormatFixed(hPa, 0) + L" hPa";
    }
}

static std::wstring ApiUnitParams(const Units& u) {
    std::wstring s;
    if (u.temp == TempUnit::Fahrenheit) s += L"&temperature_unit=fahrenheit";
    switch (u.wind) {
        case WindUnit::Mph: s += L"&wind_speed_unit=mph"; break;
        case WindUnit::Ms: s += L"&wind_speed_unit=ms"; break;
        case WindUnit::Knots: s += L"&wind_speed_unit=kn"; break;
        default: break;  // km/h is the default
    }
    if (u.precip == PrecipUnit::Inch) s += L"&precipitation_unit=inch";
    return s;
}

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

static std::wstring GetStr(PCWSTR name) {
    PCWSTR v = Wh_GetStringSetting(name);
    std::wstring s = Trim(v ? v : L"");
    Wh_FreeStringSetting(v);
    return s;
}

static Settings LoadSettings() {
    Settings s;
    s.location = GetStr(L"location");
    s.latitude = GetStr(L"latitude");
    s.longitude = GetStr(L"longitude");

    std::wstring t = GetStr(L"units.temperature");
    s.units.temp = t == L"fahrenheit" ? TempUnit::Fahrenheit : TempUnit::Celsius;
    std::wstring w = GetStr(L"units.windSpeed");
    s.units.wind = w == L"mph"  ? WindUnit::Mph
                   : w == L"ms" ? WindUnit::Ms
                   : w == L"kn" ? WindUnit::Knots
                                : WindUnit::Kmh;
    s.units.precip =
        GetStr(L"units.precipitation") == L"inch" ? PrecipUnit::Inch : PrecipUnit::Mm;
    std::wstring p = GetStr(L"units.pressure");
    s.units.pressure = p == L"inHg"   ? PressureUnit::InHg
                       : p == L"mmHg" ? PressureUnit::MmHg
                       : p == L"kPa"  ? PressureUnit::KPa
                                      : PressureUnit::HPa;

    int refresh = Wh_GetIntSetting(L"refreshInterval");
    s.refreshMinutes = refresh <= 0 ? 15 : std::clamp(refresh, 5, 24 * 60);
    s.alignRight = GetStr(L"position") == L"right";
    s.allMonitors = Wh_GetIntSetting(L"allMonitors") != 0;
    s.offset = Wh_GetIntSetting(L"offset");
    for (int i = 0; i < 16; i++) {
        int monitor = Wh_GetIntSetting(L"monitorOffsets[%d].monitor", i);
        if (monitor <= 0) continue;  // unused row (missing rows also read as 0)
        s.monitorOffsets.push_back(
            {monitor, Wh_GetIntSetting(L"monitorOffsets[%d].offset", i)});
    }
    s.showCondition = Wh_GetIntSetting(L"showCondition") != 0;
    int fs = Wh_GetIntSetting(L"fontSize");
    s.fontSize = fs <= 0 ? 12 : std::clamp(fs, 8, 24);
    std::wstring bd = GetStr(L"backdrop");
    s.backdrop = bd == L"mica"    ? Backdrop::Mica
                 : bd == L"solid" ? Backdrop::Solid
                                  : Backdrop::Acrylic;
    std::wstring aq = GetStr(L"airQualityScale");
    s.aqiScale = aq == L"european" ? AqiScale::European
                 : aq == L"us"     ? AqiScale::Us
                                   : AqiScale::Auto;
    s.showDetails = Wh_GetIntSetting(L"sections.details") != 0;
    s.showAirQuality = Wh_GetIntSetting(L"sections.airQuality") != 0;
    s.showHourly = Wh_GetIntSetting(L"sections.hourly") != 0;
    s.showDaily = Wh_GetIntSetting(L"sections.daily") != 0;
    return s;
}

// ---------------------------------------------------------------------------
// Networking (runs on the fetch thread)
// ---------------------------------------------------------------------------

static bool HttpGet(const std::wstring& url, std::string& body, int& status) {
    const WH_URL_CONTENT* c = Wh_GetUrlContent(url.c_str(), nullptr);
    if (!c) return false;
    status = c->statusCode;
    if (c->data && c->length) {
        body.assign(c->data, c->length);
    } else {
        body.clear();
    }
    Wh_FreeUrlContent(c);
    return true;
}

static bool GetJson(const std::wstring& url, json::Value& root,
                    std::wstring& error) {
    std::string body;
    int status = 0;
    if (!HttpGet(url, body, status)) {
        error = L"Couldn't reach Open-Meteo. Check your connection.";
        return false;
    }
    json::Parser parser(body.data(), body.data() + body.size());
    bool parsed = parser.Parse(root);
    if (parsed && root["error"].truthy()) {
        error = L"Open-Meteo: " + Utf8ToWide(root["reason"].s);
        return false;
    }
    if (status != 200) {
        error = L"Open-Meteo returned HTTP " + std::to_wstring(status);
        return false;
    }
    if (!parsed) {
        error = L"Open-Meteo sent a response that couldn't be read.";
        return false;
    }
    return true;
}

static bool ResolveLocation(const Settings& s, double& lat, double& lon,
                            std::wstring& name, std::wstring& error,
                            bool& permanent) {
    if (!s.latitude.empty() && !s.longitude.empty()) {
        if (!ParseDouble(s.latitude, lat) || !ParseDouble(s.longitude, lon) ||
            lat < -90 || lat > 90 || lon < -180 || lon > 180) {
            error = L"Latitude/longitude in the settings aren't valid.";
            permanent = true;
            return false;
        }
        name = !s.location.empty()
                   ? s.location
                   : FormatFixed(lat, 3) + L", " + FormatFixed(lon, 3);
        return true;
    }

    if (s.location.empty()) {
        error = L"Set a location in the mod settings.";
        permanent = true;
        return false;
    }

    if (g_geo.valid && g_geo.query == s.location) {
        lat = g_geo.lat;
        lon = g_geo.lon;
        name = g_geo.name;
        return true;
    }

    std::wstring city = s.location, qualifier;
    size_t comma = city.find(L',');
    if (comma != std::wstring::npos) {
        qualifier = ToLower(Trim(city.substr(comma + 1)));
        city = Trim(city.substr(0, comma));
    }

    json::Value root;
    std::wstring url =
        L"https://geocoding-api.open-meteo.com/v1/"
        L"search?count=10&language=en&format=json&name=" +
        UrlEncode(city);
    if (!GetJson(url, root, error)) return false;

    const json::Value& results = root["results"];
    if (results.size() == 0) {
        error = L"Couldn't find \"" + s.location + L"\". Try another name.";
        permanent = true;
        return false;
    }

    const json::Value* best = &results.at(0);
    if (!qualifier.empty()) {
        for (size_t i = 0; i < results.size(); i++) {
            const json::Value& r = results.at(i);
            std::wstring country = ToLower(Utf8ToWide(r["country"].s));
            std::wstring code = ToLower(Utf8ToWide(r["country_code"].s));
            std::wstring admin1 = ToLower(Utf8ToWide(r["admin1"].s));
            std::wstring admin2 = ToLower(Utf8ToWide(r["admin2"].s));
            if (code == qualifier ||
                (!country.empty() && country.find(qualifier) != std::wstring::npos) ||
                (!admin1.empty() && admin1.find(qualifier) != std::wstring::npos) ||
                (!admin2.empty() && admin2.find(qualifier) != std::wstring::npos)) {
                best = &r;
                break;
            }
        }
    }

    lat = (*best)["latitude"].num();
    lon = (*best)["longitude"].num();
    if (!std::isfinite(lat) || !std::isfinite(lon)) {
        error = L"Geocoding returned no coordinates.";
        return false;
    }

    std::wstring n = Utf8ToWide((*best)["name"].s);
    std::wstring region = Utf8ToWide((*best)["admin1"].s);
    if (region.empty() || region == n) region = Utf8ToWide((*best)["country"].s);
    name = region.empty() ? n : n + L", " + region;

    g_geo = {s.location, lat, lon, name, true};
    return true;
}

static std::unique_ptr<FetchResult> DoFetch(const Settings& s) {
    auto result = std::make_unique<FetchResult>();

    double lat = 0, lon = 0;
    std::wstring name;
    if (!ResolveLocation(s, lat, lon, name, result->error, result->permanent))
        return result;

    // Send coordinates rounded to 2 decimals (about 1 km): the forecast grid
    // is coarser than that, so the weather is the same and less is revealed.
    const std::wstring coords =
        L"latitude=" + FormatFixed(lat, 2) + L"&longitude=" + FormatFixed(lon, 2);

    std::wstring url =
        L"https://api.open-meteo.com/v1/forecast?" + coords +
        L"&current=temperature_2m,relative_humidity_2m,apparent_temperature,"
        L"is_day,precipitation,weather_code,cloud_cover,pressure_msl,"
        L"wind_speed_10m,wind_direction_10m,wind_gusts_10m"
        L"&hourly=temperature_2m,precipitation_probability,weather_code,is_day"
        L"&daily=weather_code,temperature_2m_max,temperature_2m_min,"
        L"precipitation_probability_max,precipitation_sum,sunrise,sunset,"
        L"uv_index_max"
        L"&timezone=auto&forecast_days=7";
    url += ApiUnitParams(s.units);

    json::Value root;
    if (!GetJson(url, root, result->error)) return result;

    auto d = std::make_shared<WeatherData>();
    d->locationName = name;
    d->units = s.units;
    GetLocalTime(&d->fetchedAt);

    const json::Value& cur = root["current"];
    if (cur.type != json::Value::Type::Object) {
        result->error = L"Open-Meteo response is missing current conditions.";
        return result;
    }
    d->currentTime = cur["time"].s;
    d->temp = cur["temperature_2m"].num();
    d->feelsLike = cur["apparent_temperature"].num();
    d->humidity = cur["relative_humidity_2m"].num();
    d->precip = cur["precipitation"].num();
    d->cloudCover = cur["cloud_cover"].num();
    d->pressure = cur["pressure_msl"].num();
    d->windSpeed = cur["wind_speed_10m"].num();
    d->windDir = cur["wind_direction_10m"].num();
    d->windGusts = cur["wind_gusts_10m"].num();
    d->code = (int)cur["weather_code"].num(-1);
    d->isDay = cur["is_day"].num(1) != 0;

    const json::Value& hourly = root["hourly"];
    const json::Value& hTime = hourly["time"];
    size_t start = 0;
    if (d->currentTime.size() >= 13) {
        for (size_t i = 0; i < hTime.size(); i++) {
            if (hTime.at(i).s.compare(0, 13, d->currentTime, 0, 13) == 0) {
                start = i;
                break;
            }
        }
    }
    // The current hour plus the next 24.
    for (size_t i = start; i < hTime.size() && d->hours.size() < 25; i++) {
        HourItem h;
        h.time = hTime.at(i).s;
        h.temp = hourly["temperature_2m"].at(i).num();
        h.code = (int)hourly["weather_code"].at(i).num(-1);
        h.precipProb = hourly["precipitation_probability"].at(i).num();
        h.isDay = hourly["is_day"].at(i).num(1) != 0;
        d->hours.push_back(std::move(h));
    }

    const json::Value& daily = root["daily"];
    const json::Value& dTime = daily["time"];
    for (size_t i = 0; i < dTime.size(); i++) {
        DayItem di;
        di.date = dTime.at(i).s;
        di.code = (int)daily["weather_code"].at(i).num(-1);
        di.tmax = daily["temperature_2m_max"].at(i).num();
        di.tmin = daily["temperature_2m_min"].at(i).num();
        di.precipProb = daily["precipitation_probability_max"].at(i).num();
        di.precipSum = daily["precipitation_sum"].at(i).num();
        di.uvMax = daily["uv_index_max"].at(i).num();
        di.sunrise = daily["sunrise"].at(i).s;
        di.sunset = daily["sunset"].at(i).s;
        d->days.push_back(std::move(di));
    }

    d->timezone = root["timezone"].s;

    // Air quality is a separate API and optional: if it fails, the weather
    // still shows and the flyout says the air quality is unavailable. It's
    // only requested while the flyout's air quality section is shown.
    std::wstring airUrl =
        L"https://air-quality-api.open-meteo.com/v1/air-quality?" + coords +
        L"&current=european_aqi,us_aqi,pm2_5,pm10&timezone=auto";
    json::Value airRoot;
    std::wstring airError;
    if (!s.showAirQuality) {
        // Not requested.
    } else if (GetJson(airUrl, airRoot, airError)) {
        const json::Value& a = airRoot["current"];
        d->air.europeanAqi = a["european_aqi"].num();
        d->air.usAqi = a["us_aqi"].num();
        d->air.pm25 = a["pm2_5"].num();
        d->air.pm10 = a["pm10"].num();
        d->hasAir = std::isfinite(d->air.europeanAqi) || std::isfinite(d->air.usAqi);
    } else {
        Wh_Log(L"Air quality unavailable: %s", airError.c_str());
    }

    result->ok = true;
    result->data = std::move(d);
    return result;
}

// ---------------------------------------------------------------------------
// Fetch orchestration (UI thread)
// ---------------------------------------------------------------------------

static void JoinThread(HANDLE& h) {
    if (h) {
        WaitForSingleObject(h, INFINITE);
        CloseHandle(h);
        h = nullptr;
    }
}

static DWORD WINAPI FetchThreadProc(LPVOID param) {
    std::unique_ptr<Settings> s(static_cast<Settings*>(param));
    auto r = DoFetch(*s);
    {
        std::lock_guard<std::mutex> lock(g_pendingMutex);
        g_pending = std::move(r);
    }
    if (!g_exiting) {
        HWND h = g_hwndCtl;
        if (h) PostMessage(h, g_msgData, 0, 0);
    }
    return 0;
}

static void StartFetch() {
    // A fetch thread is running, or its result hasn't been handled yet:
    // OnDataArrived joins it and then starts the queued fetch. (Deciding by
    // whether the thread has finished would let a pending data message join
    // the next, still-running thread and block this thread on the network.)
    if (g_fetching) {
        g_fetchQueued = true;
        return;
    }
    JoinThread(g_fetchThread);  // already joined by OnDataArrived; no-op
    g_fetchQueued = false;
    g_fetching = true;
    Settings* s = new Settings(g_settings);
    g_fetchThread = CreateThread(nullptr, 0, FetchThreadProc, s, 0, nullptr);
    if (!g_fetchThread) {
        Wh_Log(L"Failed to start fetch thread: %u", GetLastError());
        delete s;
        g_fetching = false;
        HWND h = g_hwndCtl;
        if (h) SetTimer(h, TIMER_RETRY, 60 * 1000, nullptr);
    }
}

static void ResetRefreshTimer() {
    HWND h = g_hwndCtl;
    if (h && g_fetchStarted)
        SetTimer(h, TIMER_REFRESH, g_settings.refreshMinutes * 60 * 1000, nullptr);
}

// ---------------------------------------------------------------------------
// Theme / OS helpers
// ---------------------------------------------------------------------------

static bool ReadLightTheme(const wchar_t* valueName) {
    DWORD v = 0, size = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     valueName, RRF_RT_REG_DWORD, nullptr, &v,
                     &size) == ERROR_SUCCESS)
        return v != 0;
    return false;
}

static void ReadTheme() {
    g_w.lightTaskbar = ReadLightTheme(L"SystemUsesLightTheme");
    g_w.lightApps = ReadLightTheme(L"AppsUseLightTheme");
}

static DWORD GetWindowsBuild() {
    using RtlGetVersionFn = LONG(WINAPI*)(PRTL_OSVERSIONINFOW);
    auto fn = reinterpret_cast<RtlGetVersionFn>(reinterpret_cast<void*>(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion")));
    RTL_OSVERSIONINFOW v{};
    v.dwOSVersionInfoSize = sizeof(v);
    if (fn && fn(&v) == 0) return v.dwBuildNumber;
    return 0;
}

static bool BackdropSupported() {
    return g_windowsBuild >= 22621;
}

static bool UseBackdrop() {
    return g_settings.backdrop != Backdrop::Solid && BackdropSupported();
}


// ---------------------------------------------------------------------------
// DirectWrite helpers
// ---------------------------------------------------------------------------

static bool FontExists(const wchar_t* family) {
    IDWriteFontCollection* coll = nullptr;
    if (FAILED(g_dwrite->GetSystemFontCollection(&coll, FALSE)) || !coll)
        return false;
    UINT32 index;
    BOOL exists = FALSE;
    coll->FindFamilyName(family, &index, &exists);
    coll->Release();
    return exists;
}

static IDWriteTextFormat* MakeFormat(const std::wstring& family, float size,
                                     DWRITE_FONT_WEIGHT weight,
                                     bool ellipsis = true) {
    IDWriteTextFormat* f = nullptr;
    if (FAILED(g_dwrite->CreateTextFormat(
            family.c_str(), nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, size, L"en-us", &f)))
        return nullptr;
    f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    if (ellipsis) {
        DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        IDWriteInlineObject* sign = nullptr;
        if (SUCCEEDED(g_dwrite->CreateEllipsisTrimmingSign(f, &sign))) {
            f->SetTrimming(&trimming, sign);
            sign->Release();
        }
    }
    return f;
}

static void ReleaseWidgetFonts() {
    SafeRelease(g_wf.temp);
    SafeRelease(g_wf.cond);
    SafeRelease(g_wf.icon);
}

static void CreateWidgetFonts() {
    ReleaseWidgetFonts();
    float fs = (float)g_settings.fontSize;
    g_wf.temp = MakeFormat(g_fontText, fs, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    g_wf.cond = MakeFormat(g_fontText, fs, DWRITE_FONT_WEIGHT_NORMAL);
    g_wf.icon = MakeFormat(L"Segoe UI Emoji", fs * 1.6f,
                           DWRITE_FONT_WEIGHT_NORMAL, false);
}

static void ReleaseFlyoutFonts() {
    IDWriteTextFormat** all[] = {
        &g_ff.header,   &g_ff.small, &g_ff.hero,      &g_ff.cond,
        &g_ff.label,    &g_ff.value, &g_ff.section,   &g_ff.body,
        &g_ff.bodyBold, &g_ff.tiny,  &g_ff.emojiHero, &g_ff.emojiMid,
        &g_ff.emojiSmall};
    for (auto f : all) SafeRelease(*f);
}

static void CreateFlyoutFonts() {
    ReleaseFlyoutFonts();
    g_ff.header = MakeFormat(g_fontText, 14, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    g_ff.small = MakeFormat(g_fontText, 12, DWRITE_FONT_WEIGHT_NORMAL);
    g_ff.hero = MakeFormat(g_fontDisplay, 46, DWRITE_FONT_WEIGHT_SEMI_LIGHT);
    g_ff.cond = MakeFormat(g_fontText, 16, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    g_ff.label = MakeFormat(g_fontText, 11, DWRITE_FONT_WEIGHT_NORMAL);
    g_ff.value = MakeFormat(g_fontText, 13, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    g_ff.section = MakeFormat(g_fontText, 12, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    g_ff.body = MakeFormat(g_fontText, 13, DWRITE_FONT_WEIGHT_NORMAL);
    g_ff.bodyBold = MakeFormat(g_fontText, 13, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    g_ff.tiny = MakeFormat(g_fontText, 10.5f, DWRITE_FONT_WEIGHT_NORMAL);
    g_ff.emojiHero =
        MakeFormat(L"Segoe UI Emoji", 46, DWRITE_FONT_WEIGHT_NORMAL, false);
    g_ff.emojiMid =
        MakeFormat(L"Segoe UI Emoji", 20, DWRITE_FONT_WEIGHT_NORMAL, false);
    g_ff.emojiSmall =
        MakeFormat(L"Segoe UI Emoji", 17, DWRITE_FONT_WEIGHT_NORMAL, false);
}

static float MeasureText(const std::wstring& s, IDWriteTextFormat* f) {
    if (!f || s.empty()) return 0;
    IDWriteTextLayout* layout = nullptr;
    if (FAILED(g_dwrite->CreateTextLayout(s.c_str(), (UINT32)s.size(), f, 4096,
                                          4096, &layout)))
        return 0;
    DWRITE_TEXT_METRICS m{};
    layout->GetMetrics(&m);
    layout->Release();
    return m.widthIncludingTrailingWhitespace;
}

// ---------------------------------------------------------------------------
// Painter: thin wrapper so layout code can run without a render target
// (for measuring the flyout height).
// ---------------------------------------------------------------------------

struct Painter {
    ID2D1RenderTarget* rt = nullptr;
    ID2D1SolidColorBrush* brush = nullptr;

    void Text(const std::wstring& s, IDWriteTextFormat* f, float l, float t,
              float r, float b, const D2D1_COLOR_F& c,
              DWRITE_TEXT_ALIGNMENT align = DWRITE_TEXT_ALIGNMENT_LEADING,
              DWRITE_PARAGRAPH_ALIGNMENT palign =
                  DWRITE_PARAGRAPH_ALIGNMENT_CENTER) {
        if (!rt || !f || s.empty()) return;
        f->SetTextAlignment(align);
        f->SetParagraphAlignment(palign);
        brush->SetColor(&c);
        D2D1_RECT_F rc = {l, t, r, b};
        rt->DrawText(s.c_str(), (UINT32)s.size(), f, &rc, brush,
                     static_cast<D2D1_DRAW_TEXT_OPTIONS>(
                         4 /* D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT */),
                     DWRITE_MEASURING_MODE_NATURAL);
    }
    void Fill(float l, float t, float r, float b, float radius,
              const D2D1_COLOR_F& c) {
        if (!rt) return;
        brush->SetColor(&c);
        D2D1_ROUNDED_RECT rr = {{l, t, r, b}, radius, radius};
        rt->FillRoundedRectangle(&rr, brush);
    }
    void FillWith(float l, float t, float r, float b, float radius,
                  ID2D1Brush* br) {
        if (!rt || !br) return;
        D2D1_ROUNDED_RECT rr = {{l, t, r, b}, radius, radius};
        rt->FillRoundedRectangle(&rr, br);
    }
    void Circle(float cx, float cy, float radius, const D2D1_COLOR_F& c) {
        if (!rt) return;
        brush->SetColor(&c);
        D2D1_ELLIPSE e = {{cx, cy}, radius, radius};
        rt->FillEllipse(&e, brush);
    }
    void Line(float x0, float y0, float x1, float y1, const D2D1_COLOR_F& c,
              float w = 1.0f) {
        if (!rt) return;
        brush->SetColor(&c);
        rt->DrawLine(D2D1::Point2F(x0, y0), D2D1::Point2F(x1, y1), brush, w);
    }

    // Weather icon (Meteocons SVG) centered on (cx, cy). `size` is the SVG
    // viewport; the artwork itself fills roughly 75% x 55% of it. Falls back to
    // emoji, drawn with `fallback`, when SVG rendering isn't available.
    void Icon(int code, bool day, float cx, float cy, float size,
              IDWriteTextFormat* fallback) {
        if (!rt) return;
        ID2D1SvgDocument* doc = svg ? svg->Get(MeteoName(code, day)) : nullptr;
        if (doc) {
            D2D1_MATRIX_3X2_F old;
            svg->dc->GetTransform(&old);
            float k = size / 128.0f;
            D2D1_MATRIX_3X2_F m;
            m._11 = k;
            m._12 = 0;
            m._21 = 0;
            m._22 = k;
            m._31 = cx - size / 2;
            m._32 = cy - size / 2;
            svg->dc->SetTransform(m);
            svg->dc->DrawSvgDocument(doc);
            svg->dc->SetTransform(old);
            return;
        }
        float hw = size * 0.4f;
        IconEmoji(code, day, fallback, cx - hw, cy - hw, cx + hw, cy + hw);
    }

    SvgCache* svg = nullptr;

    // Emoji fallback. Fog is drawn by hand: the emoji (U+1F32B) is an
    // unreadable grey smudge in Segoe UI Emoji at small sizes.
    void IconEmoji(int code, bool day, IDWriteTextFormat* f, float l, float t,
                   float r, float b) {
        if (!rt || !f) return;
        D2D1_COLOR_F white = D2D1::ColorF(1, 1, 1, 1);
        if (code != 45 && code != 48) {
            Text(ConditionIcon(code, day), f, l, t, r, b, white,
                 DWRITE_TEXT_ALIGNMENT_CENTER);
            return;
        }
        float fs = f->GetFontSize();
        float cx = (l + r) / 2, cy = (t + b) / 2;
        // Cloud, nudged up to make room for the fog bands.
        float up = fs * 0.16f;
        Text(L"☁️", f, l, t - up, r, b - up, white,
             DWRITE_TEXT_ALIGNMENT_CENTER);
        // Three staggered fog bands across the bottom of the cloud.
        D2D1_COLOR_F band = D2D1::ColorF(0.62f, 0.68f, 0.76f, 1);
        float th = std::max(1.5f, fs * 0.1f);
        float w = fs * 0.82f;
        struct Band {
            float dy, x0, x1;
        } bands[] = {{0.20f, -0.50f, 0.36f},
                     {0.36f, -0.36f, 0.50f},
                     {0.52f, -0.44f, 0.30f}};
        for (const Band& bd : bands) {
            float y = cy + fs * bd.dy;
            float x0 = cx + w * bd.x0, x1 = cx + w * bd.x1;
            Fill(x0, y - th / 2, x1, y + th / 2, th / 2, band);
        }
    }
};

static D2D1_COLOR_F Rgba(float r, float g, float b, float a = 1.0f) {
    return D2D1::ColorF(r, g, b, a);
}

static D2D1_COLOR_F Hex(UINT32 rgb, float a = 1.0f) {
    return D2D1::ColorF(rgb, a);
}

struct Palette {
    D2D1_COLOR_F bg, text, secondary, card, separator, accent, track, marker;
};

static Palette GetFlyoutPalette() {
    bool backdrop = UseBackdrop();
    if (g_w.lightApps) {
        return {backdrop ? Rgba(0.96f, 0.96f, 0.96f, 0.45f) : Hex(0xF9F9F9),
                Hex(0x1A1A1A),
                Rgba(0, 0, 0, 0.62f),
                Rgba(0, 0, 0, 0.04f),
                Rgba(0, 0, 0, 0.08f),
                Hex(0x0067C0),
                Rgba(0, 0, 0, 0.10f),
                Hex(0x1A1A1A)};
    }
    return {backdrop ? Rgba(0.12f, 0.12f, 0.12f, 0.35f) : Hex(0x2B2B2B),
            Hex(0xFFFFFF),
            Rgba(1, 1, 1, 0.72f),
            Rgba(1, 1, 1, 0.06f),
            Rgba(1, 1, 1, 0.09f),
            Hex(0x4CC2FF),
            Rgba(1, 1, 1, 0.12f),
            Hex(0xFFFFFF)};
}

// Maps a temperature (Celsius) to a color for the range bars.
static D2D1_COLOR_F TempColor(double c) {
    struct Stop {
        double t;
        UINT32 rgb;
    };
    static const Stop stops[] = {{-15, 0x8C7BFF}, {0, 0x4FA3F7},
                                 {10, 0x3FC1C9},  {18, 0x9BD770},
                                 {24, 0xF6D55C},  {30, 0xF28C38},
                                 {38, 0xE8463A}};
    constexpr int n = sizeof(stops) / sizeof(stops[0]);
    if (!std::isfinite(c) || c <= stops[0].t) return Hex(stops[0].rgb);
    if (c >= stops[n - 1].t) return Hex(stops[n - 1].rgb);
    for (int i = 0; i < n - 1; i++) {
        if (c <= stops[i + 1].t) {
            float k = (float)((c - stops[i].t) / (stops[i + 1].t - stops[i].t));
            D2D1_COLOR_F a = Hex(stops[i].rgb), b = Hex(stops[i + 1].rgb);
            return Rgba(a.r + (b.r - a.r) * k, a.g + (b.g - a.g) * k,
                        a.b + (b.b - a.b) * k);
        }
    }
    return Hex(stops[n - 1].rgb);
}

// ---------------------------------------------------------------------------
// Air quality index: bands, colours and which scale to show
// ---------------------------------------------------------------------------

struct AqiBand {
    double max;
    const wchar_t* label;
    UINT32 rgb;
};

// European (EEA): 0-20 Good ... 100+ Extremely poor.
static const AqiBand kEuropeanAqi[] = {
    {20, L"Good", 0x50F0E6},      {40, L"Fair", 0x50CCAA},
    {60, L"Moderate", 0xF0E641},  {80, L"Poor", 0xFF5050},
    {100, L"Very poor", 0x960032}, {INFINITY, L"Extremely poor", 0x7D2181},
};

// US (EPA): 0-50 Good ... 301+ Hazardous.
static const AqiBand kUsAqi[] = {
    {50, L"Good", 0x00E400},
    {100, L"Moderate", 0xFFFF00},
    {150, L"Unhealthy for sensitive groups", 0xFF7E00},
    {200, L"Unhealthy", 0xFF0000},
    {300, L"Very unhealthy", 0x8F3F97},
    {INFINITY, L"Hazardous", 0x7E0023},
};

// "Automatic": European for locations in Europe, US everywhere else. The US
// scale is the common default worldwide (aqi.in, IQAir...) and the European one
// tops out at 100+, so outside Europe its numbers look misleadingly low next to
// other apps. Decided from the forecast's time zone.
static bool UseEuropeanAqi(AqiScale setting, const std::string& tz) {
    if (setting != AqiScale::Auto) return setting == AqiScale::European;
    if (tz.rfind("Europe/", 0) == 0) return true;
    // EEA countries/regions whose time zones aren't under "Europe/".
    static const char* const kExtra[] = {
        "Atlantic/Azores",    "Atlantic/Canary", "Atlantic/Faroe",
        "Atlantic/Madeira",   "Atlantic/Reykjavik", "Asia/Famagusta",
        "Asia/Nicosia",
    };
    for (const char* z : kExtra) {
        if (tz == z) return true;
    }
    return false;
}

static const AqiBand& AqiBandFor(bool european, double value) {
    const AqiBand* bands = european ? kEuropeanAqi : kUsAqi;
    for (int i = 0; i < 5; i++) {
        if (value <= bands[i].max) return bands[i];
    }
    return bands[5];
}

// ---------------------------------------------------------------------------
// Flyout layout + drawing. Returns content height in DIPs.
// ---------------------------------------------------------------------------

static float DrawFlyout(Painter& p, float W) {
    const Palette pal = GetFlyoutPalette();
    const float M = 18;
    const WeatherData* d = g_data.get();
    float y = 14;

    // Header: location + refresh/updated.
    std::wstring status;
    if (g_fetching) {
        status = L"Updating…";
    } else if (d) {
        status = L"↻  " +
                 FormatClock(d->fetchedAt.wHour, d->fetchedAt.wMinute);
        if (!g_lastError.empty()) status = L"⚠ Update failed  ↻";
    } else {
        status = L"↻  Retry";
    }
    float statusW = MeasureText(status, g_ff.small) + 8;
    g_f.refreshRect = {W - M - statusW, y, W - M, y + 24};
    std::wstring title =
        d ? d->locationName
          : (g_settings.location.empty() ? L"Weather" : g_settings.location);
    p.Text(title, g_ff.header, M, y, W - M - statusW - 8, y + 24, pal.text);
    p.Text(status, g_ff.small, W - M - statusW, y, W - M, y + 24,
           pal.secondary, DWRITE_TEXT_ALIGNMENT_TRAILING);
    y += 32;

    if (!d) {
        std::wstring msg = g_lastError.empty() ? L"Loading weather…" : g_lastError;
        p.Text(msg, g_ff.body, M, y, W - M, y + 40, pal.secondary);
        y += 52;
        p.Text(L"Weather data by Open-Meteo.com", g_ff.tiny, M, y, W - M,
               y + 16, pal.secondary, DWRITE_TEXT_ALIGNMENT_CENTER);
        return y + 26;
    }

    // Pressure is converted at display time, so a pressure-unit change takes
    // effect without refetching.
    Units units = d->units;
    units.pressure = g_settings.units.pressure;
    const wchar_t* unit = TempSuffix(units);
    const DayItem* today = d->days.empty() ? nullptr : &d->days[0];

    // Hero: big icon, temperature, condition.
    {
        float h = 72;
        p.Icon(d->code, d->isDay, M + 32, y + h / 2, 84, g_ff.emojiHero);
        std::wstring t = Deg(d->temp) + unit;
        float tx = M + 76;
        float tw = MeasureText(t, g_ff.hero);
        p.Text(t, g_ff.hero, tx, y, tx + tw + 4, y + h, pal.text);
        float cx = tx + tw + 16;
        p.Text(ConditionText(d->code, d->isDay), g_ff.cond, cx, y + 8, W - M,
               y + 30, pal.text);
        p.Text(L"Feels like " + Deg(d->feelsLike), g_ff.small, cx, y + 31,
               W - M, y + 48, pal.secondary);
        if (today) {
            p.Text(L"H " + Deg(today->tmax) + L"   L " + Deg(today->tmin),
                   g_ff.small, cx, y + 48, W - M, y + 65, pal.secondary);
        }
        y += h + 12;
    }

    // Details grid + air quality row. Both share one card; each can be hidden
    // in the settings (the card disappears when both are).
    const bool showDetails = g_settings.showDetails;
    const bool showAir = g_settings.showAirQuality;
    if (showDetails || showAir) {
        struct Cell {
            std::wstring label, value;
        };
        std::wstring pressure = FormatPressure(units, d->pressure);
        std::wstring precip =
            today ? FormatPrecip(units, today->precipSum) : L"--";
        double uv = today ? today->uvMax : NAN;
        std::vector<Cell> cells = {
            {L"Wind", FormatWind(units, d->windSpeed) + L" " +
                          Compass(d->windDir)},
            {L"Gusts", FormatWind(units, d->windGusts)},
            {L"Humidity", FormatFixed(d->humidity, 0) + L"%"},
            {L"UV index", FormatFixed(uv, 0) + L"  " + UvCategory(uv)},
            {L"Pressure", pressure},
            {L"Cloud cover", FormatFixed(d->cloudCover, 0) + L"%"},
            {L"Precipitation", precip},
            {L"Sunrise", today ? FormatIsoClock(today->sunrise) : L"--"},
            {L"Sunset", today ? FormatIsoClock(today->sunset) : L"--"},
        };
        const int cols = 3;
        const float cellH = 42, pad = 8;
        const float airH = 42, airGap = 8;  // air row + divider gap above it
        int rows = ((int)cells.size() + cols - 1) / cols;
        float gridH = showDetails ? rows * cellH : 0;
        float airBlockH = showAir ? airH + (showDetails ? airGap : 0) : 0;
        float cardH = gridH + airBlockH + pad * 2;
        p.Fill(M, y, W - M, y + cardH, 8, pal.card);

        if (showDetails) {
            float cw = (W - 2 * M - 2 * 12) / cols;
            for (size_t i = 0; i < cells.size(); i++) {
                int r = (int)i / cols, c = (int)i % cols;
                float cx = M + 12 + c * cw;
                float cy = y + pad + r * cellH;
                p.Text(cells[i].label, g_ff.label, cx, cy + 4, cx + cw - 6,
                       cy + 19, pal.secondary);
                p.Text(cells[i].value, g_ff.value, cx, cy + 19, cx + cw - 6,
                       cy + 37, pal.text);
            }
        }

        if (showAir) {
            float ay = y + pad + gridH;
            if (showDetails) {
                p.Line(M + 12, ay + airGap / 2, W - M - 12, ay + airGap / 2,
                       pal.separator);
                ay += airGap;
            }
            float ax = M + 12, ar = W - M - 12;
            bool european = UseEuropeanAqi(g_settings.aqiScale, d->timezone);
            double value = european ? d->air.europeanAqi : d->air.usAqi;
            p.Text(std::wstring(L"Air quality · ") +
                       (european ? L"European AQI" : L"US AQI"),
                   g_ff.label, ax, ay + 4, ar, ay + 19, pal.secondary);
            if (d->hasAir && std::isfinite(value)) {
                const AqiBand& band = AqiBandFor(european, value);
                float cy = ay + 28;
                p.Circle(ax + 5, cy, 5, Hex(band.rgb));
                std::wstring pm;
                if (std::isfinite(d->air.pm25)) {
                    pm = L"PM2.5 " + FormatFixed(d->air.pm25, 0) + L" µg/m³";
                }
                float pmW = MeasureText(pm, g_ff.label);
                p.Text(pm, g_ff.label, ar - pmW - 2, ay + 19, ar, ay + 37,
                       pal.secondary, DWRITE_TEXT_ALIGNMENT_TRAILING);
                p.Text(FormatFixed(value, 0) + L"  " + band.label, g_ff.value,
                       ax + 16, ay + 19, ar - pmW - 8, ay + 37, pal.text);
            } else {
                p.Text(L"Unavailable", g_ff.value, ax, ay + 19, ar, ay + 37,
                       pal.secondary);
            }
        }
        y += cardH + 16;
    }

    // Hourly (can be hidden). When hidden, clear its hit areas so the mouse
    // wheel and scrollbar handling don't act on a strip that isn't drawn.
    const bool showDaily = g_settings.showDaily && !d->days.empty();
    if (!g_settings.showHourly || d->hours.empty()) {
        g_f.hourMaxScroll = 0;
        g_f.hourView = {};
        g_f.barTrack = {};
        g_f.barThumb = {};
    } else {
        p.Text(L"Next 24 hours", g_ff.section, M, y, W - M, y + 18,
               pal.secondary);
        y += 24;

        // Horizontally scrolling strip: kHourlyColumns visible at a time.
        int n = (int)d->hours.size();
        float viewL = M, viewR = W - M, viewW = viewR - viewL;
        float cw = viewW / kHourlyColumns;
        float contentW = n * cw;
        float maxScroll = std::max(0.0f, contentW - viewW);
        g_f.hourMaxScroll = maxScroll;
        g_f.hourStep = cw;
        g_f.scroll = std::clamp(g_f.scroll, 0.0f, maxScroll);
        g_f.scrollTarget = std::clamp(g_f.scrollTarget, 0.0f, maxScroll);
        const float stripH = 100;
        g_f.hourView = {viewL, y, viewR, y + stripH};

        if (p.rt) {
            D2D1_RECT_F clip = {viewL, y, viewR, y + stripH};
            p.rt->PushAxisAlignedClip(&clip, D2D1_ANTIALIAS_MODE_ALIASED);
        }
        int first = std::max(0, (int)(g_f.scroll / cw));
        int last = std::min(n - 1, (int)((g_f.scroll + viewW) / cw) + 1);
        for (int i = first; i <= last; i++) {
            const HourItem& h = d->hours[i];
            float cx = viewL + i * cw - g_f.scroll;
            SYSTEMTIME st;
            std::wstring label = L"--";
            bool midnight = false;
            if (i == 0) {
                label = L"Now";
            } else if (ParseIsoTime(h.time, st)) {
                midnight = st.wHour == 0;
                label = midnight ? DayName(h.time.substr(0, 10), false)
                                 : FormatHourLabel(st.wHour);
            }
            p.Text(label, midnight ? g_ff.section : g_ff.label, cx, y, cx + cw,
                   y + 16, midnight ? pal.text : pal.secondary,
                   DWRITE_TEXT_ALIGNMENT_CENTER);
            p.Icon(h.code, h.isDay, cx + cw / 2, y + 41, 46, g_ff.emojiMid);
            p.Text(Deg(h.temp), g_ff.value, cx, y + 65, cx + cw, y + 83,
                   pal.text, DWRITE_TEXT_ALIGNMENT_CENTER);
            if (std::isfinite(h.precipProb) && h.precipProb >= 10) {
                p.Text(FormatFixed(h.precipProb, 0) + L"%", g_ff.tiny, cx,
                       y + 83, cx + cw, y + 98, pal.accent,
                       DWRITE_TEXT_ALIGNMENT_CENTER);
            }
        }
        if (p.rt) p.rt->PopAxisAlignedClip();
        y += stripH + 4;

        // Scrollbar: a slim pill that thickens while hovered or dragged.
        g_f.barTrack = {viewL, y, viewR, y + 10};
        if (maxScroll > 0) {
            float thumbW = std::max(28.0f, viewW * viewW / contentW);
            float thumbX = viewL + (viewW - thumbW) * (g_f.scroll / maxScroll);
            g_f.barThumb = {thumbX, y, thumbX + thumbW, y + 10};
            bool active = g_f.barHover || g_f.dragging;
            float th = active ? 6.0f : 3.0f;
            float cy = y + 5;
            if (active) {
                p.Fill(viewL, cy - th / 2, viewR, cy + th / 2, th / 2, pal.track);
            }
            D2D1_COLOR_F thumb = pal.secondary;
            if (!active) thumb.a *= 0.6f;
            p.Fill(thumbX, cy - th / 2, thumbX + thumbW, cy + th / 2, th / 2,
                   thumb);
        } else {
            g_f.barThumb = {};
        }
        y += 14;
        if (showDaily) {  // divider only between two visible sections
            p.Line(M, y, W - M, y, pal.separator);
            y += 14;
        }
    }

    // Daily (can be hidden).
    if (showDaily) {
        p.Text(std::to_wstring(d->days.size()) + L"-day forecast",
               g_ff.section, M, y, W - M, y + 18, pal.secondary);
        y += 24;

        double wmin = INFINITY, wmax = -INFINITY;
        for (const DayItem& di : d->days) {
            if (std::isfinite(di.tmin)) wmin = std::min(wmin, di.tmin);
            if (std::isfinite(di.tmax)) wmax = std::max(wmax, di.tmax);
        }
        if (!(wmax > wmin)) {
            wmin = 0;
            wmax = 1;
        }

        const float rowH = 40;
        const float nameW = 56, iconW = 40, probW = 34, tempW = 38;
        float x = M;
        float iconX = x + nameW;
        float probX = iconX + iconW;
        float minX = probX + probW;
        float barX0 = minX + tempW + 8;
        float barX1 = W - M - tempW - 8;
        float barW = barX1 - barX0;

        auto toC = [&](double t) { return ToCelsius(units, t); };
        auto mapX = [&](double t) {
            return barX0 + (float)((t - wmin) / (wmax - wmin)) * barW;
        };

        ID2D1LinearGradientBrush* grad = nullptr;
        if (p.rt) {
            D2D1_GRADIENT_STOP stops[6];
            for (int i = 0; i < 6; i++) {
                double t = wmin + (wmax - wmin) * i / 5.0;
                stops[i] = {(float)i / 5.0f, TempColor(toC(t))};
            }
            ID2D1GradientStopCollection* coll = nullptr;
            if (SUCCEEDED(p.rt->CreateGradientStopCollection(
                    stops, 6, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, &coll))) {
                D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES props = {
                    D2D1::Point2F(barX0, 0), D2D1::Point2F(barX1, 0)};
                p.rt->CreateLinearGradientBrush(&props, nullptr, coll, &grad);
                coll->Release();
            }
        }

        for (size_t i = 0; i < d->days.size(); i++) {
            const DayItem& di = d->days[i];
            float top = y, bot = y + rowH;
            p.Text(DayName(di.date, i == 0), i == 0 ? g_ff.bodyBold : g_ff.body,
                   x, top, iconX, bot, pal.text);
            p.Icon(di.code, true, iconX + iconW / 2, (top + bot) / 2, 44,
                   g_ff.emojiSmall);
            if (std::isfinite(di.precipProb) && di.precipProb >= 10) {
                p.Text(FormatFixed(di.precipProb, 0) + L"%", g_ff.label, probX,
                       top, probX + probW, bot, pal.accent,
                       DWRITE_TEXT_ALIGNMENT_CENTER);
            }
            p.Text(Deg(di.tmin), g_ff.body, minX, top, minX + tempW, bot,
                   pal.secondary, DWRITE_TEXT_ALIGNMENT_TRAILING);
            p.Text(Deg(di.tmax), g_ff.bodyBold, barX1 + 8, top, W - M, bot,
                   pal.text, DWRITE_TEXT_ALIGNMENT_LEADING);

            float cy = (top + bot) / 2;
            p.Fill(barX0, cy - 2.5f, barX1, cy + 2.5f, 2.5f, pal.track);
            if (std::isfinite(di.tmin) && std::isfinite(di.tmax)) {
                float s0 = mapX(di.tmin), s1 = mapX(di.tmax);
                if (s1 - s0 < 5) {
                    float mid = (s0 + s1) / 2;
                    s0 = mid - 2.5f;
                    s1 = mid + 2.5f;
                }
                p.FillWith(s0, cy - 2.5f, s1, cy + 2.5f, 2.5f, grad);
                if (i == 0 && std::isfinite(d->temp)) {
                    double t = std::clamp(d->temp, wmin, wmax);
                    float mx = mapX(t);
                    p.Circle(mx, cy, 4.5f, pal.bg.a >= 1 ? pal.bg : pal.track);
                    p.Circle(mx, cy, 3.0f, pal.marker);
                }
            }
            y += rowH;
        }
        SafeRelease(grad);
        y += 8;
    }

    p.Text(L"Weather data by Open-Meteo.com", g_ff.tiny, M, y, W - M, y + 16,
           pal.secondary, DWRITE_TEXT_ALIGNMENT_CENTER);
    return y + 26;
}

// ---------------------------------------------------------------------------
// Flyout window
// ---------------------------------------------------------------------------

static void ReleaseFlyoutTarget() {
    g_f.svg.Reset();
    SafeRelease(g_f.rt);
}

static float FlyoutScale() {
    return g_f.dpi / 96.0f;
}

static void ApplyFlyoutBackdrop(HWND h) {
    BOOL dark = !g_w.lightApps;
    DwmSetWindowAttribute(h, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */, &dark,
                          sizeof(dark));
    int corner = 2;  // DWMWCP_ROUND
    DwmSetWindowAttribute(h, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &corner,
                          sizeof(corner));
    if (UseBackdrop()) {
        MARGINS m = {-1, -1, -1, -1};
        DwmExtendFrameIntoClientArea(h, &m);
        int type = g_settings.backdrop == Backdrop::Mica ? 2 : 3;
        DwmSetWindowAttribute(h, 38 /* DWMWA_SYSTEMBACKDROP_TYPE */, &type,
                              sizeof(type));
    } else {
        MARGINS m = {0, 0, 0, 0};
        DwmExtendFrameIntoClientArea(h, &m);
        if (BackdropSupported()) {
            int type = 1;  // DWMSBT_NONE
            DwmSetWindowAttribute(h, 38, &type, sizeof(type));
        }
    }
}

static void UpdateWidget(Widget& w, bool redraw);

static void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd,
                                  LONG idObject, LONG idChild, DWORD, DWORD);

// The system-wide foreground hook (which closes the flyout when another window
// is activated) is only installed while the flyout is open.
static void SetForegroundHook(bool on) {
    if (on && !g_w.hookForeground) {
        g_w.hookForeground = SetWinEventHook(
            EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
            WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    } else if (!on && g_w.hookForeground) {
        UnhookWinEvent(g_w.hookForeground);
        g_w.hookForeground = nullptr;
    }
}

static void HideFlyout() {
    SetForegroundHook(false);
    if (g_hwndFlyout && IsWindowVisible(g_hwndFlyout)) {
        ShowWindow(g_hwndFlyout, SW_HIDE);
        g_f.hiddenAt = GetTickCount64();
        // However the flyout was closed (deactivation, Esc, clicking the
        // widget), drop the "open" highlight on the widget it belonged to.
        if (g_f.anchor) UpdateWidget(*g_f.anchor, true);
    }
}

static void LayoutFlyout() {
    Widget* anchor = g_f.anchor;
    if (!g_hwndFlyout || !anchor || !anchor->hwnd || !anchor->taskbar) return;
    g_f.dpi = anchor->dpi;
    float s = FlyoutScale();
    Painter measure;
    float hDip = DrawFlyout(measure, kFlyoutWidth);
    int w = (int)std::ceil(kFlyoutWidth * s);
    int h = (int)std::ceil(hDip * s);

    RECT tr;
    GetWindowRect(anchor->taskbar, &tr);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(MonitorFromWindow(anchor->taskbar, MONITOR_DEFAULTTOPRIMARY),
                    &mi);
    RECT work = mi.rcWork;
    int gap = (int)std::lround(12 * s);
    h = std::min<int>(h, (work.bottom - work.top) - 2 * gap);

    RECT wr;
    GetWindowRect(anchor->hwnd, &wr);
    int widgetCenter = (wr.left + wr.right) / 2;
    int x = widgetCenter - w / 2;
    x = std::clamp<int>(x, (int)work.left + gap,
                        std::max<int>(work.left + gap, work.right - gap - w));

    bool taskbarAtTop =
        (tr.top + tr.bottom) / 2 < (mi.rcMonitor.top + mi.rcMonitor.bottom) / 2;
    int y = taskbarAtTop ? std::max<int>(tr.bottom, work.top) + gap
                         : std::min<int>(tr.top, work.bottom) - gap - h;

    SetWindowPos(g_hwndFlyout, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE);
    InvalidateRect(g_hwndFlyout, nullptr, FALSE);
}

static void ShowFlyout(Widget* anchor) {
    if (!g_hwndFlyout || !anchor) return;
    g_f.anchor = anchor;
    if (!g_data && !g_fetching) StartFetch();
    LayoutFlyout();
    g_f.shownAt = GetTickCount64();
    SetForegroundHook(true);
    ShowWindow(g_hwndFlyout, SW_SHOW);
    SetForegroundWindow(g_hwndFlyout);
}

static void RenderFlyout() {
    HWND h = g_hwndFlyout;
    RECT rc;
    GetClientRect(h, &rc);
    if (rc.right <= 0 || rc.bottom <= 0) return;

    float dpi = (float)g_f.dpi;
    if (!g_f.rt) {
        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED),
            dpi, dpi);
        D2D1_HWND_RENDER_TARGET_PROPERTIES hprops =
            D2D1::HwndRenderTargetProperties(
                h, D2D1::SizeU(rc.right, rc.bottom));
        if (FAILED(g_d2d->CreateHwndRenderTarget(&props, &hprops, &g_f.rt)))
            return;
    }
    g_f.rt->SetDpi(dpi, dpi);
    D2D1_SIZE_U px = g_f.rt->GetPixelSize();
    if (px.width != (UINT32)rc.right || px.height != (UINT32)rc.bottom) {
        D2D1_SIZE_U sz = D2D1::SizeU(rc.right, rc.bottom);
        g_f.rt->Resize(&sz);
    }

    Painter p;
    p.rt = g_f.rt;
    g_f.svg.Bind(g_f.rt);
    p.svg = &g_f.svg;
    D2D1_COLOR_F c0 = Rgba(0, 0, 0, 0);
    if (FAILED(g_f.rt->CreateSolidColorBrush(&c0, nullptr, &p.brush))) return;

    float W = rc.right / FlyoutScale();
    float H = rc.bottom / FlyoutScale();
    Palette pal = GetFlyoutPalette();

    g_f.rt->BeginDraw();
    g_f.rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    g_f.rt->Clear(&c0);
    p.brush->SetColor(&pal.bg);
    D2D1_RECT_F all = {0, 0, W, H};
    g_f.rt->FillRectangle(&all, p.brush);
    DrawFlyout(p, W);
    HRESULT hr = g_f.rt->EndDraw();
    p.brush->Release();
    if (hr == (HRESULT)D2DERR_RECREATE_TARGET) ReleaseFlyoutTarget();
}

static bool InRect(const D2D1_RECT_F& r, float x, float y) {
    return x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
}

// Cursor position in flyout DIPs.
static D2D1_POINT_2F CursorDip(HWND h) {
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(h, &pt);
    float s = FlyoutScale();
    return D2D1::Point2F(pt.x / s, pt.y / s);
}

static bool PointInRefresh(HWND h) {
    D2D1_POINT_2F p = CursorDip(h);
    return InRect(g_f.refreshRect, p.x, p.y);
}

constexpr UINT_PTR TIMER_SCROLL_ANIM = 1;

static void ScrollHoursTo(HWND h, float target, bool animate) {
    g_f.scrollTarget = std::clamp(target, 0.0f, g_f.hourMaxScroll);
    if (!animate) {
        g_f.scroll = g_f.scrollTarget;
        KillTimer(h, TIMER_SCROLL_ANIM);
        InvalidateRect(h, nullptr, FALSE);
        return;
    }
    SetTimer(h, TIMER_SCROLL_ANIM, 10, nullptr);
}

static void StepScrollAnimation(HWND h) {
    float diff = g_f.scrollTarget - g_f.scroll;
    if (std::fabs(diff) < 0.5f) {
        g_f.scroll = g_f.scrollTarget;
        KillTimer(h, TIMER_SCROLL_ANIM);
    } else {
        g_f.scroll += diff * 0.25f;  // ease out
    }
    InvalidateRect(h, nullptr, FALSE);
}

static void OnWheel(HWND h, int delta) {
    if (g_f.hourMaxScroll <= 0) return;
    // One notch scrolls two hours; touchpads send smaller deltas.
    float step = g_f.hourStep * 2.0f * (float)delta / WHEEL_DELTA;
    ScrollHoursTo(h, g_f.scrollTarget + step, true);
}

static void SetBarHover(HWND h, bool hover) {
    if (g_f.barHover == hover) return;
    g_f.barHover = hover;
    InvalidateRect(h, nullptr, FALSE);
}

static LRESULT CALLBACK FlyoutProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE) HideFlyout();
            return 0;
        case WM_SHOWWINDOW:
            if (wp) {
                g_f.barHover = false;
                g_f.dragging = false;
                ScrollHoursTo(h, 0, false);
            }
            break;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(h, &ps);
            RenderFlyout();
            EndPaint(h, &ps);
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_SIZE:
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        case WM_TIMER:
            if (wp == TIMER_SCROLL_ANIM) StepScrollAnimation(h);
            return 0;
        case WM_MOUSEWHEEL:
            // Wheel down moves forward in time.
            OnWheel(h, -GET_WHEEL_DELTA_WPARAM(wp));
            return 0;
        case WM_MOUSEHWHEEL:
            OnWheel(h, GET_WHEEL_DELTA_WPARAM(wp));
            return 0;
        case WM_MOUSEMOVE: {
            D2D1_POINT_2F p = CursorDip(h);
            if (g_f.dragging) {
                const D2D1_RECT_F& t = g_f.barTrack;
                float thumbW = g_f.barThumb.right - g_f.barThumb.left;
                float range = (t.right - t.left) - thumbW;
                if (range > 0) {
                    float dx = p.x - g_f.dragStartX;
                    ScrollHoursTo(h,
                                  g_f.dragStartScroll + dx / range * g_f.hourMaxScroll,
                                  false);
                }
                return 0;
            }
            // Hover zone is a little taller than the bar itself.
            D2D1_RECT_F zone = g_f.barTrack;
            zone.top -= 4;
            zone.bottom += 4;
            SetBarHover(h, g_f.hourMaxScroll > 0 &&
                               (InRect(zone, p.x, p.y) || InRect(g_f.hourView, p.x, p.y)));
            TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, h, 0};
            TrackMouseEvent(&tme);
            return 0;
        }
        case WM_MOUSELEAVE:
            if (!g_f.dragging) SetBarHover(h, false);
            return 0;
        case WM_LBUTTONDOWN: {
            D2D1_POINT_2F p = CursorDip(h);
            D2D1_RECT_F zone = g_f.barTrack;
            zone.top -= 4;
            zone.bottom += 4;
            if (g_f.hourMaxScroll > 0 && InRect(zone, p.x, p.y)) {
                if (p.x >= g_f.barThumb.left && p.x <= g_f.barThumb.right) {
                    g_f.dragging = true;
                    g_f.dragStartX = p.x;
                    g_f.dragStartScroll = g_f.scroll;
                    SetCapture(h);
                } else {
                    // Click on the track pages by one view width.
                    float page = (g_f.hourView.right - g_f.hourView.left);
                    ScrollHoursTo(h,
                                  g_f.scrollTarget +
                                      (p.x < g_f.barThumb.left ? -page : page),
                                  true);
                }
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        }
        case WM_LBUTTONUP:
            if (g_f.dragging) {
                g_f.dragging = false;
                ReleaseCapture();
                InvalidateRect(h, nullptr, FALSE);
                return 0;
            }
            if (PointInRefresh(h) && !g_fetching) {
                StartFetch();
                LayoutFlyout();
            }
            return 0;
        case WM_CAPTURECHANGED:
            g_f.dragging = false;
            return 0;
        case WM_SETCURSOR:
            if (LOWORD(lp) == HTCLIENT) {
                SetCursor(LoadCursor(nullptr,
                                     PointInRefresh(h) ? IDC_HAND : IDC_ARROW));
                return TRUE;
            }
            break;
        case WM_KEYDOWN:
            if (wp == VK_ESCAPE) {
                HideFlyout();
            } else if (wp == VK_RIGHT) {
                ScrollHoursTo(h, g_f.scrollTarget + g_f.hourStep * 2, true);
            } else if (wp == VK_LEFT) {
                ScrollHoursTo(h, g_f.scrollTarget - g_f.hourStep * 2, true);
            }
            return 0;
        case WM_DPICHANGED:
            return 0;  // We size ourselves from the taskbar DPI.
        case WM_DESTROY:
            KillTimer(h, TIMER_SCROLL_ANIM);
            ReleaseFlyoutTarget();
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

// ---------------------------------------------------------------------------
// Taskbar widgets
//
// Each widget is a layered *child* window of a taskbar (Shell_TrayWnd, plus
// Shell_SecondaryTrayWnd on other monitors when enabled). A separate top-level
// window can't reliably stay above the taskbar (the taskbar re-asserts its
// z-order on every foreground change), but a child is always drawn on top of
// its parent and moves / hides together with it.
// ---------------------------------------------------------------------------

struct WidgetContent {
    int code = -1;  // -1: no data yet (thermometer)
    bool isDay = true;
    std::wstring temp, cond;
    float width = 0;  // DIPs
};

// SVG viewport for the taskbar icon (the artwork is ~78% of its width).
static float WidgetIconSize() {
    return g_settings.fontSize * 3.4f;
}

static WidgetContent GetWidgetContent() {
    WidgetContent c;
    const WeatherData* d = g_data.get();
    if (d) {
        c.code = d->code;
        c.isDay = d->isDay;
        c.temp = Deg(d->temp) + TempSuffix(d->units);
        c.cond = ConditionText(d->code, d->isDay);
    } else {
        c.temp = L"--°";
        c.cond = g_lastError.empty() ? L"Loading…" : L"Unavailable";
    }
    float fs = (float)g_settings.fontSize;
    float iconW = WidgetIconSize() * 0.78f;
    float textW = MeasureText(c.temp, g_wf.temp);
    if (g_settings.showCondition)
        textW = std::max(textW, std::min(MeasureText(c.cond, g_wf.cond), fs * 12));
    c.width = 4 + iconW + 4 + std::ceil(textW) + 10;
    return c;
}

static bool EnsureWidgetSurface(Widget& w, int pw, int ph) {
    if (!w.memDC) {
        w.memDC = CreateCompatibleDC(nullptr);
        if (!w.memDC) return false;
    }
    if (w.dib && w.dibW == pw && w.dibH == ph) return true;
    if (w.dib) {
        SelectObject(w.memDC, w.oldBitmap);
        DeleteObject(w.dib);
        w.dib = nullptr;
    }
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = pw;
    bi.bmiHeader.biHeight = -ph;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    w.dib = CreateDIBSection(w.memDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!w.dib) return false;
    w.oldBitmap = SelectObject(w.memDC, w.dib);
    w.dibW = pw;
    w.dibH = ph;
    return true;
}

static void ReleaseWidgetSurface(Widget& w) {
    w.svg.Reset();
    SafeRelease(w.rt);
    if (w.dib) {
        SelectObject(w.memDC, w.oldBitmap);
        DeleteObject(w.dib);
        w.dib = nullptr;
    }
    if (w.memDC) {
        DeleteDC(w.memDC);
        w.memDC = nullptr;
    }
    w.dibW = w.dibH = 0;
}

static bool FlyoutVisibleFor(const Widget& w) {
    return g_hwndFlyout && IsWindowVisible(g_hwndFlyout) && g_f.anchor == &w;
}

static void RenderWidget(Widget& w, const WidgetContent& c) {
    int pw = w.wpx, ph = w.hpx;
    if (!w.hwnd || pw <= 0 || ph <= 0 || !EnsureWidgetSurface(w, pw, ph)) return;

    float dpi = (float)w.dpi;
    if (!w.rt) {
        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED),
            dpi, dpi);
        if (FAILED(g_d2d->CreateDCRenderTarget(&props, &w.rt))) return;
    }
    RECT rc = {0, 0, pw, ph};
    if (FAILED(w.rt->BindDC(w.memDC, &rc))) return;
    w.rt->SetDpi(dpi, dpi);

    Painter p;
    p.rt = w.rt;
    w.svg.Bind(w.rt);
    p.svg = &w.svg;
    D2D1_COLOR_F c0 = Rgba(0, 0, 0, 0);
    if (FAILED(w.rt->CreateSolidColorBrush(&c0, nullptr, &p.brush))) return;

    float s = w.dpi / 96.0f;
    float W = pw / s, H = ph / s;
    bool light = g_w.lightTaskbar;
    D2D1_COLOR_F text = light ? Hex(0x1A1A1A) : Hex(0xFFFFFF);
    D2D1_COLOR_F secondary = light ? Rgba(0, 0, 0, 0.66f) : Rgba(1, 1, 1, 0.78f);

    w.rt->BeginDraw();
    w.rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    w.rt->Clear(&c0);
    // Nearly-invisible fill so the whole rect receives mouse input.
    p.Fill(0, 0, W, H, 0, Rgba(0, 0, 0, 2.0f / 255.0f));
    if (w.hover || FlyoutVisibleFor(w)) {
        p.Fill(2, 4, W - 2, H - 4, 4,
               light ? Rgba(0, 0, 0, 0.06f) : Rgba(1, 1, 1, 0.08f));
    }

    float fs = (float)g_settings.fontSize;
    float iconSize = std::min(WidgetIconSize(), H);
    float iconW = WidgetIconSize() * 0.78f;
    float x = 4;
    p.Icon(c.code, c.isDay, x + iconW / 2, H / 2, iconSize, g_wf.icon);
    x += iconW + 4;
    if (g_settings.showCondition) {
        float lh = fs * 1.4f;
        float top = (H - 2 * lh) / 2;
        p.Text(c.temp, g_wf.temp, x, top, W - 6, top + lh, text);
        p.Text(c.cond, g_wf.cond, x, top + lh, W - 6, top + 2 * lh, secondary);
    } else {
        p.Text(c.temp, g_wf.temp, x, 0, W - 6, H, text);
    }

    HRESULT hr = w.rt->EndDraw();
    p.brush->Release();
    if (hr == (HRESULT)D2DERR_RECREATE_TARGET) {
        w.svg.Reset();
        SafeRelease(w.rt);
        return;
    }
    if (FAILED(hr)) {
        Wh_Log(L"Widget EndDraw failed: 0x%08X", (unsigned)hr);
        return;
    }
    GdiFlush();

    // Position is managed with SetWindowPos (parent client coordinates).
    SIZE size = {pw, ph};
    POINT src = {0, 0};
    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    if (!UpdateLayeredWindow(w.hwnd, nullptr, nullptr, &size, w.memDC, &src, 0,
                             &blend, ULW_ALPHA)) {
        Wh_Log(L"UpdateLayeredWindow failed: %u", GetLastError());
    }
}

static void HideWidget(Widget& w) {
    if (w.hwnd && w.visible) ShowWindow(w.hwnd, SW_HIDE);
    w.visible = false;
    if (g_f.anchor == &w) HideFlyout();
}

static void DestroyWidget(Widget& w) {
    if (g_f.anchor == &w) {
        HideFlyout();
        g_f.anchor = nullptr;
    }
    if (w.hwnd) {
        HWND h = w.hwnd;
        w.hwnd = nullptr;
        SetWindowLongPtrW(h, GWLP_USERDATA, 0);
        DestroyWindow(h);
    }
    ReleaseWidgetSurface(w);
}

static void DestroyAllWidgets() {
    for (auto& w : g_widgets) DestroyWidget(*w);
    g_widgets.clear();
}

static void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd,
                                  LONG idObject, LONG idChild, DWORD, DWORD);

static void InstallTaskbarHooks(HWND tb) {
    if (g_w.hookLocation) return;
    DWORD pid = 0;
    GetWindowThreadProcessId(tb, &pid);
    g_w.hookLocation = SetWinEventHook(
        EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
        WinEventProc, pid, 0, WINEVENT_OUTOFCONTEXT);
    g_w.hookShowHide =
        SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_HIDE, nullptr,
                        WinEventProc, pid, 0, WINEVENT_OUTOFCONTEXT);
}

static void UnhookAll() {
    HWINEVENTHOOK* hooks[] = {&g_w.hookLocation, &g_w.hookShowHide,
                              &g_w.hookForeground};
    for (auto h : hooks) {
        if (*h) {
            UnhookWinEvent(*h);
            *h = nullptr;
        }
    }
}

// Taskbars in this process: the primary one first, then (optionally) the
// secondary monitors' taskbars.
static std::vector<HWND> FindOurTaskbars() {
    std::vector<HWND> result;
    DWORD self = GetCurrentProcessId();
    auto add = [&](const wchar_t* cls) {
        HWND h = nullptr;
        while ((h = FindWindowExW(nullptr, h, cls, nullptr))) {
            DWORD pid = 0;
            GetWindowThreadProcessId(h, &pid);
            if (pid == self) result.push_back(h);
        }
    };
    add(L"Shell_TrayWnd");
    if (!result.empty() && g_settings.allMonitors) add(L"Shell_SecondaryTrayWnd");
    return result;
}

static Widget* CreateWidget(HWND tb) {
    auto w = std::make_unique<Widget>();
    w->taskbar = tb;
    w->hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_NOACTIVATE, kWidgetClass,
                              L"Weather", WS_CHILD | WS_CLIPSIBLINGS, 0, 0, 0, 0,
                              tb, nullptr, g_module, w.get());
    if (!w->hwnd) {
        Wh_Log(L"Failed to create widget window: %u", GetLastError());
        return nullptr;
    }
    g_widgets.push_back(std::move(w));
    return g_widgets.back().get();
}

// Creates / removes widgets so there's exactly one per wanted taskbar.
static void SyncWidgets() {
    std::vector<HWND> taskbars = FindOurTaskbars();

    for (auto it = g_widgets.begin(); it != g_widgets.end();) {
        Widget& w = **it;
        bool keep = w.hwnd && IsWindow(w.taskbar) &&
                    std::find(taskbars.begin(), taskbars.end(), w.taskbar) !=
                        taskbars.end();
        if (keep) {
            ++it;
        } else {
            DestroyWidget(w);
            it = g_widgets.erase(it);
        }
    }

    for (HWND tb : taskbars) {
        bool exists = std::any_of(g_widgets.begin(), g_widgets.end(),
                                  [&](auto& w) { return w->taskbar == tb; });
        if (!exists) CreateWidget(tb);
    }

    if (!g_widgets.empty()) {
        InstallTaskbarHooks(g_widgets.front()->taskbar);
        if (!g_fetchStarted) {
            g_fetchStarted = true;
            StartFetch();
            ResetRefreshTimer();
        }
    }
}

// Width (in the given taskbar's pixels) taken up by the tray at the right end
// of a taskbar: chevron, tray icons and clock. The primary taskbar still has
// a TrayNotifyWnd that Windows 11 keeps sized to the XAML tray; secondary
// taskbars have no such window, so reuse the primary tray's width, scaled for
// that monitor's DPI.
static int TrayReserve(const Widget& w) {
    HWND primary = nullptr;
    for (auto& other : g_widgets) {
        wchar_t cls[32] = {};
        GetClassNameW(other->taskbar, cls, 32);
        if (wcscmp(cls, L"Shell_TrayWnd") == 0) {
            primary = other->taskbar;
            break;
        }
    }
    if (!primary) return 0;
    HWND tray = FindWindowExW(primary, nullptr, L"TrayNotifyWnd", nullptr);
    if (!tray || !IsWindowVisible(tray)) return 0;
    RECT tbr, trr;
    GetWindowRect(primary, &tbr);
    GetWindowRect(tray, &trr);
    int width = std::max<int>(0, tbr.right - trr.left);
    if (w.taskbar != primary) {
        UINT pd = GetDpiForWindow(primary), sd = GetDpiForWindow(w.taskbar);
        if (pd && sd && pd != sd) width = MulDiv(width, sd, pd);
    }
    return width;
}

// 1-based position of the taskbar's monitor, counting monitors left to right
// (top to bottom for monitors stacked at the same x).
// A named CALLBACK function rather than a lambda: lambdas can't convert to
// the __stdcall MONITORENUMPROC in 32-bit builds.
static BOOL CALLBACK CollectMonitorRect(HMONITOR, HDC, LPRECT rc, LPARAM lp) {
    reinterpret_cast<std::vector<RECT>*>(lp)->push_back(*rc);
    return TRUE;
}

static int MonitorNumber(HWND taskbar) {
    std::vector<RECT> rects;
    EnumDisplayMonitors(nullptr, nullptr, CollectMonitorRect,
                        reinterpret_cast<LPARAM>(&rects));
    std::sort(rects.begin(), rects.end(), [](const RECT& a, const RECT& b) {
        return a.left != b.left ? a.left < b.left : a.top < b.top;
    });
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST), &mi))
        return 0;
    for (size_t i = 0; i < rects.size(); i++) {
        if (EqualRect(&rects[i], &mi.rcMonitor)) return (int)i + 1;
    }
    return 0;
}

// Offset (DIPs) for a taskbar: its per-monitor override, or the global one.
static int OffsetFor(HWND taskbar) {
    if (!g_settings.monitorOffsets.empty()) {
        int n = MonitorNumber(taskbar);
        for (const auto& [monitor, offset] : g_settings.monitorOffsets) {
            if (monitor == n) return offset;
        }
    }
    return g_settings.offset;
}

static void UpdateWidget(Widget& w, bool redraw) {
    HWND tb = w.taskbar;
    if (!tb || !w.hwnd) return;

    RECT cr;
    GetClientRect(tb, &cr);
    int thick = cr.bottom - cr.top;
    if (thick <= 0 || (cr.right - cr.left) < thick) {
        HideWidget(w);  // Vertical taskbars aren't supported.
        return;
    }

    UINT dpi = GetDpiForWindow(tb);
    if (!dpi) dpi = 96;
    if (dpi != w.dpi || thick != w.hpx || w.wpx <= 0) redraw = true;
    w.dpi = dpi;
    float s = dpi / 96.0f;

    WidgetContent content;
    int wpx = w.wpx;
    if (redraw) {
        content = GetWidgetContent();
        wpx = (int)std::ceil(content.width * s);
    }

    int off = (int)std::lround(OffsetFor(w.taskbar) * s);
    int x = off;
    if (g_settings.alignRight) {
        // Sit just left of the system tray rather than on top of it.
        x = cr.right - TrayReserve(w) - off - wpx;
    }
    int y = 0;

    bool moved = x != w.x || y != w.y;
    w.x = x;
    w.y = y;
    w.wpx = wpx;
    w.hpx = thick;

    if (redraw) RenderWidget(w, content);

    // Keep the widget at the top of the taskbar's children (above the XAML
    // content bridge), and positioned.
    bool onTop = GetWindow(tb, GW_CHILD) == w.hwnd;
    if (moved || !onTop) {
        SetWindowPos(w.hwnd, HWND_TOP, x, y, 0, 0, SWP_NOSIZE | SWP_NOACTIVATE);
    }

    if (!w.visible) {
        ShowWindow(w.hwnd, SW_SHOWNA);
        w.visible = true;
    }
}

static void UpdateAll(bool redraw) {
    SyncWidgets();
    for (auto& w : g_widgets) UpdateWidget(*w, redraw);
}

static void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd,
                                  LONG idObject, LONG idChild, DWORD, DWORD) {
    if (event == EVENT_SYSTEM_FOREGROUND) {
        if (g_hwndFlyout && hwnd != g_hwndFlyout &&
            IsWindowVisible(g_hwndFlyout) &&
            GetTickCount64() - g_f.shownAt > 300) {
            Widget* anchor = g_f.anchor;
            HideFlyout();
            if (anchor) UpdateWidget(*anchor, true);
        }
        return;
    }
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF) return;
    for (auto& w : g_widgets) {
        if (w->taskbar == hwnd) {
            UpdateWidget(*w, false);
            break;
        }
    }
}

static void ToggleFlyout(Widget& w) {
    bool visible = g_hwndFlyout && IsWindowVisible(g_hwndFlyout);
    Widget* previous = g_f.anchor;
    if (visible && previous == &w) {
        HideFlyout();
    } else if (visible || GetTickCount64() - g_f.hiddenAt > 250) {
        ShowFlyout(&w);
    }
    if (previous && previous != &w) UpdateWidget(*previous, true);
    UpdateWidget(w, true);
}

static void ShowContextMenu(Widget& w) {
    HWND owner = g_hwndCtl;
    HMENU menu = CreatePopupMenu();
    AppendMenuW(menu, MF_STRING, 1, L"Refresh now");
    AppendMenuW(menu, MF_STRING, 2, L"Show forecast");
    POINT pt;
    GetCursorPos(&pt);
    SetForegroundWindow(owner);
    int cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_BOTTOMALIGN,
                             pt.x, pt.y, 0, owner, nullptr);
    PostMessage(owner, WM_NULL, 0, 0);
    DestroyMenu(menu);
    if (cmd == 1) {
        StartFetch();
        UpdateAll(true);
    } else if (cmd == 2) {
        ShowFlyout(&w);
        UpdateAll(true);
    }
}

static void OnDataArrived() {
    JoinThread(g_fetchThread);
    std::unique_ptr<FetchResult> r;
    {
        std::lock_guard<std::mutex> lock(g_pendingMutex);
        r = std::move(g_pending);
    }
    g_fetching = false;
    HWND ctl = g_hwndCtl;
    if (r && r->ok) {
        g_data = r->data;
        g_lastError.clear();
        g_retryMinutes = 0;
        g_errorPermanent = false;
        KillTimer(ctl, TIMER_RETRY);
    } else {
        g_lastError = r ? r->error : L"Unknown error";
        Wh_Log(L"Weather fetch failed: %s", g_lastError.c_str());
        g_errorPermanent = r && r->permanent;
        if (g_errorPermanent) {
            // Retrying can't help; the next settings change, manual refresh
            // or flyout open tries again.
            g_retryMinutes = 0;
            KillTimer(ctl, TIMER_RETRY);
        } else {
            // Back off: 1, 2, 4... minutes, up to the refresh interval.
            g_retryMinutes =
                g_retryMinutes
                    ? std::min(g_retryMinutes * 2, g_settings.refreshMinutes)
                    : 1;
            SetTimer(ctl, TIMER_RETRY, g_retryMinutes * 60 * 1000, nullptr);
        }
    }
    if (g_fetchQueued) StartFetch();

    UpdateAll(true);
    if (g_hwndFlyout && IsWindowVisible(g_hwndFlyout)) LayoutFlyout();
}

static void OnSettingsChanged() {
    Settings old = g_settings;
    g_settings = LoadSettings();
    CreateWidgetFonts();
    if (g_hwndFlyout) {
        ApplyFlyoutBackdrop(g_hwndFlyout);
        ReleaseFlyoutTarget();
    }
    bool refetch = old.location != g_settings.location ||
                   old.latitude != g_settings.latitude ||
                   old.longitude != g_settings.longitude ||
                   !old.units.SameApiUnits(g_settings.units) ||
                   (g_settings.showAirQuality && !old.showAirQuality);
    if (refetch && g_fetchStarted) StartFetch();
    ResetRefreshTimer();
    UpdateAll(true);
    if (g_hwndFlyout && IsWindowVisible(g_hwndFlyout)) LayoutFlyout();
}

// Window procedure for the taskbar children (input + hover only).
static LRESULT CALLBACK WidgetProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCCREATE) {
        auto cs = reinterpret_cast<CREATESTRUCTW*>(lp);
        SetWindowLongPtrW(h, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
    }
    Widget* w = reinterpret_cast<Widget*>(GetWindowLongPtrW(h, GWLP_USERDATA));
    if (!w) return DefWindowProcW(h, msg, wp, lp);

    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE:
            if (!w->hover) {
                w->hover = true;
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, h, 0};
                TrackMouseEvent(&tme);
                UpdateWidget(*w, true);
            }
            return 0;
        case WM_MOUSELEAVE:
            w->hover = false;
            UpdateWidget(*w, true);
            return 0;
        case WM_LBUTTONUP:
            ToggleFlyout(*w);
            return 0;
        case WM_RBUTTONUP:
            ShowContextMenu(*w);
            return 0;
        case WM_DESTROY:
            // Destroyed by us, or together with its taskbar (e.g. a monitor
            // was disconnected); SyncWidgets cleans up on the next tick.
            w->hwnd = nullptr;
            w->visible = false;
            if (g_f.anchor == w) HideFlyout();
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

// Window procedure for the hidden controller window (timers, broadcasts,
// cross-thread messages).
static LRESULT CALLBACK ControllerProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    // The mod's own messages (registered, so no broadcast from another
    // program can collide with them).
    if (msg == g_msgData) {
        OnDataArrived();
        return 0;
    }
    if (msg == g_msgSettings) {
        OnSettingsChanged();
        return 0;
    }
    if (msg == g_msgExit) {
        DestroyWindow(h);
        return 0;
    }
    switch (msg) {
        case WM_TIMER:
            switch (wp) {
                case TIMER_POSITION:
                    UpdateAll(false);
                    break;
                case TIMER_REFRESH:
                    if (!g_errorPermanent) StartFetch();
                    break;
                case TIMER_RETRY:
                    KillTimer(h, wp);
                    StartFetch();
                    break;
                case TIMER_RESUME:
                    KillTimer(h, wp);
                    if (!g_errorPermanent) StartFetch();
                    break;
            }
            return 0;
        case WM_SETTINGCHANGE:
        case WM_THEMECHANGED:
        case WM_DWMCOLORIZATIONCOLORCHANGED: {
            bool lt = g_w.lightTaskbar, la = g_w.lightApps;
            ReadTheme();
            if ((lt != g_w.lightTaskbar || la != g_w.lightApps) && g_hwndFlyout) {
                ApplyFlyoutBackdrop(g_hwndFlyout);
                InvalidateRect(g_hwndFlyout, nullptr, FALSE);
            }
            UpdateAll(true);
            break;
        }
        case WM_DISPLAYCHANGE:
            UpdateAll(true);
            break;
        case WM_POWERBROADCAST:
            if (wp == PBT_APMRESUMEAUTOMATIC && g_fetchStarted)
                SetTimer(h, TIMER_RESUME, 8000, nullptr);
            return TRUE;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

// ---------------------------------------------------------------------------
// UI thread
// ---------------------------------------------------------------------------

static void UiThread() {
    g_windowsBuild = GetWindowsBuild();
    g_settings = LoadSettings();
    ReadTheme();

    bool ok =
        SUCCEEDED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                    __uuidof(ID2D1Factory), nullptr,
                                    reinterpret_cast<void**>(&g_d2d))) &&
        SUCCEEDED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,
                                      __uuidof(IDWriteFactory),
                                      reinterpret_cast<IUnknown**>(&g_dwrite)));
    if (!ok) {
        Wh_Log(L"Failed to create Direct2D/DirectWrite factories");
        SetEvent(g_readyEvent);
        SafeRelease(g_d2d);
        SafeRelease(g_dwrite);
        return;
    }
    if (FontExists(L"Segoe UI Variable Text")) {
        g_fontText = L"Segoe UI Variable Text";
        g_fontDisplay = FontExists(L"Segoe UI Variable Display")
                            ? L"Segoe UI Variable Display"
                            : g_fontText;
    }
    CreateWidgetFonts();
    CreateFlyoutFonts();

    WNDCLASSEXW cc{};
    cc.cbSize = sizeof(cc);
    cc.lpfnWndProc = ControllerProc;
    cc.hInstance = g_module;
    cc.lpszClassName = kControllerClass;
    RegisterClassExW(&cc);

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WidgetProc;
    wc.hInstance = g_module;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = kWidgetClass;
    RegisterClassExW(&wc);

    WNDCLASSEXW fc{};
    fc.cbSize = sizeof(fc);
    fc.style = CS_HREDRAW | CS_VREDRAW;
    fc.lpfnWndProc = FlyoutProc;
    fc.hInstance = g_module;
    fc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    fc.lpszClassName = kFlyoutClass;
    RegisterClassExW(&fc);

    // Hidden top-level window: receives broadcasts (theme, power) that a
    // message-only window wouldn't.
    HWND ctl = CreateWindowExW(WS_EX_TOOLWINDOW, kControllerClass, L"Weather",
                               WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, g_module,
                               nullptr);
    g_hwndFlyout = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
                                   kFlyoutClass, L"Weather", WS_POPUP, 0, 0, 0,
                                   0, nullptr, nullptr, g_module, nullptr);
    if (g_hwndFlyout) ApplyFlyoutBackdrop(g_hwndFlyout);

    g_hwndCtl = ctl;
    SetEvent(g_readyEvent);

    if (ctl) {
        SetTimer(ctl, TIMER_POSITION, 1000, nullptr);
        UpdateAll(true);

        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    // Cleanup. Destroy the taskbar child first so the taskbar never waits on
    // this thread while we join the fetch thread.
    g_exiting = true;
    g_hwndCtl = nullptr;
    UnhookAll();
    DestroyAllWidgets();
    if (g_hwndFlyout) {
        DestroyWindow(g_hwndFlyout);
        g_hwndFlyout = nullptr;
    }
    JoinThread(g_fetchThread);

    ReleaseFlyoutTarget();
    ReleaseWidgetFonts();
    ReleaseFlyoutFonts();
    SafeRelease(g_dwrite);
    SafeRelease(g_d2d);
    g_data.reset();
    g_pending.reset();

    UnregisterClassW(kWidgetClass, g_module);
    UnregisterClassW(kFlyoutClass, g_module);
    UnregisterClassW(kControllerClass, g_module);
}

static DWORD WINAPI UiThreadProc(LPVOID) {
    UiThread();
    return 0;
}

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    Wh_Log(L"Init");
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&Wh_ModInit), &g_module);
    g_exiting = false;
    g_msgData = RegisterWindowMessageW(L"WindhawkTaskbarWeatherOpenMeteo_Data");
    g_msgSettings =
        RegisterWindowMessageW(L"WindhawkTaskbarWeatherOpenMeteo_Settings");
    g_msgExit = RegisterWindowMessageW(L"WindhawkTaskbarWeatherOpenMeteo_Exit");
    if (!g_msgData || !g_msgSettings || !g_msgExit) {
        Wh_Log(L"RegisterWindowMessage failed: %u", GetLastError());
        return FALSE;
    }
    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_uiThread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, nullptr);
    if (!g_uiThread) {
        Wh_Log(L"Failed to start UI thread: %u", GetLastError());
        if (g_readyEvent) {
            CloseHandle(g_readyEvent);
            g_readyEvent = nullptr;
        }
        return FALSE;
    }
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");
    // No timeout: UiThread sets the event on every path, after assigning
    // g_hwndCtl. Giving up early would leave no window to post the exit to,
    // and JoinThread below would then wait forever.
    if (g_readyEvent) WaitForSingleObject(g_readyEvent, INFINITE);
    HWND h = g_hwndCtl;
    if (h) PostMessage(h, g_msgExit, 0, 0);
    JoinThread(g_uiThread);
    if (g_readyEvent) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Settings changed");
    HWND h = g_hwndCtl;
    if (h) PostMessage(h, g_msgSettings, 0, 0);
}

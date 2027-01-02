// ==WindhawkMod==
// @id              concentrico-timer
// @name            Concêntrico - Analog Timer Widget
// @description     An analog countdown timer on the desktop with a painted sector and three dial types
// @version         1.2.0
// @author          gutenbar
// @github          https://github.com/gutenbar
// @include         windhawk.exe
// @compilerOptions -lgdiplus -lgdi32 -luser32 -lwinmm -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Analog Timer Widget

![The three dial types](https://i.imgur.com/v42ZbYF.png)

A round, analog countdown timer that lives on your desktop. The area between
the zero mark (12 o'clock) and the hand is painted with a color of your choice.
Up to two timers can run in parallel.

## Dial types

* **Type 1 - Single hand:** the whole circle is the time you set. The scale is
  divided into days, hours, minutes and seconds (whichever fit the set time),
  like a clock face where the big divisions are the larger units.

  ![Dial type 1](https://i.imgur.com/VUxpWOh.png)

* **Type 2 - Concentric rings:** up to four rings (seconds inside, then
  minutes, hours and days outside), each with its own scale, painted area and
  hand. Seconds and minutes go to 60. The hours ring is a 12 h dial when the
  hours left over after the whole days are 12 or less (e.g. under 12 h,
  or 24-36 h), otherwise a 24 h dial. The days ring goes up to the number of
  whole days in the set time. The thin outermost ring shows the overall
  progress.

  ![Dial type 2](https://i.imgur.com/240DEpG.png)

* **Type 3 - Sub-dials:** the same scales as equal sub-dials placed inside a
  larger dial, like a multi-display watch. The thin outer ring shows the
  overall progress.

  ![Dial type 3](https://i.imgur.com/4Rvdh21.png)

## Using the widget

| Action | Result |
|---|---|
| Left click | Start / pause / resume (dismisses the alarm when time is up) |
| Double click | Reset to the set time |
| Mouse wheel (while stopped) | Increase / decrease the set time |
| Drag | Move the widget (the position is remembered) |
| Right click | Menu: Start/Pause, Reset, **Set time...**, presets, second timer, sound test |

## Setting the time

Right click the widget and choose **Set time...** to type any time, e.g.
`7m`, `28m`, `1d12h`, `2h20m`, `1:30:00`. You can also pick a preset, or set
the default time in the mod settings. Accepted formats:

* `25:00` (mm:ss), `1:30:00` (h:mm:ss), `2:00:00:00` (d:hh:mm:ss)
* `90s`, `25m`, `1h30m`, `2d 4h`, `1h30` (a number without a unit = minutes)

## Two timers

Right click and choose **Open second timer**. Each timer has its own time,
position, state and (in the settings) its own default time and color. Close
it again with **Close this timer** on the second timer's menu.

## Alarm sound

Choose any sound file (WAV, MP3, WMA...) and its volume in the settings.
Use **Test alarm sound** in the right-click menu to hear it.

## Persistent timer

With **Persistent timer** enabled the timer state is saved. A running timer
keeps counting by the wall clock while the mod restarts, you sign out, or the
computer is shut down or sleeps; when you come back it shows the right time
(or the alarm if it already finished). With it disabled the timers always
start stopped at the set time.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- duration: "25:00"
  $name: Timer duration
  $description: >-
    Default time of the first timer. Examples: 25:00, 1:30:00, 90s, 25m,
    1h30m, 2d 4h. A plain number means minutes. Changing it resets the timer.
- presets: "1m, 3m, 5m, 10m, 15m, 20m, 25m, 30m, 45m, 1h, 1h30m, 2h, 4h, 8h, 1d"
  $name: Quick presets
  $description: Comma-separated durations listed in the widget's right-click menu
- dialType: singleHand
  $name: Dial type
  $options:
  - singleHand: "Type 1: Single hand (full circle = set time)"
  - concentricRings: "Type 2: Concentric rings (days, hours, minutes, seconds)"
  - subDials: "Type 3: Sub-dials inside a larger dial"
- fillColor:
  - hue: 0
    $name: Hue (0-360)
  - saturation: 85
    $name: Saturation (0-100)
  - brightness: 90
    $name: Brightness (0-100)
  - opacity: 75
    $name: Opacity (0-100)
  $name: Painted area color (HSB)
- timer2Duration: "5:00"
  $name: Second timer duration
  $description: >-
    Default time of the second timer (open it from the right-click menu)
- timer2FillColor:
  - hue: 210
    $name: Hue (0-360)
  - saturation: 80
    $name: Saturation (0-100)
  - brightness: 90
    $name: Brightness (0-100)
  - opacity: 75
    $name: Opacity (0-100)
  $name: Second timer painted area color (HSB)
- fillMode: remaining
  $name: Painted area shows
  $options:
  - remaining: Remaining time (shrinks as time passes)
  - elapsed: Elapsed time (grows as time passes)
- unitsShown: auto
  $name: Units shown (types 2 and 3)
  $options:
  - auto: Only the units needed for the set time
  - all: Always days, hours, minutes and seconds
- alwaysOnTop: false
  $name: Always on top
  $description: Keep the widgets in front of all windows
- persistent: true
  $name: Persistent timer
  $description: >-
    Keep the timers running across mod restarts, sign-outs, reboots and
    sleep (counted by the wall clock)
- showDigital: true
  $name: Show digital readout
- faceStyle: light
  $name: Face style
  $options:
  - light: Light
  - dark: Dark
- faceOpacity: 92
  $name: Face opacity (0-100)
- size: 220
  $name: Widget size (pixels at 100% scaling)
- sound: once
  $name: Sound when time is up
  $options:
  - none: None
  - once: Once
  - repeat: Repeat until dismissed (up to 1 minute)
- soundFile: '%SystemRoot%\Media\Alarm01.wav'
  $name: Alarm sound file
  $description: >-
    Full path of a WAV, MP3 or WMA file. Environment variables are allowed.
    Leave empty for the default system beep.
- soundVolume: 80
  $name: Alarm volume (0-100)
*/
// ==/WindhawkModSettings==

#include <windowsx.h>
#include <mmsystem.h>
#include <sddl.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwctype>
#include <iterator>
#include <string>
#include <vector>

#include <gdiplus.h>

using namespace Gdiplus;

namespace {

// ---------------------------------------------------------------------------
// Constants and types
// ---------------------------------------------------------------------------

constexpr double kPi = 3.14159265358979323846;
constexpr long long kMaxDurationMs = 3660LL * 86400 * 1000;
constexpr long long kMinDurationMs = 1000;
// How overdue a timer can be when its widget (re)opens and still ring
// normally; older than this, it's shown as finished without a sound (see
// CreateWidgetWindow).
constexpr long long kMissedAlarmGraceMs = 60 * 1000;
constexpr int kTimers = 2;
constexpr wchar_t kClassName[] = L"WindhawkAnalogTimerWidget";

constexpr UINT WM_APP_RELOAD = WM_APP + 1;
constexpr UINT_PTR TIMER_TICK = 1;
constexpr UINT_PTR TIMER_ALERT = 2;

constexpr UINT ID_TOGGLE = 1;
constexpr UINT ID_RESET = 2;
constexpr UINT ID_DEFAULT = 3;
constexpr UINT ID_SET_TIME = 4;
constexpr UINT ID_SECOND_TIMER = 5;
constexpr UINT ID_TEST_SOUND = 6;
constexpr UINT ID_PRESET_BASE = 100;

constexpr int IDC_EDIT = 101;
constexpr int IDC_ERROR = 102;
constexpr int IDC_START = 103;

enum class DialType { SingleHand, Rings, SubDials };
enum class SoundMode { None, Once, Repeat };

struct Hsb {
    int hue = 0, sat = 85, bri = 90, opacity = 75;
};

struct Settings {
    long long durationMs[kTimers] = {25 * 60 * 1000, 5 * 60 * 1000};
    Hsb fill[kTimers];
    std::vector<long long> presetsMs;
    DialType dial = DialType::SingleHand;
    bool fillElapsed = false;
    bool allUnits = false;
    bool topmost = false;
    bool persistent = true;
    bool showDigital = true;
    bool darkFace = false;
    int faceOpacity = 92;
    int size = 220;
    SoundMode sound = SoundMode::Once;
    std::wstring soundFile;
    int soundVolume = 80;
};

struct Widget {
    int index = 0;
    HWND hwnd = nullptr;

    long long durationMs = 25 * 60 * 1000;
    long long remainingMs = 25 * 60 * 1000;  // valid while not running
    long long endFt = 0;                     // valid while running
    bool running = false;
    bool finished = false;
    bool blinkOn = false;
    int alertTicks = 0;

    bool pressed = false;
    bool dragging = false;
    bool ignoreUp = false;
    POINT pressPt{};
    POINT pressWndPt{};
    int wheelAccum = 0;

    bool soundOpen = false;
    // Set by Finish() only when it actually played the alarm sound/beep;
    // gates the TIMER_ALERT repeat-beep fallback (see Finish()).
    bool alarmAudible = false;
};

struct Palette {
    Color face, faceAlt, bezel, ink, inkSoft, hand, fill, pillBg;
};

struct UnitDef {
    double secs;
    int modulo;
    int minorStep, majorStep, labelStep;
    const wchar_t* shortName;
    const wchar_t* longName;
};

#pragma pack(push, 1)
struct SavedState {
    int magic;
    int running;
    int finished;
    int reserved;
    long long durationMs;
    long long remainingMs;
    long long endFt;
    long long settingsDurationMs;
};
#pragma pack(pop)
constexpr int kStateMagic = 0x544D5231;

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------

Settings g_set;
Widget g_w[kTimers];
HANDLE g_thread = nullptr;
DWORD g_threadId = 0;
std::atomic<HWND> g_mainHwnd{nullptr};
std::atomic<bool> g_stopping{false};
HINSTANCE g_hinst = nullptr;

// Suffix appended to every storage value name, so that each Windows account
// on the PC gets its own timers instead of sharing Windhawk's (machine-wide)
// mod storage. Built once in WhTool_ModInit; empty (shared, old behavior)
// if the current user's SID could not be determined.
std::wstring g_storeSuffix;

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

template <typename T>
T Clamp(T v, T lo, T hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

long long NowFt() {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    return ((long long)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
}

long long Gcd(long long a, long long b) {
    while (b) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

// Current user's SID as a string, e.g. "_S-1-5-21-...-1001", or empty if it
// could not be determined.
std::wstring GetUserSidSuffix() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return L"";
    }
    std::wstring suffix;
    DWORD len = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &len);
    if (len > 0) {
        std::vector<BYTE> buf(len);
        if (GetTokenInformation(token, TokenUser, buf.data(), len, &len)) {
            auto* tokenUser = (TOKEN_USER*)buf.data();
            LPWSTR sidStr = nullptr;
            if (ConvertSidToStringSidW(tokenUser->User.Sid, &sidStr)) {
                suffix = L"_";
                suffix += sidStr;
                LocalFree(sidStr);
            }
        }
    }
    CloseHandle(token);
    return suffix;
}

// Storage key for timer `idx`: "state", "state2", ...
std::wstring Key(const wchar_t* base, int idx) {
    std::wstring k = idx == 0 ? std::wstring(base)
                              : std::wstring(base) + std::to_wstring(idx + 1);
    return k + g_storeSuffix;
}

// Storage key not tied to a specific timer, e.g. "timer2Open".
std::wstring Key(const wchar_t* base) {
    return std::wstring(base) + g_storeSuffix;
}

// iswdigit() also accepts non-ASCII Unicode digits (e.g. full-width digits
// from an East Asian IME), which the `c - L'0'` arithmetic below can't
// convert correctly. Restrict to the ASCII digits it's built for.
bool IsAsciiDigit(wchar_t c) {
    return c >= L'0' && c <= L'9';
}

long long ParseDurationMs(const std::wstring& in) {
    std::wstring s;
    for (wchar_t c : in) {
        if (!iswspace(c)) {
            s += (wchar_t)towlower(c);
        }
    }
    if (s.empty()) {
        return 0;
    }

    long long total = 0;
    if (s.find(L':') != std::wstring::npos) {
        std::vector<long long> parts;
        long long cur = 0;
        for (wchar_t c : s) {
            if (IsAsciiDigit(c)) {
                cur = cur * 10 + (c - L'0');
                if (cur > 100000000) {
                    return 0;
                }
            } else if (c == L':') {
                parts.push_back(cur);
                cur = 0;
            } else {
                return 0;
            }
        }
        parts.push_back(cur);
        if (parts.size() > 4) {
            return 0;
        }
        static const long long mult[] = {1, 60, 3600, 86400};
        for (size_t i = 0; i < parts.size(); i++) {
            total += parts[parts.size() - 1 - i] * mult[i];
        }
    } else {
        size_t i = 0;
        while (i < s.size()) {
            if (!IsAsciiDigit(s[i])) {
                return 0;
            }
            long long n = 0;
            while (i < s.size() && IsAsciiDigit(s[i])) {
                n = n * 10 + (s[i++] - L'0');
                if (n > 100000000) {
                    return 0;
                }
            }
            size_t j = i;
            while (j < s.size() && iswalpha(s[j])) {
                j++;
            }
            std::wstring u = s.substr(i, j - i);
            i = j;
            long long m;
            if (u.empty() || u == L"m" || u == L"min" || u == L"mins" ||
                u == L"minute" || u == L"minutes") {
                m = 60;
            } else if (u == L"s" || u == L"sec" || u == L"secs" ||
                       u == L"second" || u == L"seconds") {
                m = 1;
            } else if (u == L"h" || u == L"hr" || u == L"hrs" ||
                       u == L"hour" || u == L"hours") {
                m = 3600;
            } else if (u == L"d" || u == L"day" || u == L"days") {
                m = 86400;
            } else {
                return 0;
            }
            total += n * m;
        }
    }

    long long ms = total * 1000;
    if (ms <= 0) {
        return 0;
    }
    return Clamp(ms, kMinDurationMs, kMaxDurationMs);
}

// "1h30m" style, with the last unit letter dropped when there are several
// components ("1h30", "1m30", "2d12").
std::wstring FormatCompact(long long sec) {
    if (sec <= 0) {
        return L"0";
    }
    long long v[4] = {sec / 86400, (sec / 3600) % 24, (sec / 60) % 60,
                      sec % 60};
    const wchar_t* u[4] = {L"d", L"h", L"m", L"s"};
    std::vector<int> idx;
    for (int i = 0; i < 4; i++) {
        if (v[i]) {
            idx.push_back(i);
        }
    }
    std::wstring r;
    for (size_t k = 0; k < idx.size(); k++) {
        r += std::to_wstring(v[idx[k]]);
        if (idx.size() == 1 || k + 1 < idx.size()) {
            r += u[idx[k]];
        }
    }
    return r;
}

// Full form: "1h 30m", "25m", "2d 4h" (or without spaces: "1h30m").
std::wstring FormatLong(long long sec, bool spaces = true) {
    if (sec <= 0) {
        return L"0s";
    }
    long long v[4] = {sec / 86400, (sec / 3600) % 24, (sec / 60) % 60,
                      sec % 60};
    const wchar_t* u[4] = {L"d", L"h", L"m", L"s"};
    std::wstring r;
    for (int i = 0; i < 4; i++) {
        if (v[i]) {
            if (!r.empty() && spaces) {
                r += L" ";
            }
            r += std::to_wstring(v[i]) + u[i];
        }
    }
    return r;
}

std::wstring FormatClock(long long sec, long long totalSec) {
    if (sec < 0) {
        sec = 0;
    }
    long long d = sec / 86400, h = (sec / 3600) % 24, m = (sec / 60) % 60,
              s = sec % 60;
    wchar_t buf[64];
    if (totalSec >= 86400) {
        swprintf(buf, 64, L"%lldd %02lld:%02lld:%02lld", d, h, m, s);
    } else if (totalSec >= 3600) {
        swprintf(buf, 64, L"%lld:%02lld:%02lld", d * 24 + h, m, s);
    } else {
        swprintf(buf, 64, L"%02lld:%02lld", (d * 24 + h) * 60 + m, s);
    }
    return buf;
}

void HsbToRgb(double h, double s, double v, BYTE& r, BYTE& g, BYTE& b) {
    h = fmod(h, 360.0);
    if (h < 0) {
        h += 360.0;
    }
    s = Clamp(s / 100.0, 0.0, 1.0);
    v = Clamp(v / 100.0, 0.0, 1.0);
    double c = v * s;
    double x = c * (1 - fabs(fmod(h / 60.0, 2.0) - 1));
    double m = v - c;
    double rr = 0, gg = 0, bb = 0;
    if (h < 60) {
        rr = c, gg = x;
    } else if (h < 120) {
        rr = x, gg = c;
    } else if (h < 180) {
        gg = c, bb = x;
    } else if (h < 240) {
        gg = x, bb = c;
    } else if (h < 300) {
        rr = x, bb = c;
    } else {
        rr = c, bb = x;
    }
    r = (BYTE)lround((rr + m) * 255);
    g = (BYTE)lround((gg + m) * 255);
    b = (BYTE)lround((bb + m) * 255);
}

// ---------------------------------------------------------------------------
// Unit scales (dial types 2 and 3)
// ---------------------------------------------------------------------------

// Days on the day scale: whole days in the set time (at least 1).
int DayScaleDays(const Widget& w) {
    long long s = w.durationMs / 1000;
    return (int)std::max(1LL, s / 86400);
}

// Hours on the hour scale: 12 when the hours left over after the whole days
// are 12 or less (e.g. under 12 h, or 24-36 h), otherwise 24.
int HourScaleHours(const Widget& w) {
    long long s = w.durationMs / 1000;
    if (s < 86400) {
        return s <= 43200 ? 12 : 24;
    }
    long long rest = s % 86400;
    return (rest > 0 && rest <= 43200) ? 12 : 24;
}

// Smallest step from 1, 5, 10, 50, 100, ... giving at most maxCount steps.
int DayStep(int days, int maxCount) {
    static const int steps[] = {1, 5, 10, 50, 100, 500, 1000};
    for (int st : steps) {
        if ((days + st - 1) / st <= maxCount) {
            return st;
        }
    }
    return 5000;
}

// 0 = seconds, 1 = minutes, 2 = hours, 3 = days
UnitDef GetUnit(int idx, const Widget& w) {
    switch (idx) {
        case 0:
            return {1, 60, 1, 5, 15, L"s", L"SEC"};
        case 1:
            return {60, 60, 1, 5, 15, L"m", L"MIN"};
        case 2: {
            int hours = HourScaleHours(w);
            return {3600, hours, 1, 3, hours == 12 ? 3 : 6, L"h", L"HRS"};
        }
        default: {
            int days = DayScaleDays(w);
            return {86400,
                    days,
                    DayStep(days, 100),
                    DayStep(days, 12),
                    DayStep(days, 6),
                    L"d",
                    L"DAYS"};
        }
    }
}

int UnitCount(const Widget& w) {
    if (g_set.allUnits) {
        return 4;
    }
    long long s = w.durationMs / 1000;
    return s >= 86400 ? 4 : s >= 3600 ? 3 : s >= 60 ? 2 : 1;
}

// Fraction (0..1) of a unit's scale for a value of v seconds. The largest
// unit shown does not wrap around; the smaller ones do, like clock hands.
double UnitFraction(int idx, double v, const Widget& w) {
    UnitDef u = GetUnit(idx, w);
    double x = v / u.secs;
    bool top = idx == 3 || idx == UnitCount(w) - 1;
    double f = top ? x / u.modulo : fmod(x, (double)u.modulo) / u.modulo;
    return Clamp(f, 0.0, 1.0);
}

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

std::wstring GetStr(PCWSTR name) {
    return WindhawkUtils::StringSetting::make(name).get();
}

Hsb ReadHsb(const wchar_t* prefix) {
    std::wstring p = prefix;
    Hsb h;
    h.hue = Clamp(Wh_GetIntSetting((p + L".hue").c_str()), 0, 360);
    h.sat = Clamp(Wh_GetIntSetting((p + L".saturation").c_str()), 0, 100);
    h.bri = Clamp(Wh_GetIntSetting((p + L".brightness").c_str()), 0, 100);
    h.opacity = Clamp(Wh_GetIntSetting((p + L".opacity").c_str()), 0, 100);
    return h;
}

void LoadSettings(Settings& s) {
    s.durationMs[0] = ParseDurationMs(GetStr(L"duration"));
    if (s.durationMs[0] <= 0) {
        s.durationMs[0] = 25 * 60 * 1000;
    }
    s.durationMs[1] = ParseDurationMs(GetStr(L"timer2Duration"));
    if (s.durationMs[1] <= 0) {
        s.durationMs[1] = 5 * 60 * 1000;
    }

    s.presetsMs.clear();
    std::wstring presets = GetStr(L"presets");
    std::wstring cur;
    auto flush = [&]() {
        long long ms = ParseDurationMs(cur);
        if (ms > 0 && std::find(s.presetsMs.begin(), s.presetsMs.end(), ms) ==
                          s.presetsMs.end()) {
            s.presetsMs.push_back(ms);
        }
        cur.clear();
    };
    for (wchar_t c : presets) {
        if (c == L',' || c == L';') {
            flush();
        } else {
            cur += c;
        }
    }
    flush();
    if (s.presetsMs.size() > 40) {
        s.presetsMs.resize(40);
    }

    std::wstring dial = GetStr(L"dialType");
    s.dial = dial == L"concentricRings" ? DialType::Rings
             : dial == L"subDials"      ? DialType::SubDials
                                        : DialType::SingleHand;

    s.fill[0] = ReadHsb(L"fillColor");
    s.fill[1] = ReadHsb(L"timer2FillColor");

    s.fillElapsed = GetStr(L"fillMode") == L"elapsed";
    s.allUnits = GetStr(L"unitsShown") == L"all";
    s.topmost = Wh_GetIntSetting(L"alwaysOnTop") != 0;
    s.persistent = Wh_GetIntSetting(L"persistent") != 0;
    s.showDigital = Wh_GetIntSetting(L"showDigital") != 0;
    s.darkFace = GetStr(L"faceStyle") == L"dark";
    s.faceOpacity = Clamp(Wh_GetIntSetting(L"faceOpacity"), 0, 100);
    int size = Wh_GetIntSetting(L"size");
    s.size = size <= 0 ? 220 : Clamp(size, 80, 1200);

    std::wstring sound = GetStr(L"sound");
    s.sound = sound == L"none"     ? SoundMode::None
              : sound == L"repeat" ? SoundMode::Repeat
                                   : SoundMode::Once;
    s.soundFile = GetStr(L"soundFile");
    s.soundVolume = Clamp(Wh_GetIntSetting(L"soundVolume"), 0, 100);
}

// ---------------------------------------------------------------------------
// Timer state
// ---------------------------------------------------------------------------

long long RemainingMs(const Widget& w) {
    if (!w.running) {
        return w.remainingMs;
    }
    long long r = (w.endFt - NowFt()) / 10000;
    return r < 0 ? 0 : r;
}

bool IsPaused(const Widget& w) {
    return !w.running && !w.finished && w.remainingMs > 0 &&
           w.remainingMs < w.durationMs;
}

void SaveState(const Widget& w) {
    SavedState st{};
    if (g_set.persistent) {
        st.magic = kStateMagic;
        st.running = w.running;
        st.finished = w.finished;
        st.durationMs = w.durationMs;
        st.remainingMs = w.remainingMs;
        st.endFt = w.endFt;
        st.settingsDurationMs = g_set.durationMs[w.index];
    }
    Wh_SetBinaryValue(Key(L"state", w.index).c_str(), &st, sizeof(st));
}

void RestoreState(Widget& w) {
    w.durationMs = g_set.durationMs[w.index];
    w.remainingMs = w.durationMs;
    w.running = false;
    w.finished = false;
    if (!g_set.persistent) {
        return;
    }
    SavedState st{};
    if (Wh_GetBinaryValue(Key(L"state", w.index).c_str(), &st, sizeof(st)) !=
            sizeof(st) ||
        st.magic != kStateMagic) {
        return;
    }
    // If the duration in the settings was changed meanwhile, start fresh.
    if (st.settingsDurationMs != g_set.durationMs[w.index] ||
        st.durationMs < kMinDurationMs || st.durationMs > kMaxDurationMs) {
        return;
    }
    w.durationMs = st.durationMs;
    w.running = st.running != 0;
    w.finished = st.finished != 0 && !w.running;
    w.remainingMs = Clamp(st.remainingMs, 0LL, w.durationMs);
    w.endFt = st.endFt;
}

// ---------------------------------------------------------------------------
// Alarm sound (MCI, so any WAV/MP3/WMA file and a volume can be used)
// ---------------------------------------------------------------------------

std::wstring SoundAlias(const Widget& w) {
    return L"whAnalogTimer" + std::to_wstring(w.index);
}

void StopSound(Widget& w) {
    if (w.soundOpen) {
        mciSendStringW((L"close " + SoundAlias(w)).c_str(), nullptr, 0,
                       nullptr);
        w.soundOpen = false;
    }
}

std::wstring SoundPath() {
    std::wstring s = g_set.soundFile;
    s.erase(std::remove(s.begin(), s.end(), L'"'), s.end());
    while (!s.empty() && iswspace(s.back())) {
        s.pop_back();
    }
    while (!s.empty() && iswspace(s.front())) {
        s.erase(s.begin());
    }
    if (s.empty()) {
        return s;
    }
    wchar_t buf[MAX_PATH * 2];
    DWORD n = ExpandEnvironmentStringsW(s.c_str(), buf, (DWORD)std::size(buf));
    if (n > 0 && n <= std::size(buf)) {
        s = buf;
    }
    return s;
}

void PlayAlarm(Widget& w) {
    StopSound(w);
    std::wstring path = SoundPath();
    if (path.empty()) {
        MessageBeep(MB_ICONEXCLAMATION);
        return;
    }
    std::wstring alias = SoundAlias(w);
    std::wstring cmd = L"open \"" + path + L"\" type mpegvideo alias " + alias;
    MCIERROR err = mciSendStringW(cmd.c_str(), nullptr, 0, nullptr);
    if (err) {
        Wh_Log(L"Can't open sound file %s (MCI error %u)", path.c_str(),
               (unsigned)err);
        MessageBeep(MB_ICONEXCLAMATION);
        return;
    }
    w.soundOpen = true;
    std::wstring vol = L"setaudio " + alias + L" volume to " +
                       std::to_wstring(g_set.soundVolume * 10);
    mciSendStringW(vol.c_str(), nullptr, 0, nullptr);
    mciSendStringW((L"play " + alias + L" from 0").c_str(), nullptr, 0,
                   nullptr);
}

bool IsSoundPlaying(const Widget& w) {
    if (!w.soundOpen) {
        return false;
    }
    wchar_t buf[64] = L"";
    mciSendStringW((L"status " + SoundAlias(w) + L" mode").c_str(), buf,
                   (UINT)std::size(buf), nullptr);
    return wcscmp(buf, L"playing") == 0;
}

// ---------------------------------------------------------------------------
// Timer actions
// ---------------------------------------------------------------------------

void StartTimer(Widget& w) {
    if (w.finished || w.remainingMs <= 0) {
        w.finished = false;
        w.remainingMs = w.durationMs;
    }
    w.endFt = NowFt() + w.remainingMs * 10000;
    w.running = true;
}

void PauseTimer(Widget& w) {
    w.remainingMs = RemainingMs(w);
    w.running = false;
}

void ResetTimer(Widget& w) {
    w.running = false;
    w.finished = false;
    w.remainingMs = w.durationMs;
}

void SetDuration(Widget& w, long long ms) {
    w.durationMs = Clamp(ms, kMinDurationMs, kMaxDurationMs);
    ResetTimer(w);
}

// ---------------------------------------------------------------------------
// Drawing helpers
// ---------------------------------------------------------------------------

PointF Polar(float cx, float cy, float r, float deg) {
    float a = deg * (float)kPi / 180.f;
    return PointF(cx + r * sinf(a), cy - r * cosf(a));
}

void FillCircle(Graphics& g, Brush* b, float cx, float cy, float r) {
    g.FillEllipse(b, cx - r, cy - r, 2 * r, 2 * r);
}

void StrokeCircle(Graphics& g, Pen* p, float cx, float cy, float r) {
    g.DrawEllipse(p, cx - r, cy - r, 2 * r, 2 * r);
}

// Pie (rIn == 0) or annular sector, from 12 o'clock clockwise.
void FillSector(Graphics& g,
                Brush* b,
                float cx,
                float cy,
                float rIn,
                float rOut,
                float sweep) {
    if (sweep <= 0.05f || rOut <= rIn) {
        return;
    }
    if (sweep >= 359.95f) {
        GraphicsPath path;
        path.AddEllipse(cx - rOut, cy - rOut, 2 * rOut, 2 * rOut);
        if (rIn > 0.5f) {
            path.AddEllipse(cx - rIn, cy - rIn, 2 * rIn, 2 * rIn);
        }
        g.FillPath(b, &path);
        return;
    }
    if (rIn <= 0.5f) {
        g.FillPie(b, cx - rOut, cy - rOut, 2 * rOut, 2 * rOut, -90.f, sweep);
        return;
    }
    GraphicsPath path;
    path.AddArc(cx - rOut, cy - rOut, 2 * rOut, 2 * rOut, -90.f, sweep);
    path.AddArc(cx - rIn, cy - rIn, 2 * rIn, 2 * rIn, -90.f + sweep, -sweep);
    path.CloseFigure();
    g.FillPath(b, &path);
}

void DrawTextCentered(Graphics& g,
                      const std::wstring& text,
                      Font& font,
                      Brush* brush,
                      PointF c) {
    StringFormat sf;
    sf.SetAlignment(StringAlignmentCenter);
    sf.SetLineAlignment(StringAlignmentCenter);
    sf.SetFormatFlags(StringFormatFlagsNoWrap);
    RectF rc(c.X - 400.f, c.Y - 200.f, 800.f, 400.f);
    g.DrawString(text.c_str(), -1, &font, rc, &sf, brush);
}

void AddRoundRect(GraphicsPath& path, float x, float y, float w, float h,
                  float r) {
    float d = std::min(2 * r, std::min(w, h));
    path.AddArc(x, y, d, d, 180, 90);
    path.AddArc(x + w - d, y, d, d, 270, 90);
    path.AddArc(x + w - d, y + h - d, d, d, 0, 90);
    path.AddArc(x, y + h - d, d, d, 90, 90);
    path.CloseFigure();
}

Palette MakePalette(const Widget& w) {
    Palette p;
    BYTE fa = (BYTE)std::max(1, g_set.faceOpacity * 255 / 100);
    const Hsb& c = g_set.fill[w.index];
    BYTE r, gg, b;
    HsbToRgb(c.hue, c.sat, c.bri, r, gg, b);
    p.fill = Color((BYTE)(c.opacity * 255 / 100), r, gg, b);
    if (g_set.darkFace) {
        p.face = Color(fa, 30, 32, 36);
        p.faceAlt = Color(fa, 46, 48, 54);
        p.bezel = Color(255, 95, 97, 104);
        p.ink = Color(255, 236, 236, 236);
        p.inkSoft = Color(255, 150, 152, 158);
        p.hand = Color(255, 248, 248, 248);
        p.pillBg = Color(225, 22, 23, 26);
    } else {
        p.face = Color(fa, 250, 250, 248);
        p.faceAlt = Color(fa, 234, 234, 232);
        p.bezel = Color(255, 165, 165, 165);
        p.ink = Color(255, 40, 40, 40);
        p.inkSoft = Color(255, 125, 125, 125);
        p.hand = Color(255, 28, 28, 28);
        p.pillBg = Color(225, 255, 255, 255);
    }
    return p;
}

void DrawKnob(Graphics& g, const Palette& p, const Widget& w, float cx,
              float cy, float r) {
    SolidBrush hb(p.hand);
    FillCircle(g, &hb, cx, cy, r);
    if (!w.running) {
        // Hollow knob = stopped / paused.
        SolidBrush fb(p.face.GetA() > 128 ? p.face : p.pillBg);
        FillCircle(g, &fb, cx, cy, r * 0.5f);
    }
}

void DrawHand(Graphics& g, const Palette& p, float cx, float cy, float rFrom,
              float rTo, float ang, float width) {
    Pen hp(p.hand, width);
    hp.SetStartCap(LineCapRound);
    hp.SetEndCap(LineCapRound);
    g.DrawLine(&hp, Polar(cx, cy, rFrom, ang), Polar(cx, cy, rTo, ang));
}

// Ticks (from rOut inward) and labels for one unit's scale.
void DrawUnitScale(Graphics& g,
                   const Palette& p,
                   float cx,
                   float cy,
                   float rOut,
                   float tickLen,
                   const UnitDef& u,
                   float labelR,
                   float fontPx,
                   bool unitNameAtZero,
                   float sc) {
    float circ = 2.f * (float)kPi * rOut;
    float minorSpacing = circ * u.minorStep / u.modulo;
    bool drawMinor = minorSpacing >= 2.6f * sc;
    Pen minorPen(p.inkSoft, 0.9f * sc);
    Pen majorPen(p.ink, 1.5f * sc);
    for (int k = 0; k < u.modulo; k += u.minorStep) {
        bool major = k % u.majorStep == 0;
        if (!major && !drawMinor) {
            continue;
        }
        float ang = 360.f * k / u.modulo;
        float len = major ? tickLen : tickLen * 0.5f;
        g.DrawLine(major ? &majorPen : &minorPen, Polar(cx, cy, rOut, ang),
                   Polar(cx, cy, rOut - len, ang));
    }

    if (fontPx < 5.f * sc) {
        return;
    }
    FontFamily fam(L"Segoe UI");
    Font font(&fam, fontPx, FontStyleBold, UnitPixel);
    SolidBrush ink(p.ink);
    for (int k = 0; k < u.modulo; k += u.labelStep) {
        float ang = 360.f * k / u.modulo;
        if (k > 0 && ang > 345.f) {
            continue;
        }
        std::wstring t =
            (k == 0 && unitNameAtZero) ? u.shortName : std::to_wstring(k);
        DrawTextCentered(g, t, font, &ink, Polar(cx, cy, labelR, ang));
    }
}

void DrawReadout(Graphics& g, const Palette& p, float cx, float cy,
                 float fontPx, const std::wstring& text, bool dim) {
    FontFamily fam(L"Segoe UI");
    Font font(&fam, fontPx, FontStyleBold, UnitPixel);
    RectF bounds;
    g.MeasureString(text.c_str(), -1, &font, PointF(0, 0), &bounds);
    float w = bounds.Width + fontPx * 0.6f;
    float h = bounds.Height + fontPx * 0.05f;
    GraphicsPath path;
    AddRoundRect(path, cx - w / 2, cy - h / 2, w, h, h / 2);
    SolidBrush bg(p.pillBg);
    g.FillPath(&bg, &path);
    Pen border(Color(60, p.inkSoft.GetR(), p.inkSoft.GetG(), p.inkSoft.GetB()),
               1.f);
    g.DrawPath(&border, &path);
    SolidBrush ink(dim ? p.inkSoft : p.ink);
    DrawTextCentered(g, text, font, &ink, PointF(cx, cy));
}

// ---------------------------------------------------------------------------
// Dial type 1: single hand, full circle = set time
// ---------------------------------------------------------------------------

const long long kNiceSteps[] = {
    1,          2,          5,          10,          15,          30,
    60,         120,        300,        600,         900,         1800,
    3600,       7200,       10800,      21600,       43200,       86400,
    2 * 86400,  7 * 86400,  14 * 86400, 30 * 86400,  60 * 86400,  90 * 86400,
    180 * 86400, 365 * 86400LL, 730 * 86400LL, 1825 * 86400LL, 3650 * 86400LL};

void DrawSingleHand(Graphics& g, float S, const Palette& p, const Widget& w,
                    double frac, int fillOverride, float& readoutY) {
    float sc = S / 220.f;
    float cx = S / 2, cy = S / 2, R = S / 2 - 1.5f * sc;

    SolidBrush faceB(p.face);
    FillCircle(g, &faceB, cx, cy, R);
    Pen bezel(p.bezel, 1.5f * sc);
    StrokeCircle(g, &bezel, cx, cy, R);

    float rT = R * 0.94f;
    double f = fillOverride >= 0 ? fillOverride : frac;
    SolidBrush fillB(p.fill);
    FillSector(g, &fillB, cx, cy, 0, rT, (float)(Clamp(f, 0.0, 1.0) * 360.0));

    long long T = std::max(1LL, w.durationMs / 1000);

    // Label step: the smallest "nice" step giving at most 12 labels.
    long long labelStep = kNiceSteps[std::size(kNiceSteps) - 1];
    for (long long step : kNiceSteps) {
        if ((T + step - 1) / step <= 12) {
            labelStep = step;
            break;
        }
    }

    // Tick levels: the label step plus every natural unit (d/h/m/s) smaller
    // than the set time that is not too dense to draw.
    int maxTicks = std::max(12, (int)(2 * kPi * rT / (4.0f * sc)));
    std::vector<long long> levels{labelStep};
    for (long long u : {86400LL, 3600LL, 60LL, 1LL}) {
        if (u < T && (T + u - 1) / u <= maxTicks) {
            levels.push_back(u);
        }
    }
    std::sort(levels.begin(), levels.end(), std::greater<long long>());
    levels.erase(std::unique(levels.begin(), levels.end()), levels.end());
    long long base = levels[0];
    for (long long l : levels) {
        base = Gcd(base, l);
    }
    if ((T + base - 1) / base > 5000) {
        base = levels.back();
    }

    static const float lenF[] = {0.13f, 0.095f, 0.065f, 0.045f, 0.035f};
    static const float widF[] = {2.4f, 1.8f, 1.25f, 0.95f, 0.8f};
    for (long long t = 0; t < T; t += base) {
        size_t r = levels.size();
        for (size_t i = 0; i < levels.size(); i++) {
            if (t % levels[i] == 0) {
                r = i;
                break;
            }
        }
        if (r == levels.size()) {
            continue;
        }
        size_t ri = std::min<size_t>(r, 4);
        float ang = (float)(360.0 * (double)t / (double)T);
        Pen pen(ri <= 1 ? p.ink : p.inkSoft, widF[ri] * sc);
        g.DrawLine(&pen, Polar(cx, cy, rT, ang),
                   Polar(cx, cy, rT - R * lenF[ri], ang));
    }

    // Labels.
    std::vector<std::pair<long long, std::wstring>> labels;
    size_t maxLen = 1;
    for (long long t = 0; t < T; t += labelStep) {
        labels.push_back({t, FormatCompact(t)});
        maxLen = std::max(maxLen, labels.back().second.size());
    }
    float fs = R * 0.105f;
    if (maxLen > 3) {
        fs *= 3.4f / (float)maxLen;
    }
    fs = std::max(fs, 6.f * sc);
    FontFamily fam(L"Segoe UI");
    Font font(&fam, fs, FontStyleBold, UnitPixel);
    SolidBrush ink(p.ink);
    for (auto& [t, text] : labels) {
        float ang = (float)(360.0 * (double)t / (double)T);
        if (t > 0 && ang > 352.f) {
            continue;
        }
        float halfW = 0.30f * fs * (float)text.size();
        float s = fabsf(sinf(ang * (float)kPi / 180.f));
        float rL = rT - R * 0.13f - fs * 0.62f - halfW * s;
        DrawTextCentered(g, text, font, &ink, Polar(cx, cy, rL, ang));
    }

    float ang = (float)(Clamp(frac, 0.0, 1.0) * 360.0);
    {
        Pen hp(p.hand, std::max(2.f * sc, R * 0.022f));
        hp.SetStartCap(LineCapRound);
        hp.SetEndCap(LineCapTriangle);
        g.DrawLine(&hp, Polar(cx, cy, R * 0.12f, ang + 180.f),
                   Polar(cx, cy, rT * 0.97f, ang));
    }
    DrawKnob(g, p, w, cx, cy, R * 0.06f);

    readoutY = cy + R * 0.45f;
}

// Thin outermost ring with the overall progress (dial types 2 and 3).
constexpr float kOverallRingIn = 0.915f;
constexpr float kOverallRingOut = 0.985f;

void DrawOverallRing(Graphics& g, const Palette& p, float cx, float cy,
                     float R, double totalFrac, int fillOverride, float sc) {
    float ringIn = R * kOverallRingIn, ringOut = R * kOverallRingOut;
    SolidBrush altB(p.faceAlt);
    FillSector(g, &altB, cx, cy, ringIn, ringOut, 360.f);
    SolidBrush fillB(p.fill);
    double tf = fillOverride >= 0 ? fillOverride : totalFrac;
    FillSector(g, &fillB, cx, cy, ringIn, ringOut,
               (float)(Clamp(tf, 0.0, 1.0) * 360.0));
    Pen hair(p.inkSoft, 0.8f * sc);
    StrokeCircle(g, &hair, cx, cy, ringIn);
    for (int k = 0; k < 12; k++) {
        float a = k * 30.f;
        g.DrawLine(&hair, Polar(cx, cy, ringIn, a),
                   Polar(cx, cy, ringOut, a));
    }
}

// ---------------------------------------------------------------------------
// Dial type 2: concentric rings
// ---------------------------------------------------------------------------

void DrawRings(Graphics& g, float S, const Palette& p, const Widget& w,
               double v, double totalFrac, int fillOverride,
               float& readoutY) {
    float sc = S / 220.f;
    float cx = S / 2, cy = S / 2, R = S / 2 - 1.5f * sc;

    SolidBrush faceB(p.face);
    FillCircle(g, &faceB, cx, cy, R);
    Pen bezel(p.bezel, 1.5f * sc);
    StrokeCircle(g, &bezel, cx, cy, R);

    DrawOverallRing(g, p, cx, cy, R, totalFrac, fillOverride, sc);

    int n = UnitCount(w);
    float rAll = R * (kOverallRingIn - 0.025f);
    float r0 = R * 0.16f;
    float bw = (rAll - r0) / n;

    SolidBrush fillB(p.fill);
    SolidBrush altB(p.faceAlt);
    Pen sep(p.inkSoft, 0.8f * sc);

    for (int i = 0; i < n; i++) {
        float rIn = r0 + i * bw;
        float rOut = rIn + bw;
        if (i % 2 == 1) {
            FillSector(g, &altB, cx, cy, rIn, rOut, 360.f);
        }
        double frac = UnitFraction(i, v, w);
        double f = fillOverride >= 0 ? fillOverride : frac;
        FillSector(g, &fillB, cx, cy, rIn, rOut, (float)(f * 360.0));
        StrokeCircle(g, &sep, cx, cy, rOut);

        UnitDef u = GetUnit(i, w);
        float fontPx = std::min(bw * 0.34f, R * 0.085f);
        DrawUnitScale(g, p, cx, cy, rOut - 0.5f * sc, bw * 0.32f, u,
                      rIn + bw * 0.36f, fontPx, true, sc);

        float ang = (float)(frac * 360.0);
        DrawHand(g, p, cx, cy, rIn + bw * 0.06f, rOut - bw * 0.04f, ang,
                 std::max(1.8f * sc, bw * 0.09f));
    }

    SolidBrush hubB(p.face);
    FillCircle(g, &hubB, cx, cy, r0);
    StrokeCircle(g, &sep, cx, cy, r0);
    DrawKnob(g, p, w, cx, cy, R * 0.06f);

    readoutY = cy + R * 0.5f;
}

// ---------------------------------------------------------------------------
// Dial type 3: equal sub-dials inside a larger dial
// ---------------------------------------------------------------------------

void DrawSubDial(Graphics& g, const Palette& p, const Widget& w, float cx,
                 float cy, float rs, int unitIdx, double frac,
                 int fillOverride, float sc) {
    SolidBrush faceB(p.faceAlt);
    FillCircle(g, &faceB, cx, cy, rs);
    Pen border(p.inkSoft, 1.0f * sc);
    StrokeCircle(g, &border, cx, cy, rs);

    double f = fillOverride >= 0 ? fillOverride : frac;
    SolidBrush fillB(p.fill);
    FillSector(g, &fillB, cx, cy, 0, rs * 0.94f, (float)(f * 360.0));

    UnitDef u = GetUnit(unitIdx, w);
    DrawUnitScale(g, p, cx, cy, rs * 0.95f, rs * 0.15f, u, rs * 0.64f,
                  rs * 0.2f, false, sc);

    FontFamily fam(L"Segoe UI");
    float nameFs = rs * 0.17f;
    if (nameFs >= 5.f * sc) {
        Font font(&fam, nameFs, FontStyleBold, UnitPixel);
        SolidBrush soft(p.inkSoft);
        DrawTextCentered(g, u.longName, font, &soft,
                         PointF(cx, cy + rs * 0.36f));
    }

    float ang = (float)(frac * 360.0);
    float hw = std::max(1.6f * sc, rs * 0.045f);
    DrawHand(g, p, cx, cy, 0, rs * 0.86f, ang, hw);
    DrawHand(g, p, cx, cy, 0, rs * 0.16f, ang + 180.f, hw);
    DrawKnob(g, p, w, cx, cy, rs * 0.08f);
}

void DrawSubDials(Graphics& g, float S, const Palette& p, const Widget& w,
                  double v, double totalFrac, int fillOverride,
                  float& readoutY) {
    float sc = S / 220.f;
    float cx = S / 2, cy = S / 2, R = S / 2 - 1.5f * sc;

    SolidBrush faceB(p.face);
    FillCircle(g, &faceB, cx, cy, R);
    Pen bezel(p.bezel, 1.5f * sc);
    StrokeCircle(g, &bezel, cx, cy, R);

    DrawOverallRing(g, p, cx, cy, R, totalFrac, fillOverride, sc);

    struct Slot {
        float dx, dy;
        int unit;
    };
    std::vector<Slot> slots;
    float rs;
    int n = UnitCount(w);
    if (n == 4) {
        float d = R * 0.39f;
        rs = R * 0.335f;
        slots = {{-d, -d, 3}, {d, -d, 2}, {-d, d, 1}, {d, d, 0}};
        readoutY = cy + R * 0.815f;
    } else if (n == 3) {
        float c = R * 0.47f;
        rs = R * 0.38f;
        float sx = c * 0.8660254f, sy = c * 0.5f;
        slots = {{0, -c, 2}, {-sx, sy, 1}, {sx, sy, 0}};
        readoutY = cy + R * 0.77f;
    } else if (n == 2) {
        float c = R * 0.44f;
        rs = R * 0.40f;
        slots = {{-c, 0, 1}, {c, 0, 0}};
        readoutY = cy + R * 0.64f;
    } else {
        rs = R * 0.72f;
        slots = {{0, 0, 0}};
        readoutY = cy + R * 0.815f;
    }

    for (auto& s : slots) {
        DrawSubDial(g, p, w, cx + s.dx, cy + s.dy, rs, s.unit,
                    UnitFraction(s.unit, v, w), fillOverride, sc);
    }
}

// ---------------------------------------------------------------------------
// Rendering
// ---------------------------------------------------------------------------

void DrawWidget(Graphics& g, float S, const Widget& w) {
    Palette p = MakePalette(w);
    double T = w.durationMs / 1000.0;
    double rem = RemainingMs(w) / 1000.0;
    double v = g_set.fillElapsed ? T - rem : rem;
    if (v < 0) {
        v = 0;
    }
    int fillOverride = w.finished ? (w.blinkOn ? 1 : 0) : -1;
    float readoutY = S / 2;

    switch (g_set.dial) {
        case DialType::SingleHand:
            DrawSingleHand(g, S, p, w, T > 0 ? v / T : 0, fillOverride,
                           readoutY);
            break;
        case DialType::Rings:
            DrawRings(g, S, p, w, v, T > 0 ? v / T : 0, fillOverride,
                      readoutY);
            break;
        case DialType::SubDials:
            DrawSubDials(g, S, p, w, v, T > 0 ? v / T : 0, fillOverride,
                         readoutY);
            break;
    }

    if (g_set.showDigital) {
        long long secs = g_set.fillElapsed ? (long long)floor(T - rem)
                                           : (long long)ceil(rem - 1e-6);
        float R = S / 2;
        float fs = R * (w.durationMs >= 86400000LL ? 0.10f : 0.12f);
        DrawReadout(g, p, S / 2, readoutY, fs,
                    FormatClock(secs, (long long)T), IsPaused(w));
    }
}

void Render(Widget& w) {
    HWND h = w.hwnd;
    if (!h) {
        return;
    }
    UINT dpi = GetDpiForWindow(h);
    if (!dpi) {
        dpi = 96;
    }
    int S = MulDiv(g_set.size, dpi, 96);
    if (S < 16) {
        S = 16;
    }

    Bitmap bmp(S, S, PixelFormat32bppPARGB);
    {
        Graphics g(&bmp);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(PixelOffsetModeHalf);
        g.SetTextRenderingHint(TextRenderingHintAntiAlias);
        g.Clear(Color(0, 0, 0, 0));
        DrawWidget(g, (float)S, w);
    }

    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = S;
    bi.bmiHeader.biHeight = -S;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    void* bits = nullptr;
    HBITMAP dib =
        CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (dib && bits) {
        BitmapData bd;
        Rect rc(0, 0, S, S);
        if (bmp.LockBits(&rc, ImageLockModeRead, PixelFormat32bppPARGB, &bd) ==
            Ok) {
            for (int y = 0; y < S; y++) {
                memcpy((BYTE*)bits + (size_t)y * S * 4,
                       (BYTE*)bd.Scan0 + (size_t)y * bd.Stride, (size_t)S * 4);
            }
            bmp.UnlockBits(&bd);
        }
        HGDIOBJ old = SelectObject(mem, dib);
        RECT wr;
        GetWindowRect(h, &wr);
        POINT dst{wr.left, wr.top};
        SIZE sz{S, S};
        POINT src{0, 0};
        BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(h, screen, &dst, &sz, mem, &src, 0, &bf,
                            ULW_ALPHA);
        SelectObject(mem, old);
    }
    if (dib) {
        DeleteObject(dib);
    }
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
}

// ---------------------------------------------------------------------------
// "Set time" dialog (built in memory, no resources needed)
// ---------------------------------------------------------------------------

class DlgTemplate {
   public:
    void Header(DWORD style, WORD count, short cx, short cy,
                const wchar_t* title) {
        D(style);
        D(0);
        W(count);
        W(0);
        W(0);
        W((WORD)cx);
        W((WORD)cy);
        W(0);  // no menu
        W(0);  // default class
        S(title);
        W(9);  // font size (DS_SETFONT)
        S(L"Segoe UI");
    }
    void Item(DWORD style, short x, short y, short cx, short cy, WORD id,
              WORD cls, const wchar_t* text) {
        Align4();
        D(style | WS_CHILD | WS_VISIBLE);
        D(0);
        W((WORD)x);
        W((WORD)y);
        W((WORD)cx);
        W((WORD)cy);
        W(id);
        W(0xFFFF);
        W(cls);
        S(text);
        W(0);  // no creation data
    }
    LPCDLGTEMPLATEW Get() const { return (LPCDLGTEMPLATEW)b_.data(); }

   private:
    void Align4() {
        while (b_.size() % 4) {
            b_.push_back(0);
        }
    }
    void W(WORD v) {
        b_.push_back(LOBYTE(v));
        b_.push_back(HIBYTE(v));
    }
    void D(DWORD v) {
        W(LOWORD(v));
        W(HIWORD(v));
    }
    void S(const wchar_t* s) {
        do {
            W(*s);
        } while (*s++);
    }
    std::vector<BYTE> b_;
};

struct SetTimeCtx {
    Widget* w;
    long long resultMs;
    bool startNow;
};

INT_PTR CALLBACK SetTimeDlgProc(HWND d, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_INITDIALOG: {
            SetWindowLongPtrW(d, DWLP_USER, lp);
            auto* c = (SetTimeCtx*)lp;
            SetDlgItemTextW(d, IDC_EDIT,
                            FormatLong(c->w->durationMs / 1000, false).c_str());
            CheckDlgButton(d, IDC_START,
                           c->startNow ? BST_CHECKED : BST_UNCHECKED);
            SetWindowPos(d, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE);
            SetForegroundWindow(d);
            HWND e = GetDlgItem(d, IDC_EDIT);
            SetFocus(e);
            SendMessageW(e, EM_SETSEL, 0, -1);
            return FALSE;  // focus set manually
        }
        case WM_COMMAND:
            if (LOWORD(wp) == IDOK) {
                auto* c = (SetTimeCtx*)GetWindowLongPtrW(d, DWLP_USER);
                wchar_t buf[128] = L"";
                GetDlgItemTextW(d, IDC_EDIT, buf, (int)std::size(buf));
                long long ms = ParseDurationMs(buf);
                if (ms <= 0) {
                    SetDlgItemTextW(d, IDC_ERROR,
                                    L"Invalid time. Try 7m, 28m, 1d12h or "
                                    L"2h20m.");
                    HWND e = GetDlgItem(d, IDC_EDIT);
                    SetFocus(e);
                    SendMessageW(e, EM_SETSEL, 0, -1);
                    return TRUE;
                }
                c->resultMs = ms;
                c->startNow = IsDlgButtonChecked(d, IDC_START) == BST_CHECKED;
                EndDialog(d, IDOK);
                return TRUE;
            }
            if (LOWORD(wp) == IDCANCEL) {
                EndDialog(d, IDCANCEL);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

// Returns true if a new time was entered.
bool ShowSetTimeDialog(Widget& w, long long& ms, bool& startNow) {
    constexpr WORD kButton = 0x0080, kEdit = 0x0081, kStatic = 0x0082;
    DlgTemplate t;
    t.Header(DS_SETFONT | DS_MODALFRAME | DS_CENTERMOUSE | WS_POPUP |
                 WS_CAPTION | WS_SYSMENU,
             6, 200, 80, w.index == 0 ? L"Set timer" : L"Set timer 2");
    t.Item(SS_LEFT, 7, 7, 186, 9, 0xFFFF, kStatic,
           L"Time (e.g. 7m, 28m, 1d12h, 2h20m, 1:30:00):");
    t.Item(ES_AUTOHSCROLL | WS_BORDER | WS_TABSTOP, 7, 18, 186, 13, IDC_EDIT,
           kEdit, L"");
    t.Item(SS_LEFT, 7, 34, 186, 9, IDC_ERROR, kStatic, L"");
    t.Item(BS_AUTOCHECKBOX | WS_TABSTOP, 7, 47, 100, 10, IDC_START, kButton,
           L"Start now");
    t.Item(BS_DEFPUSHBUTTON | WS_TABSTOP, 89, 60, 50, 14, IDOK, kButton,
           L"OK");
    t.Item(BS_PUSHBUTTON | WS_TABSTOP, 143, 60, 50, 14, IDCANCEL, kButton,
           L"Cancel");

    SetTimeCtx ctx{&w, 0,
                   Wh_GetIntValue(Key(L"setTimeStartNow").c_str(), 1) != 0};
    INT_PTR r = DialogBoxIndirectParamW(g_hinst, t.Get(), w.hwnd,
                                        SetTimeDlgProc, (LPARAM)&ctx);
    if (r != IDOK) {
        return false;
    }
    Wh_SetIntValue(Key(L"setTimeStartNow").c_str(), ctx.startNow ? 1 : 0);
    ms = ctx.resultMs;
    startNow = ctx.startNow;
    return true;
}

// ---------------------------------------------------------------------------
// Window
// ---------------------------------------------------------------------------

// One redraw per second, resynced to the wall clock on every tick so the
// readout and hands stay aligned to the real second boundary even if
// Windows delays or coalesces the timer (which matters over the long runs
// this widget is meant for).
UINT TickIntervalMs(const Widget& w) {
    return (UINT)(RemainingMs(w) % 1000) + 10;
}

void UpdateTimers(Widget& w) {
    if (w.running) {
        SetTimer(w.hwnd, TIMER_TICK, TickIntervalMs(w), nullptr);
    } else {
        KillTimer(w.hwnd, TIMER_TICK);
    }
    if (w.finished) {
        SetTimer(w.hwnd, TIMER_ALERT, 500, nullptr);
    } else {
        KillTimer(w.hwnd, TIMER_ALERT);
        w.blinkOn = false;
        StopSound(w);
    }
}

void OnStateChanged(Widget& w) {
    SaveState(w);
    UpdateTimers(w);
    Render(w);
}

void Finish(Widget& w, bool playSound) {
    w.running = false;
    w.finished = true;
    w.remainingMs = 0;
    w.blinkOn = true;
    w.alertTicks = 0;
    w.alarmAudible = playSound && g_set.sound != SoundMode::None;
    if (w.alarmAudible) {
        PlayAlarm(w);
    }
    OnStateChanged(w);
}

void ToggleTimer(Widget& w) {
    if (w.finished) {
        ResetTimer(w);
    } else if (w.running) {
        PauseTimer(w);
    } else {
        StartTimer(w);
    }
    OnStateChanged(w);
}

long long WheelStepSec(long long s, bool up) {
    long long ref = up ? s : s - 1;
    if (ref < 60) return 5;
    if (ref < 600) return 60;
    if (ref < 3600) return 300;
    if (ref < 6 * 3600) return 900;
    if (ref < 86400) return 3600;
    return 86400;
}

void OnWheel(Widget& w, int notches) {
    if (w.running) {
        return;
    }
    long long s = w.durationMs / 1000;
    while (notches > 0) {
        long long step = WheelStepSec(s, true);
        s = (s / step + 1) * step;
        notches--;
    }
    while (notches < 0) {
        long long step = WheelStepSec(s, false);
        s = ((s - 1) / step) * step;
        if (s < 5) {
            s = 5;
        }
        notches++;
    }
    SetDuration(w, s * 1000);
    OnStateChanged(w);
}

void SavePosition(const Widget& w) {
    RECT wr;
    GetWindowRect(w.hwnd, &wr);
    Wh_SetIntValue(Key(L"posX", w.index).c_str(), wr.left);
    Wh_SetIntValue(Key(L"posY", w.index).c_str(), wr.top);
    Wh_SetIntValue(Key(L"posSaved", w.index).c_str(), 1);
}

void GetInitialPos(const Widget& w, int& x, int& y) {
    if (Wh_GetIntValue(Key(L"posSaved", w.index).c_str(), 0)) {
        x = Wh_GetIntValue(Key(L"posX", w.index).c_str(), 0);
        y = Wh_GetIntValue(Key(L"posY", w.index).c_str(), 0);
        POINT pt{x + 20, y + 20};
        if (MonitorFromPoint(pt, MONITOR_DEFAULTTONULL)) {
            return;
        }
    }
    int S = MulDiv(g_set.size, GetDpiForSystem(), 96);
    if (w.index > 0 && g_w[0].hwnd) {
        // Next to the first timer.
        RECT r0;
        GetWindowRect(g_w[0].hwnd, &r0);
        x = r0.left - S - 20;
        y = r0.top;
        POINT pt{x + 20, y + 20};
        if (MonitorFromPoint(pt, MONITOR_DEFAULTTONULL)) {
            return;
        }
    }
    RECT wa;
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
    x = wa.right - S - 40 - w.index * (S + 20);
    y = wa.top + 40;
}

LRESULT CALLBACK WndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp);

bool CreateWidgetWindow(Widget& w) {
    if (w.hwnd || g_stopping) {
        return w.hwnd != nullptr;
    }
    RestoreState(w);
    int x, y;
    GetInitialPos(w, x, y);
    DWORD ex = WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
               (g_set.topmost ? WS_EX_TOPMOST : 0);
    HWND h = CreateWindowExW(ex, kClassName,
                             w.index == 0 ? L"Analog Timer" : L"Analog Timer 2",
                             WS_POPUP, x, y, 16, 16, nullptr, nullptr, g_hinst,
                             &w);
    if (!h) {
        Wh_Log(L"CreateWindowEx failed: %u", GetLastError());
        return false;
    }
    Render(w);
    ShowWindow(h, SW_SHOWNOACTIVATE);
    if (w.running && RemainingMs(w) <= 0) {
        // The trigger moment already passed before this widget (re)opened:
        // either the app wasn't running when the timer ended (closed, OS
        // sign-out, restart), or this is the second timer being reopened
        // after it finished while closed. Ring only if it ended moments
        // ago; for anything older, show it as finished without a sound.
        long long overdueMs = (NowFt() - w.endFt) / 10000;
        Finish(w, overdueMs <= kMissedAlarmGraceMs);
    } else {
        w.blinkOn = w.finished;
        UpdateTimers(w);
        Render(w);
    }
    return true;
}

void ShowMenu(Widget& w, POINT pt) {
    HMENU menu = CreatePopupMenu();
    const wchar_t* toggle = w.finished  ? L"Dismiss"
                            : w.running ? L"Pause"
                            : IsPaused(w) ? L"Resume"
                                          : L"Start";
    AppendMenuW(menu, MF_STRING, ID_TOGGLE, toggle);
    AppendMenuW(menu, MF_STRING, ID_RESET, L"Reset");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, ID_SET_TIME, L"Set time...");

    HMENU sub = CreatePopupMenu();
    long long def = g_set.durationMs[w.index];
    std::wstring defText = L"Default (" + FormatLong(def / 1000) + L")";
    AppendMenuW(sub, MF_STRING | (w.durationMs == def ? MF_CHECKED : 0),
                ID_DEFAULT, defText.c_str());
    if (!g_set.presetsMs.empty()) {
        AppendMenuW(sub, MF_SEPARATOR, 0, nullptr);
    }
    for (size_t i = 0; i < g_set.presetsMs.size(); i++) {
        std::wstring t = FormatLong(g_set.presetsMs[i] / 1000);
        bool checked = w.durationMs == g_set.presetsMs[i] && w.durationMs != def;
        AppendMenuW(sub, MF_STRING | (checked ? MF_CHECKED : 0),
                    ID_PRESET_BASE + (UINT)i, t.c_str());
    }
    AppendMenuW(menu, MF_POPUP, (UINT_PTR)sub, L"Presets");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    if (w.index == 0) {
        AppendMenuW(menu, MF_STRING | (g_w[1].hwnd ? MF_GRAYED : 0),
                    ID_SECOND_TIMER, L"Open second timer");
    } else {
        AppendMenuW(menu, MF_STRING, ID_SECOND_TIMER, L"Close this timer");
    }
    bool testPlaying = !w.finished && IsSoundPlaying(w);
    AppendMenuW(menu, MF_STRING, ID_TEST_SOUND,
                testPlaying ? L"Stop sound" : L"Test alarm sound");

    SetForegroundWindow(w.hwnd);
    UINT cmd = (UINT)TrackPopupMenu(
        menu, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_NONOTIFY, pt.x, pt.y, 0,
        w.hwnd, nullptr);
    PostMessageW(w.hwnd, WM_NULL, 0, 0);
    DestroyMenu(menu);

    if (cmd == ID_TOGGLE) {
        ToggleTimer(w);
    } else if (cmd == ID_RESET) {
        ResetTimer(w);
        OnStateChanged(w);
    } else if (cmd == ID_SET_TIME) {
        long long ms;
        bool startNow;
        if (ShowSetTimeDialog(w, ms, startNow) && w.hwnd) {
            SetDuration(w, ms);
            if (startNow) {
                StartTimer(w);
            }
            OnStateChanged(w);
        }
    } else if (cmd == ID_DEFAULT) {
        SetDuration(w, def);
        OnStateChanged(w);
    } else if (cmd >= ID_PRESET_BASE &&
               cmd < ID_PRESET_BASE + g_set.presetsMs.size()) {
        SetDuration(w, g_set.presetsMs[cmd - ID_PRESET_BASE]);
        OnStateChanged(w);
    } else if (cmd == ID_SECOND_TIMER) {
        if (w.index == 0) {
            if (CreateWidgetWindow(g_w[1])) {
                Wh_SetIntValue(Key(L"timer2Open").c_str(), 1);
            }
        } else {
            Wh_SetIntValue(Key(L"timer2Open").c_str(), 0);
            DestroyWindow(w.hwnd);
        }
    } else if (cmd == ID_TEST_SOUND) {
        if (testPlaying) {
            StopSound(w);
        } else {
            PlayAlarm(w);
        }
    }
}

LRESULT CALLBACK WndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCCREATE) {
        auto* cs = (CREATESTRUCTW*)lp;
        auto* nw = (Widget*)cs->lpCreateParams;
        nw->hwnd = h;
        SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)nw);
    }
    auto* w = (Widget*)GetWindowLongPtrW(h, GWLP_USERDATA);
    if (!w) {
        return DefWindowProcW(h, msg, wp, lp);
    }

    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK: {
            if (msg == WM_LBUTTONDBLCLK) {
                ResetTimer(*w);
                OnStateChanged(*w);
                w->ignoreUp = true;
            }
            w->pressed = true;
            w->dragging = false;
            GetCursorPos(&w->pressPt);
            RECT wr;
            GetWindowRect(h, &wr);
            w->pressWndPt = {wr.left, wr.top};
            SetCapture(h);
            return 0;
        }

        case WM_MOUSEMOVE: {
            if (!w->pressed) {
                break;
            }
            POINT pt;
            GetCursorPos(&pt);
            int dx = pt.x - w->pressPt.x, dy = pt.y - w->pressPt.y;
            if (!w->dragging && (abs(dx) > GetSystemMetrics(SM_CXDRAG) ||
                                 abs(dy) > GetSystemMetrics(SM_CYDRAG))) {
                w->dragging = true;
            }
            if (w->dragging) {
                SetWindowPos(h, nullptr, w->pressWndPt.x + dx,
                             w->pressWndPt.y + dy, 0, 0,
                             SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
            }
            return 0;
        }

        case WM_LBUTTONUP: {
            bool wasPressed = w->pressed;
            bool wasDragging = w->dragging;
            bool ignore = w->ignoreUp;
            w->pressed = false;
            w->dragging = false;
            w->ignoreUp = false;
            ReleaseCapture();
            if (!wasPressed) {
                return 0;
            }
            if (wasDragging) {
                SavePosition(*w);
            } else if (!ignore) {
                ToggleTimer(*w);
            }
            return 0;
        }

        case WM_CAPTURECHANGED:
            if (w->dragging) {
                SavePosition(*w);
            }
            w->pressed = false;
            w->dragging = false;
            return 0;

        case WM_MOUSEWHEEL: {
            w->wheelAccum += GET_WHEEL_DELTA_WPARAM(wp);
            int notches = w->wheelAccum / WHEEL_DELTA;
            w->wheelAccum -= notches * WHEEL_DELTA;
            if (notches) {
                OnWheel(*w, notches);
            }
            return 0;
        }

        case WM_CONTEXTMENU: {
            POINT pt{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            if (pt.x == -1 && pt.y == -1) {
                GetCursorPos(&pt);
            }
            ShowMenu(*w, pt);
            return 0;
        }

        case WM_TIMER:
            if (wp == TIMER_TICK) {
                if (w->running && RemainingMs(*w) <= 0) {
                    Finish(*w, true);
                } else {
                    Render(*w);
                    if (w->running) {
                        SetTimer(h, TIMER_TICK, TickIntervalMs(*w), nullptr);
                    }
                }
            } else if (wp == TIMER_ALERT) {
                w->blinkOn = !w->blinkOn;
                w->alertTicks++;
                if (w->alarmAudible && g_set.sound == SoundMode::Repeat &&
                    w->alertTicks <= 120 && w->alertTicks % 2 == 0) {
                    if (w->soundOpen) {
                        if (!IsSoundPlaying(*w)) {
                            mciSendStringW(
                                (L"play " + SoundAlias(*w) + L" from 0")
                                    .c_str(),
                                nullptr, 0, nullptr);
                        }
                    } else if (w->alertTicks % 4 == 0) {
                        MessageBeep(MB_ICONEXCLAMATION);
                    }
                }
                Render(*w);
            }
            return 0;

        case WM_DPICHANGED:
        case WM_DISPLAYCHANGE:
        case WM_SETTINGCHANGE:
            Render(*w);
            return 0;

        case WM_APP_RELOAD: {
            long long oldDuration[kTimers];
            for (int i = 0; i < kTimers; i++) {
                oldDuration[i] = g_set.durationMs[i];
            }
            LoadSettings(g_set);
            for (int i = 0; i < kTimers; i++) {
                Widget& x = g_w[i];
                if (g_set.durationMs[i] != oldDuration[i]) {
                    SetDuration(x, g_set.durationMs[i]);
                }
                if (x.hwnd) {
                    SetWindowPos(x.hwnd,
                                 g_set.topmost ? HWND_TOPMOST : HWND_NOTOPMOST,
                                 0, 0, 0, 0,
                                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                    OnStateChanged(x);
                }
                // A closed timer's state lives only in storage, and
                // RestoreState() starts fresh if the duration setting
                // changed, so there is nothing to update here.
            }
            return 0;
        }

        case WM_DESTROY:
            KillTimer(h, TIMER_TICK);
            KillTimer(h, TIMER_ALERT);
            StopSound(*w);
            SaveState(*w);
            w->hwnd = nullptr;
            w->pressed = w->dragging = false;
            if (w->index == 0) {
                g_mainHwnd = nullptr;
            }
            return 0;

        case WM_NCDESTROY:
            SetWindowLongPtrW(h, GWLP_USERDATA, 0);
            break;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

DWORD WINAPI WidgetThread(LPVOID) {
    // windhawk.exe's manifest already makes the whole process Per-Monitor V2
    // DPI aware, so no per-thread override is needed here.

    // Make sure this thread has a message queue for PostThreadMessage.
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    GdiplusStartupInput gsi;
    ULONG_PTR token = 0;
    if (GdiplusStartup(&token, &gsi, nullptr) != Ok) {
        Wh_Log(L"GdiplusStartup failed");
        return 1;
    }

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.style = CS_DBLCLKS;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = g_hinst;
    wc.hCursor = LoadCursor(nullptr, IDC_HAND);
    wc.lpszClassName = kClassName;
    RegisterClassExW(&wc);

    for (int i = 0; i < kTimers; i++) {
        g_w[i].index = i;
    }

    if (CreateWidgetWindow(g_w[0])) {
        g_mainHwnd = g_w[0].hwnd;
        if (Wh_GetIntValue(Key(L"timer2Open").c_str(), 0)) {
            CreateWidgetWindow(g_w[1]);
        }
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    g_mainHwnd = nullptr;
    for (int i = kTimers - 1; i >= 0; i--) {
        if (g_w[i].hwnd) {
            DestroyWindow(g_w[i].hwnd);
        }
    }
    UnregisterClassW(kClassName, g_hinst);
    GdiplusShutdown(token);
    return 0;
}

HMODULE GetSelfModule() {
    HMODULE m = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&GetSelfModule, &m);
    return m;
}

}  // namespace

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------

BOOL WhTool_ModInit() {
    Wh_Log(L"Init");

    g_hinst = GetSelfModule();
    g_storeSuffix = GetUserSidSuffix();
    LoadSettings(g_set);
    g_stopping = false;
    g_thread = CreateThread(nullptr, 0, WidgetThread, nullptr, 0, &g_threadId);
    return g_thread != nullptr;
}

void WhTool_ModUninit() {
    Wh_Log(L"Uninit");
    g_stopping = true;
    if (g_thread) {
        // WM_QUIT also ends any open menu or dialog loop on that thread.
        for (int i = 0; i < 100; i++) {
            PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
            if (WaitForSingleObject(g_thread, 100) == WAIT_OBJECT_0) {
                break;
            }
        }
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L"SettingsChanged");
    HWND h = g_mainHwnd;
    if (h) {
        PostMessageW(h, WM_APP_RELOAD, 0, 0);
    }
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

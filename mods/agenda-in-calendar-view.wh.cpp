// ==WindhawkMod==
// @id              agenda-in-calendar-view
// @name            Agenda in Calendar View
// @description     Show events in the calendar of the Notification Centre, like in Windows 10
// @version         1.4
// @author          lonfro
// @github          https://github.com/lonfro
// @include         ShellExperienceHost.exe
// @include         ShellHost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject
// @license         GPL-3.0-only
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Agenda in Calendar View
![Agenda in Calendar](https://i.imgur.com/lQhwoAL.png)
## Bring back the Windows 10 Agenda to Windows 11

This mod brings the Windows 10-style agenda to Windows 11, allowing you to quickly and conveniently view your events from the Notification Centre.

It supports `.ics` files from both local and remote locations, including Google, Outlook, and Apple Calendar.

## Details
![event](https://i.imgur.com/EkWnp1c.png)

The details shown include:
- Event name
- Event description
- Location
- Starting and ending time
- URL

## Additional features
**Additional features include:**

Keyboard navigation:

- You can move backward by a day or forward by a day using the left and right arrow keys.

Multiple sources:

- You can add multiple sources, and assign colours to individual sources to help differentiate them
- Choose **None** to omit that source from calendar density bars and use the normal event border.

Customising whether the calendar is shown inline or as a popup:

![comparison](https://i.imgur.com/wUAJo9P.png)

Collapsible notification centre:

- Optionally adds a collapse/expand button to the notification centre banner to toggle notifications.

Hiding the focus panel:

![comparison](https://i.imgur.com/xurxfJ9.png)

Setting a maximum height (before it starts scrolling):

![scrollViewer](https://i.imgur.com/c9i40PA.png)


## Notes
- Events are refreshed every time the notification pane is opened.
    - If events can't be fetched (e.g. no internet connection), previously-fetched events are shown.
    - You can click the Refresh button in the calendar header at any time to force a refresh.
- The mod resiliently accepts errors; if you have a problem, enable logging.
- For each source that is an `http://` or `https://` URL, the mod downloads that URL (a plain GET; nothing else is sent) when the notification centre opens, at most once per *Minimum time between fetches*, and whenever you click Refresh. It contacts no other servers. Use local `.ics` files if you don't want any network access.

## FAQ
**Updating from v1.2 or earlier:**
- If you are updating from v1.2 or earlier, your existing calendar sources will continue to be loaded. However, because the configuration format was upgraded to support per-source colours, opening the settings dialog may show empty source inputs. Please re-enter your .ics path or URL in the settings before saving to retain your calendar sources.

**How do I sync my Google Calendar?**
* Follow [this](https://support.google.com/calendar/answer/37648?hl=en#zippy=%2Cget-your-calendar-view-only:~:text=Get%20your%20calendar,other%20calendar%20application.) guide to get a remote `.ics` link to your calendar.

**How do I sync my Outlook Calendar?**

* Warning: this may be restricted/hidden on accounts managed by an organisation!

1) Go to Outlook Calendar
2) Open Settings
3) Click "Shared calendars" in the second column
4) Publish your calendar under the "Publish a calendar" section
5) Copy the `.ics` link to this mod's settings

**How do I sync my Apple Calendar?**

For an iCloud calendar that updates automatically:

1. Open [iCloud Calendar](https://www.icloud.com/calendar/) and sign in.
2. In the sidebar, open the calendar's information button:
[guide](https://i.imgur.com/nhx1xco.png)
3. Turn on **Public Calendar**, copy the link, then press "Save":
[guide](https://i.imgur.com/hYYBGNX.png)
4. Replace the `webcal://` prefix with `https://` - it should look like: ```https://p180-caldav.icloud.com/published/2/...```
5. Paste the resulting URL into a calendar source in the mod settings.

**My local `.ics` file does not work!**

- First try going to its Properties in File Explorer, and ticking "Unblock".
- If that doesn't work, grant read permissions on your file to AppContainers by running:

  `icacls "C:\path\to\calendar.ics" /grant "*S-1-15-2-1:(R)"`

  in PowerShell.

  This allows `ShellExperienceHost.exe` and `ShellHost.exe`, which host the calendar pane, to access your calendar file.

   *Note: `*S-1-15-2-1` grants read permissions to ALL APPLICATION PACKAGES (all UWP/packaged apps).*
*/
// ==/WindhawkModReadme==



// ==WindhawkModSettings==
/*
- icsPath:
  - - path: ""
      $name: Source
      $description: Local file path or remote URL to the .ics calendar file.
    - colour: default
      $name: Colour
      $options:
      - default: Default
      - none: None
      - red: Red
      - green: Green
      - blue: Blue
      - orange: Orange
      - yellow: Yellow
      - pink: Pink
  $name: Path to .ics
  $description: |
    Local file path or remote URL to the .ics calendar file.
    Read the FAQ if you have issues with local files.
    Note for users updating from v1.2 or earlier: If your calendar sources appear empty in settings, re-enter your .ics path/URL before saving to retain your calendar configuration.
- applyColorsOnEventBorders: true
  $name: Apply colours on borders of events
  $description: Show set colour on the border of events.
- hideCompletedEvents: false
  $name: Hide completed events
  $description: |
    Hide events upon completion time. Events without ending times are hidden on the next day.
- maxDescriptionLines: 0
  $name: Max number of lines in description
  $description: |
    Maximum number of lines that are shown in an event's description. If the description is longer than this limit, a "Show more" button will reveal the entire description.
    Set to 0 to disable this limit.
- groupingMode: inline
  $name: Calendar pane mode
  $description: |
    When in inline mode, the calendar pane is shown in its own row, rather than as a popup.
    Note that this may cause the notifications pane to not be visible on shorter monitors. You can mitigate this by setting a constraint on the height of the calendar pane when it is expanded.
  $options:
  - inline: "Inline: show in separate row"
  - popup: "Popup: show as dismissable overlay"
- calendarPosition: above
  $name: Calendar position
  $description: Show calendar above or below the agenda
  $options:
  - above: Show calendar above agenda
  - below: Show calendar below agenda
- buttonsPosition: above
  $name: Buttons position
  $description: Show buttons (previous/next day, calendar toggle, refresh) above or below the agenda
  $options:
  - above: Show buttons above agenda
  - below: Show buttons below agenda
- numberOfWeeksInView: 6
  $name: Number of weeks shown in calendar
  $description: |
    The number of weeks that the calendar shows when expanded (valid range: 2 to 8 weeks, default: 6).
    This setting only applies for when the calendar is in "inline" mode.
- maxHeightCollapsed: 0
  $name: Max height of agenda (calendar collapsed/popup)
  $description: |
    Maximum visible height of the events list in pixels before the list starts to scroll. Set to 0 for no limit.
    This constraint applies for when the calendar is collapsed in inline mode or when the calendar is in popup mode.
- maxHeightExpanded: 200
  $name: Max height of agenda (calendar expanded)
  $description: |
    Maximum visible height of the events list in pixels before the list starts to scroll. Set to 0 for no limit.
    This constraint applies for when the calendar is expanded in inline mode. It has no effect when the calendar is in popup mode.
- timeColumnWidth: 65
  $name: Time column width (in pixels)
  $description: |
    Width of the time column in pixels to keep event titles aligned across cards.
    Set to 0 for automatic width.
- hideFocusSession: true
  $name: Hide Focus Session
  $description: Hide the Focus Session control in the calendar/notification center flyout.
- minFetchInterval: 5
  $name: Minimum time between fetches
  $description: |
    Minimum time (in minutes) between fetches when opening the notification pane.
    Setting to 0 means .ics is always fetched when the notification pane is opened.
- keyboardShortcuts: true
  $name: Keyboard shortcuts
  $description: Use left and right arrow keys to move backward and forward by a single day respectively
- collapsibleNotificationCenter: false
  $name: Collapsible notification centre
  $description: Add an expand/collapse button to the notification centre banner to collapse/expand notifications.
*/
// ==/WindhawkModSettings==

// Parts of the mod were ported from the "Start Menu Styler" mod by m417z
// This includes:
// - The injection hook into the Notification Centre
// For this reason, the original author's license has been attached:

// Copyright (C) 2026 m417z
// Copyright (C) 2026 lonfro
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.

// Modified by lonfro in 2026.
// Original work by m417z.

#include <windows.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <limits>
#include <memory>
#include <mutex>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#undef GetCurrentTime



#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Globalization.h>
#include <winrt/Windows.System.UserProfile.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Documents.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

#include <windhawk_utils.h>

#include <cstdio>
#include <cwchar>
#include <cwctype>

namespace wf = winrt::Windows::Foundation;
namespace ws = winrt::Windows::System;
namespace wsup = winrt::Windows::System::UserProfile;
namespace wg = winrt::Windows::Globalization;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxd = winrt::Windows::UI::Xaml::Documents;
namespace wuxi = winrt::Windows::UI::Xaml::Input;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuc = winrt::Windows::UI::Core;

std::atomic<ULONGLONG> g_lastOpenTick = 0;
std::atomic<ULONGLONG> g_lastFetchTick = 0;

// Returns the user's preferred first day of the week via
// Windows.System.UserProfile.GlobalizationPreferences.WeekStartsOn()
// which returns Windows.Globalization.DayOfWeek — the same type CalendarView.FirstDayOfWeek expects.
wg::DayOfWeek GetSystemFirstDayOfWeek() {
    try {
        return wsup::GlobalizationPreferences::WeekStartsOn();
    } catch (...) {}
    return wg::DayOfWeek::Sunday; // safe fallback
}

inline void NormalizeSystemTime(SYSTEMTIME& st) {
    FILETIME ft{};
    if (SystemTimeToFileTime(&st, &ft)) {
        FileTimeToSystemTime(&ft, &st);
    }
}

inline SYSTEMTIME ShiftLocalDate(const SYSTEMTIME& stLocal, int deltaDays) {
    if (deltaDays == 0)
        return stLocal;
    FILETIME ft{};
    SystemTimeToFileTime(&stLocal, &ft);
    ULARGE_INTEGER uli;
    uli.LowPart = ft.dwLowDateTime;
    uli.HighPart = ft.dwHighDateTime;
    ULONGLONG dayTicks = 864000000000ULL;
    if (deltaDays > 0) {
        uli.QuadPart += (ULONGLONG)deltaDays * dayTicks;
    } else {
        uli.QuadPart -= (ULONGLONG)(-deltaDays) * dayTicks;
    }
    ft.dwLowDateTime = uli.LowPart;
    ft.dwHighDateTime = uli.HighPart;
    SYSTEMTIME result{};
    FileTimeToSystemTime(&ft, &result);
    return result;
}

inline int64_t ToFileTimeDays(const SYSTEMTIME& st) {
    SYSTEMTIME dOnly = st;
    dOnly.wHour = dOnly.wMinute = dOnly.wSecond = dOnly.wMilliseconds = 0;
    FILETIME ft{};
    SystemTimeToFileTime(&dOnly, &ft);
    ULARGE_INTEGER uli;
    uli.LowPart = ft.dwLowDateTime;
    uli.HighPart = ft.dwHighDateTime;
    return static_cast<int64_t>(uli.QuadPart / 864000000000ULL);
}

inline int DaysBetween(const SYSTEMTIME& from, const SYSTEMTIME& to) {
    return static_cast<int>(ToFileTimeDays(to) - ToFileTimeDays(from));
}

inline int CompareDateOnly(const SYSTEMTIME& a, const SYSTEMTIME& b) {
    if (a.wYear != b.wYear)
        return (a.wYear < b.wYear) ? -1 : 1;
    if (a.wMonth != b.wMonth)
        return (a.wMonth < b.wMonth) ? -1 : 1;
    if (a.wDay != b.wDay)
        return (a.wDay < b.wDay) ? -1 : 1;
    return 0;
}

inline int GetDaysInMonth(int year, int month) {
    static const int days[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2) {
        bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        return isLeap ? 29 : 28;
    }
    if (month >= 1 && month <= 12) return days[month];
    return 30;
}

inline std::wstring FormatDateYmd(const SYSTEMTIME& st) {
    WCHAR buf[16];
    swprintf_s(buf, L"%04d%02d%02d", st.wYear, st.wMonth, st.wDay);
    return std::wstring(buf);
}

inline SYSTEMTIME ApplyOffsetToUtc(const SYSTEMTIME& stRaw, int offsetMinutes) {
    FILETIME ft{};
    SystemTimeToFileTime(&stRaw, &ft);
    ULARGE_INTEGER uli;
    uli.LowPart = ft.dwLowDateTime;
    uli.HighPart = ft.dwHighDateTime;

    int64_t offsetTicks = static_cast<int64_t>(offsetMinutes) * 600000000LL;
    int64_t utcTicks = static_cast<int64_t>(uli.QuadPart) - offsetTicks;
    if (utcTicks < 0)
        utcTicks = 0;
    uli.QuadPart = static_cast<ULONGLONG>(utcTicks);

    ft.dwLowDateTime = uli.LowPart;
    ft.dwHighDateTime = uli.HighPart;
    SYSTEMTIME stUtc{};
    FileTimeToSystemTime(&ft, &stUtc);
    return stUtc;
}

inline SYSTEMTIME TzToSystemLocal(const SYSTEMTIME& stRaw, int offsetMinutes) {
    SYSTEMTIME stUtc = ApplyOffsetToUtc(stRaw, offsetMinutes);
    SYSTEMTIME stLocal{};
    if (SystemTimeToTzSpecificLocalTime(nullptr, &stUtc, &stLocal)) {
        return stLocal;
    }
    return stUtc;
}

inline SYSTEMTIME ToLocal(const SYSTEMTIME& stUtc, bool isUtc) {
    if (!isUtc)
        return stUtc;
    SYSTEMTIME stLocal{};
    if (SystemTimeToTzSpecificLocalTime(nullptr, &stUtc, &stLocal)) {
        return stLocal;
    }
    return stUtc;
}

enum class RecurrenceFreq {
    None,
    Daily,
    Weekly,
    Monthly,
    Yearly
};

struct ByDayItem {
    int ord = 0;        // 0 = every; +1 = 1st, +2 = 2nd, -1 = last, -2 = 2nd-to-last, etc.
    int dayOfWeek = 0;  // 0 = Sun, 1 = Mon, ..., 6 = Sat (matching SYSTEMTIME wDayOfWeek)
};

struct RecurrenceRule {
    RecurrenceFreq freq = RecurrenceFreq::None;
    int interval = 1;
    int count = 0;  // 0 = unlimited
    SYSTEMTIME untilUtc{};
    bool hasUntil = false;
    uint8_t byDayMask = 0;  // bit 0 = Sun, 1 = Mon, ..., 6 = Sat
    std::vector<ByDayItem> byDays;
    std::vector<int> byMonthDays;
    int wkst = 1; // 0 = Sun, 1 = Mon, ..., 6 = Sat (RFC 5545 default: 1 = Monday)
};

struct CalendarEvent {
    std::wstring uid;
    std::wstring recurrenceId;
    std::wstring status;
    SYSTEMTIME startLocal{};
    SYSTEMTIME endLocal{};
    bool hasEnd = false;
    bool isAllDay = false;
    ULONGLONG sortKey = 0;
    std::wstring name;
    std::wstring location;
    std::wstring notes;
    std::wstring url;
    bool hasRRule = false;
    RecurrenceRule rrule;
    std::vector<std::wstring> exDates;
    std::wstring source;
};

std::vector<CalendarEvent> g_allParsedEvents;
std::mutex g_eventsMutex;

struct IcsSourceConfig {
    std::wstring source;
    std::wstring colour;
};

struct ModSettings {
    std::vector<IcsSourceConfig> sources;
    std::vector<std::wstring> sourcePaths;
    bool applyColorsOnEventBorders{true};
    bool hideCompletedEvents{false};
    int maxDescriptionLines{};
    bool isCalendarAboveAgenda{true};
    bool isButtonsAboveAgenda{true};
    bool isInlineCalendarMode{true};
    int numberOfWeeksInView{6};
    int maxHeightCollapsed{0};
    int maxHeightExpanded{200};
    int timeColumnWidth{65};
    bool hideFocusSession{true};
    int minFetchInterval{5};
    bool keyboardShortcuts{true};
    bool collapsibleNotificationCenter{false};
};

ModSettings g_settings;

struct CalendarCacheEntry {
    std::wstring cachedContent;
    std::vector<CalendarEvent> cachedEvents;
    FILETIME lastLocalFileWriteTime{};
    ULONGLONG lastSuccessfulFetchTick = 0;
};

std::mutex g_cacheMutex;
std::mutex g_watcherMutex;
std::unordered_map<std::wstring, CalendarCacheEntry> g_calendarCaches;

inline int SafeParseIntW(const std::wstring& s, size_t pos, size_t len) {
    if (pos + len > s.size())
        return 0;
    int val = 0;
    for (size_t i = 0; i < len; ++i) {
        wchar_t c = s[pos + i];
        if (c < L'0' || c > L'9')
            return 0;
        val = val * 10 + (c - L'0');
    }
    return val;
}

inline bool ParseIcsDateTimeW(const std::wstring& val, SYSTEMTIME& st, bool& isUtc) {
    ZeroMemory(&st, sizeof(st));
    isUtc = false;
    bool hasTime = false;
    if (val.length() >= 8) {
        st.wYear = (WORD)SafeParseIntW(val, 0, 4);
        st.wMonth = (WORD)SafeParseIntW(val, 4, 2);
        st.wDay = (WORD)SafeParseIntW(val, 6, 2);
    }
    if (val.length() >= 15 && (val[8] == L'T' || val[8] == L't')) {
        hasTime = true;
        st.wHour = (WORD)SafeParseIntW(val, 9, 2);
        st.wMinute = (WORD)SafeParseIntW(val, 11, 2);
        st.wSecond = (WORD)SafeParseIntW(val, 13, 2);
    }
    if (!val.empty() && (val.back() == L'Z' || val.back() == L'z')) {
        isUtc = true;
    }
    NormalizeSystemTime(st);
    return hasTime;
}

inline bool MatchesExDate(const std::wstring& exDateStr, const SYSTEMTIME& tDate, const std::wstring& targetYmd) {
    if (exDateStr.find(targetYmd) != std::wstring::npos) {
        return true;
    }
    SYSTEMTIME stEx{};
    bool isUtc = false;
    if (ParseIcsDateTimeW(exDateStr, stEx, isUtc)) {
        SYSTEMTIME localEx = isUtc ? ToLocal(stEx, true) : stEx;
        if (localEx.wYear == tDate.wYear && localEx.wMonth == tDate.wMonth && localEx.wDay == tDate.wDay) {
            return true;
        }
    }
    return false;
}

inline int ParseUtcOffsetMinutes(const std::wstring& s) {
    size_t first = s.find_first_not_of(L" \t\r\n");
    if (first == std::wstring::npos)
        return 0;
    size_t last = s.find_last_not_of(L" \t\r\n");
    std::wstring offsetStr = s.substr(first, last - first + 1);

    size_t start = 0;
    int sign = 1;
    if (offsetStr[0] == L'+') {
        sign = 1;
        start = 1;
    } else if (offsetStr[0] == L'-') {
        sign = -1;
        start = 1;
    }
    if (start + 4 <= offsetStr.size()) {
        if (iswdigit(offsetStr[start]) && iswdigit(offsetStr[start + 1]) &&
            iswdigit(offsetStr[start + 2]) && iswdigit(offsetStr[start + 3])) {
            int hours = (offsetStr[start] - L'0') * 10 + (offsetStr[start + 1] - L'0');
            int mins = (offsetStr[start + 2] - L'0') * 10 + (offsetStr[start + 3] - L'0');
            return sign * (hours * 60 + mins);
        }
    }
    return 0;
}

inline std::wstring TrimW(const std::wstring& s) {
    size_t start = 0;
    while (start < s.size() && (s[start] == L' ' || s[start] == L'\t' ||
                                s[start] == L'\r' || s[start] == L'\n')) {
        start++;
    }
    size_t end = s.size();
    while (end > start &&
           (s[end - 1] == L' ' || s[end - 1] == L'\t' ||
            s[end - 1] == L'\r' || s[end - 1] == L'\n')) {
        end--;
    }
    return s.substr(start, end - start);
}

inline bool ParseByDayToken(const std::wstring& rawToken, ByDayItem& item) {
    std::wstring token = TrimW(rawToken);
    if (token.size() < 2)
        return false;
    std::wstring dayCode = token.substr(token.size() - 2);
    int dow = -1;
    if (dayCode == L"SU") dow = 0;
    else if (dayCode == L"MO") dow = 1;
    else if (dayCode == L"TU") dow = 2;
    else if (dayCode == L"WE") dow = 3;
    else if (dayCode == L"TH") dow = 4;
    else if (dayCode == L"FR") dow = 5;
    else if (dayCode == L"SA") dow = 6;
    else return false;

    item.dayOfWeek = dow;
    item.ord = 0;
    if (token.size() > 2) {
        std::wstring prefix = token.substr(0, token.size() - 2);
        try {
            item.ord = std::stoi(prefix);
        } catch (...) {
            item.ord = 0;
        }
    }
    return true;
}

inline RecurrenceRule ParseRRule(const std::wstring& rruleStr) {
    RecurrenceRule rule;
    std::wstringstream ss(rruleStr);
    std::wstring part;
    while (std::getline(ss, part, L';')) {
        size_t eq = part.find(L'=');
        if (eq == std::wstring::npos)
            continue;
        std::wstring key = part.substr(0, eq);
        std::wstring val = part.substr(eq + 1);

        if (key == L"FREQ") {
            if (val == L"DAILY") rule.freq = RecurrenceFreq::Daily;
            else if (val == L"WEEKLY") rule.freq = RecurrenceFreq::Weekly;
            else if (val == L"MONTHLY") rule.freq = RecurrenceFreq::Monthly;
            else if (val == L"YEARLY") rule.freq = RecurrenceFreq::Yearly;
        } else if (key == L"INTERVAL") {
            try { rule.interval = std::stoi(val); } catch (...) { rule.interval = 1; }
            if (rule.interval <= 0) rule.interval = 1;
        } else if (key == L"COUNT") {
            try { rule.count = std::stoi(val); } catch (...) { rule.count = 0; }
        } else if (key == L"UNTIL") {
            bool isUtc = false;
            SYSTEMTIME stUntil{};
            ParseIcsDateTimeW(val, stUntil, isUtc);
            if (stUntil.wYear > 0 && stUntil.wMonth > 0 && stUntil.wDay > 0) {
                rule.untilUtc = stUntil;
                rule.hasUntil = true;
            }
        } else if (key == L"BYDAY") {
            std::wstringstream dayss(val);
            std::wstring dayToken;
            while (std::getline(dayss, dayToken, L',')) {
                ByDayItem item;
                if (ParseByDayToken(dayToken, item)) {
                    rule.byDays.push_back(item);
                    rule.byDayMask |= (1 << item.dayOfWeek);
                }
            }
        } else if (key == L"BYMONTHDAY") {
            std::wstringstream mds(val);
            std::wstring mdToken;
            while (std::getline(mds, mdToken, L',')) {
                std::wstring token = TrimW(mdToken);
                try {
                    int dayVal = std::stoi(token);
                    if (dayVal >= -31 && dayVal <= 31 && dayVal != 0) {
                        rule.byMonthDays.push_back(dayVal);
                    }
                } catch (...) {
                }
            }
        } else if (key == L"WKST") {
            std::wstring w = TrimW(val);
            if (w == L"SU") rule.wkst = 0;
            else if (w == L"MO") rule.wkst = 1;
            else if (w == L"TU") rule.wkst = 2;
            else if (w == L"WE") rule.wkst = 3;
            else if (w == L"TH") rule.wkst = 4;
            else if (w == L"FR") rule.wkst = 5;
            else if (w == L"SA") rule.wkst = 6;
        }
    }
    return rule;
}

inline bool IsEventCompleted(const CalendarEvent& ev, const SYSTEMTIME& nowLocal) {
    if (ev.hasEnd && !ev.isAllDay) {
        FILETIME ftEnd{}, ftNow{};
        if (SystemTimeToFileTime(&ev.endLocal, &ftEnd) && SystemTimeToFileTime(&nowLocal, &ftNow)) {
            ULARGE_INTEGER uEnd, uNow;
            uEnd.LowPart = ftEnd.dwLowDateTime; uEnd.HighPart = ftEnd.dwHighDateTime;
            uNow.LowPart = ftNow.dwLowDateTime; uNow.HighPart = ftNow.dwHighDateTime;
            return uNow.QuadPart >= uEnd.QuadPart;
        }
        return false;
    } else {
        if (ev.isAllDay && ev.hasEnd) {
            if (CompareDateOnly(ev.startLocal, ev.endLocal) < 0) {
                return CompareDateOnly(nowLocal, ev.endLocal) >= 0;
            } else {
                return CompareDateOnly(nowLocal, ev.endLocal) > 0;
            }
        }
        return CompareDateOnly(nowLocal, ev.startLocal) > 0;
    }
}

inline bool GetHideCompletedEventsSetting() {
    return g_settings.hideCompletedEvents;
}

inline bool EventOccursOnDate(const CalendarEvent& ev, const SYSTEMTIME& tDate) {
    if (ev.isAllDay && ev.hasEnd) {
        FILETIME ftStart{}, ftEnd{}, ftTarget{};
        SYSTEMTIME sOnly = ev.startLocal;
        sOnly.wHour = sOnly.wMinute = sOnly.wSecond = sOnly.wMilliseconds = 0;
        SYSTEMTIME eOnly = ev.endLocal;
        eOnly.wHour = eOnly.wMinute = eOnly.wSecond = eOnly.wMilliseconds = 0;
        SYSTEMTIME tOnly = tDate;
        tOnly.wHour = tOnly.wMinute = tOnly.wSecond = tOnly.wMilliseconds = 0;
        SystemTimeToFileTime(&sOnly, &ftStart);
        SystemTimeToFileTime(&eOnly, &ftEnd);
        SystemTimeToFileTime(&tOnly, &ftTarget);
        ULARGE_INTEGER uStart{}, uEnd{}, uTarget{};
        uStart.LowPart = ftStart.dwLowDateTime;
        uStart.HighPart = ftStart.dwHighDateTime;
        uEnd.LowPart = ftEnd.dwLowDateTime;
        uEnd.HighPart = ftEnd.dwHighDateTime;
        uTarget.LowPart = ftTarget.dwLowDateTime;
        uTarget.HighPart = ftTarget.dwHighDateTime;

        if (uTarget.QuadPart >= uStart.QuadPart &&
            uTarget.QuadPart < uEnd.QuadPart) {
            return true;
        } else if (uStart.QuadPart == uEnd.QuadPart &&
                   uTarget.QuadPart == uStart.QuadPart) {
            return true;
        }
    } else {
        if (ev.startLocal.wYear == tDate.wYear &&
            ev.startLocal.wMonth == tDate.wMonth &&
            ev.startLocal.wDay == tDate.wDay) {
            return true;
        } else if (ev.hasEnd) {
            if (CompareDateOnly(ev.startLocal, tDate) < 0 &&
                CompareDateOnly(tDate, ev.endLocal) <= 0) {
                if (CompareDateOnly(tDate, ev.endLocal) < 0 ||
                    (ev.endLocal.wHour > 0 || ev.endLocal.wMinute > 0 ||
                     ev.endLocal.wSecond > 0)) {
                    return true;
                }
            }
        }
    }
    return false;
}

inline bool MatchesByDayItem(const ByDayItem& item, const SYSTEMTIME& candDate) {
    if (candDate.wDayOfWeek != item.dayOfWeek) {
        return false;
    }
    if (item.ord == 0) {
        return true;
    }
    if (item.ord > 0) {
        int nth = (candDate.wDay - 1) / 7 + 1;
        return nth == item.ord;
    } else {
        int daysInMonth = GetDaysInMonth(candDate.wYear, candDate.wMonth);
        int daysFromEnd = daysInMonth - candDate.wDay;
        int negNth = -(daysFromEnd / 7 + 1);
        return negNth == item.ord;
    }
}

inline bool MatchesByMonthDay(int d, const SYSTEMTIME& candDate) {
    if (d > 0) {
        return candDate.wDay == d;
    } else if (d < 0) {
        int daysInMonth = GetDaysInMonth(candDate.wYear, candDate.wMonth);
        return candDate.wDay == (daysInMonth + 1 + d);
    }
    return false;
}

inline bool RecurrenceMatchesDate(const CalendarEvent& ev, const SYSTEMTIME& candDate) {
    if (CompareDateOnly(candDate, ev.startLocal) < 0) {
        return false;
    }

    if (ev.rrule.hasUntil) {
        SYSTEMTIME untilLocal = TzToSystemLocal(ev.rrule.untilUtc, 0);
        if (CompareDateOnly(candDate, untilLocal) > 0) {
            return false;
        }
    }

    int interval = (ev.rrule.interval > 0) ? ev.rrule.interval : 1;

    if (ev.rrule.freq == RecurrenceFreq::Daily) {
        if (ev.rrule.byDayMask != 0) {
            if ((ev.rrule.byDayMask & (1 << candDate.wDayOfWeek)) == 0) {
                return false;
            }
        }
        int days = DaysBetween(ev.startLocal, candDate);
        if (days < 0 || (days % interval != 0)) {
            return false;
        }
        int occIndex = days / interval;
        if (ev.rrule.count > 0 && occIndex >= ev.rrule.count) {
            return false;
        }
        return true;
    } else if (ev.rrule.freq == RecurrenceFreq::Weekly) {
        uint8_t mask = ev.rrule.byDayMask;
        if (mask == 0) {
            mask = (1 << ev.startLocal.wDayOfWeek);
        }
        if ((mask & (1 << candDate.wDayOfWeek)) == 0) {
            return false;
        }

        int wkst = (ev.rrule.wkst >= 0 && ev.rrule.wkst <= 6) ? ev.rrule.wkst : 1;
        int startDayInWeek = (ev.startLocal.wDayOfWeek - wkst + 7) % 7;
        int candDayInWeek = (candDate.wDayOfWeek - wkst + 7) % 7;
        int64_t startWeekStartDays = ToFileTimeDays(ev.startLocal) - startDayInWeek;
        int64_t candWeekStartDays = ToFileTimeDays(candDate) - candDayInWeek;
        int64_t diffDays = candWeekStartDays - startWeekStartDays;
        if (diffDays < 0) {
            return false;
        }
        int weekDiff = static_cast<int>(diffDays / 7);
        if (weekDiff % interval != 0) {
            return false;
        }

        if (ev.rrule.count > 0) {
            int countSoFar = 0;
            for (int w = 0; w <= weekDiff; w += interval) {
                for (int i = 0; i < 7; ++i) {
                    int d = (wkst + i) % 7;
                    if ((mask & (1 << d)) != 0) {
                        if (w == 0 && ((d - wkst + 7) % 7) < startDayInWeek)
                            continue;
                        if (w == weekDiff && ((d - wkst + 7) % 7) > candDayInWeek)
                            break;
                        countSoFar++;
                    }
                }
            }
            if (countSoFar > ev.rrule.count) {
                return false;
            }
        }
        return true;
    } else if (ev.rrule.freq == RecurrenceFreq::Monthly) {
        int monthDiff = (candDate.wYear - ev.startLocal.wYear) * 12 +
                        (candDate.wMonth - ev.startLocal.wMonth);
        if (monthDiff < 0 || (monthDiff % interval != 0)) {
            return false;
        }

        bool dayMatches = false;
        if (!ev.rrule.byDays.empty()) {
            for (const auto& item : ev.rrule.byDays) {
                if (MatchesByDayItem(item, candDate)) {
                    dayMatches = true;
                    break;
                }
            }
        } else if (!ev.rrule.byMonthDays.empty()) {
            for (int d : ev.rrule.byMonthDays) {
                if (MatchesByMonthDay(d, candDate)) {
                    dayMatches = true;
                    break;
                }
            }
        } else {
            if (candDate.wDay == ev.startLocal.wDay) {
                dayMatches = true;
            }
        }

        if (!dayMatches) {
            return false;
        }

        if (ev.rrule.count > 0) {
            int occIndex = monthDiff / interval;
            if (occIndex >= ev.rrule.count) {
                return false;
            }
        }
        return true;
    } else if (ev.rrule.freq == RecurrenceFreq::Yearly) {
        int yearDiff = candDate.wYear - ev.startLocal.wYear;
        if (yearDiff < 0 || (yearDiff % interval != 0)) {
            return false;
        }
        if (candDate.wMonth != ev.startLocal.wMonth) {
            return false;
        }

        bool dayMatches = false;
        if (!ev.rrule.byDays.empty()) {
            for (const auto& item : ev.rrule.byDays) {
                if (MatchesByDayItem(item, candDate)) {
                    dayMatches = true;
                    break;
                }
            }
        } else if (!ev.rrule.byMonthDays.empty()) {
            for (int d : ev.rrule.byMonthDays) {
                if (MatchesByMonthDay(d, candDate)) {
                    dayMatches = true;
                    break;
                }
            }
        } else {
            if (candDate.wDay == ev.startLocal.wDay) {
                dayMatches = true;
            }
        }

        if (!dayMatches) {
            return false;
        }

        if (ev.rrule.count > 0) {
            int occIndex = yearDiff / interval;
            if (occIndex >= ev.rrule.count) {
                return false;
            }
        }
        return true;
    }

    return false;
}

std::vector<CalendarEvent> FilterEventsForDate(
    std::vector<CalendarEvent> const& allEvents,
    SYSTEMTIME const& targetDate) {
    bool hideCompleted = GetHideCompletedEventsSetting();
    SYSTEMTIME nowLocal{};
    if (hideCompleted) {
        GetLocalTime(&nowLocal);
    }

    SYSTEMTIME tDate = targetDate;
    NormalizeSystemTime(tDate);
    std::wstring targetYmd = FormatDateYmd(tDate);

    std::unordered_set<std::wstring> cancelledMasterUids;
    // Map/set of overridden occurrence start dates: key = uid + L"#" + YYYYMMDD
    std::unordered_set<std::wstring> overriddenOccurrences;

    // Pass 1: find cancellations and overridden instances
    for (const auto& ev : allEvents) {
        if (ev.uid.empty())
            continue;

        if (ev.status == L"CANCELLED") {
            if (ev.recurrenceId.empty()) {
                cancelledMasterUids.insert(ev.uid);
            } else {
                SYSTEMTIME stRec{};
                bool isUtc = false;
                if (ParseIcsDateTimeW(ev.recurrenceId, stRec, isUtc)) {
                    SYSTEMTIME localRec = isUtc ? ToLocal(stRec, true) : stRec;
                    overriddenOccurrences.insert(ev.uid + L"#" +
                                                 FormatDateYmd(localRec));
                }
                if (ev.recurrenceId.size() >= 8) {
                    overriddenOccurrences.insert(
                        ev.uid + L"#" + ev.recurrenceId.substr(0, 8));
                }
            }
        } else {
            if (!ev.recurrenceId.empty()) {
                SYSTEMTIME stRec{};
                bool isUtc = false;
                if (ParseIcsDateTimeW(ev.recurrenceId, stRec, isUtc)) {
                    SYSTEMTIME localRec = isUtc ? ToLocal(stRec, true) : stRec;
                    overriddenOccurrences.insert(ev.uid + L"#" +
                                                 FormatDateYmd(localRec));
                }
                if (ev.recurrenceId.size() >= 8) {
                    overriddenOccurrences.insert(
                        ev.uid + L"#" + ev.recurrenceId.substr(0, 8));
                }
            }
        }
    }

    // Pass 2: filter single events and expand recurrences
    std::vector<CalendarEvent> result;

    for (const auto& ev : allEvents) {
        if (!ev.uid.empty() && cancelledMasterUids.count(ev.uid)) {
            continue;
        }
        if (ev.status == L"CANCELLED") {
            continue;
        }

        if (!ev.hasRRule) {
            if (EventOccursOnDate(ev, tDate)) {
                if (hideCompleted && IsEventCompleted(ev, nowLocal)) {
                    continue;
                }
                result.push_back(ev);
            }
            continue;
        }

        // Recurring master event:
        // Duration of an occurrence in days:
        int spanDays = 0;
        if (ev.hasEnd) {
            spanDays = DaysBetween(ev.startLocal, ev.endLocal);
            if (spanDays < 0) spanDays = 0;
            if (spanDays > 366) spanDays = 366;
        }

        for (int offset = 0; offset <= spanDays; ++offset) {
            SYSTEMTIME candDate = ShiftLocalDate(tDate, -offset);

            if (CompareDateOnly(candDate, ev.startLocal) < 0) {
                break; // Earlier offsets will also be before startLocal
            }

            std::wstring candYmd = FormatDateYmd(candDate);
            if (!ev.uid.empty() &&
                overriddenOccurrences.count(ev.uid + L"#" + candYmd)) {
                continue;
            }

            bool isExcluded = false;
            for (const auto& ex : ev.exDates) {
                if (MatchesExDate(ex, candDate, candYmd)) {
                    isExcluded = true;
                    break;
                }
            }
            if (isExcluded) {
                continue;
            }

            if (RecurrenceMatchesDate(ev, candDate)) {
                int days = DaysBetween(ev.startLocal, candDate);
                CalendarEvent occ = ev;
                occ.startLocal = ShiftLocalDate(ev.startLocal, days);
                if (ev.hasEnd) {
                    occ.endLocal = ShiftLocalDate(ev.endLocal, days);
                }
                if (EventOccursOnDate(occ, tDate)) {
                    if (hideCompleted && IsEventCompleted(occ, nowLocal)) {
                        continue;
                    }
                    FILETIME ft{};
                    SystemTimeToFileTime(&occ.startLocal, &ft);
                    occ.sortKey =
                        ((ULONGLONG)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
                    result.push_back(occ);
                }
            }
        }
    }

    std::sort(result.begin(), result.end(),
              [](const CalendarEvent& a, const CalendarEvent& b) {
                  if (a.isAllDay != b.isAllDay) {
                      return a.isAllDay > b.isAllDay;
                  }
                  return a.sortKey < b.sortKey;
              });
    return result;
}

void OnCalendarOpened();
void RegisterCoreWindowEvents();
void TriggerBackgroundFetch(bool force = false);
void StartWorkerThread();
void StopWorkerThread();

inline bool ShouldApplyColorsOnEventBorders() {
    return g_settings.applyColorsOnEventBorders;
}

winrt::Windows::UI::Color GetColorForPreset(std::wstring const& colourChoice, bool dark, wux::FrameworkElement const& fe = nullptr);
winrt::Windows::UI::Color GetColorForPreset(std::wstring const& colourChoice, wux::FrameworkElement const& fe = nullptr);

inline std::wstring FindSourceColour(const std::vector<IcsSourceConfig>& sources, const std::wstring& source) {
    for (const auto& s : sources) {
        if (_wcsicmp(s.source.c_str(), source.c_str()) == 0) {
            return s.colour;
        }
    }
    return L"default";
}

inline std::wstring CleanSettingString(PCWSTR raw) {
    if (!raw || !*raw) return L"";
    std::wstring s = raw;
    while (!s.empty() && (s.front() == L' ' || s.front() == L'\t' || s.front() == L'"')) {
        s.erase(s.begin());
    }
    while (!s.empty() && (s.back() == L' ' || s.back() == L'\t' || s.back() == L'"')) {
        s.pop_back();
    }
    return s;
}

// Reads an individual icsPath element at index i:
// - Supports structured: icsPath[i].path and icsPath[i].colour
// - Supports legacy string: icsPath[i]
bool GetIcsElementSetting(int i, IcsSourceConfig& outConfig) {
    auto getCleanSetting = [](const wchar_t* fmt, int idx) -> std::wstring {
        auto val = WindhawkUtils::StringSetting::make(fmt, idx);
        return CleanSettingString(val.get());
    };

    // 1. Path retrieval: check structured subkey first, then legacy string key
    std::wstring path = getCleanSetting(L"icsPath[%d].path", i);
    if (path.empty()) {
        path = getCleanSetting(L"icsPath[%d]", i);
    }

    if (path.empty()) {
        return false;
    }

    // 2. Colour retrieval:
    std::wstring colour = getCleanSetting(L"icsPath[%d].colour", i);
    if (colour.empty()) {
        colour = L"default";
    }

    outConfig.source = std::move(path);
    outConfig.colour = std::move(colour);
    return true;
}

std::vector<IcsSourceConfig> LoadIcsSourcesSetting() {
    std::vector<IcsSourceConfig> sources;
    int consecutiveEmpty = 0;
    for (int i = 0;; i++) {
        IcsSourceConfig config;
        if (GetIcsElementSetting(i, config)) {
            sources.push_back(std::move(config));
            consecutiveEmpty = 0;
        } else {
            consecutiveEmpty++;
            if (consecutiveEmpty >= 3 || i >= 20) {
                break;
            }
        }
    }

    // Legacy fallback: single string "icsPath" from v1.0 / v1.1
    if (sources.empty()) {
        auto val = WindhawkUtils::StringSetting::make(L"icsPath");
        std::wstring clean = CleanSettingString(val.get());
        if (!clean.empty()) {
            sources.push_back({clean, L"default"});
        }
    }

    return sources;
}

void LoadSettings() {
    g_settings.sources = LoadIcsSourcesSetting();
    g_settings.sourcePaths.clear();
    g_settings.sourcePaths.reserve(g_settings.sources.size());
    for (const auto& s : g_settings.sources) {
        g_settings.sourcePaths.push_back(s.source);
    }

    g_settings.applyColorsOnEventBorders = Wh_GetIntSetting(L"applyColorsOnEventBorders") != 0;
    g_settings.hideCompletedEvents = Wh_GetIntSetting(L"hideCompletedEvents") != 0;
    g_settings.maxDescriptionLines = std::max(0, Wh_GetIntSetting(L"maxDescriptionLines"));

    auto calPos = WindhawkUtils::StringSetting::make(L"calendarPosition");
    g_settings.isCalendarAboveAgenda = !(calPos.get() && wcscmp(calPos.get(), L"below") == 0);

    auto btnPos = WindhawkUtils::StringSetting::make(L"buttonsPosition");
    g_settings.isButtonsAboveAgenda = !(btnPos.get() && wcscmp(btnPos.get(), L"below") == 0);

    auto mode = WindhawkUtils::StringSetting::make(L"groupingMode");
    g_settings.isInlineCalendarMode = !(mode.get() && wcscmp(mode.get(), L"popup") == 0);

    int weeks = Wh_GetIntSetting(L"numberOfWeeksInView");
    g_settings.numberOfWeeksInView = (weeks < 2 || weeks > 8) ? 6 : weeks;

    int maxCollapsed = Wh_GetIntSetting(L"maxHeightCollapsed");
    g_settings.maxHeightCollapsed = (maxCollapsed < 0) ? 0 : maxCollapsed;

    int maxExpanded = Wh_GetIntSetting(L"maxHeightExpanded");
    g_settings.maxHeightExpanded = (maxExpanded < 0) ? 0 : maxExpanded;

    g_settings.timeColumnWidth = Wh_GetIntSetting(L"timeColumnWidth");
    g_settings.hideFocusSession = Wh_GetIntSetting(L"hideFocusSession") != 0;

    int minFetch = Wh_GetIntSetting(L"minFetchInterval");
    g_settings.minFetchInterval = (minFetch < 0) ? 0 : minFetch;

    g_settings.keyboardShortcuts = Wh_GetIntSetting(L"keyboardShortcuts") != 0;
    g_settings.collapsibleNotificationCenter = Wh_GetIntSetting(L"collapsibleNotificationCenter") != 0;
}

inline const std::vector<IcsSourceConfig>& GetIcsSourcesSetting() {
    return g_settings.sources;
}

inline const std::vector<std::wstring>& GetIcsPathsSetting() {
    return g_settings.sourcePaths;
}

inline bool IsCalendarAboveAgenda() {
    return g_settings.isCalendarAboveAgenda;
}

inline bool IsButtonsAboveAgenda() {
    return g_settings.isButtonsAboveAgenda;
}

inline bool IsInlineCalendarMode() {
    return g_settings.isInlineCalendarMode;
}

inline int GetNumberOfWeeksInViewSetting() {
    return g_settings.numberOfWeeksInView;
}

inline int GetMaxHeightCollapsedSetting() {
    return g_settings.maxHeightCollapsed;
}

inline int GetMaxHeightExpandedSetting() {
    return g_settings.maxHeightExpanded;
}

inline int GetTimeColumnWidthSetting() {
    return g_settings.timeColumnWidth;
}

inline bool ShouldHideFocusSession() {
    return g_settings.hideFocusSession;
}

inline int GetMinFetchIntervalSetting() {
    return g_settings.minFetchInterval;
}

inline bool GetKeyboardShortcutsSetting() {
    return g_settings.keyboardShortcuts;
}

inline bool GetCollapsibleNotificationCenterSetting() {
    return g_settings.collapsibleNotificationCenter;
}


std::wstring DecodeIcsBytes(const char* data, size_t size) {
    if (!data || size == 0)
        return {};

    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(data);

    // Check UTF-16 LE BOM: FF FE
    if (size >= 2 && bytes[0] == 0xFF && bytes[1] == 0xFE) {
        size_t wcharCount = (size - 2) / sizeof(wchar_t);
        return std::wstring(reinterpret_cast<const wchar_t*>(data + 2),
                            wcharCount);
    }

    // Check UTF-16 BE BOM: FE FF
    if (size >= 2 && bytes[0] == 0xFE && bytes[1] == 0xFF) {
        size_t wcharCount = (size - 2) / sizeof(wchar_t);
        std::wstring result(wcharCount, L'\0');
        for (size_t i = 0; i < wcharCount; ++i) {
            unsigned char b1 = bytes[2 + i * 2];
            unsigned char b2 = bytes[2 + i * 2 + 1];
            result[i] = static_cast<wchar_t>((b1 << 8) | b2);
        }
        return result;
    }

    // Check UTF-8 BOM: EF BB BF
    size_t offset = 0;
    if (size >= 3 && bytes[0] == 0xEF && bytes[1] == 0xBB &&
        bytes[2] == 0xBF) {
        offset = 3;
    }

    const char* utf8Data = data + offset;
    size_t utf8Size = size - offset;

    // Try decoding as UTF-8
    int wlen = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, utf8Data,
                                   static_cast<int>(utf8Size), nullptr, 0);
    if (wlen > 0) {
        std::wstring result(wlen, L'\0');
        MultiByteToWideChar(CP_UTF8, 0, utf8Data, static_cast<int>(utf8Size),
                            &result[0], wlen);
        return result;
    }

    // Fallback: CP_ACP (ANSI)
    wlen = MultiByteToWideChar(CP_ACP, 0, utf8Data,
                               static_cast<int>(utf8Size), nullptr, 0);
    if (wlen > 0) {
        std::wstring result(wlen, L'\0');
        MultiByteToWideChar(CP_ACP, 0, utf8Data, static_cast<int>(utf8Size),
                            &result[0], wlen);
        return result;
    }

    return {};
}

std::wstring UnescapeIcsText(const std::wstring& str) {
    std::wstring result;
    result.reserve(str.size());
    for (size_t i = 0; i < str.size(); ++i) {
        if (str[i] == L'\\' && i + 1 < str.size()) {
            wchar_t next = str[i + 1];
            if (next == L'n' || next == L'N') {
                result.push_back(L'\n');
                ++i;
            } else if (next == L',' || next == L';' || next == L'\\') {
                result.push_back(next);
                ++i;
            } else {
                result.push_back(str[i]);
            }
        } else {
            result.push_back(str[i]);
        }
    }
    return result;
}

bool StartsWithIgnoreCase(std::wstring_view text, std::wstring_view prefix) {
    return text.size() >= prefix.size() &&
           _wcsnicmp(text.data(), prefix.data(), prefix.size()) == 0;
}

size_t HttpSchemeLength(std::wstring_view text) {
    if (StartsWithIgnoreCase(text, L"https://")) return 8;
    if (StartsWithIgnoreCase(text, L"http://")) return 7;
    return 0;
}

std::wstring_view FindUrlInText(std::wstring_view text) {
    for (size_t start = 0; start < text.size(); ++start) {
        const size_t schemeLength = HttpSchemeLength(text.substr(start));
        if (schemeLength == 0) continue;

        const size_t host = start + schemeLength;
        size_t end = host;
        while (end < text.size()) {
            const wchar_t c = text[end];
            if (std::iswspace(c) || std::wstring_view(L"\"'<>()[]{}").find(c) != std::wstring_view::npos) break;
            ++end;
        }

        while (end > host && std::wstring_view(L".,;:?!").find(text[end - 1]) != std::wstring_view::npos) {
            --end;
        }
        if (end > host) return text.substr(start, end - start);
    }
    return {};
}

std::vector<CalendarEvent> ParseIcs(const std::wstring& icsContent) {
    std::wstring unfolded;
    unfolded.reserve(icsContent.size());
    for (size_t i = 0; i < icsContent.size(); ++i) {
        if ((icsContent[i] == L'\r' && i + 1 < icsContent.size() &&
             icsContent[i + 1] == L'\n') ||
            icsContent[i] == L'\n') {
            size_t nextPos = (icsContent[i] == L'\r') ? i + 2 : i + 1;
            if (nextPos < icsContent.size() &&
                (icsContent[nextPos] == L' ' || icsContent[nextPos] == L'\t')) {
                i = nextPos;
                continue;
            }
        }
        unfolded.push_back(icsContent[i]);
    }

    std::unordered_map<std::wstring, int> tzOffsets;
    tzOffsets[L"UTC"] = 0;
    tzOffsets[L"GMT"] = 0;
    tzOffsets[L"Z"] = 0;

    std::wstring currentTzid;
    bool inVTimezone = false;

    std::vector<CalendarEvent> events;
    std::wistringstream stream(unfolded);
    std::wstring line;
    bool inEvent = false;
    CalendarEvent currentEvent;

    while (std::getline(stream, line)) {
        if (!line.empty() && line.back() == L'\r')
            line.pop_back();
        if (line.empty())
            continue;

        if (line == L"BEGIN:VTIMEZONE") {
            inVTimezone = true;
            currentTzid.clear();
            continue;
        }
        if (line == L"END:VTIMEZONE") {
            inVTimezone = false;
            currentTzid.clear();
            continue;
        }

        if (inVTimezone) {
            size_t colon = line.find(L':');
            if (colon != std::wstring::npos) {
                std::wstring keyPart = line.substr(0, colon);
                std::wstring valPart = line.substr(colon + 1);
                size_t semi = keyPart.find(L';');
                std::wstring key =
                    (semi != std::wstring::npos) ? keyPart.substr(0, semi) : keyPart;

                if (key == L"TZID") {
                    currentTzid = valPart;
                    if (currentTzid.size() >= 2 && currentTzid.front() == L'"' &&
                        currentTzid.back() == L'"') {
                        currentTzid =
                            currentTzid.substr(1, currentTzid.size() - 2);
                    }
                } else if (key == L"TZOFFSETTO" && !currentTzid.empty()) {
                    tzOffsets[currentTzid] = ParseUtcOffsetMinutes(valPart);
                }
            }
            continue;
        }

        if (line == L"BEGIN:VEVENT") {
            inEvent = true;
            currentEvent = CalendarEvent{};
            continue;
        }
        if (line == L"END:VEVENT") {
            if (inEvent) {
                events.push_back(currentEvent);
                inEvent = false;
            }
            continue;
        }

        if (!inEvent)
            continue;

        size_t colon = line.find(L':');
        if (colon == std::wstring::npos)
            continue;

        std::wstring keyPart = line.substr(0, colon);
        std::wstring valPart = line.substr(colon + 1);

        size_t semi = keyPart.find(L';');
        std::wstring key =
            (semi != std::wstring::npos) ? keyPart.substr(0, semi) : keyPart;

        if (key == L"UID") {
            currentEvent.uid = valPart;
        } else if (key == L"STATUS") {
            currentEvent.status = valPart;
            std::transform(currentEvent.status.begin(),
                           currentEvent.status.end(),
                           currentEvent.status.begin(), ::towupper);
        } else if (key == L"RECURRENCE-ID") {
            currentEvent.recurrenceId = valPart;
        } else if (key == L"RRULE") {
            currentEvent.rrule = ParseRRule(valPart);
            currentEvent.hasRRule =
                (currentEvent.rrule.freq != RecurrenceFreq::None);
        } else if (key == L"EXDATE") {
            std::wstringstream exss(valPart);
            std::wstring exToken;
            while (std::getline(exss, exToken, L',')) {
                if (!exToken.empty()) {
                    currentEvent.exDates.push_back(exToken);
                }
            }
        } else if (key == L"SUMMARY") {
            currentEvent.name = UnescapeIcsText(valPart);
        } else if (key == L"LOCATION") {
            currentEvent.location = UnescapeIcsText(valPart);
        } else if (key == L"DESCRIPTION") {
            currentEvent.notes = UnescapeIcsText(valPart);
            for (auto& ch : currentEvent.notes) {
                if (ch == L'\r' || ch == L'\n')
                    ch = L' ';
            }
        } else if (key == L"URL") {
            std::wstring u = TrimW(valPart);
            if (HttpSchemeLength(u) != 0) {
                currentEvent.url = u;
            }
        } else if (key == L"X-MICROSOFT-CDO-ALLDAYEVENT" ||
                   key == L"X-MICROSOFT-MSNCALENDAR-ALL-DAY-EVENT") {
            if (_wcsicmp(valPart.c_str(), L"TRUE") == 0 || valPart == L"1") {
                currentEvent.isAllDay = true;
            }
        } else if (key == L"DTSTART") {
            bool isValueDate =
                (keyPart.find(L"VALUE=DATE") != std::wstring::npos);
            std::wstring tzid;
            size_t tzidPos = keyPart.find(L"TZID=");
            if (tzidPos != std::wstring::npos) {
                tzid = keyPart.substr(tzidPos + 5);
                size_t semi2 = tzid.find(L';');
                if (semi2 != std::wstring::npos)
                    tzid = tzid.substr(0, semi2);
                if (tzid.size() >= 2 && tzid.front() == L'"' &&
                    tzid.back() == L'"')
                    tzid = tzid.substr(1, tzid.size() - 2);
            }

            SYSTEMTIME stUtc{};
            bool isUtc = false;
            bool hasTime = ParseIcsDateTimeW(valPart, stUtc, isUtc);
            if (!hasTime || isValueDate) {
                currentEvent.isAllDay = true;
                currentEvent.startLocal = stUtc;
            } else if (isUtc) {
                currentEvent.startLocal = TzToSystemLocal(stUtc, 0);
            } else if (!tzid.empty()) {
                auto it = tzOffsets.find(tzid);
                if (it != tzOffsets.end()) {
                    currentEvent.startLocal =
                        TzToSystemLocal(stUtc, it->second);
                } else {
                    currentEvent.startLocal = stUtc;
                }
            } else {
                currentEvent.startLocal = stUtc;
            }

            FILETIME ft{};
            SystemTimeToFileTime(&currentEvent.startLocal, &ft);
            currentEvent.sortKey =
                ((ULONGLONG)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
        } else if (key == L"DTEND") {
            bool isValueDate =
                (keyPart.find(L"VALUE=DATE") != std::wstring::npos);
            std::wstring tzid;
            size_t tzidPos = keyPart.find(L"TZID=");
            if (tzidPos != std::wstring::npos) {
                tzid = keyPart.substr(tzidPos + 5);
                size_t semi2 = tzid.find(L';');
                if (semi2 != std::wstring::npos)
                    tzid = tzid.substr(0, semi2);
                if (tzid.size() >= 2 && tzid.front() == L'"' &&
                    tzid.back() == L'"')
                    tzid = tzid.substr(1, tzid.size() - 2);
            }

            SYSTEMTIME stUtc{};
            bool isUtc = false;
            bool hasTime = ParseIcsDateTimeW(valPart, stUtc, isUtc);
            if (!hasTime || isValueDate) {
                currentEvent.isAllDay = true;
                currentEvent.endLocal = stUtc;
            } else if (isUtc) {
                currentEvent.endLocal = TzToSystemLocal(stUtc, 0);
            } else if (!tzid.empty()) {
                auto it = tzOffsets.find(tzid);
                if (it != tzOffsets.end()) {
                    currentEvent.endLocal =
                        TzToSystemLocal(stUtc, it->second);
                } else {
                    currentEvent.endLocal = stUtc;
                }
            } else {
                currentEvent.endLocal = stUtc;
            }
            currentEvent.hasEnd = true;
        }
    }

    return events;
}

std::wstring FetchIcsContent(std::wstring const& pathOrUrl,
                             bool force,
                             bool& outFromCache) {
    outFromCache = false;
    bool isRemote = (_wcsnicmp(pathOrUrl.c_str(), L"http://", 7) == 0 ||
                     _wcsnicmp(pathOrUrl.c_str(), L"https://", 8) == 0);

    int minFetchInterval = GetMinFetchIntervalSetting();
    ULONGLONG ttlMs = static_cast<ULONGLONG>(minFetchInterval) * 60ULL * 1000ULL;
    ULONGLONG now = GetTickCount64();

    {
        std::lock_guard<std::mutex> lock(g_cacheMutex);
        auto it = g_calendarCaches.find(pathOrUrl);
        if (it != g_calendarCaches.end()) {
            auto& entry = it->second;
            if (!force && minFetchInterval > 0 && !entry.cachedContent.empty() &&
                (now - entry.lastSuccessfulFetchTick < ttlMs)) {
                if (isRemote) {
                    Wh_Log(L"Using cached remote ICS content for %s (TTL remaining)", pathOrUrl.c_str());
                    outFromCache = true;
                    return entry.cachedContent;
                } else {
                    std::wstring localPath = pathOrUrl;
                    if (_wcsnicmp(localPath.c_str(), L"file:///", 8) == 0)
                        localPath = localPath.substr(8);
                    else if (_wcsnicmp(localPath.c_str(), L"file://", 7) == 0)
                        localPath = localPath.substr(7);
                    for (auto& ch : localPath) {
                        if (ch == L'/')
                            ch = L'\\';
                    }

                    WIN32_FILE_ATTRIBUTE_DATA attr{};
                    if (GetFileAttributesExW(localPath.c_str(),
                                             GetFileExInfoStandard, &attr)) {
                        if (attr.ftLastWriteTime.dwLowDateTime ==
                                entry.lastLocalFileWriteTime.dwLowDateTime &&
                            attr.ftLastWriteTime.dwHighDateTime ==
                                entry.lastLocalFileWriteTime.dwHighDateTime) {
                            Wh_Log(
                                L"Using cached local ICS content for %s (TTL remaining & "
                                L"file write time unchanged)", pathOrUrl.c_str());
                            outFromCache = true;
                            return entry.cachedContent;
                        }
                    }
                }
            }
        }
    }

    std::wstring decodedContent;
    FILETIME newWriteTime{};

    if (isRemote) {
        Wh_Log(L"Fetching remote URL: %s", pathOrUrl.c_str());
        const WH_URL_CONTENT* content =
            Wh_GetUrlContent(pathOrUrl.c_str(), nullptr);
        if (content && content->statusCode == 200 && content->data) {
            decodedContent = DecodeIcsBytes(
                reinterpret_cast<const char*>(content->data), content->length);
            Wh_FreeUrlContent(content);
            Wh_Log(L"Successfully fetched %zu characters from remote URL",
                   decodedContent.size());
        } else {
            if (content) {
                Wh_Log(L"Wh_GetUrlContent returned HTTP status %d",
                       content->statusCode);
                Wh_FreeUrlContent(content);
            } else {
                Wh_Log(L"Wh_GetUrlContent returned null");
            }
            std::lock_guard<std::mutex> lock(g_cacheMutex);
            auto it = g_calendarCaches.find(pathOrUrl);
            if (it != g_calendarCaches.end() && !it->second.cachedContent.empty()) {
                Wh_Log(L"Fetch failed; using cached content for %s as fallback", pathOrUrl.c_str());
                outFromCache = true;
                return it->second.cachedContent;
            }
            return {};
        }
    } else {
        std::wstring localPath = pathOrUrl;
        if (_wcsnicmp(localPath.c_str(), L"file:///", 8) == 0)
            localPath = localPath.substr(8);
        else if (_wcsnicmp(localPath.c_str(), L"file://", 7) == 0)
            localPath = localPath.substr(7);

        for (auto& ch : localPath) {
            if (ch == L'/')
                ch = L'\\';
        }

        Wh_Log(L"Reading local file: %s", localPath.c_str());

        WIN32_FILE_ATTRIBUTE_DATA attr{};
        if (GetFileAttributesExW(localPath.c_str(), GetFileExInfoStandard,
                                 &attr)) {
            newWriteTime = attr.ftLastWriteTime;
        }

        HANDLE hFile = CreateFileW(
            localPath.c_str(), GENERIC_READ,
            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);

        if (hFile == INVALID_HANDLE_VALUE) {
            Wh_Log(L"CreateFileW failed (%u) for local path: %s",
                   GetLastError(), localPath.c_str());
            std::lock_guard<std::mutex> lock(g_cacheMutex);
            auto it = g_calendarCaches.find(pathOrUrl);
            if (it != g_calendarCaches.end() && !it->second.cachedContent.empty()) {
                Wh_Log(L"Read failed; using cached content for %s as fallback", pathOrUrl.c_str());
                outFromCache = true;
                return it->second.cachedContent;
            }
            return {};
        }

        LARGE_INTEGER fileSize{};
        if (!GetFileSizeEx(hFile, &fileSize) || fileSize.QuadPart <= 0 ||
            fileSize.QuadPart > 50 * 1024 * 1024) {
            CloseHandle(hFile);
            Wh_Log(L"Local file is empty, invalid, or exceeds 50MB: %s",
                   localPath.c_str());
            std::lock_guard<std::mutex> lock(g_cacheMutex);
            auto it = g_calendarCaches.find(pathOrUrl);
            if (it != g_calendarCaches.end() && !it->second.cachedContent.empty()) {
                outFromCache = true;
                return it->second.cachedContent;
            }
            return {};
        }

        std::vector<char> buf(static_cast<size_t>(fileSize.QuadPart));
        DWORD bytesRead = 0;
        if (!ReadFile(hFile, buf.data(), static_cast<DWORD>(fileSize.QuadPart),
                      &bytesRead, nullptr)) {
            CloseHandle(hFile);
            Wh_Log(L"ReadFile failed (%u) for local path: %s", GetLastError(),
                   localPath.c_str());
            std::lock_guard<std::mutex> lock(g_cacheMutex);
            auto it = g_calendarCaches.find(pathOrUrl);
            if (it != g_calendarCaches.end() && !it->second.cachedContent.empty()) {
                outFromCache = true;
                return it->second.cachedContent;
            }
            return {};
        }

        CloseHandle(hFile);
        decodedContent = DecodeIcsBytes(buf.data(), bytesRead);
        Wh_Log(
            L"Successfully read %u bytes, decoded %zu characters from local "
            L"file",
            bytesRead, decodedContent.size());
    }

    if (!decodedContent.empty()) {
        std::lock_guard<std::mutex> lock(g_cacheMutex);
        auto& entry = g_calendarCaches[pathOrUrl];
        entry.cachedContent = decodedContent;
        entry.lastLocalFileWriteTime = newWriteTime;
        entry.lastSuccessfulFetchTick = GetTickCount64();
    }

    return decodedContent;
}

wf::DateTime SystemTimeToWinRtDateTime(SYSTEMTIME const& stLocal) {
    SYSTEMTIME stUtc{};
    TzSpecificLocalTimeToSystemTime(nullptr, &stLocal, &stUtc);
    FILETIME ft{};
    SystemTimeToFileTime(&stUtc, &ft);
    ULARGE_INTEGER uli;
    uli.LowPart = ft.dwLowDateTime;
    uli.HighPart = ft.dwHighDateTime;
    return wf::DateTime{wf::TimeSpan{static_cast<int64_t>(uli.QuadPart)}};
}

wux::CornerRadius GetStandardCornerRadius() {
    try {
        auto res = wux::Application::Current().Resources();
        if (res.HasKey(winrt::box_value(L"ControlCornerRadius"))) {
            return winrt::unbox_value<wux::CornerRadius>(
                res.Lookup(winrt::box_value(L"ControlCornerRadius")));
        }
    } catch (...) {
    }
    return wux::CornerRadius{4, 4, 4, 4};
}

wuxm::Brush GetCardBackgroundBrush() {
    try {
        auto res = wux::Application::Current().Resources();
        if (res.HasKey(
                winrt::box_value(L"CardBackgroundFillColorDefaultBrush"))) {
            auto brush = res.Lookup(winrt::box_value(
                                        L"CardBackgroundFillColorDefaultBrush"))
                             .try_as<wuxm::Brush>();
            if (brush)
                return brush;
        }
        if (res.HasKey(
                winrt::box_value(L"SystemControlBackgroundBaseLowBrush"))) {
            auto brush = res.Lookup(winrt::box_value(
                                        L"SystemControlBackgroundBaseLowBrush"))
                             .try_as<wuxm::Brush>();
            if (brush)
                return brush;
        }
        if (res.HasKey(winrt::box_value(
                L"SystemControlBackgroundAltMediumLowBrush"))) {
            auto brush =
                res.Lookup(winrt::box_value(
                               L"SystemControlBackgroundAltMediumLowBrush"))
                    .try_as<wuxm::Brush>();
            if (brush)
                return brush;
        }
    } catch (...) {
    }

    return wuxm::SolidColorBrush(winrt::Windows::UI::Color{20, 128, 128, 128});
}

wuxm::Brush GetCardBorderBrush() {
    try {
        auto res = wux::Application::Current().Resources();
        if (res.HasKey(winrt::box_value(L"CardStrokeColorDefaultBrush"))) {
            auto brush =
                res.Lookup(winrt::box_value(L"CardStrokeColorDefaultBrush"))
                    .try_as<wuxm::Brush>();
            if (brush)
                return brush;
        }
        if (res.HasKey(winrt::box_value(
                L"SystemControlBackgroundBaseMediumLowBrush"))) {
            auto brush =
                res.Lookup(winrt::box_value(
                               L"SystemControlBackgroundBaseMediumLowBrush"))
                    .try_as<wuxm::Brush>();
            if (brush)
                return brush;
        }
    } catch (...) {
    }

    return wuxm::SolidColorBrush(winrt::Windows::UI::Color{15, 128, 128, 128});
}


inline std::wstring RemoveYearFromDateString(std::wstring str, int year) {
    std::wstring yearStr = std::to_wstring(year);
    size_t pos = str.find(yearStr);
    if (pos == std::wstring::npos) {
        return str;
    }

    size_t start = pos;
    size_t end = pos + yearStr.length();

    // Check for trailing characters/words associated with year in certain locales
    if (end < str.length() && (str[end] == L'年' || str[end] == L'년')) {
        end++;
    } else if (end + 1 < str.length() && str[end] == L'.' && iswspace(str[end + 1])) {
        end++;
    } else if (end + 2 < str.length() && str.substr(end, 3) == L" г.") {
        end += 3;
    } else if (end + 1 < str.length() && str.substr(end, 2) == L" г") {
        end += 2;
    } else if (end + 2 < str.length() && str.substr(end, 3) == L" m.") {
        end += 3;
    } else if (end + 1 < str.length() && str.substr(end, 2) == L" m") {
        end += 2;
    }

    bool atEnd = true;
    for (size_t i = end; i < str.length(); ++i) {
        if (!iswspace(str[i]) && str[i] != L'.' && str[i] != L',') {
            atEnd = false;
            break;
        }
    }

    if (atEnd) {
        while (start > 0 && (str[start - 1] == L' ' || str[start - 1] == L',' || str[start - 1] == L'.')) {
            start--;
        }
        str.erase(start);
    } else if (start == 0) {
        while (end < str.length() && (iswspace(str[end]) || str[end] == L'.' || str[end] == L'-')) {
            end++;
        }
        str.erase(0, end);
    } else {
        if (start >= 2 && str[start - 2] == L',' && str[start - 1] == L' ') {
            start -= 2;
        } else if (start > 0 && str[start - 1] == L' ') {
            start--;
        }
        while (end < str.length() && (str[end] == L' ' || str[end] == L',')) {
            end++;
        }
        str.erase(start, end - start);
    }

    while (!str.empty() && (str.back() == L' ' || str.back() == L',')) {
        str.pop_back();
    }
    size_t lead = 0;
    while (lead < str.length() && (str[lead] == L' ' || str[lead] == L',')) {
        lead++;
    }
    if (lead > 0) {
        str.erase(0, lead);
    }

    return str;
}

inline std::wstring FormatFilterDate(SYSTEMTIME const& st) {
    SYSTEMTIME validSt = st;
    if (validSt.wYear == 0) {
        GetLocalTime(&validSt);
    }
    wchar_t dateBuf[256]{};
    if (GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, DATE_LONGDATE, &validSt, nullptr, dateBuf, ARRAYSIZE(dateBuf), nullptr) == 0) {
        GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &validSt, L"dddd, MMMM d", dateBuf, ARRAYSIZE(dateBuf), nullptr);
    }
    return RemoveYearFromDateString(dateBuf, validSt.wYear);
}

inline std::wstring GetCalendarDatePickerFormat() {
    wchar_t patternBuf[128]{};
    if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_SLONGDATE, patternBuf, ARRAYSIZE(patternBuf)) == 0) {
        return L"{dayofweek.full}, {month.full} {day.integer}";
    }

    std::wstring p = patternBuf;

    size_t yPos = p.find_first_of(L"yY");
    if (yPos != std::wstring::npos) {
        size_t yEnd = p.find_last_of(L"yY") + 1;
        if (yEnd < p.length() && p[yEnd] == L'\'') {
            size_t qClose = p.find(L'\'', yEnd + 1);
            if (qClose != std::wstring::npos) {
                yEnd = qClose + 1;
            }
        }
        if (yEnd < p.length() && (p[yEnd] == L'年' || p[yEnd] == L'년')) {
            yEnd++;
        }

        bool atEnd = true;
        for (size_t i = yEnd; i < p.length(); ++i) {
            if (iswalpha(p[i])) { atEnd = false; break; }
        }

        if (atEnd) {
            size_t yStart = yPos;
            while (yStart > 0 && (p[yStart - 1] == L' ' || p[yStart - 1] == L',' || p[yStart - 1] == L'.' || p[yStart - 1] == L'\'')) {
                yStart--;
            }
            p.erase(yStart);
        } else if (yPos == 0) {
            while (yEnd < p.length() && (p[yEnd] == L' ' || p[yEnd] == L'.' || p[yEnd] == L'-')) {
                yEnd++;
            }
            p.erase(0, yEnd);
        } else {
            p.erase(yPos, yEnd - yPos);
        }
    }

    std::wstring result;
    for (size_t i = 0; i < p.length();) {
        if (p.substr(i, 4) == L"dddd") {
            result += L"{dayofweek.full}";
            i += 4;
        } else if (p.substr(i, 3) == L"ddd") {
            result += L"{dayofweek.abbreviated}";
            i += 3;
        } else if (p.substr(i, 4) == L"MMMM") {
            result += L"{month.full}";
            i += 4;
        } else if (p.substr(i, 3) == L"MMM") {
            result += L"{month.abbreviated}";
            i += 3;
        } else if (p.substr(i, 2) == L"MM") {
            result += L"{month.integer}";
            i += 2;
        } else if (p[i] == L'M') {
            result += L"{month.integer}";
            i += 1;
        } else if (p.substr(i, 2) == L"dd") {
            result += L"{day.integer}";
            i += 2;
        } else if (p[i] == L'd') {
            result += L"{day.integer}";
            i += 1;
        } else if (p[i] == L'\'') {
            i += 1;
        } else {
            result += p[i];
            i += 1;
        }
    }

    while (!result.empty() && (result.back() == L' ' || result.back() == L',')) {
        result.pop_back();
    }
    size_t lead = 0;
    while (lead < result.length() && (result[lead] == L' ' || result[lead] == L',')) {
        lead++;
    }
    if (lead > 0) {
        result.erase(0, lead);
    }

    return result.empty() ? L"{dayofweek.full}, {month.full} {day.integer}" : result;
}

namespace {
    [[clang::no_destroy]] wuxc::Grid m_rootGrid{nullptr};
    [[clang::no_destroy]] wuxc::Grid m_headerGrid{nullptr};
    [[clang::no_destroy]] wuxc::Button m_prevDayButton{nullptr};
    [[clang::no_destroy]] wuxc::Button m_nextDayButton{nullptr};
    [[clang::no_destroy]] wuxi::KeyboardAccelerator m_prevDayAccel{nullptr};
    [[clang::no_destroy]] wuxi::KeyboardAccelerator m_nextDayAccel{nullptr};
    [[clang::no_destroy]] wuxc::Button m_refreshButton{nullptr};
    [[clang::no_destroy]] wuxc::Button m_dateButton{nullptr};
    [[clang::no_destroy]] wuxc::TextBlock m_dateButtonText{nullptr};
    [[clang::no_destroy]] wuxc::CalendarView m_calendarView{nullptr};
    [[clang::no_destroy]] wuxc::CalendarDatePicker m_datePicker{nullptr};
    [[clang::no_destroy]] wuxc::TextBlock m_datePickerText{nullptr};
    winrt::event_token m_datePickerLoadedToken{};
    winrt::event_token m_dateChangedToken{};
    winrt::event_token m_datePickerDayItemChangingToken{};
    winrt::event_token m_datePickerOpenedToken{};
    [[clang::no_destroy]] wuxc::ScrollViewer m_eventsScrollViewer{nullptr};
    [[clang::no_destroy]] wuxc::ItemsControl m_itemsControl{nullptr};
    SYSTEMTIME m_currentFilterDate{};
    winrt::event_token m_calendarViewSelectionChangedToken{};
    winrt::event_token m_calendarViewDayItemChangingToken{};
    winrt::event_token m_calendarViewPreviewKeyDownToken{};
    winrt::event_token m_dateBtnClickToken{};
    bool m_isUpdatingCalendarSelection{false};
    winrt::event_token m_prevBtnToken{};
    winrt::event_token m_nextBtnToken{};
    winrt::event_token m_refreshBtnToken{};
    winrt::event_token m_rootGridThemeChangedToken{};

    struct FlyoutViewport {
        wuxc::Grid calendar{nullptr};
        wuxc::Grid content{nullptr};
        wuxc::Grid outer{nullptr};
        wuxc::Grid notifications{nullptr};
        wuxc::Grid banner{nullptr};
        wux::Thickness calendarMargin{};
        std::optional<wf::IInspectable> savedMargin;
        std::optional<wf::IInspectable> savedNotificationVisibility;
        std::optional<wf::IInspectable> savedNotificationMinimum;
        double notificationMinimumBeforeLimit{};
        double notificationBannerHeight{};
        HWND window{};
    };
    [[clang::no_destroy]] std::optional<FlyoutViewport> g_flyoutViewport;
    winrt::event_token g_flyoutViewportToken{};
    [[clang::no_destroy]] wux::FrameworkElement m_focusSessionControl{nullptr};
    int64_t m_focusSessionVisibilityToken{0};
    [[clang::no_destroy]] wuxc::ScrollViewer m_hostScrollViewer{nullptr};
    [[clang::no_destroy]] winrt::Windows::Foundation::IInspectable m_originalCalendarContent{nullptr};
    std::mutex g_pendingActionsMutex;
    [[clang::no_destroy]] std::optional<std::vector<winrt::Windows::Foundation::IAsyncOperation<bool>>> g_pendingDispatcherActions;

    wuxc::ScrollBarVisibility m_originalVerticalScrollBarVisibility{wuxc::ScrollBarVisibility::Auto};
    wuxc::ScrollBarVisibility m_originalHorizontalScrollBarVisibility{wuxc::ScrollBarVisibility::Disabled};
    wux::Visibility m_originalFocusSessionVisibility{wux::Visibility::Visible};
    std::atomic<DWORD> g_ownerThreadId{0};
    std::atomic<HANDLE> g_hWorkerThread{nullptr};
    std::atomic<HANDLE> g_hWorkEvent{nullptr};
    std::atomic<HANDLE> g_hStopEvent{nullptr};
    std::atomic<bool> g_workerForceFetch{false};

    [[clang::no_destroy]] wuxc::Grid m_notificationCenterGrid{nullptr};
    [[clang::no_destroy]] wuxc::Grid m_notificationCenterTopBanner{nullptr};
    [[clang::no_destroy]] wux::FrameworkElement m_dndSubtext{nullptr};
    [[clang::no_destroy]] wux::FrameworkElement m_dndSubtextBorder{nullptr};
    [[clang::no_destroy]] wux::FrameworkElement m_notificationCenterView{nullptr};
    [[clang::no_destroy]] wux::FrameworkElement m_dndButton{nullptr};
    [[clang::no_destroy]] wuxc::TextBlock m_notificationsTextBlock{nullptr};
    [[clang::no_destroy]] wuxc::Button m_calendarExpandCollapseButton{nullptr};
    [[clang::no_destroy]] wuxc::Button m_notificationCollapseButton{nullptr};
    [[clang::no_destroy]] wuxc::FontIcon m_notificationCollapseIcon{nullptr};
    [[clang::no_destroy]] wuxc::ColumnDefinition m_notificationCollapseColumn{nullptr};
    winrt::event_token m_notificationCollapseBtnToken{};
    winrt::event_token m_notificationsTextTappedToken{};
    bool m_isNotificationCenterCollapsed{false};
}

struct CoreWindowData {
    wuc::CoreWindow coreWindow{nullptr};
    winrt::event_token activatedToken{};
    winrt::event_token visibilityChangedToken{};
    wux::FrameworkElement layoutUpdatedFe{nullptr};
    winrt::event_token layoutUpdatedToken{};
};
thread_local CoreWindowData t_coreWindowData;

bool IsDarkTheme(wux::FrameworkElement const& fe = nullptr);
void UnregisterFocusSessionControl();
void PopulateItemsControl(std::vector<CalendarEvent> const& events);
void ChangeSelectedDay(int deltaDays);
void OnDatePickerDateChanged(wf::IReference<wf::DateTime> const& newDate);
void ResetDatePickerToToday();
void DispatchUpdateEvents();
void UpdateMaxHeight(int maxHeight);
std::vector<HWND> GetCoreWnds();

namespace {
void RestoreNotificationViewportMinimum();
void RestoreFlyoutViewport();
void UpdateFlyoutViewport(wf::IInspectable const&, wf::IInspectable const&);
}
void ReplaceCalendarContent(wuxc::ScrollViewer const& host);
void HandleFocusSessionControl(wux::FrameworkElement const& element);
void WalkVisualTree(winrt::Windows::UI::Xaml::DependencyObject const& root);
void RegisterCoreWindowEvents();
void UnregisterCoreWindowEvents();
void RevokeLayoutUpdated();
void ApplyNotificationCenterCollapsedState(bool collapsed);
void UpdateNotificationCollapseButtonPosition();
void SetupNotificationCenterCollapseButton();
void RestoreNotificationCenterCollapse();

void RevokeLayoutUpdated() {
    if (t_coreWindowData.layoutUpdatedFe && t_coreWindowData.layoutUpdatedToken.value != 0) {
        try {
            t_coreWindowData.layoutUpdatedFe.LayoutUpdated(t_coreWindowData.layoutUpdatedToken);
        } catch (...) {}
    }
    t_coreWindowData.layoutUpdatedToken = {};
    t_coreWindowData.layoutUpdatedFe = nullptr;
}

void UnregisterFocusSessionControl() {
    if (m_focusSessionControl && m_focusSessionVisibilityToken != 0) {
        try {
            if (auto dispatcher = m_focusSessionControl.Dispatcher()) {
                if (!dispatcher.HasThreadAccess()) {
                    return;
                }
            }
            m_focusSessionControl.UnregisterPropertyChangedCallback(
                wux::UIElement::VisibilityProperty(),
                m_focusSessionVisibilityToken);
        } catch (...) {}
        m_focusSessionVisibilityToken = 0;
    }
}

void ApplyNotificationCenterCollapsedState(bool collapsed) {
    m_isNotificationCenterCollapsed = collapsed;
    try { RestoreNotificationViewportMinimum(); } catch (...) {}

    try {
        if (m_notificationCenterGrid) {
            if (collapsed) {
                m_notificationCenterGrid.MinHeight(0.0);
                m_notificationCenterGrid.VerticalAlignment(wux::VerticalAlignment::Bottom);
            } else {
                m_notificationCenterGrid.ClearValue(wux::FrameworkElement::MinHeightProperty());
                m_notificationCenterGrid.ClearValue(wux::FrameworkElement::VerticalAlignmentProperty());
            }
        }
    } catch (...) {}

    try {
        if (m_notificationCenterView) {
            if (collapsed) {
                m_notificationCenterView.Height(0.0);
            } else {
                m_notificationCenterView.ClearValue(wux::FrameworkElement::HeightProperty());
            }
        }
    } catch (...) {}

    try {
        if (m_dndSubtext) {
            if (collapsed) {
                m_dndSubtext.Height(0.0);
            } else {
                m_dndSubtext.ClearValue(wux::FrameworkElement::HeightProperty());
            }
        }
    } catch (...) {}

    try {
        if (m_dndSubtextBorder) {
            if (collapsed) {
                m_dndSubtextBorder.Height(0.0);
            } else {
                m_dndSubtextBorder.ClearValue(wux::FrameworkElement::HeightProperty());
            }
        }
    } catch (...) {}

    if (m_notificationCollapseIcon) {
        try {
            m_notificationCollapseIcon.Glyph(collapsed ? L"\uE70E" : L"\uE70D");
        } catch (...) {}
    }

    if (m_notificationCollapseButton) {
        try {
            wuxc::ToolTipService::SetToolTip(
                m_notificationCollapseButton,
                winrt::box_value(winrt::hstring(collapsed ? L"Expand notifications" : L"Collapse notifications")));
        } catch (...) {}
    }
}

void SetupNotificationCenterCollapseButton() {
    if (!GetCollapsibleNotificationCenterSetting()) {
        return;
    }
    if (!m_notificationCenterTopBanner || !m_notificationCenterView) {
        return;
    }

    if (!m_notificationCollapseButton) {
        m_notificationCollapseButton = wuxc::Button();
        m_notificationCollapseButton.Name(L"CustomNotificationCollapseButton");
        m_notificationCollapseButton.Width(24);
        m_notificationCollapseButton.Height(24);
        m_notificationCollapseButton.Padding(wux::Thickness{0, 0, 0, 0});
        m_notificationCollapseButton.Margin(wux::Thickness{8, 0, 0, 0});
        m_notificationCollapseButton.HorizontalAlignment(wux::HorizontalAlignment::Right);
        m_notificationCollapseButton.VerticalAlignment(wux::VerticalAlignment::Center);
        m_notificationCollapseButton.CornerRadius(GetStandardCornerRadius());

        if (m_calendarExpandCollapseButton) {
            try {
                if (auto s = m_calendarExpandCollapseButton.Style()) {
                    m_notificationCollapseButton.Style(s);
                }
            } catch (...) {}
        } else {
            try {
                auto res = wux::Application::Current().Resources();
                if (res.HasKey(winrt::box_value(L"SubtleButtonStyle"))) {
                    m_notificationCollapseButton.Style(
                        res.Lookup(winrt::box_value(L"SubtleButtonStyle")).try_as<wux::Style>());
                }
            } catch (...) {}
        }

        m_notificationCollapseIcon = wuxc::FontIcon();
        m_notificationCollapseIcon.Glyph(m_isNotificationCenterCollapsed ? L"\uE70E" : L"\uE70D");
        m_notificationCollapseIcon.FontSize(12);
        m_notificationCollapseButton.Content(m_notificationCollapseIcon);

        m_notificationCollapseBtnToken = m_notificationCollapseButton.Click(
            [](wf::IInspectable const&, wux::RoutedEventArgs const&) {
                ApplyNotificationCenterCollapsedState(!m_isNotificationCenterCollapsed);
            });
    } else if (m_calendarExpandCollapseButton && !m_notificationCollapseButton.Style()) {
        try {
            if (auto s = m_calendarExpandCollapseButton.Style()) {
                m_notificationCollapseButton.Style(s);
            }
        } catch (...) {}
    }

    if (m_notificationCenterTopBanner) {
        if (!m_notificationCollapseColumn) {
            auto cols = m_notificationCenterTopBanner.ColumnDefinitions();
            m_notificationCollapseColumn = wuxc::ColumnDefinition();
            m_notificationCollapseColumn.Width(wux::GridLength{0, wux::GridUnitType::Auto});
            cols.Append(m_notificationCollapseColumn);
            wuxc::Grid::SetColumn(m_notificationCollapseButton, cols.Size() - 1);
        }
        if (m_dndButton) {
            wuxc::Grid::SetRow(m_notificationCollapseButton, wuxc::Grid::GetRow(m_dndButton));
        }

        auto parent = m_notificationCollapseButton.Parent();
        if (parent != m_notificationCenterTopBanner) {
            if (parent) {
                if (auto parentPanel = parent.try_as<wuxc::Panel>()) {
                    uint32_t idx = 0;
                    if (parentPanel.Children().IndexOf(m_notificationCollapseButton, idx)) {
                        parentPanel.Children().RemoveAt(idx);
                    }
                }
            }
            m_notificationCenterTopBanner.Children().Append(m_notificationCollapseButton);
        }
    }

    if (m_notificationsTextBlock && m_notificationsTextTappedToken.value == 0) {
        try {
            m_notificationsTextTappedToken = m_notificationsTextBlock.Tapped(
                [](wf::IInspectable const&, wuxi::TappedRoutedEventArgs const&) {
                    ApplyNotificationCenterCollapsedState(!m_isNotificationCenterCollapsed);
                });
        } catch (...) {}
    }

    ApplyNotificationCenterCollapsedState(m_isNotificationCenterCollapsed);
}

void RestoreNotificationCenterCollapse() {
    try {
        if (m_notificationCollapseButton) {
            if (m_notificationCollapseBtnToken.value != 0) {
                m_notificationCollapseButton.Click(m_notificationCollapseBtnToken);
                m_notificationCollapseBtnToken = {};
            }
            if (auto parent = m_notificationCollapseButton.Parent()) {
                if (auto parentPanel = parent.try_as<wuxc::Panel>()) {
                    uint32_t idx = 0;
                    if (parentPanel.Children().IndexOf(m_notificationCollapseButton, idx)) {
                        parentPanel.Children().RemoveAt(idx);
                    }
                }
            }
            m_notificationCollapseButton = nullptr;
        }
        m_notificationCollapseIcon = nullptr;

        if (m_notificationCenterTopBanner && m_notificationCollapseColumn) {
            try {
                auto cols = m_notificationCenterTopBanner.ColumnDefinitions();
                uint32_t idx = 0;
                if (cols.IndexOf(m_notificationCollapseColumn, idx)) {
                    cols.RemoveAt(idx);
                }
            } catch (...) {}
            m_notificationCollapseColumn = nullptr;
        }

        if (m_notificationsTextBlock && m_notificationsTextTappedToken.value != 0) {
            m_notificationsTextBlock.Tapped(m_notificationsTextTappedToken);
            m_notificationsTextTappedToken = {};
        }
        m_notificationsTextBlock = nullptr;

        m_dndButton = nullptr;

        if (m_notificationCenterGrid) {
            m_notificationCenterGrid.ClearValue(wux::FrameworkElement::MinHeightProperty());
            m_notificationCenterGrid.ClearValue(wux::FrameworkElement::VerticalAlignmentProperty());
            m_notificationCenterGrid = nullptr;
        }

        if (m_notificationCenterView) {
            m_notificationCenterView.ClearValue(wux::FrameworkElement::HeightProperty());
            m_notificationCenterView = nullptr;
        }

        if (m_dndSubtext) {
            m_dndSubtext.ClearValue(wux::FrameworkElement::HeightProperty());
            m_dndSubtext = nullptr;
        }

        if (m_dndSubtextBorder) {
            m_dndSubtextBorder.ClearValue(wux::FrameworkElement::HeightProperty());
            m_dndSubtextBorder = nullptr;
        }

        m_notificationCenterTopBanner = nullptr;
        m_calendarExpandCollapseButton = nullptr;
    } catch (...) {}
}

namespace {

constexpr double kDescriptionOpacity = 0.7;
constexpr wchar_t kShowMoreLabel[] = L"Show\u00A0more";

struct DescriptionLink {
    size_t offset;
    size_t length;
    std::wstring url;
};

struct DescriptionContent {
    std::wstring text;
    std::vector<DescriptionLink> links;
};

std::wstring DecodeDescriptionEntities(std::wstring_view text) {
    std::wstring decoded;
    decoded.reserve(text.size());
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] == L'&') {
            const size_t end = text.substr(i, 12).find(L';');
            if (end != std::wstring_view::npos) {
                const auto entity = text.substr(i + 1, end - 1);
                constexpr std::wstring_view names[] = {L"amp", L"lt", L"gt", L"quot", L"apos", L"nbsp"};
                constexpr wchar_t values[] = {L'&', L'<', L'>', L'"', L'\'', L'\u00A0'};
                unsigned int code = 0;
                if (entity.starts_with(L'#')) {
                    auto digits = entity.substr(1);
                    const bool hex = StartsWithIgnoreCase(digits, L"x");
                    if (hex) digits.remove_prefix(1);
                    constexpr std::wstring_view hexDigits = L"0123456789abcdef";
                    for (wchar_t c : digits) {
                        const auto digit = hexDigits.find(std::towlower(c));
                        const unsigned int base = hex ? 16 : 10;
                        if (digit >= base || code > (0x10FFFF - digit) / base) {
                            code = 0;
                            break;
                        }
                        code = code * base + static_cast<unsigned int>(digit);
                    }
                } else {
                    for (size_t j = 0; j < ARRAYSIZE(names); ++j) {
                        if (entity == names[j]) {
                            code = values[j];
                            break;
                        }
                    }
                }
                if (code != 0 && (code < 0xD800 || code > 0xDFFF)) {
                    if (code >= 0x10000) {
                        code -= 0x10000;
                        decoded += static_cast<wchar_t>(0xD800 + (code >> 10));
                        code = 0xDC00 + (code & 0x3FF);
                    }
                    decoded += static_cast<wchar_t>(code);
                    i += end;
                    continue;
                }
            }
        }
        decoded += text[i];
    }
    return decoded;
}

std::wstring_view DescriptionHref(std::wstring_view attributes) {
    while (!attributes.empty()) {
        const size_t nameStart = attributes.find_first_not_of(L" \t\r\n\f");
        if (nameStart == std::wstring_view::npos) break;
        attributes.remove_prefix(nameStart);
        const size_t nameEnd = attributes.find_first_of(L" \t\r\n\f=");
        if (nameEnd == std::wstring_view::npos) break;
        const auto name = attributes.substr(0, nameEnd);
        attributes.remove_prefix(nameEnd);
        const size_t equals = attributes.find_first_not_of(L" \t\r\n\f");
        if (equals == std::wstring_view::npos) break;
        attributes.remove_prefix(equals);
        if (!attributes.starts_with(L'=')) continue;
        attributes.remove_prefix(1);

        const size_t valueStart = attributes.find_first_not_of(L" \t\r\n\f");
        if (valueStart == std::wstring_view::npos) break;
        attributes.remove_prefix(valueStart);
        const wchar_t quote = attributes.front();
        const bool quoted = quote == L'\'' || quote == L'"';
        if (quoted) attributes.remove_prefix(1);
        const size_t valueEnd = quoted ? attributes.find(quote) : attributes.find_first_of(L" \t\r\n\f");
        if (name.size() == 4 && StartsWithIgnoreCase(name, L"href")) {
            return attributes.substr(0, valueEnd);
        }
        if (valueEnd == std::wstring_view::npos) break;
        attributes.remove_prefix(valueEnd + (quoted ? 1 : 0));
    }
    return {};
}

void AppendDescriptionText(DescriptionContent& content, std::wstring_view text) {
    const size_t offset = content.text.size();
    content.text += text;
    auto remaining = text;
    for (auto url = FindUrlInText(remaining); !url.empty(); url = FindUrlInText(remaining)) {
        const size_t start = static_cast<size_t>(url.data() - text.data());
        content.links.push_back({offset + start, url.size(), std::wstring(url)});
        remaining = text.substr(start + url.size());
    }
}

DescriptionContent ParseDescription(std::wstring_view raw, std::wstring_view eventUrl) {
    DescriptionContent content;
    std::optional<DescriptionLink> anchor;
    auto appendText = [&](std::wstring_view text) {
        auto decoded = DecodeDescriptionEntities(text);
        if (anchor) {
            content.text += decoded;
        } else {
            AppendDescriptionText(content, decoded);
        }
    };
    auto closeAnchor = [&]() {
        if (anchor && HttpSchemeLength(anchor->url) != 0) {
            if (anchor->offset == content.text.size()) content.text += anchor->url;
            anchor->length = content.text.size() - anchor->offset;
            content.links.push_back(std::move(*anchor));
        }
        anchor.reset();
    };

    // Recognize the HTML tags commonly exported in calendar descriptions.
    size_t textStart = 0;
    for (size_t pos = raw.find(L'<'); pos != std::wstring_view::npos; pos = raw.find(L'<', pos + 1)) {
        auto tag = raw.substr(pos + 1);
        const bool closing = tag.starts_with(L'/');
        if (closing) tag.remove_prefix(1);
        const auto name = tag.substr(0, tag.find_first_of(L" \t\r\n\f/<>"));
        auto hasName = [&](std::wstring_view value) {
            return name.size() == value.size() && StartsWithIgnoreCase(name, value);
        };
        const bool isAnchor = hasName(L"a");
        const bool isBreak = hasName(L"br");
        const bool isParagraph = hasName(L"p") || hasName(L"div");
        if (!isAnchor && !isBreak && !isParagraph && !hasName(L"span") &&
            !hasName(L"b") && !hasName(L"strong") && !hasName(L"i") && !hasName(L"em")) continue;
        size_t end = name.size();
        wchar_t quote = 0;
        for (; end < tag.size(); ++end) {
            const wchar_t c = tag[end];
            if (c == L'<' || (c == L'>' && quote == 0)) break;
            if (quote == c) {
                quote = 0;
            } else if (quote == 0 && (c == L'"' || c == L'\'')) {
                quote = c;
            }
        }
        if (end == tag.size() || tag[end] != L'>') continue;

        appendText(raw.substr(textStart, pos - textStart));
        if (isAnchor) {
            closeAnchor();
            if (!closing) {
                const auto href = DescriptionHref(tag.substr(name.size(), end - name.size()));
                anchor.emplace(DescriptionLink{content.text.size(), 0, TrimW(DecodeDescriptionEntities(href))});
            }
        } else if (isBreak || (isParagraph && !content.text.empty() && content.text.back() != L'\n')) {
            content.text += L'\n';
        }
        pos += end + (closing ? 2 : 1);
        textStart = pos + 1;
    }
    appendText(raw.substr(textStart));
    closeAnchor();

    if (HttpSchemeLength(eventUrl) != 0 &&
        std::none_of(content.links.begin(), content.links.end(),
                     [eventUrl](auto const& link) { return link.url == eventUrl; })) {
        if (!content.text.empty() && !std::iswspace(content.text.back())) content.text += L' ';
        content.links.push_back({content.text.size(), eventUrl.size(), std::wstring(eventUrl)});
        content.text += eventUrl;
    }
    return content;
}

wuxd::Hyperlink MakeDescriptionLink(std::wstring_view labelText) {
    auto label = wuxd::Run();
    label.Text(winrt::hstring(labelText));
    auto link = wuxd::Hyperlink();
    // XAML supplies the theme foreground for normal, hover and pressed states.
    link.UnderlineStyle(wuxd::UnderlineStyle::None);
    link.Inlines().Append(label);
    return link;
}

wuxd::Run MakeDescriptionRun(wuxc::TextBlock const& text, winrt::hstring const& content) {
    auto run = wuxd::Run();
    run.Text(content);
    if (auto foreground = text.Foreground().try_as<wuxm::SolidColorBrush>()) {
        auto brush = wuxm::SolidColorBrush(foreground.Color());
        brush.Opacity(foreground.Opacity() * kDescriptionOpacity);
        run.Foreground(brush);
    }
    return run;
}

void SetDescriptionInlines(wuxc::TextBlock const& text, DescriptionContent const& content,
                           size_t length, bool setNavigateUri = true) {
    auto inlines = text.Inlines();
    inlines.Clear();
    const std::wstring_view description = content.text;
    auto appendText = [&](size_t offset, size_t count) {
        if (count != 0) {
            inlines.Append(MakeDescriptionRun(text, winrt::hstring(description.substr(offset, count))));
        }
    };
    size_t offset = 0;
    for (const auto& link : content.links) {
        if (link.offset >= length) break;
        appendText(offset, link.offset - offset);
        const size_t count = std::min(link.length, length - link.offset);
        auto hyperlink = MakeDescriptionLink(description.substr(link.offset, count));
        if (setNavigateUri) {
            try {
                hyperlink.NavigateUri(wf::Uri(winrt::hstring(link.url)));
            } catch (...) {
                appendText(link.offset, count);
                offset = link.offset + count;
                continue;
            }
        }
        inlines.Append(hyperlink);
        offset = link.offset + count;
    }
    appendText(offset, length - offset);
}

void ShowFullDescription(wuxc::TextBlock const& text, DescriptionContent const& content) {
    if (content.links.empty()) {
        text.Inlines().Clear();
        text.Opacity(kDescriptionOpacity);
        text.Text(winrt::hstring(content.text));
    } else {
        text.Opacity(1);
        SetDescriptionInlines(text, content, content.text.size());
    }
}

size_t DescriptionPrefixLength(std::wstring_view description, size_t length) {
    // Keep a UTF-16 surrogate pair together and put the link after visible text.
    while (length > 0 &&
           (std::iswspace(description[length - 1]) ||
            (description[length - 1] >= 0xD800 && description[length - 1] <= 0xDBFF))) {
        --length;
    }
    return length;
}

bool FitsDescriptionLines(wuxc::TextBlock const& probe, wf::Size available, int maxLines) {
    probe.MaxLines(maxLines);
    probe.Measure(available);
    const float limitedHeight = probe.DesiredSize().Height;
    probe.MaxLines(0);
    probe.Measure(available);
    return probe.DesiredSize().Height <= limitedHeight + 0.01f;
}

struct EventDescription {
    wuxc::TextBlock text{nullptr};
    wuxd::Hyperlink showMore{nullptr};
    wuxd::Hyperlink showLess{nullptr};
    wux::FrameworkElement::SizeChanged_revoker resizeRevoker;
    wuxd::Hyperlink::Click_revoker showMoreRevoker;
    wuxd::Hyperlink::Click_revoker showLessRevoker;
    DescriptionContent content;
    int maxLines{};
    float lastWidth{};
    bool expanded{};

    void ToggleExpanded() {
        expanded = !expanded;
        if (expanded) {
            text.MaxLines(0);
            text.Opacity(1);
            SetDescriptionInlines(text, content, content.text.size());
            auto inlines = text.Inlines();
            inlines.Append(wuxd::LineBreak());
            inlines.Append(showLess);
        } else {
            text.MaxLines(maxLines);
            lastWidth = 0;
            UpdatePreview(static_cast<float>(text.ActualWidth()));
        }
    }

    void UpdatePreview(float width) {
        if (expanded || width <= 0 || width == lastWidth) return;
        lastWidth = width;

        // Measure the rendered description with the card's actual typography and width.
        auto probe = wuxc::TextBlock();
        probe.FontFamily(text.FontFamily());
        probe.FontSize(text.FontSize());
        probe.FontStretch(text.FontStretch());
        probe.FontStyle(text.FontStyle());
        probe.FontWeight(text.FontWeight());
        probe.CharacterSpacing(text.CharacterSpacing());
        probe.Language(text.Language());
        probe.FlowDirection(text.FlowDirection());
        probe.TextReadingOrder(text.TextReadingOrder());
        probe.IsTextScaleFactorEnabled(text.IsTextScaleFactorEnabled());
        probe.IsTextSelectionEnabled(text.IsTextSelectionEnabled());
        probe.TextWrapping(text.TextWrapping());

        const wf::Size available{width, std::numeric_limits<float>::infinity()};
        SetDescriptionInlines(probe, content, content.text.size(), false);
        if (FitsDescriptionLines(probe, available, maxLines)) {
            ShowFullDescription(text, content);
            return;
        }

        auto probeShowMore = MakeDescriptionLink(kShowMoreLabel);
        auto setPreview = [&](wuxc::TextBlock const& target, size_t length,
                              wuxd::Hyperlink const& toggle, bool setNavigateUri) {
            const size_t prefixLength = DescriptionPrefixLength(content.text, length);
            SetDescriptionInlines(target, content, prefixLength, setNavigateUri);
            auto inlines = target.Inlines();
            if (prefixLength != 0) {
                inlines.Append(MakeDescriptionRun(target, L"\u2060\u2026\u00A0"));
            }
            inlines.Append(toggle);
        };

        // Find a prefix whose last visible line can also hold the inline link.
        size_t first = 0;
        size_t last = content.text.size() - 1;
        while (first < last) {
            const size_t middle = first + (last - first + 1) / 2;
            setPreview(probe, middle, probeShowMore, false);
            if (FitsDescriptionLines(probe, available, maxLines)) {
                first = middle;
            } else {
                last = middle - 1;
            }
        }

        text.Opacity(1);
        setPreview(text, first, showMore, true);
    }
};

[[clang::no_destroy]] std::optional<std::vector<std::shared_ptr<EventDescription>>> g_eventDescriptions;

wuxc::TextBlock CreateEventDescription(DescriptionContent content, int maxLines) {
    auto text = wuxc::TextBlock();
    text.TextWrapping(wux::TextWrapping::Wrap);
    text.IsTextSelectionEnabled(true);
    ShowFullDescription(text, content);
    if (maxLines <= 0) return text;

    text.MaxLines(maxLines);
    auto description = std::make_shared<EventDescription>();
    description->text = text;
    description->showMore = MakeDescriptionLink(kShowMoreLabel);
    description->showLess = MakeDescriptionLink(L"Show less");
    description->content = std::move(content);
    description->maxLines = maxLines;
    std::weak_ptr<EventDescription> weakDescription = description;
    description->resizeRevoker = text.SizeChanged(winrt::auto_revoke,
        [weakDescription](auto const&, wux::SizeChangedEventArgs const& args) {
            if (auto description = weakDescription.lock()) {
                try {
                    description->UpdatePreview(args.NewSize().Width);
                } catch (...) {
                    Wh_Log(L"Could not measure event description");
                }
            }
        });
    auto toggleExpanded = [weakDescription](auto const&, auto const&) {
        if (auto description = weakDescription.lock()) {
            try {
                description->ToggleExpanded();
            } catch (...) {
                Wh_Log(L"Could not toggle event description");
            }
        }
    };
    description->showMoreRevoker = description->showMore.Click(winrt::auto_revoke, toggleExpanded);
    description->showLessRevoker = description->showLess.Click(winrt::auto_revoke, toggleExpanded);
    if (!g_eventDescriptions) {
        g_eventDescriptions.emplace();
    }
    g_eventDescriptions->push_back(std::move(description));
    return text;
}

}  // namespace

void RestoreCalendarContent() {
    DWORD owner = g_ownerThreadId.load();
    if (owner != 0 && owner != GetCurrentThreadId()) {
        return;
    }

    RevokeLayoutUpdated();
    UnregisterFocusSessionControl();
    RestoreFlyoutViewport();
    RestoreNotificationCenterCollapse();
    g_eventDescriptions.reset();

    if (m_focusSessionControl) {
        try {
            m_focusSessionControl.Visibility(m_originalFocusSessionVisibility);
            Wh_Log(L"Restored FocusSessionControl visibility to original value");
        } catch (...) {}
        m_focusSessionControl = nullptr;
    }

    try {
        if (m_prevDayButton) {
            if (m_prevBtnToken.value != 0) { m_prevDayButton.Click(m_prevBtnToken); m_prevBtnToken = {}; }
            m_prevDayButton.KeyboardAccelerators().Clear();
        }
    } catch (...) {}
    try {
        if (m_nextDayButton) {
            if (m_nextBtnToken.value != 0) { m_nextDayButton.Click(m_nextBtnToken); m_nextBtnToken = {}; }
            m_nextDayButton.KeyboardAccelerators().Clear();
        }
    } catch (...) {}
    try {
        if (m_refreshButton && m_refreshBtnToken.value != 0) {
            m_refreshButton.Click(m_refreshBtnToken); m_refreshBtnToken = {};
        }
    } catch (...) {}
    try {
        if (m_dateButton && m_dateBtnClickToken.value != 0) {
            m_dateButton.Click(m_dateBtnClickToken);
            m_dateBtnClickToken = {};
        }
        if (m_calendarView && m_calendarViewSelectionChangedToken.value != 0) {
            m_calendarView.SelectedDatesChanged(m_calendarViewSelectionChangedToken);
            m_calendarViewSelectionChangedToken = {};
        }
        if (m_calendarView && m_calendarViewDayItemChangingToken.value != 0) {
            m_calendarView.CalendarViewDayItemChanging(m_calendarViewDayItemChangingToken);
            m_calendarViewDayItemChangingToken = {};
        }
        if (m_calendarView && m_calendarViewPreviewKeyDownToken.value != 0) {
            m_calendarView.PreviewKeyDown(m_calendarViewPreviewKeyDownToken);
            m_calendarViewPreviewKeyDownToken = {};
        }
        if (m_rootGrid && m_rootGridThemeChangedToken.value != 0) {
            m_rootGrid.ActualThemeChanged(m_rootGridThemeChangedToken);
            m_rootGridThemeChangedToken = {};
        }
        if (m_datePicker) {
            if (m_datePickerDayItemChangingToken.value != 0) {
                m_datePicker.CalendarViewDayItemChanging(m_datePickerDayItemChangingToken);
                m_datePickerDayItemChangingToken = {};
            }
            if (m_datePickerOpenedToken.value != 0) {
                m_datePicker.Opened(m_datePickerOpenedToken);
                m_datePickerOpenedToken = {};
            }
            if (m_datePickerLoadedToken.value != 0) {
                m_datePicker.Loaded(m_datePickerLoadedToken);
                m_datePickerLoadedToken = {};
            }
            if (m_dateChangedToken.value != 0) {
                m_datePicker.DateChanged(m_dateChangedToken);
                m_dateChangedToken = {};
            }
        }
    } catch (...) {}

    if (m_hostScrollViewer) {
        try {
            if (m_originalCalendarContent) {
                m_hostScrollViewer.Content(m_originalCalendarContent);
            } else if (m_hostScrollViewer.Content() == m_rootGrid) {
                m_hostScrollViewer.Content(nullptr);
            }
            m_hostScrollViewer.VerticalScrollBarVisibility(m_originalVerticalScrollBarVisibility);
            m_hostScrollViewer.HorizontalScrollBarVisibility(m_originalHorizontalScrollBarVisibility);
        } catch (...) {}
        m_originalCalendarContent = nullptr;
        m_hostScrollViewer = nullptr;
    }

    if (m_rootGrid) {
        try { m_rootGrid.Children().Clear(); } catch (...) {}
        m_rootGrid = nullptr;
    }
    {
        std::lock_guard<std::mutex> lock(g_watcherMutex);
        if (m_itemsControl) {
            try { m_itemsControl.Items().Clear(); } catch (...) {}
            m_itemsControl = nullptr;
        }
    }
    m_eventsScrollViewer = nullptr;
    m_headerGrid = nullptr;
    m_prevDayButton = nullptr;
    m_nextDayButton = nullptr;
    m_refreshButton = nullptr;
    m_dateButton = nullptr;
    m_dateButtonText = nullptr;
    m_calendarView = nullptr;
    m_datePicker = nullptr;
    m_datePickerText = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_watcherMutex);
        m_prevDayAccel = nullptr;
        m_nextDayAccel = nullptr;
    }
    g_ownerThreadId.store(0);
    g_lastOpenTick = 0;
}

void PopulateItemsControl(std::vector<CalendarEvent> const& events) {
    if (!m_itemsControl) return;
    g_eventDescriptions.reset();
    m_itemsControl.Items().Clear();

    if (events.empty()) {
        auto border = wuxc::Border();
        border.Margin(wux::Thickness{0, 2, 0, 4});
        border.Padding(wux::Thickness{12, 16, 12, 16});
        border.CornerRadius(GetStandardCornerRadius());
        border.Background(GetCardBackgroundBrush());
        border.BorderBrush(GetCardBorderBrush());
        border.BorderThickness(wux::Thickness{1, 1, 1, 1});
        auto tb = wuxc::TextBlock();
        auto paths = GetIcsPathsSetting();
        if (paths.empty()) {
            tb.Text(L"Please set a calendar path or URL in the mod settings.");
        } else {
            SYSTEMTIME today;
            GetLocalTime(&today);
            bool isToday = (m_currentFilterDate.wYear == today.wYear &&
                            m_currentFilterDate.wMonth == today.wMonth &&
                            m_currentFilterDate.wDay == today.wDay);
            tb.Text(isToday ? L"No events scheduled for today" : L"No events scheduled for this date");
        }
        tb.Opacity(0.7);
        tb.TextWrapping(wux::TextWrapping::Wrap);
        tb.HorizontalAlignment(wux::HorizontalAlignment::Center);
        tb.IsTextSelectionEnabled(true);
        border.Child(tb);
        m_itemsControl.Items().Append(border);
        return;
    }

    int timeColumnWidth = GetTimeColumnWidthSetting();
    bool applyBorders = ShouldApplyColorsOnEventBorders();
    bool dark = IsDarkTheme(m_rootGrid);

    for (const auto& ev : events) {
        auto border = wuxc::Border();
        border.Margin(wux::Thickness{0, 2, 0, 4});
        border.Padding(wux::Thickness{8, 6, 8, 6});
        border.CornerRadius(GetStandardCornerRadius());
        border.Background(GetCardBackgroundBrush());
        std::wstring colChoice = applyBorders ? FindSourceColour(g_settings.sources, ev.source) : L"none";
        if (_wcsicmp(colChoice.c_str(), L"none") != 0) {
            auto color = GetColorForPreset(colChoice, dark, m_rootGrid);
            border.BorderBrush(wuxm::SolidColorBrush(color));
        } else {
            border.BorderBrush(GetCardBorderBrush());
        }
        border.BorderThickness(wux::Thickness{1, 1, 1, 1});

        auto eventGrid = wuxc::Grid();

        if (!ev.isAllDay) {
            wuxc::ColumnDefinition timeWidth{};
            timeWidth.Width(timeColumnWidth > 0
                ? wux::GridLength{static_cast<double>(timeColumnWidth), wux::GridUnitType::Pixel}
                : wux::GridLength{0, wux::GridUnitType::Auto});
            eventGrid.ColumnDefinitions().Append(timeWidth);

            auto timeColumn = wuxc::StackPanel();
            timeColumn.VerticalAlignment(wux::VerticalAlignment::Center);
            timeColumn.Margin(wux::Thickness{0, 0, 8, 0});

            WCHAR buf[64];
            auto startTimeTb = wuxc::TextBlock();
            startTimeTb.IsTextSelectionEnabled(true);
            if (GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &ev.startLocal, nullptr, buf, ARRAYSIZE(buf)) != 0) {
                startTimeTb.Text(winrt::hstring(buf));
            }
            timeColumn.Children().Append(startTimeTb);

            if (ev.hasEnd && GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &ev.endLocal, nullptr, buf, ARRAYSIZE(buf)) != 0) {
                auto endTimeTb = wuxc::TextBlock();
                endTimeTb.Text(winrt::hstring(buf));
                endTimeTb.Opacity(0.7);
                endTimeTb.IsTextSelectionEnabled(true);
                timeColumn.Children().Append(endTimeTb);
            }
            eventGrid.Children().Append(timeColumn);
        }

        wuxc::ColumnDefinition detailsWidth{};
        detailsWidth.Width(wux::GridLength{1, wux::GridUnitType::Star});
        const uint32_t detailsIndex = eventGrid.ColumnDefinitions().Size();
        eventGrid.ColumnDefinitions().Append(detailsWidth);

        auto detailsColumn = wuxc::StackPanel();
        detailsColumn.VerticalAlignment(wux::VerticalAlignment::Top);
        wuxc::Grid::SetColumn(detailsColumn, detailsIndex);
        eventGrid.Children().Append(detailsColumn);

        auto nameTb = wuxc::TextBlock();
        nameTb.Text(winrt::hstring(ev.name));
        nameTb.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
        nameTb.TextWrapping(wux::TextWrapping::Wrap);
        nameTb.IsTextSelectionEnabled(true);
        detailsColumn.Children().Append(nameTb);

        std::wstring detailsText = ev.location;
        if (!detailsText.empty() && !ev.notes.empty()) detailsText += L" - ";
        detailsText += ev.notes;
        auto description = ParseDescription(detailsText, ev.url);
        if (!description.text.empty()) {
            detailsColumn.Children().Append(
                CreateEventDescription(std::move(description), g_settings.maxDescriptionLines));
        }

        border.Child(eventGrid);
        m_itemsControl.Items().Append(border);
    }
}

SYSTEMTIME WinRtDateTimeToLocalSystemTime(wf::DateTime const& dt) {
    auto ticks = dt.time_since_epoch().count();
    ULARGE_INTEGER uli;
    uli.QuadPart = static_cast<ULONGLONG>(ticks);
    FILETIME ft;
    ft.dwLowDateTime = uli.LowPart;
    ft.dwHighDateTime = uli.HighPart;

    SYSTEMTIME stUtc{}, stLocal{};
    FileTimeToSystemTime(&ft, &stUtc);
    SystemTimeToTzSpecificLocalTime(nullptr, &stUtc, &stLocal);
    return stLocal;
}

winrt::Windows::UI::Color GetAccentFillColorSecondary(wux::FrameworkElement const& fe = nullptr) {
    try {
        if (fe) {
            auto res = fe.Resources();
            if (res && res.HasKey(winrt::box_value(L"AccentFillColorSecondaryBrush"))) {
                if (auto b = res.Lookup(winrt::box_value(L"AccentFillColorSecondaryBrush")).try_as<wuxm::SolidColorBrush>()) {
                    return b.Color();
                }
            }
        }
        if (m_rootGrid) {
            auto res = m_rootGrid.Resources();
            if (res && res.HasKey(winrt::box_value(L"AccentFillColorSecondaryBrush"))) {
                if (auto b = res.Lookup(winrt::box_value(L"AccentFillColorSecondaryBrush")).try_as<wuxm::SolidColorBrush>()) {
                    return b.Color();
                }
            }
        }
    } catch (...) {}
    try {
        if (auto app = wux::Application::Current()) {
            auto res = app.Resources();
            if (res && res.HasKey(winrt::box_value(L"AccentFillColorSecondaryBrush"))) {
                if (auto b = res.Lookup(winrt::box_value(L"AccentFillColorSecondaryBrush")).try_as<wuxm::SolidColorBrush>()) {
                    return b.Color();
                }
            }
            if (res && res.HasKey(winrt::box_value(L"SystemAccentColor"))) {
                return winrt::unbox_value<winrt::Windows::UI::Color>(res.Lookup(winrt::box_value(L"SystemAccentColor")));
            }
        }
    } catch (...) {}
    return winrt::Windows::UI::Color{255, 0, 120, 215};
}

bool IsDarkTheme(wux::FrameworkElement const& fe) {
    try {
        if (fe) {
            auto theme = fe.ActualTheme();
            if (theme == wux::ElementTheme::Dark) return true;
            if (theme == wux::ElementTheme::Light) return false;
        }
    } catch (...) {}
    try {
        if (m_calendarView) {
            auto theme = m_calendarView.ActualTheme();
            if (theme == wux::ElementTheme::Dark) return true;
            if (theme == wux::ElementTheme::Light) return false;
        }
    } catch (...) {}
    try {
        if (m_rootGrid) {
            auto theme = m_rootGrid.ActualTheme();
            if (theme == wux::ElementTheme::Dark) return true;
            if (theme == wux::ElementTheme::Light) return false;
        }
    } catch (...) {}
    try {
        if (auto app = wux::Application::Current()) {
            return app.RequestedTheme() == wux::ApplicationTheme::Dark;
        }
    } catch (...) {}
    DWORD value = 1;
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"SystemUsesLightTheme",
                     RRF_RT_REG_DWORD,
                     nullptr,
                     &value,
                     &size) == ERROR_SUCCESS) {
        return value == 0;
    }
    return false;
}

struct ColorPair {
    winrt::Windows::UI::Color light;
    winrt::Windows::UI::Color dark;
};

// Base array of colours with light and dark tones:
// Red, Green, Blue, Orange, Yellow, Pink
static const ColorPair g_colorPresets[] = {
    // 0: Red
    { winrt::Windows::UI::Color{255, 255, 120, 120}, winrt::Windows::UI::Color{255, 255, 97, 97} },
    // 1: Green
    { winrt::Windows::UI::Color{255, 110, 210, 110}, winrt::Windows::UI::Color{255, 108, 203, 95} },
    // 2: Blue
    { winrt::Windows::UI::Color{255, 115, 185, 255}, winrt::Windows::UI::Color{255, 96, 205, 255} },
    // 3: Orange
    { winrt::Windows::UI::Color{255, 255, 168, 76},  winrt::Windows::UI::Color{255, 255, 160, 67} },
    // 4: Yellow
    { winrt::Windows::UI::Color{255, 250, 212, 60},  winrt::Windows::UI::Color{255, 255, 215, 0} },
    // 5: Pink
    { winrt::Windows::UI::Color{255, 248, 140, 210}, winrt::Windows::UI::Color{255, 255, 128, 235} },
};

winrt::Windows::UI::Color GetColorForPreset(std::wstring const& colourChoice, bool dark, wux::FrameworkElement const& fe) {
    std::wstring lowerChoice = colourChoice;
    std::transform(lowerChoice.begin(), lowerChoice.end(), lowerChoice.begin(), ::towlower);

    if (lowerChoice == L"red") {
        return dark ? g_colorPresets[0].dark : g_colorPresets[0].light;
    } else if (lowerChoice == L"green") {
        return dark ? g_colorPresets[1].dark : g_colorPresets[1].light;
    } else if (lowerChoice == L"blue") {
        return dark ? g_colorPresets[2].dark : g_colorPresets[2].light;
    } else if (lowerChoice == L"orange") {
        return dark ? g_colorPresets[3].dark : g_colorPresets[3].light;
    } else if (lowerChoice == L"yellow") {
        return dark ? g_colorPresets[4].dark : g_colorPresets[4].light;
    } else if (lowerChoice == L"pink") {
        return dark ? g_colorPresets[5].dark : g_colorPresets[5].light;
    }

    // Default: uses accent colour (AccentFillColorSecondaryBrush)
    return GetAccentFillColorSecondary(fe ? fe : (wux::FrameworkElement)m_rootGrid);
}

winrt::Windows::UI::Color GetColorForPreset(std::wstring const& colourChoice, wux::FrameworkElement const& fe) {
    return GetColorForPreset(colourChoice, IsDarkTheme(fe ? fe : (wux::FrameworkElement)m_rootGrid), fe ? fe : (wux::FrameworkElement)m_rootGrid);
}

std::vector<winrt::Windows::UI::Color> ComputeDensityColorsForDate(wf::DateTime const& dt, bool dark, wux::FrameworkElement const& fe = nullptr) {
    SYSTEMTIME stLocal = WinRtDateTimeToLocalSystemTime(dt);
    std::vector<CalendarEvent> events;
    {
        std::lock_guard<std::mutex> lock(g_eventsMutex);
        events = FilterEventsForDate(g_allParsedEvents, stLocal);
    }
    std::vector<winrt::Windows::UI::Color> colors;
    constexpr size_t maxDensityBars = 10;
    colors.reserve(std::min(events.size(), maxDensityBars));
    for (const auto& event : events) {
        std::wstring colChoice = FindSourceColour(g_settings.sources, event.source);
        if (_wcsicmp(colChoice.c_str(), L"none") == 0) {
            continue;
        }
        colors.push_back(GetColorForPreset(colChoice, dark, fe ? fe : (wux::FrameworkElement)m_rootGrid));
        if (colors.size() == maxDensityBars) {
            break;
        }
    }
    // WinUI CalendarViewDayItem stacks density bars from bottom to top,
    // so reverse to ensure earliest events appear on top.
    std::reverse(colors.begin(), colors.end());
    return colors;
}

std::vector<winrt::Windows::UI::Color> ComputeDensityColorsForDate(wf::DateTime const& dt, wux::FrameworkElement const& fe = nullptr) {
    return ComputeDensityColorsForDate(dt, IsDarkTheme(fe ? fe : (wux::FrameworkElement)m_rootGrid), fe ? fe : (wux::FrameworkElement)m_rootGrid);
}

void ApplyCalendarDayItemCornerRadius(
    wuxc::CalendarViewDayItem const& item,
    double radius = 20.0)
{
    if (!item)
        return;

    try {
        int count = wuxm::VisualTreeHelper::GetChildrenCount(item);

        for (int i = 0; i < count; ++i) {
            auto border =
                wuxm::VisualTreeHelper::GetChild(item, i)
                    .try_as<wuxc::Border>();

            if (!border)
                continue;

            border.CornerRadius(
                wux::CornerRadius{radius, radius, radius, radius});
        }
    }
    catch (...) {}
}

void RefreshCalendarDayItems(wux::DependencyObject const& root, bool dark) {
    if (!root) return;
    try {
        int count = wuxm::VisualTreeHelper::GetChildrenCount(root);
        for (int i = 0; i < count; ++i) {
            auto child = wuxm::VisualTreeHelper::GetChild(root, i);
            if (auto dayItem = child.try_as<wuxc::CalendarViewDayItem>()) {
                try { dayItem.ApplyTemplate(); } catch (...) {}
                ApplyCalendarDayItemCornerRadius(dayItem, 20.0);
                dayItem.SetDensityColors(ComputeDensityColorsForDate(dayItem.Date(), dark, dayItem));
            } else {
                RefreshCalendarDayItems(child, dark);
            }
        }
    } catch (...) {}
}

void RefreshCalendarView() {
    bool dark = IsDarkTheme(m_rootGrid ? (wux::FrameworkElement)m_rootGrid : (wux::FrameworkElement)m_calendarView);
    if (m_calendarView && m_calendarView.Visibility() == wux::Visibility::Visible) {
        try {
            RefreshCalendarDayItems(m_calendarView, dark);
        } catch (...) {}
    }
    if (m_datePicker) {
        try {
            if (m_datePicker.IsCalendarOpen()) {
                if (auto window = winrt::Windows::UI::Xaml::Window::Current()) {
                    auto popups = wuxm::VisualTreeHelper::GetOpenPopups(window);
                    for (auto popup : popups) {
                        if (popup.Child()) {
                            RefreshCalendarDayItems(popup.Child(), dark);
                        }
                    }
                }
            }
        } catch (...) {}
    }
}

void UpdateDateDisplayAndCalendar(SYSTEMTIME const& st) {
    if (m_dateButtonText) {
        m_dateButtonText.Text(FormatFilterDate(st));
    }
    if (m_datePicker) {
        try {
            m_datePicker.Date(SystemTimeToWinRtDateTime(st));
        } catch (...) {}
    }
    if (m_datePickerText) {
        try {
            m_datePickerText.Text(FormatFilterDate(st));
        } catch (...) {}
    }
    if (m_calendarView) {
        auto winrtDt = SystemTimeToWinRtDateTime(st);
        m_isUpdatingCalendarSelection = true;
        try {
            m_calendarView.SetDisplayDate(winrtDt);
            m_calendarView.SelectedDates().Clear();
            m_calendarView.SelectedDates().Append(winrtDt);
        } catch (...) {}
        m_isUpdatingCalendarSelection = false;
    }
    RefreshCalendarView();
}

void ChangeSelectedDay(int deltaDays) {
    SYSTEMTIME newDate = ShiftLocalDate(m_currentFilterDate, deltaDays);
    m_currentFilterDate = newDate;

    UpdateDateDisplayAndCalendar(newDate);

    std::vector<CalendarEvent> filtered;
    {
        std::lock_guard<std::mutex> lock(g_eventsMutex);
        filtered = FilterEventsForDate(g_allParsedEvents, newDate);
    }
    PopulateItemsControl(filtered);
}

void OnDatePickerDateChanged(wf::IReference<wf::DateTime> const& newDate) {
    SYSTEMTIME selected{};
    if (newDate) {
        auto dt = newDate.Value();
        auto ticks = dt.time_since_epoch().count();
        ULARGE_INTEGER uli;
        uli.QuadPart = static_cast<ULONGLONG>(ticks);
        FILETIME ft;
        ft.dwLowDateTime = uli.LowPart;
        ft.dwHighDateTime = uli.HighPart;

        SYSTEMTIME stUtc{}, stLocal{};
        FileTimeToSystemTime(&ft, &stUtc);
        SystemTimeToTzSpecificLocalTime(nullptr, &stUtc, &stLocal);
        selected = stLocal;
    } else {
        GetLocalTime(&selected);
    }

    if (selected.wYear == m_currentFilterDate.wYear &&
        selected.wMonth == m_currentFilterDate.wMonth &&
        selected.wDay == m_currentFilterDate.wDay) return;

    m_currentFilterDate = selected;
    if (m_dateButtonText) {
        m_dateButtonText.Text(FormatFilterDate(selected));
    }
    if (m_datePickerText) {
        try {
            m_datePickerText.Text(FormatFilterDate(selected));
        } catch (...) {}
    }
    std::vector<CalendarEvent> filtered;
    {
        std::lock_guard<std::mutex> lock(g_eventsMutex);
        filtered = FilterEventsForDate(g_allParsedEvents, selected);
    }
    PopulateItemsControl(filtered);
}

void OnCalendarViewSelectedDatesChanged(wf::IReference<wf::DateTime> const& newDate) {
    if (m_isUpdatingCalendarSelection) return;
    SYSTEMTIME selected{};
    if (newDate) {
        auto dt = newDate.Value();
        auto ticks = dt.time_since_epoch().count();
        ULARGE_INTEGER uli;
        uli.QuadPart = static_cast<ULONGLONG>(ticks);
        FILETIME ft;
        ft.dwLowDateTime = uli.LowPart;
        ft.dwHighDateTime = uli.HighPart;

        SYSTEMTIME stUtc{}, stLocal{};
        FileTimeToSystemTime(&ft, &stUtc);
        SystemTimeToTzSpecificLocalTime(nullptr, &stUtc, &stLocal);
        selected = stLocal;
    } else {
        GetLocalTime(&selected);
    }

    if (selected.wYear == m_currentFilterDate.wYear &&
        selected.wMonth == m_currentFilterDate.wMonth &&
        selected.wDay == m_currentFilterDate.wDay) return;

    m_currentFilterDate = selected;
    if (m_dateButtonText) {
        m_dateButtonText.Text(FormatFilterDate(selected));
    }
    if (m_datePickerText) {
        try {
            m_datePickerText.Text(FormatFilterDate(selected));
        } catch (...) {}
    }
    std::vector<CalendarEvent> filtered;
    {
        std::lock_guard<std::mutex> lock(g_eventsMutex);
        filtered = FilterEventsForDate(g_allParsedEvents, selected);
    }
    PopulateItemsControl(filtered);
}

void ResetDatePickerToToday() {
    SYSTEMTIME today;
    GetLocalTime(&today);
    m_currentFilterDate = today;
    UpdateDateDisplayAndCalendar(today);
    std::vector<CalendarEvent> events;
    {
        std::lock_guard<std::mutex> lock(g_eventsMutex);
        events = FilterEventsForDate(g_allParsedEvents, today);
    }
    PopulateItemsControl(events);
}

void DispatchUpdateEvents() {
    wuxc::ItemsControl itemsControl{nullptr};
    {
        std::lock_guard<std::mutex> lock(g_watcherMutex);
        itemsControl = m_itemsControl;
    }
    if (!itemsControl) return;
    auto dispatcher = itemsControl.Dispatcher();
    if (!dispatcher) return;

    auto action = dispatcher.TryRunAsync(wuc::CoreDispatcherPriority::Normal, []() {
        if (HANDLE s = g_hStopEvent.load(); s && WaitForSingleObject(s, 0) == WAIT_OBJECT_0) {
            return;
        }
        std::vector<CalendarEvent> filtered;
        {
            std::lock_guard<std::mutex> lock(g_eventsMutex);
            filtered = FilterEventsForDate(g_allParsedEvents, m_currentFilterDate);
        }
        try { PopulateItemsControl(filtered); } catch (...) {}
        RefreshCalendarView();
    });

    if (action) {
        std::lock_guard<std::mutex> lock(g_pendingActionsMutex);
        if (!g_pendingDispatcherActions) {
            g_pendingDispatcherActions.emplace();
        }
        std::erase_if(
            *g_pendingDispatcherActions,
            [](winrt::Windows::Foundation::IAsyncOperation<bool> const& a) {
                return !a || a.Status() !=
                                 winrt::Windows::Foundation::AsyncStatus::Started;
            });
        g_pendingDispatcherActions->push_back(std::move(action));
    }
}

void UpdateMaxHeight(int maxHeight) {
    wuxc::ScrollViewer sv{nullptr};
    {
        std::lock_guard<std::mutex> lock(g_watcherMutex);
        sv = m_eventsScrollViewer;
    }
    if (sv) {
        sv.MaxHeight(maxHeight > 0 ? (double)maxHeight : std::numeric_limits<double>::infinity());
        sv.Height(std::numeric_limits<double>::quiet_NaN());
    }
}

namespace {

double VerticalThickness(wux::Thickness const& t) {
    return t.Top + t.Bottom;
}

double DesiredHeightWithoutMargin(wux::FrameworkElement const& element) {
    return std::max(0.0, element.DesiredSize().Height - VerticalThickness(element.Margin()));
}

void RestoreViewportProperty(wux::DependencyObject const& element,
                             wux::DependencyProperty const& property,
                             std::optional<wf::IInspectable>& saved) {
    if (!saved) return;
    if (*saved == wux::DependencyProperty::UnsetValue()) {
        element.ClearValue(property);
    } else {
        element.SetValue(property, *saved);
    }
    saved.reset();
}

double FlyoutViewportHeight(wux::XamlRoot const& root, HWND window) {
    const double height = root.Size().Height;
    const double scale = root.RasterizationScale();
    MONITORINFO monitor{sizeof(MONITORINFO)};
    if (window && scale > 0 &&
        GetMonitorInfoW(MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST), &monitor)) {
        return std::min(height, (monitor.rcWork.bottom - monitor.rcWork.top) / scale);
    }
    return height;
}

void FindFlyoutNotifications(FlyoutViewport& viewport) {
    if (!viewport.notifications) {
        for (auto const& child : viewport.content.Children()) {
            if (auto grid = child.try_as<wuxc::Grid>(); grid && grid.Name() == L"NotificationCenterGrid") {
                viewport.notifications = grid;
                break;
            }
        }
    }
    if (viewport.notifications && !viewport.banner) {
        for (auto const& child : viewport.notifications.Children()) {
            if (auto grid = child.try_as<wuxc::Grid>(); grid && grid.Name() == L"NotificationCenterTopBanner") {
                viewport.banner = grid;
                break;
            }
        }
    }
}

double NotificationBannerHeight(FlyoutViewport const& viewport, double scale) {
    if (!viewport.banner) return 0;
    const double height = std::max(viewport.banner.ActualHeight(), viewport.banner.MinHeight());
    if (height <= 0) return 0;
    const auto border = viewport.notifications.BorderThickness();
    const auto padding = viewport.notifications.Padding();
    const auto roundUp = [scale](double value) { return std::ceil(value * scale) / scale; };
    return roundUp(height + VerticalThickness(viewport.banner.Margin())) +
           roundUp(border.Top + padding.Top) + roundUp(border.Bottom + padding.Bottom) +
           VerticalThickness(viewport.notifications.Margin());
}

struct FlyoutHeightBudget {
    double notificationsSpace;
    double agendaMaxHeight;
    double calendarTopMargin;
    double calendarBottomMargin;
    bool hideNotifications;
};

FlyoutHeightBudget MeasureFlyoutBudget(double viewportHeight, double topInset, double bottomInset,
                                      double calendarTopMargin, double calendarBottomMargin,
                                      double calendarChrome, double agendaExtent, double agendaLimit,
                                      double notificationBannerHeight, bool notificationsPresent) {
    double calendarRoom = viewportHeight - topInset - bottomInset -
                          calendarTopMargin - calendarBottomMargin - calendarChrome;
    const double notificationsSpace = calendarRoom - std::min(agendaExtent, agendaLimit);
    const bool hideNotifications = notificationsPresent && notificationBannerHeight > 0 &&
                                   notificationsSpace < notificationBannerHeight;
    if (!notificationsPresent || hideNotifications) {
        // Replace the inter-panel gap with equal outer padding when only the calendar is visible.
        const double edge = std::max(topInset, bottomInset + calendarBottomMargin);
        calendarTopMargin = edge - topInset;
        calendarBottomMargin = edge - bottomInset;
        calendarRoom = viewportHeight - 2 * edge - calendarChrome;
    }
    return {notificationsSpace, std::clamp(calendarRoom, 0.0, agendaLimit),
            calendarTopMargin, calendarBottomMargin, hideNotifications};
}

void RestoreNotificationViewportMinimum() {
    if (g_flyoutViewport && g_flyoutViewport->notifications) {
        RestoreViewportProperty(g_flyoutViewport->notifications, wux::FrameworkElement::MinHeightProperty(),
                                g_flyoutViewport->savedNotificationMinimum);
    }
}

void RestoreFlyoutViewport() {
    if (g_flyoutViewportToken.value != 0 && m_rootGrid) {
        try { m_rootGrid.LayoutUpdated(g_flyoutViewportToken); } catch (...) {}
        g_flyoutViewportToken = {};
    }
    if (!g_flyoutViewport) return;
    auto& viewport = *g_flyoutViewport;
    try { RestoreNotificationViewportMinimum(); } catch (...) {}
    if (viewport.notifications) {
        try {
            RestoreViewportProperty(viewport.notifications, wux::UIElement::VisibilityProperty(),
                                    viewport.savedNotificationVisibility);
        } catch (...) {}
    }
    try {
        RestoreViewportProperty(viewport.calendar, wux::FrameworkElement::MarginProperty(), viewport.savedMargin);
    } catch (...) {}
    g_flyoutViewport.reset();
}

void UpdateFlyoutViewport(wf::IInspectable const&, wf::IInspectable const&) {
    if (!m_hostScrollViewer || !m_eventsScrollViewer ||
        g_ownerThreadId.load() != GetCurrentThreadId()) return;
    try {
        auto root = m_hostScrollViewer.XamlRoot();
        if (!root || !root.IsHostVisible()) return;

        if (!g_flyoutViewport) {
            for (auto node = wuxm::VisualTreeHelper::GetParent(m_hostScrollViewer); node;
                 node = wuxm::VisualTreeHelper::GetParent(node)) {
                auto calendar = node.try_as<wuxc::Grid>();
                if (!calendar || calendar.Name() != L"CalendarCenterGrid") continue;
                auto content = wuxm::VisualTreeHelper::GetParent(calendar).try_as<wuxc::Grid>();
                if (!content || content.Name() != L"RootContent") return;
                auto& viewport = g_flyoutViewport.emplace();
                viewport.calendar = calendar;
                viewport.calendarMargin = calendar.Margin();
                viewport.content = content;
                viewport.outer = wuxm::VisualTreeHelper::GetParent(content).try_as<wuxc::Grid>();
                for (HWND window : GetCoreWnds()) {
                    if (GetWindowThreadProcessId(window, nullptr) == GetCurrentThreadId()) {
                        viewport.window = window;
                        break;
                    }
                }
                break;
            }
        }
        if (!g_flyoutViewport) return;
        auto& viewport = *g_flyoutViewport;
        FindFlyoutNotifications(viewport);

        const bool expanded = m_calendarView && m_calendarView.Visibility() == wux::Visibility::Visible;
        const int configuredMax = expanded ? GetMaxHeightExpandedSetting() : GetMaxHeightCollapsedSetting();
        const double agendaLimit = configuredMax > 0 ? configuredMax : std::numeric_limits<double>::infinity();
        const auto marginProperty = wux::FrameworkElement::MarginProperty();
        const auto visibilityProperty = wux::UIElement::VisibilityProperty();
        if (m_hostScrollViewer.Visibility() != wux::Visibility::Visible ||
            viewport.calendar.ActualHeight() <= 0 || m_eventsScrollViewer.ExtentHeight() <= 0) {
            RestoreViewportProperty(viewport.calendar, marginProperty, viewport.savedMargin);
            RestoreNotificationViewportMinimum();
            if (viewport.notifications) {
                RestoreViewportProperty(viewport.notifications, visibilityProperty,
                                        viewport.savedNotificationVisibility);
            }
            if (m_eventsScrollViewer.MaxHeight() != agendaLimit) m_eventsScrollViewer.MaxHeight(agendaLimit);
            return;
        }

        const auto contentMargin = viewport.content.Margin();
        const auto contentPadding = viewport.content.Padding();
        double topInset = contentMargin.Top + contentPadding.Top;
        double bottomInset = contentMargin.Bottom + contentPadding.Bottom;
        if (viewport.outer) {
            const auto margin = viewport.outer.Margin();
            const auto padding = viewport.outer.Padding();
            topInset += margin.Top + padding.Top;
            bottomInset += margin.Bottom + padding.Bottom;
        }

        const double scale = root.RasterizationScale();
        const double height = FlyoutViewportHeight(root, viewport.window);
        if (scale <= 0 || height <= 0) return;
        // Use measured sizes so space left over from the hidden notification row
        // isn't counted against the banner when the agenda gets shorter.
        const double calendarChrome = std::max(0.0, DesiredHeightWithoutMargin(viewport.calendar) -
                                                    DesiredHeightWithoutMargin(m_eventsScrollViewer));
        const double agendaExtent = m_eventsScrollViewer.ExtentHeight() +
                                    VerticalThickness(m_eventsScrollViewer.Padding()) +
                                    VerticalThickness(m_eventsScrollViewer.BorderThickness());
        const bool notificationsPresent = viewport.notifications &&
            (viewport.savedNotificationVisibility || viewport.notifications.Visibility() == wux::Visibility::Visible);
        if (!viewport.savedNotificationVisibility) {
            const double bannerHeight = NotificationBannerHeight(viewport, scale);
            if (bannerHeight > 0) viewport.notificationBannerHeight = bannerHeight;
        }
        const auto& margin = viewport.calendarMargin;
        const auto budget = MeasureFlyoutBudget(height, topInset, bottomInset, margin.Top, margin.Bottom,
            calendarChrome, agendaExtent, agendaLimit, viewport.notificationBannerHeight, notificationsPresent);

        if (budget.calendarTopMargin != margin.Top || budget.calendarBottomMargin != margin.Bottom) {
            if (!viewport.savedMargin) viewport.savedMargin = viewport.calendar.ReadLocalValue(marginProperty);
            const auto current = viewport.calendar.Margin();
            if (current.Top != budget.calendarTopMargin || current.Bottom != budget.calendarBottomMargin) {
                viewport.calendar.Margin({current.Left, budget.calendarTopMargin, current.Right, budget.calendarBottomMargin});
            }
        } else {
            RestoreViewportProperty(viewport.calendar, marginProperty, viewport.savedMargin);
        }

        if (auto notifications = viewport.notifications) {
            if (budget.hideNotifications) {
                if (!viewport.savedNotificationVisibility) {
                    viewport.savedNotificationVisibility = notifications.ReadLocalValue(visibilityProperty);
                }
                if (notifications.Visibility() != wux::Visibility::Collapsed) {
                    notifications.Visibility(wux::Visibility::Collapsed);
                }
            } else {
                RestoreViewportProperty(notifications, visibilityProperty, viewport.savedNotificationVisibility);
            }

            const double space = budget.notificationsSpace - VerticalThickness(notifications.Margin());
            const double nativeMinimum = viewport.savedNotificationMinimum
                ? viewport.notificationMinimumBeforeLimit : notifications.MinHeight();
            if (notificationsPresent && !budget.hideNotifications && space > 0 && nativeMinimum > space) {
                if (!viewport.savedNotificationMinimum) {
                    viewport.savedNotificationMinimum = notifications.ReadLocalValue(wux::FrameworkElement::MinHeightProperty());
                    viewport.notificationMinimumBeforeLimit = nativeMinimum;
                }
                if (notifications.MinHeight() != 0) notifications.MinHeight(0);
            } else {
                RestoreNotificationViewportMinimum();
            }
        }

        // Fit on a physical pixel boundary to avoid clipping the final row at fractional DPI.
        const double maxHeight = std::floor(budget.agendaMaxHeight * scale + 1e-6) / scale;
        if (m_eventsScrollViewer.MaxHeight() != maxHeight) m_eventsScrollViewer.MaxHeight(maxHeight);
    } catch (...) {}
}

bool ShouldHandleAgendaArrowShortcut() {
    if (!GetKeyboardShortcutsSetting() || (m_datePicker && m_datePicker.IsCalendarOpen())) return false;
    if (!m_calendarView || m_calendarView.Visibility() != wux::Visibility::Visible) return true;

    // Leave arrow navigation to CalendarView when it contains the focused control.
    auto root = m_calendarView.XamlRoot();
    if (!root) return true;
    for (auto node = wuxi::FocusManager::GetFocusedElement(root).try_as<wux::DependencyObject>();
         node; node = wuxm::VisualTreeHelper::GetParent(node)) {
        if (node == m_calendarView) return false;
    }
    return true;
}

wuxc::CalendarViewDayItem FindCalendarDayItem(wux::DependencyObject const& root,
                                             SYSTEMTIME const& date) {
    if (auto item = root.try_as<wuxc::CalendarViewDayItem>()) {
        if (CompareDateOnly(WinRtDateTimeToLocalSystemTime(item.Date()), date) == 0) return item;
        return nullptr;
    }

    const int count = wuxm::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; ++i) {
        if (auto item = FindCalendarDayItem(wuxm::VisualTreeHelper::GetChild(root, i), date)) {
            return item;
        }
    }
    return nullptr;
}

void ChangeSelectedDayFromShortcut(int deltaDays) {
    ChangeSelectedDay(deltaDays);

    try {
        if (m_calendarView && m_calendarView.Visibility() == wux::Visibility::Visible &&
            m_calendarView.DisplayMode() == wuxc::CalendarViewDisplayMode::Month) {
            auto day = FindCalendarDayItem(m_calendarView, m_currentFilterDate);
            if (!day) {
                // A date outside the realized range may need a layout pass after SetDisplayDate.
                m_calendarView.UpdateLayout();
                day = FindCalendarDayItem(m_calendarView, m_currentFilterDate);
            }
            if (day && day.Focus(wux::FocusState::Keyboard)) return;
        }

        if (m_dateButton) {
            m_dateButton.Focus(wux::FocusState::Keyboard);
        } else if (m_datePicker) {
            m_datePicker.Focus(wux::FocusState::Keyboard);
        }
    } catch (...) {}
}

void OnCalendarPreviewKeyDown(wf::IInspectable const&, wuxi::KeyRoutedEventArgs const& args) {
    const auto key = args.Key();
    if (key != ws::VirtualKey::Left && key != ws::VirtualKey::Right) return;
    if (GetKeyState(VK_SHIFT) < 0 || GetKeyState(VK_CONTROL) < 0 || GetKeyState(VK_MENU) < 0) return;

    // Keep the agenda and keyboard focus in sync once the shortcut has focused the selected day.
    auto day = args.OriginalSource().try_as<wuxc::CalendarViewDayItem>();
    if (!day || CompareDateOnly(WinRtDateTimeToLocalSystemTime(day.Date()), m_currentFilterDate) != 0) return;
    args.Handled(true);
    ChangeSelectedDayFromShortcut(key == ws::VirtualKey::Left ? -1 : 1);
}

}  // namespace

constexpr wchar_t kInlineCalendarExpandedValue[] = L"inlineCalendarExpanded";

void UpdateInlineCalendarLayout() {
    const bool expanded = m_calendarView.Visibility() == wux::Visibility::Visible;
    wuxc::ToolTipService::SetToolTip(
        m_dateButton, winrt::box_value(expanded ? L"Hide calendar" : L"Show calendar"));
    if (m_headerGrid && IsCalendarAboveAgenda() && IsButtonsAboveAgenda()) {
        m_headerGrid.Margin(wux::Thickness{12, expanded ? 2.0 : 10.0, 12, 0});
    }
    UpdateMaxHeight(expanded ? GetMaxHeightExpandedSetting() : GetMaxHeightCollapsedSetting());
}

void ReplaceCalendarContent(wuxc::ScrollViewer const& host) {
    if (!host) return;
    DWORD currentThread = GetCurrentThreadId();
    DWORD expected = 0;
    if (!g_ownerThreadId.compare_exchange_strong(expected, currentThread) && expected != currentThread) {
        return;
    }
    RegisterCoreWindowEvents();

    if (m_currentFilterDate.wYear == 0) {
        GetLocalTime(&m_currentFilterDate);
    }

    try {
        if (m_hostScrollViewer && m_hostScrollViewer != host) {
            RestoreFlyoutViewport();
            try {
                if (m_originalCalendarContent) m_hostScrollViewer.Content(m_originalCalendarContent);
                m_hostScrollViewer.VerticalScrollBarVisibility(m_originalVerticalScrollBarVisibility);
                m_hostScrollViewer.HorizontalScrollBarVisibility(m_originalHorizontalScrollBarVisibility);
            } catch (...) {}
            m_originalCalendarContent = nullptr;
            m_hostScrollViewer = nullptr;
        }

        {
            std::lock_guard<std::mutex> lock(g_watcherMutex);
            if (!m_itemsControl) m_itemsControl = wuxc::ItemsControl();
        }

        bool isInline = IsInlineCalendarMode();

        if (!m_eventsScrollViewer) {
            m_eventsScrollViewer = wuxc::ScrollViewer();
            m_eventsScrollViewer.Name(L"CustomCalendarScrollViewer");
            if (isInline) {
                m_eventsScrollViewer.Margin(wux::Thickness{12, 0, 12, 0});
            }
            m_eventsScrollViewer.VerticalScrollBarVisibility(wuxc::ScrollBarVisibility::Auto);
            m_eventsScrollViewer.HorizontalScrollBarVisibility(wuxc::ScrollBarVisibility::Disabled);
            m_eventsScrollViewer.Content(m_itemsControl);
        }

        auto onCalendarDayItemChanging = [](auto const&, wuxc::CalendarViewDayItemChangingEventArgs const& args) {
            if (args.InRecycleQueue())
                return;

            auto item = args.Item();
            if (!item)
                return;

            if (args.Phase() == 0) {
                // Let CalendarView finish its initial rendering,
                // then run our customization in the next phase.
                args.RegisterUpdateCallback(
                    [](auto const&, wuxc::CalendarViewDayItemChangingEventArgs const& args) {
                        if (args.InRecycleQueue())
                            return;

                        auto item = args.Item();
                        if (!item)
                            return;

                        try {
                            item.ApplyTemplate();
                        } catch (...) {}

                        ApplyCalendarDayItemCornerRadius(item, 20.0);
                        bool dark = IsDarkTheme(item);
                        item.SetDensityColors(
                            ComputeDensityColorsForDate(item.Date(), dark, item));
                    });
            }
        };

        if (isInline) {
            if (!m_dateButton) {
                m_dateButton = wuxc::Button();
                m_dateButton.Name(L"CustomCalendarDateButton");
                m_dateButton.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
                m_dateButton.HorizontalContentAlignment(wux::HorizontalAlignment::Stretch);
                m_dateButton.VerticalAlignment(wux::VerticalAlignment::Center);
                m_dateButton.Margin(wux::Thickness{0, 0, 0, 6});
                m_dateButtonText = wuxc::TextBlock();
                m_dateButtonText.Text(FormatFilterDate(m_currentFilterDate));
                m_dateButtonText.VerticalAlignment(wux::VerticalAlignment::Center);
                m_dateButtonText.HorizontalTextAlignment(wux::TextAlignment::Left);
                m_dateButton.Content(m_dateButtonText);

                m_dateBtnClickToken = m_dateButton.Click([](wf::IInspectable const&, wux::RoutedEventArgs const&) {
                    if (!m_calendarView) return;
                    const bool expanded = m_calendarView.Visibility() != wux::Visibility::Visible;
                    m_calendarView.Visibility(expanded ? wux::Visibility::Visible : wux::Visibility::Collapsed);
                    if (!Wh_SetIntValue(kInlineCalendarExpandedValue, expanded ? 1 : 0)) {
                        Wh_Log(L"Could not save inline calendar state");
                    }
                    UpdateInlineCalendarLayout();
                    if (expanded) {
                        RefreshCalendarView();
                    }
                });
            }

            if (!m_calendarView) {
                m_calendarView = wuxc::CalendarView();
                m_calendarView.Name(L"CustomCalendarView");
                m_calendarView.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
                m_calendarView.Margin(wux::Thickness{0, 0, 0, 4});
                m_calendarView.BorderThickness(wux::Thickness{0, 0, 0, 0});
                m_calendarView.Background(wuxm::SolidColorBrush(winrt::Windows::UI::Colors::Transparent()));
                m_calendarView.IsTodayHighlighted(true);
                m_calendarView.FirstDayOfWeek(GetSystemFirstDayOfWeek());
                try {
                    m_calendarView.NumberOfWeeksInView(GetNumberOfWeeksInViewSetting());
                } catch (...) {}
                m_calendarView.SelectionMode(wuxc::CalendarViewSelectionMode::Single);
                const bool expanded = Wh_GetIntValue(kInlineCalendarExpandedValue, 0) != 0;
                m_calendarView.Visibility(expanded ? wux::Visibility::Visible : wux::Visibility::Collapsed);
                m_calendarViewSelectionChangedToken = m_calendarView.SelectedDatesChanged([](wuxc::CalendarView const& cv, wuxc::CalendarViewSelectedDatesChangedEventArgs const& args) {
                    if (args.AddedDates().Size() > 0) {
                        OnCalendarViewSelectedDatesChanged(args.AddedDates().GetAt(0));
                    }
                });
            } else {
                try {
                    m_calendarView.NumberOfWeeksInView(GetNumberOfWeeksInViewSetting());
                } catch (...) {}
            }
            if (m_calendarView && m_calendarViewDayItemChangingToken.value == 0) {
                m_calendarViewDayItemChangingToken = m_calendarView.CalendarViewDayItemChanging(onCalendarDayItemChanging);
            }
            if (GetKeyboardShortcutsSetting() && m_calendarViewPreviewKeyDownToken.value == 0) {
                m_calendarViewPreviewKeyDownToken = m_calendarView.PreviewKeyDown(OnCalendarPreviewKeyDown);
            }
        } else {
            if (!m_datePicker) {
                m_datePicker = wuxc::CalendarDatePicker();
                m_datePicker.Name(L"CustomCalendarDatePicker");
                m_datePicker.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
                m_datePicker.VerticalAlignment(wux::VerticalAlignment::Center);
                m_datePicker.Margin(wux::Thickness{0, 0, 0, 6});
                m_datePicker.IsTodayHighlighted(true);
                m_datePicker.FirstDayOfWeek(GetSystemFirstDayOfWeek());
                m_datePicker.DateFormat(GetCalendarDatePickerFormat());
                m_datePicker.Date(winrt::clock::now());
                m_datePickerOpenedToken = m_datePicker.Opened([](auto const&, auto const&) {
                    RefreshCalendarView();
                });
                m_dateChangedToken = m_datePicker.DateChanged([](wuxc::CalendarDatePicker const&, wuxc::CalendarDatePickerDateChangedEventArgs const& args) {
                    OnDatePickerDateChanged(args.NewDate());
                });
                m_datePickerLoadedToken = m_datePicker.Loaded([](wf::IInspectable const& sender, wux::RoutedEventArgs const&) {
                    try {
                        if (auto cdp = sender.try_as<wux::FrameworkElement>()) {
                            std::vector<wux::DependencyObject> queue;
                            queue.push_back(cdp);
                            while (!queue.empty()) {
                                auto current = queue.back();
                                queue.pop_back();

                                if (auto grid = current.try_as<wuxc::Grid>()) {
                                    if (grid.ColumnDefinitions().Size() >= 3) {
                                        grid.ColumnDefinitions().GetAt(2).Width(
                                            wux::GridLength{0.0, wux::GridUnitType::Pixel}
                                        );
                                    }
                                }

                                int count = wuxm::VisualTreeHelper::GetChildrenCount(current);
                                for (int i = 0; i < count; ++i) {
                                    auto child = wuxm::VisualTreeHelper::GetChild(current, i);
                                    if (auto fe = child.try_as<wux::FrameworkElement>()) {
                                        if (fe.Name() == L"CalendarGlyph") {
                                            fe.Visibility(wux::Visibility::Collapsed);
                                        } else if (fe.Name() == L"DateText") {
                                            m_datePickerText = fe.try_as<wuxc::TextBlock>();
                                            wuxc::Grid::SetColumnSpan(fe, 2);
                                            if (m_datePickerText) {
                                                try {
                                                    m_datePickerText.Text(FormatFilterDate(m_currentFilterDate));
                                                } catch (...) {}
                                            }
                                        }
                                    }
                                    queue.push_back(child);
                                }
                            }
                        }
                    } catch (...) {}
                });
            }
            if (m_datePicker && m_datePickerDayItemChangingToken.value == 0) {
                m_datePickerDayItemChangingToken = m_datePicker.CalendarViewDayItemChanging(onCalendarDayItemChanging);
            }
        }

        if (!m_prevDayButton) {
            m_prevDayButton = wuxc::Button();
            m_prevDayButton.Name(L"CustomCalendarPrevDayButton");
            m_prevDayButton.Width(32);
            m_prevDayButton.Height(32);
            m_prevDayButton.Padding(wux::Thickness{0, 0, 0, 0});
            m_prevDayButton.Margin(wux::Thickness{0, 0, 6, 6});
            m_prevDayButton.VerticalAlignment(wux::VerticalAlignment::Center);
            auto prevIcon = wuxc::FontIcon(); prevIcon.Glyph(L"\uE76B"); prevIcon.FontSize(12);
            m_prevDayButton.Content(prevIcon);
            m_prevBtnToken = m_prevDayButton.Click([](wf::IInspectable const&, wux::RoutedEventArgs const&) { ChangeSelectedDay(-1); });
            m_prevDayAccel = wuxi::KeyboardAccelerator();
            m_prevDayAccel.Key(ws::VirtualKey::Left);
            wuxc::ToolTipService::SetToolTip(
                m_prevDayButton,
                winrt::box_value(L"Previous day")
            );
            m_prevDayAccel.IsEnabled(GetKeyboardShortcutsSetting());
            m_prevDayAccel.Invoked([](wuxi::KeyboardAccelerator const&, wuxi::KeyboardAcceleratorInvokedEventArgs const& args) {
                if (!ShouldHandleAgendaArrowShortcut()) return;
                args.Handled(true);
                ChangeSelectedDayFromShortcut(-1);
            });
            m_prevDayButton.KeyboardAccelerators().Append(m_prevDayAccel);
        }

        if (!m_nextDayButton) {
            m_nextDayButton = wuxc::Button();
            m_nextDayButton.Name(L"CustomCalendarNextDayButton");
            m_nextDayButton.Width(32);
            m_nextDayButton.Height(32);
            m_nextDayButton.Padding(wux::Thickness{0, 0, 0, 0});
            m_nextDayButton.Margin(wux::Thickness{6, 0, 6, 6});
            m_nextDayButton.VerticalAlignment(wux::VerticalAlignment::Center);
            auto nextIcon = wuxc::FontIcon(); nextIcon.Glyph(L"\uE76C"); nextIcon.FontSize(12);
            m_nextDayButton.Content(nextIcon);
            m_nextBtnToken = m_nextDayButton.Click([](wf::IInspectable const&, wux::RoutedEventArgs const&) { ChangeSelectedDay(1); });
            m_nextDayAccel = wuxi::KeyboardAccelerator();
            m_nextDayAccel.Key(ws::VirtualKey::Right);
            wuxc::ToolTipService::SetToolTip(
                m_nextDayButton,
                winrt::box_value(L"Next day")
            );
            m_nextDayAccel.IsEnabled(GetKeyboardShortcutsSetting());
            m_nextDayAccel.Invoked([](wuxi::KeyboardAccelerator const&, wuxi::KeyboardAcceleratorInvokedEventArgs const& args) {
                if (!ShouldHandleAgendaArrowShortcut()) return;
                args.Handled(true);
                ChangeSelectedDayFromShortcut(1);
            });
            m_nextDayButton.KeyboardAccelerators().Append(m_nextDayAccel);
        }

        if (!m_refreshButton) {
            m_refreshButton = wuxc::Button();
            m_refreshButton.Name(L"CustomCalendarRefreshButton");
            m_refreshButton.Width(32);
            m_refreshButton.Height(32);
            m_refreshButton.Padding(wux::Thickness{0, 0, 0, 0});
            m_refreshButton.Margin(wux::Thickness{0, 0, 0, 6});
            m_refreshButton.VerticalAlignment(wux::VerticalAlignment::Center);
            auto refreshIcon = wuxc::FontIcon(); refreshIcon.Glyph(L"\uE72C"); refreshIcon.FontSize(12);
            m_refreshButton.Content(refreshIcon);
            wuxc::ToolTipService::SetToolTip(m_refreshButton, winrt::box_value(L"Refresh events"));
            m_refreshBtnToken = m_refreshButton.Click([](wf::IInspectable const&, wux::RoutedEventArgs const&) {
                TriggerBackgroundFetch(true);
                RefreshCalendarView();
            });
        }

        if (!m_headerGrid) {
            m_headerGrid = wuxc::Grid();
            m_headerGrid.Name(L"CustomCalendarHeaderGrid");
            if (isInline) {
                bool calAbove = IsCalendarAboveAgenda();
                bool btnAbove = IsButtonsAboveAgenda();
                // When buttons are directly below calendar (both above agenda), start with top breathing room.
                // Toggle collapse will tighten/restore this margin dynamically.
                if (calAbove && btnAbove) {
                    m_headerGrid.Margin(wux::Thickness{12, 10, 12, 0});
                } else {
                    m_headerGrid.Margin(wux::Thickness{12, 6, 12, 0});
                }
            } else {
                m_headerGrid.Margin(wux::Thickness{0, 6, 0, 0});
            }
            wuxc::ColumnDefinition col0{}; col0.Width(wux::GridLength{0, wux::GridUnitType::Auto}); m_headerGrid.ColumnDefinitions().Append(col0);
            wuxc::ColumnDefinition col1{}; col1.Width(wux::GridLength{1, wux::GridUnitType::Star}); m_headerGrid.ColumnDefinitions().Append(col1);
            wuxc::ColumnDefinition col2{}; col2.Width(wux::GridLength{0, wux::GridUnitType::Auto}); m_headerGrid.ColumnDefinitions().Append(col2);
            wuxc::ColumnDefinition col3{}; col3.Width(wux::GridLength{0, wux::GridUnitType::Auto}); m_headerGrid.ColumnDefinitions().Append(col3);
            wuxc::Grid::SetColumn(m_prevDayButton, 0); m_headerGrid.Children().Append(m_prevDayButton);
            if (isInline) {
                wuxc::Grid::SetColumn(m_dateButton, 1); m_headerGrid.Children().Append(m_dateButton);
            } else {
                wuxc::Grid::SetColumn(m_datePicker, 1); m_headerGrid.Children().Append(m_datePicker);
            }
            wuxc::Grid::SetColumn(m_nextDayButton, 2); m_headerGrid.Children().Append(m_nextDayButton);
            wuxc::Grid::SetColumn(m_refreshButton, 3); m_headerGrid.Children().Append(m_refreshButton);
        }

        if (!m_rootGrid) {
            m_rootGrid = wuxc::Grid();
            m_rootGrid.Name(L"CustomCalendarRootGrid");
            bool calAbove = IsCalendarAboveAgenda();
            bool btnAbove = IsButtonsAboveAgenda();
            if (isInline) {
                m_rootGrid.Margin(wux::Thickness{0, 0, 0, 4});
                wuxc::RowDefinition row0{}; row0.Height(wux::GridLength{0, wux::GridUnitType::Auto}); m_rootGrid.RowDefinitions().Append(row0);
                wuxc::RowDefinition row1{}; row1.Height(wux::GridLength{0, wux::GridUnitType::Auto}); m_rootGrid.RowDefinitions().Append(row1);
                wuxc::RowDefinition row2{}; row2.Height(wux::GridLength{0, wux::GridUnitType::Auto}); m_rootGrid.RowDefinitions().Append(row2);

                if (calAbove && btnAbove) {
                    // Row order: [calendar] [buttons] [agenda]
                    wuxc::Grid::SetRow(m_calendarView, 0);      m_rootGrid.Children().Append(m_calendarView);
                    wuxc::Grid::SetRow(m_headerGrid, 1);        m_rootGrid.Children().Append(m_headerGrid);
                    wuxc::Grid::SetRow(m_eventsScrollViewer, 2); m_rootGrid.Children().Append(m_eventsScrollViewer);
                    m_calendarView.Margin(wux::Thickness{0, 0, 0, 0});
                    // headerGrid margin set at creation; updated dynamically on toggle
                    m_eventsScrollViewer.Margin(wux::Thickness{12, 0, 12, 0});
                } else if (calAbove && !btnAbove) {
                    // Row order: [calendar] [agenda] [buttons]
                    wuxc::Grid::SetRow(m_calendarView, 0);      m_rootGrid.Children().Append(m_calendarView);
                    wuxc::Grid::SetRow(m_eventsScrollViewer, 1); m_rootGrid.Children().Append(m_eventsScrollViewer);
                    wuxc::Grid::SetRow(m_headerGrid, 2);        m_rootGrid.Children().Append(m_headerGrid);
                    m_calendarView.Margin(wux::Thickness{0, 0, 0, 0});
                    m_eventsScrollViewer.Margin(wux::Thickness{12, 8, 12, 0});
                    m_headerGrid.Margin(wux::Thickness{12, 6, 12, 0});
                } else if (!calAbove && btnAbove) {
                    // Row order: [buttons] [agenda] [calendar]
                    wuxc::Grid::SetRow(m_headerGrid, 0);        m_rootGrid.Children().Append(m_headerGrid);
                    wuxc::Grid::SetRow(m_eventsScrollViewer, 1); m_rootGrid.Children().Append(m_eventsScrollViewer);
                    wuxc::Grid::SetRow(m_calendarView, 2);      m_rootGrid.Children().Append(m_calendarView);
                    m_headerGrid.Margin(wux::Thickness{12, 10, 12, 0});
                    m_eventsScrollViewer.Margin(wux::Thickness{12, 0, 12, 0});
                    m_calendarView.Margin(wux::Thickness{0, 0, 0, 4});
                } else {
                    // Row order: [agenda] [buttons] [calendar]
                    wuxc::Grid::SetRow(m_eventsScrollViewer, 0); m_rootGrid.Children().Append(m_eventsScrollViewer);
                    wuxc::Grid::SetRow(m_headerGrid, 1);        m_rootGrid.Children().Append(m_headerGrid);
                    wuxc::Grid::SetRow(m_calendarView, 2);      m_rootGrid.Children().Append(m_calendarView);
                    m_eventsScrollViewer.Margin(wux::Thickness{12, 8, 12, 0});
                    m_headerGrid.Margin(wux::Thickness{12, 6, 12, 0});
                    m_calendarView.Margin(wux::Thickness{0, 0, 0, 0});
                }
            } else {
                // Popup mode: no calendar row — only buttons and agenda
                m_rootGrid.Margin(wux::Thickness{12, 4, 12, 4});
                wuxc::RowDefinition row0{}; row0.Height(wux::GridLength{0, wux::GridUnitType::Auto}); m_rootGrid.RowDefinitions().Append(row0);
                wuxc::RowDefinition row1{}; row1.Height(wux::GridLength{0, wux::GridUnitType::Auto}); m_rootGrid.RowDefinitions().Append(row1);
                if (btnAbove) {
                    wuxc::Grid::SetRow(m_headerGrid, 0);        m_rootGrid.Children().Append(m_headerGrid);
                    wuxc::Grid::SetRow(m_eventsScrollViewer, 1); m_rootGrid.Children().Append(m_eventsScrollViewer);
                    m_headerGrid.Margin(wux::Thickness{0, 6, 0, 0});
                    m_eventsScrollViewer.Margin(wux::Thickness{0, 0, 0, 0});
                } else {
                    wuxc::Grid::SetRow(m_eventsScrollViewer, 0); m_rootGrid.Children().Append(m_eventsScrollViewer);
                    wuxc::Grid::SetRow(m_headerGrid, 1);        m_rootGrid.Children().Append(m_headerGrid);
                    m_eventsScrollViewer.Margin(wux::Thickness{0, 6, 0, 0});
                    m_headerGrid.Margin(wux::Thickness{0, 6, 0, 0});
                }
            }
            m_rootGridThemeChangedToken = m_rootGrid.ActualThemeChanged([](auto const&, auto const&) {
                std::vector<CalendarEvent> currentEvents;
                {
                    std::lock_guard<std::mutex> lock(g_eventsMutex);
                    currentEvents = FilterEventsForDate(g_allParsedEvents, m_currentFilterDate);
                }
                try { PopulateItemsControl(currentEvents); } catch (...) {}
                RefreshCalendarView();
            });
        }

        if (isInline) {
            UpdateInlineCalendarLayout();
        } else {
            UpdateMaxHeight(GetMaxHeightCollapsedSetting());
        }

        SYSTEMTIME today; GetLocalTime(&today); m_currentFilterDate = today;
        std::vector<CalendarEvent> currentEvents;
        { std::lock_guard<std::mutex> lock(g_eventsMutex); currentEvents = FilterEventsForDate(g_allParsedEvents, today); }
        PopulateItemsControl(currentEvents);
        UpdateDateDisplayAndCalendar(m_currentFilterDate);

        if (m_rootGrid) {
            if (auto parent = m_rootGrid.Parent()) {
                if (auto parentContentControl = parent.try_as<wuxc::ContentControl>()) {
                    if (parentContentControl.Content() == m_rootGrid) parentContentControl.Content(nullptr);
                } else if (auto parentPanel = parent.try_as<wuxc::Panel>()) {
                    uint32_t index = 0;
                    if (parentPanel.Children().IndexOf(m_rootGrid, index)) parentPanel.Children().RemoveAt(index);
                }
            }
        }

        if (!m_originalCalendarContent && host.Content() != m_rootGrid) {
            m_originalCalendarContent = host.Content();
            m_originalVerticalScrollBarVisibility = host.VerticalScrollBarVisibility();
            m_originalHorizontalScrollBarVisibility = host.HorizontalScrollBarVisibility();
        }
        m_hostScrollViewer = host;

        host.VerticalScrollBarVisibility(wuxc::ScrollBarVisibility::Disabled);
        host.HorizontalScrollBarVisibility(wuxc::ScrollBarVisibility::Disabled);
        host.Content(m_rootGrid);
        if (g_flyoutViewportToken.value == 0) {
            g_flyoutViewportToken = m_rootGrid.LayoutUpdated(UpdateFlyoutViewport);
        }
        RevokeLayoutUpdated();
        OnCalendarOpened();
    } catch (...) {}
}

void HandleFocusSessionControl(wux::FrameworkElement const& element) {
    if (!element || m_focusSessionControl == element) return;
    DWORD currentThread = GetCurrentThreadId();
    DWORD expected = 0;
    if (!g_ownerThreadId.compare_exchange_strong(expected, currentThread) && expected != currentThread) {
        return;
    }

    UnregisterFocusSessionControl();
    m_focusSessionControl = element;
    m_originalFocusSessionVisibility = element.Visibility();

    try {
        bool hide = ShouldHideFocusSession();
        if (hide) element.Visibility(wux::Visibility::Collapsed);

        if (m_focusSessionVisibilityToken == 0) {
            m_focusSessionVisibilityToken = element.RegisterPropertyChangedCallback(
                wux::UIElement::VisibilityProperty(),
                [](wux::DependencyObject const& sender, wux::DependencyProperty const&) {
                    if (auto fe = sender.try_as<wux::FrameworkElement>()) {
                        if (ShouldHideFocusSession() && fe.Visibility() != wux::Visibility::Collapsed) {
                            fe.Visibility(wux::Visibility::Collapsed);
                        }
                    }
                });
        }
    } catch (...) {}
}

void WalkVisualTree(winrt::Windows::UI::Xaml::DependencyObject const& root) {
    if (!root) return;
    DWORD owner = g_ownerThreadId.load();
    if (owner != 0 && owner != GetCurrentThreadId()) return;

    try {
        if (auto fe = root.try_as<wux::FrameworkElement>()) {
            auto name = fe.Name();
            if (name == L"CalendarControlScrollViewer") {
                if (auto scrollViewer = fe.try_as<wuxc::ScrollViewer>()) {
                    if (scrollViewer != m_hostScrollViewer) ReplaceCalendarContent(scrollViewer);
                }
            } else if (name == L"FocusSessionControl" || (!m_focusSessionControl && winrt::get_class_name(fe) == L"ActionCenter.FocusSessionControl")) {
                HandleFocusSessionControl(fe);
            } else if (g_settings.collapsibleNotificationCenter && name == L"ExpandCollapseButton") {
                if (auto btn = fe.try_as<wuxc::Button>()) {
                    m_calendarExpandCollapseButton = btn;
                    if (m_notificationCollapseButton) {
                        try {
                            if (auto s = btn.Style()) {
                                m_notificationCollapseButton.Style(s);
                            }
                        } catch (...) {}
                    }
                }
            } else if (g_settings.collapsibleNotificationCenter && name == L"NotificationCenterGrid") {
                m_notificationCenterGrid = fe.try_as<wuxc::Grid>();
                SetupNotificationCenterCollapseButton();
            } else if (g_settings.collapsibleNotificationCenter && name == L"NotificationCenterTopBanner") {
                m_notificationCenterTopBanner = fe.try_as<wuxc::Grid>();
                SetupNotificationCenterCollapseButton();
            } else if (g_settings.collapsibleNotificationCenter && name == L"DoNotDisturbSubtext") {
                m_dndSubtext = fe;
            } else if (g_settings.collapsibleNotificationCenter && name == L"DoNotDisturbSubtextHighContrastBorder") {
                m_dndSubtextBorder = fe;
            } else if (g_settings.collapsibleNotificationCenter && (name == L"NotificationCenterView" || (!m_notificationCenterView && winrt::get_class_name(fe) == L"ActionCenter.NotificationCenterView"))) {
                m_notificationCenterView = fe;
                SetupNotificationCenterCollapseButton();
            } else if (g_settings.collapsibleNotificationCenter && name == L"DoNotDisturbButton") {
                m_dndButton = fe;
                SetupNotificationCenterCollapseButton();
            } else if (g_settings.collapsibleNotificationCenter && name == L"NotificationsTextBlock") {
                if (m_notificationsTextBlock != fe) {
                    if (m_notificationsTextBlock && m_notificationsTextTappedToken.value != 0) {
                        try { m_notificationsTextBlock.Tapped(m_notificationsTextTappedToken); } catch (...) {}
                        m_notificationsTextTappedToken = {};
                    }
                    m_notificationsTextBlock = fe.try_as<wuxc::TextBlock>();
                }
                SetupNotificationCenterCollapseButton();
            }
        }
        int count = wuxm::VisualTreeHelper::GetChildrenCount(root);
        for (int i = 0; i < count; i++) WalkVisualTree(wuxm::VisualTreeHelper::GetChild(root, i));
    } catch (...) {}
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    while (true) {
        HANDLE stopEvent = g_hStopEvent.load();
        HANDLE workEvent = g_hWorkEvent.load();
        if (!stopEvent || !workEvent) {
            break;
        }

        HANDLE events[2] = {stopEvent, workEvent};
        DWORD waitRes = WaitForMultipleObjects(2, events, FALSE, INFINITE);
        if (waitRes == WAIT_OBJECT_0) {
            // Stop event signaled - exit worker thread immediately
            break;
        }
        if (waitRes != WAIT_OBJECT_0 + 1) {
            // Error or unexpected
            break;
        }

        bool forceFetch = g_workerForceFetch.exchange(false);
        auto icsPaths = GetIcsPathsSetting();
        if (icsPaths.empty()) {
            Wh_Log(L"No ICS path configured in settings");
            {
                std::lock_guard<std::mutex> lock(g_eventsMutex);
                g_allParsedEvents.clear();
            }
            DispatchUpdateEvents();
            continue;
        }

        std::vector<CalendarEvent> allEvents;
        std::unordered_set<std::wstring> seenKeys;

        for (const auto& icsPath : icsPaths) {
            if (HANDLE s = g_hStopEvent.load(); s && WaitForSingleObject(s, 0) == WAIT_OBJECT_0) {
                break;
            }

            Wh_Log(L"Processing calendar from: %s (force=%d)", icsPath.c_str(),
                   forceFetch ? 1 : 0);

            bool fromCache = false;
            std::wstring content = FetchIcsContent(icsPath, forceFetch, fromCache);

            if (content.empty()) {
                Wh_Log(
                    L"No content retrieved for %s, skipping", icsPath.c_str());
                continue;
            }

            std::vector<CalendarEvent> calendarEvents;
            {
                std::lock_guard<std::mutex> lock(g_cacheMutex);
                auto& entry = g_calendarCaches[icsPath];
                if (fromCache && !entry.cachedEvents.empty()) {
                    calendarEvents = entry.cachedEvents;
                } else {
                    calendarEvents = ParseIcs(content);
                    entry.cachedEvents = calendarEvents;
                    Wh_Log(L"Parsed %zu events from %s", calendarEvents.size(), icsPath.c_str());
                }
            }

            for (auto& ev : calendarEvents) {
                ev.source = icsPath;
                if (!ev.uid.empty()) {
                    std::wstring key = ev.uid + L"#" + ev.recurrenceId;
                    if (!seenKeys.insert(key).second) {
                        continue;
                    }
                }
                allEvents.push_back(std::move(ev));
            }
        }

        if (HANDLE s = g_hStopEvent.load(); s && WaitForSingleObject(s, 0) == WAIT_OBJECT_0) {
            break;
        }

        {
            std::lock_guard<std::mutex> lock(g_eventsMutex);
            g_allParsedEvents = std::move(allEvents);
        }

        DispatchUpdateEvents();
    }
    return 0;
}

void StartWorkerThread() {
    if (g_hWorkerThread.load()) {
        return;
    }
    g_hWorkEvent.store(CreateEventW(nullptr, FALSE, FALSE, nullptr));
    g_hStopEvent.store(CreateEventW(nullptr, TRUE, FALSE, nullptr));
    g_hWorkerThread.store(CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr));
}

void StopWorkerThread() {
    HANDLE workerThread = g_hWorkerThread.exchange(nullptr);
    if (HANDLE stopEvent = g_hStopEvent.load()) {
        SetEvent(stopEvent);
    }
    if (workerThread) {
        WaitForSingleObject(workerThread, INFINITE);
        CloseHandle(workerThread);
    }
    if (HANDLE workEvent = g_hWorkEvent.exchange(nullptr)) {
        CloseHandle(workEvent);
    }
    if (HANDLE stopEvent = g_hStopEvent.exchange(nullptr)) {
        CloseHandle(stopEvent);
    }
}

void TriggerBackgroundFetch(bool force) {
    if (force) {
        g_workerForceFetch = true;
    }
    if (HANDLE workEvent = g_hWorkEvent.load()) {
        SetEvent(workEvent);
    }
}

void OnCalendarOpened() {
    DWORD owner = g_ownerThreadId.load();
    if (owner != 0 && owner != GetCurrentThreadId()) {
        return;
    }

    ULONGLONG currentTick = GetTickCount64();
    if (m_rootGrid && currentTick - g_lastOpenTick < 500) {
        return;
    }
    g_lastOpenTick = currentTick;

    Wh_Log(
        L"Calendar opened, resetting date picker to today and triggering "
        L"background fetch");

    ResetDatePickerToToday();

    bool force = (GetMinFetchIntervalSetting() <= 0);
    TriggerBackgroundFetch(force);

    try {
        auto window = winrt::Windows::UI::Xaml::Window::Current();
        if (window && window.Content()) {
            if (auto fe = window.Content().try_as<winrt::Windows::UI::Xaml::FrameworkElement>()) {
                if (!m_rootGrid && t_coreWindowData.layoutUpdatedToken.value == 0) {
                    t_coreWindowData.layoutUpdatedFe = fe;
                    t_coreWindowData.layoutUpdatedToken = fe.LayoutUpdated([](winrt::Windows::Foundation::IInspectable const&, winrt::Windows::Foundation::IInspectable const&) {
                        if (m_rootGrid) {
                            RevokeLayoutUpdated();
                            return;
                        }
                        auto w = winrt::Windows::UI::Xaml::Window::Current();
                        if (w) {
                            if (w.Content()) WalkVisualTree(w.Content());
                            auto popups = winrt::Windows::UI::Xaml::Media::VisualTreeHelper::GetOpenPopups(w);
                            for (auto popup : popups) {
                                if (popup.Child()) WalkVisualTree(popup.Child());
                            }
                        }
                        if (m_rootGrid) {
                            RevokeLayoutUpdated();
                        }
                    });
                }
            }
            WalkVisualTree(window.Content());
            auto popups = winrt::Windows::UI::Xaml::Media::VisualTreeHelper::GetOpenPopups(window);
            for (auto popup : popups) {
                if (popup.Child()) WalkVisualTree(popup.Child());
            }
        }
    } catch (...) {
        Wh_Log(L"Exception getting Window::Current()");
    }
}
using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

bool RunFromWindowThreadViaPostMessage(HWND hWnd,
                                       RunFromWindowThreadProc_t proc,
                                       PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsgViaPostMessage =
        RegisterWindowMessage(
            L"Windhawk_RunFromWindowThreadViaPostMessage_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
        HHOOK hook;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_GETMESSAGE,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION && wParam == PM_REMOVE) {
                MSG* msg = (MSG*)lParam;
                if (msg->message ==
                    runFromWindowThreadRegisteredMsgViaPostMessage) {
                    auto* param = (RUN_FROM_WINDOW_THREAD_PARAM*)msg->lParam;
                    if (param) {
                        param->proc(param->procParam);
                        UnhookWindowsHookEx(param->hook);
                        delete param;
                        msg->lParam = 0;
                    }
                }
            }

            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    auto* param = new RUN_FROM_WINDOW_THREAD_PARAM{
        .proc = proc,
        .procParam = procParam,
        .hook = hook,
    };
    if (!PostMessage(hWnd, runFromWindowThreadRegisteredMsgViaPostMessage, 0,
                     (LPARAM)param)) {
        UnhookWindowsHookEx(hook);
        delete param;
        return false;
    }

    return true;
}

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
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
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    RUN_FROM_WINDOW_THREAD_PARAM* param =
                        (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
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
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);

    UnhookWindowsHookEx(hook);

    return true;
}

void RegisterCoreWindowEvents() {
    try {
        auto coreWindow = wuc::CoreWindow::GetForCurrentThread();
        if (!coreWindow) {
            return;
        }
        if (t_coreWindowData.coreWindow && t_coreWindowData.coreWindow == coreWindow) {
            return;
        }
        Wh_Log(
            L"Registering CoreWindow Activated & VisibilityChanged for thread %u",
            GetCurrentThreadId());

        auto activatedToken = coreWindow.Activated(
            [](auto&&, wuc::WindowActivatedEventArgs const& args) {
                if (args.WindowActivationState() !=
                    wuc::CoreWindowActivationState::Deactivated) {
                    Wh_Log(L"CoreWindow Activated");
                    OnCalendarOpened();
                }
            });

        auto visibilityChangedToken = coreWindow.VisibilityChanged(
            [](auto&&, wuc::VisibilityChangedEventArgs const& args) {
                if (args.Visible()) {
                    Wh_Log(L"CoreWindow VisibilityChanged: Visible");
                    OnCalendarOpened();
                }
            });

        t_coreWindowData.coreWindow = coreWindow;
        t_coreWindowData.activatedToken = activatedToken;
        t_coreWindowData.visibilityChangedToken = visibilityChangedToken;
    } catch (...) {
        Wh_Log(L"Failed to register CoreWindow events: %08X",
               winrt::to_hresult());
    }
}

void UnregisterCoreWindowEvents() {
    RevokeLayoutUpdated();
    try {
        if (t_coreWindowData.coreWindow) {
            if (t_coreWindowData.activatedToken.value != 0) {
                t_coreWindowData.coreWindow.Activated(t_coreWindowData.activatedToken);
            }
            if (t_coreWindowData.visibilityChangedToken.value != 0) {
                t_coreWindowData.coreWindow.VisibilityChanged(t_coreWindowData.visibilityChangedToken);
            }
            t_coreWindowData = {};
        }
    } catch (...) {}
}

void OnWindowCreated(HWND hWnd, LPCWSTR lpClassName, PCSTR funcName) {
    BOOL bTextualClassName = ((ULONG_PTR)lpClassName & ~(ULONG_PTR)0xffff) != 0;
    if (bTextualClassName &&
        _wcsicmp(lpClassName, L"Windows.UI.Core.CoreWindow") == 0) {
        Wh_Log(L"Initializing - Created core window: %08X via %S",
               (DWORD)(ULONG_PTR)hWnd, funcName);

        RunFromWindowThreadViaPostMessage(
            hWnd,
            [](PVOID) {
                RegisterCoreWindowEvents();
            },
            nullptr);
    }
}

using CreateWindowInBand_t = HWND(WINAPI*)(DWORD dwExStyle,
                                           LPCWSTR lpClassName,
                                           LPCWSTR lpWindowName,
                                           DWORD dwStyle,
                                           int X,
                                           int Y,
                                           int nWidth,
                                           int nHeight,
                                           HWND hWndParent,
                                           HMENU hMenu,
                                           HINSTANCE hInstance,
                                           PVOID lpParam,
                                           DWORD dwBand);
CreateWindowInBand_t CreateWindowInBand_Original;

HWND WINAPI CreateWindowInBand_Hook(DWORD dwExStyle,
                                    LPCWSTR lpClassName,
                                    LPCWSTR lpWindowName,
                                    DWORD dwStyle,
                                    int X,
                                    int Y,
                                    int nWidth,
                                    int nHeight,
                                    HWND hWndParent,
                                    HMENU hMenu,
                                    HINSTANCE hInstance,
                                    PVOID lpParam,
                                    DWORD dwBand) {
    HWND hWnd = CreateWindowInBand_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
        hWndParent, hMenu, hInstance, lpParam, dwBand);
    if (!hWnd) {
        return hWnd;
    }

    OnWindowCreated(hWnd, lpClassName, __FUNCTION__);
    return hWnd;
}

using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD dwExStyle,
                                             LPCWSTR lpClassName,
                                             LPCWSTR lpWindowName,
                                             DWORD dwStyle,
                                             int X,
                                             int Y,
                                             int nWidth,
                                             int nHeight,
                                             HWND hWndParent,
                                             HMENU hMenu,
                                             HINSTANCE hInstance,
                                             PVOID lpParam,
                                             DWORD dwBand,
                                             DWORD dwTypeFlags);
CreateWindowInBandEx_t CreateWindowInBandEx_Original;

HWND WINAPI CreateWindowInBandEx_Hook(DWORD dwExStyle,
                                      LPCWSTR lpClassName,
                                      LPCWSTR lpWindowName,
                                      DWORD dwStyle,
                                      int X,
                                      int Y,
                                      int nWidth,
                                      int nHeight,
                                      HWND hWndParent,
                                      HMENU hMenu,
                                      HINSTANCE hInstance,
                                      PVOID lpParam,
                                      DWORD dwBand,
                                      DWORD dwTypeFlags) {
    HWND hWnd = CreateWindowInBandEx_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
        hWndParent, hMenu, hInstance, lpParam, dwBand, dwTypeFlags);
    if (!hWnd) {
        return hWnd;
    }

    OnWindowCreated(hWnd, lpClassName, __FUNCTION__);
    return hWnd;
}

std::vector<HWND> GetCoreWnds() {
    struct ENUM_WINDOWS_PARAM {
        std::vector<HWND>* hWnds;
    };

    std::vector<HWND> hWnds;
    ENUM_WINDOWS_PARAM param = {&hWnds};
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            ENUM_WINDOWS_PARAM& param = *(ENUM_WINDOWS_PARAM*)lParam;

            DWORD dwProcessId = 0;
            if (!GetWindowThreadProcessId(hWnd, &dwProcessId) ||
                dwProcessId != GetCurrentProcessId()) {
                return TRUE;
            }

            WCHAR szClassName[32];
            if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
                return TRUE;
            }

            if (_wcsicmp(szClassName, L"Windows.UI.Core.CoreWindow") == 0) {
                param.hWnds->push_back(hWnd);
            }

            return TRUE;
        },
        (LPARAM)&param);

    return hWnds;
}

// -----------------------------------------------------------------------------
// Windhawk lifecycle
// -----------------------------------------------------------------------------

BOOL Wh_ModInit() {
    Wh_Log(L"Calendar XAML mod initializing");

    LoadSettings();

    StartWorkerThread();

    HMODULE user32Module = GetModuleHandleW(L"user32.dll");
    if (user32Module) {
        auto pCreateWindowInBand = (CreateWindowInBand_t)GetProcAddress(
            user32Module, "CreateWindowInBand");
        if (pCreateWindowInBand) {
            WindhawkUtils::SetFunctionHook(pCreateWindowInBand,
                                           CreateWindowInBand_Hook,
                                           &CreateWindowInBand_Original);
        }

        auto pCreateWindowInBandEx = (CreateWindowInBandEx_t)GetProcAddress(
            user32Module, "CreateWindowInBandEx");
        if (pCreateWindowInBandEx) {
            WindhawkUtils::SetFunctionHook(pCreateWindowInBandEx,
                                           CreateWindowInBandEx_Hook,
                                           &CreateWindowInBandEx_Original);
        }
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    for (HWND hCoreWnd : GetCoreWnds()) {
        Wh_Log(L"Initializing for existing CoreWindow: %08X",
               (DWORD)(ULONG_PTR)hCoreWnd);
        RunFromWindowThread(
            hCoreWnd,
            [](PVOID) {
                RegisterCoreWindowEvents();
                OnCalendarOpened();
            },
            nullptr);
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");

    StopWorkerThread();

    {
        std::lock_guard<std::mutex> lock(g_cacheMutex);
        g_calendarCaches.clear();
    }
    {
        std::lock_guard<std::mutex> lock(g_eventsMutex);
        g_allParsedEvents.clear();
    }

    for (HWND hCoreWnd : GetCoreWnds()) {
        Wh_Log(L"Uninitializing for %08X", (DWORD)(ULONG_PTR)hCoreWnd);
        RunFromWindowThread(
            hCoreWnd,
            [](PVOID) {
                RevokeLayoutUpdated();
                UnregisterCoreWindowEvents();
                RestoreCalendarContent();

                std::lock_guard<std::mutex> lock(g_pendingActionsMutex);
                if (g_pendingDispatcherActions) {
                    for (auto const& action : *g_pendingDispatcherActions) {
                        if (action && action.Status() ==
                                          winrt::Windows::Foundation::AsyncStatus::Started) {
                            try {
                                action.Cancel();
                            } catch (...) {}
                        }
                    }
                    g_pendingDispatcherActions.reset();
                }
            },
            nullptr);
    }

    {
        std::lock_guard<std::mutex> lock(g_pendingActionsMutex);
        if (g_pendingDispatcherActions) {
            for (auto const& action : *g_pendingDispatcherActions) {
                if (action && action.Status() ==
                                  winrt::Windows::Foundation::AsyncStatus::Started) {
                    try {
                        action.Cancel();
                    } catch (...) {}
                }
            }
            g_pendingDispatcherActions.reset();
        }
    }
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    Wh_Log(L">");
    *bReload = TRUE;
    return TRUE;
}

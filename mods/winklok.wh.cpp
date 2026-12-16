// ==WindhawkMod==
// @id              winklok
// @name            WinKlok
// @description     A multifunctional notification center replacement mod for Windows 11. Bringing your calendar (Local + Google calendar support), tasks, notes (Rich text & LaTeX support), and essential time utilities together in one place.
// @version         1.3.0
// @author          Shifting Whistler
// @github          https://github.com/shifting-whistler
// @homepage        https://github.com/shifting-whistler
// @license         GPL-3.0-or-later
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lole32 -loleaut32 -lruntimeobject -luser32 -lgdi32 -ld2d1 -ldwrite -ldwmapi -lwinmm -lshell32 -ladvapi32 -lwinhttp -lcomdlg32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# WinKlok

**A multifunctional notification center replacement mod for Windows 11.**
WinKlok replaces the stock date/time flyout with a fast, native, Fluent-styled panel that
combines a **Calendar, Stopwatch, Timer, Alarm, Tasks, Notes** and **Settings** in one place, plus its own **notification panel**, and puts
live stopwatch and timer previews right next to the taskbar clock.

---

![Desktop](https://raw.githubusercontent.com/shifting-whistler/WinKlok/main/Images/desktopv1.3.0.png)

---

## Highlights

| Feature | Description |
| :--- | :--- |
| **Native look and feel** | Drawn with Direct2D and DirectWrite in the Windows palette, with real acrylic blur, your accent colour, light and dark themes, and Windows-style slide-up animations. |
| **Everything in one panel** | Calendar, Stopwatch, Timer, Alarm, Notes and Settings, one click away from the clock. |
| **Live taskbar previews** | A running stopwatch or timer is shown beside the clock with pause/play and reset buttons. |
| **Smooth scrolling** | Mouse wheel, precision touchpad (tracked from raw two-finger movement with kinetic momentum), touch and pen share smooth scrolling. |
| **Private by design** | No telemetry and no accounts. In Local mode WinKlok makes no background network requests. Network access happens only when you import an iCalendar (https) link, or connect a Google account and use Google Calendar Sync with your own credentials. Calendar data stays on your PC, in the mod's own storage folder (removed together with the mod; export to .ics to keep a copy). |

---

![Panel Layout modes](https://raw.githubusercontent.com/shifting-whistler/WinKlok/main/Images/modetable.jpg)

---

![Panel Tabs](https://raw.githubusercontent.com/shifting-whistler/WinKlok/main/Images/rowmono.png)
![Panel Tabs](https://raw.githubusercontent.com/shifting-whistler/WinKlok/main/Images/rowtwo.png)
![Panel Tabs](https://raw.githubusercontent.com/shifting-whistler/WinKlok/main/Images/rowtri.png)
---

## Features

### Calendar
* Month, year and decade views, with smooth vertical month scrolling like the Windows calendar.
* Today and the selected date are marked with your accent colour.
* **Events**: a thin ring of coloured segments around every date that has events, a hover card (up to five events, then "+N more"), and a double-click editor with all-day, start/end, title, description, location, colour and **Repeat** (in Local mode: none, daily, weekly, monthly or yearly, kept at the same wall-clock time across daylight saving). When you edit a repeating event, choose **This event** (only that occurrence, which can get a repetition of its own) or **All events** (the whole series; set Repeat to None to stop repeating) at the top of the editor. Each local calendar (Settings > Calendar settings) can make new events repeat yearly by default, handy for birthdays and anniversaries.
* **Local mode**: any number of local calendars (with a protected *WinKlok (default)* calendar), import of Google Takeout ZIPs, `.ics` files and iCalendar links (duplicate-safe, edits are kept), and `.ics` export.
* **Google Calendar Sync mode** (Settings > Calendar settings): two-way sync with your own Google Cloud OAuth Desktop client. Local and Google data are kept completely separate. Calendars you own can be deleted (the primary one can be emptied) from the same page; this needs the full `calendar` scope, see the Help section there.
* A **+** button on the date row adds an event for the selected day, a target button next to the month arrows jumps to today, and an optional clock with seconds can be shown at the top (Settings > General).
* Week numbers sit in a narrow column on the left and can be switched off in Calendar settings. The first day of the week and the first week of the year follow your Windows regional settings (no hard-coded ISO or Sunday rules).

### Stopwatch
* Centisecond precision, up to 200 laps (the newest lap is always on top) and a smooth lap list.
* Keeps running while the panel is closed and shows a live preview next to the clock.

### Timer
* Hours / minutes / seconds pickers, optional timer names and one-click presets you can save and remove.
* Run several timers at once. The most recently touched timer is shown beside the clock. When a timer ends, its popup offers **+1m** / **+5m** to keep going.

### Alarm
* Repeat on any days, custom label, snooze length and one of nine built-in sounds with live audition.
* The sound and snooze length you pick become the defaults for your next alarm.
* If an alarm or timer came due while the PC was off or asleep, it never rings late. One popup lists
  everything you missed, with dates and times.

### Tasks
* A minimal task list: **+** drops down the input (cursor ready, Enter adds), the trash icon deletes all tasks (two clicks to confirm).
* Slim cards with the date and time each task was created; edit or delete a task from its card.
* View: All / Active / Done. Finished tasks sink under a dimmed *Completed tasks* heading with its own Delete button.

### Notification panel
* The taskbar bell opens WinKlok's own notification panel instead of the Windows one: notifications grouped by app, relative times, dismiss one, dismiss a whole app, clear all, click to open the app.
* The icon can be left or right of the date and time, and can be always on, off, or shown only while there are notifications. It shows the number of waiting notifications. A **Do not disturb** button (a bell with a strike through it) next to the settings gear switches Windows' own Do not disturb on and off, in the same *Priority only* mode as Windows: apps on your Windows priority list can still notify you, every other app is silenced. Your priority list is never changed, and the button follows what Windows is really applying (including automatic rules and focus sessions). **Important:** this button changes the real Windows *Do not disturb* setting, not a WinKlok-only state. WinKlok does not undo it: if Do not disturb is on when you disable, update or uninstall the mod, it stays on until you switch it off in Windows (*Settings > System > Notifications*) or with this button. This is intentional, so updating the mod never silently turns off a Do not disturb that you asked for. Notifications slide out when dismissed and the panel scrolls with the same momentum as the main panel.
* In Settings > Notification settings choose **Separate panel** (the bell opens it on its own) or **Above WinKlok**: then the clock opens the WinKlok panel with the notifications stacked above it, sliding in from the right like the native flyout. A chevron in the tab bar folds the WinKlok panel into a slim strip so the notifications extend, and back (remembered).
* Notifications are read locally from the Windows notification database (read-only copy, nothing leaves your PC). If Windows ever blocks that, the panel says so and offers the native one.

### Notes
* Any number of notes, saved automatically, with a rich preview of Markdown and LaTeX maths.
* **Paste from ChatGPT, Gemini, Google and the web and keep the structure**: headings, lists,
  tables, block quotes, code blocks, links and equations are converted to Markdown as you paste.
* Links in the preview are clickable (only the link itself), plain URLs are detected automatically.
* One-tap **Copy** button for the whole note body (the title is not included), adjustable text size, **search** (Ctrl+F) over the note list and **Export** of a note as a .md file.

### Settings
* Settings is split into **General**, **Notification** and **Calendar** pages.
* General: taskbar previews, which tabs are shown (drag them to reorder), preview layout, 12/24-hour time (applied everywhere), clock with seconds, panel material (acrylic or simple), default timer / alarm sounds and the **panel horizontal position**.
* The panel opens in the corner next to the clock (below the taskbar when the taskbar is at the top). The position slider moves it along the screen in single-pixel steps, up to the left edge (useful on ultrawide screens); the notification stack then rises from the taskbar instead of sliding in from the edge.
* **Backup and restore** of your notes, tasks, alarms, timer presets and local calendars in one file (Settings > General). Google data and sign-in details are never included.
* **Sync time now** (Windows asks for administrator permission whenever it is needed).
* A compact **About** card with the version, developer, project links and a bug / feature request button.


---

## First-run defaults
Notification icon on (left of the clock) when the Windows bell was showing (off otherwise), taskbar previews on, time format following Windows, acrylic blur, side-by-side layout, the *Windows Alarm*
tone for both timers and alarms.

## Getting started
1. Install and enable the mod in Windhawk.
2. WinKlok takes over the taskbar clock within a second or so. If the clock does not change, restart
   Windows Explorer from Task Manager.
3. Have fun...

## Tips
* Scroll over the tab bar to reveal more tabs, or click a tab to slide it to the centre.
* Right-click a timer preset to reveal its remove button.
* WinKlok always hides the Windows notification bell while it runs. Its own notification icon is optional: turn it off in Settings and, with *Above WinKlok*, the clock still opens the notifications together with the panel.

## Compatibility
* Windows 11 with the XAML taskbar, 64-bit only.
* Do not combine with other mods that rebuild the taskbar clock area (for example *Taskbar Clock
  Customization*) until you have verified they coexist.
* The panel always rests next to the taskbar (above a bottom taskbar, below a top one), even when it is set to auto-hide (it keeps clear of the area the taskbar occupies when shown).
* WinKlok does not change the taskbar height. Use the *Taskbar height and icon size* mod for that.
* To turn WinKlok off, disable the mod in Windhawk: the taskbar clock goes back to Windows immediately.
* If something misbehaves, enable logging for this mod in Windhawk and check the log.

## For developers
* Single-file C++ mod, organised in blocks: engine and persistence, taskbar integration (XAML
  injection and hooks), native UI primitives, sound synthesis, rich-text and LaTeX engine, panel
  pages and alert windows.
* Rendering is plain Win32 + Direct2D/DirectWrite. There is no browser engine and no external asset.
* Alarm sounds are synthesised at runtime into in-memory WAV buffers, so nothing needs to be shipped.
* The pasted-HTML to Markdown converter lives next to the Notes editor and understands the clipboard
  *HTML Format* produced by modern browsers and chat apps.
* Contributions, bug reports and ideas are welcome on GitHub.

## Credits and licence
Made by **Shifting Whistler**.

* GitHub: https://github.com/shifting-whistler
* WinKlok Repo: https://github.com/shifting-whistler/WinKlok

WinKlok is free and open source software released under the **GNU General Public License v3.0**
(or any later version). You are free to use, study, share and improve it under the terms of that licence.
*/
// ==/WindhawkModReadme==

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windhawk_utils.h>

#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <shobjidl.h>
#include <winsvc.h>
#include <winhttp.h>
#include <commdlg.h>
#include <sddl.h>
#include <dwmapi.h>
#include <d2d1.h>
#include <dwrite.h>
#include <mmsystem.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cwchar>
#include <cwctype>
#include <cstring>
#include <climits>
#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>

// ============================================================================
//  WinKlok  -  Copyright (C) 2026 Shifting Whistler
//  Released under the GNU General Public License v3.0 or later (GPL-3.0-or-later).
//  This program is distributed in the hope that it will be useful, but WITHOUT ANY
//  WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A
//  PARTICULAR PURPOSE. See <https://www.gnu.org/licenses/gpl-3.0.html>.
//
//  SOURCE MAP
//  1. Product info, global state, settings and engine: stopwatch, timers, alarms, persistence
//  2. Taskbar integration: XAML preview injection, click hooks, tooltip removal, taskbar sizing
//  3. Native UI primitives: Direct2D/DirectWrite, palette, acrylic, smooth scrolling, input
//  4. Alarm sound synthesis
//  5. Rich text + LaTeX engine (notes preview)
//  6. Flyout base (slide + material), panel pages: calendar, stopwatch, timer, alarms, tasks, notes (+ HTML paste), settings, about
//  7. Notification panel (Windows notification database reader + window), alert windows, UI-thread lifetime, time sync, entry points
//
//  UI rendering and taskbar/XAML integration stay separate from the engine.
// ============================================================================

// ---- product information ---------------------------------------------------
#define WK_NAME L"WinKlok"
#define WK_VERSION L"1.3.0"
#define WK_DEVELOPER L"Shifting Whistler"
#define WK_COPYRIGHT L"\u00A9 2026 Shifting Whistler"
#define WK_LICENSE L"GPL-3.0-or-later"
#define WK_TAGLINE L"A calmer, smarter clock mod for Windows 11 taskbar."
#define WK_WINDHAWK_URL L"https://windhawk.net/mods/winklok"
#define WK_GITHUB_URL L"https://github.com/shifting-whistler/WinKlok"
#define WK_ISSUES_URL L"https://github.com/shifting-whistler/WinKlok/issues/new/choose" // bug reports and feature suggestions

static std::atomic<bool> g_shuttingDown{false}; // mod is being unloaded

// The mod's own module handle. Window classes are registered with it (not with Explorer's handle), so they
// belong to this image and can never outlive it.
static HINSTANCE ModInst()
{
    static HINSTANCE h = nullptr;
    if (!h)
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)&ModInst, &h);
    return h ? h : GetModuleHandleW(nullptr);
}

static inline bool WkActive()
{
    return !g_shuttingDown.load();
}

// ============================================================================
//  SETTINGS + ENGINE  (no UI; thread-safe; persisted through Windhawk storage)
// ============================================================================
namespace td
{

    static const int kSoundCount = 9, kDefaultAlarmSound = 0, kTimerSound = 0; // 0 = Windows Alarm
    static const wchar_t *const kSoundNames[kSoundCount] = {
        L"Windows Alarm", L"Crystal Bells", L"Soft Chimes", L"Marimba Morning", L"Golden Harp",
        L"Sunrise", L"Digital Pulse", L"Music Box", L"Zen Gong"};

    // Panel tabs. The ids are stable (settings and code refer to them); the order they are shown in lives in the UI.
    static const int kTabCount = 7, kSettingsTab = 5, kAllTabsMask = (1 << kTabCount) - 1;

    static bool SystemUses24h()
    {
        DWORD v = 0;
        if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_ITIME | LOCALE_RETURN_NUMBER, (LPWSTR)&v,
                            sizeof(v) / sizeof(WCHAR)) == 0)
            return false;
        return v == 1;
    }

    // ---- UI-affecting settings (persisted as ints) ---------------------------------
    struct Settings
    {
        std::atomic<int> showPreviews{1};
        std::atomic<int> stacked{0};                     // 0 = side by side, 1 = stopwatch above timer
        std::atomic<int> showBell{0};                    // notification icon: 0 = off, 1 = on, 2 = only while there are notifications
        std::atomic<int> bellSide{0};                    // 0 = left of the date and time, 1 = right of it
        std::atomic<int> panelX{0};                      // screen pixels from the right edge (0 = default corner)
        std::atomic<int> showWeeks{1};                   // calendar week-number column
        std::atomic<int> showSeconds{0};                 // clock with seconds at the top of the Calendar page
        std::atomic<bool> bellUnset{false};              // never chosen yet: the first run copies the state of the Windows bell
        std::atomic<int> hour24{-1};                     // -1 = follow Windows (default), 0 = 12 h, 1 = 24 h
        std::atomic<int> acrylic{1};                     // 1 = acrylic blur when Windows transparency is on, 0 = simple transparency
        std::atomic<int> timerSound{kTimerSound};        // default sound when a timer ends
        std::atomic<int> alarmSound{kDefaultAlarmSound}; // default sound for new alarms (follows the last saved alarm)
        std::atomic<int> alarmSnooze{10};                // default snooze (minutes) for new alarms (follows the last saved alarm)
        std::atomic<int> notifMode{0};                   // 0 = own notification panel, 1 = opens above the WinKlok panel
        std::atomic<int> tabMask{kAllTabsMask};          // bit per tab id: shown in the tab bar (Settings is always shown)
        bool sys24 = false;

        bool Use24() const
        {
            int v = hour24.load();
            return v >= 0 ? v != 0 : sys24;
        }
        void Load()
        {
            showPreviews = Wh_GetIntValue(L"showPreviews", 1);
            stacked = Wh_GetIntValue(L"stacked", 0);
            {
                const int bell = Wh_GetIntValue(L"showBell", -1);             // -1: first run
                bellUnset = bell < 0 || Wh_GetIntValue(L"notifMode", -1) < 0; // -1: new install, or an update from v1.0
                showBell = bell < 0 ? 0 : std::min(2, bell);
            }
            bellSide = Wh_GetIntValue(L"bellSide", 0) != 0 ? 1 : 0;
            panelX = std::min(20000, std::max(0, Wh_GetIntValue(L"panelX", 0)));
            showWeeks = Wh_GetIntValue(L"showWeeks", 1) != 0 ? 1 : 0;
            showSeconds = Wh_GetIntValue(L"showSeconds", 0) != 0 ? 1 : 0;
            hour24 = Wh_GetIntValue(L"hour24", -1);
            acrylic = Wh_GetIntValue(L"acrylic", 1);
            timerSound = std::min(kSoundCount - 1, std::max(0, Wh_GetIntValue(L"timerSound", kTimerSound)));
            alarmSound = std::min(kSoundCount - 1, std::max(0, Wh_GetIntValue(L"alarmSound", kDefaultAlarmSound)));
            alarmSnooze = std::min(60, std::max(1, Wh_GetIntValue(L"alarmSnooze", 10)));
            notifMode = std::min(1, std::max(0, Wh_GetIntValue(L"notifMode", 0)));
            tabMask = (Wh_GetIntValue(L"tabMask", kAllTabsMask) & kAllTabsMask) | (1 << kSettingsTab);
            sys24 = SystemUses24h();
        }
        void Save()
        {
            Wh_SetIntValue(L"showPreviews", showPreviews);
            Wh_SetIntValue(L"stacked", stacked);
            if (!bellUnset)
                Wh_SetIntValue(L"showBell", showBell);
            Wh_SetIntValue(L"bellSide", bellSide);
            Wh_SetIntValue(L"panelX", panelX);
            Wh_SetIntValue(L"showWeeks", showWeeks);
            Wh_SetIntValue(L"showSeconds", showSeconds);
            Wh_SetIntValue(L"hour24", hour24);
            Wh_SetIntValue(L"acrylic", acrylic);
            Wh_SetIntValue(L"timerSound", timerSound);
            Wh_SetIntValue(L"alarmSound", alarmSound);
            Wh_SetIntValue(L"alarmSnooze", alarmSnooze);
            Wh_SetIntValue(L"notifMode", notifMode);
            Wh_SetIntValue(L"tabMask", tabMask);
        }
    };
    static Settings g_set;
    // Notifications held by Windows (not dismissed here): the bell's "only when notified" mode follows this count.
    static std::atomic<int> g_nfCount{0};

    static ULONGLONG MonoMs() { return GetTickCount64(); }

    static long long WallMs()
    {
        FILETIME ft;
        GetSystemTimeAsFileTime(&ft);
        ULARGE_INTEGER u;
        u.LowPart = ft.dwLowDateTime;
        u.HighPart = ft.dwHighDateTime;
        return (long long)(u.QuadPart / 10000ULL) - 11644473600000LL;
    }

    static SYSTEMTIME WallToLocal(long long wallMs)
    {
        ULARGE_INTEGER u;
        u.QuadPart = (ULONGLONG)((wallMs + 11644473600000LL) * 10000LL);
        FILETIME ft;
        ft.dwLowDateTime = u.LowPart;
        ft.dwHighDateTime = u.HighPart;
        SYSTEMTIME utc{}, loc{};
        FileTimeToSystemTime(&ft, &utc);
        SystemTimeToTzSpecificLocalTime(nullptr, &utc, &loc);
        return loc;
    }

    static long long LocalToWall(const SYSTEMTIME &loc)
    {
        SYSTEMTIME utc{};
        if (!TzSpecificLocalTimeToSystemTime(nullptr, &loc, &utc))
            return 0;
        FILETIME ft;
        if (!SystemTimeToFileTime(&utc, &ft))
            return 0;
        ULARGE_INTEGER u;
        u.LowPart = ft.dwLowDateTime;
        u.HighPart = ft.dwHighDateTime;
        return (long long)(u.QuadPart / 10000ULL) - 11644473600000LL;
    }

    // Local calendar date + dayOffset, returned as SYSTEMTIME.
    static SYSTEMTIME LocalDatePlusDays(const SYSTEMTIME &base, int dayOffset)
    {
        SYSTEMTIME s = base;
        s.wHour = 12;
        s.wMinute = 0;
        s.wSecond = 0;
        s.wMilliseconds = 0; // noon avoids DST edge cases
        FILETIME ft;
        SystemTimeToFileTime(&s, &ft);
        ULARGE_INTEGER u;
        u.LowPart = ft.dwLowDateTime;
        u.HighPart = ft.dwHighDateTime;
        u.QuadPart += (ULONGLONG)dayOffset * 864000000000ULL;
        ft.dwLowDateTime = u.LowPart;
        ft.dwHighDateTime = u.HighPart;
        SYSTEMTIME out{};
        FileTimeToSystemTime(&ft, &out);
        return out;
    }

    // Next local hh:mm strictly after afterWall. days: bit i = weekday i (Sun=0); 0 = any day.
    static long long NextFire(int hh, int mm, unsigned days, long long afterWall)
    {
        SYSTEMTIME nowLoc = WallToLocal(afterWall);
        for (int d = 0; d <= 8; ++d)
        {
            SYSTEMTIME day = LocalDatePlusDays(nowLoc, d);
            if (days != 0 && !(days & (1u << day.wDayOfWeek)))
                continue;
            SYSTEMTIME c = day;
            c.wHour = (WORD)hh;
            c.wMinute = (WORD)mm;
            c.wSecond = 0;
            c.wMilliseconds = 0;
            long long w = LocalToWall(c);
            if (w > afterWall)
                return w;
        }
        return 0;
    }

    // ---- calendar arithmetic (pure integers: no locale, no SYSTEMTIME limits) -----------------------
    // Days since 1970-01-01 of a proleptic Gregorian date, and back.
    static long long DaysFromCivil(int y, int m, int d)
    {
        y -= m <= 2;
        const long long era = (y >= 0 ? y : y - 399) / 400;
        const unsigned yoe = (unsigned)(y - era * 400);
        const unsigned doy = (unsigned)((153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1);
        const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
        return era * 146097 + (long long)doe - 719468;
    }
    static void CivilFromDays(long long z, int &y, int &m, int &d)
    {
        z += 719468;
        const long long era = (z >= 0 ? z : z - 146096) / 146097;
        const unsigned doe = (unsigned)(z - era * 146097);
        const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
        const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
        const unsigned mp = (5 * doy + 2) / 153;
        d = (int)(doy - (153 * mp + 2) / 5 + 1);
        m = (int)(mp < 10 ? mp + 3 : mp - 9);
        y = (int)((long long)yoe + era * 400 + (m <= 2));
    }
    static int WeekdayFromDays(long long days)
    { // 0 = Sunday
        long long w = (days + 4) % 7;
        return (int)(w < 0 ? w + 7 : w);
    }
    // Week numbers follow the Windows regional settings. firstDow: 0 = Sunday ... 6 = Saturday.
    // rule (LOCALE_IFIRSTWEEKOFYEAR): 0 = the week containing 1 January is week 1, 1 = the first full week,
    // 2 = the first week with at least four days (ISO 8601 when weeks start on Monday).
    static long long FirstWeekStart(int year, int firstDow, int rule)
    {
        const long long jan1 = DaysFromCivil(year, 1, 1);
        const int into = (WeekdayFromDays(jan1) - firstDow + 7) % 7; // days of that week before 1 January
        const int minDays = rule == 1 ? 7 : rule == 2 ? 4
                                                      : 1;
        long long start = jan1 - into;
        if (7 - into < minDays)
            start += 7;
        return start;
    }
    // Week number of the calendar row that starts on rowStartDays (a day whose weekday is firstDow). The whole row
    // gets one number: the one of the year that owns the row, so year boundaries and 52/53-week years come out right.
    static int WeekNumberOfRow(long long rowStartDays, int firstDow, int rule)
    {
        int y, m, d;
        CivilFromDays(rowStartDays + 6, y, m, d);
        long long s = FirstWeekStart(y, firstDow, rule);
        if (rowStartDays < s)
            s = FirstWeekStart(y - 1, firstDow, rule);
        return (int)((rowStartDays - s) / 7) + 1;
    }

    static std::wstring Esc(const std::wstring &s)
    {
        std::wstring o;
        for (wchar_t c : s)
        {
            if (c == L'\\')
                o += L"\\\\";
            else if (c == L'|')
                o += L"\\p";
            else if (c == L';')
                o += L"\\s";
            else if (c == L'\n')
                o += L"\\n";
            else if (c != L'\r')
                o += c;
        }
        return o;
    }

    static std::wstring Unesc(const std::wstring &s)
    {
        std::wstring o;
        for (size_t i = 0; i < s.size(); ++i)
        {
            wchar_t c = s[i];
            if (c == L'\\' && i + 1 < s.size())
            {
                wchar_t n = s[++i];
                o += n == L'p' ? L'|' : n == L's' ? L';'
                                    : n == L'n'   ? L'\n'
                                                  : n;
            }
            else
                o += c;
        }
        return o;
    }

    static std::vector<std::wstring> Split(const std::wstring &s, wchar_t sep)
    {
        std::vector<std::wstring> r;
        size_t st = 0;
        for (;;)
        {
            size_t p = s.find(sep, st);
            if (p == std::wstring::npos)
            {
                r.push_back(s.substr(st));
                break;
            }
            r.push_back(s.substr(st, p - st));
            st = p + 1;
        }
        return r;
    }

    static std::wstring ClampName(std::wstring s, size_t n = 40)
    {
        if (s.size() > n)
            s.resize(n);
        return s;
    }

    static long long ToLL(const std::wstring &s, long long def = 0)
    {
        if (s.empty())
            return def;
        wchar_t *e = nullptr;
        long long v = wcstoll(s.c_str(), &e, 10);
        return (e && *e == 0) ? v : def;
    }

    static const size_t kChunk = 30000; // stay under Windhawk's 32,767-char value limit
    static std::vector<std::wstring> SplitRecords(const std::wstring &s)
    {
        return Split(s, s.find(L'\n') != std::wstring::npos ? L'\n' : L';');
    } // old data used line breaks

    static void PutBig(const wchar_t *key, const std::wstring &v)
    {
        const std::wstring k = key;
        const int old = Wh_GetIntValue((k + L"_n").c_str(), 0);
        int n = 0;
        for (size_t s = 0; s < v.size(); ++n)
        {
            size_t e = std::min(v.size(), s + kChunk);
            while (e < v.size() && e > s + kChunk / 2 && (iswspace(v[e - 1]) || iswspace(v[e])))
                --e; // INI may trim edge spaces (a whitespace run longer than half a chunk is cut where it is)
            Wh_SetStringValue((k + L"_" + std::to_wstring(n)).c_str(), v.substr(s, e - s).c_str());
            s = e;
        }
        for (int i = n; i < old; ++i)
            Wh_DeleteValue((k + L"_" + std::to_wstring(i)).c_str());
        Wh_SetIntValue((k + L"_n").c_str(), n);
        Wh_DeleteValue(key); // the old single-value copy
    }
    static std::wstring GetBig(const wchar_t *key)
    {
        const std::wstring k = key;
        std::wstring v;
        std::vector<wchar_t> b(kChunk + 2);
        const int n = Wh_GetIntValue((k + L"_n").c_str(), 0);
        for (int i = 0; i < n; ++i)
        {
            const size_t m = Wh_GetStringValue((k + L"_" + std::to_wstring(i)).c_str(), b.data(), b.size());
            if (m >= b.size())
                return L"";
            v.append(b.data(), m);
        }
        if (n == 0) // data saved by older versions
        {
            b.assign(200000, 0);
            const size_t m = Wh_GetStringValue(key, b.data(), b.size());
            if (m < b.size())
                v.assign(b.data(), m);
        }
        return v;
    }

    // ---- formatting -------------------------------------------------------------
    static std::wstring Fmt(const wchar_t *f, int a = 0, int b = 0, int c = 0, int d = 0)
    {
        wchar_t buf[48];
        _snwprintf(buf, 48, f, a, b, c, d);
        buf[47] = 0;
        return buf;
    }

    static std::wstring FmtClock(long long ms)
    { // timer style: MM:SS / H:MM:SS
        if (ms < 0)
            ms = 0;
        long long tot = ms / 1000;
        int h = (int)(tot / 3600), m = (int)((tot / 60) % 60), s = (int)(tot % 60);
        return h > 0 ? Fmt(L"%d:%02d:%02d", h, m, s) : Fmt(L"%02d:%02d", m, s);
    }

    static std::wstring FmtStopwatch(long long ms, bool hundredths)
    {
        if (ms < 0)
            ms = 0;
        long long tot = ms / 1000;
        int h = (int)(tot / 3600), m = (int)((tot / 60) % 60), s = (int)(tot % 60);
        if (hundredths)
        {
            int cs = (int)((ms % 1000) / 10);
            return h > 0 ? Fmt(L"%d:%02d:%02d.%02d", h, m, s, cs) : Fmt(L"%02d:%02d.%02d", m, s, cs);
        }
        return h > 0 ? Fmt(L"%d:%02d:%02d", h, m, s) : Fmt(L"%02d:%02d.%d", m, s, (int)((ms % 1000) / 100));
    }

    static std::wstring FmtDuration(long long ms)
    { // "1 h 5 min 30 s"
        long long tot = ms / 1000;
        int h = (int)(tot / 3600), m = (int)((tot / 60) % 60), s = (int)(tot % 60);
        std::wstring o;
        if (h)
            o += Fmt(L"%d h ", h);
        if (m)
            o += Fmt(L"%d min ", m);
        if (s || o.empty())
            o += Fmt(L"%d s", s);
        while (!o.empty() && o.back() == L' ')
            o.pop_back();
        return o;
    }

    // Time of day honouring the mod-wide 12 h / 24 h setting.
    static std::wstring FmtTimeOfDay(int hh, int mm)
    {
        SYSTEMTIME st{};
        st.wYear = 2020;
        st.wMonth = 1;
        st.wDay = 1;
        st.wHour = (WORD)hh;
        st.wMinute = (WORD)mm;
        wchar_t b[48] = {};
        if (!GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, g_set.Use24() ? L"HH:mm" : L"h:mm tt", b, 48))
            return Fmt(L"%02d:%02d", hh, mm);
        return b;
    }

    // Same with seconds (the optional clock at the top of the Calendar page).
    static std::wstring FmtTimeSec(const SYSTEMTIME &t)
    {
        wchar_t b[48] = {};
        if (!GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &t, g_set.Use24() ? L"HH:mm:ss" : L"h:mm:ss tt", b, 48))
            return Fmt(L"%02d:%02d:%02d", t.wHour, t.wMinute, t.wSecond);
        return b;
    }

    // ---- data -------------------------------------------------------------------
    struct TimerItem
    {
        int id = 0;
        std::wstring name;
        long long totalMs = 0;
        bool running = false;
        ULONGLONG endMono = 0;
        long long remainMs = 0; // valid while paused
        long long seq = 0;      // last start/resume order (preview shows highest)
    };

    struct AlarmItem
    {
        int id = 0;
        int hh = 7, mm = 0;
        unsigned days = 0; // bit i = weekday i (Sun=0); 0 = once
        bool enabled = true;
        std::wstring label;
        int snoozeMin = 10;
        int sound = kDefaultAlarmSound;
        long long nextFire = 0; // wall ms; 0 = none
        bool ringing = false;
    };

    struct PresetItem
    {
        std::wstring name;
        long long secs = 0;
    };

    struct RingEvent
    {
        bool isAlarm = false;
        int id = 0;
        std::wstring title, sub;
        int snoozeMin = 10;
        int sound = kTimerSound;
        std::wstring name; // a timer's own name (empty when it had none), for the +1 / +5 minute buttons of its popup
    };

    // An alarm or timer that came due while the device (or WinKlok) was off or asleep.
    struct MissedItem
    {
        bool isAlarm = false;
        std::wstring title;
        long long whenWall = 0; // when it was due
        long long totalMs = 0;  // timers: the set duration
        int count = 1;          // alarms that repeated while away
    };

    struct TimerView
    {
        int id;
        std::wstring name;
        long long totalMs, remainMs, endWall;
        bool running;
    };
    struct PanelSnap
    {
        long long swMs = 0;
        bool swRunning = false;
        std::vector<long long> laps;
        std::vector<TimerView> timers;
        std::vector<AlarmItem> alarms;
        std::vector<PresetItem> presets;
    };
    struct PreviewSnap
    {
        bool swOn = false, swRun = false;
        std::wstring swText;
        bool tmOn = false, tmRun = false;
        std::wstring tmName, tmText;
    };

    struct Engine
    {
        std::mutex m;
        bool swRunning = false;
        ULONGLONG swStart = 0;
        long long swAccum = 0;
        std::vector<long long> laps;
        std::vector<TimerItem> timers;
        std::vector<AlarmItem> alarms;
        std::vector<PresetItem> presets;
        int nextId = 1;
        long long seqCounter = 0;
        std::vector<MissedItem> missed; // collected at load / tick, shown once by the UI as one popup
        ULONGLONG lastBeat = 0;

        long long SwElapsedL(ULONGLONG now) const
        {
            return swAccum + (swRunning ? (long long)(now - swStart) : 0LL);
        }
        static long long RemainL(const TimerItem &t, ULONGLONG now)
        {
            if (!t.running)
                return t.remainMs;
            return now >= t.endMono ? 0LL : (long long)(t.endMono - now);
        }
        const TimerItem *PreviewTimerL() const
        {
            const TimerItem *best = nullptr;
            for (auto &t : timers)
                if (!best || t.seq > best->seq)
                    best = &t;
            return best;
        }

        // ---------------- persistence ----------------
        void SaveL()
        {
            ULONGLONG now = MonoMs();
            std::wstring o = L"v1\n";
            o += L"T|" + std::to_wstring(WallMs()) + L"\n";
            o += L"SW|" + std::to_wstring(SwElapsedL(now)) + L"|" + (swRunning ? L"1" : L"0") + L"\n";
            for (long long l : laps)
                o += L"LAP|" + std::to_wstring(l) + L"\n";
            for (auto &t : timers)
                o += L"TM|" + std::to_wstring(t.id) + L"|" + Esc(t.name) + L"|" + std::to_wstring(t.totalMs) + L"|" +
                     (t.running ? L"1" : L"0") + L"|" + std::to_wstring(RemainL(t, now)) + L"|" + std::to_wstring(t.seq) + L"\n";
            for (auto &p : presets)
                o += L"TP|" + Esc(p.name) + L"|" + std::to_wstring(p.secs) + L"\n";
            for (auto &a : alarms)
                o += L"AL|" + std::to_wstring(a.id) + L"|" + std::to_wstring(a.hh) + L"|" + std::to_wstring(a.mm) + L"|" +
                     std::to_wstring(a.days) + L"|" + (a.enabled ? L"1" : L"0") + L"|" + Esc(a.label) + L"|" +
                     std::to_wstring(a.snoozeMin) + L"|" + std::to_wstring(a.sound) + L"\n";
            std::replace(o.begin(), o.end(), L'\n', L';'); // fields are escaped, so every '\n' left is a separator
            Wh_SetStringValue(L"state", o.c_str());
        }

        void Load()
        {
            std::lock_guard<std::mutex> g(m);
            std::vector<wchar_t> buf(32768);
            size_t n = Wh_GetStringValue(L"state", buf.data(), buf.size());
            if (n == 0 || n >= buf.size())
            {
                SeedPresetsL();
                return;
            }
            auto lines = SplitRecords(std::wstring(buf.data(), n));
            if (lines.empty() || lines[0] != L"v1")
            {
                SeedPresetsL();
                return;
            }

            ULONGLONG now = MonoMs();
            long long wall = WallMs(), delta = 0, savedWall = wall, elapsedRaw = 0, refWall = 0;
            int maxId = 0;
            { // "alive" is a heartbeat written once a minute while something is armed
                wchar_t b[32] = {};
                const size_t bn = Wh_GetStringValue(L"alive", b, 32);
                refWall = bn > 0 && bn < 32 ? ToLL(std::wstring(b, bn), 0) : 0;
            }
            for (size_t i = 1; i < lines.size(); ++i)
            {
                auto f = Split(lines[i], L'|');
                if (f.empty())
                    continue;
                if (f[0] == L"T" && f.size() >= 2)
                {
                    savedWall = ToLL(f[1], wall);
                    elapsedRaw = std::max(0LL, wall - savedWall);
                    refWall = std::min(wall, std::max(refWall, savedWall)); // last moment WinKlok is known to have been running
                    delta = wall - savedWall;
                    if (delta < 0 || delta > 7LL * 24 * 3600 * 1000)
                        delta = 0;
                }
                else if (f[0] == L"SW" && f.size() >= 3)
                {
                    swAccum = std::max(0LL, ToLL(f[1]));
                    swRunning = f[2] == L"1";
                    if (swRunning)
                    {
                        swAccum += delta;
                        swStart = now;
                    }
                }
                else if (f[0] == L"LAP" && f.size() >= 2)
                {
                    if (laps.size() < 200)
                        laps.push_back(ToLL(f[1]));
                }
                else if (f[0] == L"TM" && f.size() >= 7 && timers.size() < 50)
                {
                    TimerItem t;
                    t.id = (int)ToLL(f[1]);
                    t.name = ClampName(Unesc(f[2]));
                    t.totalMs = std::max(1000LL, ToLL(f[3]));
                    t.running = f[4] == L"1";
                    t.remainMs = std::max(0LL, ToLL(f[5]));
                    t.seq = ToLL(f[6]);
                    maxId = std::max(maxId, t.id);
                    if (t.running && t.remainMs <= elapsedRaw)
                    { // it ended while the device was off: report it, never ring it
                        MissedItem mi;
                        mi.title = t.name.empty() ? L"Timer" : t.name;
                        mi.whenWall = savedWall + t.remainMs;
                        mi.totalMs = t.totalMs;
                        missed.push_back(mi);
                        continue;
                    }
                    t.endMono = t.running ? now + (ULONGLONG)std::max(0LL, t.remainMs - elapsedRaw) : 0;
                    seqCounter = std::max(seqCounter, t.seq);
                    timers.push_back(t);
                }
                else if (f[0] == L"TP" && f.size() >= 3 && presets.size() < 40)
                {
                    presets.push_back({ClampName(Unesc(f[1])), std::max(1LL, ToLL(f[2]))});
                }
                else if (f[0] == L"AL" && f.size() >= 8 && alarms.size() < 40)
                {
                    AlarmItem a;
                    a.id = (int)ToLL(f[1]);
                    a.hh = (int)std::min(23LL, std::max(0LL, ToLL(f[2])));
                    a.mm = (int)std::min(59LL, std::max(0LL, ToLL(f[3])));
                    a.days = (unsigned)(ToLL(f[4]) & 0x7F);
                    a.enabled = f[5] == L"1";
                    a.label = ClampName(Unesc(f[6]));
                    a.snoozeMin = (int)std::min(60LL, std::max(1LL, ToLL(f[7], 10)));
                    a.sound = f.size() >= 9 ? (int)std::min((long long)kSoundCount - 1, std::max(0LL, ToLL(f[8], kDefaultAlarmSound)))
                                            : kDefaultAlarmSound;
                    if (a.enabled && refWall > 0)
                    { // any occurrence between the last known running moment and now was missed
                        const long long first = NextFire(a.hh, a.mm, a.days, refWall);
                        if (first > 0 && first <= wall)
                        {
                            long long last = first;
                            int cnt = 1;
                            if (a.days != 0)
                                for (int k = 0; k < 400; ++k)
                                {
                                    const long long nx = NextFire(a.hh, a.mm, a.days, last);
                                    if (nx <= 0 || nx > wall)
                                        break;
                                    last = nx;
                                    ++cnt;
                                }
                            MissedItem mi;
                            mi.isAlarm = true;
                            mi.title = a.label.empty() ? L"Alarm" : a.label;
                            mi.whenWall = last;
                            mi.count = cnt;
                            missed.push_back(mi);
                            if (a.days == 0)
                                a.enabled = false; // a one-time alarm has had its day
                        }
                    }
                    a.nextFire = a.enabled ? NextFire(a.hh, a.mm, a.days, wall) : 0;
                    maxId = std::max(maxId, a.id);
                    alarms.push_back(a);
                }
            }
            nextId = maxId + 1;
            if (presets.empty())
                SeedPresetsL();
            if (!missed.empty())
                SaveL(); // the missed items are consumed: do not report them again after another reload
        }

        void SeedPresetsL()
        {
            presets.push_back({L"1 min", 60});
            presets.push_back({L"5 min", 300});
            presets.push_back({L"10 min", 600});
            presets.push_back({L"25 min", 1500});
        }

        // ---------------- stopwatch ----------------
        void SwToggle()
        {
            std::lock_guard<std::mutex> g(m);
            ULONGLONG now = MonoMs();
            if (swRunning)
            {
                swAccum = SwElapsedL(now);
                swRunning = false;
            }
            else
            {
                swStart = now;
                swRunning = true;
            }
            SaveL();
        }
        void SwReset()
        {
            std::lock_guard<std::mutex> g(m);
            swRunning = false;
            swAccum = 0;
            swStart = 0;
            laps.clear();
            SaveL();
        }
        void SwLap()
        {
            std::lock_guard<std::mutex> g(m);
            if (!swRunning)
                return;
            if (laps.size() < 200)
                laps.push_back(SwElapsedL(MonoMs()));
            SaveL();
        }

        // ---------------- timers ----------------
        int TimerStart(const std::wstring &name, long long totalMs)
        {
            std::lock_guard<std::mutex> g(m);
            if (totalMs < 1000 || timers.size() >= 50)
                return 0;
            totalMs = std::min(totalMs, 99LL * 3600 * 1000 + 59 * 60000 + 59000);
            TimerItem t;
            t.id = nextId++;
            t.name = ClampName(name);
            t.totalMs = totalMs;
            t.running = true;
            t.endMono = MonoMs() + (ULONGLONG)totalMs;
            t.remainMs = totalMs;
            t.seq = ++seqCounter;
            timers.push_back(t);
            SaveL();
            return t.id;
        }
        void TimerToggle(int id)
        {
            std::lock_guard<std::mutex> g(m);
            ULONGLONG now = MonoMs();
            for (auto &t : timers)
                if (t.id == id)
                {
                    if (t.running)
                    {
                        t.remainMs = RemainL(t, now);
                        t.running = false;
                    }
                    else
                    {
                        t.endMono = now + (ULONGLONG)t.remainMs;
                        t.running = true;
                    }
                    t.seq = ++seqCounter;
                    break;
                }
            SaveL();
        }
        void TimerCancel(int id)
        {
            std::lock_guard<std::mutex> g(m);
            for (size_t i = 0; i < timers.size(); ++i)
                if (timers[i].id == id)
                {
                    timers.erase(timers.begin() + i);
                    break;
                }
            SaveL();
        }

        // ---------------- backup / restore (alarms and timer presets, in the same line format as the saved state) ----------------
        std::wstring BackupLines()
        {
            std::lock_guard<std::mutex> g(m);
            std::wstring o;
            for (auto &p : presets)
                o += L"TP|" + Esc(p.name) + L"|" + std::to_wstring(p.secs) + L"\n";
            for (auto &a : alarms)
                o += L"AL|" + std::to_wstring(a.id) + L"|" + std::to_wstring(a.hh) + L"|" + std::to_wstring(a.mm) + L"|" +
                     std::to_wstring(a.days) + L"|" + (a.enabled ? L"1" : L"0") + L"|" + Esc(a.label) + L"|" +
                     std::to_wstring(a.snoozeMin) + L"|" + std::to_wstring(a.sound) + L"\n";
            return o;
        }
        void RestoreLines(const std::vector<std::wstring> &lines)
        {
            std::lock_guard<std::mutex> g(m);
            presets.clear();
            alarms.clear();
            const long long wall = WallMs();
            int maxId = 0;
            for (const std::wstring &ln : lines)
            {
                auto f = Split(ln, L'|');
                if (f.size() >= 3 && f[0] == L"TP" && presets.size() < 40)
                    presets.push_back({ClampName(Unesc(f[1])), std::max(1LL, ToLL(f[2]))});
                else if (f.size() >= 9 && f[0] == L"AL" && alarms.size() < 40)
                {
                    AlarmItem a;
                    a.id = (int)ToLL(f[1]);
                    a.hh = (int)std::min(23LL, std::max(0LL, ToLL(f[2])));
                    a.mm = (int)std::min(59LL, std::max(0LL, ToLL(f[3])));
                    a.days = (unsigned)(ToLL(f[4]) & 0x7F);
                    a.enabled = f[5] == L"1";
                    a.label = ClampName(Unesc(f[6]));
                    a.snoozeMin = (int)std::min(60LL, std::max(1LL, ToLL(f[7], 10)));
                    a.sound = (int)std::min((long long)kSoundCount - 1, std::max(0LL, ToLL(f[8], kDefaultAlarmSound)));
                    a.nextFire = a.enabled ? NextFire(a.hh, a.mm, a.days, wall) : 0;
                    maxId = std::max(maxId, a.id);
                    alarms.push_back(a);
                }
            }
            nextId = std::max(nextId, maxId + 1);
            if (presets.empty())
                SeedPresetsL();
            SaveL();
        }

        // ---------------- alarms ----------------
        int AlarmSave(AlarmItem a)
        {
            std::lock_guard<std::mutex> g(m);
            a.label = ClampName(a.label);
            a.hh = std::min(23, std::max(0, a.hh));
            a.mm = std::min(59, std::max(0, a.mm));
            a.days &= 0x7F;
            a.snoozeMin = std::min(60, std::max(1, a.snoozeMin));
            a.sound = std::min(kSoundCount - 1, std::max(0, a.sound));
            a.ringing = false;
            a.nextFire = a.enabled ? NextFire(a.hh, a.mm, a.days, WallMs()) : 0;
            if (a.id == 0)
            {
                if (alarms.size() >= 40)
                    return 0;
                a.id = nextId++;
                alarms.push_back(a);
            }
            else
            {
                bool found = false;
                for (auto &x : alarms)
                    if (x.id == a.id)
                    {
                        bool r = x.ringing;
                        x = a;
                        x.ringing = r;
                        found = true;
                        break;
                    }
                if (!found)
                {
                    a.id = nextId++;
                    alarms.push_back(a);
                }
            }
            std::sort(alarms.begin(), alarms.end(), [](const AlarmItem &l, const AlarmItem &r)
                      { return l.hh != r.hh ? l.hh < r.hh : l.mm < r.mm; });
            SaveL();
            return a.id;
        }
        void AlarmDelete(int id)
        {
            std::lock_guard<std::mutex> g(m);
            for (size_t i = 0; i < alarms.size(); ++i)
                if (alarms[i].id == id)
                {
                    alarms.erase(alarms.begin() + i);
                    break;
                }
            SaveL();
        }
        void AlarmSetEnabled(int id, bool on)
        {
            std::lock_guard<std::mutex> g(m);
            for (auto &a : alarms)
                if (a.id == id)
                {
                    a.enabled = on;
                    a.ringing = false;
                    a.nextFire = on ? NextFire(a.hh, a.mm, a.days, WallMs()) : 0;
                }
            SaveL();
        }
        void AlarmDismiss(int id)
        {
            std::lock_guard<std::mutex> g(m);
            for (auto &a : alarms)
                if (a.id == id)
                {
                    a.ringing = false;
                    if (a.days == 0)
                    {
                        a.enabled = false;
                        a.nextFire = 0;
                    }
                    else
                        a.nextFire = NextFire(a.hh, a.mm, a.days, WallMs());
                }
            SaveL();
        }
        void AlarmSnooze(int id)
        {
            std::lock_guard<std::mutex> g(m);
            for (auto &a : alarms)
                if (a.id == id)
                {
                    a.ringing = false;
                    a.enabled = true;
                    a.nextFire = WallMs() + (long long)a.snoozeMin * 60000LL;
                }
            SaveL();
        }
        void RescheduleAfterTimeChange()
        {
            std::lock_guard<std::mutex> g(m);
            long long wall = WallMs();
            for (auto &a : alarms)
                if (a.enabled && !a.ringing)
                    a.nextFire = NextFire(a.hh, a.mm, a.days, wall);
            SaveL();
        }

        // ---------------- presets ----------------
        void PresetAdd(const std::wstring &name, long long secs)
        {
            std::lock_guard<std::mutex> g(m);
            if (secs < 1 || presets.size() >= 40)
                return;
            presets.push_back({name.empty() ? FmtDuration(secs * 1000) : ClampName(name), secs});
            SaveL();
        }
        void PresetDelete(size_t idx)
        {
            std::lock_guard<std::mutex> g(m);
            if (idx < presets.size())
                presets.erase(presets.begin() + idx);
            SaveL();
        }

        // ---------------- tick / snapshots ----------------
        std::vector<RingEvent> Tick()
        {
            std::vector<RingEvent> ev;
            std::lock_guard<std::mutex> g(m);
            ULONGLONG now = MonoMs();
            long long wall = WallMs();
            bool dirty = false;
            for (size_t i = 0; i < timers.size();)
            {
                TimerItem &t = timers[i];
                if (t.running && now >= t.endMono && now - t.endMono > 90000)
                { // woke from sleep long after it ended: report, do not ring
                    MissedItem mi;
                    mi.title = t.name.empty() ? L"Timer" : t.name;
                    mi.whenWall = wall - (long long)(now - t.endMono);
                    mi.totalMs = t.totalMs;
                    missed.push_back(mi);
                    timers.erase(timers.begin() + i);
                    dirty = true;
                }
                else if (t.running && now >= t.endMono)
                {
                    RingEvent e;
                    e.id = t.id;
                    e.title = t.name.empty() ? L"Timer" : t.name;
                    e.name = t.name;
                    e.sub = L"Time's up  (" + FmtDuration(t.totalMs) + L")";
                    e.sound = g_set.timerSound.load();
                    ev.push_back(e);
                    timers.erase(timers.begin() + i);
                    dirty = true;
                }
                else
                    ++i;
            }
            for (auto &a : alarms)
            {
                if (!a.enabled || a.ringing || a.nextFire <= 0 || wall < a.nextFire)
                    continue;
                if (wall - a.nextFire > 90LL * 1000)
                { // due while the device slept (or the clock jumped): report it, do not ring it late
                    MissedItem mi;
                    mi.isAlarm = true;
                    mi.title = a.label.empty() ? L"Alarm" : a.label;
                    mi.whenWall = a.nextFire;
                    missed.push_back(mi);
                    if (a.days == 0)
                    {
                        a.enabled = false;
                        a.nextFire = 0;
                    }
                    else
                        a.nextFire = NextFire(a.hh, a.mm, a.days, wall);
                    dirty = true;
                    continue;
                }
                a.ringing = true;
                RingEvent e;
                e.isAlarm = true;
                e.id = a.id;
                e.title = a.label.empty() ? L"Alarm" : a.label;
                e.sub = FmtTimeOfDay(a.hh, a.mm);
                e.snoozeMin = a.snoozeMin;
                e.sound = a.sound;
                ev.push_back(e);
                dirty = true;
            }
            if (dirty)
                SaveL();
            if (lastBeat == 0 || now - lastBeat >= 60000)
            { // heartbeat: lets the next start tell how long WinKlok was not running
                lastBeat = now;
                bool armed = false;
                for (auto &t : timers)
                    armed |= t.running;
                for (auto &a : alarms)
                    armed |= a.enabled;
                if (armed)
                {
                    const std::wstring w = std::to_wstring(wall);
                    Wh_SetStringValue(L"alive", w.c_str());
                }
            }
            return ev;
        }

        // Milliseconds until the next running timer ends or the next enabled alarm fires; -1 when nothing is armed.
        long long MsUntilNextDue()
        {
            std::lock_guard<std::mutex> g(m);
            const ULONGLONG now = MonoMs();
            const long long wall = WallMs();
            long long best = -1;
            auto consider = [&](long long d)
            {
                if (d < 0)
                    d = 0;
                if (best < 0 || d < best)
                    best = d;
            };
            for (auto &t : timers)
                if (t.running)
                    consider(t.endMono > now ? (long long)(t.endMono - now) : 0);
            for (auto &a : alarms)
                if (a.enabled && !a.ringing && a.nextFire > 0)
                    consider(a.nextFire - wall);
            return best;
        }

        std::vector<MissedItem> TakeMissed()
        {
            std::lock_guard<std::mutex> g(m);
            std::vector<MissedItem> v;
            v.swap(missed);
            std::sort(v.begin(), v.end(), [](const MissedItem &a, const MissedItem &b)
                      { return a.whenWall < b.whenWall; });
            return v;
        }

        PanelSnap Snapshot()
        {
            PanelSnap s;
            std::lock_guard<std::mutex> g(m);
            ULONGLONG now = MonoMs();
            long long wall = WallMs();
            s.swMs = SwElapsedL(now);
            s.swRunning = swRunning;
            s.laps = laps;
            for (auto &t : timers)
            {
                long long r = RemainL(t, now);
                s.timers.push_back({t.id, t.name, t.totalMs, r, t.running ? wall + r : 0, t.running});
            }
            s.alarms = alarms;
            s.presets = presets;
            return s;
        }

        PreviewSnap Preview()
        {
            PreviewSnap p;
            std::lock_guard<std::mutex> g(m);
            ULONGLONG now = MonoMs();
            long long sw = SwElapsedL(now);
            p.swOn = swRunning || sw > 0;
            p.swRun = swRunning;
            if (p.swOn)
                p.swText = FmtStopwatch(sw, false);
            if (const TimerItem *best = PreviewTimerL())
            {
                p.tmOn = true;
                p.tmRun = best->running;
                p.tmName = best->name.empty() ? L"Timer" : best->name;
                p.tmText = FmtClock((RemainL(*best, now) + 999) / 1000 * 1000); // reads 00:00 only at the very end
            }
            return p;
        }

        // id of the timer currently shown in the taskbar preview
        int PreviewTimerId()
        {
            std::lock_guard<std::mutex> g(m);
            const TimerItem *best = PreviewTimerL();
            return best ? best->id : 0;
        }
    };

    static Engine g_eng;

} // namespace td

// ============================================================================
//  FORWARD DECLARATIONS of the panel / alert UI (defined further down)
// ============================================================================
namespace ui
{
    bool Start(); // start the UI thread (panel + alerts)
    void Stop();  // stop it and wait
    void RequestTogglePanel(bool noActivate);
    void NotifyTaskbarClockPress();
    void RequestToggleNotifications(); // the taskbar bell: toggle the notification panel
} // namespace ui

// ============================================================================
//  TASKBAR SIDE: finds each taskbar clock, injects preview + click interception
// ============================================================================
namespace tb
{

    namespace wf = winrt::Windows::Foundation;
    namespace wux = winrt::Windows::UI::Xaml;
    namespace wuxc = winrt::Windows::UI::Xaml::Controls;
    namespace wuxm = winrt::Windows::UI::Xaml::Media;
    namespace wuxi = winrt::Windows::UI::Xaml::Input;

    enum : UINT
    {
        WM_TD_CLEANUP = WM_APP + 1,
        WM_TD_REFRESH = WM_APP + 2
    };
    static const wchar_t kMsgClass[] = L"WinklokTaskbarMsgWnd";

    // With an auto-hidden taskbar, the bar stays on screen for as long as it is the foreground window. A click on one of
    // WinKlok's taskbar controls (the preview buttons, the bell, the clock) activates the taskbar like any click on it,
    // and nothing gives the foreground back, so the bar would never slide away again. After such a click, once the pointer
    // has left the bar, the foreground is handed to the window that was in front before (OnTick -> ReleaseTaskbarFocus).
    static std::atomic<ULONGLONG> g_tbInteractAt{0}; // GetTickCount64() of the last click on a WinKlok taskbar control

    struct Entry
    {
        DWORD tid = 0;
        wux::FrameworkElement clock{nullptr}; // SystemTray.DateTimeIconContent
        wuxc::Panel grid{nullptr};            // its ContainerGrid
        wux::FrameworkElement overlay{nullptr};
        wuxc::StackPanel host{nullptr}, previewStack{nullptr};
        wuxc::Viewbox scale{nullptr}; // scales the whole preview to the native clock height
        wuxc::Grid swBlock{nullptr}, tmBlock{nullptr}, swCompact{nullptr}, tmCompact{nullptr};
        wuxc::Border bell{nullptr};
        wux::FrameworkElement bellR{nullptr}; // the bell when it sits right of the date and time (its own element)
        wuxc::TextBlock bellRGlyph{nullptr};
        wuxc::TextBlock swLabel{nullptr}, swTime{nullptr}, swGlyph{nullptr}, tmLabel{nullptr}, tmTime{nullptr}, tmGlyph{nullptr};
        wuxc::TextBlock swCTime{nullptr}, swCGlyph{nullptr}, tmCTime{nullptr}, tmCGlyph{nullptr};
        std::vector<wuxc::TextBlock> allText;
        std::vector<std::function<void()>> revokers;
        std::vector<std::pair<wux::FrameworkElement, wux::Thickness>> shifted;
        std::vector<std::pair<wux::FrameworkElement, wux::Visibility>> bells;
        wux::FrameworkElement bellLeaf{nullptr};
        ULONGLONG bellNextSearchMs = 0, bellDeepMs = 0, bellBackoffMs = 250;
        // Every tooltip attached to the native clock (and its ancestors) is removed and remembered here.
        std::vector<std::pair<wux::DependencyObject, wf::IInspectable>> tooltips;
        bool injected = false, bellHidden = false, seenLoaded = false;
        int injectFailures = 0, layoutKey = -1, badgeShown = -1;
        // Time stamps (ms, GetTickCount64) so the periodic jobs keep their cadence whatever the tick interval is.
        ULONGLONG unloadedSinceMs = 0, lastTipMs = 0, lastMeasureMs = 0, lastBrushMs = 0;
        double shift = 0, nativeH = 0, nativeDy = 0;

        void ClearUi()
        {
            overlay = nullptr;
            host = nullptr;
            previewStack = nullptr;
            scale = nullptr;
            swBlock = nullptr;
            tmBlock = nullptr;
            swCompact = nullptr;
            tmCompact = nullptr;
            bell = nullptr;
            bellR = nullptr;
            bellRGlyph = nullptr;
            swLabel = nullptr;
            swTime = nullptr;
            swGlyph = nullptr;
            tmLabel = nullptr;
            tmTime = nullptr;
            tmGlyph = nullptr;
            swCTime = nullptr;
            swCGlyph = nullptr;
            tmCTime = nullptr;
            tmCGlyph = nullptr;
            allText.clear();
            grid = nullptr;
            injected = false;
            layoutKey = -1;
            badgeShown = -1;
            nativeH = nativeDy = 0;
        }
    };

    // XAML objects must never be destroyed off the UI thread / at process exit.
    [[clang::no_destroy]] static std::optional<
        std::vector<std::shared_ptr<Entry>>> g_entries{std::in_place};
    static std::mutex g_entMtx;
    static std::map<DWORD, HWND> g_msgWnds;
    static std::map<DWORD, UINT> g_msgTickMs; // current timer interval of each message window
    static std::mutex g_msgMtx;
    static bool g_msgClassRegistered = false;

    // ---- helpers ---------------------------------------------------------------
    static bool StartsWith(const winrt::hstring &s, const wchar_t *p)
    {
        size_t n = wcslen(p);
        return s.size() >= n && wcsncmp(s.c_str(), p, n) == 0;
    }

    static bool ContainsNoCase(const wchar_t *hay, const wchar_t *needle)
    {
        if (!hay || !needle)
            return false;
        std::wstring h(hay), n(needle);
        std::transform(h.begin(), h.end(), h.begin(), ::towlower);
        std::transform(n.begin(), n.end(), n.begin(), ::towlower);
        return h.find(n) != std::wstring::npos;
    }

    template <class F>
    static bool WalkVisual(wux::DependencyObject const &root, F &&fn, int depth = 0, int maxDepth = 40)
    {
        if (!root || depth > maxDepth)
            return false;
        if (fn(root, depth))
            return true;
        int n = wuxm::VisualTreeHelper::GetChildrenCount(root);
        for (int i = 0; i < n; ++i)
            if (WalkVisual(wuxm::VisualTreeHelper::GetChild(root, i), fn, depth + 1, maxDepth))
                return true;
        return false;
    }

    // Find the native taskbar content element by its stable XAML class name.
    static wux::FrameworkElement FindVisualByClass(wux::DependencyObject const &root, const wchar_t *className, int maxDepth = 32)
    {
        wux::FrameworkElement found{nullptr};
        WalkVisual(root, [&](wux::DependencyObject const &o, int)
                   {
            auto fe = o.try_as<wux::FrameworkElement>();
            if (!fe)
                return false;
            try
            {
                if (winrt::get_class_name(fe) == className)
                {
                    found = fe;
                    return true;
                }
            }
            catch (...)
            {
            }
            return false; }, 0, maxDepth);
        return found;
    }

    // Find a named/classed element in the native taskbar XAML tree. These stable
    // identifiers are more reliable than localized accessibility labels.
    static wux::FrameworkElement FindVisualByName(wux::DependencyObject const &root, const wchar_t *name, int maxDepth = 32)
    {
        wux::FrameworkElement found{nullptr};
        WalkVisual(root, [&](wux::DependencyObject const &o, int)
                   {
            auto fe = o.try_as<wux::FrameworkElement>();
            if (fe && _wcsicmp(fe.Name().c_str(), name) == 0)
            {
                found = fe;
                return true;
            }
            return false; }, 0, maxDepth);
        return found;
    }

    static wuxm::SolidColorBrush MakeBrush(uint8_t a, uint8_t r, uint8_t g, uint8_t b)
    {
        wuxm::SolidColorBrush br;
        br.Color(winrt::Windows::UI::Color{a, r, g, b});
        return br;
    }

    // ---- tooltips (the hover card) ---------------------------------------------------------
    // Windows re-attaches a tooltip every time the clock text refreshes, so the removal is
    // repeated on every pointer-enter and on a short timer. Originals are kept for restore.
    static void ClearClockTooltips(Entry &en)
    {
        if (!en.clock)
            return;
        auto clear = [&](wux::DependencyObject const &o)
        {
            try
            {
                auto cur = wuxc::ToolTipService::GetToolTip(o);
                if (!cur)
                    return;
                bool known = false;
                for (auto &t : en.tooltips)
                    if (t.first == o)
                    {
                        known = true;
                        break;
                    }
                if (!known)
                    en.tooltips.emplace_back(o, cur);
                if (auto tt = cur.try_as<wuxc::ToolTip>())
                    tt.IsOpen(false);
                wuxc::ToolTipService::SetToolTip(o, nullptr);
            }
            catch (...)
            {
            }
        };
        wux::DependencyObject a = en.clock;
        for (int i = 0; i < 5 && a; ++i)
        {
            clear(a);
            a = wuxm::VisualTreeHelper::GetParent(a);
        }
        WalkVisual(en.clock, [&](wux::DependencyObject const &o, int)
                   { clear(o); return false; }, 0, 32);
    }

    static void RestoreClockTooltips(Entry &en)
    {
        for (auto &tip : en.tooltips)
        {
            try
            {
                wuxc::ToolTipService::SetToolTip(tip.first, tip.second);
            }
            catch (...)
            {
            }
        }
        en.tooltips.clear();
    }

    // ---- brush / layout ----------------------------------------------------------
    static wuxm::Brush NativeForeground(Entry &en)
    {
        wuxm::Brush result{nullptr};
        if (!en.grid)
            return result;
        WalkVisual(en.grid, [&](wux::DependencyObject const &o, int)
                   {
        if (auto t = o.try_as<wuxc::TextBlock>()) {
            if (!StartsWith(t.Name(), L"Winklok") && t.Text().size() > 0) { result = t.Foreground(); return true; }
        }
        return false; }, 0, 12);
        return result;
    }

    static void ApplyBrushes(Entry &en)
    {
        auto fg = NativeForeground(en);
        if (!fg)
            fg = MakeBrush(255, 255, 255, 255);
        for (auto const &t : en.allText)
            if (t)
                t.Foreground(fg);
    }

    static void ShiftNative(Entry &en, double w, double r = 0)
    {
        if (!en.grid)
            return;
        if (w <= 0.5 && r <= 0.5)
        {
            for (auto &p : en.shifted)
            {
                try
                {
                    p.first.Margin(p.second);
                }
                catch (...)
                {
                }
            }
            en.shifted.clear();
            en.shift = 0;
            return;
        }
        auto kids = en.grid.Children();
        for (uint32_t i = 0; i < kids.Size(); ++i)
        {
            auto fe = kids.GetAt(i).try_as<wux::FrameworkElement>();
            if (!fe || StartsWith(fe.Name(), L"Winklok"))
                continue;
            wux::Thickness orig = fe.Margin();
            bool known = false;
            for (auto &p : en.shifted)
                if (p.first == fe)
                {
                    orig = p.second;
                    known = true;
                    break;
                }
            if (!known)
                en.shifted.emplace_back(fe, orig);
            fe.Margin(wux::Thickness{orig.Left + w, orig.Top, orig.Right + r, orig.Bottom});
        }
        en.shift = w;
    }

    // Vertical extent (height + centre offset inside the grid) of the native date/time text.
    static void Remeasure(Entry &en)
    {
        double top = 1e9, bot = -1e9, h = 0, dy = 0, gridH = 0;
        try
        {
            gridH = en.grid.ActualHeight();
            WalkVisual(en.grid, [&](wux::DependencyObject const &o, int)
                       {
            if (auto t = o.try_as<wuxc::TextBlock>()) {
                if (!StartsWith(t.Name(), L"Winklok") && t.Text().size() > 0 && t.ActualHeight() > 0 &&
                    t.Visibility() == wux::Visibility::Visible) {
                    auto pt = t.TransformToVisual(en.grid).TransformPoint(wf::Point{0.f, 0.f});
                    top = std::min(top, (double)pt.Y);
                    bot = std::max(bot, (double)pt.Y + t.ActualHeight());
                }
            }
            return false; }, 0, 12);
        }
        catch (...)
        {
            top = 1e9;
            bot = -1e9;
        }
        if (bot > top)
        {
            h = bot - top;
            if (gridH > 8)
                dy = (top + bot) / 2 - gridH / 2;
        }
        else
        {
            h = 32.0;
        }
        if (gridH > 8)
            h = std::min(h, gridH - 4);
        h = std::max(18.0, h);
        if (std::fabs(dy) > 8)
            dy = 0;
        if (std::fabs(h - en.nativeH) > 0.5 || std::fabs(dy - en.nativeDy) > 0.5)
        {
            en.nativeH = h;
            en.nativeDy = dy;
            en.layoutKey = -1;
        }
    }

    // Find and hide only the native notification glyph, never its parent button.
    static wux::FrameworkElement FindNativeBell(Entry &en, bool deep)
    {
        constexpr const wchar_t *kLeaf = L"SystemTray.TextIconContent";
        try
        {
            wux::DependencyObject cur = en.clock; // the clock lives inside NotificationCenterButton
            for (int i = 0; i < 16 && cur; ++i)
            {
                cur = wuxm::VisualTreeHelper::GetParent(cur);
                if (!cur)
                    break;
                auto fe = cur.try_as<wux::FrameworkElement>();
                if (fe && fe.Name() == L"NotificationCenterButton")
                    return FindVisualByClass(fe, kLeaf, 16);
            }
            if (deep) // rare full search, at most every 30 s
                if (auto xr = en.clock.XamlRoot())
                    if (auto btn = FindVisualByName(xr.Content(), L"NotificationCenterButton", 64))
                        return FindVisualByClass(btn, kLeaf, 64);
        }
        catch (...)
        {
        }
        return nullptr;
    }

    static void ApplyBell(Entry &en)
    {
        if (!WkActive())
            return;
        const ULONGLONG now = GetTickCount64();
        bool attached = false;
        if (en.bellLeaf)
            try
            {
                attached = (bool)wuxm::VisualTreeHelper::GetParent(en.bellLeaf);
            }
            catch (...)
            {
            }
        if (!attached)
        {
            if (en.bellLeaf)
            {
                en.bellLeaf = nullptr;
                en.bellBackoffMs = 250;
                en.bellNextSearchMs = 0;
            } // taskbar rebuilt: look again at once
            en.bellHidden = false;
            if (now < en.bellNextSearchMs)
                return;
            const bool deep = now >= en.bellDeepMs;
            if (deep)
                en.bellDeepMs = now + 30000;
            en.bellLeaf = FindNativeBell(en, deep);
            if (!en.bellLeaf)
            {
                en.bellNextSearchMs = now + en.bellBackoffMs;
                en.bellBackoffMs = std::min<ULONGLONG>(en.bellBackoffMs * 2, 2000);
                return;
            }
            const auto orig = en.bellLeaf.Visibility();
            if (en.bells.empty() || orig != wux::Visibility::Collapsed)
            {
                en.bells.clear();
                en.bells.emplace_back(en.bellLeaf, orig);
                if (td::g_set.bellUnset.load())
                {
                    td::g_set.bellUnset = false;
                    td::g_set.showBell = orig == wux::Visibility::Visible ? 1 : 0;
                    td::g_set.Save();
                }
            }
        }
        try
        {
            if (en.bellLeaf.Visibility() != wux::Visibility::Collapsed)
                en.bellLeaf.Visibility(wux::Visibility::Collapsed);
            en.bellHidden = true;
        }
        catch (...)
        {
            en.bellLeaf = nullptr;
            en.bellHidden = false;
        }
    }

    // ---- click handling ------------------------------------------------------------------
    static bool IsLeft(wf::IInspectable const &sender, wuxi::PointerRoutedEventArgs const &e, bool release)
    {
        try
        {
            auto src = sender.try_as<wux::UIElement>();
            if (!src)
                return false;
            auto props = e.GetCurrentPoint(src).Properties();
            if (release)
                return props.PointerUpdateKind() == winrt::Windows::UI::Input::PointerUpdateKind::LeftButtonReleased;
            return props.IsLeftButtonPressed();
        }
        catch (...)
        {
            return false;
        }
    }

    static void PostRefreshAll();

    static void HookRegion(Entry &en, wux::UIElement const &el)
    {
        Entry *pe = &en; // entries are heap-allocated and outlive their (revoked) handlers
        auto t1 = el.PointerPressed([](wf::IInspectable const &s, wuxi::PointerRoutedEventArgs const &e)
                                    {
        if (!WkActive() || !IsLeft(s, e, false)) return;
        g_tbInteractAt = GetTickCount64();
        // Notify the panel before Windows deactivates it, so the focus-loss handler
        // cannot hide it before the clock-toggle message arrives.
        ui::NotifyTaskbarClockPress();
        e.Handled(true); });
        auto t2 = el.PointerReleased([](wf::IInspectable const &s, wuxi::PointerRoutedEventArgs const &e)
                                     {
                                         if (!WkActive() || !IsLeft(s, e, true))
                                             return;
                                         e.Handled(true);
                                         ui::RequestTogglePanel(false); // the single activation path
                                     });
        // The native flyout opens from the routed Tapped event: swallow it, but never toggle here.
        auto t3 = el.Tapped([](wf::IInspectable const &, wuxi::TappedRoutedEventArgs const &e)
                            {
        if (WkActive()) e.Handled(true); });
        auto t4 = el.PointerEntered([pe](wf::IInspectable const &, wuxi::PointerRoutedEventArgs const &)
                                    {
                                        if (WkActive())
                                            ClearClockTooltips(*pe); // kill the hover card before it can show
                                    });
        en.revokers.push_back([el, t1, t2, t3, t4]()
                              {
        try { el.PointerPressed(t1); el.PointerReleased(t2); el.Tapped(t3); el.PointerEntered(t4); } catch (...) {} });
    }

    static void HookButton(Entry &en, wux::UIElement const &el, std::function<void()> action, std::function<void()> onPress = nullptr)
    {
        auto t1 = el.PointerPressed([onPress](wf::IInspectable const &, wuxi::PointerRoutedEventArgs const &e)
                                    {
        e.Handled(true);
        g_tbInteractAt = GetTickCount64();
        if (onPress && WkActive()) onPress(); });
        auto t2 = el.PointerReleased([action](wf::IInspectable const &, wuxi::PointerRoutedEventArgs const &e)
                                     {
        e.Handled(true);
        if (!WkActive()) return;
        action();
        PostRefreshAll(); });
        auto t3 = el.Tapped([](wf::IInspectable const &, wuxi::TappedRoutedEventArgs const &e)
                            { e.Handled(true); });
        auto t4 = el.PointerEntered([](wf::IInspectable const &s, wuxi::PointerRoutedEventArgs const &)
                                    {
        if (auto b = s.try_as<wuxc::Border>()) b.Background(MakeBrush(40, 160, 160, 160)); });
        auto t5 = el.PointerExited([](wf::IInspectable const &s, wuxi::PointerRoutedEventArgs const &)
                                   {
        if (auto b = s.try_as<wuxc::Border>()) b.Background(MakeBrush(0, 0, 0, 0)); });
        en.revokers.push_back([el, t1, t2, t3, t4, t5]()
                              {
        try { el.PointerPressed(t1); el.PointerReleased(t2); el.Tapped(t3); el.PointerEntered(t4); el.PointerExited(t5); } catch (...) {} });
    }

    // ---- injection -----------------------------------------------------------------------
    // The preview is authored at a fixed 36-unit height and a Viewbox scales it to the exact
    // height of the native date/time text, so every element stays proportional at any taskbar height.
    static const wchar_t kHostXaml[] = LR"XAML(
<StackPanel xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
            xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
            x:Name="WinklokHost" Grid.RowSpan="99" Grid.ColumnSpan="99"
            Orientation="Horizontal" HorizontalAlignment="Left" VerticalAlignment="Center"
            Background="Transparent" Margin="4,0,2,0" Visibility="Collapsed">
  <Viewbox x:Name="WinklokScale" Stretch="Uniform" VerticalAlignment="Center" Height="32">
    <StackPanel Orientation="Horizontal" Height="36" VerticalAlignment="Center">
      <StackPanel x:Name="WinklokPreviewStack" Orientation="Horizontal" VerticalAlignment="Center" Margin="0,0,6,0">
        <Grid x:Name="WinklokSwBlock" Width="88" Height="36" Visibility="Collapsed">
          <Grid.ColumnDefinitions><ColumnDefinition Width="*"/><ColumnDefinition Width="20"/></Grid.ColumnDefinitions>
          <Grid.RowDefinitions><RowDefinition Height="*"/><RowDefinition Height="*"/></Grid.RowDefinitions>
          <TextBlock x:Name="WinklokSwLabel" Grid.Row="0" Text="Stopwatch" FontSize="10" Opacity="0.75"
                     HorizontalAlignment="Center" VerticalAlignment="Center" TextTrimming="CharacterEllipsis"/>
          <TextBlock x:Name="WinklokSwTime" Grid.Row="1" Text="00:00.0" FontSize="15" FontWeight="SemiBold"
                     TextAlignment="Center" HorizontalAlignment="Stretch" VerticalAlignment="Center"/>
          <StackPanel Grid.Column="1" Grid.RowSpan="2" Orientation="Vertical" HorizontalAlignment="Right" VerticalAlignment="Center">
            <Border x:Name="WinklokSwToggle" Width="20" Height="18" CornerRadius="4" Background="Transparent">
              <TextBlock x:Name="WinklokSwGlyph" FontFamily="Segoe Fluent Icons, Segoe MDL2 Assets" FontSize="9"
                         Text="&#xE768;" HorizontalAlignment="Center" VerticalAlignment="Center"/>
            </Border>
            <Border x:Name="WinklokSwReset" Width="20" Height="18" CornerRadius="4" Background="Transparent">
              <TextBlock x:Name="WinklokSwResetGlyph" FontFamily="Segoe Fluent Icons, Segoe MDL2 Assets" FontSize="9"
                         Text="&#xE777;" HorizontalAlignment="Center" VerticalAlignment="Center"/>
            </Border>
          </StackPanel>
        </Grid>
        <Grid x:Name="WinklokTmBlock" Width="88" Height="36" Visibility="Collapsed">
          <Grid.ColumnDefinitions><ColumnDefinition Width="*"/><ColumnDefinition Width="20"/></Grid.ColumnDefinitions>
          <Grid.RowDefinitions><RowDefinition Height="*"/><RowDefinition Height="*"/></Grid.RowDefinitions>
          <TextBlock x:Name="WinklokTmLabel" Grid.Row="0" Text="Timer" FontSize="10" Opacity="0.75"
                     HorizontalAlignment="Center" VerticalAlignment="Center" TextTrimming="CharacterEllipsis" MaxWidth="66"/>
          <TextBlock x:Name="WinklokTmTime" Grid.Row="1" Text="00:00" FontSize="15" FontWeight="SemiBold"
                     TextAlignment="Center" HorizontalAlignment="Stretch" VerticalAlignment="Center"/>
          <StackPanel Grid.Column="1" Grid.RowSpan="2" Orientation="Vertical" HorizontalAlignment="Right" VerticalAlignment="Center">
            <Border x:Name="WinklokTmToggle" Width="20" Height="18" CornerRadius="4" Background="Transparent">
              <TextBlock x:Name="WinklokTmGlyph" FontFamily="Segoe Fluent Icons, Segoe MDL2 Assets" FontSize="9"
                         Text="&#xE769;" HorizontalAlignment="Center" VerticalAlignment="Center"/>
            </Border>
            <Border x:Name="WinklokTmCancel" Width="20" Height="18" CornerRadius="4" Background="Transparent">
              <TextBlock x:Name="WinklokTmCancelGlyph" FontFamily="Segoe Fluent Icons, Segoe MDL2 Assets" FontSize="9"
                         Text="&#xE711;" HorizontalAlignment="Center" VerticalAlignment="Center"/>
            </Border>
          </StackPanel>
        </Grid>
        <Grid x:Name="WinklokSwCompactBlock" Width="124" Height="18" Visibility="Collapsed">
          <Grid.ColumnDefinitions>
            <ColumnDefinition Width="28"/><ColumnDefinition Width="*"/><ColumnDefinition Width="18"/><ColumnDefinition Width="18"/>
          </Grid.ColumnDefinitions>
          <TextBlock x:Name="WinklokSwTag" Grid.Column="0" Text="SW :" FontSize="10" Opacity="0.8" VerticalAlignment="Center"/>
          <TextBlock x:Name="WinklokSwCompactTime" Grid.Column="1" Text="00:00.0" FontSize="13" FontWeight="SemiBold"
                     TextAlignment="Center" HorizontalAlignment="Stretch" VerticalAlignment="Center"/>
          <Border x:Name="WinklokSwCompactToggle" Grid.Column="2" Width="18" Height="18" CornerRadius="4" Background="Transparent">
            <TextBlock x:Name="WinklokSwCompactGlyph" FontFamily="Segoe Fluent Icons, Segoe MDL2 Assets" FontSize="9"
                       Text="&#xE768;" HorizontalAlignment="Center" VerticalAlignment="Center"/>
          </Border>
          <Border x:Name="WinklokSwCompactReset" Grid.Column="3" Width="18" Height="18" CornerRadius="4" Background="Transparent">
            <TextBlock x:Name="WinklokSwCompactResetGlyph" FontFamily="Segoe Fluent Icons, Segoe MDL2 Assets" FontSize="9"
                       Text="&#xE777;" HorizontalAlignment="Center" VerticalAlignment="Center"/>
          </Border>
        </Grid>
        <Grid x:Name="WinklokTmCompactBlock" Width="124" Height="18" Visibility="Collapsed">
          <Grid.ColumnDefinitions>
            <ColumnDefinition Width="28"/><ColumnDefinition Width="*"/><ColumnDefinition Width="18"/><ColumnDefinition Width="18"/>
          </Grid.ColumnDefinitions>
          <TextBlock x:Name="WinklokTmTag" Grid.Column="0" Text="TI :" FontSize="10" Opacity="0.8" VerticalAlignment="Center"/>
          <TextBlock x:Name="WinklokTmCompactTime" Grid.Column="1" Text="00:00" FontSize="13" FontWeight="SemiBold"
                     TextAlignment="Center" HorizontalAlignment="Stretch" VerticalAlignment="Center"/>
          <Border x:Name="WinklokTmCompactToggle" Grid.Column="2" Width="18" Height="18" CornerRadius="4" Background="Transparent">
            <TextBlock x:Name="WinklokTmCompactGlyph" FontFamily="Segoe Fluent Icons, Segoe MDL2 Assets" FontSize="9"
                       Text="&#xE769;" HorizontalAlignment="Center" VerticalAlignment="Center"/>
          </Border>
          <Border x:Name="WinklokTmCompactCancel" Grid.Column="3" Width="18" Height="18" CornerRadius="4" Background="Transparent">
            <TextBlock x:Name="WinklokTmCompactCancelGlyph" FontFamily="Segoe Fluent Icons, Segoe MDL2 Assets" FontSize="9"
                       Text="&#xE711;" HorizontalAlignment="Center" VerticalAlignment="Center"/>
          </Border>
        </Grid>
      </StackPanel>
      <Border x:Name="WinklokBell" Width="26" Height="36" CornerRadius="5" Background="Transparent"
              VerticalAlignment="Center" Visibility="Collapsed">
        <Grid>
          <TextBlock x:Name="WinklokBellGlyph" FontFamily="Segoe Fluent Icons, Segoe MDL2 Assets" FontSize="15"
                     Text="&#xEA8F;" HorizontalAlignment="Center" VerticalAlignment="Center"/>
          <TextBlock x:Name="WinklokBellBadge" FontSize="9" FontWeight="Bold" Foreground="#FFFF6B6B" Visibility="Collapsed"
                     HorizontalAlignment="Right" VerticalAlignment="Top" Margin="0,4,0,0"/>
        </Grid>
      </Border>
    </StackPanel>
  </Viewbox>
</StackPanel>
)XAML";

    static const wchar_t kOverlayXaml[] = LR"XAML(
<Border xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
        xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
        x:Name="WinklokOverlay" Grid.RowSpan="99" Grid.ColumnSpan="99"
        Background="Transparent" HorizontalAlignment="Stretch" VerticalAlignment="Stretch"/>
)XAML";

    // The bell when it is placed right of the date and time: its own element in the clock grid (right aligned).
    static const wchar_t kBellRXaml[] = LR"XAML(
<Viewbox xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
         xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
         x:Name="WinklokBellRScale" Grid.RowSpan="99" Grid.ColumnSpan="99" Stretch="Uniform" Height="32"
         HorizontalAlignment="Right" VerticalAlignment="Center" Visibility="Collapsed">
  <Border x:Name="WinklokBellRBtn" Width="26" Height="36" CornerRadius="5" Background="Transparent">
    <Grid>
      <TextBlock x:Name="WinklokBellRGlyph" FontFamily="Segoe Fluent Icons, Segoe MDL2 Assets" FontSize="15"
                 Text="&#xEA8F;" HorizontalAlignment="Center" VerticalAlignment="Center"/>
      <TextBlock x:Name="WinklokBellBadge" FontSize="9" FontWeight="Bold" Foreground="#FFFF6B6B" Visibility="Collapsed"
                 HorizontalAlignment="Right" VerticalAlignment="Top" Margin="0,4,0,0"/>
    </Grid>
  </Border>
</Viewbox>
)XAML";

    template <class T>
    static T Named(wux::FrameworkElement const &root, const wchar_t *name)
    {
        return root.FindName(name).as<T>();
    }

    static void RemoveOurChildren(Entry &en)
    {
        if (!en.grid)
            return;
        auto kids = en.grid.Children();
        for (int i = (int)kids.Size() - 1; i >= 0; --i)
        {
            auto fe = kids.GetAt((uint32_t)i).try_as<wux::FrameworkElement>();
            if (fe && StartsWith(fe.Name(), L"Winklok"))
                kids.RemoveAt((uint32_t)i);
        }
    }

    static void OpenWindowsNotifications()
    {
        // The Notification Center protocol opens it without synthesising keystrokes (which other apps' keyboard hooks see,
        // which mix with modifier keys the user is holding and which do nothing when the Win key is disabled or remapped).
        if ((INT_PTR)ShellExecuteW(nullptr, L"open", L"ms-actioncenter:", nullptr, nullptr, SW_SHOWNORMAL) > 32)
            return;
        // Fallback: Windows 11's Win+N shortcut opens Notification Center.
        INPUT keys[4]{};
        keys[0].type = INPUT_KEYBOARD;
        keys[0].ki.wVk = VK_LWIN;
        keys[1].type = INPUT_KEYBOARD;
        keys[1].ki.wVk = L'N';
        keys[2].type = INPUT_KEYBOARD;
        keys[2].ki.wVk = L'N';
        keys[2].ki.dwFlags = KEYEVENTF_KEYUP;
        keys[3].type = INPUT_KEYBOARD;
        keys[3].ki.wVk = VK_LWIN;
        keys[3].ki.dwFlags = KEYEVENTF_KEYUP;
        SendInput(ARRAYSIZE(keys), keys, sizeof(INPUT));
    }

    static bool Inject(Entry &en)
    {
        if (en.injected || !en.clock)
            return en.injected;
        try
        {
            wux::FrameworkElement gridEl{nullptr};
            WalkVisual(en.clock, [&](wux::DependencyObject const &o, int)
                       {
            if (auto fe = o.try_as<wux::FrameworkElement>())
                if (fe.Name() == L"ContainerGrid" && fe.try_as<wuxc::Panel>()) { gridEl = fe; return true; }
            return false; });
            if (!gridEl)
            { // fallback: first Grid below the clock
                WalkVisual(en.clock, [&](wux::DependencyObject const &o, int)
                           {
                if (auto g = o.try_as<wuxc::Grid>()) { gridEl = g; return true; }
                return false; });
                if (gridEl)
                    Wh_Log(L"ContainerGrid not found, using first Grid '%s'", gridEl.Name().c_str());
            }
            if (!gridEl)
            {
                en.injectFailures++;
                return false;
            }
            en.grid = gridEl.as<wuxc::Panel>();
            RemoveOurChildren(en); // leftovers from a previous injection into this same grid

            en.host = wux::Markup::XamlReader::Load(kHostXaml).as<wuxc::StackPanel>();
            en.overlay = wux::Markup::XamlReader::Load(kOverlayXaml).as<wux::FrameworkElement>();

            auto tb = [&](const wchar_t *n)
            { return Named<wuxc::TextBlock>(en.host, n); };
            en.scale = Named<wuxc::Viewbox>(en.host, L"WinklokScale");
            en.previewStack = Named<wuxc::StackPanel>(en.host, L"WinklokPreviewStack");
            en.swBlock = Named<wuxc::Grid>(en.host, L"WinklokSwBlock");
            en.tmBlock = Named<wuxc::Grid>(en.host, L"WinklokTmBlock");
            en.swCompact = Named<wuxc::Grid>(en.host, L"WinklokSwCompactBlock");
            en.tmCompact = Named<wuxc::Grid>(en.host, L"WinklokTmCompactBlock");
            en.bell = Named<wuxc::Border>(en.host, L"WinklokBell");
            en.bellR = wux::Markup::XamlReader::Load(kBellRXaml).as<wux::FrameworkElement>();
            en.bellRGlyph = Named<wuxc::TextBlock>(en.bellR, L"WinklokBellRGlyph");
            en.swLabel = tb(L"WinklokSwLabel");
            en.swTime = tb(L"WinklokSwTime");
            en.swGlyph = tb(L"WinklokSwGlyph");
            en.tmLabel = tb(L"WinklokTmLabel");
            en.tmTime = tb(L"WinklokTmTime");
            en.tmGlyph = tb(L"WinklokTmGlyph");
            en.swCTime = tb(L"WinklokSwCompactTime");
            en.swCGlyph = tb(L"WinklokSwCompactGlyph");
            en.tmCTime = tb(L"WinklokTmCompactTime");
            en.tmCGlyph = tb(L"WinklokTmCompactGlyph");
            en.allText.clear();
            for (const wchar_t *n : {L"WinklokSwLabel", L"WinklokSwTime", L"WinklokSwGlyph", L"WinklokSwResetGlyph",
                                     L"WinklokTmLabel", L"WinklokTmTime", L"WinklokTmGlyph", L"WinklokTmCancelGlyph",
                                     L"WinklokSwTag", L"WinklokSwCompactTime", L"WinklokSwCompactGlyph",
                                     L"WinklokSwCompactResetGlyph", L"WinklokTmTag", L"WinklokTmCompactTime",
                                     L"WinklokTmCompactGlyph", L"WinklokTmCompactCancelGlyph", L"WinklokBellGlyph"})
                en.allText.push_back(tb(n));

            en.allText.push_back(en.bellRGlyph);
            en.grid.Children().Append(en.overlay);
            en.grid.Children().Append(en.host);
            en.grid.Children().Append(en.bellR);

            HookRegion(en, en.overlay);
            HookRegion(en, en.host);
            HookRegion(en, en.clock); // fallback in case a clock child lies outside the overlay's hit area

            auto swToggle = []()
            { td::g_eng.SwToggle(); };
            auto swReset = []()
            { td::g_eng.SwReset(); };
            auto tmToggle = []()
            { if (int id = td::g_eng.PreviewTimerId()) td::g_eng.TimerToggle(id); };
            auto tmCancel = []()
            { if (int id = td::g_eng.PreviewTimerId()) td::g_eng.TimerCancel(id); };
            struct BtnDef
            {
                const wchar_t *name;
                std::function<void()> fn;
            };
            BtnDef defs[] = {
                {L"WinklokSwToggle", swToggle},
                {L"WinklokSwReset", swReset},
                {L"WinklokSwCompactToggle", swToggle},
                {L"WinklokSwCompactReset", swReset},
                {L"WinklokTmToggle", tmToggle},
                {L"WinklokTmCancel", tmCancel},
                {L"WinklokTmCompactToggle", tmToggle},
                {L"WinklokTmCompactCancel", tmCancel},
                {L"WinklokBell", []()
                 { ui::RequestToggleNotifications(); }},
            };
            for (auto &d : defs)
            { // the bell announces its press like the clock does, so the panels' focus-loss handling waits for the toggle
                const bool isBell = wcscmp(d.name, L"WinklokBell") == 0;
                HookButton(en, Named<wux::UIElement>(en.host, d.name), d.fn,
                           isBell ? std::function<void()>([]()
                                                          { ui::NotifyTaskbarClockPress(); })
                                  : nullptr);
            }

            HookButton(en, Named<wux::UIElement>(en.bellR, L"WinklokBellRBtn"), []()
                       { ui::RequestToggleNotifications(); }, []()
                       { ui::NotifyTaskbarClockPress(); });
            en.layoutKey = -1;
            en.lastBrushMs = GetTickCount64();
            ClearClockTooltips(en);
            en.injected = true;
            en.injectFailures = 0;
            Wh_Log(L"injected into a taskbar clock");
            return true;
        }
        catch (winrt::hresult_error const &ex)
        {
            Wh_Log(L"inject failed: 0x%08X %s", (unsigned)ex.code().value, ex.message().c_str());
        }
        catch (...)
        {
            Wh_Log(L"inject failed (unknown exception)");
        }
        en.injectFailures++;
        return false;
    }

    static void Restore(Entry &en)
    {
        try
        {
            for (auto &r : en.revokers)
                r();
            en.revokers.clear();
            ShiftNative(en, 0);
            for (auto &b : en.bells)
            {
                try
                {
                    b.first.Visibility(b.second);
                }
                catch (...)
                {
                }
            }
            en.bells.clear();
            en.bellLeaf = nullptr;
            en.bellHidden = false;
            RestoreClockTooltips(en);
            RemoveOurChildren(en);
        }
        catch (...)
        {
            Wh_Log(L"exception while restoring clock");
        }
        en.ClearUi();
    }

    static void ApplyPreview(Entry &en, const td::PreviewSnap &p)
    {
        if (!en.injected)
            return;
        try
        {
            auto &S = td::g_set;
            const ULONGLONG nowMs = GetTickCount64();
            if (en.layoutKey < 0 || nowMs - en.lastMeasureMs >= 500)
            {
                en.lastMeasureMs = nowMs;
                Remeasure(en);
            }

            const bool showAny = S.showPreviews.load() && (p.swOn || p.tmOn);
            const bool compact = showAny && p.swOn && p.tmOn && S.stacked.load() != 0; // two one-line rows
            const int bellMode = S.showBell.load();
            const bool bell = bellMode == 1 || (bellMode == 2 && td::g_nfCount.load() > 0);
            const bool bellRight = S.bellSide.load() != 0;
            const int key = (showAny ? 1 : 0) | (p.swOn ? 2 : 0) | (p.tmOn ? 4 : 0) | (compact ? 8 : 0) | (bell ? 16 : 0) | (bellRight ? 32 : 0);

            if (showAny)
            {
                auto setT = [](wuxc::TextBlock const &t, std::wstring const &s)
                { t.Text(winrt::hstring(s)); };
                setT(en.swTime, p.swText);
                setT(en.swCTime, p.swText);
                setT(en.tmTime, p.tmText);
                setT(en.tmCTime, p.tmText);
                setT(en.tmLabel, p.tmName.empty() ? std::wstring(L"Timer") : p.tmName);
                const wchar_t *swG = p.swRun ? L"\uE769" : L"\uE768";
                const wchar_t *tmG = p.tmRun ? L"\uE769" : L"\uE768";
                en.swGlyph.Text(swG);
                en.swCGlyph.Text(swG);
                en.tmGlyph.Text(tmG);
                en.tmCGlyph.Text(tmG);
            }

            const int nfc = std::min(99, td::g_nfCount.load()); // number of waiting notifications on the bell
            if (nfc != en.badgeShown || key != en.layoutKey)
            {
                en.badgeShown = nfc;
                const wux::FrameworkElement roots[2] = {en.bell, en.bellR};
                for (const wux::FrameworkElement &root : roots)
                    if (root)
                    {
                        const auto badge = root.FindName(L"WinklokBellBadge").as<wuxc::TextBlock>();
                        badge.Text(nfc > 0 ? winrt::hstring(std::to_wstring(nfc)) : winrt::hstring());
                        badge.Visibility(nfc > 0 ? wux::Visibility::Visible : wux::Visibility::Collapsed);
                    }
            }
            if (key != en.layoutKey)
            {
                en.layoutKey = key;
                const auto vis = [](bool v)
                { return v ? wux::Visibility::Visible : wux::Visibility::Collapsed; };
                const bool bellL = bell && !bellRight, bellRt = bell && bellRight;
                en.host.Visibility(vis(showAny || bellL));
                en.previewStack.Visibility(vis(showAny));
                en.bell.Visibility(vis(bellL));
                en.bellR.Visibility(vis(bellRt));
                en.swBlock.Visibility(vis(showAny && p.swOn && !compact));
                en.tmBlock.Visibility(vis(showAny && p.tmOn && !compact));
                en.swCompact.Visibility(vis(compact));
                en.tmCompact.Visibility(vis(compact));
                en.previewStack.Orientation(compact ? wuxc::Orientation::Vertical : wuxc::Orientation::Horizontal);
                en.previewStack.Margin(wux::Thickness{0, 0, bellL ? 6.0 : 0.0, 0});
                en.swBlock.Margin(wux::Thickness{0, 0, (p.tmOn && !compact) ? 6.0 : 0.0, 0});
                en.tmBlock.Margin(wux::Thickness{0, 0, 0, 0});

                en.scale.Height(en.nativeH); // preview + buttons are exactly as tall as the native date/time
                en.bellR.as<wuxc::Viewbox>().Height(en.nativeH);
                double dy = en.nativeDy; // keep the preview centred on the native text
                en.host.Margin(wux::Thickness{4, dy > 0 ? 2 * dy : 0.0, 2, dy < 0 ? -2 * dy : 0.0});
                en.bellR.Margin(wux::Thickness{2, dy > 0 ? 2 * dy : 0.0, 4, dy < 0 ? -2 * dy : 0.0}); // mirrors the left bell: 2 next to the clock, 4 outside
                ApplyBrushes(en);
                en.host.Measure(wf::Size{1e6f, 1e6f});
                en.bellR.Measure(wf::Size{1e6f, 1e6f});
                ShiftNative(en, (showAny || bellL) ? en.host.DesiredSize().Width : 0, bellRt ? en.bellR.DesiredSize().Width : 0);
            }
            else if (showAny && nowMs - en.lastBrushMs >= 5000)
            {
                en.lastBrushMs = nowMs;
                ApplyBrushes(en); // follows light/dark changes
            }
        }
        catch (winrt::hresult_error const &)
        {
            // transient XAML state: the next tick tries again
        }
        catch (...)
        {
        }
    }

    // ---- per-thread message window: ticking + marshalling ----------------------------------------
    static std::vector<std::shared_ptr<Entry>> EntriesForThisThread()
    {
        std::vector<std::shared_ptr<Entry>> r;
        std::lock_guard<std::mutex> g(g_entMtx);
        DWORD tid = GetCurrentThreadId();
        if (g_entries)
            for (auto &e : *g_entries)
                if (e->tid == tid)
                    r.push_back(e);
        return r;
    }

    static void DropEntries(bool all)
    {
        std::lock_guard<std::mutex> g(g_entMtx);
        if (!g_entries)
            return;
        DWORD tid = GetCurrentThreadId();
        auto &entries = *g_entries;
        entries.erase(std::remove_if(entries.begin(), entries.end(),
                                     [&](const std::shared_ptr<Entry> &e)
                                     { return e->tid == tid && (all || !e->clock); }),
                      entries.end());
    }

    // Sets the interval of this thread's message-window timer (only when it changes).
    static void SetTickMs(UINT ms)
    {
        const DWORD tid = GetCurrentThreadId();
        std::lock_guard<std::mutex> g(g_msgMtx);
        auto it = g_msgWnds.find(tid);
        if (it == g_msgWnds.end())
            return;
        UINT &cur = g_msgTickMs[tid];
        if (cur == ms)
            return;
        cur = ms;
        SetTimer(it->second, 1, ms, nullptr);
    }

    static bool IsTaskbarWindow(HWND w)
    {
        wchar_t cls[64] = {};
        return w && GetClassNameW(w, cls, 64) > 0 && (wcscmp(cls, L"Shell_TrayWnd") == 0 || wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0);
    }
    // The window that was in front before the taskbar was clicked: the first normal, visible, uncloaked top-level window
    // below the taskbar in z-order (not the desktop, not tool windows, not our own flyouts).
    static HWND PreviousForegroundWindow()
    {
        for (HWND w = GetTopWindow(nullptr); w; w = GetWindow(w, GW_HWNDNEXT))
        {
            if (!IsWindowVisible(w) || IsIconic(w) || GetWindow(w, GW_OWNER))
                continue;
            if (GetWindowLongPtrW(w, GWL_EXSTYLE) & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST))
                continue;
            wchar_t cls[64] = {};
            if (!GetClassNameW(w, cls, 64) || IsTaskbarWindow(w) || wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0)
                continue;
            wchar_t title[2];
            if (InternalGetWindowText(w, title, ARRAYSIZE(title)) <= 0)
                continue;
            DWORD cloaked = 0;
            if (SUCCEEDED(DwmGetWindowAttribute(w, 14 /*DWMWA_CLOAKED*/, &cloaked, sizeof(cloaked))) && cloaked)
                continue;
            return w;
        }
        return nullptr;
    }
    static bool IsWinKlokWindow(HWND w)
    {
        wchar_t cls[64] = {};
        return w && GetClassNameW(w, cls, ARRAYSIZE(cls)) > 0 && wcscmp(cls, L"WinklokUiWindow") == 0;
    }

    static void ReleaseTaskbarFocus(ULONGLONG nowMs)
    {
        static ULONGLONG outsideSince = 0;
        const ULONGLONG at = g_tbInteractAt.load();
        if (!at)
        {
            outsideSince = 0;
            return;
        }
        HWND fg = GetForegroundWindow();
        HWND root = fg ? GetAncestor(fg, GA_ROOT) : nullptr;
        if (root && IsWinKlokWindow(root))
        { // keep the click marker while WinKlok owns focus; it is needed when the panel closes
            outsideSince = 0;
            return;
        }
        if (!root || !IsTaskbarWindow(root))
        { // another app now owns focus: there is no taskbar focus left to release
            outsideSince = 0;
            if (fg)
                g_tbInteractAt = 0;
            return;
        }
        APPBARDATA abd{};
        abd.cbSize = sizeof(abd);
        if (!(SHAppBarMessage(ABM_GETSTATE, &abd) & ABS_AUTOHIDE))
        {
            g_tbInteractAt = 0;
            return;
        }
        RECT r{};
        POINT cp{};
        if (!GetWindowRect(root, &r) || !GetCursorPos(&cp))
            return;
        InflateRect(&r, 6, 6);
        if (PtInRect(&r, cp))
        { // still on the bar: it stays visible anyway
            outsideSince = 0;
            return;
        }
        if (!outsideSince)
        {
            outsideSince = nowMs;
            return;
        }
        if (nowMs - outsideSince < 300)
            return;
        outsideSince = 0;
        g_tbInteractAt = 0;
        if (HWND prev = PreviousForegroundWindow())
            SetForegroundWindow(prev);
        else if (HWND desk = FindWindowW(L"Progman", nullptr))
            SetForegroundWindow(desk);
    }

    // The tick only runs as fast as what is on screen needs: 100 ms for a running stopwatch preview (tenths),
    // 250 ms for a running timer preview or while the bell is still being set up, 100 ms until the first
    // injection has succeeded, and 1 s otherwise. Engine and settings changes do not wait for the next tick:
    // they post a refresh (PostRefreshAll).
    static void OnTick()
    {
        auto list = EntriesForThisThread();
        if (list.empty())
        {
            SetTickMs(1000);
            return;
        }
        const ULONGLONG nowMs = GetTickCount64();
        const bool active = WkActive();
        if (active)
            ReleaseTaskbarFocus(nowMs);
        td::PreviewSnap snap;
        if (active)
            snap = td::g_eng.Preview();
        for (auto &en : list)
        {
            try
            {
                bool loaded = true;
                try
                {
                    loaded = (bool)wuxm::VisualTreeHelper::GetParent(en->clock);
                }
                catch (...)
                {
                }
                if (loaded)
                {
                    en->seenLoaded = true;
                    en->unloadedSinceMs = 0;
                }
                else if (en->seenLoaded)
                {
                    if (!en->unloadedSinceMs)
                        en->unloadedSinceMs = nowMs;
                    else if (nowMs - en->unloadedSinceMs > 3000)
                    { // element left the tree (taskbar rebuilt)
                        Restore(*en);
                        en->clock = nullptr;
                        continue;
                    }
                }
                if (!active)
                {
                    if (en->injected)
                        Restore(*en);
                    continue;
                }
                // Hide the Windows notification control independently of whether the
                // WinKlok clock/preview overlay has finished injecting successfully.
                ApplyBell(*en);
                if (!en->injected)
                {
                    if (en->injectFailures < 25)
                        Inject(*en);
                    if (!en->injected)
                        continue;
                }
                ApplyPreview(*en, snap);
                if (nowMs - en->lastTipMs >= 300)
                {
                    en->lastTipMs = nowMs;
                    ClearClockTooltips(*en);
                }
            }
            catch (...)
            {
                // transient XAML state: the next tick tries again
            }
        }
        DropEntries(false); // drop dead entries

        UINT want = 1000;
        if (active)
        {
            const bool previews = td::g_set.showPreviews.load() != 0;
            if (previews && snap.swOn && snap.swRun)
                want = 100;
            else if (previews && snap.tmOn && snap.tmRun)
                want = 250;
            for (auto &en : list)
            {
                if (!en->clock)
                    continue;
                if (!en->injected && en->injectFailures < 25)
                    want = std::min(want, 100u); // retry the first injection quickly
                else if (!en->bellHidden && en->bellBackoffMs <= 1000)
                    want = std::min(want, 250u);
            }
        }
        SetTickMs(want);
    }

    static LRESULT CALLBACK MsgProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
    {
        switch (msg)
        {
        case WM_TIMER:
            if (wp == 1)
            {
                OnTick();
                return 0;
            }
            break;
        case WM_TD_REFRESH:
            OnTick();
            return 0;
        case WM_TD_CLEANUP:
            for (auto &en : EntriesForThisThread())
            {
                Restore(*en);
                en->clock = nullptr;
            }
            DropEntries(true);
            KillTimer(hwnd, 1);
            DestroyWindow(hwnd);
            return 0;
        case WM_NCDESTROY:
        {
            std::lock_guard<std::mutex> g(g_msgMtx);
            g_msgTickMs.erase(GetCurrentThreadId());
            for (auto it = g_msgWnds.begin(); it != g_msgWnds.end(); ++it)
                if (it->second == hwnd)
                {
                    g_msgWnds.erase(it);
                    break;
                }
            break;
        }
        }
        return DefWindowProcW(hwnd, msg, wp, lp);
    }

    static bool EnsureMsgWindow()
    {
        DWORD tid = GetCurrentThreadId();
        std::lock_guard<std::mutex> g(g_msgMtx);
        // Do not create a new taskbar message window once unload cleanup has begun.
        if (g_shuttingDown.load())
            return false;
        if (g_msgWnds.count(tid))
            return true;
        if (!g_msgClassRegistered)
        {
            WNDCLASSW wc{};
            wc.lpfnWndProc = MsgProc;
            wc.hInstance = ModInst();
            wc.lpszClassName = kMsgClass;
            if (!RegisterClassW(&wc))
            {
                Wh_Log(L"could not register the message window class (%u)", GetLastError());
                return false;
            }
            g_msgClassRegistered = true;
        }
        HWND h = CreateWindowExW(0, kMsgClass, L"WinklokMsg", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr,
                                 ModInst(), nullptr);
        if (!h)
        {
            Wh_Log(L"could not create message window (%u)", GetLastError());
            return false;
        }
        SetTimer(h, 1, 100, nullptr);
        g_msgTickMs[tid] = 100;
        g_msgWnds[tid] = h;
        return true;
    }

    static void PostRefreshAll()
    {
        std::lock_guard<std::mutex> g(g_msgMtx);
        for (auto &kv : g_msgWnds)
            PostMessageW(kv.second, WM_TD_REFRESH, 0, 0);
    }

    // ---- adoption of clock elements -----------------------------------------------------------------
    static std::shared_ptr<Entry> FindEntry(wux::FrameworkElement const &fe)
    {
        std::lock_guard<std::mutex> g(g_entMtx);
        if (!g_entries)
            return nullptr;
        for (auto &e : *g_entries)
            if (e->clock && e->clock == fe)
                return e;
        return nullptr;
    }

    static void AdoptClock(wux::FrameworkElement const &fe, bool retemplated)
    {
        if (g_shuttingDown.load())
            return;
        auto en = FindEntry(fe);
        if (en)
        {
            if (retemplated)
            { // new template instance: the old ContainerGrid is gone
                Restore(*en);
                en->injectFailures = 0;
            }
            return;
        }
        if (!EnsureMsgWindow())
            return; // this clock could never be cleaned up, so don't touch it
        en = std::make_shared<Entry>();
        en->tid = GetCurrentThreadId();
        en->clock = fe;
        {
            std::lock_guard<std::mutex> g(g_entMtx);
            // Cleanup may have started while this hook was finding the clock.
            if (g_shuttingDown.load() || !g_entries)
                return;
            g_entries->push_back(en);
        }
        Wh_Log(L"adopted clock element (tid %u)", en->tid);
        SetTickMs(100); // a new clock: start with the fast tick until it is set up
        if (WkActive())
            Inject(*en);
    }

    // ---- clock hooks --------------------------------------------------------------------------------
    using OnApplyTemplate_t = int(WINAPI *)(void *); // produce<> ABI thunk: HRESULT OnApplyTemplate()
    static OnApplyTemplate_t g_origOAT = nullptr;
    using GetViewModel_t = int(WINAPI *)(void *, void **); // produce<> ABI thunk: HRESULT get_ViewModel(void **)
    static GetViewModel_t g_origGVM = nullptr;
    static std::atomic<bool> g_hooksReady{false};

    // Hooked on the produce<> ABI thunk, so pThis is always an IUnknown* of the DateTimeIconContent object.
    static int WINAPI OAT_Hook(void *pThis)
    {
        const int hr = g_origOAT ? g_origOAT(pThis) : (int)E_FAIL;
        if (g_shuttingDown.load() || !pThis)
            return hr;
        try
        {
            wux::FrameworkElement fe{nullptr};
            ((IUnknown *)pThis)->QueryInterface(winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(fe));
            if (fe)
                AdoptClock(fe, true);
            else
                Wh_Log(L"OnApplyTemplate: no FrameworkElement from this=%p", pThis);
        }
        catch (...)
        {
            Wh_Log(L"OnApplyTemplate exception");
        }
        return hr;
    }

    static std::unordered_map<void *, bool> g_seenThis;
    static std::mutex g_seenMtx;

    // Hooked on the produce<> ABI thunk, so pThis is always an IUnknown* of the runtime object.
    static int WINAPI GVM_Hook(void *pThis, void **ppViewModel)
    {
        const int hr = g_origGVM ? g_origGVM(pThis, ppViewModel) : (int)E_FAIL;
        if (g_shuttingDown.load() || !pThis)
            return hr;
        try
        {
            static std::atomic<bool> logged{false};
            if (!logged.exchange(true))
                Wh_Log(L"BadgeIconContent::get_ViewModel hook is active");
            {
                std::lock_guard<std::mutex> g(g_seenMtx);
                auto it = g_seenThis.find(pThis);
                if (it != g_seenThis.end() && !it->second)
                    return hr; // known non-clock
                if (g_seenThis.size() > 512)
                    g_seenThis.clear();
            }
            wux::FrameworkElement fe{nullptr};
            ((IUnknown *)pThis)->QueryInterface(winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(fe));
            bool isClock = false;
            if (fe)
            {
                try
                {
                    isClock = winrt::get_class_name(fe) == L"SystemTray.DateTimeIconContent";
                }
                catch (...)
                {
                }
            }
            {
                std::lock_guard<std::mutex> g(g_seenMtx);
                g_seenThis[pThis] = isClock;
            }
            if (isClock)
                AdoptClock(fe, false);
        }
        catch (...)
        {
        }
        return hr;
    }

    // Modules where the symbol lookup already failed: each candidate DLL is looked up at most once.
    static std::vector<HMODULE> g_failedModules;
    static std::mutex g_failedMtx;
    // Two threads can return from LoadLibraryExW for the same candidate DLL at once; one lookup at a time
    // (recursive: HookSymbols may load modules itself, which comes back through the LoadLibraryExW hook).
    static std::recursive_mutex g_hookMtx;

    static bool ModuleAlreadyFailed(HMODULE h)
    {
        std::lock_guard<std::mutex> g(g_failedMtx);
        return std::find(g_failedModules.begin(), g_failedModules.end(), h) != g_failedModules.end();
    }

    static void RememberFailedModule(HMODULE h)
    {
        std::lock_guard<std::mutex> g(g_failedMtx);
        g_failedModules.push_back(h);
    }

    // Major part of a module's file version (the first number of a version like 2604.8002.200.6000), read from its
    // version resource. Returns 0 when it cannot be read.
    static WORD ModuleVersionMajor(HMODULE h)
    {
        HRSRC res = FindResourceW(h, MAKEINTRESOURCEW(VS_VERSION_INFO), RT_VERSION);
        if (!res)
            return 0;
        HGLOBAL mem = LoadResource(h, res);
        const BYTE *data = mem ? (const BYTE *)LockResource(mem) : nullptr;
        const DWORD size = SizeofResource(h, res);
        // VS_VERSIONINFO: WORD length, WORD valueLength, WORD type, the key "VS_VERSION_INFO", padding to 4 bytes,
        // then the VS_FIXEDFILEINFO value.
        const size_t fixedOffset = (6 + sizeof(L"VS_VERSION_INFO") + 3) & ~(size_t)3;
        if (!data || size < fixedOffset + sizeof(VS_FIXEDFILEINFO))
            return 0;
        const VS_FIXEDFILEINFO *fi = (const VS_FIXEDFILEINFO *)(data + fixedOffset);
        if (fi->dwSignature != 0xFEEF04BD)
            return 0;
        return HIWORD(fi->dwFileVersionMS);
    }

    static bool IsTaskbarViewModule(HMODULE h)
    {
        wchar_t path[MAX_PATH] = {};
        if (!GetModuleFileNameW(h, path, MAX_PATH))
            return false;
        const wchar_t *name = wcsrchr(path, L'\\');
        return name && _wcsicmp(name + 1, L"Taskbar.View.dll") == 0;
    }

    static bool TryHookModule(HMODULE h)
    {
        std::lock_guard<std::recursive_mutex> hookLock(g_hookMtx);
        if (!h || g_hooksReady.load())
            return g_hooksReady.load();
        if (ModuleAlreadyFailed(h))
            return false;
        // Starting with Taskbar.View.dll 2604.8002.200.6000 the SystemTray types live in SystemTray.dll, so there is
        // nothing to look up in Taskbar.View.dll from that version on. (An unreadable version is still tried.)
        if (IsTaskbarViewModule(h))
        {
            const WORD major = ModuleVersionMajor(h);
            if (major >= 2604)
            {
                RememberFailedModule(h);
                Wh_Log(L"Skipping Taskbar.View.dll version %d", (int)major);
                return false;
            }
        }
        // SystemTray.dll, Taskbar.View.dll, ExplorerExtensions.dll
        WindhawkUtils::SYMBOL_HOOK systemTrayHooks[] = {
            {
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::DateTimeIconContent,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::OnApplyTemplate(void))"},
                &g_origOAT,
                OAT_Hook,
            },
            {
                // Optional: lets WinKlok adopt a clock that already exists when the mod is enabled.
                // If this build has no such symbol, existing clocks are picked up after an Explorer restart.
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::BadgeIconContent,struct winrt::SystemTray::IBadgeIconContent>::get_ViewModel(void * *))"},
                &g_origGVM,
                GVM_Hook,
                true,
            },
        };
        wchar_t path[MAX_PATH] = {};
        GetModuleFileNameW(h, path, MAX_PATH);
        if (!WindhawkUtils::HookSymbols(h, systemTrayHooks, ARRAYSIZE(systemTrayHooks)))
        {
            RememberFailedModule(h);
            Wh_Log(L"DateTimeIconContent::OnApplyTemplate not found in %s", path);
            return false;
        }
        g_hooksReady = true;
        Wh_Log(L"DateTimeIconContent::OnApplyTemplate hooked in %s", path);
        return true;
    }

    // Where the SystemTray types live depends on the Windows build: SystemTray.dll in recent builds,
    // Taskbar.View.dll or ExplorerExtensions.dll in older ones. The first one that has them is used.
    static const wchar_t *const kCandidateModules[] = {L"SystemTray.dll", L"Taskbar.View.dll", L"ExplorerExtensions.dll"};

    static bool TryHookAnyLoadedModule()
    {
        bool clockHookReady = false;
        for (auto name : kCandidateModules)
        {
            HMODULE h = GetModuleHandleW(name);
            if (!h)
                continue;
            if (!g_hooksReady.load())
                TryHookModule(h);
            if (g_hooksReady.load())
                clockHookReady = true;
        }
        return clockHookReady;
    }

    using LoadLibraryExW_t = decltype(&LoadLibraryExW);
    static LoadLibraryExW_t g_origLoadLibraryExW = nullptr;

    static HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags)
    {
        HMODULE m = g_origLoadLibraryExW(name, file, flags);
        // A data-file or image-resource load returns a tagged handle (low bits set) that is not a module to hook.
        const bool dataLoad = (flags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE)) != 0 ||
                              ((ULONG_PTR)m & 3) != 0;
        if (m && name && !dataLoad && !g_shuttingDown.load())
        {
            const wchar_t *base = wcsrchr(name, L'\\');
            base = base ? base + 1 : name;
            for (auto cand : kCandidateModules)
            {
                if (_wcsicmp(base, cand) != 0)
                    continue;
                bool changed = false;
                if (!g_hooksReady.load() && TryHookModule(m))
                    changed = true;
                if (changed)
                    Wh_ApplyHookOperations();
                break;
            }
        }
        return m;
    }

    static bool InstallHooks()
    {
        if (TryHookAnyLoadedModule())
            return true;
        Wh_Log(L"taskbar modules not loaded yet; waiting for them");
        HMODULE kb = GetModuleHandleW(L"kernelbase.dll");
        void *target = kb ? (void *)GetProcAddress(kb, "LoadLibraryExW") : nullptr;
        if (!target)
            return false;
        return WindhawkUtils::SetFunctionHook((LoadLibraryExW_t)target, LoadLibraryExW_Hook, &g_origLoadLibraryExW) != 0;
    }

    static void CleanupAll()
    {
        std::vector<HWND> wnds;
        {
            std::lock_guard<std::mutex> g(g_msgMtx);
            for (auto &kv : g_msgWnds)
                wnds.push_back(kv.second);
        }
        for (HWND h : wnds)
        {
            // A plain SendMessage: the taskbar thread never waits on the Windhawk thread, so this cannot deadlock,
            // and the unload must not continue while that thread could still run code from this module.
            SendMessageW(h, WM_TD_CLEANUP, 0, 0);
        }
        {
            // Each taskbar thread has now released its own XAML references. Reset only when
            // no entries remain, so their thread-affine objects can never be destroyed here.
            std::lock_guard<std::mutex> g(g_entMtx);
            if (g_entries && g_entries->empty())
                g_entries.reset(); // also releases the vector's retained allocation
        }
        if (g_msgClassRegistered)
        {
            UnregisterClassW(kMsgClass, ModInst());
            g_msgClassRegistered = false;
        }
    }

} // namespace tb

// ============================================================================
//  NATIVE UI PRIMITIVES
//  Plain Win32 + Direct2D/DirectWrite rendering, theme, acrylic, hit-testing, input.
// ============================================================================
namespace ui
{

    // ---- time ------------------------------------------------------------------------------------------------------
    // GetTickCount64 only advances in steps of the system timer tick (10-16 ms), which makes every eased animation
    // stutter however fast frames are produced. All UI timing uses the performance counter instead.
    static double MonoMsD()
    {
        static const double msPerCount = []
        {
            LARGE_INTEGER f{};
            QueryPerformanceFrequency(&f);
            return 1000.0 / (double)f.QuadPart;
        }();
        LARGE_INTEGER c{};
        QueryPerformanceCounter(&c);
        return (double)c.QuadPart * msPerCount;
    }
    static ULONGLONG MonoMs() { return (ULONGLONG)MonoMsD(); }

    static ID2D1Factory *g_d2d = nullptr;
    // Segment arcs of the date rings: one set per segment count, built once around the origin and drawn translated.
    static std::map<int, std::vector<ID2D1PathGeometry *>> g_ringGeo;
    static void ReleaseRingGeo()
    {
        for (auto &kv : g_ringGeo)
            for (ID2D1PathGeometry *g : kv.second)
                if (g)
                    g->Release();
        g_ringGeo.clear();
    }
    static IDWriteFactory *g_dw = nullptr;
    static std::wstring g_uiFont = L"Segoe UI";
    static std::wstring g_iconFont = L"Segoe MDL2 Assets";
    static std::map<std::wstring, IDWriteTextFormat *> g_fmt;
    static const wchar_t kUiClass[] = L"WinklokUiWindow";
    static bool g_uiClassRegistered = false;
    static std::atomic<HWND> g_panelWnd{nullptr};
    static std::atomic<HWND> g_notifWnd{nullptr}; // the notification panel (second flyout)
    static HDWP g_moveBatch = nullptr;            // while set, flyout moves are queued and applied together (stacked slide)
    static bool IsFlyoutHwnd(HWND h) { return h && (h == g_panelWnd.load() || h == g_notifWnd.load()); }
    static std::atomic<ULONGLONG> g_clockTogglePendingUntil{0};
    static HANDLE g_thread = nullptr;
    static DWORD g_threadId = 0;

    enum : UINT
    {
        WM_UI_TOGGLE = WM_APP + 20,
        WM_UI_QUIT = WM_APP + 21,
        WM_UI_CLOSEALERT = WM_APP + 22,
        WM_UI_WHEEL = WM_APP + 23,
        WM_UI_HWHEEL = WM_APP + 24,
        WM_UI_SYNCDONE = WM_APP + 25,
        WM_UI_TOGGLE_NOTIF = WM_APP + 26,
        WM_UI_FRAME = WM_APP + 27,     // one compositor frame has passed (posted by the frame clock)
        WM_UI_CALCHANGED = WM_APP + 28 // calendar data changed on another thread: repaint
    };
    enum
    {
        TIMER_TICK = 1,
        TIMER_DEACTIVATE_CHECK,
        TIMER_PANEL_ANIM,
        TIMER_CONTENT_ANIM,
        TIMER_INTERACTION_ANIM,
        TIMER_SCROLL_ANIM,
        TIMER_ALERT_ANIM,
        TIMER_STATUS_ANIM,
        TIMER_TAB_ANIM,
        TIMER_NOTE_SAVE,
        TIMER_ABOUT_ANIM,
        TIMER_NOTIF_REFRESH,
        TIMER_STACK_ANIM,
        TIMER_TODO_ANIM,
        TIMER_CAL_HOVER,
        TIMER_CAL_REARM,
        TIMER_SYNC_SPIN
    };

    // ---- colors ---------------------------------------------------------------------
    using Col = D2D1_COLOR_F;
    static Col C(float r, float g, float b, float a = 1.f) { return Col{r, g, b, a}; }
    static Col Hex(unsigned rgb, float a = 1.f)
    {
        return C(((rgb >> 16) & 255) / 255.f, ((rgb >> 8) & 255) / 255.f, (rgb & 255) / 255.f, a);
    }
    static Col Mix(Col a, Col b, float t)
    {
        t = std::min(1.f, std::max(0.f, t));
        return C(a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t, a.a + (b.a - a.a) * t);
    }
    static Col Fade(Col c, float t)
    {
        c.a *= std::min(1.f, std::max(0.f, t));
        return c;
    } // same colour, scaled alpha

    // Easing helpers shared by panel, content, hover, tab and scroll transitions.
    static float Clamp01(float t) { return std::min(1.f, std::max(0.f, t)); }
    static float EaseOutCubic(float t)
    {
        t = Clamp01(t);
        return 1.f - std::pow(1.f - t, 3.f);
    }
    static float EaseInOutCubic(float t)
    {
        t = Clamp01(t);
        return t < 0.5f ? 4.f * t * t * t : 1.f - std::pow(-2.f * t + 2.f, 3.f) / 2.f;
    }

    static float EaseOutQuart(float t)
    {
        t = Clamp01(t);
        return 1.f - std::pow(1.f - t, 4.f);
    }
    static float EaseInCubic(float t)
    {
        t = Clamp01(t);
        return t * t * t;
    }

    // Frame-rate independent glide towards a target. Every scrollable surface (wheel, precision touchpad,
    // touch momentum, calendar months, laps, notes) uses this, so they all share one gliding feel.
    struct Smooth
    {
        float pos = 0.f, target = 0.f;
        bool Active() const { return std::fabs(target - pos) > 0.02f; }
        void Jump(float v) { pos = target = v; }
        // Advances by dtMs; tauMs is the time constant (smaller = snappier). Returns true while moving.
        bool Step(float dtMs, float tauMs)
        {
            if (!Active())
            {
                pos = target;
                return false;
            }
            pos += (target - pos) * (1.f - std::exp(-dtMs / tauMs));
            if (std::fabs(target - pos) < 0.04f)
                pos = target;
            return Active();
        }
    };

    // A tiny from -> to tween (t0 == 0 means settled).
    struct Anim
    {
        float from = 0.f, to = 0.f;
        ULONGLONG t0 = 0;
        float Value(float durMs, bool out) const
        {
            if (!t0)
                return to;
            float t = (float)(MonoMsD() - (double)t0) / durMs;
            return from + (to - from) * (out ? EaseOutCubic(t) : EaseInOutCubic(t));
        }
        bool Running(float durMs) const { return t0 && (float)(MonoMs() - t0) < durMs; }
        void Go(float target, float current)
        {
            from = current;
            to = target;
            t0 = MonoMs();
        }
        void Set(float v)
        {
            from = to = v;
            t0 = 0;
        }
    };

    static bool RegDword(HKEY root, const wchar_t *sub, const wchar_t *name, DWORD &out)
    {
        DWORD sz = sizeof(DWORD), type = 0;
        return RegGetValueW(root, sub, name, RRF_RT_REG_DWORD, &type, &out, &sz) == ERROR_SUCCESS;
    }

    // Windows personalization: Settings > Personalization > Colors > Transparency effects.
    static bool TransparencyEffectsEnabled()
    {
        DWORD enabled = 0;
        return RegDword(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                        L"EnableTransparency", enabled) &&
               enabled != 0;
    }

    // Windows derives a seven-step accent palette from the colour chosen in Settings > Personalization
    // (Light3, Light2, Light1, Base, Dark1, Dark2, Dark3) and stores it in the registry. Shell surfaces and
    // Microsoft apps do not paint with the base colour: dark theme uses Light2, light theme uses Dark1.
    static bool ReadAccentPalette(Col out[7])
    {
        BYTE b[32] = {};
        DWORD sz = sizeof(b), type = 0;
        if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent", L"AccentPalette",
                         RRF_RT_REG_BINARY, &type, b, &sz) != ERROR_SUCCESS ||
            sz < 28)
            return false;
        for (int i = 0; i < 7; ++i) // stored as R, G, B, A bytes
            out[i] = Hex(((unsigned)b[i * 4] << 16) | ((unsigned)b[i * 4 + 1] << 8) | (unsigned)b[i * 4 + 2]);
        return true;
    }

    struct Palette
    {
        Col bg, card, cardHover, text, sub, accent, accentHover, onAccent, border, danger, dangerHover, track, field;
        bool dark = true, trans = false;
    };

    // trans: surfaces become translucent so the acrylic backdrop shows through.
    static Palette LoadPalette(bool trans = false)
    {
        Palette p;
        DWORD light = 0;
        bool haveLight = RegDword(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                                  L"SystemUsesLightTheme", light);
        p.dark = !(haveLight && light);
        p.trans = trans;
        unsigned rgb = 0x0078D4;
        DWORD acc = 0;
        if (RegDword(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"AccentColor", acc))
        {
            unsigned r = acc & 255, g = (acc >> 8) & 255, b = (acc >> 16) & 255; // stored as ABGR
            rgb = (r << 16) | (g << 8) | b;
        }
        const Col base = Hex(rgb);
        Col steps[7];
        if (!ReadAccentPalette(steps))
        {                                               // palette missing: approximate the Windows derivation from the base colour
            steps[1] = Mix(base, Hex(0xFFFFFF), 0.38f); // Light2
            steps[4] = Mix(base, Hex(0x000000), 0.22f); // Dark1
        }
        p.accent = p.dark ? steps[1] : steps[4];
        p.onAccent = p.dark ? Hex(0x000000) : Hex(0xFFFFFF); // text on accent, as in WinUI
        if (p.dark)
        {
            p.bg = Hex(0x202020);
            p.card = Hex(0x2B2B2B);
            p.cardHover = Hex(0x373737);
            p.text = Hex(0xFFFFFF);
            p.sub = Hex(0xC8C8C8);
            p.border = Hex(0x3C3C3C);
            p.track = Hex(0x505050);
            p.field = Hex(0x2B2B2B);
            if (trans)
            {
                p.bg = Hex(0x1F1F1F, 0.70f);
                p.card = Hex(0xFFFFFF, 0.055f);
                p.cardHover = Hex(0xFFFFFF, 0.10f);
                p.border = Hex(0xFFFFFF, 0.09f);
                p.track = Hex(0xFFFFFF, 0.22f);
            }
        }
        else
        {
            p.bg = Hex(0xF3F3F3);
            p.card = Hex(0xFFFFFF);
            p.cardHover = Hex(0xE9E9E9);
            p.text = Hex(0x1A1A1A);
            p.sub = Hex(0x5E5E5E);
            p.border = Hex(0xE0E0E0);
            p.track = Hex(0xCFCFCF);
            p.field = Hex(0xFFFFFF);
            if (trans)
            {
                p.bg = Hex(0xF3F3F3, 0.54f);
                p.card = Hex(0xFFFFFF, 0.50f);
                p.cardHover = Hex(0xFFFFFF, 0.80f);
                p.border = Hex(0x000000, 0.08f);
                p.track = Hex(0x000000, 0.18f);
            }
        }
        p.danger = Hex(0xC42B1C);
        p.accentHover = p.dark ? Mix(p.accent, Hex(0x202020), 0.10f) : Mix(p.accent, Hex(0xFFFFFF), 0.10f); // 90% accent, like WinUI
        p.dangerHover = Mix(p.danger, Hex(0xFFFFFF), 0.14f);
        return p;
    }

    static D2D1_RECT_F RF(float x, float y, float w, float h) { return D2D1_RECT_F{x, y, x + w, y + h}; }
    static D2D1_RECT_F Inset(D2D1_RECT_F r, float dx, float dy) { return D2D1_RECT_F{r.left + dx, r.top + dy, r.right - dx, r.bottom - dy}; }
    static float RW(const D2D1_RECT_F &r) { return r.right - r.left; }
    static float RH(const D2D1_RECT_F &r) { return r.bottom - r.top; }

    // ---- locale/date helpers ----------------------------------------------------------------
    static std::wstring DateStr(const SYSTEMTIME &st, const wchar_t *fmt)
    {
        wchar_t b[96] = {};
        if (!GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, fmt, b, 96, nullptr))
            b[0] = 0;
        return b;
    }
    static int FirstDayOfWeekSun()
    { // 0 = Sunday ... 6 = Saturday
        int v = 0;
        if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_IFIRSTDAYOFWEEK | LOCALE_RETURN_NUMBER, (LPWSTR)&v,
                            sizeof(v) / sizeof(WCHAR)) == 0)
            return 0;
        return (v + 1) % 7; // Windows: 0 = Monday
    }
    static int FirstWeekRule()
    { // LOCALE_IFIRSTWEEKOFYEAR: 0 = week containing 1 Jan, 1 = first full week, 2 = first week with >= 4 days
        int v = 0;
        if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_IFIRSTWEEKOFYEAR | LOCALE_RETURN_NUMBER, (LPWSTR)&v,
                            sizeof(v) / sizeof(WCHAR)) == 0)
            return 0;
        return v >= 0 && v <= 2 ? v : 0;
    }
    static int DaysInMonth(int y, int m)
    {
        static const int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0))
            return 29;
        return d[(m - 1) % 12];
    }
    static int WeekdayOf(int y, int m, int d)
    { // 0 = Sunday
        SYSTEMTIME s{};
        s.wYear = (WORD)y;
        s.wMonth = (WORD)m;
        s.wDay = (WORD)d;
        s.wHour = 12;
        FILETIME ft;
        SystemTimeToFileTime(&s, &ft);
        SYSTEMTIME o{};
        FileTimeToSystemTime(&ft, &o);
        return o.wDayOfWeek;
    }
    static std::wstring WeekdayName(int dow, const wchar_t *fmt)
    { // dow 0 = Sunday
        SYSTEMTIME s{};
        s.wYear = 2024;
        s.wMonth = 1;
        s.wDay = (WORD)(7 + dow); // 2024-01-07 is a Sunday
        return DateStr(s, fmt);
    }

    // Windows' taskbar calendar reads these two per-user entries for its secondary clocks.
    // Keep this read-only: WinKlok follows the clocks configured by Windows and never changes them.
    struct AdditionalClock
    {
        std::wstring label;
        DYNAMIC_TIME_ZONE_INFORMATION timeZone{};
    };

    static bool ReadAdditionalClock(int slot, AdditionalClock &out)
    {
        const std::wstring key = L"Control Panel\\TimeDate\\AdditionalClocks\\" + std::to_wstring(slot);
        DWORD enabled = 0, bytes = sizeof(enabled), type = 0;
        if (RegGetValueW(HKEY_CURRENT_USER, key.c_str(), L"Enable", RRF_RT_REG_DWORD,
                         &type, &enabled, &bytes) != ERROR_SUCCESS ||
            type != REG_DWORD || enabled == 0)
            return false;

        wchar_t displayName[128] = {};
        bytes = sizeof(displayName);
        type = 0;
        if (RegGetValueW(HKEY_CURRENT_USER, key.c_str(), L"DisplayName", RRF_RT_REG_SZ,
                         &type, displayName, &bytes) != ERROR_SUCCESS ||
            type != REG_SZ)
            displayName[0] = L'\0';
        displayName[ARRAYSIZE(displayName) - 1] = L'\0';

        wchar_t zoneKey[128] = {};
        bytes = sizeof(zoneKey);
        type = 0;
        if (RegGetValueW(HKEY_CURRENT_USER, key.c_str(), L"TzRegKeyName", RRF_RT_REG_SZ,
                         &type, zoneKey, &bytes) != ERROR_SUCCESS ||
            type != REG_SZ || !zoneKey[0])
            return false;
        zoneKey[ARRAYSIZE(zoneKey) - 1] = L'\0';

        bool found = false;
        for (DWORD index = 0; index < 512; ++index)
        {
            DYNAMIC_TIME_ZONE_INFORMATION candidate{};
            const DWORD result = EnumDynamicTimeZoneInformation(index, &candidate);
            if (result == ERROR_NO_MORE_ITEMS)
                break;
            if (result != ERROR_SUCCESS)
                return false;
            if (_wcsicmp(candidate.TimeZoneKeyName, zoneKey) == 0)
            {
                out.timeZone = candidate;
                found = true;
                break;
            }
        }
        if (!found)
            return false;

        out.label = displayName[0] ? displayName : (L"Clock " + std::to_wstring(slot));
        if (out.label.size() > 40)
            out.label.resize(40);
        return true;
    }

    static std::vector<AdditionalClock> ReadAdditionalClocks()
    {
        std::vector<AdditionalClock> clocks;
        clocks.reserve(2);
        for (int slot = 1; slot <= 2; ++slot)
        {
            AdditionalClock clock;
            if (ReadAdditionalClock(slot, clock))
                clocks.push_back(std::move(clock));
        }
        return clocks;
    }

    static std::wstring FormatAdditionalClock(const AdditionalClock &clock, const SYSTEMTIME &utc,
                                              const SYSTEMTIME &localNow)
    {
        SYSTEMTIME target{};
        if (!SystemTimeToTzSpecificLocalTimeEx(&clock.timeZone, &utc, &target))
            return L"";

        wchar_t timeText[64] = {};
        const wchar_t *timeFormat = td::g_set.Use24() ? L"HH:mm" : L"h:mm tt";
        if (!GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &target, timeFormat,
                             timeText, ARRAYSIZE(timeText)))
            wcscpy_s(timeText, ARRAYSIZE(timeText), td::FmtTimeOfDay(target.wHour, target.wMinute).c_str());

        const long long dayDelta = td::DaysFromCivil(target.wYear, target.wMonth, target.wDay) -
                                   td::DaysFromCivil(localNow.wYear, localNow.wMonth, localNow.wDay);
        std::wstring dayLabel;
        if (dayDelta == 0)
            dayLabel = L"Today";
        else if (dayDelta == 1)
            dayLabel = L"Tomorrow";
        else if (dayDelta == -1)
            dayLabel = L"Yesterday";
        else
            dayLabel = DateStr(target, L"ddd, MMM d");

        return std::wstring(timeText) + (dayLabel.empty() ? L"" : L"  " + dayLabel);
    }

    // ---------------------------------------------------------------------------------------------
    //  FRAME CLOCK
    //  Animations used to be driven by 8-15 ms WM_TIMER ticks. WM_TIMER is the lowest-priority message, is rounded to the
    //  system timer tick (10-16 ms: an "8 ms" timer cannot beat 100 Hz and drifts against the display), and every step also
    //  blocked in DwmFlush or in a v-synced present, so a frame took two display refreshes (about 30 fps on a 60 Hz screen,
    //  uneven on 120 Hz and above). Now one small thread waits for the compositor (DwmFlush returns right after each
    //  refresh) and posts one WM_UI_FRAME per refresh, only while some animation is running (no CPU when idle) and never
    //  more than one outstanding (no backlog when the UI thread is busy). On that frame every running animation is stepped
    //  once and the windows are painted immediately, so a frame = one refresh at any rate (60, 120, 144, 240 Hz...).
    //  Weak hardware: the cost of the last frames is measured; if they do not fit in one refresh the clock steps on every
    //  2nd, 3rd... refresh instead (an even 60 fps on a 120 Hz panel rather than an uneven 90), and goes back up when there
    //  is headroom again. Animations are driven by elapsed time, so skipped refreshes never slow them down.
    // ---------------------------------------------------------------------------------------------
    namespace fclk
    {
        static std::vector<std::pair<HWND, UINT_PTR>> g_subs; // UI thread only: who wants a frame (window, timer id)
        static HANDLE g_thread = nullptr, g_wake = nullptr;   // g_wake is set while there is at least one subscriber
        static HANDLE g_stopEvt = nullptr;                    // set when the thread must end: every wait below also watches it
        static std::atomic<bool> g_stop{false}, g_pending{false};
        static std::atomic<float> g_periodMs{16.667f}; // measured compositor refresh interval
        static int g_divisor = 1, g_skip = 0, g_slow = 0, g_fast = 0;
        static double g_costMs = 0.0;

        static float PeriodMs() { return g_periodMs.load(); }

        // One frame of pacing that can always be interrupted. DwmFlush() has no timeout and no way to cancel it, so it can
        // sit forever when the compositor is not presenting (display off, locked or switched session, GPU reset, DWM
        // restart) and the thread could outlive the module. Instead: the compositor clock with a timeout and the stop event
        // (dcomp.dll, loaded dynamically), or, where that is missing, a wait until the next v-blank computed from the DWM
        // timing info. Returns false when the thread must end.
        using WaitCompClock_t = DWORD(WINAPI *)(UINT, const HANDLE *, DWORD);
        static WaitCompClock_t g_waitClock = nullptr;
        static HMODULE g_dcomp = nullptr;
        static bool g_waitClockTried = false;
        static bool WaitOneFrame(bool &paced)
        {
            paced = false;
            if (!g_waitClockTried)
            {
                g_waitClockTried = true;
                g_dcomp = LoadLibraryExW(L"dcomp.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
                if (g_dcomp)
                    g_waitClock = reinterpret_cast<WaitCompClock_t>(GetProcAddress(g_dcomp, "DCompositionWaitForCompositorClock"));
            }
            if (g_waitClock)
            {
                const DWORD r = g_waitClock(1, &g_stopEvt, 100);
                if (r == WAIT_OBJECT_0 && WaitForSingleObject(g_stopEvt, 0) == WAIT_OBJECT_0)
                    return false;                              // stop requested (checked again, so a compositor tick can never be mistaken for it)
                paced = r != WAIT_TIMEOUT && r != WAIT_FAILED; // the compositor ticked; on a timeout or failure a frame is still posted
                return true;
            }
            DWM_TIMING_INFO ti{};
            ti.cbSize = sizeof(ti);
            LARGE_INTEGER qf{}, qn{};
            QueryPerformanceFrequency(&qf);
            QueryPerformanceCounter(&qn);
            DWORD ms = 8;
            if (qf.QuadPart > 0 && SUCCEEDED(DwmGetCompositionTimingInfo(nullptr, &ti)) && ti.qpcRefreshPeriod > 0)
            {
                const double period = (double)ti.qpcRefreshPeriod * 1000.0 / (double)qf.QuadPart;
                g_periodMs.store((float)std::min(50.0, std::max(2.0, period)));
                double toNext = period - std::fmod(((double)qn.QuadPart - (double)ti.qpcVBlank) * 1000.0 / (double)qf.QuadPart, period);
                if (toNext < 0.0 || toNext > period)
                    toNext = period;
                ms = (DWORD)std::min(100.0, std::max(1.0, std::floor(toNext)));
                paced = true;
            }
            return WaitForSingleObject(g_stopEvt, ms) != WAIT_OBJECT_0;
        }

        static DWORD WINAPI ThreadProc(LPVOID)
        {
            double last = 0.0;
            int stable = 0;
            while (!g_stop.load())
            {
                const HANDLE both[2] = {g_stopEvt, g_wake};
                if (WaitForMultipleObjects(2, both, FALSE, INFINITE) == WAIT_OBJECT_0 || g_stop.load())
                    break;
                const double t0 = MonoMsD();
                bool paced = false;
                if (!WaitOneFrame(paced))
                    break;
                const double t1 = MonoMsD();
                if (!paced || t1 - t0 < 1.0)
                {
                    if (WaitForSingleObject(g_stopEvt, 4) == WAIT_OBJECT_0)
                        break; // no compositor pacing available (DWM off, remote session): a modest steady rate
                }
                // The refresh interval is the spacing of consecutive returns (idle gaps and hiccups are ignored).
                const double dt = t1 - last;
                last = t1;
                if (paced && g_waitClock && dt > 2.0 && dt < 60.0)
                {
                    const float cur = g_periodMs.load();
                    if (stable < 8 || (dt > cur * 0.6 && dt < cur * 1.5))
                    {
                        const float next = stable < 8 ? (float)dt : cur * 0.9f + (float)dt * 0.1f;
                        g_periodMs.store(next);
                        if (++stable == 8)
                            Wh_Log(L"frame clock: compositor refresh about %.0f Hz", 1000.0 / next);
                    }
                }
                else if (g_waitClock)
                    stable = stable < 8 ? 0 : stable;
                HWND h = g_panelWnd.load();
                if (h && !g_pending.exchange(true) && !PostMessageW(h, WM_UI_FRAME, 0, 0))
                    g_pending.store(false); // a failed post must not leave the clock waiting for a frame that never comes
            }
            return 0;
        }

        static void Add(HWND h, UINT_PTR id)
        {
            if (!h)
                return;
            for (auto &s : g_subs)
                if (s.first == h && s.second == id)
                    return; // already running
            g_subs.emplace_back(h, id);
            if (!g_wake)
                g_wake = CreateEventW(nullptr, TRUE, FALSE, nullptr);
            if (!g_stopEvt)
                g_stopEvt = CreateEventW(nullptr, TRUE, FALSE, nullptr);
            if (g_wake && g_stopEvt && !g_thread)
            {
                g_stop = false;
                ResetEvent(g_stopEvt);
                g_thread = CreateThread(nullptr, 0, ThreadProc, nullptr, 0, nullptr);
            }
            if (g_wake)
                SetEvent(g_wake);
        }
        static void Remove(HWND h, UINT_PTR id)
        {
            for (size_t i = 0; i < g_subs.size(); ++i)
                if (g_subs[i].first == h && g_subs[i].second == id)
                {
                    g_subs.erase(g_subs.begin() + (std::ptrdiff_t)i);
                    break;
                }
            if (g_subs.empty() && g_wake)
            {
                ResetEvent(g_wake);
                g_skip = 0;
                g_divisor = 1; // a new animation starts at full rate and re-adapts
                g_costMs = 0.0;
            }
        }

        // WM_UI_FRAME: step every running animation once, then paint right away.
        static void Tick()
        {
            g_pending.store(false);
            if (g_subs.empty())
                return;
            if (++g_skip < g_divisor)
                return; // paced down: only every Nth refresh
            g_skip = 0;
            const double t0 = MonoMsD();
            const std::vector<std::pair<HWND, UINT_PTR>> run = g_subs; // handlers may add or remove subscriptions
            std::vector<HWND> painted;
            for (const auto &s : run)
            {
                if (!IsWindow(s.first))
                {
                    Remove(s.first, s.second);
                    continue;
                }
                SendMessageW(s.first, WM_TIMER, s.second, 0); // the same handler a timer used to call
                if (std::find(painted.begin(), painted.end(), s.first) == painted.end())
                    painted.push_back(s.first);
            }
            for (HWND h : painted)
                if (IsWindow(h))
                    UpdateWindow(h); // render in this frame instead of waiting for a low-priority WM_PAINT

            const double cost = MonoMsD() - t0;
            g_costMs = g_costMs <= 0.0 ? cost : g_costMs * 0.8 + cost * 0.2;
            const double period = PeriodMs(), slot = period * g_divisor;
            if (g_costMs > slot * 0.85)
            { // frames do not fit: halve / third the rate, evenly
                if (++g_slow >= 4 && g_divisor < 4)
                {
                    ++g_divisor;
                    g_slow = g_fast = 0;
                    Wh_Log(L"frame clock: frames take %.1f ms, now stepping every %d refreshes", g_costMs, g_divisor);
                }
            }
            else
                g_slow = 0;
            if (g_divisor > 1 && g_costMs < period * (g_divisor - 1) * 0.55)
            { // plenty of headroom again
                if (++g_fast >= 90)
                {
                    --g_divisor;
                    g_fast = 0;
                    Wh_Log(L"frame clock: back to every %d refresh(es)", g_divisor);
                }
            }
            else
                g_fast = 0;
        }

        static void Shutdown()
        {
            g_stop = true;
            if (g_stopEvt)
                SetEvent(g_stopEvt); // every wait in the thread watches this event, so the join below is short
            if (g_wake)
                SetEvent(g_wake);
            if (g_thread)
            {
                WaitForSingleObject(g_thread, INFINITE); // no timeout: no thread of this module may outlive Wh_ModUninit
                CloseHandle(g_thread);
                g_thread = nullptr;
            }
            if (g_wake)
            {
                CloseHandle(g_wake);
                g_wake = nullptr;
            }
            if (g_stopEvt)
            {
                CloseHandle(g_stopEvt);
                g_stopEvt = nullptr;
            }
            g_waitClock = nullptr; // the thread is gone: release dcomp.dll again
            g_waitClockTried = false;
            if (g_dcomp)
            {
                FreeLibrary(g_dcomp);
                g_dcomp = nullptr;
            }
            g_subs.clear();
        }
    } // namespace fclk
    // Animation "timers": same ids and handlers as before, but paced by the frame clock.
    static void StartFrames(HWND h, UINT_PTR id) { fclk::Add(h, id); }
    static void StopFrames(HWND h, UINT_PTR id) { fclk::Remove(h, id); }

    // Precision touchpad scrolling: content travel per finger travel (1 = the fingers' own distance), and how long after
    // the last finger movement the content is still driven directly instead of gliding.
    static const float kTouchpadGain = 2.f;
    static const float kTouchpadDirectMs = 90.f;

    // ---- taskbar band ---------------------------------------------------------------------------------------
    // Top edge (screen px) of the area a bottom-docked taskbar occupies when it is fully shown. With a visible taskbar this
    // is the top of the work area. With an auto-hidden taskbar Windows reports the work area as the whole monitor, but the
    // taskbar window keeps its full height (only a sliver is on screen), so the band is measured from that window. Flyouts
    // rest above this line, so the taskbar can slide up without ever covering them, and a taskbar resized by another mod
    // is followed automatically.
    // True when another monitor sits directly to the right (a slide in from the right edge must then be clipped).
    static bool MonitorOnRight(const MONITORINFO &mi)
    {
        // A thin strip along the whole right edge: a neighbour that does not cover the vertical middle is found too.
        const RECT edge{mi.rcMonitor.right, mi.rcMonitor.top, mi.rcMonitor.right + 1, mi.rcMonitor.bottom};
        return MonitorFromRect(&edge, MONITOR_DEFAULTTONULL) != nullptr;
    }
    // A bar belongs to the monitor when it overlaps it vertically and Windows places it there: a bar of a monitor that sits
    // above or below (stacked layouts) must not count. A fully hidden auto-hide bar has no monitor and passes on its rectangle.
    static bool BarOnMonitor(HWND t, const RECT &r, HMONITOR mon, const MONITORINFO &mi)
    {
        if (r.bottom <= mi.rcMonitor.top || r.top >= mi.rcMonitor.bottom)
            return false;
        const HMONITOR bm = MonitorFromWindow(t, MONITOR_DEFAULTTONULL);
        return !bm || !mon || bm == mon;
    }
    static int TaskbarBandTop(HMONITOR mon, const MONITORINFO &mi, float scale)
    {
        const int monW = mi.rcMonitor.right - mi.rcMonitor.left, monH = mi.rcMonitor.bottom - mi.rcMonitor.top;
        int bandH = 0;
        auto consider = [&](HWND t)
        {
            RECT r{};
            if (bandH > 0 || !t || !IsWindowVisible(t) || !GetWindowRect(t, &r))
                return;
            const int th = r.bottom - r.top;
            const int overlap = std::min<int>(r.right, mi.rcMonitor.right) - std::max<int>(r.left, mi.rcMonitor.left);
            if (th < 24 || th > monH / 3 || overlap < monW / 2 || !BarOnMonitor(t, r, mon, mi)) // not a bar of this monitor
                return;
            if (r.bottom < mi.rcMonitor.bottom - 2 || r.top < mi.rcMonitor.top + monH / 2) // not bottom-docked
                return;
            bandH = th;
        };
        consider(FindWindowW(L"Shell_TrayWnd", nullptr));
        for (HWND t = nullptr; bandH == 0 && (t = FindWindowExW(nullptr, t, L"Shell_SecondaryTrayWnd", nullptr));)
            consider(t);
        if (bandH == 0)
        { // no bar window found: an auto-hidden bar still reserves its usual height
            APPBARDATA abd{};
            abd.cbSize = sizeof(abd);
            if ((SHAppBarMessage(ABM_GETSTATE, &abd) & ABS_AUTOHIDE) != 0 && mi.rcWork.bottom >= mi.rcMonitor.bottom - 2)
                bandH = (int)std::lround(48.f * scale);
        }
        const int top = bandH > 0 ? mi.rcMonitor.bottom - bandH : mi.rcWork.bottom;
        return std::min<int>(top, mi.rcWork.bottom);
    }

    // True when the taskbar of this monitor is docked at the top; lineBelow is then the screen y flyouts rest below.
    static bool TaskbarOnTop(HMONITOR mon, const MONITORINFO &mi, int &lineBelow)
    {
        const int monW = mi.rcMonitor.right - mi.rcMonitor.left, monH = mi.rcMonitor.bottom - mi.rcMonitor.top;
        bool top = false;
        auto consider = [&](HWND t)
        {
            RECT r{};
            if (top || !t || !IsWindowVisible(t) || !GetWindowRect(t, &r))
                return;
            const int th = r.bottom - r.top;
            const int overlap = std::min<int>(r.right, mi.rcMonitor.right) - std::max<int>(r.left, mi.rcMonitor.left);
            if (th < 24 || th > monH / 3 || overlap < monW / 2 || r.top > mi.rcMonitor.top + 2 || r.bottom > mi.rcMonitor.top + monH / 2 ||
                !BarOnMonitor(t, r, mon, mi))
                return;
            top = true; // an auto-hidden bar keeps its full height, only a sliver is on screen
            lineBelow = std::max<int>(mi.rcWork.top, mi.rcMonitor.top + th);
        };
        consider(FindWindowW(L"Shell_TrayWnd", nullptr));
        for (HWND t = nullptr; !top && (t = FindWindowExW(nullptr, t, L"Shell_SecondaryTrayWnd", nullptr));)
            consider(t);
        return top;
    }
    // Left edge of a flyout. "Panel position" is the distance in screen pixels from the right edge: 0 is the default corner,
    // the largest value puts the panel against the left edge.
    static int FlyoutLeft(const MONITORINFO &mi, int w, int margin)
    {
        return std::max<int>(mi.rcWork.right - w - margin - td::g_set.panelX.load(), mi.rcWork.left + margin);
    }

    // ---- fonts / text -------------------------------------------------------------------------
    static bool FontExists(const wchar_t *name)
    {
        IDWriteFontCollection *coll = nullptr;
        if (FAILED(g_dw->GetSystemFontCollection(&coll, FALSE)) || !coll)
            return false;
        UINT32 idx = 0;
        BOOL exists = FALSE;
        coll->FindFamilyName(name, &idx, &exists);
        coll->Release();
        return exists != FALSE;
    }

    static IDWriteTextFormat *GetFormat(float size, int weight, int halign, int valign, bool icon, bool wrap = false)
    {
        wchar_t key[64];
        _snwprintf(key, 64, L"%d|%d|%d|%d|%d|%d", (int)(size * 10), weight, halign, valign, icon ? 1 : 0, wrap ? 1 : 0);
        key[63] = 0;
        auto it = g_fmt.find(key);
        if (it != g_fmt.end())
            return it->second;
        IDWriteTextFormat *f = nullptr;
        HRESULT hr = g_dw->CreateTextFormat((icon ? g_iconFont : g_uiFont).c_str(), nullptr, (DWRITE_FONT_WEIGHT)weight,
                                            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size, L"en-us", &f);
        if (FAILED(hr) || !f)
            return nullptr;
        f->SetTextAlignment(halign == 0   ? DWRITE_TEXT_ALIGNMENT_LEADING
                            : halign == 1 ? DWRITE_TEXT_ALIGNMENT_CENTER
                                          : DWRITE_TEXT_ALIGNMENT_TRAILING);
        f->SetParagraphAlignment(valign == 0 ? DWRITE_PARAGRAPH_ALIGNMENT_NEAR : DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        f->SetWordWrapping(wrap ? DWRITE_WORD_WRAPPING_WRAP : DWRITE_WORD_WRAPPING_NO_WRAP);
        g_fmt[key] = f;
        return f;
    }

    static float MeasureText(const std::wstring &s, float size, int weight)
    {
        IDWriteTextFormat *f = GetFormat(size, weight, 0, 0, false);
        if (!f)
            return (float)s.size() * size * 0.55f;
        IDWriteTextLayout *tl = nullptr;
        if (FAILED(g_dw->CreateTextLayout(s.c_str(), (UINT32)s.size(), f, 1000.f, 100.f, &tl)) || !tl)
            return (float)s.size() * size * 0.55f;
        DWRITE_TEXT_METRICS m{};
        tl->GetMetrics(&m);
        tl->Release();
        return m.widthIncludingTrailingWhitespace;
    }

    // Shortens s with an ellipsis so that it fits in maxW.
    static std::wstring FitText(const std::wstring &s, float size, int weight, float maxW)
    {
        if (s.empty() || MeasureText(s, size, weight) <= maxW)
            return s;
        size_t lo = 0, hi = s.size();
        while (lo < hi)
        {
            const size_t mid = (lo + hi + 1) / 2;
            if (MeasureText(s.substr(0, mid) + L"\u2026", size, weight) <= maxW)
                lo = mid;
            else
                hi = mid - 1;
        }
        return s.substr(0, lo) + L"\u2026";
    }

    static void ReleaseFormats()
    {
        for (auto &kv : g_fmt)
            if (kv.second)
                kv.second->Release();
        g_fmt.clear();
    }

    // ---- base window ---------------------------------------------------------------------------
    struct Hit
    {
        D2D1_RECT_F r;
        int id;
        int param;
    };

    static void RouteTouchpadTo(HWND target); // defined after SetTouchpadWindowCapability

    class UiWindow
    {
    public:
        HWND hwnd = nullptr;
        ID2D1HwndRenderTarget *rt = nullptr;
        ID2D1SolidColorBrush *br = nullptr;
        UINT dpi = 96;
        Palette pal = LoadPalette();
        std::vector<Hit> hits;
        int hoverId = 0, hoverParam = 0, downId = 0, downParam = 0;
        bool tracking = false;
        bool ownedByWindow = false;
        // touchpad gesture state
        struct TpContact
        {
            POINT himetric{};
            ULONGLONG tick = 0;
        };
        std::map<UINT32, TpContact> tpContacts;
        bool tpHaveCentroid = false, tpScrolling = false;
        float tpCx = 0.f, tpCy = 0.f, tpVelX = 0.f, tpVelY = 0.f, tpLastX = 0.f, tpLastY = 0.f;
        // Recent centroid movements (DIP), kept for ~120 ms: the release velocity is measured over them.
        struct TpSample
        {
            ULONGLONG t;
            float dx, dy;
        };
        std::vector<TpSample> tpSamples;
        ULONGLONG tpLastMove = 0;
        ULONGLONG lastTouchpadTick = 0; // wheel messages that duplicate a tracked gesture are ignored for a moment
        bool alphaTarget = false;       // per-pixel alpha render target (acrylic panel)
        // Grayscale text anti-aliasing for every translucent surface. ClearType writes colour fringes and
        // invalid premultiplied pixels into the alpha channel; DWM then shows them as black / white
        // "static" that shimmers while the content moves.
        bool grayText = false;
        float masterOpacity = 1.f; // fades everything drawn (used when alphaTarget is on)
        // Touch/pen contacts are handled here so a tap stays a normal click while a drag becomes
        // a native-feeling pan (axis 1 = vertical, 2 = horizontal; chosen by the derived window).
        UINT32 activePointerId = 0;
        bool pointerContact = false, pointerPanning = false, pointerRightDown = false;
        int pointerPanAxis = 0;
        float pointerDownX = 0.f, pointerDownY = 0.f, pointerLastX = 0.f, pointerLastY = 0.f;
        int pointerDownHitId = 0, pointerDownHitParam = 0;
        float drawOpacity = 1.f;
        struct HoverTrack
        {
            float from = 0.f, to = 0.f;
            ULONGLONG started = 0;
        };
        std::map<std::pair<int, int>, HoverTrack> hoverTracks;
        struct ToggleTrack
        {
            float from = 0.f, to = 0.f;
            ULONGLONG started = 0;
            bool initialized = false;
        };
        std::map<std::pair<int, int>, ToggleTrack> toggleTracks;

        virtual ~UiWindow() { ReleaseTarget(); }
        virtual void Paint() = 0;
        virtual void OnClick(int id, int param, bool right) = 0;
        // delta follows WM_MOUSEWHEEL (positive = wheel up / right); works for wheel, touchpad and pen.
        virtual void OnWheel(int /*delta*/, float /*x*/, float /*y*/, bool /*horizontal*/) {}
        virtual int PointerPanAxisAt(float /*x*/, float /*y*/) const { return 0; }
        // dx/dy are finger movement since the last event, in DIPs.
        virtual void OnPointerPan(float /*dx*/, float /*dy*/, float /*x*/, float /*y*/) {}
        virtual void OnPointerPanEnd() {} // finger / pen lifted after a pan (used for momentum)
        // Two-finger precision-touchpad scrolling, tracked from the raw touchpad pointers (see HandleTouchpadPointer).
        virtual void OnTouchpadScroll(float /*dxDip*/, float /*dyDip*/, float /*x*/, float /*y*/) {}
        virtual void OnTouchpadScrollEnd(float /*vxDipPerMs*/, float /*vyDipPerMs*/, float /*x*/, float /*y*/) {}
        virtual void OnDpiChanged() {}
        virtual bool DeferDpiChange() const { return false; } // true: ignore WM_DPICHANGED for now (a flyout sliding across monitors)
        // Maps pointer coordinates into a translated/scrolling content surface before hit-testing.
        virtual float HitTestY(float y) const { return y; }

        float Scale() const { return dpi / 96.f; }

        // Velocity (DIP/ms) of the last ~100 ms of finger movement: the displacement after the oldest sample divided by
        // the time since it. A finger that slowed down or rested before lifting therefore yields little or no momentum,
        // and one noisy report cannot throw the estimate.
        void EstimateTouchpadVelocity(float &vx, float &vy) const
        {
            vx = vy = 0.f;
            if (tpSamples.size() < 2)
                return;
            const ULONGLONG tEnd = tpSamples.back().t;
            size_t first = tpSamples.size() - 1;
            while (first > 0 && tEnd - tpSamples[first - 1].t <= 100)
                --first;
            const float span = (float)(tEnd - tpSamples[first].t);
            if (first + 1 >= tpSamples.size() || span < 12.f)
                return;
            float sx = 0.f, sy = 0.f;
            for (size_t i = first + 1; i < tpSamples.size(); ++i)
            {
                sx += tpSamples[i].dx;
                sy += tpSamples[i].dy;
            }
            vx = sx / span;
            vy = sy / span;
        }

        void EndTouchpadGesture()
        {
            if (tpScrolling)
            {
                const bool fresh = MonoMs() - tpLastMove < 90; // a rested finger carries no momentum
                if (fresh)
                    EstimateTouchpadVelocity(tpVelX, tpVelY);
                else
                    tpVelX = tpVelY = 0.f;
                OnTouchpadScrollEnd(tpVelX, tpVelY, tpLastX, tpLastY);
            }
            tpSamples.clear();
            tpScrolling = false;
            tpHaveCentroid = false;
            tpVelX = tpVelY = 0.f;
            tpLastMove = 0; // do not let a previous gesture's timestamp skew the next velocity sample
        }

        // Windows delivers a precision touchpad to applications as PT_TOUCHPAD pointers with no wheel messages
        // and no usable gesture API on some systems. Each contact is tracked by pointer id from its HIMETRIC
        // position; the movement of the centroid of two or more fingers becomes scroll deltas.
        // Returns true if the pointer was a touchpad pointer (the caller still lets Windows process it so the
        // cursor and clicks keep working).
        bool HandleTouchpadPointer(UINT msg, WPARAM wp)
        {
            const UINT32 id = GET_POINTERID_WPARAM(wp);
            POINTER_INPUT_TYPE type{};
            if (!GetPointerType(id, &type) || (int)type != 5 /*PT_TOUCHPAD*/)
                return false;
            POINTER_INFO info{};
            if (!GetPointerInfo(id, &info))
                return true;
            const ULONGLONG now = MonoMs();
            for (auto it = tpContacts.begin(); it != tpContacts.end();) // forget contacts whose UP was lost
                if (now - it->second.tick > 600)
                    it = tpContacts.erase(it);
                else
                    ++it;

            const bool down = msg != WM_POINTERUP && (info.pointerFlags & POINTER_FLAG_INCONTACT);
            if (!down)
            {
                tpContacts.erase(id);
                if (tpContacts.size() < 2)
                    EndTouchpadGesture();
                else
                    tpHaveCentroid = false;
                return true;
            }
            const bool isNew = tpContacts.find(id) == tpContacts.end();
            tpContacts[id] = TpContact{info.ptHimetricLocation, now};
            if (isNew)
                tpHaveCentroid = false; // the finger count changed: restart from the new centroid
            if (tpContacts.size() < 2)
            {
                EndTouchpadGesture();
                return true;
            }
            float cx = 0.f, cy = 0.f;
            for (auto &c : tpContacts)
            {
                cx += (float)c.second.himetric.x;
                cy += (float)c.second.himetric.y;
            }
            cx /= (float)tpContacts.size();
            cy /= (float)tpContacts.size();
            if (tpHaveCentroid)
            {
                // 2540 HIMETRIC = 1 inch = 96 DIP. The content follows the fingers 1:1 (kTouchpadGain = 1).
                const float k = 96.f / 2540.f * kTouchpadGain;
                const float dx = (cx - tpCx) * k, dy = (cy - tpCy) * k;
                if (dx != 0.f || dy != 0.f)
                {
                    tpSamples.push_back(TpSample{now, dx, dy});
                    while (tpSamples.size() > 1 && now - tpSamples.front().t > 120)
                        tpSamples.erase(tpSamples.begin());
                    tpLastMove = now;
                    lastTouchpadTick = now;
                    ClientDip(info.ptPixelLocation, tpLastX, tpLastY);
                    tpScrolling = true;
                    OnTouchpadScroll(dx, dy, tpLastX, tpLastY);
                }
            }
            tpCx = cx;
            tpCy = cy;
            tpHaveCentroid = true;
            return true;
        }

        virtual void ReleaseTarget()
        {
            if (br)
            {
                br->Release();
                br = nullptr;
            }
            if (rt)
            {
                rt->Release();
                rt = nullptr;
            }
        }

        bool EnsureTarget()
        {
            if (rt)
                return true;
            if (!g_d2d || !hwnd)
                return false;
            RECT rc;
            GetClientRect(hwnd, &rc);
            D2D1_HWND_RENDER_TARGET_PROPERTIES hp{};
            hp.hwnd = hwnd;
            hp.pixelSize.width = (UINT32)std::max<LONG>(1, rc.right - rc.left);
            hp.pixelSize.height = (UINT32)std::max<LONG>(1, rc.bottom - rc.top);
            hp.presentOptions = D2D1_PRESENT_OPTIONS_IMMEDIATELY; // never wait for v-sync inside EndDraw: the frame clock paces us
            for (int attempt = 0; attempt < 2 && !rt; ++attempt)
            {
                D2D1_RENDER_TARGET_PROPERTIES rtp{};
                rtp.type = D2D1_RENDER_TARGET_TYPE_DEFAULT;
                const bool premul = alphaTarget && attempt == 0;
                rtp.pixelFormat.format = premul ? DXGI_FORMAT_B8G8R8A8_UNORM : DXGI_FORMAT_UNKNOWN;
                rtp.pixelFormat.alphaMode = premul ? D2D1_ALPHA_MODE_PREMULTIPLIED : D2D1_ALPHA_MODE_UNKNOWN;
                rtp.usage = D2D1_RENDER_TARGET_USAGE_NONE;
                rtp.minLevel = D2D1_FEATURE_LEVEL_DEFAULT;
                if (FAILED(g_d2d->CreateHwndRenderTarget(&rtp, &hp, &rt)))
                    rt = nullptr;
                if (!premul)
                    break;
            }
            if (!rt)
                return false;
            rt->SetDpi((float)dpi, (float)dpi);
            rt->SetTextAntialiasMode(grayText || alphaTarget ? D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE : D2D1_TEXT_ANTIALIAS_MODE_DEFAULT);
            Col c = pal.text;
            if (FAILED(rt->CreateSolidColorBrush(&c, nullptr, &br)) || !br)
            {
                ReleaseTarget();
                return false;
            }
            return true;
        }

        void Render()
        {
            if (!EnsureTarget())
                return;
            hits.clear();
            rt->BeginDraw();
            Col clear = alphaTarget ? C(0, 0, 0, 0) : pal.bg;
            rt->Clear(&clear);
            if (alphaTarget)
            { // translucent surface painted with straight alpha over the acrylic backdrop
                drawOpacity = 1.f;
                const D2D1_SIZE_F sz = rt->GetSize(); // exactly the surface, no oversized geometry
                Fill(RF(0, 0, sz.width, sz.height), pal.bg);
            }
            Paint();
            if (rt->EndDraw() == D2DERR_RECREATE_TARGET)
                ReleaseTarget();
        }

        void Invalidate()
        {
            if (hwnd)
                InvalidateRect(hwnd, nullptr, FALSE);
        }

        float TrackValue(const HoverTrack &t) const
        {
            float v = EaseInOutCubic((float)(MonoMsD() - (double)t.started) / 115.f);
            return t.from + (t.to - t.from) * v;
        }

        void SetHoverTarget(int id, int param)
        {
            if (id == hoverId && param == hoverParam)
                return;
            const ULONGLONG now = MonoMs();
            auto retarget = [&](int i, int p, float to, float defFrom)
            {
                const auto key = std::make_pair(i, p);
                auto it = hoverTracks.find(key);
                float from = it != hoverTracks.end() ? TrackValue(it->second) : defFrom;
                hoverTracks[key] = HoverTrack{from, to, now};
            };
            if (hoverId != 0)
                retarget(hoverId, hoverParam, 0.f, 1.f);
            if (id != 0)
                retarget(id, param, 1.f, 0.f);
            hoverId = id;
            hoverParam = param;
            // No Invalidate here: the frame clock steps the hover animation and repaints on its next tick. An extra WM_PAINT would render and
            // present a second, unpaced frame inside the same refresh (the mouse message arrives at an arbitrary moment), and that
            // un-synchronised present is what the immediate-present target can show half-composed.
            if (hwnd)
                StartFrames(hwnd, TIMER_INTERACTION_ANIM);
            else
                Invalidate();
        }

        float HoverAmount(int id, int param = 0) const
        {
            if (id == 0)
                return 0.f;
            auto it = hoverTracks.find(std::make_pair(id, param));
            if (it == hoverTracks.end())
                return (id == hoverId && param == hoverParam) ? 1.f : 0.f;
            return TrackValue(it->second);
        }

        void AdvanceHoverAnimation()
        {
            const ULONGLONG now = MonoMs();
            bool running = false;
            for (auto it = hoverTracks.begin(); it != hoverTracks.end();)
            {
                if (now - it->second.started < 115)
                {
                    running = true;
                    ++it;
                }
                else
                    it = hoverTracks.erase(it);
            }
            for (auto &item : toggleTracks)
            {
                ToggleTrack &track = item.second;
                if (!track.started)
                    continue;
                if (now - track.started < 180)
                    running = true;
                else
                {
                    track.from = track.to;
                    track.started = 0;
                }
            }
            if (!running && hwnd)
                StopFrames(hwnd, TIMER_INTERACTION_ANIM);
            Invalidate();
        }

        // ---- drawing helpers (all in DIPs) ----
        void Color(Col c)
        {
            c.a *= Clamp01(drawOpacity) * Clamp01(masterOpacity);
            br->SetColor(&c);
        }
        void Fill(D2D1_RECT_F r, Col c)
        {
            Color(c);
            rt->FillRectangle(&r, br);
        }
        void RoundFill(D2D1_RECT_F r, float rad, Col c)
        {
            Color(c);
            D2D1_ROUNDED_RECT rr{r, rad, rad};
            rt->FillRoundedRectangle(&rr, br);
        }
        void RoundStroke(D2D1_RECT_F r, float rad, Col c, float w = 1.f)
        {
            Color(c);
            D2D1_ROUNDED_RECT rr{D2D1_RECT_F{r.left + w / 2, r.top + w / 2, r.right - w / 2, r.bottom - w / 2}, rad, rad};
            rt->DrawRoundedRectangle(&rr, br, w, nullptr);
        }
        void Circle(float cx, float cy, float rad, Col c)
        {
            Color(c);
            D2D1_ELLIPSE e{D2D1_POINT_2F{cx, cy}, rad, rad};
            rt->FillEllipse(&e, br);
        }
        void CircleStroke(float cx, float cy, float rad, Col c, float w)
        {
            Color(c);
            D2D1_ELLIPSE e{D2D1_POINT_2F{cx, cy}, rad, rad};
            rt->DrawEllipse(&e, br, w, nullptr);
        }
        void Line(float x1, float y1, float x2, float y2, Col c, float w = 1.f)
        {
            Color(c);
            rt->DrawLine(D2D1_POINT_2F{x1, y1}, D2D1_POINT_2F{x2, y2}, br, w, nullptr);
        }
        void Text(const std::wstring &s, D2D1_RECT_F r, float size, int weight, Col c, int halign = 0, int valign = 1,
                  bool icon = false, bool wrap = false)
        {
            if (s.empty())
                return;
            IDWriteTextFormat *f = GetFormat(size, weight, halign, valign, icon, wrap);
            if (!f)
                return;
            Color(c);
            rt->DrawText(s.c_str(), (UINT32)s.size(), f, &r, br, D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);
        }
        void AddHit(D2D1_RECT_F r, int id, int param = 0) { hits.push_back({r, id, param}); }
        bool IsHover(int id, int param = 0) const { return hoverId == id && hoverParam == param; }

        // style: 0 card, 1 accent, 2 flat, 3 danger
        void Btn(D2D1_RECT_F r, int id, int param, const std::wstring &label, int style, float size = 14.f)
        {
            const float hov = HoverAmount(id, param);
            Col fill, fg = pal.text;
            if (style == 1)
            {
                fill = Mix(pal.accent, pal.accentHover, hov);
                fg = pal.onAccent;
            }
            else if (style == 3)
            {
                fill = Mix(pal.danger, pal.dangerHover, hov);
                fg = Hex(0xFFFFFF);
            }
            else if (style == 0)
                fill = Mix(pal.card, pal.cardHover, hov);
            else
                fill = Fade(pal.cardHover, hov);
            RoundFill(r, 6.f, fill);
            if (style == 0)
                RoundStroke(r, 6.f, pal.border, 1.f);
            Text(label, r, size, 600, fg, 1, 1);
            AddHit(r, id, param);
        }
        void Chip(D2D1_RECT_F r, int id, int param, const std::wstring &label, bool selected)
        {
            const float hov = HoverAmount(id, param);
            RoundFill(r, RH(r) / 2, selected ? Mix(pal.accent, pal.accentHover, hov) : Mix(pal.card, pal.cardHover, hov));
            if (!selected)
                RoundStroke(r, RH(r) / 2, pal.border, 1.f);
            Text(label, r, 12.f, selected ? 600 : 400, selected ? pal.onAccent : pal.text, 1, 1);
            AddHit(r, id, param);
        }
        void IconBtn(float cx, float cy, float diam, int id, int param, const wchar_t *glyph, int style, float glyphSize = 16.f)
        {
            D2D1_RECT_F r = RF(cx - diam / 2, cy - diam / 2, diam, diam);
            const float hov = HoverAmount(id, param);
            Col fill, fg = pal.text;
            if (style == 1)
            {
                fill = Mix(pal.accent, pal.accentHover, hov);
                fg = pal.onAccent;
            }
            else if (style == 3)
            {
                fill = Mix(pal.danger, pal.dangerHover, hov);
                fg = Hex(0xFFFFFF);
            }
            else
                fill = Mix(pal.card, pal.cardHover, hov);
            Circle(cx, cy, diam / 2, fill);
            if (style == 0)
                CircleStroke(cx, cy, diam / 2 - 0.5f, pal.border, 1.f);
            Text(glyph, r, glyphSize, 400, fg, 1, 1, true);
            AddHit(r, id, param);
        }
        void FlatIcon(D2D1_RECT_F r, int id, int param, const wchar_t *glyph, float glyphSize = 14.f)
        {
            const float hov = HoverAmount(id, param);
            if (hov > 0.001f)
                RoundFill(r, 6.f, Fade(pal.cardHover, hov));
            Text(glyph, r, glyphSize, 400, pal.text, 1, 1, true);
            AddHit(r, id, param);
        }
        void Toggle(float x, float y, int id, bool on, int param = 0)
        {
            D2D1_RECT_F r = RF(x, y, 40.f, 20.f);
            const auto key = std::make_pair(id, param);
            const float target = on ? 1.f : 0.f;
            ToggleTrack &track = toggleTracks[key];
            auto sample = [&]()
            {
                if (!track.started)
                    return track.to;
                return track.from + (track.to - track.from) * EaseOutCubic((float)(MonoMs() - track.started) / 180.f);
            };
            if (!track.initialized)
            {
                track.from = track.to = target;
                track.started = 0;
                track.initialized = true;
            }
            else if (std::fabs(track.to - target) > 0.001f)
            {
                track.from = sample();
                track.to = target;
                track.started = MonoMs();
                if (hwnd)
                    StartFrames(hwnd, TIMER_INTERACTION_ANIM);
            }
            float position = sample();
            if (track.started && MonoMs() - track.started >= 180)
            {
                track.from = track.to;
                track.started = 0;
                position = track.to;
            }
            const float hov = HoverAmount(id, param);
            Col trackFill = Mix(Fade(pal.accent, 0.f), pal.accent, position);
            trackFill = Mix(trackFill, pal.accentHover, hov * position);
            RoundFill(r, 10.f, trackFill);
            RoundStroke(r, 10.f, Mix(pal.sub, pal.accent, position), 1.2f);
            Circle(x + 10.f + 20.f * position, y + 10.f, 5.6f + 0.8f * hov, Mix(pal.sub, pal.onAccent, position));
            AddHit(D2D1_RECT_F{x - 6, y - 6, x + 46, y + 26}, id, param);
        }
        void Progress(D2D1_RECT_F r, float frac)
        {
            RoundFill(r, RH(r) / 2, pal.track);
            frac = Clamp01(frac);
            if (frac > 0.f)
            {
                D2D1_RECT_F f = r;
                f.right = r.left + std::max(RH(r), RW(r) * frac);
                RoundFill(f, RH(r) / 2, pal.accent);
            }
        }

        // ---- input ----
        bool HitAt(float x, float y, int &id, int &param) const
        {
            y = HitTestY(y);
            for (size_t i = hits.size(); i-- > 0;)
            {
                const Hit &h = hits[i];
                if (x >= h.r.left && x < h.r.right && y >= h.r.top && y < h.r.bottom)
                {
                    id = h.id;
                    param = h.param;
                    return true;
                }
            }
            return false;
        }

        // Screen-space pointer position (physical px) -> client DIPs.
        void ClientDip(POINT pt, float &x, float &y) const
        {
            ScreenToClient(hwnd, &pt);
            x = pt.x * 96.f / dpi;
            y = pt.y * 96.f / dpi;
        }

        virtual LRESULT HandleMessage(UINT msg, WPARAM wp, LPARAM lp)
        {
            switch (msg)
            {
            case WM_ERASEBKGND:
                return 1;
            case WM_TIMER:
                if (wp == TIMER_INTERACTION_ANIM)
                {
                    AdvanceHoverAnimation();
                    return 0;
                }
                break;
            case WM_PAINT:
            {
                PAINTSTRUCT ps;
                BeginPaint(hwnd, &ps);
                Render();
                EndPaint(hwnd, &ps);
                return 0;
            }
            case WM_SIZE:
                if (rt)
                {
                    RECT rc;
                    GetClientRect(hwnd, &rc);
                    D2D1_SIZE_U sz{(UINT32)std::max<LONG>(1, rc.right), (UINT32)std::max<LONG>(1, rc.bottom)};
                    rt->Resize(&sz);
                    InvalidateRect(hwnd, nullptr, FALSE); // a resized target comes back empty: always repaint it
                }
                return 0;
            case WM_DPICHANGED:
                if (DeferDpiChange() && (UINT)HIWORD(wp) != dpi)
                    return 0; // the window only passes over the neighbouring monitor on its way in; it ends on its own one
                dpi = HIWORD(wp);
                ReleaseTarget();
                OnDpiChanged();
                Invalidate();
                return 0;
            case WM_MOUSEMOVE:
            {
                if (IsFlyoutHwnd(hwnd))
                    RouteTouchpadTo(hwnd); // the cursor is over the panel surface itself, not a child edit
                if (!tracking)
                {
                    TRACKMOUSEEVENT t{sizeof(t), TME_LEAVE, hwnd, 0};
                    TrackMouseEvent(&t);
                    tracking = true;
                }
                float x = GET_X_LPARAM(lp) * 96.f / dpi, y = GET_Y_LPARAM(lp) * 96.f / dpi;
                int id = 0, p = 0;
                HitAt(x, y, id, p);
                if (id != hoverId || p != hoverParam)
                    SetHoverTarget(id, p);
                return 0;
            }
            case WM_MOUSELEAVE:
                tracking = false;
                if (hoverId)
                    SetHoverTarget(0, 0);
                return 0;
            // Wheel input from a mouse, a precision touchpad (many small deltas) or a pen. Both the
            // legacy and the pointer flavours are handled so no input device is ever dropped.
            case WM_MOUSEWHEEL:
            case WM_MOUSEHWHEEL:
            case WM_POINTERWHEEL:
            case WM_POINTERHWHEEL:
            case WM_UI_WHEEL:
            case WM_UI_HWHEEL:
            {
                const bool horizontal = msg == WM_MOUSEHWHEEL || msg == WM_POINTERHWHEEL || msg == WM_UI_HWHEEL;
                const bool viaHook = msg == WM_UI_WHEEL || msg == WM_UI_HWHEEL;
                const int delta = viaHook ? (int)(INT_PTR)wp : (int)GET_WHEEL_DELTA_WPARAM(wp);
                if (!viaHook && MonoMs() - lastTouchpadTick < 350)
                    return 0; // suppress only a possible OS-generated duplicate, never the physical-mouse hook route
                static int logged = 0;
                if (logged < 12)
                {
                    ++logged;
                    Wh_Log(L"wheel delta=%d via %s", delta, viaHook ? L"mouse hook" : L"window message");
                }
                float x, y;
                ClientDip(POINT{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)}, x, y);
                OnWheel(delta, x, y, horizontal);
                return 0;
            }
            case WM_POINTERDOWN:
            {
                if (HandleTouchpadPointer(msg, wp))
                    break;
                const UINT32 pointerId = GET_POINTERID_WPARAM(wp);
                POINTER_INPUT_TYPE pointerType{};
                POINTER_INFO info{};
                if (!GetPointerType(pointerId, &pointerType) || (pointerType != PT_TOUCH && pointerType != PT_PEN) ||
                    !GetPointerInfo(pointerId, &info))
                    break;
                float x, y;
                ClientDip(info.ptPixelLocation, x, y);
                activePointerId = pointerId;
                pointerContact = true;
                pointerPanning = false;
                pointerRightDown = (info.pointerFlags & POINTER_FLAG_SECONDBUTTON) != 0;
                pointerDownX = pointerLastX = x;
                pointerDownY = pointerLastY = y;
                pointerDownHitId = pointerDownHitParam = 0;
                HitAt(x, y, pointerDownHitId, pointerDownHitParam);
                pointerPanAxis = PointerPanAxisAt(x, y);
                if (pointerPanAxis)
                {
                    SetCapture(hwnd);
                    return 0;
                }
                // Non-scrollable areas keep Windows' normal pen/touch mouse-compatibility behaviour.
                pointerContact = false;
                activePointerId = 0;
                break;
            }
            case WM_POINTERUPDATE:
            {
                if (HandleTouchpadPointer(msg, wp))
                    break;
                const UINT32 pointerId = GET_POINTERID_WPARAM(wp);
                if (!pointerContact || pointerId != activePointerId)
                    break;
                POINTER_INFO info{};
                if (!GetPointerInfo(pointerId, &info) || !(info.pointerFlags & POINTER_FLAG_INCONTACT))
                    return 0;
                float x, y;
                ClientDip(info.ptPixelLocation, x, y);
                const float dx = x - pointerDownX, dy = y - pointerDownY;
                if (!pointerPanning)
                {
                    const bool vert = pointerPanAxis == 1 && std::fabs(dy) >= 7.f && std::fabs(dy) >= std::fabs(dx) * 0.8f;
                    const bool horz = pointerPanAxis == 2 && std::fabs(dx) >= 7.f && std::fabs(dx) >= std::fabs(dy) * 0.8f;
                    if (vert || horz)
                    {
                        pointerPanning = true;
                        pointerDownHitId = pointerDownHitParam = 0;
                    }
                }
                if (pointerPanning)
                    OnPointerPan(x - pointerLastX, y - pointerLastY, x, y);
                pointerLastX = x;
                pointerLastY = y;
                return 0;
            }
            case WM_POINTERUP:
            {
                if (HandleTouchpadPointer(msg, wp))
                    break;
                const UINT32 pointerId = GET_POINTERID_WPARAM(wp);
                if (!pointerContact || pointerId != activePointerId)
                    break;
                // lParam carries the screen position too: a reliable tap location if the pointer info expired.
                POINT pt{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
                POINTER_INFO info{};
                if (GetPointerInfo(pointerId, &info))
                    pt = info.ptPixelLocation;
                if (GetCapture() == hwnd)
                    ReleaseCapture();
                if (pointerPanning)
                    OnPointerPanEnd();
                if (!pointerPanning)
                {
                    float x, y;
                    ClientDip(pt, x, y);
                    int id = 0, param = 0;
                    HitAt(x, y, id, param);
                    if (id != 0 && id == pointerDownHitId && param == pointerDownHitParam)
                        OnClick(id, param, pointerRightDown);
                }
                pointerContact = pointerPanning = pointerRightDown = false;
                activePointerId = 0;
                pointerDownHitId = pointerDownHitParam = 0;
                return 0;
            }
            case WM_POINTERCAPTURECHANGED:
                pointerContact = pointerPanning = pointerRightDown = false;
                activePointerId = 0;
                pointerDownHitId = pointerDownHitParam = 0;
                return 0;
            case WM_CAPTURECHANGED:
                if (lp && (HWND)lp != hwnd) // another window took the mouse in the middle of a press: nothing is held any more
                    downId = downParam = 0;
                return 0;
            case WM_CANCELMODE:
                downId = downParam = 0;
                break;
            case WM_LBUTTONDOWN:
            {
                SetCapture(hwnd);
                float x = GET_X_LPARAM(lp) * 96.f / dpi, y = GET_Y_LPARAM(lp) * 96.f / dpi;
                downId = 0;
                downParam = 0;
                HitAt(x, y, downId, downParam);
                return 0;
            }
            case WM_LBUTTONUP:
            case WM_RBUTTONUP:
            {
                if (msg == WM_LBUTTONUP && GetCapture() == hwnd)
                    ReleaseCapture();
                float x = GET_X_LPARAM(lp) * 96.f / dpi, y = GET_Y_LPARAM(lp) * 96.f / dpi;
                int id = 0, p = 0;
                HitAt(x, y, id, p);
                bool right = msg == WM_RBUTTONUP;
                bool ok = id != 0 && (right || (id == downId && p == downParam));
                downId = 0;
                downParam = 0;
                if (ok)
                    OnClick(id, p, right);
                return 0;
            }
            }
            return DefWindowProcW(hwnd, msg, wp, lp);
        }
    };

    // Windows 11 precision-touchpad opt-in. Without registering the panel HWND, Windows does not
    // guarantee that PT_TOUCHPAD pointer messages reach HandleTouchpadPointer, even though the raw
    // pointer-contact tracker itself is implemented correctly. Resolve the API dynamically so this
    // single-file mod does not depend on a newer Windows SDK declaration/import library.
    using WkRegisterTouchpadCapableWindow_t = BOOL(WINAPI *)(HWND, BOOL);
    static HWND g_touchpadCapableWindow = nullptr;

    static WkRegisterTouchpadCapableWindow_t ResolveRegisterTouchpadCapableWindow()
    {
        static WkRegisterTouchpadCapableWindow_t fn = []() -> WkRegisterTouchpadCapableWindow_t
        {
            HMODULE user32 = GetModuleHandleW(L"user32.dll");
            if (!user32)
                return nullptr;
            // Resolved by name only: an export that is not found simply disables the direct touchpad tracking
            // (two-finger scrolling then uses the wheel hook).
            return reinterpret_cast<WkRegisterTouchpadCapableWindow_t>(GetProcAddress(user32, "RegisterTouchpadCapableWindow"));
        }();
        return fn;
    }

    static bool SetTouchpadWindowCapability(HWND hwnd, BOOL enable)
    {
        auto fn = ResolveRegisterTouchpadCapableWindow();
        return hwnd && fn && fn(hwnd, enable) != FALSE;
    }

    // Precision-touchpad pointers are only delivered to the window that is registered as touchpad-capable, and the
    // registration is last-caller-wins. Child EDIT controls (the notes editor) therefore never saw the two-finger
    // gesture. The registration is handed to whichever of the two (panel surface / body editor) is under the cursor.
    static HWND g_touchpadPanelWindow = nullptr; // the panel HWND that owns the registration lifetime
    // The registration exists only while the panel is on screen: it is taken when the panel opens and given back
    // when it has finished closing, so a hidden panel never holds on to the system's touchpad routing.
    static void RouteTouchpadTo(HWND target)
    {
        if (!target || !g_touchpadPanelWindow || target == g_touchpadCapableWindow)
            return;
        if (!IsWindowVisible(target))
            return;
        if (g_touchpadCapableWindow && IsWindow(g_touchpadCapableWindow))
            SetTouchpadWindowCapability(g_touchpadCapableWindow, FALSE);
        if (SetTouchpadWindowCapability(target, TRUE))
            g_touchpadCapableWindow = target;
        else if (IsWindowVisible(g_touchpadPanelWindow) && SetTouchpadWindowCapability(g_touchpadPanelWindow, TRUE))
            g_touchpadCapableWindow = g_touchpadPanelWindow;
        else
        {
            g_touchpadCapableWindow = nullptr;
            static bool logged = false;
            if (!logged)
            {
                logged = true;
                Wh_Log(L"touchpad-capable registration failed (%u); two-finger scrolling uses the wheel hook", GetLastError());
            }
        }
    }

    static void ReleaseTouchpadCapability()
    {
        if (g_touchpadCapableWindow && IsWindow(g_touchpadCapableWindow))
            SetTouchpadWindowCapability(g_touchpadCapableWindow, FALSE);
        g_touchpadCapableWindow = nullptr;
    }

    static LRESULT CALLBACK UiWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
    {
        UiWindow *self = nullptr;
        if (msg == WM_NCCREATE)
        {
            self = (UiWindow *)((CREATESTRUCTW *)lp)->lpCreateParams;
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)self);
            if (self)
                self->hwnd = hwnd;
        }
        else
        {
            self = (UiWindow *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
        }
        if (!self)
            return DefWindowProcW(hwnd, msg, wp, lp);
        if (msg == WM_NCDESTROY)
        {
            if (hwnd != g_touchpadPanelWindow && hwnd == g_touchpadCapableWindow)
            { // another flyout (the notification panel) held the touchpad registration
                SetTouchpadWindowCapability(hwnd, FALSE);
                g_touchpadCapableWindow = nullptr;
            }
            // Unregister before the HWND is destroyed. RegisterTouchpadCapableWindow is last-caller-wins,
            // so only undo the registration for the exact panel window we registered.
            if (hwnd == g_touchpadPanelWindow)
            {
                if (g_touchpadCapableWindow)
                {
                    if (g_touchpadCapableWindow != hwnd && IsWindow(g_touchpadCapableWindow))
                        SetTouchpadWindowCapability(g_touchpadCapableWindow, FALSE);
                    if (!SetTouchpadWindowCapability(hwnd, FALSE))
                        Wh_Log(L"touchpad-capable unregistration failed (%u)", GetLastError());
                }
                g_touchpadCapableWindow = nullptr;
                g_touchpadPanelWindow = nullptr;
            }
            LRESULT r = DefWindowProcW(hwnd, msg, wp, lp);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
            self->hwnd = nullptr;
            if (self->ownedByWindow)
                delete self;
            return r;
        }
        return self->HandleMessage(msg, wp, lp);
    }

    static void DwmStyle(HWND hwnd, const Palette &pal)
    {
        DWORD round = 2; // DWMWCP_ROUND
        DwmSetWindowAttribute(hwnd, 33, &round, sizeof(round));
        BOOL dark = pal.dark ? TRUE : FALSE; // DWMWA_USE_IMMERSIVE_DARK_MODE
        DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark));
        COLORREF b = pal.dark ? RGB(60, 60, 60) : RGB(224, 224, 224);
        DwmSetWindowAttribute(hwnd, 34, &b, sizeof(b)); // DWMWA_BORDER_COLOR
    }

    // SetWindowCompositionAttribute is undocumented, so it is resolved at runtime and only used
    // when the supported DWM system-backdrop attribute is unavailable (pre-22H2 Windows 11).
    struct TdAccentPolicy
    {
        int state;
        int flags;
        DWORD gradientColor;
        int animationId;
    };
    struct TdWindowCompositionAttribData
    {
        int attribute;
        void *data;
        SIZE_T size;
    };
    using TdSetWindowCompositionAttribute = BOOL(WINAPI *)(HWND, TdWindowCompositionAttribData *);

    static bool SetLegacyAcrylic(HWND hwnd, bool enabled, const Palette &pal)
    {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        auto setComposition = user32 ? reinterpret_cast<TdSetWindowCompositionAttribute>(
                                           GetProcAddress(user32, "SetWindowCompositionAttribute"))
                                     : nullptr;
        if (!setComposition)
            return false;
        TdAccentPolicy policy{};
        if (enabled)
        {
            policy.state = 4; // ACCENT_ENABLE_ACRYLICBLURBEHIND
            policy.flags = 2;
            auto ch = [](float v)
            { return (DWORD)std::min(255, std::max(0, (int)(v * 255.f))); };
            // AABBGGRR; the panel paints its own translucent tint, so the accent tint stays light.
            policy.gradientColor = (0x40u << 24) | (ch(pal.bg.b) << 16) | (ch(pal.bg.g) << 8) | ch(pal.bg.r);
        }
        TdWindowCompositionAttribData data{19, &policy, sizeof(policy)}; // WCA_ACCENT_POLICY
        return setComposition(hwnd, &data) != FALSE;
    }

    // Live blur of whatever is behind the window, set through the window's own composition attributes. Unlike the DWM
    // system backdrop (DWMWA_SYSTEMBACKDROP_TYPE) it is stored with the window, so it survives hiding and showing,
    // does not depend on the window being active, and is clipped by the window region. The panel paints the acrylic
    // tint itself on top of it.
    static bool SetLiveBlur(HWND hwnd, bool enabled)
    {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        auto setComposition = user32 ? reinterpret_cast<TdSetWindowCompositionAttribute>(
                                           GetProcAddress(user32, "SetWindowCompositionAttribute"))
                                     : nullptr;
        if (!setComposition)
            return false;
        TdAccentPolicy policy{};
        policy.state = enabled ? 3 : 0;                                  // ACCENT_ENABLE_BLURBEHIND / ACCENT_DISABLED
        TdWindowCompositionAttribData data{19, &policy, sizeof(policy)}; // WCA_ACCENT_POLICY
        return setComposition(hwnd, &data) != FALSE;
    }

    // Panel materials (mode): 0 = opaque layered window, 1 = simple transparency (layered, alpha 236, no blur),
    // 2 = acrylic: a non-layered per-pixel-alpha surface (frame extended over the whole client area)
    // on top of a live blur-behind of the desktop (SetLiveBlur) with the panel's own acrylic tint. Returns the resting layered alpha for modes 0 and 1.
    static BYTE ConfigureComposition(HWND hwnd, const Palette &pal, int mode)
    {
        if (!hwnd)
            return 255;
        LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        if (mode == 2)
        {
            // Acrylic needs a normal per-pixel-alpha HWND, not WS_EX_LAYERED. Apply the style change
            // after choosing the backdrop so the frame is redrawn with the new composition in one pass.
            const bool styleChanged = (ex & WS_EX_LAYERED) != 0;
            if (styleChanged)
                SetWindowLongPtrW(hwnd, GWL_EXSTYLE, ex & ~(LONG_PTR)WS_EX_LAYERED);
            MARGINS full{-1, -1, -1, -1};
            DwmExtendFrameIntoClientArea(hwnd, &full);
            const DWORD none = 1; // DWMSBT_NONE: the DWM system backdrop is not used (it went flat and ignored clipping)
            DwmSetWindowAttribute(hwnd, 38, &none, sizeof(none));
            SetLegacyAcrylic(hwnd, false, pal);
            if (!SetLiveBlur(hwnd, true))
            {                             // composition API unavailable: fall back to the system acrylic backdrop
                const DWORD backdrop = 3; // DWMSBT_TRANSIENTWINDOW (Desktop Acrylic)
                if (FAILED(DwmSetWindowAttribute(hwnd, 38, &backdrop, sizeof(backdrop))))
                    SetLegacyAcrylic(hwnd, true, pal);
            }
            if (styleChanged)
                SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
            return 255;
        }

        // Modes 0 and 1 intentionally have no DWM blur. Mode 1 is simple alpha transparency only.
        MARGINS none{0, 0, 0, 0};
        DwmExtendFrameIntoClientArea(hwnd, &none);
        const DWORD backdrop = 1; // DWMSBT_NONE
        DwmSetWindowAttribute(hwnd, 38, &backdrop, sizeof(backdrop));
        SetLegacyAcrylic(hwnd, false, pal);
        SetLiveBlur(hwnd, false);
        const BYTE alpha = mode == 1 ? 236 : 255;
        const bool styleChanged = (ex & WS_EX_LAYERED) == 0;
        if (styleChanged)
            SetWindowLongPtrW(hwnd, GWL_EXSTYLE, ex | WS_EX_LAYERED);
        SetLayeredWindowAttributes(hwnd, 0, alpha, LWA_ALPHA);
        if (styleChanged)
            SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
        return alpha;
    }

    // ---- wheel capture ---------------------------------------------------------------------------
    // Many laptop touchpads (precision and vendor drivers alike) never deliver their two-finger scroll to
    // this popup as window messages, although mouse wheels do. A low-level mouse hook sees every wheel
    // event wherever it is routed, so while the panel is open, wheel events over it are taken here and
    // handed to the panel directly. The hook exists only while the panel is visible.
    static HHOOK g_wheelHook = nullptr;

    static LRESULT CALLBACK LowLevelWheelProc(int code, WPARAM wp, LPARAM lp)
    {
        if (code == HC_ACTION && (wp == WM_MOUSEWHEEL || wp == WM_MOUSEHWHEEL))
        {
            const MSLLHOOKSTRUCT *m = (const MSLLHOOKSTRUCT *)lp;
            const HWND flyouts[2] = {g_panelWnd.load(), g_notifWnd.load()};
            for (HWND h : flyouts)
            {
                RECT r;
                if (h && IsWindowVisible(h) && GetWindowRect(h, &r) && PtInRect(&r, m->pt))
                {
                    HWND at = WindowFromPoint(m->pt);
                    if (at && (at == h || IsChild(h, at)))
                    {
                        PostMessageW(h, wp == WM_MOUSEWHEEL ? WM_UI_WHEEL : WM_UI_HWHEEL, (WPARAM)(INT_PTR)(short)HIWORD(m->mouseData),
                                     MAKELPARAM((WORD)(short)m->pt.x, (WORD)(short)m->pt.y));
                        return 1; // consumed: the flyout scrolls itself
                    }
                }
            }
        }
        return CallNextHookEx(nullptr, code, wp, lp);
    }
    static void InstallWheelHook()
    {
        if (g_wheelHook)
            return;
        g_wheelHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelWheelProc, ModInst(), 0);
        if (!g_wheelHook)
            Wh_Log(L"could not install the wheel hook (%u); wheel messages are used instead", GetLastError());
    }
    static void RemoveWheelHook()
    {
        if (g_wheelHook)
        {
            UnhookWindowsHookEx(g_wheelHook);
            g_wheelHook = nullptr;
        }
    }

    static bool RegisterUiClass()
    {
        if (g_uiClassRegistered)
            return true;
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.style = CS_DROPSHADOW;
        wc.lpfnWndProc = UiWndProc;
        wc.hInstance = ModInst();
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = kUiClass;
        if (!RegisterClassExW(&wc))
            return false;
        g_uiClassRegistered = true;
        return true;
    }

    // ============================================================================
    //  ALARM SOUNDS
    //  Built-in sounds are synthesised once (additive synthesis with per-partial decay)
    //  into an in-memory 16-bit WAV, so there are no files to ship and every sound loops
    //  seamlessly. Sound 0 keeps the classic Windows alarm file.
    // ============================================================================
    namespace snd
    {

        struct Timbre
        {
            int n;
            float ratio[6], amp[6], dec[6];
            float k, attack;
        };
        static const Timbre kTimbre[] = {
            /* 0 bell     */ {4, {1, 2.76f, 5.4f, 8.93f}, {1, .5f, .25f, .12f}, {1, 1.6f, 2.4f, 3.4f}, 1.7f, .004f},
            /* 1 marimba  */ {3, {1, 3.97f, 9.9f}, {1, .4f, .12f}, {1, 3.f, 6.f}, 5.5f, .003f},
            /* 2 harp     */ {5, {1, 2, 3, 4, 5}, {1, .55f, .3f, .18f, .1f}, {1, 1.3f, 1.6f, 2.f, 2.4f}, 2.8f, .003f},
            /* 3 pad      */ {3, {1, 2, 3}, {1, .3f, .12f}, {1, 1.4f, 2.f}, .75f, .5f},
            /* 4 digital  */ {2, {1, 2}, {1, .18f}, {1, 1.5f}, 9.f, .004f},
            /* 5 musicbox */ {3, {1, 2.01f, 4.98f}, {1, .45f, .2f}, {1, 2.f, 3.f}, 3.6f, .002f},
            /* 6 gong     */ {5, {1, 1.47f, 2.09f, 2.56f, 3.2f}, {1, .7f, .55f, .4f, .25f}, {1, 1.1f, 1.25f, 1.5f, 1.9f}, .65f, .02f},
        };

        struct Tone
        {
            float f, t, v;
            int tb;
        }; // frequency (Hz), start (s), volume, timbre
        struct Def
        {
            float total;
            std::vector<Tone> notes;
        };

        // Index = sound id - 1.
        static const std::vector<Def> kDefs = {
            /* 1 Crystal Bells */ {4.6f, {{1046.5f, 0, .9f, 0}, {1318.5f, .24f, .85f, 0}, {1568.f, .48f, .85f, 0}, {2093.f, .72f, .8f, 0}, {1568.f, 1.f, .65f, 0}, {1318.5f, 1.24f, .65f, 0}, {1046.5f, 1.5f, .6f, 0}}},
            /* 2 Soft Chimes   */ {5.0f, {{1318.5f, 0, .8f, 0}, {1046.5f, .6f, .75f, 0}, {784.f, 1.2f, .75f, 0}, {880.f, 1.8f, .65f, 0}, {1046.5f, 2.4f, .6f, 0}}},
            /* 3 Marimba       */ {3.4f, {{523.25f, 0, .9f, 1}, {659.25f, .2f, .9f, 1}, {784.f, .4f, .9f, 1}, {659.25f, .6f, .9f, 1}, {1046.5f, .8f, .9f, 1}, {784.f, 1.f, .9f, 1}, {659.25f, 1.2f, .9f, 1}, {784.f, 1.4f, .9f, 1}, {587.33f, 1.7f, .9f, 1}, {784.f, 1.9f, .9f, 1}, {987.77f, 2.1f, .9f, 1}, {784.f, 2.3f, .9f, 1}, {1174.7f, 2.5f, .9f, 1}}},
            /* 4 Golden Harp   */ {4.0f, {{523.25f, 0, .8f, 2}, {659.25f, .2f, .8f, 2}, {784.f, .4f, .8f, 2}, {987.77f, .6f, .8f, 2}, {1174.7f, .8f, .8f, 2}, {987.77f, 1.f, .7f, 2}, {784.f, 1.2f, .7f, 2}, {659.25f, 1.4f, .7f, 2}, {1046.5f, 1.8f, .9f, 2}, {1318.5f, 1.8f, .6f, 2}}},
            /* 5 Sunrise       */ {7.0f, {{261.63f, 0, .7f, 3}, {329.63f, .7f, .6f, 3}, {392.f, 1.4f, .6f, 3}, {523.25f, 2.1f, .55f, 3}, {659.25f, 2.8f, .5f, 3}}},
            /* 6 Digital Pulse */ {2.4f, {{880.f, 0, .8f, 4}, {880.f, .2f, .8f, 4}, {880.f, .4f, .8f, 4}, {1174.7f, .9f, .8f, 4}, {1174.7f, 1.1f, .8f, 4}, {1174.7f, 1.3f, .8f, 4}}},
            /* 7 Music Box     */ {4.8f, {{1046.5f, 0, .8f, 5}, {784.f, .28f, .8f, 5}, {1318.5f, .56f, .8f, 5}, {1046.5f, .84f, .8f, 5}, {1568.f, 1.12f, .8f, 5}, {1318.5f, 1.4f, .8f, 5}, {2093.f, 1.68f, .8f, 5}, {1568.f, 1.96f, .8f, 5}, {1046.5f, 2.6f, .7f, 5}, {1318.5f, 2.9f, .7f, 5}, {1568.f, 3.2f, .7f, 5}}},
            /* 8 Zen Gong      */ {7.0f, {{196.f, 0, 1.f, 6}, {1318.5f, 2.2f, .35f, 0}, {1046.5f, 2.9f, .3f, 0}}},
        };

        static std::vector<BYTE> Render(const Def &d)
        {
            const int sr = 22050;
            const int N = (int)(d.total * sr);
            std::vector<float> buf(N, 0.f);
            for (const Tone &n : d.notes)
            {
                const Timbre &tm = kTimbre[n.tb];
                const int s0 = (int)(n.t * sr);
                const int len = (int)(std::min(d.total - n.t, 6.5f / tm.k) * sr);
                for (int i = 0; i < len && s0 + i < N; ++i)
                {
                    const float t = (float)i / sr;
                    float s = 0.f;
                    for (int p = 0; p < tm.n; ++p)
                    {
                        if (n.f * tm.ratio[p] > 10000.f)
                            continue; // stay below Nyquist
                        s += tm.amp[p] * std::sin(6.2831853f * n.f * tm.ratio[p] * t) * std::exp(-tm.k * tm.dec[p] * t);
                    }
                    buf[s0 + i] += s * std::min(1.f, t / tm.attack) * n.v;
                }
            }
            float peak = 1e-6f;
            for (float v : buf)
                peak = std::max(peak, std::fabs(v));
            const int fade = (int)(0.08f * sr); // silent seam so the loop never clicks
            std::vector<BYTE> w(44 + (size_t)N * 2);
            auto put32 = [&](int o, uint32_t v)
            { memcpy(&w[o], &v, 4); };
            auto put16 = [&](int o, uint16_t v)
            { memcpy(&w[o], &v, 2); };
            memcpy(&w[0], "RIFF", 4);
            put32(4, 36 + N * 2);
            memcpy(&w[8], "WAVEfmt ", 8);
            put32(16, 16);
            put16(20, 1);
            put16(22, 1);
            put32(24, sr);
            put32(28, sr * 2);
            put16(32, 2);
            put16(34, 16);
            memcpy(&w[36], "data", 4);
            put32(40, N * 2);
            for (int i = 0; i < N; ++i)
            {
                float v = buf[i] / peak * 0.8f;
                if (i > N - fade)
                    v *= (float)(N - i) / fade;
                put16(44 + i * 2, (uint16_t)(int16_t)std::lround(v * 32767.f));
            }
            return w;
        }

        static std::map<int, std::vector<BYTE>> g_waves; // UI thread only
        static const std::vector<BYTE> *Wave(int id)
        {
            if (id < 1 || id > (int)kDefs.size())
                return nullptr;
            auto it = g_waves.find(id);
            if (it == g_waves.end())
                it = g_waves.emplace(id, Render(kDefs[id - 1])).first;
            return &it->second;
        }

        static bool g_ringing = false; // a looping alert sound is playing

        // The sounds play through the mod's own waveOut stream. PlaySound has one channel per process, shared with
        // Explorer's shell sounds: an Explorer sound (emptying the Recycle Bin...) silently stopped a ringing alarm, and
        // stopping a preview cut Explorer's own sounds off. PlaySound stays only as a fallback when waveOut cannot be used.
        static HWAVEOUT g_wo = nullptr;
        static WAVEHDR g_woHdr{};
        static std::vector<BYTE> g_woFile; // PCM data of a sound read from a file (must outlive the playback)
        static bool g_usedPlaySound = false;

        static void WoClose()
        {
            if (g_wo)
            {
                waveOutReset(g_wo);
                waveOutUnprepareHeader(g_wo, &g_woHdr, sizeof(WAVEHDR));
                waveOutClose(g_wo);
                g_wo = nullptr;
            }
            g_woHdr = WAVEHDR{};
        }
        static bool WoStart(const WAVEFORMATEX &fmt, const BYTE *data, DWORD bytes, bool loop)
        {
            WoClose();
            if (!data || !bytes)
                return false;
            HWND cb = g_panelWnd.load();
            if (waveOutOpen(&g_wo, WAVE_MAPPER, &fmt, (DWORD_PTR)cb, 0, cb ? CALLBACK_WINDOW : CALLBACK_NULL) != MMSYSERR_NOERROR)
            {
                g_wo = nullptr;
                return false;
            }
            g_woHdr = WAVEHDR{};
            g_woHdr.lpData = (LPSTR)data;
            g_woHdr.dwBufferLength = bytes;
            if (waveOutPrepareHeader(g_wo, &g_woHdr, sizeof(WAVEHDR)) != MMSYSERR_NOERROR)
            {
                waveOutClose(g_wo);
                g_wo = nullptr;
                g_woHdr = WAVEHDR{};
                return false;
            }
            if (loop)
            {
                g_woHdr.dwFlags |= WHDR_BEGINLOOP | WHDR_ENDLOOP;
                g_woHdr.dwLoops = 0x7FFFFFFF; // until stopped
            }
            if (waveOutWrite(g_wo, &g_woHdr, sizeof(WAVEHDR)) != MMSYSERR_NOERROR)
            {
                WoClose();
                return false;
            }
            return true;
        }
        // The window message of a finished one-shot sound. Stale ones (of a sound that was stopped meanwhile) are ignored.
        static void OnWaveDone(HWAVEOUT h)
        {
            if (g_wo && h == g_wo && (g_woHdr.dwFlags & WHDR_DONE))
                WoClose();
        }
        // Plain PCM .wav only (what the Windows alarm files are); anything else falls back to PlaySound.
        static bool LoadWavFile(const wchar_t *path, WAVEFORMATEX &fmt, std::vector<BYTE> &pcm)
        {
            HANDLE h = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
            if (h == INVALID_HANDLE_VALUE)
                return false;
            LARGE_INTEGER sz{};
            if (!GetFileSizeEx(h, &sz) || sz.QuadPart < 44 || sz.QuadPart > 16LL * 1024 * 1024)
            {
                CloseHandle(h);
                return false;
            }
            std::vector<BYTE> f((size_t)sz.QuadPart);
            DWORD got = 0;
            const bool read = ReadFile(h, f.data(), (DWORD)f.size(), &got, nullptr) && got == f.size();
            CloseHandle(h);
            if (!read || memcmp(f.data(), "RIFF", 4) != 0 || memcmp(f.data() + 8, "WAVE", 4) != 0)
                return false;
            bool haveFmt = false;
            size_t p = 12;
            while (p + 8 <= f.size())
            {
                uint32_t len = 0;
                memcpy(&len, &f[p + 4], 4);
                const size_t avail = f.size() - (p + 8);
                if (memcmp(&f[p], "fmt ", 4) == 0 && len >= 16 && len <= avail)
                {
                    WAVEFORMATEX w{};
                    memcpy(&w, &f[p + 8], 16); // wFormatTag .. wBitsPerSample
                    if (w.wFormatTag != WAVE_FORMAT_PCM || w.nChannels == 0 || w.nBlockAlign == 0)
                        return false;
                    w.cbSize = 0;
                    fmt = w;
                    haveFmt = true;
                }
                else if (memcmp(&f[p], "data", 4) == 0 && haveFmt)
                {
                    size_t n = std::min<size_t>(len, avail);
                    n -= n % fmt.nBlockAlign;
                    if (!n)
                        return false;
                    pcm.assign(f.begin() + (std::ptrdiff_t)(p + 8), f.begin() + (std::ptrdiff_t)(p + 8 + n));
                    return true;
                }
                p += 8 + (size_t)len + (len & 1);
            }
            return false;
        }

        static void Stop()
        {
            WoClose();
            if (g_usedPlaySound)
            { // only when the fallback was used: otherwise Explorer's own sounds are none of our business
                PlaySoundW(nullptr, nullptr, 0);
                g_usedPlaySound = false;
            }
        }

        static void Play(int sound, bool loop)
        {
            Stop(); // one sound at a time, as with PlaySound
            if (const auto *w = Wave(sound))
            {
                WAVEFORMATEX fmt{};
                fmt.wFormatTag = WAVE_FORMAT_PCM;
                fmt.nChannels = 1;
                fmt.nSamplesPerSec = 22050;
                fmt.wBitsPerSample = 16;
                fmt.nBlockAlign = 2;
                fmt.nAvgBytesPerSec = 22050 * 2;
                if (w->size() > 44 && WoStart(fmt, w->data() + 44, (DWORD)(w->size() - 44), loop))
                    return;
                g_usedPlaySound = true;
                PlaySoundW((LPCWSTR)w->data(), nullptr, SND_MEMORY | SND_ASYNC | SND_NODEFAULT | (loop ? SND_LOOP : 0));
                return;
            }
            wchar_t path[MAX_PATH] = {};
            GetWindowsDirectoryW(path, MAX_PATH);
            wcscat(path, L"\\Media\\Alarm01.wav");
            if (GetFileAttributesW(path) == INVALID_FILE_ATTRIBUTES)
            {
                GetWindowsDirectoryW(path, MAX_PATH);
                wcscat(path, L"\\Media\\Ring01.wav");
            }
            if (GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES)
            {
                WAVEFORMATEX fmt{};
                if (LoadWavFile(path, fmt, g_woFile) && WoStart(fmt, g_woFile.data(), (DWORD)g_woFile.size(), loop))
                    return;
                g_usedPlaySound = true;
                PlaySoundW(path, nullptr, SND_FILENAME | SND_ASYNC | SND_NODEFAULT | (loop ? SND_LOOP : 0));
            }
            else
            {
                g_usedPlaySound = true;
                PlaySoundW(L"SystemExclamation", nullptr, SND_ALIAS | SND_ASYNC | (loop ? SND_LOOP : 0));
            }
        }

    } // namespace snd

} // namespace ui

// ============================================================================
//  RICH TEXT + LaTeX ENGINE (notes preview)
//  A markdown subset (headings, bold/italic/strike, lists, quotes, code, tables, links) plus
//  TeX math ($..$, $$..$$, \(..\), \[..\], align/matrix/cases environments) is laid out into
//  a flat list of draw operations and painted with Direct2D/DirectWrite in the panel theme.
//  Everything is self-contained: no browser engine, no network, no external files.
// ============================================================================
namespace ui
{
    namespace rich
    {

        enum Fam
        {
            F_UI = 0,
            F_MONO = 1,
            F_MATH = 2
        };
        enum
        {
            C_TEXT = 0,
            C_SUB,
            C_ACCENT,
            C_CODEBG,
            C_BAR,
            C_BORDER,
            C_HEAD
        };
        static std::wstring g_monoFont = L"Consolas", g_mathFont = L"Cambria Math";

        struct Style
        {
            float size = 14.f;
            int weight = 400;
            bool italic = false;
            int fam = F_UI;
            int color = 0;
        };
        enum OpKind
        {
            OP_TEXT,
            OP_RECT,
            OP_LINE
        };
        // OP_TEXT: x, y = baseline, x2 = width; OP_RECT: x,y,x2,y2 + th = corner radius; OP_LINE: x,y -> x2,y2 + th.
        struct Op
        {
            OpKind kind = OP_TEXT;
            float x = 0, y = 0, x2 = 0, y2 = 0, th = 1.f, sx = 1.f, sy = 1.f;
            int color = 0;
            Style st;
            std::wstring s;
            std::wstring url; // non-empty on the text of a hyperlink
        };
        struct FontInfo
        {
            IDWriteTextFormat *fmt = nullptr;
            float baseline = 0, height = 0;
        };

        static std::map<std::wstring, FontInfo> g_fonts;
        static std::unordered_map<std::wstring, float> g_widths;

        static const FontInfo &Font(const Style &st)
        {
            wchar_t key[64];
            _snwprintf(key, 64, L"%d|%d|%d|%d", (int)(st.size * 10), st.weight, st.italic ? 1 : 0, st.fam);
            key[63] = 0;
            auto it = g_fonts.find(key);
            if (it != g_fonts.end())
                return it->second;
            FontInfo fi;
            const std::wstring &fam = st.fam == F_MONO ? g_monoFont : st.fam == F_MATH ? g_mathFont
                                                                                       : g_uiFont;
            if (g_dw && SUCCEEDED(g_dw->CreateTextFormat(fam.c_str(), nullptr, (DWRITE_FONT_WEIGHT)st.weight, st.italic ? DWRITE_FONT_STYLE_ITALIC : DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, st.size, L"en-us", &fi.fmt)) && fi.fmt)
            {
                fi.fmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                IDWriteTextLayout *tl = nullptr;
                if (SUCCEEDED(g_dw->CreateTextLayout(L"Hxgy", 4, fi.fmt, 1000.f, 1000.f, &tl)) && tl)
                {
                    DWRITE_LINE_METRICS lm[2];
                    UINT32 n = 0;
                    tl->GetLineMetrics(lm, 2, &n);
                    if (n >= 1)
                    {
                        fi.baseline = lm[0].baseline;
                        fi.height = lm[0].height;
                    }
                    tl->Release();
                }
            }
            if (fi.height <= 0.f)
            {
                fi.baseline = st.size * 0.8f;
                fi.height = st.size * 1.25f;
            }
            return g_fonts.emplace(key, fi).first->second;
        }

        static float Width(const std::wstring &s, const Style &st)
        {
            if (s.empty())
                return 0.f;
            const FontInfo &fi = Font(st);
            float w = (float)s.size() * st.size * 0.55f;
            if (!fi.fmt)
                return w;
            std::wstring key = std::to_wstring((int)(st.size * 10)) + L"|" + std::to_wstring(st.weight) + (st.italic ? L"i" : L"n") +
                               std::to_wstring(st.fam) + L"|" + s;
            auto it = g_widths.find(key);
            if (it != g_widths.end())
                return it->second;
            if (g_widths.size() > 40000)
                g_widths.clear();
            IDWriteTextLayout *tl = nullptr;
            if (SUCCEEDED(g_dw->CreateTextLayout(s.c_str(), (UINT32)s.size(), fi.fmt, 100000.f, fi.height * 2.f, &tl)) && tl)
            {
                DWRITE_TEXT_METRICS m{};
                tl->GetMetrics(&m);
                w = m.widthIncludingTrailingWhitespace;
                tl->Release();
            }
            g_widths[key] = w;
            return w;
        }

        static void Release()
        {
            for (auto &kv : g_fonts)
                if (kv.second.fmt)
                    kv.second.fmt->Release();
            g_fonts.clear();
            g_widths.clear();
        }

        static Col OpColor(const Palette &p, int c)
        {
            switch (c)
            {
            case C_SUB:
                return p.sub;
            case C_ACCENT:
                return p.accent;
            case C_CODEBG:
                return Fade(p.text, 0.09f);
            case C_BAR:
                return Fade(p.accent, 0.85f);
            case C_BORDER:
                return Fade(p.text, 0.20f);
            case C_HEAD:
                return Fade(p.text, 0.07f);
            default:
                return p.text;
            }
        }

        // Paints the visible part of an op list. ox/oy translate content space into the current target space;
        // vTop/vBot (target space) cull everything outside the viewport.
        static void DrawOps(UiWindow &w, const std::vector<Op> &ops, float ox, float oy, float vTop, float vBot)
        {
            D2D1_MATRIX_3X2_F m0;
            w.rt->GetTransform(&m0);
            for (const Op &o : ops)
            {
                if (o.kind == OP_RECT)
                {
                    if (o.y2 + oy < vTop || o.y + oy > vBot)
                        continue;
                    const D2D1_RECT_F r{o.x + ox, o.y + oy, o.x2 + ox, o.y2 + oy};
                    if (o.th > 0.f)
                        w.RoundFill(r, o.th, OpColor(w.pal, o.color));
                    else
                        w.Fill(r, OpColor(w.pal, o.color));
                }
                else if (o.kind == OP_LINE)
                {
                    if (std::max(o.y, o.y2) + oy < vTop || std::min(o.y, o.y2) + oy > vBot)
                        continue;
                    w.Line(o.x + ox, o.y + oy, o.x2 + ox, o.y2 + oy, OpColor(w.pal, o.color), o.th);
                }
                else
                {
                    const FontInfo &fi = Font(o.st);
                    if (!fi.fmt)
                        continue;
                    const float top = o.y - fi.baseline + oy;
                    if (top + fi.height * std::max(1.f, o.sy) < vTop - fi.height || top > vBot)
                        continue;
                    const D2D1_RECT_F r{o.x + ox, top, o.x + ox + o.x2 + 8.f, top + fi.height};
                    w.Color(OpColor(w.pal, o.color));
                    const bool stretched = o.sx != 1.f || o.sy != 1.f;
                    if (stretched)
                    { // stretch about the glyph's visual centre (the math axis)
                        const float cx = o.x + ox + o.x2 / 2, cy = o.y + oy - 0.25f * o.st.size;
                        D2D1_MATRIX_3X2_F m = m0;
                        m._11 = o.sx;
                        m._22 = o.sy;
                        m._31 = m0._31 + cx - o.sx * cx;
                        m._32 = m0._32 + cy - o.sy * cy;
                        w.rt->SetTransform(&m);
                    }
                    w.rt->DrawText(o.s.c_str(), (UINT32)o.s.size(), fi.fmt, &r, w.br, D2D1_DRAW_TEXT_OPTIONS_NONE, DWRITE_MEASURING_MODE_NATURAL);
                    if (stretched)
                        w.rt->SetTransform(&m0);
                    if (!o.url.empty())
                        w.Line(o.x + ox, o.y + oy + 0.14f * o.st.size + 1.f, o.x + ox + o.x2, o.y + oy + 0.14f * o.st.size + 1.f, OpColor(w.pal, o.color), 1.f);
                }
            }
        }

        // ---- p5b: markdown + TeX layout logic. Needs: Style, Op, FontInfo, Font(), Width(), Fam, C_* ----
        // (platform independent: only Font() and Width() touch DirectWrite)

        static void AppendCp(std::wstring &s, uint32_t cp)
        {
            if (sizeof(wchar_t) == 2 && cp > 0xFFFF)
            {
                cp -= 0x10000;
                s += (wchar_t)(0xD800 + (cp >> 10));
                s += (wchar_t)(0xDC00 + (cp & 0x3FF));
            }
            else
                s += (wchar_t)cp;
        }

        static void AppendOps(std::vector<Op> &dst, const std::vector<Op> &src, float dx, float dy)
        {
            for (Op o : src)
            {
                o.x += dx;
                o.y += dy;
                if (o.kind != OP_TEXT)
                {
                    o.x2 += dx;
                    o.y2 += dy;
                } // for text x2 is the width
                dst.push_back(std::move(o));
            }
        }
        static Op MkLine(float x1, float y1, float x2, float y2, float th, int color = C_TEXT)
        {
            Op o;
            o.kind = OP_LINE;
            o.x = x1;
            o.y = y1;
            o.x2 = x2;
            o.y2 = y2;
            o.th = th;
            o.color = color;
            return o;
        }
        static Op MkRect(float l, float t, float r, float b, float rad, int color)
        {
            Op o;
            o.kind = OP_RECT;
            o.x = l;
            o.y = t;
            o.x2 = r;
            o.y2 = b;
            o.th = rad;
            o.color = color;
            return o;
        }

        // ============================================================================
        //  TeX math
        // ============================================================================
        enum
        {
            M_ORD = 0,
            M_OP,
            M_BIN,
            M_REL,
            M_OPEN,
            M_CLOSE,
            M_PUNCT,
            M_INNER
        };
        struct MBox
        {
            float w = 0, asc = 0, desc = 0;
            std::vector<Op> ops;
        }; // y: 0 = baseline, positive = down
        struct MCtx
        {
            float size = 16.f;
            int sty = 0;
            int var = 0;
        }; // sty: 0 display, 1 text, 2 script, 3 scriptscript
        struct MAtom
        {
            MBox b;
            int cls = M_ORD;
            bool space = false, big = false, limits = false;
            int forceLim = 0;
        };

        static void GlyphExtent(wchar_t ch, float size, float &asc, float &desc)
        {
            float a = .72f, d = .2f;
            if (ch >= L'0' && ch <= L'9')
            {
                a = .70f;
                d = 0;
            }
            else if (ch >= L'a' && ch <= L'z')
            {
                a = wcschr(L"acemnorsuvwxz", ch) ? .46f : .72f;
                d = wcschr(L"gjpqy", ch) ? .22f : 0.f;
            }
            else if (ch >= L'A' && ch <= L'Z')
            {
                a = .70f;
                d = ch == L'Q' ? .1f : 0.f;
            }
            else if (ch >= 0x3B1 && ch <= 0x3C9)
            {
                a = .55f;
                d = wcschr(L"\u03B2\u03B3\u03B6\u03B7\u03BC\u03BE\u03C1\u03C2\u03C6\u03C7\u03C8", ch) ? .22f : 0.f;
            }
            else if (ch >= 0x391 && ch <= 0x3A9)
            {
                a = .70f;
                d = 0;
            }
            else if (ch && wcschr(L"([{|)]}\u27E8\u27E9\u230A\u230B\u2308\u2309\u2016", ch))
            {
                a = .75f;
                d = .25f;
            }
            else if (ch == L',' || ch == L';')
            {
                a = .1f;
                d = .15f;
            }
            else if (ch == L'.' || ch == 0x22C5 || ch == 0xB7)
            {
                a = .1f;
                d = 0;
            }
            else if (ch && wcschr(L"+-=<>:\u2212\u2264\u2265\u2260\u2248\u00B1\u00D7\u00F7\u2213\u2217\u2208\u2209\u2282\u2283\u2286\u2287\u2192\u2190\u2194\u21D2\u21D0\u21D4\u21A6\u221D\u223C\u2261\u2223", ch))
            {
                a = .55f;
                d = .05f;
            }
            asc = a * size;
            desc = d * size;
        }

        static std::wstring MathAlpha(wchar_t ch, int var)
        {
            std::wstring r;
            const bool up = ch >= L'A' && ch <= L'Z', lo = ch >= L'a' && ch <= L'z';
            if (!up && !lo)
            {
                r += ch;
                return r;
            }
            const int i = up ? ch - L'A' : ch - L'a';
            uint32_t cp = ch;
            switch (var)
            {
            case 0: // math italic
                if (ch == L'h')
                    cp = 0x210E;
                else
                    cp = (up ? 0x1D434 : 0x1D44E) + i;
                break;
            case 2:
                cp = (up ? 0x1D400 : 0x1D41A) + i;
                break; // bold
            case 7:
                cp = (up ? 0x1D468 : 0x1D482) + i;
                break; // bold italic
            case 3:
            { // blackboard
                static const wchar_t *ex = L"C\u2102H\u210DN\u2115P\u2119Q\u211AR\u211DZ\u2124";
                cp = (up ? 0x1D538 : 0x1D552) + i;
                for (const wchar_t *e = ex; up && *e; e += 2)
                    if (*e == ch)
                        cp = e[1];
                break;
            }
            case 4:
            { // script
                static const wchar_t *exu = L"B\u212CE\u2130F\u2131H\u210BI\u2110L\u2112M\u2133R\u211B";
                static const wchar_t *exl = L"e\u212Fg\u210Ao\u2134";
                cp = (up ? 0x1D49C : 0x1D4B6) + i;
                for (const wchar_t *e = up ? exu : exl; *e; e += 2)
                    if (*e == ch)
                        cp = e[1];
                break;
            }
            case 5:
            { // fraktur
                static const wchar_t *ex = L"C\u212DH\u210CI\u2111R\u211CZ\u2128";
                cp = (up ? 0x1D504 : 0x1D51E) + i;
                for (const wchar_t *e = ex; up && *e; e += 2)
                    if (*e == ch)
                        cp = e[1];
                break;
            }
            default:
                break; // upright
            }
            AppendCp(r, cp);
            return r;
        }

        static MBox GlyphBox(const std::wstring &s, wchar_t metricCh, const MCtx &c, int fam = F_MATH, int weight = 400,
                             bool ital = false, float mul = 1.f, int color = C_TEXT)
        {
            MBox b;
            Style st;
            st.size = c.size * mul;
            st.fam = fam;
            st.weight = weight;
            st.italic = ital;
            st.color = color;
            const float w = Width(s, st);
            Op o;
            o.kind = OP_TEXT;
            o.x = 0;
            o.y = 0;
            o.x2 = w;
            o.st = st;
            o.s = s;
            o.color = color;
            b.ops.push_back(o);
            b.w = w;
            GlyphExtent(metricCh, st.size, b.asc, b.desc);
            return b;
        }

        struct SymDef
        {
            const wchar_t *name;
            const wchar_t *text;
            int cls;
        };
        static const SymDef kSyms[] = {
            // Greek
            {L"alpha", L"\u03B1", M_ORD},
            {L"beta", L"\u03B2", M_ORD},
            {L"gamma", L"\u03B3", M_ORD},
            {L"delta", L"\u03B4", M_ORD},
            {L"epsilon", L"\u03B5", M_ORD},
            {L"varepsilon", L"\u03F5", M_ORD},
            {L"zeta", L"\u03B6", M_ORD},
            {L"eta", L"\u03B7", M_ORD},
            {L"theta", L"\u03B8", M_ORD},
            {L"vartheta", L"\u03D1", M_ORD},
            {L"iota", L"\u03B9", M_ORD},
            {L"kappa", L"\u03BA", M_ORD},
            {L"varkappa", L"\u03F0", M_ORD},
            {L"lambda", L"\u03BB", M_ORD},
            {L"mu", L"\u03BC", M_ORD},
            {L"nu", L"\u03BD", M_ORD},
            {L"xi", L"\u03BE", M_ORD},
            {L"omicron", L"\u03BF", M_ORD},
            {L"pi", L"\u03C0", M_ORD},
            {L"varpi", L"\u03D6", M_ORD},
            {L"rho", L"\u03C1", M_ORD},
            {L"varrho", L"\u03F1", M_ORD},
            {L"sigma", L"\u03C3", M_ORD},
            {L"varsigma", L"\u03C2", M_ORD},
            {L"tau", L"\u03C4", M_ORD},
            {L"upsilon", L"\u03C5", M_ORD},
            {L"phi", L"\u03C6", M_ORD},
            {L"varphi", L"\u03D5", M_ORD},
            {L"chi", L"\u03C7", M_ORD},
            {L"psi", L"\u03C8", M_ORD},
            {L"omega", L"\u03C9", M_ORD},
            {L"Gamma", L"\u0393", M_ORD},
            {L"Delta", L"\u0394", M_ORD},
            {L"Theta", L"\u0398", M_ORD},
            {L"Lambda", L"\u039B", M_ORD},
            {L"Xi", L"\u039E", M_ORD},
            {L"Pi", L"\u03A0", M_ORD},
            {L"Sigma", L"\u03A3", M_ORD},
            {L"Upsilon", L"\u03A5", M_ORD},
            {L"Phi", L"\u03A6", M_ORD},
            {L"Psi", L"\u03A8", M_ORD},
            {L"Omega", L"\u03A9", M_ORD},
            // binary operators
            {L"times", L"\u00D7", M_BIN},
            {L"cdot", L"\u22C5", M_BIN},
            {L"pm", L"\u00B1", M_BIN},
            {L"mp", L"\u2213", M_BIN},
            {L"div", L"\u00F7", M_BIN},
            {L"ast", L"\u2217", M_BIN},
            {L"star", L"\u22C6", M_BIN},
            {L"circ", L"\u2218", M_BIN},
            {L"bullet", L"\u2219", M_BIN},
            {L"oplus", L"\u2295", M_BIN},
            {L"ominus", L"\u2296", M_BIN},
            {L"otimes", L"\u2297", M_BIN},
            {L"odot", L"\u2299", M_BIN},
            {L"cup", L"\u222A", M_BIN},
            {L"cap", L"\u2229", M_BIN},
            {L"setminus", L"\u2216", M_BIN},
            {L"wedge", L"\u2227", M_BIN},
            {L"land", L"\u2227", M_BIN},
            {L"vee", L"\u2228", M_BIN},
            {L"lor", L"\u2228", M_BIN},
            {L"sqcup", L"\u2294", M_BIN},
            {L"sqcap", L"\u2293", M_BIN},
            {L"uplus", L"\u228E", M_BIN},
            {L"dagger", L"\u2020", M_BIN},
            {L"ddagger", L"\u2021", M_BIN},
            {L"cdotp", L"\u22C5", M_BIN},
            // relations
            {L"le", L"\u2264", M_REL},
            {L"leq", L"\u2264", M_REL},
            {L"ge", L"\u2265", M_REL},
            {L"geq", L"\u2265", M_REL},
            {L"ne", L"\u2260", M_REL},
            {L"neq", L"\u2260", M_REL},
            {L"approx", L"\u2248", M_REL},
            {L"equiv", L"\u2261", M_REL},
            {L"sim", L"\u223C", M_REL},
            {L"simeq", L"\u2243", M_REL},
            {L"cong", L"\u2245", M_REL},
            {L"propto", L"\u221D", M_REL},
            {L"in", L"\u2208", M_REL},
            {L"notin", L"\u2209", M_REL},
            {L"ni", L"\u220B", M_REL},
            {L"subset", L"\u2282", M_REL},
            {L"supset", L"\u2283", M_REL},
            {L"subseteq", L"\u2286", M_REL},
            {L"supseteq", L"\u2287", M_REL},
            {L"nsubseteq", L"\u2288", M_REL},
            {L"subsetneq", L"\u228A", M_REL},
            {L"supsetneq", L"\u228B", M_REL},
            {L"parallel", L"\u2225", M_REL},
            {L"perp", L"\u22A5", M_REL},
            {L"mid", L"\u2223", M_REL},
            {L"nmid", L"\u2224", M_REL},
            {L"ll", L"\u226A", M_REL},
            {L"gg", L"\u226B", M_REL},
            {L"asymp", L"\u224D", M_REL},
            {L"doteq", L"\u2250", M_REL},
            {L"prec", L"\u227A", M_REL},
            {L"succ", L"\u227B", M_REL},
            {L"preceq", L"\u2AAF", M_REL},
            {L"succeq", L"\u2AB0", M_REL},
            {L"leqslant", L"\u2A7D", M_REL},
            {L"geqslant", L"\u2A7E", M_REL},
            {L"vdash", L"\u22A2", M_REL},
            {L"dashv", L"\u22A3", M_REL},
            {L"models", L"\u22A8", M_REL},
            {L"triangleq", L"\u225C", M_REL},
            {L"ncong", L"\u2247", M_REL},
            {L"to", L"\u2192", M_REL},
            {L"rightarrow", L"\u2192", M_REL},
            {L"leftarrow", L"\u2190", M_REL},
            {L"gets", L"\u2190", M_REL},
            {L"leftrightarrow", L"\u2194", M_REL},
            {L"Rightarrow", L"\u21D2", M_REL},
            {L"Leftarrow", L"\u21D0", M_REL},
            {L"Leftrightarrow", L"\u21D4", M_REL},
            {L"iff", L"\u27FA", M_REL},
            {L"implies", L"\u27F9", M_REL},
            {L"impliedby", L"\u27F8", M_REL},
            {L"mapsto", L"\u21A6", M_REL},
            {L"longmapsto", L"\u27FC", M_REL},
            {L"uparrow", L"\u2191", M_REL},
            {L"downarrow", L"\u2193", M_REL},
            {L"updownarrow", L"\u2195", M_REL},
            {L"Uparrow", L"\u21D1", M_REL},
            {L"Downarrow", L"\u21D3", M_REL},
            {L"longrightarrow", L"\u27F6", M_REL},
            {L"longleftarrow", L"\u27F5", M_REL},
            {L"longleftrightarrow", L"\u27F7", M_REL},
            {L"Longrightarrow", L"\u27F9", M_REL},
            {L"Longleftarrow", L"\u27F8", M_REL},
            {L"Longleftrightarrow", L"\u27FA", M_REL},
            {L"hookrightarrow", L"\u21AA", M_REL},
            {L"hookleftarrow", L"\u21A9", M_REL},
            {L"rightharpoonup", L"\u21C0", M_REL},
            {L"leftharpoonup", L"\u21BD", M_REL},
            {L"nearrow", L"\u2197", M_REL},
            {L"searrow", L"\u2198", M_REL},
            {L"nwarrow", L"\u2196", M_REL},
            {L"swarrow", L"\u2199", M_REL},
            {L"rightleftharpoons", L"\u21CC", M_REL},
            // ordinary symbols
            {L"infty", L"\u221E", M_ORD},
            {L"partial", L"\u2202", M_ORD},
            {L"nabla", L"\u2207", M_ORD},
            {L"forall", L"\u2200", M_ORD},
            {L"exists", L"\u2203", M_ORD},
            {L"nexists", L"\u2204", M_ORD},
            {L"emptyset", L"\u2205", M_ORD},
            {L"varnothing", L"\u2205", M_ORD},
            {L"hbar", L"\u210F", M_ORD},
            {L"ell", L"\u2113", M_ORD},
            {L"Re", L"\u211C", M_ORD},
            {L"Im", L"\u2111", M_ORD},
            {L"aleph", L"\u2135", M_ORD},
            {L"angle", L"\u2220", M_ORD},
            {L"triangle", L"\u25B3", M_ORD},
            {L"prime", L"\u2032", M_ORD},
            {L"degree", L"\u00B0", M_ORD},
            {L"square", L"\u25A1", M_ORD},
            {L"Box", L"\u25A1", M_ORD},
            {L"blacksquare", L"\u25A0", M_ORD},
            {L"checkmark", L"\u2713", M_ORD},
            {L"therefore", L"\u2234", M_ORD},
            {L"because", L"\u2235", M_ORD},
            {L"wp", L"\u2118", M_ORD},
            {L"imath", L"\u0131", M_ORD},
            {L"jmath", L"\u0237", M_ORD},
            {L"top", L"\u22A4", M_ORD},
            {L"bot", L"\u22A5", M_ORD},
            {L"neg", L"\u00AC", M_ORD},
            {L"lnot", L"\u00AC", M_ORD},
            {L"cdots", L"\u22EF", M_INNER},
            {L"ldots", L"\u2026", M_INNER},
            {L"dots", L"\u2026", M_INNER},
            {L"dotsc", L"\u2026", M_INNER},
            {L"dotsb", L"\u22EF", M_INNER},
            {L"vdots", L"\u22EE", M_INNER},
            {L"ddots", L"\u22F1", M_INNER},
            {L"S", L"\u00A7", M_ORD},
            {L"P", L"\u00B6", M_ORD},
            {L"copyright", L"\u00A9", M_ORD},
            {L"dag", L"\u2020", M_ORD},
            {L"ddag", L"\u2021", M_ORD},
            {L"colon", L":", M_PUNCT},
            {L"textdegree", L"\u00B0", M_ORD},
            // delimiters as plain atoms
            {L"{", L"{", M_OPEN},
            {L"}", L"}", M_CLOSE},
            {L"lbrace", L"{", M_OPEN},
            {L"rbrace", L"}", M_CLOSE},
            {L"langle", L"\u27E8", M_OPEN},
            {L"rangle", L"\u27E9", M_CLOSE},
            {L"lfloor", L"\u230A", M_OPEN},
            {L"rfloor", L"\u230B", M_CLOSE},
            {L"lceil", L"\u2308", M_OPEN},
            {L"rceil", L"\u2309", M_CLOSE},
            {L"lbrack", L"[", M_OPEN},
            {L"rbrack", L"]", M_CLOSE},
            {L"|", L"\u2016", M_ORD},
            {L"vert", L"|", M_ORD},
            {L"lvert", L"|", M_OPEN},
            {L"rvert", L"|", M_CLOSE},
            {L"Vert", L"\u2016", M_ORD},
            {L"lVert", L"\u2016", M_OPEN},
            {L"rVert", L"\u2016", M_CLOSE},
            {L"backslash", L"\\", M_ORD},
            // escaped characters
            {L"$", L"$", M_ORD},
            {L"%", L"%", M_ORD},
            {L"&", L"&", M_ORD},
            {L"#", L"#", M_ORD},
            {L"_", L"_", M_ORD},
            {L"mathbin", L"", M_ORD},
        };

        struct BigDef
        {
            const wchar_t *name;
            const wchar_t *text;
            bool limits;
            float tall;
        };
        static const BigDef kBigs[] = {
            {L"sum", L"\u2211", true, 1.f},
            {L"prod", L"\u220F", true, 1.f},
            {L"coprod", L"\u2210", true, 1.f},
            {L"bigcup", L"\u22C3", true, 1.f},
            {L"bigcap", L"\u22C2", true, 1.f},
            {L"bigvee", L"\u22C1", true, 1.f},
            {L"bigwedge", L"\u22C0", true, 1.f},
            {L"bigoplus", L"\u2A01", true, 1.f},
            {L"bigotimes", L"\u2A02", true, 1.f},
            {L"bigodot", L"\u2A00", true, 1.f},
            {L"biguplus", L"\u2A04", true, 1.f},
            {L"int", L"\u222B", false, 1.25f},
            {L"iint", L"\u222C", false, 1.25f},
            {L"iiint", L"\u222D", false, 1.25f},
            {L"oint", L"\u222E", false, 1.25f},
            {L"oiint", L"\u222F", false, 1.25f},
        };

        static const wchar_t *const kFuncs[] = {L"sin", L"cos", L"tan", L"cot", L"sec", L"csc", L"arcsin", L"arccos", L"arctan",
                                                L"sinh", L"cosh", L"tanh", L"coth", L"log", L"ln", L"lg", L"exp", L"lim", L"limsup", L"liminf", L"max", L"min",
                                                L"sup", L"inf", L"det", L"gcd", L"arg", L"deg", L"dim", L"ker", L"hom", L"Pr", L"mod", L"bmod", L"tr", L"rank"};
        static const wchar_t *const kLimitFuncs[] = {L"lim", L"limsup", L"liminf", L"max", L"min", L"sup", L"inf", L"det", L"gcd", L"Pr"};

        static int Mu(int a, int b)
        { // inter-atom spacing in mu (1/18 em)
            static const signed char t[8][8] = {
                /*ORD  */ {0, 3, 4, 5, 0, 0, 0, 3},
                /*OP   */ {3, 3, 0, 5, 0, 0, 0, 3},
                /*BIN  */ {4, 4, 0, 0, 4, 0, 0, 4},
                /*REL  */ {5, 5, 0, 0, 5, 0, 0, 5},
                /*OPEN */ {0, 0, 0, 0, 0, 0, 0, 0},
                /*CLOSE*/ {0, 3, 4, 5, 0, 0, 0, 3},
                /*PUNCT*/ {3, 3, 0, 3, 3, 3, 3, 3},
                /*INNER*/ {3, 3, 4, 5, 3, 0, 3, 3}};
            return t[a][b];
        }

        static MCtx ScriptCtx(const MCtx &c)
        {
            MCtx s = c;
            if (c.sty < 2)
            {
                s.size = c.size * 0.7f;
                s.sty = 2;
            }
            else
            {
                s.size = c.size * 0.714f;
                s.sty = 3;
            }
            return s;
        }

        static MBox Assemble(std::vector<MAtom> &at, const MCtx &c)
        {
            int prev = -1;
            for (size_t i = 0; i < at.size(); ++i)
            { // TeX: a binary operator without a left/right operand is ordinary
                if (at[i].space)
                    continue;
                if (at[i].cls == M_BIN)
                {
                    bool conv = prev < 0 || prev == M_BIN || prev == M_REL || prev == M_OPEN || prev == M_PUNCT || prev == M_OP;
                    if (!conv)
                    {
                        int nx = -1;
                        for (size_t j = i + 1; j < at.size(); ++j)
                            if (!at[j].space)
                            {
                                nx = at[j].cls;
                                break;
                            }
                        conv = nx < 0 || nx == M_REL || nx == M_CLOSE || nx == M_PUNCT;
                    }
                    if (conv)
                        at[i].cls = M_ORD;
                }
                prev = at[i].cls;
            }
            MBox out;
            float x = 0;
            int pc = -1;
            const float unit = c.size / 18.f;
            for (auto &a : at)
            {
                if (!a.space && pc >= 0 && c.sty < 2)
                    x += (float)Mu(pc, a.cls) * unit;
                AppendOps(out.ops, a.b.ops, x, 0);
                x += a.b.w;
                out.asc = std::max(out.asc, a.b.asc);
                out.desc = std::max(out.desc, a.b.desc);
                if (!a.space)
                    pc = a.cls;
            }
            out.w = x;
            return out;
        }

        static MBox Delim(const std::wstring &d, float H, float yc, const MCtx &c)
        {
            MBox b;
            if (d.empty() || d == L".")
                return b;
            Style st;
            st.size = c.size;
            st.fam = F_MATH;
            const float w = Width(d, st), nat = c.size;
            const float sy = std::max(1.f, H / nat);
            Op o;
            o.kind = OP_TEXT;
            o.x = 0;
            o.y = yc + 0.25f * c.size;
            o.x2 = w;
            o.st = st;
            o.s = d;
            o.sy = sy;
            b.ops.push_back(o);
            b.w = w + (sy > 1.4f ? 0.05f * c.size : 0.f);
            const float hh = std::max(H, nat);
            b.asc = hh / 2 - yc;
            b.desc = yc + hh / 2;
            return b;
        }

        static MBox Wrap(const std::wstring &l, const std::wstring &r, const MBox &inner, const MCtx &c, float minH = 0.f)
        {
            float H = inner.asc + inner.desc, yc = (inner.desc - inner.asc) / 2;
            if (H < c.size)
            {
                H = c.size;
                yc = -0.25f * c.size;
            }
            if (minH > H)
            {
                H = minH;
                yc = -0.25f * c.size;
            }
            MBox L = Delim(l, H, yc, c), R = Delim(r, H, yc, c), out;
            const float g = 0.04f * c.size;
            float x = 0;
            AppendOps(out.ops, L.ops, x, 0);
            x += L.w + (L.w > 0 ? g : 0);
            AppendOps(out.ops, inner.ops, x, 0);
            x += inner.w + (R.w > 0 ? g : 0);
            AppendOps(out.ops, R.ops, x, 0);
            x += R.w;
            out.w = x;
            out.asc = std::max({L.asc, inner.asc, R.asc});
            out.desc = std::max({L.desc, inner.desc, R.desc});
            return out;
        }

        static MBox LayoutGrid(std::vector<std::vector<MBox>> &rows, const std::vector<int> &align, const std::vector<float> &gaps,
                               float rowGap, const MCtx &c)
        {
            const float s = c.size;
            size_t nc = 0;
            for (auto &r : rows)
                nc = std::max(nc, r.size());
            MBox out;
            if (nc == 0 || rows.empty())
                return out;
            std::vector<float> cw(nc, 0.f), ra(rows.size(), 0.72f * s), rd(rows.size(), 0.25f * s);
            for (size_t i = 0; i < rows.size(); ++i)
                for (size_t j = 0; j < rows[i].size(); ++j)
                {
                    cw[j] = std::max(cw[j], rows[i][j].w);
                    ra[i] = std::max(ra[i], rows[i][j].asc);
                    rd[i] = std::max(rd[i], rows[i][j].desc);
                }
            float Ht = rowGap * (float)(rows.size() - 1);
            for (size_t i = 0; i < rows.size(); ++i)
                Ht += ra[i] + rd[i];
            std::vector<float> cx(nc, 0.f);
            for (size_t j = 1; j < nc; ++j)
                cx[j] = cx[j - 1] + cw[j - 1] + (j - 1 < gaps.size() ? gaps[j - 1] : s);
            float yTop = -0.25f * s - Ht / 2;
            for (size_t i = 0; i < rows.size(); ++i)
            {
                const float yb = yTop + ra[i];
                for (size_t j = 0; j < rows[i].size(); ++j)
                {
                    const int al = j < align.size() ? align[j] : 1;
                    const float dx = al == 2 ? cw[j] - rows[i][j].w : al == 1 ? (cw[j] - rows[i][j].w) / 2
                                                                              : 0.f;
                    AppendOps(out.ops, rows[i][j].ops, cx[j] + dx, yb);
                }
                yTop += ra[i] + rd[i] + rowGap;
            }
            out.w = cx[nc - 1] + cw[nc - 1];
            out.asc = Ht / 2 + 0.25f * s;
            out.desc = std::max(0.f, Ht / 2 - 0.25f * s);
            return out;
        }

        static std::wstring DelimFromCmd(const std::wstring &n)
        {
            if (n == L"{" || n == L"lbrace")
                return L"{";
            if (n == L"}" || n == L"rbrace")
                return L"}";
            if (n == L"langle")
                return L"\u27E8";
            if (n == L"rangle")
                return L"\u27E9";
            if (n == L"lfloor")
                return L"\u230A";
            if (n == L"rfloor")
                return L"\u230B";
            if (n == L"lceil")
                return L"\u2308";
            if (n == L"rceil")
                return L"\u2309";
            if (n == L"|" || n == L"Vert" || n == L"lVert" || n == L"rVert")
                return L"\u2016";
            if (n == L"vert" || n == L"lvert" || n == L"rvert")
                return L"|";
            if (n == L"lbrack")
                return L"[";
            if (n == L"rbrack")
                return L"]";
            if (n == L"backslash")
                return L"\\";
            if (n == L"uparrow")
                return L"\u2191";
            if (n == L"downarrow")
                return L"\u2193";
            return L"";
        }

        struct MathParser
        {
            const std::wstring &s;
            size_t p = 0;
            int depth = 0;
            explicit MathParser(const std::wstring &str) : s(str) {}

            bool Eof() const { return p >= s.size(); }
            void SkipWs()
            {
                while (p < s.size() && iswspace(s[p]))
                    ++p;
            }
            std::wstring PeekCmdName() const
            { // s[p] == '\\'
                size_t q = p + 1;
                if (q >= s.size())
                    return L"";
                if (iswalpha(s[q]))
                {
                    size_t e = q;
                    while (e < s.size() && iswalpha(s[e]))
                        ++e;
                    return s.substr(q, e - q);
                }
                return s.substr(q, 1);
            }
            std::wstring ReadCmd()
            {
                std::wstring n = PeekCmdName();
                p += 1 + n.size();
                return n;
            }

            std::wstring ReadRawGroup()
            {
                SkipWs();
                if (p >= s.size())
                    return L"";
                if (s[p] != L'{')
                    return std::wstring(1, s[p++]);
                int d = 0;
                size_t q = p;
                for (; q < s.size(); ++q)
                {
                    if (s[q] == L'\\')
                    {
                        ++q;
                        continue;
                    }
                    if (s[q] == L'{')
                        ++d;
                    else if (s[q] == L'}')
                    {
                        if (--d == 0)
                            break;
                    }
                }
                const size_t endq = std::min(q, s.size());
                std::wstring r = s.substr(p + 1, endq > p + 1 ? endq - p - 1 : 0);
                p = q < s.size() ? q + 1 : s.size();
                return r;
            }
            static std::wstring UnescText(const std::wstring &t)
            {
                std::wstring r;
                for (size_t i = 0; i < t.size(); ++i)
                {
                    if (t[i] == L'\\' && i + 1 < t.size() && wcschr(L"$%&#_{} ", t[i + 1]))
                    {
                        r += t[++i];
                        continue;
                    }
                    if (t[i] == L'~')
                    {
                        r += L' ';
                        continue;
                    }
                    r += t[i];
                }
                return r;
            }

            MBox ParseGroupArg(const MCtx &c)
            {
                SkipWs();
                if (Eof())
                    return MBox();
                if (s[p] == L'{')
                {
                    ++p;
                    MBox b = ParseSeq(c);
                    SkipWs();
                    if (p < s.size() && s[p] == L'}')
                        ++p;
                    return b;
                }
                if (s[p] == L'}' || s[p] == L'&')
                    return MBox();
                MAtom a;
                ParseAtom(c, a);
                return a.b;
            }

            MBox ParseScriptArg(const MCtx &c) { return ParseGroupArg(ScriptCtx(c)); }

            MBox ParseSeq(MCtx c)
            {
                if (++depth > 40)
                {
                    --depth;
                    return MBox();
                }
                std::vector<MAtom> atoms;
                while (true)
                {
                    SkipWs();
                    if (Eof())
                        break;
                    const wchar_t ch = s[p];
                    if (ch == L'}' || ch == L'&')
                        break;
                    if (ch == L'\\')
                    {
                        const std::wstring n = PeekCmdName();
                        if (n == L"\\" || n == L"right" || n == L"end")
                            break;
                        if (n == L"displaystyle")
                        {
                            p += 1 + n.size();
                            c.sty = 0;
                            continue;
                        }
                        if (n == L"textstyle")
                        {
                            p += 1 + n.size();
                            c.sty = 1;
                            continue;
                        }
                    }
                    const size_t before = p;
                    MAtom a;
                    if (ParseAtomWithScripts(c, a))
                        atoms.push_back(std::move(a));
                    if (p == before)
                        ++p;
                }
                --depth;
                return Assemble(atoms, c);
            }

            bool ParseAtomWithScripts(const MCtx &c, MAtom &a)
            {
                SkipWs();
                if (Eof() || !ParseAtom(c, a))
                    return false;
                if (a.space)
                    return true;
                for (;;)
                { // \limits / \nolimits
                    const size_t save = p;
                    SkipWs();
                    if (p < s.size() && s[p] == L'\\')
                    {
                        const std::wstring n = PeekCmdName();
                        if (n == L"limits")
                        {
                            p += 7;
                            a.forceLim = 1;
                            continue;
                        }
                        if (n == L"nolimits")
                        {
                            p += 9;
                            a.forceLim = -1;
                            continue;
                        }
                    }
                    p = save;
                    break;
                }
                MBox sup, sub;
                bool hasSup = false, hasSub = false;
                int primes = 0;
                for (;;)
                {
                    const size_t save = p;
                    SkipWs();
                    if (p >= s.size())
                    {
                        p = save;
                        break;
                    }
                    const wchar_t ch = s[p];
                    if (ch == L'^' && !hasSup)
                    {
                        ++p;
                        sup = ParseScriptArg(c);
                        hasSup = true;
                    }
                    else if (ch == L'_' && !hasSub)
                    {
                        ++p;
                        sub = ParseScriptArg(c);
                        hasSub = true;
                    }
                    else if (ch == L'\'' && !hasSup)
                    {
                        ++p;
                        ++primes;
                    }
                    else
                    {
                        p = save;
                        break;
                    }
                    if (primes && hasSup)
                    {
                        primes = 0;
                    }
                }
                if (primes && !hasSup)
                {
                    const MCtx sc = ScriptCtx(c);
                    sup = GlyphBox(std::wstring(primes > 2 ? 2 : (size_t)primes, L'\u2032'), L'\'', sc);
                    hasSup = true;
                }
                if (hasSup || hasSub)
                    a.b = ApplyScripts(a, sup, sub, hasSup, hasSub, c);
                return true;
            }

            static MBox ApplyScripts(const MAtom &a, const MBox &sup, const MBox &sub, bool hasSup, bool hasSub, const MCtx &c)
            {
                const float s = c.size;
                const bool limitsMode = a.big && ((a.limits && c.sty == 0 && a.forceLim >= 0) || a.forceLim == 1);
                MBox out;
                if (limitsMode)
                {
                    const float W = std::max({a.b.w, hasSup ? sup.w : 0.f, hasSub ? sub.w : 0.f});
                    const float gap = 0.12f * s;
                    AppendOps(out.ops, a.b.ops, (W - a.b.w) / 2, 0);
                    out.asc = a.b.asc;
                    out.desc = a.b.desc;
                    if (hasSup)
                    {
                        const float y = -(a.b.asc + gap + sup.desc);
                        AppendOps(out.ops, sup.ops, (W - sup.w) / 2, y);
                        out.asc = std::max(out.asc, -y + sup.asc);
                    }
                    if (hasSub)
                    {
                        const float y = a.b.desc + gap + sub.asc;
                        AppendOps(out.ops, sub.ops, (W - sub.w) / 2, y);
                        out.desc = std::max(out.desc, y + sub.desc);
                    }
                    out.w = W;
                    return out;
                }
                const float x0 = a.b.w + 0.02f * s;
                float supShift = std::max(0.36f * s, a.b.asc - 0.27f * s);
                float subShift = std::max(0.15f * s, a.b.desc + 0.05f * s);
                if (hasSup && hasSub)
                {
                    const float gap = subShift + supShift - sub.asc - sup.desc, need = 0.18f * s;
                    if (gap < need)
                        subShift += need - gap;
                }
                AppendOps(out.ops, a.b.ops, 0, 0);
                out.asc = a.b.asc;
                out.desc = a.b.desc;
                float w = a.b.w;
                if (hasSup)
                {
                    AppendOps(out.ops, sup.ops, x0, -supShift);
                    out.asc = std::max(out.asc, supShift + sup.asc);
                    w = std::max(w, x0 + sup.w);
                }
                if (hasSub)
                {
                    AppendOps(out.ops, sub.ops, x0, subShift);
                    out.desc = std::max(out.desc, subShift + sub.desc);
                    w = std::max(w, x0 + sub.w);
                }
                out.w = w + ((hasSup || hasSub) ? 0.03f * s : 0.f);
                return out;
            }

            static MAtom CharAtom(wchar_t ch, const MCtx &c)
            {
                MAtom a;
                if (c.var == 6)
                {
                    a.b = GlyphBox(std::wstring(1, ch), ch, c, F_UI, 400, false);
                    return a;
                }
                if ((ch >= L'a' && ch <= L'z') || (ch >= L'A' && ch <= L'Z'))
                {
                    a.b = GlyphBox(MathAlpha(ch, c.var), ch, c);
                    return a;
                }
                if (ch >= L'0' && ch <= L'9')
                {
                    std::wstring t;
                    if (c.var == 2 || c.var == 7)
                        AppendCp(t, 0x1D7CE + (ch - L'0'));
                    else if (c.var == 3)
                        AppendCp(t, 0x1D7D8 + (ch - L'0'));
                    else
                        t = std::wstring(1, ch);
                    a.b = GlyphBox(t, ch, c);
                    return a;
                }
                std::wstring t(1, ch);
                switch (ch)
                {
                case L'+':
                    a.cls = M_BIN;
                    break;
                case L'-':
                    a.cls = M_BIN;
                    t = L"\u2212";
                    break;
                case L'*':
                    a.cls = M_BIN;
                    t = L"\u2217";
                    break;
                case L'=':
                case L'<':
                case L'>':
                case L':':
                    a.cls = M_REL;
                    break;
                case L',':
                case L';':
                    a.cls = M_PUNCT;
                    break;
                case L'(':
                case L'[':
                    a.cls = M_OPEN;
                    break;
                case L')':
                case L']':
                    a.cls = M_CLOSE;
                    break;
                default:
                    break;
                }
                a.b = GlyphBox(t, ch, c);
                return a;
            }

            int atomDepth = 0; // nesting of atoms (unbraced arguments such as \\not\\not\\not... recurse once per command)
            bool ParseAtom(const MCtx &c, MAtom &a)
            {
                if (atomDepth >= 64)
                { // absurdly deep: stop parsing here instead of overflowing the stack
                    p = s.size();
                    return false;
                }
                ++atomDepth;
                const bool r = ParseAtomImpl(c, a);
                --atomDepth;
                return r;
            }
            bool ParseAtomImpl(const MCtx &c, MAtom &a)
            {
                SkipWs();
                if (Eof())
                    return false;
                const wchar_t ch = s[p];
                if (ch == L'{')
                {
                    ++p;
                    a.b = ParseSeq(c);
                    SkipWs();
                    if (p < s.size() && s[p] == L'}')
                        ++p;
                    return true;
                }
                if (ch == L'^' || ch == L'_')
                    return true; // empty base; the caller consumes the script
                if (ch == L'\\')
                    return ParseCommand(c, a);
                if (ch == L'~')
                {
                    ++p;
                    a.space = true;
                    a.b.w = 0.33f * c.size;
                    return true;
                }
                ++p;
                a = CharAtom(ch, c);
                return true;
            }

            static void SpaceAtom(MAtom &a, float w)
            {
                a.space = true;
                a.b.w = w;
            }

            bool ParseCommand(const MCtx &c, MAtom &a)
            {
                const std::wstring n = ReadCmd();
                const float s = c.size, u = s / 18.f;
                if (n.empty())
                    return true;
                // ---- spacing
                if (n == L",")
                {
                    SpaceAtom(a, 3 * u);
                    return true;
                }
                if (n == L":" || n == L">")
                {
                    SpaceAtom(a, 4 * u);
                    return true;
                }
                if (n == L";")
                {
                    SpaceAtom(a, 5 * u);
                    return true;
                }
                if (n == L"!")
                {
                    SpaceAtom(a, -3 * u);
                    return true;
                }
                if (n == L" ")
                {
                    SpaceAtom(a, 6 * u);
                    return true;
                }
                if (n == L"quad")
                {
                    SpaceAtom(a, 18 * u);
                    return true;
                }
                if (n == L"qquad")
                {
                    SpaceAtom(a, 36 * u);
                    return true;
                }
                if (n == L"enspace")
                {
                    SpaceAtom(a, 9 * u);
                    return true;
                }
                if (n == L"hspace" || n == L"hspace*")
                {
                    ReadRawGroup();
                    SpaceAtom(a, 18 * u);
                    return true;
                }
                // ---- ignored commands
                if (n == L"nonumber" || n == L"notag" || n == L"hline" || n == L"relax" || n == L"cr" || n == L"hfill" ||
                    n == L"toprule" || n == L"midrule" || n == L"bottomrule" || n == L"limits" || n == L"nolimits" ||
                    n == L"displaystyle" || n == L"textstyle" || n == L"scriptstyle" || n == L"scriptscriptstyle" ||
                    n == L"bigl" || n == L"bigr")
                {
                    SpaceAtom(a, 0);
                    return true;
                }
                if (n == L"tag" || n == L"label" || n == L"color" || n == L"phantom" || n == L"vspace" || n == L"vphantom" ||
                    n == L"hphantom" || n == L"pagecolor" || n == L"textcolor")
                {
                    ReadRawGroup();
                    if (n == L"textcolor")
                        a.b = ParseGroupArg(c); // \textcolor{red}{x}: keep the content
                    else
                        SpaceAtom(a, 0);
                    return true;
                }
                // ---- font / style switches
                static const struct
                {
                    const wchar_t *n;
                    int v;
                } fonts[] = {
                    {L"mathrm", 1}, {L"mathsf", 1}, {L"mathtt", 1}, {L"mathbf", 2}, {L"boldsymbol", 7}, {L"bm", 7}, {L"mathbb", 3}, {L"Bbb", 3}, {L"mathcal", 4}, {L"mathscr", 4}, {L"mathfrak", 5}, {L"mathit", 0}, {L"mathnormal", 0}, {L"pmb", 7}};
                for (auto &f : fonts)
                    if (n == f.n)
                    {
                        MCtx cc = c;
                        cc.var = f.v;
                        a.b = ParseGroupArg(cc);
                        return true;
                    }
                if (n == L"text" || n == L"textrm" || n == L"mbox" || n == L"textnormal" || n == L"textit" || n == L"textbf" ||
                    n == L"textsf" || n == L"texttt" || n == L"hbox")
                {
                    const std::wstring raw = UnescText(ReadRawGroup());
                    a.b = GlyphBox(raw, L'x', c, n == L"texttt" ? F_MONO : F_UI, n == L"textbf" ? 700 : 400, n == L"textit");
                    if (raw.empty())
                        a.b = MBox();
                    return true;
                }
                if (n == L"operatorname" || n == L"mathop" || n == L"operatorname*")
                {
                    const std::wstring raw = UnescText(ReadRawGroup());
                    a.b = GlyphBox(raw, L'l', c);
                    a.cls = M_OP;
                    return true;
                }
                if (n == L"mathbin" || n == L"mathrel" || n == L"mathord")
                {
                    a.b = ParseGroupArg(c);
                    a.cls = n == L"mathbin" ? M_BIN : n == L"mathrel" ? M_REL
                                                                      : M_ORD;
                    return true;
                }
                // ---- fractions
                if (n == L"frac" || n == L"dfrac" || n == L"tfrac" || n == L"cfrac" || n == L"binom" || n == L"dbinom" || n == L"tbinom")
                {
                    MCtx base = c;
                    if (n == L"dfrac" || n == L"cfrac" || n == L"dbinom")
                    {
                        base.sty = 0;
                    }
                    else if (n == L"tfrac" || n == L"tbinom")
                    {
                        base.sty = 1;
                    }
                    const bool binom = n[0] == L'b' || n == L"dbinom" || n == L"tbinom";
                    MCtx cs = base;
                    if (base.sty == 0)
                        cs.sty = 1;
                    else if (base.sty == 1)
                    {
                        cs.sty = 2;
                        cs.size = base.size * 0.7f;
                    }
                    else
                    {
                        cs.sty = 3;
                        cs.size = base.sty == 2 ? base.size * 0.714f : base.size;
                    }
                    MBox num = ParseGroupArg(cs), den = ParseGroupArg(cs);
                    const float th = 0.06f * s, axis = 0.25f * s, gap = base.sty == 0 ? 0.2f * s : 0.12f * s;
                    const float W = std::max(num.w, den.w) + 0.2f * s;
                    const float yn = -axis - th / 2 - gap - num.desc, yd = -axis + th / 2 + gap + den.asc;
                    MBox f;
                    AppendOps(f.ops, num.ops, (W - num.w) / 2, yn);
                    AppendOps(f.ops, den.ops, (W - den.w) / 2, yd);
                    if (!binom)
                        f.ops.push_back(MkLine(0.04f * s, -axis, W - 0.04f * s, -axis, th));
                    f.w = W;
                    f.asc = -yn + num.asc;
                    f.desc = yd + den.desc;
                    a.b = binom ? Wrap(L"(", L")", f, c) : f;
                    a.cls = M_INNER;
                    return true;
                }
                if (n == L"sqrt")
                {
                    MBox idx;
                    bool hasIdx = false;
                    SkipWs();
                    if (p < this->s.size() && this->s[p] == L'[')
                    {
                        const size_t e = this->s.find(L']', p);
                        if (e != std::wstring::npos)
                        {
                            const std::wstring raw = this->s.substr(p + 1, e - p - 1);
                            MathParser sub(raw);
                            MCtx ic = c;
                            ic.size = c.size * 0.5f;
                            ic.sty = 3;
                            idx = sub.ParseSeq(ic);
                            hasIdx = true;
                            p = e + 1;
                        }
                    }
                    MBox body = ParseGroupArg(c);
                    const float th = std::max(0.9f, 0.06f * s);
                    const float ytop = -(body.asc + 0.16f * s), ybot = body.desc + 0.04f * s, ymid = (ytop + ybot) / 2;
                    const float off = hasIdx ? std::max(0.f, idx.w - 0.3f * s) : 0.f;
                    const float x1 = off, x2 = off + 0.14f * s, x3 = off + 0.30f * s, x4 = off + 0.54f * s;
                    MBox r;
                    if (hasIdx)
                        AppendOps(r.ops, idx.ops, std::max(0.f, off - idx.w) + 0.06f * s, ymid - 0.1f * s);
                    r.ops.push_back(MkLine(x1, ymid + 0.05f * s, x2, ymid, th));
                    r.ops.push_back(MkLine(x2, ymid, x3, ybot, th));
                    r.ops.push_back(MkLine(x3, ybot, x4, ytop, th));
                    r.ops.push_back(MkLine(x4, ytop, x4 + body.w + 0.1f * s, ytop, th));
                    AppendOps(r.ops, body.ops, x4 + 0.05f * s, 0);
                    r.w = x4 + body.w + 0.1f * s;
                    r.asc = -ytop + th;
                    r.desc = ybot;
                    a.b = r;
                    return true;
                }
                // ---- \left ... \right and \big family
                if (n == L"left")
                {
                    const std::wstring l = ReadDelim();
                    MBox inner = ParseSeq(c);
                    SkipWs();
                    std::wstring r;
                    if (p < this->s.size() && this->s[p] == L'\\' && PeekCmdName() == L"right")
                    {
                        ReadCmd();
                        r = ReadDelim();
                    }
                    a.b = Wrap(l, r, inner, c);
                    a.cls = M_INNER;
                    return true;
                }
                if (n == L"right")
                {
                    ReadDelim();
                    SpaceAtom(a, 0);
                    return true;
                }
                if (n == L"middle")
                {
                    const std::wstring d = ReadDelim();
                    a.b = GlyphBox(d, L'|', c);
                    return true;
                }
                if (n == L"big" || n == L"Big" || n == L"bigg" || n == L"Bigg")
                {
                    const float k = n == L"big" ? 1.2f : n == L"Big" ? 1.8f
                                                     : n == L"bigg"  ? 2.4f
                                                                     : 3.0f;
                    const std::wstring d = ReadDelim();
                    a.b = Delim(d, k * s, -0.25f * s, c);
                    a.cls = M_ORD;
                    return true;
                }
                // ---- environments
                if (n == L"begin")
                    return ParseEnv(c, a);
                // ---- accents / decorations
                if (n == L"hat" || n == L"widehat" || n == L"tilde" || n == L"widetilde" || n == L"dot" || n == L"ddot" ||
                    n == L"check" || n == L"acute" || n == L"grave" || n == L"breve" || n == L"mathring")
                {
                    const wchar_t *g = n == L"hat" || n == L"widehat" ? L"\u02C6" : n == L"tilde" || n == L"widetilde" ? L"\u02DC"
                                                                                : n == L"dot"                          ? L"\u02D9"
                                                                                : n == L"ddot"                         ? L"\u00A8"
                                                                                : n == L"check"                        ? L"\u02C7"
                                                                                : n == L"acute"                        ? L"\u00B4"
                                                                                : n == L"grave"                        ? L"`"
                                                                                : n == L"breve"                        ? L"\u02D8"
                                                                                                                       : L"\u02DA";
                    MBox base = ParseGroupArg(c);
                    MBox gl = GlyphBox(g, L'^', c);
                    const bool wide = n == L"widehat" || n == L"widetilde";
                    float sx = wide ? std::min(3.f, std::max(1.f, base.w / std::max(0.01f, gl.w))) : 1.f;
                    const float yb = -(base.asc - 0.47f * s);
                    Op o = gl.ops[0];
                    o.sx = sx;
                    const float gw = gl.w * sx;
                    o.x = (base.w - gw) / 2 + (sx > 1.f ? (gw - gl.w) / 2 : 0.f) + 0.04f * s;
                    o.y = yb;
                    MBox r = base;
                    r.ops.push_back(o);
                    r.asc = base.asc + 0.28f * s;
                    a.b = r;
                    return true;
                }
                if (n == L"bar" || n == L"overline" || n == L"underline" || n == L"vec" || n == L"overrightarrow" ||
                    n == L"overleftarrow" || n == L"overbrace" || n == L"underbrace")
                {
                    MBox base = ParseGroupArg(c);
                    MBox r = base;
                    const float th = std::max(0.9f, 0.05f * s);
                    if (n == L"bar" || n == L"overline")
                    {
                        r.ops.push_back(MkLine(0.02f * s, -(base.asc + 0.1f * s), base.w - 0.02f * s, -(base.asc + 0.1f * s), th));
                        r.asc = base.asc + 0.16f * s;
                    }
                    else if (n == L"underline")
                    {
                        r.ops.push_back(MkLine(0, base.desc + 0.12f * s, base.w, base.desc + 0.12f * s, th));
                        r.desc = base.desc + 0.18f * s;
                    }
                    else if (n == L"vec" || n == L"overrightarrow" || n == L"overleftarrow")
                    {
                        const float y = -(base.asc + 0.13f * s), hd = 0.1f * s;
                        const bool left = n == L"overleftarrow";
                        r.ops.push_back(MkLine(0.04f * s, y, base.w, y, th));
                        const float tipx = left ? 0.04f * s : base.w, dir = left ? 1.f : -1.f;
                        r.ops.push_back(MkLine(tipx, y, tipx + dir * hd * 1.2f, y - hd, th));
                        r.ops.push_back(MkLine(tipx, y, tipx + dir * hd * 1.2f, y + hd, th));
                        r.asc = base.asc + 0.24f * s;
                    }
                    else
                    {
                        const bool over = n == L"overbrace";
                        const float yb = over ? -(base.asc + 0.14f * s) : base.desc + 0.14f * s;
                        const float ye = over ? yb + 0.12f * s : yb - 0.12f * s, yp = over ? yb - 0.12f * s : yb + 0.12f * s;
                        const float W = base.w, k = 0.1f * s;
                        r.ops.push_back(MkLine(0, ye, k, yb, th));
                        r.ops.push_back(MkLine(k, yb, W / 2 - k, yb, th));
                        r.ops.push_back(MkLine(W / 2 - k, yb, W / 2, yp, th));
                        r.ops.push_back(MkLine(W / 2, yp, W / 2 + k, yb, th));
                        r.ops.push_back(MkLine(W / 2 + k, yb, W - k, yb, th));
                        r.ops.push_back(MkLine(W - k, yb, W, ye, th));
                        if (over)
                            r.asc = base.asc + 0.3f * s;
                        else
                            r.desc = base.desc + 0.3f * s;
                        a.big = true;
                        a.limits = true;
                        a.forceLim = 1;
                    }
                    a.b = r;
                    return true;
                }
                if (n == L"overset" || n == L"stackrel" || n == L"underset")
                {
                    MBox top = ParseGroupArg(ScriptCtx(c)), base = ParseGroupArg(c);
                    const bool under = n == L"underset";
                    const float W = std::max(top.w, base.w), gap = 0.1f * s;
                    MBox r;
                    AppendOps(r.ops, base.ops, (W - base.w) / 2, 0);
                    r.asc = base.asc;
                    r.desc = base.desc;
                    if (under)
                    {
                        const float y = base.desc + gap + top.asc;
                        AppendOps(r.ops, top.ops, (W - top.w) / 2, y);
                        r.desc = y + top.desc;
                    }
                    else
                    {
                        const float y = -(base.asc + gap + top.desc);
                        AppendOps(r.ops, top.ops, (W - top.w) / 2, y);
                        r.asc = -y + top.asc;
                    }
                    r.w = W;
                    a.b = r;
                    a.cls = M_REL;
                    return true;
                }
                if (n == L"xrightarrow" || n == L"xleftarrow")
                {
                    MBox below;
                    bool hasBelow = false;
                    SkipWs();
                    if (p < this->s.size() && this->s[p] == L'[')
                    {
                        const size_t e = this->s.find(L']', p);
                        if (e != std::wstring::npos)
                        {
                            const std::wstring raw = this->s.substr(p + 1, e - p - 1);
                            MathParser sub(raw);
                            below = sub.ParseSeq(ScriptCtx(c));
                            hasBelow = true;
                            p = e + 1;
                        }
                    }
                    MBox above = ParseGroupArg(ScriptCtx(c));
                    const float W = std::max(above.w, hasBelow ? below.w : 0.f) + 0.8f * s, axis = 0.25f * s, th = std::max(0.9f, 0.05f * s);
                    MBox r;
                    const bool left = n == L"xleftarrow";
                    r.ops.push_back(MkLine(0.05f * s, -axis, W - 0.05f * s, -axis, th));
                    const float tx = left ? 0.05f * s : W - 0.05f * s, dir = left ? 1.f : -1.f, hd = 0.09f * s;
                    r.ops.push_back(MkLine(tx, -axis, tx + dir * hd * 1.4f, -axis - hd, th));
                    r.ops.push_back(MkLine(tx, -axis, tx + dir * hd * 1.4f, -axis + hd, th));
                    const float ya = -axis - 0.1f * s - above.desc;
                    AppendOps(r.ops, above.ops, (W - above.w) / 2, ya);
                    r.asc = -ya + above.asc;
                    r.desc = 0.25f * s;
                    if (hasBelow)
                    {
                        const float yb = -axis + 0.1f * s + below.asc;
                        AppendOps(r.ops, below.ops, (W - below.w) / 2, yb);
                        r.desc = std::max(r.desc, yb + below.desc);
                    }
                    r.w = W;
                    a.b = r;
                    a.cls = M_REL;
                    return true;
                }
                if (n == L"boxed")
                {
                    MBox body = ParseGroupArg(c);
                    const float pad = 0.2f * s, th = std::max(0.9f, 0.05f * s);
                    MBox r;
                    AppendOps(r.ops, body.ops, pad, 0);
                    const float t = -(body.asc + pad), b = body.desc + pad, W = body.w + 2 * pad;
                    r.ops.push_back(MkLine(0, t, W, t, th));
                    r.ops.push_back(MkLine(0, b, W, b, th));
                    r.ops.push_back(MkLine(0, t, 0, b, th));
                    r.ops.push_back(MkLine(W, t, W, b, th));
                    r.w = W;
                    r.asc = -t;
                    r.desc = b;
                    a.b = r;
                    return true;
                }
                if (n == L"not")
                { // \not= etc.: slash through the next symbol
                    MAtom nx;
                    if (ParseAtom(c, nx))
                    {
                        a = nx;
                        a.b.ops.push_back(MkLine(0.1f * a.b.w, a.b.desc, 0.9f * a.b.w, -a.b.asc, std::max(0.9f, 0.05f * s)));
                    }
                    return true;
                }
                // ---- big operators
                for (auto &bo : kBigs)
                    if (n == bo.name)
                    {
                        const float mul = c.sty == 0 ? 1.45f * bo.tall : bo.tall;
                        MBox g = GlyphBox(bo.text, L'+', c, F_MATH, 400, false, mul);
                        Op &o = g.ops[0];
                        o.y = 0.25f * s * (mul - 1.f);
                        const float half = 0.52f * s * mul;
                        g.asc = 0.25f * s + half;
                        g.desc = std::max(0.f, half - 0.25f * s);
                        a.b = g;
                        a.cls = M_OP;
                        a.big = true;
                        a.limits = bo.limits;
                        return true;
                    }
                // ---- named functions
                for (const wchar_t *f : kFuncs)
                    if (n == f)
                    {
                        std::wstring t = n;
                        if (n == L"bmod")
                            t = L"mod";
                        a.b = GlyphBox(t, L'l', c);
                        a.cls = M_OP;
                        for (const wchar_t *lf : kLimitFuncs)
                            if (n == lf)
                            {
                                a.big = true;
                                a.limits = true;
                            }
                        return true;
                    }
                // ---- symbols
                for (auto &sd : kSyms)
                    if (n == sd.name)
                    {
                        std::wstring t = sd.text;
                        if (t.size() == 1 && t[0] >= 0x3B1 && t[0] <= 0x3C9 && c.var == 0)
                        { // italic lowercase Greek
                            std::wstring it;
                            AppendCp(it, 0x1D6FC + (t[0] - 0x3B1));
                            t = it;
                        }
                        else if (t.size() == 1 && c.var == 0 && (t[0] == 0x3F5 || t[0] == 0x3D1 || t[0] == 0x3F0 || t[0] == 0x3D5 || t[0] == 0x3F1 || t[0] == 0x3D6))
                        {
                            const uint32_t cp = t[0] == 0x3F5 ? 0x1D716 : t[0] == 0x3D1 ? 0x1D717
                                                                      : t[0] == 0x3F0   ? 0x1D718
                                                                      : t[0] == 0x3D5   ? 0x1D719
                                                                      : t[0] == 0x3F1   ? 0x1D71A
                                                                                        : 0x1D71B;
                            std::wstring it;
                            AppendCp(it, cp);
                            t = it;
                        }
                        if (t.empty())
                        {
                            SpaceAtom(a, 0);
                            return true;
                        }
                        a.b = GlyphBox(t, sd.text[0], c);
                        a.cls = sd.cls;
                        return true;
                    }
                // ---- unknown: show the command so nothing silently disappears
                a.b = GlyphBox(L"\\" + n, L'x', c, F_UI, 400, false, 0.9f, C_SUB);
                return true;
            }

            std::wstring ReadDelim()
            {
                SkipWs();
                if (Eof())
                    return L"";
                const wchar_t ch = s[p];
                if (ch == L'\\')
                    return DelimFromCmd(ReadCmd());
                ++p;
                return std::wstring(1, ch);
            }

            bool ParseEnv(const MCtx &c, MAtom &a)
            {
                const std::wstring env = ReadRawGroup();
                std::wstring spec;
                if (env == L"array" || env == L"tabular" || env == L"alignat" || env == L"alignat*")
                    spec = ReadRawGroup();
                const bool aligned = env == L"aligned" || env == L"align" || env == L"align*" || env == L"split" || env == L"alignat" ||
                                     env == L"alignat*" || env == L"flalign" || env == L"flalign*" || env == L"eqnarray" || env == L"eqnarray*";
                const bool single = env == L"gather" || env == L"gather*" || env == L"gathered" || env == L"equation" || env == L"equation*" ||
                                    env == L"multline" || env == L"multline*" || env == L"displaymath" || env == L"math";
                MCtx cc = c;
                cc.sty = (aligned || single) ? 0 : 1;
                std::vector<std::vector<MBox>> rows(1);
                for (;;)
                {
                    rows.back().push_back(ParseSeq(cc));
                    SkipWs();
                    if (Eof())
                        break;
                    if (s[p] == L'&')
                    {
                        ++p;
                        continue;
                    }
                    if (s[p] == L'\\')
                    {
                        const std::wstring nn = PeekCmdName();
                        if (nn == L"\\")
                        {
                            p += 2;
                            SkipWs();
                            if (p < this->s.size() && this->s[p] == L'[')
                            {
                                const size_t e = this->s.find(L']', p);
                                p = e == std::wstring::npos ? s.size() : e + 1;
                            }
                            rows.emplace_back();
                            continue;
                        }
                        if (nn == L"end")
                        {
                            p += 4;
                            ReadRawGroup();
                            break;
                        }
                        ReadCmd(); // stray \right etc.
                        continue;
                    }
                    ++p; // stray '}'
                }
                if (rows.size() > 1 && rows.back().size() == 1 && rows.back()[0].ops.empty() && rows.back()[0].w <= 0.f)
                    rows.pop_back();
                const float s2 = c.size;
                std::vector<int> align;
                std::vector<float> gaps;
                std::wstring dl, dr;
                float rowGap = 0.35f * s2;
                size_t nc = 0;
                for (auto &r : rows)
                    nc = std::max(nc, r.size());
                if (aligned)
                {
                    for (size_t j = 0; j < nc; ++j)
                    {
                        align.push_back(j % 2 == 0 ? 2 : 0);
                        gaps.push_back(j % 2 == 0 ? 0.f : 2.f * s2);
                    }
                    rowGap = 0.45f * s2;
                }
                else if (single)
                {
                    align.assign(nc, 1);
                    rowGap = 0.45f * s2;
                }
                else if (env == L"cases" || env == L"dcases" || env == L"rcases")
                {
                    align.assign(nc, 0);
                    gaps.assign(nc, 1.f * s2);
                    if (env == L"rcases")
                        dr = L"}";
                    else
                        dl = L"{";
                }
                else if (env == L"array" || env == L"tabular")
                {
                    for (wchar_t ch : spec)
                        if (ch == L'l')
                            align.push_back(0);
                        else if (ch == L'c')
                            align.push_back(1);
                        else if (ch == L'r')
                            align.push_back(2);
                    gaps.assign(nc, 0.9f * s2);
                }
                else
                { // matrix family
                    align.assign(nc, 1);
                    gaps.assign(nc, 0.9f * s2);
                    if (env == L"pmatrix")
                    {
                        dl = L"(";
                        dr = L")";
                    }
                    else if (env == L"bmatrix")
                    {
                        dl = L"[";
                        dr = L"]";
                    }
                    else if (env == L"Bmatrix")
                    {
                        dl = L"{";
                        dr = L"}";
                    }
                    else if (env == L"vmatrix")
                    {
                        dl = L"|";
                        dr = L"|";
                    }
                    else if (env == L"Vmatrix")
                    {
                        dl = L"\u2016";
                        dr = L"\u2016";
                    }
                }
                MBox g = LayoutGrid(rows, align, gaps, rowGap, c);
                a.b = (dl.empty() && dr.empty()) ? g : Wrap(dl, dr, g, c);
                a.cls = (dl.empty() && dr.empty()) ? M_ORD : M_INNER;
                return true;
            }
        };

        static MBox MathBox(const std::wstring &latex, bool display, float size)
        {
            MathParser mp(latex);
            MCtx c;
            c.size = size;
            c.sty = display ? 0 : 1;
            c.var = 0;
            std::vector<MBox> rows;
            for (int guard = 0; guard < 400; ++guard)
            {
                rows.push_back(mp.ParseSeq(c));
                mp.SkipWs();
                if (mp.Eof())
                    break;
                const wchar_t ch = mp.s[mp.p];
                if (ch == L'\\')
                {
                    if (mp.PeekCmdName() == L"\\")
                    {
                        mp.p += 2;
                        mp.SkipWs();
                        if (mp.p < mp.s.size() && mp.s[mp.p] == L'[')
                        {
                            size_t e = mp.s.find(L']', mp.p);
                            mp.p = e == std::wstring::npos ? mp.s.size() : e + 1;
                        }
                        continue;
                    }
                    mp.ReadCmd(); // stray \right / \end
                }
                else
                    ++mp.p; // stray '}' or '&'
            }
            if (rows.size() == 1)
                return rows[0];
            MBox out;
            float W = 0;
            for (auto &r : rows)
                W = std::max(W, r.w);
            float y = 0;
            for (size_t i = 0; i < rows.size(); ++i)
            {
                const float asc = std::max(rows[i].asc, 0.72f * size), desc = std::max(rows[i].desc, 0.25f * size);
                if (i == 0)
                {
                    y = 0;
                    out.asc = asc;
                }
                else
                    y += rows[i - 1].desc + 0.4f * size + asc;
                AppendOps(out.ops, rows[i].ops, (W - rows[i].w) / 2, y);
                out.desc = y + desc;
            }
            out.w = W;
            return out;
        }

        // ============================================================================
        //  Markdown
        // ============================================================================
        struct Span
        {
            int kind = 0;
            std::wstring s;
            bool bold = false, italic = false, strike = false, link = false, disp = false;
            std::wstring url; // target of a link span
        }; // 0 text 1 code 2 math 3 break

        static std::wstring LTrim(const std::wstring &s)
        {
            size_t i = 0;
            while (i < s.size() && (s[i] == L' ' || s[i] == L'\t'))
                ++i;
            return s.substr(i);
        }
        static std::wstring Trim(const std::wstring &s)
        {
            std::wstring r = LTrim(s);
            while (!r.empty() && (r.back() == L' ' || r.back() == L'\t' || r.back() == L'\r'))
                r.pop_back();
            return r;
        }
        static bool StartsAt(const std::wstring &t, size_t p, const wchar_t *lit) { return t.compare(p, wcslen(lit), lit) == 0; }

        static std::vector<Span> ParseInline(const std::wstring &t)
        {
            std::vector<Span> out;
            std::wstring buf;
            bool b = false, it = false, st = false;
            const size_t n = t.size();
            auto flush = [&]()
            {
                if (buf.empty())
                    return;
                Span sp;
                sp.s = buf;
                sp.bold = b;
                sp.italic = it;
                sp.strike = st;
                out.push_back(sp);
                buf.clear();
            };
            auto push = [&](int kind, const std::wstring &s, bool disp = false)
            {
                flush();
                Span sp;
                sp.kind = kind;
                sp.s = s;
                sp.disp = disp;
                out.push_back(sp);
            };
            for (size_t p = 0; p < n;)
            {
                const wchar_t c = t[p];
                if (c == L'\\' && p + 1 < n)
                {
                    const wchar_t d = t[p + 1];
                    if (d == L'\n')
                    { // a backslash at the end of a line is a hard line break
                        push(3, L"");
                        p += 2;
                        continue;
                    }
                    if (d == L'(' || d == L'[')
                    {
                        const size_t e = t.find(d == L'(' ? L"\\)" : L"\\]", p + 2);
                        if (e != std::wstring::npos)
                        {
                            push(2, t.substr(p + 2, e - p - 2), d == L'[');
                            p = e + 2;
                            continue;
                        }
                    }
                    if (wcschr(L"\\`*_{}[]()#+-.!|$~<>&%", d))
                    {
                        buf += d;
                        p += 2;
                        continue;
                    }
                    buf += c;
                    ++p;
                    continue;
                }
                if (c == L'`')
                {
                    size_t k = 0;
                    while (p + k < n && t[p + k] == L'`')
                        ++k;
                    const std::wstring fence(k, L'`');
                    const size_t e = t.find(fence, p + k);
                    if (e != std::wstring::npos)
                    {
                        push(1, Trim(t.substr(p + k, e - p - k)));
                        p = e + k;
                        continue;
                    }
                    buf.append(k, L'`');
                    p += k;
                    continue;
                }
                if (c == L'$')
                {
                    if (p + 1 < n && t[p + 1] == L'$')
                    {
                        const size_t e = t.find(L"$$", p + 2);
                        if (e != std::wstring::npos)
                        {
                            push(2, t.substr(p + 2, e - p - 2), true);
                            p = e + 2;
                            continue;
                        }
                    }
                    else if (p + 1 < n && !iswspace(t[p + 1]))
                    {
                        size_t e = p + 1;
                        bool found = false;
                        while (e < n)
                        {
                            e = t.find(L'$', e);
                            if (e == std::wstring::npos)
                                break;
                            if (t[e - 1] == L'\\')
                            {
                                ++e;
                                continue;
                            }
                            found = true;
                            break;
                        }
                        if (found && e > p + 1 && !iswspace(t[e - 1]) && (e + 1 >= n || !iswdigit(t[e + 1])) &&
                            t.find(L'\n', p) > e)
                        {
                            push(2, t.substr(p + 1, e - p - 1));
                            p = e + 1;
                            continue;
                        }
                    }
                    buf += c;
                    ++p;
                    continue;
                }
                if (c == L'*' || c == L'_')
                {
                    size_t k = 0;
                    while (p + k < n && t[p + k] == c)
                        ++k;
                    const wchar_t prev = p ? t[p - 1] : L' ', next = p + k < n ? t[p + k] : L' ';
                    const bool intra = c == L'_' && iswalnum(prev) && iswalnum(next);
                    const bool lonely = c == L'*' && iswspace(next) && !it && !b;
                    if (intra || lonely || k > 3)
                    {
                        buf.append(k, c);
                        p += k;
                        continue;
                    }
                    flush();
                    if (k == 3)
                    {
                        b = !b;
                        it = !it;
                    }
                    else if (k == 2)
                        b = !b;
                    else
                        it = !it;
                    p += k;
                    continue;
                }
                if (c == L'~' && p + 1 < n && t[p + 1] == L'~')
                {
                    flush();
                    st = !st;
                    p += 2;
                    continue;
                }
                if (c == L'[')
                {
                    const size_t e = t.find(L']', p + 1);
                    if (e != std::wstring::npos && e + 1 < n && t[e + 1] == L'(')
                    {
                        const size_t f = t.find(L')', e + 2);
                        if (f != std::wstring::npos)
                        {
                            flush();
                            Span sp;
                            sp.s = t.substr(p + 1, e - p - 1);
                            sp.bold = b;
                            sp.italic = it;
                            sp.link = true;
                            sp.url = Trim(t.substr(e + 2, f - e - 2));
                            out.push_back(sp);
                            p = f + 1;
                            continue;
                        }
                    }
                }
                if (c == L'h' && (StartsAt(t, p, L"http://") || StartsAt(t, p, L"https://")) && (p == 0 || !iswalnum(t[p - 1])))
                {
                    size_t e = p;
                    while (e < n && !iswspace(t[e]) && t[e] != L'<' && t[e] != L'>' && t[e] != L'"')
                        ++e;
                    while (e > p + 8 && wcschr(L".,;:!?)]}'", t[e - 1]))
                    { // trailing punctuation belongs to the sentence (a ")" only when it has no "(" to close, as in wiki links)
                        if (t[e - 1] == L')' && std::count(t.begin() + p, t.begin() + e, L'(') >= std::count(t.begin() + p, t.begin() + e, L')'))
                            break;
                        --e;
                    }
                    flush();
                    Span sp;
                    sp.s = t.substr(p, e - p);
                    sp.url = sp.s;
                    sp.bold = b;
                    sp.italic = it;
                    sp.link = true;
                    out.push_back(sp);
                    p = e;
                    continue;
                }
                if (c == L'<' && (StartsAt(t, p, L"<http://") || StartsAt(t, p, L"<https://")))
                {
                    const size_t e = t.find(L'>', p);
                    if (e != std::wstring::npos && t.find_first_of(L" \t\n", p) > e)
                    {
                        flush();
                        Span sp;
                        sp.s = t.substr(p + 1, e - p - 1);
                        sp.url = sp.s;
                        sp.bold = b;
                        sp.italic = it;
                        sp.link = true;
                        out.push_back(sp);
                        p = e + 1;
                        continue;
                    }
                }
                if (c == L'<' && (StartsAt(t, p, L"<br>") || StartsAt(t, p, L"<br/>") || StartsAt(t, p, L"<br />")))
                {
                    push(3, L"");
                    p = t.find(L'>', p) + 1;
                    continue;
                }
                if (c == L'\n')
                {
                    push(3, L"");
                    ++p;
                    continue;
                }
                buf += c;
                ++p;
            }
            flush();
            return out;
        }

        enum
        {
            B_PARA,
            B_HEAD,
            B_CODE,
            B_MATH,
            B_LIST,
            B_HR,
            B_TABLE
        };
        struct Block
        {
            int type = B_PARA, level = 0, quote = 0;
            std::wstring marker, text, lang;
            std::vector<Span> spans;
            std::vector<std::vector<std::vector<Span>>> rows;
            std::vector<int> aligns;
        };

        static std::vector<std::wstring> SplitLines(const std::wstring &s)
        {
            std::vector<std::wstring> r;
            std::wstring cur;
            for (wchar_t ch : s)
            {
                if (ch == L'\r')
                    continue;
                if (ch == L'\n')
                {
                    r.push_back(cur);
                    cur.clear();
                }
                else
                    cur += ch;
            }
            r.push_back(cur);
            return r;
        }

        static void StripQuote(const std::wstring &line, int &q, std::wstring &rest)
        {
            size_t p = 0;
            q = 0;
            for (;;)
            {
                size_t s = p;
                while (s < line.size() && line[s] == L' ' && s - p < 3)
                    ++s;
                if (s < line.size() && line[s] == L'>')
                {
                    ++q;
                    p = s + 1;
                    if (p < line.size() && line[p] == L' ')
                        ++p;
                }
                else
                    break;
            }
            rest = line.substr(p);
        }

        static bool IsHr(const std::wstring &t)
        {
            int cnt = 0;
            wchar_t m = 0;
            for (wchar_t ch : t)
            {
                if (ch == L' ')
                    continue;
                if (ch != L'-' && ch != L'*' && ch != L'_')
                    return false;
                if (m && ch != m)
                    return false;
                m = ch;
                ++cnt;
            }
            return cnt >= 3;
        }

        static bool ListMarker(const std::wstring &rest, int &level, std::wstring &marker, std::wstring &text)
        {
            int indent = 0;
            size_t i = 0;
            while (i < rest.size() && (rest[i] == L' ' || rest[i] == L'\t'))
            {
                indent += rest[i] == L'\t' ? 4 : 1;
                ++i;
            }
            const std::wstring t = rest.substr(i);
            if (t.size() >= 2 && (t[0] == L'-' || t[0] == L'*' || t[0] == L'+') && t[1] == L' ')
            {
                level = indent; // raw indentation; ParseBlocks turns it into a nesting level
                marker = L"*";
                text = t.substr(2);
                return true;
            }
            size_t d = 0;
            while (d < t.size() && iswdigit(t[d]))
                ++d;
            if (d > 0 && d <= 9 && d + 1 < t.size() && (t[d] == L'.' || t[d] == L')') && t[d + 1] == L' ')
            {
                level = indent;
                marker = t.substr(0, d) + L".";
                text = t.substr(d + 2);
                return true;
            }
            return false;
        }

        static std::vector<std::wstring> SplitRow(const std::wstring &line)
        {
            std::wstring t = Trim(line);
            if (!t.empty() && t[0] == L'|')
                t.erase(0, 1);
            if (!t.empty() && t.back() == L'|' && (t.size() < 2 || t[t.size() - 2] != L'\\'))
                t.pop_back();
            std::vector<std::wstring> cells;
            std::wstring cur;
            bool inMath = false, inParen = false;
            // A "$" opens maths only when a closing "$" follows (same rule as the inline parser), so prices do not.
            auto opensDollar = [&](size_t at)
            {
                if (at + 1 >= t.size() || iswspace(t[at + 1]) || t[at + 1] == L'$')
                    return false;
                for (size_t e = at + 1; (e = t.find(L'$', e)) != std::wstring::npos; ++e)
                    if (!iswspace(t[e - 1]) && t[e - 1] != L'\\')
                        return true;
                return false;
            };
            for (size_t i = 0; i < t.size(); ++i)
            {
                const wchar_t ch = t[i];
                if (ch == L'\\' && i + 1 < t.size())
                {
                    const wchar_t nx = t[i + 1];
                    if (nx == L'|' && !inMath && !inParen)
                        cur += L'|'; // \| is a literal bar in a table cell
                    else
                    {
                        if (nx == L'(' && !inMath)
                            inParen = true;
                        else if (nx == L')')
                            inParen = false;
                        cur += ch;
                        cur += nx;
                    }
                    ++i;
                    continue;
                }
                if (ch == L'$' && !inParen)
                {
                    if (inMath)
                        inMath = false;
                    else if (opensDollar(i))
                        inMath = true;
                }
                if (ch == L'|' && !inMath && !inParen)
                {
                    cells.push_back(Trim(cur));
                    cur.clear();
                    continue;
                }
                cur += ch;
            }
            cells.push_back(Trim(cur));
            return cells;
        }

        static bool IsTableSep(const std::wstring &line)
        {
            const std::wstring t = Trim(line);
            if (t.find(L'-') == std::wstring::npos)
                return false;
            for (wchar_t ch : t)
                if (ch != L'|' && ch != L'-' && ch != L':' && ch != L' ')
                    return false;
            return t.find(L'|') != std::wstring::npos || t.find(L"---") != std::wstring::npos;
        }

        static bool IsMathEnvStart(const std::wstring &t, std::wstring &name)
        {
            if (!StartsAt(t, 0, L"\\begin{"))
                return false;
            const size_t e = t.find(L'}', 7);
            if (e == std::wstring::npos)
                return false;
            name = t.substr(7, e - 7);
            static const wchar_t *envs[] = {L"aligned", L"align", L"align*", L"equation", L"equation*", L"gather", L"gather*", L"split",
                                            L"multline", L"multline*", L"eqnarray", L"eqnarray*", L"cases", L"pmatrix", L"bmatrix", L"vmatrix", L"matrix",
                                            L"Bmatrix", L"Vmatrix", L"array", L"flalign", L"flalign*", L"alignat", L"alignat*"};
            for (const wchar_t *e2 : envs)
                if (name == e2)
                    return true;
            return false;
        }

        static std::vector<Block> ParseBlocks(const std::wstring &src)
        {
            std::vector<Block> out;
            std::vector<std::wstring> lines = SplitLines(src);
            const size_t N = lines.size();
            // Nesting of list items follows the indentation actually used (2, 3 or 4 spaces per level all work).
            std::vector<int> indentStack;
            auto levelOf = [&](int indent)
            {
                while (!indentStack.empty() && indentStack.back() > indent)
                    indentStack.pop_back();
                if (indentStack.empty() || indentStack.back() < indent)
                    indentStack.push_back(indent);
                return std::min<int>(4, (int)indentStack.size() - 1);
            };
            std::vector<Span> dummy;
            std::wstring para;
            int paraQ = 0;
            bool inPara = false;
            auto flushPara = [&]()
            {
                if (!inPara)
                    return;
                Block b;
                b.type = B_PARA;
                b.quote = paraQ;
                b.spans = ParseInline(para);
                out.push_back(std::move(b));
                para.clear();
                inPara = false;
            };
            auto blockStart = [&](size_t i, const std::wstring &rest)
            {
                const std::wstring t = Trim(rest);
                int lv;
                std::wstring mk, tx, nm;
                if (t.empty())
                    return true;
                if (StartsAt(t, 0, L"```") || StartsAt(t, 0, L"~~~") || StartsAt(t, 0, L"$$") || StartsAt(t, 0, L"\\["))
                    return true;
                if (t[0] == L'#')
                {
                    size_t h = 0;
                    while (h < t.size() && t[h] == L'#')
                        ++h;
                    if (h <= 6 && h < t.size() && t[h] == L' ')
                        return true;
                }
                if (IsHr(t) || ListMarker(rest, lv, mk, tx) || IsMathEnvStart(t, nm))
                    return true;
                if (t.find(L'|') != std::wstring::npos && i + 1 < N && IsTableSep(lines[i + 1]))
                    return true;
                return false;
            };
            for (size_t i = 0; i < N; ++i)
            {
                int q;
                std::wstring rest;
                StripQuote(lines[i], q, rest);
                const std::wstring t = Trim(rest);
                if (inPara && q != paraQ)
                    flushPara();
                if (t.empty())
                {
                    flushPara();
                    continue;
                }
                {
                    int lv0;
                    std::wstring mk0, tx0;
                    if (!ListMarker(rest, lv0, mk0, tx0))
                        indentStack.clear(); // anything but a list item ends the list
                }
                // fenced code
                if (StartsAt(t, 0, L"```") || StartsAt(t, 0, L"~~~"))
                {
                    flushPara();
                    const wchar_t fc = t[0];
                    size_t k = 0;
                    while (k < t.size() && t[k] == fc)
                        ++k;
                    Block b;
                    b.type = B_CODE;
                    b.quote = q;
                    b.lang = Trim(t.substr(k));
                    size_t j = i + 1;
                    for (; j < N; ++j)
                    {
                        int q2;
                        std::wstring r2;
                        StripQuote(lines[j], q2, r2);
                        const std::wstring t2 = Trim(r2);
                        if (t2.size() >= k && t2.find_first_not_of(fc) == std::wstring::npos)
                            break;
                        if (!b.text.empty() || j > i + 1)
                            b.text += L'\n';
                        b.text += (q > 0 ? r2 : lines[j]);
                    }
                    out.push_back(std::move(b));
                    i = j;
                    continue;
                }
                // display math: $$ ... $$, \[ ... \], \begin{env} ... \end{env}
                std::wstring envName;
                const bool dollar = StartsAt(t, 0, L"$$"), brack = StartsAt(t, 0, L"\\["), env = IsMathEnvStart(t, envName);
                if (dollar || brack || env)
                {
                    flushPara();
                    const wchar_t *closer = dollar ? L"$$" : brack ? L"\\]"
                                                                   : nullptr;
                    const std::wstring endTag = env ? L"\\end{" + envName + L"}" : L"";
                    std::wstring first = (dollar || brack) ? t.substr(2) : t;
                    Block b;
                    b.type = B_MATH;
                    b.quote = q;
                    size_t j = i;
                    std::wstring cur = first, rem;
                    for (;;)
                    {
                        const size_t e = env ? cur.find(endTag) : cur.find(closer);
                        if (e != std::wstring::npos)
                        {
                            b.text += cur.substr(0, e + (env ? endTag.size() : 0));
                            rem = cur.substr(e + (env ? endTag.size() : 2)); // what follows the closing delimiter on that line
                            break;
                        }
                        b.text += cur + L'\n';
                        if (++j >= N)
                            break;
                        int q2;
                        std::wstring r2;
                        StripQuote(lines[j], q2, r2);
                        cur = r2;
                    }
                    out.push_back(std::move(b));
                    if (!Trim(rem).empty() && j < N)
                    { // "$$x$$ and then more text": the rest of the line is parsed as a line of its own
                        std::wstring prefix;
                        for (int k = 0; k < q; ++k)
                            prefix += L"> ";
                        lines[j] = prefix + rem;
                        i = j ? j - 1 : (size_t)-1; // the loop's ++i lands on the remainder (it is shorter than the line it came from)
                        continue;
                    }
                    i = std::min(j, N - 1);
                    continue;
                }
                // heading
                if (t[0] == L'#')
                {
                    size_t h = 0;
                    while (h < t.size() && t[h] == L'#')
                        ++h;
                    if (h <= 6 && h < t.size() && t[h] == L' ')
                    {
                        flushPara();
                        Block b;
                        b.type = B_HEAD;
                        b.level = (int)h;
                        b.quote = q;
                        std::wstring txt = Trim(t.substr(h));
                        while (!txt.empty() && txt.back() == L'#')
                            txt.pop_back();
                        b.spans = ParseInline(Trim(txt));
                        out.push_back(std::move(b));
                        continue;
                    }
                }
                if (IsHr(t))
                {
                    flushPara();
                    Block b;
                    b.type = B_HR;
                    b.quote = q;
                    out.push_back(std::move(b));
                    continue;
                }
                // table
                if (t.find(L'|') != std::wstring::npos && i + 1 < N && IsTableSep(lines[i + 1]))
                {
                    flushPara();
                    Block b;
                    b.type = B_TABLE;
                    b.quote = q;
                    auto header = SplitRow(t);
                    for (const std::wstring &sc : SplitRow(lines[i + 1]))
                    {
                        const bool l = !sc.empty() && sc[0] == L':', r = !sc.empty() && sc.back() == L':';
                        b.aligns.push_back(l && r ? 1 : r ? 2
                                                          : 0);
                    }
                    std::vector<std::vector<Span>> hr;
                    for (auto &c : header)
                        hr.push_back(ParseInline(c));
                    b.rows.push_back(std::move(hr));
                    size_t j = i + 2;
                    for (; j < N; ++j)
                    {
                        int q2;
                        std::wstring r2;
                        StripQuote(lines[j], q2, r2);
                        const std::wstring t2 = Trim(r2);
                        if (t2.empty() || t2.find(L'|') == std::wstring::npos)
                            break;
                        std::vector<std::vector<Span>> row;
                        for (auto &c : SplitRow(t2))
                            row.push_back(ParseInline(c));
                        b.rows.push_back(std::move(row));
                    }
                    out.push_back(std::move(b));
                    i = j - 1;
                    continue;
                }
                // list item
                int lv;
                std::wstring mk, tx;
                if (ListMarker(rest, lv, mk, tx))
                {
                    flushPara();
                    Block b;
                    b.type = B_LIST;
                    b.level = levelOf(lv);
                    b.quote = q;
                    b.marker = mk;
                    if (StartsAt(tx, 0, L"[ ] "))
                    {
                        b.marker = L"\u2610";
                        tx = tx.substr(4);
                    }
                    else if (StartsAt(tx, 0, L"[x] ") || StartsAt(tx, 0, L"[X] "))
                    {
                        b.marker = L"\u2611";
                        tx = tx.substr(4);
                    }
                    size_t j = i + 1;
                    for (; j < N; ++j)
                    { // lazy continuation lines
                        int q2;
                        std::wstring r2;
                        StripQuote(lines[j], q2, r2);
                        if (q2 != q || blockStart(j, r2))
                            break;
                        tx += L"\n" + Trim(r2);
                    }
                    b.spans = ParseInline(tx);
                    out.push_back(std::move(b));
                    i = j - 1;
                    continue;
                }
                // paragraph text (single newlines stay line breaks: pasted chat text relies on them)
                if (inPara)
                    para += L"\n" + t;
                else
                {
                    para = t;
                    inPara = true;
                    paraQ = q;
                }
            }
            flushPara();
            return out;
        }

        // ---- inline layout --------------------------------------------------------------------------
        struct Atom
        {
            float w = 0, asc = 0, desc = 0;
            bool space = false, brk = false;
            std::vector<Op> ops;
        };

        static void BuildAtoms(const std::vector<Span> &spans, const Style &base, std::vector<Atom> &out)
        {
            for (const Span &sp : spans)
            {
                if (sp.kind == 3)
                {
                    Atom a;
                    a.brk = true;
                    out.push_back(a);
                    continue;
                }
                if (sp.kind == 2)
                {
                    MBox mb = MathBox(sp.s, sp.disp, base.size);
                    Atom a;
                    a.w = mb.w + 4.f;
                    a.asc = mb.asc;
                    a.desc = mb.desc;
                    AppendOps(a.ops, mb.ops, 2.f, 0);
                    out.push_back(std::move(a));
                    continue;
                }
                Style st = base;
                if (sp.kind == 1)
                {
                    st.fam = F_MONO;
                    st.size = base.size * 0.9f;
                    st.weight = 400;
                    st.italic = false;
                }
                else
                {
                    if (sp.bold)
                        st.weight = std::max(base.weight, 700);
                    if (sp.italic)
                        st.italic = true;
                    if (sp.link)
                        st.color = C_ACCENT;
                }
                const FontInfo &fi = Font(st);
                size_t i = 0;
                const std::wstring &t = sp.s;
                while (i < t.size())
                {
                    const bool sp0 = t[i] == L' ' || t[i] == L'\t';
                    size_t j = i;
                    while (j < t.size() && ((t[j] == L' ' || t[j] == L'\t') == sp0))
                        ++j;
                    Atom a;
                    a.asc = fi.baseline;
                    a.desc = fi.height - fi.baseline;
                    if (sp0)
                    {
                        a.space = true;
                        a.w = Width(L" ", st) * (float)(j - i > 3 ? 3 : (j - i));
                    }
                    else
                    {
                        const std::wstring word = t.substr(i, j - i);
                        const float w = Width(word, st);
                        const float pad = sp.kind == 1 ? 3.f : 0.f;
                        if (sp.kind == 1)
                            a.ops.push_back(MkRect(0, -fi.baseline * 0.95f, w + 2 * pad, (fi.height - fi.baseline) * 0.9f, 3.f, C_CODEBG));
                        Op o;
                        o.kind = OP_TEXT;
                        o.x = pad;
                        o.y = 0;
                        o.x2 = w;
                        o.st = st;
                        o.s = word;
                        o.color = st.color;
                        if (sp.link)
                            o.url = sp.url; // underlined while drawing, so long links can still be split to fit
                        a.ops.push_back(o);
                        if (sp.strike)
                            a.ops.push_back(MkLine(0, -0.3f * st.size, w, -0.3f * st.size, 1.f, st.color));
                        a.w = w + 2 * pad;
                    }
                    out.push_back(std::move(a));
                    i = j;
                }
            }
        }

        // Splits plain over-wide words so nothing is clipped on the right.
        static void SplitWide(std::vector<Atom> &atoms, float width)
        {
            std::vector<Atom> res;
            for (Atom &a : atoms)
            {
                if (a.space || a.brk || a.w <= width || a.ops.size() != 1 || a.ops[0].kind != OP_TEXT || width < 20.f)
                {
                    res.push_back(std::move(a));
                    continue;
                }
                const Op src = a.ops[0];
                std::wstring rem = src.s;
                while (!rem.empty())
                {
                    size_t lo = 1, hi = rem.size();
                    while (lo < hi)
                    { // longest prefix that fits
                        const size_t mid = (lo + hi + 1) / 2;
                        if (Width(rem.substr(0, mid), src.st) <= width)
                            lo = mid;
                        else
                            hi = mid - 1;
                    }
                    Atom piece;
                    Op o = src;
                    o.s = rem.substr(0, lo);
                    o.x = 0;
                    o.x2 = Width(o.s, src.st);
                    piece.w = o.x2;
                    piece.asc = a.asc;
                    piece.desc = a.desc;
                    piece.ops.push_back(o);
                    res.push_back(std::move(piece));
                    rem.erase(0, lo);
                    if (!rem.empty())
                    {
                        Atom br;
                        br.brk = true;
                        res.push_back(br);
                    }
                }
            }
            atoms.swap(res);
        }

        // Greedy line breaking; returns the height used. firstBaseline = baseline of line 1 (relative to y).
        static float LayoutAtoms(std::vector<Atom> &atoms, float x0, float width, float y, float minAsc, float minDesc, int align,
                                 std::vector<Op> &out, float *firstBaseline = nullptr)
        {
            SplitWide(atoms, width);
            const float extra = 0.12f * (minAsc + minDesc);
            float used = 0;
            bool first = true;
            size_t i = 0;
            const size_t N = atoms.size();
            while (i < N)
            {
                while (i < N && atoms[i].space)
                    ++i;
                if (i >= N)
                    break;
                size_t j = i;
                float x = 0;
                if (!atoms[i].brk)
                {
                    while (j < N && !atoms[j].brk)
                    {
                        if (!atoms[j].space && x + atoms[j].w > width + 0.5f && j > i)
                            break;
                        x += atoms[j].w;
                        ++j;
                    }
                }
                size_t e = j;
                while (e > i && atoms[e - 1].space)
                {
                    x -= atoms[e - 1].w;
                    --e;
                }
                float asc = minAsc, desc = minDesc;
                for (size_t k = i; k < e; ++k)
                {
                    asc = std::max(asc, atoms[k].asc);
                    desc = std::max(desc, atoms[k].desc);
                }
                const float baseline = y + used + extra * 0.5f + asc;
                if (first)
                {
                    if (firstBaseline)
                        *firstBaseline = baseline - y;
                    first = false;
                }
                float cx = x0 + (align == 1 ? (width - x) / 2 : align == 2 ? width - x
                                                                           : 0.f);
                for (size_t k = i; k < e; ++k)
                {
                    AppendOps(out, atoms[k].ops, cx, baseline);
                    cx += atoms[k].w;
                }
                used += asc + desc + extra;
                i = (j < N && atoms[j].brk) ? j + 1 : j;
                if (i >= N && j < N && atoms[j].brk)
                    used += minAsc + minDesc + extra; // trailing explicit break
            }
            if (first)
            {
                if (firstBaseline)
                    *firstBaseline = minAsc + extra * 0.5f;
                used = minAsc + minDesc + extra;
            }
            return used;
        }

        static float LayoutSpans(const std::vector<Span> &spans, const Style &st, float x0, float width, float y, int align,
                                 std::vector<Op> &ops, float *firstBaseline = nullptr)
        {
            std::vector<Atom> atoms;
            BuildAtoms(spans, st, atoms);
            const FontInfo &fi = Font(st);
            return LayoutAtoms(atoms, x0, width, y, fi.baseline, fi.height - fi.baseline, align, ops, firstBaseline);
        }

        static std::wstring PlainOf(const std::vector<Span> &spans)
        {
            std::wstring r;
            for (auto &s : spans)
            {
                if (s.kind == 3)
                    r += L' ';
                else
                    r += s.s;
            }
            return r;
        }

        struct Doc
        {
            std::vector<Op> ops;
            float height = 0;
        };

        static Doc BuildDoc(const std::wstring &src, float W, float base)
        {
            Doc d;
            const std::vector<Block> blocks = ParseBlocks(src);
            float y = 0;
            for (size_t bi = 0; bi < blocks.size(); ++bi)
            {
                const Block &b = blocks[bi];
                const float y0 = y;
                const float x0 = b.quote * 14.f, w = std::max(40.f, W - x0);
                Style bs;
                bs.size = base;
                switch (b.type)
                {
                case B_HEAD:
                {
                    static const float hm[7] = {1.f, 1.65f, 1.4f, 1.2f, 1.08f, 1.f, .95f};
                    if (y > 0)
                        y += base * 0.3f;
                    bs.size = base * hm[std::min(6, std::max(1, b.level))];
                    bs.weight = 700;
                    y += LayoutSpans(b.spans, bs, x0, w, y, 0, d.ops);
                    if (b.level <= 2)
                    {
                        y += 3;
                        d.ops.push_back(MkLine(x0, y, x0 + w, y, 1.f, C_BORDER));
                        y += 3;
                    }
                    break;
                }
                case B_PARA:
                    y += LayoutSpans(b.spans, bs, x0, w, y, 0, d.ops);
                    break;
                case B_LIST:
                {
                    const float mx = x0 + b.level * 18.f, ordered = (b.marker != L"*" && b.marker != L"\u2610" && b.marker != L"\u2611") ? 1.f : 0.f;
                    const float tx = mx + (ordered > 0 ? 24.f : 17.f);
                    float fb = 0;
                    const float h = LayoutSpans(b.spans, bs, tx, std::max(30.f, W - tx), y, 0, d.ops, &fb);
                    std::wstring mk = b.marker;
                    if (mk == L"*")
                        mk = b.level == 0 ? L"\u2022" : b.level == 1 ? L"\u25E6"
                                                                     : L"\u25AA";
                    Op o;
                    o.kind = OP_TEXT;
                    o.st = bs;
                    o.st.color = C_SUB;
                    o.s = mk;
                    o.color = C_SUB;
                    o.x2 = Width(mk, o.st);
                    o.x = ordered > 0 ? tx - 5.f - o.x2 : mx + 2.f;
                    o.y = y + fb;
                    d.ops.push_back(o);
                    y += h;
                    break;
                }
                case B_CODE:
                {
                    Style cs = bs;
                    cs.fam = F_MONO;
                    cs.size = base * 0.88f;
                    const FontInfo &fi = Font(cs);
                    const float cw = std::max(1.f, Width(L"M", cs)), inner = w - 20.f;
                    const int cpl = std::max(8, (int)(inner / cw));
                    std::vector<std::wstring> rows;
                    size_t pos = 0;
                    const std::wstring &tx = b.text;
                    for (;;)
                    {
                        size_t e = tx.find(L'\n', pos);
                        std::wstring line = tx.substr(pos, e == std::wstring::npos ? std::wstring::npos : e - pos);
                        for (auto &ch : line)
                            if (ch == L'\t')
                                ch = L' ';
                        if (line.empty())
                            rows.push_back(L"");
                        for (size_t k = 0; k < line.size(); k += (size_t)cpl)
                            rows.push_back(line.substr(k, (size_t)cpl));
                        if (e == std::wstring::npos)
                            break;
                        pos = e + 1;
                    }
                    const float lh = fi.height * 1.08f, pad = 8.f, labelH = b.lang.empty() ? 0.f : base * 0.75f;
                    const float H = rows.size() * lh + 2 * pad + labelH * 0.6f;
                    d.ops.push_back(MkRect(x0, y, x0 + w, y + H, 6.f, C_CODEBG));
                    if (!b.lang.empty())
                    {
                        Style ls = bs;
                        ls.size = base * 0.72f;
                        ls.color = C_SUB;
                        Op o;
                        o.kind = OP_TEXT;
                        o.st = ls;
                        o.s = b.lang;
                        o.color = C_SUB;
                        o.x2 = Width(b.lang, ls);
                        o.x = x0 + w - 10.f - o.x2;
                        o.y = y + pad + Font(ls).baseline * 0.9f;
                        d.ops.push_back(o);
                    }
                    float ry = y + pad + labelH * 0.3f;
                    for (auto &r : rows)
                    {
                        if (!r.empty())
                        {
                            Op o;
                            o.kind = OP_TEXT;
                            o.st = cs;
                            o.s = r;
                            o.x = x0 + 10.f;
                            o.y = ry + fi.baseline;
                            o.x2 = Width(r, cs);
                            d.ops.push_back(o);
                        }
                        ry += lh;
                    }
                    y += H;
                    break;
                }
                case B_MATH:
                {
                    float sz = base * 1.12f;
                    MBox mb = MathBox(b.text, true, sz);
                    if (mb.w > w && mb.w > 0)
                    {
                        sz = std::max(base * 0.55f, sz * w / mb.w);
                        mb = MathBox(b.text, true, sz);
                    }
                    y += 4.f;
                    AppendOps(d.ops, mb.ops, x0 + std::max(0.f, (w - mb.w) / 2), y + mb.asc);
                    y += mb.asc + mb.desc + 4.f;
                    break;
                }
                case B_HR:
                    y += 6.f;
                    d.ops.push_back(MkLine(x0, y, x0 + w, y, 1.f, C_BORDER));
                    y += 6.f;
                    break;
                case B_TABLE:
                {
                    size_t nc = 0;
                    for (auto &r : b.rows)
                        nc = std::max(nc, r.size());
                    if (!nc)
                        break;
                    std::vector<float> nat(nc, 30.f);
                    for (auto &r : b.rows)
                        for (size_t c = 0; c < r.size(); ++c)
                        {
                            const std::wstring pt = PlainOf(r[c]);
                            Style ms = bs;
                            ms.weight = 700;
                            nat[c] = std::max(nat[c], Width(pt.substr(0, 60), ms) + 18.f);
                        }
                    float total = 0;
                    for (float v : nat)
                        total += v;
                    std::vector<float> cwid(nc);
                    if (total <= w)
                    {
                        for (size_t c = 0; c < nc; ++c)
                            cwid[c] = nat[c] + (w - total) / (float)nc;
                    }
                    else
                    {
                        float sum = 0;
                        for (size_t c = 0; c < nc; ++c)
                        {
                            cwid[c] = std::max(46.f, nat[c] * w / total);
                            sum += cwid[c];
                        }
                        if (sum > w)
                            for (size_t c = 0; c < nc; ++c)
                                cwid[c] *= w / sum;
                    }
                    std::vector<float> cx(nc + 1, 0.f);
                    for (size_t c = 0; c < nc; ++c)
                        cx[c + 1] = cx[c] + cwid[c];
                    const float ty0 = y;
                    std::vector<float> rowY;
                    for (size_t r = 0; r < b.rows.size(); ++r)
                    {
                        rowY.push_back(y);
                        std::vector<Op> tmp;
                        float rh = 0;
                        Style cs = bs;
                        if (r == 0)
                            cs.weight = 700;
                        for (size_t c = 0; c < b.rows[r].size(); ++c)
                        {
                            const int al = c < b.aligns.size() ? b.aligns[c] : 0;
                            rh = std::max(rh, LayoutSpans(b.rows[r][c], cs, x0 + cx[c] + 7.f, std::max(20.f, cwid[c] - 14.f), y + 5.f, al, tmp));
                        }
                        rh += 10.f;
                        if (r == 0)
                            d.ops.push_back(MkRect(x0, y, x0 + cx[nc], y + rh, 0.f, C_HEAD));
                        d.ops.insert(d.ops.end(), tmp.begin(), tmp.end());
                        y += rh;
                        d.ops.push_back(MkLine(x0, y, x0 + cx[nc], y, 1.f, C_BORDER));
                    }
                    d.ops.push_back(MkLine(x0, ty0, x0 + cx[nc], ty0, 1.f, C_BORDER));
                    for (size_t c = 0; c <= nc; ++c)
                        d.ops.push_back(MkLine(x0 + cx[c], ty0, x0 + cx[c], y, 1.f, C_BORDER));
                    break;
                }
                }
                const bool tightNext = b.type == B_LIST && bi + 1 < blocks.size() && blocks[bi + 1].type == B_LIST;
                const float gap = tightNext ? base * 0.25f : base * 0.6f;
                if (b.quote > 0)
                {
                    const bool contNext = bi + 1 < blocks.size() && blocks[bi + 1].quote >= b.quote;
                    for (int l = 1; l <= b.quote; ++l)
                        d.ops.push_back(MkRect((l - 1) * 14.f + 1.f, y0, (l - 1) * 14.f + 4.f, y + (contNext ? gap : 0.f), 1.5f, C_BAR));
                }
                y += gap;
            }
            d.height = y;
            return d;
        }

    } // namespace rich
} // namespace ui

// ============================================================================
//  PER-USER ACCESS HELPERS (shared by the calendar files and the notification copy)
// ============================================================================
namespace usr
{
    static const std::wstring &UserSid()
    {
        static const std::wstring sid = []
        {
            std::wstring s;
            HANDLE t = nullptr;
            if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &t))
            {
                DWORD n = 0;
                GetTokenInformation(t, TokenUser, nullptr, 0, &n);
                std::vector<BYTE> b(n ? n : 1);
                LPWSTR str = nullptr;
                if (n && GetTokenInformation(t, TokenUser, b.data(), n, &n) &&
                    ConvertSidToStringSidW(((TOKEN_USER *)b.data())->User.Sid, &str))
                {
                    s = str;
                    LocalFree(str);
                }
                CloseHandle(t);
            }
            return s;
        }();
        return sid;
    }
    struct OwnerOnly // security attributes: full access for this user only
    {
        SECURITY_ATTRIBUTES sa{};
        PSECURITY_DESCRIPTOR sd = nullptr;
        // inherit: files and folders created inside the folder get the same owner-only access
        explicit OwnerOnly(bool inherit = false)
        {
            const std::wstring d = std::wstring(L"D:P(A;") + (inherit ? L"OICI" : L"") + L";FA;;;" + UserSid() + L")";
            if (!UserSid().empty() && ConvertStringSecurityDescriptorToSecurityDescriptorW(d.c_str(), SDDL_REVISION_1, &sd, nullptr))
            {
                sa.nLength = sizeof(sa);
                sa.lpSecurityDescriptor = sd;
            }
        }
        ~OwnerOnly()
        {
            if (sd)
                LocalFree(sd);
        }
        OwnerOnly(const OwnerOnly &) = delete;
        OwnerOnly &operator=(const OwnerOnly &) = delete;
        SECURITY_ATTRIBUTES *Get() { return sd ? &sa : nullptr; }
    };
} // namespace usr

// ============================================================================
//  CALENDAR ENGINE (events, local + Google data, iCalendar, ZIP, JSON)
//  Pure logic first (no Windows calls: unit-testable), the Windows layer follows below.
// ============================================================================
namespace cal
{
    static const long long kDayMs = 86400000LL;

    static long long FloorDiv(long long a, long long b)
    {
        long long q = a / b;
        return (a % b != 0 && ((a < 0) != (b < 0))) ? q - 1 : q;
    }

    // ---- UTF-8 <-> wstring (surrogate aware, independent of sizeof(wchar_t)) -------------------------------------
    static std::string ToUtf8(const std::wstring &w)
    {
        std::string o;
        o.reserve(w.size() + 8);
        for (size_t i = 0; i < w.size(); ++i)
        {
            unsigned long c = (unsigned long)w[i];
            if (sizeof(wchar_t) == 2 && c >= 0xD800 && c < 0xDC00 && i + 1 < w.size() && (unsigned long)w[i + 1] >= 0xDC00 && (unsigned long)w[i + 1] < 0xE000)
            {
                c = 0x10000 + ((c - 0xD800) << 10) + ((unsigned long)w[++i] - 0xDC00);
            }
            if (c < 0x80)
                o += (char)c;
            else if (c < 0x800)
            {
                o += (char)(0xC0 | (c >> 6));
                o += (char)(0x80 | (c & 0x3F));
            }
            else if (c < 0x10000)
            {
                o += (char)(0xE0 | (c >> 12));
                o += (char)(0x80 | ((c >> 6) & 0x3F));
                o += (char)(0x80 | (c & 0x3F));
            }
            else
            {
                o += (char)(0xF0 | (c >> 18));
                o += (char)(0x80 | ((c >> 12) & 0x3F));
                o += (char)(0x80 | ((c >> 6) & 0x3F));
                o += (char)(0x80 | (c & 0x3F));
            }
        }
        return o;
    }
    static std::wstring FromUtf8(const std::string &s)
    {
        std::wstring o;
        o.reserve(s.size());
        for (size_t i = 0; i < s.size();)
        {
            unsigned char b = (unsigned char)s[i];
            unsigned long c;
            int n;
            if (b < 0x80)
            {
                c = b;
                n = 1;
            }
            else if ((b >> 5) == 6)
            {
                c = b & 0x1F;
                n = 2;
            }
            else if ((b >> 4) == 14)
            {
                c = b & 0x0F;
                n = 3;
            }
            else if ((b >> 3) == 30)
            {
                c = b & 0x07;
                n = 4;
            }
            else
            {
                o += (wchar_t)0xFFFD;
                ++i;
                continue;
            }
            if (i + (size_t)n > s.size())
            {
                o += (wchar_t)0xFFFD;
                break;
            }
            bool bad = false;
            for (int k = 1; k < n; ++k)
            {
                unsigned char cc = (unsigned char)s[i + k];
                if ((cc >> 6) != 2)
                {
                    bad = true;
                    break;
                }
                c = (c << 6) | (cc & 0x3F);
            }
            if (bad)
            {
                o += (wchar_t)0xFFFD;
                ++i;
                continue;
            }
            i += (size_t)n;
            if (sizeof(wchar_t) == 2 && c >= 0x10000)
            {
                c -= 0x10000;
                o += (wchar_t)(0xD800 + (c >> 10));
                o += (wchar_t)(0xDC00 + (c & 0x3FF));
            }
            else
                o += (wchar_t)c;
        }
        return o;
    }

    static std::wstring W(const char *s) { return FromUtf8(s ? std::string(s) : std::string()); }
    static std::string Up(std::string s)
    {
        for (auto &c : s)
            if (c >= 'a' && c <= 'z')
                c = (char)(c - 32);
        return s;
    }
    static std::wstring LowerW(std::wstring s)
    {
        for (auto &c : s)
            c = (wchar_t)towlower(c);
        return s;
    }
    static std::string Trim8(const std::string &s)
    {
        size_t a = 0, b = s.size();
        while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n'))
            ++a;
        while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n'))
            --b;
        return s.substr(a, b - a);
    }
    static std::wstring TrimW(const std::wstring &s)
    {
        size_t a = 0, b = s.size();
        while (a < b && iswspace(s[a]))
            ++a;
        while (b > a && iswspace(s[b - 1]))
            --b;
        return s.substr(a, b - a);
    }
    static bool EqNoCaseW(const std::wstring &a, const std::wstring &b) { return LowerW(a) == LowerW(b); }

    static std::string HexOf(const unsigned char *p, size_t n)
    {
        static const char *d = "0123456789abcdef";
        std::string o;
        o.reserve(n * 2);
        for (size_t i = 0; i < n; ++i)
        {
            o += d[p[i] >> 4];
            o += d[p[i] & 15];
        }
        return o;
    }
    static bool UnhexTo(const std::string &h, std::vector<unsigned char> &out)
    {
        out.clear();
        if (h.size() % 2)
            return false;
        auto v = [](char c) -> int
        { return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10
                                              : c >= 'A' && c <= 'F'   ? c - 'A' + 10
                                                                       : -1; };
        for (size_t i = 0; i < h.size(); i += 2)
        {
            int a = v(h[i]), b = v(h[i + 1]);
            if (a < 0 || b < 0)
                return false;
            out.push_back((unsigned char)(a * 16 + b));
        }
        return true;
    }

    // FNV-1a 64-bit (identity hashes, not security)
    static unsigned long long Fnv(const std::string &s, unsigned long long h = 1469598103934665603ULL)
    {
        for (unsigned char c : s)
        {
            h ^= c;
            h *= 1099511628211ULL;
        }
        return h;
    }
    static std::wstring Hex64(unsigned long long v)
    {
        wchar_t b[20];
        for (int i = 15; i >= 0; --i)
        {
            b[i] = L"0123456789abcdef"[v & 15];
            v >>= 4;
        }
        b[16] = 0;
        return b;
    }

    // ---- model -------------------------------------------------------------------------------------------------
    // Event times: timed events hold UTC milliseconds, all-day events whole days since 1970-01-01 (end exclusive).
    struct Event
    {
        std::wstring id;  // local: "e<n>"; Google: the Google event id
        std::wstring cal; // owning calendar id
        std::wstring uid; // iCalendar UID (import identity)
        std::wstring rid; // original start of a detached override (decimal), empty for ordinary events
        std::wstring title, desc, loc;
        std::wstring tz; // zone of the first start: "" = UTC, "*" = the PC's own zone, else an IANA name (drives repeats)
        bool allDay = false, edited = false, readOnly = false;
        long long s = 0, e = 0;
        int color = -1; // -1 = the calendar's colour, else 0xRRGGBB
        std::wstring rrule;
        std::vector<long long> ex, rd; // excluded / extra start values (same unit as s)
        std::wstring etag;
    };
    struct Calendar
    {
        std::wstring id, name;
        int color = 0x3B82F6;
        bool visible = true;
        bool imported = false;
        std::wstring srcKind, srcUrl; // "file" | "zip" | "url"
        long long lastImport = 0;
        // Google
        std::wstring acct, gid, role; // account (e-mail), Google calendar id, accessRole
        bool primary = false;
        int repeatDefault = 0; // local calendars: what a NEW event in it repeats by (0 = never, 4 = yearly)
        bool ReadOnly() const { return role == L"reader" || role == L"freeBusyReader"; }
    };

    // ---- time zones ------------------------------------------------------------------------------------------------
    // Platform hooks (the Windows layer installs them; tests install fakes).
    static bool (*g_zoneOffset)(const std::wstring &tz, long long utcMs, long long &offMs) = nullptr; // named zones
    static long long (*g_localOffset)(long long utcMs) = nullptr;                                     // the PC's own zone
    static std::atomic<int> g_unknownTz{0};                                                           // counted while importing

    static long long ZoneOff(const std::wstring &tz, long long utcMs)
    {
        if (tz.empty() || tz == L"UTC" || tz == L"Z")
            return 0;
        if (tz == L"*")
            return g_localOffset ? g_localOffset(utcMs) : 0;
        long long o = 0;
        if (g_zoneOffset && g_zoneOffset(tz, utcMs, o))
            return o;
        ++g_unknownTz; // unknown zone: behave like a floating time
        return g_localOffset ? g_localOffset(utcMs) : 0;
    }
    static long long WallToUtc(const std::wstring &tz, long long wallMs)
    {
        const long long o1 = ZoneOff(tz, wallMs - ZoneOff(tz, wallMs));
        return wallMs - o1;
    }
    static long long UtcToWall(const std::wstring &tz, long long utcMs) { return utcMs + ZoneOff(tz, utcMs); }
    static long long LocalDayOf(long long utcMs) { return FloorDiv(utcMs + (g_localOffset ? g_localOffset(utcMs) : 0), kDayMs); }

    // Local days (inclusive) that a stored span touches.
    static void SpanDays(bool allDay, long long s, long long e, long long &d0, long long &d1)
    {
        if (allDay)
        {
            d0 = s;
            d1 = e > s ? e - 1 : s;
        }
        else
        {
            d0 = LocalDayOf(s);
            d1 = e > s ? LocalDayOf(e - 1) : d0;
        }
    }

    // ---- iCalendar -------------------------------------------------------------------------------------------------
    struct Prop
    {
        std::string name, value;
        std::vector<std::pair<std::string, std::string>> params;
        std::string Param(const char *k) const
        {
            for (auto &p : params)
                if (p.first == k)
                    return p.second;
            return std::string();
        }
    };

    static bool ParseLine(const std::string &l, Prop &p)
    {
        p = Prop();
        size_t i = 0;
        while (i < l.size() && l[i] != ';' && l[i] != ':')
            ++i;
        if (i >= l.size())
            return false;
        p.name = Up(Trim8(l.substr(0, i)));
        if (p.name.empty())
            return false;
        while (i < l.size() && l[i] == ';')
        {
            size_t k = ++i;
            while (i < l.size() && l[i] != '=' && l[i] != ';' && l[i] != ':')
                ++i;
            std::string key = Up(l.substr(k, i - k)), val;
            if (i < l.size() && l[i] == '=')
            {
                ++i;
                if (i < l.size() && l[i] == '"')
                {
                    size_t q = l.find('"', i + 1);
                    if (q == std::string::npos)
                        q = l.size();
                    val = l.substr(i + 1, q - i - 1);
                    i = std::min(l.size(), q + 1);
                }
                else
                {
                    size_t v0 = i;
                    while (i < l.size() && l[i] != ';' && l[i] != ':')
                        ++i;
                    val = l.substr(v0, i - v0);
                }
            }
            p.params.push_back({key, val});
        }
        if (i >= l.size() || l[i] != ':')
            return false;
        p.value = l.substr(i + 1);
        return true;
    }

    static std::string UnescText(const std::string &s)
    {
        std::string o;
        o.reserve(s.size());
        for (size_t i = 0; i < s.size(); ++i)
        {
            if (s[i] == '\\' && i + 1 < s.size())
            {
                const char n = s[++i];
                o += (n == 'n' || n == 'N') ? '\n' : n;
            }
            else
                o += s[i];
        }
        return o;
    }
    static std::string EscText(const std::string &s)
    {
        std::string o;
        for (char c : s)
        {
            if (c == '\\' || c == ';' || c == ',')
            {
                o += '\\';
                o += c;
            }
            else if (c == '\n')
                o += "\\n";
            else if (c != '\r')
                o += c;
        }
        return o;
    }

    static bool Digits(const std::string &s, size_t pos, size_t n, int &v)
    {
        if (pos + n > s.size())
            return false;
        v = 0;
        for (size_t i = 0; i < n; ++i)
        {
            if (s[pos + i] < '0' || s[pos + i] > '9')
                return false;
            v = v * 10 + (s[pos + i] - '0');
        }
        return true;
    }
    // "20260315" or "20260315T093000[Z]". days since 1970 + ms of day.
    static bool ParseDateTime(const std::string &v0, bool &dateOnly, bool &utc, long long &days, long long &msOfDay)
    {
        const std::string v = Trim8(v0);
        int y, m, d;
        if (!Digits(v, 0, 4, y) || !Digits(v, 4, 2, m) || !Digits(v, 6, 2, d))
            return false;
        if (m < 1 || m > 12 || d < 1 || d > 31 || y < 1601 || y > 9998)
            return false;
        days = td::DaysFromCivil(y, m, d);
        msOfDay = 0;
        utc = false;
        dateOnly = v.size() == 8;
        if (dateOnly)
            return true;
        if (v.size() < 15 || v[8] != 'T')
            return false;
        int hh, mi, ss;
        if (!Digits(v, 9, 2, hh) || !Digits(v, 11, 2, mi) || !Digits(v, 13, 2, ss))
            return false;
        if (hh > 24 || mi > 59 || ss > 60)
            return false;
        msOfDay = ((long long)hh * 3600 + mi * 60 + std::min(ss, 59)) * 1000;
        utc = v.size() > 15 && (v[15] == 'Z' || v[15] == 'z');
        return true;
    }
    // ISO 8601 duration -> ms (P1W, P1DT2H30M, PT45M). Negative is rejected.
    static bool ParseDuration(const std::string &v, long long &ms)
    {
        size_t i = 0;
        if (i < v.size() && v[i] == '+')
            ++i;
        if (i >= v.size() || v[i] != 'P')
            return false;
        ++i;
        bool timePart = false;
        long long total = 0;
        bool any = false;
        while (i < v.size())
        {
            if (v[i] == 'T')
            {
                timePart = true;
                ++i;
                continue;
            }
            long long n = 0;
            size_t st = i;
            while (i < v.size() && v[i] >= '0' && v[i] <= '9')
                n = n * 10 + (v[i++] - '0');
            if (i == st || i >= v.size())
                return false;
            const char u = v[i++];
            any = true;
            if (u == 'W')
                total += n * 7 * kDayMs;
            else if (u == 'D')
                total += n * kDayMs;
            else if (u == 'H' && timePart)
                total += n * 3600000;
            else if (u == 'M' && timePart)
                total += n * 60000;
            else if (u == 'S' && timePart)
                total += n * 1000;
            else
                return false;
        }
        ms = total;
        return any;
    }

    // One DATE / DATE-TIME property value -> the stored unit. Floating times are "*" (the PC's zone).
    struct TimeVal
    {
        bool ok = false, allDay = false;
        long long v = 0;
        std::wstring tz;
    };
    static TimeVal ReadTime(const Prop &p, const std::string &value)
    {
        TimeVal t;
        bool dateOnly, utc;
        long long days, ms;
        if (!ParseDateTime(value, dateOnly, utc, days, ms))
            return t;
        t.ok = true;
        if (dateOnly || Up(p.Param("VALUE")) == "DATE")
        {
            t.allDay = true;
            t.v = days;
            return t;
        }
        const long long wall = days * kDayMs + ms;
        if (utc)
        {
            t.v = wall;
            t.tz.clear();
        }
        else
        {
            std::wstring tz = FromUtf8(p.Param("TZID"));
            t.tz = tz.empty() ? L"*" : tz;
            t.v = WallToUtc(t.tz, wall);
        }
        return t;
    }

    static std::wstring GenUid(const Event &e)
    {
        std::string k = ToUtf8(e.title) + "|" + std::to_string(e.s) + "|" + std::to_string(e.e) + "|" + ToUtf8(e.loc) + "|" + (e.allDay ? "d" : "t");
        return L"wkgen-" + Hex64(Fnv(k));
    }
    // Identity of an event inside a source (UID + the original start of a detached override).
    static std::wstring EventKey(const Event &e) { return e.uid + L"\x1F" + e.rid; }

    static int ParseColor(const std::string &v0)
    {
        std::string v = Trim8(v0);
        if (v.size() == 7 && v[0] == '#')
        {
            unsigned x = 0;
            for (size_t i = 1; i < 7; ++i)
            {
                const char c = v[i];
                int d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10
                                                     : c >= 'A' && c <= 'F'   ? c - 'A' + 10
                                                                              : -1;
                if (d < 0)
                    return -1;
                x = x * 16 + (unsigned)d;
            }
            return (int)x;
        }
        if (v.size() == 9 && v[0] == '#') // #RRGGBBAA (Apple)
            return ParseColor(v.substr(0, 7));
        static const struct
        {
            const char *n;
            int c;
        } names[] = {{"red", 0xFF0000}, {"orange", 0xFFA500}, {"yellow", 0xFFD400}, {"green", 0x008000}, {"blue", 0x0000FF}, {"purple", 0x800080}, {"pink", 0xFFC0CB}, {"brown", 0xA52A2A}, {"gray", 0x808080}, {"grey", 0x808080}, {"black", 0x000000}, {"teal", 0x008080}, {"cyan", 0x00FFFF}, {"magenta", 0xFF00FF}, {"navy", 0x000080}};
        std::string l;
        for (char c : v)
            l += (char)((c >= 'A' && c <= 'Z') ? c + 32 : c);
        for (auto &n : names)
            if (l == n.n)
                return n.c;
        return -1;
    }

    struct IcsResult
    {
        std::wstring calName;
        int calColor = -1;
        std::vector<Event> evs;
        int skipped = 0;   // events that could not be read
        int cancelled = 0; // cancelled events (dropped)
        int unknownTz = 0; // events whose time zone was unknown (treated as local time)
        bool sawCalendar = false;
        bool complete = false; // END:VCALENDAR was reached: the source was not cut off
    };

    static std::vector<std::string> Unfold(const std::string &raw)
    {
        std::vector<std::string> lines;
        size_t i = 0;
        if (raw.size() >= 3 && (unsigned char)raw[0] == 0xEF && (unsigned char)raw[1] == 0xBB && (unsigned char)raw[2] == 0xBF)
            i = 3;
        while (i < raw.size())
        {
            size_t e = raw.find('\n', i);
            if (e == std::string::npos)
                e = raw.size();
            size_t le = e;
            if (le > i && raw[le - 1] == '\r')
                --le;
            if (le > i && (raw[i] == ' ' || raw[i] == '\t') && !lines.empty())
                lines.back().append(raw, i + 1, le - i - 1);
            else if (le > i)
                lines.emplace_back(raw, i, le - i);
            i = e + 1;
        }
        return lines;
    }

    static void ParseIcs(const std::string &raw, IcsResult &out)
    {
        const std::vector<std::string> lines = Unfold(raw);
        std::vector<std::string> stack;
        struct Raw
        {
            Event ev;
            bool hasRid = false, cancelled = false;
            long long ridV = 0;
            bool ridAllDay = false;
            std::wstring ridTz;
            bool hasEnd = false, hasDur = false;
            long long durMs = 0;
            TimeVal endT;
            bool hasStart = false, tzMiss = false;
            int tzAtStart = 0;
            std::vector<std::pair<Prop, std::string>> exd, rdt;
        };
        Raw cur;
        bool inEvent = false;
        std::vector<Raw> raws;
        for (const std::string &line : lines)
        {
            Prop p;
            if (!ParseLine(line, p))
                continue;
            if (p.name == "BEGIN")
            {
                const std::string c = Up(Trim8(p.value));
                stack.push_back(c);
                if (c == "VCALENDAR")
                    out.sawCalendar = true;
                if (c == "VEVENT" && stack.size() >= 2 && stack[stack.size() - 2] == "VCALENDAR")
                {
                    inEvent = true;
                    cur = Raw();
                    cur.tzAtStart = g_unknownTz;
                }
                continue;
            }
            if (p.name == "END")
            {
                const std::string c = Up(Trim8(p.value));
                if (c == "VCALENDAR" && stack.size() == 1)
                    out.complete = true;
                if (!stack.empty())
                    stack.pop_back();
                if (c == "VEVENT" && inEvent)
                {
                    inEvent = false;
                    cur.tzMiss = g_unknownTz > cur.tzAtStart;
                    raws.push_back(std::move(cur));
                    cur = Raw();
                }
                continue;
            }
            if (stack.empty())
                continue;
            if (inEvent && stack.back() == "VEVENT")
            {
                Event &e = cur.ev;
                if (p.name == "UID")
                    e.uid = FromUtf8(Trim8(p.value));
                else if (p.name == "SUMMARY")
                    e.title = FromUtf8(UnescText(p.value));
                else if (p.name == "DESCRIPTION")
                    e.desc = FromUtf8(UnescText(p.value));
                else if (p.name == "LOCATION")
                    e.loc = FromUtf8(UnescText(p.value));
                else if (p.name == "STATUS")
                    cur.cancelled = Up(Trim8(p.value)) == "CANCELLED";
                else if (p.name == "DTSTART")
                {
                    TimeVal t = ReadTime(p, p.value);
                    if (t.ok)
                    {
                        cur.hasStart = true;
                        e.allDay = t.allDay;
                        e.s = t.v;
                        e.tz = t.tz;
                    }
                }
                else if (p.name == "DTEND")
                {
                    cur.endT = ReadTime(p, p.value);
                    cur.hasEnd = cur.endT.ok;
                }
                else if (p.name == "DURATION")
                    cur.hasDur = ParseDuration(Trim8(p.value), cur.durMs);
                else if (p.name == "RRULE")
                    e.rrule = FromUtf8(Trim8(p.value));
                else if (p.name == "EXDATE")
                    cur.exd.push_back({p, p.value});
                else if (p.name == "RDATE")
                    cur.rdt.push_back({p, p.value});
                else if (p.name == "RECURRENCE-ID")
                {
                    TimeVal t = ReadTime(p, p.value);
                    if (t.ok)
                    {
                        cur.hasRid = true;
                        cur.ridV = t.v;
                        cur.ridAllDay = t.allDay;
                    }
                }
                else if (p.name == "COLOR" || p.name == "X-WK-COLOR")
                    e.color = ParseColor(p.value);
                continue;
            }
            if (stack.size() == 1 && stack[0] == "VCALENDAR")
            {
                if (p.name == "X-WR-CALNAME" || (p.name == "NAME" && out.calName.empty()))
                    out.calName = FromUtf8(UnescText(p.value));
                else if (p.name == "COLOR" || p.name == "X-APPLE-CALENDAR-COLOR" || p.name == "X-WR-CALCOLOR")
                    out.calColor = ParseColor(p.value);
            }
        }
        // Raw -> Event
        std::map<std::wstring, size_t> masterIdx; // uid -> index in out.evs of the series / ordinary event
        std::vector<std::pair<size_t, long long>> pendingEx;
        std::vector<std::pair<std::wstring, long long>> detached; // (uid, original start) of every detached override
        for (Raw &r : raws)
        {
            Event &e = r.ev;
            if (!r.hasStart)
            {
                ++out.skipped;
                continue;
            }
            // end
            if (r.hasEnd && r.endT.allDay == e.allDay)
                e.e = r.endT.v;
            else if (r.hasEnd) // mixed date / date-time: trust the end instant
                e.e = r.endT.allDay ? (e.allDay ? r.endT.v : e.s) : (e.allDay ? FloorDiv(r.endT.v + kDayMs - 1, kDayMs) : r.endT.v); // all-day start: the end is counted in days
            else if (r.hasDur)
                e.e = e.allDay ? e.s + std::max<long long>(1, r.durMs / kDayMs) : e.s + r.durMs;
            else
                e.e = e.allDay ? e.s + 1 : e.s;
            if (e.allDay && e.e <= e.s)
                e.e = e.s + 1;
            if (!e.allDay && e.e < e.s)
                e.e = e.s;
            if (e.uid.empty())
                e.uid = GenUid(e);
            if (r.tzMiss)
                ++out.unknownTz;
            if (r.cancelled)
            {
                ++out.cancelled;
                if (r.hasRid)
                    detached.push_back({e.uid, r.ridV}); // a cancelled instance of a series: the series skips it
                continue;
            }
            // EXDATE / RDATE
            auto conv = [&](const Prop &p, const std::string &val, std::vector<long long> &dst)
            {
                size_t st = 0;
                while (st <= val.size())
                {
                    size_t c = val.find(',', st);
                    if (c == std::string::npos)
                        c = val.size();
                    const std::string one = val.substr(st, c - st);
                    st = c + 1;
                    if (one.empty())
                        continue;
                    TimeVal t = ReadTime(p, one);
                    if (!t.ok)
                        continue;
                    if (t.allDay && !e.allDay) // a date for a timed series: that day at the series' time of day
                    {
                        const long long wall0 = UtcToWall(e.tz, e.s);
                        const long long tod = wall0 - FloorDiv(wall0, kDayMs) * kDayMs;
                        dst.push_back(WallToUtc(e.tz, t.v * kDayMs + tod));
                    }
                    else if (!t.allDay && e.allDay)
                        dst.push_back(FloorDiv(t.v, kDayMs));
                    else
                        dst.push_back(t.v);
                }
            };
            for (auto &x : r.exd)
                conv(x.first, x.second, e.ex);
            for (auto &x : r.rdt)
                conv(x.first, x.second, e.rd);
            if (r.hasRid)
            {
                long long rv = r.ridV;
                if (r.ridAllDay && !e.allDay)
                    rv = e.s;
                else if (!r.ridAllDay && e.allDay)
                    rv = FloorDiv(rv, kDayMs);
                e.rid = std::to_wstring(rv);
                e.rrule.clear();
                detached.push_back({e.uid, rv});
            }
            out.evs.push_back(std::move(e));
            if (!r.hasRid)
                masterIdx[out.evs.back().uid] = out.evs.size() - 1;
        }
        // A detached override replaces one instance of its series: the series must not also produce that instance.
        for (auto &d : detached)
        {
            auto it = masterIdx.find(d.first);
            if (it != masterIdx.end() && !out.evs[it->second].rrule.empty())
            {
                auto &ex = out.evs[it->second].ex;
                if (std::find(ex.begin(), ex.end(), d.second) == ex.end())
                    ex.push_back(d.second);
            }
        }
    }

    // ---- iCalendar writer ----------------------------------------------------------------------------------------
    static void FoldLine(std::string &out, const std::string &line)
    {
        size_t i = 0, first = 75;
        while (i < line.size())
        {
            size_t n = std::min(first, line.size() - i);
            if (i + n < line.size()) // never cut inside a UTF-8 sequence
                while (n > 1 && ((unsigned char)line[i + n] & 0xC0) == 0x80)
                    --n;
            out.append(line, i, n);
            out += "\r\n";
            i += n;
            if (i < line.size())
                out += ' ';
            first = 74;
        }
        if (line.empty())
            out += "\r\n";
    }
    static std::string IcsDate(long long days)
    {
        int y, m, d;
        td::CivilFromDays(days, y, m, d);
        char b[16];
        snprintf(b, sizeof b, "%04d%02d%02d", y, m, d);
        return b;
    }
    static std::string IcsDateTime(long long wallMs, bool z)
    {
        const long long days = FloorDiv(wallMs, kDayMs);
        const long long ms = wallMs - days * kDayMs;
        int y, m, d;
        td::CivilFromDays(days, y, m, d);
        char b[24];
        snprintf(b, sizeof b, "%04d%02d%02dT%02d%02d%02d%s", y, m, d, (int)(ms / 3600000), (int)(ms / 60000 % 60), (int)(ms / 1000 % 60), z ? "Z" : "");
        return b;
    }
    static bool LooksIana(const std::wstring &tz) { return tz.find(L'/') != std::wstring::npos && tz.find(L' ') == std::wstring::npos; }

    static std::string WriteIcs(const std::wstring &calName, int calColor, const std::vector<const Event *> &evs, long long nowMs)
    {
        std::string o;
        auto L = [&](const std::string &s)
        { FoldLine(o, s); };
        L("BEGIN:VCALENDAR");
        L("VERSION:2.0");
        L("PRODID:-//Shifting Whistler//WinKlok//EN");
        L("CALSCALE:GREGORIAN");
        if (!calName.empty())
            L("X-WR-CALNAME:" + EscText(ToUtf8(calName)));
        if (calColor >= 0)
        {
            char b[16];
            snprintf(b, sizeof b, "#%06X", calColor & 0xFFFFFF);
            L(std::string("X-APPLE-CALENDAR-COLOR:") + b);
        }
        for (const Event *pe : evs)
        {
            const Event &e = *pe;
            L("BEGIN:VEVENT");
            L("UID:" + ToUtf8(e.uid.empty() ? GenUid(e) : e.uid));
            L("DTSTAMP:" + IcsDateTime(nowMs, true));
            const bool zoned = !e.allDay && !e.rrule.empty() && LooksIana(e.tz);
            // A repeating (or changed-occurrence) event in the PC's own zone is written as floating local time: an external calendar
            // then keeps it at the same wall-clock time across daylight-saving changes, as WinKlok does, instead of at a fixed UTC hour.
            const bool floating = !e.allDay && e.tz == L"*" && (!e.rrule.empty() || !e.rid.empty());
            const auto Tm = [&](long long x)
            { return floating ? IcsDateTime(UtcToWall(L"*", x), false) : IcsDateTime(x, true); };
            if (!e.rid.empty())
            {
                const long long rv = td::ToLL(e.rid, 0);
                L(e.allDay ? "RECURRENCE-ID;VALUE=DATE:" + IcsDate(rv) : "RECURRENCE-ID:" + Tm(rv));
            }
            if (e.allDay)
            {
                L("DTSTART;VALUE=DATE:" + IcsDate(e.s));
                L("DTEND;VALUE=DATE:" + IcsDate(std::max(e.e, e.s + 1)));
            }
            else if (zoned)
            {
                L("DTSTART;TZID=" + ToUtf8(e.tz) + ":" + IcsDateTime(UtcToWall(e.tz, e.s), false));
                L("DTEND;TZID=" + ToUtf8(e.tz) + ":" + IcsDateTime(UtcToWall(e.tz, e.e), false));
            }
            else
            {
                L("DTSTART:" + Tm(e.s));
                L("DTEND:" + Tm(e.e));
            }
            L("SUMMARY:" + EscText(ToUtf8(e.title)));
            if (!e.desc.empty())
                L("DESCRIPTION:" + EscText(ToUtf8(e.desc)));
            if (!e.loc.empty())
                L("LOCATION:" + EscText(ToUtf8(e.loc)));
            if (!e.rrule.empty())
            {
                L("RRULE:" + ToUtf8(e.rrule));
                for (long long x : e.ex)
                {
                    if (e.allDay)
                        L("EXDATE;VALUE=DATE:" + IcsDate(x));
                    else if (zoned)
                        L("EXDATE;TZID=" + ToUtf8(e.tz) + ":" + IcsDateTime(UtcToWall(e.tz, x), false));
                    else
                        L("EXDATE:" + Tm(x));
                }
            }
            if (e.color >= 0)
            {
                char b[16];
                snprintf(b, sizeof b, "#%06X", e.color & 0xFFFFFF);
                L(std::string("X-WK-COLOR:") + b);
            }
            L("END:VEVENT");
        }
        L("END:VCALENDAR");
        return o;
    }

    // ---- recurrence (RRULE) --------------------------------------------------------------------------------------
    struct Rule
    {
        int freq = 0; // 1 daily, 2 weekly, 3 monthly, 4 yearly; 0 = not supported (only the first occurrence is shown)
        int interval = 1, count = 0, wkst = 1;
        bool untilIsDate = true;
        long long until = 0; // days when untilIsDate, else UTC ms
        bool hasUntil = false;
        std::vector<std::pair<int, int>> byday; // (ordinal, weekday 0 = Sunday)
        std::vector<int> bymonthday, bymonth, bysetpos;
    };

    static std::vector<std::string> SplitS(const std::string &s, char c)
    {
        std::vector<std::string> r;
        size_t st = 0;
        for (;;)
        {
            size_t p = s.find(c, st);
            if (p == std::string::npos)
            {
                r.push_back(s.substr(st));
                break;
            }
            r.push_back(s.substr(st, p - st));
            st = p + 1;
        }
        return r;
    }
    static int WeekdayCode(const std::string &s)
    {
        static const char *n[] = {"SU", "MO", "TU", "WE", "TH", "FR", "SA"};
        for (int i = 0; i < 7; ++i)
            if (s == n[i])
                return i;
        return -1;
    }

    static Rule ParseRule(const std::wstring &wr)
    {
        Rule r;
        const std::string s = ToUtf8(wr);
        for (const std::string &part : SplitS(s, ';'))
        {
            const size_t eq = part.find('=');
            if (eq == std::string::npos)
                continue;
            const std::string k = Up(part.substr(0, eq)), v = part.substr(eq + 1);
            if (k == "FREQ")
            {
                const std::string f = Up(v);
                r.freq = f == "DAILY" ? 1 : f == "WEEKLY" ? 2
                                        : f == "MONTHLY"  ? 3
                                        : f == "YEARLY"   ? 4
                                                          : 0;
            }
            else if (k == "INTERVAL")
                r.interval = std::max(1, std::min(1000, atoi(v.c_str())));
            else if (k == "COUNT")
                r.count = std::max(0, std::min(100000, atoi(v.c_str())));
            else if (k == "UNTIL")
            {
                bool dateOnly, utc;
                long long days, ms;
                if (ParseDateTime(v, dateOnly, utc, days, ms))
                {
                    r.hasUntil = true;
                    r.untilIsDate = dateOnly;
                    r.until = dateOnly ? days : days * kDayMs + ms; // a floating UNTIL is read as UTC: close enough
                }
            }
            else if (k == "WKST")
            {
                const int w = WeekdayCode(Up(v));
                if (w >= 0)
                    r.wkst = w;
            }
            else if (k == "BYDAY")
            {
                for (const std::string &d : SplitS(v, ','))
                {
                    if (d.size() < 2)
                        continue;
                    const int wd = WeekdayCode(Up(d.substr(d.size() - 2)));
                    if (wd < 0)
                        continue;
                    const std::string o = d.substr(0, d.size() - 2);
                    r.byday.push_back({o.empty() ? 0 : atoi(o.c_str()), wd});
                }
            }
            else if (k == "BYMONTHDAY" || k == "BYMONTH" || k == "BYSETPOS")
            {
                auto &dst = k == "BYMONTHDAY" ? r.bymonthday : k == "BYMONTH" ? r.bymonth
                                                                              : r.bysetpos;
                for (const std::string &d : SplitS(v, ','))
                    if (!d.empty())
                        dst.push_back(atoi(d.c_str()));
            }
        }
        return r;
    }

    static int DaysIn(int y, int m)
    {
        static const int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        return m == 2 && ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0) ? 29 : d[m - 1];
    }
    static bool InList(const std::vector<int> &l, int v) { return std::find(l.begin(), l.end(), v) != l.end(); }

    // Days of one month that a MONTHLY / YEARLY rule selects (before BYSETPOS).
    static void MonthDays(const Rule &r, int y, int m, int dtDay, std::vector<long long> &out)
    {
        const int dim = DaysIn(y, m);
        const long long first = td::DaysFromCivil(y, m, 1);
        std::vector<long long> v;
        if (!r.bymonthday.empty())
        {
            for (int md : r.bymonthday)
            {
                const int d = md > 0 ? md : dim + md + 1;
                if (d < 1 || d > dim)
                    continue;
                const long long day = first + d - 1;
                bool ok = true;
                if (!r.byday.empty())
                {
                    ok = false;
                    for (auto &b : r.byday)
                        if (b.second == td::WeekdayFromDays(day))
                            ok = true;
                }
                if (ok)
                    v.push_back(day);
            }
        }
        else if (!r.byday.empty())
        {
            for (auto &b : r.byday)
            {
                std::vector<long long> match;
                for (int d = 1; d <= dim; ++d)
                    if (td::WeekdayFromDays(first + d - 1) == b.second)
                        match.push_back(first + d - 1);
                if (b.first == 0)
                    v.insert(v.end(), match.begin(), match.end());
                else if (b.first > 0 && b.first <= (int)match.size())
                    v.push_back(match[(size_t)b.first - 1]);
                else if (b.first < 0 && -b.first <= (int)match.size())
                    v.push_back(match[match.size() - (size_t)(-b.first)]);
            }
        }
        else if (dtDay <= dim)
            v.push_back(first + dtDay - 1);
        std::sort(v.begin(), v.end());
        v.erase(std::unique(v.begin(), v.end()), v.end());
        out.insert(out.end(), v.begin(), v.end());
    }
    static void ApplySetPos(const Rule &r, std::vector<long long> &v)
    {
        if (r.bysetpos.empty() || v.empty())
            return;
        std::vector<long long> o;
        for (int p : r.bysetpos)
        {
            const int idx = p > 0 ? p - 1 : (int)v.size() + p;
            if (idx >= 0 && idx < (int)v.size())
                o.push_back(v[(size_t)idx]);
        }
        std::sort(o.begin(), o.end());
        o.erase(std::unique(o.begin(), o.end()), o.end());
        v.swap(o);
    }

    struct Occ
    {
        long long s = 0, e = 0;   // stored units
        long long d0 = 0, d1 = 0; // local days touched (inclusive)
    };

    static bool Excluded(const Event &ev, long long s)
    {
        for (long long x : ev.ex)
            if (x == s)
                return true;
        return false;
    }

    // All occurrences of an event that touch the local days [lo, hi). Ordinary events yield at most one.
    static void Occurrences(const Event &ev, long long lo, long long hi, std::vector<Occ> &out, int cap = 4000)
    {
        auto push = [&](long long s, long long e)
        {
            Occ o;
            o.s = s;
            o.e = e;
            SpanDays(ev.allDay, s, e, o.d0, o.d1);
            if (o.d1 >= lo && o.d0 < hi)
                out.push_back(o);
        };
        const long long dur = ev.e - ev.s;
        const Rule r = ev.rrule.empty() ? Rule() : ParseRule(ev.rrule);
        if (r.freq == 0)
        {
            if (!Excluded(ev, ev.s))
                push(ev.s, ev.e);
            for (long long x : ev.rd)
                push(x, x + dur);
            return;
        }
        const bool ad = ev.allDay;
        const long long wall0 = ad ? ev.s * kDayMs : UtcToWall(ev.tz, ev.s);
        const long long day0 = FloorDiv(wall0, kDayMs), tod = wall0 - day0 * kDayMs;
        int y0, m0, d0;
        td::CivilFromDays(day0, y0, m0, d0);
        const long long durDays = ad ? dur : dur / kDayMs + 1;
        const long long wlo = lo - 2 - durDays, whi = hi + 2; // window in the event's own wall days
        int emitted = 0;
        long long lastDay = day0 - 1;
        int guard = 0;
        bool done = false;

        auto emit = [&](long long day) -> bool { // false = the series is over
            if (day <= lastDay)
                return true;
            lastDay = day;
            if (r.hasUntil && r.untilIsDate && day > r.until)
                return false;
            long long s;
            if (ad)
                s = day;
            else
                s = WallToUtc(ev.tz, day * kDayMs + tod);
            if (r.hasUntil && !r.untilIsDate && !ad && s > r.until)
                return false;
            if (r.hasUntil && !r.untilIsDate && ad && day > FloorDiv(r.until, kDayMs)) // all-day series ended by a date-time UNTIL
                return false;
            if (r.count && emitted >= r.count)
                return false;
            ++emitted;
            if (day >= wlo && day < whi && !Excluded(ev, s) && (int)out.size() < cap)
                push(s, ad ? s + dur : s + dur);
            return true;
        };
        // The series' own first start always counts as its first instance.
        if (!emit(day0))
            done = true;

        const long long wk0 = day0 - ((td::WeekdayFromDays(day0) - r.wkst + 7) % 7);
        long long n = 0;
        if (!r.count) // jump close to the window; COUNT needs every period from the start
        {
            if (r.freq == 1)
                n = std::max(0LL, (wlo - day0) / r.interval - 1);
            else if (r.freq == 2)
                n = std::max(0LL, (wlo - wk0) / (7LL * r.interval) - 1);
            else
            {
                int yl, ml, dl;
                td::CivilFromDays(std::max(wlo, day0), yl, ml, dl);
                if (r.freq == 3)
                    n = std::max(0LL, (((long long)yl * 12 + ml) - ((long long)y0 * 12 + m0)) / r.interval - 1);
                else
                    n = std::max(0LL, (long long)(yl - y0) / r.interval - 1);
            }
        }
        for (; !done && guard < 400000; ++n, ++guard)
        {
            std::vector<long long> cand;
            if (r.freq == 1)
            {
                const long long day = day0 + n * r.interval;
                if (day > whi + 1)
                    break;
                bool ok = true;
                int y, m, d;
                td::CivilFromDays(day, y, m, d);
                if (!r.bymonth.empty() && !InList(r.bymonth, m))
                    ok = false;
                if (!r.bymonthday.empty())
                {
                    bool hit = false;
                    for (int md : r.bymonthday)
                        if ((md > 0 ? md : DaysIn(y, m) + md + 1) == d)
                            hit = true;
                    ok = ok && hit;
                }
                if (!r.byday.empty())
                {
                    bool hit = false;
                    for (auto &b : r.byday)
                        if (b.second == td::WeekdayFromDays(day))
                            hit = true;
                    ok = ok && hit;
                }
                if (ok)
                    cand.push_back(day);
            }
            else if (r.freq == 2)
            {
                const long long ws = wk0 + 7LL * r.interval * n;
                if (ws > whi + 1)
                    break;
                std::vector<int> wds;
                if (r.byday.empty())
                    wds.push_back(td::WeekdayFromDays(day0));
                else
                    for (auto &b : r.byday)
                        wds.push_back(b.second);
                for (int wd : wds)
                {
                    const long long day = ws + ((wd - r.wkst + 7) % 7);
                    int y, m, d;
                    td::CivilFromDays(day, y, m, d);
                    if (!r.bymonth.empty() && !InList(r.bymonth, m))
                        continue;
                    cand.push_back(day);
                }
                std::sort(cand.begin(), cand.end());
                cand.erase(std::unique(cand.begin(), cand.end()), cand.end());
                ApplySetPos(r, cand);
            }
            else if (r.freq == 3)
            {
                const long long idx = (long long)y0 * 12 + (m0 - 1) + n * r.interval;
                const int y = (int)(idx / 12), m = (int)(idx % 12) + 1;
                if (y > 9998 || td::DaysFromCivil(y, m, 1) > whi + 1)
                    break;
                if (r.bymonth.empty() || InList(r.bymonth, m))
                {
                    MonthDays(r, y, m, d0, cand);
                    ApplySetPos(r, cand);
                }
            }
            else
            {
                const int y = y0 + (int)(n * r.interval);
                if (y > 9998 || td::DaysFromCivil(y, 1, 1) > whi + 1)
                    break;
                if (r.bymonth.empty() && !r.byday.empty() && r.bymonthday.empty())
                { // weekday positions counted over the whole year
                    const long long first = td::DaysFromCivil(y, 1, 1), len = td::DaysFromCivil(y + 1, 1, 1) - first;
                    for (auto &b : r.byday)
                    {
                        std::vector<long long> match;
                        for (long long k = 0; k < len; ++k)
                            if (td::WeekdayFromDays(first + k) == b.second)
                                match.push_back(first + k);
                        if (b.first == 0)
                            cand.insert(cand.end(), match.begin(), match.end());
                        else if (b.first > 0 && b.first <= (int)match.size())
                            cand.push_back(match[(size_t)b.first - 1]);
                        else if (b.first < 0 && -b.first <= (int)match.size())
                            cand.push_back(match[match.size() - (size_t)(-b.first)]);
                    }
                    std::sort(cand.begin(), cand.end());
                    cand.erase(std::unique(cand.begin(), cand.end()), cand.end());
                }
                else
                {
                    std::vector<int> months;
                    if (!r.bymonth.empty())
                        months = r.bymonth;
                    else if (r.bymonthday.empty())
                        months.push_back(m0);
                    else
                        for (int m = 1; m <= 12; ++m)
                            months.push_back(m);
                    std::sort(months.begin(), months.end());
                    for (int m : months)
                        if (m >= 1 && m <= 12)
                            MonthDays(r, y, m, d0, cand);
                }
                ApplySetPos(r, cand);
            }
            for (long long day : cand)
                if (!emit(day))
                {
                    done = true;
                    break;
                }
        }
        for (long long x : ev.rd)
            push(x, x + dur);
    }

    // ---- JSON (small, strict enough for Google's API) -----------------------------------------------------------
    struct Json
    {
        enum T
        {
            Null,
            Bool,
            Num,
            Str,
            Arr,
            Obj
        } t = Null;
        bool b = false;
        double n = 0;
        std::string s;
        std::vector<Json> a;
        std::vector<std::pair<std::string, Json>> o;

        const Json *Get(const char *k) const
        {
            if (t != Obj)
                return nullptr;
            for (auto &p : o)
                if (p.first == k)
                    return &p.second;
            return nullptr;
        }
        std::string Str_(const char *k, const std::string &def = std::string()) const
        {
            const Json *j = Get(k);
            return j && j->t == Str ? j->s : def;
        }
        bool Bool_(const char *k, bool def = false) const
        {
            const Json *j = Get(k);
            return j && j->t == Bool ? j->b : def;
        }
        void Set(const char *k, Json v)
        {
            t = Obj;
            for (auto &p : o)
                if (p.first == k)
                {
                    p.second = std::move(v);
                    return;
                }
            o.push_back({k, std::move(v)});
        }
        static Json S(const std::string &x)
        {
            Json j;
            j.t = Str;
            j.s = x;
            return j;
        }
        static Json B(bool x)
        {
            Json j;
            j.t = Bool;
            j.b = x;
            return j;
        }
        static Json N()
        {
            Json j;
            j.t = Null;
            return j;
        }
        static Json O()
        {
            Json j;
            j.t = Obj;
            return j;
        }
        static Json A()
        {
            Json j;
            j.t = Arr;
            return j;
        }
    };

    struct JsonParser
    {
        const std::string &s;
        size_t i = 0;
        int depth = 0;
        explicit JsonParser(const std::string &x) : s(x) {}
        void Ws()
        {
            while (i < s.size() && (s[i] == ' ' || s[i] == '\t' || s[i] == '\n' || s[i] == '\r'))
                ++i;
        }
        static void PutCp(std::string &o, unsigned long c)
        {
            if (c < 0x80)
                o += (char)c;
            else if (c < 0x800)
            {
                o += (char)(0xC0 | (c >> 6));
                o += (char)(0x80 | (c & 0x3F));
            }
            else if (c < 0x10000)
            {
                o += (char)(0xE0 | (c >> 12));
                o += (char)(0x80 | ((c >> 6) & 0x3F));
                o += (char)(0x80 | (c & 0x3F));
            }
            else
            {
                o += (char)(0xF0 | (c >> 18));
                o += (char)(0x80 | ((c >> 12) & 0x3F));
                o += (char)(0x80 | ((c >> 6) & 0x3F));
                o += (char)(0x80 | (c & 0x3F));
            }
        }
        bool Hex4(unsigned long &v)
        {
            if (i + 4 > s.size())
                return false;
            v = 0;
            for (int k = 0; k < 4; ++k)
            {
                const char c = s[i + k];
                int d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10
                                                     : c >= 'A' && c <= 'F'   ? c - 'A' + 10
                                                                              : -1;
                if (d < 0)
                    return false;
                v = v * 16 + (unsigned long)d;
            }
            i += 4;
            return true;
        }
        bool Str_(std::string &o)
        {
            if (i >= s.size() || s[i] != '"')
                return false;
            ++i;
            while (i < s.size())
            {
                const char c = s[i++];
                if (c == '"')
                    return true;
                if (c != '\\')
                {
                    o += c;
                    continue;
                }
                if (i >= s.size())
                    return false;
                const char e = s[i++];
                switch (e)
                {
                case 'n':
                    o += '\n';
                    break;
                case 't':
                    o += '\t';
                    break;
                case 'r':
                    o += '\r';
                    break;
                case 'b':
                    o += '\b';
                    break;
                case 'f':
                    o += '\f';
                    break;
                case 'u':
                {
                    unsigned long c1;
                    if (!Hex4(c1))
                        return false;
                    if (c1 >= 0xD800 && c1 < 0xDC00 && i + 1 < s.size() && s[i] == '\\' && s[i + 1] == 'u')
                    {
                        i += 2;
                        unsigned long c2;
                        if (!Hex4(c2))
                            return false;
                        c1 = 0x10000 + ((c1 - 0xD800) << 10) + (c2 - 0xDC00);
                    }
                    PutCp(o, c1);
                    break;
                }
                default:
                    o += e;
                }
            }
            return false;
        }
        bool Value(Json &j)
        {
            if (++depth > 64)
                return false;
            struct D
            {
                int &d;
                ~D() { --d; }
            } guard{depth};
            Ws();
            if (i >= s.size())
                return false;
            const char c = s[i];
            if (c == '{')
            {
                ++i;
                j.t = Json::Obj;
                Ws();
                if (i < s.size() && s[i] == '}')
                {
                    ++i;
                    return true;
                }
                for (;;)
                {
                    Ws();
                    std::string k;
                    if (!Str_(k))
                        return false;
                    Ws();
                    if (i >= s.size() || s[i++] != ':')
                        return false;
                    Json v;
                    if (!Value(v))
                        return false;
                    j.o.push_back({std::move(k), std::move(v)});
                    Ws();
                    if (i >= s.size())
                        return false;
                    if (s[i] == ',')
                    {
                        ++i;
                        continue;
                    }
                    if (s[i] == '}')
                    {
                        ++i;
                        return true;
                    }
                    return false;
                }
            }
            if (c == '[')
            {
                ++i;
                j.t = Json::Arr;
                Ws();
                if (i < s.size() && s[i] == ']')
                {
                    ++i;
                    return true;
                }
                for (;;)
                {
                    Json v;
                    if (!Value(v))
                        return false;
                    j.a.push_back(std::move(v));
                    Ws();
                    if (i >= s.size())
                        return false;
                    if (s[i] == ',')
                    {
                        ++i;
                        continue;
                    }
                    if (s[i] == ']')
                    {
                        ++i;
                        return true;
                    }
                    return false;
                }
            }
            if (c == '"')
            {
                j.t = Json::Str;
                return Str_(j.s);
            }
            if (s.compare(i, 4, "true") == 0)
            {
                i += 4;
                j.t = Json::Bool;
                j.b = true;
                return true;
            }
            if (s.compare(i, 5, "false") == 0)
            {
                i += 5;
                j.t = Json::Bool;
                return true;
            }
            if (s.compare(i, 4, "null") == 0)
            {
                i += 4;
                j.t = Json::Null;
                return true;
            }
            size_t st = i;
            while (i < s.size() && (isdigit((unsigned char)s[i]) || s[i] == '-' || s[i] == '+' || s[i] == '.' || s[i] == 'e' || s[i] == 'E'))
                ++i;
            if (st == i)
                return false;
            j.t = Json::Num;
            j.n = atof(s.substr(st, i - st).c_str());
            return true;
        }
    };
    static bool ParseJson(const std::string &s, Json &j)
    {
        JsonParser p(s);
        if (!p.Value(j))
            return false;
        p.Ws();
        return true;
    }
    static void JsonOut(const Json &j, std::string &o)
    {
        switch (j.t)
        {
        case Json::Null:
            o += "null";
            break;
        case Json::Bool:
            o += j.b ? "true" : "false";
            break;
        case Json::Num:
        {
            char b[40];
            snprintf(b, sizeof b, "%.0f", j.n);
            o += b;
            break;
        }
        case Json::Str:
        {
            o += '"';
            for (unsigned char c : j.s)
            {
                if (c == '"')
                    o += "\\\"";
                else if (c == '\\')
                    o += "\\\\";
                else if (c == '\n')
                    o += "\\n";
                else if (c == '\r')
                    o += "\\r";
                else if (c == '\t')
                    o += "\\t";
                else if (c < 0x20)
                {
                    char b[8];
                    snprintf(b, sizeof b, "\\u%04x", c);
                    o += b;
                }
                else
                    o += (char)c;
            }
            o += '"';
            break;
        }
        case Json::Arr:
        {
            o += '[';
            for (size_t k = 0; k < j.a.size(); ++k)
            {
                if (k)
                    o += ',';
                JsonOut(j.a[k], o);
            }
            o += ']';
            break;
        }
        case Json::Obj:
        {
            o += '{';
            for (size_t k = 0; k < j.o.size(); ++k)
            {
                if (k)
                    o += ',';
                JsonOut(Json::S(j.o[k].first), o);
                o += ':';
                JsonOut(j.o[k].second, o);
            }
            o += '}';
            break;
        }
        }
    }
    static std::string JsonStr(const Json &j)
    {
        std::string o;
        JsonOut(j, o);
        return o;
    }

    // ---- SHA-256, base64url (PKCE) -------------------------------------------------------------------------------
    static void Sha256(const unsigned char *data, size_t len, unsigned char out[32])
    {
        static const unsigned K[64] = {
            0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5, 0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
            0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
            0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85, 0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
            0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
        unsigned h[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
        std::vector<unsigned char> m(data, data + len);
        m.push_back(0x80);
        while (m.size() % 64 != 56)
            m.push_back(0);
        const unsigned long long bits = (unsigned long long)len * 8;
        for (int i = 7; i >= 0; --i)
            m.push_back((unsigned char)(bits >> (i * 8)));
        auto rot = [](unsigned x, int n)
        { return (x >> n) | (x << (32 - n)); };
        for (size_t off = 0; off < m.size(); off += 64)
        {
            unsigned w[64];
            for (int i = 0; i < 16; ++i)
                w[i] = ((unsigned)m[off + i * 4] << 24) | ((unsigned)m[off + i * 4 + 1] << 16) | ((unsigned)m[off + i * 4 + 2] << 8) | m[off + i * 4 + 3];
            for (int i = 16; i < 64; ++i)
            {
                const unsigned s0 = rot(w[i - 15], 7) ^ rot(w[i - 15], 18) ^ (w[i - 15] >> 3);
                const unsigned s1 = rot(w[i - 2], 17) ^ rot(w[i - 2], 19) ^ (w[i - 2] >> 10);
                w[i] = w[i - 16] + s0 + w[i - 7] + s1;
            }
            unsigned a = h[0], b = h[1], c = h[2], d = h[3], e = h[4], f = h[5], g = h[6], hh = h[7];
            for (int i = 0; i < 64; ++i)
            {
                const unsigned S1 = rot(e, 6) ^ rot(e, 11) ^ rot(e, 25), ch = (e & f) ^ (~e & g);
                const unsigned t1 = hh + S1 + ch + K[i] + w[i];
                const unsigned S0 = rot(a, 2) ^ rot(a, 13) ^ rot(a, 22), mj = (a & b) ^ (a & c) ^ (b & c);
                const unsigned t2 = S0 + mj;
                hh = g;
                g = f;
                f = e;
                e = d + t1;
                d = c;
                c = b;
                b = a;
                a = t1 + t2;
            }
            h[0] += a;
            h[1] += b;
            h[2] += c;
            h[3] += d;
            h[4] += e;
            h[5] += f;
            h[6] += g;
            h[7] += hh;
        }
        for (int i = 0; i < 8; ++i)
            for (int k = 0; k < 4; ++k)
                out[i * 4 + k] = (unsigned char)(h[i] >> (24 - k * 8));
    }
    static std::string Base64Url(const unsigned char *p, size_t n)
    {
        static const char *t = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
        std::string o;
        for (size_t i = 0; i < n; i += 3)
        {
            unsigned v = (unsigned)p[i] << 16 | (i + 1 < n ? (unsigned)p[i + 1] << 8 : 0) | (i + 2 < n ? p[i + 2] : 0);
            o += t[(v >> 18) & 63];
            o += t[(v >> 12) & 63];
            if (i + 1 < n)
                o += t[(v >> 6) & 63];
            if (i + 2 < n)
                o += t[v & 63];
        }
        return o;
    }
    static std::string UrlEnc(const std::string &s)
    {
        std::string o;
        for (unsigned char c : s)
        {
            if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~')
                o += (char)c;
            else
            {
                char b[4];
                snprintf(b, sizeof b, "%%%02X", c);
                o += b;
            }
        }
        return o;
    }

    // ---- inflate + ZIP reader (Google Takeout archives) -----------------------------------------------------------
    struct Inflater
    {
        const unsigned char *in;
        size_t inLen, pos = 0;
        unsigned bitBuf = 0;
        int bitCnt = 0;
        std::string *out;
        size_t limit;
        bool err = false;
        struct Huff
        {
            unsigned short count[16], symbol[288];
        };
        int Bits(int n)
        {
            while (bitCnt < n)
            {
                if (pos >= inLen)
                {
                    err = true;
                    return 0;
                }
                bitBuf |= (unsigned)in[pos++] << bitCnt;
                bitCnt += 8;
            }
            const int v = (int)(bitBuf & ((1u << n) - 1));
            bitBuf >>= n;
            bitCnt -= n;
            return v;
        }
        static void Build(Huff &h, const unsigned char *len, int n)
        {
            memset(h.count, 0, sizeof h.count);
            for (int i = 0; i < n; ++i)
                h.count[len[i]]++;
            h.count[0] = 0;
            unsigned short offs[16];
            offs[1] = 0;
            for (int i = 1; i < 15; ++i)
                offs[i + 1] = (unsigned short)(offs[i] + h.count[i]);
            for (int i = 0; i < n; ++i)
                if (len[i])
                    h.symbol[offs[len[i]]++] = (unsigned short)i;
        }
        int Decode(const Huff &h)
        {
            int code = 0, first = 0, index = 0;
            for (int len = 1; len <= 15; ++len)
            {
                code |= Bits(1);
                if (err)
                    return -1;
                const int count = h.count[len];
                if (code - count < first)
                    return h.symbol[index + (code - first)];
                index += count;
                first += count;
                first <<= 1;
                code <<= 1;
            }
            err = true;
            return -1;
        }
        bool Codes(const Huff &lit, const Huff &dist)
        {
            static const unsigned short lbase[] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
            static const unsigned short lext[] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
            static const unsigned short dbase[] = {1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};
            static const unsigned short dext[] = {0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};
            for (;;)
            {
                int sym = Decode(lit);
                if (err || sym < 0)
                    return false;
                if (sym < 256)
                    out->push_back((char)sym);
                else if (sym == 256)
                    return true;
                else
                {
                    sym -= 257;
                    if (sym >= 29)
                        return false;
                    const int len = lbase[sym] + Bits(lext[sym]);
                    const int ds = Decode(dist);
                    if (err || ds < 0 || ds >= 30)
                        return false;
                    const size_t d = (size_t)dbase[ds] + (size_t)Bits(dext[ds]);
                    if (err || d > out->size())
                        return false;
                    for (int k = 0; k < len; ++k)
                        out->push_back((*out)[out->size() - d]);
                }
                if (out->size() > limit)
                    return false;
            }
        }
        bool Run()
        {
            for (;;)
            {
                const int last = Bits(1), type = Bits(2);
                if (err)
                    return false;
                if (type == 0)
                {
                    bitBuf = 0;
                    bitCnt = 0;
                    if (pos + 4 > inLen)
                        return false;
                    const unsigned len = in[pos] | (in[pos + 1] << 8), nlen = in[pos + 2] | (in[pos + 3] << 8);
                    pos += 4;
                    if ((len ^ 0xFFFF) != nlen || pos + len > inLen)
                        return false;
                    out->append((const char *)in + pos, len);
                    pos += len;
                }
                else if (type == 1)
                {
                    static Huff lit, dist;
                    static bool init = false;
                    if (!init)
                    {
                        unsigned char l[288];
                        int i = 0;
                        for (; i < 144; ++i)
                            l[i] = 8;
                        for (; i < 256; ++i)
                            l[i] = 9;
                        for (; i < 280; ++i)
                            l[i] = 7;
                        for (; i < 288; ++i)
                            l[i] = 8;
                        Build(lit, l, 288);
                        unsigned char d[30];
                        for (i = 0; i < 30; ++i)
                            d[i] = 5;
                        Build(dist, d, 30);
                        init = true;
                    }
                    if (!Codes(lit, dist))
                        return false;
                }
                else if (type == 2)
                {
                    const int nlen = Bits(5) + 257, ndist = Bits(5) + 1, ncode = Bits(4) + 4;
                    if (err || nlen > 286 || ndist > 30)
                        return false;
                    static const unsigned char order[19] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
                    unsigned char lengths[320] = {};
                    for (int i = 0; i < ncode; ++i)
                        lengths[order[i]] = (unsigned char)Bits(3);
                    Huff lencode;
                    Build(lencode, lengths, 19);
                    int idx = 0;
                    unsigned char ll[320] = {};
                    while (idx < nlen + ndist)
                    {
                        int sym = Decode(lencode);
                        if (err || sym < 0)
                            return false;
                        if (sym < 16)
                            ll[idx++] = (unsigned char)sym;
                        else
                        {
                            int len = 0, rep;
                            if (sym == 16)
                            {
                                if (idx == 0)
                                    return false;
                                len = ll[idx - 1];
                                rep = 3 + Bits(2);
                            }
                            else if (sym == 17)
                                rep = 3 + Bits(3);
                            else
                                rep = 11 + Bits(7);
                            if (idx + rep > nlen + ndist)
                                return false;
                            while (rep--)
                                ll[idx++] = (unsigned char)len;
                        }
                    }
                    Huff lit, dist;
                    Build(lit, ll, nlen);
                    Build(dist, ll + nlen, ndist);
                    if (!Codes(lit, dist))
                        return false;
                }
                else
                    return false;
                if (last)
                    return !err;
            }
        }
    };
    static bool InflateRaw(const unsigned char *p, size_t n, std::string &out, size_t limit)
    {
        Inflater f;
        f.in = p;
        f.inLen = n;
        f.out = &out;
        f.limit = limit;
        return f.Run();
    }

    static unsigned U16(const unsigned char *p) { return p[0] | (p[1] << 8); }
    static unsigned U32(const unsigned char *p) { return p[0] | (p[1] << 8) | (p[2] << 16) | ((unsigned)p[3] << 24); }

    struct ZipEntry
    {
        std::string name;
        unsigned method = 0;
        unsigned long long csize = 0, usize = 0, offset = 0;
    };
    // off + len can wrap around for 64-bit values read from the file, so the range is checked without adding.
    static bool InRange(unsigned long long off, unsigned long long len, size_t size)
    {
        return off <= size && len <= size - off;
    }
    // Reads the central directory. false = not a (supported) ZIP file.
    static bool ZipList(const std::string &z, std::vector<ZipEntry> &out)
    {
        out.clear();
        const unsigned char *d = (const unsigned char *)z.data();
        if (z.size() < 22)
            return false;
        long long eocd = -1;
        for (long long i = (long long)z.size() - 22; i >= 0 && i >= (long long)z.size() - 22 - 65535; --i)
            if (U32(d + i) == 0x06054b50)
            {
                eocd = i;
                break;
            }
        if (eocd < 0)
            return false;
        unsigned long long total = U16(d + eocd + 10), cdSize = U32(d + eocd + 12), cdOff = U32(d + eocd + 16);
        if (total == 0xFFFF || cdOff == 0xFFFFFFFFu || cdSize == 0xFFFFFFFFu) // ZIP64
        {
            if (eocd < 20 || U32(d + eocd - 20) != 0x07064b50)
                return false;
            unsigned long long z64 = (unsigned long long)U32(d + eocd - 20 + 8) | ((unsigned long long)U32(d + eocd - 20 + 12) << 32);
            if (!InRange(z64, 56, z.size()) || U32(d + z64) != 0x06064b50)
                return false;
            total = (unsigned long long)U32(d + z64 + 32) | ((unsigned long long)U32(d + z64 + 36) << 32);
            cdSize = (unsigned long long)U32(d + z64 + 40) | ((unsigned long long)U32(d + z64 + 44) << 32);
            cdOff = (unsigned long long)U32(d + z64 + 48) | ((unsigned long long)U32(d + z64 + 52) << 32);
        }
        unsigned long long p = cdOff;
        for (unsigned long long k = 0; k < total; ++k)
        {
            if (!InRange(p, 46, z.size()) || U32(d + p) != 0x02014b50)
                return false;
            ZipEntry e;
            e.method = U16(d + p + 10);
            e.csize = U32(d + p + 20);
            e.usize = U32(d + p + 24);
            const unsigned nl = U16(d + p + 28), xl = U16(d + p + 30), cl = U16(d + p + 32);
            e.offset = U32(d + p + 42);
            if (!InRange(p, 46ull + nl + xl + cl, z.size()))
                return false;
            e.name.assign((const char *)d + p + 46, nl);
            // ZIP64 extra field
            const unsigned char *x = d + p + 46 + nl;
            for (unsigned xo = 0; xo + 4 <= xl;)
            {
                const unsigned id = U16(x + xo), sz = U16(x + xo + 2);
                if (id == 1)
                {
                    unsigned o = xo + 4;
                    auto rd8 = [&](unsigned long long &v)
                    {
                        if (o + 8 <= xo + 4 + sz && o + 8 <= xl)
                        {
                            v = (unsigned long long)U32(x + o) | ((unsigned long long)U32(x + o + 4) << 32);
                            o += 8;
                        }
                    };
                    if (e.usize == 0xFFFFFFFFu)
                        rd8(e.usize);
                    if (e.csize == 0xFFFFFFFFu)
                        rd8(e.csize);
                    if (e.offset == 0xFFFFFFFFu)
                        rd8(e.offset);
                }
                xo += 4 + sz;
            }
            out.push_back(std::move(e));
            p += 46 + nl + xl + cl;
        }
        return true;
    }
    static bool ZipRead(const std::string &z, const ZipEntry &e, std::string &out, size_t limit)
    {
        const unsigned char *d = (const unsigned char *)z.data();
        out.clear();
        if (!InRange(e.offset, 30, z.size()) || U32(d + e.offset) != 0x04034b50)
            return false;
        const unsigned long long start = e.offset + 30 + U16(d + e.offset + 26) + U16(d + e.offset + 28);
        if (!InRange(start, e.csize, z.size()) || e.usize > limit || (e.method == 0 && e.csize > limit))
            return false;
        if (e.method == 0)
        {
            out.assign((const char *)d + start, (size_t)e.csize);
            return true;
        }
        if (e.method == 8)
            return InflateRaw(d + start, (size_t)e.csize, out, limit);
        return false;
    }

    // ---- store: calendars + events of one mode, persistence, local rules, import merge -----------------------------
    static const wchar_t *const kDefaultId = L"default";
    static const wchar_t *const kDefaultName = L"WinKlok (default)";
    static const int kPalette[12] = {0xD50000, 0xE67C73, 0xF4511E, 0xF6BF26, 0x33B679, 0x0B8043, 0x039BE5, 0x3F51B5, 0x7986CB, 0x8E24AA, 0x616161, 0x0EA5E9};
    // Google's eleven event colours (colorId 1..11) in the order of kPalette[0..10] -> colorId
    static const int kGoogleColorId[11] = {11, 4, 6, 5, 2, 10, 7, 9, 1, 3, 8};

    struct Store
    {
        std::vector<Calendar> cals;
        std::vector<Event> evs;
        long long nextId = 1;
        std::wstring lastCal; // last-used regular local calendar
        Calendar *FindCal(const std::wstring &id)
        {
            for (auto &c : cals)
                if (c.id == id)
                    return &c;
            return nullptr;
        }
        const Calendar *FindCal(const std::wstring &id) const { return const_cast<Store *>(this)->FindCal(id); }
        Event *FindEv(const std::wstring &cal, const std::wstring &id)
        {
            for (auto &e : evs)
                if (e.id == id && e.cal == cal)
                    return &e;
            return nullptr;
        }
        std::wstring NewEventId() { return L"e" + std::to_wstring(nextId++); }
        std::wstring NewCalId() { return L"c" + std::to_wstring(nextId++); }
    };

    static void EnsureDefault(Store &st)
    {
        Calendar *d = st.FindCal(kDefaultId);
        if (!d)
        {
            Calendar c;
            c.id = kDefaultId;
            c.color = 0x3B82F6;
            st.cals.insert(st.cals.begin(), c);
            d = &st.cals.front();
        }
        d->name = kDefaultName; // can never be renamed
        d->imported = false;
        d->srcKind.clear();
        d->srcUrl.clear();
        const Calendar *l = st.FindCal(st.lastCal);
        if (!l || l->imported)
            st.lastCal = kDefaultId;
    }
    // Where a new event goes: the last-used regular calendar, else WinKlok (default). Never an imported one.
    static std::wstring DefaultDestination(const Store &st)
    {
        const Calendar *c = st.FindCal(st.lastCal);
        return c && !c->imported ? c->id : std::wstring(kDefaultId);
    }

    static std::wstring CleanName(std::wstring n)
    {
        n = TrimW(n);
        for (auto &c : n)
            if (c == L'\t' || c == L'\r' || c == L'\n')
                c = L' ';
        if (n.size() > 60)
            n.resize(60);
        return n;
    }
    // Returns an error text, or empty on success.
    static std::wstring AddLocalCalendar(Store &st, const std::wstring &name0, int color, std::wstring *newId = nullptr)
    {
        const std::wstring name = CleanName(name0);
        if (name.empty())
            return L"Enter a name for the calendar.";
        if (EqNoCaseW(name, kDefaultName))
            return L"That name is reserved for the default calendar.";
        for (auto &c : st.cals)
            if (!c.imported && EqNoCaseW(c.name, name))
                return L"A calendar with that name already exists.";
        Calendar c;
        c.id = st.NewCalId();
        c.name = name;
        c.color = color;
        if (newId)
            *newId = c.id;
        st.cals.push_back(c);
        return L"";
    }
    static std::wstring RenameLocalCalendar(Store &st, const std::wstring &id, const std::wstring &name0)
    {
        Calendar *c = st.FindCal(id);
        if (!c)
            return L"Calendar not found.";
        if (id == kDefaultId)
            return L"The default calendar cannot be renamed.";
        const std::wstring name = CleanName(name0);
        if (name.empty())
            return L"Enter a name for the calendar.";
        if (EqNoCaseW(name, kDefaultName))
            return L"That name is reserved for the default calendar.";
        for (auto &o : st.cals)
            if (&o != c && !o.imported && !c->imported && EqNoCaseW(o.name, name))
                return L"A calendar with that name already exists.";
        c->name = name;
        return L"";
    }
    static std::wstring DeleteLocalCalendar(Store &st, const std::wstring &id)
    {
        if (id == kDefaultId)
            return L"The default calendar cannot be deleted.";
        auto it = std::find_if(st.cals.begin(), st.cals.end(), [&](const Calendar &c)
                               { return c.id == id; });
        if (it == st.cals.end())
            return L"Calendar not found.";
        st.cals.erase(it);
        st.evs.erase(std::remove_if(st.evs.begin(), st.evs.end(), [&](const Event &e)
                                    { return e.cal == id; }),
                     st.evs.end());
        if (st.lastCal == id)
            st.lastCal = kDefaultId;
        return L"";
    }
    static int ClearLocalCalendar(Store &st, const std::wstring &id)
    {
        const size_t before = st.evs.size();
        st.evs.erase(std::remove_if(st.evs.begin(), st.evs.end(), [&](const Event &e)
                                    { return e.cal == id; }),
                     st.evs.end());
        return (int)(before - st.evs.size());
    }

    // ---- import merge --------------------------------------------------------------------------------------------------
    struct MergeReport
    {
        int added = 0, updated = 0, unchanged = 0, keptEdited = 0, removed = 0, skipped = 0;
        bool createdCalendar = false, removalSkipped = false;
        std::wstring calName, calId;
    };
    static bool SameContent(const Event &a, const Event &b)
    {
        return a.title == b.title && a.desc == b.desc && a.loc == b.loc && a.allDay == b.allDay && a.s == b.s && a.e == b.e && a.rrule == b.rrule && a.ex == b.ex && a.rd == b.rd && a.color == b.color && a.tz == b.tz;
    }
    // Finds the imported calendar a source belongs to. A URL is its own identity; otherwise the events' UIDs decide
    // (never the file name or the calendar name, so a renamed file is still recognised and two different calendars
    // with the same name are not merged).
    static Calendar *FindImportTarget(Store &st, const IcsResult &r, const std::wstring &srcKind, const std::wstring &url, const std::wstring &fallbackName)
    {
        if (!url.empty())
            for (auto &c : st.cals)
                if (c.imported && c.srcUrl == url)
                    return &c;
        std::map<std::wstring, int> incoming;
        for (auto &e : r.evs)
            incoming[EventKey(e)] = 1;
        Calendar *best = nullptr;
        double bestRatio = 0;
        for (auto &c : st.cals)
        {
            if (!c.imported)
                continue;
            if (!url.empty() && !c.srcUrl.empty() && c.srcUrl != url)
                continue; // a different subscription address is a different calendar
            int shared = 0, have = 0;
            for (auto &e : st.evs)
                if (e.cal == c.id)
                {
                    ++have;
                    if (incoming.count(EventKey(e)))
                        ++shared;
                }
            if (incoming.empty())
            {
                if (have == 0 && c.name == (r.calName.empty() ? fallbackName : r.calName) && c.srcKind == srcKind && !best)
                    best = &c;
                continue;
            }
            if (shared == 0)
                continue;
            const double ratio = (double)shared / (double)incoming.size();
            const double back = have ? (double)shared / (double)have : 0;
            // Both sides must overlap: a small calendar that merely shares one invited event with a big one is a different calendar.
            if (std::min(ratio, back) >= 0.5 && ratio + back > bestRatio)
            {
                bestRatio = ratio + back;
                best = &c;
            }
        }
        return best;
    }

    static MergeReport MergeImport(Store &st, const IcsResult &r, const std::wstring &srcKind, const std::wstring &url, const std::wstring &fallbackName, long long nowMs)
    {
        MergeReport rep;
        rep.skipped = r.skipped;
        Calendar *c = FindImportTarget(st, r, srcKind, url, fallbackName);
        if (!c)
        {
            Calendar nc;
            nc.id = st.NewCalId();
            nc.name = CleanName(r.calName.empty() ? fallbackName : r.calName);
            if (nc.name.empty())
                nc.name = L"Imported calendar";
            nc.color = r.calColor >= 0 ? r.calColor : kPalette[(st.cals.size() + 6) % 11];
            nc.imported = true;
            st.cals.push_back(nc);
            c = &st.cals.back();
            rep.createdCalendar = true;
        }
        c->srcKind = srcKind;
        if (!url.empty())
            c->srcUrl = url;
        c->lastImport = nowMs;
        const std::wstring cid = c->id;
        rep.calId = cid;
        rep.calName = c->name;
        std::map<std::wstring, size_t> existing;
        for (size_t i = 0; i < st.evs.size(); ++i)
            if (st.evs[i].cal == cid)
                existing[EventKey(st.evs[i])] = i;
        std::map<std::wstring, bool> seen;
        std::vector<Event> add;
        for (const Event &in : r.evs)
        {
            const std::wstring k = EventKey(in);
            if (seen.count(k))
                continue; // the same UID twice in one file
            seen[k] = true;
            auto it = existing.find(k);
            if (it == existing.end())
            {
                Event e = in;
                e.cal = cid;
                e.id = st.NewEventId();
                e.edited = false;
                add.push_back(std::move(e));
                ++rep.added;
                continue;
            }
            Event &ex = st.evs[it->second];
            if (ex.edited)
                ++rep.keptEdited;
            else if (SameContent(ex, in))
                ++rep.unchanged;
            else
            {
                const std::wstring keepId = ex.id;
                ex = in;
                ex.id = keepId;
                ex.cal = cid;
                ex.edited = false;
                ++rep.updated;
            }
        }
        // Events that disappeared at the source are only removed when the source was read completely and is not empty:
        // a cut-off download, unreadable entries or an empty answer must never wipe what was imported before.
        rep.removalSkipped = !(r.complete && r.skipped == 0 && !r.evs.empty());
        if (!rep.removalSkipped)
        {
            std::vector<Event> keep;
            for (auto &e : st.evs)
            {
                if (e.cal == cid && !e.edited && !seen.count(EventKey(e)))
                {
                    ++rep.removed;
                    continue;
                }
                keep.push_back(std::move(e));
            }
            st.evs.swap(keep);
        }
        for (auto &e : add)
            st.evs.push_back(std::move(e));
        return rep;
    }

    // ---- serialization (line based, tab separated, escaped) ---------------------------------------------------------------
    static std::string Esc8(const std::wstring &w)
    {
        const std::string s = ToUtf8(w);
        std::string o;
        o.reserve(s.size());
        for (char c : s)
        {
            if (c == '\\')
                o += "\\\\";
            else if (c == '\t')
                o += "\\t";
            else if (c == '\n')
                o += "\\n";
            else if (c == '\r')
                o += "\\r";
            else
                o += c;
        }
        return o;
    }
    static std::wstring Unesc8(const std::string &s)
    {
        std::string o;
        for (size_t i = 0; i < s.size(); ++i)
        {
            if (s[i] == '\\' && i + 1 < s.size())
            {
                const char n = s[++i];
                o += n == 't' ? '\t' : n == 'n' ? '\n'
                                   : n == 'r'   ? '\r'
                                                : n;
            }
            else
                o += s[i];
        }
        return FromUtf8(o);
    }
    static std::string JoinLL(const std::vector<long long> &v)
    {
        std::string o;
        for (size_t i = 0; i < v.size(); ++i)
        {
            if (i)
                o += ',';
            o += std::to_string(v[i]);
        }
        return o;
    }
    static std::vector<long long> SplitLL(const std::string &s)
    {
        std::vector<long long> v;
        for (auto &p : SplitS(s, ','))
            if (!p.empty())
                v.push_back(atoll(p.c_str()));
        return v;
    }

    static std::string SerializeStore(const Store &st, const char *magic)
    {
        std::string o = std::string(magic) + " 1\n";
        o += "M\t" + std::to_string(st.nextId) + "\t" + Esc8(st.lastCal) + "\n";
        for (const Calendar &c : st.cals)
            o += "C\t" + Esc8(c.id) + "\t" + Esc8(c.name) + "\t" + std::to_string(c.color) + "\t" + (c.visible ? "1" : "0") + "\t" + (c.imported ? "1" : "0") + "\t" + Esc8(c.srcKind) + "\t" + Esc8(c.srcUrl) + "\t" + std::to_string(c.lastImport) + "\t" + Esc8(c.acct) + "\t" + Esc8(c.gid) + "\t" + Esc8(c.role) + "\t" + (c.primary ? "1" : "0") + "\t" + std::to_string(c.repeatDefault) + "\n";
        for (const Event &e : st.evs)
            o += "E\t" + Esc8(e.id) + "\t" + Esc8(e.cal) + "\t" + Esc8(e.uid) + "\t" + Esc8(e.rid) + "\t" + Esc8(e.title) + "\t" + Esc8(e.desc) + "\t" + Esc8(e.loc) + "\t" + Esc8(e.tz) + "\t" + (e.allDay ? "1" : "0") + "\t" + std::to_string(e.s) + "\t" + std::to_string(e.e) + "\t" + std::to_string(e.color) + "\t" + (e.edited ? "1" : "0") + "\t" + Esc8(e.rrule) + "\t" + JoinLL(e.ex) + "\t" + JoinLL(e.rd) + "\t" + (e.readOnly ? "1" : "0") + "\t" + Esc8(e.etag) + "\n";
        return o;
    }
    // Bad lines are skipped, never fatal. Returns false only when the header is missing.
    static bool ParseStore(const std::string &data, Store &st, const char *magic, int *badLines = nullptr)
    {
        st = Store();
        size_t i = 0;
        bool header = false;
        int bad = 0;
        while (i < data.size())
        {
            size_t e = data.find('\n', i);
            if (e == std::string::npos)
                e = data.size();
            const std::string line = data.substr(i, e - i);
            i = e + 1;
            if (line.empty())
                continue;
            if (!header)
            {
                if (line.compare(0, strlen(magic), magic) != 0)
                    return false;
                header = true;
                continue;
            }
            const std::vector<std::string> f = SplitS(line, '\t');
            auto F = [&](size_t k) -> std::string
            { return k < f.size() ? f[k] : std::string(); };
            if (f[0] == "M" && f.size() >= 2)
            {
                st.nextId = std::max(1LL, atoll(F(1).c_str()));
                st.lastCal = Unesc8(F(2));
            }
            else if (f[0] == "C" && f.size() >= 5)
            {
                Calendar c;
                c.id = Unesc8(F(1));
                c.name = Unesc8(F(2));
                c.color = atoi(F(3).c_str());
                c.visible = F(4) != "0";
                c.imported = F(5) == "1";
                c.srcKind = Unesc8(F(6));
                c.srcUrl = Unesc8(F(7));
                c.lastImport = atoll(F(8).c_str());
                c.acct = Unesc8(F(9));
                c.gid = Unesc8(F(10));
                c.role = Unesc8(F(11));
                c.primary = F(12) == "1";
                c.repeatDefault = atoi(F(13).c_str()) == 4 ? 4 : 0; // (older files have no such field)
                if (c.id.empty())
                    ++bad;
                else
                    st.cals.push_back(std::move(c));
            }
            else if (f[0] == "E" && f.size() >= 13)
            {
                Event ev;
                ev.id = Unesc8(F(1));
                ev.cal = Unesc8(F(2));
                ev.uid = Unesc8(F(3));
                ev.rid = Unesc8(F(4));
                ev.title = Unesc8(F(5));
                ev.desc = Unesc8(F(6));
                ev.loc = Unesc8(F(7));
                ev.tz = Unesc8(F(8));
                ev.allDay = F(9) == "1";
                ev.s = atoll(F(10).c_str());
                ev.e = atoll(F(11).c_str());
                ev.color = atoi(F(12).c_str());
                ev.edited = F(13) == "1";
                ev.rrule = Unesc8(F(14));
                ev.ex = SplitLL(F(15));
                ev.rd = SplitLL(F(16));
                ev.readOnly = F(17) == "1";
                ev.etag = Unesc8(F(18));
                if (ev.id.empty() || ev.cal.empty())
                    ++bad;
                else
                    st.evs.push_back(std::move(ev));
            }
            else
                ++bad;
        }
        if (badLines)
            *badLines = bad;
        // events whose calendar is gone cannot be shown; they stay out of the store but the file is only rewritten on a real change
        return header;
    }

    // ============================ Windows layer ============================
    // Shared state. g_mu guards every store; heavy work (network, parsing) happens outside it.
    static std::recursive_mutex g_mu;
    static Store g_local, g_google;
    static std::atomic<int> g_mode{0};         // 0 = Local, 1 = Google Calendar Sync
    static std::atomic<unsigned> g_version{1}; // bumped by every change to what the calendar shows
    static std::atomic<bool> g_stop{false};    // the mod is unloading: every wait and request must end
    static std::atomic<int> g_modal{0};        // a file dialog is open: the panel must not hide itself
    static HANDLE g_wake = nullptr;            // wakes the Google worker
    static std::wstring g_msg;                 // last import / sync message (shown in Calendar settings)
    static std::wstring g_busy;                // what a running job is doing ("" = idle)
    static std::mutex g_msgMu;

    static void SetMsg(const std::wstring &m)
    {
        std::lock_guard<std::mutex> l(g_msgMu);
        g_msg = m;
    }
    static std::wstring GetMsg()
    {
        std::lock_guard<std::mutex> l(g_msgMu);
        return g_msg;
    }
    static void SetBusy(const std::wstring &m)
    {
        std::lock_guard<std::mutex> l(g_msgMu);
        g_busy = m;
    }
    static std::wstring GetBusy()
    {
        std::lock_guard<std::mutex> l(g_msgMu);
        return g_busy;
    }
    static void Changed() // asks the panel to repaint (safe from any thread)
    {
        HWND h = ui::g_panelWnd.load();
        if (h)
            PostMessageW(h, ui::WM_UI_CALCHANGED, 0, 0);
    }

    static Store &Active() { return g_mode.load() == 1 ? g_google : g_local; }

    // ---- files --------------------------------------------------------------------------------------------------------
    // System DLLs are loaded from System32 only (no search through the application directory or PATH).
    static HMODULE LoadSys32(const wchar_t *name)
    {
        return LoadLibraryExW(name, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    // The calendar files live in the mod's own storage folder (Windhawk removes it with the mod), in a subfolder named by
    // the user's SID with owner-only access: that storage folder is shared by every Windows user of the PC.
    static std::wstring DataDir()
    {
        static std::mutex mu; // first use can come from the UI thread and the sync thread at once
        std::lock_guard<std::mutex> lk(mu);
        static std::wstring dir;
        if (!dir.empty())
            return dir;
        wchar_t b[MAX_PATH] = {};
        if (!Wh_GetModStoragePath(b, ARRAYSIZE(b)) || !b[0] || usr::UserSid().empty())
            return dir;
        CreateDirectoryW(b, nullptr); // (already there in most cases)
        const std::wstring p = std::wstring(b) + L"\\" + usr::UserSid();
        usr::OwnerOnly acl(true);
        if (!acl.Get())
            return dir; // without the owner-only access nothing is stored
        CreateDirectoryW(p.c_str(), acl.Get());
        const DWORD at = GetFileAttributesW(p.c_str());
        if (at == INVALID_FILE_ATTRIBUTES || !(at & FILE_ATTRIBUTE_DIRECTORY))
            return dir;
        // Also secure an already-existing SID directory; if its DACL cannot be restricted, fail closed.
        if (!SetFileSecurityW(p.c_str(), DACL_SECURITY_INFORMATION | PROTECTED_DACL_SECURITY_INFORMATION, acl.sd))
            return dir;
        dir = p;
        return dir;
    }
    static bool ReadFileAll(const std::wstring &path, std::string &out, size_t limit = 96u << 20)
    {
        out.clear();
        HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (h == INVALID_HANDLE_VALUE)
            return false;
        LARGE_INTEGER sz{};
        bool ok = GetFileSizeEx(h, &sz) && (unsigned long long)sz.QuadPart <= limit;
        if (ok)
        {
            out.resize((size_t)sz.QuadPart);
            size_t got = 0;
            while (got < out.size())
            {
                DWORD n = 0;
                if (!ReadFile(h, &out[got], (DWORD)std::min<size_t>(out.size() - got, 1u << 24), &n, nullptr) || n == 0)
                    break;
                got += n;
            }
            ok = got == out.size();
        }
        CloseHandle(h);
        if (!ok)
            out.clear();
        return ok;
    }
    // Crash-safe replace: temp file, flush, keep the previous version as .bak, then swap in.
    static bool WriteFileAtomic(const std::wstring &path, const std::string &data, bool keepBak = true)
    {
        const std::wstring tmp = path + L".tmp";
        HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (h == INVALID_HANDLE_VALUE)
            return false;
        bool ok = true;
        size_t put = 0;
        while (put < data.size() && ok)
        {
            DWORD n = 0;
            ok = WriteFile(h, data.data() + put, (DWORD)std::min<size_t>(data.size() - put, 1u << 24), &n, nullptr) && n > 0;
            put += n;
        }
        ok = ok && FlushFileBuffers(h);
        CloseHandle(h);
        if (!ok)
        {
            DeleteFileW(tmp.c_str());
            return false;
        }
        if (keepBak && GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES)
            CopyFileW(path.c_str(), (path + L".bak").c_str(), FALSE);
        if (!MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        {
            DeleteFileW(tmp.c_str());
            return false;
        }
        return true;
    }

    // ---- time zones: named zones through the ICU that ships with Windows 10/11; the PC's own zone through Win32 ---------
    static long long LocalOffsetImpl(long long utcMs)
    {
        const long long lo = -11644473600000LL + kDayMs * 2, hi = 253370764800000LL; // years 1601 .. 9999
        const long long u = std::min(hi, std::max(lo, utcMs));
        const SYSTEMTIME l = td::WallToLocal(u);
        const long long local = td::DaysFromCivil(l.wYear, l.wMonth, l.wDay) * kDayMs + ((l.wHour * 60LL + l.wMinute) * 60LL + l.wSecond) * 1000LL + l.wMilliseconds;
        return local - u;
    }
    struct Icu
    {
        void *(__cdecl *open)(const char16_t *, int, const char *, int, int *) = nullptr;
        void(__cdecl *setMillis)(void *, double, int *) = nullptr;
        int(__cdecl *get)(const void *, int, int *) = nullptr;
        int(__cdecl *tzId)(const void *, char16_t *, int, int *) = nullptr;
        void(__cdecl *close)(void *) = nullptr;
        bool ok = false;
    };
    struct ZoneIcu // ICU of Windows 10/11, loaded on first use and given back in ZoneShutdown
    {
        std::mutex mu;
        Icu icu;
        HMODULE mod = nullptr;
        bool tried = false, closed = false;
        std::map<std::wstring, void *> cache;
        std::map<std::wstring, bool> bad;
    };
    static ZoneIcu &ZI()
    {
        static ZoneIcu z;
        return z;
    }
    static bool ZoneOffsetImpl(const std::wstring &tz, long long utcMs, long long &off)
    {
        ZoneIcu &z = ZI();
        std::lock_guard<std::mutex> l(z.mu);
        if (z.closed)
            return false;
        Icu &icu = z.icu;
        auto &cache = z.cache;
        auto &bad = z.bad;
        if (!z.tried)
        {
            z.tried = true;
            HMODULE m = LoadSys32(L"icu.dll");
            z.mod = m;
            if (m)
            {
                icu.open = (decltype(icu.open))GetProcAddress(m, "ucal_open");
                icu.setMillis = (decltype(icu.setMillis))GetProcAddress(m, "ucal_setMillis");
                icu.get = (decltype(icu.get))GetProcAddress(m, "ucal_get");
                icu.tzId = (decltype(icu.tzId))GetProcAddress(m, "ucal_getTimeZoneID");
                icu.close = (decltype(icu.close))GetProcAddress(m, "ucal_close");
                icu.ok = icu.open && icu.setMillis && icu.get && icu.tzId;
            }
        }
        if (!icu.ok || bad.count(tz))
            return false;
        auto it = cache.find(tz);
        void *c = it != cache.end() ? it->second : nullptr;
        if (!c)
        {
            std::u16string z(tz.begin(), tz.end());
            int st = 0;
            c = icu.open(z.c_str(), (int)z.size(), "en_US", 1 /*UCAL_GREGORIAN*/, &st);
            if (c && st <= 0)
            {
                char16_t id[64] = {};
                int s2 = 0;
                icu.tzId(c, id, 63, &s2);
                if (std::u16string(id) == u"Etc/Unknown" && tz != L"Etc/Unknown")
                {
                    if (icu.close)
                        icu.close(c);
                    c = nullptr;
                }
            }
            else
                c = nullptr;
            if (!c)
            {
                bad[tz] = true;
                return false;
            }
            cache[tz] = c;
        }
        int st = 0;
        icu.setMillis(c, (double)utcMs, &st);
        const int zo = icu.get(c, 15, &st), dst = icu.get(c, 16, &st);
        if (st > 0)
            return false;
        off = (long long)zo + dst;
        return true;
    }
    // Closes the cached ICU calendars and gives icu.dll back. Later lookups simply fail (floating time).
    static void ZoneShutdown()
    {
        ZoneIcu &z = ZI();
        std::lock_guard<std::mutex> l(z.mu);
        z.closed = true;
        if (z.icu.close)
            for (auto &kv : z.cache)
                if (kv.second)
                    z.icu.close(kv.second);
        z.cache.clear();
        z.bad.clear();
        z.icu = Icu();
        if (z.mod)
        {
            FreeLibrary(z.mod);
            z.mod = nullptr;
        }
    }
    static void InstallTimeHooks()
    {
        g_localOffset = LocalOffsetImpl;
        g_zoneOffset = ZoneOffsetImpl;
    }

    // ---- secrets (DPAPI, current user) and randomness -----------------------------------------------------------------
    static HMODULE g_crypt32 = nullptr;
    static std::mutex g_cryptMu;
    static HMODULE Crypt32()
    {
        std::lock_guard<std::mutex> l(g_cryptMu);
        if (!g_crypt32)
            g_crypt32 = LoadSys32(L"crypt32.dll");
        return g_crypt32;
    }
    static void FreeCrypt32()
    {
        std::lock_guard<std::mutex> l(g_cryptMu);
        if (g_crypt32)
        {
            FreeLibrary(g_crypt32);
            g_crypt32 = nullptr;
        }
    }
    struct WkBlob
    {
        DWORD cb;
        BYTE *pb;
    };
    static std::string Protect(const std::string &plain, bool protect)
    {
        HMODULE lib = Crypt32();
        using F1 = BOOL(WINAPI *)(WkBlob *, LPCWSTR, WkBlob *, PVOID, PVOID, DWORD, WkBlob *);
        using F2 = BOOL(WINAPI *)(WkBlob *, LPWSTR *, WkBlob *, PVOID, PVOID, DWORD, WkBlob *);
        if (!lib)
            return std::string();
        static unsigned char ent[] = "WinKlok.Google.v1";
        WkBlob in{(DWORD)plain.size(), (BYTE *)plain.data()}, entropy{(DWORD)(sizeof(ent) - 1), ent}, out{0, nullptr};
        BOOL ok;
        if (protect)
        {
            auto f = (F1)GetProcAddress(lib, "CryptProtectData");
            ok = f && f(&in, L"WinKlok", &entropy, nullptr, nullptr, 1 /*UI forbidden*/, &out);
        }
        else
        {
            auto f = (F2)GetProcAddress(lib, "CryptUnprotectData");
            ok = f && f(&in, nullptr, &entropy, nullptr, nullptr, 1, &out);
        }
        if (!ok || !out.pb)
            return std::string();
        std::string r((const char *)out.pb, out.cb);
        LocalFree(out.pb);
        return r;
    }
    static std::string SealHex(const std::string &s)
    {
        const std::string b = Protect(s, true);
        return HexOf((const unsigned char *)b.data(), b.size());
    }
    static std::string UnsealHex(const std::string &hex)
    {
        std::vector<unsigned char> b;
        if (!UnhexTo(hex, b) || b.empty())
            return std::string();
        return Protect(std::string((const char *)b.data(), b.size()), false);
    }
    static void RandomBytes(unsigned char *p, size_t n)
    {
        static auto fn = (BOOLEAN(WINAPI *)(PVOID, ULONG))GetProcAddress(GetModuleHandleW(L"advapi32.dll") ? GetModuleHandleW(L"advapi32.dll") : LoadLibraryW(L"advapi32.dll"), "SystemFunction036");
        if (fn && fn(p, (ULONG)n))
            return;
        unsigned long long x = (unsigned long long)GetTickCount64() ^ (unsigned long long)GetCurrentThreadId() << 32 ^ (unsigned long long)(uintptr_t)p;
        LARGE_INTEGER q;
        QueryPerformanceCounter(&q);
        x ^= (unsigned long long)q.QuadPart;
        for (size_t i = 0; i < n; ++i)
        { // last resort only (RtlGenRandom is always present on supported Windows)
            x = x * 6364136223846793005ULL + 1442695040888963407ULL;
            p[i] = (unsigned char)(x >> 33);
        }
    }

    // ---- HTTP (WinHTTP). Every handle is registered so unloading can abort a request that is still waiting. -----------
    struct HttpResp
    {
        int status = 0; // 0 = no response (offline, DNS, TLS, timeout, cancelled)
        std::string body, err;
    };
    static std::mutex g_hMu;
    static std::vector<HINTERNET> g_handles;
    static HINTERNET Reg(HINTERNET h)
    {
        if (h)
        {
            std::lock_guard<std::mutex> l(g_hMu);
            g_handles.push_back(h);
        }
        return h;
    }
    static void Unreg(HINTERNET h)
    {
        if (!h)
            return;
        bool mine = false;
        {
            std::lock_guard<std::mutex> l(g_hMu);
            auto it = std::find(g_handles.begin(), g_handles.end(), h);
            if (it != g_handles.end())
            {
                g_handles.erase(it);
                mine = true;
            }
        }
        if (mine)
            WinHttpCloseHandle(h);
    }
    static void AbortAllHttp()
    {
        std::vector<HINTERNET> v;
        {
            std::lock_guard<std::mutex> l(g_hMu);
            v.swap(g_handles);
        }
        for (auto it = v.rbegin(); it != v.rend(); ++it) // request, connection, session: children first
            WinHttpCloseHandle(*it);
    }

    static HttpResp Http(const std::wstring &method, const std::wstring &url, const std::string &body = std::string(), const std::wstring &headers = std::wstring(), size_t maxBody = 64u << 20)
    {
        HttpResp r;
        if (g_stop.load())
        {
            r.err = "cancelled";
            return r;
        }
        URL_COMPONENTSW uc{};
        uc.dwStructSize = sizeof(uc);
        wchar_t host[256] = {}, path[4096] = {};
        uc.lpszHostName = host;
        uc.dwHostNameLength = 255;
        uc.lpszUrlPath = path;
        uc.dwUrlPathLength = 4095;
        wchar_t extra[4096] = {};
        uc.lpszExtraInfo = extra;
        uc.dwExtraInfoLength = 4095;
        if (!WinHttpCrackUrl(url.c_str(), 0, 0, &uc) || uc.nScheme != INTERNET_SCHEME_HTTPS) // https only
        {
            r.err = "bad address";
            return r;
        }
        const std::wstring objName = std::wstring(path, uc.dwUrlPathLength) + std::wstring(extra, uc.dwExtraInfoLength);
        // 4 = WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY: follows the system's automatic proxy settings (WPAD / PAC script)
        HINTERNET ses = Reg(WinHttpOpen(L"WinKlok/" WK_VERSION, 4, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0));
        if (!ses) // an older system: the proxy configured for WinHTTP
            ses = Reg(WinHttpOpen(L"WinKlok/" WK_VERSION, WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0));
        if (!ses)
        {
            r.err = "network unavailable";
            return r;
        }
        WinHttpSetTimeouts(ses, 10000, 10000, 20000, 40000);
        DWORD dec = 3; // WINHTTP_DECOMPRESSION_FLAG_ALL
        WinHttpSetOption(ses, 118 /*WINHTTP_OPTION_DECOMPRESSION*/, &dec, sizeof(dec));
        HINTERNET con = Reg(WinHttpConnect(ses, std::wstring(host, uc.dwHostNameLength).c_str(), uc.nPort, 0));
        HINTERNET req = con ? Reg(WinHttpOpenRequest(con, method.c_str(), objName.c_str(), nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, uc.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0)) : nullptr;
        bool ok = req != nullptr && !g_stop.load(); // unloading: do not start anything new
        if (ok)
            ok = WinHttpSendRequest(req, headers.empty() ? WINHTTP_NO_ADDITIONAL_HEADERS : headers.c_str(), headers.empty() ? 0 : (DWORD)-1L, body.empty() ? WINHTTP_NO_REQUEST_DATA : (LPVOID)body.data(), (DWORD)body.size(), (DWORD)body.size(), 0) && WinHttpReceiveResponse(req, nullptr);
        if (ok)
        {
            DWORD code = 0, sz = sizeof(code);
            if (WinHttpQueryHeaders(req, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &code, &sz, WINHTTP_NO_HEADER_INDEX))
                r.status = (int)code;
            for (;;)
            {
                DWORD avail = 0;
                if (!WinHttpQueryDataAvailable(req, &avail) || avail == 0)
                    break;
                const size_t at = r.body.size();
                if (at + avail > maxBody)
                {
                    r.status = 0;
                    r.err = "response too large";
                    r.body.clear();
                    break;
                }
                r.body.resize(at + avail);
                DWORD got = 0;
                if (!WinHttpReadData(req, &r.body[at], avail, &got))
                {
                    r.status = 0;
                    r.err = "connection lost";
                    r.body.clear();
                    break;
                }
                r.body.resize(at + got);
            }
        }
        else if (r.err.empty())
            r.err = g_stop.load() ? "cancelled" : "could not connect";
        Unreg(req);
        Unreg(con);
        Unreg(ses);
        return r;
    }

    // ---- file dialogs (UI thread) ---------------------------------------------------------------------------------------
    struct ModalGuard
    {
        ModalGuard() { ++g_modal; }
        ~ModalGuard() { --g_modal; }
    };
    // GetOpenFileName / GetSaveFileName change the current directory of explorer.exe to the folder that was picked, which
    // keeps a USB drive "in use". OFN_NOCHANGEDIR has no effect on GetOpenFileName, so the directory is put back here.
    struct KeepCwd
    {
        std::wstring dir;
        KeepCwd()
        {
            DWORD n = GetCurrentDirectoryW(0, nullptr);
            if (n)
            {
                dir.resize(n);
                n = GetCurrentDirectoryW(n, &dir[0]);
                dir.resize(n);
            }
        }
        ~KeepCwd()
        {
            if (!dir.empty())
                SetCurrentDirectoryW(dir.c_str());
        }
    };
    static bool PickOpenFile(HWND owner, std::wstring &path, const wchar_t *filter = L"Calendar files (*.zip;*.ics)\0*.zip;*.ics\0All files\0*.*\0", const wchar_t *title = L"Import calendar")
    {
        ModalGuard g;
        KeepCwd cwd;
        wchar_t buf[MAX_PATH * 2] = {};
        OPENFILENAMEW o{};
        o.lStructSize = sizeof(o);
        o.hwndOwner = owner;
        o.lpstrFilter = filter;
        o.lpstrFile = buf;
        o.nMaxFile = MAX_PATH * 2;
        o.lpstrTitle = title;
        o.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY | OFN_EXPLORER;
        if (!GetOpenFileNameW(&o))
            return false;
        path = buf;
        return true;
    }
    static bool PickSaveFile(HWND owner, const std::wstring &suggested, std::wstring &path, const wchar_t *filter = L"iCalendar (*.ics)\0*.ics\0",
                             const wchar_t *ext = L"ics", const wchar_t *title = L"Export calendar")
    {
        ModalGuard g;
        KeepCwd cwd;
        wchar_t buf[MAX_PATH * 2] = {};
        wcsncpy(buf, suggested.c_str(), MAX_PATH - 1);
        OPENFILENAMEW o{};
        o.lStructSize = sizeof(o);
        o.hwndOwner = owner;
        o.lpstrFilter = filter;
        o.lpstrFile = buf;
        o.nMaxFile = MAX_PATH * 2;
        o.lpstrDefExt = ext;
        o.lpstrTitle = title;
        o.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY | OFN_EXPLORER;
        if (!GetSaveFileNameW(&o))
            return false;
        path = buf;
        return true;
    }

    // ---- persistence of both stores -------------------------------------------------------------------------------------
    static const char *kLocalMagic = "WKCAL", *kGoogleMagic = "WKGCAL";
    static std::wstring LocalPath() { return DataDir() + L"\\local.dat"; }
    static std::wstring GooglePath() { return DataDir() + L"\\google.dat"; }

    static bool LoadStoreFile(const std::wstring &path, const char *magic, Store &st, bool &existed)
    {
        existed = GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES;
        std::string data;
        if (existed && ReadFileAll(path, data) && ParseStore(data, st, magic))
            return true;
        if (ReadFileAll(path + L".bak", data) && ParseStore(data, st, magic))
            return true; // the previous good copy
        if (existed)
        { // unreadable and no backup: keep the file aside instead of overwriting it
            const std::wstring side = path + L".corrupt-" + std::to_wstring(GetTickCount64());
            MoveFileExW(path.c_str(), side.c_str(), MOVEFILE_REPLACE_EXISTING);
        }
        st = Store();
        return false;
    }
    static bool SaveLocal()
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        const std::wstring d = DataDir();
        if (d.empty())
            return false;
        return WriteFileAtomic(LocalPath(), SerializeStore(g_local, kLocalMagic));
    }
    static bool SaveGoogle()
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        const std::wstring d = DataDir();
        if (d.empty())
            return false;
        return WriteFileAtomic(GooglePath(), SerializeStore(g_google, kGoogleMagic));
    }
    static void LoadAll()
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        bool existed = false;
        if (!DataDir().empty())
        {
            LoadStoreFile(LocalPath(), kLocalMagic, g_local, existed);
            LoadStoreFile(GooglePath(), kGoogleMagic, g_google, existed);
        }
        EnsureDefault(g_local);
        for (auto &c : g_google.cals)
            if (c.visible && c.id.empty())
                c.visible = false;
        g_mode = Wh_GetIntValue(L"calMode", 0) == 1 ? 1 : 0;
        ++g_version;
    }
    // Backup / restore of the local calendars (Google data is never part of a backup).
    static std::string BackupLocal()
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        return SerializeStore(g_local, kLocalMagic);
    }
    static bool RestoreLocal(const std::string &data)
    {
        Store st;
        if (!ParseStore(data, st, kLocalMagic))
            return false;
        std::lock_guard<std::recursive_mutex> l(g_mu);
        g_local = std::move(st);
        EnsureDefault(g_local);
        SaveLocal();
        ++g_version;
        return true;
    }
    static void SaveActive()
    {
        if (g_mode.load() == 1)
            SaveGoogle();
        else
            SaveLocal();
    }

    // ---- job thread (imports, refresh, OAuth, move): one at a time, always joined on unload ----------------------------
    static HANDLE g_job = nullptr;
    static bool JobRunning() { return g_job && WaitForSingleObject(g_job, 0) == WAIT_TIMEOUT; }
    static DWORD WINAPI JobThunk(LPVOID p)
    {
        std::unique_ptr<std::function<void()>> f((std::function<void()> *)p);
        try
        {
            (*f)();
        }
        catch (...)
        { // an exception that leaves a thread would end explorer.exe
            Wh_Log(L"calendar job failed");
            SetMsg(L"The task failed.");
            SetBusy(L"");
            Changed();
        }
        return 0;
    }
    static bool StartJob(const std::wstring &label, std::function<void()> fn)
    {
        if (g_stop.load() || JobRunning())
            return false;
        if (g_job)
        {
            CloseHandle(g_job);
            g_job = nullptr;
        }
        SetBusy(label);
        auto *f = new std::function<void()>([fn]()
                                            {
            fn();
            SetBusy(L"");
            Changed(); });
        g_job = CreateThread(nullptr, 0, JobThunk, f, 0, nullptr);
        if (!g_job)
        {
            delete f;
            SetBusy(L"");
            return false;
        }
        return true;
    }
    static void JoinJob()
    {
        if (g_job)
        {
            WaitForSingleObject(g_job, INFINITE);
            CloseHandle(g_job);
            g_job = nullptr;
        }
    }

    // ---- queries for the calendar page -----------------------------------------------------------------------------------
    struct OccView
    {
        std::wstring title, calId, evId, calName;
        bool allDay = false, readOnly = false, recurring = false;
        long long s = 0, e = 0, d0 = 0, d1 = 0;
        int color = 0x3B82F6;
    };
    static void QueryOccurrences(long long lo, long long hi, std::vector<OccView> &out)
    {
        out.clear();
        std::lock_guard<std::recursive_mutex> l(g_mu);
        Store &st = Active();
        std::map<std::wstring, const Calendar *> cm;
        for (auto &c : st.cals)
            if (c.visible)
                cm[c.id] = &c;
        std::vector<Occ> tmp;
        for (const Event &ev : st.evs)
        {
            auto it = cm.find(ev.cal);
            if (it == cm.end())
                continue;
            tmp.clear();
            Occurrences(ev, lo, hi, tmp, 800);
            for (const Occ &o : tmp)
            {
                OccView v;
                v.title = ev.title;
                v.calId = ev.cal;
                v.evId = ev.id;
                v.calName = it->second->name;
                v.allDay = ev.allDay;
                v.readOnly = ev.readOnly || it->second->ReadOnly();
                v.recurring = !ev.rrule.empty();
                v.s = o.s;
                v.e = o.e;
                v.d0 = o.d0;
                v.d1 = o.d1;
                v.color = ev.color >= 0 ? ev.color : it->second->color;
                out.push_back(std::move(v));
            }
        }
        std::stable_sort(out.begin(), out.end(), [](const OccView &a, const OccView &b)
                         { return a.d0 != b.d0 ? a.d0 < b.d0 : (a.allDay != b.allDay ? a.allDay : a.s < b.s); });
    }
    static bool GetEvent(const std::wstring &calId, const std::wstring &evId, Event &out, Calendar *calOut = nullptr)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        Store &st = Active();
        Event *e = st.FindEv(calId, evId);
        if (!e)
            return false;
        out = *e;
        if (calOut)
            if (const Calendar *c = st.FindCal(calId))
                *calOut = *c;
        return true;
    }
    static std::vector<Calendar> ListCalendars()
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        return Active().cals;
    }
    // Calendars a NEW event may go to: regular local calendars (never imported ones), or writable Google calendars.
    static std::vector<Calendar> WritableCalendars()
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        std::vector<Calendar> r;
        for (auto &c : Active().cals)
        {
            if (g_mode.load() == 1 ? (!c.ReadOnly() && !c.gid.empty()) : !c.imported)
                r.push_back(c);
        }
        return r;
    }

    // Forward declarations of the Google side.
    static std::wstring GoogleSaveEvent(Event &ev, bool isNew);
    static std::wstring GoogleDeleteEvent(const std::wstring &calId, const std::wstring &evId);
    static void GoogleSetCalColor(const std::wstring &calId, int color);
    static void GoogleWake();
    static void GoogleRequestRange(long long lo, long long hi);
    static std::wstring NewGoogleEventId();

    // The editor's repeat choices: 0 never, 1 daily, 2 weekly, 3 monthly, 4 yearly; 5 = a rule the editor cannot build (kept as it is).
    static std::wstring RepeatRule(int kind)
    {
        static const wchar_t *k[] = {L"", L"FREQ=DAILY", L"FREQ=WEEKLY", L"FREQ=MONTHLY", L"FREQ=YEARLY"};
        return kind >= 1 && kind <= 4 ? k[kind] : L"";
    }
    static int RepeatKindOf(const std::wstring &rrule)
    {
        if (rrule.empty())
            return 0;
        const Rule r = ParseRule(rrule);
        if (r.freq >= 1 && r.freq <= 4 && r.interval == 1 && !r.count && !r.hasUntil && r.byday.empty() && r.bymonthday.empty() && r.bymonth.empty() &&
            r.bysetpos.empty() && (r.freq != 2 || r.wkst == 1))
            return r.freq;
        return 5;
    }

    struct EventEdit
    {
        std::wstring calId, evId; // evId empty = new event
        int repeat = -1;          // local mode: -1 = leave the repetition as it is, 0..4 = RepeatRule()
        bool thisOnly = false;    // local mode, repeating event: the change is for the edited occurrence only
        long long occOrig = 0;    // start of the edited occurrence as the series itself counts it (never changed by the edit)
        std::wstring title, desc, loc;
        bool allDay = false;
        long long s = 0, e = 0; // timed: UTC ms; all-day: first day / last day + 1
        int color = -1;
        long long occS = 0; // start of the occurrence that was edited (for repeating events)
        bool occAllDay = false;
    };

    static std::wstring SaveEventEdit(const EventEdit &ed)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        Store &st = Active();
        const bool google = g_mode.load() == 1;
        Calendar *c = st.FindCal(ed.calId);
        if (!c)
            return L"The calendar no longer exists.";
        if (ed.title.size() > 500 || ed.loc.size() > 500 || ed.desc.size() > 8000)
            return L"The text is too long.";
        if (ed.allDay ? ed.e <= ed.s : ed.e < ed.s)
            return L"The end must not be before the start.";
        if (ed.evId.empty())
        {
            if (google ? (c->ReadOnly() || c->gid.empty()) : c->imported)
                return google ? L"That calendar is read-only." : L"Events cannot be added to an imported calendar.";
            Event ev;
            ev.cal = ed.calId;
            ev.id = google ? NewGoogleEventId() : st.NewEventId();
            ev.uid = google ? ev.id + L"@winklok" : ev.id + L"@winklok.local";
            ev.title = ed.title;
            ev.desc = ed.desc;
            ev.loc = ed.loc;
            ev.allDay = ed.allDay;
            ev.s = ed.s;
            ev.e = ed.e;
            ev.color = ed.color;
            ev.tz = L"*";
            if (!google && ed.repeat >= 1 && ed.repeat <= 4)
                ev.rrule = RepeatRule(ed.repeat);
            if (google)
            {
                const std::wstring err = GoogleSaveEvent(ev, true);
                if (!err.empty())
                    return err;
            }
            else
            {
                st.evs.push_back(ev);
                st.lastCal = c->id; // remembered as the default destination
                SaveLocal();
            }
        }
        else
        {
            Event *ev = st.FindEv(ed.calId, ed.evId);
            if (!ev)
                return L"The event no longer exists.";
            if (ev->readOnly || c->ReadOnly())
                return L"This event is read-only.";
            Event n = *ev;
            n.title = ed.title;
            n.desc = ed.desc;
            n.loc = ed.loc;
            n.color = ed.color;
            const bool series = !n.rrule.empty();
            const int kind = (google || ed.repeat < 0 || ed.repeat > 4) ? -1 : ed.repeat; // -1: the repetition is left alone
            const int curKind = RepeatKindOf(n.rrule);
            bool dropOverrides = false;  // edited single occurrences of a series whose pattern changed no longer mean anything
            std::vector<Event> added;
            if (!google && ed.thisOnly && series)
            { // only this occurrence: it leaves the series (the series skips it) and becomes an event of its own
                Event o = n;
                o.id = st.NewEventId();
                o.allDay = ed.allDay;
                o.s = ed.s;
                o.e = ed.e;
                o.tz = L"*";
                o.edited = true;
                o.ex.clear();
                o.rd.clear();
                if (kind >= 1)
                { // given a repetition of its own: the start of a new series
                    o.uid = o.id + L"@winklok.local";
                    o.rid.clear();
                    o.rrule = RepeatRule(kind);
                }
                else
                { // a single changed occurrence of the same series (what iCalendar calls an override)
                    o.rrule.clear();
                    o.rid = std::to_wstring(ed.occOrig);
                }
                n = *ev;
                if (std::find(n.ex.begin(), n.ex.end(), ed.occOrig) == n.ex.end())
                    n.ex.push_back(ed.occOrig);
                added.push_back(std::move(o));
            }
            else
            {
                if (series && n.allDay == ed.allDay)
                { // a series: the edit moves / resizes the whole series by what changed on this occurrence
                    if (n.allDay)
                    {
                        const long long shift = ed.s - ed.occS;
                        n.s += shift;
                        for (auto &x : n.ex)
                            x += shift;
                        for (auto &x : n.rd)
                            x += shift;
                    }
                    else
                    { // shifted on the wall clock of the series' zone, so a daylight-saving change in between cannot move the others by an hour
                        const long long dW = UtcToWall(n.tz, ed.s) - UtcToWall(n.tz, ed.occS);
                        const auto mv = [&](long long x)
                        { return WallToUtc(n.tz, UtcToWall(n.tz, x) + dW); };
                        n.s = mv(n.s);
                        for (auto &x : n.ex)
                            x = mv(x);
                        for (auto &x : n.rd)
                            x = mv(x);
                    }
                    n.e = n.s + (ed.e - ed.s);
                }
                else
                {
                    if (n.allDay != ed.allDay)
                    {
                        n.ex.clear();
                        n.rd.clear();
                        if (series)
                        {
                            dropOverrides = true;
                            if (google)
                                n.rrule.clear(); // (Google: unchanged behaviour)
                        }
                    }
                    n.allDay = ed.allDay;
                    n.s = ed.s;
                    n.e = ed.e;
                    n.tz = L"*";
                }
                if (kind >= 0 && kind != curKind)
                { // the repetition itself was changed (0 = it no longer repeats: the event stays on its first day)
                    n.rrule = RepeatRule(kind);
                    n.ex.clear();
                    n.rd.clear();
                    dropOverrides |= series;
                    if (kind >= 1 && !n.rid.empty())
                    { // a changed occurrence given a repetition becomes a series of its own
                        n.rid.clear();
                        n.uid = n.id + L"@winklok.local";
                    }
                }
            }
            n.edited = true;
            if (google)
            {
                const std::wstring err = GoogleSaveEvent(n, false);
                if (!err.empty())
                    return err;
            }
            else
            {
                const std::wstring uid = n.uid, calId = n.cal, id = n.id;
                *ev = n; // (ev is not used after the list below changes)
                if (dropOverrides)
                    st.evs.erase(std::remove_if(st.evs.begin(), st.evs.end(), [&](const Event &x)
                                                { return x.cal == calId && x.uid == uid && !x.rid.empty() && x.id != id; }),
                                 st.evs.end());
                for (Event &a : added)
                    st.evs.push_back(std::move(a));
                if (!c->imported)
                    st.lastCal = c->id;
                SaveLocal();
            }
        }
        ++g_version;
        return L"";
    }
    // thisOnly (local mode, repeating event): only the occurrence that starts at occOrig goes, the series carries on without it.
    static std::wstring DeleteEventById(const std::wstring &calId, const std::wstring &evId, bool thisOnly = false, long long occOrig = 0)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        Store &st = Active();
        Event *ev = st.FindEv(calId, evId);
        if (!ev)
            return L"";
        const Calendar *c = st.FindCal(calId);
        if (ev->readOnly || (c && c->ReadOnly()))
            return L"This event is read-only.";
        if (g_mode.load() == 1)
        {
            const std::wstring err = GoogleDeleteEvent(calId, evId);
            if (!err.empty())
                return err;
        }
        else if (thisOnly && !ev->rrule.empty())
        {
            if (std::find(ev->ex.begin(), ev->ex.end(), occOrig) == ev->ex.end())
                ev->ex.push_back(occOrig);
            ev->edited = true;
            SaveLocal();
        }
        else
        {
            const std::wstring uid = ev->uid;
            const bool series = !ev->rrule.empty();
            st.evs.erase(std::remove_if(st.evs.begin(), st.evs.end(), [&](const Event &e)
                                        { return e.cal == calId && (e.id == evId || (series && e.uid == uid && !e.rid.empty())); }),
                         st.evs.end()); // a whole series takes its changed occurrences with it
            SaveLocal();
        }
        ++g_version;
        return L"";
    }

    // ---- calendar management (the visible list of the active mode) ---------------------------------------------------------
    static std::wstring CalAdd(const std::wstring &name, int color)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        if (g_mode.load() == 1)
            return L"Switch to Local mode to manage local calendars.";
        const std::wstring err = AddLocalCalendar(g_local, name, color);
        if (err.empty())
        {
            SaveLocal();
            ++g_version;
        }
        return err;
    }
    static std::wstring CalRename(const std::wstring &id, const std::wstring &name)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        if (g_mode.load() == 1)
            return L"Google calendars are renamed in Google Calendar.";
        const std::wstring err = RenameLocalCalendar(g_local, id, name);
        if (err.empty())
        {
            SaveLocal();
            ++g_version;
        }
        return err;
    }
    static std::wstring GoogleRemoveCalendar(const std::wstring &id, bool del); // (Google section below)
    static std::wstring CalDelete(const std::wstring &id)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        if (g_mode.load() == 1)
            return GoogleRemoveCalendar(id, true);
        const std::wstring err = DeleteLocalCalendar(g_local, id);
        if (err.empty())
        {
            SaveLocal();
            ++g_version;
        }
        return err;
    }
    static int CalClear(const std::wstring &id)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        if (g_mode.load() == 1)
            return 0;
        const int n = ClearLocalCalendar(g_local, id);
        SaveLocal();
        ++g_version;
        return n;
    }
    // What a new event in a local calendar repeats by: 0 = never, 4 = yearly (weekly / monthly are chosen per event).
    static void CalSetRepeat(const std::wstring &id, int kind)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        if (g_mode.load() == 1)
            return;
        Calendar *c = g_local.FindCal(id);
        if (!c || c->imported)
            return;
        c->repeatDefault = kind == 4 ? 4 : 0;
        SaveLocal();
        ++g_version;
    }
    static void CalSetColor(const std::wstring &id, int color)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        Store &st = Active();
        Calendar *c = st.FindCal(id);
        if (!c)
            return;
        c->color = color;
        if (g_mode.load() == 1)
            GoogleSetCalColor(id, color);
        SaveActive();
        ++g_version;
    }
    static void CalSetVisible(const std::wstring &id, bool v)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        if (Calendar *c = Active().FindCal(id))
            c->visible = v;
        SaveActive();
        ++g_version;
        if (g_mode.load() == 1 && v)
            GoogleWake();
    }
    static void CalSetAllVisible(bool v)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        for (auto &c : Active().cals)
            c.visible = v;
        SaveActive();
        ++g_version;
        if (g_mode.load() == 1 && v)
            GoogleWake();
    }

    // ---- import / export ----------------------------------------------------------------------------------------------------
    static std::wstring BaseNoExt(const std::wstring &path)
    {
        size_t s = path.find_last_of(L"\\/");
        std::wstring n = s == std::wstring::npos ? path : path.substr(s + 1);
        const size_t d = n.find_last_of(L'.');
        if (d != std::wstring::npos && d > 0)
            n.resize(d);
        return n;
    }
    static bool EndsWithNoCase(const std::string &s, const char *suf)
    {
        const size_t n = strlen(suf);
        if (s.size() < n)
            return false;
        for (size_t i = 0; i < n; ++i)
            if (tolower((unsigned char)s[s.size() - n + i]) != suf[i])
                return false;
        return true;
    }
    static std::wstring Plural(int n, const wchar_t *one, const wchar_t *many) { return std::to_wstring(n) + L" " + (n == 1 ? one : many); }

    // Parses a downloaded / chosen file (ZIP or .ics) and merges it into the local store. Nothing is touched if it cannot be read.
    static std::wstring ImportBytes(const std::string &bytes, const std::wstring &nameHint, const std::wstring &url)
    {
        struct Item
        {
            IcsResult r;
            std::wstring name;
        };
        std::vector<Item> items;
        std::wstring kind = url.empty() ? L"file" : L"url";
        int badEntries = 0;
        g_unknownTz = 0;
        auto parseOne = [&](const std::string &data, const std::wstring &name)
        {
            if (data.find("BEGIN:VCALENDAR") == std::string::npos && data.find("begin:vcalendar") == std::string::npos)
            {
                ++badEntries;
                return;
            }
            Item it;
            it.name = name;
            ParseIcs(data, it.r);
            if (!it.r.sawCalendar || it.r.evs.size() > 200000)
            {
                ++badEntries;
                return;
            }
            items.push_back(std::move(it));
        };
        if (bytes.size() >= 4 && bytes[0] == 'P' && bytes[1] == 'K')
        {
            std::vector<ZipEntry> es;
            if (!ZipList(bytes, es))
                return L"This ZIP file could not be read (it may be damaged).";
            kind = L"zip";
            size_t zipBudget = 96u << 20; // all entries together, so a ZIP bomb of many small-looking entries cannot exhaust memory
            for (const ZipEntry &e : es)
            {
                if (g_stop.load())
                    return L"Import cancelled.";
                if (!EndsWithNoCase(e.name, ".ics"))
                    continue;
                std::string data;
                if (!ZipRead(bytes, e, data, zipBudget))
                {
                    ++badEntries;
                    continue;
                }
                zipBudget -= std::min(zipBudget, data.size());
                std::wstring n = FromUtf8(e.name);
                parseOne(data, BaseNoExt(n));
            }
        }
        else
            parseOne(bytes, nameHint);
        if (items.empty())
            return badEntries ? L"No calendar data was found. The file is not a valid iCalendar (.ics) or Google Takeout file." : L"No .ics calendar was found in this file.";
        std::wstring out;
        {
            std::lock_guard<std::recursive_mutex> l(g_mu);
            const long long now = td::WallMs();
            for (Item &it : items)
            {
                const MergeReport m = MergeImport(g_local, it.r, kind, url, it.name, now);
                if (!out.empty())
                    out += L"\n";
                out += (m.createdCalendar ? L"New calendar \u201C" : L"Updated \u201C") + m.calName + L"\u201D: " + std::to_wstring(m.added) + L" new";
                if (m.updated)
                    out += L", " + std::to_wstring(m.updated) + L" updated";
                if (m.unchanged)
                    out += L", " + std::to_wstring(m.unchanged) + L" unchanged";
                if (m.keptEdited)
                    out += L", " + std::to_wstring(m.keptEdited) + L" edited here (kept)";
                if (m.removed)
                    out += L", " + std::to_wstring(m.removed) + L" removed (deleted at the source)";
                if (m.skipped)
                    out += L", " + std::to_wstring(m.skipped) + L" skipped (unreadable)";
                out += L".";
                if (m.removalSkipped && !m.createdCalendar)
                    out += L" Nothing was removed because the source was incomplete or empty.";
                if (it.r.unknownTz)
                    out += L" " + Plural(it.r.unknownTz, L"event", L"events") + L" with an unknown time zone use local time.";
            }
            EnsureDefault(g_local);
            if (!SaveLocal())
                out += L"\nWarning: the changes could not be saved to disk.";
            ++g_version;
        }
        if (badEntries)
            out += L"\n" + Plural(badEntries, L"file", L"files") + L" in the archive could not be read and " + (badEntries == 1 ? L"was" : L"were") + L" skipped.";
        return out;
    }

    static void ImportFileAsync(const std::wstring &path)
    {
        if (!StartJob(L"Importing\u2026", [path]()
                      {
            std::string data;
            if (!ReadFileAll(path, data))
                SetMsg(L"The file could not be opened or is too large.");
            else
                SetMsg(ImportBytes(data, BaseNoExt(path), L"")); }))
            SetMsg(L"Another task is still running. Try again in a moment.");
    }
    static std::wstring NormalizeUrl(std::wstring u)
    {
        u = TrimW(u);
        if (u.size() > 9 && EqNoCaseW(u.substr(0, 9), L"webcal://"))
            u = L"https://" + u.substr(9);
        else if (u.size() > 10 && EqNoCaseW(u.substr(0, 10), L"webcals://"))
            u = L"https://" + u.substr(10);
        return u;
    }
    static std::wstring FetchAndImport(const std::wstring &url)
    {
        if (url.size() < 9 || !EqNoCaseW(url.substr(0, 8), L"https://"))
            return L"Only https:// links are supported. Nothing was changed.";
        const HttpResp r = Http(L"GET", url, std::string(), L"Accept: text/calendar, application/zip, */*\r\n");
        if (r.status == 0)
            return L"The address could not be reached (" + FromUtf8(r.err) + L"). Nothing was changed.";
        if (r.status != 200)
            return L"The server answered with an error (HTTP " + std::to_wstring(r.status) + L"). Check that the link is correct and public. Nothing was changed.";
        std::wstring nm = url;
        const size_t q = nm.find(L'?');
        if (q != std::wstring::npos)
            nm.resize(q);
        return ImportBytes(r.body, BaseNoExt(nm), url);
    }
    static void ImportUrlAsync(const std::wstring &url0)
    {
        const std::wstring url = NormalizeUrl(url0);
        if (url.size() < 9 || !EqNoCaseW(url.substr(0, 8), L"https://"))
        {
            SetMsg(L"Enter a full link that starts with https:// (or webcal://).");
            return;
        }
        if (!StartJob(L"Downloading\u2026", [url]()
                      { SetMsg(FetchAndImport(url)); }))
            SetMsg(L"Another task is still running. Try again in a moment.");
    }
    static void RefreshUrlAsync(const std::wstring &calId)
    {
        std::wstring url;
        {
            std::lock_guard<std::recursive_mutex> l(g_mu);
            if (const Calendar *c = g_local.FindCal(calId))
                url = c->srcUrl;
        }
        if (url.empty())
        {
            SetMsg(L"This calendar was not imported from a link.");
            return;
        }
        if (!StartJob(L"Refreshing\u2026", [url]()
                      { SetMsg(FetchAndImport(url)); }))
            SetMsg(L"Another task is still running. Try again in a moment.");
    }
    static std::wstring SafeFileName(std::wstring n)
    {
        for (auto &c : n)
            if (wcschr(L"\\/:*?\"<>|", c))
                c = L'_';
        return n.empty() ? L"calendar" : n;
    }
    static std::wstring ExportSuggestedName(const std::wstring &calId)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        const Calendar *c = g_local.FindCal(calId);
        return SafeFileName(c ? c->name : L"calendar") + L".ics";
    }
    static std::wstring ExportCalendar(const std::wstring &calId, const std::wstring &path)
    {
        std::string data;
        int n = 0;
        {
            std::lock_guard<std::recursive_mutex> l(g_mu);
            const Calendar *c = g_local.FindCal(calId);
            if (!c)
                return L"Calendar not found.";
            std::vector<const Event *> v;
            for (auto &e : g_local.evs)
                if (e.cal == calId)
                    v.push_back(&e);
            n = (int)v.size();
            data = WriteIcs(c->name, c->color, v, td::WallMs());
        }
        if (!WriteFileAtomic(path, data, false))
            return L"The file could not be written. Choose another location.";
        return L"Exported " + Plural(n, L"event", L"events") + L".";
    }

    // ============================ Google Calendar ============================
    // One scope covers events, the calendar list and removing calendars (calendars.delete / clear need the full scope).
    static const char *kScopes = "https://www.googleapis.com/auth/calendar";
    struct Account
    {
        std::wstring email;
        std::string refresh, access;
        long long accessExp = 0; // wall ms
        bool needsReauth = false;
    };
    struct Op
    {
        char type = 'u'; // i insert, u update, d delete, c calendar colour
        std::wstring calId, evId;
        unsigned seq = 0; // bumped when the same change is queued again, so a push that is in flight does not swallow it
    };
    static std::string g_clientId, g_clientSecret;
    static std::vector<Account> g_accts;
    static std::vector<Op> g_ops;
    static long long g_winLo = 0, g_winHi = 0; // synced window (local days)
    static std::atomic<bool> g_forcePull{false};
    static std::atomic<bool> g_syncing{false}; // the sync worker is talking to Google right now (drives the spinning sync button)
    static HANDLE g_syncThread = nullptr;
    static std::wstring g_gmsg;

    static void SetGMsg(const std::wstring &m)
    {
        std::lock_guard<std::mutex> l(g_msgMu);
        g_gmsg = m;
    }
    static std::wstring GetGMsg()
    {
        std::lock_guard<std::mutex> l(g_msgMu);
        return g_gmsg;
    }
    static std::wstring CalKey(const std::wstring &acct, const std::wstring &gid) { return acct + L"|" + gid; }
    static bool SplitKey(const std::wstring &k, std::wstring &acct, std::wstring &gid)
    {
        const size_t p = k.find(L'|');
        if (p == std::wstring::npos)
            return false;
        acct = k.substr(0, p);
        gid = k.substr(p + 1);
        return true;
    }

    // ---- persistence of credentials / queue ---------------------------------------------------------------------------------
    static std::wstring AuthPath() { return DataDir() + L"\\google_auth.dat"; }
    static std::wstring OpsPath() { return DataDir() + L"\\google_ops.dat"; }
    static void SaveAuth()
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        if (DataDir().empty())
            return;
        std::string o = "WKAUTH 1\n";
        o += "CID\t" + Esc8(FromUtf8(g_clientId)) + "\n";
        if (!g_clientSecret.empty())
            o += "SEC\t" + SealHex(g_clientSecret) + "\n";
        for (auto &a : g_accts)
            o += "ACC\t" + Esc8(a.email) + "\t" + SealHex(a.refresh) + "\t" + (a.needsReauth ? "1" : "0") + "\n";
        WriteFileAtomic(AuthPath(), o);
    }
    static void LoadAuth()
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        if (DataDir().empty())
            return;
        std::string d;
        if (!ReadFileAll(AuthPath(), d) && !ReadFileAll(AuthPath() + L".bak", d))
            return;
        for (const std::string &line : SplitS(d, '\n'))
        {
            const auto f = SplitS(line, '\t');
            if (f[0] == "CID" && f.size() >= 2)
                g_clientId = ToUtf8(Unesc8(f[1]));
            else if (f[0] == "SEC" && f.size() >= 2)
                g_clientSecret = UnsealHex(f[1]);
            else if (f[0] == "ACC" && f.size() >= 3)
            {
                Account a;
                a.email = Unesc8(f[1]);
                a.refresh = UnsealHex(f[2]);
                a.needsReauth = f.size() > 3 && f[3] == "1";
                if (a.refresh.empty())
                    a.needsReauth = true; // not decryptable here (another Windows user / PC): sign in again
                if (!a.email.empty())
                    g_accts.push_back(std::move(a));
            }
        }
    }
    static void SaveOps()
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        if (DataDir().empty())
            return;
        std::string o = "WKOPS 1\n";
        for (auto &p : g_ops)
            o += std::string("P\t") + p.type + "\t" + Esc8(p.calId) + "\t" + Esc8(p.evId) + "\n";
        WriteFileAtomic(OpsPath(), o);
    }
    static void LoadOps()
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        if (DataDir().empty())
            return;
        std::string d;
        if (!ReadFileAll(OpsPath(), d) && !ReadFileAll(OpsPath() + L".bak", d))
            return;
        for (const std::string &line : SplitS(d, '\n'))
        {
            const auto f = SplitS(line, '\t');
            if (f[0] == "P" && f.size() >= 4 && !f[1].empty())
            {
                Op p;
                p.type = f[1][0];
                p.calId = Unesc8(f[2]);
                p.evId = Unesc8(f[3]);
                g_ops.push_back(p);
            }
        }
    }
    static void QueueOp(char type, const std::wstring &calId, const std::wstring &evId)
    {
        for (auto &o : g_ops)
            if (o.type == type && o.calId == calId && o.evId == evId)
            {
                ++o.seq;
                return;
            }
        Op p;
        p.type = type;
        p.calId = calId;
        p.evId = evId;
        g_ops.push_back(p);
    }

    // ---- conversions -------------------------------------------------------------------------------------------------------------
    static std::string IsoDate(long long days)
    {
        int y, m, d;
        td::CivilFromDays(days, y, m, d);
        char b[16];
        snprintf(b, sizeof b, "%04d-%02d-%02d", y, m, d);
        return b;
    }
    static std::string IsoUtc(long long ms)
    {
        const long long days = FloorDiv(ms, kDayMs), r = ms - days * kDayMs;
        char b[40];
        snprintf(b, sizeof b, "%sT%02d:%02d:%02dZ", IsoDate(days).c_str(), (int)(r / 3600000), (int)(r / 60000 % 60), (int)(r / 1000 % 60));
        return b;
    }
    static bool ParseRfc3339(const std::string &s, long long &utcMs)
    {
        int y, mo, d, h, mi, se;
        if (s.size() < 19 || !Digits(s, 0, 4, y) || !Digits(s, 5, 2, mo) || !Digits(s, 8, 2, d) || !Digits(s, 11, 2, h) || !Digits(s, 14, 2, mi) || !Digits(s, 17, 2, se))
            return false;
        if (mo < 1 || mo > 12 || d < 1 || d > 31)
            return false;
        size_t i = 19;
        if (i < s.size() && s[i] == '.')
        {
            ++i;
            while (i < s.size() && isdigit((unsigned char)s[i]))
                ++i;
        }
        long long off = 0;
        if (i < s.size() && (s[i] == '+' || s[i] == '-'))
        {
            int oh = 0, om = 0;
            if (!Digits(s, i + 1, 2, oh) || !Digits(s, i + 4, 2, om))
                return false;
            off = ((long long)oh * 60 + om) * 60000 * (s[i] == '-' ? -1 : 1);
        }
        utcMs = td::DaysFromCivil(y, mo, d) * kDayMs + ((long long)h * 3600 + mi * 60 + se) * 1000 - off;
        return true;
    }
    static std::string HexColor(int c)
    {
        char b[16];
        snprintf(b, sizeof b, "#%06x", c & 0xFFFFFF);
        return b;
    }
    static int EventColorFromId(const std::string &id)
    {
        const int n = atoi(id.c_str());
        for (int i = 0; i < 11; ++i)
            if (kGoogleColorId[i] == n)
                return kPalette[i];
        return -1;
    }
    static std::string ColorIdFromColor(int c)
    {
        if (c < 0)
            return std::string();
        int best = 0;
        long long bd = LLONG_MAX;
        for (int i = 0; i < 11; ++i)
        {
            const int dr = ((c >> 16) & 255) - ((kPalette[i] >> 16) & 255), dg = ((c >> 8) & 255) - ((kPalette[i] >> 8) & 255), db = (c & 255) - (kPalette[i] & 255);
            const long long d = (long long)dr * dr + dg * dg + db * db;
            if (d < bd)
            {
                bd = d;
                best = i;
            }
        }
        return std::to_string(kGoogleColorId[best]);
    }
    static std::wstring NewGoogleEventId()
    {
        unsigned char b[16];
        RandomBytes(b, 16);
        static const char *a = "0123456789abcdefghijklmnopqrstuv";
        std::string s = "vk";
        for (int i = 0; i < 16; ++i)
        {
            s += a[b[i] & 31];
            s += a[(b[i] >> 3) & 31];
        }
        return FromUtf8(s);
    }

    static Json EventToJson(const Event &e, bool withId, const std::wstring &zoneForRepeat = std::wstring())
    {
        Json j = Json::O();
        if (withId)
            j.Set("id", Json::S(ToUtf8(e.id)));
        j.Set("summary", Json::S(ToUtf8(e.title)));
        j.Set("description", Json::S(ToUtf8(e.desc)));
        j.Set("location", Json::S(ToUtf8(e.loc)));
        Json st = Json::O(), en = Json::O();
        if (e.allDay)
        {
            st.Set("date", Json::S(IsoDate(e.s)));
            en.Set("date", Json::S(IsoDate(std::max(e.e, e.s + 1))));
        }
        else
        {
            st.Set("dateTime", Json::S(IsoUtc(e.s)));
            en.Set("dateTime", Json::S(IsoUtc(std::max(e.e, e.s))));
            if (!zoneForRepeat.empty())
            {
                st.Set("timeZone", Json::S(ToUtf8(zoneForRepeat)));
                en.Set("timeZone", Json::S(ToUtf8(zoneForRepeat)));
            }
        }
        j.Set("start", st);
        j.Set("end", en);
        const std::string cid = ColorIdFromColor(e.color);
        if (!cid.empty())
            j.Set("colorId", Json::S(cid));
        else if (!withId)
            j.Set("colorId", Json::N()); // an update that goes back to the calendar's colour
        if (!zoneForRepeat.empty() || (e.allDay && !e.rrule.empty()))
        {
            Json rec = Json::A();
            rec.a.push_back(Json::S("RRULE:" + ToUtf8(e.rrule)));
            for (long long x : e.ex)
            {
                if (e.allDay)
                    rec.a.push_back(Json::S("EXDATE;VALUE=DATE:" + IcsDate(x)));
                else
                    rec.a.push_back(Json::S("EXDATE;TZID=" + ToUtf8(zoneForRepeat) + ":" + IcsDateTime(UtcToWall(zoneForRepeat, x), false)));
            }
            j.Set("recurrence", rec);
        }
        return j;
    }
    // "YYYY-MM-DD" -> "YYYYMMDD"; false for anything shorter or differently shaped (never throws)
    static bool CompactDate(const std::string &s, std::string &o)
    {
        if (s.size() != 10 || s[4] != '-' || s[7] != '-')
            return false;
        o = s.substr(0, 4) + s.substr(5, 2) + s.substr(8, 2);
        return true;
    }
    static bool EventFromJson(const Json &it, const std::wstring &calId, Event &e)
    {
        if (it.Str_("status") == "cancelled")
            return false;
        const Json *st = it.Get("start"), *en = it.Get("end");
        if (!st || !en)
            return false;
        e = Event();
        e.id = FromUtf8(it.Str_("id"));
        e.cal = calId;
        e.uid = FromUtf8(it.Str_("iCalUID", it.Str_("id")));
        e.title = FromUtf8(it.Str_("summary"));
        e.desc = FromUtf8(it.Str_("description"));
        e.loc = FromUtf8(it.Str_("location"));
        e.etag = FromUtf8(it.Str_("etag"));
        e.tz = L"*";
        const std::string sd = st->Str_("date"), ed = en->Str_("date");
        if (!sd.empty())
        {
            bool dateOnly, utc;
            long long d1, ms, d2;
            std::string c1, c2;
            if (!CompactDate(sd, c1) || !ParseDateTime(c1, dateOnly, utc, d1, ms))
                return false;
            e.allDay = true;
            e.s = d1;
            e.e = CompactDate(ed, c2) && ParseDateTime(c2, dateOnly, utc, d2, ms) ? d2 : d1 + 1;
            if (e.e <= e.s)
                e.e = e.s + 1;
        }
        else
        {
            if (!ParseRfc3339(st->Str_("dateTime"), e.s))
                return false;
            if (!ParseRfc3339(en->Str_("dateTime"), e.e))
                e.e = e.s;
            if (e.e < e.s)
                e.e = e.s;
        }
        e.color = EventColorFromId(it.Str_("colorId"));
        bool ro = it.Bool_("locked");
        const std::string type = it.Str_("eventType", "default");
        if (type != "default")
            ro = true; // birthdays, focus time, out of office, working location: edited in Google Calendar
        if (const Json *org = it.Get("organizer"))
            if (!org->Bool_("self") && !it.Bool_("guestsCanModify"))
                ro = true; // an invitation from someone else
        e.readOnly = ro;
        return !e.id.empty();
    }

    // ---- tokens + API --------------------------------------------------------------------------------------------------------------
    static std::wstring Hdr(const Account &a) { return L"Authorization: Bearer " + FromUtf8(a.access) + L"\r\nContent-Type: application/json; charset=utf-8\r\n"; }
    static bool RefreshToken(Account &a, std::wstring &err, bool &fatal)
    {
        fatal = false;
        std::string cid, sec, rt;
        {
            std::lock_guard<std::recursive_mutex> l(g_mu);
            cid = g_clientId;
            sec = g_clientSecret;
            rt = a.refresh;
        }
        if (cid.empty() || sec.empty() || rt.empty())
        {
            err = L"Enter your Client ID and Client Secret, then connect again.";
            fatal = true;
            return false;
        }
        const std::string body = "client_id=" + UrlEnc(cid) + "&client_secret=" + UrlEnc(sec) + "&refresh_token=" + UrlEnc(rt) + "&grant_type=refresh_token";
        const HttpResp r = Http(L"POST", L"https://oauth2.googleapis.com/token", body, L"Content-Type: application/x-www-form-urlencoded\r\n", 1 << 20);
        if (r.status == 0)
        {
            err = L"Offline: could not reach Google. WinKlok will retry.";
            return false;
        }
        Json j;
        if (r.status != 200 || !ParseJson(r.body, j) || j.Str_("access_token").empty())
        {
            const std::string e = j.t == Json::Obj ? j.Str_("error") : std::string();
            if (r.status == 400 || r.status == 401)
            {
                fatal = true;
                err = e == "invalid_grant" ? L"Google sign-in expired or was revoked. Connect the account again." : L"Google rejected the credentials (" + FromUtf8(e) + L"). Check the Client ID and Secret.";
            }
            else
                err = L"Google is temporarily unavailable (HTTP " + std::to_wstring(r.status) + L").";
            return false;
        }
        std::lock_guard<std::recursive_mutex> l(g_mu);
        a.access = j.Str_("access_token");
        const Json *ex = j.Get("expires_in");
        a.accessExp = td::WallMs() + (long long)(ex ? ex->n : 3600) * 1000;
        return true;
    }
    static bool EnsureToken(Account &a, std::wstring &err, bool &fatal)
    {
        fatal = false;
        if (!a.access.empty() && a.accessExp > td::WallMs() + 60000)
            return true;
        return RefreshToken(a, err, fatal);
    }
    static HttpResp GApi(Account &a, const std::wstring &method, const std::wstring &url, const std::string &body = std::string())
    {
        HttpResp r = Http(method, url, body, Hdr(a), 32u << 20);
        if (r.status == 401)
        {
            std::wstring err;
            bool fatal;
            a.access.clear();
            if (RefreshToken(a, err, fatal))
            {
                {
                    std::lock_guard<std::recursive_mutex> l(g_mu);
                    for (auto &x : g_accts)
                        if (x.email == a.email)
                        {
                            x.access = a.access; // the refreshed token also reaches the stored account
                            x.accessExp = a.accessExp;
                        }
                }
                r = Http(method, url, body, Hdr(a), 32u << 20);
            }
        }
        return r;
    }
    static const std::wstring kApi = L"https://www.googleapis.com/calendar/v3";

    // ---- push the queue -------------------------------------------------------------------------------------------------------------
    static bool Transient(int status) { return status == 0 || status == 429 || status >= 500; }
    static void DropOp(const Op &p)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        for (auto it = g_ops.begin(); it != g_ops.end();)
        {
            if (it->type != p.type || it->calId != p.calId || it->evId != p.evId)
                ++it;
            else if (it->seq != p.seq)
            { // edited again while this push was running: keep it (an insert that went through is now an update)
                if (it->type == 'i')
                    it->type = 'u';
                ++it;
            }
            else
                it = g_ops.erase(it);
        }
        SaveOps();
    }
    // false = stop (offline / server trouble): the queue is kept for the next attempt.
    static bool PushOps(Account &a, std::wstring &err)
    {
        std::vector<Op> ops;
        {
            std::lock_guard<std::recursive_mutex> l(g_mu);
            ops = g_ops;
        }
        for (const Op &p : ops)
        {
            if (g_stop.load())
                return false;
            std::wstring acct, gid;
            if (!SplitKey(p.calId, acct, gid) || acct != a.email)
                continue;
            const std::wstring gidEnc = FromUtf8(UrlEnc(ToUtf8(gid)));
            HttpResp r;
            if (p.type == 'x')
                r = GApi(a, L"DELETE", kApi + L"/calendars/" + gidEnc);
            else if (p.type == 'k')
                r = GApi(a, L"POST", kApi + L"/calendars/" + gidEnc + L"/clear");
            else if (p.type == 'c')
            {
                int color = 0x3B82F6;
                {
                    std::lock_guard<std::recursive_mutex> l(g_mu);
                    if (const Calendar *c = g_google.FindCal(p.calId))
                        color = c->color;
                }
                const int lum = (((color >> 16) & 255) * 299 + ((color >> 8) & 255) * 587 + (color & 255) * 114) / 1000;
                Json j = Json::O();
                j.Set("backgroundColor", Json::S(HexColor(color)));
                j.Set("foregroundColor", Json::S(lum > 150 ? "#000000" : "#ffffff"));
                r = GApi(a, L"PATCH", kApi + L"/users/me/calendarList/" + gidEnc + L"?colorRgbFormat=true", JsonStr(j));
            }
            else
            {
                const std::wstring evEnc = FromUtf8(UrlEnc(ToUtf8(p.evId)));
                if (p.type == 'd')
                    r = GApi(a, L"DELETE", kApi + L"/calendars/" + gidEnc + L"/events/" + evEnc);
                else
                {
                    Event ev;
                    bool have = false;
                    {
                        std::lock_guard<std::recursive_mutex> l(g_mu);
                        if (Event *e = g_google.FindEv(p.calId, p.evId))
                        {
                            ev = *e;
                            have = true;
                        }
                    }
                    if (!have)
                    {
                        DropOp(p);
                        continue;
                    }
                    const std::string body = JsonStr(EventToJson(ev, p.type == 'i'));
                    r = p.type == 'i' ? GApi(a, L"POST", kApi + L"/calendars/" + gidEnc + L"/events", body)
                                      : GApi(a, L"PATCH", kApi + L"/calendars/" + gidEnc + L"/events/" + evEnc, body);
                }
            }
            if (Transient(r.status))
            {
                err = r.status == 0 ? L"Offline: changes are saved here and will sync when Google is reachable." : L"Google is busy (HTTP " + std::to_wstring(r.status) + L"). Will retry.";
                return false;
            }
            const bool ok = r.status == 200 || r.status == 204 || (p.type == 'i' && r.status == 409) || ((p.type == 'd' || p.type == 'x' || p.type == 'k') && (r.status == 404 || r.status == 410));
            if (!ok)
            {
                Json j;
                ParseJson(r.body, j);
                std::string msg;
                if (const Json *e = j.Get("error"))
                    msg = e->Str_("message");
                err = L"Google refused a change (HTTP " + std::to_wstring(r.status) + L"): " + FromUtf8(msg);
                if ((p.type == 'x' || p.type == 'k') && r.status == 403)
                    err = L"Google refused. Press Connect account again to grant the Calendar permission.";
                if (p.type == 'i') // a new event Google will never accept: do not keep a ghost
                {
                    std::lock_guard<std::recursive_mutex> l(g_mu);
                    g_google.evs.erase(std::remove_if(g_google.evs.begin(), g_google.evs.end(), [&](const Event &e)
                                                      { return e.cal == p.calId && e.id == p.evId; }),
                                       g_google.evs.end());
                    SaveGoogle();
                    ++g_version;
                }
            }
            DropOp(p);
        }
        return true;
    }

    // ---- pull ----------------------------------------------------------------------------------------------------------------------
    static bool PullCalendars(Account &a, std::wstring &err)
    {
        std::vector<Json> items;
        std::string token;
        for (int page = 0; page < 20; ++page)
        {
            std::wstring url = kApi + L"/users/me/calendarList?maxResults=250&showHidden=true&minAccessRole=reader";
            if (!token.empty())
                url += L"&pageToken=" + FromUtf8(UrlEnc(token));
            HttpResp r = GApi(a, L"GET", url);
            Json j;
            if (r.status != 200 || !ParseJson(r.body, j))
            {
                err = r.status == 0 ? L"Offline: could not reach Google." : L"Could not read the calendar list (HTTP " + std::to_wstring(r.status) + L").";
                return false;
            }
            if (const Json *its = j.Get("items"))
                for (auto &i : its->a)
                    items.push_back(i);
            token = j.Str_("nextPageToken");
            if (token.empty())
                break;
        }
        std::lock_guard<std::recursive_mutex> l(g_mu);
        std::vector<std::wstring> present;
        for (const Json &it : items)
        {
            if (it.Bool_("deleted"))
                continue;
            const std::wstring gid = FromUtf8(it.Str_("id")), key = CalKey(a.email, gid);
            bool delPending = false; // a delete still waiting in the queue: do not bring the calendar back meanwhile
            for (auto &o : g_ops)
                if (o.type == 'x' && o.calId == key)
                    delPending = true;
            if (delPending)
                continue;
            present.push_back(key);
            Calendar *c = g_google.FindCal(key);
            bool created = false;
            if (!c)
            {
                Calendar nc;
                nc.id = key;
                nc.acct = a.email;
                nc.gid = gid;
                nc.visible = it.Bool_("primary") || it.Bool_("selected");
                g_google.cals.push_back(nc);
                c = &g_google.cals.back();
                created = true;
            }
            (void)created;
            c->name = FromUtf8(it.Str_("summaryOverride", it.Str_("summary", "(untitled)")));
            c->role = FromUtf8(it.Str_("accessRole"));
            c->primary = it.Bool_("primary");
            c->imported = false;
            bool pendingColor = false;
            for (auto &o : g_ops)
                if (o.type == 'c' && o.calId == key)
                    pendingColor = true;
            const std::string bg = it.Str_("backgroundColor");
            if (!pendingColor && !bg.empty())
            {
                const int col = ParseColor(bg);
                if (col >= 0)
                    c->color = col;
            }
        }
        // calendars this account no longer lists
        std::vector<std::wstring> gone;
        for (auto &c : g_google.cals)
            if (c.acct == a.email && std::find(present.begin(), present.end(), c.id) == present.end())
                gone.push_back(c.id);
        for (auto &id : gone)
        {
            g_google.cals.erase(std::remove_if(g_google.cals.begin(), g_google.cals.end(), [&](const Calendar &c)
                                               { return c.id == id; }),
                                g_google.cals.end());
            g_google.evs.erase(std::remove_if(g_google.evs.begin(), g_google.evs.end(), [&](const Event &e)
                                              { return e.cal == id; }),
                               g_google.evs.end());
        }
        SaveGoogle();
        ++g_version;
        return true;
    }
    static bool PullEvents(Account &a, const Calendar &cal, std::wstring &err)
    {
        long long lo, hi;
        {
            std::lock_guard<std::recursive_mutex> l(g_mu);
            lo = g_winLo;
            hi = g_winHi;
        }
        const std::wstring gidEnc = FromUtf8(UrlEnc(ToUtf8(cal.gid)));
        std::vector<Event> fetched;
        std::string token;
        for (int page = 0; page < 200; ++page)
        {
            std::wstring url = kApi + L"/calendars/" + gidEnc + L"/events?singleEvents=true&showDeleted=false&maxResults=2500&timeMin=" + FromUtf8(UrlEnc(IsoDate(lo) + "T00:00:00Z")) + L"&timeMax=" + FromUtf8(UrlEnc(IsoDate(hi) + "T00:00:00Z"));
            if (!token.empty())
                url += L"&pageToken=" + FromUtf8(UrlEnc(token));
            HttpResp r = GApi(a, L"GET", url);
            if (r.status == 403 || r.status == 404)
                return true; // no access to this calendar's events: leave it as it is
            Json j;
            if (r.status != 200 || !ParseJson(r.body, j))
            {
                err = r.status == 0 ? L"Offline: could not reach Google." : L"Could not read events of \u201C" + cal.name + L"\u201D (HTTP " + std::to_wstring(r.status) + L").";
                return false;
            }
            if (const Json *its = j.Get("items"))
                for (auto &i : its->a)
                {
                    Event e;
                    if (EventFromJson(i, cal.id, e))
                        fetched.push_back(std::move(e));
                }
            token = j.Str_("nextPageToken");
            if (token.empty())
                break;
        }
        std::lock_guard<std::recursive_mutex> l(g_mu);
        std::vector<std::wstring> pending;
        for (auto &o : g_ops)
            if (o.calId == cal.id)
                pending.push_back(o.evId);
        auto isPending = [&](const std::wstring &id)
        { return std::find(pending.begin(), pending.end(), id) != pending.end(); };
        std::vector<Event> keep;
        for (auto &e : g_google.evs)
            if (e.cal != cal.id || isPending(e.id))
                keep.push_back(std::move(e));
        for (auto &e : fetched)
            if (!isPending(e.id))
                keep.push_back(std::move(e));
        g_google.evs.swap(keep);
        return true;
    }

    // One full cycle. Returns false on a transient problem (the caller backs off).
    static bool SyncOnce(bool pull)
    {
        std::vector<std::wstring> emails;
        {
            std::lock_guard<std::recursive_mutex> l(g_mu);
            for (auto &a : g_accts)
                if (!a.needsReauth)
                    emails.push_back(a.email);
        }
        bool allOk = true;
        std::wstring lastErr;
        for (const std::wstring &em : emails)
        {
            if (g_stop.load())
                return true;
            Account a;
            {
                std::lock_guard<std::recursive_mutex> l(g_mu);
                for (auto &x : g_accts)
                    if (x.email == em)
                        a = x;
            }
            std::wstring err;
            bool fatal = false;
            if (!EnsureToken(a, err, fatal))
            {
                lastErr = err;
                if (fatal)
                {
                    std::lock_guard<std::recursive_mutex> l(g_mu);
                    for (auto &x : g_accts)
                        if (x.email == em)
                            x.needsReauth = true;
                    SaveAuth();
                }
                else
                    allOk = false;
                continue;
            }
            {
                std::lock_guard<std::recursive_mutex> l(g_mu);
                for (auto &x : g_accts)
                    if (x.email == em)
                    {
                        x.access = a.access;
                        x.accessExp = a.accessExp;
                    }
            }
            if (!PushOps(a, err))
            {
                lastErr = err;
                allOk = false;
                continue;
            }
            if (!err.empty())
                lastErr = err;
            if (!pull)
                continue;
            if (!PullCalendars(a, err))
            {
                lastErr = err;
                allOk = false;
                continue;
            }
            std::vector<Calendar> cals;
            {
                std::lock_guard<std::recursive_mutex> l(g_mu);
                for (auto &c : g_google.cals)
                    if (c.acct == em && c.visible)
                        cals.push_back(c);
            }
            for (const Calendar &c : cals)
            {
                if (g_stop.load())
                    return true;
                if (!PullEvents(a, c, err))
                {
                    lastErr = err;
                    allOk = false;
                    break;
                }
            }
            std::lock_guard<std::recursive_mutex> l(g_mu);
            SaveGoogle();
            ++g_version;
        }
        if (allOk && lastErr.empty())
        {
            SYSTEMTIME t = td::WallToLocal(td::WallMs());
            wchar_t b[64];
            _snwprintf(b, 64, L"Last synced at %ls.", td::FmtTimeOfDay(t.wHour, t.wMinute).c_str());
            SetGMsg(emails.empty() ? L"No account connected." : b);
        }
        else if (!lastErr.empty())
            SetGMsg(lastErr);
        Changed();
        return allOk;
    }
    static DWORD WINAPI SyncThread(LPVOID)
    {
        int backoff = 0;
        while (!g_stop.load())
        {
            bool any;
            {
                std::lock_guard<std::recursive_mutex> l(g_mu);
                any = !g_accts.empty();
            }
            DWORD wait = INFINITE;
            // Local mode makes no background network requests: the worker syncs only in Google mode, or once when something asked
            // for it (connect, Refresh, switching to Google mode). Changes queued meanwhile are sent by the next sync.
            const bool google = g_mode.load() == 1;
            const bool asked = g_forcePull.exchange(false);
            if (any && (google || asked))
            {
                g_syncing = true;
                bool ok = false;
                try
                {
                    ok = SyncOnce(true);
                }
                catch (...)
                { // an exception that leaves a thread would end explorer.exe
                    Wh_Log(L"sync failed");
                }
                g_syncing = false;
                Changed();
                if (ok)
                {
                    backoff = 0;
                    wait = google ? 5 * 60 * 1000 : INFINITE;
                }
                else if (google)
                {
                    wait = (DWORD)std::min(300000, 30000 << std::min(backoff, 4));
                    ++backoff;
                }
            }
            if (g_stop.load())
                break;
            WaitForSingleObject(g_wake, wait);
        }
        return 0;
    }
    static void GoogleWake()
    {
        if (g_wake)
            SetEvent(g_wake);
    }
    static void GoogleRequestRange(long long lo, long long hi)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        if (g_accts.empty() || (lo >= g_winLo && hi <= g_winHi))
            return;
        long long nlo = std::min(g_winLo, lo - 60), nhi = std::max(g_winHi, hi + 60);
        if (nhi - nlo > 3650) // keep the cache bounded: follow the requested range instead of growing without end
        {
            nlo = lo - 90;
            nhi = hi + 90;
        }
        g_winLo = nlo;
        g_winHi = nhi;
        GoogleWake();
    }

    // ---- edits made in WinKlok while Google mode is active -----------------------------------------------------------------------
    static std::wstring GoogleSaveEvent(Event &ev, bool isNew)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        if (isNew)
            g_google.evs.push_back(ev);
        else if (Event *e = g_google.FindEv(ev.cal, ev.id))
            *e = ev;
        else
            return L"The event no longer exists.";
        bool pendingInsert = false;
        for (auto &o : g_ops)
            if (o.type == 'i' && o.calId == ev.cal && o.evId == ev.id)
                pendingInsert = true;
        QueueOp(isNew || pendingInsert ? 'i' : 'u', ev.cal, ev.id);
        SaveGoogle();
        SaveOps();
        GoogleWake();
        return L"";
    }
    static std::wstring GoogleDeleteEvent(const std::wstring &calId, const std::wstring &evId)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        bool wasPendingInsert = false;
        for (auto &o : g_ops)
            if (o.calId == calId && o.evId == evId && o.type == 'i')
                wasPendingInsert = true;
        g_ops.erase(std::remove_if(g_ops.begin(), g_ops.end(), [&](const Op &o)
                                   { return o.calId == calId && o.evId == evId && (o.type == 'i' || o.type == 'u'); }),
                    g_ops.end());
        g_google.evs.erase(std::remove_if(g_google.evs.begin(), g_google.evs.end(), [&](const Event &e)
                                          { return e.cal == calId && e.id == evId; }),
                           g_google.evs.end());
        if (!wasPendingInsert)
            QueueOp('d', calId, evId);
        SaveGoogle();
        SaveOps();
        GoogleWake();
        return L"";
    }
    // Deletes a Google calendar (del) or removes all of its events. Locally at once, at Google through the queue.
    static std::wstring GoogleRemoveCalendar(const std::wstring &id, bool del)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        const Calendar *c = g_google.FindCal(id);
        if (!c || c->role != L"owner")
            return L"Only calendars you own can be changed here.";
        if (del && c->primary)
            return L"The primary calendar cannot be deleted.";
        g_ops.erase(std::remove_if(g_ops.begin(), g_ops.end(), [&](const Op &o)
                                   { return o.calId == id; }),
                    g_ops.end());
        g_google.evs.erase(std::remove_if(g_google.evs.begin(), g_google.evs.end(), [&](const Event &e)
                                          { return e.cal == id; }),
                           g_google.evs.end());
        if (del)
            g_google.cals.erase(std::remove_if(g_google.cals.begin(), g_google.cals.end(), [&](const Calendar &x)
                                               { return x.id == id; }),
                                g_google.cals.end());
        QueueOp(del ? 'x' : 'k', id, L"");
        SaveGoogle();
        SaveOps();
        ++g_version;
        GoogleWake();
        return L"";
    }
    static void GoogleSetCalColor(const std::wstring &calId, int)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        QueueOp('c', calId, L"");
        SaveOps();
        GoogleWake();
    }

    // ---- OAuth (installed app flow: system browser + PKCE + loopback listener) ---------------------------------------------------
    using SOCK = UINT_PTR;
    struct WkSockAddr
    {
        unsigned short family, port;
        unsigned addr;
        char zero[8];
    };
    struct WkPoll
    {
        SOCK fd;
        short events, revents;
    };
    struct Ws
    {
        HMODULE mod = nullptr; // the ws2_32 reference taken by LoadWs
        int(WINAPI *startup)(WORD, void *) = nullptr;
        int(WINAPI *cleanup)() = nullptr;
        SOCK(WINAPI *socket_)(int, int, int) = nullptr;
        int(WINAPI *bind_)(SOCK, const void *, int) = nullptr;
        int(WINAPI *listen_)(SOCK, int) = nullptr;
        SOCK(WINAPI *accept_)(SOCK, void *, int *) = nullptr;
        int(WINAPI *recv_)(SOCK, char *, int, int) = nullptr;
        int(WINAPI *send_)(SOCK, const char *, int, int) = nullptr;
        int(WINAPI *close_)(SOCK) = nullptr;
        int(WINAPI *getsockname_)(SOCK, void *, int *) = nullptr;
        int(WINAPI *poll)(WkPoll *, ULONG, int) = nullptr;
    };
    static bool LoadWs(Ws &w)
    {
        HMODULE m = LoadSys32(L"ws2_32.dll");
        if (!m)
            return false;
        w.mod = m;
#define WKW(f, n) w.f = (decltype(w.f))GetProcAddress(m, n)
        WKW(startup, "WSAStartup");
        WKW(cleanup, "WSACleanup");
        WKW(socket_, "socket");
        WKW(bind_, "bind");
        WKW(listen_, "listen");
        WKW(accept_, "accept");
        WKW(recv_, "recv");
        WKW(send_, "send");
        WKW(close_, "closesocket");
        WKW(getsockname_, "getsockname");
        WKW(poll, "WSAPoll");
#undef WKW
        return w.startup && w.cleanup && w.socket_ && w.bind_ && w.listen_ && w.accept_ && w.recv_ && w.send_ && w.close_ && w.getsockname_ && w.poll;
    }
    static std::string QueryParam(const std::string &q, const char *key)
    {
        for (const std::string &p : SplitS(q, '&'))
        {
            const size_t eq = p.find('=');
            if (eq != std::string::npos && p.substr(0, eq) == key)
            {
                std::string v, s = p.substr(eq + 1);
                for (size_t i = 0; i < s.size(); ++i)
                {
                    if (s[i] == '%' && i + 2 < s.size())
                    {
                        v += (char)strtol(s.substr(i + 1, 2).c_str(), nullptr, 16);
                        i += 2;
                    }
                    else
                        v += s[i] == '+' ? ' ' : s[i];
                }
                return v;
            }
        }
        return std::string();
    }

    static std::wstring ConnectAccount()
    {
        std::string cid, sec;
        {
            std::lock_guard<std::recursive_mutex> l(g_mu);
            cid = g_clientId;
            sec = g_clientSecret;
        }
        if (cid.empty() || sec.empty())
            return L"Enter and save your Client ID and Client Secret first.";
        Ws w;
        struct ModFree // gives ws2_32 back on every way out (declared first: it runs after WSACleanup)
        {
            Ws &w;
            ~ModFree()
            {
                if (w.mod)
                    FreeLibrary(w.mod);
            }
        } modFree{w};
        if (!LoadWs(w))
            return L"Network support is not available.";
        char wsa[512] = {};
        if (w.startup(0x0202, wsa) != 0)
            return L"Network support could not be started.";
        struct Cleanup
        {
            Ws &w;
            ~Cleanup() { w.cleanup(); }
        } cleanup{w};
        SOCK ls = w.socket_(2, 1, 6);
        if (ls == (SOCK)~0)
            return L"Could not open a local port for the sign-in.";
        struct Closer
        {
            Ws &w;
            SOCK s;
            ~Closer()
            {
                if (s != (SOCK)~0)
                    w.close_(s);
            }
        } lcl{w, ls};
        WkSockAddr sa{};
        sa.family = 2;
        sa.port = 0;
        sa.addr = 0x0100007F; // 127.0.0.1, network order on a little-endian CPU
        if (w.bind_(ls, &sa, sizeof(sa)) != 0 || w.listen_(ls, 4) != 0)
            return L"Could not listen on a local port for the sign-in.";
        int sl = sizeof(sa);
        if (w.getsockname_(ls, &sa, &sl) != 0)
            return L"Could not read the local port.";
        const unsigned port = (unsigned)(((sa.port & 0xFF) << 8) | (sa.port >> 8));
        const std::string redirect = "http://127.0.0.1:" + std::to_string(port);

        unsigned char rnd[48], dig[32];
        RandomBytes(rnd, 48);
        const std::string verifier = Base64Url(rnd, 48); // 64 characters
        Sha256((const unsigned char *)verifier.data(), verifier.size(), dig);
        const std::string challenge = Base64Url(dig, 32);
        RandomBytes(rnd, 16);
        const std::string state = Base64Url(rnd, 16);
        const std::string url = "https://accounts.google.com/o/oauth2/v2/auth?client_id=" + UrlEnc(cid) + "&redirect_uri=" + UrlEnc(redirect) + "&response_type=code&scope=" + UrlEnc(kScopes) + "&code_challenge=" + challenge + "&code_challenge_method=S256&state=" + state + "&access_type=offline&prompt=consent";
        SetGMsg(L"Waiting for you to approve access in your browser\u2026");
        Changed();
        ShellExecuteW(nullptr, L"open", FromUtf8(url).c_str(), nullptr, nullptr, SW_SHOWNORMAL);

        std::string code, error;
        const ULONGLONG deadline = GetTickCount64() + 5 * 60 * 1000;
        for (int conns = 0; conns < 12 && code.empty() && error.empty();)
        {
            if (g_stop.load())
                return L"Cancelled.";
            if (GetTickCount64() > deadline)
                return L"The sign-in timed out. Try connecting again.";
            WkPoll p{ls, 0x0100 /*POLLRDNORM*/, 0};
            if (w.poll(&p, 1, 250) <= 0 || !(p.revents & 0x0100))
                continue;
            SOCK cs = w.accept_(ls, nullptr, nullptr);
            if (cs == (SOCK)~0)
                continue;
            ++conns;
            std::string req;
            char buf[2048];
            for (int k = 0; k < 20 && req.find("\r\n\r\n") == std::string::npos && req.size() < 8192; ++k)
            {
                WkPoll cp{cs, 0x0100, 0};
                if (w.poll(&cp, 1, 500) <= 0)
                    break;
                const int n = w.recv_(cs, buf, sizeof buf, 0);
                if (n <= 0)
                    break;
                req.append(buf, (size_t)n);
            }
            std::string html = "<html><body style=\"font-family:Segoe UI,sans-serif;text-align:center;margin-top:15vh\"><h2>WinKlok</h2><p>You can close this tab and return to WinKlok.</p></body></html>";
            const size_t sp1 = req.find(' '), sp2 = req.find(' ', sp1 + 1);
            if (req.compare(0, 4, "GET ") == 0 && sp2 != std::string::npos)
            {
                const std::string target = req.substr(sp1 + 1, sp2 - sp1 - 1);
                const size_t qm = target.find('?');
                if (qm != std::string::npos)
                {
                    const std::string q = target.substr(qm + 1);
                    if (QueryParam(q, "state") == state)
                    {
                        code = QueryParam(q, "code");
                        error = QueryParam(q, "error");
                    }
                }
            }
            const std::string resp = "HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=utf-8\r\nConnection: close\r\nContent-Length: " + std::to_string(html.size()) + "\r\n\r\n" + html;
            w.send_(cs, resp.data(), (int)resp.size(), 0);
            w.close_(cs);
        }
        if (!error.empty())
            return error == "access_denied" ? L"Access was not granted." : L"Google returned an error: " + FromUtf8(error);
        if (code.empty())
            return L"No answer was received from the browser.";
        const std::string body = "code=" + UrlEnc(code) + "&client_id=" + UrlEnc(cid) + "&client_secret=" + UrlEnc(sec) + "&redirect_uri=" + UrlEnc(redirect) + "&grant_type=authorization_code&code_verifier=" + verifier;
        HttpResp r = Http(L"POST", L"https://oauth2.googleapis.com/token", body, L"Content-Type: application/x-www-form-urlencoded\r\n", 1 << 20);
        Json j;
        if (r.status == 0)
            return L"Could not reach Google to finish the sign-in.";
        if (r.status != 200 || !ParseJson(r.body, j) || j.Str_("access_token").empty() || j.Str_("refresh_token").empty())
        {
            const std::string e = j.t == Json::Obj ? j.Str_("error_description", j.Str_("error")) : std::string();
            return L"Google did not accept the credentials: " + FromUtf8(e) + L" Check the Client ID, the Client Secret and that the OAuth client type is \u201CDesktop app\u201D.";
        }
        Account a;
        a.refresh = j.Str_("refresh_token");
        a.access = j.Str_("access_token");
        const Json *ex = j.Get("expires_in");
        a.accessExp = td::WallMs() + (long long)(ex ? ex->n : 3600) * 1000;
        // the primary calendar's id is the account's e-mail address
        HttpResp cl = GApi(a, L"GET", kApi + L"/users/me/calendarList?maxResults=250&minAccessRole=reader");
        Json cj;
        std::wstring email;
        if (cl.status == 200 && ParseJson(cl.body, cj))
            if (const Json *its = cj.Get("items"))
                for (auto &i : its->a)
                    if (i.Bool_("primary"))
                        email = FromUtf8(i.Str_("id"));
        if (email.empty())
        {
            if (cl.status == 403)
                return L"Google Calendar API is not enabled for your Cloud project. Enable it, then connect again (see Help).";
            return L"Connected, but the account could not be identified (HTTP " + std::to_wstring(cl.status) + L").";
        }
        a.email = email;
        {
            std::lock_guard<std::recursive_mutex> l(g_mu);
            bool found = false;
            for (auto &x : g_accts)
                if (x.email == email)
                {
                    x = a;
                    found = true;
                }
            if (!found)
                g_accts.push_back(a);
            SaveAuth();
        }
        g_forcePull = true;
        GoogleWake();
        return L"Connected " + email + L". Switch to Google Calendar mode to see its events.";
    }
    static void ConnectAsync()
    {
        if (!StartJob(L"Connecting\u2026", []()
                      { const std::wstring m = ConnectAccount(); SetGMsg(m); }))
            SetGMsg(L"Another task is still running. Try again in a moment.");
    }
    static void SaveCredentials(const std::wstring &id, const std::wstring &secret)
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        const std::string nid = ToUtf8(TrimW(id));
        const std::string nsec = ToUtf8(TrimW(secret));
        if (!nid.empty() && nid != g_clientId)
        {
            for (auto &a : g_accts) // tokens belong to the old client: they cannot be refreshed with another one
                a.needsReauth = true;
            g_clientId = nid; // an empty box keeps what is saved
        }
        if (!nsec.empty())
            g_clientSecret = nsec;
        SaveAuth();
        GoogleWake();
    }
    // False (nothing done) while an import or another job runs: the token is revoked by a job of its own.
    static bool Disconnect(const std::wstring &email)
    {
        if (JobRunning())
            return false;
        std::string rt;
        {
            std::lock_guard<std::recursive_mutex> l(g_mu);
            // The sync thread may be outside the UI job slot. Do not race its account snapshot or file writes.
            if (g_syncing.load())
                return false;
            for (auto &a : g_accts)
                if (a.email == email)
                    rt = a.refresh;
            g_accts.erase(std::remove_if(g_accts.begin(), g_accts.end(), [&](const Account &a)
                                         { return a.email == email; }),
                          g_accts.end());
            // Google data of that account leaves the cache; pending changes for it are dropped with it
            g_google.cals.erase(std::remove_if(g_google.cals.begin(), g_google.cals.end(), [&](const Calendar &c)
                                               { return c.acct == email; }),
                                g_google.cals.end());
            g_google.evs.erase(std::remove_if(g_google.evs.begin(), g_google.evs.end(), [&](const Event &e)
                                              { std::wstring a, g; return SplitKey(e.cal, a, g) && a == email; }),
                               g_google.evs.end());
            g_ops.erase(std::remove_if(g_ops.begin(), g_ops.end(), [&](const Op &o)
                                       { std::wstring a, g; return SplitKey(o.calId, a, g) && a == email; }),
                        g_ops.end());
            if (g_accts.empty() && g_mode.load() == 1)
            {
                g_mode = 0;
                Wh_SetIntValue(L"calMode", 0);
            }
            SaveAuth();
            SaveGoogle();
            SaveOps();
            // the previous copies still hold the removed account's token, calendars and events
            if (!DataDir().empty())
            {
                DeleteFileW((AuthPath() + L".bak").c_str());
                DeleteFileW((GooglePath() + L".bak").c_str());
                DeleteFileW((OpsPath() + L".bak").c_str());
            }
            ++g_version;
        }
        if (!rt.empty()) // revoke the token with Google (best effort, in the background)
            StartJob(L"Disconnecting\u2026", [rt]()
                     { Http(L"POST", L"https://oauth2.googleapis.com/revoke", "token=" + UrlEnc(rt), L"Content-Type: application/x-www-form-urlencoded\r\n", 1 << 16); });
        return true;
    }
    static bool HasAccounts()
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        return !g_accts.empty();
    }
    // Switching modes only changes which data is shown. Neither data set is touched.
    static std::wstring SetMode(int mode)
    {
        if (mode == 1)
        {
            std::lock_guard<std::recursive_mutex> l(g_mu);
            if (g_accts.empty())
                return L"Connect a Google account first.";
        }
        g_mode = mode == 1 ? 1 : 0;
        Wh_SetIntValue(L"calMode", g_mode.load());
        ++g_version;
        if (mode == 1)
        {
            g_forcePull = true;
            GoogleWake();
        }
        return L"";
    }

    static std::vector<std::wstring> AccountEmails()
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        std::vector<std::wstring> v;
        for (auto &a : g_accts)
            v.push_back(a.email);
        return v;
    }
    static bool HasClientId()
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        return !g_clientId.empty();
    }
    static bool HasSecret()
    {
        std::lock_guard<std::recursive_mutex> l(g_mu);
        return !g_clientSecret.empty();
    }

    // ---- lifecycle ----------------------------------------------------------------------------------------------------------------
    static void Init()
    {
        InstallTimeHooks();
        g_stop = false;
        g_wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        LoadAll();
        LoadAuth();
        LoadOps();
        const long long today = LocalDayOf(td::WallMs());
        g_winLo = today - 200;
        g_winHi = today + 400;
        if (g_wake)
            g_syncThread = CreateThread(nullptr, 0, SyncThread, nullptr, 0, nullptr);
    }
    static void Shutdown()
    {
        g_stop = true;
        AbortAllHttp();
        if (g_wake)
            SetEvent(g_wake);
        JoinJob();
        if (g_syncThread)
        {
            WaitForSingleObject(g_syncThread, INFINITE);
            CloseHandle(g_syncThread);
            g_syncThread = nullptr;
        }
        if (g_wake)
        {
            CloseHandle(g_wake);
            g_wake = nullptr;
        }
        ZoneShutdown(); // every calendar thread is gone: give back icu.dll and crypt32.dll
        FreeCrypt32();
    }
} // namespace cal

// ============================================================================
//  PANEL PAGES + ALERT WINDOWS
//  PanelWindow owns content sizing/scrolling/transitions; engine state is in td::.
// ============================================================================
namespace ui
{

    enum Ids
    {
        ID_TAB = 1,
        ID_CAL_PREV,
        ID_CAL_NEXT,
        ID_CAL_HDR,
        ID_CAL_CELL,
        ID_CAL_TODAY,
        ID_CAL_SYNC,
        ID_SW_TOGGLE,
        ID_SW_LAP,
        ID_SW_RESET,
        ID_TM_STEP,
        ID_TM_START,
        ID_TM_PRESET,
        ID_TM_SAVEPRESET,
        ID_TM_TOGGLE,
        ID_TM_CANCEL,
        ID_TM_PRESET_DELETE,
        ID_AL_ADD,
        ID_AL_ROW,
        ID_AL_TOGGLE,
        ID_AL_DEL,
        ID_AL_STEP,
        ID_AL_DAY,
        ID_AL_SNOOZE,
        ID_AL_SAVE,
        ID_AL_CANCEL,
        ID_AL_PM,
        ID_AL_SOUND,
        ID_AL_SOUND_PLAY,
        ID_NOTE_ADD,
        ID_NOTE_OPEN,
        ID_NOTE_DEL,
        ID_NOTE_BACK,
        ID_NOTE_EDIT,
        ID_NOTE_ZOOM,
        ID_ST_BELL,
        ID_ST_PREVIEW,
        ID_ST_LAYOUT,
        ID_ST_FORMAT,
        ID_ST_ACRYLIC,
        ID_ST_TSOUND,
        ID_ST_TSOUND_PLAY,
        ID_ST_ASOUND,
        ID_ST_ASOUND_PLAY,
        ID_ST_SYNC,
        ID_ABOUT_TOGGLE,
        ID_ABOUT_WINDHAWK,
        ID_ABOUT_GITHUB,
        ID_NOTE_COPY,
        ID_NOTE_LINK,
        ID_ALERT_DISMISS,
        ID_ALERT_SNOOZE,
        ID_ABOUT_ISSUES,
        ID_ST_TAB,
        ID_ST_NOTIFMODE,
        ID_TD_ADD,
        ID_TD_CHECK,
        ID_TD_PLUS,
        ID_TD_TRASH,
        ID_TD_EDIT,
        ID_TD_DEL,
        ID_TD_FILTER,
        ID_TD_CLEARDONE,
        ID_TD_ROW,
        ID_NF_CLEARALL,
        ID_NF_SETTINGS,
        ID_NF_DND,
        ID_NF_GROUP_CLEAR,
        ID_NF_GROUP_MORE,
        ID_NF_DISMISS,
        ID_NF_OPEN,
        ID_NF_OPENWIN,
        ID_STACK_TOGGLE,
        ID_EV_BACK,
        ID_EV_ADD,
        ID_EV_ROW,
        ID_EV_SAVE,
        ID_EV_CANCEL,
        ID_EV_DELETE,
        ID_EV_ALLDAY,
        ID_EV_COLOR,
        ID_EV_CAL,
        ID_EV_REPEAT,
        ID_EV_SCOPE,
        ID_ST_CALSET,
        ID_CS_BACK,
        ID_CS_MODE,
        ID_CS_ALLON,
        ID_CS_ALLOFF,
        ID_CS_VIS,
        ID_CS_ROW,
        ID_CS_COLOR,
        ID_CS_RENAME,
        ID_CS_REPEAT,
        ID_CS_DELETE,
        ID_CS_CLEAR,
        ID_CS_EXPORT,
        ID_CS_REFRESH,
        ID_CS_NEW,
        ID_CS_NEWADD,
        ID_CS_IMPORT,
        ID_CS_URLIMPORT,
        ID_CS_SAVECRED,
        ID_CS_CONNECT,
        ID_CS_DISC,
        ID_CS_SYNC,
        ID_CS_HELP,
        ID_CS_LINK,
        ID_ST_BELLSIDE,
        ID_ST_POSX,
        ID_ST_WEEKS,
        ID_ST_GENSET,
        ID_ST_NOTSET,
        ID_CAL_NEW,
        ID_ST_SECS,
        ID_ST_BACKUP,
        ID_ST_RESTORE,
        ID_ALERT_ADD,
        ID_NOTE_SEARCH,
        ID_NOTE_EXPORT
    };
    enum EditSlot
    {
        E_TNAME,
        E_TH,
        E_TM,
        E_TS,
        E_AH,
        E_AM,
        E_ALABEL,
        E_NTITLE,
        E_NBODY,
        E_TODO,
        E_EV_TITLE,
        E_EV_SD,
        E_EV_ST,
        E_EV_ED,
        E_EV_ET,
        E_EV_LOC,
        E_EV_DESC,
        E_CS_NAME,
        E_CS_NEW,
        E_CS_URL,
        E_CS_CID,
        E_CS_SEC,
        E_NSEARCH,
        E_COUNT
    };

    // Layout grid (DIPs): 16 outer margin, 8 gap between cards, 14 inner card padding.
    static const float kPanelW = 372.f;
    static const float kCalRow = 44.f;       // height of one week row in the month grid
    static const float kCalClockRowH = 22.f; // one Windows-style secondary-clock row
    // Calendar month grid: a narrow week-number column, then seven equal day cells, inside the 16 px side margins.
    static const float kCalWeekX = 16.f, kCalWeekW = 32.f, kCalGridX = 48.f, kCalCell = 44.f;
    static const float kPanelH = 488.f;                                                             // calendar: the page fills it (see CalLay), with or without the seconds clock
    static const float kTabH = 46.f, kCollapsedH = 46.f;                                            // kCollapsedH: the slim strip the WinKlok panel folds into beside the notifications
    static const float kTodoDropH = 46.f, kTodoRow = 40.f, kTodoPitch = 44.f, kTodoSectionH = 34.f; // tasks geometry
    static const float kLapRegionTop = 258.f, kLapTop = 292.f, kLapRow = 36.f;
    // Tab ids are stable (they key the code and the saved "visible tabs" mask); kTabOrder is the order they are shown in.
    enum TabId
    {
        TAB_CAL = 0,
        TAB_SW,
        TAB_TIMER,
        TAB_ALARM,
        TAB_NOTES,
        TAB_SETTINGS,
        TAB_TODO
    };
    static const int kTabs = td::kTabCount;
    static const wchar_t *const kTabNames[kTabs] = {L"Calendar", L"Stopwatch", L"Timer", L"Alarm", L"Notes", L"Settings", L"Tasks"};
    static int kTabOrder[kTabs] = {TAB_CAL, TAB_SW, TAB_TIMER, TAB_ALARM, TAB_TODO, TAB_NOTES, TAB_SETTINGS};
    // The order is kept as one int, 3 bits per position. Settings always stays last.
    static void LoadTabOrder()
    {
        const int v = Wh_GetIntValue(L"tabOrder", -1);
        if (v < 0)
            return;
        int ord[kTabs], seen = 0;
        for (int n = 0; n < kTabs; ++n)
        {
            ord[n] = (v >> (3 * n)) & 7;
            if (ord[n] >= kTabs || ((seen >> ord[n]) & 1))
                return;
            seen |= 1 << ord[n];
        }
        if (ord[kTabs - 1] == TAB_SETTINGS)
            memcpy(kTabOrder, ord, sizeof(ord));
    }
    static void SaveTabOrder()
    {
        int v = 0;
        for (int n = 0; n < kTabs; ++n)
            v |= kTabOrder[n] << (3 * n);
        Wh_SetIntValue(L"tabOrder", v);
    }
    // Without the week column the seven columns widen evenly across the panel (16 px margins) instead of floating in the middle.
    static float CalGridX() { return td::g_set.showWeeks.load() ? kCalGridX : 18.f; }
    static float CalCell() { return td::g_set.showWeeks.load() ? kCalCell : 48.f; }
    static bool TabVisible(int id) { return id >= 0 && id < kTabs && ((td::g_set.tabMask.load() >> id) & 1) != 0; }
    static const float kTabAnimMs = 260.f;
    static const float kGlideMs = 80.f; // scroll glide time constant (mouse wheel, touch, keyboard)
    static const float kWheelPx = 56.f; // pixels per 120-unit wheel notch
    static const float kSlideOpenMs = 250.f, kSlideCloseMs = 210.f;
    static const float kAboutMs = 220.f; // About card expand / collapse

    static bool IsShellFlyoutWindow(HWND fg)
    {
        if (!fg)
            return true;
        DWORD pid = 0;
        GetWindowThreadProcessId(fg, &pid);
        if (!pid)
            return true;
        HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (!h)
            return false;
        wchar_t p[MAX_PATH] = {};
        DWORD n = MAX_PATH;
        bool r = false;
        if (QueryFullProcessImageNameW(h, 0, p, &n))
            r = tb::ContainsNoCase(p, L"ShellExperienceHost.exe") || tb::ContainsNoCase(p, L"ShellHost.exe");
        CloseHandle(h);
        return r;
    }

    static std::wstring Two(int v) { return td::Fmt(L"%02d", v); }

    // ---------------------------------------------------------------------------------------------
    //  CLIPBOARD HTML -> MARKDOWN
    //  Browsers and chat apps put rich HTML on the clipboard next to the plain text. The plain text of a copied
    //  table, quote or code block has lost its structure; the HTML still has it. Pasting into a note converts
    //  that HTML into the Markdown the preview understands (headings, lists, tables, quotes, code, links, maths).
    // ---------------------------------------------------------------------------------------------
    namespace htmlmd
    {
        struct HNode
        {
            std::wstring tag, text;
            std::vector<std::pair<std::wstring, std::wstring>> attrs;
            std::vector<int> kids;
            int parent = -1;
            bool isText = false;
        };

        static std::wstring Lower(std::wstring s)
        {
            for (auto &c : s)
                c = (wchar_t)towlower(c);
            return s;
        }
        static bool IsWs(wchar_t c) { return c == L' ' || c == L'\t' || c == L'\n' || c == L'\r' || c == 0xA0 || c == 0x200B; }
        static std::wstring Trim(const std::wstring &s)
        {
            size_t a = 0, b = s.size();
            while (a < b && IsWs(s[a]))
                ++a;
            while (b > a && IsWs(s[b - 1]))
                --b;
            return s.substr(a, b - a);
        }

        static std::wstring DecodeEntities(const std::wstring &s)
        {
            if (s.find(L'&') == std::wstring::npos)
                return s;
            static const struct
            {
                const wchar_t *n;
                wchar_t c;
            } kNamed[] = {{L"amp", L'&'}, {L"lt", L'<'}, {L"gt", L'>'}, {L"quot", L'"'}, {L"apos", L'\''}, {L"nbsp", L' '}, {L"ndash", 0x2013}, {L"mdash", 0x2014}, {L"hellip", 0x2026}, {L"lsquo", 0x2018}, {L"rsquo", 0x2019}, {L"ldquo", 0x201C}, {L"rdquo", 0x201D}, {L"times", 0xD7}, {L"middot", 0xB7}, {L"bull", 0x2022}, {L"copy", 0xA9}, {L"reg", 0xAE}, {L"deg", 0xB0}, {L"plusmn", 0xB1}, {L"rarr", 0x2192}, {L"larr", 0x2190}};
            std::wstring o;
            o.reserve(s.size());
            for (size_t i = 0; i < s.size(); ++i)
            {
                if (s[i] != L'&')
                {
                    o += s[i];
                    continue;
                }
                const size_t semi = s.find(L';', i + 1);
                if (semi == std::wstring::npos || semi - i > 10)
                {
                    o += s[i];
                    continue;
                }
                const std::wstring ent = s.substr(i + 1, semi - i - 1);
                unsigned long cp = 0;
                bool ok = false;
                if (!ent.empty() && ent[0] == L'#')
                {
                    wchar_t *e = nullptr;
                    cp = (ent.size() > 1 && (ent[1] == L'x' || ent[1] == L'X')) ? wcstoul(ent.c_str() + 2, &e, 16) : wcstoul(ent.c_str() + 1, &e, 10);
                    ok = e && *e == 0 && cp > 0 && cp < 0x110000;
                }
                else
                    for (auto &k : kNamed)
                        if (ent == k.n)
                        {
                            cp = k.c;
                            ok = true;
                            break;
                        }
                if (!ok)
                {
                    o += s[i];
                    continue;
                }
                if (cp >= 0x10000)
                { // surrogate pair
                    cp -= 0x10000;
                    o += (wchar_t)(0xD800 + (cp >> 10));
                    o += (wchar_t)(0xDC00 + (cp & 0x3FF));
                }
                else
                    o += (wchar_t)cp;
                i = semi;
            }
            return o;
        }

        static bool IsVoid(const std::wstring &t)
        {
            static const wchar_t *const v[] = {L"br", L"hr", L"img", L"meta", L"link", L"input", L"wbr", L"col", L"source", L"area", L"base", L"embed", L"param", L"track"};
            for (auto *x : v)
                if (t == x)
                    return true;
            return false;
        }

        struct Converter
        {
            std::vector<HNode> N;
            static const size_t kMaxNodes = 80000;

            const std::wstring *Attr(int id, const wchar_t *name) const
            {
                for (auto &a : N[id].attrs)
                    if (a.first == name)
                        return &a.second;
                return nullptr;
            }
            bool HasClass(int id, const wchar_t *cls) const
            {
                const std::wstring *c = Attr(id, L"class");
                if (!c)
                    return false;
                const std::wstring padded = L" " + *c + L" ";
                return padded.find(std::wstring(L" ") + cls + L" ") != std::wstring::npos;
            }

            int NewNode(int parent)
            {
                N.emplace_back();
                N.back().parent = parent;
                const int id = (int)N.size() - 1;
                if (parent >= 0)
                    N[parent].kids.push_back(id);
                return id;
            }

            void Parse(const std::wstring &h)
            {
                N.clear();
                N.reserve(2048);
                NewNode(-1); // root
                std::vector<int> st{0};
                const size_t n = h.size();
                size_t i = 0;
                while (i < n && N.size() < kMaxNodes)
                {
                    if (h[i] == L'<')
                    {
                        if (h.compare(i, 4, L"<!--") == 0)
                        {
                            const size_t e = h.find(L"-->", i + 4);
                            i = e == std::wstring::npos ? n : e + 3;
                            continue;
                        }
                        if (i + 1 < n && (h[i + 1] == L'!' || h[i + 1] == L'?'))
                        {
                            const size_t e = h.find(L'>', i);
                            i = e == std::wstring::npos ? n : e + 1;
                            continue;
                        }
                        if (i + 1 < n && h[i + 1] == L'/')
                        {
                            size_t j = i + 2, k = j;
                            while (k < n && h[k] != L'>' && !IsWs(h[k]))
                                ++k;
                            const std::wstring name = Lower(h.substr(j, k - j));
                            const size_t e = h.find(L'>', k);
                            i = e == std::wstring::npos ? n : e + 1;
                            for (size_t d = st.size(); d-- > 1;)
                                if (N[st[d]].tag == name)
                                {
                                    st.resize(d);
                                    break;
                                }
                            continue;
                        }
                        if (i + 1 < n && iswalpha(h[i + 1]))
                        {
                            size_t k = i + 1;
                            while (k < n && !IsWs(h[k]) && h[k] != L'>' && h[k] != L'/')
                                ++k;
                            const int id = NewNode(st.back());
                            N[id].tag = Lower(h.substr(i + 1, k - i - 1));
                            bool selfClose = false;
                            while (k < n && h[k] != L'>')
                            {
                                if (IsWs(h[k]))
                                {
                                    ++k;
                                    continue;
                                }
                                if (h[k] == L'/')
                                {
                                    selfClose = true;
                                    ++k;
                                    continue;
                                }
                                selfClose = false;
                                size_t ns = k;
                                while (k < n && !IsWs(h[k]) && h[k] != L'=' && h[k] != L'>' && h[k] != L'/')
                                    ++k;
                                std::wstring an = Lower(h.substr(ns, k - ns)), av;
                                while (k < n && IsWs(h[k]))
                                    ++k;
                                if (k < n && h[k] == L'=')
                                {
                                    ++k;
                                    while (k < n && IsWs(h[k]))
                                        ++k;
                                    if (k < n && (h[k] == L'"' || h[k] == L'\''))
                                    {
                                        const wchar_t q = h[k++];
                                        const size_t vs = k;
                                        while (k < n && h[k] != q)
                                            ++k;
                                        av = h.substr(vs, k - vs);
                                        if (k < n)
                                            ++k;
                                    }
                                    else
                                    {
                                        const size_t vs = k;
                                        while (k < n && !IsWs(h[k]) && h[k] != L'>')
                                            ++k;
                                        av = h.substr(vs, k - vs);
                                    }
                                }
                                if (!an.empty())
                                    N[id].attrs.emplace_back(an, DecodeEntities(av));
                            }
                            i = k < n ? k + 1 : n;
                            const std::wstring tag = N[id].tag;
                            if (tag == L"script" || tag == L"style")
                            { // raw text element: keep the body (maths scripts need it) and skip past it
                                const size_t e = Lower(h.substr(i, std::min<size_t>(n - i, 200000))).find(L"</" + tag);
                                const size_t end = e == std::wstring::npos ? n : i + e;
                                const int t = NewNode(id);
                                N[t].isText = true;
                                N[t].text = h.substr(i, end - i);
                                const size_t gt = h.find(L'>', end);
                                i = gt == std::wstring::npos ? n : gt + 1;
                                continue;
                            }
                            if (!selfClose && !IsVoid(tag))
                            {
                                if (tag == L"li" && N[st.back()].tag == L"li")
                                    st.pop_back();
                                if ((tag == L"td" || tag == L"th") && (N[st.back()].tag == L"td" || N[st.back()].tag == L"th"))
                                    st.pop_back();
                                if (st.size() < 256)
                                    st.push_back(NewNodeReparent(id, st));
                            }
                            continue;
                        }
                    }
                    size_t e = h.find(L'<', i + 1);
                    if (e == std::wstring::npos)
                        e = n;
                    const int t = NewNode(st.back());
                    N[t].isText = true;
                    N[t].text = DecodeEntities(h.substr(i, e - i));
                    i = e;
                }
            }
            // The element node was created with the stack top as parent before an implicit close adjusted the
            // stack; re-attach it under the (possibly new) top so nesting stays correct.
            int NewNodeReparent(int id, const std::vector<int> &st)
            {
                const int want = st.back();
                if (N[id].parent != want)
                {
                    auto &old = N[N[id].parent].kids;
                    old.erase(std::remove(old.begin(), old.end(), id), old.end());
                    N[id].parent = want;
                    N[want].kids.push_back(id);
                }
                return id;
            }

            static bool Skipped(const std::wstring &t)
            {
                return t == L"script" || t == L"style" || t == L"head" || t == L"svg" || t == L"button" || t == L"noscript" || t == L"template" ||
                       t == L"iframe" || t == L"canvas" || t == L"title" || t == L"select" || t == L"mrow-skip";
            }

            std::wstring RawText(int id) const
            {
                const HNode &n = N[id];
                if (n.isText)
                    return n.text;
                if (n.tag == L"br")
                    return L"\n";
                if (Skipped(n.tag))
                    return L"";
                std::wstring o;
                for (int k : n.kids)
                    o += RawText(k);
                return o;
            }

            int FindTag(int id, const wchar_t *tag, int depth = 0) const
            {
                if (depth > 12)
                    return -1;
                for (int k : N[id].kids)
                {
                    if (!N[k].isText && N[k].tag == tag)
                        return k;
                    const int r = FindTag(k, tag, depth + 1);
                    if (r >= 0)
                        return r;
                }
                return -1;
            }
            int FindAnnotation(int id, int depth = 0) const
            {
                if (depth > 14)
                    return -1;
                for (int k : N[id].kids)
                {
                    if (N[k].isText)
                        continue;
                    if (N[k].tag == L"annotation")
                    {
                        const std::wstring *enc = Attr(k, L"encoding");
                        if (!enc || enc->find(L"tex") != std::wstring::npos)
                            return k;
                    }
                    const int r = FindAnnotation(k, depth + 1);
                    if (r >= 0)
                        return r;
                }
                return -1;
            }

            static std::wstring Math(const std::wstring &tex, bool display)
            {
                std::wstring t = Trim(tex);
                if (t.empty())
                    return L"";
                if (!display) // the inline parser looks for the closing $ on the same line
                    for (wchar_t &ch : t)
                        if (ch == L'\n' || ch == L'\r')
                            ch = L' ';
                return display ? L"\n\n$$\n" + t + L"\n$$\n\n" : L"$" + t + L"$";
            }

            static std::wstring Fence(const std::wstring &code, const std::wstring &lang)
            {
                std::wstring c = code;
                while (!c.empty() && (c.back() == L'\n' || c.back() == L'\r'))
                    c.pop_back();
                size_t s0 = 0;
                while (s0 < c.size() && (c[s0] == L'\n' || c[s0] == L'\r'))
                    ++s0;
                c = c.substr(s0);
                std::wstring f = L"```";
                if (c.find(L"```") != std::wstring::npos)
                    f = L"````";
                return L"\n\n" + f + lang + L"\n" + c + L"\n" + f + L"\n\n";
            }

            static std::wstring Collapse(std::wstring s) // 3+ newlines -> 2, trailing blanks off lines
            {
                std::wstring o;
                o.reserve(s.size());
                int nl = 0;
                for (size_t i = 0; i < s.size(); ++i)
                {
                    wchar_t c = s[i];
                    if (c == L'\r')
                        continue;
                    if (c == L'\n')
                    {
                        while (!o.empty() && o.back() == L' ')
                            o.pop_back();
                        if (++nl > 2)
                            continue;
                    }
                    else
                        nl = 0;
                    o += c;
                }
                return o;
            }

            static std::wstring Indent(const std::wstring &s, const std::wstring &first, const std::wstring &rest)
            {
                std::wstring o = first;
                bool firstLine = true;
                for (size_t i = 0; i <= s.size();)
                {
                    size_t e = s.find(L'\n', i);
                    if (e == std::wstring::npos)
                        e = s.size();
                    const std::wstring line = s.substr(i, e - i);
                    if (!firstLine)
                    {
                        o += L'\n';
                        if (!line.empty())
                            o += rest;
                    }
                    o += line;
                    firstLine = false;
                    i = e + 1;
                }
                return o;
            }

            std::wstring Children(int id, bool pre, bool inLi, int depth)
            {
                std::wstring out;
                if (depth > 120)
                    return out;
                for (int k : N[id].kids)
                {
                    const HNode &c = N[k];
                    if (c.isText)
                    {
                        if (pre)
                        {
                            out += c.text;
                            continue;
                        }
                        std::wstring t;
                        bool lastSpace = out.empty() || out.back() == L'\n' || out.back() == L' ';
                        for (wchar_t ch : c.text)
                        {
                            if (IsWs(ch))
                            {
                                if (!lastSpace)
                                    t += L' ';
                                lastSpace = true;
                            }
                            else
                            {
                                t += ch;
                                lastSpace = false;
                            }
                        }
                        out += t;
                    }
                    else
                        out += Node(k, pre, inLi, depth + 1);
                }
                return out;
            }

            std::wstring Wrap(int id, const wchar_t *mark, bool pre, bool inLi, int depth)
            {
                const std::wstring inner = Children(id, pre, inLi, depth);
                const std::wstring core = Trim(inner);
                if (core.empty())
                    return inner;
                return (IsWs(inner.front()) ? L" " : L"") + std::wstring(mark) + core + mark + (IsWs(inner.back()) ? L" " : L"");
            }

            std::wstring Node(int id, bool pre, bool inLi, int depth)
            {
                const HNode &n = N[id];
                const std::wstring &t = n.tag;
                if (Skipped(t))
                {
                    if (t == L"script")
                    { // MathJax: <script type="math/tex[; mode=display]">
                        const std::wstring *ty = Attr(id, L"type");
                        if (ty && ty->find(L"math/tex") != std::wstring::npos)
                            return Math(RawText(id), ty->find(L"display") != std::wstring::npos);
                    }
                    return L"";
                }
                if (const std::wstring *dm = Attr(id, L"data-math")) // Gemini
                    return Math(*dm, t == L"math-block" || HasClass(id, L"math-block") || HasClass(id, L"display"));
                if (HasClass(id, L"katex-display") || HasClass(id, L"katex") || HasClass(id, L"MathJax_Display"))
                {
                    const int a = FindAnnotation(id);
                    if (a >= 0)
                        return Math(RawText(a), HasClass(id, L"katex-display"));
                    if (HasClass(id, L"katex-display") || HasClass(id, L"katex"))
                        return L""; // a KaTeX span without TeX source: drop the duplicated visual text
                }
                if (t == L"math" || t == L"mjx-container")
                {
                    const int a = FindAnnotation(id);
                    return a >= 0 ? Math(RawText(a), false) : Trim(RawText(id));
                }
                if (t == L"br")
                    return pre ? L"\n" : L"  \n";
                if (t == L"hr")
                    return L"\n\n---\n\n";
                if (t == L"img")
                {
                    const std::wstring *alt = Attr(id, L"alt");
                    return alt ? *alt : L"";
                }
                if (t.size() == 2 && t[0] == L'h' && t[1] >= L'1' && t[1] <= L'6')
                {
                    const std::wstring inner = Trim(Collapse(Children(id, false, false, depth)));
                    if (inner.empty())
                        return L"";
                    return L"\n\n" + std::wstring((size_t)(t[1] - L'0'), L'#') + L" " + inner + L"\n\n";
                }
                if (t == L"strong" || t == L"b")
                    return Wrap(id, L"**", pre, inLi, depth);
                if (t == L"em" || t == L"i")
                    return Wrap(id, L"*", pre, inLi, depth);
                if (t == L"del" || t == L"s" || t == L"strike")
                    return Wrap(id, L"~~", pre, inLi, depth);
                if (t == L"pre")
                {
                    const int code = FindTag(id, L"code");
                    const int src = code >= 0 ? code : id;
                    std::wstring lang;
                    for (int cand : {code, id})
                    {
                        if (cand < 0 || !Attr(cand, L"class"))
                            continue;
                        const std::wstring &cls = *Attr(cand, L"class");
                        size_t p = cls.find(L"language-");
                        const size_t skip = 9;
                        if (p == std::wstring::npos)
                        {
                            p = cls.find(L"lang-");
                            if (p == std::wstring::npos)
                                continue;
                            size_t e = p + 5;
                            while (e < cls.size() && !IsWs(cls[e]))
                                ++e;
                            lang = cls.substr(p + 5, e - p - 5);
                        }
                        else
                        {
                            size_t e = p + skip;
                            while (e < cls.size() && !IsWs(cls[e]))
                                ++e;
                            lang = cls.substr(p + skip, e - p - skip);
                        }
                        break;
                    }
                    return Fence(RawText(src), lang);
                }
                if (t == L"code")
                {
                    const std::wstring raw = RawText(id);
                    if (raw.find(L'\n') != std::wstring::npos)
                        return Fence(raw, L"");
                    const std::wstring core = Trim(raw);
                    if (core.empty())
                        return L"";
                    const std::wstring tick = core.find(L'`') != std::wstring::npos ? L"``" : L"`";
                    return tick + (core.front() == L'`' || core.back() == L'`' ? L" " + core + L" " : core) + tick;
                }
                if (t == L"a")
                {
                    const std::wstring text = Trim(Collapse(Children(id, false, inLi, depth)));
                    const std::wstring *href = Attr(id, L"href");
                    if (!href || text.empty() || (href->compare(0, 4, L"http") != 0 && href->compare(0, 7, L"mailto:") != 0) || text == *href)
                        return text;
                    return L"[" + text + L"](" + *href + L")";
                }
                if (t == L"blockquote")
                {
                    const std::wstring inner = Trim(Collapse(Children(id, false, false, depth)));
                    if (inner.empty())
                        return L"";
                    std::wstring o;
                    for (size_t i = 0; i <= inner.size();)
                    {
                        size_t e = inner.find(L'\n', i);
                        if (e == std::wstring::npos)
                            e = inner.size();
                        o += e > i ? L"> " + inner.substr(i, e - i) : std::wstring(L">");
                        o += L'\n';
                        i = e + 1;
                    }
                    return L"\n\n" + o + L"\n";
                }
                if (t == L"ul" || t == L"ol")
                {
                    const bool ordered = t == L"ol";
                    int num = 1;
                    if (const std::wstring *st = Attr(id, L"start"))
                        num = std::max(1, (int)wcstol(st->c_str(), nullptr, 10));
                    std::wstring items;
                    for (int k : n.kids)
                    {
                        if (N[k].isText || N[k].tag != L"li")
                            continue;
                        const std::wstring inner = Trim(Collapse(Children(k, false, true, depth)));
                        const std::wstring bullet = ordered ? std::to_wstring(num++) + L". " : std::wstring(L"- ");
                        items += Indent(inner, bullet, std::wstring(bullet.size(), L' ')) + L"\n";
                    }
                    if (items.empty())
                        return L"";
                    return inLi ? L"\n" + items : L"\n\n" + items + L"\n";
                }
                if (t == L"table")
                    return Table(id, depth);
                if (t == L"p" || t == L"section" || t == L"article" || t == L"figure" || t == L"details" || t == L"summary" || t == L"header" || t == L"footer")
                    return L"\n\n" + Children(id, pre, inLi, depth) + L"\n\n";
                if (t == L"div" || t == L"li" || t == L"tr" || t == L"dt" || t == L"dd" || t == L"main" || t == L"aside" || t == L"nav" || t == L"center")
                {
                    if (const std::wstring *style = Attr(id, L"style"))
                        if (style->find(L"white-space: pre") != std::wstring::npos || style->find(L"white-space:pre") != std::wstring::npos)
                            return L"\n" + Children(id, true, inLi, depth) + L"\n";
                    return L"\n" + Children(id, pre, inLi, depth) + L"\n";
                }
                return Children(id, pre, inLi, depth); // span, font, sup, sub, label, unknown elements: just the content
            }

            void CollectRows(int id, std::vector<std::vector<std::wstring>> &rows, int depth)
            {
                if (depth > 8)
                    return;
                for (int k : N[id].kids)
                {
                    if (N[k].isText)
                        continue;
                    if (N[k].tag == L"tr")
                    {
                        std::vector<std::wstring> cells;
                        for (int c : N[k].kids)
                        {
                            if (N[c].isText || (N[c].tag != L"td" && N[c].tag != L"th"))
                                continue;
                            std::wstring txt = Trim(Collapse(Children(c, false, true, depth)));
                            std::wstring flat;
                            // A bar inside $...$ stays a plain bar (the table splitter does not cut inside maths, and \| would
                            // turn |x| or P(A|B) into a double bar). A "$" opens maths only when a closing "$" follows.
                            bool inMath = false;
                            auto opensDollar = [&](size_t at)
                            {
                                if (at + 1 >= txt.size() || iswspace(txt[at + 1]) || txt[at + 1] == L'$')
                                    return false;
                                for (size_t e = at + 1; (e = txt.find(L'$', e)) != std::wstring::npos; ++e)
                                    if (!iswspace(txt[e - 1]) && txt[e - 1] != L'\\')
                                        return true;
                                return false;
                            };
                            for (size_t ci = 0; ci < txt.size(); ++ci)
                            {
                                const wchar_t ch = txt[ci];
                                if (ch == L'$' && (ci == 0 || txt[ci - 1] != L'\\'))
                                {
                                    if (inMath)
                                        inMath = false;
                                    else if (opensDollar(ci))
                                        inMath = true;
                                }
                                if (ch == L'\n')
                                    flat += L' ';
                                else if (ch == L'|' && !inMath)
                                    flat += L"\\|";
                                else
                                    flat += ch;
                            }
                            cells.push_back(flat);
                        }
                        if (!cells.empty())
                            rows.push_back(std::move(cells));
                    }
                    else if (N[k].tag == L"thead" || N[k].tag == L"tbody" || N[k].tag == L"tfoot")
                        CollectRows(k, rows, depth + 1);
                }
            }

            std::wstring Table(int id, int depth)
            {
                std::vector<std::vector<std::wstring>> rows;
                CollectRows(id, rows, depth);
                if (rows.empty())
                    return L"";
                size_t cols = 0;
                for (auto &r : rows)
                    cols = std::max(cols, r.size());
                std::wstring o = L"\n\n";
                auto line = [&](const std::vector<std::wstring> &r)
                {
                    o += L"|";
                    for (size_t c = 0; c < cols; ++c)
                        o += L" " + (c < r.size() ? r[c] : std::wstring()) + L" |";
                    o += L"\n";
                };
                line(rows[0]);
                o += L"|";
                for (size_t c = 0; c < cols; ++c)
                    o += L" --- |";
                o += L"\n";
                for (size_t r = 1; r < rows.size(); ++r)
                    line(rows[r]);
                return o + L"\n";
            }
        };

        // Windows "HTML Format" clipboard payload (UTF-8 with a header) -> Markdown. Empty string = nothing usable.
        static std::wstring FromClipboardHtml(const std::string &raw)
        {
            size_t s0 = 0, e0 = raw.size();
            auto readOff = [&](const char *key) -> long
            {
                const size_t p = raw.find(key);
                return p == std::string::npos ? -1 : atol(raw.c_str() + p + strlen(key));
            };
            const long fs = readOff("StartFragment:"), fe = readOff("EndFragment:");
            if (fs > 0 && fe > fs && (size_t)fe <= raw.size())
            {
                s0 = (size_t)fs;
                e0 = (size_t)fe;
            }
            else
            {
                const size_t a = raw.find("<!--StartFragment-->"), b = raw.find("<!--EndFragment-->");
                if (a != std::string::npos && b != std::string::npos && b > a)
                {
                    s0 = a + 20;
                    e0 = b;
                }
                else
                {
                    const size_t h = raw.find('<');
                    s0 = h == std::string::npos ? 0 : h;
                }
            }
            const std::string frag = raw.substr(s0, e0 - s0);
            if (frag.empty())
                return L"";
            const int wn = MultiByteToWideChar(CP_UTF8, 0, frag.data(), (int)frag.size(), nullptr, 0);
            if (wn <= 0)
                return L"";
            std::wstring w((size_t)wn, L'\0');
            MultiByteToWideChar(CP_UTF8, 0, frag.data(), (int)frag.size(), &w[0], wn);
            Converter cv;
            cv.Parse(w);
            std::wstring md = Trim(Converter::Collapse(cv.Children(0, false, false, 0)));
            return md;
        }

        // Plain text copied from a table (rows on lines, cells separated by tabs) -> a Markdown table.
        static std::wstring TabsToTable(const std::wstring &text)
        {
            std::vector<std::wstring> lines;
            size_t i = 0;
            while (i <= text.size())
            {
                size_t e = text.find(L'\n', i);
                if (e == std::wstring::npos)
                    e = text.size();
                std::wstring l = text.substr(i, e - i);
                while (!l.empty() && l.back() == L'\r')
                    l.pop_back();
                if (!l.empty() || e < text.size())
                    lines.push_back(l);
                i = e + 1;
            }
            while (!lines.empty() && lines.back().empty())
                lines.pop_back();
            if (lines.size() < 2)
                return L"";
            size_t cols = 0;
            std::vector<std::vector<std::wstring>> rows;
            for (auto &l : lines)
            {
                if (l.find(L'\t') == std::wstring::npos)
                    return L""; // every line must be a row
                std::vector<std::wstring> cells;
                size_t p = 0;
                for (;;)
                {
                    size_t q = l.find(L'\t', p);
                    cells.push_back(Trim(l.substr(p, q == std::wstring::npos ? std::wstring::npos : q - p)));
                    if (q == std::wstring::npos)
                        break;
                    p = q + 1;
                }
                cols = std::max(cols, cells.size());
                rows.push_back(std::move(cells));
            }
            std::wstring o;
            for (size_t r = 0; r < rows.size(); ++r)
            {
                o += L"|";
                for (size_t c = 0; c < cols; ++c)
                {
                    std::wstring cell = c < rows[r].size() ? rows[r][c] : std::wstring();
                    std::wstring esc;
                    for (wchar_t ch : cell)
                        esc += ch == L'|' ? std::wstring(L"\\|") : std::wstring(1, ch);
                    o += L" " + esc + L" |";
                }
                o += L"\n";
                if (r == 0)
                {
                    o += L"|";
                    for (size_t c = 0; c < cols; ++c)
                        o += L" --- |";
                    o += L"\n";
                }
            }
            return o;
        }

        // Reads the clipboard and returns Markdown if it carries structure worth converting.
        static bool ClipboardMarkdown(HWND owner, std::wstring &md)
        {
            static const UINT fmtHtml = RegisterClipboardFormatW(L"HTML Format");
            bool opened = false;
            for (int i = 0; i < 5 && !opened; ++i)
            {
                opened = OpenClipboard(owner) != FALSE;
                if (!opened)
                    Sleep(8);
            }
            if (!opened)
                return false;
            std::string html;
            std::wstring plain;
            constexpr size_t kMaxClipboardHtmlBytes = 8 * 1024 * 1024;
            constexpr size_t kMaxClipboardTextChars = 40000; // matches the note editor's EM_LIMITTEXT
            if (IsClipboardFormatAvailable(fmtHtml))
                if (HANDLE h = GetClipboardData(fmtHtml))
                    if (const char *p = (const char *)GlobalLock(h))
                    {
                        const size_t sz = GlobalSize(h);
                        if (sz > 0 && sz <= kMaxClipboardHtmlBytes)
                            html.assign(p, strnlen(p, sz));
                        GlobalUnlock(h);
                    }
            if (IsClipboardFormatAvailable(CF_UNICODETEXT))
                if (HANDLE h = GetClipboardData(CF_UNICODETEXT))
                    if (const wchar_t *p = (const wchar_t *)GlobalLock(h))
                    {
                        const size_t chars = std::min(GlobalSize(h) / sizeof(wchar_t), kMaxClipboardTextChars);
                        plain.assign(p, wcsnlen(p, chars));
                        GlobalUnlock(h);
                    }
            CloseClipboard();
            if (!html.empty())
            {
                md = FromClipboardHtml(html);
                if (!md.empty())
                    return true;
            }
            md = TabsToTable(plain);
            return !md.empty();
        }

        static bool SetClipboardText(HWND owner, const std::wstring &text)
        {
            bool opened = false;
            for (int i = 0; i < 5 && !opened; ++i)
            {
                opened = OpenClipboard(owner) != FALSE;
                if (!opened)
                    Sleep(8);
            }
            if (!opened)
                return false;
            bool ok = false;
            EmptyClipboard();
            HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, (text.size() + 1) * sizeof(wchar_t));
            if (g)
            {
                if (wchar_t *p = (wchar_t *)GlobalLock(g))
                {
                    memcpy(p, text.c_str(), (text.size() + 1) * sizeof(wchar_t));
                    GlobalUnlock(g);
                    ok = SetClipboardData(CF_UNICODETEXT, g) != nullptr;
                }
                if (!ok)
                    GlobalFree(g); // on success the clipboard owns the block
            }
            CloseClipboard();
            return ok;
        }
    } // namespace htmlmd

    // ---------------------------------------------------------------------------------------------
    //  TIME SYNC
    //  Only administrators may change the system clock, so a plain user process cannot do it directly.
    //  Order of attempts, each silent until the last:
    //    1. run `w32tm /resync` directly (works when Windows already allows it);
    //    2. otherwise run it elevated. This shows one UAC prompt per sync; nothing is installed or left behind.
    //  Runs on a worker thread and posts the result back. The worker is interruptible: shutting down sets
    //  g_syncStop, which ends every wait and terminates a non-elevated child, and the unload then joins the thread.
    // ---------------------------------------------------------------------------------------------
    enum SyncResult
    {
        SYNC_OK = 0,
        SYNC_CANCELLED,
        SYNC_FAILED
    };
    static std::atomic<bool> g_syncBusy{false};
    static HANDLE g_syncThread = nullptr;
    static HANDLE g_syncStop = nullptr; // manual-reset event: created by Start(), set by Stop()

    static bool SyncStopRequested() { return g_syncStop && WaitForSingleObject(g_syncStop, 0) == WAIT_OBJECT_0; }

    // WAIT_OBJECT_0 = the process ended; anything else = timeout or shutdown.
    static DWORD WaitProcessOrStop(HANDLE proc, DWORD timeoutMs)
    {
        HANDLE hs[2] = {proc, g_syncStop};
        return WaitForMultipleObjects(g_syncStop ? 2 : 1, hs, FALSE, timeoutMs);
    }

    static bool RunHidden(const std::wstring &exe, const std::wstring &args, DWORD timeoutMs, DWORD &exitCode)
    {
        wchar_t sys[MAX_PATH] = {};
        GetSystemDirectoryW(sys, MAX_PATH);
        std::wstring cmd = L"\"" + std::wstring(sys) + L"\\" + exe + L"\" " + args;
        STARTUPINFOW si{};
        si.cb = sizeof(si);
        si.dwFlags = STARTF_USESHOWWINDOW;
        si.wShowWindow = SW_HIDE;
        PROCESS_INFORMATION pi{};
        if (!CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi))
            return false;
        const DWORD w = WaitProcessOrStop(pi.hProcess, timeoutMs);
        if (w != WAIT_OBJECT_0)
            TerminateProcess(pi.hProcess, 1);
        exitCode = 1;
        GetExitCodeProcess(pi.hProcess, &exitCode);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        return w == WAIT_OBJECT_0;
    }

    // Runs a Microsoft-signed system tool elevated (one UAC prompt). ShellExecuteExW returns only after the prompt
    // has been answered, so a shutdown during the prompt is handled right after it returns.
    static bool RunElevated(const wchar_t *exe, const std::wstring &args, DWORD timeoutMs, DWORD &exitCode, bool &cancelled)
    {
        wchar_t sys[MAX_PATH] = {};
        GetSystemDirectoryW(sys, MAX_PATH);
        const std::wstring file = std::wstring(sys) + L"\\" + exe;
        SHELLEXECUTEINFOW sei{};
        sei.cbSize = sizeof(sei);
        sei.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_NO_CONSOLE;
        sei.lpVerb = L"runas";
        sei.lpFile = file.c_str();
        sei.lpParameters = args.c_str();
        sei.nShow = SW_HIDE;
        sei.hwnd = g_panelWnd.load(); // owner of the UAC prompt, so that it opens in front instead of behind other windows
        cancelled = false;
        if (!ShellExecuteExW(&sei))
        {
            cancelled = GetLastError() == ERROR_CANCELLED;
            return false;
        }
        exitCode = 1;
        if (sei.hProcess)
        {
            if (!SyncStopRequested())
                WaitProcessOrStop(sei.hProcess, timeoutMs); // an elevated child cannot be terminated from here
            GetExitCodeProcess(sei.hProcess, &exitCode);
            CloseHandle(sei.hProcess);
        }
        return true;
    }

    // The Windows Time service is trigger-started, so it may not be running yet.
    static bool W32TimeRunning()
    {
        bool running = false;
        SC_HANDLE scm = OpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT);
        if (scm)
        {
            SC_HANDLE svc = OpenServiceW(scm, L"w32time", SERVICE_QUERY_STATUS);
            if (svc)
            {
                SERVICE_STATUS st{};
                if (QueryServiceStatus(svc, &st))
                    running = st.dwCurrentState == SERVICE_RUNNING;
                CloseServiceHandle(svc);
            }
            CloseServiceHandle(scm);
        }
        return running;
    }

    static DWORD WINAPI SyncThreadProc(LPVOID)
    {
        SyncResult result = SYNC_FAILED;
        DWORD ec = 1;
        if (RunHidden(L"w32tm.exe", L"/resync /force", 10000, ec) && ec == 0)
            result = SYNC_OK;
        else if (!g_shuttingDown.load() && !SyncStopRequested())
        {
            // One UAC prompt for this sync only. When the service is stopped, start it in the same elevated step.
            bool cancelled = false;
            const bool launched = W32TimeRunning()
                                      ? RunElevated(L"w32tm.exe", L"/resync /force", 20000, ec, cancelled)
                                      : RunElevated(L"cmd.exe", L"/c %SystemRoot%\\System32\\net.exe start w32time & %SystemRoot%\\System32\\w32tm.exe /resync /force", 30000, ec, cancelled);
            if (!launched)
                result = cancelled ? SYNC_CANCELLED : SYNC_FAILED;
            else
                result = ec == 0 ? SYNC_OK : SYNC_FAILED;
        }
        HWND h = g_panelWnd.load();
        if (h && !g_shuttingDown.load())
            PostMessageW(h, WM_UI_SYNCDONE, (WPARAM)result, 0);
        g_syncBusy = false;
        return 0;
    }

    static bool StartTimeSync()
    {
        if (g_syncBusy.exchange(true))
            return false;
        if (g_syncThread)
        {
            CloseHandle(g_syncThread);
            g_syncThread = nullptr;
        }
        g_syncThread = CreateThread(nullptr, 0, SyncThreadProc, nullptr, 0, nullptr);
        if (!g_syncThread)
        {
            g_syncBusy = false;
            return false;
        }
        return true;
    }

    static LRESULT CALLBACK BodyEditProc(HWND h, UINT m, WPARAM w, LPARAM l, DWORD_PTR dwRefData); // defined after g_panel

    // ---------------------------------------------------------------------------------------------
    //  FlyoutWindow: what the main panel and the notification panel share. The material (acrylic / simple / opaque),
    //  the slide up from behind the taskbar and the slide back down. The panel slides out from *behind* the taskbar
    //  (z-order below it) instead of being cut by a window region over it: regions on a DWM-backdrop window flashed a
    //  grey/white strip over the taskbar and dropped the acrylic.
    // ---------------------------------------------------------------------------------------------
    class FlyoutWindow : public UiWindow
    {
    public:
        int panelWorkBottom = 0; // physical px: the line the slide is clipped at (top of the taskbar, or of the band it reserves)
        bool slideClipped = false;
        HWND slideTaskbar = nullptr;
        int slideClipY = 0; // physical px: the flyout is cut at this line (top edge of the taskbar)
        bool slideUnder = false;
        // Stacked mode slides in from the right screen edge instead of up from the taskbar.
        bool slideHorizontal = false;
        bool dockTop = false; // taskbar at the top of the screen: flyouts hang below it and slide down from it
        int slideClipX = 0;   // physical px: right edge of the monitor, the line a horizontal slide is cut at
        int panelAnimationStartX = 0, panelAnimationEndX = 0;
        bool activateAfterOpen = false;
        bool syncFollower = false; // animation is stepped by another flyout's timer (stacked mode)
        bool slideUseClip = true;  // a horizontal slide only needs the region clip when another monitor lies to the right
        int pendingClip = 0;       // opening inside a batched move: the region is widened right after the batch, never before it
        bool clipPending = false;
        // Stacked open: the first window stays cloaked (composed by DWM but invisible, shadow included) until the second is
        // ready, and both are revealed in the same instant. Otherwise the first sat at the screen edge, shadow and all,
        // while the other was still being prepared.
        bool holdCloak = false, cloakHeld = false;
        bool finishPending = false, finishOpening = false;
        bool noActMode = false;
        int compMode = 0; // 0 opaque, 1 simple transparency, 2 acrylic
        BYTE restingAlpha = 255;

        enum class PanelAnimationState
        {
            Idle,
            Opening,
            Closing
        };
        PanelAnimationState panelAnimation = PanelAnimationState::Idle;
        ULONGLONG panelAnimationStarted = 0;
        int panelAnimationX = 0, panelAnimationWidth = 0, panelAnimationHeight = 0, panelAnimationStartY = 0, panelAnimationEndY = 0;
        float startFade = 0.f, endFade = 1.f, currentFade = 1.f;

        // Hooks for the derived flyouts.
        virtual void OnCloseBegin() {}
        virtual void OnHidden() {}                          // the close animation has finished and the window is hidden
        virtual void OnMaterialApplied(bool /*acrylic*/) {} // palette / composition changed
        virtual HWND ZAnchor() { return nullptr; }          // a window to stay directly below while sliding (default: taskbar / topmost)
        bool DeferDpiChange() const override { return slideHorizontal && panelAnimation != PanelAnimationState::Idle; }

        bool IsOpen() const { return hwnd && IsWindowVisible(hwnd) && panelAnimation != PanelAnimationState::Closing; }

        // Picks palette + panel material from the Windows transparency setting and the Settings > Panel material choice.
        void ApplyComposition()
        {
            const bool trans = TransparencyEffectsEnabled();
            const bool acrylic = trans && td::g_set.acrylic.load() != 0;
            compMode = acrylic ? 2 : trans ? 1
                                           : 0;
            grayText = compMode != 0;
            if (rt)
                rt->SetTextAntialiasMode(grayText ? D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE : D2D1_TEXT_ANTIALIAS_MODE_DEFAULT);
            pal = LoadPalette(acrylic);
            if (alphaTarget != acrylic)
            {
                alphaTarget = acrylic;
                ReleaseTarget();
            }
            DwmStyle(hwnd, pal);
            restingAlpha = ConfigureComposition(hwnd, pal, compMode);
            OnMaterialApplied(acrylic);
            SetPanelFade(currentFade);
        }

        // ---------------------------------------------------------------- open / close animation
        // Opacity of the panel. Normally always 1: the open/close animation is a slide, not a fade.
        void SetPanelFade(float a)
        {
            currentFade = a;
            if (alphaTarget)
            {
                masterOpacity = Clamp01(a);
                Invalidate();
            }
            else
            {
                masterOpacity = 1.f;
                if (hwnd)
                    SetLayeredWindowAttributes(hwnd, 0, (BYTE)std::lround((float)restingAlpha * Clamp01(a)), LWA_ALPHA);
            }
        }

        // The panel slides up from behind the taskbar and back down again, exactly like the native flyouts.
        // There is deliberately no opacity fade: fading the painted surface over a system-owned acrylic
        // backdrop is what made the panel look whitish for the first and last instants.
        // While sliding, the window is clipped at the top edge of the taskbar with a window region
        // (rounded at the top, flat at the taskbar line); the region is removed once fully visible.
        void ApplySlideClip(int top) // top edge of a vertical slide, left edge of a horizontal one
        {
            if (!hwnd)
                return;
            const int w = panelAnimationWidth, h = panelAnimationHeight;
            const int clipY = slideHorizontal ? slideClipX : (slideClipY > 0 ? slideClipY : panelWorkBottom);
            const bool fromTop = dockTop && !slideHorizontal;        // the visible part is below the line
            const int vis = fromTop ? top + h - clipY : clipY - top; // horizontal slide: `top` is the left edge and `vis` the visible width
            if (clipY <= 0 || vis >= (slideHorizontal ? w : h) || (slideHorizontal && !slideUseClip))
            {
                if (slideClipped && SetWindowRgn(hwnd, nullptr, TRUE))
                    slideClipped = false;
                return;
            }
            const int r = (int)std::lround(8.f * Scale()) * 2;
            HRGN full = CreateRoundRectRgn(0, 0, w + 1, h + 1, r, r);
            if (!full)
                return;
            // Never an empty region: DWM stops tracking a window with nothing visible, and a system backdrop (acrylic)
            // set up in that state comes back flat. A thin sliver always stays visible instead.
            HRGN cut = slideHorizontal ? CreateRectRgn(0, 0, std::max(1, vis), h + 1)
                       : fromTop       ? CreateRectRgn(0, h + 1 - std::max(1, vis), w + 1, h + 1)
                                       : CreateRectRgn(0, 0, w + 1, std::max(1, vis));
            if (!cut)
            {
                DeleteObject(full);
                return;
            }
            if (CombineRgn(full, full, cut, RGN_AND) == ERROR)
            {
                DeleteObject(cut);
                DeleteObject(full);
                return;
            }
            DeleteObject(cut);
            if (!SetWindowRgn(hwnd, full, TRUE))
            { // on failure, ownership stays with us; retain the previous region and state
                DeleteObject(full);
                return;
            }
            slideClipped = true; // the system owns `full`; redraw each newly exposed strip
        }

        // Finds the bottom-docked taskbar of the monitor. The panel is kept just below it in z-order while sliding, so
        // a frame of region lag can never paint over the bar. Returns false for a non-bottom or auto-hidden bar.
        bool FindSlideTaskbar(HMONITOR mon, const MONITORINFO &mi)
        {
            slideTaskbar = nullptr;
            slideUnder = false;
            slideClipY = 0;
            if (dockTop)
            { // top bar: the panel is cut at the line below it (panelWorkBottom) and kept under the bar in z-order
                auto onMon = [&](HWND t)
                {
                    if (t && !slideTaskbar && IsWindowVisible(t) && MonitorFromWindow(t, MONITOR_DEFAULTTONULL) == mon)
                        slideTaskbar = t;
                };
                onMon(FindWindowW(L"Shell_TrayWnd", nullptr));
                for (HWND t = nullptr; !slideTaskbar && (t = FindWindowExW(nullptr, t, L"Shell_SecondaryTrayWnd", nullptr));) // from the top of the z-order
                    onMon(t);
                slideUnder = slideTaskbar != nullptr;
                slideClipY = panelWorkBottom;
                return slideUnder;
            }
            const int monW = mi.rcMonitor.right - mi.rcMonitor.left, monH = mi.rcMonitor.bottom - mi.rcMonitor.top;
            auto consider = [&](HWND t)
            {
                RECT r{};
                if (!t || slideTaskbar || !IsWindowVisible(t) || !GetWindowRect(t, &r))
                    return;
                if (MonitorFromWindow(t, MONITOR_DEFAULTTONULL) != mon)
                    return;
                const int th = r.bottom - r.top;
                if (th < 24 || r.top < mi.rcMonitor.top + monH / 2 || r.top > mi.rcMonitor.bottom - 16 ||
                    r.bottom < mi.rcMonitor.bottom - 2 || (r.right - r.left) < monW / 2)
                    return;
                slideTaskbar = t;
                slideClipY = r.top; // the panel is cut exactly at the top edge of the bar
            };
            consider(FindWindowW(L"Shell_TrayWnd", nullptr));
            for (HWND t = nullptr; !slideTaskbar && (t = FindWindowExW(nullptr, t, L"Shell_SecondaryTrayWnd", nullptr));)
                consider(t);
            slideUnder = slideTaskbar != nullptr;
            if (!slideUnder)
                slideClipY = panelWorkBottom;
            return slideUnder;
        }

        // Where a flyout rests in the z-order: topmost, or directly below its anchor (the stacked card sits below the panel,
        // so neither window's shadow ever falls over the other).
        HWND RestingZ()
        {
            HWND anchor = ZAnchor();
            return (anchor && IsWindow(anchor) && IsWindowVisible(anchor)) ? anchor : HWND_TOPMOST;
        }
        HWND SlideZ()
        {
            HWND anchor = ZAnchor();
            if (anchor && IsWindow(anchor) && IsWindowVisible(anchor))
                return anchor;
            if (slideUnder && !IsWindow(slideTaskbar))
                slideUnder = false;
            return slideUnder ? slideTaskbar : HWND_TOPMOST;
        }

        int SlideHiddenX() const { return slideClipX - std::max(2, (int)std::lround(3.f * Scale())); }
        // A horizontal slide that passes another monitor never lets the window itself reach it: the window is only as wide as the part
        // that is on this monitor (its left edge leads, so the content simply fills that part). A region alone leaves the window frame
        // and its shadow, which Windows draws around the whole rectangle, on the neighbouring screen as a trail.
        bool SlideClamped() const { return slideHorizontal && slideUseClip && slideClipX > 0; }
        int SlideW(int left, int w) const { return SlideClamped() ? std::max(2, std::min(w, slideClipX - left)) : w; }

        // A visible-but-nearly-fully-clipped window is the resting line of the slide: a few pixels stay visible so DWM
        // keeps the window (and its acrylic) alive.
        int SlideHiddenY(int h = 0) const
        {
            const int clipY = slideClipY > 0 ? slideClipY : panelWorkBottom;
            const int sliver = std::max(2, (int)std::lround(3.f * Scale()));
            return dockTop ? clipY + sliver - h : clipY - sliver; // top bar: the window's bottom edge just shows below the line
        }

        // The same sequence as switching the panel material to Simple and back to Acrylic in Settings, which is the
        // one thing that reliably produced a live acrylic panel.
        void WarmUpMaterial()
        {
            if (!hwnd)
                return;
            alphaTarget = false;
            ReleaseTarget();
            restingAlpha = ConfigureComposition(hwnd, pal, 1);
            SetPanelFade(1.f);
            Render();
            DwmFlush();
            alphaTarget = true;
            ReleaseTarget();
            restingAlpha = ConfigureComposition(hwnd, pal, 2);
            SetPanelFade(1.f);
            Render();
            RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOERASE | RDW_ALLCHILDREN);
            DwmFlush();
            DwmFlush();
        }

        void BeginOpenAnimation(int x, int y, int w, int h, bool noAct)
        {
            if (!hwnd)
                return;
            StopFrames(hwnd, TIMER_PANEL_ANIM);
            const bool wasVisible = IsWindowVisible(hwnd) != FALSE;
            int startY = SlideHiddenY(h), startX = SlideHiddenX();
            if (wasVisible && panelAnimation == PanelAnimationState::Closing)
            { // re-opened while sliding away: continue from where it is
                RECT cur{};
                GetWindowRect(hwnd, &cur);
                startY = cur.top;
                startX = cur.left;
            }

            // Resize and render while hidden, before applying the slide clip. This primes the
            // Direct2D surface at its final size so the first visible frame never exposes a blank backdrop.
            if (!wasVisible)
            {
                SetWindowPos(hwnd, nullptr, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
                restingAlpha = ConfigureComposition(hwnd, pal, compMode);
                Render();
                RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOERASE | RDW_ALLCHILDREN);
            }

            panelAnimation = PanelAnimationState::Opening;
            panelAnimationX = x;
            panelAnimationWidth = w;
            panelAnimationHeight = h;
            panelAnimationStartY = slideHorizontal ? y : startY;
            panelAnimationEndY = y;
            panelAnimationStartX = slideHorizontal ? startX : x;
            panelAnimationEndX = x;
            startFade = endFade = 1.f;
            SetPanelFade(1.f);
            ApplySlideClip(slideHorizontal ? startX : startY); // only a thin sliver is visible
            // Beneath the taskbar in z-order and not activated yet: activating a topmost window would lift it over
            // the taskbar. It is activated once the slide has finished.
            activateAfterOpen = slideUnder && !noAct;
            // The acrylic backdrop only ever came up correctly when the material was switched on a window DWM was
            // already composing (Settings > Simple > Acrylic). Hiding the panel drops that state, so every open
            // replays exactly that switch. The window is cloaked meanwhile: composed by DWM, never seen.
            const bool warm = !wasVisible && compMode == 2;
            const bool hold = holdCloak && !wasVisible;
            bool cloaked = false;
            if (warm || hold)
            {
                const BOOL on = TRUE; // DWMWA_CLOAK
                cloaked = SUCCEEDED(DwmSetWindowAttribute(hwnd, 13, &on, sizeof(on)));
            }
            SetWindowPos(hwnd, SlideZ(), slideHorizontal ? startX : x, slideHorizontal ? y : startY, slideHorizontal ? SlideW(startX, w) : w, h,
                         SWP_SHOWWINDOW | SWP_NOACTIVATE);
            if (warm)
                WarmUpMaterial();
            if (cloaked && hold)
                cloakHeld = true; // revealed by ReleaseCloak() once the whole stack is ready
            else if (cloaked)
            {
                const BOOL off = FALSE;
                DwmSetWindowAttribute(hwnd, 13, &off, sizeof(off));
            }
            restingAlpha = ConfigureComposition(hwnd, pal, compMode);
            SetPanelFade(1.f);
            Render();
            RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOERASE | RDW_ALLCHILDREN);
            DwmFlush();
            panelAnimationStarted = MonoMs();
            StartFrames(hwnd, TIMER_PANEL_ANIM);
            if (!noAct && !slideUnder)
                SetForegroundWindow(hwnd);
        }

        void FlushSlideClip()
        {
            if (!clipPending)
                return;
            clipPending = false;
            ApplySlideClip(pendingClip);
        }

        void ReleaseCloak()
        {
            if (!cloakHeld || !hwnd)
                return;
            cloakHeld = false;
            const BOOL off = FALSE;
            DwmSetWindowAttribute(hwnd, 13, &off, sizeof(off));
        }

        void BeginCloseAnimation()
        {
            OnCloseBegin();
            if (!hwnd || !IsWindowVisible(hwnd))
            {
                noActMode = false;
                return;
            }
            if (panelAnimation == PanelAnimationState::Closing)
                return;
            StopFrames(hwnd, TIMER_PANEL_ANIM);
            RECT r{};
            GetWindowRect(hwnd, &r);
            panelAnimation = PanelAnimationState::Closing;
            panelAnimationStarted = MonoMs();
            panelAnimationX = r.left;
            if (!(SlideClamped() && r.right >= slideClipX && panelAnimationWidth > r.right - r.left)) // (a window cut short by the slide keeps its full width)
                panelAnimationWidth = r.right - r.left;
            panelAnimationHeight = r.bottom - r.top;
            panelAnimationStartY = r.top;
            panelAnimationEndY = dockTop ? std::min(SlideHiddenY(panelAnimationHeight), (int)r.top) : std::max(SlideHiddenY(), (int)r.top);
            panelAnimationStartX = r.left;
            panelAnimationEndX = std::max(SlideHiddenX(), (int)r.left);
            if (slideHorizontal)
                panelAnimationEndY = r.top; // slides to the right, level
            if (slideUnder)                 // sink beneath the taskbar first (no visible change: the panel rests above the bar)
                SetWindowPos(hwnd, slideTaskbar, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            activateAfterOpen = false;
            startFade = endFade = 1.f;
            noActMode = false;
            StartFrames(hwnd, TIMER_PANEL_ANIM);
        }

        // One animation step of the window. Inside a batch (stacked mode) the move is queued so the panel and the card
        // above it reach the compositor in the same frame.
        void MoveFlyout(HWND z, int x, int y, int w, int h)
        {
            const UINT flags = SWP_NOACTIVATE | SWP_NOSENDCHANGING;
            if (g_moveBatch)
            {
                if (HDWP next = DeferWindowPos(g_moveBatch, hwnd, z, x, y, w, h, flags))
                {
                    g_moveBatch = next;
                    return;
                }
                g_moveBatch = nullptr; // the batch is gone: carry on with plain moves
            }
            SetWindowPos(hwnd, z, x, y, w, h, flags);
        }

        // flush: wait for the compositor first. A stacked card driven by the panel's timer passes false, so one
        // tick (one DwmFlush) moves both windows by exactly the same amount.
        void AdvancePanelAnimation(bool flush = false, bool deferFinish = false)
        {
            if (!hwnd || panelAnimation == PanelAnimationState::Idle)
            {
                if (hwnd)
                    StopFrames(hwnd, TIMER_PANEL_ANIM);
                return;
            }
            const bool opening = panelAnimation == PanelAnimationState::Opening;
            if (flush)
                DwmFlush(); // step in time with the compositor so the motion is even
            const float t = Clamp01((float)(MonoMsD() - (double)panelAnimationStarted) / (opening ? kSlideOpenMs : kSlideCloseMs));
            const float eased = opening ? EaseOutQuart(t) : EaseInCubic(t);
            const int y = panelAnimationStartY + (int)std::lround((panelAnimationEndY - panelAnimationStartY) * eased);
            const int x = slideHorizontal ? panelAnimationStartX + (int)std::lround((panelAnimationEndX - panelAnimationStartX) * eased) : panelAnimationX;
            const int along = slideHorizontal ? x : y; // the coordinate the slide moves along
            HWND z = SlideZ();
            if (opening)
            { // moving in: widen the visible part after the move, never before it
                MoveFlyout(z, x, y, SlideW(x, panelAnimationWidth), panelAnimationHeight);
                if (g_moveBatch)
                {
                    pendingClip = along;
                    clipPending = true;
                }
                else
                    ApplySlideClip(along);
            }
            else
            { // moving away: shrink the visible part before the move
                ApplySlideClip(along);
                MoveFlyout(z, x, y, SlideW(x, panelAnimationWidth), panelAnimationHeight);
            }
            if (t >= 1.f)
            {
                StopFrames(hwnd, TIMER_PANEL_ANIM);
                panelAnimation = PanelAnimationState::Idle;
                finishOpening = opening;
                if (deferFinish)
                    finishPending = true; // stacked: both windows get to their final place first, then both finish
                else
                    FinishAnimation();
            }
        }

        // The heavy end of a slide (hide, or re-render at rest). Never runs between the two moves of a stacked pair.
        void FinishAnimation()
        {
            finishPending = false;
            const bool opening = finishOpening;
            {
                if (!opening)
                {
                    ShowWindow(hwnd, SW_HIDE);
                    if (slideClipped)
                    {
                        SetWindowRgn(hwnd, nullptr, TRUE);
                        slideClipped = false;
                    }
                    SetPanelFade(1.f);
                    OnHidden();
                }
                else
                {
                    SetPanelFade(1.f);
                    ApplySlideClip(slideHorizontal ? panelAnimationEndX : panelAnimationEndY); // fully visible: removes the region
                    SetWindowPos(hwnd, RestingZ(), slideHorizontal ? panelAnimationEndX : panelAnimationX, panelAnimationEndY, panelAnimationWidth,
                                 panelAnimationHeight, SWP_NOACTIVATE | SWP_NOSENDCHANGING);
                    if (activateAfterOpen)
                    { // now clear of the taskbar: safe to take the foreground (and the top of the topmost band)
                        activateAfterOpen = false;
                        SetForegroundWindow(hwnd);
                    }
                    restingAlpha = ConfigureComposition(hwnd, pal, compMode);
                    Render();
                    RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOERASE | RDW_ALLCHILDREN);
                    DwmFlush();
                }
            }
        }
    };

    // The notification panel (defined after the main panel): opened above the panel, or on its own.
    static void NotifOpenStacked(HMONITOR mon, const MONITORINFO &mi, int panelX, int panelY, int panelW, int bandTop, bool noAct);
    static void NotifCloseStacked();                                  // a stacked notification card goes away together with the panel
    static void NotifCloseStandalone();                               // the panel takes over from a standalone notification panel
    static void ToggleNotifications();                                // the taskbar bell
    static void NotifPoll();                                          // keeps the bell's notification count current while the panels are closed
    static void NotifFollowStack(int panelX, int panelY, int panelW); // the card above follows a resizing panel
    static void StepStackedFlyouts(FlyoutWindow &panel);              // one slide step for the panel and a stacked card together

    // ---------------------------------------------------------------------------------------------
    class PanelWindow : public FlyoutWindow
    {
    public:
        int tab = 0;
        int calView = 0, calYear = 2025, calMonth = 1, calSelY = 0, calSelM = 0, calSelD = 0, yearBase = 2020;
        std::vector<AdditionalClock> additionalClocks; // read-only snapshot of the two Windows secondary clocks
        float panelH = kPanelH;                        // fixed for a given monitor; never follows the selected tab
        float CalendarClockOffset() const { return (float)additionalClocks.size() * kCalClockRowH; }
        // Calendar page: top y of every block. The room the panel has left over is shared evenly between the blocks
        // (date row, optional seconds clock, additional clocks, month header, weekday row, grid, bottom margin).
        struct CalLayout
        {
            float date, sec, clk, hdr, wd, grid;
        };
        CalLayout CalLay() const
        {
            const bool sec = td::g_set.showSeconds.load() != 0;
            const bool clk = !additionalClocks.empty();
            const float dateH = 32.f, secH = 36.f, hdrH = 34.f, wdH = 22.f, gridH = 264.f;
            const float spare = std::max(0.f, panelH - CalendarClockOffset() - 56.f - (dateH + (sec ? secH : 0.f) + hdrH + wdH + gridH));
            // Every gap is `g` times a weight plus a small correction: the text sits at different heights inside its row, so
            // the corrections make the gaps *look* alike (date -> clock tighter, clock -> month row a little tighter still).
            const float w = 3.f + (sec ? 1.f : 0.f) + (clk ? 1.f : 0.f), c = sec ? -5.f : 0.f;
            const float g = std::min(14.f, std::max(0.f, (spare - c) / w));
            const float extra = std::max(0.f, spare - (g * w + c)); // room beyond the largest gap: a little above, the rest below
            CalLayout cl{};
            cl.date = 56.f + extra * 0.4f;
            float y = cl.date + dateH + g - 3.f;
            cl.sec = y;
            if (sec)
                y += secH + g - 5.f;
            cl.clk = y;
            if (clk)
                y += CalendarClockOffset() + g;
            cl.hdr = y;
            cl.wd = cl.hdr + hdrH + g * 0.5f;
            cl.grid = cl.wd + wdH + g * 0.5f + 3.f;
            return cl;
        }
        WORD lastSecShown = 61;
        // Height of the strip the panel folds into beside the notifications: the date row, plus the Windows additional
        // clocks under it (as the native flyout keeps them when its calendar is collapsed).
        float CollapsedH() const { return kCollapsedH + (additionalClocks.empty() ? 0.f : CalendarClockOffset() + 4.f); }
        // panelScroll is the visible position; panelScrollTarget is where it is gliding to.
        // panelScrollStarted != 0 marks "gliding".
        float panelScroll = 0.f, panelScrollFrom = 0.f, panelScrollTarget = 0.f;
        ULONGLONG panelScrollStarted = 0;
        Smooth lapSm;  // stopwatch laps, in pixels
        Smooth prevSm; // notes preview, in pixels
        Smooth edSm;   // notes body / event description, in text lines
        int edScrollSlot = -1; // which edit control currently owns edSm; prevents a stale glide crossing editors
        Smooth calSm;  // calendar: vertical offset of the visible grid from the committed month/year/decade
        ULONGLONG calLastInput = 0, lastStep = 0;
        bool calDiscrete = false;
        float panVelocity = 0.f; // px/ms, for touch and pen momentum
        ULONGLONG panLastTick = 0;
        bool timerPeriodActive = false;
        std::vector<std::wstring> noteLinks; // link targets of the preview hit areas (rebuilt every paint)
        // settings: About card
        bool aboutOpen = false;
        Anim aboutA;
        float settingsAboutTop = 854.f; // y of the About card (kept in step with PaintSettings)
        bool syncBusy = false;

        ULONGLONG contentTransitionStarted = 0, statusStarted = 0, statusUntil = 0, shownAt = 0;
        bool statusTimerActive = false;
        std::wstring statusMsg;

        // scrollable tab bar
        float tabX[kTabs] = {}, tabW[kTabs] = {}, tabTotal = 0.f;
        Anim tabScrollA, indXA, indWA;

        // notes (multi-note store; list -> preview -> editor)
        struct Note
        {
            int id = 0;
            std::wstring title, body;
            long long modified = 0;
        }; // modified = unix seconds
        std::vector<Note> notes;
        int nextNoteId = 1, curNote = 0, noteView = 0; // noteView: 0 list, 1 rich preview, 2 editor
        int noteZoom = 100, pendingFocus = -1, noteDelArmedId = 0;
        bool noteDirty = false, suppressChange = false, docValid = false;
        unsigned noteVersion = 0, docVersion = 0;
        int docNote = 0;
        float docBase = 0.f, bodyLineH = 18.f, descLineH = 16.f;
        ULONGLONG noteDelArmedUntil = 0;
        rich::Doc doc;

        int presetDeleteIndex = -1;
        bool alarmEditing = false, editPM = false;
        td::AlarmItem edit;
        td::PanelSnap snap;
        HWND edits[E_COUNT] = {};
        D2D1_RECT_F editRect[E_COUNT] = {};
        bool editWant[E_COUNT] = {};
        RECT editLast[E_COUNT] = {};
        HFONT fontBig = nullptr, fontNorm = nullptr, fontTitle = nullptr, fontBody = nullptr, fontDesc = nullptr;
        HBRUSH editBrush = nullptr;
        int tickCount = 0;

        ~PanelWindow() override
        {
            EndTimerPeriod();
            for (HFONT f : {fontBig, fontNorm, fontTitle, fontBody, fontDesc})
                if (f)
                    DeleteObject(f);
            if (editBrush)
                DeleteObject(editBrush);
        }

        static bool IsNumericSlot(int i) { return i == E_TH || i == E_TM || i == E_TS || i == E_AH || i == E_AM; }

        bool Create()
        {
            HINSTANCE inst = ModInst();
            CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED, kUiClass, L"WinKlok", WS_POPUP | WS_CLIPCHILDREN,
                            0, 0, 100, 100, nullptr, nullptr, inst, this);
            if (!hwnd)
                return false;
            dpi = GetDpiForWindow(hwnd);
            if (!dpi)
                dpi = 96;
            for (int i = 0; i < E_COUNT; ++i)
            {
                DWORD style = WS_CHILD | WS_TABSTOP | ES_AUTOHSCROLL;
                int limit = 40;
                if (IsNumericSlot(i))
                {
                    style |= ES_CENTER | ES_NUMBER;
                    limit = 2;
                }
                if (i == E_NTITLE)
                    limit = 120;
                if (i == E_TODO)
                    limit = 200;
                if (i == E_NBODY)
                {
                    style = WS_CHILD | WS_TABSTOP | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN;
                    limit = 40000;
                }
                if (i == E_EV_DESC)
                {
                    style = WS_CHILD | WS_TABSTOP | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN;
                    limit = 8000;
                }
                if (i == E_EV_TITLE || i == E_EV_LOC)
                    limit = 200;
                if (i == E_EV_SD || i == E_EV_ED || i == E_EV_ST || i == E_EV_ET)
                    limit = 24;
                if (i == E_CS_NAME || i == E_CS_NEW)
                    limit = 60;
                if (i == E_CS_URL)
                    limit = 2000;
                if (i == E_CS_CID || i == E_CS_SEC)
                    limit = 300;
                if (i == E_CS_SEC)
                    style |= ES_PASSWORD;
                edits[i] = CreateWindowExW(0, L"EDIT", L"", style, 0, 0, 10, 10, hwnd, (HMENU)(INT_PTR)(100 + i), inst, nullptr);
                if (!edits[i])
                    return false;
                SendMessageW(edits[i], EM_LIMITTEXT, limit, 0);
            }
            for (int i = 0; i < E_COUNT; ++i)
                if (edits[i])
                {
                    WindhawkUtils::SetWindowSubclassFromAnyThread(edits[i], BodyEditProc, 0); // rich paste and wheel input
                }
            SendMessageW(edits[E_TNAME], 0x1501 /*EM_SETCUEBANNER*/, TRUE, (LPARAM)L"Timer name (optional)");
            SendMessageW(edits[E_ALABEL], 0x1501, TRUE, (LPARAM)L"Alarm name (optional)");
            SendMessageW(edits[E_NTITLE], 0x1501, TRUE, (LPARAM)L"Title");
            SendMessageW(edits[E_TODO], 0x1501, TRUE, (LPARAM)L"Add a task");
            SendMessageW(edits[E_EV_TITLE], 0x1501, TRUE, (LPARAM)L"Add title");
            SendMessageW(edits[E_EV_LOC], 0x1501, TRUE, (LPARAM)L"Add location");
            SendMessageW(edits[E_CS_NAME], 0x1501, TRUE, (LPARAM)L"Calendar name");
            SendMessageW(edits[E_CS_NEW], 0x1501, TRUE, (LPARAM)L"New calendar name");
            SendMessageW(edits[E_CS_URL], 0x1501, TRUE, (LPARAM)L"iCalendar link (https://\u2026)");
            SendMessageW(edits[E_CS_CID], 0x1501, TRUE, (LPARAM)L"Client ID");
            SendMessageW(edits[E_CS_SEC], 0x1501, TRUE, (LPARAM)L"Client Secret (stored encrypted)");
            SetWindowTextW(edits[E_TH], L"00");
            SetWindowTextW(edits[E_TM], L"05");
            SetWindowTextW(edits[E_TS], L"00");
            LoadNotes();
            LoadTodos();

            LoadTabOrder();
            LayoutTabs();
            ApplyComposition();
            InitTabAnim();
            // Required for Windows to send PT_TOUCHPAD events to this panel. The active handler tracks
            // contacts by pointer ID and ptHimetricLocation; do not replace it with wheel-only fallback.
            // The registration itself is taken while the panel is open (ShowPanel) and released when it closes.
            g_touchpadPanelWindow = hwnd;
            if (ResolveRegisterTouchpadCapableWindow())
                Wh_Log(L"touchpad API found; direct per-pointer HIMETRIC tracking is registered while the panel is open");
            else
                Wh_Log(L"touchpad-capable API not available; two-finger scrolling uses the wheel hook");
            return true;
        }

        // GDI never writes alpha, so on the per-pixel-alpha acrylic surface native edit controls would turn
        // into see-through boxes. Layered children are composited as fully opaque instead.
        void OnMaterialApplied(bool acrylic) override
        {
            for (int i = 0; i < E_COUNT; ++i)
            {
                if (!edits[i])
                    continue;
                LONG_PTR ex = GetWindowLongPtrW(edits[i], GWL_EXSTYLE);
                if (acrylic)
                {
                    if (!(ex & WS_EX_LAYERED))
                        SetWindowLongPtrW(edits[i], GWL_EXSTYLE, ex | WS_EX_LAYERED);
                    SetLayeredWindowAttributes(edits[i], 0, 255, LWA_ALPHA);
                }
                else if (ex & WS_EX_LAYERED)
                    SetWindowLongPtrW(edits[i], GWL_EXSTYLE, ex & ~(LONG_PTR)WS_EX_LAYERED);
            }
            RebuildGdi();
        }

        void OnCloseBegin() override
        {
            StopTouchpadFling();
            StopFrames(hwnd, TIMER_STACK_ANIM);
        }
        void OnHidden() override
        {
            stackMode = false;
            if (!IsWindowVisible(g_notifWnd.load()))
                RemoveWheelHook();
            ReleaseTouchpadCapability(); // hidden: give the touchpad routing back
            EndTimerPeriod();
        }

        void EndTimerPeriod()
        {
            if (timerPeriodActive)
            {
                timeEndPeriod(1);
                timerPeriodActive = false;
            }
        }

        void RebuildGdi()
        {
            for (HFONT f : {fontBig, fontNorm, fontTitle, fontBody, fontDesc})
                if (f)
                    DeleteObject(f);
            if (editBrush)
                DeleteObject(editBrush);
            const float s = Scale();
            auto mk = [&](float px, int weight)
            {
                return CreateFontW(-(int)(px * s), 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                                   CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, g_uiFont.c_str());
            };
            fontBig = mk(24.f, FW_NORMAL);
            fontNorm = mk(15.f, FW_NORMAL);
            fontTitle = mk(18.f, FW_SEMIBOLD);
            fontBody = mk(15.f, FW_NORMAL);
            fontDesc = mk(13.f, FW_NORMAL); // the event description is a little smaller
            editBrush = CreateSolidBrush(RGB((int)(pal.field.r * 255), (int)(pal.field.g * 255), (int)(pal.field.b * 255)));
            for (int i = 0; i < E_COUNT; ++i)
            {
                HFONT f = (i == E_TH || i == E_TM || i == E_TS || i == E_AH || i == E_AM) ? fontBig
                          : i == E_NTITLE                                                 ? fontTitle
                          : i == E_NBODY                                                  ? fontBody
                          : i == E_EV_DESC                                                ? fontDesc
                          : i == E_EV_TITLE                                               ? fontTitle
                                                                                          : fontNorm;
                if (edits[i])
                    SendMessageW(edits[i], WM_SETFONT, (WPARAM)f, TRUE);
            }
            memset(editLast, 0, sizeof(editLast));
            HDC dc = GetDC(hwnd); // line height of the note editor, for its thin scroll indicator
            HGDIOBJ old = SelectObject(dc, fontBody);
            TEXTMETRICW tm{};
            GetTextMetricsW(dc, &tm);
            SelectObject(dc, old);
            bodyLineH = std::max(8.f, (float)tm.tmHeight / Scale());
            old = SelectObject(dc, fontDesc);
            GetTextMetricsW(dc, &tm);
            SelectObject(dc, old);
            ReleaseDC(hwnd, dc);
            descLineH = std::max(8.f, (float)tm.tmHeight / Scale());
        }

        void OnDpiChanged() override { RebuildGdi(); }

        // ---------------------------------------------------------------- notes (multi-note store)
        // Each note lives in its own storage value ("note<id>" = modified|title|body, escaped); "noteIds" lists them.
        // Edits are written 600 ms after the last keystroke and again whenever the editor is left or the panel closes.
        static std::wstring NoteKey(int id) { return L"note" + std::to_wstring(id); }
        static std::wstring ToCrlf(const std::wstring &s)
        {
            std::wstring r;
            r.reserve(s.size() + 16);
            for (size_t i = 0; i < s.size(); ++i)
            {
                if (s[i] == L'\n' && (i == 0 || s[i - 1] != L'\r'))
                    r += L'\r';
                r += s[i];
            }
            return r;
        }
        std::wstring EditText(int slot)
        {
            int n = GetWindowTextLengthW(edits[slot]);
            std::wstring w((size_t)n + 1, L'\0');
            GetWindowTextW(edits[slot], &w[0], n + 1);
            w.resize((size_t)n);
            return w;
        }
        bool noteSearchOpen = false;
        static std::wstring LowerW(std::wstring s)
        {
            for (wchar_t &c : s)
                c = (wchar_t)towlower(c);
            return s;
        }
        // Indices of the notes the list shows: all of them, or the ones whose title or text holds the search text.
        std::vector<int> NoteShown()
        {
            std::vector<int> v;
            const std::wstring q = noteSearchOpen && edits[E_NSEARCH] ? LowerW(rich::Trim(EditText(E_NSEARCH))) : std::wstring();
            for (size_t i = 0; i < notes.size(); ++i)
                if (q.empty() || LowerW(notes[i].title).find(q) != std::wstring::npos || LowerW(notes[i].body).find(q) != std::wstring::npos)
                    v.push_back((int)i);
            return v;
        }
        float nsK = 0.f, nsFrom = 0.f; // how far the search box has dropped (0 closed .. 1 open), animated like the Tasks input
        ULONGLONG nsStart = 0;
        float NoteSearchK()
        {
            if (nsStart)
            {
                const float t = Clamp01((float)(MonoMs() - nsStart) / 220.f);
                const float to = noteSearchOpen ? 1.f : 0.f;
                nsK = nsFrom + (to - nsFrom) * EaseInOutCubic(t);
                if (t >= 1.f)
                {
                    nsK = to;
                    nsStart = 0;
                    if (!todoDropStart)
                        StopFrames(hwnd, TIMER_TODO_ANIM);
                }
            }
            return nsK;
        }
        void ToggleNoteSearch()
        {
            noteSearchOpen = !noteSearchOpen;
            nsFrom = nsK;
            nsStart = MonoMs();
            StartFrames(hwnd, TIMER_TODO_ANIM);
            if (noteSearchOpen)
                pendingFocus = E_NSEARCH;
            else if (edits[E_NSEARCH])
            {
                SetWindowTextW(edits[E_NSEARCH], L"");
                if (GetFocus() == edits[E_NSEARCH])
                    SetFocus(hwnd);
            }
            ResizePanelToContent();
            Invalidate();
        }
        void ExportNoteMd(const Note &n)
        {
            std::wstring name = n.title.empty() ? std::wstring(L"Untitled") : n.title;
            for (wchar_t &c : name)
                if (c < 32 || wcschr(L"\\/:*?\"<>|", c))
                    c = L'_';
            if (name.size() > 60)
                name.resize(60);
            std::wstring path;
            if (!cal::PickSaveFile(hwnd, name + L".md", path, L"Markdown (*.md)\0*.md\0", L"md", L"Export note"))
                return;
            const std::wstring text = (n.title.empty() ? std::wstring() : L"# " + n.title + L"\n\n") + n.body + L"\n";
            SetStatus(cal::WriteFileAtomic(path, cal::ToUtf8(text), false) ? L"Note exported" : L"Could not write the file");
        }
        Note *FindNote(int id)
        {
            for (auto &n : notes)
                if (n.id == id)
                    return &n;
            return nullptr;
        }
        // Paste into the note body: rich clipboard content (tables, quotes, code, lists, maths) becomes Markdown.
        // Returns false to let the edit control paste the plain text itself.
        bool PasteIntoBody(HWND e)
        {
            std::wstring md;
            if (!htmlmd::ClipboardMarkdown(hwnd, md))
                return false;
            DWORD selA = 0, selB = 0;
            SendMessageW(e, EM_GETSEL, (WPARAM)&selA, (LPARAM)&selB);
            const int len = GetWindowTextLengthW(e);
            const int room = 40000 - (len - (int)(selB - selA));
            md = ToCrlf(md);
            if (room <= 0)
                return true;
            if ((int)md.size() > room)
                md.resize((size_t)room);
            SendMessageW(e, EM_REPLACESEL, TRUE, (LPARAM)md.c_str());
            return true;
        }
        void EditorWheelFromEdit(int delta) { EditorWheel(delta); }
        // The multi-line editor that has the wheel / touchpad on the current page: the note body or the event description.
        int ScrollSlot() const { return tab == 4 && noteView == 2 ? E_NBODY : (tab == 0 && evView == 2 ? E_EV_DESC : -1); }
        void SelectEditorScrollSlot(int slot)
        {
            if (slot == edScrollSlot)
                return;
            edScrollSlot = slot;
            edSm.Jump(slot >= 0 && edits[slot] ? (float)SendMessageW(edits[slot], EM_GETFIRSTVISIBLELINE, 0, 0) : 0.f);
        }
        bool IsScrollEdit(HWND h) const { return h && (h == edits[E_NBODY] || h == edits[E_EV_DESC]); }

        void SaveIndex()
        {
            std::wstring ids;
            for (auto &n : notes)
            {
                if (!ids.empty())
                    ids += L",";
                ids += std::to_wstring(n.id);
            }
            Wh_SetStringValue(L"noteIds", ids.c_str());
            Wh_SetIntValue(L"noteNext", nextNoteId);
        }
        void SaveNoteData(const Note &n)
        {
            const std::wstring v = std::to_wstring(n.modified) + L"|" + td::Esc(n.title) + L"|" + td::Esc(n.body);
            td::PutBig(NoteKey(n.id).c_str(), v);
        }
        void SortNotes()
        {
            std::stable_sort(notes.begin(), notes.end(), [](const Note &a, const Note &b)
                             { return a.modified > b.modified; });
        }
        void LoadNotes()
        {
            notes.clear();
            noteZoom = std::min(250, std::max(60, Wh_GetIntValue(L"noteZoom", 100)));
            std::vector<wchar_t> buf(100000);
            const size_t n = Wh_GetStringValue(L"noteIds", buf.data(), buf.size());
            int maxId = 0;
            if (n > 0 && n < buf.size())
            {
                for (const std::wstring &tok : td::Split(std::wstring(buf.data(), n), L','))
                {
                    const int id = (int)td::ToLL(tok, 0);
                    if (id <= 0)
                        continue;
                    const std::wstring v = td::GetBig(NoteKey(id).c_str());
                    const auto f = td::Split(v, L'|');
                    if (v.empty() || f.size() < 3)
                        continue;
                    Note note;
                    note.id = id;
                    note.modified = td::ToLL(f[0]);
                    note.title = td::Unesc(f[1]);
                    note.body = td::Unesc(f[2]);
                    notes.push_back(std::move(note));
                    maxId = std::max(maxId, id);
                }
            }
            nextNoteId = std::max(maxId + 1, Wh_GetIntValue(L"noteNext", 1));
            SortNotes();
        }

        void FlushNote()
        {
            if (hwnd)
                KillTimer(hwnd, TIMER_NOTE_SAVE);
            if (!noteDirty)
                return;
            noteDirty = false;
            if (Note *n = FindNote(curNote))
                SaveNoteData(*n);
        }
        void OnNoteTextChanged()
        {
            if (suppressChange || noteView != 2)
                return;
            Note *n = FindNote(curNote);
            if (!n)
                return;
            n->title = EditText(E_NTITLE);
            n->body = EditText(E_NBODY);
            n->modified = td::WallMs() / 1000;
            noteDirty = true;
            ++noteVersion;
            SetTimer(hwnd, TIMER_NOTE_SAVE, 600, nullptr);
            Invalidate();
        }
        void NoteTransition()
        {
            panelScroll = panelScrollFrom = panelScrollTarget = 0.f;
            panelScrollStarted = 0;
            StopFrames(hwnd, TIMER_SCROLL_ANIM);
            edSm.Jump(0.f);
            edScrollSlot = -1;
            prevSm.Jump(0.f);
            StartContentTransition();
            ResizePanelToContent();
        }
        void EnterEdit(int id, int focusSlot)
        {
            FlushNote();
            Note *n = FindNote(id);
            if (!n)
                return;
            curNote = id;
            suppressChange = true;
            SetWindowTextW(edits[E_NTITLE], n->title.c_str());
            SetWindowTextW(edits[E_NBODY], ToCrlf(n->body).c_str());
            suppressChange = false;
            noteView = 2;
            pendingFocus = focusSlot;
            NoteTransition();
        }
        void NewNote()
        {
            Note n;
            n.id = nextNoteId++;
            n.modified = td::WallMs() / 1000;
            notes.insert(notes.begin(), n);
            SaveNoteData(n);
            SaveIndex();
            EnterEdit(n.id, E_NTITLE);
        }
        void OpenNote(int id)
        {
            FlushNote();
            curNote = id;
            noteView = 1;
            docValid = false;
            prevSm.Jump(0.f);
            NoteTransition();
        }
        void LeaveEdit()
        {
            FlushNote();
            noteView = 1;
            docValid = false;
            prevSm.Jump(0.f);
            NoteTransition();
        }
        void BackToList()
        {
            FlushNote();
            noteView = 0;
            SortNotes();
            NoteTransition();
        }
        void DeleteNote(int id)
        {
            notes.erase(std::remove_if(notes.begin(), notes.end(), [&](const Note &n)
                                       { return n.id == id; }),
                        notes.end());
            td::PutBig(NoteKey(id).c_str(), L"");
            Wh_DeleteValue((NoteKey(id) + L"_n").c_str());
            SaveIndex();
            if (curNote == id)
            {
                curNote = 0;
                noteDirty = false;
            }
            if (noteView != 0)
            {
                noteView = 0;
                NoteTransition();
            }
        }
        void SetNoteZoom(int z)
        {
            noteZoom = std::min(250, std::max(60, z));
            Wh_SetIntValue(L"noteZoom", noteZoom);
            docValid = false;
            Invalidate();
        }

        // ---- rich preview geometry / scrolling
        float PreviewViewH() const { return (panelH - 96.f) - 20.f; }
        float PreviewMax() const { return std::max(0.f, doc.height + 6.f - PreviewViewH()); }
        float PreviewNow() const { return prevSm.pos; }
        void PreviewScrollTo(float t)
        {
            prevSm.target = std::min(PreviewMax(), std::max(0.f, t));
            KickScroll();
        }
        void EnsureDoc()
        {
            Note *n = FindNote(curNote);
            if (!n)
                return;
            const float base = 14.5f * (float)noteZoom / 100.f;
            if (docValid && docNote == curNote && docVersion == noteVersion && docBase == base)
                return;
            doc = rich::BuildDoc(n->body, 324.f, base);
            docValid = true;
            docNote = curNote;
            docVersion = noteVersion;
            docBase = base;
            prevSm.Jump(std::min(PreviewMax(), std::max(0.f, prevSm.target)));
        }

        void SetStatus(const std::wstring &s)
        {
            statusMsg = s;
            statusStarted = MonoMs();
            statusUntil = statusStarted + 4000;
            if (hwnd)
                StartFrames(hwnd, TIMER_STATUS_ANIM);
            statusTimerActive = true;
            ResizePanelToContent();
            Invalidate();
        }

        // -------------------------- tab bar geometry ---------------------
        // Positions of the visible tabs, in display order (hidden tabs take no room). Indexed by tab id.
        void LayoutTabs()
        {
            const float pad = 30.f; // text width + horizontal padding per tab; wider than the panel => scrollable
            float x = 6.f;
            for (int i = 0; i < kTabs; ++i)
                tabX[i] = tabW[i] = 0.f;
            for (int n = 0; n < kTabs; ++n)
            {
                const int id = kTabOrder[n];
                if (!TabVisible(id))
                    continue;
                tabX[id] = x;
                tabW[id] = std::max(64.f, MeasureText(kTabNames[id], 12.5f, 600) + pad);
                x += tabW[id];
            }
            tabTotal = x + 6.f;
            if (!TabVisible(tab)) // the remembered tab was hidden: fall back to the first shown one
                for (int n = 0; n < kTabs; ++n)
                    if (TabVisible(kTabOrder[n]))
                    {
                        tab = kTabOrder[n];
                        break;
                    }
        }
        // Settings > Tabs: show or hide one tab (Settings itself always stays).
        void ToggleTabVisible(int id)
        {
            if (id < 0 || id >= kTabs || id == TAB_SETTINGS)
                return;
            td::g_set.tabMask = td::g_set.tabMask.load() ^ (1 << id);
            td::g_set.Save();
            LayoutTabs();
            if (!TabVisible(tab))
                tab = TAB_SETTINGS;
            InitTabAnim();
            Invalidate();
        }
        // Stacked mode gives the right end of the tab bar to the collapse chevron.
        float TabBarW() const { return kPanelW - (stackMode ? 36.f : 0.f); }
        float TabMax() const { return std::max(0.f, tabTotal - TabBarW()); }
        float TabScrollNow() const { return std::min(TabMax(), std::max(0.f, tabScrollA.Value(kTabAnimMs, true))); }
        float CenterScroll(int i) const
        {
            return std::min(TabMax(), std::max(0.f, tabX[i] + tabW[i] / 2 - TabBarW() / 2));
        }
        void InitTabAnim()
        {
            indXA.Set(tabX[tab] + tabW[tab] * 0.25f);
            indWA.Set(tabW[tab] * 0.5f);
            tabScrollA.Set(CenterScroll(tab));
            if (hwnd)
                StopFrames(hwnd, TIMER_TAB_ANIM);
        }
        void StartTabTimer()
        {
            if (hwnd)
                StartFrames(hwnd, TIMER_TAB_ANIM);
        }

        // Selecting a tab slides the bar so the tab sits in the middle and its neighbours are revealed.
        void SelectTab(int i)
        {
            if (!TabVisible(i))
                return;
            const float cs = TabScrollNow(), cx = indXA.Value(kTabAnimMs, false), cw = indWA.Value(kTabAnimMs, false);
            const bool changed = i != tab;
            tab = i;
            indXA.Go(tabX[i] + tabW[i] * 0.25f, cx);
            indWA.Go(tabW[i] * 0.5f, cw);
            tabScrollA.Go(CenterScroll(i), cs);
            StartTabTimer();
            if (!changed && i == TAB_SETTINGS && settingsSub)
            {
                CloseCalSettings();
                return;
            }
            if (!changed && i == TAB_CAL && evView)
            {
                CloseEditor();
                return;
            }
            if (!changed)
                return;
            StopTouchpadFling(); // a previous page's inertia must not scroll the newly selected page
            pendingFocus = -1;   // a focus request of the page being left must not grab the next one
            alarmEditing = false;
            evView = 0;
            settingsSub = 0;
            StopPreviewSound();
            FlushNote();
            panelScroll = panelScrollFrom = panelScrollTarget = 0.f;
            panelScrollStarted = 0;
            lapSm.Jump(0.f);
            CalResetSlide();
            StopFrames(hwnd, TIMER_SCROLL_ANIM);
            StartContentTransition();
            ResizePanelToContent();
        }

        // -------------------------- responsive panel geometry ---------------------
        float LayoutPresets(std::vector<D2D1_RECT_F> *rects, D2D1_RECT_F *saveR, float y0) const
        {
            float x = 16, y = y0;
            const float h = 30;
            int rows = 1;
            for (size_t i = 0; i < snap.presets.size(); ++i)
            {
                float w = std::max(52.f, MeasureText(snap.presets[i].name, 12.f, 400) + 26.f);
                float total = w + (presetDeleteIndex == (int)i ? 22.f : 0.f);
                if (x + total > 356 && x > 16)
                {
                    x = 16;
                    y += h + 8;
                    ++rows;
                }
                if (rows > 3)
                    break;
                if (rects)
                    rects->push_back(RF(x, y, w, h));
                x += total + 8;
            }
            const float w = 74;
            if (x + w > 356 && x > 16)
            {
                x = 16;
                y += h + 8;
                ++rows;
            }
            if (rows <= 3 && saveR)
                *saveR = RF(x, y, w, h);
            return y + h;
        }

        float ContentBottomEstimate() const
        {
            switch (tab)
            {
            case 0:
                if (evView == 1)
                    return std::max(panelH, 100.f + (float)dayOccs.size() * 58.f + 16.f);
                if (evView == 2)
                    return panelH;
                return panelH - 2.f; // CalLay keeps the calendar grid inside the fixed panel, with a small bottom margin
            case 2:
            {
                float y = LayoutPresets(nullptr, nullptr, 228.f) + 32.f + 40.f + 18.f;
                if (!snap.timers.empty())
                    y += 26.f + (float)snap.timers.size() * 64.f - 4.f;
                return std::max(350.f, y + 16.f);
            }
            case 3:
                if (alarmEditing)
                    return 468.f + 16.f;
                return snap.alarms.empty() ? 190.f : 102.f + (float)snap.alarms.size() * 70.f + 8.f;
            case 4:
                if (noteView == 0)
                    return notes.empty() ? panelH : (92.f + 40.f * nsK) + (float)notes.size() * 60.f + 8.f;
                return panelH;
            case TAB_TODO:
                return std::max(panelH, TodoBottom() + 10.f);
            case TAB_SETTINGS:
                if (settingsSub)
                    return calSetBottom;
                return settingsAboutTop + AboutHeight() + 18.f; // settings stack, About card last
            default:
                return panelH;
            }
        }

        float ContentViewportBottom() const
        {
            // Non-calendar pages give up a bottom strip while a transient status message is visible.
            return std::max(58.f, panelH - ((!statusMsg.empty() && tab != 0) ? 30.f : 0.f));
        }

        float PanelScrollMax() const
        {
            if (tab == 1 || (tab == 4 && noteView != 0))
                return 0.f; // laps / note preview / editor scroll on their own
            return std::max(0.f, ContentBottomEstimate() - ContentViewportBottom());
        }

        float ContentTransitionProgress() const
        {
            return contentTransitionStarted ? EaseOutCubic((float)(MonoMs() - contentTransitionStarted) / 225.f) : 1.f;
        }
        float ContentTransitionOffset() const { return contentTransitionStarted ? 9.f * (1.f - ContentTransitionProgress()) : 0.f; }
        float ContentTransitionOpacity() const { return 0.22f + 0.78f * ContentTransitionProgress(); } // never a blank flash

        float StatusOpacity() const
        {
            if (statusMsg.empty())
                return 0.f;
            const ULONGLONG now = MonoMs();
            return std::min(EaseOutCubic((float)(now - statusStarted) / 170.f),
                            Clamp01((float)(statusUntil > now ? statusUntil - now : 0) / 190.f));
        }

        void StartContentTransition()
        {
            contentTransitionStarted = MonoMs();
            if (hwnd)
                StartFrames(hwnd, TIMER_CONTENT_ANIM);
            Invalidate();
        }

        // ---------------------------------------------------------------- smooth scrolling
        // Input only moves a *target*; StepScrollers() (run once per painted frame, using the real frame time)
        // glides the visible position towards it. Pixel positions are snapped to whole device pixels when drawn.
        void KickScroll()
        {
            if (hwnd)
                StartFrames(hwnd, TIMER_SCROLL_ANIM);
            Invalidate();
        }

        void ScrollTo(float target)
        {
            panelScrollTarget = std::min(PanelScrollMax(), std::max(0.f, target));
            if (std::fabs(panelScrollTarget - panelScroll) < 0.05f)
            {
                panelScroll = panelScrollTarget;
                panelScrollStarted = 0;
                return;
            }
            panelScrollStarted = MonoMs();
            KickScroll();
        }

        float LapViewH() const { return std::max(40.f, ContentViewportBottom() - 12.f - kLapTop); }
        float LapMax() const { return std::max(0.f, (float)snap.laps.size() * kLapRow - 4.f - LapViewH()); }

        // calendar sliding: month grid (6 rows of 44), or the 4 x 3 year / decade grid (3 rows of 84)
        float CalGridH() const { return calView == 0 ? 264.f : 252.f; }
        bool CalStepAllowed(int dir) const
        {
            if (calView == 0)
            {
                const int idx = calYear * 12 + (calMonth - 1) + dir;
                return idx >= 1601 * 12 && idx <= 9998 * 12 + 11;
            }
            if (calView == 1)
                return calYear + dir >= 1601 && calYear + dir <= 9998;
            return yearBase + dir * 10 >= 1600 && yearBase + dir * 10 <= 9990;
        }
        void CalCommit(int dir)
        {
            if (calView == 0)
            {
                calMonth += dir;
                if (calMonth < 1)
                {
                    calMonth = 12;
                    --calYear;
                }
                if (calMonth > 12)
                {
                    calMonth = 1;
                    ++calYear;
                }
            }
            else if (calView == 1)
                calYear += dir;
            else
                yearBase += dir * 10;
        }
        // First day (days since 1970) of the first grid row of a month: the week that holds its 1st.
        long long CalBaseDays(int y, int m) const
        {
            return td::DaysFromCivil(y, m, 1) - ((WeekdayOf(y, m, 1) - FirstDayOfWeekSun() + 7) % 7);
        }
        // Rows between the first grid row of the committed month and that of the month `dir` away (negative for earlier).
        int CalMonthRows(int dir) const
        {
            int y = calYear, m = calMonth + dir;
            if (m < 1)
            {
                m = 12;
                --y;
            }
            else if (m > 12)
            {
                m = 1;
                ++y;
            }
            return (int)((CalBaseDays(y, m) - CalBaseDays(calYear, calMonth)) / 7);
        }
        // Wheel / touchpad. Month view: one wheel notch scrolls exactly one week row and a precision touchpad moves the
        // grid as far as the fingers (it settles on a whole row afterwards). Year / decade pages still move a page per notch.
        void CalWheel(float delta, bool discrete)
        {
            const float H = CalGridH();
            calDiscrete = discrete;
            float t;
            if (calView == 0)
                t = calSm.target - delta / (float)WHEEL_DELTA * (discrete ? kCalRow : kWheelPx);
            else
                t = calSm.target - delta / (float)WHEEL_DELTA * (discrete ? H : kWheelPx);
            const float lim = calView == 0 ? kCalRow * 14.f : H * 3.f;
            calSm.target = std::min(lim, std::max(-lim, t));
            calLastInput = MonoMs();
            KickScroll();
        }
        void CalSlide(int dir)
        { // arrow buttons: one month (month view) or one page
            calDiscrete = true;
            const float step = calView == 0 ? (float)CalMonthRows(dir) * kCalRow : (float)dir * CalGridH();
            const float lim = calView == 0 ? kCalRow * 14.f : CalGridH() * 3.f;
            calSm.target = std::min(lim, std::max(-lim, calSm.target + step));
            calLastInput = MonoMs();
            KickScroll();
        }
        void CalResetSlide() { calSm.Jump(0.f); }

        // Scrolls the notes editor by lines (a native EDIT can only move whole lines; the glide animates them).
        void EditorWheel(float delta)
        {
            const int slot = ScrollSlot();
            SelectEditorScrollSlot(slot);
            HWND e = slot >= 0 ? edits[slot] : nullptr;
            if (!e)
                return;
            if (!edSm.Active())
                edSm.Jump((float)SendMessageW(e, EM_GETFIRSTVISIBLELINE, 0, 0));
            const int total = (int)SendMessageW(e, EM_GETLINECOUNT, 0, 0);
            const int vis = std::max(1, (int)(RH(editRect[slot]) / (slot == E_NBODY ? bodyLineH : descLineH)));
            const float maxFirst = (float)std::max(0, total - vis);
            edSm.target = std::min(maxFirst, std::max(0.f, edSm.target - delta / (float)WHEEL_DELTA * 3.f));
            KickScroll();
        }

        void StepScrollers()
        {
            const ULONGLONG now = MonoMs();
            const float dt = lastStep ? std::min(50.f, (float)(now - lastStep)) : fclk::PeriodMs();
            lastStep = now;
            bool any = AdvanceTouchpadFling(dt);
            // Fingers on the pad: the content is the fingers' (1:1, no lag). Momentum after release: a light glide so the
            // integrated steps look fluid. Everything else keeps the usual glide.
            const float tau = tpFlingActive ? 30.f : (now - lastTouchpadTick < kTouchpadDirectMs ? 1.f : kGlideMs);

            if (panelScrollStarted)
            {
                const float mx = std::max(0.f, PanelScrollMax());
                if (!aboutA.Running(kAboutMs) && !helpA.Running(kAboutMs))
                    panelScrollTarget = std::min(panelScrollTarget, mx);
                Smooth m;
                m.pos = panelScroll;
                m.target = panelScrollTarget;
                if (m.Step(dt, tau))
                    any = true;
                else
                    panelScrollStarted = 0;
                panelScroll = std::min(m.pos, mx);
            }
            panelScroll = std::min(panelScroll, std::max(0.f, PanelScrollMax()));
            if (tab == 1)
            {
                lapSm.target = std::min(LapMax(), std::max(0.f, lapSm.target));
                any |= lapSm.Step(dt, tau);
                lapSm.pos = std::min(LapMax(), std::max(0.f, lapSm.pos));
            }
            if (tab == 4 && noteView == 1)
            {
                prevSm.target = std::min(PreviewMax(), std::max(0.f, prevSm.target));
                any |= prevSm.Step(dt, tau);
                prevSm.pos = std::min(PreviewMax(), std::max(0.f, prevSm.pos));
            }
            const int scrollSlot = ScrollSlot();
            SelectEditorScrollSlot(scrollSlot);
            if (scrollSlot >= 0 && edits[scrollSlot] && edSm.Active())
            {
                any |= edSm.Step(dt, tau * 0.8f);
                const int want = (int)std::lround(edSm.pos);
                const int cur = (int)SendMessageW(edits[scrollSlot], EM_GETFIRSTVISIBLELINE, 0, 0);
                if (want != cur)
                    SendMessageW(edits[scrollSlot], EM_LINESCROLL, 0, want - cur);
            }
            if (tab == 0 && (calSm.Active() || calSm.pos != 0.f))
            {
                const float H = CalGridH();
                const float unit = calView == 0 ? kCalRow : H; // settle on a whole row (month view) or page
                if (!calDiscrete && now - calLastInput > 110)
                    calSm.target = std::round(calSm.target / unit) * unit;
                any |= calSm.Step(dt, tau * 1.15f);
                if (calView == 0)
                { // the month in the header is the one the middle of the visible weeks belongs to
                    for (int guard = 0; guard < 4; ++guard)
                    {
                        const long long oldBase = CalBaseDays(calYear, calMonth);
                        const long long rowStart = oldBase + 7LL * (long long)std::floor(calSm.pos / kCalRow + 2.5f);
                        int ey, em, ed;
                        td::CivilFromDays(rowStart + 3, ey, em, ed);
                        if (ey == calYear && em == calMonth)
                            break;
                        if (ey < 1601 || ey > 9998)
                        {
                            calSm.Jump(0.f);
                            break;
                        }
                        calYear = ey;
                        calMonth = em;
                        const float shift = (float)((CalBaseDays(calYear, calMonth) - oldBase) / 7) * kCalRow;
                        calSm.pos -= shift;
                        calSm.target -= shift;
                    }
                }
                else
                    while (calSm.pos > H * 0.5f && CalStepAllowed(1))
                    {
                        CalCommit(1);
                        calSm.pos -= H;
                        calSm.target -= H;
                    }
                while (calView != 0 && calSm.pos < -H * 0.5f && CalStepAllowed(-1))
                {
                    CalCommit(-1);
                    calSm.pos += H;
                    calSm.target += H;
                }
                if (calView != 0 && !CalStepAllowed(1))
                {
                    calSm.target = std::min(calSm.target, 0.f);
                    calSm.pos = std::min(calSm.pos, 0.f);
                }
                if (calView != 0 && !CalStepAllowed(-1))
                {
                    calSm.target = std::max(calSm.target, 0.f);
                    calSm.pos = std::max(calSm.pos, 0.f);
                }
            }
            if (!any)
            {
                lastStep = 0;
                if (hwnd)
                    StopFrames(hwnd, TIMER_SCROLL_ANIM);
            }
        }

        void AdvanceScrollAnimation()
        {
            if (!hwnd || !IsWindowVisible(hwnd))
            {
                if (hwnd)
                    StopFrames(hwnd, TIMER_SCROLL_ANIM);
                lastStep = 0;
                return;
            }
            Invalidate(); // the glide itself is advanced while painting, in step with the display
        }

        // ---- precision touchpad: raw two-finger movement -> the same OnWheel path as a mouse wheel
        bool tpFlingActive = false, tpFlingHorizontal = false;
        float tpFlingVelocity = 0.f, tpFlingX = 0.f, tpFlingY = 0.f; // velocity in DIP/ms
        ULONGLONG tpFlingStarted = 0, tpFlingLastTick = 0;

        void StopTouchpadFling()
        {
            tpFlingActive = false;
            tpFlingVelocity = 0.f;
            tpFlingStarted = tpFlingLastTick = 0;
        }

        // Integrate release velocity over real frame time and decay it exponentially. Each small displacement
        // is still routed through OnWheel, so all existing surfaces/bounds retain their normal behavior.
        bool AdvanceTouchpadFling(float frameDt)
        {
            if (!tpFlingActive)
                return false;
            const ULONGLONG now = MonoMs();
            float dt = frameDt;
            if (tpFlingLastTick)
                dt = std::min(32.f, std::max(1.f, (float)(now - tpFlingLastTick)));
            else
                dt = std::min(32.f, std::max(1.f, dt));
            tpFlingLastTick = now;

            // Distance covered this frame, passed on as a fraction of a wheel step (nothing is rounded away).
            const float units = tpFlingVelocity * dt * ((float)WHEEL_DELTA / kWheelPx);
            ScrollUnits(units, tpFlingX, tpFlingY, tpFlingHorizontal, false);

            // Velocity decays exponentially (320 ms time constant): the speed fades out smoothly rather than stopping,
            // and a flick of ordinary speed coasts a few hundred DIPs.
            tpFlingVelocity *= std::exp(-dt / 320.f);
            if (now - tpFlingStarted >= 2200 || std::fabs(tpFlingVelocity) < 0.012f)
            {
                StopTouchpadFling();
                return true;
            }
            return true;
        }

        void OnTouchpadScroll(float dx, float dy, float x, float y) override
        {
            StopTouchpadFling();                           // a new finger movement always takes control from the old fling
            const float k = (float)WHEEL_DELTA / kWheelPx; // DIP -> wheel units (kept fractional)
            if (y < 47.f)                                  // over the tab bar: horizontal movement scrolls the tabs
                ScrollUnits(-dx * k, x, y, true, false);
            else
                ScrollUnits(dy * k, x, y, false, false);
            KickScroll();
        }
        void OnTouchpadScrollEnd(float vx, float vy, float x, float y) override
        {
            StopTouchpadFling();
            const bool bar = y < 47.f;
            // Convert centroid velocity to the wheel-delta direction used by ScrollUnits.
            const float v = bar ? -vx : vy;
            if (std::fabs(v) < 0.03f) // a slow release (under ~10 DIPs of coasting) just stops where the fingers left it
                return;
            tpFlingActive = true;
            tpFlingHorizontal = bar;
            tpFlingVelocity = std::min(1.6f, std::max(-1.6f, v)); // coasting distance is about velocity x 320 ms

            tpFlingX = x;
            tpFlingY = y;
            tpFlingStarted = tpFlingLastTick = MonoMs();
            KickScroll();
        }

        // ---- touch / pen
        int PointerPanAxisAt(float, float y) const override
        {
            if (y < 48.f)
                return TabMax() > 0.5f ? 2 : 0;
            if (y >= ContentViewportBottom())
                return 0;
            if (tab == 1)
                return (y >= kLapRegionTop && LapMax() > 0.5f) ? 1 : 0;
            if (tab == 4 && noteView == 2)
                return 0;
            if (tab == 4 && noteView == 1)
                return (y >= 88.f && PreviewMax() > 0.5f) ? 1 : 0;
            return PanelScrollMax() > 0.5f ? 1 : 0;
        }

        void OnPointerPan(float dx, float dy, float, float) override
        {
            if (pointerPanAxis == 2)
            { // tab bar follows the finger / pen
                tabScrollA.Set(std::min(TabMax(), std::max(0.f, TabScrollNow() - dx)));
                Invalidate();
                return;
            }
            const ULONGLONG now = MonoMs();
            const float dtMs = panLastTick ? std::max(1.f, (float)(now - panLastTick)) : 16.f;
            panLastTick = now;
            panVelocity = 0.6f * panVelocity + 0.4f * (dy / dtMs);
            // Direct manipulation tracks the finger/pen 1:1; momentum is added when it is lifted.
            if (tab == 1 && pointerDownY >= kLapRegionTop)
            {
                lapSm.Jump(std::min(LapMax(), std::max(0.f, lapSm.pos - dy)));
                Invalidate();
                return;
            }
            if (tab == 4 && noteView == 1)
            {
                prevSm.Jump(std::min(PreviewMax(), std::max(0.f, prevSm.pos - dy)));
                Invalidate();
                return;
            }
            const float target = std::min(PanelScrollMax(), std::max(0.f, panelScroll - dy));
            panelScroll = panelScrollFrom = panelScrollTarget = target;
            panelScrollStarted = 0;
            Invalidate();
        }

        void OnPointerPanEnd() override
        {
            const ULONGLONG now = MonoMs();
            const bool fresh = panLastTick && now - panLastTick < 90; // a rested finger carries no momentum
            const float fling = fresh ? -panVelocity * 260.f : 0.f;
            panLastTick = 0;
            panVelocity = 0.f;
            if (pointerPanAxis != 1 || std::fabs(fling) < 8.f)
                return;
            if (tab == 1)
                lapSm.target = std::min(LapMax(), std::max(0.f, lapSm.pos + fling));
            else if (tab == 4 && noteView == 1)
                prevSm.target = std::min(PreviewMax(), std::max(0.f, prevSm.pos + fling));
            else
            {
                panelScrollTarget = panelScroll;
                ScrollTo(panelScroll + fling);
                return;
            }
            KickScroll();
        }

        void ResizePanelToContent()
        {
            // Historical name: content may change, but the flyout height never follows the selected page.
            if (!hwnd)
                return;
            snap = td::g_eng.Snapshot();
            const float maxScroll = PanelScrollMax();
            panelScroll = std::min(std::max(0.f, panelScroll), maxScroll);
            panelScrollTarget = std::min(std::max(0.f, panelScrollTarget), maxScroll);
            if (std::fabs(panelScrollTarget - panelScroll) < 0.1f)
            {
                panelScroll = panelScrollTarget;
                panelScrollStarted = 0;
                StopFrames(hwnd, TIMER_SCROLL_ANIM);
            }
            Invalidate();
        }

        // ---------------------------------------------------------------- show / hide
        void ShowPanel(bool noAct, bool withNotif = false)
        {
            POINT cur{};
            GetCursorPos(&cur);
            HMONITOR mon = MonitorFromPoint(cur, MONITOR_DEFAULTTOPRIMARY);
            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);
            if (!mon || !GetMonitorInfoW(mon, &mi))
                return;
            if (!IsWindowVisible(hwnd)) // a hidden window is parked on the target monitor to learn its DPI
                SetWindowPos(hwnd, nullptr, mi.rcWork.left + 20, mi.rcWork.top + 20, 50, 50, SWP_NOZORDER | SWP_NOACTIVATE);
            UINT nd = GetDpiForWindow(hwnd);
            if (nd && nd != dpi)
            {
                dpi = nd;
                ReleaseTarget();
            }
            currentFade = 1.f;
            StopTouchpadFling();
            StopFrames(hwnd, TIMER_STACK_ANIM);
            todoDropOpen = false; // a fresh start for the Tasks input
            todoDropK = 0.f;
            todoDropStart = 0;
            todoEditId = 0;
            SetWindowTextW(edits[E_TODO], L"");
            noteSearchOpen = false; // the note list starts without its search box
            nsK = 0.f;
            nsStart = 0;
            SetWindowTextW(edits[E_NSEARCH], L"");
            StopFrames(hwnd, TIMER_TODO_ANIM);
            stackMode = withNotif; // stacked: collapse chevron in the tab bar, slides in from the right
            collapsed = withNotif && Wh_GetIntValue(L"stackCollapsed", 0) != 0;
            stackK = collapsed ? 1.f : 0.f;
            ApplyComposition();
            snap = td::g_eng.Snapshot();

            SYSTEMTIME now;
            GetLocalTime(&now);
            additionalClocks = ReadAdditionalClocks(); // follow the current Windows Additional Clocks settings
            calView = 0;
            calYear = now.wYear;
            calMonth = now.wMonth;
            calSelY = now.wYear;
            calSelM = now.wMonth;
            calSelD = now.wDay;
            alarmEditing = false;
            lapSm.Jump(0.f);
            prevSm.Jump(0.f);
            edSm.Jump(0.f);
            edScrollSlot = -1;
            CalResetSlide();
            panVelocity = 0.f;
            panLastTick = 0;
            if (noteView == 2)
                noteView = 1; // reopen on the preview, never mid-edit
            docValid = false;
            noteDelArmedUntil = 0;
            InstallWheelHook();
            panelScroll = panelScrollFrom = panelScrollTarget = 0.f;
            panelScrollStarted = 0;
            StopFrames(hwnd, TIMER_SCROLL_ANIM);
            hoverId = hoverParam = 0;
            hoverTracks.clear();
            InitTabAnim();
            noActMode = noAct;
            shownAt = MonoMs();
            if (tickMs != 100)
            { // open: back to the fast tick right away
                tickMs = 100;
                SetTimer(hwnd, TIMER_TICK, 100, nullptr);
            }
            int topLine = 0;
            dockTop = TaskbarOnTop(mon, mi, topLine);
            panelWorkBottom = dockTop ? topLine : TaskbarBandTop(mon, mi, Scale()); // never below the area a (possibly auto-hidden) taskbar occupies
            if (!timerPeriodActive)
            { // finer timer resolution while the panel is open keeps scrolling and sliding even
                timeBeginPeriod(1);
                timerPeriodActive = true;
            }

            const float scale = Scale();
            const float workH = (float)(dockTop ? mi.rcWork.bottom - panelWorkBottom : panelWorkBottom - mi.rcWork.top) / scale;
            panelH = std::min(kPanelH + CalendarClockOffset(), std::max(140.f, workH - 24.f));
            const int w = (int)std::lround(kPanelW * scale), h = (int)std::lround((collapsed ? CollapsedH() : panelH) * scale);
            const int margin = (int)std::lround(12.f * scale);
            const int x = FlyoutLeft(mi, w, margin);
            const int y = dockTop ? panelWorkBottom + margin : std::max(static_cast<int>(mi.rcWork.top), panelWorkBottom - h - margin);
            slideHorizontal = withNotif && td::g_set.panelX.load() == 0; // moved off the corner: the stack rises from the taskbar instead
            slideClipX = mi.rcMonitor.right;
            slideUseClip = !slideHorizontal || MonitorOnRight(mi);
            if (slideHorizontal)
            { // the stack slides in from the right edge: no taskbar to slide out from behind
                slideTaskbar = nullptr;
                slideUnder = false;
                slideClipY = panelWorkBottom;
            }
            else if (!(IsWindowVisible(hwnd) && panelAnimation == PanelAnimationState::Closing))
                FindSlideTaskbar(mon, mi); // a panel re-opened mid-close keeps the taskbar it is already sliding behind
            holdCloak = withNotif;         // stacked: stay invisible until the card above is ready too
            BeginOpenAnimation(x, y, w, h, noAct);
            holdCloak = false;
            RouteTouchpadTo(hwnd); // the panel is on screen now: take the touchpad registration
            if (withNotif)
                NotifOpenStacked(mon, mi, x, y, w, panelWorkBottom, noAct);
            ReleaseCloak(); // (also when there was no card to wait for)
        }

        void HidePanel()
        {
            CancelDrags();
            FlushNote();
            StopPreviewSound();
            BeginCloseAnimation();
            NotifCloseStacked(); // after the panel's own close has started, so both share one start time
        }

        void Toggle(bool noAct)
        {
            if (IsOpen())
                HidePanel();
            else
            {
                NotifCloseStandalone();
                ShowPanel(noAct, td::g_set.notifMode.load() == 1); // "Above WinKlok": the clock opens the whole stack
            }
        }

        void StopPreviewSound()
        {
            if (!snd::g_ringing)
                snd::Stop();
        }
        void PreviewSound(int sound)
        {
            if (!snd::g_ringing)
                snd::Play(sound, false);
        }

        // ---------------------------------------------------------------- tick
        void AddAlertFor(const td::RingEvent &e);                  // defined below
        void AddMissedAlert(const std::vector<td::MissedItem> &m); // defined below
        void KeepAlertsPlaced();                                   // defined below

        UINT tickMs = 100; // current interval of TIMER_TICK

        // While the panel is open it needs the fast tick (animations, touchpad routing). While it is hidden the
        // tick only has to be there when the next timer or alarm is due (and at least once a second).
        void UpdateTickInterval()
        {
            UINT want = 100;
            if (!IsWindowVisible(hwnd))
            {
                const long long d = td::g_eng.MsUntilNextDue();
                want = d < 0 ? 1000u : (UINT)std::min<long long>(1000, std::max<long long>(15, d));
            }
            if (want != tickMs)
            {
                tickMs = want;
                SetTimer(hwnd, TIMER_TICK, want, nullptr);
            }
        }

        void OnTick()
        {
            auto evs = td::g_eng.Tick();
            for (auto &e : evs)
                AddAlertFor(e);
            {
                auto missedNow = td::g_eng.TakeMissed(); // one popup for everything that was missed
                if (!missedNow.empty())
                    AddMissedAlert(missedNow);
            }
            UpdateTickInterval();
            KeepAlertsPlaced();
            NotifPoll();
            if (!IsWindowVisible(hwnd))
                return;
            {
                POINT cp{};
                if (GetCursorPos(&cp))
                {
                    HWND at = WindowFromPoint(cp);
                    if (at && IsScrollEdit(at) && IsWindowVisible(at))
                        RouteTouchpadTo(at);
                    else if (at == hwnd)
                        RouteTouchpadTo(hwnd);
                }
            }
            if (!evs.empty())
                ResizePanelToContent();
            ++tickCount;
            if (noActMode)
            {
                HWND fg = GetForegroundWindow();
                if (fg == hwnd || (fg && IsChild(hwnd, fg)))
                    noActMode = false;
                else if (MonoMs() - shownAt > 800 && !IsShellFlyoutWindow(fg))
                {
                    HidePanel();
                    return;
                }
            }
            const ULONGLONG now = MonoMs();
            if (!statusMsg.empty() && now >= statusUntil)
            {
                statusMsg.clear();
                statusStarted = 0;
                statusTimerActive = false;
                StopFrames(hwnd, TIMER_STATUS_ANIM);
                ResizePanelToContent();
            }
            else if (!statusMsg.empty() && statusUntil - now <= 280 && !statusTimerActive)
            {
                StartFrames(hwnd, TIMER_STATUS_ANIM);
                statusTimerActive = true;
            }
            if (noteDelArmedUntil && now >= noteDelArmedUntil)
            {
                noteDelArmedUntil = 0;
                noteDelArmedId = 0;
                Invalidate();
            }
            if ((todoDelArmedUntil && now >= todoDelArmedUntil) || (todoClearArmedUntil && now >= todoClearArmedUntil))
            {
                if (todoDelArmedUntil && now >= todoDelArmedUntil)
                {
                    todoDelArmedUntil = 0;
                    todoDelArmedId = 0;
                }
                if (todoClearArmedUntil && now >= todoClearArmedUntil)
                    todoClearArmedUntil = 0;
                Invalidate();
            }
            if (tab == TAB_CAL && evView == 0 && td::g_set.showSeconds.load())
            { // the seconds clock repaints exactly when the second changes
                SYSTEMTIME st{};
                GetLocalTime(&st);
                if (st.wSecond != lastSecShown)
                {
                    lastSecShown = st.wSecond;
                    Invalidate();
                }
            }
            if (tab == 1 || tab == 2 || tab == 3 || !statusMsg.empty() || tickCount % 10 == 0)
                Invalidate();
        }

        // ---------------------------------------------------------------- edits
        int GetEditInt(int slot)
        {
            wchar_t b[16] = {};
            GetWindowTextW(edits[slot], b, 16);
            return (int)wcstol(b, nullptr, 10);
        }
        void SetEditInt(int slot, int v) { SetWindowTextW(edits[slot], Two(v).c_str()); }
        void StepEdit(int slot, int delta, int lo, int hi)
        {
            int v = GetEditInt(slot) + delta;
            if (v > hi)
                v = lo;
            if (v < lo)
                v = hi;
            SetEditInt(slot, v);
            Invalidate();
        }
        void UseEdit(int slot, D2D1_RECT_F field, float padX, float padY)
        {
            const bool focus = GetFocus() == edits[slot];
            RoundFill(field, 6.f, pal.field);
            RoundStroke(field, 6.f, focus ? pal.accent : pal.border, focus ? 2.f : 1.f);
            editRect[slot] = Inset(field, padX, padY);
            editWant[slot] = true;
        }
        void ApplyEdits()
        {
            const float scale = Scale();
            const float offset = SnapPx(ContentTransitionOffset() - panelScroll);
            const float viewportTop = 48.f, viewportBottom = ContentViewportBottom();
            const bool hold = false; // the panel slides instead of fading, so native children can always be shown
            for (int i = 0; i < E_COUNT; ++i)
            {
                if (!edits[i])
                    continue;
                if (editWant[i] && !hold)
                {
                    D2D1_RECT_F rr = editRect[i];
                    rr.top += offset;
                    rr.bottom += offset;
                    if (rr.top < viewportTop || rr.bottom > viewportBottom)
                    {
                        if (IsWindowVisible(edits[i]))
                            ShowWindow(edits[i], SW_HIDE);
                        continue;
                    }
                    RECT px{(LONG)std::lround(rr.left * scale), (LONG)std::lround(rr.top * scale),
                            (LONG)std::lround(RW(rr) * scale), (LONG)std::lround(RH(rr) * scale)}; // x, y, w, h
                    if (!IsWindowVisible(edits[i]) || memcmp(&px, &editLast[i], sizeof(RECT)) != 0)
                    {
                        SetWindowPos(edits[i], HWND_TOP, px.left, px.top, px.right, px.bottom, SWP_NOACTIVATE | SWP_SHOWWINDOW);
                        editLast[i] = px;
                    }
                    if (pendingFocus == i && IsWindowVisible(edits[i]))
                    {
                        SetFocus(edits[i]);
                        pendingFocus = -1;
                    }
                }
                else if (IsWindowVisible(edits[i]))
                {
                    ShowWindow(edits[i], SW_HIDE);
                }
            }
        }

        float HitTestY(float y) const override
        {
            if (y < 48.f)
                return y; // the tab strip stays in screen coordinates; only the page scrolls
            if (y >= ContentViewportBottom())
                return 1000000.f;
            return y + panelScroll - ContentTransitionOffset();
        }

        // ---------------------------------------------------------------- painting
        // Whole device pixels: sub-pixel translation makes text shimmer while content moves.
        float SnapPx(float dip) const
        {
            const float sc = Scale();
            return std::round(dip * sc) / sc;
        }

        void Paint() override
        {
            if (tab == TAB_SW || tab == TAB_TIMER || tab == TAB_ALARM) // only these pages read the engine state
                snap = td::g_eng.Snapshot();
            StepScrollers();
            for (int i = 0; i < E_COUNT; ++i)
                editWant[i] = false;
            drawOpacity = 1.f;
            if (collapsed && stackK > 0.98f)
            { // folded into the strip: the page and its native text fields are hidden
                PaintCollapsedStrip();
                ApplyEdits();
                return;
            }
            PaintTabs();

            // The page is clipped independently from the fixed tab strip and status line.
            const float viewportBottom = ContentViewportBottom();
            D2D1_MATRIX_3X2_F originalTransform{};
            rt->GetTransform(&originalTransform);
            rt->PushAxisAlignedClip(RF(0, 47.f, kPanelW, std::max(1.f, viewportBottom - 47.f)), D2D1_ANTIALIAS_MODE_ALIASED);
            D2D1_MATRIX_3X2_F contentTransform = originalTransform;
            contentTransform._32 += SnapPx(ContentTransitionOffset() - panelScroll);
            rt->SetTransform(&contentTransform);
            drawOpacity = ContentTransitionOpacity();
            switch (tab)
            {
            case 0:
                if (evView == 1)
                    PaintEventDay();
                else if (evView == 2)
                    PaintEventForm();
                else
                    PaintCalendar();
                break;
            case 1:
                PaintStopwatch();
                break;
            case 2:
                PaintTimer();
                break;
            case 3:
                PaintAlarm();
                break;
            case TAB_NOTES:
                PaintNotes();
                break;
            case TAB_TODO:
                PaintTodo();
                break;
            default:
                if (settingsSub == 1)
                    PaintCalSettings();
                else if (settingsSub == 2)
                    PaintNotifSettings();
                else if (settingsSub == 3)
                    PaintGeneralSettings();
                else
                    PaintSettings();
                break;
            }
            rt->SetTransform(&originalTransform);
            rt->PopAxisAlignedClip();
            drawOpacity = 1.f;

            const float maxScroll = PanelScrollMax();
            if (maxScroll > 0.5f)
            { // quiet scroll thumb
                const float trackTop = 54.f, trackH = std::max(12.f, viewportBottom - 6.f - trackTop);
                const float thumbH = std::min(trackH, std::max(24.f, trackH * ((viewportBottom - 48.f) / (ContentBottomEstimate() - 48.f))));
                const float thumbY = trackTop + (trackH - thumbH) * (panelScroll / maxScroll);
                RoundFill(RF(kPanelW - 6.f, trackTop, 2.f, trackH), 1.f, pal.border);
                RoundFill(RF(kPanelW - 6.f, thumbY, 2.f, thumbH), 1.f, pal.sub);
            }
            if (!statusMsg.empty() && tab != 0)
                Text(statusMsg, RF(16, panelH - 26, kPanelW - 32, 18), 11.5f, 400, Fade(pal.sub, StatusOpacity()), 1, 1);
            ApplyEdits();
        }

        void PaintTabs()
        {
            const float sc = TabScrollNow();
            rt->PushAxisAlignedClip(RF(0, 0, TabBarW(), kTabH), D2D1_ANTIALIAS_MODE_ALIASED);
            for (int n = 0; n < kTabs; ++n)
            {
                const int i = kTabOrder[n];
                if (!TabVisible(i))
                    continue;
                D2D1_RECT_F r = RF(tabX[i] - sc + 3, 5, tabW[i] - 6, 34);
                const bool sel = tab == i;
                const float hov = HoverAmount(ID_TAB, i);
                if (!sel && hov > 0.001f)
                    RoundFill(r, 6.f, Fade(pal.cardHover, hov));
                Text(kTabNames[i], r, 12.5f, sel ? 600 : 400, sel ? pal.accent : pal.text, 1, 1);
                D2D1_RECT_F h = r; // only the visible part of a partly scrolled tab is clickable
                h.left = std::max(h.left, 0.f);
                h.right = std::min(h.right, TabBarW());
                if (h.right > h.left)
                    AddHit(h, ID_TAB, i);
            }
            RoundFill(RF(indXA.Value(kTabAnimMs, false) - sc, 40, indWA.Value(kTabAnimMs, false), 3), 1.5f, pal.accent);
            rt->PopAxisAlignedClip();
            if (stackMode) // fold the panel away so the notifications above get its room
                FlatIcon(RF(kPanelW - 36.f, 6, 30, 34), ID_STACK_TOGGLE, 0, L"\uE70D", 12.f);
            Line(0, 46.5f, kPanelW, 46.5f, pal.border, 1.f);
        }

        // ---- calendar --------------------------------------------------------------------------
        // Month view: continuous weeks. Row r (0 = the week holding the 1st of the committed month) is drawn relative
        // to the clipped grid top, so the grid moves one week at a time and the next month continues below.
        void PaintCalRows(float offset, const SYSTEMTIME &now, float clipTop, float clipBottom)
        {
            const int fdow = FirstDayOfWeekSun(), weekRule = FirstWeekRule();
            const long long base = CalBaseDays(calYear, calMonth);
            const int r0 = (int)std::floor(offset / kCalRow) - 1;
            EnsureOcc(base + 7LL * r0, base + 7LL * (r0 + 10));
            for (int r = r0; r <= r0 + 9; ++r)
            {
                const float cy = clipTop + 2.f + (float)r * kCalRow + 22.f - offset;
                if (cy < clipTop - 22.f || cy > clipBottom + 22.f)
                    continue; // outside the visible window
                const long long rowStart = base + 7LL * r;
                int y0, m0, d0;
                td::CivilFromDays(rowStart, y0, m0, d0);
                if (y0 < 1601 || y0 > 9998)
                    continue;
                if (td::g_set.showWeeks.load())
                    Text(std::to_wstring(td::WeekNumberOfRow(rowStart, fdow, weekRule)), RF(kCalWeekX, cy - 18, kCalWeekW, 36), 12.f, 400,
                         Fade(pal.accent, 0.8f), 1, 1);
                for (int c = 0; c < 7; ++c)
                {
                    int y, m, d;
                    td::CivilFromDays(rowStart + c, y, m, d);
                    const bool inMonth = (y == calYear && m == calMonth);
                    const float cx = CalGridX() + (float)c * CalCell() + CalCell() / 2;
                    const int code = y * 10000 + m * 100 + d;
                    const bool isToday = (y == now.wYear && m == now.wMonth && d == now.wDay);
                    const bool isSel = (y == calSelY && m == calSelM && d == calSelD);
                    const float hov = HoverAmount(ID_CAL_CELL, code);
                    Col fg = inMonth ? pal.text : Fade(pal.sub, 0.55f);
                    if (isToday)
                    {
                        Circle(cx, cy, 18.f, pal.accent);
                        fg = pal.onAccent;
                    }
                    else if (hov > 0.001f)
                        Circle(cx, cy, 18.f, Fade(pal.cardHover, hov));
                    if (isSel && !isToday)
                        CircleStroke(cx, cy, 17.f, pal.accent, 2.f);
                    DayRing(rowStart + c, cx, cy);
                    if (hoverId == ID_CAL_CELL && hoverParam == code)
                    {
                        hoverCx = cx;
                        hoverCy = cy;
                        hoverCellSeen = true;
                    }
                    Text(std::to_wstring(d), RF(cx - CalCell() / 2, cy - 18, CalCell(), 36), 13.5f, isToday ? 600 : 400, fg, 1, 1);
                    if (cy > clipTop && cy < clipBottom)
                        AddHit(RF(cx - CalCell() / 2, cy - 22, CalCell(), 44), ID_CAL_CELL, code);
                }
            }
        }

        // One page of the year / decade views, drawn `shift` px below its resting place so pages can slide.
        // view 1: the months of `year`; view 2: the 12 years starting at ybase - 1.
        void PaintCalPage(int view, int year, int month, int ybase, float shift, const SYSTEMTIME &now,
                          float clipTop, float clipBottom)
        {
            (void)month; // the month view is painted by PaintCalRows; this draws the 4 x 3 year / decade pages
            // 4 x 3 grid: 79-wide cells with 8 gaps fill the 340 content width exactly.
            for (int i = 0; i < 12; ++i)
            {
                const int c = i % 4, r = i / 4;
                D2D1_RECT_F cell = RF(16.f + c * 87, clipTop + 4.f + r * 84 + shift, 79, 76);
                if (cell.bottom < clipTop || cell.top > clipBottom)
                    continue;
                std::wstring label;
                bool cur, dim = false;
                int param;
                if (view == 1)
                {
                    SYSTEMTIME st{};
                    st.wYear = (WORD)year;
                    st.wMonth = (WORD)(i + 1);
                    st.wDay = 1;
                    label = DateStr(st, L"MMM");
                    cur = (year == now.wYear && i + 1 == now.wMonth);
                    param = i + 1;
                }
                else
                {
                    param = ybase - 1 + i;
                    label = std::to_wstring(param);
                    cur = (param == now.wYear);
                    dim = (param < ybase || param > ybase + 9);
                }
                const float hov = HoverAmount(ID_CAL_CELL, param);
                RoundFill(cell, 8.f, cur ? pal.accent : Mix(pal.card, pal.cardHover, hov));
                if (!cur)
                    RoundStroke(cell, 8.f, pal.border, 1.f);
                Text(label, cell, 14.f, 600, cur ? pal.onAccent : (dim ? pal.sub : pal.text), 1, 1);
                const float mid = (cell.top + cell.bottom) * 0.5f;
                if (mid > clipTop && mid < clipBottom)
                    AddHit(cell, ID_CAL_CELL, param);
            }
        }

        // Sync button: the arrows turn while the worker syncs (or for at least one turn after a press). Whole turns only, eased,
        // so the icon always comes to rest upright. Returns the angle in degrees.
        ULONGLONG syncSpinStart = 0, syncSpinMin = 0, syncStopCycle = 0;
        bool syncSpinning = false;
        float SyncSpinAngle()
        {
            const ULONGLONG now = MonoMs();
            const bool want = cal::g_syncing.load() || now < syncSpinMin;
            if (!syncSpinning)
            {
                if (!want)
                    return 0.f;
                syncSpinning = true;
                syncSpinStart = now;
                syncStopCycle = ~0ULL;
            }
            const ULONGLONG cyc = (now - syncSpinStart) / 900;
            if (want)
                syncStopCycle = ~0ULL;
            else if (syncStopCycle == ~0ULL)
                syncStopCycle = cyc + 1; // finish the turn that is under way
            if (!want && cyc >= syncStopCycle)
            {
                syncSpinning = false;
                return 0.f;
            }
            StartFrames(hwnd, TIMER_SYNC_SPIN);
            return 360.f * EaseInOutCubic((float)((now - syncSpinStart) % 900) / 900.f);
        }

        void PaintCalendar()
        {
            SYSTEMTIME now{}, utc{};
            GetLocalTime(&now);
            GetSystemTime(&utc);
            const CalLayout cl = CalLay();
            hoverCellSeen = false;
            const bool gSync = cal::g_mode.load() == 1;
            // Date row: the date on the left, then (Google mode) the sync button and the new-event "+" flush with the right margin.
            Text(FitText(DateStr(now, L"dddd, MMMM d"), 20.f, 600, gSync ? 270.f : 300.f), RF(16, cl.date, gSync ? 276.f : 306.f, 32), 20.f, 600, pal.text, 0, 1);
            FlatIcon(RF(322, cl.date - 1.f, 34, 34), ID_CAL_NEW, 0, L"\uE710");
            if (gSync)
            { // manual sync, Google mode only: a quiet round button
                const float cx = 306.f, cy = cl.date + 16.f, d = 28.f, hov = HoverAmount(ID_CAL_SYNC);
                const D2D1_RECT_F sb = RF(cx - d / 2, cy - d / 2, d, d);
                Circle(cx, cy, d / 2, Mix(pal.card, pal.cardHover, hov));
                CircleStroke(cx, cy, d / 2 - 0.5f, Mix(pal.border, pal.accent, 0.45f * hov), 1.f);
                const float ang = SyncSpinAngle() * 3.14159265f / 180.f, cs = std::cos(ang), sn = std::sin(ang);
                D2D1_MATRIX_3X2_F m0{}, m = {};
                rt->GetTransform(&m0);
                const float tx = cx - cx * cs + cy * sn, ty = cy - cx * sn - cy * cs; // rotation about the button centre, then the page transform
                m._11 = cs * m0._11 + sn * m0._21;
                m._12 = cs * m0._12 + sn * m0._22;
                m._21 = -sn * m0._11 + cs * m0._21;
                m._22 = -sn * m0._12 + cs * m0._22;
                m._31 = tx * m0._11 + ty * m0._21 + m0._31;
                m._32 = tx * m0._12 + ty * m0._22 + m0._32;
                rt->SetTransform(&m);
                Text(L"\uE895", sb, 13.f, 400, Mix(pal.text, pal.accent, 0.5f * hov), 1, 1, true);
                rt->SetTransform(&m0);
                AddHit(sb, ID_CAL_SYNC);
            }
            if (td::g_set.showSeconds.load())
                Text(td::FmtTimeSec(now), RF(16, cl.sec, 340, 36), 26.f, 600, pal.text, 0, 1); // like the Windows 11 flyout; OnTick repaints it every second

            // Same hierarchy as the Windows 11 flyout: date, additional clocks, then the month calendar.
            for (size_t i = 0; i < additionalClocks.size(); ++i)
            {
                const float y = cl.clk + (float)i * kCalClockRowH;
                const std::wstring value = FormatAdditionalClock(additionalClocks[i], utc, now);
                Text(FitText(additionalClocks[i].label, 12.5f, 400, 136.f),
                     RF(16.f, y, 136.f, kCalClockRowH), 12.5f, 400, pal.text, 0, 1);
                Text(FitText(value, 12.5f, 400, 200.f),
                     RF(156.f, y, 200.f, kCalClockRowH), 12.5f, 400, pal.text, 2, 1);
            }

            std::wstring title;
            if (calView == 0)
            {
                SYSTEMTIME st{};
                st.wYear = (WORD)calYear;
                st.wMonth = (WORD)calMonth;
                st.wDay = 1;
                title = DateStr(st, L"MMMM yyyy");
            }
            else if (calView == 1)
                title = std::to_wstring(calYear);
            else
                title = std::to_wstring(yearBase) + L" \u2013 " + std::to_wstring(yearBase + 9);
            D2D1_RECT_F hdr = RF(10, cl.hdr, 230, 34);
            const float hh = HoverAmount(ID_CAL_HDR);
            if (hh > 0.001f)
                RoundFill(hdr, 6.f, Fade(pal.cardHover, hh));
            Text(title, Inset(hdr, 8, 0), 15.f, 600, pal.text, 0, 1);
            AddHit(hdr, ID_CAL_HDR);
            { // "today": a small target left of the month arrows
                const D2D1_RECT_F tr = RF(250, cl.hdr, 34, 34);
                const float th = HoverAmount(ID_CAL_TODAY), tx = 267.f, ty = cl.hdr + 17.f;
                if (th > 0.001f)
                    RoundFill(tr, 6.f, Fade(pal.cardHover, th));
                CircleStroke(tx, ty, 5.5f, pal.text, 1.3f);
                Circle(tx, ty, 1.8f, pal.text);
                Line(tx, ty - 9.f, tx, ty - 6.f, pal.text, 1.3f);
                Line(tx, ty + 6.f, tx, ty + 9.f, pal.text, 1.3f);
                Line(tx - 9.f, ty, tx - 6.f, ty, pal.text, 1.3f);
                Line(tx + 6.f, ty, tx + 9.f, ty, pal.text, 1.3f);
                AddHit(tr, ID_CAL_TODAY);
            }
            FlatIcon(RF(286, cl.hdr, 34, 34), ID_CAL_PREV, 0, L"\uE70E");
            FlatIcon(RF(322, cl.hdr, 34, 34), ID_CAL_NEXT, 0, L"\uE70D");

            if (calView == 0)
            {
                const int fdow = FirstDayOfWeekSun();
                for (int c = 0; c < 7; ++c)
                {
                    std::wstring n = WeekdayName((fdow + c) % 7, L"ddd");
                    if (n.size() > 2)
                        n.resize(2);
                    Text(n, RF(CalGridX() + c * CalCell(), cl.wd, CalCell(), 22), 12.f, 400, Fade(pal.accent, 0.8f), 1, 1);
                }
                if (td::g_set.showWeeks.load())
                    Text(L"Wk", RF(kCalWeekX, cl.wd, kCalWeekW, 22), 12.f, 400, Fade(pal.accent, 0.8f), 1, 1);
            }

            // Pages above / below the committed one slide through a clipped window, like the Windows calendar.
            const float H = CalGridH();
            const float clipTop = calView == 0 ? cl.grid : cl.wd + 14.f; // (the year and decade pages have no weekday row)
            const float clipBottom = clipTop + H + (calView == 0 ? 2.f : 8.f);
            const float off = SnapPx(calSm.pos);
            rt->PushAxisAlignedClip(RF(0, clipTop, kPanelW, clipBottom - clipTop), D2D1_ANTIALIAS_MODE_ALIASED);
            if (calView == 0)
                PaintCalRows(off, now, clipTop, clipBottom);
            for (int k = -1; k <= 1 && calView != 0; ++k)
            {
                int y = calYear, m = calMonth, yb = yearBase;
                if (calView == 1)
                {
                    y += k;
                    if (y < 1601 || y > 9998)
                        continue;
                }
                else
                {
                    yb += k * 10;
                    if (yb < 1600 || yb > 9990)
                        continue;
                }
                PaintCalPage(calView, y, m, yb, (float)k * H - off, now, clipTop, clipBottom);
            }
            rt->PopAxisAlignedClip();
            PaintHoverCard();
        }

        void CalClick(int id, int param)
        {
            SYSTEMTIME now;
            GetLocalTime(&now);
            if (id == ID_CAL_HDR)
            {
                CalResetSlide();
                if (calView == 0)
                    calView = 1;
                else if (calView == 1)
                {
                    calView = 2;
                    yearBase = calYear / 10 * 10;
                }
                else
                    calView = 0;
            }
            else if (id == ID_CAL_PREV || id == ID_CAL_NEXT)
            {
                const int dir = id == ID_CAL_NEXT ? 1 : -1;
                if (CalStepAllowed(dir))
                    CalSlide(dir); // slides one page; the month / year / decade commits mid-way
                return;
            }
            else if (id == ID_CAL_CELL)
            {
                if (calView != 0)
                    CalResetSlide();
                if (calView == 0)
                {
                    calSelY = param / 10000;
                    calSm.Jump(0.f);
                    calSelM = (param / 100) % 100;
                    calSelD = param % 100;
                    calYear = calSelY;
                    calMonth = calSelM;
                    // Double-click (same place, within the system double-click time) opens the event editor for the date of the first click.
                    POINT pt{};
                    GetCursorPos(&pt);
                    const ULONGLONG nowTick = MonoMs();
                    if (lastClkDay && nowTick - lastClkTick <= (ULONGLONG)GetDoubleClickTime() &&
                        std::abs(pt.x - lastClkPt.x) <= GetSystemMetrics(SM_CXDOUBLECLK) && std::abs(pt.y - lastClkPt.y) <= GetSystemMetrics(SM_CYDOUBLECLK))
                    {
                        const long long d = lastClkDay;
                        lastClkDay = 0;
                        OpenDayEditor(d);
                        return;
                    }
                    lastClkDay = td::DaysFromCivil(calSelY, calSelM, calSelD);
                    lastClkTick = nowTick;
                    lastClkPt = pt;
                }
                else if (calView == 1)
                {
                    calMonth = param;
                    calView = 0;
                }
                else
                {
                    calYear = param;
                    calView = 1;
                }
            }
            else if (id == ID_CAL_SYNC)
            {
                if (!cal::HasAccounts())
                {
                    SetStatus(L"Connect a Google account first.");
                    return;
                }
                cal::g_forcePull = true;
                cal::GoogleWake();
                syncSpinMin = MonoMs() + 900; // at least one full turn, so a quick sync still gives feedback
                SyncSpinAngle();
                return;
            }
            else if (id == ID_CAL_NEW)
            { // a new event on the selected date
                const long long d = td::DaysFromCivil(calSelY, calSelM, calSelD);
                evDay = d;
                cal::QueryOccurrences(d, d + 1, dayOccs);
                evView = 1;
                evDelArmedUntil = 0;
                NewEventForm(d, true); // (reports itself when no calendar can take events: the day list is then shown)
                if (evView == 1)
                    EvTransition();
                return;
            }
            else if (id == ID_CAL_TODAY)
            {
                CalResetSlide();
                calView = 0;
                calYear = now.wYear;
                calMonth = now.wMonth;
                calSelY = now.wYear;
                calSelM = now.wMonth;
                calSelD = now.wDay;
            }
            Invalidate(); // in-place update: no page slide/fade for every date click
        }

        // ======================= calendar events (rings, hover card, day list, event form) =======================
        unsigned occVer = 0;
        long long occLo = 0, occHi = 0;
        std::vector<cal::OccView> occ;
        std::map<long long, std::vector<int>> occDay;
        int evView = 0; // 0 = calendar, 1 = events of a day, 2 = event form
        long long evDay = 0;
        std::vector<cal::OccView> dayOccs;
        std::wstring evCalId, evId, evCalName, evErr;
        std::vector<cal::Calendar> evChoices;
        int evChoice = 0, evColor = -1;
        bool evAllDay = false, evReadOnly = false, evRecurring = false, evFromList = false;
        long long evOccS = 0, evPrevWall = 0;
        // Repeat (local mode): evRepeat is what the selector shows (0 none, 1 daily, 2 weekly, 3 monthly, 4 yearly, 5 a custom rule that is kept);
        // evRepeatSeries what the event had when it was opened; evScope 0 = the whole series, 1 = only the opened occurrence.
        int evRepeat = 0, evRepeatSeries = 0, evRepeatAll = 0, evScope = 0;
        bool evRepeatCustom = false, evRepeatTouched = false;
        static const wchar_t *RepeatName(int k)
        {
            static const wchar_t *n[] = {L"None", L"Daily", L"Weekly", L"Monthly", L"Yearly", L"Custom"};
            return n[k < 0 ? 0 : k > 5 ? 5 : k];
        }
        static bool EvLocal() { return cal::g_mode.load() != 1; }
        ULONGLONG evDelArmedUntil = 0, evErrUntil = 0;
        long long lastClkDay = 0;
        ULONGLONG lastClkTick = 0;
        POINT lastClkPt{};
        int hoverCardCode = 0;
        ULONGLONG hoverCardSince = 0;
        float hoverCx = 0.f, hoverCy = 0.f;
        bool hoverCellSeen = false;

        void RearmRepaint(int ms) { SetTimer(hwnd, TIMER_CAL_REARM, (UINT)ms, nullptr); } // repaint once an armed button has expired

        void EnsureOcc(long long lo, long long hi)
        {
            const unsigned v = cal::g_version.load();
            if (v == occVer && lo >= occLo && hi <= occHi)
                return;
            occLo = lo - 40;
            occHi = hi + 40;
            occVer = v;
            cal::QueryOccurrences(occLo, occHi, occ);
            occDay.clear();
            for (size_t i = 0; i < occ.size(); ++i)
                for (long long d = std::max(occ[i].d0, occLo); d <= occ[i].d1 && d < occHi && d < occ[i].d0 + 400; ++d)
                    occDay[d].push_back((int)i);
            if (cal::g_mode.load() == 1)
                cal::GoogleRequestRange(lo, hi);
        }

        // Thin hollow ring around a date: one coloured segment per event (a single event is a full circle).
        void EventRing(float cx, float cy, float r, const std::vector<int> &cols, float w)
        {
            const int n = (int)cols.size();
            if (n == 0)
                return;
            if (n == 1)
            {
                CircleStroke(cx, cy, r, Hex((unsigned)cols[0]), w);
                return;
            }
            std::vector<ID2D1PathGeometry *> &geo = g_ringGeo[n * 1000 + (int)(r * 10.f)];
            if (geo.empty() && g_d2d)
            {
                const float PI = 3.14159265f, seg = 2.f * PI / (float)n, gap = n <= 8 ? 0.17f : 0.07f;
                for (int i = 0; i < n; ++i)
                {
                    const float a0 = -PI / 2.f + (float)i * seg + gap / 2.f, a1 = a0 + seg - gap;
                    ID2D1PathGeometry *g = nullptr;
                    if (FAILED(g_d2d->CreatePathGeometry(&g)) || !g)
                        g = nullptr;
                    ID2D1GeometrySink *sk = nullptr;
                    if (g && SUCCEEDED(g->Open(&sk)) && sk)
                    {
                        sk->BeginFigure(D2D1_POINT_2F{r * std::cos(a0), r * std::sin(a0)}, D2D1_FIGURE_BEGIN_HOLLOW);
                        D2D1_ARC_SEGMENT arc{D2D1_POINT_2F{r * std::cos(a1), r * std::sin(a1)}, D2D1_SIZE_F{r, r}, 0.f,
                                             D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL};
                        sk->AddArc(&arc);
                        sk->EndFigure(D2D1_FIGURE_END_OPEN);
                        sk->Close();
                        sk->Release();
                    }
                    else if (g)
                    {
                        g->Release();
                        g = nullptr;
                    }
                    geo.push_back(g); // (a null entry is simply skipped when drawing)
                }
            }
            D2D1_MATRIX_3X2_F m0{}, m;
            rt->GetTransform(&m0);
            m = m0;
            m._31 += cx * m0._11 + cy * m0._21; // translate to the date, through the page transform
            m._32 += cx * m0._12 + cy * m0._22;
            rt->SetTransform(&m);
            for (int i = 0; i < n && i < (int)geo.size(); ++i)
                if (geo[(size_t)i])
                {
                    Color(Hex((unsigned)cols[(size_t)i]));
                    rt->DrawGeometry(geo[(size_t)i], br, w, nullptr);
                }
            rt->SetTransform(&m0);
        }
        void DayRing(long long day, float cx, float cy)
        {
            auto it = occDay.find(day);
            if (it == occDay.end())
                return;
            std::vector<int> cols;
            for (int idx : it->second)
            {
                if (cols.size() >= 16)
                    break;
                cols.push_back(occ[(size_t)idx].color);
            }
            EventRing(cx, cy, 20.f, cols, 1.6f);
        }

        static SYSTEMTIME StOfDay(long long day)
        {
            int y, m, d;
            td::CivilFromDays(day, y, m, d);
            SYSTEMTIME st{};
            st.wYear = (WORD)y;
            st.wMonth = (WORD)m;
            st.wDay = (WORD)d;
            return st;
        }
        static std::wstring TimeLabel(const cal::OccView &o, long long day)
        {
            if (o.allDay)
                return L"All day";
            const long long ws = cal::UtcToWall(L"*", o.s), we = cal::UtcToWall(L"*", std::max(o.e, o.s));
            auto hm = [](long long w)
            {
                const long long m = (w - cal::FloorDiv(w, cal::kDayMs) * cal::kDayMs) / 60000;
                return td::FmtTimeOfDay((int)(m / 60), (int)(m % 60));
            };
            const long long sd = cal::FloorDiv(ws, cal::kDayMs), ed = cal::FloorDiv(we, cal::kDayMs);
            if (sd == ed)
                return hm(ws) + L" \u2013 " + hm(we);
            if (day == sd)
                return hm(ws) + L" \u2192";
            if (day == ed)
                return L"\u2192 " + hm(we);
            return L"All day";
        }

        // The floating card of a date with events: up to five, then "+N more".
        void PaintHoverCard()
        {
            if (calView != 0 || evView != 0 || hoverId != ID_CAL_CELL || hoverParam == 0)
            {
                hoverCardCode = 0;
                return;
            }
            if (hoverParam != hoverCardCode)
            {
                hoverCardCode = hoverParam;
                hoverCardSince = MonoMs();
                SetTimer(hwnd, TIMER_CAL_HOVER, 250, nullptr); // a little over the 220 ms below, so the tick never lands early
            }
            if (MonoMs() - hoverCardSince < 220 || calSm.Active() || !hoverCellSeen)
                return;
            const long long day = td::DaysFromCivil(hoverCardCode / 10000, (hoverCardCode / 100) % 100, hoverCardCode % 100);
            auto it = occDay.find(day);
            if (it == occDay.end() || it->second.empty())
                return;
            const int total = (int)it->second.size(), shown = std::min(5, total);
            const float w = 246.f, rowH = 24.f, h = 30.f + rowH * (float)shown + (total > shown ? 22.f : 6.f);
            float x = std::min(kPanelW - w - 8.f, std::max(8.f, hoverCx - w / 2.f));
            float y = hoverCy + 28.f;
            if (y + h > panelH - 10.f)
                y = hoverCy - 28.f - h;
            const D2D1_RECT_F card = RF(x, y, w, h);
            const Col solid = Hex(pal.dark ? 0x2C2C2C : 0xFBFBFB);
            RoundFill(RF(x + 1, y + 2, w, h), 9.f, Fade(Hex(0x000000), 0.18f)); // soft drop shadow
            RoundFill(card, 8.f, solid);
            RoundStroke(card, 8.f, pal.border, 1.f);
            Text(DateStr(StOfDay(day), L"ddd, MMM d"), RF(x + 12, y + 4, w - 24, 24), 12.f, 600, pal.sub, 0, 1);
            for (int k = 0; k < shown; ++k)
            {
                const cal::OccView &o = occ[(size_t)it->second[(size_t)k]];
                const float ry = y + 30.f + rowH * (float)k;
                RoundFill(RF(x + 12, ry + 4, 4, rowH - 8), 2.f, Hex((unsigned)o.color));
                const std::wstring tl = TimeLabel(o, day);
                const float tw = std::min(96.f, MeasureText(tl, 11.f, 400) + 4.f);
                Text(FitText(o.title.empty() ? L"(No title)" : o.title, 12.5f, 400, w - 40.f - tw - 8.f), RF(x + 24, ry, w - 40.f - tw, rowH), 12.5f, 400, pal.text, 0, 1);
                Text(tl, RF(x + w - 12.f - tw, ry, tw, rowH), 11.f, 400, pal.sub, 2, 1);
            }
            if (total > shown)
                Text(L"+" + std::to_wstring(total - shown) + L" more", RF(x + 24, y + 30.f + rowH * (float)shown, w - 36, 20), 11.5f, 600, pal.accent, 0, 1);
        }

        // ---- date / time text <-> values (the order of day, month and year follows the Windows regional settings)
        static int DateOrder()
        {
            int v = 0;
            if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_IDATE | LOCALE_RETURN_NUMBER, (LPWSTR)&v, sizeof(v) / sizeof(WCHAR)) == 0)
                return 0;
            return v; // 0 = M/D/Y, 1 = D/M/Y, 2 = Y/M/D
        }
        static std::wstring FmtDay(long long day)
        {
            int y, m, d;
            td::CivilFromDays(day, y, m, d);
            const int o = DateOrder();
            return o == 2 ? td::Fmt(L"%04d/%02d/%02d", y, m, d) : o == 1 ? td::Fmt(L"%02d/%02d/%04d", d, m, y)
                                                                         : td::Fmt(L"%02d/%02d/%04d", m, d, y);
        }
        static bool ParseDay(const std::wstring &s, long long &day)
        {
            int g[3] = {}, len[3] = {}, n = 0;
            for (size_t i = 0; i < s.size() && n < 4;)
            {
                if (!iswdigit(s[i]))
                {
                    ++i;
                    continue;
                }
                int v = 0, l = 0;
                while (i < s.size() && iswdigit(s[i]) && l < 6)
                {
                    v = v * 10 + (s[i] - L'0');
                    ++i;
                    ++l;
                }
                if (n < 3)
                {
                    g[n] = v;
                    len[n] = l;
                }
                ++n;
            }
            if (n != 3)
                return false;
            int y, m, d;
            const int o = len[0] == 4 ? 2 : DateOrder();
            if (o == 2)
            {
                y = g[0];
                m = g[1];
                d = g[2];
            }
            else if (o == 1)
            {
                d = g[0];
                m = g[1];
                y = g[2];
            }
            else
            {
                m = g[0];
                d = g[1];
                y = g[2];
            }
            if (y < 100)
                y += 2000;
            if (y < 1601 || y > 9998 || m < 1 || m > 12 || d < 1 || d > 31)
                return false;
            static const int dim[] = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
            if (d > dim[m - 1])
                return false;
            day = td::DaysFromCivil(y, m, d);
            int y2, m2, d2;
            td::CivilFromDays(day, y2, m2, d2);
            return m2 == m && d2 == d; // rejects 29 February of a common year
        }
        static std::wstring FmtTod(int minutes) { return td::FmtTimeOfDay(minutes / 60, minutes % 60); }
        static bool ParseTod(const std::wstring &s, int &minutes)
        {
            int g[2] = {-1, -1}, n = 0;
            bool pm = false, am = false;
            for (size_t i = 0; i < s.size();)
            {
                if (iswdigit(s[i]))
                {
                    int v = 0, l = 0;
                    while (i < s.size() && iswdigit(s[i]) && l < 4)
                    {
                        v = v * 10 + (s[i] - L'0');
                        ++i;
                        ++l;
                    }
                    if (n < 2)
                        g[n] = v;
                    if (n == 0 && l >= 3) // "930" / "1430"
                    {
                        g[1] = g[0] % 100;
                        g[0] /= 100;
                        n = 1;
                    }
                    ++n;
                }
                else
                {
                    const wchar_t c = (wchar_t)towlower(s[i]);
                    if (c == L'p')
                        pm = true;
                    if (c == L'a')
                        am = true;
                    ++i;
                }
            }
            if (n < 1 || g[0] < 0)
                return false;
            int h = g[0], m = g[1] < 0 ? 0 : g[1];
            if (pm && h < 12)
                h += 12;
            if (am && h == 12)
                h = 0;
            if (h > 23 || m > 59)
                return false;
            minutes = h * 60 + m;
            return true;
        }
        bool ReadWhen(int dateSlot, int timeSlot, long long &wall, bool allDay)
        {
            long long day;
            if (!ParseDay(EditText(dateSlot), day))
                return false;
            int mins = 0;
            if (!allDay && !ParseTod(EditText(timeSlot), mins))
                return false;
            wall = day * cal::kDayMs + (long long)mins * 60000LL;
            return true;
        }
        void WriteWhen(int dateSlot, int timeSlot, long long wall)
        {
            const long long day = cal::FloorDiv(wall, cal::kDayMs);
            SetWindowTextW(edits[dateSlot], FmtDay(day).c_str());
            SetWindowTextW(edits[timeSlot], FmtTod((int)((wall - day * cal::kDayMs) / 60000)).c_str());
        }
        // Up / Down in a date or time box nudges it (a day, or a quarter of an hour).
        void NudgeWhen(int slot, int dir)
        {
            const bool isDate = slot == E_EV_SD || slot == E_EV_ED;
            const int ds = (slot == E_EV_SD || slot == E_EV_ST) ? E_EV_SD : E_EV_ED, ts = ds == E_EV_SD ? E_EV_ST : E_EV_ET;
            long long wall;
            if (!ReadWhen(ds, ts, wall, evAllDay))
                return;
            const long long day0 = cal::FloorDiv(wall, cal::kDayMs); // the day the box was on
            wall += isDate ? (long long)dir * cal::kDayMs : (long long)dir * 15 * 60000LL;
            if (!evAllDay && !isDate) // a time nudge stays within that day (00:00 .. 23:59)
                wall = std::min(std::max(wall, day0 * cal::kDayMs), day0 * cal::kDayMs + cal::kDayMs - 60000LL);
            WriteWhen(ds, ts, wall);
            if (ds == E_EV_SD)
                OnStartEdited();
            Invalidate();
        }
        // Changing the start moves the end with it (like Google Calendar), so the length stays the same.
        void OnStartEdited()
        {
            long long ns, ne;
            if (!ReadWhen(E_EV_SD, E_EV_ST, ns, evAllDay))
                return;
            if (evPrevWall && ReadWhen(E_EV_ED, E_EV_ET, ne, evAllDay))
                WriteWhen(E_EV_ED, E_EV_ET, ne + (ns - evPrevWall));
            evPrevWall = ns;
        }
        void NormalizeWhen(int slot)
        {
            const bool isDate = slot == E_EV_SD || slot == E_EV_ED;
            if (isDate)
            {
                long long d;
                if (ParseDay(EditText(slot), d))
                    SetWindowTextW(edits[slot], FmtDay(d).c_str());
            }
            else
            {
                int m;
                if (ParseTod(EditText(slot), m))
                    SetWindowTextW(edits[slot], FmtTod(m).c_str());
            }
            if (slot == E_EV_SD || slot == E_EV_ST)
                OnStartEdited();
        }
        void EvError(const std::wstring &m)
        {
            evErr = m;
            evErrUntil = MonoMs() + 5000;
            RearmRepaint(3700);
            Invalidate();
        }

        // ---- opening / closing the editor
        void EvTransition()
        {
            panelScroll = panelScrollFrom = panelScrollTarget = 0.f;
            panelScrollStarted = 0;
            StopFrames(hwnd, TIMER_SCROLL_ANIM);
            StartContentTransition();
            ResizePanelToContent();
        }
        void OpenDayEditor(long long day)
        {
            tab = TAB_CAL;
            evDay = day;
            cal::QueryOccurrences(day, day + 1, dayOccs);
            evView = 1;
            evDelArmedUntil = 0;
            if (dayOccs.empty() && !cal::WritableCalendars().empty())
            {
                NewEventForm(day, false);
                return;
            }
            EvTransition();
        }
        void CloseEditor()
        {
            evView = 0;
            evDelArmedUntil = 0;
            for (int s : {E_EV_TITLE, E_EV_SD, E_EV_ST, E_EV_ED, E_EV_ET, E_EV_LOC, E_EV_DESC})
                if (edits[s] && GetFocus() == edits[s])
                    SetFocus(hwnd);
            EvTransition();
        }
        void SetEvEditsReadOnly(bool ro)
        {
            for (int s : {E_EV_TITLE, E_EV_SD, E_EV_ST, E_EV_ED, E_EV_ET, E_EV_LOC, E_EV_DESC})
                SendMessageW(edits[s], EM_SETREADONLY, ro ? TRUE : FALSE, 0);
        }
        void NewEventForm(long long day, bool fromList)
        {
            evChoices = cal::WritableCalendars();
            if (evChoices.empty())
            {
                if (fromList)
                    EvError(L"No calendar can receive new events.");
                return;
            }
            std::wstring want;
            {
                std::lock_guard<std::recursive_mutex> l(cal::g_mu);
                want = cal::g_mode.load() == 1 ? std::wstring() : cal::DefaultDestination(cal::g_local);
            }
            evChoice = 0;
            for (size_t i = 0; i < evChoices.size(); ++i)
                if (evChoices[i].id == want || (want.empty() && evChoices[i].primary))
                    evChoice = (int)i;
            evId.clear();
            evCalId = evChoices[(size_t)evChoice].id;
            evCalName = evChoices[(size_t)evChoice].name;
            evAllDay = false;
            evReadOnly = false;
            evRecurring = false;
            evColor = -1;
            evOccS = 0;
            evScope = evRepeatAll = evRepeatSeries = 0;
            evRepeatCustom = evRepeatTouched = false;
            evRepeat = evChoices[(size_t)evChoice].repeatDefault; // the calendar's own default (Settings > Calendar settings)
            evFromList = fromList;
            SetEvEditsReadOnly(false);
            SetWindowTextW(edits[E_EV_TITLE], L"");
            SetWindowTextW(edits[E_EV_LOC], L"");
            SetWindowTextW(edits[E_EV_DESC], L"");
            SYSTEMTIME now{};
            GetLocalTime(&now);
            int startMin = ((int)now.wHour + 1) * 60; // the next full hour
            long long d = day;
            if (td::DaysFromCivil(now.wYear, now.wMonth, now.wDay) != day)
                startMin = 9 * 60;
            else if (startMin >= 24 * 60)
            {
                startMin = 23 * 60;
            }
            WriteWhen(E_EV_SD, E_EV_ST, d * cal::kDayMs + (long long)startMin * 60000LL);
            WriteWhen(E_EV_ED, E_EV_ET, d * cal::kDayMs + (long long)(startMin + 60) * 60000LL);
            evPrevWall = d * cal::kDayMs + (long long)startMin * 60000LL;
            evErr.clear();
            evDelArmedUntil = 0;
            evView = 2;
            pendingFocus = E_EV_TITLE;
            EvTransition();
        }
        void OpenEventForm(const cal::OccView &o)
        {
            cal::Event ev;
            cal::Calendar c;
            if (!cal::GetEvent(o.calId, o.evId, ev, &c))
            {
                EvError(L"That event no longer exists.");
                return;
            }
            evId = ev.id;
            evCalId = ev.cal;
            evCalName = c.name;
            evChoices.clear();
            evAllDay = ev.allDay;
            evColor = ev.color;
            evRecurring = !ev.rrule.empty();
            evReadOnly = ev.readOnly || c.ReadOnly();
            evOccS = o.s;
            evScope = evRepeatAll = 0;
            evRepeatTouched = false;
            evRepeat = evRepeatSeries = cal::RepeatKindOf(ev.rrule);
            evRepeatCustom = evRepeat == 5;
            evFromList = true;
            SetEvEditsReadOnly(evReadOnly);
            SetWindowTextW(edits[E_EV_TITLE], ev.title.c_str());
            SetWindowTextW(edits[E_EV_LOC], ev.loc.c_str());
            SetWindowTextW(edits[E_EV_DESC], ToCrlf(ev.desc).c_str());
            if (o.allDay)
            {
                WriteWhen(E_EV_SD, E_EV_ST, o.s * cal::kDayMs);
                WriteWhen(E_EV_ED, E_EV_ET, std::max(o.s, o.e - 1) * cal::kDayMs);
                evPrevWall = o.s * cal::kDayMs;
            }
            else
            {
                const long long ws = cal::UtcToWall(L"*", o.s), we = cal::UtcToWall(L"*", std::max(o.e, o.s));
                WriteWhen(E_EV_SD, E_EV_ST, ws);
                WriteWhen(E_EV_ED, E_EV_ET, we);
                evPrevWall = ws;
            }
            evErr.clear();
            evDelArmedUntil = 0;
            evView = 2;
            EvTransition();
        }
        void SaveEventForm()
        {
            if (evReadOnly)
                return;
            cal::EventEdit ed;
            ed.calId = evCalId;
            ed.evId = evId;
            ed.title = TrimTitle(EditText(E_EV_TITLE));
            ed.desc = FromCrlf(EditText(E_EV_DESC));
            ed.loc = TrimTitle(EditText(E_EV_LOC));
            ed.allDay = evAllDay;
            ed.color = evColor;
            long long ws, we;
            if (!ReadWhen(E_EV_SD, E_EV_ST, ws, evAllDay))
            {
                EvError(L"Check the start date and time.");
                return;
            }
            if (!ReadWhen(E_EV_ED, E_EV_ET, we, evAllDay))
            {
                EvError(L"Check the end date and time.");
                return;
            }
            if (evAllDay)
            {
                ed.s = cal::FloorDiv(ws, cal::kDayMs);
                ed.e = cal::FloorDiv(we, cal::kDayMs) + 1;
            }
            else
            {
                ed.s = cal::WallToUtc(L"*", ws);
                ed.e = cal::WallToUtc(L"*", we);
            }
            if (ed.e < ed.s || (evAllDay && ed.e <= ed.s))
            {
                EvError(L"The end must not be before the start.");
                return;
            }
            ed.occS = evOccS;
            ed.occOrig = evOccS;
            ed.occAllDay = evAllDay;
            if (EvLocal())
            {
                ed.thisOnly = evRecurring && evScope == 1;
                ed.repeat = (evId.empty() || ed.thisOnly || evRepeat != evRepeatSeries) ? std::min(evRepeat, 4) : -1; // -1: the repetition stays as it was
            }
            if (!evId.empty())
            { // the occurrence being edited: for an all-day series its first day
                cal::Event cur;
                if (cal::GetEvent(evCalId, evId, cur) && cur.allDay != evAllDay)
                    ed.occS = ed.s;
            }
            const std::wstring err = cal::SaveEventEdit(ed);
            if (!err.empty())
            {
                EvError(err);
                return;
            }
            evDay = evAllDay ? ed.s : cal::LocalDayOf(ed.s);
            const long long dayShown = evDay;
            calSelY = calSelM = calSelD = 0;
            int y, m, d;
            td::CivilFromDays(dayShown, y, m, d);
            calSelY = y;
            calSelM = m;
            calSelD = d;
            cal::QueryOccurrences(evDay, evDay + 1, dayOccs);
            evView = 1;
            evDelArmedUntil = 0;
            EvTransition();
        }
        void DeleteEventForm()
        {
            const ULONGLONG now = MonoMs();
            if (evId.empty() || evReadOnly)
                return;
            if (now < evDelArmedUntil)
            {
                const std::wstring err = cal::DeleteEventById(evCalId, evId, EvLocal() && evRecurring && evScope == 1, evOccS);
                if (!err.empty())
                {
                    EvError(err);
                    return;
                }
                cal::QueryOccurrences(evDay, evDay + 1, dayOccs);
                evView = 1;
                evDelArmedUntil = 0;
                EvTransition();
                return;
            }
            evDelArmedUntil = now + 3000;
            RearmRepaint(3700);
        }
        static std::wstring TrimTitle(const std::wstring &s)
        {
            size_t a = 0, b = s.size();
            while (a < b && iswspace(s[a]))
                ++a;
            while (b > a && iswspace(s[b - 1]))
                --b;
            return s.substr(a, b - a);
        }
        static std::wstring FromCrlf(const std::wstring &s)
        {
            std::wstring r;
            r.reserve(s.size());
            for (size_t i = 0; i < s.size(); ++i)
                if (!(s[i] == L'\r' && i + 1 < s.size() && s[i + 1] == L'\n'))
                    r += s[i];
            return TrimTitle(r);
        }

        // ---- the events of one day (select, add)
        void PaintEventDay()
        {
            FlatIcon(RF(8, 50, 34, 34), ID_EV_BACK, 0, L"\uE72B", 14.f);
            Text(DateStr(StOfDay(evDay), L"dddd, MMMM d"), RF(46, 50, 270, 34), 17.f, 600, pal.text, 0, 1);
            const bool canAdd = !cal::WritableCalendars().empty();
            if (canAdd)
                FlatIcon(RF(322, 50, 34, 34), ID_EV_ADD, 0, L"\uE710", 14.f);
            float y = 94.f;
            if (!evErr.empty() && MonoMs() < evErrUntil)
                Text(evErr, RF(16, 82, 340, 16), 11.f, 400, pal.danger, 0, 1);
            if (dayOccs.empty())
            {
                Text(canAdd ? L"No events on this day. Press + to add one." : L"No events on this day.", RF(24, 150, kPanelW - 48, 40), 12.5f, 400, pal.sub, 1, 0, false, true);
                return;
            }
            for (size_t i = 0; i < dayOccs.size(); ++i)
            {
                const cal::OccView &o = dayOccs[i];
                const D2D1_RECT_F r = RF(16, y, 340, 52);
                RoundFill(r, 8.f, Mix(pal.card, pal.cardHover, HoverAmount(ID_EV_ROW, (int)i)));
                RoundStroke(r, 8.f, pal.border, 1.f);
                RoundFill(RF(24, y + 9, 4, 34), 2.f, Hex((unsigned)o.color));
                const float tw = o.recurring ? 250.f : 262.f; // room for the repeat mark
                Text(FitText(o.title.empty() ? L"(No title)" : o.title, 13.5f, 600, tw), RF(38, y + 6, tw + 8.f, 22), 13.5f, 600, pal.text, 0, 1);
                Text(FitText(TimeLabel(o, evDay) + L"  \u00B7  " + o.calName, 11.5f, 400, tw), RF(38, y + 27, tw + 8.f, 20), 11.5f, 400, pal.sub, 0, 1);
                if (o.recurring)
                    Text(L"\uE8EE", RF(294, y, 24, 52), 10.f, 400, pal.sub, 1, 1, true);
                Text(o.readOnly ? L"\uE72E" : L"\uE76C", RF(318, y, 30, 52), 11.f, 400, pal.sub, 1, 1, true);
                AddHit(r, ID_EV_ROW, (int)i);
                y += 58.f;
            }
        }

        // ---- the event form
        void PaintEventForm()
        {
            FlatIcon(RF(8, 50, 34, 34), ID_EV_BACK, 0, L"\uE72B", 14.f);
            Text(evId.empty() ? L"New event" : evReadOnly ? L"Event"
                                                          : L"Edit event",
                 RF(46, 50, 140, 34), 17.f, 600, pal.text, 0, 1);
            if (!evErr.empty() && MonoMs() < evErrUntil)
                Text(evErr, RF(150, 50, 206, 34), 11.f, 400, pal.danger, 2, 1, false, true);
            else if (evReadOnly)
                Text(L"Read-only", RF(150, 50, 206, 34), 11.5f, 400, pal.sub, 2, 1);
            else if (evRecurring && EvLocal())
            { // which occurrences a change or a delete is for
                Chip(RF(166, 54, 90, 26), ID_EV_SCOPE, 1, L"This event", evScope == 1);
                Chip(RF(266, 54, 90, 26), ID_EV_SCOPE, 0, L"All events", evScope == 0);
            }
            else if (evRecurring)
                Text(L"Repeats \u00B7 edits change the whole series", RF(150, 50, 206, 34), 11.f, 400, pal.sub, 2, 1, false, true);
            UseEdit(E_EV_TITLE, RF(16, 90, 340, 38), 10, 7);
            Text(L"All day", RF(18, 134, 52, 26), 13.f, 400, pal.text, 0, 1);
            if (EvLocal())
            { // All day on the left, Repeat < Weekly > on the right
                if (!evReadOnly)
                    UiWindow::Toggle(76, 137, ID_EV_ALLDAY, evAllDay);
                else
                    Text(evAllDay ? L"Yes" : L"No", RF(72, 134, 50, 26), 12.5f, 400, pal.sub, 0, 1);
                Text(L"Repeat", RF(188, 134, 48, 26), 12.5f, 400, pal.sub, 0, 1);
                if (!evReadOnly)
                {
                    FlatIcon(RF(236, 134, 30, 26), ID_EV_REPEAT, 0, L"\uE76B", 12.f);
                    Text(RepeatName(evRepeat), RF(266, 134, 60, 26), 13.f, 600, pal.text, 1, 1);
                    FlatIcon(RF(326, 134, 30, 26), ID_EV_REPEAT, 1, L"\uE76C", 12.f);
                }
                else
                    Text(RepeatName(evRepeat), RF(266, 134, 90, 26), 12.5f, 400, pal.sub, 2, 1);
            }
            else if (!evReadOnly)
                UiWindow::Toggle(316, 137, ID_EV_ALLDAY, evAllDay);
            else
                Text(evAllDay ? L"Yes" : L"No", RF(256, 134, 100, 26), 12.5f, 400, pal.sub, 2, 1);
            Text(L"Start", RF(18, 166, 44, 34), 12.5f, 400, pal.sub, 0, 1);
            Text(L"End", RF(18, 206, 44, 34), 12.5f, 400, pal.sub, 0, 1);
            UseEdit(E_EV_SD, RF(64, 166, evAllDay ? 292.f : 168.f, 34), 8, 7);
            UseEdit(E_EV_ED, RF(64, 206, evAllDay ? 292.f : 168.f, 34), 8, 7);
            if (!evAllDay)
            {
                UseEdit(E_EV_ST, RF(240, 166, 116, 34), 8, 7);
                UseEdit(E_EV_ET, RF(240, 206, 116, 34), 8, 7);
            }
            // calendar
            Text(L"Calendar", RF(18, 246, 60, 30), 12.5f, 400, pal.sub, 0, 1);
            const bool pick = evId.empty() && evChoices.size() > 1;
            Circle(96, 261, 6.f, Hex((unsigned)(evChoice >= 0 && evChoice < (int)evChoices.size() ? evChoices[(size_t)evChoice].color : 0x3B82F6)));
            if (evId.empty() && evChoice >= 0 && evChoice < (int)evChoices.size())
                evCalName = evChoices[(size_t)evChoice].name;
            Text(FitText(evCalName, 13.f, 600, pick ? 170.f : 240.f), RF(108, 246, pick ? 176.f : 246.f, 30), 13.f, 600, pal.text, 0, 1);
            if (pick)
            {
                FlatIcon(RF(290, 246, 32, 30), ID_EV_CAL, 0, L"\uE76B", 12.f);
                FlatIcon(RF(324, 246, 32, 30), ID_EV_CAL, 1, L"\uE76C", 12.f);
            }
            // colour
            Text(L"Colour", RF(18, 284, 60, 24), 12.5f, 400, pal.sub, 0, 1);
            for (int i = -1; i < 11; ++i)
            {
                const float cx = 84.f + (float)(i + 1) * 23.5f + 8.f, cy = 296.f;
                const int col = i < 0 ? -1 : cal::kPalette[i];
                const bool sel = evColor == col;
                if (i < 0)
                {
                    CircleStroke(cx, cy, 7.f, pal.sub, 1.5f); // the calendar's own colour
                    Line(cx - 4.5f, cy + 4.5f, cx + 4.5f, cy - 4.5f, pal.sub, 1.3f);
                }
                else
                    Circle(cx, cy, 7.5f, Hex((unsigned)col));
                if (sel)
                    CircleStroke(cx, cy, 10.f, pal.text, 1.6f);
                if (!evReadOnly)
                    AddHit(RF(cx - 11.f, cy - 12.f, 22.f, 24.f), ID_EV_COLOR, i + 1);
            }
            UseEdit(E_EV_LOC, RF(16, 316, 340, 34), 10, 7);
            Text(L"Description", RF(18, 354, 200, 14), 10.5f, 400, pal.sub, 0, 1);
            UseEdit(E_EV_DESC, RF(16, 370, 340, 56), 10, 6);
            editRect[E_EV_DESC].right -= 6.f; // room for the thin scroll indicator
            {
                const int total = (int)SendMessageW(edits[E_EV_DESC], EM_GETLINECOUNT, 0, 0);
                const int first = (int)SendMessageW(edits[E_EV_DESC], EM_GETFIRSTVISIBLELINE, 0, 0);
                const int vis = std::max(1, (int)(RH(editRect[E_EV_DESC]) / descLineH));
                if (total > vis)
                {
                    const float trackH = 56.f - 12.f, thumbH = std::max(14.f, trackH * (float)vis / (float)total);
                    const float f = Clamp01((float)first / (float)std::max(1, total - vis));
                    RoundFill(RF(16.f + 340.f - 7.f, 376.f + (trackH - thumbH) * f, 2.f, thumbH), 1.f, Fade(pal.sub, 0.8f));
                }
            }
            // buttons
            if (evReadOnly)
                Btn(RF(16, 436, 340, 38), ID_EV_CANCEL, 0, L"Close", 0, 13.5f);
            else if (evId.empty())
            {
                Btn(RF(16, 436, 166, 38), ID_EV_SAVE, 0, L"Save", 1, 13.5f);
                Btn(RF(190, 436, 166, 38), ID_EV_CANCEL, 0, L"Cancel", 0, 13.5f);
            }
            else
            {
                const bool armed = MonoMs() < evDelArmedUntil;
                Btn(RF(16, 436, 104, 38), ID_EV_SAVE, 0, L"Save", 1, 13.5f);
                Btn(RF(128, 436, 104, 38), ID_EV_CANCEL, 0, L"Cancel", 0, 13.5f);
                const bool wholeSeries = evRecurring && EvLocal() && evScope == 0;
                Btn(RF(240, 436, 116, 38), ID_EV_DELETE, 0, armed ? L"Confirm?" : (wholeSeries ? L"Delete all" : L"Delete"), armed ? 3 : 0, 13.5f);
            }
        }

        void EvClick(int id, int param)
        {
            switch (id)
            {
            case ID_EV_BACK:
            case ID_EV_CANCEL:
                if (evView == 2 && evFromList)
                {
                    cal::QueryOccurrences(evDay, evDay + 1, dayOccs);
                    evView = 1;
                    evDelArmedUntil = 0;
                    EvTransition();
                }
                else
                    CloseEditor();
                return;
            case ID_EV_ADD:
                NewEventForm(evDay, true);
                return;
            case ID_EV_ROW:
                if (param >= 0 && param < (int)dayOccs.size())
                    OpenEventForm(dayOccs[(size_t)param]);
                return;
            case ID_EV_SAVE:
                SaveEventForm();
                return;
            case ID_EV_DELETE:
                DeleteEventForm();
                break;
            case ID_EV_ALLDAY:
            {
                long long ws, we;
                const bool okS = ReadWhen(E_EV_SD, E_EV_ST, ws, evAllDay), okE = ReadWhen(E_EV_ED, E_EV_ET, we, evAllDay);
                evAllDay = !evAllDay;
                if (okS && okE)
                { // keep the dates; switching to a timed event gives it a one-hour slot at the start's time
                    const long long ds = cal::FloorDiv(ws, cal::kDayMs), de = cal::FloorDiv(we, cal::kDayMs);
                    if (!evAllDay)
                    {
                        const long long start = ds * cal::kDayMs + 9 * 3600000LL;
                        WriteWhen(E_EV_SD, E_EV_ST, start);
                        WriteWhen(E_EV_ED, E_EV_ET, de == ds ? start + 3600000LL : de * cal::kDayMs + 10 * 3600000LL);
                        evPrevWall = start;
                    }
                    else
                    {
                        WriteWhen(E_EV_SD, E_EV_ST, ds * cal::kDayMs);
                        WriteWhen(E_EV_ED, E_EV_ET, de * cal::kDayMs);
                        evPrevWall = ds * cal::kDayMs;
                    }
                }
                break;
            }
            case ID_EV_COLOR:
                evColor = param == 0 ? -1 : cal::kPalette[param - 1];
                break;
            case ID_EV_REPEAT:
            {
                const int n = (evRepeatCustom && evScope == 0) ? 6 : 5; // "Custom" only while the event has such a rule
                evRepeat = (evRepeat + (param ? 1 : -1) + n) % n;
                evRepeatTouched = true;
                break;
            }
            case ID_EV_SCOPE:
                if (param != evScope && evRecurring)
                { // "This event" starts from no repetition of its own; going back restores the series' choice
                    if (param == 1)
                    {
                        evRepeatAll = evRepeat;
                        evRepeat = 0;
                    }
                    else
                        evRepeat = evRepeatAll;
                    evScope = param;
                    evDelArmedUntil = 0;
                }
                break;
            case ID_EV_CAL:
                if (!evChoices.empty())
                {
                    evChoice = (evChoice + (param ? 1 : -1) + (int)evChoices.size()) % (int)evChoices.size();
                    evCalId = evChoices[(size_t)evChoice].id;
                    evCalName = evChoices[(size_t)evChoice].name;
                    if (evId.empty() && !evRepeatTouched)
                        evRepeat = evChoices[(size_t)evChoice].repeatDefault;
                }
                break;
            }
            Invalidate();
        }

        // ======================= Settings > Calendar settings =======================
        int settingsSub = 0; // 0 = Settings, 1 = Calendar settings
        std::vector<cal::Calendar> csList;
        std::vector<std::wstring> csLinks;
        std::wstring csOpen; // the calendar whose details are expanded
        bool csNewOpen = false, csHelpOpen = false;
        Anim helpA;            // Help card expand / collapse (same tween as the About card)
        float csHelpTop = 0.f; // y of the Help card (kept in step with PaintCalSettings)
        float calSetBottom = 1200.f;
        ULONGLONG csArmedUntil = 0;
        std::wstring csArmedKind, csArmedId, csRowMsg;

        static float WrapH(const std::wstring &s, float size, float width, int weight = 400)
        {
            if (s.empty())
                return 0.f;
            IDWriteTextFormat *f = GetFormat(size, weight, 0, 0, false, true);
            IDWriteTextLayout *tl = nullptr;
            if (!f || FAILED(g_dw->CreateTextLayout(s.c_str(), (UINT32)s.size(), f, width, 2000.f, &tl)) || !tl)
                return size * 1.4f;
            DWRITE_TEXT_METRICS m{};
            tl->GetMetrics(&m);
            tl->Release();
            return std::ceil(m.height) + 2.f;
        }
        // A paragraph of wrapped text; returns its height.
        float Para(float y, const std::wstring &s, float size, Col c, float x = 16.f, float w = 340.f)
        {
            const float h = WrapH(s, size, w);
            Text(s, RF(x, y, w, h), size, 400, c, 0, 0, false, true);
            return h;
        }
        float LinkRow(float y, const wchar_t *label, const wchar_t *url, float x = 16.f, float w = 340.f)
        {
            const int idx = (int)csLinks.size();
            csLinks.push_back(url);
            const D2D1_RECT_F r = RF(x, y, w, 26);
            const float hov = HoverAmount(ID_CS_LINK, idx);
            if (hov > 0.001f)
                RoundFill(r, 6.f, Fade(pal.cardHover, hov));
            Text(L"\uE71B", RF(x + 6, y, 20, 26), 11.f, 400, pal.accent, 1, 1, true);
            Text(label, RF(x + 28, y, w - 34, 26), 12.5f, 600, pal.accent, 0, 1);
            AddHit(r, ID_CS_LINK, idx);
            return 28.f;
        }
        bool Armed(const wchar_t *kind, const std::wstring &id) const { return csArmedKind == kind && csArmedId == id && MonoMs() < csArmedUntil; }
        void Arm(const wchar_t *kind, const std::wstring &id)
        {
            csArmedKind = kind;
            csArmedId = id;
            csArmedUntil = MonoMs() + 3500;
            RearmRepaint(3700);
        }

        void UpdateCredCues()
        { // the boxes stay empty once saved: the cue text says that something is stored
            SendMessageW(edits[E_CS_CID], 0x1501, TRUE, (LPARAM)(cal::HasClientId() ? L"Client ID saved. Type to replace" : L"Client ID"));
            SendMessageW(edits[E_CS_SEC], 0x1501, TRUE, (LPARAM)(cal::HasSecret() ? L"Secret saved (encrypted). Type to replace" : L"Client Secret (stored encrypted)"));
        }
        // sub: 1 = Calendar settings, 2 = Notification settings, 3 = General settings
        void OpenCalSettings(int sub = 1)
        {
            settingsSub = sub;
            calSetBottom = panelH; // the previous sub-page's height must not size this one until it has been painted
            csOpen.clear();
            csNewOpen = false;
            csRowMsg.clear();
            UpdateCredCues();
            NoteTransition();
        }
        // breadcrumb: Settings > <title>
        void SubHeader(const wchar_t *title)
        {
            const float tw = MeasureText(L"Settings", 12.5f, 600);
            const D2D1_RECT_F r = RF(12, 52, tw + 16, 28);
            const float hov = HoverAmount(ID_CS_BACK);
            if (hov > 0.001f)
                RoundFill(r, 6.f, Fade(pal.cardHover, hov));
            Text(L"Settings", r, 12.5f, 600, pal.accent, 1, 1);
            AddHit(r, ID_CS_BACK);
            Text(L"\uE76C", RF(12 + tw + 14, 52, 18, 28), 9.f, 400, pal.sub, 1, 1, true);
            Text(title, RF(12 + tw + 34, 52, 240, 28), 14.f, 600, pal.text, 0, 1);
        }
        void CloseCalSettings()
        {
            settingsSub = 0;
            NoteTransition();
        }

        float HelpT() const { return helpA.Value(kAboutMs, false); } // already eased
        // Help text. Numbered steps (badge + wrapped text), the links under the step they belong to, a divider between
        // the two guides. draw = false only measures. Returns the height.
        float HelpBody(float by, bool draw)
        {
            const float x0 = 30.f, w0 = 312.f, tx = x0 + 28.f, tw = w0 - 28.f;
            float yy = by;
            int n = 0;
            auto section = [&](const wchar_t *t, bool first)
            {
                if (!first)
                {
                    if (draw)
                        Fill(RF(x0, yy + 4.f, w0, 1.f), pal.border);
                    yy += 18.f;
                }
                if (draw)
                    Text(t, RF(x0, yy, w0, 22), 13.5f, 600, pal.text, 0, 1);
                yy += 28.f;
                n = 0;
            };
            auto step = [&](const wchar_t *t, bool hasLink)
            {
                ++n;
                auto it = helpWrapH.find(t); // the guide is fixed text: measure each step once
                if (it == helpWrapH.end())
                    it = helpWrapH.emplace(t, WrapH(t, 12.f, tw)).first;
                const float ph = std::max(18.f, it->second);
                if (draw)
                {
                    Circle(x0 + 9.f, yy + 9.f, 9.f, Mix(pal.cardHover, pal.accent, 0.3f));
                    Text(std::to_wstring(n), RF(x0, yy, 18.f, 18.f), 10.f, 600, pal.text, 1, 1);
                    Text(t, RF(tx, yy, tw, ph), 12.f, 400, pal.sub, 0, 0, false, true);
                }
                yy += ph + (hasLink ? 2.f : 10.f);
            };
            auto link = [&](const wchar_t *l, const wchar_t *u)
            {
                if (draw)
                    LinkRow(yy, l, u, tx - 10.f, x0 + w0 - tx + 10.f);
                yy += 36.f;
            };
            section(L"Import and export Google Calendar data", true);
            step(L"All calendars at once: open Google Takeout, press \u201CDeselect all\u201D, tick Calendar, then Create export. Download the ZIP and choose it under Import file. Every calendar inside is added separately.", true);
            link(L"Open Google Takeout", L"https://takeout.google.com/");
            step(L"One calendar as a link: in Google Calendar open Settings, choose the calendar, then Integrate calendar. Copy the \u201CPublic address in iCal format\u201D or the \u201CSecret address in iCal format\u201D and paste it next to Import link. The link is downloaded once; press Refresh on the calendar to update it. Keep secret addresses private.", true);
            link(L"Open Google Calendar settings", L"https://calendar.google.com/calendar/r/settings");
            step(L"Re-importing the same file or link never creates duplicates, and events you edited here are kept. To get a file out of WinKlok, open a calendar and press Export .ics.", true);
            link(L"Google Calendar Help Center", L"https://support.google.com/calendar");
            section(L"Set up Google Calendar Sync", false);
            step(L"Create a project in the Google Cloud Console (any name).", true);
            link(L"Create a Google Cloud project", L"https://console.cloud.google.com/projectcreate");
            step(L"Turn on the Google Calendar API for that project.", true);
            link(L"Enable the Google Calendar API", L"https://console.cloud.google.com/apis/library/calendar-json.googleapis.com");
            step(L"Configure the OAuth consent screen: choose External, enter an app name and your e-mail, and add your own Google account under Test users. While the app stays in Testing, Google asks you to sign in again every 7 days.", true);
            link(L"Open the OAuth consent screen", L"https://console.cloud.google.com/apis/credentials/consent");
            step(L"On the consent screen open Data access, choose Add or remove scopes and tick: .../auth/calendar (See, edit, share and permanently delete all calendars). This one scope covers events, the calendar list and deleting calendars.", false);
            step(L"Open Credentials, choose Create credentials > OAuth client ID, set the application type to Desktop app and create it. Copy the Client ID and the Client secret.", true);
            link(L"Open Credentials", L"https://console.cloud.google.com/apis/credentials");
            step(L"Paste both above, press Save credentials, then Connect account and approve access in your browser. Then switch Calendar mode to Google Calendar.", false);
            if (draw)
                Fill(RF(x0, yy + 2.f, w0, 1.f), pal.border);
            yy += 12.f;
            const wchar_t *note = L"WinKlok contains no credentials of its own. Yours are stored encrypted for your Windows account and are only sent to Google.";
            const float nh = WrapH(note, 11.f, w0);
            if (draw)
                Text(note, RF(x0, yy, w0, nh), 11.f, 400, pal.sub, 0, 0, false, true);
            yy += nh;
            return yy - by;
        }
        std::map<const wchar_t *, float> helpWrapH;
        float helpFullH = -1.f;
        float HelpFullH()
        {
            if (helpFullH < 0.f)
                helpFullH = 66.f + HelpBody(0.f, false) + 14.f;
            return helpFullH;
        }

        void PaintCalSettings()
        {
            csLinks.clear();
            csList = cal::ListCalendars();
            const bool google = cal::g_mode.load() == 1;
            const std::wstring busy = cal::GetBusy();
            SubHeader(L"Calendar settings");
            float y = 92.f;

            // ---- mode
            SettingRow(y, 100, L"Calendar mode", L"Local and Google data stay separate and untouched.");
            Chip(RF(30, y + 58, 150, 26), ID_CS_MODE, 0, L"Local", !google);
            Chip(RF(192, y + 58, 150, 26), ID_CS_MODE, 1, L"Google Calendar", google);
            y += 108.f;
            SettingRow(y, 56, L"Week numbers", L"Show the week column in the calendar");
            UiWindow::Toggle(302, y + 18, ID_ST_WEEKS, td::g_set.showWeeks.load() != 0);
            y += 64.f;

            // ---- calendars
            Text(google ? L"Google calendars" : L"Local calendars", RF(18, y, 190, 28), 14.f, 600, pal.text, 0, 1);
            Btn(RF(216, y + 1, 68, 26), ID_CS_ALLON, 0, L"Show all", 2, 11.5f);
            Btn(RF(288, y + 1, 68, 26), ID_CS_ALLOFF, 0, L"Hide all", 2, 11.5f);
            y += 34.f;
            if (csList.empty())
                y += Para(y, google ? L"No Google calendars yet. They appear after the first sync." : L"No calendars.", 12.f, pal.sub, 20.f, 330.f) + 6.f;
            for (size_t i = 0; i < csList.size(); ++i)
            {
                const cal::Calendar &c = csList[i];
                const bool open = csOpen == c.id;
                const D2D1_RECT_F row = RF(16, y, 340, 40);
                RoundFill(row, 8.f, Mix(pal.card, pal.cardHover, HoverAmount(ID_CS_ROW, (int)i)));
                RoundStroke(row, 8.f, pal.border, 1.f);
                AddHit(row, ID_CS_ROW, (int)i);
                // visibility box
                const D2D1_RECT_F box = RF(26, y + 11, 18, 18);
                if (c.visible)
                {
                    RoundFill(box, 4.f, pal.accent);
                    Text(L"\uE73E", box, 11.f, 400, pal.onAccent, 1, 1, true);
                }
                else
                    RoundStroke(box, 4.f, pal.sub, 1.4f);
                AddHit(RF(18, y, 36, 40), ID_CS_VIS, (int)i);
                Circle(66, y + 20, 6.5f, Hex((unsigned)c.color));
                std::wstring tag = c.imported ? L"Imported" : (c.ReadOnly() ? L"Read-only" : L"");
                const float tagW = tag.empty() ? 0.f : MeasureText(tag, 10.5f, 400) + 8.f;
                Text(FitText(c.name, 13.f, 600, 224.f - tagW), RF(82, y, 230.f - tagW, 40), 13.f, 600, pal.text, 0, 1);
                if (!tag.empty())
                    Text(tag, RF(318.f - tagW - 4.f, y, tagW, 40), 10.5f, 400, pal.sub, 2, 1);
                Text(open ? L"\uE70E" : L"\uE70D", RF(322, y, 28, 40), 10.f, 400, pal.sub, 1, 1, true);
                y += 44.f;
                if (!open)
                    continue;
                // ---- details of the opened calendar
                float h = 44.f + 34.f; // swatches + first button row
                const bool def = c.id == cal::kDefaultId, regular = !google && !def;
                const bool repRow = !google && !c.imported; // local calendars that can receive events
                const bool gOwner = google && c.role == L"owner"; // Google calendars you own can be deleted (the primary one cleared)
                if (!google)
                    h += 34.f + (regular || c.imported ? 40.f : 0.f) + (repRow ? 52.f : 0.f);
                else if (gOwner)
                    h += 36.f;
                const D2D1_RECT_F det = RF(16, y, 340, h);
                RoundFill(det, 8.f, Fade(pal.card, 0.7f));
                RoundStroke(det, 8.f, pal.border, 1.f);
                for (int s = 0; s < 11; ++s)
                {
                    const float cx = 36.f + (float)s * 30.f, cy = y + 22.f;
                    Circle(cx, cy, 9.f, Hex((unsigned)cal::kPalette[s]));
                    if (c.color == cal::kPalette[s])
                        CircleStroke(cx, cy, 12.f, pal.text, 1.6f);
                    AddHit(RF(cx - 13, cy - 14, 26, 28), ID_CS_COLOR, (int)i * 16 + s);
                }
                float by = y + 44.f;
                if (!google)
                {
                    if (repRow)
                    { // what a new event in this calendar repeats by: only yearly is offered (weekly / monthly are chosen on each event)
                        Text(L"Repeat new events", RF(26, by, 190, 30), 12.5f, 400, pal.sub, 0, 1);
                        FlatIcon(RF(216, by, 30, 30), ID_CS_REPEAT, (int)i, L"\uE76B", 12.f);
                        Text(RepeatName(c.repeatDefault), RF(246, by, 70, 30), 13.f, 600, pal.text, 1, 1);
                        FlatIcon(RF(316, by, 30, 30), ID_CS_REPEAT, (int)i, L"\uE76C", 12.f);
                        Text(L"Weekly and monthly repeats are set on each event.", RF(26, by + 28.f, 320, 16), 10.5f, 400, pal.sub, 0, 1);
                        by += 52.f;
                    }
                    if (regular || c.imported)
                    {
                        UseEdit(E_CS_NAME, RF(26, by, 230, 32), 8, 6);
                        Btn(RF(264, by, 82, 32), ID_CS_RENAME, (int)i, L"Rename", 0, 12.f);
                        by += 40.f;
                    }
                    // the buttons share the full 320 px width equally
                    const int nb = 2 + (c.srcUrl.empty() ? 0 : 1);
                    const float bwid = (320.f - 8.f * (float)(nb - 1)) / (float)nb;
                    float bx = 26.f;
                    Btn(RF(bx, by, bwid, 30), ID_CS_EXPORT, (int)i, L"Export .ics", 0, 12.f);
                    bx += bwid + 8.f;
                    if (!c.srcUrl.empty())
                    {
                        Btn(RF(bx, by, bwid, 30), ID_CS_REFRESH, (int)i, busy.empty() ? L"Refresh" : L"\u2026", 0, 12.f);
                        bx += bwid + 8.f;
                    }
                    if (def)
                        Btn(RF(bx, by, bwid, 30), ID_CS_CLEAR, (int)i, Armed(L"clear", c.id) ? L"Confirm clear" : L"Clear events", Armed(L"clear", c.id) ? 3 : 0, 12.f);
                    else
                        Btn(RF(bx, by, bwid, 30), ID_CS_DELETE, (int)i, Armed(L"del", c.id) ? L"Confirm" : L"Delete", Armed(L"del", c.id) ? 3 : 0, 12.f);
                }
                else
                {
                    Text(c.ReadOnly() ? L"Read-only calendar. Colour changes are sent to Google Calendar." : L"Colour changes are sent to Google Calendar.", RF(26, by - 2, 320, 30), 11.f, 400, pal.sub, 0, 1);
                    if (gOwner)
                    {
                        const bool clear = c.primary; // the primary calendar cannot be deleted, only emptied
                        const int bid = clear ? ID_CS_CLEAR : ID_CS_DELETE;
                        const bool armed = Armed(clear ? L"clear" : L"del", c.id);
                        Btn(RF(26, by + 32.f, 320, 30), bid, (int)i, armed ? L"Confirm" : (clear ? L"Clear events" : L"Delete calendar"), armed ? 3 : 0, 12.f);
                    }
                }
                y += h + 8.f;
            }
            if (!csRowMsg.empty())
                y += Para(y, csRowMsg, 11.5f, pal.sub, 20.f, 330.f) + 4.f;

            // ---- new calendar (local)
            if (!google)
            {
                if (!csNewOpen)
                    Btn(RF(16, y, 340, 34), ID_CS_NEW, 0, L"+  New calendar", 0, 13.f);
                else
                {
                    UseEdit(E_CS_NEW, RF(16, y, 250, 34), 10, 7);
                    Btn(RF(274, y, 82, 34), ID_CS_NEWADD, 0, L"Add", 1, 13.f);
                }
                y += 46.f;
            }
            else
                y += 6.f;

            // ---- import / export
            if (!google)
            {
                SettingRow(y, 196, L"Import and export", L"Google Takeout ZIP, .ics files or an iCalendar link.");
                Btn(RF(30, y + 56, 312, 32), ID_CS_IMPORT, 0, L"Import file (.zip or .ics)\u2026", 0, 12.5f);
                UseEdit(E_CS_URL, RF(30, y + 98, 222, 32), 8, 6);
                Btn(RF(260, y + 98, 82, 32), ID_CS_URLIMPORT, 0, L"Import link", 0, 11.5f);
                Text(L"A link is downloaded once. Use Refresh on that calendar to fetch it again. Export is on each calendar.", RF(30, y + 136, 312, 52), 11.f, 400, pal.sub, 0, 0, false, true);
                y += 204.f;
            }
            else
            {
                SettingRow(y, 70, L"Import and export", L"Switch to Local mode to import or export calendars.");
                y += 78.f;
            }
            {
                std::wstring m = cal::GetMsg();
                if (!busy.empty())
                    m = busy;
                if (!m.empty() && !google)
                    y += Para(y, m, 11.5f, pal.text, 20.f, 330.f) + 10.f;
            }

            // ---- Google Calendar Sync (Advanced)
            {
                const auto emails = cal::AccountEmails();
                const float h = 212.f + (float)emails.size() * 34.f;
                SettingRow(y, h, L"Google Calendar Sync (Advanced)", L"Use your own Google Cloud OAuth client (Desktop app).");
                float gy = y + 52.f;
                UseEdit(E_CS_CID, RF(30, gy, 312, 32), 8, 6);
                gy += 38.f;
                UseEdit(E_CS_SEC, RF(30, gy, 312, 32), 8, 6);
                gy += 38.f;
                Btn(RF(30, gy, 150, 32), ID_CS_SAVECRED, 0, L"Save credentials", 0, 12.f);
                Btn(RF(192, gy, 150, 32), ID_CS_CONNECT, 0, emails.empty() ? L"Connect account" : L"Add account", 1, 12.f);
                gy += 40.f;
                for (size_t i = 0; i < emails.size(); ++i)
                {
                    Text(FitText(emails[i], 12.5f, 400, 220.f), RF(30, gy, 226, 30), 12.5f, 400, pal.text, 0, 1);
                    Btn(RF(262, gy, 80, 28), ID_CS_DISC, (int)i, L"Disconnect", 0, 11.f);
                    gy += 34.f;
                }
                Btn(RF(30, gy, 312, 32), ID_CS_SYNC, 0, L"Sync now", 0, 12.5f);
                gy += 40.f;
                y += h + 8.f;
                std::wstring g = cal::GetGMsg();
                if (!busy.empty() && google)
                    g = busy;
                if (!g.empty())
                    y += Para(y, g, 11.5f, pal.text, 20.f, 330.f) + 10.f;
            }

            // ---- Help (expandable card: same look and motion as the About card in Settings)
            {
                const float t = HelpT();
                csHelpTop = y;
                const float full = (csHelpOpen || t > 0.f) ? HelpFullH() : 62.f;
                const float cardH = 62.f + (full - 62.f) * t;
                const D2D1_RECT_F card = RF(16, y, 340, cardH), head = RF(16, y, 340, 62);
                const float hov = HoverAmount(ID_CS_HELP);
                RoundFill(card, 8.f, Mix(pal.card, pal.cardHover, hov * (1.f - t)));
                RoundStroke(card, 8.f, pal.border, 1.f);
                AddHit(head, ID_CS_HELP);
                rt->PushAxisAlignedClip(Inset(card, 1, 1), D2D1_ANTIALIAS_MODE_ALIASED);
                Text(L"Help", RF(30, y + 10, 200, 22), 14.5f, 600, pal.text, 0, 1);
                Text(L"Importing calendars and Google sync setup", RF(30, y + 32, 280, 20), 11.f, 400, pal.sub, 0, 1);
                const float a1 = Clamp01((t - 0.35f) / 0.65f);
                if (a1 > 0.01f)
                {
                    const float savedOpacity = drawOpacity;
                    const size_t h0 = hits.size();
                    drawOpacity = savedOpacity * a1; // text, badges and links fade in together
                    HelpBody(y + 66.f, true);
                    drawOpacity = savedOpacity;
                    if (t <= 0.6f) // links only become clickable once the card is mostly open
                        hits.erase(hits.begin() + (std::ptrdiff_t)h0, hits.end());
                }
                rt->PopAxisAlignedClip();
                Text(t < 0.5f ? L"\uE70D" : L"\uE70E", RF(316, y, 28, 62), 11.f, 400, pal.sub, 1, 1, true);
                y += cardH + 8.f;
            }
            calSetBottom = y + 12.f;
        }

        void CsClick(int id, int param)
        {
            auto calAt = [&](int i) -> const cal::Calendar *
            { return i >= 0 && i < (int)csList.size() ? &csList[(size_t)i] : nullptr; };
            switch (id)
            {
            case ID_CS_BACK:
                CloseCalSettings();
                return;
            case ID_CS_MODE:
            {
                const std::wstring err = cal::SetMode(param);
                if (!err.empty())
                    SetStatus(err); // shown at the bottom, where the user is looking
                csOpen.clear();
                csNewOpen = false;
                evView = 0;
                break;
            }
            case ID_CS_ALLON:
            case ID_CS_ALLOFF:
                cal::CalSetAllVisible(id == ID_CS_ALLON);
                break;
            case ID_CS_VIS:
                if (auto *c = calAt(param))
                    cal::CalSetVisible(c->id, !c->visible);
                break;
            case ID_CS_ROW:
                if (auto *c = calAt(param))
                {
                    csOpen = csOpen == c->id ? std::wstring() : c->id;
                    csRowMsg.clear();
                    if (!csOpen.empty())
                        SetWindowTextW(edits[E_CS_NAME], c->name.c_str());
                }
                break;
            case ID_CS_COLOR:
                if (auto *c = calAt(param / 16))
                    if (param % 16 < 11)
                        cal::CalSetColor(c->id, cal::kPalette[param % 16]);
                break;
            case ID_CS_REPEAT:
                if (auto *c = calAt(param))
                    cal::CalSetRepeat(c->id, c->repeatDefault == 4 ? 0 : 4);
                break;
            case ID_CS_RENAME:
                if (auto *c = calAt(param))
                {
                    const std::wstring err = cal::CalRename(c->id, EditText(E_CS_NAME));
                    if (!err.empty())
                        SetStatus(err);
                }
                break;
            case ID_CS_DELETE:
                if (auto *c = calAt(param))
                {
                    if (!Armed(L"del", c->id))
                    {
                        Arm(L"del", c->id);
                        SetStatus(L"Click Confirm to delete this calendar and its events");
                    }
                    else
                    {
                        const std::wstring err = cal::CalDelete(c->id);
                        if (!err.empty())
                            SetStatus(err);
                        else if (cal::g_mode.load() == 1)
                            SetStatus(L"Calendar deleted. Updating Google\u2026");
                        csOpen.clear();
                        csArmedUntil = 0;
                    }
                }
                break;
            case ID_CS_CLEAR:
                if (auto *c = calAt(param))
                {
                    if (!Armed(L"clear", c->id))
                    {
                        Arm(L"clear", c->id);
                        SetStatus(L"Click Confirm to remove every event");
                    }
                    else
                    {
                        if (cal::g_mode.load() == 1)
                        {
                            const std::wstring err = cal::GoogleRemoveCalendar(c->id, false);
                            SetStatus(err.empty() ? L"Events removed. Updating Google\u2026" : err);
                        }
                        else
                        {
                            const int n = cal::CalClear(c->id);
                            SetStatus(L"Removed " + std::to_wstring(n) + (n == 1 ? L" event" : L" events"));
                        }
                        csArmedUntil = 0;
                    }
                }
                break;
            case ID_CS_EXPORT:
                if (auto *c = calAt(param))
                {
                    std::wstring path;
                    if (cal::PickSaveFile(hwnd, cal::ExportSuggestedName(c->id), path))
                        csRowMsg = cal::ExportCalendar(c->id, path);
                }
                break;
            case ID_CS_REFRESH:
                if (auto *c = calAt(param))
                    cal::RefreshUrlAsync(c->id);
                break;
            case ID_CS_NEW:
                csNewOpen = true;
                SetWindowTextW(edits[E_CS_NEW], L"");
                pendingFocus = E_CS_NEW;
                break;
            case ID_CS_NEWADD:
            {
                const std::wstring err = cal::CalAdd(EditText(E_CS_NEW), cal::kPalette[(csList.size() + 4) % 11]);
                if (!err.empty())
                    SetStatus(err);
                if (err.empty())
                    csNewOpen = false;
                break;
            }
            case ID_CS_IMPORT:
            {
                std::wstring path;
                if (cal::PickOpenFile(hwnd, path))
                    cal::ImportFileAsync(path);
                break;
            }
            case ID_CS_URLIMPORT:
                cal::ImportUrlAsync(EditText(E_CS_URL));
                break;
            case ID_CS_SAVECRED:
            case ID_CS_CONNECT:
            {
                const bool entered = !EditText(E_CS_CID).empty() || !EditText(E_CS_SEC).empty();
                cal::SaveCredentials(EditText(E_CS_CID), EditText(E_CS_SEC));
                SetWindowTextW(edits[E_CS_CID], L""); // saved: the boxes empty and their cue text says so
                SetWindowTextW(edits[E_CS_SEC], L"");
                UpdateCredCues();
                if (id == ID_CS_CONNECT)
                    cal::ConnectAsync();
                else
                    SetStatus(entered ? L"Credentials saved" : L"Enter a Client ID and Secret first");
                break;
            }
            case ID_CS_DISC:
            {
                const auto em = cal::AccountEmails();
                if (param >= 0 && param < (int)em.size())
                {
                    if (cal::Disconnect(em[(size_t)param]))
                        cal::SetGMsg(L"Disconnected " + em[(size_t)param] + L".");
                    else
                        cal::SetGMsg(L"Another task is still running. Try again in a moment.");
                }
                break;
            }
            case ID_CS_SYNC:
                if (!cal::HasAccounts())
                    cal::SetGMsg(L"Connect a Google account first.");
                else
                {
                    cal::g_forcePull = true;
                    cal::GoogleWake();
                    cal::SetGMsg(L"Syncing\u2026");
                }
                break;
            case ID_CS_HELP:
                csHelpOpen = !csHelpOpen;
                helpA.Go(csHelpOpen ? 1.f : 0.f, HelpT());
                StartFrames(hwnd, TIMER_ABOUT_ANIM);
                if (csHelpOpen)
                { // glide down so the whole expanded card is visible (as the About card does)
                    panelScrollTarget = std::max(0.f, csHelpTop + HelpFullH() + 12.f - ContentViewportBottom());
                    panelScrollStarted = MonoMs();
                    KickScroll();
                }
                return;
            case ID_CS_LINK:
                if (param >= 0 && param < (int)csLinks.size())
                    ShellExecuteW(nullptr, L"open", csLinks[(size_t)param].c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                return;
            }
            ResizePanelToContent();
            Invalidate();
        }
        // Enter inside one of the calendar-settings text boxes.
        bool CalSettingsEnter()
        {
            if (tab != TAB_SETTINGS || settingsSub != 1)
                return false;
            const HWND f = GetFocus();
            if (f == edits[E_CS_URL])
                CsClick(ID_CS_URLIMPORT, 0);
            else if (f == edits[E_CS_CID] || f == edits[E_CS_SEC])
                CsClick(ID_CS_SAVECRED, 0);
            else if (f == edits[E_CS_NEW])
                CsClick(ID_CS_NEWADD, 0);
            else if (f == edits[E_CS_NAME])
            {
                for (size_t i = 0; i < csList.size(); ++i)
                    if (csList[i].id == csOpen)
                        CsClick(ID_CS_RENAME, (int)i);
            }
            else
                return false;
            return true;
        }
        bool IsWhenSlot(HWND h, int &slot) const
        {
            for (int s : {E_EV_SD, E_EV_ST, E_EV_ED, E_EV_ET})
                if (edits[s] == h)
                {
                    slot = s;
                    return true;
                }
            return false;
        }

        // ---- stopwatch ---------------------------------------------------------------------------------
        void PaintStopwatch()
        {
            Text(td::FmtStopwatch(snap.swMs, true), RF(0, 66, kPanelW, 90), 58.f, 600, pal.text, 1, 1);
            const float cy = 206;
            IconBtn(kPanelW / 2 - 90, cy, 52, ID_SW_RESET, 0, L"\uE777", 0, 18.f);
            IconBtn(kPanelW / 2, cy, 70, ID_SW_TOGGLE, 0, snap.swRunning ? L"\uE769" : L"\uE768", 1, 24.f);
            IconBtn(kPanelW / 2 + 90, cy, 52, ID_SW_LAP, 0, L"\uE7C1", 0, 18.f);
            if (snap.laps.empty())
            {
                Text(L"Start the stopwatch, then press the flag to record laps.", RF(24, 276, kPanelW - 48, 40), 12.f, 400,
                     pal.sub, 1, 0, false, true);
                return;
            }
            Text(L"Laps", RF(20, kLapRegionTop + 2, 200, 24), 13.f, 600, pal.text, 0, 1);
            const int total = (int)snap.laps.size();
            const float off = SnapPx(lapSm.pos);
            const float viewTop = kLapTop - 4.f, viewBottom = kLapTop + LapViewH();
            rt->PushAxisAlignedClip(RF(0, viewTop, kPanelW, viewBottom - viewTop), D2D1_ANTIALIAS_MODE_ALIASED);
            for (int v = 0; v < total; ++v) // row v shows the v-th newest lap
            {
                const float top = kLapTop + v * kLapRow - off;
                if (top + kLapRow < viewTop)
                    continue;
                if (top > viewBottom)
                    break;
                const int idx = total - 1 - v;
                const long long tot = snap.laps[idx], split = tot - (idx > 0 ? snap.laps[idx - 1] : 0);
                D2D1_RECT_F r = RF(16, top, 340, kLapRow - 4);
                RoundFill(r, 6.f, pal.card);
                RoundStroke(r, 6.f, pal.border, 1.f);
                Text(L"Lap " + std::to_wstring(idx + 1), RF(30, r.top, 70, RH(r)), 13.f, 400, pal.sub, 0, 1);
                Text(td::FmtStopwatch(split, true), RF(100, r.top, 120, RH(r)), 14.f, 600, pal.text, 1, 1);
                Text(td::FmtStopwatch(tot, true), RF(220, r.top, 112, RH(r)), 13.f, 400, pal.sub, 2, 1);
            }
            rt->PopAxisAlignedClip();
        }

        // ---- timer -----------------------------------------------------------------------------------------
        void PaintTimer()
        {
            UseEdit(E_TNAME, RF(16, 58, 340, 36), 10, 7);
            static const wchar_t *labels[3] = {L"hours", L"min", L"sec"};
            for (int i = 0; i < 3; ++i)
            {
                const float bx = 28.f + i * 110; // 28 | 96 | 14 | 96 | 14 | 96 | 28
                FlatIcon(RF(bx, 102, 96, 24), ID_TM_STEP, i * 2 + 1, L"\uE70E");
                UseEdit(E_TH + i, RF(bx, 126, 96, 50), 4, 6);
                FlatIcon(RF(bx, 176, 96, 24), ID_TM_STEP, i * 2, L"\uE70D");
                Text(labels[i], RF(bx, 200, 96, 16), 11.f, 400, pal.sub, 1, 1);
            }
            std::vector<D2D1_RECT_F> rects;
            D2D1_RECT_F saveR{0, 0, 0, 0};
            const float pb = LayoutPresets(&rects, &saveR, 228.f);
            for (size_t i = 0; i < rects.size(); ++i)
            {
                Chip(rects[i], ID_TM_PRESET, (int)i, snap.presets[i].name, false);
                if (presetDeleteIndex == (int)i)
                    FlatIcon(RF(rects[i].right + 2.f, rects[i].top, 20.f, RH(rects[i])), ID_TM_PRESET_DELETE, (int)i, L"\uE711", 10.f);
            }
            if (saveR.right > saveR.left)
                Chip(saveR, ID_TM_SAVEPRESET, 0, L"+ Save", false);
            Text(L"Right-click a preset to show its remove button", RF(16, pb + 6, 340, 16), 10.5f, 400, pal.sub, 0, 0, false, true);
            float y = pb + 32;
            Btn(RF(16, y, 340, 40), ID_TM_START, 0, L"Start", 1, 15.f);
            y += 40 + 18;
            if (snap.timers.empty())
                return;
            Text(L"Running timers", RF(20, y, 200, 22), 13.f, 600, pal.text, 0, 1);
            y += 26;
            for (size_t idx = 0; idx < snap.timers.size(); ++idx)
            {
                const td::TimerView &t = snap.timers[idx];
                D2D1_RECT_F r = RF(16, y + (float)idx * 64, 340, 60);
                RoundFill(r, 8.f, pal.card);
                RoundStroke(r, 8.f, pal.border, 1.f);
                std::wstring sub = t.name.empty() ? std::wstring(L"Timer") : t.name;
                if (!t.running)
                    sub += L"  \u00B7  paused";
                else if (t.endWall)
                {
                    SYSTEMTIME e = td::WallToLocal(t.endWall);
                    sub += L"  \u00B7  ends " + td::FmtTimeOfDay(e.wHour, e.wMinute); // honours 12 h / 24 h
                }
                Text(sub, RF(30, r.top + 6, 200, 16), 11.5f, 400, pal.sub, 0, 1);
                Text(td::FmtClock((t.remainMs + 999) / 1000 * 1000), RF(30, r.top + 20, 190, 26), 21.f, 600, pal.text, 0, 1);
                Progress(RF(30, r.bottom - 11, 200, 3), t.totalMs > 0 ? 1.f - (float)t.remainMs / (float)t.totalMs : 0.f);
                const float mid = r.top + RH(r) / 2;
                IconBtn(286, mid, 32, ID_TM_TOGGLE, t.id, t.running ? L"\uE769" : L"\uE768", 0, 13.f);
                IconBtn(326, mid, 32, ID_TM_CANCEL, t.id, L"\uE711", 0, 12.f);
            }
        }

        void StartTimerFromEdits()
        {
            const int h = GetEditInt(E_TH), m = GetEditInt(E_TM), s = GetEditInt(E_TS);
            const long long ms = ((h * 60LL + m) * 60LL + s) * 1000LL;
            if (ms < 1000)
            {
                SetStatus(L"Set a time first");
                return;
            }
            wchar_t nm[64] = {};
            GetWindowTextW(edits[E_TNAME], nm, 64);
            td::g_eng.TimerStart(nm, ms);
            SetWindowTextW(edits[E_TNAME], L"");
            Invalidate();
        }

        void ApplyPreset(int idx)
        {
            if (idx < 0 || idx >= (int)snap.presets.size())
                return;
            const long long secs = snap.presets[idx].secs;
            SetEditInt(E_TH, (int)std::min(99LL, secs / 3600));
            SetEditInt(E_TM, (int)((secs / 60) % 60));
            SetEditInt(E_TS, (int)(secs % 60));
            const std::wstring &nm = snap.presets[idx].name;
            SetWindowTextW(edits[E_TNAME], nm == td::FmtDuration(secs * 1000) ? L"" : nm.c_str());
        }

        void SavePresetFromEdits()
        {
            const long long secs = GetEditInt(E_TH) * 3600LL + GetEditInt(E_TM) * 60LL + GetEditInt(E_TS);
            if (secs < 1)
            {
                SetStatus(L"Set a time first");
                return;
            }
            wchar_t nm[64] = {};
            GetWindowTextW(edits[E_TNAME], nm, 64);
            td::g_eng.PresetAdd(nm, secs);
            SetStatus(L"Preset saved");
        }

        // ---- alarm -----------------------------------------------------------------------------------------------
        static std::wstring DaysText(unsigned days)
        {
            if (days == 0)
                return L"Once";
            if (days == 0x7F)
                return L"Every day";
            std::wstring o;
            const int fdow = FirstDayOfWeekSun();
            for (int c = 0; c < 7; ++c)
            {
                const int d = (fdow + c) % 7;
                if (!(days & (1u << d)))
                    continue;
                if (!o.empty())
                    o += L", ";
                o += WeekdayName(d, L"ddd");
            }
            return o;
        }

        void OpenAlarmEditor(int id)
        {
            edit = td::AlarmItem();
            bool found = false;
            for (auto &a : snap.alarms)
                if (a.id == id)
                {
                    edit = a;
                    found = true;
                    break;
                }
            if (!found)
            {
                SYSTEMTIME now;
                GetLocalTime(&now);
                edit.id = 0;
                edit.hh = now.wHour;
                edit.mm = now.wMinute;
                edit.days = 0;
                edit.enabled = true;
                edit.snoozeMin = td::g_set.alarmSnooze.load(); // last used snooze
                edit.label.clear();
                edit.sound = td::g_set.alarmSound.load(); // last used / default sound
            }
            if (td::g_set.Use24())
                SetEditInt(E_AH, edit.hh);
            else
            {
                int h12 = edit.hh % 12;
                SetEditInt(E_AH, h12 == 0 ? 12 : h12);
                editPM = edit.hh >= 12;
            }
            SetEditInt(E_AM, edit.mm);
            SetWindowTextW(edits[E_ALABEL], edit.label.c_str());
            alarmEditing = true;
            panelScroll = panelScrollFrom = panelScrollTarget = 0.f;
            panelScrollStarted = 0;
            StopFrames(hwnd, TIMER_SCROLL_ANIM);
            ResizePanelToContent();
            StartContentTransition();
        }

        void CloseAlarmEditor()
        {
            alarmEditing = false;
            StopPreviewSound();
            panelScroll = panelScrollFrom = panelScrollTarget = 0.f;
            panelScrollStarted = 0;
            StopFrames(hwnd, TIMER_SCROLL_ANIM);
            ResizePanelToContent();
            StartContentTransition();
        }

        void SaveAlarmFromEditor()
        {
            const int v = GetEditInt(E_AH);
            if (td::g_set.Use24())
                edit.hh = std::min(23, std::max(0, v));
            else
                edit.hh = std::min(12, std::max(1, v)) % 12 + (editPM ? 12 : 0);
            edit.mm = std::min(59, std::max(0, GetEditInt(E_AM)));
            wchar_t nm[64] = {};
            GetWindowTextW(edits[E_ALABEL], nm, 64);
            edit.label = nm;
            edit.enabled = true;
            td::g_eng.AlarmSave(edit);
            // The tone and snooze just chosen become the defaults for the next alarm.
            td::g_set.alarmSound = std::min(td::kSoundCount - 1, std::max(0, edit.sound));
            td::g_set.alarmSnooze = std::min(60, std::max(1, edit.snoozeMin));
            td::g_set.Save();
            CloseAlarmEditor();
        }

        void PaintAlarm()
        {
            if (alarmEditing)
            {
                PaintAlarmEditor();
                return;
            }
            Text(L"Alarms", RF(16, 54, 200, 36), 20.f, 600, pal.text, 0, 1);
            IconBtn(kPanelW - 33, 72, 34, ID_AL_ADD, 0, L"\uE710", 1, 14.f);
            if (snap.alarms.empty())
            {
                Text(L"No alarms yet. Press + to add one.", RF(24, 140, kPanelW - 48, 30), 13.f, 400, pal.sub, 1, 1);
                return;
            }
            for (size_t idx = 0; idx < snap.alarms.size(); ++idx)
            {
                const td::AlarmItem &a = snap.alarms[idx];
                D2D1_RECT_F r = RF(16, 102 + (float)idx * 70, 340, 62);
                RoundFill(r, 8.f, Mix(pal.card, pal.cardHover, HoverAmount(ID_AL_ROW, a.id)));
                RoundStroke(r, 8.f, pal.border, 1.f);
                AddHit(r, ID_AL_ROW, a.id);
                Text(td::FmtTimeOfDay(a.hh, a.mm), RF(30, r.top + 5, 190, 32), 24.f, 600, a.enabled ? pal.text : pal.sub, 0, 1);
                const std::wstring sub = (a.label.empty() ? std::wstring() : a.label + L"  \u00B7  ") + DaysText(a.days);
                Text(sub, RF(30, r.top + 37, 220, 18), 11.5f, 400, pal.sub, 0, 1);
                FlatIcon(RF(258, r.top + 15, 32, 32), ID_AL_DEL, a.id, L"\uE74D", 14.f);
                UiWindow::Toggle(302, r.top + 21, ID_AL_TOGGLE, a.enabled, a.id);
            }
        }

        void PaintAlarmEditor()
        {
            const bool use24 = td::g_set.Use24();
            Text(edit.id ? L"Edit alarm" : L"New alarm", RF(16, 54, 300, 30), 20.f, 600, pal.text, 0, 1);

            // Hour / minute pickers, centred as a group (an AM/PM column joins them in 12 h mode).
            const float hx = use24 ? 88.f : 39.f, mx = hx + 108.f;
            for (int i = 0; i < 2; ++i)
            {
                const float bx = i == 0 ? hx : mx;
                FlatIcon(RF(bx, 90, 88, 24), ID_AL_STEP, i * 2 + 1, L"\uE70E");
                UseEdit(E_AH + i, RF(bx, 114, 88, 52), 4, 8);
                FlatIcon(RF(bx, 166, 88, 24), ID_AL_STEP, i * 2, L"\uE70D");
            }
            Text(L":", RF(hx + 88, 114, 20, 52), 28.f, 600, pal.text, 1, 1);
            Text(L"hours", RF(hx, 190, 88, 16), 11.f, 400, pal.sub, 1, 1);
            Text(L"min", RF(mx, 190, 88, 16), 11.f, 400, pal.sub, 1, 1);
            if (!use24)
            {
                Chip(RF(mx + 102, 114, 84, 24), ID_AL_PM, 0, L"AM", !editPM);
                Chip(RF(mx + 102, 142, 84, 24), ID_AL_PM, 1, L"PM", editPM);
            }
            UseEdit(E_ALABEL, RF(16, 216, 340, 36), 10, 7);

            const int fdow = FirstDayOfWeekSun();
            for (int c = 0; c < 7; ++c)
            {
                const int d = (fdow + c) % 7;
                std::wstring n = WeekdayName(d, L"ddd");
                if (n.size() > 3)
                    n.resize(3);
                Chip(RF(20.f + c * 48, 262, 44, 30), ID_AL_DAY, d, n, (edit.days & (1u << d)) != 0);
            }
            Text(L"No days selected: rings once", RF(16, 296, 340, 14), 10.5f, 400, pal.sub, 0, 1);

            // Snooze + sound rows share one card style; their controls are right-aligned to the card padding.
            auto card = [&](float y, const wchar_t *label)
            {
                D2D1_RECT_F c = RF(16, y, 340, 44);
                RoundFill(c, 8.f, pal.card);
                RoundStroke(c, 8.f, pal.border, 1.f);
                Text(label, RF(30, y, 90, 44), 14.f, 400, pal.text, 0, 1);
            };
            card(320, L"Snooze");
            FlatIcon(RF(212, 326, 32, 32), ID_AL_SNOOZE, 0, L"\uE70D", 12.f);
            Text(std::to_wstring(edit.snoozeMin) + L" min", RF(244, 320, 66, 44), 13.f, 600, pal.text, 1, 1);
            FlatIcon(RF(310, 326, 32, 32), ID_AL_SNOOZE, 1, L"\uE70E", 12.f);

            card(372, L"Sound");
            FlatIcon(RF(118, 378, 32, 32), ID_AL_SOUND, 0, L"\uE76B", 12.f);
            Text(td::kSoundNames[std::min(td::kSoundCount - 1, std::max(0, edit.sound))], RF(150, 372, 124, 44), 12.5f, 600, pal.text, 1, 1);
            FlatIcon(RF(274, 378, 32, 32), ID_AL_SOUND, 1, L"\uE76C", 12.f);
            IconBtn(326, 394, 32, ID_AL_SOUND_PLAY, 0, L"\uE768", 1, 12.f);

            Btn(RF(16, 428, 166, 40), ID_AL_SAVE, 0, L"Save", 1, 14.f);
            Btn(RF(190, 428, 166, 40), ID_AL_CANCEL, 0, L"Cancel", 0, 14.f);
        }

        // ---- notes: list, rich preview, editor ------------------------------------------------------------------------
        static std::wstring Snippet(const std::wstring &body)
        {
            size_t i = 0;
            while (i < body.size())
            {
                const size_t e = body.find_first_of(L"\r\n", i);
                std::wstring line = body.substr(i, e == std::wstring::npos ? std::wstring::npos : e - i);
                size_t k = 0;
                while (k < line.size() && wcschr(L" \t#>*-_`$|", line[k]))
                    ++k;
                line = line.substr(k);
                if (!line.empty())
                {
                    if (line.size() > 110)
                        line.resize(110);
                    return line;
                }
                if (e == std::wstring::npos)
                    break;
                i = e + 1;
            }
            return L"";
        }

        void DeleteIcon(D2D1_RECT_F r, int noteId)
        {
            const bool armed = noteDelArmedId == noteId && MonoMs() < noteDelArmedUntil;
            const float hov = HoverAmount(ID_NOTE_DEL, noteId);
            if (armed)
                RoundFill(r, 6.f, Mix(pal.danger, pal.dangerHover, hov));
            else if (hov > 0.001f)
                RoundFill(r, 6.f, Fade(pal.cardHover, hov));
            Text(L"\uE74D", r, 12.f, 400, armed ? Hex(0xFFFFFF) : pal.text, 1, 1, true);
            AddHit(r, ID_NOTE_DEL, noteId);
        }

        void PaintNotes()
        {
            if (noteView != 0 && !FindNote(curNote))
                noteView = 0;
            if (noteView == 1)
                PaintNotePreview();
            else if (noteView == 2)
                PaintNoteEditor();
            else
                PaintNoteList();
        }

        void PaintNoteList()
        {
            Text(L"Notes", RF(14, 52, 150, 30), 17.f, 600, pal.text, 0, 1);
            IconBtn(349, 67, 28, ID_NOTE_ADD, 0, L"\uE710", 1, 13.f);
            FlatIcon(RF(304, 52, 30, 30), ID_NOTE_SEARCH, 0, L"\uE721", 13.f); // search (Ctrl+F)
            const float sk = NoteSearchK();
            if (sk > 0.002f)
                UseEdit(E_NSEARCH, RF(16, 88, 340, 30.f * sk), 10.f, std::min(6.f, 30.f * sk * 0.18f));
            if (notes.empty())
            {
                Text(L"No notes yet. Press + to add one.", RF(24, 130, 324, 30), 13.f, 400, pal.sub, 1, 1);
                return;
            }
            const std::vector<int> shown = NoteShown();
            const float top0 = 92.f + 40.f * sk;
            if (shown.empty())
            {
                Text(L"No matching notes", RF(24, top0 + 24.f, 324, 30), 13.f, 400, pal.sub, 1, 1);
                return;
            }
            for (size_t k = 0; k < shown.size(); ++k)
            {
                const Note &n = notes[(size_t)shown[k]];
                D2D1_RECT_F r = RF(8, top0 + (float)k * 60.f, 356, 54);
                RoundFill(r, 8.f, Mix(pal.card, pal.cardHover, HoverAmount(ID_NOTE_OPEN, n.id)));
                RoundStroke(r, 8.f, pal.border, 1.f);
                AddHit(r, ID_NOTE_OPEN, n.id);
                const SYSTEMTIME when = td::WallToLocal(n.modified * 1000);
                Text(DateStr(when, L"MMM d"), RF(r.right - 108, r.top + 8, 70, 18), 10.5f, 400, pal.sub, 2, 1);
                Text(n.title.empty() ? std::wstring(L"Untitled") : n.title, RF(20, r.top + 8, 236, 20), 13.5f, 600,
                     n.title.empty() ? pal.sub : pal.text, 0, 1);
                const std::wstring snip = Snippet(n.body);
                Text(snip.empty() ? std::wstring(L"Empty note") : snip, RF(20, r.top + 29, 300, 18), 11.5f, 400, pal.sub, 0, 1);
                DeleteIcon(RF(r.right - 34, r.top + 14, 26, 26), n.id);
            }
        }

        void PaintNotePreview()
        {
            Note *n = FindNote(curNote);
            FlatIcon(RF(4, 51, 30, 30), ID_NOTE_BACK, 0, L"\uE72B", 13.f);
            Text(n->title.empty() ? std::wstring(L"Untitled") : n->title, RF(38, 50, 138, 32), 14.f, 600, pal.text, 0, 1);
            FlatIcon(RF(178, 51, 26, 30), ID_NOTE_ZOOM, 0, L"\uE76B", 11.f);
            Text(std::to_wstring(noteZoom) + L"%", RF(204, 50, 42, 32), 11.5f, 600, pal.sub, 1, 1);
            FlatIcon(RF(246, 51, 26, 30), ID_NOTE_ZOOM, 1, L"\uE76C", 11.f);
            FlatIcon(RF(272, 51, 22, 30), ID_NOTE_EXPORT, 0, L"\uE74E", 12.f); // export as .md
            FlatIcon(RF(294, 51, 30, 30), ID_NOTE_COPY, 0, L"\uE8C8", 13.f); // copy the body text (not the title)
            FlatIcon(RF(334, 51, 30, 30), ID_NOTE_EDIT, 0, L"\uE70F", 13.f);

            const float cardH = panelH - 96.f;
            const D2D1_RECT_F card = RF(8, 88, 356, cardH);
            RoundFill(card, 8.f, pal.card);
            RoundStroke(card, 8.f, pal.border, 1.f);
            EnsureDoc();
            if (n->body.empty() || rich::Trim(n->body).empty())
            {
                Text(L"Empty note. Tap the pencil to write or paste something.", RF(24, 120, 324, 40), 12.f, 400, pal.sub, 1, 0, false, true);
                return;
            }
            const float scroll = SnapPx(PreviewNow());
            rt->PushAxisAlignedClip(RF(9, 89, 354, cardH - 2), D2D1_ANTIALIAS_MODE_ALIASED);
            rich::DrawOps(*this, doc.ops, 20.f, 98.f - scroll, 89.f, 88.f + cardH);
            rt->PopAxisAlignedClip();
            // Only the link text itself is clickable (each word of a link is its own hit area).
            noteLinks.clear();
            for (const rich::Op &o : doc.ops)
            {
                if (o.kind != rich::OP_TEXT || o.url.empty() || noteLinks.size() >= 400)
                    continue;
                const rich::FontInfo &fi = rich::Font(o.st);
                const float top = 98.f - scroll + o.y - fi.baseline, bottom = top + fi.height;
                if (bottom < 89.f || top > 88.f + cardH - 2.f)
                    continue;
                noteLinks.push_back(o.url);
                AddHit(RF(20.f + o.x, std::max(89.f, top), o.x2, std::min(88.f + cardH - 2.f, bottom) - std::max(89.f, top)), ID_NOTE_LINK,
                       (int)noteLinks.size() - 1);
            }
            const float mx = PreviewMax();
            if (mx > 0.5f)
            { // very thin scroll indicator
                const float trackTop = 96.f, trackH = cardH - 16.f;
                const float thumbH = std::min(trackH, std::max(22.f, trackH * PreviewViewH() / (doc.height + 6.f)));
                RoundFill(RF(card.right - 5.f, trackTop + (trackH - thumbH) * (scroll / mx), 2.f, thumbH), 1.f, Fade(pal.sub, 0.8f));
            }
        }

        void PaintNoteEditor()
        {
            Note *n = FindNote(curNote);
            FlatIcon(RF(4, 51, 30, 30), ID_NOTE_BACK, 0, L"\uE72B", 13.f);
            const int chars = (int)(n->title.size() + n->body.size());
            Text(std::to_wstring(chars) + (chars == 1 ? L" character" : L" characters") + L"  \u00B7  saved automatically", RF(38, 50, 280, 32), 11.5f, 400, pal.sub, 0, 1);
            DeleteIcon(RF(334, 52, 28, 28), n->id);
            UseEdit(E_NTITLE, RF(8, 88, 356, 34), 10, 6);
            const float by = 128.f, bh = panelH - 8.f - by;
            const D2D1_RECT_F bf = RF(8, by, 356, bh);
            UseEdit(E_NBODY, bf, 10, 8);
            editRect[E_NBODY].right -= 6.f; // room for the thin scroll indicator
            const int total = (int)SendMessageW(edits[E_NBODY], EM_GETLINECOUNT, 0, 0);
            const int first = (int)SendMessageW(edits[E_NBODY], EM_GETFIRSTVISIBLELINE, 0, 0);
            const int vis = std::max(1, (int)(RH(editRect[E_NBODY]) / bodyLineH));
            if (total > vis)
            {
                const float trackTop = by + 8.f, trackH = bh - 16.f;
                const float thumbH = std::max(18.f, trackH * (float)vis / (float)total);
                const float f = Clamp01((float)first / (float)std::max(1, total - vis));
                RoundFill(RF(bf.right - 6.f, trackTop + (trackH - thumbH) * f, 2.f, thumbH), 1.f, Fade(pal.sub, 0.8f));
            }
        }

        // ---------------------------------------------------------------- stacked mode: collapse / extend
        // With the notification panel above, the WinKlok panel can fold into a slim strip (date + chevron) and the
        // notification panel grows into the room it frees, like the native flyout. The choice is remembered.
        bool stackMode = false, collapsed = false;
        float stackK = 0.f; // 0 = full panel, 1 = strip
        float stackAnimFrom = 0.f, stackAnimTo = 0.f;
        ULONGLONG stackAnimStart = 0;
        int stackXPx = 0, stackWPx = 0, stackBottomPx = 0;

        float CurPanelH() const { return panelH + (CollapsedH() - panelH) * stackK; }
        void ApplyStackGeometry()
        {
            const int hpx = (int)std::lround(CurPanelH() * Scale()), ypx = dockTop ? stackBottomPx : stackBottomPx - hpx; // (top bar: the anchor is the top edge)
            SetWindowPos(hwnd, nullptr, stackXPx, ypx, stackWPx, hpx, SWP_NOZORDER | SWP_NOACTIVATE);
            NotifFollowStack(stackXPx, ypx, stackWPx);
            Invalidate();
        }
        void ToggleCollapse()
        {
            if (!stackMode || !IsWindowVisible(hwnd) || panelAnimation != PanelAnimationState::Idle)
                return;
            collapsed = !collapsed;
            Wh_SetIntValue(L"stackCollapsed", collapsed ? 1 : 0);
            StopTouchpadFling();
            RECT r{};
            GetWindowRect(hwnd, &r);
            stackXPx = r.left;
            stackWPx = r.right - r.left;
            stackBottomPx = dockTop ? r.top : r.bottom; // the panel stays anchored next to the taskbar; its far edge moves
            stackAnimFrom = stackK;
            stackAnimTo = collapsed ? 1.f : 0.f;
            stackAnimStart = MonoMs();
            StartFrames(hwnd, TIMER_STACK_ANIM);
        }
        void AdvanceStack()
        {
            const float t = Clamp01((float)(MonoMsD() - (double)stackAnimStart) / 260.f);
            stackK = stackAnimFrom + (stackAnimTo - stackAnimFrom) * EaseInOutCubic(t);
            if (t >= 1.f)
            {
                stackK = stackAnimTo;
                StopFrames(hwnd, TIMER_STACK_ANIM);
            }
            ApplyStackGeometry();
        }
        void PaintCollapsedStrip()
        {
            SYSTEMTIME now{}, utc{};
            GetLocalTime(&now);
            GetSystemTime(&utc);
            const float stripH = CollapsedH();
            const float hov = HoverAmount(ID_STACK_TOGGLE);
            if (hov > 0.001f)
                RoundFill(RF(4, 4, kPanelW - 8, stripH - 8), 6.f, Fade(pal.cardHover, hov));
            Text(DateStr(now, L"dddd, MMMM d"), RF(16, 0, 300, kCollapsedH), 14.5f, 600, pal.text, 0, 1);
            Text(L"\uE70E", RF(kPanelW - 42, 0, 30, kCollapsedH), 12.f, 400, pal.sub, 1, 1, true);
            // The additional clocks stay visible under the date, laid out exactly like the calendar page does.
            for (size_t i = 0; i < additionalClocks.size(); ++i)
            {
                const float y = kCollapsedH - 10.f + (float)i * kCalClockRowH;
                const std::wstring value = FormatAdditionalClock(additionalClocks[i], utc, now);
                Text(FitText(additionalClocks[i].label, 12.5f, 400, 136.f), RF(16.f, y, 136.f, kCalClockRowH), 12.5f, 400, pal.text, 0, 1);
                Text(FitText(value, 12.5f, 400, 200.f), RF(156.f, y, 200.f, kCalClockRowH), 12.5f, 400, pal.text, 2, 1);
            }
            AddHit(RF(0, 0, kPanelW, stripH), ID_STACK_TOGGLE);
        }

        // ---------------------------------------------------------------- tasks
        // Storage: one value ("todos"), a line per task: id|done|0|0|created|text. (The two zero fields belonged to
        // earlier drafts - starred / due date - and are kept so lists saved by them stay readable.)
        struct Todo
        {
            int id = 0;
            bool done = false;
            long long created = 0; // unix seconds
            std::wstring text;
        };
        std::vector<Todo> todos;
        int nextTodoId = 1, todoFilter = 0 /*0 all, 1 active, 2 done*/, todoEditId = 0, todoDelArmedId = 0;
        bool todoDropOpen = false; // the "new task" input that drops down under the header
        float todoDropK = 0.f, todoDropFrom = 0.f;
        ULONGLONG todoDropStart = 0, todoDelArmedUntil = 0, todoClearArmedUntil = 0;
        static const size_t kMaxTodos = 300;

        Todo *FindTodo(int id)
        {
            for (auto &t : todos)
                if (t.id == id)
                    return &t;
            return nullptr;
        }
        static std::wstring TodoStamp(long long created)
        {
            if (created <= 0)
                return L"";
            const SYSTEMTIME st = td::WallToLocal(created * 1000);
            return L"Created " + DateStr(st, L"MMM d, yyyy") + L"  \u00B7  " + td::FmtTimeOfDay(st.wHour, st.wMinute);
        }

        void SaveTodos()
        {
            std::wstring o = L"v1\n";
            for (const Todo &t : todos)
                o += std::to_wstring(t.id) + L"|" + (t.done ? L"1" : L"0") + L"|0|0|" + std::to_wstring(t.created) + L"|" + td::Esc(t.text) + L"\n";
            std::replace(o.begin(), o.end(), L'\n', L';');
            td::PutBig(L"todos", o);
            Wh_SetIntValue(L"todoNext", nextTodoId);
        }
        void LoadTodos()
        {
            todos.clear();
            const auto lines = td::SplitRecords(td::GetBig(L"todos"));
            int maxId = 0;
            for (size_t i = 1; i < lines.size() && todos.size() < kMaxTodos; ++i)
            {
                const auto f = td::Split(lines[i], L'|');
                if (f.size() < 6)
                    continue;
                Todo t;
                t.id = (int)td::ToLL(f[0]);
                if (t.id <= 0)
                    continue;
                t.done = f[1] == L"1";
                t.created = td::ToLL(f[4]);
                t.text = td::ClampName(td::Unesc(f[5]), 200);
                maxId = std::max(maxId, t.id);
                todos.push_back(std::move(t));
            }
            nextTodoId = std::max(maxId + 1, Wh_GetIntValue(L"todoNext", 1));
        }

        // Newest first. Completed tasks are listed separately, below the open ones.
        std::vector<int> TodoIndices(bool done) const
        {
            std::vector<int> idx;
            for (int i = (int)todos.size() - 1; i >= 0; --i)
                if (todos[i].done == done)
                    idx.push_back(i);
            return idx;
        }
        // Bottom edge of the page content (page coordinates), for the scroll range.
        float TodoBottom() const
        {
            const std::vector<int> a = TodoIndices(false), d = TodoIndices(true);
            float y = 88.f + kTodoDropH * todoDropK + 26.f + 12.f;
            const bool showA = todoFilter != 2, showD = todoFilter != 1 && !d.empty();
            if (showA)
                y += (float)a.size() * kTodoPitch;
            if (showD)
                y += kTodoSectionH + (float)d.size() * kTodoPitch;
            if ((!showA || a.empty()) && !showD)
                y += 40.f; // the "nothing here" line
            return y;
        }

        // The input drops down (open) or folds away (closed) with a short ease.
        float TodoDrop()
        {
            if (todoDropStart)
            {
                const float t = Clamp01((float)(MonoMs() - todoDropStart) / 220.f);
                const float to = todoDropOpen ? 1.f : 0.f;
                todoDropK = todoDropFrom + (to - todoDropFrom) * EaseInOutCubic(t);
                if (t >= 1.f)
                {
                    todoDropK = to;
                    todoDropStart = 0;
                    StopFrames(hwnd, TIMER_TODO_ANIM);
                }
            }
            return todoDropK;
        }
        void SetTodoDrop(bool open)
        {
            if (open)
                pendingFocus = E_TODO; // the cursor is in the box straight away, even while it is still dropping
            if (todoDropOpen == open)
                return;
            todoDropOpen = open;
            todoDropFrom = todoDropK;
            todoDropStart = MonoMs();
            StartFrames(hwnd, TIMER_TODO_ANIM);
            if (open)
                ScrollTo(0.f);
            else
            {
                todoEditId = 0;
                SetWindowTextW(edits[E_TODO], L"");
            }
        }

        void AddTodoFromInput()
        {
            const std::wstring text = td::ClampName(rich::Trim(EditText(E_TODO)), 200);
            if (text.empty())
                return;
            if (todoEditId)
            { // saving an edit
                if (Todo *t = FindTodo(todoEditId))
                    t->text = text;
                SaveTodos();
                SetTodoDrop(false);
                ResizePanelToContent();
                Invalidate();
                return;
            }
            if (todos.size() >= kMaxTodos)
            {
                SetStatus(L"The task list is full");
                return;
            }
            Todo t;
            t.id = nextTodoId++;
            t.text = text;
            t.created = td::WallMs() / 1000;
            todos.push_back(std::move(t));
            SetWindowTextW(edits[E_TODO], L"");
            pendingFocus = E_TODO; // ready for the next task
            SaveTodos();
            ResizePanelToContent();
            Invalidate();
        }

        // One small icon button (header and task rows share it).
        void TodoIcon(D2D1_RECT_F r, int id, int param, const wchar_t *glyph, Col c, bool armed = false)
        {
            const float hov = HoverAmount(id, param);
            if (armed)
                RoundFill(r, 6.f, Mix(pal.danger, pal.dangerHover, hov));
            else if (hov > 0.001f)
                RoundFill(r, 6.f, Fade(pal.cardHover, hov));
            Text(glyph, r, 13.f, 400, armed ? Hex(0xFFFFFF) : c, 1, 1, true);
            AddHit(r, id, param);
        }

        void PaintTodoRow(const Todo &t, float y)
        {
            const D2D1_RECT_F row = RF(16, y, 340, kTodoRow);
            RoundFill(row, 8.f, Mix(pal.card, pal.cardHover, HoverAmount(ID_TD_ROW, t.id)));
            RoundStroke(row, 8.f, pal.border, 1.f);
            AddHit(row, ID_TD_ROW, t.id);

            const float cx = 36.f, cy = y + kTodoRow / 2;
            if (t.done)
            {
                Circle(cx, cy, 8.5f, pal.accent);
                Text(L"\uE73E", RF(cx - 8.5f, cy - 8.5f, 17, 17), 9.5f, 400, pal.onAccent, 1, 1, true);
            }
            else
                CircleStroke(cx, cy, 8.f, Mix(pal.sub, pal.accent, HoverAmount(ID_TD_CHECK, t.id)), 1.5f);
            AddHit(RF(cx - 16, cy - 16, 32, 32), ID_TD_CHECK, t.id);

            const std::wstring title = FitText(t.text, 13.f, 600, 222.f);
            Text(title, RF(56, y + 4, 226, 18), 13.f, 600, t.done ? pal.sub : pal.text, 0, 1);
            if (t.done)
                Line(56, y + 13, 56 + MeasureText(title, 13.f, 600), y + 13, Fade(pal.sub, 0.9f), 1.f);
            Text(TodoStamp(t.created), RF(56, y + 22, 226, 14), 10.5f, 400, pal.sub, 0, 1);

            const bool armed = todoDelArmedId == t.id && MonoMs() < todoDelArmedUntil;
            TodoIcon(RF(288, y + 6, 28, 28), ID_TD_EDIT, t.id, L"\uE70F", pal.sub);
            TodoIcon(RF(320, y + 6, 28, 28), ID_TD_DEL, t.id, L"\uE74D", pal.sub, armed);
        }

        void PaintTodo()
        {
            const float baseOpacity = drawOpacity;
            const float k = TodoDrop();
            const ULONGLONG now = MonoMs();
            const bool clearArmed = todoClearArmedUntil && now < todoClearArmedUntil;

            // header: title, then exactly two icons - add (turns into a cross while the input is open) and delete all
            Text(L"Tasks", RF(14, 52, 100, 32), 17.f, 600, pal.text, 0, 1);
            if (clearArmed)
                Text(L"Click again to delete all tasks", RF(100, 52, 182, 32), 11.5f, 400, pal.danger, 2, 1);
            TodoIcon(RF(288, 54, 32, 28), ID_TD_PLUS, 0, todoDropOpen ? L"\uE711" : L"\uE710", pal.text);
            TodoIcon(RF(324, 54, 32, 28), ID_TD_TRASH, 0, L"\uE74D", pal.text, clearArmed);

            // the drop-down input
            if (k > 0.002f)
            {
                const float fh = 34.f * k;
                UseEdit(E_TODO, RF(16, 88, 292, fh), 10.f, std::min(6.f, fh * 0.18f));
                IconBtn(339.f, 88.f + fh / 2, 34.f * k, ID_TD_ADD, 0, todoEditId ? L"\uE73E" : L"\uE710", 1, 14.f * k);
            }

            // "View" label on the left, the filter chips on the right
            const float fy = 88.f + kTodoDropH * k;
            Text(L"View", RF(18, fy, 80, 26), 12.f, 400, pal.sub, 0, 1);
            Chip(RF(190, fy, 44, 26), ID_TD_FILTER, 0, L"All", todoFilter == 0);
            Chip(RF(240, fy, 58, 26), ID_TD_FILTER, 1, L"Active", todoFilter == 1);
            Chip(RF(304, fy, 52, 26), ID_TD_FILTER, 2, L"Done", todoFilter == 2);

            float y = fy + 26.f + 12.f;
            const std::vector<int> active = TodoIndices(false), done = TodoIndices(true);
            const bool showA = todoFilter != 2, showD = todoFilter != 1 && !done.empty();
            if (showA)
                for (int ix : active)
                {
                    PaintTodoRow(todos[ix], y);
                    y += kTodoPitch;
                }
            if (showD)
            { // completed tasks sink below their own sub-header and are shown dimmed
                Text(L"Completed tasks", RF(18, y, 200, 30), 12.5f, 600, pal.sub, 0, 1);
                Btn(RF(286, y + 2, 70, 26), ID_TD_CLEARDONE, 0, L"Delete", 0, 12.f);
                y += kTodoSectionH;
                drawOpacity = baseOpacity * 0.5f;
                for (int ix : done)
                {
                    PaintTodoRow(todos[ix], y);
                    y += kTodoPitch;
                }
                drawOpacity = baseOpacity;
            }
            if ((!showA || active.empty()) && !showD)
            {
                const wchar_t *msg = todos.empty() ? L"No tasks yet. Tap + to add one." : todoFilter == 2 ? L"No completed tasks."
                                                                                                          : L"No active tasks.";
                Text(msg, RF(24, y + 4, 324, 30), 13.f, 400, pal.sub, 1, 1);
            }
        }

        // ---- settings ------------------------------------------------------------------------------------------------
        void SettingRow(float y, float h, const wchar_t *title, const wchar_t *desc)
        {
            D2D1_RECT_F r = RF(16, y, 340, h);
            RoundFill(r, 8.f, pal.card);
            RoundStroke(r, 8.f, pal.border, 1.f);
            Text(title, RF(30, y + 9, 260, 20), 14.f, 600, pal.text, 0, 1);
            if (desc && *desc)
                Text(desc, RF(30, y + 30, 310, 18), 11.f, 400, pal.sub, 0, 1);
        }

        // Sound picker row: previous / name / next, and an audition button.
        void SoundRow(float y, const wchar_t *title, int sound, int idPick, int idPlay)
        {
            SettingRow(y, 78, title, L"");
            FlatIcon(RF(30, y + 36, 32, 32), idPick, 0, L"\uE76B", 12.f);
            Text(td::kSoundNames[std::min(td::kSoundCount - 1, std::max(0, sound))], RF(62, y + 36, 190, 32), 13.f, 600, pal.text, 1, 1);
            FlatIcon(RF(252, y + 36, 32, 32), idPick, 1, L"\uE76C", 12.f);
            IconBtn(318, y + 52, 32, idPlay, 0, L"\uE768", 1, 12.f);
        }

        float AboutT() const { return aboutA.Value(kAboutMs, false); } // already eased
        float AboutHeight(float t = -1.f) const
        {
            if (t < 0.f)
                t = AboutT();
            return 62.f + (272.f - 62.f) * t;
        }

        void PaintAbout(float y)
        {
            const float t = AboutT();
            const D2D1_RECT_F card = RF(16, y, 340, AboutHeight(t));
            const D2D1_RECT_F head = RF(16, y, 340, 62);
            const float hov = HoverAmount(ID_ABOUT_TOGGLE);
            RoundFill(card, 8.f, Mix(pal.card, pal.cardHover, hov * (1.f - t)));
            RoundStroke(card, 8.f, pal.border, 1.f);
            AddHit(head, ID_ABOUT_TOGGLE);

            rt->PushAxisAlignedClip(Inset(card, 1, 1), D2D1_ANTIALIAS_MODE_ALIASED);
            // Collapsed header: name + copyright on the left, version + chevron on the right.
            const float a0 = 1.f - Clamp01(t * 2.2f);
            Text(WK_NAME, RF(30, y + 10, 200, 22), 14.5f, 600, Fade(pal.text, a0), 0, 1);
            Text(WK_COPYRIGHT, RF(30, y + 32, 220, 20), 11.f, 400, Fade(pal.sub, a0), 0, 1);
            Text(L"v" WK_VERSION, RF(236, y + 10, 70, 42), 12.f, 400, Fade(pal.sub, a0), 2, 1);

            // Expanded content uses a single left edge and a consistent row rhythm.
            const float a1 = Clamp01((t - 0.35f) / 0.65f);
            Text(L"About " WK_NAME, RF(30, y + 10, 240, 22), 14.5f, 600, Fade(pal.text, a1), 0, 1);
            Text(WK_TAGLINE, RF(30, y + 33, 310, 20), 11.5f, 400, Fade(pal.sub, a1), 0, 1);

            const wchar_t *rowName[3] = {L"Version", L"Developer", L"License"};
            const wchar_t *rowValue[3] = {WK_VERSION, WK_DEVELOPER, WK_LICENSE};
            for (int i = 0; i < 3; ++i)
            {
                const float ry = y + 68 + 25.f * (float)i;
                Text(rowName[i], RF(30, ry, 82, 22), 12.5f, 400, Fade(pal.sub, a1), 0, 1);
                Text(rowValue[i], RF(122, ry, 220, 22), 12.5f, 400, Fade(pal.text, a1), 0, 1);
            }

            // Icon (16 px) + 8 px + label are centred as one group inside the button, on the button's middle line.
            auto labelGroup = [&](const D2D1_RECT_F &b, const wchar_t *label, float &iconCx, float &iconCy)
            {
                const float iconW = 16.f, gap = 8.f, tw = MeasureText(label, 12.f, 600);
                const float x0 = b.left + ((b.right - b.left) - (iconW + gap + tw)) / 2;
                iconCx = x0 + iconW / 2;
                iconCy = (b.top + b.bottom) / 2;
                Text(label, RF(x0 + iconW + gap, b.top, tw + 4.f, b.bottom - b.top), 12.f, 600, Fade(pal.text, a1), 0, 1);
            };

            if (a1 > 0.01f)
            {
                // Two equal-width links, aligned to the same inner margins as the metadata rows.
                const D2D1_RECT_F windhawk = RF(30, y + 152, 152, 34);
                const D2D1_RECT_F github = RF(190, y + 152, 152, 34);
                const Col logoWhite = Fade(C(0.96f, 0.96f, 0.96f), a1);

                const float windhawkHover = HoverAmount(ID_ABOUT_WINDHAWK);
                const Col windhawkFill = Fade(Mix(pal.cardHover, pal.accent, 0.16f + 0.14f * windhawkHover), a1);
                RoundFill(windhawk, 6.f, windhawkFill);
                RoundStroke(windhawk, 6.f, Fade(Mix(pal.border, pal.accent, 0.35f + 0.25f * windhawkHover), a1), 1.f);

                // Clean, scalable website/globe icon using the built-in Windows icon font.
                float wx, wy;
                labelGroup(windhawk, L"Windhawk Page", wx, wy);
                Text(L"\uE774", RF(wx - 11.f, wy - 12.f, 22.f, 24.f), 15.f, 400, logoWhite, 1, 1, true);

                const float githubHover = HoverAmount(ID_ABOUT_GITHUB);
                RoundFill(github, 6.f, Fade(Mix(pal.cardHover, pal.accent, 0.16f + 0.14f * githubHover), a1));
                RoundStroke(github, 6.f, Fade(Mix(pal.border, pal.accent, 0.35f + 0.25f * githubHover), a1), 1.f);

                // Small Octocat-inspired GitHub mark, drawn with the existing Direct2D primitives.
                float gx, gy;
                labelGroup(github, L"GitHub Repo", gx, gy);
                const Col githubBg = Fade(Mix(pal.cardHover, pal.accent, 0.16f + 0.14f * githubHover), a1);
                Circle(gx, gy, 5.7f, Fade(pal.text, a1));
                Line(gx - 4.0f, gy - 2.3f, gx - 5.0f, gy - 6.3f, Fade(pal.text, a1), 2.2f);
                Line(gx - 5.0f, gy - 6.3f, gx - 1.5f, gy - 4.8f, Fade(pal.text, a1), 2.2f);
                Line(gx + 4.0f, gy - 2.3f, gx + 5.0f, gy - 6.3f, Fade(pal.text, a1), 2.2f);
                Line(gx + 5.0f, gy - 6.3f, gx + 1.5f, gy - 4.8f, Fade(pal.text, a1), 2.2f);
                Circle(gx - 1.9f, gy - 0.4f, 0.65f, githubBg);
                Circle(gx + 1.9f, gy - 0.4f, 0.65f, githubBg);
                Line(gx - 1.8f, gy + 4.4f, gx - 2.3f, gy + 6.4f, Fade(pal.text, a1), 1.8f);
                Line(gx + 1.8f, gy + 4.4f, gx + 2.3f, gy + 6.4f, Fade(pal.text, a1), 1.8f);

                if (t > 0.6f)
                {
                    AddHit(windhawk, ID_ABOUT_WINDHAWK);
                    AddHit(github, ID_ABOUT_GITHUB);
                }
            }

            if (a1 > 0.01f)
            {
                // Full-width third button, under the two links (same inner margins, same fill and outline).
                const D2D1_RECT_F issues = RF(30, y + 194, 312, 34);
                const float issuesHover = HoverAmount(ID_ABOUT_ISSUES);
                RoundFill(issues, 6.f, Fade(Mix(pal.cardHover, pal.accent, 0.16f + 0.14f * issuesHover), a1));
                RoundStroke(issues, 6.f, Fade(Mix(pal.border, pal.accent, 0.35f + 0.25f * issuesHover), a1), 1.f);
                float ix, iy;
                labelGroup(issues, L"Report a bug or suggest a feature", ix, iy); // a small "!" in a ring
                CircleStroke(ix, iy, 7.f, Fade(pal.text, a1), 1.5f);
                Text(L"!", RF(ix - 7, iy - 8, 14, 16), 11.f, 700, Fade(pal.text, a1), 1, 1);
                if (t > 0.6f)
                    AddHit(issues, ID_ABOUT_ISSUES);
            }

            Fill(RF(30, y + 240, 312, 1), Fade(pal.border, a1));
            Text(WK_COPYRIGHT, RF(30, y + 246, 312, 22), 11.f, 400, Fade(pal.sub, a1), 0, 1);
            rt->PopAxisAlignedClip();
            // Chevron (rotates by swapping glyphs half-way).
            Text(t < 0.5f ? L"\uE70D" : L"\uE70E", RF(316, y + 10, 28, 42), 11.f, 400, pal.sub, 1, 1, true);
        }

        void PaintSettings()
        {
            float y = 58;
            auto nav = [&](const wchar_t *t, const wchar_t *d, int id)
            {
                const D2D1_RECT_F cr = RF(16, y, 340, 56);
                SettingRow(y, 56, t, d);
                const float ch = HoverAmount(id);
                if (ch > 0.001f)
                    RoundFill(cr, 8.f, Fade(pal.cardHover, ch * 0.6f));
                Text(L"\uE76C", RF(316, y, 28, 56), 11.f, 400, pal.sub, 1, 1, true);
                AddHit(cr, id);
                y += 64;
            };
            nav(L"General settings", L"Tabs, time format, horizontal position and look", ID_ST_GENSET);
            nav(L"Notification settings", L"Notification icon and panel", ID_ST_NOTSET);
            nav(L"Calendar settings", L"Events, calendars, import and Google sync", ID_ST_CALSET);
            Btn(RF(16, y, 340, 38), ID_ST_SYNC, 0, syncBusy ? L"Syncing time\u2026" : L"Sync time now", 0, 13.5f);
            y += 38 + 30; // a little air between the function and the About card
            settingsAboutTop = y;
            PaintAbout(y);
        }

        void PaintNotifSettings()
        {
            auto &S = td::g_set;
            SubHeader(L"Notification settings");
            float y = 92.f;
            SettingRow(y, 70, L"Notification panel", L"");
            Chip(RF(30, y + 36, 150, 26), ID_ST_NOTIFMODE, 0, L"Separate panel", S.notifMode.load() == 0);
            Chip(RF(192, y + 36, 150, 26), ID_ST_NOTIFMODE, 1, L"Above WinKlok", S.notifMode.load() == 1);
            y += 78;
            SettingRow(y, 88, L"Notification icon", L"Off, always shown, or only with notifications");
            Chip(RF(30, y + 52, 98, 26), ID_ST_BELL, 0, L"Off", S.showBell.load() == 0);
            Chip(RF(137, y + 52, 98, 26), ID_ST_BELL, 1, L"On", S.showBell.load() == 1);
            Chip(RF(244, y + 52, 98, 26), ID_ST_BELL, 2, L"When notified", S.showBell.load() == 2);
            y += 96;
            SettingRow(y, 70, L"Icon position", L"");
            Chip(RF(30, y + 36, 150, 26), ID_ST_BELLSIDE, 0, L"Left of the clock", S.bellSide.load() == 0);
            Chip(RF(192, y + 36, 150, 26), ID_ST_BELLSIDE, 1, L"Right of the clock", S.bellSide.load() == 1);
            y += 78;
            calSetBottom = y + 12.f;
        }

        // ---- General settings: tabs can be dragged into a new order, the panel position is a slider ----
        int tabDragId = -1, tabDragSlot = 0;
        bool tabDragging = false, posDrag = false;
        void CancelDrags()
        { // the mouse was taken away mid-drag (another window, a menu, Alt+Tab, the panel closing): nothing stays held or hidden
            if (posDrag)
            {
                posDrag = false;
                td::g_set.Save();
            }
            const bool was = tabDragging;
            tabDragId = -1;
            tabDragging = false;
            if (was)
                Invalidate();
        }
        float tabDragDownX = 0.f, tabDragDownY = 0.f, tabDragX = 0.f, tabDragY = 0.f, tabChipsTop = 0.f;
        int PosMax() const
        { // screen pixels between the right and the left position of the panel on this monitor
            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);
            if (!GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTOPRIMARY), &mi))
                return 400;
            const float s = Scale();
            return std::max(0, (int)(mi.rcWork.right - mi.rcWork.left) - (int)std::lround(kPanelW * s) - 2 * (int)std::lround(12.f * s));
        }
        void SetPosFromX(float x)
        { // the thumb on the right = the panel on the right
            td::g_set.panelX = (int)std::lround((1.f - std::min(1.f, std::max(0.f, (x - 68.f) / 236.f))) * (float)PosMax());
            Invalidate();
        }
        int TabSlotAt(float x, float y) const
        {
            const int col = std::max(0, std::min(2, (int)((x - 30.f) / 106.f))), row = std::max(0, std::min(1, (int)((y - tabChipsTop) / 32.f)));
            return std::min(row * 3 + col, kTabs - 2);
        }
        void CommitTabDrag()
        {
            std::vector<int> ord;
            for (int k = 0; k < kTabs; ++k)
                if (kTabOrder[k] != TAB_SETTINGS && kTabOrder[k] != tabDragId)
                    ord.push_back(kTabOrder[k]);
            ord.insert(ord.begin() + std::min<size_t>((size_t)tabDragSlot, ord.size()), tabDragId);
            for (size_t k = 0; k < ord.size(); ++k)
                kTabOrder[k] = ord[k];
            kTabOrder[kTabs - 1] = TAB_SETTINGS;
            SaveTabOrder();
            LayoutTabs();
            InitTabAnim();
        }

        // One file with the notes, tasks, alarms, timer presets and local calendars (nothing from Google mode).
        void BackupExport()
        {
            std::wstring path;
            if (!cal::PickSaveFile(hwnd, L"WinKlok backup.wkbak", path, L"WinKlok backup (*.wkbak)\0*.wkbak\0", L"wkbak", L"Export WinKlok data"))
                return;
            FlushNote();
            std::wstring o = L"WKBACKUP1\n";
            for (const Note &n : notes)
                o += L"NOTE|" + std::to_wstring(n.id) + L"|" + std::to_wstring(n.modified) + L"|" + td::Esc(n.title) + L"|" + td::Esc(n.body) + L"\n";
            for (const Todo &t : todos)
                o += L"TODO|" + std::to_wstring(t.id) + L"|" + (t.done ? L"1" : L"0") + L"|" + std::to_wstring(t.created) + L"|" + td::Esc(t.text) + L"\n";
            o += td::g_eng.BackupLines();
            o += L"CAL\n"; // everything after this line is the local calendar store
            std::string data = cal::ToUtf8(o);
            data += cal::BackupLocal();
            SetStatus(cal::WriteFileAtomic(path, data, false) ? L"Backup saved" : L"Could not write the file");
        }
        void BackupRestore()
        {
            std::wstring path;
            if (!cal::PickOpenFile(hwnd, path, L"WinKlok backup (*.wkbak)\0*.wkbak\0All files\0*.*\0", L"Restore WinKlok data"))
                return;
            std::string raw;
            const size_t cut = cal::ReadFileAll(path, raw, 64u << 20) ? raw.find("\nCAL\n") : std::string::npos;
            if (cut == std::string::npos || raw.compare(0, 10, "WKBACKUP1\n") != 0)
            {
                SetStatus(L"This is not a WinKlok backup");
                return;
            }
            {
                cal::ModalGuard mg;
                if (MessageBoxW(hwnd, L"Replace your notes, tasks, alarms, timer presets and local calendars with this backup?", L"WinKlok",
                                MB_YESNO | MB_ICONQUESTION) != IDYES)
                    return;
            }
            const std::vector<std::wstring> lines = td::Split(cal::FromUtf8(raw.substr(0, cut + 1)), L'\n');
            std::vector<Note> nn;
            std::vector<Todo> tt;
            int maxN = 0, maxT = 0;
            for (size_t i = 1; i < lines.size(); ++i)
            {
                const auto f = td::Split(lines[i], L'|');
                if (f.size() < 5)
                    continue;
                if (f[0] == L"NOTE")
                {
                    Note n;
                    n.id = (int)td::ToLL(f[1]);
                    if (n.id <= 0)
                        continue;
                    n.modified = td::ToLL(f[2]);
                    n.title = td::Unesc(f[3]);
                    n.body = td::Unesc(f[4]);
                    maxN = std::max(maxN, n.id);
                    nn.push_back(std::move(n));
                }
                else if (f[0] == L"TODO" && tt.size() < kMaxTodos)
                {
                    Todo t;
                    t.id = (int)td::ToLL(f[1]);
                    if (t.id <= 0)
                        continue;
                    t.done = f[2] == L"1";
                    t.created = td::ToLL(f[3]);
                    t.text = td::ClampName(td::Unesc(f[4]), 200);
                    maxT = std::max(maxT, t.id);
                    tt.push_back(std::move(t));
                }
            }
            if (!cal::RestoreLocal(raw.substr(cut + 5)))
            {
                SetStatus(L"The calendars in this backup could not be read");
                return;
            }
            FlushNote();
            for (const Note &o : notes) // notes that are not in the backup disappear from storage as well
            {
                bool kept = false;
                for (const Note &n : nn)
                    kept = kept || n.id == o.id;
                if (!kept)
                {
                    td::PutBig(NoteKey(o.id).c_str(), L"");
                    Wh_DeleteValue((NoteKey(o.id) + L"_n").c_str());
                }
            }
            notes = std::move(nn);
            nextNoteId = std::max(nextNoteId, maxN + 1);
            for (const Note &n : notes)
                SaveNoteData(n);
            SortNotes();
            SaveIndex();
            curNote = 0;
            noteView = 0;
            docValid = false;
            ++noteVersion;
            todos = std::move(tt);
            nextTodoId = std::max(nextTodoId, maxT + 1);
            SaveTodos();
            td::g_eng.RestoreLines(lines);
            tb::PostRefreshAll();
            ResizePanelToContent();
            Invalidate();
            SetStatus(L"Backup restored");
        }

        void PaintGeneralSettings()
        {
            auto &S = td::g_set;
            SubHeader(L"General settings");
            float y = 92.f;
            SettingRow(y, 56, L"Taskbar previews", L"Stopwatch / timer next to the clock");
            UiWindow::Toggle(302, y + 18, ID_ST_PREVIEW, S.showPreviews.load() != 0);
            y += 64;

            SettingRow(y, 122, L"Visible tabs", L"Click to show or hide, drag to reorder");
            {
                std::vector<int> ord;
                for (int k = 0; k < kTabs; ++k)
                    if (kTabOrder[k] != TAB_SETTINGS) // Settings always stays, so it can always be turned back on
                        ord.push_back(kTabOrder[k]);
                if (tabDragging)
                { // live preview: the dragged tab already sits in its new slot
                    ord.erase(std::find(ord.begin(), ord.end(), tabDragId));
                    ord.insert(ord.begin() + std::min<size_t>((size_t)tabDragSlot, ord.size()), tabDragId);
                }
                tabChipsTop = y + 52.f;
                for (size_t n = 0; n < ord.size(); ++n)
                    if (!(tabDragging && ord[n] == tabDragId))
                        Chip(RF(30.f + (float)(n % 3) * 106.f, tabChipsTop + (float)(n / 3) * 32.f, 100, 26), ID_ST_TAB, ord[n], kTabNames[ord[n]], TabVisible(ord[n]));
                if (tabDragging)
                    Chip(RF(tabDragX - 50.f, tabDragY - 13.f, 100, 26), ID_ST_TAB, tabDragId, kTabNames[tabDragId], TabVisible(tabDragId));
            }
            y += 130;

            SettingRow(y, 70, L"Time format", L"");
            Chip(RF(30, y + 36, 150, 26), ID_ST_FORMAT, 0, L"12-hour", !S.Use24());
            Chip(RF(192, y + 36, 150, 26), ID_ST_FORMAT, 1, L"24-hour", S.Use24());
            y += 78;
            SettingRow(y, 56, L"Clock with seconds", L"At the top of the Calendar page");
            UiWindow::Toggle(302, y + 18, ID_ST_SECS, S.showSeconds.load() != 0);
            y += 64;
            SettingRow(y, 70, L"Panel material", L""); // only visible effect when Windows transparency effects are on
            Chip(RF(30, y + 36, 150, 26), ID_ST_ACRYLIC, 1, L"Acrylic blur", S.acrylic.load() != 0);
            Chip(RF(192, y + 36, 150, 26), ID_ST_ACRYLIC, 0, L"Simple", S.acrylic.load() == 0);
            y += 78;
            {
                const int mx = PosMax(), cur = std::min(S.panelX.load(), mx);
                SettingRow(y, 92, L"Panel horizontal position", L"Slide along the screen. Right is the default.");
                Text(cur == 0 ? L"Right edge" : cur >= mx ? L"Left edge"
                                                          : std::to_wstring(cur) + L" px from right",
                     RF(190, y + 9, 150, 20), 12.f, 600, pal.sub, 2, 1);
                FlatIcon(RF(30, y + 52, 30, 30), ID_ST_POSX, 0, L"\uE738", 12.f);
                FlatIcon(RF(312, y + 52, 30, 30), ID_ST_POSX, 1, L"\uE710", 12.f);
                const float f = mx > 0 ? 1.f - (float)cur / (float)mx : 1.f;
                RoundFill(RF(68, y + 65, 236, 4), 2.f, pal.track);
                RoundFill(RF(68, y + 65, 236.f * f, 4), 2.f, pal.accent);
                Circle(68.f + 236.f * f, y + 67, 8.f, pal.accent);
                AddHit(RF(60, y + 52, 252, 30), ID_ST_POSX, 2);
                y += 100;
            }
            SettingRow(y, 70, L"Preview layout", L"");
            Chip(RF(30, y + 36, 150, 26), ID_ST_LAYOUT, 0, L"Side by side", S.stacked.load() == 0);
            Chip(RF(192, y + 36, 150, 26), ID_ST_LAYOUT, 1, L"Stacked (compact)", S.stacked.load() == 1);
            y += 78;
            SoundRow(y, L"Default timer sound", S.timerSound.load(), ID_ST_TSOUND, ID_ST_TSOUND_PLAY);
            y += 86;
            SoundRow(y, L"Default alarm sound", S.alarmSound.load(), ID_ST_ASOUND, ID_ST_ASOUND_PLAY);
            y += 86;
            SettingRow(y, 88, L"Backup", L"Notes, tasks, alarms, presets, local calendars");
            Chip(RF(30, y + 52, 150, 26), ID_ST_BACKUP, 0, L"Export\u2026", false);
            Chip(RF(192, y + 52, 150, 26), ID_ST_RESTORE, 0, L"Restore\u2026", false);
            y += 96;
            calSetBottom = y + 12.f;
        }

        // ---------------------------------------------------------------- input
        void TabWheel(float delta, bool horizontal)
        {
            if (TabMax() < 0.5f)
                return;
            const float d = horizontal ? delta : -delta; // wheel up scrolls the bar left
            tabScrollA.Go(std::min(TabMax(), std::max(0.f, tabScrollA.to + d * 0.45f)), TabScrollNow());
            StartTabTimer();
        }

        void OnWheel(int delta, float x, float y, bool horizontal) override
        {
            ScrollUnits((float)delta, x, y, horizontal, (delta % WHEEL_DELTA) == 0);
        }

        // delta is in wheel units (WHEEL_DELTA = one notch = kWheelPx px). Precision touchpads pass fractions straight
        // through, so slow finger movement is neither rounded to whole steps nor amplified.
        void ScrollUnits(float delta, float, float y, bool horizontal, bool discrete)
        {
            if (delta == 0.f || (collapsed && stackK > 0.5f))
                return;
            if (y < 47.f)
            {
                TabWheel(delta, horizontal);
                return;
            } // mouse wheel / touchpad over the tab bar
            if (horizontal || y >= ContentViewportBottom())
                return;
            if (tab == 1)
            { // only the lap list scrolls; the clock and controls stay put
                if (y < kLapRegionTop || snap.laps.empty())
                    return;
                lapSm.target = std::min(LapMax(), std::max(0.f, lapSm.target - delta * (kWheelPx / (float)WHEEL_DELTA)));
                KickScroll();
                return;
            }
            if (tab == 4 && noteView == 1)
            {
                if (y >= 88.f)
                    PreviewScrollTo(prevSm.target - delta * (kWheelPx / (float)WHEEL_DELTA));
                return;
            }
            if (tab == 4 && noteView == 2)
            { // editor: three lines per notch, smooth glide
                if (y >= 88.f)
                    EditorWheel(delta);
                return;
            }
            if (tab == 0 && evView == 2 && edits[E_EV_DESC])
            { // the event description scrolls like the note editor (smooth glide, three lines per notch) while the pointer is over it
                POINT cp{};
                RECT er{};
                if (IsWindowVisible(edits[E_EV_DESC]) && GetCursorPos(&cp) && GetWindowRect(edits[E_EV_DESC], &er) && PtInRect(&er, cp))
                {
                    EditorWheel(delta);
                    return;
                }
            }
            if (PanelScrollMax() > 0.5f)
            { // continuous: precision touchpads deliver many small deltas
                ScrollTo(panelScrollTarget - delta * (kWheelPx / (float)WHEEL_DELTA));
                return;
            }
            if (tab == 0 && evView == 0)
                CalWheel(delta, discrete); // calendar: weeks (month view) or pages slide smoothly
        }

        void OnClick(int id, int param, bool right) override
        {
            if (right)
            {
                if (id == ID_TM_PRESET && param >= 0 && param < (int)snap.presets.size())
                {
                    presetDeleteIndex = param;
                    Invalidate(); // reveal only that preset's remove affordance in place
                }
                return;
            }
            switch (id)
            {
            case ID_TAB:
                SelectTab(param);
                return;
            case ID_EV_BACK:
            case ID_EV_ADD:
            case ID_EV_ROW:
            case ID_EV_SAVE:
            case ID_EV_CANCEL:
            case ID_EV_DELETE:
            case ID_EV_ALLDAY:
            case ID_EV_COLOR:
            case ID_EV_CAL:
            case ID_EV_REPEAT:
            case ID_EV_SCOPE:
                EvClick(id, param);
                return;
            case ID_ST_CALSET:
                OpenCalSettings();
                return;
            case ID_ST_NOTSET:
                OpenCalSettings(2);
                return;
            case ID_ST_GENSET:
                OpenCalSettings(3);
                return;
            case ID_CS_BACK:
            case ID_CS_MODE:
            case ID_CS_ALLON:
            case ID_CS_ALLOFF:
            case ID_CS_VIS:
            case ID_CS_ROW:
            case ID_CS_COLOR:
            case ID_CS_RENAME:
            case ID_CS_REPEAT:
            case ID_CS_DELETE:
            case ID_CS_CLEAR:
            case ID_CS_EXPORT:
            case ID_CS_REFRESH:
            case ID_CS_NEW:
            case ID_CS_NEWADD:
            case ID_CS_IMPORT:
            case ID_CS_URLIMPORT:
            case ID_CS_SAVECRED:
            case ID_CS_CONNECT:
            case ID_CS_DISC:
            case ID_CS_SYNC:
            case ID_CS_HELP:
            case ID_CS_LINK:
                CsClick(id, param);
                return;
            case ID_CAL_PREV:
            case ID_CAL_NEXT:
            case ID_CAL_HDR:
            case ID_CAL_CELL:
            case ID_CAL_TODAY:
            case ID_CAL_NEW:
            case ID_CAL_SYNC:
                CalClick(id, param);
                return;
            case ID_SW_TOGGLE:
                td::g_eng.SwToggle();
                tb::PostRefreshAll();
                break;
            case ID_SW_LAP:
                td::g_eng.SwLap();
                break;
            case ID_SW_RESET:
                td::g_eng.SwReset();
                tb::PostRefreshAll();
                break;
            case ID_TM_STEP:
            {
                const int field = param / 2, dir = (param % 2) ? 1 : -1;
                if (field == 0)
                    StepEdit(E_TH, dir, 0, 99);
                else
                    StepEdit(E_TM + field - 1, dir, 0, 59);
                return;
            }
            case ID_TM_START:
                StartTimerFromEdits();
                tb::PostRefreshAll();
                break;
            case ID_TM_PRESET:
                presetDeleteIndex = -1;
                ApplyPreset(param);
                break;
            case ID_TM_PRESET_DELETE:
                if (param >= 0 && param < (int)snap.presets.size())
                {
                    td::g_eng.PresetDelete((size_t)param);
                    presetDeleteIndex = -1;
                    snap = td::g_eng.Snapshot();
                }
                break;
            case ID_TM_SAVEPRESET:
                SavePresetFromEdits();
                break;
            case ID_TM_TOGGLE:
                td::g_eng.TimerToggle(param);
                tb::PostRefreshAll();
                break;
            case ID_TM_CANCEL:
                td::g_eng.TimerCancel(param);
                tb::PostRefreshAll();
                break;
            case ID_AL_ADD:
                OpenAlarmEditor(0);
                return;
            case ID_AL_ROW:
                OpenAlarmEditor(param);
                return;
            case ID_AL_TOGGLE:
            {
                bool cur = false;
                for (auto &a : snap.alarms)
                    if (a.id == param)
                        cur = a.enabled;
                td::g_eng.AlarmSetEnabled(param, !cur);
                break;
            }
            case ID_AL_DEL:
                td::g_eng.AlarmDelete(param);
                break;
            case ID_AL_STEP:
            {
                const int field = param / 2, dir = (param % 2) ? 1 : -1;
                if (field == 0)
                {
                    if (td::g_set.Use24())
                        StepEdit(E_AH, dir, 0, 23);
                    else
                        StepEdit(E_AH, dir, 1, 12);
                }
                else
                    StepEdit(E_AM, dir, 0, 59);
                return;
            }
            case ID_AL_PM:
                editPM = param == 1;
                break;
            case ID_AL_DAY:
                edit.days ^= (1u << param);
                break;
            case ID_AL_SNOOZE:
            {
                static const int opts[] = {1, 2, 3, 5, 10, 15, 20, 30, 45, 60};
                int idx = 4;
                for (int i = 0; i < 10; ++i)
                    if (opts[i] == edit.snoozeMin)
                        idx = i;
                edit.snoozeMin = opts[std::min(9, std::max(0, idx + (param ? 1 : -1)))];
                break;
            }
            case ID_AL_SOUND:
                edit.sound = (edit.sound + (param ? 1 : -1) + td::kSoundCount) % td::kSoundCount;
                StopPreviewSound();
                PreviewSound(edit.sound); // audition on every change
                break;
            case ID_AL_SOUND_PLAY:
                StopPreviewSound();
                PreviewSound(edit.sound);
                break;
            case ID_ST_TSOUND:
                td::g_set.timerSound = (td::g_set.timerSound.load() + (param ? 1 : -1) + td::kSoundCount) % td::kSoundCount;
                td::g_set.Save();
                StopPreviewSound();
                PreviewSound(td::g_set.timerSound.load());
                break;
            case ID_ST_TSOUND_PLAY:
                StopPreviewSound();
                PreviewSound(td::g_set.timerSound.load());
                break;
            case ID_ST_ASOUND:
                td::g_set.alarmSound = (td::g_set.alarmSound.load() + (param ? 1 : -1) + td::kSoundCount) % td::kSoundCount;
                td::g_set.Save();
                StopPreviewSound();
                PreviewSound(td::g_set.alarmSound.load());
                break;
            case ID_ST_ASOUND_PLAY:
                StopPreviewSound();
                PreviewSound(td::g_set.alarmSound.load());
                break;
            case ID_ABOUT_TOGGLE:
                aboutOpen = !aboutOpen;
                aboutA.Go(aboutOpen ? 1.f : 0.f, AboutT());
                {
                    StartFrames(hwnd, TIMER_ABOUT_ANIM);
                    if (aboutOpen)
                    { // glide down so the whole expanded card is visible
                        panelScrollTarget = std::max(0.f, settingsAboutTop + AboutHeight(1.f) + 18.f - ContentViewportBottom());
                        panelScrollStarted = MonoMs();
                        KickScroll();
                    }
                }
                return;
            case ID_ABOUT_WINDHAWK:
                ShellExecuteW(nullptr, L"open", WK_WINDHAWK_URL, nullptr, nullptr, SW_SHOWNORMAL);
                return;
            case ID_ABOUT_GITHUB:
                ShellExecuteW(nullptr, L"open", WK_GITHUB_URL, nullptr, nullptr, SW_SHOWNORMAL);
                return;
            case ID_AL_SAVE:
                SaveAlarmFromEditor();
                return;
            case ID_AL_CANCEL:
                CloseAlarmEditor();
                return;
            case ID_TD_ADD:
                AddTodoFromInput();
                return;
            case ID_TD_PLUS:
                SetTodoDrop(!todoDropOpen);
                break;
            case ID_TD_TRASH:
            { // delete all tasks: the first click arms the button, the second deletes
                const ULONGLONG now = MonoMs();
                if (todos.empty())
                    break;
                if (todoClearArmedUntil && now < todoClearArmedUntil)
                {
                    todos.clear();
                    todoClearArmedUntil = 0;
                    SetTodoDrop(false);
                    SaveTodos();
                }
                else
                    todoClearArmedUntil = now + 3000;
                break;
            }
            case ID_TD_FILTER:
                todoFilter = param;
                ScrollTo(0.f);
                break;
            case ID_TD_CLEARDONE:
                todos.erase(std::remove_if(todos.begin(), todos.end(), [](const Todo &t)
                                           { return t.done; }),
                            todos.end());
                SaveTodos();
                if (todoEditId && !FindTodo(todoEditId))
                    SetTodoDrop(false); // the task being edited was a completed one and is gone: close the input
                break;
            case ID_TD_CHECK:
            case ID_TD_ROW:
                if (Todo *t = FindTodo(param))
                {
                    t->done = !t->done;
                    SaveTodos();
                }
                break;
            case ID_TD_EDIT:
                if (Todo *t = FindTodo(param))
                {
                    todoEditId = t->id;
                    SetWindowTextW(edits[E_TODO], t->text.c_str());
                    SetTodoDrop(true);
                }
                break;
            case ID_TD_DEL:
            { // two clicks: the first arms the button (red), the second deletes
                const ULONGLONG now = MonoMs();
                if (todoDelArmedId == param && now < todoDelArmedUntil)
                {
                    todos.erase(std::remove_if(todos.begin(), todos.end(), [&](const Todo &t)
                                               { return t.id == param; }),
                                todos.end());
                    if (todoEditId == param)
                        SetTodoDrop(false);
                    todoDelArmedId = 0;
                    todoDelArmedUntil = 0;
                    SaveTodos();
                    break;
                }
                todoDelArmedId = param;
                todoDelArmedUntil = now + 3000;
                break;
            }
            case ID_ST_TAB:
                ToggleTabVisible(param);
                return;
            case ID_STACK_TOGGLE:
                ToggleCollapse();
                return;
            case ID_ST_NOTIFMODE:
                td::g_set.notifMode = param;
                td::g_set.Save();
                break;
            case ID_ABOUT_ISSUES:
                ShellExecuteW(nullptr, L"open", WK_ISSUES_URL, nullptr, nullptr, SW_SHOWNORMAL);
                return;
            case ID_NOTE_ADD:
                NewNote();
                return;
            case ID_NOTE_SEARCH:
                ToggleNoteSearch();
                return;
            case ID_NOTE_EXPORT:
                if (Note *n = FindNote(curNote))
                    ExportNoteMd(*n);
                break;
            case ID_NOTE_OPEN:
                OpenNote(param);
                return;
            case ID_NOTE_DEL:
            { // two clicks: the first arms the button (red), the second deletes
                const ULONGLONG now = MonoMs();
                if (noteDelArmedId == param && now < noteDelArmedUntil)
                {
                    noteDelArmedId = 0;
                    noteDelArmedUntil = 0;
                    DeleteNote(param);
                    return;
                }
                noteDelArmedId = param;
                noteDelArmedUntil = now + 3000;
                break;
            }
            case ID_NOTE_BACK:
                if (noteView == 2)
                    LeaveEdit();
                else
                    BackToList();
                return;
            case ID_NOTE_EDIT:
                EnterEdit(curNote, E_NBODY);
                return;
            case ID_NOTE_ZOOM:
                SetNoteZoom(noteZoom + (param ? 10 : -10));
                break;
            case ID_NOTE_LINK:
                if (param >= 0 && param < (int)noteLinks.size())
                {
                    const std::wstring &u = noteLinks[param];
                    if (u.compare(0, 7, L"http://") == 0 || u.compare(0, 8, L"https://") == 0 || u.compare(0, 7, L"mailto:") == 0)
                        ShellExecuteW(nullptr, L"open", u.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                }
                return;
            case ID_NOTE_COPY:
                if (Note *n = FindNote(curNote))
                {
                    if (htmlmd::Trim(n->body).empty())
                        SetStatus(L"Nothing to copy");
                    else if (htmlmd::SetClipboardText(hwnd, ToCrlf(n->body)))
                        SetStatus(L"Note text copied");
                    else
                        SetStatus(L"Could not access the clipboard");
                }
                break;
            case ID_ST_BELL:
                td::g_set.bellUnset = false; // an explicit choice: the first-run copy of the Windows bell must not overwrite it
                td::g_set.showBell = param;
                td::g_set.Save();
                tb::PostRefreshAll();
                break;
            case ID_ST_BELLSIDE:
                td::g_set.bellSide = param;
                td::g_set.Save();
                tb::PostRefreshAll();
                break;
            case ID_ST_WEEKS:
                td::g_set.showWeeks = !td::g_set.showWeeks.load();
                td::g_set.Save();
                break;
            case ID_ST_BACKUP:
                BackupExport();
                break;
            case ID_ST_RESTORE:
                BackupRestore();
                break;
            case ID_ST_SECS:
                td::g_set.showSeconds = !td::g_set.showSeconds.load();
                td::g_set.Save();
                break;
            case ID_ST_POSX:
                if (param < 2)
                {
                    td::g_set.panelX = std::max(0, std::min(PosMax(), td::g_set.panelX.load() + (param ? -1 : 1))); // + moves the panel right
                    td::g_set.Save();
                }
                break;
            case ID_ST_PREVIEW:
                td::g_set.showPreviews = !td::g_set.showPreviews.load();
                td::g_set.Save();
                tb::PostRefreshAll();
                break;
            case ID_ST_LAYOUT:
                td::g_set.stacked = param;
                td::g_set.Save();
                tb::PostRefreshAll();
                break;
            case ID_ST_FORMAT: // applies everywhere at once: alarms, alerts, timer end times
                td::g_set.hour24 = param;
                td::g_set.Save();
                break;
            case ID_ST_ACRYLIC:
                td::g_set.acrylic = param;
                td::g_set.Save();
                ApplyComposition();
                break;
            case ID_ST_SYNC:
                if (StartTimeSync())
                {
                    syncBusy = true;
                    SetStatus(L"Syncing time\u2026");
                }
                break;
            }
            ResizePanelToContent();
            Invalidate();
        }

        void PrimaryAction()
        {
            if (CalSettingsEnter())
            {
            }
            else if (tab == 0 && evView == 2)
                SaveEventForm();
            else if (tab == 2)
            {
                StartTimerFromEdits();
                tb::PostRefreshAll();
            }
            else if (tab == 3 && alarmEditing)
                SaveAlarmFromEditor();
            else if (tab == 4 && noteView == 2)
                SetFocus(edits[E_NBODY]); // Enter in the title moves on to the body
            else if (tab == TAB_TODO)
                AddTodoFromInput();
            ResizePanelToContent();
            Invalidate();
        }

        LRESULT HandleMessage(UINT msg, WPARAM wp, LPARAM lp) override
        {
            switch (msg)
            {
            case WM_TIMER:
                switch (wp)
                {
                case TIMER_PANEL_ANIM:
                    StepStackedFlyouts(*this); // a stacked card moves in the same tick, in the same frame
                    return 0;
                case TIMER_STACK_ANIM:
                    AdvanceStack();
                    return 0;
                case TIMER_TODO_ANIM:
                    TodoDrop(); // advances (and ends) the drop-down even when the Tasks page is not the one being painted
                    NoteSearchK();
                    if (nsStart)
                        StartFrames(hwnd, TIMER_TODO_ANIM);
                    if (IsWindowVisible(hwnd))
                        Invalidate();
                    else
                        StopFrames(hwnd, TIMER_TODO_ANIM);
                    return 0;
                case TIMER_SCROLL_ANIM:
                    AdvanceScrollAnimation();
                    return 0;
                case TIMER_NOTE_SAVE:
                    FlushNote();
                    return 0;
                case TIMER_SYNC_SPIN:
                    SyncSpinAngle();
                    if (!syncSpinning)
                        StopFrames(hwnd, TIMER_SYNC_SPIN);
                    else if (tab == 0 && evView == 0)
                        Invalidate();
                    return 0;
                case TIMER_ABOUT_ANIM:
                    if (!aboutA.Running(kAboutMs) && !helpA.Running(kAboutMs))
                    {
                        aboutA.Set(aboutA.to);
                        helpA.Set(helpA.to);
                        StopFrames(hwnd, TIMER_ABOUT_ANIM);
                        ResizePanelToContent();
                    }
                    Invalidate();
                    return 0;
                case TIMER_TAB_ANIM:
                    if (!tabScrollA.Running(kTabAnimMs) && !indXA.Running(kTabAnimMs) && !indWA.Running(kTabAnimMs))
                    {
                        tabScrollA.Set(tabScrollA.to);
                        indXA.Set(indXA.to);
                        indWA.Set(indWA.to);
                        StopFrames(hwnd, TIMER_TAB_ANIM);
                    }
                    Invalidate();
                    return 0;
                case TIMER_STATUS_ANIM:
                {
                    const ULONGLONG now = MonoMs();
                    if (statusMsg.empty() || now >= statusUntil)
                    {
                        statusMsg.clear();
                        statusStarted = 0;
                        statusTimerActive = false;
                        StopFrames(hwnd, TIMER_STATUS_ANIM);
                        ResizePanelToContent();
                    }
                    else if (now - statusStarted < 235 || statusUntil - now <= 280)
                    {
                        Invalidate();
                    }
                    else
                    {
                        statusTimerActive = false;
                        StopFrames(hwnd, TIMER_STATUS_ANIM);
                    }
                    return 0;
                }
                case TIMER_CONTENT_ANIM:
                    if (!contentTransitionStarted || MonoMs() - contentTransitionStarted >= 225)
                    {
                        contentTransitionStarted = 0;
                        StopFrames(hwnd, TIMER_CONTENT_ANIM);
                    }
                    Invalidate();
                    return 0;
                case TIMER_CAL_HOVER:
                    KillTimer(hwnd, TIMER_CAL_HOVER);
                    Invalidate();
                    return 0;
                case TIMER_CAL_REARM:
                    KillTimer(hwnd, TIMER_CAL_REARM);
                    Invalidate();
                    return 0;
                case TIMER_TICK:
                    OnTick();
                    return 0;
                case TIMER_DEACTIVATE_CHECK:
                    KillTimer(hwnd, TIMER_DEACTIVATE_CHECK);
                    // Focus-loss dismissal is deferred briefly so a clock click can deliver its
                    // pointer event and its explicit toggle message first.
                    if (IsWindowVisible(hwnd) && !noActMode && cal::g_modal.load() == 0) // a file dialog is not a reason to close
                    {
                        if (g_clockTogglePendingUntil.load() > MonoMs())
                        {
                            SetTimer(hwnd, TIMER_DEACTIVATE_CHECK, 180, nullptr);
                        }
                        else
                        {
                            g_clockTogglePendingUntil = 0;
                            HWND fg = GetForegroundWindow();
                            if (fg != hwnd && (!fg || !IsChild(hwnd, fg)) && !IsFlyoutHwnd(fg))
                                HidePanel();
                        }
                    }
                    return 0;
                }
                break;
            case WM_LBUTTONDOWN:
                if (tab == TAB_SETTINGS && settingsSub == 3)
                {
                    const float x = GET_X_LPARAM(lp) * 96.f / dpi, y = GET_Y_LPARAM(lp) * 96.f / dpi;
                    int id = 0, p = 0;
                    HitAt(x, y, id, p);
                    if (id == ID_ST_TAB && p != TAB_SETTINGS)
                    {
                        tabDragId = p;
                        tabDragDownX = x;
                        tabDragDownY = HitTestY(y);
                    }
                    else if (id == ID_ST_POSX && p == 2)
                    {
                        posDrag = true;
                        SetPosFromX(x);
                    }
                }
                break;
            case WM_MOUSEMOVE:
                if (!(wp & MK_LBUTTON) && (tabDragId >= 0 || posDrag))
                    CancelDrags(); // the button was released without us noticing
                if ((wp & MK_LBUTTON) && tab == TAB_SETTINGS && settingsSub == 3)
                {
                    const float x = GET_X_LPARAM(lp) * 96.f / dpi, y = HitTestY(GET_Y_LPARAM(lp) * 96.f / dpi);
                    if (posDrag)
                        SetPosFromX(x);
                    else if (tabDragId >= 0)
                    {
                        if (!tabDragging && (std::fabs(x - tabDragDownX) > 6.f || std::fabs(y - tabDragDownY) > 6.f))
                            tabDragging = true;
                        if (tabDragging)
                        {
                            tabDragX = x;
                            tabDragY = y;
                            tabDragSlot = TabSlotAt(x, y);
                            Invalidate();
                        }
                    }
                }
                break;
            case WM_KEYDOWN:
            { // shortcuts while the panel itself has the keyboard: Space / L on the Stopwatch, Ctrl+F on the note list
                const bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
                if (tab == TAB_SW && !ctrl && (wp == VK_SPACE || wp == 'L'))
                {
                    if (wp == VK_SPACE)
                        td::g_eng.SwToggle();
                    else
                        td::g_eng.SwLap();
                    tb::PostRefreshAll();
                    Invalidate();
                    return 0;
                }
                if (ctrl && wp == 'F' && tab == TAB_NOTES && noteView == 0)
                {
                    ToggleNoteSearch();
                    return 0;
                }
                break;
            }
            case WM_CAPTURECHANGED: // (a finished drag has already cleared its state before it lets go of the mouse)
            case WM_CANCELMODE:
                CancelDrags();
                break;
            case WM_LBUTTONUP:
                if (posDrag)
                {
                    posDrag = false;
                    td::g_set.Save();
                }
                if (tabDragId >= 0)
                {
                    const bool dragged = tabDragging;
                    if (dragged)
                        CommitTabDrag();
                    tabDragId = -1;
                    tabDragging = false;
                    if (dragged)
                    {
                        if (GetCapture() == hwnd)
                            ReleaseCapture();
                        downId = 0; // a drop is not a click: the tab keeps its visibility
                        Invalidate();
                        return 0;
                    }
                }
                break;
            case WM_UI_TOGGLE:
                g_clockTogglePendingUntil = 0;
                Toggle(wp != 0);
                return 0;
            case WM_UI_FRAME:
                fclk::Tick();
                return 0;
            case WM_UI_CALCHANGED:
                occVer = 0; // data changed elsewhere: rebuild the ring cache on the next paint
                if (evView == 1)
                    cal::QueryOccurrences(evDay, evDay + 1, dayOccs);
                if (IsWindowVisible(hwnd))
                    Invalidate();
                return 0;
            case MM_WOM_DONE: // a one-shot sound (a preview) has finished playing: release the audio device
                snd::OnWaveDone((HWAVEOUT)wp);
                return 0;
            case WM_UI_TOGGLE_NOTIF:
                g_clockTogglePendingUntil = 0;
                ToggleNotifications();
                return 0;
            case WM_UI_QUIT:
                PostQuitMessage(0);
                return 0;
            case WM_UI_SYNCDONE:
                syncBusy = false;
                SetStatus(wp == SYNC_OK          ? L"Time synced"
                          : wp == SYNC_CANCELLED ? L"Time sync was cancelled"
                                                 : L"Time sync failed");
                td::g_eng.RescheduleAfterTimeChange();
                Invalidate();
                return 0;
            case WM_MOUSEACTIVATE:
                noActMode = false;
                return MA_ACTIVATE;
            case WM_ACTIVATE:
                if (LOWORD(wp) != WA_INACTIVE)
                {
                    noActMode = false;
                    KillTimer(hwnd, TIMER_DEACTIVATE_CHECK);
                }
                else if (IsWindowVisible(hwnd) && !noActMode)
                {
                    // Hiding synchronously would race the clock-toggle message and reopen the panel.
                    SetTimer(hwnd, TIMER_DEACTIVATE_CHECK, 180, nullptr);
                }
                return 0;
            case WM_COMMAND:
                if (LOWORD(wp) == IDOK)
                {
                    PrimaryAction();
                    return 0;
                }
                if (LOWORD(wp) == IDCANCEL)
                {
                    if (tab == 0 && evView)
                    {
                        if (evView == 2 && evFromList)
                            EvClick(ID_EV_CANCEL, 0);
                        else
                            CloseEditor();
                    }
                    else if (tab == TAB_SETTINGS && settingsSub)
                        CloseCalSettings();
                    else if (tab == TAB_NOTES && noteView == 0 && noteSearchOpen)
                        ToggleNoteSearch();
                    else
                        HidePanel();
                    return 0;
                }
                if (HIWORD(wp) == EN_CHANGE && (LOWORD(wp) == 100 + E_NTITLE || LOWORD(wp) == 100 + E_NBODY))
                    OnNoteTextChanged();
                if (HIWORD(wp) == EN_CHANGE && LOWORD(wp) == 100 + E_NSEARCH)
                    Invalidate(); // the note list follows the search text
                if (HIWORD(wp) == EN_VSCROLL)
                    Invalidate(); // keeps the editor's thin scroll indicator in sync
                if (HIWORD(wp) == EN_KILLFOCUS && LOWORD(wp) >= 100 + E_EV_SD && LOWORD(wp) <= 100 + E_EV_ET && evView == 2)
                    NormalizeWhen((int)LOWORD(wp) - 100);
                if (HIWORD(wp) == EN_SETFOCUS || HIWORD(wp) == EN_KILLFOCUS)
                    Invalidate();
                return 0;
            case WM_CTLCOLORSTATIC: // read-only edit boxes ask here instead of WM_CTLCOLOREDIT
            case WM_CTLCOLOREDIT:
            {
                HDC hdc = (HDC)wp;
                SetTextColor(hdc, RGB((int)(pal.text.r * 255), (int)(pal.text.g * 255), (int)(pal.text.b * 255)));
                SetBkColor(hdc, RGB((int)(pal.field.r * 255), (int)(pal.field.g * 255), (int)(pal.field.b * 255)));
                return (LRESULT)editBrush;
            }
            case WM_TIMECHANGE:
                td::g_eng.RescheduleAfterTimeChange();
                return 0;
            case WM_SETTINGCHANGE: // theme, accent colour or the Transparency effects switch changed
                ApplyComposition();
                ResizePanelToContent();
                Invalidate();
                return 0;
            }
            return UiWindow::HandleMessage(msg, wp, lp);
        }
    };

    static PanelWindow *g_panel = nullptr;

    // Note body editor: rich paste, and wheel / touchpad scrolling that reaches the edit directly
    // (pointer-wheel and legacy wheel messages are both taken, so every touchpad driver works).
    static LRESULT CALLBACK BodyEditProc(HWND h, UINT m, WPARAM w, LPARAM l, DWORD_PTR)
    {
        PanelWindow *p = g_panel;
        if (p)
        {
            if (m == WM_POINTERDOWN || m == WM_POINTERUPDATE || m == WM_POINTERUP)
                p->HandleTouchpadPointer(m, w); // touchpad contacts over a text field still scroll the panel
            int whenSlot = 0;
            if (m == WM_KEYDOWN && (w == VK_UP || w == VK_DOWN) && p->IsWhenSlot(h, whenSlot))
            {
                p->NudgeWhen(whenSlot, w == VK_UP ? 1 : -1); // date: a day, time: a quarter of an hour
                return 0;
            }
            const bool isBody = p->IsScrollEdit(h); // the note body and the event description take touchpad / wheel themselves
            if (m == WM_MOUSEMOVE || m == WM_SETCURSOR || m == WM_NCHITTEST)
                RouteTouchpadTo(isBody ? h : p->hwnd); // touchpad pointers go to the body editor only while it is under the cursor
            if (h == p->edits[E_NBODY] && m == WM_PASTE && p->PasteIntoBody(h))
                return 0;
            if (isBody && (m == WM_MOUSEWHEEL || m == WM_POINTERWHEEL))
            {
                if (MonoMs() - p->lastTouchpadTick < 350)
                    return 0;
                const int delta = (int)GET_WHEEL_DELTA_WPARAM(w);
                if (delta)
                    p->EditorWheelFromEdit(delta);
                return 0;
            }
        }
        return DefSubclassProc(h, m, w, l);
    }

    // ---------------------------------------------------------------------------------------------
    //  NOTIFICATION PANEL
    //  WinKlok's own notification flyout. The notifications come from the Windows notification database of the current
    //  user (wpndatabase.db). It is only ever read, from a private temporary copy that is deleted again straight away,
    //  through winsqlite3.dll (a Windows system component). Nothing is sent anywhere. Dismissing a notification here
    //  hides it in WinKlok (the list of hidden ones is kept in the mod's storage); the native notification centre is not
    //  touched. If the database cannot be read the panel says so and offers the native one.
    // ---------------------------------------------------------------------------------------------
    namespace wpn
    {
        struct Item
        {
            long long id = 0, arrival = 0; // arrival: wall ms
            long long expiry = 0;          // wall ms, 0 = none (checked again when the rows are built)
            std::wstring aumid, title, body;
        };

        // ---- toast payload (XML) -> title / body -------------------------------------------------------------
        static std::wstring XmlDecode(const std::wstring &s)
        {
            std::wstring o;
            o.reserve(s.size());
            for (size_t i = 0; i < s.size(); ++i)
            {
                if (s[i] != L'&')
                {
                    o += s[i];
                    continue;
                }
                size_t e = std::wstring::npos; // an entity is short: look at the next few characters only (no scan to the end)
                for (size_t k = i + 1; k < s.size() && k <= i + 10; ++k)
                    if (s[k] == L';')
                    {
                        e = k;
                        break;
                    }
                if (e == std::wstring::npos)
                {
                    o += s[i];
                    continue;
                }
                const std::wstring ent = s.substr(i + 1, e - i - 1);
                if (ent == L"lt")
                    o += L'<';
                else if (ent == L"gt")
                    o += L'>';
                else if (ent == L"amp")
                    o += L'&';
                else if (ent == L"quot")
                    o += L'"';
                else if (ent == L"apos")
                    o += L'\'';
                else if (ent.size() > 1 && ent[0] == L'#')
                {
                    const bool hex = ent[1] == L'x' || ent[1] == L'X';
                    wchar_t *endp = nullptr;
                    const unsigned long cp = wcstoul(ent.c_str() + (hex ? 2 : 1), &endp, hex ? 16 : 10);
                    if (endp && *endp == 0 && cp > 0 && cp < 0x110000)
                    {
                        if (cp > 0xFFFF && sizeof(wchar_t) == 2)
                        {
                            o += (wchar_t)(0xD800 + ((cp - 0x10000) >> 10));
                            o += (wchar_t)(0xDC00 + ((cp - 0x10000) & 0x3FF));
                        }
                        else
                            o += (wchar_t)cp;
                    }
                }
                else
                {
                    o += s[i];
                    continue;
                }
                i = e;
            }
            return o;
        }

        static std::wstring StripTags(const std::wstring &s)
        {
            std::wstring o;
            for (size_t i = 0; i < s.size();)
            {
                if (s.compare(i, 9, L"<![CDATA[") == 0)
                {
                    const size_t e = s.find(L"]]>", i + 9);
                    o += s.substr(i + 9, e == std::wstring::npos ? std::wstring::npos : e - i - 9);
                    i = e == std::wstring::npos ? s.size() : e + 3;
                }
                else if (s[i] == L'<')
                {
                    const size_t e = s.find(L'>', i);
                    i = e == std::wstring::npos ? s.size() : e + 1;
                }
                else
                    o += s[i++];
            }
            return o;
        }

        // The first <text> of the toast is its title, the following ones are the body lines. Attribution lines and
        // everything from <actions> on (buttons, inputs) are left out.
        static void ParseToast(const std::wstring &xml, std::wstring &title, std::wstring &body)
        {
            title.clear();
            body.clear();
            size_t end = xml.find(L"<actions");
            if (end == std::wstring::npos)
                end = xml.size();
            std::vector<std::wstring> texts;
            size_t p = 0;
            while ((p = xml.find(L"<text", p)) != std::wstring::npos && p < end)
            {
                const size_t q = p + 5;
                if (q >= xml.size())
                    break;
                const wchar_t c = xml[q];
                if (!(c == L'>' || c == L' ' || c == L'/' || c == L'\t' || c == L'\r' || c == L'\n'))
                {
                    p = q;
                    continue;
                }
                const size_t gt = xml.find(L'>', q);
                if (gt == std::wstring::npos)
                    break;
                if (xml[gt - 1] == L'/')
                {
                    p = gt + 1;
                    continue;
                }
                const size_t close = xml.find(L"</text>", gt + 1);
                if (close == std::wstring::npos)
                    break;
                const bool attribution = xml.substr(p, gt - p).find(L"attribution") != std::wstring::npos;
                const std::wstring val = XmlDecode(StripTags(xml.substr(gt + 1, close - gt - 1)));
                if (!attribution && !val.empty())
                    texts.push_back(val);
                p = close + 7;
            }
            if (texts.empty())
                return;
            title = texts[0];
            for (size_t i = 1; i < texts.size(); ++i)
                body += (i > 1 ? L"\n" : L"") + texts[i];
        }

        // ---- winsqlite3.dll ---------------------------------------------------------------------------------------
        struct Sqlite
        {
            HMODULE dll = nullptr;
            bool tried = false, ok = false;
            int (*open_v2)(const char *, void **, int, const char *) = nullptr;
            int (*close)(void *) = nullptr;
            int (*prepare_v2)(void *, const char *, int, void **, const char **) = nullptr;
            int (*step)(void *) = nullptr;
            int (*finalize)(void *) = nullptr;
            long long (*column_int64)(void *, int) = nullptr;
            const void *(*column_blob)(void *, int) = nullptr;
            int (*column_bytes)(void *, int) = nullptr;
            const unsigned char *(*column_text)(void *, int) = nullptr;

            template <class F>
            bool Bind(const char *name, F &fn)
            {
                fn = reinterpret_cast<F>(GetProcAddress(dll, name));
                return fn != nullptr;
            }
            bool Load()
            {
                if (tried)
                    return ok;
                tried = true;
                dll = LoadLibraryExW(L"winsqlite3.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
                if (!dll)
                    return false;
                ok = Bind("sqlite3_open_v2", open_v2) && Bind("sqlite3_close", close) && Bind("sqlite3_prepare_v2", prepare_v2) &&
                     Bind("sqlite3_step", step) && Bind("sqlite3_finalize", finalize) && Bind("sqlite3_column_int64", column_int64) &&
                     Bind("sqlite3_column_blob", column_blob) && Bind("sqlite3_column_bytes", column_bytes) &&
                     Bind("sqlite3_column_text", column_text);
                return ok;
            }
            void Release()
            {
                if (dll)
                    FreeLibrary(dll);
                *this = Sqlite();
            }
        };
        static Sqlite g_sql;
        static void Release() { g_sql.Release(); }

        static std::wstring DbPath()
        {
            wchar_t b[MAX_PATH] = {};
            const DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", b, MAX_PATH);
            if (!n || n >= MAX_PATH)
                return L"";
            return std::wstring(b) + L"\\Microsoft\\Windows\\Notifications\\wpndatabase.db";
        }

        // Cheap change detector for the database and its write-ahead log.
        static unsigned long long Signature()
        {
            const std::wstring db = DbPath();
            unsigned long long sig = 0;
            int k = 1;
            for (const std::wstring &f : {db, db + L"-wal"})
            {
                WIN32_FILE_ATTRIBUTE_DATA d{};
                if (!f.empty() && GetFileAttributesExW(f.c_str(), GetFileExInfoStandard, &d))
                    sig += (((unsigned long long)d.ftLastWriteTime.dwHighDateTime << 32) | d.ftLastWriteTime.dwLowDateTime) * (unsigned)(2 * k + 1) +
                           (((unsigned long long)d.nFileSizeHigh << 32) | d.nFileSizeLow) * (unsigned)(7 * k);
                ++k;
            }
            return sig;
        }

        // Background read state (see "background reading" below). g_cancel is checked inside the long loops.
        static std::atomic<bool> g_cancel{false}, g_busy{false};

        using usr::OwnerOnly;
        using usr::UserSid; // shared with the calendar files (defined before namespace cal)

        // The database is in use by Windows, so it is read with every sharing mode allowed.
        static bool CopyShared(const std::wstring &src, const std::wstring &dst)
        {
            OwnerOnly acl;
            if (!acl.Get())
                return false;
            HANDLE in = CreateFileW(src.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                                    FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
            if (in == INVALID_HANDLE_VALUE)
                return false;
            LARGE_INTEGER size{};
            if (!GetFileSizeEx(in, &size) || size.QuadPart < 0 || size.QuadPart > 256LL * 1024 * 1024)
            {
                CloseHandle(in);
                return false;
            }
            HANDLE out = CreateFileW(dst.c_str(), GENERIC_WRITE, 0, acl.Get(), CREATE_NEW, FILE_ATTRIBUTE_TEMPORARY, nullptr);
            if (out == INVALID_HANDLE_VALUE)
            {
                CloseHandle(in);
                return false;
            }
            std::vector<char> buf(1 << 18);
            bool ok = true;
            LONGLONG copied = 0;
            for (;;)
            {
                if (g_cancel.load())
                {
                    ok = false;
                    break;
                }
                DWORD got = 0;
                if (!ReadFile(in, buf.data(), (DWORD)buf.size(), &got, nullptr))
                {
                    ok = false;
                    break;
                }
                if (got == 0)
                    break;
                DWORD put = 0;
                if (!WriteFile(out, buf.data(), got, &put, nullptr) || put != got)
                {
                    ok = false;
                    break;
                }
                copied += got;
            }
            if (copied != size.QuadPart)
                ok = false; // reject a source file that changed or was truncated during the copy
            CloseHandle(in);
            CloseHandle(out);
            return ok;
        }

        static std::wstring Utf8ToWide(const char *s, int n)
        {
            if (!s || n <= 0)
                return L"";
            const int w = MultiByteToWideChar(CP_UTF8, 0, s, n, nullptr, 0);
            if (w <= 0)
                return L"";
            std::wstring o((size_t)w, L'\0');
            MultiByteToWideChar(CP_UTF8, 0, s, n, &o[0], w);
            return o;
        }

        static std::wstring DecodePayload(const void *p, int n)
        {
            if (!p || n <= 0)
                return L"";
            const unsigned char *b = (const unsigned char *)p;
            if (n >= 2 && ((b[0] == 0xFF && b[1] == 0xFE) || (b[0] != 0 && b[1] == 0)))
            { // UTF-16LE, with or without a byte-order mark
                const int skip = b[0] == 0xFF ? 2 : 0;
                std::wstring s((size_t)((n - skip) / 2), L'\0');
                if (!s.empty())
                    memcpy(&s[0], b + skip, s.size() * 2);
                return s;
            }
            const int off = (n >= 3 && b[0] == 0xEF && b[1] == 0xBB && b[2] == 0xBF) ? 3 : 0;
            return Utf8ToWide((const char *)b + off, n - off);
        }

        // The private copy lives in the mod's own storage folder (removed together with the mod), under a fixed name: only
        // one read runs at a time. Anything left from an interrupted read is deleted before the next one and at start-up.
        static std::wstring CopyBase()
        { // inside the owner-only data folder (cal::DataDir is named after the user's SID and carries the restricted ACL)
            const std::wstring d = cal::DataDir();
            return d.empty() ? L"" : d + L"\\wpndatabase.db";
        }
        static void DeleteCopy(const std::wstring &dst)
        {
            if (dst.empty())
                return;
            DeleteFileW(dst.c_str());
            DeleteFileW((dst + L"-wal").c_str());
            DeleteFileW((dst + L"-shm").c_str());
            DeleteFileW((dst + L"-journal").c_str());
        }
        static void CleanupLeftovers()
        {
            DeleteCopy(CopyBase());
            // v1.2.0 and earlier kept this private snapshot in the shared mod-storage root.
            // Remove it on upgrade as well, including SQLite sidecars, so notification history
            // is not left behind in a folder shared by Windows users.
            const std::wstring sid = usr::UserSid();
            if (!sid.empty())
            {
                wchar_t dir[MAX_PATH] = {};
                if (Wh_GetModStoragePath(dir, ARRAYSIZE(dir)) && dir[0])
                    DeleteCopy(std::wstring(dir) + L"\\wpndatabase-" + sid + L".db");
            }
        }

        // Reads the toast notifications currently held by Windows, newest first. False: they could not be read.
        // Runs on the background reader thread, never on the UI thread (a large database takes a while to copy).
        static bool ReadAll(std::vector<Item> &out)
        {
            out.clear();
            if (!g_sql.Load())
                return false;
            const std::wstring src = DbPath();
            const std::wstring dst = CopyBase();
            if (src.empty() || dst.empty())
                return false;
            auto cleanup = [&]()
            { DeleteCopy(dst); };
            cleanup(); // a leftover of an interrupted read
            if (!CopyShared(src, dst))
            {
                cleanup();
                return false;
            }
            auto copySidecar = [&](const wchar_t *suffix)
            {
                const std::wstring sidecar = src + suffix;
                const DWORD attrs = GetFileAttributesW(sidecar.c_str());
                if (attrs == INVALID_FILE_ATTRIBUTES)
                {
                    const DWORD error = GetLastError();
                    return error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND;
                }
                return !(attrs & FILE_ATTRIBUTE_DIRECTORY) && CopyShared(sidecar, dst + suffix);
            };
            if (!copySidecar(L"-wal") || !copySidecar(L"-journal"))
            { // an existing WAL/journal is part of the database snapshot, not an optional decoration
                cleanup();
                return false;
            }
            const std::string path = [&]()
            {
                const int n = WideCharToMultiByte(CP_UTF8, 0, dst.c_str(), -1, nullptr, 0, nullptr, nullptr);
                std::string s((size_t)std::max(n, 1), '\0');
                WideCharToMultiByte(CP_UTF8, 0, dst.c_str(), -1, &s[0], n, nullptr, nullptr);
                return s;
            }();
            {
                OwnerOnly a;
                HANDLE h = CreateFileW(
                    (dst + L"-shm").c_str(), GENERIC_WRITE, 0, a.Get(),
                    CREATE_NEW, FILE_ATTRIBUTE_TEMPORARY, nullptr);
                if (h != INVALID_HANDLE_VALUE)
                    CloseHandle(h);
            }
            void *db = nullptr;
            bool ok = false;
            if (g_sql.open_v2(path.c_str(), &db, 2 /*SQLITE_OPEN_READWRITE: our private copy*/, nullptr) == 0 && db)
            {
                void *st = nullptr;
                const char *sql = "SELECT n.Id, n.ArrivalTime, n.ExpiryTime, h.PrimaryId, n.Payload FROM Notification n "
                                  "LEFT JOIN NotificationHandler h ON h.RecordId = n.HandlerId WHERE n.Type = 'toast' "
                                  "ORDER BY n.ArrivalTime DESC LIMIT 300";
                if (g_sql.prepare_v2(db, sql, -1, &st, nullptr) == 0 && st)
                {
                    const long long nowWall = td::WallMs();
                    size_t totalPayloadBytes = 0;
                    int stepResult = 0;
                    while (!g_cancel.load() && (stepResult = g_sql.step(st)) == 100 /*SQLITE_ROW*/)
                    {
                        Item it;
                        it.id = g_sql.column_int64(st, 0);
                        it.arrival = g_sql.column_int64(st, 1) / 10000 - 11644473600000LL; // FILETIME -> wall ms
                        const long long expiry = g_sql.column_int64(st, 2);
                        if (expiry > 0 && expiry / 10000 - 11644473600000LL < nowWall)
                            continue; // already expired
                        it.expiry = expiry > 0 ? expiry / 10000 - 11644473600000LL : 0;
                        const unsigned char *pid = g_sql.column_text(st, 3);
                        const int aumidBytes = g_sql.column_bytes(st, 3);
                        if (pid && aumidBytes > 0 && aumidBytes <= 4096)
                            it.aumid = Utf8ToWide((const char *)pid, aumidBytes);
                        const int payloadBytes = g_sql.column_bytes(st, 4);
                        constexpr int kMaxToastPayloadBytes = 1024 * 1024;
                        constexpr size_t kMaxTotalPayloadBytes = 16 * 1024 * 1024;
                        if (payloadBytes <= 0 || payloadBytes > kMaxToastPayloadBytes ||
                            totalPayloadBytes + (size_t)payloadBytes > kMaxTotalPayloadBytes)
                            continue; // notification payloads come from other apps; keep parsing memory bounded
                        totalPayloadBytes += (size_t)payloadBytes;
                        const std::wstring xml = DecodePayload(g_sql.column_blob(st, 4), payloadBytes);
                        ParseToast(xml, it.title, it.body);
                        if (it.title.size() > 1024)
                            it.title.resize(1024);
                        if (it.body.size() > 8192)
                            it.body.resize(8192);
                        if (it.title.empty() && it.body.empty())
                            continue;
                        out.push_back(std::move(it));
                    }
                    ok = stepResult == 101 /*SQLITE_DONE*/;
                    g_sql.finalize(st);
                }
                g_sql.close(db);
            }
            else if (db)
                g_sql.close(db);
            cleanup();
            return ok;
        }

        // ---- background reading -----------------------------------------------------------------------------------------
        // One short-lived reader thread at a time. The UI thread asks for a read (StartRead), keeps painting, and gets a
        // WM_NOTIF_READ when the result is ready (TakeResult). Shutdown() cancels and joins the thread (no timeout), so no
        // thread of the mod outlives it.
        enum : UINT
        {
            WM_NOTIF_READ = WM_APP + 40
        };
        struct ReadResult
        {
            bool ready = false, ok = false;
            unsigned long long sig = 0;
            std::vector<Item> items;
        };
        static std::mutex g_resultMx;
        static ReadResult g_result;
        static HANDLE g_readThread = nullptr;
        struct ReadRequest
        {
            HWND wnd;
            unsigned long long sig;
        };
        static DWORD WINAPI ReadThreadProc(LPVOID p)
        {
            std::unique_ptr<ReadRequest> rq(static_cast<ReadRequest *>(p));
            std::vector<Item> v;
            const bool ok = ReadAll(v);
            if (!g_cancel.load())
            {
                {
                    std::lock_guard<std::mutex> lk(g_resultMx);
                    g_result.ok = ok;
                    g_result.sig = rq->sig;
                    g_result.items = std::move(v);
                    g_result.ready = true;
                }
                PostMessageW(rq->wnd, WM_NOTIF_READ, 0, 0);
            }
            g_busy.store(false);
            return 0;
        }
        static bool Busy() { return g_busy.load(); }
        // False when a read is already running (the caller asks again when that one is done) or no thread could be made.
        static bool StartRead(HWND wnd, unsigned long long sig)
        {
            if (!wnd || g_busy.load())
                return false;
            if (g_readThread)
            { // the previous reader has finished (g_busy is cleared as its last act): collect it
                WaitForSingleObject(g_readThread, INFINITE);
                CloseHandle(g_readThread);
                g_readThread = nullptr;
            }
            g_cancel.store(false);
            g_busy.store(true);
            ReadRequest *rq = new ReadRequest{wnd, sig};
            g_readThread = CreateThread(nullptr, 0, ReadThreadProc, rq, 0, nullptr);
            if (!g_readThread)
            {
                delete rq;
                g_busy.store(false);
                return false;
            }
            return true;
        }
        static bool TakeResult(ReadResult &out)
        {
            std::lock_guard<std::mutex> lk(g_resultMx);
            if (!g_result.ready)
                return false;
            out = std::move(g_result);
            g_result = ReadResult();
            return true;
        }
        static void Shutdown()
        {
            g_cancel.store(true);
            if (g_readThread)
            {
                WaitForSingleObject(g_readThread, INFINITE);
                CloseHandle(g_readThread);
                g_readThread = nullptr;
            }
            g_busy.store(false);
        }

        // ---- notifications dismissed in WinKlok ("id@seconds" keys) ----------------------------------------------------
        static std::vector<std::wstring> g_hidden;
        static std::wstring KeyOf(const Item &it) { return std::to_wstring(it.id) + L"@" + std::to_wstring(it.arrival / 1000); }
        static bool IsHidden(const Item &it) { return std::find(g_hidden.begin(), g_hidden.end(), KeyOf(it)) != g_hidden.end(); }
        static void SaveHidden()
        {
            std::wstring s;
            for (const std::wstring &k : g_hidden)
                s += (s.empty() ? L"" : L",") + k;
            Wh_SetStringValue(L"nfHidden", s.c_str());
        }
        static void LoadHidden()
        {
            g_hidden.clear();
            std::vector<wchar_t> buf(20000);
            const size_t n = Wh_GetStringValue(L"nfHidden", buf.data(), buf.size());
            if (n > 0 && n < buf.size())
                for (const std::wstring &k : td::Split(std::wstring(buf.data(), n), L','))
                    if (!k.empty() && g_hidden.size() < 600)
                        g_hidden.push_back(k);
        }
        // Adds the key without saving (true: the list changed). Dismissing many at once saves once at the end.
        static bool HideNoSave(const Item &it)
        {
            if (IsHidden(it))
                return false;
            if (g_hidden.size() >= 600)
                g_hidden.erase(g_hidden.begin());
            g_hidden.push_back(KeyOf(it));
            return true;
        }
        static void Hide(const Item &it)
        {
            if (HideNoSave(it))
                SaveHidden();
        }
        // Forget hidden keys whose notification no longer exists, so the list cannot grow without bound.
        static void Prune(const std::vector<Item> &now)
        {
            const size_t before = g_hidden.size();
            g_hidden.erase(std::remove_if(g_hidden.begin(), g_hidden.end(), [&](const std::wstring &k)
                                          {
                for (const Item &it : now)
                    if (KeyOf(it) == k)
                        return false;
                return true; }),
                           g_hidden.end());
            if (g_hidden.size() != before)
                SaveHidden();
        }

        static std::wstring FallbackName(const std::wstring &id)
        {
            std::wstring s = id.substr(0, id.find(L'!'));
            const size_t slash = s.find_last_of(L"\\/");
            if (slash != std::wstring::npos)
                s = s.substr(slash + 1);
            if (s.size() > 4 && _wcsicmp(s.c_str() + s.size() - 4, L".exe") == 0)
                s.resize(s.size() - 4);
            const size_t us = s.find(L'_');
            if (us != std::wstring::npos && s.find(L'.') != std::wstring::npos)
                s.resize(us); // package family name
            const size_t dot = s.find_last_of(L'.');
            if (dot != std::wstring::npos && dot + 1 < s.size())
                s = s.substr(dot + 1);
            return s.empty() ? std::wstring(L"Notification") : s;
        }
        // The shell name of the app a notification belongs to. Packaged apps ("Vendor.App_xyz!App") and desktop apps
        // ("{6D809377-...}\\App\\app.exe") are both AppsFolder parsing names and need the shell:AppsFolder\\ prefix; only a
        // real file path, a URL or an explicit shell: name is passed on as it is.
        static std::wstring ParsingName(const std::wstring &id)
        {
            const bool drivePath = id.size() >= 3 && iswalpha(id[0]) && id[1] == L':' && (id[2] == L'\\' || id[2] == L'/');
            if (drivePath || id.compare(0, 2, L"\\\\") == 0 || _wcsnicmp(id.c_str(), L"shell:", 6) == 0 || id.find(L"://") != std::wstring::npos)
                return id;
            return L"shell:AppsFolder\\" + id;
        }
        // Opens the app a notification belongs to (the same thing the Start menu does). False: the launch failed.
        static bool LaunchApp(const std::wstring &id)
        {
            if (id.empty())
                return true; // nothing to open
            const std::wstring target = ParsingName(id);
            return (INT_PTR)ShellExecuteW(nullptr, L"open", target.c_str(), nullptr, nullptr, SW_SHOWNORMAL) > 32;
        }
    } // namespace wpn

    // Windows' own Do not disturb, through the (undocumented) QuietHours service that the notification centre itself talks to.
    // If Windows changes or removes that interface the calls simply fail and the button does nothing.
    namespace dnd
    {
        struct IQuietHoursSettings : public IUnknown
        {
            // IQuietHoursSettings (undocumented). The slots up to get_ActiveProfile must all be declared so its vtable slot is right;
            // only the ones named below are ever called.
            virtual HRESULT STDMETHODCALLTYPE get_UserSelectedProfile(LPWSTR *profileId) = 0;
            virtual HRESULT STDMETHODCALLTYPE put_UserSelectedProfile(LPWSTR profileId) = 0;
            virtual HRESULT STDMETHODCALLTYPE GetProfile(LPWSTR profileId, void **profile) = 0;
            virtual HRESULT STDMETHODCALLTYPE GetAllProfileData(UINT32 *count, void *data) = 0;
            virtual HRESULT STDMETHODCALLTYPE GetDisplayNameForProfile(LPWSTR profileId, LPWSTR *name) = 0;
            virtual HRESULT STDMETHODCALLTYPE get_QuietMomentsManager(void **manager) = 0;
            virtual HRESULT STDMETHODCALLTYPE get_OffProfileId(LPWSTR *profileId) = 0;
            virtual HRESULT STDMETHODCALLTYPE get_ActiveQuietMomentProfile(LPWSTR *profileId) = 0;
            virtual HRESULT STDMETHODCALLTYPE put_ActiveQuietMomentProfile(LPWSTR profileId) = 0;
            virtual HRESULT STDMETHODCALLTYPE get_ActiveProfile(LPWSTR *profileId) = 0; // the profile Windows is really applying right now
        };
        static const GUID kClsid = {0xF53321FA, 0x34F8, 0x4B7F, {0xB9, 0xA3, 0x36, 0x18, 0x77, 0xCB, 0x94, 0xCF}};
        static const GUID kIid = {0x6BFF4732, 0x81EC, 0x4FFB, {0xAE, 0x67, 0xB6, 0xC1, 0xBC, 0x29, 0x63, 0x1F}};
        static const wchar_t kOff[] = L"Microsoft.QuietHoursProfile.Unrestricted";
        static const wchar_t kOn[] = L"Microsoft.QuietHoursProfile.PriorityOnly";
        static IQuietHoursSettings *Open()
        {
            IQuietHoursSettings *q = nullptr;
            if (FAILED(CoCreateInstance(kClsid, nullptr, CLSCTX_LOCAL_SERVER, kIid, (void **)&q)))
                return nullptr;
            return q;
        }
        // On Windows 11 the profile the user selected stays "Unrestricted" while Do not disturb is applied by a focus session or an
        // automatic rule, so it alone cannot say whether notifications are really being held back. The profile Windows is applying
        // (get_ActiveProfile) is the effective state; the most restrictive of the two is reported.
        static bool Get(bool &on)
        {
            IQuietHoursSettings *q = Open();
            if (!q)
                return false;
            LPWSTR sel = nullptr, act = nullptr;
            const bool okSel = SUCCEEDED(q->get_UserSelectedProfile(&sel)) && sel;
            const bool okAct = SUCCEEDED(q->get_ActiveProfile(&act)) && act;
            if (okSel || okAct)
                on = (okSel && wcscmp(sel, kOff) != 0) || (okAct && wcscmp(act, kOff) != 0);
            if (sel)
                CoTaskMemFree(sel);
            if (act)
                CoTaskMemFree(act);
            q->Release();
            return okSel || okAct;
        }
        static bool Set(bool on)
        {
            IQuietHoursSettings *q = Open();
            if (!q)
                return false;
            std::wstring profile = on ? kOn : kOff;
            const bool ok = SUCCEEDED(q->put_UserSelectedProfile(profile.data()));
            q->Release();
            return ok;
        }
    } // namespace dnd

    class NotifWindow : public FlyoutWindow
    {
    public:
        static constexpr float kHeaderH = 56.f, kMaxH = 560.f, kMinH = 220.f;
        float panelH = 520.f;
        bool stacked = false; // opened together with the WinKlok panel, above it

        std::vector<wpn::Item> items;
        bool loaded = false, available = false; // loaded: a first read has finished (the panel stays blank until then)
        bool rereadPending = false;             // a change was seen while a read was still running
        int readFailures = 0;
        unsigned long long sig = 0;

        struct Group
        {
            std::wstring aumid, name;
            std::vector<int> idx; // into items, newest first
            bool expanded = false;
        };
        std::vector<Group> groups;
        std::vector<std::wstring> expandedIds;
        struct Row
        {
            int kind; // 0 group header, 1 notification card, 2 "show more / less"
            int group, item;
            float y, h;
            int bodyLines;
        };
        std::vector<Row> rows;
        float contentH = 0.f;
        bool dndOn = false; // Windows' Do not disturb, as the system reports it
        // The Do not disturb icon: the notification bell crossed out by a diagonal stroke (same glyph and stroke weight as the other icons).
        void SilentBell(const D2D1_RECT_F &r, float size, const Col &c)
        {
            Text(L"\uEA8F", r, size, 400, c, 1, 1, true);
            const float cx = (r.left + r.right) / 2, cy = (r.top + r.bottom) / 2, h = size * 0.5f;
            Line(cx - h, cy - h, cx + h, cy + h, c, 1.5f);
        }
        void RefreshDnd()
        {
            bool on = false;
            if (dnd::Get(on) && on != dndOn)
            {
                dndOn = on;
                BuildRows();
                Invalidate();
            }
        }
        // Notifications that are being dismissed: they slide out and fade, then the rows below close the gap.
        std::vector<int> leaving; // indices into `items`
        ULONGLONG leaveT0 = 0;
        static constexpr float kLeaveMs = 300.f;
        bool Leaving(int item) const { return std::find(leaving.begin(), leaving.end(), item) != leaving.end(); }
        void FinishLeave()
        {
            bool changed = false;
            for (int i : leaving)
                if (i >= 0 && i < (int)items.size())
                    changed |= wpn::HideNoSave(items[i]);
            if (changed)
                wpn::SaveHidden(); // one write for all of them
            leaving.clear();
            leaveT0 = 0;
            BuildRows();
            UpdateBadge();
            Invalidate();
        }
        void StartLeave(std::vector<int> idx)
        {
            if (!leaving.empty())
                FinishLeave(); // an earlier one is completed at once
            if (idx.empty())
                return;
            leaving = idx;
            leaveT0 = MonoMs();
            Kick();
        }

        Smooth sm; // scroll position in px
        ULONGLONG lastStep = 0;

        struct Icon
        {
            std::vector<BYTE> px; // premultiplied BGRA
            int w = 0, h = 0;
            ID2D1Bitmap *bmp = nullptr;
            bool tried = false;
            std::wstring name;
        };
        std::map<std::wstring, Icon> icons;

        ~NotifWindow() override { ReleaseBitmaps(); }
        void ReleaseBitmaps()
        {
            for (auto &kv : icons)
                if (kv.second.bmp)
                {
                    kv.second.bmp->Release();
                    kv.second.bmp = nullptr;
                }
        }
        void ReleaseTarget() override
        { // D2D bitmaps belong to one render target
            ReleaseBitmaps();
            UiWindow::ReleaseTarget();
        }

        bool Create()
        {
            CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED, kUiClass, L"WinKlok notifications", WS_POPUP, 0, 0, 100, 100,
                            nullptr, nullptr, ModInst(), this);
            if (!hwnd)
                return false;
            dpi = GetDpiForWindow(hwnd);
            if (!dpi)
                dpi = 96;
            wpn::LoadHidden();
            ApplyComposition();
            return true;
        }

        HWND ZAnchor() override { return stacked ? g_panelWnd.load() : nullptr; } // a stacked card rises from behind the panel
        void OnHidden() override
        {
            KillTimer(hwnd, TIMER_NOTIF_REFRESH);
            StopFrames(hwnd, TIMER_SCROLL_ANIM);
            if (!IsWindowVisible(g_panelWnd.load()))
                RemoveWheelHook();
            if (g_touchpadCapableWindow == hwnd)
                ReleaseTouchpadCapability();
            stacked = false;
            syncFollower = false;
        }

        // ---- icons ------------------------------------------------------------------------------------------------
        Icon &IconFor(const std::wstring &id)
        {
            Icon &ic = icons[id];
            if (ic.tried)
                return ic;
            ic.tried = true;
            if (id.empty())
                return ic;
            const std::wstring parse = wpn::ParsingName(id);
            IShellItem *si = nullptr;
            if (FAILED(SHCreateItemFromParsingName(parse.c_str(), nullptr, __uuidof(IShellItem), (void **)&si)) || !si)
                return ic;
            LPWSTR nm = nullptr;
            if (SUCCEEDED(si->GetDisplayName(SIGDN_NORMALDISPLAY, &nm)) && nm)
            {
                ic.name = nm;
                CoTaskMemFree(nm);
            }
            HBITMAP hb = nullptr;
            IShellItemImageFactory *f = nullptr;
            if (SUCCEEDED(si->QueryInterface(__uuidof(IShellItemImageFactory), (void **)&f)) && f)
            {
                f->GetImage(SIZE{48, 48}, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK, &hb);
                f->Release();
            }
            si->Release();
            if (!hb)
                return ic;
            BITMAP bm{};
            if (GetObjectW(hb, sizeof(bm), &bm) && bm.bmWidth > 0 && bm.bmHeight > 0 && bm.bmWidth <= 256 && bm.bmHeight <= 256)
            {
                BITMAPINFO bi{};
                bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                bi.bmiHeader.biWidth = bm.bmWidth;
                bi.bmiHeader.biHeight = -bm.bmHeight; // top-down
                bi.bmiHeader.biPlanes = 1;
                bi.bmiHeader.biBitCount = 32;
                bi.bmiHeader.biCompression = BI_RGB;
                std::vector<BYTE> px((size_t)bm.bmWidth * (size_t)bm.bmHeight * 4);
                HDC dc = GetDC(nullptr);
                if (dc && GetDIBits(dc, hb, 0, (UINT)bm.bmHeight, px.data(), &bi, DIB_RGB_COLORS) == bm.bmHeight)
                {
                    bool anyAlpha = false;
                    for (size_t i = 3; i < px.size() && !anyAlpha; i += 4)
                        anyAlpha = px[i] != 0;
                    if (!anyAlpha) // a legacy icon without an alpha channel: every coloured pixel is opaque
                        for (size_t i = 0; i + 3 < px.size(); i += 4)
                            if (px[i] | px[i + 1] | px[i + 2])
                                px[i + 3] = 255;
                    bool straight = false; // colour above alpha: not premultiplied yet
                    for (size_t i = 0; i + 3 < px.size() && !straight; i += 4)
                        straight = px[i] > px[i + 3] || px[i + 1] > px[i + 3] || px[i + 2] > px[i + 3];
                    if (straight)
                        for (size_t i = 0; i + 3 < px.size(); i += 4)
                            for (int c = 0; c < 3; ++c)
                                px[i + c] = (BYTE)((px[i + c] * px[i + 3] + 127) / 255);
                    ic.px = std::move(px);
                    ic.w = bm.bmWidth;
                    ic.h = bm.bmHeight;
                }
                if (dc)
                    ReleaseDC(nullptr, dc);
            }
            DeleteObject(hb);
            return ic;
        }
        ID2D1Bitmap *BitmapOf(Icon &ic)
        {
            if (ic.bmp || ic.px.empty() || !rt)
                return ic.bmp;
            D2D1_BITMAP_PROPERTIES bp{};
            bp.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
            bp.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
            bp.dpiX = bp.dpiY = 96.f;
            if (FAILED(rt->CreateBitmap(D2D1_SIZE_U{(UINT32)ic.w, (UINT32)ic.h}, ic.px.data(), (UINT32)ic.w * 4, &bp, &ic.bmp)))
                ic.bmp = nullptr;
            return ic.bmp;
        }

        // ---- data ---------------------------------------------------------------------------------------------------
        // Asks for a fresh read when the database changed (or force). The read itself runs on a background thread: the
        // list is replaced in OnReadDone. Until then the panel keeps showing what it has.
        void Reload(bool force)
        {
            const unsigned long long s = wpn::Signature();
            if (!force && loaded && s == sig)
                return;
            if (!wpn::StartRead(hwnd, s) && wpn::Busy())
                rereadPending = true; // looked at again as soon as the running read is done
        }
        // Count of notifications still listed: drives the taskbar bell's "only when notified" mode.
        void UpdateBadge()
        {
            const long long now = td::WallMs();
            int n = 0;
            for (const wpn::Item &it : items)
                if (available && !wpn::IsHidden(it) && !(it.expiry > 0 && it.expiry < now))
                    ++n;
            if (n != td::g_nfCount.load())
            {
                td::g_nfCount = n;
                tb::PostRefreshAll();
            }
        }
        void OnReadDone()
        {
            wpn::ReadResult r;
            if (!wpn::TakeResult(r))
                return;
            if (!leaving.empty())
                FinishLeave(); // the list is about to be replaced: settle the dismissals first
            loaded = true;
            if (r.ok)
            {
                readFailures = 0;
                available = true;
                sig = r.sig;
                wpn::Prune(r.items);
                items = std::move(r.items);
            }
            else
            { // a failed read (for example the WAL grew during the copy) keeps the list that is already there
                ++readFailures;
                if (!available || readFailures >= 3)
                {
                    sig = r.sig; // do not retry the same state forever
                    if (!available)
                        items.clear();
                }
            }
            if (hwnd && IsWindowVisible(hwnd))
            { // (a hidden panel only needs the count; the rows are built when it opens)
                BuildRows();
                Invalidate();
            }
            UpdateBadge();
            if (rereadPending)
            {
                rereadPending = false;
                Reload(false);
            }
        }

        static bool Expanded(const std::vector<std::wstring> &ids, const std::wstring &id) { return std::find(ids.begin(), ids.end(), id) != ids.end(); }

        static int WrapLines(const std::wstring &s, float size, float width)
        {
            if (s.empty())
                return 0;
            IDWriteTextFormat *f = GetFormat(size, 400, 0, 0, false, true);
            IDWriteTextLayout *tl = nullptr;
            if (!f || FAILED(g_dw->CreateTextLayout(s.c_str(), (UINT32)s.size(), f, width, 1000.f, &tl)) || !tl)
                return 1;
            DWRITE_TEXT_METRICS m{};
            tl->GetMetrics(&m);
            tl->Release();
            return (int)std::max<UINT32>(1, m.lineCount);
        }

        float ViewH() const { return panelH - kHeaderH - 1.f; }
        float MaxScroll() const { return std::max(0.f, contentH - ViewH()); }

        // Groups the visible notifications by app and lays the rows out in content coordinates.
        void BuildRows()
        {
            groups.clear();
            rows.clear();
            const long long nowWall = td::WallMs();
            for (size_t i = 0; i < items.size(); ++i)
            {
                if (wpn::IsHidden(items[i]) || (items[i].expiry > 0 && items[i].expiry < nowWall))
                    continue;
                Group *g = nullptr;
                for (auto &x : groups)
                    if (x.aumid == items[i].aumid)
                    {
                        g = &x;
                        break;
                    }
                if (!g)
                {
                    groups.push_back(Group());
                    g = &groups.back();
                    g->aumid = items[i].aumid;
                    const Icon &ic = IconFor(g->aumid);
                    g->name = ic.name.empty() ? wpn::FallbackName(g->aumid) : ic.name;
                    g->expanded = Expanded(expandedIds, g->aumid);
                }
                g->idx.push_back((int)i);
            }
            float y = 8.f + (dndOn ? 52.f : 0.f); // (the Do not disturb note sits above the first app)
            for (size_t gi = 0; gi < groups.size(); ++gi)
            {
                const Group &g = groups[gi];
                rows.push_back({0, (int)gi, -1, y, 34.f, 0});
                y += 34.f;
                const size_t shown = g.expanded ? g.idx.size() : std::min<size_t>(3, g.idx.size());
                for (size_t k = 0; k < shown; ++k)
                {
                    const wpn::Item &it = items[g.idx[k]];
                    const int lines = std::min(3, WrapLines(it.body, 12.f, 340.f - 28.f));
                    const float h = 14.f + 20.f + (lines ? 2.f + 16.f * (float)lines : 0.f) + 12.f;
                    rows.push_back({1, (int)gi, g.idx[k], y, h, lines});
                    y += h + 6.f;
                }
                if (g.idx.size() > 3)
                {
                    rows.push_back({2, (int)gi, -1, y, 28.f, 0});
                    y += 28.f + 6.f;
                }
                y += 8.f;
            }
            contentH = y;
            sm.target = std::min(sm.target, MaxScroll());
            sm.pos = std::min(sm.pos, MaxScroll());
        }

        static std::wstring RelTime(long long arrival)
        {
            const long long diff = (td::WallMs() - arrival) / 1000;
            if (diff < 60)
                return L"Now";
            if (diff < 3600)
                return std::to_wstring(diff / 60) + L" min";
            if (diff < 86400)
                return std::to_wstring(diff / 3600) + L" h";
            if (diff < 172800)
                return L"Yesterday";
            return DateStr(td::WallToLocal(arrival), L"MMM d");
        }

        // ---- opening ----------------------------------------------------------------------------------------------------
        void Prepare(const MONITORINFO &mi)
        {
            if (!IsWindowVisible(hwnd))
                SetWindowPos(hwnd, nullptr, mi.rcWork.left + 20, mi.rcWork.top + 20, 50, 50, SWP_NOZORDER | SWP_NOACTIVATE);
            const UINT nd = GetDpiForWindow(hwnd);
            if (nd && nd != dpi)
            {
                dpi = nd;
                ReleaseTarget();
            }
            currentFade = 1.f;
            UpdateBadge();
            ApplyComposition();
            Reload(false); // only reads again when the database changed since the list was built
            sm.Jump(0.f);
            StopFling();
            hoverId = hoverParam = 0;
            hoverTracks.clear();
            InstallWheelHook();
            RefreshDnd();
            SetTimer(hwnd, TIMER_NOTIF_REFRESH, 3000, nullptr);
        }
        void ShowStandalone()
        {
            POINT cur{};
            GetCursorPos(&cur);
            HMONITOR mon = MonitorFromPoint(cur, MONITOR_DEFAULTTOPRIMARY);
            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);
            if (!mon || !GetMonitorInfoW(mon, &mi))
                return;
            stacked = false;
            syncFollower = false;
            slideHorizontal = false; // on its own it rises from the taskbar like the WinKlok panel
            slideUseClip = true;
            Prepare(mi);
            int topLine = 0;
            dockTop = TaskbarOnTop(mon, mi, topLine);
            panelWorkBottom = dockTop ? topLine : TaskbarBandTop(mon, mi, Scale());
            const float scale = Scale();
            panelH = std::min(kMaxH, std::max(kMinH, (float)(dockTop ? mi.rcWork.bottom - panelWorkBottom : panelWorkBottom - mi.rcWork.top) / scale - 24.f));
            BuildRows();
            const int w = (int)std::lround(kPanelW * scale), h = (int)std::lround(panelH * scale), margin = (int)std::lround(12.f * scale);
            const int x = FlyoutLeft(mi, w, margin);
            const int y = dockTop ? panelWorkBottom + margin : std::max(static_cast<int>(mi.rcWork.top), panelWorkBottom - h - margin);
            if (!(IsWindowVisible(hwnd) && panelAnimation == PanelAnimationState::Closing))
                FindSlideTaskbar(mon, mi);
            BeginOpenAnimation(x, y, w, h, false);
            RouteTouchpadTo(hwnd);
        }
        // Above the WinKlok panel (same left edge and width), with the usual gap between two cards.
        void ShowAbove(HMONITOR mon, const MONITORINFO &mi, int panelX, int panelY, int panelW, int bandTop, bool noAct, bool together = false)
        {
            stacked = true;
            syncFollower = false;
            Prepare(mi);
            panelWorkBottom = bandTop;
            const float scale = Scale();
            const int gap = (int)std::lround(8.f * scale), margin = (int)std::lround(12.f * scale);
            dockTop = g_panel && g_panel->dockTop; // top bar: the card hangs below the panel instead of above it
            const int below = panelY + (g_panel ? g_panel->panelAnimationHeight : 0) + gap;
            const float availDip = dockTop ? (float)(mi.rcWork.bottom - below - margin) / scale : (float)(panelY - gap - mi.rcWork.top - margin) / scale;
            panelH = std::min(StackMaxH(), std::max(120.f, availDip));
            BuildRows();
            const int h = (int)std::lround(panelH * scale);
            const int y = dockTop ? below : std::max(static_cast<int>(mi.rcWork.top), panelY - gap - h);
            slideHorizontal = td::g_set.panelX.load() == 0; // in the corner the stack slides in from the right with the panel, else it rises from the taskbar
            slideClipX = mi.rcMonitor.right;
            slideUseClip = !slideHorizontal || MonitorOnRight(mi);
            slideTaskbar = nullptr;
            slideUnder = false;
            slideClipY = bandTop;
            (void)mon;
            holdCloak = together; // opened together with the panel: stays invisible until NotifOpenStacked reveals both
            BeginOpenAnimation(panelX, y, panelW, h, noAct);
            holdCloak = false;
            RouteTouchpadTo(hwnd);
        }
        void Hide()
        {
            KillTimer(hwnd, TIMER_NOTIF_REFRESH);
            syncFollower = false;
            BeginCloseAnimation();
        }
        // Closes the whole stack (through the panel, so both slide away together) or just this card.
        void Dismiss()
        {
            if (stacked && g_panel && g_panel->IsOpen())
                g_panel->HidePanel();
            else
                Hide();
        }

        // Taller when the WinKlok panel below is folded into its strip: the card extends into the freed room.
        float StackMaxH() const { return g_panel && g_panel->collapsed ? kMaxH : 460.f; }
        // The panel below changed height (collapse / extend): keep the card sitting above it, resizing to fit.
        void FollowStack(int panelX, int panelY, int panelW)
        {
            if (!stacked || !IsWindowVisible(hwnd) || panelAnimation != PanelAnimationState::Idle)
                return;
            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);
            if (!GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTOPRIMARY), &mi))
                return;
            const float scale = Scale();
            const int gap = (int)std::lround(8.f * scale), margin = (int)std::lround(12.f * scale);
            const float k = g_panel ? g_panel->stackK : 0.f; // grow smoothly with the panel's animation
            RECT pr{};
            const bool top = g_panel && g_panel->dockTop && GetWindowRect(g_panel->hwnd, &pr); // top bar: below the panel
            const float avail = top ? (float)(mi.rcWork.bottom - (pr.bottom + gap) - margin) / scale : (float)(panelY - gap - mi.rcWork.top - margin) / scale;
            panelH = std::min(460.f + (kMaxH - 460.f) * k, std::max(120.f, avail));
            const int h = (int)std::lround(panelH * scale);
            const int y = top ? pr.bottom + gap : std::max(static_cast<int>(mi.rcWork.top), panelY - gap - h);
            SetWindowPos(hwnd, nullptr, panelX, y, panelW, h, SWP_NOZORDER | SWP_NOACTIVATE);
            BuildRows();
            Invalidate();
        }

        // ---- scrolling ------------------------------------------------------------------------------------------------
        void Kick()
        {
            if (hwnd)
                StartFrames(hwnd, TIMER_SCROLL_ANIM);
            Invalidate();
        }
        void ScrollBy(float d)
        {
            sm.target = std::min(MaxScroll(), std::max(0.f, sm.target + d));
            Kick();
        }
        void StepScroll()
        {
            const ULONGLONG now = MonoMs();
            const float dt = lastStep ? std::min(50.f, (float)(now - lastStep)) : fclk::PeriodMs();
            lastStep = now;
            bool any = AdvanceFling(dt);
            sm.target = std::min(MaxScroll(), std::max(0.f, sm.target));
            // fingers down: 1:1; after release a light glide; otherwise the usual glide (the same rules as the main panel)
            any |= sm.Step(dt, tpFlingActive ? 30.f : (now - lastTouchpadTick < kTouchpadDirectMs ? 1.f : kGlideMs));
            sm.pos = std::min(MaxScroll(), std::max(0.f, sm.pos));
            if (!any && leaving.empty())
            {
                lastStep = 0;
                if (hwnd)
                    StopFrames(hwnd, TIMER_SCROLL_ANIM);
            }
        }
        // Release velocity is integrated over real frame time and decays exponentially, exactly like the main panel's coasting.
        bool tpFlingActive = false;
        float tpFlingVelocity = 0.f; // DIP / ms
        ULONGLONG tpFlingStarted = 0, tpFlingLastTick = 0;
        void StopFling()
        {
            tpFlingActive = false;
            tpFlingVelocity = 0.f;
            tpFlingStarted = tpFlingLastTick = 0;
        }
        bool AdvanceFling(float frameDt)
        {
            if (!tpFlingActive)
                return false;
            const ULONGLONG now = MonoMs();
            const float dt = tpFlingLastTick ? std::min(32.f, std::max(1.f, (float)(now - tpFlingLastTick))) : std::min(32.f, std::max(1.f, frameDt));
            tpFlingLastTick = now;
            sm.target = std::min(MaxScroll(), std::max(0.f, sm.target - tpFlingVelocity * dt));
            tpFlingVelocity *= std::exp(-dt / 320.f);
            if (now - tpFlingStarted >= 2200 || std::fabs(tpFlingVelocity) < 0.012f)
                StopFling();
            return true;
        }
        void OnWheel(int delta, float, float y, bool horizontal) override
        {
            if (horizontal || delta == 0 || y < kHeaderH)
                return;
            StopFling();
            ScrollBy(-(float)delta * (kWheelPx / (float)WHEEL_DELTA));
        }
        void OnTouchpadScroll(float, float dy, float, float y) override
        {
            StopFling(); // a new finger movement takes control from the old coasting
            if (y >= kHeaderH)
                ScrollBy(-dy);
        }
        void OnTouchpadScrollEnd(float, float vy, float, float) override
        {
            StopFling();
            if (std::fabs(vy) < 0.03f) // a slow release just stops where the fingers left it
                return;
            tpFlingActive = true;
            tpFlingVelocity = std::min(1.6f, std::max(-1.6f, vy));
            tpFlingStarted = tpFlingLastTick = MonoMs();
            Kick();
        }
        int PointerPanAxisAt(float, float y) const override { return (y >= kHeaderH && MaxScroll() > 0.5f) ? 1 : 0; }
        void OnPointerPan(float, float dy, float, float) override
        {
            const ULONGLONG now = MonoMs();
            const float dtMs = panLastTick ? std::max(1.f, (float)(now - panLastTick)) : 16.f;
            panLastTick = now;
            panVelocity = 0.6f * panVelocity + 0.4f * (dy / dtMs);
            sm.Jump(std::min(MaxScroll(), std::max(0.f, sm.pos - dy)));
            Invalidate();
        }
        void OnPointerPanEnd() override
        {
            const bool fresh = panLastTick && MonoMs() - panLastTick < 90;
            const float fling = fresh ? -panVelocity * 260.f : 0.f;
            panLastTick = 0;
            panVelocity = 0.f;
            if (std::fabs(fling) >= 8.f)
                ScrollBy(fling);
        }
        float panVelocity = 0.f;
        ULONGLONG panLastTick = 0;

        // ---- painting -----------------------------------------------------------------------------------------------------
        // The part of r inside the scrolling viewport (so a card half under the header is not clickable there).
        bool Visible(D2D1_RECT_F &r) const
        {
            r.top = std::max(r.top, kHeaderH + 1.f);
            r.bottom = std::min(r.bottom, panelH);
            return r.bottom > r.top;
        }
        void DrawIcon(const std::wstring &id, const std::wstring &name, float x, float y, float size)
        {
            Icon &ic = IconFor(id);
            if (ID2D1Bitmap *b = BitmapOf(ic))
            {
                const D2D1_RECT_F dst = RF(x, y, size, size);
                rt->DrawBitmap(b, &dst, Clamp01(drawOpacity) * Clamp01(masterOpacity), D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                return;
            }
            Circle(x + size / 2, y + size / 2, size / 2, pal.accent);
            const std::wstring letter = name.empty() ? std::wstring(L"?") : std::wstring(1, (wchar_t)towupper(name[0]));
            Text(letter, RF(x, y, size, size), size * 0.55f, 600, pal.onAccent, 1, 1);
        }

        void Paint() override
        {
            StepScroll();
            // header
            Text(L"Notifications", RF(16, 0, 180, kHeaderH), 15.5f, 600, pal.text, 0, 1);
            bool anyVisible = false;
            for (const Group &g : groups)
                anyVisible |= !g.idx.empty();
            // Settings gear on the right margin, "Clear all" beside it; both vertically centred in the header.
            const float by = (kHeaderH - 32.f) / 2;
            FlatIcon(RF(kPanelW - 16 - 32, by, 32, 32), ID_NF_SETTINGS, 0, L"\uE713", 15.f);
            { // Do not disturb: the real Windows switch, highlighted while it is on
                const D2D1_RECT_F db = RF(kPanelW - 16 - 32 - 34, by, 32, 32);
                const float dh = HoverAmount(ID_NF_DND, 0);
                if (dndOn)
                    RoundFill(db, 6.f, Fade(pal.accent, 0.22f));
                else if (dh > 0.001f)
                    RoundFill(db, 6.f, Fade(pal.cardHover, dh));
                SilentBell(db, 15.f, dndOn ? pal.accent : pal.text);
                AddHit(db, ID_NF_DND, 0);
            }
            if (anyVisible)
                Btn(RF(kPanelW - 16 - 32 - 34 - 6 - 84, by, 84, 32), ID_NF_CLEARALL, 0, L"Clear all", 2, 12.5f);
            Line(0, kHeaderH + 0.5f, kPanelW, kHeaderH + 0.5f, pal.border, 1.f);

            if (!loaded)
                return; // the first read is still running: header only
            if (!available || groups.empty())
            {
                const float cy = kHeaderH + (panelH - kHeaderH) / 2 - 20.f;
                Text(L"\uEA8F", RF(0, cy - 44, kPanelW, 48), 34.f, 400, pal.sub, 1, 1, true);
                if (!available)
                {
                    Text(L"Can\u2019t read Windows notifications", RF(16, cy + 10, kPanelW - 32, 24), 14.f, 600, pal.text, 1, 1);
                    Text(L"WinKlok couldn\u2019t open the notification list on this PC.", RF(24, cy + 34, kPanelW - 48, 36), 12.f, 400, pal.sub, 1, 0, false, true);
                    Btn(RF(kPanelW / 2 - 100, cy + 80, 200, 34), ID_NF_OPENWIN, 0, L"Open Windows notifications", 0, 12.5f);
                }
                else
                {
                    Text(L"No new notifications", RF(16, cy + 10, kPanelW - 32, 24), 14.f, 400, pal.sub, 1, 1);
                    if (dndOn)
                        Text(L"Do not disturb is on", RF(16, cy + 36, kPanelW - 32, 20), 12.f, 400, pal.accent, 1, 1);
                }
                return;
            }

            rt->PushAxisAlignedClip(RF(0, kHeaderH + 1.f, kPanelW, panelH - kHeaderH - 1.f), D2D1_ANTIALIAS_MODE_ALIASED);
            const float off = kHeaderH + 1.f - std::round(sm.pos * Scale()) / Scale();
            if (leaveT0 && MonoMs() - leaveT0 >= (ULONGLONG)kLeaveMs)
                FinishLeave(); // the slide-out is over: really hide them and rebuild the rows
            if (dndOn)
            { // like the Windows notification centre: a note that Do not disturb is on
                const D2D1_RECT_F bn = RF(16, off + 8.f, 340, 44);
                RoundFill(bn, 8.f, pal.card);
                RoundStroke(bn, 8.f, pal.border, 1.f);
                SilentBell(RF(24, off + 8.f, 32, 44), 16.f, pal.accent);
                Text(L"Do not disturb is on", RF(62, off + 11.f, 285, 20), 13.f, 600, pal.text, 0, 1);
                Text(L"Priority apps only; the rest arrive here silently", RF(62, off + 29.f, 285, 16), 11.f, 400, pal.sub, 0, 1);
            }
            const float leaveT = leaving.empty() ? 0.f : Clamp01((float)(MonoMs() - leaveT0) / kLeaveMs);
            const float slideP = Clamp01(leaveT / 0.55f), foldP = EaseInOutCubic(Clamp01((leaveT - 0.45f) / 0.55f));
            const float baseOpacity = drawOpacity;
            float folded = 0.f; // height already given back by the rows that are leaving above
            for (const Row &r : rows)
            {
                const Group &g = groups[r.group];
                bool lv = false; // this row is on its way out
                if (!leaving.empty())
                {
                    if (r.kind == 1)
                        lv = Leaving(r.item);
                    else
                    {
                        lv = true; // a header / "show more" row leaves with its last notification
                        for (int i : g.idx)
                            lv = lv && Leaving(i);
                    }
                }
                const float y = r.y + off - folded;
                if (lv)
                    folded += (r.h + (r.kind == 0 ? 8.f : 6.f)) * foldP;
                if (y + r.h < kHeaderH || y > panelH)
                    continue;
                D2D1_MATRIX_3X2_F m0{};
                if (lv)
                { // slide to the right while fading
                    rt->GetTransform(&m0);
                    D2D1_MATRIX_3X2_F m = m0;
                    const float dx = EaseInCubic(slideP) * kPanelW * 0.5f;
                    m._31 += dx * m0._11;
                    m._32 += dx * m0._12;
                    rt->SetTransform(&m);
                    drawOpacity = baseOpacity * (1.f - slideP);
                }
                if (r.kind == 0)
                {
                    DrawIcon(g.aumid, g.name, 20.f, y + 7.f, 20.f);
                    Text(FitText(g.name, 12.5f, 600, 230.f), RF(48, y, 240, r.h), 12.5f, 600, pal.text, 0, 1);
                    D2D1_RECT_F b = RF(kPanelW - 16 - 30, y + 2, 30, 30);
                    const float hov = HoverAmount(ID_NF_GROUP_CLEAR, r.group);
                    if (hov > 0.001f)
                        RoundFill(b, 6.f, Fade(pal.cardHover, hov));
                    Text(L"\uE711", b, 11.f, 400, pal.sub, 1, 1, true);
                    if (!lv && Visible(b))
                        AddHit(b, ID_NF_GROUP_CLEAR, r.group);
                }
                else if (r.kind == 1)
                {
                    const wpn::Item &it = items[r.item];
                    D2D1_RECT_F card = RF(16, y, 340, r.h);
                    const float hov = HoverAmount(ID_NF_OPEN, r.item);
                    RoundFill(card, 8.f, Mix(pal.card, pal.cardHover, hov));
                    RoundStroke(card, 8.f, pal.border, 1.f);
                    D2D1_RECT_F hit = card;
                    if (!lv && Visible(hit))
                        AddHit(hit, ID_NF_OPEN, r.item);
                    Text(FitText(it.title.empty() ? g.name : it.title, 13.5f, 600, 226.f), RF(30, y + 12, 236, 20), 13.5f, 600, pal.text, 0, 1);
                    Text(RelTime(it.arrival), RF(card.right - 40 - 62, y + 12, 62, 20), 11.f, 400, pal.sub, 2, 1);
                    if (r.bodyLines)
                        Text(it.body, RF(30, y + 34, 312, 16.f * (float)r.bodyLines), 12.f, 400, pal.sub, 0, 0, false, true);
                    D2D1_RECT_F x = RF(card.right - 36, y + 8, 26, 26);
                    const float xh = HoverAmount(ID_NF_DISMISS, r.item);
                    if (xh > 0.001f)
                        RoundFill(x, 6.f, Fade(pal.cardHover, xh));
                    Text(L"\uE711", x, 10.5f, 400, pal.sub, 1, 1, true);
                    if (!lv && Visible(x))
                        AddHit(x, ID_NF_DISMISS, r.item);
                }
                else
                {
                    D2D1_RECT_F b = RF(16, y, 340, r.h);
                    const float hov = HoverAmount(ID_NF_GROUP_MORE, r.group);
                    if (hov > 0.001f)
                        RoundFill(b, 6.f, Fade(pal.cardHover, hov));
                    const size_t more = g.idx.size() - 3;
                    Text(g.expanded ? std::wstring(L"Show less") : L"Show " + std::to_wstring(more) + (more == 1 ? L" more notification" : L" more notifications"),
                         b, 12.f, 600, pal.accent, 1, 1);
                    if (!lv && Visible(b))
                        AddHit(b, ID_NF_GROUP_MORE, r.group);
                }
                if (lv)
                {
                    rt->SetTransform(&m0);
                    drawOpacity = baseOpacity;
                }
            }
            rt->PopAxisAlignedClip();
            if (MaxScroll() > 0.5f)
            { // quiet scroll thumb
                const float trackTop = kHeaderH + 8.f, trackH = panelH - trackTop - 8.f;
                const float thumbH = std::min(trackH, std::max(24.f, trackH * ViewH() / contentH));
                RoundFill(RF(kPanelW - 6.f, trackTop + (trackH - thumbH) * (sm.pos / MaxScroll()), 2.f, thumbH), 1.f, Fade(pal.sub, 0.8f));
            }
        }

        void OnClick(int id, int param, bool right) override
        {
            if (right)
                return;
            switch (id)
            {
            case ID_NF_CLEARALL:
            {
                std::vector<int> all;
                for (const Group &g : groups)
                    all.insert(all.end(), g.idx.begin(), g.idx.end());
                StartLeave(all); // they slide out, then they are hidden
                return;
            }
            case ID_NF_DND:
            { // flip the real Windows switch; the state shown is then the one Windows reports (re-read a moment later too)
                bool on = false;
                if (dnd::Get(on) && dnd::Set(!on))
                {
                    dndOn = !on; // (the next re-read shows what Windows really applies, e.g. when an automatic rule keeps it on)
                    BuildRows();
                }
                Invalidate();
                return;
            }
            case ID_NF_GROUP_CLEAR:
                if (param >= 0 && param < (int)groups.size())
                    StartLeave(groups[param].idx);
                return;
            case ID_NF_GROUP_MORE:
                if (param >= 0 && param < (int)groups.size())
                {
                    const std::wstring key = groups[param].aumid;
                    auto it = std::find(expandedIds.begin(), expandedIds.end(), key);
                    if (it == expandedIds.end())
                        expandedIds.push_back(key);
                    else
                        expandedIds.erase(it);
                }
                break;
            case ID_NF_DISMISS:
                if (param >= 0 && param < (int)items.size())
                    StartLeave({param});
                return;
            case ID_NF_OPEN:
                if (param >= 0 && param < (int)items.size())
                {
                    if (wpn::LaunchApp(items[param].aumid))
                    {
                        wpn::Hide(items[param]); // like Windows: opening a notification takes it off the list
                        BuildRows();
                        UpdateBadge();
                        Dismiss();
                        return;
                    }
                    // the app could not be started: the notification stays where it is
                }
                break;
            case ID_NF_SETTINGS:
                ShellExecuteW(nullptr, L"open", L"ms-settings:notifications", nullptr, nullptr, SW_SHOWNORMAL);
                Dismiss();
                return;
            case ID_NF_OPENWIN:
                Dismiss();
                tb::OpenWindowsNotifications();
                return;
            default:
                return;
            }
            BuildRows();
            UpdateBadge();
            Invalidate();
        }

        LRESULT HandleMessage(UINT msg, WPARAM wp, LPARAM lp) override
        {
            switch (msg)
            {
            case wpn::WM_NOTIF_READ:
                OnReadDone();
                return 0;
            case WM_TIMER:
                if (wp == TIMER_SCROLL_ANIM)
                {
                    if (IsWindowVisible(hwnd))
                        Invalidate();
                    else
                        StopFrames(hwnd, TIMER_SCROLL_ANIM);
                    return 0;
                }
                if (wp == TIMER_NOTIF_REFRESH)
                {
                    if (IsWindowVisible(hwnd) && panelAnimation != PanelAnimationState::Closing)
                    {
                        Reload(false);
                        RefreshDnd(); // it can also be switched from Windows itself
                        Invalidate(); // relative times
                    }
                    return 0;
                }
                if (wp == TIMER_DEACTIVATE_CHECK)
                {
                    KillTimer(hwnd, TIMER_DEACTIVATE_CHECK);
                    if (!IsOpen())
                        return 0;
                    if (g_clockTogglePendingUntil.load() > MonoMs())
                    {
                        SetTimer(hwnd, TIMER_DEACTIVATE_CHECK, 180, nullptr);
                        return 0;
                    }
                    g_clockTogglePendingUntil = 0;
                    HWND fg = GetForegroundWindow();
                    if (fg != hwnd && !IsFlyoutHwnd(fg))
                        Dismiss(); // the stack closes as a whole
                    return 0;
                }
                if (wp == TIMER_PANEL_ANIM)
                {
                    AdvancePanelAnimation();
                    return 0;
                }
                break;
            case WM_ACTIVATE:
                if (LOWORD(wp) != WA_INACTIVE)
                {
                    KillTimer(hwnd, TIMER_DEACTIVATE_CHECK);
                    if (stacked && IsWindowVisible(g_panelWnd.load())) // activation must not lift the card over the panel
                        SetWindowPos(hwnd, g_panelWnd.load(), 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                }
                else if (IsWindowVisible(hwnd))
                    SetTimer(hwnd, TIMER_DEACTIVATE_CHECK, 180, nullptr); // deferred, so the bell's toggle message wins
                return 0;
            case WM_MOUSEACTIVATE:
                return MA_ACTIVATE;
            case WM_COMMAND:
                if (LOWORD(wp) == IDCANCEL)
                {
                    Dismiss();
                    return 0;
                }
                break;
            case WM_SETTINGCHANGE: // theme, accent colour or the Transparency effects switch changed
                ApplyComposition();
                Invalidate();
                return 0;
            }
            return UiWindow::HandleMessage(msg, wp, lp);
        }
    };

    static NotifWindow *g_notif = nullptr;

    // Every few seconds, only in the bell's "When notified" mode (the one that needs the count): compares the database's file signature (cheap) and reads again on a change.
    static void NotifPoll()
    {
        static ULONGLONG last = 0;
        const ULONGLONG now = MonoMs();
        if (!g_notif || !g_notif->hwnd || td::g_set.showBell.load() != 2 || now - last < 3000)
            return;
        last = now;
        if (!g_notif->IsOpen())
            g_notif->Reload(false);
    }

    // Both windows get one common start time and one timer, so they slide in and out as a single unit.
    static void NotifSyncWithPanel()
    {
        if (!g_notif || !g_panel || g_panel->panelAnimation == FlyoutWindow::PanelAnimationState::Idle ||
            g_notif->panelAnimation == FlyoutWindow::PanelAnimationState::Idle)
            return;
        const ULONGLONG now = MonoMs();
        g_panel->panelAnimationStarted = now;
        g_notif->panelAnimationStarted = now;
        g_notif->syncFollower = true;
        StopFrames(g_notif->hwnd, TIMER_PANEL_ANIM);
    }
    // One timer tick. With a stacked card both windows are moved by a single batched call (one compositor frame) and
    // only then do the heavy end-of-slide steps run, so neither window ever waits for the other's re-render.
    static void StepStackedFlyouts(FlyoutWindow &panel)
    {
        const bool follower = g_notif && g_notif->syncFollower && g_notif->panelAnimation != FlyoutWindow::PanelAnimationState::Idle;
        if (follower)
            g_moveBatch = BeginDeferWindowPos(2); // NULL on failure: plain moves
        panel.AdvancePanelAnimation(false, follower);
        if (follower)
            g_notif->AdvancePanelAnimation(false, true);
        if (g_moveBatch)
        {
            EndDeferWindowPos(g_moveBatch);
            g_moveBatch = nullptr;
        }
        panel.FlushSlideClip(); // widen the visible part only after both windows have moved
        if (follower)
        {
            g_notif->FlushSlideClip();
            if (g_notif->SlideClamped() && g_notif->hwnd)
                UpdateWindow(g_notif->hwnd); // its width changed: repaint it in this same frame (the panel is painted by its own tick)
        }
        if (panel.finishPending)
            panel.FinishAnimation();
        if (follower && g_notif->finishPending)
            g_notif->FinishAnimation();
    }
    static void NotifOpenStacked(HMONITOR mon, const MONITORINFO &mi, int panelX, int panelY, int panelW, int bandTop, bool noAct)
    {
        if (!g_notif)
            return;
        g_notif->ShowAbove(mon, mi, panelX, panelY, panelW, bandTop, noAct, true);
        NotifSyncWithPanel(); // one start time for both ...
        if (g_panel)
            g_panel->ReleaseCloak(); // ... and both appear in the same instant, already on their way
        g_notif->ReleaseCloak();
    }
    static void NotifFollowStack(int panelX, int panelY, int panelW)
    {
        if (g_notif)
            g_notif->FollowStack(panelX, panelY, panelW);
    }
    static void NotifCloseStacked()
    {
        if (g_notif && g_notif->stacked && g_notif->IsOpen())
        {
            g_notif->Hide();
            NotifSyncWithPanel();
        }
    }
    static void NotifCloseStandalone()
    {
        if (g_notif && !g_notif->stacked && g_notif->IsOpen())
            g_notif->Hide();
    }

    // The taskbar bell. Separate-panel mode: the notification panel replaces the WinKlok panel. Stacked mode: the WinKlok
    // panel opens (if it is not open yet) with the notification panel above it, as in the native flyout.
    static void ToggleNotifications()
    {
        if (!g_notif || !g_panel)
            return;
        if (g_notif->IsOpen())
        {
            g_notif->Dismiss();
            return;
        }
        if (td::g_set.notifMode.load() == 0)
        {
            if (g_panel->IsOpen())
                g_panel->HidePanel();
            g_notif->ShowStandalone();
            return;
        }
        if (!g_panel->IsOpen())
        {
            g_panel->ShowPanel(false, true);
            return;
        }
        HMONITOR mon = MonitorFromWindow(g_panel->hwnd, MONITOR_DEFAULTTOPRIMARY);
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        if (mon && GetMonitorInfoW(mon, &mi))
        { // the panel was opened on its own (before the mode was switched): join it into a stack
            g_panel->stackMode = true;
            g_panel->collapsed = false;
            g_panel->stackK = 0.f;
            g_panel->InitTabAnim();
            g_panel->Invalidate();
            g_notif->ShowAbove(mon, mi, g_panel->panelAnimationX, g_panel->panelAnimationEndY, g_panel->panelAnimationWidth,
                               g_panel->panelWorkBottom, true);
        }
    }

    // ---------------------------------------------------------------------------------------------
    class AlertWindow : public UiWindow
    {
    public:
        td::RingEvent ev;
        bool missedList = false; // "you missed ..." popup: no sound, no snooze
        std::vector<td::MissedItem> items;
        float height = 124.f;
        static constexpr float W = 360.f, H = 124.f;
        int compMode = 0; // same material as the panel: 0 opaque, 1 simple transparency, 2 acrylic
        BYTE restingAlpha = 255;
        bool animateOnNextLayout = true;
        ULONGLONG appearStarted = 0;
        int appearX = 0, appearStartY = 0, appearEndY = 0, appearWidth = 0, appearHeight = 0;

        // Picks palette and material exactly like the panel (Windows transparency setting + Settings > Panel material).
        void ApplyMaterial()
        {
            const bool trans = TransparencyEffectsEnabled();
            const bool acrylic = trans && td::g_set.acrylic.load() != 0;
            compMode = acrylic ? 2 : trans ? 1
                                           : 0;
            grayText = compMode != 0;
            pal = LoadPalette(acrylic);
            if (alphaTarget != acrylic)
            {
                alphaTarget = acrylic;
                ReleaseTarget();
            }
            else if (rt)
                rt->SetTextAntialiasMode(grayText ? D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE : D2D1_TEXT_ANTIALIAS_MODE_DEFAULT);
            DwmStyle(hwnd, pal);
            restingAlpha = ConfigureComposition(hwnd, pal, compMode);
        }

        // The same sequence as PanelWindow::WarmUpMaterial (Simple, then Acrylic, on a window DWM is composing).
        void WarmUpMaterial()
        {
            alphaTarget = false;
            ReleaseTarget();
            restingAlpha = ConfigureComposition(hwnd, pal, 1);
            Render();
            DwmFlush();
            alphaTarget = true;
            ReleaseTarget();
            restingAlpha = ConfigureComposition(hwnd, pal, 2);
            Render();
            RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOERASE | RDW_ALLCHILDREN);
            DwmFlush();
            DwmFlush();
        }

        // Shows the popup. In acrylic mode the live backdrop only comes up correctly when the material is switched on
        // a window DWM is already composing, so the window is cloaked while that happens (as for the panel).
        void ShowWithMaterial(int x, int y, int w, int h)
        {
            bool cloaked = false;
            if (compMode == 2)
            {
                const BOOL on = TRUE; // DWMWA_CLOAK
                cloaked = SUCCEEDED(DwmSetWindowAttribute(hwnd, 13, &on, sizeof(on)));
            }
            SetWindowPos(hwnd, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
            if (compMode == 2)
            {
                WarmUpMaterial();
                restingAlpha = ConfigureComposition(hwnd, pal, compMode);
                Render();
                RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOERASE | RDW_ALLCHILDREN);
            }
            if (cloaked)
            {
                const BOOL off = FALSE;
                DwmSetWindowAttribute(hwnd, 13, &off, sizeof(off));
            }
        }

        static std::wstring When(long long whenWall)
        {
            SYSTEMTIME st = td::WallToLocal(whenWall), now{};
            GetLocalTime(&now);
            auto dayIndex = [](SYSTEMTIME t)
            {
                t.wHour = t.wMinute = t.wSecond = t.wMilliseconds = 0;
                FILETIME ft{};
                SystemTimeToFileTime(&t, &ft);
                ULARGE_INTEGER u;
                u.LowPart = ft.dwLowDateTime;
                u.HighPart = ft.dwHighDateTime;
                return (long long)(u.QuadPart / 864000000000ULL);
            };
            const long long diff = dayIndex(now) - dayIndex(st);
            std::wstring day = diff == 0   ? L"Today"
                               : diff == 1 ? L"Yesterday"
                                           : DateStr(st, st.wYear == now.wYear ? L"ddd, MMM d" : L"ddd, MMM d, yyyy");
            return day + L", " + td::FmtTimeOfDay(st.wHour, st.wMinute);
        }

        void PaintMissed()
        {
            const int n = (int)items.size();
            Text(L"While you were away", RF(20, 14, W - 40, 26), 16.5f, 600, pal.text, 0, 1);
            Text(n == 1 ? std::wstring(L"You missed 1 alarm or timer") : L"You missed " + std::to_wstring(n) + L" alarms and timers",
                 RF(20, 38, W - 40, 20), 12.5f, 400, pal.sub, 0, 1);
            float y = 66.f;
            const int shown = std::min(n, 5);
            for (int i = 0; i < shown; ++i)
            {
                const td::MissedItem &m = items[i];
                const D2D1_RECT_F row = RF(14, y, W - 28, 46);
                RoundFill(row, 8.f, pal.card);
                RoundStroke(row, 8.f, pal.border, 1.f);
                Circle(40, y + 23, 15, pal.accent);
                Text(m.isAlarm ? L"\uEA8F" : L"\uE916", RF(25, y + 8, 30, 30), 14.f, 400, pal.onAccent, 1, 1, true);
                Text(m.title, RF(64, y + 5, W - 96, 20), 13.5f, 600, pal.text, 0, 1);
                std::wstring sub = m.isAlarm ? L"Alarm  \u2022  " : L"Timer ended  \u2022  ";
                sub += When(m.whenWall);
                if (!m.isAlarm && m.totalMs > 0)
                    sub += L"  \u2022  " + td::FmtDuration(m.totalMs);
                if (m.count > 1)
                    sub += L"  \u2022  " + std::to_wstring(m.count) + L" times";
                Text(sub, RF(64, y + 24, W - 96, 18), 11.5f, 400, pal.sub, 0, 1);
                y += 52.f;
            }
            if (n > shown)
            {
                Text(L"+ " + std::to_wstring(n - shown) + L" more", RF(20, y - 2, W - 40, 20), 12.f, 400, pal.sub, 0, 1);
                y += 22.f;
            }
            Btn(RF(16, y + 6, W - 32, 34), ID_ALERT_DISMISS, 0, L"Dismiss", 1, 13.f);
        }

        void Paint() override
        {
            if (missedList)
            {
                PaintMissed();
                return;
            }
            Circle(42, 44, 22, pal.accent);
            Text(ev.isAlarm ? L"\uEA8F" : L"\uE916", RF(20, 22, 44, 44), 20.f, 400, pal.onAccent, 1, 1, true);
            Text(ev.title, RF(78, 16, W - 94, 28), 17.f, 600, pal.text, 0, 1);
            Text(ev.sub, RF(78, 44, W - 94, 22), 12.5f, 400, pal.sub, 0, 1);
            const float by = height - 46;
            if (ev.isAlarm)
            {
                const float bw = (W - 40) / 2;
                Btn(RF(16, by, bw, 34), ID_ALERT_SNOOZE, 0, L"Snooze " + std::to_wstring(ev.snoozeMin) + L" min", 0, 13.f);
                Btn(RF(24 + bw, by, bw, 34), ID_ALERT_DISMISS, 0, L"Dismiss", 1, 13.f);
            }
            else
            { // a finished timer: two quiet buttons to keep going, then Dismiss (same width and rhythm as the alarm popup)
                const float bw = (W - 40) / 2;
                Btn(RF(16, by - 42, bw, 34), ID_ALERT_ADD, 1, L"+1 min", 0, 13.f);
                Btn(RF(24 + bw, by - 42, bw, 34), ID_ALERT_ADD, 5, L"+5 min", 0, 13.f);
                Btn(RF(16, by, W - 32, 34), ID_ALERT_DISMISS, 0, L"Dismiss", 1, 13.f);
            }
        }

        void OnClick(int id, int, bool right) override;

        LRESULT HandleMessage(UINT msg, WPARAM wp, LPARAM lp) override
        {
            if (msg == WM_UI_CLOSEALERT)
            {
                DestroyWindow(hwnd);
                return 0;
            }
            if (msg == WM_TIMER && wp == TIMER_ALERT_ANIM)
            {
                const float t = Clamp01((float)(MonoMs() - appearStarted) / 220.f);
                const float eased = EaseOutCubic(t);
                const int y = appearStartY + (int)std::lround((appearEndY - appearStartY) * eased);
                // Over the live acrylic backdrop the popup only slides (no fade), like the panel.
                if (compMode != 2)
                    SetLayeredWindowAttributes(hwnd, 0, (BYTE)std::lround((float)restingAlpha * eased), LWA_ALPHA);
                SetWindowPos(hwnd, HWND_TOPMOST, appearX, t >= 1.f ? appearEndY : y, appearWidth, appearHeight,
                             SWP_NOACTIVATE | SWP_NOSENDCHANGING);
                if (t >= 1.f)
                {
                    StopFrames(hwnd, TIMER_ALERT_ANIM);
                    if (compMode != 2)
                        SetLayeredWindowAttributes(hwnd, 0, restingAlpha, LWA_ALPHA);
                }
                return 0;
            }
            if (msg == WM_MOUSEACTIVATE)
                return MA_NOACTIVATE;
            return UiWindow::HandleMessage(msg, wp, lp);
        }
    };

    static std::vector<AlertWindow *> g_alerts;

    static void SoundUpdate()
    {
        bool anyRinging = false;
        for (auto *a : g_alerts)
            anyRinging |= !a->missedList;
        if (!anyRinging)
        {
            if (snd::g_ringing)
            {
                snd::Stop();
                snd::g_ringing = false;
            }
        }
        else if (!snd::g_ringing)
        {
            AlertWindow *ringing = nullptr;
            for (auto *a : g_alerts)
                if (!a->missedList)
                    ringing = a;
            if (ringing)
            {
                snd::Play(ringing->ev.sound, true);
                snd::g_ringing = true;
            }
        }
    }

    // True only when a same-monitor taskbar currently sits above this alert in the
    // desktop z-order. This catches the late-taskbar case even when the alert's
    // rectangle did not change.
    static bool TaskbarAboveAlert(HMONITOR mon, HWND alert)
    {
        for (HWND w = GetTopWindow(nullptr); w; w = GetWindow(w, GW_HWNDNEXT))
        {
            if (w == alert)
                return false;
            if (tb::IsTaskbarWindow(w) && MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST) == mon)
                return true;
        }
        return false;
    }

    // moveOnly: the popups are already on screen; only their position is corrected (no animation, no DPI probing). It runs
    // from the tick while any popup exists: right after sign-in a missed-alarm popup can appear before the taskbar exists
    // (or before it has its final size), so the first layout may put it where the taskbar later arrives.
    static void LayoutAlerts(bool moveOnly = false)
    {
        POINT cur;
        GetCursorPos(&cur);
        HMONITOR mon = MonitorFromPoint(cur, MONITOR_DEFAULTTOPRIMARY);
        if (moveOnly)
        {
            HWND first = nullptr;
            for (AlertWindow *a : g_alerts)
                if (a->hwnd)
                {
                    first = a->hwnd;
                    break;
                }
            if (!first)
                return;
            mon = MonitorFromWindow(first, MONITOR_DEFAULTTONEAREST); // stay on the monitor the popups are on
        }
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        GetMonitorInfoW(mon, &mi);
        for (size_t i = 0; i < g_alerts.size(); ++i)
        {
            AlertWindow *a = g_alerts[i];
            if (!a->hwnd)
                continue;
            if (moveOnly && !IsWindowVisible(a->hwnd))
                continue; // not shown yet
            if (!moveOnly)
            {
                SetWindowPos(a->hwnd, nullptr, mi.rcWork.left + 20, mi.rcWork.top + 20, 50, 50,
                             SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW | SWP_NOSENDCHANGING);
                UINT nd = GetDpiForWindow(a->hwnd);
                if (nd && nd != a->dpi)
                {
                    a->dpi = nd;
                    a->ReleaseTarget();
                }
            }
            const float s = a->Scale();
            const int w = (int)(AlertWindow::W * s), h = (int)(a->height * s), gap = (int)(8 * s), margin = (int)(12 * s);
            const int x = mi.rcWork.right - w - margin;
            int below = 0; // total height of the alerts stacked beneath this one
            for (size_t j = 0; j < i; ++j)
                below += (int)(g_alerts[j]->height * s) + gap;
            int y = TaskbarBandTop(mon, mi, s) - margin - h - below; // above the taskbar, even an auto-hidden one
            if (y < mi.rcWork.top)
                y = mi.rcWork.top;
            if (moveOnly)
            {
                RECT cr{};
                const bool haveRect = GetWindowRect(a->hwnd, &cr) != FALSE;
                const bool geometryChanged = !haveRect || cr.left != x || cr.top != y ||
                                             cr.right - cr.left != w || cr.bottom - cr.top != h;
                const bool entering = a->animateOnNextLayout || MonoMs() - a->appearStarted < 400;
                if (TaskbarAboveAlert(mon, a->hwnd))
                {
                    // Raise without disturbing an entrance animation.
                    SetWindowPos(a->hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOSENDCHANGING);
                }
                else if (!entering && geometryChanged)
                {
                    SetWindowPos(a->hwnd, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE | SWP_NOSENDCHANGING);
                }
                continue;
            }
            if (a->animateOnNextLayout)
            {
                a->animateOnNextLayout = false;
                a->appearStarted = MonoMs();
                a->appearX = x;
                a->appearEndY = y;
                a->appearStartY = y + (int)std::lround(10.f * s);
                a->appearWidth = w;
                a->appearHeight = h;
                if (a->compMode != 2)
                    SetLayeredWindowAttributes(a->hwnd, 0, 0, LWA_ALPHA);
                a->ShowWithMaterial(x, a->appearStartY, w, h);
                StartFrames(a->hwnd, TIMER_ALERT_ANIM);
            }
            else
            {
                StopFrames(a->hwnd, TIMER_ALERT_ANIM);
                if (a->compMode != 2)
                    SetLayeredWindowAttributes(a->hwnd, 0, a->restingAlpha, LWA_ALPHA);
                SetWindowPos(a->hwnd, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
            }
            a->Invalidate();
        }
    }

    void AlertWindow::OnClick(int id, int param, bool right)
    {
        if (right)
            return;
        if (id == ID_ALERT_DISMISS)
        {
            if (ev.isAlarm && !missedList)
                td::g_eng.AlarmDismiss(ev.id);
        }
        else if (id == ID_ALERT_SNOOZE)
        {
            td::g_eng.AlarmSnooze(ev.id);
        }
        else if (id == ID_ALERT_ADD)
        { // the finished timer runs again for 1 or 5 minutes
            td::g_eng.TimerStart(ev.name, (long long)param * 60000LL);
            tb::PostRefreshAll();
        }
        else
            return;
        g_alerts.erase(std::remove(g_alerts.begin(), g_alerts.end(), this), g_alerts.end());
        SoundUpdate();
        LayoutAlerts();
        PostMessageW(hwnd, WM_UI_CLOSEALERT, 0, 0);
    }

    void PanelWindow::KeepAlertsPlaced()
    {
        if (!g_alerts.empty())
            LayoutAlerts(true);
    }
    void PanelWindow::AddAlertFor(const td::RingEvent &e)
    {
        if (g_alerts.size() >= 8)
            return;
        auto *a = new AlertWindow();
        a->ev = e;
        if (!e.isAlarm)
            a->height = 124.f + 42.f; // room for the +1 / +5 minute row
        HWND h = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED, kUiClass, L"WinKlok alert",
                                 WS_POPUP, 0, 0, 100, 100, nullptr, nullptr, ModInst(), a);
        if (!h)
        {
            delete a;
            return;
        }
        a->ownedByWindow = true;
        a->dpi = GetDpiForWindow(h);
        if (!a->dpi)
            a->dpi = 96;
        a->ApplyMaterial();
        g_alerts.push_back(a);
        StopPreviewSound(); // an alert always wins over an alarm-editor preview
        snd::g_ringing = false;
        LayoutAlerts();
        SoundUpdate();
    }

    void PanelWindow::AddMissedAlert(const std::vector<td::MissedItem> &missed)
    {
        if (missed.empty() || g_alerts.size() >= 8)
            return;
        auto *a = new AlertWindow();
        a->missedList = true;
        a->items = missed;
        const int shown = (int)std::min<size_t>(missed.size(), 5);
        a->height = 66.f + 52.f * shown + (missed.size() > 5 ? 22.f : 0.f) + 52.f;
        HWND h = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED, kUiClass, L"WinKlok missed", WS_POPUP, 0, 0,
                                 100, 100, nullptr, nullptr, ModInst(), a);
        if (!h)
        {
            delete a;
            return;
        }
        a->ownedByWindow = true;
        a->dpi = GetDpiForWindow(h);
        if (!a->dpi)
            a->dpi = 96;
        a->ApplyMaterial();
        g_alerts.push_back(a);
        LayoutAlerts(); // silent: no SoundUpdate for a missed-items popup
    }

    // ---------------------------------------------------------------------------------------------
    //  thread
    // ---------------------------------------------------------------------------------------------
    static bool g_uiOk = false;

    static bool InitFactories()
    {
        if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory), nullptr, (void **)&g_d2d)))
            return false;
        if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), (IUnknown **)&g_dw)))
            return false;
        g_uiFont = FontExists(L"Segoe UI Variable Text") ? L"Segoe UI Variable Text" : L"Segoe UI";
        rich::g_monoFont = FontExists(L"Cascadia Mono") ? L"Cascadia Mono" : L"Consolas";
        rich::g_mathFont = FontExists(L"Cambria Math") ? L"Cambria Math" : L"Segoe UI Symbol";
        g_iconFont = FontExists(L"Segoe Fluent Icons") ? L"Segoe Fluent Icons" : L"Segoe MDL2 Assets";
        return true;
    }

    static DWORD WINAPI UiThreadProc(LPVOID evt)
    {
        const HRESULT coInitResult = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        const bool comInitialized = SUCCEEDED(coInitResult);
        wpn::CleanupLeftovers(); // a database copy left by a crashed session is removed before anything is read
        bool ok = comInitialized && InitFactories() && RegisterUiClass();
        if (ok)
        {
            g_panel = new PanelWindow();
            ok = g_panel->Create();
            if (!ok)
            {
                if (g_panel->hwnd)
                    DestroyWindow(g_panel->hwnd); // a half-built panel (an EDIT failed to create) must not stay alive with dangling user data
                delete g_panel;
                g_panel = nullptr;
            }
        }
        if (ok)
        {
            g_panelWnd = g_panel->hwnd;
            SetTimer(g_panel->hwnd, TIMER_TICK, 100, nullptr);
            g_notif = new NotifWindow(); // optional: without it the bell simply does nothing
            if (g_notif->Create())
                g_notifWnd = g_notif->hwnd;
            else
            {
                delete g_notif;
                g_notif = nullptr;
            }
        }
        g_uiOk = ok;
        SetEvent((HANDLE)evt);
        if (ok)
        {
            MSG msg;
            while (GetMessageW(&msg, nullptr, 0, 0) > 0)
            {
                HWND ph = g_panel->hwnd;
                if (ph && (msg.hwnd == ph || IsChild(ph, msg.hwnd)))
                {
                    // Ctrl+A selects all in any panel text field (plain EDIT controls do not do this themselves).
                    if (msg.message == WM_KEYDOWN && msg.wParam == 'A' && (GetKeyState(VK_CONTROL) & 0x8000))
                    {
                        wchar_t cls[16] = {};
                        GetClassNameW(msg.hwnd, cls, 16);
                        if (!_wcsicmp(cls, L"Edit"))
                        {
                            SendMessageW(msg.hwnd, EM_SETSEL, 0, -1);
                            continue;
                        }
                    }
                    if (IsDialogMessageW(ph, &msg))
                        continue;
                }
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
        // teardown
        g_panelWnd = nullptr;
        g_notifWnd = nullptr;
        wpn::Shutdown(); // the notification reader is cancelled and joined before anything it uses goes away
        if (g_panel && g_panel->hwnd)
            g_panel->FlushNote();
        RemoveWheelHook();
        std::vector<AlertWindow *> alerts = g_alerts;
        g_alerts.clear();
        for (auto *a : alerts)
            if (a->hwnd)
                DestroyWindow(a->hwnd);
        snd::Stop();
        snd::g_ringing = false;
        snd::g_waves.clear();
        if (g_notif)
        {
            if (g_notif->hwnd)
                DestroyWindow(g_notif->hwnd);
            delete g_notif;
            g_notif = nullptr;
        }
        wpn::Release();
        fclk::Shutdown();
        if (g_panel)
        {
            if (g_panel->hwnd)
                DestroyWindow(g_panel->hwnd);
            delete g_panel;
            g_panel = nullptr;
        }
        rich::Release();
        ReleaseFormats();
        ReleaseRingGeo();
        if (g_dw)
        {
            g_dw->Release();
            g_dw = nullptr;
        }
        if (g_d2d)
        {
            g_d2d->Release();
            g_d2d = nullptr;
        }
        if (g_uiClassRegistered)
        {
            UnregisterClassW(kUiClass, ModInst());
            g_uiClassRegistered = false;
        }
        if (comInitialized)
            CoUninitialize();
        return 0;
    }

    bool Start()
    {
        HANDLE evt = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!evt)
            return false;
        g_syncStop = CreateEventW(nullptr, TRUE, FALSE, nullptr); // created before any thread that uses it
        g_thread = CreateThread(nullptr, 0, UiThreadProc, evt, 0, &g_threadId);
        if (!g_thread)
        {
            CloseHandle(evt);
            if (g_syncStop)
                CloseHandle(g_syncStop);
            g_syncStop = nullptr;
            return false;
        }
        // The UI thread always signals once its start-up has finished (successfully or not). Never give up
        // early: returning while it still runs would let the module be unloaded under it.
        WaitForSingleObject(evt, INFINITE);
        CloseHandle(evt);
        if (!g_uiOk)
        {
            WaitForSingleObject(g_thread, INFINITE); // join before reporting failure
            CloseHandle(g_thread);
            g_thread = nullptr;
            if (g_syncStop)
                CloseHandle(g_syncStop);
            g_syncStop = nullptr;
            return false;
        }
        return true;
    }

    void Stop()
    {
        if (!g_thread)
            return;
        if (g_syncStop)
            SetEvent(g_syncStop); // interrupt the sync worker first; it winds down while the UI thread stops
        HWND h = g_panelWnd.load();
        if (h)
            PostMessageW(h, WM_UI_QUIT, 0, 0);
        else
            PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        // No timeouts: when Wh_ModUninit returns, no thread of this module may still be running.
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
        if (g_syncThread)
        {
            WaitForSingleObject(g_syncThread, INFINITE);
            CloseHandle(g_syncThread);
            g_syncThread = nullptr;
        }
        if (g_syncStop)
        {
            CloseHandle(g_syncStop);
            g_syncStop = nullptr;
        }
    }

    void NotifyTaskbarClockPress() { g_clockTogglePendingUntil = MonoMs() + 700; }

    void RequestToggleNotifications()
    {
        HWND h = g_panelWnd.load();
        if (h)
            PostMessageW(h, WM_UI_TOGGLE_NOTIF, 0, 0);
        else
            g_clockTogglePendingUntil = 0;
    }

    void RequestTogglePanel(bool noActivate)
    {
        HWND h = g_panelWnd.load();
        if (h)
            PostMessageW(h, WM_UI_TOGGLE, noActivate ? 1 : 0, 0);
        else
            g_clockTogglePendingUntil = 0;
    }

} // namespace ui

// ============================================================================
//  WINDHAWK ENTRY POINTS
// ============================================================================
static HANDLE g_initThread = nullptr, g_initStop = nullptr;

// Only the explorer.exe that owns the desktop (the one with the taskbar) runs alarms and the panel. The shell window
// may not exist yet while Explorer starts, so wait for it here instead of in Wh_ModInit.
static DWORD WINAPI InitThreadProc(LPVOID)
{
    HWND shell = nullptr;
    while (!(shell = GetShellWindow()))
        if (WaitForSingleObject(g_initStop, 200) == WAIT_OBJECT_0)
            return 0;
    DWORD pid = 0;
    GetWindowThreadProcessId(shell, &pid);
    if (pid != GetCurrentProcessId() || g_shuttingDown.load())
        return 0;     // another explorer.exe (folder windows, "Show in folder"): stay idle
    td::g_eng.Load(); // before the UI starts: Load may queue the missed-alarm popup
    try
    {
        cal::Init(); // calendar data and the Google sync worker
    }
    catch (...)
    { // for example out of memory while reading a very large calendar file: the rest of the mod still starts
        Wh_Log(L"calendar start-up failed");
    }
    if (!ui::Start())
        Wh_Log(L"could not start the UI thread");
    return 0;
}

BOOL Wh_ModInit()
{
    td::g_set.Load(); // read-only, safe in every process
    if (!tb::InstallHooks())
    {
        Wh_Log(L"could not install hooks");
        return FALSE;
    }
    g_initStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_initThread = g_initStop ? CreateThread(nullptr, 0, InitThreadProc, nullptr, 0, nullptr) : nullptr;
    if (!g_initThread)
    {
        Wh_Log(L"could not start the init thread");
        if (g_initStop)
            CloseHandle(g_initStop);
        g_initStop = nullptr;
        g_shuttingDown = true;
        tb::CleanupAll();
        return FALSE;
    }
    Wh_Log(L"Initialised");
    return TRUE;
}

void Wh_ModBeforeUninit()
{
    g_shuttingDown = true;
    tb::CleanupAll();
}

void Wh_ModUninit()
{
    if (g_initStop)
        SetEvent(g_initStop);
    if (g_initThread)
    { // join first: it may still be inside ui::Start
        WaitForSingleObject(g_initThread, INFINITE);
        CloseHandle(g_initThread);
        g_initThread = nullptr;
    }
    ui::Stop();      // returns at once when the UI never started
    cal::Shutdown(); // aborts and joins every calendar thread (idempotent)
    if (g_initStop)
    {
        CloseHandle(g_initStop);
        g_initStop = nullptr;
    }
}

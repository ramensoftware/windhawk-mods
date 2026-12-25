// ==WindhawkMod==
// @id              classic-clock-calendar
// @name            Classic Clock and Calendar
// @name:pl         Klasyczny zegar i kalendarz
// @description     Browse months, copy dates and count days from the Windows 11 clock or a shortcut
// @description:pl  Przeglądaj miesiące, kopiuj daty i licz dni z zegara Windows 11 lub skrótem klawiaturowym
// @version         1.3.1
// @author          WilluxOne
// @github          https://github.com/WilluxOne
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lgdi32 -lole32 -loleaut32 -lversion -ladvapi32 -lmsimg32 -lshell32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Classic Clock and Calendar

Open a calendar from the standard Windows 11 x64 taskbar clock or a global shortcut.
Click the month to choose a month, then the year to browse decades. Click **Today** to return.

- Click a day and Shift-click another to count days. The distance excludes the first day.
  The inclusive and Mon–Fri counts include both ends. Holidays are not deducted.
- Right-click a day for copy formats, or press Ctrl+C for your preferred format.
- Use the arrows, wheel or Page Up/Down. Hold Shift to extend a selection across months.
  Backspace or Ctrl+Up zooms out, Enter or Ctrl+Down zooms in. Home returns to today, Esc closes.
- Select digital, analog, combined or calendar-only mode. Choose Monday, Sunday or the Windows
  first day. Optional ISO numbers refer to the Thursday in each row.

## Activation and compatibility

Choose left click, Shift-click, reverse Shift behavior, middle click or shortcut only.
A shortcut can also accompany mouse activation. Use an unused combination like Ctrl+Alt+K.
In shortcut-only mode, leaving the shortcut blank selects Ctrl+Alt+K. A conflict triggers a warning sound and a log entry. Choose a free shortcut in Settings.
Windows handles Win+N, Win+Alt+D and activation of the taskbar clock via the keyboard.

Mouse modes use Windows symbols to listen to the XAML clock itself. An existing clock
may need a layout update. Until it is attached, Windows handles the click. Shortcut-only
mode skips clock hooks and symbol lookup. Disable other clock click handlers in mouse modes.

Unlike [WinKlok](https://windhawk.net/mods/winklok), this date picker leaves the Windows
bell and notifications in place and does not read the notification database.
[Legacy Clock Flyout](https://windhawk.net/mods/legacy-clock-flyout) and
[Win32 Tray Clock Experience](https://windhawk.net/mods/win32-tray-clock-experience)
use the legacy taskbar. This panel runs on the standard Windows 11 taskbar.

Below 100% opacity the panel blurs a single sample of the area underneath in memory.
Solid background, high contrast or 100% opacity disables sampling.

### Default layout in Windows 11 Explorer

![Dark calendar](https://raw.githubusercontent.com/WilluxOne/Windhawk-Extensions/a8a6fc9940c3cb153859e32f1034262041a58a3b/images/1.3.0/en-dark-calendar.png)

![Light calendar](https://raw.githubusercontent.com/WilluxOne/Windhawk-Extensions/a8a6fc9940c3cb153859e32f1034262041a58a3b/images/1.3.0/en-light-calendar.png)

## Polski

Otwórz kalendarz z zegara na standardowym pasku Windows 11 x64 lub skrótem klawiaturowym.
Kliknij nazwę miesiąca, a potem rok, aby przejść do widoku dekady. **Dzisiaj** przywraca bieżącą datę.

- Kliknij dzień i z wciśniętym Shift wybierz drugą datę. Odstęp pomija pierwszy dzień.
  Liczniki „Łącznie” i „Pn–Pt” obejmują oba końce zakresu. Święta nie są odejmowane.
- Prawy przycisk na dniu otwiera menu formatów. Ctrl+C kopiuje datę w wybranym formacie.
- Użyj strzałek, kółka lub Page Up/Down. Przytrzymaj Shift, aby rozszerzać zakres między miesiącami.
  Backspace lub Ctrl+↑ pokazuje szerszy widok, Enter lub Ctrl+↓ wraca do szczegółów.
  Home przywraca dzisiaj, Esc zamyka panel.
- Wybierz zegar cyfrowy, analogowy, oba lub sam kalendarz. Początek tygodnia można ustawić
  na poniedziałek, niedzielę lub zgodnie z regionem Windows. Numer ISO dotyczy czwartku w wierszu.

### Otwieranie i zgodność

Wybierz lewy przycisk, Shift z kliknięciem, odwrotne działanie Shift, środkowy przycisk lub
sam skrót. Skrót może też działać razem z myszą. Wybierz wolną kombinację, np. Ctrl+Alt+K.
W trybie samego skrótu puste pole oznacza Ctrl+Alt+K. Przy konflikcie usłyszysz sygnał ostrzegawczy, a w dzienniku pojawi się wpis. Wybierz wolny skrót w ustawieniach.
Win+N, Win+Alt+D i otwieranie zegara klawiaturą pozostają w gestii Windows.

Tryby myszy korzystają z symboli Windows, aby obsłużyć zdarzenia elementu zegara XAML.
Istniejący zegar może wymagać odświeżenia układu. Do tego czasu kliknięcia obsługuje Windows.
Tryb samego skrótu pomija wyszukiwanie symboli i obsługę zegara. W trybach myszy wyłącz
inne moduły przechwytujące kliknięcie zegara.

WinKlok ma własny panel powiadomień. Ten kalendarz zachowuje dzwonek i powiadomienia Windows,
nie czyta ich bazy i działa na standardowym pasku Windows 11. Legacy Clock Flyout i Win32 Tray
Clock Experience wymagają starszego paska.

Przy kryciu poniżej 100% panel jednorazowo pobiera i rozmywa w pamięci fragment ekranu pod nim.
Jednolite tło, wysoki kontrast lub krycie 100% wyłączają pobieranie obrazu.
### Domyślny układ w Eksploratorze Windows 11

![Ciemny kalendarz](https://raw.githubusercontent.com/WilluxOne/Windhawk-Extensions/a8a6fc9940c3cb153859e32f1034262041a58a3b/images/1.3.0/pl-dark-calendar.png)

![Jasny kalendarz](https://raw.githubusercontent.com/WilluxOne/Windhawk-Extensions/a8a6fc9940c3cb153859e32f1034262041a58a3b/images/1.3.0/pl-light-calendar.png)

Zobacz też [oba zegary i tygodnie ISO](https://raw.githubusercontent.com/WilluxOne/Windhawk-Extensions/a8a6fc9940c3cb153859e32f1034262041a58a3b/images/1.3.0/pl-dark-calendar-explorer.png) · [zakres dat](https://raw.githubusercontent.com/WilluxOne/Windhawk-Extensions/a8a6fc9940c3cb153859e32f1034262041a58a3b/images/1.3.0/pl-calendar-range.png)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- language: auto
  $name: "Language"
  $name:pl: "Język"
  $description: "Automatic uses regional dates and weekday names. Commands are Polish on Polish Windows and English elsewhere."
  $description:pl: "Tryb automatyczny stosuje regionalne daty i nazwy dni. Polecenia są polskie w polskim systemie i angielskie w pozostałych."
  $options:
  - auto: "Windows language"
  - en: "English"
  - pl: "Polish"
  $options:pl:
  - auto: "Język systemu Windows"
  - en: "Angielski"
  - pl: "Polski"
- theme: auto
  $name: "Calendar theme"
  $name:pl: "Motyw kalendarza"
  $description: "Follow the taskbar or choose a fixed theme. Set the background to auto to see theme changes."
  $description:pl: "Dopasuj wygląd do paska zadań lub wybierz stały motyw. Aby widzieć zmiany motywu, ustaw kolor tła na auto."
  $options:
  - auto: "Match the taskbar"
  - light: "Light"
  - dark: "Dark"
  $options:pl:
  - auto: "Jak na pasku zadań"
  - light: "Jasny"
  - dark: "Ciemny"
- format: auto
  $name: "Time format"
  $name:pl: "Format godziny"
  $description: "Use your Windows regional settings or select a clock format."
  $description:pl: "Użyj ustawień regionalnych systemu Windows lub wybierz format zegara."
  $options:
  - auto: "Windows setting"
  - h12: "12-hour (1:45 PM)"
  - h24: "24-hour (13:45)"
  $options:pl:
  - auto: "Jak w systemie Windows"
  - h12: "12-godzinny (1:45 PM)"
  - h24: "24-godzinny (13:45)"
- seconds: true
  $name: "Show seconds"
  $name:pl: "Pokaż sekundy"
  $description: "Display seconds in the calendar panel clock."
  $description:pl: "Dodaje sekundy do godziny w panelu kalendarza."
- fontSize: 15
  $name: "Text size"
  $name:pl: "Rozmiar tekstu"
  $description: "Enter a value from 12 to 18. The default is 15. The clock scales with the text."
  $description:pl: "Wpisz wartość od 12 do 18. Domyślnie 15. Rozmiar zegara zmienia się razem z tekstem."
- opacity: 74
  $name: "Background opacity (%)"
  $name:pl: "Krycie tła (%)"
  $description: "Choose 70–100. Below 100 the panel blurs the area behind it in memory when opened. At 100 the background is solid and no screen area is captured."
  $description:pl: "Wpisz od 70 do 100. Przy niższym kryciu panel po otwarciu rozmywa w pamięci fragment ekranu pod nim. Przy 100 tło jest jednolite, a obraz ekranu nie jest pobierany."
- accent: auto
  $name: "Accent color"
  $name:pl: "Kolor akcentu"
  $description: "Use auto or a color such as #0078D7 for the date, selected day and notification link."
  $description:pl: "Wpisz auto lub kod koloru, np. #0078D7. Zmienia kolor daty, zaznaczenia dnia i odnośnika do powiadomień."
- background: auto
  $name: "Background color"
  $name:pl: "Kolor tła"
  $description: "Use auto for the current theme or enter a color such as #202020. Text contrast adjusts automatically."
  $description:pl: "Wpisz auto, aby użyć koloru motywu, lub podaj kod, np. #202020. Kolor tekstu dopasuje się do tła."
- activation: classic
  $name: "Open the calendar"
  $name:pl: "Otwieranie kalendarza"
  $description: "The native Windows panel remains available with Win+N. Shortcut only skips XAML clock hooks."
  $description:pl: "Win+N otwiera panel Windows. Tryb samego skrótu pomija obsługę zegara XAML."
  $options:
  - classic: "Left click"
  - shift: "Shift + left click"
  - reverse: "Left click, Shift opens Windows"
  - middle: "Middle click"
  - shortcut: "Shortcut only"
  $options:pl:
  - classic: "Lewy przycisk"
  - shift: "Shift + lewy przycisk"
  - reverse: "Lewy przycisk, Shift otwiera panel Windows"
  - middle: "Środkowy przycisk"
  - shortcut: "Tylko skrót klawiaturowy"
- shortcut: ""
  $name: "Keyboard shortcut"
  $name:pl: "Skrót klawiaturowy"
  $description: "For example Ctrl+Alt+K. Use Ctrl, Alt, Shift or Win with A–Z, 0–9 or F1–F11. Empty disables it except in shortcut-only mode (Ctrl+Alt+K)."
  $description:pl: "Np. Ctrl+Alt+K. Łącz Ctrl, Alt, Shift lub Win z A–Z, 0–9 lub F1–F11. Puste pole wyłącza skrót, a w trybie samego skrótu ustawia Ctrl+Alt+K."
- clock: digital
  $name: "Clock display"
  $name:pl: "Widok zegara"
  $description: "Choose the header above the calendar."
  $description:pl: "Wybierz wygląd nagłówka nad kalendarzem."
  $options:
  - digital: "Digital"
  - analog: "Analog"
  - both: "Analog and digital"
  - none: "Calendar only"
  $options:pl:
  - digital: "Cyfrowy"
  - analog: "Analogowy"
  - both: "Analogowy i cyfrowy"
  - none: "Sam kalendarz"
- firstDay: monday
  $name: "First day of the week"
  $name:pl: "Pierwszy dzień tygodnia"
  $description: "ISO numbers refer to the Thursday of each row."
  $description:pl: "Numer tygodnia ISO odpowiada czwartkowi w danym wierszu."
  $options:
  - monday: "Monday"
  - sunday: "Sunday"
  - system: "Windows region"
  $options:pl:
  - monday: "Poniedziałek"
  - sunday: "Niedziela"
  - system: "Region Windows"
- weeks: false
  $name: "Show ISO week numbers"
  $name:pl: "Pokaż numery tygodni ISO"
  $description: "Show a week column on the left."
  $description:pl: "Dodaje kolumnę z numerem tygodnia po lewej."
- copyFormat: local
  $name: "Ctrl+C date format"
  $name:pl: "Format daty dla Ctrl+C"
  $description: "Right-click any day for all formats."
  $description:pl: "Kliknij dzień prawym przyciskiem, aby wybrać dowolny format."
  $options:
  - local: "Windows short date"
  - iso: "ISO 8601 (2026-12-25)"
  - dot: "25.12.2026"
  - long: "Long date"
  - weekday: "Long date with weekday"
  - slash: "25/12/2026"
  - custom: "Custom"
  $options:pl:
  - local: "Krótka data Windows"
  - iso: "ISO 8601 (2026-12-25)"
  - dot: "25.12.2026"
  - long: "Pełna data"
  - weekday: "Pełna data z dniem tygodnia"
  - slash: "25/12/2026"
  - custom: "Własny"
- customFormat: "yyyy-MM-dd"
  $name: "Custom date pattern"
  $name:pl: "Własny format daty"
  $description: "Windows date pattern, e.g. ddd, dd.MM.yyyy. Max 64 characters."
  $description:pl: "Format daty Windows, np. ddd, dd.MM.yyyy. Maksymalnie 64 znaki."
- solid: false
  $name: "Solid background"
  $name:pl: "Jednolite tło"
  $description: "Disable screen sampling regardless of opacity. High contrast always uses Windows colors and solid fill."
  $description:pl: "Wyłącz pobieranie obrazu niezależnie od krycia. Wysoki kontrast zawsze wymusza kolory systemu i jednolite tło."
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windowsx.h>
#include <shellapi.h>
#undef GetCurrentTime
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <vector>
#include <mutex>
#include <chrono>
#include <atomic>
#include <algorithm>
#include <string>
#include <cmath>
#include <optional>
#include <memory>

namespace {
using namespace std::chrono;
constexpr wchar_t panelClass[] = L"WilluxOne.ClassicClockCalendar";
constexpr int width = 362, height = 490;
enum class Trigger { Classic, Shift, Reverse, Middle, Shortcut };
enum class Face { Digital, Analog, Both, None };
enum class View { Days, Months, Years };
enum Format { Local, Iso, Dot, LongDate, WithWeekday, Slash, Custom, Count };
struct Preferences {
    bool pl{}, regional{}, seconds = true, twelve{}, autoTime{}, weeks{}, solid{};
    int theme{}, size = 15, opacity = 74, firstDay{}, copyFormat{};
    bool systemWeek{};
    Trigger trigger{};
    Face face{};
    std::wstring shortcut, custom;
    COLORREF background = CLR_INVALID, accent = CLR_INVALID;
} prefs;
bool highContrast{};
COLORREF blue, white, muted, background, hot, separator, active, activeText;
COLORREF parseColor(const std::wstring& value) {
    if (value.size() != 7 || value[0] != L'#')
        return CLR_INVALID;
    if (value.find_first_not_of(L"0123456789abcdefABCDEF", 1) != std::wstring::npos)
        return CLR_INVALID;
    auto c = wcstoul(value.c_str() + 1, nullptr, 16);
    return RGB(c >> 16, (c >> 8) & 255, c & 255);
}
std::wstring setting(PCWSTR key) {
    auto value = WindhawkUtils::StringSetting::make(key);
    return value.get();
}
void loadPreferences() {
    prefs = {};
    auto lang = setting(L"language");
    prefs.pl = lang == L"pl" ||
               (lang == L"auto" && PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_POLISH);
    prefs.regional = lang == L"auto";
    auto action = setting(L"activation");
    prefs.trigger = action == L"shift" ? Trigger::Shift : action == L"reverse" ? Trigger::Reverse :
                    action == L"middle" ? Trigger::Middle : action == L"shortcut" ? Trigger::Shortcut :
                    Trigger::Classic;
    prefs.shortcut = setting(L"shortcut");
    if (prefs.shortcut.empty() && prefs.trigger == Trigger::Shortcut)
        prefs.shortcut = L"Ctrl+Alt+K";
    auto face = setting(L"clock");
    prefs.face = face == L"analog" ? Face::Analog : face == L"both" ? Face::Both :
                 face == L"none" ? Face::None : Face::Digital;
    auto first = setting(L"firstDay");
    prefs.systemWeek = first == L"system";
    prefs.firstDay = first == L"sunday" ? 6 : 0;
    prefs.weeks = Wh_GetIntSetting(L"weeks");
    prefs.solid = Wh_GetIntSetting(L"solid");
    prefs.custom = setting(L"customFormat");
    auto copy = setting(L"copyFormat");
    prefs.copyFormat = copy == L"iso" ? Iso : copy == L"dot" ? Dot : copy == L"long" ? LongDate :
                       copy == L"weekday" ? WithWeekday : copy == L"slash" ? Slash :
                       copy == L"custom" ? Custom : Local;
    auto theme = setting(L"theme");
    prefs.theme = theme == L"light" ? 1 : theme == L"dark" ? 2 : 0;
    auto format = setting(L"format");
    prefs.autoTime = format == L"auto";
    wchar_t timeFormat[4]{};
    GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_ITIME, timeFormat, 4);
    prefs.twelve = format == L"h12" || (format == L"auto" && timeFormat[0] == L'0');
    prefs.seconds = Wh_GetIntSetting(L"seconds");
    prefs.size = std::clamp(Wh_GetIntSetting(L"fontSize"), 12, 18);
    prefs.opacity = std::clamp(Wh_GetIntSetting(L"opacity"), 70, 100);
    prefs.background = parseColor(setting(L"background"));
    prefs.accent = parseColor(setting(L"accent"));
}
bool systemLight() {
    DWORD value = 0, bytes = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER,
                        LR"(Software\Microsoft\Windows\CurrentVersion\Themes\Personalize)",
                        L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &value,
                        &bytes) == ERROR_SUCCESS &&
           value;
}
bool bright(COLORREF c) {
    return GetRValue(c) * 299 + GetGValue(c) * 587 + GetBValue(c) * 114 > 145000;
}
void updateColors(bool systemIsLight) {
    bool light = prefs.theme == 1 || (!prefs.theme && systemIsLight);
    background = prefs.background == CLR_INVALID ? (light ? RGB(249, 249, 250) : RGB(32, 32, 32))
                                                 : prefs.background;
    light = bright(background);
    white = light ? RGB(25, 27, 30) : RGB(248, 249, 250);
    muted = light ? RGB(100, 103, 109) : RGB(148, 148, 148);
    blue = light ? RGB(0, 86, 163) : RGB(71, 172, 244);
    active = light ? RGB(0, 99, 177) : RGB(0, 120, 215);
    if (prefs.accent != CLR_INVALID)
        active = blue = prefs.accent;
    activeText = bright(active) ? RGB(0, 0, 0) : RGB(255, 255, 255);
    hot = light ? RGB(219, 229, 239) : RGB(61, 70, 80);
    separator = light ? RGB(204, 207, 211) : RGB(88, 90, 94);
}
PCWSTR locale() {
    return prefs.regional ? LOCALE_NAME_USER_DEFAULT : prefs.pl ? L"pl-PL" : L"en-US";
}
void appearance() {
    HIGHCONTRASTW hc{sizeof(hc)};
    highContrast = SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
                   (hc.dwFlags & HCF_HIGHCONTRASTON);
    updateColors(!prefs.theme && systemLight());
    if (highContrast) {
        background = GetSysColor(COLOR_WINDOW);
        white = muted = blue = separator = GetSysColor(COLOR_WINDOWTEXT);
        active = GetSysColor(COLOR_HIGHLIGHT);
        activeText = GetSysColor(COLOR_HIGHLIGHTTEXT);
        hot = background;
    }
    wchar_t value[8]{};
    if (prefs.systemWeek && GetLocaleInfoEx(nullptr, LOCALE_IFIRSTDAYOFWEEK, value, 8))
        prefs.firstDay = std::clamp(value[0] - L'0', 0, 6);
    if (prefs.autoTime && GetLocaleInfoEx(nullptr, LOCALE_ITIME, value, 8))
        prefs.twelve = value[0] == L'0';
}
PCWSTR title() {
    return prefs.pl ? L"Zegar i kalendarz" : L"Clock and calendar";
}
void timeText(const SYSTEMTIME& now, wchar_t (&buffer)[96]) {
    auto format = prefs.twelve ? (prefs.seconds ? L"h:mm:ss tt" : L"h:mm tt")
                               : (prefs.seconds ? L"HH:mm:ss" : L"HH:mm");
    if (!prefs.autoTime || !GetTimeFormatEx(nullptr, prefs.seconds ? 0 : TIME_NOSECONDS,
                                             &now, nullptr, buffer, 96))
        GetTimeFormatEx(L"en-US", 0, &now, format, buffer, 96);
}

HWND taskbar{}, popup{};
HMODULE instance{};
UINT request{};
PTP_TIMER startup{};
std::atomic<bool> closing{};
int dpi = 96, hover = -1;
year_month_day selected{}, today{};
year_month viewed{};
View view{};
std::optional<sys_days> anchor;
ULONGLONG dismissed{};
int px(int n) {
    return MulDiv(n, dpi, 96);
}
RECT box(int x, int y, int w, int h) {
    return {px(x), px(y), px(x + w), px(y + h)};
}
year_month_day dateOf(SYSTEMTIME t) {
    return year{t.wYear} / month{t.wMonth} / day{t.wDay};
}
SYSTEMTIME systemDate(year_month_day date) {
    SYSTEMTIME t{};
    t.wYear = int(date.year());
    t.wMonth = unsigned(date.month());
    t.wDay = unsigned(date.day());
    t.wDayOfWeek = weekday(sys_days(date)).c_encoding();
    return t;
}
std::wstring formatted(year_month_day date, int how) {
    auto t = systemDate(date);
    wchar_t result[512]{};
    PCWSTR pattern = nullptr;
    auto region = locale();
    switch (how) {
        case Iso: pattern = L"yyyy'-'MM'-'dd"; region = L"en-US"; break;
        case Dot: pattern = L"dd'.'MM'.'yyyy"; region = L"en-US"; break;
        case Slash: pattern = L"dd'/'MM'/'yyyy"; region = L"en-US"; break;
        case LongDate: pattern = prefs.pl ? L"d MMMM yyyy" : L"MMMM d, yyyy"; break;
        case WithWeekday: pattern = prefs.pl ? L"dddd, d MMMM yyyy" : L"dddd, MMMM d, yyyy"; break;
        case Custom:
            if (prefs.custom.empty() || prefs.custom.size() > 64)
                return formatted(date, Iso);
            pattern = prefs.custom.c_str();
            break;
        default: region = LOCALE_NAME_USER_DEFAULT; break;
    }
    if (prefs.regional && (how == LongDate || how == WithWeekday)) {
        if (GetDateFormatEx(region, DATE_LONGDATE, &t, nullptr, result, 512, nullptr)) {
            wchar_t name[96]{};
            GetDateFormatEx(region, 0, &t, L"dddd", name, 96, nullptr);
            if (how == WithWeekday && !wcsstr(result, name))
                return std::wstring(name) + L", " + result;
            if (how == LongDate && wcsstr(result, name))
                pattern = L"d MMMM yyyy";
            else
                return result;
        }
    }
    if (!GetDateFormatEx(region, 0, &t, pattern, result, 512, nullptr) || !*result)
        return how == Iso ? L"" : formatted(date, Iso);
    return result;
}
struct Interval { int distance, inclusive, weekdays; };
Interval interval(sys_days a, sys_days b) {
    if (b < a)
        std::swap(a, b);
    int distance = int((b - a).count()), count = distance + 1;
    int business = count / 7 * 5;
    for (int i = 0; i < count % 7; ++i)
        business += weekday(a + days(i)).iso_encoding() <= 5;
    return {distance, count, business};
}
int isoWeek(sys_days row) {
    auto thu = row + (Thursday - weekday(row));
    auto jan1 = sys_days(year_month_day(thu).year() / January / 1);
    return int((thu - jan1).count()) / 7 + 1;
}
void resetDate() {
    view = View::Days;
    anchor.reset();
    SYSTEMTIME now;
    GetLocalTime(&now);
    today = selected = dateOf(now);
    viewed = today.year() / today.month();
}
sys_days gridStart() {
    sys_days first = viewed / 1;
    return first - (weekday(first) - weekday((prefs.firstDay + 1) % 7));
}
bool supported(year y) {
    return y >= year{1601} && y <= year{9998};
}
void selectDay(sys_days next, bool extend = false) {
    year_month_day date{next};
    if (!supported(date.year()))
        return;
    if (extend && !anchor)
        anchor = sys_days(selected);
    if (!extend)
        anchor.reset();
    selected = date;
    viewed = date.year() / date.month();
}
void shiftMonth(int direction, bool extend = false) {
    auto next = viewed + months{direction};
    if (supported(next.year()))
        selectDay(next / std::min(selected.day(), (next / last).day()), extend);
}
int pageSize() {
    return view == View::Days ? 1 : view == View::Months ? 12 : 120;
}
int decade() {
    return int(viewed.year()) / 10 * 10;
}
void page(int direction, bool extend = false) {
    int delta = direction * pageSize();
    if (view == View::Years && !supported((viewed + months{delta}).year())) {
        int y = direction < 0 ? 1601 : 9998;
        delta = (y - int(viewed.year())) * 12;
    }
    shiftMonth(delta, extend);
}
int gridX() { return prefs.weeks ? 38 : 13; }
int columnWidth() { return prefs.weeks ? 44 : 48; }
void fill(HDC dc, RECT r, COLORREF color) {
    SetDCBrushColor(dc, color);
    FillRect(dc, &r, (HBRUSH)GetStockObject(DC_BRUSH));
}
void outline(HDC dc, RECT r, COLORREF color) {
    SetDCBrushColor(dc, color);
    FrameRect(dc, &r, (HBRUSH)GetStockObject(DC_BRUSH));
}
void text(HDC dc, RECT r, const wchar_t* value, COLORREF color, UINT align = DT_CENTER) {
    SetTextColor(dc, color);
    DrawTextW(dc, value, -1, &r, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS | align);
}
HFONT font(int size, int weight = FW_NORMAL) {
    return CreateFontW(-px(size), 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                       OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH,
                       weight == FW_LIGHT ? L"Segoe UI Light" : L"Segoe UI");
}
HBITMAP backdrop{};
void discardBackground() {
    if (backdrop)
        DeleteObject(backdrop);
    backdrop = nullptr;
}
void prepareBackground(HDC screen, int left, int top) {
    discardBackground();
    constexpr int cols = width, rows = height;
    BITMAPINFO info{};
    auto& header = info.bmiHeader;
    header.biSize = sizeof(header);
    header.biWidth = cols;
    header.biHeight = -rows;
    header.biPlanes = 1;
    header.biBitCount = 32;
    void* memory = nullptr;
    if (!screen)
        return;
    auto small = CreateCompatibleDC(screen);
    auto surface = CreateDIBSection(screen, &info, DIB_RGB_COLORS, &memory, nullptr, 0);
    if (surface && small && memory) {
        auto original = SelectObject(small, surface);
        SetStretchBltMode(small, HALFTONE);
        SetBrushOrgEx(small, 0, 0, nullptr);
        if (StretchBlt(small, 0, 0, cols, rows, screen, left, top, px(width), px(height),
                       SRCCOPY)) {
            GdiFlush();
            auto pixels = static_cast<BYTE*>(memory);
            // Separable box passes give a soft backdrop without sampling on every tick.
            BYTE line[height]{};
            for (int pass = 0; pass < 3; pass++) {
                for (int axis = 0; axis < 2; axis++) {
                    const int length = axis ? rows : cols, count = axis ? cols : rows;
                    const int step = axis ? cols * 4 : 4, pitch = axis ? 4 : cols * 4;
                    constexpr int radius = 6;
                    for (int j = 0; j < count; j++) {
                        for (int channel = 0; channel < 3; channel++) {
                            auto data = pixels + j * pitch + channel;
                            int sum = 0;
                            for (int t = -radius; t <= radius; t++)
                                sum += data[std::max(t, 0) * step];
                            for (int x = 0; x < length; x++) {
                                line[x] = static_cast<BYTE>(sum / (2 * radius + 1));
                                sum += data[std::min(x + radius + 1, length - 1) * step];
                                sum -= data[std::max(0, x - radius) * step];
                            }
                            for (int x = 0; x < length; x++)
                                data[x * step] = line[x];
                        }
                    }
                }
            }

            backdrop = surface;
        }
        SelectObject(small, original);
    }
    if (surface && !backdrop)
        DeleteObject(surface);
    DeleteDC(small);
}

struct Fonts {
    int scale{}, size{}, maxSize{};
    HFONT large{}, normal{}, small{}, bold{};
    void release() {
        for (auto handle : {large, normal, small, bold})
            if (handle)
                DeleteObject(handle);
        *this = {};
    }
    void ensure() {
        int limit = prefs.face == Face::Both ? 31 : prefs.twelve ? 43 : 53;
        if (scale == dpi && size == prefs.size && maxSize == limit)
            return;
        release();
        scale = dpi;
        size = prefs.size;
        maxSize = limit;
        large = font(std::min(limit, size * 3), FW_LIGHT);
        normal = font(size);
        small = font(size - 2);
        bold = font(size, FW_SEMIBOLD);
    }
} fonts;

void analog(HDC dc, SYSTEMTIME now) {
    auto old = SelectObject(dc, GetStockObject(DC_PEN));
    auto brush = SelectObject(dc, GetStockObject(NULL_BRUSH));
    SetDCPenColor(dc, separator);
    Ellipse(dc, px(16), px(11), px(106), px(101));
    auto line = [&](double turns, int from, int to, COLORREF color, int weight) {
        double angle = turns * 6.28318530718;
        auto point = [=](int r) {
            return POINT{px(61) + lround(px(r) * sin(angle)), px(56) - lround(px(r) * cos(angle))};
        };
        auto a = point(from), b = point(to);
        SetDCPenColor(dc, color);
        HPEN pen = weight > 1 ? CreatePen(PS_SOLID, px(weight), color) : nullptr;
        if (pen)
            SelectObject(dc, pen);
        MoveToEx(dc, a.x, a.y, nullptr);
        LineTo(dc, b.x, b.y);
        if (pen) {
            SelectObject(dc, GetStockObject(DC_PEN));
            DeleteObject(pen);
        }
    };
    for (int i = 0; i < 12; ++i)
        line(i / 12., i % 3 ? 38 : 34, 41, white, 1);
    line((now.wHour + now.wMinute / 60.) / 12., 0, 22, white, 3);
    line(now.wMinute / 60., 0, 32, white, 2);
    if (prefs.seconds)
        line(now.wSecond / 60., -7, 37, blue, 1);
    SelectObject(dc, brush);
    SelectObject(dc, old);
}
void drawHeader(HDC dc, SYSTEMTIME now) {
    wchar_t buffer[96]{};
    auto color = hover == 42 ? white : blue;
    if (anchor) {
        auto diff = interval(*anchor, selected);
        auto a = formatted(year_month_day(*anchor), Dot), b = formatted(selected, Dot);
        SelectObject(dc, fonts.bold);
        swprintf_s(buffer, L"%s  –  %s", a.c_str(), b.c_str());
        text(dc, box(12, 8, 338, 30), buffer, white);
        SelectObject(dc, fonts.small);
        swprintf_s(buffer, prefs.pl ? L"Odstęp w dniach: %d  (%d tyg. + %d d.)" :
                                       L"Days between: %d  (%dw + %dd)",
                   diff.distance, diff.distance / 7, diff.distance % 7);
        text(dc, box(5, 39, 352, 28), buffer, white);
        swprintf_s(buffer, prefs.pl ? L"Łącznie: %d    Pn–Pt: %d" : L"Inclusive: %d    Mon–Fri: %d",
                   diff.inclusive, diff.weekdays);
        text(dc, box(6, 69, 350, 29), buffer, color);
        return;
    }
    bool dial = prefs.face == Face::Analog || prefs.face == Face::Both;
    if (dial)
        analog(dc, now);
    int left = dial ? 118 : 24;
    if (prefs.face == Face::Digital || prefs.face == Face::Both) {
        timeText(now, buffer);
        SelectObject(dc, fonts.large);
    } else {
        GetDateFormatEx(locale(), 0, &now, L"dddd", buffer, 96, nullptr);
        SelectObject(dc, fonts.bold);
    }
    text(dc, box(left, 12, 350 - left, 60), buffer, white, DT_LEFT);
    SelectObject(dc, fonts.normal);
    text(dc, box(left, 68, 350 - left, 29), formatted(today, LongDate).c_str(), color, DT_LEFT);
}
void drawPicker(HDC dc) {
    for (int i = 0; i < 12; ++i) {
        RECT cell = box(14 + i % 4 * 84, 166 + i / 4 * 92, 80, 87);
        wchar_t label[64]{};
        bool current, chosen;
        if (view == View::Months) {
            auto d = systemDate(viewed.year() / (i + 1) / 1);
            GetDateFormatEx(locale(), 0, &d, L"MMM", label, 64, nullptr);
            current = today.year() == viewed.year() && int(unsigned(today.month())) == i + 1;
            chosen = int(unsigned(viewed.month())) == i + 1;
        } else {
            int y = decade() - 1 + i;
            if (!supported(year(y)))
                continue;
            swprintf_s(label, L"%d", y);
            current = int(today.year()) == y;
            chosen = int(viewed.year()) == y;
        }
        if (current || hover == i)
            fill(dc, cell, current ? active : hot);
        if (chosen || hover == i)
            outline(dc, cell, current ? activeText : blue);
        text(dc, cell, label, current ? activeText : white);
    }
}
void drawDays(HDC dc) {
    wchar_t buffer[96]{};
    int left = gridX(), w = columnWidth();
    SelectObject(dc, fonts.small);
    static constexpr PCWSTR pl[] = {L"Pn", L"Wt", L"Śr", L"Cz", L"Pt", L"So", L"Nd"};
    static constexpr PCWSTR en[] = {L"Mo", L"Tu", L"We", L"Th", L"Fr", L"Sa", L"Su"};
    auto lang = LANGIDFROMLCID(GetUserDefaultLCID());
    for (int i = 0; i < 7; ++i) {
        int index = (i + prefs.firstDay) % 7;
        PCWSTR name = prefs.pl ? pl[index] : en[index];
        if (prefs.regional) {
            if (PRIMARYLANGID(lang) == LANG_POLISH)
                name = pl[index];
            else if (PRIMARYLANGID(lang) == LANG_ENGLISH)
                name = en[index];
            else if (GetLocaleInfoEx(nullptr, LOCALE_SSHORTESTDAYNAME1 + index, buffer, 96))
                name = buffer;
        }
        text(dc, box(left + i * w, 162, w, 30), name, white);
    }
    auto first = gridStart();
    if (prefs.weeks) {
        text(dc, box(4, 162, 34, 30), L"#", muted);
        for (int row = 0; row < 6; ++row) {
            swprintf_s(buffer, L"%d", isoWeek(first + days(row * 7)));
            text(dc, box(4, 193 + row * 42, 34, 40), buffer, muted);
        }
    }
    sys_days end(selected);
    for (int i = 0; i < 42; ++i) {
        auto value = first + days(i);
        year_month_day date{value};
        if (!supported(date.year()))
            continue;
        auto cell = box(left + 1 + i % 7 * w, 193 + i / 7 * 42, w - 2, 40);
        bool inMonth = date.month() == viewed.month();
        bool range = anchor && value >= std::min(*anchor, end) && value <= std::max(*anchor, end);
        bool marked = date == today || (highContrast && range);
        if (marked || range || i == hover)
            fill(dc, cell, marked ? active : hot);
        if (date == selected || (anchor && *anchor == value) || date == today || (highContrast && i == hover)) {
            outline(dc, cell, marked ? activeText : blue);
            InflateRect(&cell, -px(2), -px(2));
            outline(dc, cell, marked ? activeText : background);
        }
        SelectObject(dc, date == today ? fonts.bold : fonts.normal);
        swprintf_s(buffer, L"%u", unsigned(date.day()));
        text(dc, cell, buffer, marked ? activeText : inMonth ? white : muted);
    }
}
void draw(HDC dc) {
    SYSTEMTIME now;
    GetLocalTime(&now);
    if (today != dateOf(now)) {
        if (selected == today && !anchor && view == View::Days)
            resetDate();
        today = dateOf(now);
    }
    fill(dc, box(0, 0, width, height), background);
    if (backdrop) {
        auto src = CreateCompatibleDC(dc);
        if (src) {
            auto old = SelectObject(src, backdrop);
            BLENDFUNCTION blend{AC_SRC_OVER, 0,
                                static_cast<BYTE>(MulDiv(100 - prefs.opacity, 255, 100)), 0};
            AlphaBlend(dc, 0, 0, px(width), px(height), src, 0, 0, width, height, blend);
            SelectObject(src, old);
            DeleteDC(src);
        }
    }
    SetBkMode(dc, TRANSPARENT);
    fonts.ensure();
    auto previous = SelectObject(dc, fonts.normal);
    drawHeader(dc, now);
    SelectObject(dc, fonts.normal);
    fill(dc, box(1, 111, 360, 1), separator);
    wchar_t buffer[96]{};
    auto start = systemDate(viewed / 1);
    if (view == View::Days)
        GetDateFormatEx(locale(), 0, &start, L"MMMM yyyy", buffer, 96, nullptr);
    else if (view == View::Months)
        swprintf_s(buffer, L"%d", int(viewed.year()));
    else
        swprintf_s(buffer, L"%d – %d", std::max(1601, decade()), std::min(9998, decade() + 9));
    text(dc, box(25, 120, 221, 38), buffer, hover == 46 ? blue : white, DT_LEFT);
    for (int i = 0; i < 2; i++) {
        int x = 277 + i * 48, sign = i ? 1 : -1;
        if (hover == 43 + i)
            fill(dc, box(x - 20, 119, 40, 36), hot);
        HPEN pen = CreatePen(PS_SOLID, px(1), white);
        auto old = SelectObject(dc, pen);
        MoveToEx(dc, px(x - 7), px(137 - sign * 3), nullptr);
        LineTo(dc, px(x), px(137 + sign * 4));
        LineTo(dc, px(x + 7), px(137 - sign * 3));
        SelectObject(dc, old);
        DeleteObject(pen);
    }
    if (view == View::Days)
        drawDays(dc);
    else
        drawPicker(dc);
    SelectObject(dc, fonts.normal);
    text(dc, box(22, 455, 90, 33), prefs.pl ? L"Dzisiaj" : L"Today",
         hover == 42 ? white : blue, DT_LEFT);
    text(dc, box(80, 455, 238, 33), prefs.pl ? L"Pokaż powiadomienia" : L"Show notifications",
         hover == 45 ? white : blue, DT_RIGHT);
    HPEN accent = CreatePen(PS_SOLID, px(1), blue);
    auto oldPen = SelectObject(dc, accent);
    MoveToEx(dc, px(325), px(475), nullptr);
    LineTo(dc, px(331), px(469));
    LineTo(dc, px(337), px(475));
    SelectObject(dc, oldPen);
    DeleteObject(accent);
    SelectObject(dc, previous);
}
int hit(LPARAM p) {
    int x = MulDiv(GET_X_LPARAM(p), 96, dpi), y = MulDiv(GET_Y_LPARAM(p), 96, dpi);
    if (view == View::Days) {
        if (y >= 192 && y < 444 && x >= gridX() && x < gridX() + columnWidth() * 7) {
            int id = (y - 192) / 42 * 7 + (x - gridX()) / columnWidth();
            return supported(year_month_day(gridStart() + days(id)).year()) ? id : -1;
        }
    } else if (x >= 12 && x < 348 && y >= 164 && y < 440) {
        int id = (y - 164) / 92 * 4 + (x - 12) / 84;
        return view == View::Years && !supported(year(decade() - 1 + id)) ? -1 : id;
    }
    if (!anchor && y >= 65 && y < 100 && x >= (prefs.face == Face::Analog ||
        prefs.face == Face::Both ? 118 : 22))
        return 42;
    if (y >= 117 && y < 158 && x >= 13 && x < 349)
        return x < 253 ? (view == View::Years ? -1 : 46) : x < 301 ? 43 : 44;
    if (y >= 453 && y < height)
        return x > 116 ? 45 : x >= 15 ? 42 : -1;
    return -1;
}
bool copyDate(HWND owner, year_month_day date, int format) {
    auto value = formatted(date, format);
    if (value.empty())
        return false;
    size_t bytes = (value.size() + 1) * sizeof(wchar_t);
    auto block = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (!block)
        return false;
    auto ptr = GlobalLock(block);
    if (ptr) {
        memcpy(ptr, value.c_str(), bytes);
        GlobalUnlock(block);
        if (OpenClipboard(owner)) {
            bool ok = EmptyClipboard() && SetClipboardData(CF_UNICODETEXT, block);
            CloseClipboard();
            if (ok)
                return true; // Windows owns the memory.
        }
    }
    GlobalFree(block);
    return false;
}
void copyOrWarn(HWND h, year_month_day date, int format) {
    if (!copyDate(h, date, format)) {
        Wh_Log(L"Could not copy date");
        MessageBeep(MB_ICONWARNING);
    }
}
void menu(HWND h, LPARAM l) {
    if (view != View::Days)
        return;
    POINT pt{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
    auto date = selected;
    if (pt.x == -1 && pt.y == -1) {
        pt = {px(150), px(220)};
        ClientToScreen(h, &pt);
    } else {
        POINT p = pt;
        ScreenToClient(h, &p);
        int id = hit(MAKELPARAM(p.x, p.y));
        if (id < 0 || id >= 42)
            return;
        date = year_month_day(gridStart() + days(id));
    }
    auto popupMenu = CreatePopupMenu();
    if (!popupMenu)
        return;
    AppendMenuW(popupMenu, MF_STRING | MF_DISABLED, 0, prefs.pl ? L"Kopiuj datę" : L"Copy date");
    AppendMenuW(popupMenu, MF_SEPARATOR, 0, nullptr);
    for (int i = 0; i < Count; ++i) {
        auto label = formatted(date, i);
        if (i == Custom)
            label = (prefs.pl ? L"Własny   " : L"Custom   ") + label;
        if (i == Local)
            label = L"Windows   " + label;
        for (size_t j = 0; (j = label.find(L'&', j)) != label.npos; j += 2)
            label.insert(j, 1, L'&');
        if (i == prefs.copyFormat)
            label += L"\tCtrl+C";
        AppendMenuW(popupMenu, MF_STRING, i + 1, label.c_str());
    }
    auto item = TrackPopupMenu(popupMenu, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, h, nullptr);
    DestroyMenu(popupMenu);
    if (item >= 1 && item <= Count)
        copyOrWarn(h, date, item - 1);
}
void activate(HWND window, int action, bool extend = false) {
    if (action == 42)
        resetDate();
    else if (action == 43 || action == 44)
        page(action == 43 ? -1 : 1, extend);
    else if (action == 46)
        view = view == View::Days ? View::Months : View::Years;
    else if (action >= 0 && action < 42) {
        if (view == View::Days)
            selectDay(gridStart() + days(action), extend);
        else if (view == View::Months) {
            shiftMonth(action + 1 - int(unsigned(viewed.month())), extend);
            view = View::Days;
        } else {
            shiftMonth(12 * (decade() - 1 + action - int(viewed.year())), extend);
            view = View::Months;
        }
    } else if (action == 45) {
        ShowWindow(window, SW_HIDE);
        if (reinterpret_cast<INT_PTR>(ShellExecuteW(nullptr, L"open", L"ms-actioncenter:",
                                                   nullptr, nullptr, SW_SHOWNORMAL)) <= 32)
            Wh_Log(L"Unable to open Windows notifications. Use Win+N.");
    }
    hover = -1;
    InvalidateRect(window, nullptr, FALSE);
}
bool keyboard(HWND h, WPARAM key, bool extend, bool ctrl) {
    if (key == VK_ESCAPE)
        ShowWindow(h, SW_HIDE);
    else if (key == VK_HOME)
        resetDate();
    else if (key == 'C' && ctrl)
        copyOrWarn(h, selected, prefs.copyFormat);
    else if (key == VK_PRIOR || key == VK_NEXT)
        page(key == VK_PRIOR ? -1 : 1, extend);
    else if (key == VK_BACK || (key == VK_UP && ctrl))
        activate(h, 46);
    else if (key == VK_RETURN || (key == VK_DOWN && ctrl))
        view = view == View::Years ? View::Months : View::Days;
    else if (key >= VK_LEFT && key <= VK_DOWN) {
        int row = view == View::Days ? 7 : 4;
        int offset[] = {-1, -row, 1, row};
        int delta = offset[key - VK_LEFT];
        if (view == View::Days)
            selectDay(sys_days(selected) + days(delta), extend);
        else
            shiftMonth(view == View::Years ? delta * 12 : delta, extend);
    } else
        return false;
    hover = -1;
    InvalidateRect(h, nullptr, FALSE);
    return true;
}
bool matches(Trigger mode, bool left, bool middle, bool shift) {
    if (mode == Trigger::Shortcut)
        return false;
    if (mode == Trigger::Middle)
        return middle && !left;
    return left && !middle && (mode == Trigger::Classic || (mode == Trigger::Shift) == shift);
}
struct Shortcut { UINT mods{}, key{}; };
Shortcut parseShortcut(std::wstring text) {
    Shortcut result;
    std::erase(text, L' ');
    for (auto& ch : text)
        if (ch >= 'a' && ch <= 'z')
            ch -= 'a' - 'A';
    for (size_t pos = 0; ; ) {
        auto end = text.find(L'+', pos);
        auto part = text.substr(pos, end - pos);
        if (end == text.npos) {
            if (part.size() == 1 && ((part[0] >= 'A' && part[0] <= 'Z') ||
                                     (part[0] >= '0' && part[0] <= '9')))
                result.key = part[0];
            for (int i = 1; i <= 11; ++i)
                if (part == L"F" + std::to_wstring(i))
                    result.key = VK_F1 + i - 1;
            return result.mods && result.key ? result : Shortcut{};
        }
        UINT flag = part == L"CTRL" ? MOD_CONTROL : part == L"SHIFT" ? MOD_SHIFT :
                    part == L"ALT" ? MOD_ALT : part == L"WIN" ? MOD_WIN : 0;
        if (!flag || result.mods & flag)
            return {};
        result.mods |= flag;
        pos = end + 1;
    }
}
RECT placement(RECT work, RECT bar, POINT at, int w, int h) {
    LONG x = at.x - w / 2, y = at.y - h / 2;
    if (bar.right - bar.left >= bar.bottom - bar.top) {
        bool top = at.y < (work.top + work.bottom) / 2;
        y = top ? bar.bottom : bar.top - h;
    } else {
        bool left = at.x < (work.left + work.right) / 2;
        x = left ? bar.right : bar.left - w;
    }
    x = std::clamp(x, work.left, std::max(work.left, work.right - w));
    y = std::clamp(y, work.top, std::max(work.top, work.bottom - h));
    return {x, y, x + w, y + h};
}
int fit(UINT scale, RECT work) {
    return std::min({int(scale), int((work.right - work.left) * 96 / width),
                     int((work.bottom - work.top) * 96 / height)});
}
// Window handles are resolved at invocation time, also after a monitor change.
HWND barForMonitor(HMONITOR monitor) {
    for (auto cls : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
        HWND bar{};
        while ((bar = FindWindowExW(nullptr, bar, cls, nullptr))) {
            DWORD pid{};
            if (GetWindowThreadProcessId(bar, &pid) && pid == GetCurrentProcessId() &&
                MonitorFromWindow(bar, MONITOR_DEFAULTTONULL) == monitor)
                return bar;
        }
    }
    return nullptr;
}
POINT keyboardAnchor(RECT bar, bool rtl) {
    if (bar.right - bar.left >= bar.bottom - bar.top)
        return {rtl ? bar.left : bar.right, (bar.top + bar.bottom) / 2};
    return {(bar.left + bar.right) / 2, bar.bottom};
}
bool moving{};
void toggle(POINT at, bool fromKey) {
    if (IsWindowVisible(popup)) {
        ShowWindow(popup, SW_HIDE);
        return;
    }
    if (!fromKey && GetTickCount64() - dismissed < 220)
        return;
    MONITORINFO info{sizeof(info)};
    auto monitor = MonitorFromPoint(at, MONITOR_DEFAULTTONEAREST);
    if (!GetMonitorInfoW(monitor, &info))
        return;
    auto work = info.rcWork;
    RECT bar{};
    HWND source = barForMonitor(monitor);
    if (!source || !GetWindowRect(source, &bar)) {
        source = taskbar;
        bar = {work.left, work.bottom, work.right, work.bottom};
        at = {work.right, work.bottom};
    } else if (fromKey) {
        at = keyboardAnchor(bar, (GetWindowLongPtrW(source, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) != 0);
    }
    UINT scale = GetDpiForWindow(source);
    if (fromKey) {
        // Move the hidden window first so Windows selects the destination DPI.
        moving = true;
        SetWindowPos(popup, nullptr, work.left, work.top, 1, 1, SWP_NOZORDER | SWP_NOACTIVATE);
        moving = false;
        scale = GetDpiForWindow(popup);
    }
    dpi = fit(scale ? scale : 96, work);
    if (dpi <= 0)
        return;
    auto target = placement(work, bar, at, px(width), px(height));
    appearance();
    resetDate();
    hover = -1;
    discardBackground();
    if (!highContrast && !prefs.solid && prefs.opacity < 100) {
        auto screen = GetDC(nullptr);
        if (screen) {
            prepareBackground(screen, target.left, target.top);
            ReleaseDC(nullptr, screen);
        }
    }
    moving = true;
    BOOL shown = SetWindowPos(popup, HWND_TOPMOST, target.left, target.top, px(width),
                              px(height), SWP_SHOWWINDOW);
    moving = false;
    if (!shown) {
        Wh_Log(L"SetWindowPos failed (%lu)", GetLastError());
        discardBackground();
        return;
    }
    SetForegroundWindow(popup);
    InvalidateRect(popup, nullptr, FALSE);
}
UINT nextTick(SYSTEMTIME now) {
    int seconds = prefs.face != Face::None && prefs.seconds ? 1 : 60 - now.wSecond;
    return std::max(16, 1000 * seconds - now.wMilliseconds);
}
void tick(HWND h) {
    SYSTEMTIME now;
    GetLocalTime(&now);
    SetTimer(h, 1, nextTick(now), nullptr);
    InvalidateRect(h, nullptr, FALSE);
}
bool bound{};
bool createPanel() {
    popup = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, panelClass, title(), WS_POPUP,
                            0, 0, 0, 0, nullptr, nullptr, instance, nullptr);
    if (!popup) {
        Wh_Log(L"Calendar creation failed (%lu)", GetLastError());
        return false;
    }
    if (!prefs.shortcut.empty()) {
        auto shortcut = parseShortcut(prefs.shortcut);
        bound = shortcut.key && RegisterHotKey(popup, 1, shortcut.mods | MOD_NOREPEAT, shortcut.key);
        if (!bound) {
            Wh_Log(L"Invalid or unavailable keyboard shortcut (%lu)",
                   shortcut.key ? GetLastError() : ERROR_INVALID_PARAMETER);
            MessageBeep(MB_ICONWARNING);
        }
    }
    return true;
}
void destroyPanel() {
    if (popup) {
        if (bound)
            UnregisterHotKey(popup, 1);
        bound = false;
        DestroyWindow(popup);
        popup = nullptr;
    }
    discardBackground();
    fonts.release();
}
LRESULT CALLBACK WindowProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) try {
    switch (msg) {
        case WM_HOTKEY:
            if (wp == 1 && !closing) {
                POINT cursor{};
                GetCursorPos(&cursor);
                toggle(cursor, true);
            }
            return 0;
        case WM_SETTINGCHANGE:
        case WM_THEMECHANGED:
        case WM_SYSCOLORCHANGE:
            appearance();
            if (highContrast)
                discardBackground();
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        case WM_TIMECHANGE:
        case WM_TIMER:
            if (IsWindowVisible(h))
                tick(h);
            return 0;
        case WM_SHOWWINDOW:
            if (wp)
                tick(h);
            else {
                discardBackground();
                KillTimer(h, 1);
                dismissed = GetTickCount64();
            }
            break;
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE)
                ShowWindow(h, SW_HIDE);
            return 0;
        case WM_CLOSE:
        case WM_DISPLAYCHANGE:
            ShowWindow(h, SW_HIDE);
            return 0;
        case WM_KEYDOWN:
            if (keyboard(h, wp, GetKeyState(VK_SHIFT) < 0, GetKeyState(VK_CONTROL) < 0))
                return 0;
            break;
        case WM_MOUSEWHEEL:
            page(GET_WHEEL_DELTA_WPARAM(wp) > 0 ? -1 : 1, (wp & MK_SHIFT) != 0);
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        case WM_DPICHANGED: {
            if (moving || !lp)
                return 0;
            RECT target = *reinterpret_cast<RECT*>(lp);
            MONITORINFO info{sizeof(info)};
            if (!GetMonitorInfoW(MonitorFromRect(&target, MONITOR_DEFAULTTONEAREST), &info))
                return 0;
            dpi = std::max(1, fit(LOWORD(wp), info.rcWork));
            auto work = info.rcWork;
            discardBackground();
            moving = true;
            SetWindowPos(h, nullptr,
                         std::clamp(target.left, work.left, std::max(work.left, work.right - px(width))),
                         std::clamp(target.top, work.top, std::max(work.top, work.bottom - px(height))),
                         px(width), px(height), SWP_NOZORDER | SWP_NOACTIVATE);
            moving = false;
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        }
        case WM_LBUTTONUP:
            activate(h, hit(lp), (wp & MK_SHIFT) != 0);
            return 0;
        case WM_CONTEXTMENU:
            menu(h, lp);
            return 0;
        case WM_SETCURSOR:
            if (LOWORD(lp) == HTCLIENT) {
                POINT pos{};
                GetCursorPos(&pos);
                ScreenToClient(h, &pos);
                SetCursor(LoadCursorW(nullptr, hit(MAKELPARAM(pos.x, pos.y)) < 0 ? IDC_ARROW : IDC_HAND));
                return TRUE;
            }
            break;
        case WM_MOUSEMOVE: {
            int cell = hit(lp);
            if (cell != hover) {
                hover = cell;
                InvalidateRect(h, nullptr, FALSE);
            }
            TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, h, 0};
            TrackMouseEvent(&track);
            return 0;
        }
        case WM_MOUSELEAVE:
            hover = -1;
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            auto dc = BeginPaint(h, &ps);
            auto back = CreateCompatibleDC(dc);
            auto bmp = back ? CreateCompatibleBitmap(dc, px(width), px(height)) : nullptr;
            auto old = bmp ? SelectObject(back, bmp) : nullptr;
            try {
                draw(old ? back : dc);
                if (old)
                    BitBlt(dc, 0, 0, px(width), px(height), back, 0, 0, SRCCOPY);
            } catch (...) {
                Wh_Log(L"Panel rendering failed");
            }
            if (old)
                SelectObject(back, old);
            if (bmp)
                DeleteObject(bmp);
            if (back)
                DeleteDC(back);
            EndPaint(h, &ps);
            return 0;
        }
    }
    return DefWindowProcW(h, msg, wp, lp);
} catch (...) {
    Wh_Log(L"Calendar message %u failed", msg);
    return 0;
}
// Subscribe only to the actual DateTimeIconContent, never its parent or its
// siblings. XAML performs hit testing on the current layout for each pointer.
namespace X = winrt::Windows::UI::Xaml;
using Element = X::FrameworkElement;
struct Connection {
    winrt::weak_ref<Element> element;
    winrt::event_token pressed{}, released{}, tapped{}, canceled{};
    uint32_t pointer{};
    bool handled{};
    void detach() noexcept {
        try {
            if (auto e = element.get()) {
                if (pressed.value) e.PointerPressed(pressed);
                if (released.value) e.PointerReleased(released);
                if (tapped.value) e.Tapped(tapped);
                if (canceled.value) e.PointerCanceled(canceled);
            }
        } catch (...) {
            Wh_Log(L"Clock disconnected during teardown");
        }
    }
};
struct ClockThread {
    std::vector<std::unique_ptr<Connection>> clocks;
    void clear() {
        for (auto& c : clocks)
            c->detach();
        clocks.clear();
    }
};
// Created, used and cleared only on the taskbar UI thread. No receiver
// windows on arbitrary getter threads and no XAML destructors at CRT exit.
[[clang::no_destroy]] ClockThread clockOwner;
std::atomic<HWND> targetBar{};
void connectClock(Element const& e, ClockThread& owner) {
    auto& entries = owner.clocks;
    std::erase_if(entries, [](const auto& c) { return !c->element.get(); });
    for (auto& c : entries)
        if (c->element.get() == e)
            return;
    auto c = std::make_unique<Connection>();
    auto ptr = c.get();
    ptr->element = winrt::make_weak(e);
    try {
        ptr->pressed = e.PointerPressed([ptr](auto const&, X::Input::PointerRoutedEventArgs const& args) noexcept {
            ptr->handled = false;
            HWND bar = targetBar.load();
            if (!bar || closing)
                return;
            try {
                auto p = args.GetCurrentPoint(nullptr);
                auto props = p.Properties();
                if (!matches(prefs.trigger, props.IsLeftButtonPressed(), props.IsMiddleButtonPressed(),
                             (GetKeyState(VK_SHIFT) & 0x8000) != 0))
                    return;
                POINTER_INFO info{};
                POINT pt{};
                if (GetPointerInfo(p.PointerId(), &info))
                    pt = info.ptPixelLocation;
                else if (!GetCursorPos(&pt))
                    return;
                if (!PostMessageW(bar, request, 2, MAKELPARAM(pt.x, pt.y)))
                    return;
                ptr->pointer = p.PointerId();
                ptr->handled = true;
                args.Handled(true);
            } catch (...) {
                Wh_Log(L"Clock press failed");
            }
        });
        ptr->released = e.PointerReleased([ptr](auto const&, X::Input::PointerRoutedEventArgs const& a) noexcept {
            try {
                if (!closing && ptr->handled && a.Pointer().PointerId() == ptr->pointer)
                    a.Handled(true);
            } catch (...) {}
        });
        ptr->canceled = e.PointerCanceled([ptr](auto const&, auto const&) noexcept {
            ptr->handled = false;
        });
        ptr->tapped = e.Tapped([ptr](auto const&, X::Input::TappedRoutedEventArgs const& a) noexcept {
            try {
                if (!closing && ptr->handled)
                    a.Handled(true);
            } catch (...) {}
            ptr->handled = false;
        });
        entries.push_back(std::move(c));
        Wh_Log(L"Connected calendar to the XAML clock");
    } catch (...) {
        ptr->detach();
        throw;
    }
}
void noticeClock(void* self) noexcept {
    HWND bar = targetBar.load();
    if (!self || closing || !bar || GetWindowThreadProcessId(bar, nullptr) != GetCurrentThreadId())
        return;
    try {
        Element element{nullptr};
        if (FAILED(static_cast<IUnknown*>(self)->QueryInterface(winrt::guid_of<Element>(),
                                                               winrt::put_abi(element))) ||
            !element || winrt::get_class_name(element) != L"SystemTray.DateTimeIconContent")
            return;
        connectClock(element, clockOwner);
    } catch (...) {
        Wh_Log(L"XAML clock setup failed");
    }
}
using Apply = int(WINAPI*)(void*);
using Model = int(WINAPI*)(void*, void**);
using Size = winrt::Windows::Foundation::Size;
using Measure = int(WINAPI*)(void*, Size, Size*);
Apply originalApply{};
Model originalModel{};
Measure originalMeasure{};
int WINAPI onTemplate(void* self) {
    int result = originalApply(self);
    if (SUCCEEDED(result))
        noticeClock(self);
    return result;
}
int WINAPI onModel(void* self, void** value) {
    int result = originalModel(self, value);
    if (SUCCEEDED(result))
        noticeClock(self);
    return result;
}
int WINAPI onMeasure(void* self, Size available, Size* desired) {
    int result = originalMeasure(self, available, desired);
    if (SUCCEEDED(result))
        noticeClock(self);
    return result;
}
bool installClockHooks(HMODULE module) {
    // All three ABI methods receive IUnknown. Layout and model access also
    // cover clocks whose templates were applied before the mod was enabled.
    // SystemTray.dll, Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::DateTimeIconContent,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::OnApplyTemplate(void))"},
         &originalApply, onTemplate, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::DateTimeIconContent,struct winrt::SystemTray::IDateTimeIconContent>::get_ViewModel(void * *))"},
         &originalModel, onModel, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::DateTimeIconContent,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))",
          LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::DateTimeIconContent,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct Windows::Foundation::Size,struct Windows::Foundation::Size *))"},
         &originalMeasure, onMeasure, true}
    };
    return WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks)) &&
           (originalApply || originalModel || originalMeasure);
}
// Window creation and DLL notifications wake a serial worker. No symbol
// lookup or XAML work inside LoadLibraryExW or CreateWindowExW.
std::mutex timerLock;
bool setupActive{}, running{}, rerun{};
std::atomic<bool> clockReady{};
std::atomic<HWND> attached{};
unsigned retries{};
void scheduleSetup() {
    std::lock_guard lock(timerLock);
    if (!setupActive || closing)
        return;
    if (running) {
        rerun = true;
        return;
    }
    FILETIME now{};
    SetThreadpoolTimer(startup, &now, 0, 0);
}
bool isBarClass(PCWSTR cls) {
    return cls && !IS_INTRESOURCE(cls) &&
           (!lstrcmpiW(cls, L"Shell_TrayWnd") || !lstrcmpiW(cls, L"Shell_SecondaryTrayWnd"));
}
decltype(&CreateWindowExW) originalCreate{};
HWND WINAPI onCreate(DWORD ex, LPCWSTR cls, LPCWSTR title, DWORD style, int x, int y,
                     int cx, int cy, HWND parent, HMENU menu, HINSTANCE app, LPVOID param) {
    HWND h = originalCreate(ex, cls, title, style, x, y, cx, cy, parent, menu, app, param);
    DWORD error = GetLastError();
    if (h && !closing && isBarClass(cls))
        scheduleSetup();
    SetLastError(error);
    return h;
}
bool clockLibrary(PCWSTR file) {
    if (!file)
        return false;
    auto leaf = wcsrchr(file, L'\\');
    file = leaf ? leaf + 1 : file;
    leaf = wcsrchr(file, L'/');
    file = leaf ? leaf + 1 : file;
    return !lstrcmpiW(file, L"SystemTray.dll") || !lstrcmpiW(file, L"Taskbar.View.dll") ||
           !lstrcmpiW(file, L"ExplorerExtensions.dll");
}
decltype(&LoadLibraryExW) originalLoad{};
HMODULE WINAPI onLoad(LPCWSTR file, HANDLE handle, DWORD flags) {
    auto module = originalLoad(file, handle, flags);
    DWORD error = GetLastError();
    constexpr DWORD resources = LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE |
                                LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | DONT_RESOLVE_DLL_REFERENCES;
    if (module && !closing && !clockReady && !(flags & resources) &&
        !(reinterpret_cast<ULONG_PTR>(module) & 3) && clockLibrary(file))
        scheduleSetup();
    SetLastError(error);
    return module;
}
WORD majorVersion(HMODULE module) {
    if (!module)
        return 0;
    auto info = FindResourceW(module, MAKEINTRESOURCEW(1), RT_VERSION);
    auto handle = info ? LoadResource(module, info) : nullptr;
    auto data = handle ? LockResource(handle) : nullptr;
    void* buffer{};
    UINT length{};
    if (!data || !VerQueryValueW(data, L"\\", &buffer, &length) ||
        length < sizeof(VS_FIXEDFILEINFO))
        return 0;
    auto fixed = static_cast<VS_FIXEDFILEINFO*>(buffer);
    return fixed->dwSignature == VS_FFI_SIGNATURE ? HIWORD(fixed->dwFileVersionMS) : 0;
}
enum class Provider { Wait, SystemTray, TaskbarView, Extensions };
Provider chooseProvider(bool tray, bool view, WORD major, bool extensions) {
    if (tray)
        return Provider::SystemTray;
    // Starting at 2604 the clock lives in SystemTray.dll. The presence
    // of Taskbar.View alone no longer signals a usable tray.
    if (view && major >= 2604)
        return Provider::Wait;
    if (view && major)
        return Provider::TaskbarView;
    return extensions ? Provider::Extensions : Provider::Wait;
}
HMODULE clockModule() {
    auto tray = GetModuleHandleW(L"SystemTray.dll");
    auto view = GetModuleHandleW(L"Taskbar.View.dll");
    auto extensions = GetModuleHandleW(L"ExplorerExtensions.dll");
    switch (chooseProvider(tray, view, view && !tray ? majorVersion(view) : 0, extensions)) {
        case Provider::SystemTray: return tray;
        case Provider::TaskbarView: return view;
        case Provider::Extensions: return extensions;
        default: return nullptr;
    }
}
void refreshTaskbars(HWND primary) {
    // Target existing taskbars only, on their UI thread. Avoid reading
    // private TaskbarHost offsets or broadcasting a settings change.
    HWND bar = primary;
    do {
        if (GetWindowThreadProcessId(bar, nullptr) == GetCurrentThreadId())
            SendMessageW(bar, WM_SETTINGCHANGE, 0, reinterpret_cast<LPARAM>(L"intl"));
        bar = FindWindowExW(nullptr, bar == primary ? nullptr : bar,
                            L"Shell_SecondaryTrayWnd", nullptr);
    } while (bar && !closing);
}
LRESULT CALLBACK TrayProc(HWND h, UINT msg, WPARAM w, LPARAM l, DWORD_PTR) {
    if (msg == WM_NCDESTROY || (msg == request && w == 3)) {
        targetBar = nullptr;
        clockOwner.clear();
        destroyPanel();
        attached = nullptr;
        if (msg == WM_NCDESTROY) {
            scheduleSetup();
            return DefSubclassProc(h, msg, w, l);
        }
        return 0;
    }
    if (msg != request)
        return DefSubclassProc(h, msg, w, l);
    if (closing)
        return 0;
    if (w == 1) {
        taskbar = h;
        if (!popup && !createPanel())
            return 0;
        if (prefs.trigger != Trigger::Shortcut)
            targetBar = h;
        return 1;
    }
    if (w == 2 && popup)
        toggle({GET_X_LPARAM(l), GET_Y_LPARAM(l)}, false);
    if (w == 5 && clockReady)
        refreshTaskbars(h);
    return 0;
}
HMODULE attemptedModule{};
bool observingWindows{}, observingModules{};
enum class Next { Idle, Retry };
Next prepareOnce() {
    HWND bar = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid{};
    if (!bar || !GetWindowThreadProcessId(bar, &pid))
        return observingWindows ? Next::Idle : Next::Retry;
    if (pid != GetCurrentProcessId() || closing)
        return Next::Idle;
    if (attached != bar) {
        if (!WindhawkUtils::SetWindowSubclassFromAnyThread(bar, TrayProc, 0)) {
            Wh_Log(L"Taskbar subclass failed (%lu)", GetLastError());
            return Next::Retry;
        }
        attached = bar;
    }
    if (!SendMessageW(bar, request, 1, 0))
        return Next::Retry;
    if (prefs.trigger == Trigger::Shortcut || closing)
        return Next::Idle;
    if (!clockReady) {
        auto module = clockModule();
        if (!module)
            return observingModules ? Next::Idle : Next::Retry;
        if (module == attemptedModule)
            return Next::Idle;
        attemptedModule = module;
        if (!installClockHooks(module)) {
            Wh_Log(L"No clock symbols in module %p. Waiting for another provider.", module);
            return Next::Idle;
        }
        if (closing || !Wh_ApplyHookOperations()) {
            Wh_Log(L"Clock hook activation interrupted or failed (%lu)", GetLastError());
            return Next::Idle;
        }
        clockReady = true;
    }
    if (!PostMessageW(bar, request, 5, 0))
        Wh_Log(L"Clock layout request failed (%lu)", GetLastError());
    return Next::Idle;
}
void CALLBACK Prepare(PTP_CALLBACK_INSTANCE, void*, PTP_TIMER timer) {
    {
        std::lock_guard lock(timerLock);
        if (!setupActive || closing)
            return;
        if (running) {
            rerun = true;
            return;
        }
        running = true;
    }
    Next next = Next::Idle;
    try {
        next = prepareOnce();
    } catch (...) {
        Wh_Log(L"Unexpected failure during calendar setup");
    }
    std::lock_guard lock(timerLock);
    running = false;
    if (closing)
        return;
    if (rerun) {
        rerun = false;
        retries = 0;
        FILETIME now{};
        SetThreadpoolTimer(timer, &now, 0, 0);
    } else if (next == Next::Retry && retries < 60) {
        // Only transient setup errors or missing event hooks use this fallback.
        LARGE_INTEGER delay{};
        delay.QuadPart = ++retries <= 10 ? -10000000LL : -50000000LL;
        FILETIME when{delay.LowPart, static_cast<DWORD>(delay.HighPart)};
        SetThreadpoolTimer(timer, &when, 0, 0);
    } else {
        if (next == Next::Retry)
            Wh_Log(L"Calendar setup paused after 60 retries. Waiting for a taskbar event.");
        retries = 0;
    }
}
}  // namespace

BOOL Wh_ModInit() {
    loadPreferences();
    request = RegisterWindowMessageW(L"WilluxOne.ClassicClockCalendar.130");
    if (!request || !GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                        GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                        panelClass, &instance)) {
        Wh_Log(L"Calendar module setup failed (%lu)", GetLastError());
        return FALSE;
    }
    WNDCLASSW cls{};
    cls.hInstance = instance;
    cls.lpfnWndProc = WindowProc;
    cls.lpszClassName = panelClass;
    cls.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    if (!RegisterClassW(&cls)) {
        Wh_Log(L"RegisterClass failed (%lu)", GetLastError());
        return FALSE;
    }
    startup = CreateThreadpoolTimer(Prepare, nullptr, nullptr);
    if (!startup) {
        Wh_Log(L"Timer failed (%lu)", GetLastError());
        UnregisterClassW(panelClass, instance);
        return FALSE;
    }
    observingWindows = WindhawkUtils::SetFunctionHook(CreateWindowExW, onCreate, &originalCreate);
    if (!observingWindows)
        Wh_Log(L"Unable to observe taskbar creation, using startup retries");
    if (prefs.trigger != Trigger::Shortcut) {
        auto kernel = GetModuleHandleW(L"kernelbase.dll");
        auto load = kernel ? reinterpret_cast<decltype(&LoadLibraryExW)>(
                                GetProcAddress(kernel, "LoadLibraryExW")) : nullptr;
        observingModules = load && WindhawkUtils::SetFunctionHook(load, onLoad, &originalLoad);
        if (!observingModules)
            Wh_Log(L"Unable to observe delayed tray modules, using startup retries");
    }
    return TRUE;
}
BOOL Wh_ModSettingsChanged(BOOL* reload) {
    *reload = TRUE;
    return TRUE;
}
void Wh_ModAfterInit() {
    {
        std::lock_guard lock(timerLock);
        setupActive = true;
    }
    scheduleSetup();
}
void Wh_ModBeforeUninit() {
    {
        std::lock_guard guard(timerLock);
        closing = true;
        targetBar = nullptr;
        SetThreadpoolTimer(startup, nullptr, 0, 0);
    }
    WaitForThreadpoolTimerCallbacks(startup, TRUE);
    CloseThreadpoolTimer(startup);
    HWND bar = attached.load();
    if (bar && IsWindow(bar)) {
        SendMessageW(bar, request, 3, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(bar, TrayProc);
    }
    if (!UnregisterClassW(panelClass, instance))
        Wh_Log(L"UnregisterClass failed (%lu)", GetLastError());
}
void Wh_ModUninit() {}

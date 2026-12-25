// ==WindhawkMod==
// @id              classic-clock-calendar
// @name            Classic Clock and Calendar
// @name:pl         Klasyczny zegar i kalendarz
// @description     Open a monthly calendar and a clock with optional seconds from the Windows 11 taskbar
// @description:pl  Otwieraj z paska zadań Windows 11 miesięczny kalendarz i zegar z opcjonalnymi sekundami
// @version         1.2.0
// @author          WilluxOne
// @github          https://github.com/WilluxOne
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lgdi32 -lole32 -loleaut32 -luuid -ladvapi32 -lmsimg32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Classic Clock and Calendar

Click the taskbar clock for a monthly calendar and live local time. Click the date to return to
today. Use the wheel or Page Up and Page Down to browse months, arrow keys to select a day and Esc
to dismiss. Win+N opens Windows notifications.

The calendar starts on Monday. Choose English or Polish, 12/24-hour time, seconds, font size,
opacity and colors. System mode follows the Windows taskbar theme, including while open.

At opacity below 100%, the area behind the panel is sampled once on opening and blurred in memory.
Set opacity to 100% to disable sampling.

For standard Windows 11 x64 taskbars. The mod locates accessible clock buttons on primary and
secondary taskbars. If no clock is recognized, Windows handles the click. Disable other clock click
handlers before enabling this one.

In Windhawk, open **Settings**, adjust the options and select **Save settings**. Disable the mod to restore the original Windows behavior.

### Preview

Calendar panel running in a standalone Windows 11 window.

![Calendar – dark theme](https://raw.githubusercontent.com/WilluxOne/Windhawk-Extensions/3dc7d96c53a3cc98ccce05d48f1cc2f976d2fc51/images/1.2.0/en-dark-calendar.png)

![Calendar – light theme](https://raw.githubusercontent.com/WilluxOne/Windhawk-Extensions/3dc7d96c53a3cc98ccce05d48f1cc2f976d2fc51/images/1.2.0/en-light-calendar.png)

## Polski

Kliknij zegar na pasku zadań, aby otworzyć miesięczny kalendarz. Kliknięcie daty wraca do dzisiaj.
Kółko myszy oraz Page Up i Page Down zmieniają miesiąc. Strzałki wybierają dzień, a Esc zamyka
panel. Win+N otwiera powiadomienia Windows.

Tydzień zaczyna się w poniedziałek. Wybierz język, format czasu, sekundy, rozmiar pisma, krycie i
kolory. Motyw systemowy reaguje na zmiany także w otwartym panelu.

Przy kryciu poniżej 100% moduł przy otwieraniu pobiera fragment ekranu pod panelem i rozmywa go w
pamięci. Krycie 100% wyłącza pobieranie tła.

Moduł wykrywa zegary na standardowych paskach Windows 11 x64. Jeśli Windows nie udostępnia przycisku
zegara, kliknięcie obsługuje system. Wyłącz inne moduły zmieniające kliknięcie zegara.

W Windhawk otwórz **Ustawienia**, wybierz opcje i kliknij **Zapisz ustawienia**. Wyłączenie modułu przywróci standardowe działanie Windows.

### Podgląd

Panel kalendarza uruchomiony w osobnym oknie Windows 11.

![Kalendarz – ciemny motyw](https://raw.githubusercontent.com/WilluxOne/Windhawk-Extensions/3dc7d96c53a3cc98ccce05d48f1cc2f976d2fc51/images/1.2.0/pl-dark-calendar.png)

![Kalendarz – jasny motyw](https://raw.githubusercontent.com/WilluxOne/Windhawk-Extensions/3dc7d96c53a3cc98ccce05d48f1cc2f976d2fc51/images/1.2.0/pl-light-calendar.png)

Tak wygląda moduł w Eksploratorze Windows 11 w ciemnym motywie.

![Kalendarz w Eksploratorze Windows](https://raw.githubusercontent.com/WilluxOne/Windhawk-Extensions/3dc7d96c53a3cc98ccce05d48f1cc2f976d2fc51/images/1.2.0/pl-dark-calendar-explorer.png)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- language: auto
  $name: "Language"
  $name:pl: "Język"
  $description: "Use Polish on Polish Windows and English elsewhere, or select a language."
  $description:pl: "Automatycznie wybiera polski w polskim systemie Windows i angielski w pozostałych. Możesz też wybrać język ręcznie."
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
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windowsx.h>
#include <uiautomation.h>
#include <winrt/base.h>
#include <vector>
#include <mutex>
#include <chrono>
#include <atomic>
#include <algorithm>
#include <string>

namespace {
using namespace std::chrono;
constexpr wchar_t panelClass[] = L"WilluxOne.ClassicClockCalendar";
constexpr int width = 362, height = 490;
struct Preferences {
    bool pl = false, seconds = true, twelve = false;
    int theme = 0, size = 15, opacity = 74;
    COLORREF background = CLR_INVALID, accent = CLR_INVALID;
} prefs;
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
    auto p = Wh_GetStringSetting(key);
    std::wstring result(p);
    Wh_FreeStringSetting(p);
    return result;
}
void loadPreferences() {
    auto lang = setting(L"language");
    prefs.pl = lang == L"pl" ||
               (lang == L"auto" && PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_POLISH);
    auto theme = setting(L"theme");
    prefs.theme = theme == L"light" ? 1 : theme == L"dark" ? 2 : 0;
    auto format = setting(L"format");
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
    return prefs.pl ? L"pl-PL" : L"en-US";
}
PCWSTR title() {
    return prefs.pl ? L"Zegar i kalendarz" : L"Clock and calendar";
}
void timeText(const SYSTEMTIME& now, wchar_t (&buffer)[96]) {
    auto format = prefs.twelve ? (prefs.seconds ? L"h:mm:ss tt" : L"h:mm tt")
                               : (prefs.seconds ? L"HH:mm:ss" : L"HH:mm");
    GetTimeFormatEx(L"en-US", 0, &now, format, buffer, 96);
}
HWND taskbar{}, popup{};
UINT request{};
WNDPROC inputProc{};
PTP_TIMER startup{};
std::atomic<bool> closing{};
int dpi = 96, hover = -1;
year_month_day selected{}, today{};
year_month viewed{};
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
void resetDate() {
    SYSTEMTIME now;
    GetLocalTime(&now);
    today = selected = dateOf(now);
    viewed = today.year() / today.month();
}
sys_days gridStart() {
    sys_days first = viewed / 1;
    return first - days(weekday(first).iso_encoding() - 1);
}
void shiftMonth(int direction) {
    auto next = viewed + std::chrono::months{direction};
    if (int(next.year()) < 1601 || int(next.year()) > 9998)
        return;
    viewed = next;
    selected = viewed / std::min(selected.day(), (viewed / last).day());
}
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
    DrawTextW(dc, value, -1, &r, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | align);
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

void draw(HDC dc) {
    updateColors(prefs.theme == 0 && systemLight());
    SYSTEMTIME now;
    GetLocalTime(&now);
    if (today != dateOf(now)) {
        if (selected == today)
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
    HFONT large = font(std::min(prefs.twelve ? 43 : 53, prefs.size * 3), FW_LIGHT),
          normal = font(prefs.size), small = font(prefs.size - 2),
          bold = font(prefs.size, FW_SEMIBOLD);
    auto previous = SelectObject(dc, large);
    wchar_t buffer[96]{};
    timeText(now, buffer);
    text(dc, box(22, 12, 325, 60), buffer, white, DT_LEFT);
    SelectObject(dc, normal);
    GetDateFormatEx(locale(), 0, &now, prefs.pl ? L"d MMMM yyyy" : L"MMMM d, yyyy", buffer, 96,
                    nullptr);
    text(dc, box(25, 68, 323, 29), buffer, hover == 42 ? white : blue, DT_LEFT);
    fill(dc, box(1, 111, 360, 1), separator);
    SYSTEMTIME monthStart{};
    monthStart.wYear = int(viewed.year());
    monthStart.wMonth = unsigned(viewed.month());
    monthStart.wDay = 1;
    GetDateFormatEx(locale(), 0, &monthStart, L"MMMM yyyy", buffer, 96, nullptr);
    text(dc, box(25, 120, 221, 38), buffer, white, DT_LEFT);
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
    SelectObject(dc, small);
    for (int i = 0; i < 7; i++) {
        static constexpr const wchar_t* plDays[] = {L"Pn", L"Wt", L"Śr", L"Cz",
                                                    L"Pt", L"So", L"Nd"};
        static constexpr const wchar_t* enDays[] = {L"Mo", L"Tu", L"We", L"Th",
                                                    L"Fr", L"Sa", L"Su"};
        text(dc, box(13 + i * 48, 162, 48, 32), prefs.pl ? plDays[i] : enDays[i], white);
    }
    auto first = gridStart();
    for (int i = 0; i < 42; i++) {
        year_month_day date{first + days(i)};
        auto cell = box(14 + (i % 7) * 48, 193 + (i / 7) * 42, 46, 40);
        bool inMonth = date.month() == viewed.month();
        if (date == today)
            fill(dc, cell, active);
        if (i == hover && date != today)
            fill(dc, cell, hot);
        if (date == selected || date == today) {
            outline(dc, cell, date == today ? active : blue);
            InflateRect(&cell, -px(2), -px(2));
            outline(dc, cell, RGB(0, 0, 0));
        }
        SelectObject(dc, date == today ? bold : normal);
        swprintf_s(buffer, L"%u", unsigned(date.day()));
        text(dc, cell, buffer, date == today ? activeText : inMonth ? white : muted);
    }
    SelectObject(dc, normal);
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
    DeleteObject(large);
    DeleteObject(normal);
    DeleteObject(small);
    DeleteObject(bold);
}
int hit(LPARAM p) {
    int x = MulDiv(GET_X_LPARAM(p), 96, dpi), y = MulDiv(GET_Y_LPARAM(p), 96, dpi);
    if (y >= 192 && y < 444 && x >= 13 && x < 349)
        return (y - 192) / 42 * 7 + (x - 13) / 48;
    if (y >= 65 && y < 100)
        return 42;
    if (y >= 117 && y < 158 && x >= 253 && x < 349)
        return x < 301 ? 43 : 44;
    if (y >= 453 && x > 160)
        return 45;
    return -1;
}
void activate(HWND window, int action) {
    if (action == 42)
        resetDate();
    else if (action == 43 || action == 44)
        shiftMonth(action == 43 ? -1 : 1);
    else if (action >= 0 && action < 42) {
        selected = year_month_day{gridStart() + days(action)};
        viewed = selected.year() / selected.month();
    } else if (action == 45) {
        ShowWindow(window, SW_HIDE);
        INPUT keys[4]{};
        for (int i = 0; i < 4; i++) {
            keys[i].type = INPUT_KEYBOARD;
            keys[i].ki.wVk = (i == 0 || i == 3) ? VK_LWIN : 'N';
            if (i >= 2)
                keys[i].ki.dwFlags = KEYEVENTF_KEYUP;
        }
        SendInput(4, keys, sizeof(INPUT));
    }
    InvalidateRect(window, nullptr, FALSE);
}
LRESULT CALLBACK WindowProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_SETTINGCHANGE:
        case WM_THEMECHANGED:
        case WM_TIMER:
            if (IsWindowVisible(h))
                InvalidateRect(h, nullptr, FALSE);
            else
                KillTimer(h, 1);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_DESTROY:
            discardBackground();
            break;
        case WM_SHOWWINDOW:
            if (wp)
                SetTimer(h, 1, 1000, nullptr);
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
            ShowWindow(h, SW_HIDE);
            return 0;
        case WM_KEYDOWN:
            if (wp == VK_ESCAPE)
                ShowWindow(h, SW_HIDE);
            if (wp == VK_HOME)
                activate(h, 42);
            if (wp == VK_PRIOR || wp == VK_NEXT)
                activate(h, wp == VK_PRIOR ? 43 : 44);
            if (wp >= VK_LEFT && wp <= VK_DOWN) {
                int delta[] = {-1, -7, 1, 7};
                selected = year_month_day{sys_days(selected) + days(delta[wp - VK_LEFT])};
                viewed = selected.year() / selected.month();
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        case WM_MOUSEWHEEL:
            activate(h, GET_WHEEL_DELTA_WPARAM(wp) > 0 ? 43 : 44);
            return 0;
        case WM_DPICHANGED:
            return 0;
        case WM_DISPLAYCHANGE:
            ShowWindow(h, SW_HIDE);
            return 0;
        case WM_LBUTTONUP:
            activate(h, hit(lp));
            return 0;
        case WM_MOUSEMOVE: {
            int cell = hit(lp);
            SetCursor(LoadCursorW(nullptr, cell < 0 ? IDC_ARROW : IDC_HAND));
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
            auto bmp = CreateCompatibleBitmap(dc, px(width), px(height));
            auto old = SelectObject(back, bmp);
            draw(back);
            BitBlt(dc, 0, 0, px(width), px(height), back, 0, 0, SRCCOPY);
            SelectObject(back, old);
            DeleteObject(bmp);
            DeleteDC(back);
            EndPaint(h, &ps);
            return 0;
        }
    }
    return DefWindowProcW(h, msg, wp, lp);
}
void toggle(HWND source) {
    if (IsWindowVisible(popup)) {
        ShowWindow(popup, SW_HIDE);
        return;
    }
    if (GetTickCount64() - dismissed < 220)
        return;
    dpi = GetDpiForWindow(source);
    if (!dpi)
        return;
    MONITORINFO info{sizeof(info)};
    GetMonitorInfoW(MonitorFromWindow(source, MONITOR_DEFAULTTONEAREST), &info);
    dpi = std::min(dpi, MulDiv(info.rcWork.bottom - info.rcWork.top, 96, height));
    resetDate();
    hover = -1;
    dpi = std::min(dpi, MulDiv(info.rcWork.right - info.rcWork.left, 96, width));
    if (dpi <= 0)
        return;
    if (prefs.opacity < 100) {
        auto screen = GetDC(nullptr);
        prepareBackground(screen, info.rcWork.right - px(width), info.rcWork.bottom - px(height));
        if (screen)
            ReleaseDC(nullptr, screen);
    }
    SetWindowPos(popup, HWND_TOPMOST, info.rcWork.right - px(width),
                 info.rcWork.bottom - px(height), px(width), px(height), SWP_SHOWWINDOW);
    SetTimer(popup, 1, 1000, nullptr);
    SetForegroundWindow(popup);
    InvalidateRect(popup, nullptr, FALSE);
}
LRESULT CALLBACK TrayProc(HWND hwnd, UINT msg, WPARAM w, LPARAM l, DWORD_PTR) {
    if (msg != request)
        return DefSubclassProc(hwnd, msg, w, l);
    if (w == 1) {
        WNDCLASSW cls{};
        cls.lpfnWndProc = WindowProc;
        cls.lpszClassName = panelClass;
        cls.hInstance = GetModuleHandleW(nullptr);
        cls.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        if (!RegisterClassW(&cls))
            return 0;
        popup = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, panelClass, title(), WS_POPUP, 0,
                                0, 0, 0, nullptr, nullptr, cls.hInstance, nullptr);
        if (!popup)
            UnregisterClassW(panelClass, cls.hInstance);
        return popup != nullptr;
    }
    if (w == 2 && popup && !closing)
        toggle(reinterpret_cast<HWND>(l));
    if (w == 3) {
        if (popup)
            DestroyWindow(popup);
        popup = nullptr;
        UnregisterClassW(panelClass, GetModuleHandleW(nullptr));
    }
    return 0;
}
struct ClockArea {
    HWND bar;
    RECT bounds;
};
std::mutex areaLock;
std::vector<ClockArea> clocks;

// UI Automation can call back into Explorer. Query it only on a worker, never
// while handling pointer messages or holding the hit-test lock.
void readButtons(IUIAutomation* automation,
                 HWND bar,
                 IUIAutomationCondition* condition,
                 std::vector<ClockArea>& found) {
    winrt::com_ptr<IUIAutomationElement> root;
    if (FAILED(automation->ElementFromHandle(bar, root.put())) || !root)
        return;
    winrt::com_ptr<IUIAutomationElementArray> buttons;
    if (FAILED(root->FindAll(TreeScope_Descendants, condition, buttons.put())) || !buttons)
        return;
    int count = 0;
    buttons->get_Length(&count);
    for (int i = 0; i < count; i++) {
        winrt::com_ptr<IUIAutomationElement> button;
        if (FAILED(buttons->GetElement(i, button.put())) || !button)
            continue;
        BSTR name = nullptr;
        button->get_CurrentName(&name);
        bool hasTime = false;
        if (name) {
            int digits = 0;
            for (auto p = name; *p; p++)
                if (iswdigit(*p))
                    digits++;
            hasTime = digits >= 3 && (wcsstr(name, L":") || wcsstr(name, L".") ||
                                      wcsstr(name, L"Clock") || wcsstr(name, L"Zegar"));
        }
        SysFreeString(name);
        RECT bounds{};
        if (hasTime && SUCCEEDED(button->get_CurrentBoundingRectangle(&bounds)) &&
            !IsRectEmpty(&bounds)) {
            found.push_back({bar, bounds});
            return;
        }
    }
}
void refreshAreas() {
    winrt::com_ptr<IUIAutomation> automation;
    if (FAILED(CoCreateInstance(__uuidof(CUIAutomation), nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(automation.put()))))
        return;
    VARIANT id{};
    id.vt = VT_BSTR;
    id.bstrVal = SysAllocString(L"SystemTrayIcon");
    winrt::com_ptr<IUIAutomationCondition> match;
    auto hr = automation->CreatePropertyCondition(UIA_AutomationIdPropertyId, id, match.put());
    VariantClear(&id);
    if (FAILED(hr))
        return;
    std::vector<ClockArea> found;
    readButtons(automation.get(), taskbar, match.get(), found);
    HWND window = nullptr;
    while ((window = FindWindowExW(nullptr, window, L"Shell_SecondaryTrayWnd", nullptr))) {
        DWORD pid = 0;
        GetWindowThreadProcessId(window, &pid);
        if (pid == GetCurrentProcessId())
            readButtons(automation.get(), window, match.get(), found);
    }
    std::lock_guard guard(areaLock);
    clocks.swap(found);
}
bool inClock(HWND root, POINT pt) {
    std::lock_guard guard(areaLock);
    for (auto& area : clocks)
        if (area.bar == root && PtInRect(&area.bounds, pt))
            return true;
    return false;
}
LRESULT CALLBACK Input(HWND h, UINT msg, WPARAM w, LPARAM l) {
    if (msg == WM_POINTERDOWN && !closing && IS_POINTER_FIRSTBUTTON_WPARAM(w)) {
        HWND root = GetAncestor(h, GA_ROOT);
        POINT point{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
        if (inClock(root, point) &&
            PostMessageW(taskbar, request, 2, reinterpret_cast<LPARAM>(root)))
            return 0;
    }
    return inputProc(h, msg, w, l);
}
void retry(PTP_TIMER timer, int ms) {
    LARGE_INTEGER delay{};
    delay.QuadPart = -10000LL * ms;
    FILETIME when{delay.LowPart, static_cast<DWORD>(delay.HighPart)};
    if (!closing)
        SetThreadpoolTimer(timer, &when, 0, 0);
}
void CALLBACK Prepare(PTP_CALLBACK_INSTANCE, void*, PTP_TIMER timer) {
    if (closing)
        return;
    if (!taskbar) {
        HWND bar = FindWindowW(L"Shell_TrayWnd", nullptr);
        DWORD pid{};
        if (bar && GetWindowThreadProcessId(bar, &pid) && pid != GetCurrentProcessId())
            return;
        HWND bridge =
            bar ? FindWindowExW(bar, nullptr, L"Windows.UI.Composition.DesktopWindowContentBridge",
                                nullptr)
                : nullptr;
        HWND site = bridge ? FindWindowExW(bridge, nullptr,
                                           L"Windows.UI.Input.InputSite.WindowClass", nullptr)
                           : nullptr;
        if (!site) {
            retry(timer, 1500);
            return;
        }
        if (!WindhawkUtils::SetWindowSubclassFromAnyThread(bar, TrayProc, 0))
            return;
        taskbar = bar;
        if (!SendMessageW(bar, request, 1, 0))
            return;
        auto proc = reinterpret_cast<WNDPROC>(GetWindowLongPtrW(site, GWLP_WNDPROC));
        if (!proc || !WindhawkUtils::SetFunctionHook(proc, Input, &inputProc) ||
            !Wh_ApplyHookOperations())
            return;
    }
    auto init = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (SUCCEEDED(init)) {
        try {
            refreshAreas();
        } catch (...) {
            Wh_Log(L"Clock refresh failed");
        }
        CoUninitialize();
    }
    retry(timer, 3000);
}
}  // namespace
BOOL Wh_ModInit() {
    loadPreferences();
    request = RegisterWindowMessageW(L"WilluxOne.ClassicClockCalendar");
    if (!request)
        return FALSE;
    startup = CreateThreadpoolTimer(Prepare, nullptr, nullptr);
    return startup != nullptr;
}
BOOL Wh_ModSettingsChanged(BOOL* reload) {
    *reload = TRUE;
    return TRUE;
}
void Wh_ModAfterInit() {
    FILETIME now{};
    SetThreadpoolTimer(startup, &now, 0, 0);
}
void Wh_ModBeforeUninit() {
    closing = true;
    SetThreadpoolTimer(startup, nullptr, 0, 0);
    WaitForThreadpoolTimerCallbacks(startup, TRUE);
    SetThreadpoolTimer(startup, nullptr, 0, 0);
    CloseThreadpoolTimer(startup);
    if (taskbar && IsWindow(taskbar)) {
        SendMessageW(taskbar, request, 3, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(taskbar, TrayProc);
    }
}
void Wh_ModUninit() {}

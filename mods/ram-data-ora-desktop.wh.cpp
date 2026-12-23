// ==WindhawkMod==
// @id              ram-data-ora-desktop
// @name            Ram Desktop Date and Time
// @name:it-IT      Ram Data e Ora sul Desktop
// @description     Shows the date and time in a click-through topmost overlay, visible only while the desktop or taskbar is in the foreground
// @description:it-IT Mostra data e ora in un overlay click-through in primo piano, visibile solo quando desktop o barra delle applicazioni sono in primo piano
// @version         1.1
// @author          Ram ByteStoreTech
// @github          https://github.com/RamByteStoreTech
// @include         windhawk.exe
// @compilerOptions -lgdiplus -luser32 -lgdi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Ram Desktop Date and Time

Shows the **date and time** on the Windows desktop in a transparent,
**click-through** overlay: clicks pass through, so desktop icons stay
clickable. The overlay has no taskbar button. It is a topmost window that is
shown only while the desktop or the taskbar is in the foreground, and it
hides while another window is active.

![Illustrative preview of the overlay in the top-right corner of a desktop](https://raw.githubusercontent.com/RamByteStoreTech/windhawk-mods/ram-data-ora-desktop-assets/assets/ram-desktop-date-time-preview.svg)

*Illustrative preview (mockup), not a screenshot from a running Windows
desktop. It shows the default top-right position, translucent background,
seconds and weekday.*

## How it differs from the existing desktop clock mods

- **Desktop Clock & Weather** and **Desktop Live Overlay** draw behind the
  desktop icons. This mod instead draws a **topmost, click-through** window
  that is visible only while the desktop or taskbar is in the foreground, so
  the clock sits above the wallpaper and icons on the desktop, but does not
  stay on top of applications while you work in them.
- **Mond Desktop Clock** is a highly customizable typographic widget. This
  mod is intentionally simple: one corner preset, one text size and color,
  an optional translucent background, and no per-letter styling.
- There is **no weather**, no custom date/time pattern editing and no
  dragging: just the date and time, in your Windows locale by default (or a
  locale you choose, for example `it-IT` on a non-Italian system).

Known limitations: primary monitor only, and because visibility follows the
foreground window, clicking the taskbar (or the desktop on another monitor)
can briefly show the overlay above a maximized window on the primary
monitor.

## Settings
- **Position**: corner of the primary monitor (top/bottom, left/right).
- **Text size**: size of the time (the date is proportionally smaller).
- **Text color**: hexadecimal color, for example `#FFFFFF`.
- **Translucent background**: shows/hides the dark panel behind the text.
- **Background opacity**: 0-255.
- **24-hour format**: on = 13:45, off = 1:45 PM (the AM/PM designator comes
  from the selected locale).
- **Show seconds** and **Show weekday**: on/off.
- **Locale**: leave empty to use your Windows user locale; set a locale name
  such as `it-IT` or `en-US` to force another language for weekday and
  month names. An invalid locale falls back to the Windows user locale.
- **Margin**: distance from the chosen corner.

---

# Ram Data e Ora sul Desktop (Italiano)

Mostra **data e ora** sul desktop di Windows in un overlay trasparente e
**click-through**: i clic passano attraverso e le icone del desktop restano
cliccabili. L'overlay non ha un pulsante nella barra delle applicazioni. È
una finestra in primo piano visibile solo quando il desktop o la barra
delle applicazioni sono in primo piano, e si nasconde mentre un'altra
finestra è attiva.

A differenza di Desktop Clock & Weather e Desktop Live Overlay, che
disegnano dietro le icone del desktop, questo mod disegna sopra sfondo e
icone solo sul desktop, senza restare sopra le applicazioni. A differenza
di Mond Desktop Clock, è volutamente semplice: niente meteo, niente
personalizzazione lettera per lettera, solo data e ora nella lingua di
Windows (oppure in una lingua scelta, ad esempio `it-IT`).

Impostazioni: posizione (angolo del monitor principale), dimensione e
colore del testo, sfondo semitrasparente e sua opacità, formato 24 ore,
secondi, giorno della settimana, lingua (vuoto = lingua di Windows) e
margine dall'angolo scelto.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- position: top-right
  $name: Position
  $name:it-IT: Posizione
  $description: Corner of the primary monitor where the date and time are shown.
  $description:it-IT: Angolo del monitor principale in cui mostrare data e ora.
  $options:
  - top-left: Top left
  - top-right: Top right
  - bottom-left: Bottom left
  - bottom-right: Bottom right
  $options:it-IT:
  - top-left: Alto a sinistra
  - top-right: Alto a destra
  - bottom-left: Basso a sinistra
  - bottom-right: Basso a destra
- textSize: 42
  $name: Text size
  $name:it-IT: Dimensione testo
  $description: Size of the time in pixels at 96 DPI (16-120). The date scales proportionally.
  $description:it-IT: Grandezza dell'ora in pixel a 96 DPI (16-120). La data si adatta in proporzione.
- textColor: "#FFFFFF"
  $name: Text color
  $name:it-IT: Colore testo
  $description: Hexadecimal text color, for example #FFFFFF or #00E5FF.
  $description:it-IT: Colore esadecimale del testo, ad esempio #FFFFFF oppure #00E5FF.
- background: true
  $name: Translucent background
  $name:it-IT: Sfondo semitrasparente
  $description: Shows a dark translucent panel behind the date and time.
  $description:it-IT: Mostra un riquadro scuro semitrasparente dietro data e ora.
- backgroundOpacity: 120
  $name: Background opacity
  $name:it-IT: Opacità sfondo
  $description: Opacity of the background panel, from 0 (invisible) to 255 (solid).
  $description:it-IT: Opacità del riquadro di sfondo, da 0 (invisibile) a 255 (pieno).
- use24Hour: true
  $name: 24-hour format
  $name:it-IT: Formato 24 ore
  $description: On = 13:45, off = 1:45 PM, with the locale's AM/PM designator.
  $description:it-IT: Attivo = 13:45, disattivo = 1:45 PM, con l'indicatore AM/PM della lingua scelta.
- showSeconds: true
  $name: Show seconds
  $name:it-IT: Mostra secondi
  $description: Updates the time every second and shows the seconds.
  $description:it-IT: Aggiorna l'ora ogni secondo mostrando anche i secondi.
- showWeekday: true
  $name: Show weekday
  $name:it-IT: Mostra giorno della settimana
  $description: Includes the weekday in the date, for example Tuesday.
  $description:it-IT: Include il giorno della settimana nella data, ad esempio Martedì.
- locale: ""
  $name: Locale
  $name:it-IT: Lingua
  $description: Leave empty to use your Windows user locale. Set a locale name such as it-IT or en-US to force another language for weekday and month names.
  $description:it-IT: Lascia vuoto per usare la lingua di Windows. Imposta una lingua come it-IT o en-US per forzare un'altra lingua per giorni e mesi.
- margin: 24
  $name: Margin
  $name:it-IT: Margine
  $description: Distance in pixels from the chosen corner (0-200).
  $description:it-IT: Distanza in pixel dall'angolo scelto (0-200).
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <gdiplus.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwchar>
#include <mutex>
#include <string>

using namespace Gdiplus;

namespace {

constexpr UINT kMsgSettingsChanged = WM_APP + 1;
constexpr UINT_PTR kTimerId = 1;
constexpr wchar_t kClassName[] = L"RamDesktopDateTimeOverlay";

struct Settings {
    std::wstring position = L"top-right";
    int textSize = 42;
    BYTE red = 255;
    BYTE green = 255;
    BYTE blue = 255;
    bool background = true;
    int backgroundOpacity = 120;
    bool use24Hour = true;
    bool showSeconds = true;
    bool showWeekday = true;
    std::wstring locale;
    int margin = 24;
};

Settings g_settings;
std::mutex g_settingsMutex;
std::atomic<HWND> g_window{nullptr};
HANDLE g_thread = nullptr;
DWORD g_threadId = 0;
HANDLE g_queueReadyEvent = nullptr;
HINSTANCE g_instance = nullptr;
ULONG_PTR g_gdiplusToken = 0;
int g_lastRenderKey = -1;
bool g_visible = false;

int ClampInt(int value, int low, int high) {
    return std::max(low, std::min(value, high));
}

bool ParseHexColor(PCWSTR text, BYTE& red, BYTE& green, BYTE& blue) {
    if (*text == L'#') {
        ++text;
    }
    if (wcslen(text) != 6) {
        return false;
    }
    wchar_t* end = nullptr;
    unsigned long value = wcstoul(text, &end, 16);
    if (!end || *end != L'\0') {
        return false;
    }
    red = static_cast<BYTE>((value >> 16) & 0xFF);
    green = static_cast<BYTE>((value >> 8) & 0xFF);
    blue = static_cast<BYTE>(value & 0xFF);
    return true;
}

void LoadSettings() {
    Settings next;
    {
        auto position = WindhawkUtils::StringSetting::make(L"position");
        if (*position.get()) {
            next.position = position.get();
        }
    }

    next.textSize = ClampInt(Wh_GetIntSetting(L"textSize"), 16, 120);

    {
        auto color = WindhawkUtils::StringSetting::make(L"textColor");
        ParseHexColor(color.get(), next.red, next.green, next.blue);
    }

    next.background = Wh_GetIntSetting(L"background") != 0;
    next.backgroundOpacity =
        ClampInt(Wh_GetIntSetting(L"backgroundOpacity"), 0, 255);
    next.use24Hour = Wh_GetIntSetting(L"use24Hour") != 0;
    next.showSeconds = Wh_GetIntSetting(L"showSeconds") != 0;
    next.showWeekday = Wh_GetIntSetting(L"showWeekday") != 0;
    {
        auto locale = WindhawkUtils::StringSetting::make(L"locale");
        next.locale = locale.get();
    }
    next.margin = ClampInt(Wh_GetIntSetting(L"margin"), 0, 200);

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = next;
}

Settings CurrentSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

UINT WindowDpi(HWND window) {
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static GetDpiForWindow_t getDpiForWindow = []() {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        return user32 ? reinterpret_cast<GetDpiForWindow_t>(
                            GetProcAddress(user32, "GetDpiForWindow"))
                      : nullptr;
    }();
    if (getDpiForWindow && window) {
        UINT dpi = getDpiForWindow(window);
        if (dpi >= 72 && dpi <= 480) {
            return dpi;
        }
    }
    HDC dc = GetDC(nullptr);
    int dpi = dc ? GetDeviceCaps(dc, LOGPIXELSX) : 96;
    if (dc) {
        ReleaseDC(nullptr, dc);
    }
    return dpi > 0 ? static_cast<UINT>(dpi) : 96;
}

RECT PrimaryWorkArea() {
    POINT origin{0, 0};
    HMONITOR monitor = MonitorFromPoint(origin, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    if (monitor && GetMonitorInfoW(monitor, &info)) {
        return info.rcWork;
    }
    RECT fallback{0, 0, GetSystemMetrics(SM_CXSCREEN),
                  GetSystemMetrics(SM_CYSCREEN)};
    return fallback;
}

void FormatDateTime(const Settings& settings, std::wstring& timeText,
                    std::wstring& dateText) {
    SYSTEMTIME now{};
    GetLocalTime(&now);

    // Empty locale setting: the Windows user locale. A custom locale that
    // Windows rejects falls back to the user locale.
    PCWSTR locale = settings.locale.empty() ? LOCALE_NAME_USER_DEFAULT
                                             : settings.locale.c_str();

    const wchar_t* timePattern =
        settings.use24Hour
            ? (settings.showSeconds ? L"HH:mm:ss" : L"HH:mm")
            : (settings.showSeconds ? L"h:mm:ss tt" : L"h:mm tt");
    const wchar_t* datePattern =
        settings.showWeekday ? L"dddd d MMMM yyyy" : L"d MMMM yyyy";

    wchar_t buffer[256]{};
    if (GetTimeFormatEx(locale, 0, &now, timePattern, buffer,
                        ARRAYSIZE(buffer)) ||
        (locale != LOCALE_NAME_USER_DEFAULT &&
         GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &now, timePattern,
                         buffer, ARRAYSIZE(buffer)))) {
        timeText = buffer;
    }

    if (GetDateFormatEx(locale, 0, &now, datePattern, buffer,
                        ARRAYSIZE(buffer), nullptr) ||
        (locale != LOCALE_NAME_USER_DEFAULT &&
         GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &now, datePattern,
                         buffer, ARRAYSIZE(buffer), nullptr))) {
        dateText = buffer;
    }
}

void MakeRoundedRectPath(GraphicsPath& path, const RectF& rect, REAL radius) {
    REAL diameter = radius * 2;
    path.AddArc(rect.X, rect.Y, diameter, diameter, 180, 90);
    path.AddArc(rect.GetRight() - diameter, rect.Y, diameter, diameter, 270,
                90);
    path.AddArc(rect.GetRight() - diameter, rect.GetBottom() - diameter,
                diameter, diameter, 0, 90);
    path.AddArc(rect.X, rect.GetBottom() - diameter, diameter, diameter, 90,
                90);
    path.CloseFigure();
}

bool DesktopIsForeground() {
    HWND foreground = GetForegroundWindow();
    if (!foreground || foreground == g_window.load()) {
        return true;
    }
    wchar_t className[128]{};
    GetClassNameW(foreground, className, ARRAYSIZE(className));
    return wcscmp(className, L"Progman") == 0 ||
           wcscmp(className, L"WorkerW") == 0 ||
           wcscmp(className, L"Shell_TrayWnd") == 0 ||
           wcscmp(className, L"Shell_SecondaryTrayWnd") == 0 ||
           wcscmp(className, L"NotifyIconOverflowWindow") == 0;
}

void RenderOverlay(HWND window) {
    Settings settings = CurrentSettings();
    std::wstring timeText;
    std::wstring dateText;
    FormatDateTime(settings, timeText, dateText);

    const UINT dpi = WindowDpi(window);
    const REAL scale = static_cast<REAL>(dpi) / 96.0f;
    const REAL timeFontSize = settings.textSize * scale;
    const REAL dateFontSize = std::max(11.0f, timeFontSize * 0.48f);
    const REAL paddingX = 18.0f * scale;
    const REAL paddingY = 12.0f * scale;
    const REAL lineGap = 2.0f * scale;

    FontFamily family(L"Segoe UI");
    Font timeFont(&family, timeFontSize, FontStyleBold, UnitPixel);
    Font dateFont(&family, dateFontSize, FontStyleRegular, UnitPixel);

    HDC screenDc = GetDC(nullptr);
    if (!screenDc) {
        return;
    }
    {
        Graphics measure(screenDc);
        measure.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        RectF timeBounds;
        RectF dateBounds;
        measure.MeasureString(timeText.c_str(), -1, &timeFont, PointF(0, 0),
                              &timeBounds);
        measure.MeasureString(dateText.c_str(), -1, &dateFont, PointF(0, 0),
                              &dateBounds);

        const int width = static_cast<int>(
            std::ceil(std::max(timeBounds.Width, dateBounds.Width) +
                      paddingX * 2));
        const int height = static_cast<int>(
            std::ceil(timeBounds.Height + dateBounds.Height + lineGap +
                      paddingY * 2));

        BITMAPINFO bitmapInfo{};
        bitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bitmapInfo.bmiHeader.biWidth = width;
        bitmapInfo.bmiHeader.biHeight = -height;
        bitmapInfo.bmiHeader.biPlanes = 1;
        bitmapInfo.bmiHeader.biBitCount = 32;
        bitmapInfo.bmiHeader.biCompression = BI_RGB;

        void* bits = nullptr;
        HDC memoryDc = CreateCompatibleDC(screenDc);
        HBITMAP bitmap = CreateDIBSection(screenDc, &bitmapInfo,
                                          DIB_RGB_COLORS, &bits, nullptr, 0);
        if (memoryDc && bitmap) {
            HGDIOBJ oldBitmap = SelectObject(memoryDc, bitmap);
            {
                Graphics graphics(memoryDc);
                graphics.SetSmoothingMode(SmoothingModeAntiAlias);
                graphics.SetTextRenderingHint(
                    TextRenderingHintAntiAliasGridFit);
                graphics.Clear(Color(0, 0, 0, 0));

                if (settings.background &&
                    settings.backgroundOpacity > 0) {
                    RectF rect(0.5f, 0.5f, static_cast<REAL>(width - 1),
                               static_cast<REAL>(height - 1));
                    GraphicsPath path;
                    MakeRoundedRectPath(path, rect, 14.0f * scale);
                    SolidBrush backgroundBrush(Color(
                        static_cast<BYTE>(settings.backgroundOpacity), 10, 14,
                        22));
                    graphics.FillPath(&backgroundBrush, &path);
                    Pen borderPen(Color(70, 255, 255, 255), 1.0f);
                    graphics.DrawPath(&borderPen, &path);
                }

                SolidBrush shadowBrush(Color(160, 0, 0, 0));
                SolidBrush textBrush(
                    Color(255, settings.red, settings.green, settings.blue));
                StringFormat format;
                format.SetAlignment(StringAlignmentCenter);
                format.SetLineAlignment(StringAlignmentNear);

                RectF timeRect(0, paddingY, static_cast<REAL>(width),
                               timeBounds.Height + 4);
                RectF dateRect(0, paddingY + timeBounds.Height + lineGap,
                               static_cast<REAL>(width),
                               dateBounds.Height + 4);
                RectF shadowTime = timeRect;
                shadowTime.Offset(1.5f * scale, 1.5f * scale);
                RectF shadowDate = dateRect;
                shadowDate.Offset(1.0f * scale, 1.0f * scale);

                graphics.DrawString(timeText.c_str(), -1, &timeFont,
                                    shadowTime, &format, &shadowBrush);
                graphics.DrawString(dateText.c_str(), -1, &dateFont,
                                    shadowDate, &format, &shadowBrush);
                graphics.DrawString(timeText.c_str(), -1, &timeFont, timeRect,
                                    &format, &textBrush);
                graphics.DrawString(dateText.c_str(), -1, &dateFont, dateRect,
                                    &format, &textBrush);
            }

            RECT work = PrimaryWorkArea();
            const int margin =
                static_cast<int>(std::lround(settings.margin * scale));
            int x = work.left + margin;
            int y = work.top + margin;
            if (settings.position == L"top-right" ||
                settings.position == L"bottom-right") {
                x = work.right - width - margin;
            }
            if (settings.position == L"bottom-left" ||
                settings.position == L"bottom-right") {
                y = work.bottom - height - margin;
            }

            POINT destination{x, y};
            POINT source{0, 0};
            SIZE size{width, height};
            BLENDFUNCTION blend{};
            blend.BlendOp = AC_SRC_OVER;
            blend.SourceConstantAlpha = 255;
            blend.AlphaFormat = AC_SRC_ALPHA;
            UpdateLayeredWindow(window, screenDc, &destination, &size,
                                memoryDc, &source, 0, &blend, ULW_ALPHA);

            SelectObject(memoryDc, oldBitmap);
        }
        if (bitmap) {
            DeleteObject(bitmap);
        }
        if (memoryDc) {
            DeleteDC(memoryDc);
        }
    }
    ReleaseDC(nullptr, screenDc);
}

void UpdateVisibilityAndContent(HWND window, bool forceRender) {
    const bool shouldShow = DesktopIsForeground();
    if (shouldShow != g_visible) {
        g_visible = shouldShow;
        ShowWindow(window, shouldShow ? SW_SHOWNOACTIVATE : SW_HIDE);
        if (shouldShow) {
            SetWindowPos(window, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            forceRender = true;
        }
    }

    if (!shouldShow) {
        return;
    }

    SYSTEMTIME now{};
    GetLocalTime(&now);
    // Repaint once per second only when seconds are shown; otherwise once
    // per minute is enough.
    const int renderKey =
        now.wHour * 3600 + now.wMinute * 60 +
        (CurrentSettings().showSeconds ? now.wSecond : 0);
    if (forceRender || renderKey != g_lastRenderKey) {
        g_lastRenderKey = renderKey;
        RenderOverlay(window);
    }
}

LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam,
                            LPARAM lParam) {
    switch (message) {
        case WM_TIMER:
            if (wParam == kTimerId) {
                UpdateVisibilityAndContent(window, false);
            }
            return 0;
        case kMsgSettingsChanged:
            g_lastRenderKey = -1;
            UpdateVisibilityAndContent(window, true);
            return 0;
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            g_lastRenderKey = -1;
            UpdateVisibilityAndContent(window, true);
            return 0;
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_DESTROY:
            KillTimer(window, kTimerId);
            PostQuitMessage(0);
            return 0;
        default:
            return DefWindowProcW(window, message, wParam, lParam);
    }
}

DWORD WINAPI OverlayThread(void*) {
    // Create this thread's message queue first, so WhTool_ModUninit can
    // always deliver WM_QUIT with PostThreadMessageW.
    MSG message{};
    PeekMessageW(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent(g_queueReadyEvent);

    GdiplusStartupInput startupInput;
    if (GdiplusStartup(&g_gdiplusToken, &startupInput, nullptr) != Ok) {
        Wh_Log(L"Ram Desktop Date and Time: GDI+ startup failed");
        return 0;
    }

    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = g_instance;
    windowClass.lpszClassName = kClassName;
    const bool classRegistered = RegisterClassExW(&windowClass) != 0;
    if (!classRegistered &&
        GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        Wh_Log(L"Ram Desktop Date and Time: RegisterClassEx failed, "
               L"error=%lu",
               GetLastError());
        GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
        return 0;
    }

    HWND window = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW |
            WS_EX_NOACTIVATE | WS_EX_TOPMOST,
        kClassName, L"Ram Desktop Date and Time", WS_POPUP, 0, 0, 10, 10,
        nullptr, nullptr, g_instance, nullptr);
    g_window.store(window);

    if (!window) {
        Wh_Log(L"Ram Desktop Date and Time: CreateWindowEx failed, "
               L"error=%lu",
               GetLastError());
        if (classRegistered) {
            UnregisterClassW(kClassName, g_instance);
        }
        GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
        return 0;
    }

    SetTimer(window, kTimerId, 250, nullptr);
    UpdateVisibilityAndContent(window, true);

    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    DestroyWindow(window);
    g_window.store(nullptr);
    if (classRegistered) {
        UnregisterClassW(kClassName, g_instance);
    }
    GdiplusShutdown(g_gdiplusToken);
    g_gdiplusToken = 0;
    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    Wh_Log(L"Ram Desktop Date and Time: init");
    if (!GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&g_instance), &g_instance)) {
        Wh_Log(L"Ram Desktop Date and Time: GetModuleHandleEx failed");
        return FALSE;
    }

    LoadSettings();

    g_queueReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_queueReadyEvent) {
        Wh_Log(L"Ram Desktop Date and Time: CreateEvent failed, error=%lu",
               GetLastError());
        return FALSE;
    }

    g_thread = CreateThread(nullptr, 0, OverlayThread, nullptr, 0,
                            &g_threadId);
    if (!g_thread) {
        Wh_Log(L"Ram Desktop Date and Time: CreateThread failed, "
               L"error=%lu",
               GetLastError());
        CloseHandle(g_queueReadyEvent);
        g_queueReadyEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModUninit() {
    Wh_Log(L"Ram Desktop Date and Time: uninit");
    if (g_thread) {
        // Wait until the thread has a message queue (or has already
        // exited), then ask it to quit and wait without a timeout: the
        // thread must be gone before the mod is unloaded.
        HANDLE handles[] = {g_queueReadyEvent, g_thread};
        WaitForMultipleObjects(ARRAYSIZE(handles), handles, FALSE, INFINITE);
        PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
        g_threadId = 0;
    }
    if (g_queueReadyEvent) {
        CloseHandle(g_queueReadyEvent);
        g_queueReadyEvent = nullptr;
    }
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
    if (HWND window = g_window.load()) {
        PostMessageW(window, kMsgSettingsChanged, 0, 0);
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

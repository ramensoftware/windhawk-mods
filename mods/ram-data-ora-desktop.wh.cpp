// ==WindhawkMod==
// @id              ram-data-ora-desktop
// @name            Ram Data ed Ora sul Desktop
// @description     Mostra data e ora italiane sul Desktop con overlay trasparente che non blocca i clic
// @version         1.0
// @author          Ram ByteStoreTech
// @github          https://github.com/RamByteStoreTech
// @include         explorer.exe
// @compilerOptions -lgdiplus -luser32 -lgdi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Ram Data ed Ora sul Desktop

Mostra **data e ora italiane** direttamente sul Desktop di Windows, in un
riquadro trasparente e **click-through**: i clic passano attraverso e le icone
del Desktop restano cliccabili. L'overlay non compare nella barra delle
applicazioni e si nasconde quando un'altra finestra è in primo piano.

## Impostazioni
- **Posizione**: angolo del monitor principale (alto/basso, sinistra/destra).
- **Dimensione testo**: grandezza dell'ora (la data è proporzionalmente più piccola).
- **Colore testo**: colore esadecimale, ad esempio `#FFFFFF`.
- **Sfondo semitrasparente**: attiva/disattiva il riquadro scuro dietro il testo.
- **Opacità sfondo**: 0-255.
- **Formato 24 ore**: attivo = 13:45, disattivo = 1:45 PM.
- **Mostra secondi** e **Mostra giorno della settimana**: on/off.
- **Margine**: distanza dall'angolo scelto.

---

# Ram Date and Time on Desktop (English)

Shows the **Italian date and time** on the Windows desktop in a transparent,
**click-through** overlay: clicks pass through and desktop icons stay
clickable. The overlay has no taskbar button and hides while another window
is in the foreground. Position, text size, color, translucent background,
24-hour format, seconds and weekday are configurable in the mod settings.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- position: top-right
  $name: Posizione / Position
  $description: Angolo del monitor principale in cui mostrare data e ora.
  $options:
  - top-left: Alto a sinistra
  - top-right: Alto a destra
  - bottom-left: Basso a sinistra
  - bottom-right: Basso a destra
- textSize: 42
  $name: Dimensione testo / Text size
  $description: Grandezza dell'ora in pixel a 96 DPI (16-120). La data si adatta in proporzione.
- textColor: "#FFFFFF"
  $name: Colore testo / Text color
  $description: Colore esadecimale del testo, ad esempio #FFFFFF oppure #00E5FF.
- background: true
  $name: Sfondo semitrasparente / Translucent background
  $description: Mostra un riquadro scuro semitrasparente dietro data e ora.
- backgroundOpacity: 120
  $name: Opacità sfondo / Background opacity
  $description: Opacità del riquadro di sfondo, da 0 (invisibile) a 255 (pieno).
- use24Hour: true
  $name: Formato 24 ore / 24-hour format
  $description: Attivo = 13:45, disattivo = 1:45 PM.
- showSeconds: true
  $name: Mostra secondi / Show seconds
  $description: Aggiorna l'ora ogni secondo mostrando anche i secondi.
- showWeekday: true
  $name: Mostra giorno della settimana / Show weekday
  $description: Include il giorno della settimana nella data, ad esempio Martedì.
- margin: 24
  $name: Margine / Margin
  $description: Distanza in pixel dall'angolo scelto (0-200).
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <gdiplus.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwchar>
#include <cstdio>
#include <mutex>
#include <string>

using namespace Gdiplus;

namespace {

constexpr UINT kMsgSettingsChanged = WM_APP + 1;
constexpr UINT_PTR kTimerId = 1;
constexpr wchar_t kClassName[] = L"RamDataOraDesktopOverlay";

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
    int margin = 24;
};

Settings g_settings;
std::mutex g_settingsMutex;
std::atomic<bool> g_running{false};
HWND g_window = nullptr;
HANDLE g_thread = nullptr;
DWORD g_threadId = 0;
ULONG_PTR g_gdiplusToken = 0;
int g_lastSecond = -1;
bool g_visible = false;

int ClampInt(int value, int low, int high) {
    return std::max(low, std::min(value, high));
}

bool ParseHexColor(PCWSTR text, BYTE& red, BYTE& green, BYTE& blue) {
    if (!text) {
        return false;
    }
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
    PCWSTR position = Wh_GetStringSetting(L"position");
    if (position && *position) {
        next.position = position;
    }
    Wh_FreeStringSetting(position);

    next.textSize = ClampInt(Wh_GetIntSetting(L"textSize"), 16, 120);

    PCWSTR color = Wh_GetStringSetting(L"textColor");
    ParseHexColor(color, next.red, next.green, next.blue);
    Wh_FreeStringSetting(color);

    next.background = Wh_GetIntSetting(L"background") != 0;
    next.backgroundOpacity =
        ClampInt(Wh_GetIntSetting(L"backgroundOpacity"), 0, 255);
    next.use24Hour = Wh_GetIntSetting(L"use24Hour") != 0;
    next.showSeconds = Wh_GetIntSetting(L"showSeconds") != 0;
    next.showWeekday = Wh_GetIntSetting(L"showWeekday") != 0;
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
    static const wchar_t* kWeekdays[] = {L"Domenica", L"Lunedì", L"Martedì",
                                         L"Mercoledì", L"Giovedì", L"Venerdì",
                                         L"Sabato"};
    static const wchar_t* kMonths[] = {
        L"gennaio", L"febbraio", L"marzo",     L"aprile",
        L"maggio",  L"giugno",   L"luglio",    L"agosto",
        L"settembre", L"ottobre", L"novembre", L"dicembre"};

    SYSTEMTIME now{};
    GetLocalTime(&now);

    wchar_t buffer[128]{};
    if (settings.use24Hour) {
        if (settings.showSeconds) {
            swprintf_s(buffer, L"%02u:%02u:%02u", now.wHour, now.wMinute,
                       now.wSecond);
        } else {
            swprintf_s(buffer, L"%02u:%02u", now.wHour, now.wMinute);
        }
    } else {
        unsigned hour12 = now.wHour % 12;
        if (hour12 == 0) {
            hour12 = 12;
        }
        const wchar_t* suffix = now.wHour < 12 ? L"AM" : L"PM";
        if (settings.showSeconds) {
            swprintf_s(buffer, L"%u:%02u:%02u %s", hour12, now.wMinute,
                       now.wSecond, suffix);
        } else {
            swprintf_s(buffer, L"%u:%02u %s", hour12, now.wMinute, suffix);
        }
    }
    timeText = buffer;

    if (settings.showWeekday) {
        swprintf_s(buffer, L"%s %u %s %u", kWeekdays[now.wDayOfWeek % 7],
                   now.wDay, kMonths[(now.wMonth - 1) % 12], now.wYear);
    } else {
        swprintf_s(buffer, L"%u %s %u", now.wDay,
                   kMonths[(now.wMonth - 1) % 12], now.wYear);
    }
    dateText = buffer;
}

GraphicsPath* RoundedRectPath(const RectF& rect, REAL radius) {
    auto* path = new GraphicsPath();
    REAL diameter = radius * 2;
    path->AddArc(rect.X, rect.Y, diameter, diameter, 180, 90);
    path->AddArc(rect.GetRight() - diameter, rect.Y, diameter, diameter, 270,
                 90);
    path->AddArc(rect.GetRight() - diameter, rect.GetBottom() - diameter,
                 diameter, diameter, 0, 90);
    path->AddArc(rect.X, rect.GetBottom() - diameter, diameter, diameter, 90,
                 90);
    path->CloseFigure();
    return path;
}

bool DesktopIsForeground() {
    HWND foreground = GetForegroundWindow();
    if (!foreground || foreground == g_window) {
        return true;
    }
    wchar_t className[128]{};
    GetClassNameW(foreground, className, ARRAYSIZE(className));
    return wcscmp(className, L"Progman") == 0 ||
           wcscmp(className, L"WorkerW") == 0 ||
           wcscmp(className, L"Shell_TrayWnd") == 0 ||
           wcscmp(className, L"Shell_SecondaryTrayWnd") == 0 ||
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

    // Misura il testo su un DC temporaneo.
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
                    GraphicsPath* path =
                        RoundedRectPath(rect, 14.0f * scale);
                    SolidBrush backgroundBrush(Color(
                        static_cast<BYTE>(settings.backgroundOpacity), 10, 14,
                        22));
                    graphics.FillPath(&backgroundBrush, path);
                    Pen borderPen(Color(70, 255, 255, 255), 1.0f);
                    graphics.DrawPath(&borderPen, path);
                    delete path;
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

    SYSTEMTIME now{};
    GetLocalTime(&now);
    if (shouldShow && (forceRender || now.wSecond != g_lastSecond)) {
        g_lastSecond = now.wSecond;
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
            g_lastSecond = -1;
            UpdateVisibilityAndContent(window, true);
            return 0;
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            g_lastSecond = -1;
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
    GdiplusStartupInput startupInput;
    if (GdiplusStartup(&g_gdiplusToken, &startupInput, nullptr) != Ok) {
        Wh_Log(L"Ram Data ed Ora: GDI+ startup failed");
        return 0;
    }

    HINSTANCE instance = GetModuleHandleW(nullptr);
    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = kClassName;
    RegisterClassExW(&windowClass);

    g_window = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW |
            WS_EX_NOACTIVATE | WS_EX_TOPMOST,
        kClassName, L"Ram Data ed Ora sul Desktop", WS_POPUP, 0, 0, 10, 10,
        nullptr, nullptr, instance, nullptr);

    if (!g_window) {
        Wh_Log(L"Ram Data ed Ora: CreateWindowEx failed, error=%lu",
               GetLastError());
        UnregisterClassW(kClassName, instance);
        GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
        return 0;
    }

    SetTimer(g_window, kTimerId, 250, nullptr);
    UpdateVisibilityAndContent(g_window, true);

    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    if (g_window) {
        DestroyWindow(g_window);
        g_window = nullptr;
    }
    UnregisterClassW(kClassName, instance);
    GdiplusShutdown(g_gdiplusToken);
    g_gdiplusToken = 0;
    return 0;
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Ram Data ed Ora sul Desktop: init");
    LoadSettings();
    g_running = true;
    g_thread = CreateThread(nullptr, 0, OverlayThread, nullptr, 0,
                            &g_threadId);
    if (!g_thread) {
        g_running = false;
        Wh_Log(L"Ram Data ed Ora: CreateThread failed, error=%lu",
               GetLastError());
        return FALSE;
    }
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Ram Data ed Ora sul Desktop: uninit");
    g_running = false;
    if (g_thread) {
        PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, 3000);
        CloseHandle(g_thread);
        g_thread = nullptr;
        g_threadId = 0;
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (g_window) {
        PostMessageW(g_window, kMsgSettingsChanged, 0, 0);
    }
}

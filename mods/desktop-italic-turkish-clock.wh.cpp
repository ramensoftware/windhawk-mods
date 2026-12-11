// ==WindhawkMod==
// @id              desktop-italic-turkish-clock
// @name            Desktop Italic Turkish Clock
// @description     Displays a transparent, italic desktop clock with Turkish/English date and corner alignment
// @version         1.6
// @author          Yusufipiromex + Gemini
// @include         explorer.exe
// @compilerOptions -lgdi32 -luser32
// @github          https://github.com/ysfmutlu
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop Italic Turkish Clock

Displays a lightweight, transparent, italic clock and date on the desktop
layer without external apps.

## Settings

- **Corner Position**: Choose between **Top Left (Sol Üst)**, **Top Right (Sağ Üst)**, **Bottom Left (Sol Alt)**, and **Bottom Right (Sağ Alt)**.
- **Lagune**: Choose between **English** and **Türkçe** for date formatting.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- corner: bottom-left
  $name: Corner position / Konum
  $description: Choose which corner of the desktop to place the clock in.
  $options:
  - top-left: Top Left (Sol Üst)
  - top-right: Top Right (Sağ Üst)
  - bottom-left: Bottom Left (Sol Alt)
  - bottom-right: Bottom Right (Sağ Alt)
- lagune: turkce
  $name: Lagune
  $description: Select date language (English or Türkçe).
  $options:
  - english: English
  - turkce: Türkçe
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <wchar.h>
#include <string>
#include <thread>
#include <atomic>
#include <optional>

EXTERN_C IMAGE_DOS_HEADER __ImageBase;

std::atomic<HWND> g_hWnd;
std::atomic<bool> g_running{false};
[[clang::no_destroy]] std::optional<std::thread> g_uiThread;

const wchar_t* GUNLER_TR[] = {
    L"Pazar", L"Pazartesi", L"Salı", L"Çarşamba",
    L"Perşembe", L"Cuma", L"Cumartesi"
};

const wchar_t* AYLAR_TR[] = {
    L"Ocak", L"Şubat", L"Mart", L"Nisan", L"Mayıs", L"Haziran",
    L"Temmuz", L"Ağustos", L"Eylül", L"Ekim", L"Kasım", L"Aralık"
};

const wchar_t* DAYS_EN[] = {
    L"Sunday", L"Monday", L"Tuesday", L"Wednesday",
    L"Thursday", L"Friday", L"Saturday"
};

const wchar_t* MONTHS_EN[] = {
    L"January", L"February", L"March", L"April", L"May", L"June",
    L"July", L"August", L"September", L"October", L"November", L"December"
};

std::wstring GetCornerSetting() {
    PCWSTR val = Wh_GetStringSetting(L"corner");
    std::wstring result = val ? val : L"bottom-left";
    Wh_FreeStringSetting(val);
    return result;
}

std::wstring GetLaguneSetting() {
    PCWSTR val = Wh_GetStringSetting(L"lagune");
    std::wstring result = val ? val : L"turkce";
    Wh_FreeStringSetting(val);
    return result;
}

void UpdatePosition(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;

    int width = 540;
    int height = 140;
    int margin = 14;
    int bottomSafePad = 14; // Görev çubuğuna girmemesi için ekstra alt pay

    RECT workArea = {};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0);

    std::wstring corner = GetCornerSetting();
    int posX = workArea.left + margin;
    int posY = workArea.bottom - height - margin - bottomSafePad;

    if (corner == L"top-left") {
        posX = workArea.left + margin;
        posY = workArea.top + margin;
    } else if (corner == L"top-right") {
        posX = workArea.right - width - margin;
        posY = workArea.top + margin;
    } else if (corner == L"bottom-right") {
        posX = workArea.right - width - margin;
        posY = workArea.bottom - height - margin - bottomSafePad;
    } else {
        posX = workArea.left + margin;
        posY = workArea.bottom - height - margin - bottomSafePad;
    }

    SetWindowPos(hwnd, NULL, posX, posY, width, height,
                 SWP_NOZORDER | SWP_NOACTIVATE);
}

void DrawClock(HWND hwnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);

    RECT clientRect;
    GetClientRect(hwnd, &clientRect);

    HBRUSH bgBrush = CreateSolidBrush(RGB(1, 1, 1));
    FillRect(hdc, &clientRect, bgBrush);
    DeleteObject(bgBrush);

    SetBkMode(hdc, TRANSPARENT);

    SYSTEMTIME st;
    GetLocalTime(&st);

    wchar_t timeStr[32];
    swprintf_s(timeStr, L"%02d:%02d", st.wHour, st.wMinute);

    std::wstring lagune = GetLaguneSetting();
    wchar_t dateStr[96];

    if (lagune == L"english") {
        swprintf_s(dateStr, L"%s %d, %d, %s",
            MONTHS_EN[st.wMonth - 1], st.wDay, st.wYear, DAYS_EN[st.wDayOfWeek]);
    } else {
        swprintf_s(dateStr, L"%d %s %d, %s",
            st.wDay, AYLAR_TR[st.wMonth - 1], st.wYear, GUNLER_TR[st.wDayOfWeek]);
    }

    std::wstring corner = GetCornerSetting();
    bool alignRight = (corner == L"top-right" || corner == L"bottom-right");
    bool alignBottom = (corner == L"bottom-left" || corner == L"bottom-right");

    HFONT hFontTime = CreateFontW(
        72, 0, 0, 0, FW_LIGHT, TRUE, FALSE, FALSE,
        TURKISH_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI"
    );

    HFONT hFontDate = CreateFontW(
        22, 0, 0, 0, FW_NORMAL, TRUE, FALSE, FALSE,
        TURKISH_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI"
    );

    int innerPad = 6;
    int timeHeight = 82;
    int dateHeight = 34;

    RECT timeShadowRect = clientRect;
    RECT timeMainRect = clientRect;
    RECT dateShadowRect = clientRect;
    RECT dateMainRect = clientRect;

    UINT horizFlag = alignRight ? DT_RIGHT : DT_LEFT;

    if (alignBottom) {
        dateMainRect.left = clientRect.left + innerPad;
        dateMainRect.right = clientRect.right - innerPad;
        dateMainRect.bottom = clientRect.bottom - innerPad;
        dateMainRect.top = dateMainRect.bottom - dateHeight;

        timeMainRect.left = clientRect.left + innerPad;
        timeMainRect.right = clientRect.right - innerPad;
        timeMainRect.bottom = dateMainRect.top - 2;
        timeMainRect.top = timeMainRect.bottom - timeHeight;
    } else {
        timeMainRect.left = clientRect.left + innerPad;
        timeMainRect.right = clientRect.right - innerPad;
        timeMainRect.top = clientRect.top + innerPad;
        timeMainRect.bottom = timeMainRect.top + timeHeight;

        dateMainRect.left = clientRect.left + innerPad;
        dateMainRect.right = clientRect.right - innerPad;
        dateMainRect.top = timeMainRect.bottom + 2;
        dateMainRect.bottom = dateMainRect.top + dateHeight;
    }

    timeShadowRect = timeMainRect;
    OffsetRect(&timeShadowRect, 2, 2);

    dateShadowRect = dateMainRect;
    OffsetRect(&dateShadowRect, 2, 2);

    UINT drawFlags = horizFlag | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX;

    HFONT oldFont = (HFONT)SelectObject(hdc, hFontTime);
    SetTextColor(hdc, RGB(20, 20, 20));
    DrawTextW(hdc, timeStr, -1, &timeShadowRect, drawFlags);
    SetTextColor(hdc, RGB(255, 255, 255));
    DrawTextW(hdc, timeStr, -1, &timeMainRect, drawFlags);

    SelectObject(hdc, hFontDate);
    SetTextColor(hdc, RGB(20, 20, 20));
    DrawTextW(hdc, dateStr, -1, &dateShadowRect, drawFlags);
    SetTextColor(hdc, RGB(230, 230, 230));
    DrawTextW(hdc, dateStr, -1, &dateMainRect, drawFlags);

    SelectObject(hdc, oldFont);
    DeleteObject(hFontTime);
    DeleteObject(hFontDate);

    EndPaint(hwnd, &ps);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_APP + 1:
        case WM_DISPLAYCHANGE:
        case WM_SETTINGCHANGE:
            UpdatePosition(hwnd);
            InvalidateRect(hwnd, NULL, TRUE);
            return 0;
        case WM_PAINT:
            DrawClock(hwnd);
            return 0;
        case WM_TIMER:
            UpdatePosition(hwnd);
            InvalidateRect(hwnd, NULL, TRUE);
            return 0;
        case WM_DESTROY:
            g_hWnd = nullptr;
            KillTimer(hwnd, 1);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void WindowLoop() {
    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = (HINSTANCE)&__ImageBase;
    wc.lpszClassName = L"WindhawkDesktopTurkishClockClass";
    if (!RegisterClassW(&wc)) {
        Wh_Log(L"RegisterClassW failed: %u", GetLastError());
        return;
    }

    HWND hWnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        wc.lpszClassName, L"DesktopTurkishClock",
        WS_POPUP | WS_VISIBLE,
        0, 0, 540, 140,
        NULL, NULL, wc.hInstance, NULL
    );
    if (hWnd) {
        g_hWnd = hWnd;

        SetLayeredWindowAttributes(hWnd, RGB(1, 1, 1), 0, LWA_COLORKEY);

        HWND hProgman = FindWindowW(L"Progman", NULL);
        if (hProgman) {
            SetWindowLongPtrW(hWnd, GWLP_HWNDPARENT, (LONG_PTR)hProgman);
        }

        UpdatePosition(hWnd);
        SetTimer(hWnd, 1, 1000, NULL);

        MSG msg;
        while (g_running && GetMessageW(&msg, NULL, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        if (g_hWnd) {
            DestroyWindow(hWnd);
        }
    }

    UnregisterClassW(wc.lpszClassName, wc.hInstance);
}

BOOL Wh_ModInit() {
    g_running = true;
    g_uiThread.emplace(WindowLoop);
    return TRUE;
}

void Wh_ModSettingsChanged() {
    if (HWND hwnd = g_hWnd) {
        PostMessageW(hwnd, WM_APP + 1, 0, 0);
    }
}

void Wh_ModUninit() {
    g_running = false;
    if (HWND hWnd = g_hWnd) {
        PostMessageW(hWnd, WM_CLOSE, 0, 0);
    }
    if (g_uiThread.has_value() && g_uiThread->joinable()) {
        g_uiThread->join();
    }
    g_uiThread.reset();
}

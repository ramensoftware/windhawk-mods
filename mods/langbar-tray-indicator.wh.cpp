// ==WindhawkMod==
// @id              langbar-tray-indicator
// @name            Dock Language Bar to tray
// @description     Shows the keyboard layout as a tray icon and hides the floating language bar. Left-click on the icon shows the language bar's own language menu.
// @description:ru-RU Показывает раскладку значком в трее и скрывает плавающую языковую панель. Левый клик по значку показывает штатное меню выбора языка языковой панели
// @author          Anixx
// @github          https://github.com/Anixx
// @version         1.0.0
// @include         ctfmon.exe
// @compilerOptions -lgdi32 -luser32 -lshell32 -ldwmapi -ladvapi32 -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
Shows the keyboard layout indicator in tray, with the classic Win32 layout selection menu from the Labguage Bar.
Effectively this means docking the Language Bar interface into the tray area. 

Unlike other layout indicator mods this one does not go out of sync with current layout in elevated windows.
This mod should work with any taskbar variant that shows system tray icons.
For this mod to have effect you have to make sure the Language Bar is active in Windows settings.

![screenshot](https://i.imgur.com/JFSmEfm.png)
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <shellapi.h>
#include <dwmapi.h>
#include <wctype.h>
#include <wchar.h>
#include <stdlib.h>
#include <string.h>
#include <atomic>

#define DWMWA_CLOAK 13
#define DWMWA_CLOAKED 14

static const wchar_t kBarClass[] = L"CiceroUIWndFrame";
static const wchar_t kBarTitle[] = L"TF_FloatingLangBar_WndTitle";
static const wchar_t kWndClass[] = L"WH_LangBarTrayIndicatorWnd";
static const wchar_t kFontName[] = L"Tahoma";
static const int kFontWeight = FW_NORMAL;

enum {
    WM_TEXT = WM_APP + 1,
    WM_SYNC = WM_APP + 2,
    WM_TRAYICON = WM_APP + 3,
};

// ---------------------------------------------------------------- state
static std::atomic<HWND> g_hwnd{nullptr};
static std::atomic<bool> g_quit{false};
static HWND volatile g_bar = nullptr;
static DWORD volatile g_barThread = 0;
static HANDLE g_thread = nullptr;
static HANDLE g_readyEvent = nullptr;
static HWINEVENTHOOK g_hookBar = nullptr;
static HWINEVENTHOOK g_hookFg = nullptr;
static HWND g_lastFg = nullptr;
static SRWLOCK g_textLock = SRWLOCK_INIT;  // g_text
static wchar_t g_text[3] = L"";            // последний перехваченный текст панели
static wchar_t g_iconText[3] = L"";  // текст на текущем значке
static bool g_iconLight = false;
static wchar_t g_lastTip[128] = L"";
static bool g_iconAdded = false;
static bool g_iconV4 = false;               // NOTIFYICON_VERSION_4 включена
static volatile bool g_hideFailed = false;  // последняя попытка скрыть панель не удалась
static bool g_prevVisible = false;
static bool g_addFailed = false;
static DWORD g_addFailTick = 0;
static volatile LONG g_syncPosted = 0;
static volatile bool g_capturing = false;
static DWORD g_capEnd = 0;
static bool g_reconciling = false;
static UINT g_taskbarCreated = 0;

// меню языков
static UINT g_menuMsg = 0;                  // зарегистрированное сообщение "показать меню" для панели
static volatile bool g_menuHold = false;    // панель временно "видима" для клика

struct ClickState {                         // трогается только потоком панели
    RECT wr;
    LONG_PTR ex;
    bool hadLayered;
    bool wasTop;
    COLORREF key;
    BYTE alpha;
    DWORD flags;
};
static ClickState g_rc;

// отрисовка панели (трогается только потоком панели)
static int g_paintDepth = 0;
static wchar_t g_pass[3] = L"";
static LONG g_textSeen = 0;

static void RequestSync();
static void Reconcile(bool force);
static void CommitText(const wchar_t* p);

// ---------------------------------------------------------------- text hook
static void OnText(HDC hdc, const wchar_t* s, int n) {
    HWND bar = g_bar;
    if (!bar || !s || n == 0) return;
    bool onBarThread = (GetCurrentThreadId() == g_barThread);
    bool inPaint = onBarThread && g_paintDepth > 0;

    HWND dw = WindowFromDC(hdc);
    if (onBarThread) {
        if (dw) {
            // меню языков и любые другие окна, не принадлежащие панели
            if (dw != bar && !IsChild(bar, dw)) return;
        } else if (g_menuHold && !inPaint) {
            // безоконный (буферный) DC во время показа меню
            return;
        }
    } else {
        if (dw != bar) return;
    }

    // копируем строку и обрезаем пробелы по краям
    wchar_t t[64];
    int len = 0;
    for (int i = 0; i < 63 && (n < 0 || i < n) && s[i]; i++) t[len++] = s[i];
    t[len] = 0;
    int a = 0, b = len;
    while (a < b && iswspace(t[a])) a++;
    while (b > a && iswspace(t[b - 1])) b--;
    int tl = b - a;
    if (tl == 0) return;
    const wchar_t* p = t + a;

    // принимаем только строки целиком из заглавных латинских букв
    for (int i = 0; i < tl; i++) {
        if (p[i] < L'A' || p[i] > L'Z') return;
    }

    // на значок идут первые две буквы
    wchar_t code[3] = { p[0], tl > 1 ? p[1] : L'\0', L'\0' };
    InterlockedIncrement(&g_textSeen);

    if (inPaint) {
        if (!g_pass[0]) {
            g_pass[0] = code[0];
            g_pass[1] = code[1];
            g_pass[2] = 0;
        }
    } else {
        CommitText(code);
    }
}

static BOOL (WINAPI* ExtTextOutW_orig)(HDC, int, int, UINT, const RECT*, LPCWSTR, UINT, const INT*);
static BOOL WINAPI ExtTextOutW_hook(HDC hdc, int x, int y, UINT opt, const RECT* rc,
                                    LPCWSTR s, UINT c, const INT* dx) {
    if (s && c && !(opt & ETO_GLYPH_INDEX)) OnText(hdc, s, (int)c);
    return ExtTextOutW_orig(hdc, x, y, opt, rc, s, c, dx);
}

static void CommitText(const wchar_t* p) {
    wchar_t t[3] = { p[0], p[1], 0 };
    CharUpperBuffW(t, 2);
    bool changed;
    AcquireSRWLockExclusive(&g_textLock);
    changed = wcscmp(g_text, t) != 0;
    if (changed) wcscpy(g_text, t);
    ReleaseSRWLockExclusive(&g_textLock);
    if (changed) {
        Wh_Log(L"Text: %s", t);
        HWND w = g_hwnd;
        if (w) PostMessageW(w, WM_TEXT, 0, 0);
    }
}

// ---------------------------------------------------------------- hiding (cloak)
static bool IsCloaked(HWND h) {
    if (!h) return false;
    DWORD c = 0;
    return SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &c, sizeof(c))) &&
           (c & DWM_CLOAKED_APP);
}

static HRESULT SetCloak(HWND h, bool on) {
    BOOL v = on ? TRUE : FALSE;
    return DwmSetWindowAttribute(h, DWMWA_CLOAK, &v, sizeof(v));
}

// true только если панель действительно скрыта
static bool HideBar(HWND bar) {
    if (g_menuHold) return true;   // панель временно открыта для клика
    if (IsCloaked(bar)) {
        g_hideFailed = false;
        return true;
    }
    HRESULT hr = SetCloak(bar, true);
    if (SUCCEEDED(hr) && IsCloaked(bar)) {
        g_hideFailed = false;
        return true;
    }
    if (!g_hideFailed) Wh_Log(L"Cannot hide bar: hr=0x%08X", (unsigned)hr);
    g_hideFailed = true;
    return false;
}

static void ShowBar(HWND bar) {
    if (IsCloaked(bar)) SetCloak(bar, false);
}

static bool TrayLikely() {
    return FindWindowW(L"Shell_TrayWnd", nullptr) != nullptr;
}

// ---------------------------------------------------------------- language menu
// Вернуть панель на место и снова спрятать. Вызывается потоком панели.
static void EndClick(HWND h) {
    if (!g_menuHold) return;
    SetCloak(h, true);
    SetWindowPos(h, g_rc.wasTop ? HWND_TOPMOST : HWND_NOTOPMOST, g_rc.wr.left, g_rc.wr.top,
                 0, 0, SWP_NOSIZE | SWP_NOACTIVATE);
    if (g_rc.hadLayered)
        SetLayeredWindowAttributes(h, g_rc.key, g_rc.alpha, g_rc.flags ? g_rc.flags : LWA_ALPHA);
    else
        SetWindowLongPtrW(h, GWL_EXSTYLE, g_rc.ex & ~(LONG_PTR)WS_EX_LAYERED);
    g_menuHold = false;
    RequestSync();
}

// Поток панели. Панель становится почти прозрачной и сдвигается так, чтобы центр её
// клиентской области оказался под курсором, после чего ей отправляется настоящий
// левый клик. Конец клика отслеживается в BarSubclassProc.
static void StartClick(HWND h) {
    if (g_menuHold) return;

    POINT cur;
    RECT wr, cr;
    if (!GetCursorPos(&cur) || !GetWindowRect(h, &wr) || !GetClientRect(h, &cr) ||
        cr.right <= 0 || cr.bottom <= 0) {
        Wh_Log(L"Menu: cannot get cursor/bar rect");
        return;
    }
    POINT p = { cr.right / 2, cr.bottom / 2 };
    ClientToScreen(h, &p);

    g_rc = ClickState();
    g_rc.wr = wr;
    g_rc.ex = GetWindowLongPtrW(h, GWL_EXSTYLE);
    g_rc.wasTop = (g_rc.ex & WS_EX_TOPMOST) != 0;
    g_rc.hadLayered = (g_rc.ex & WS_EX_LAYERED) != 0;
    g_rc.alpha = 255;
    if (g_rc.hadLayered) {
        if (!GetLayeredWindowAttributes(h, &g_rc.key, &g_rc.alpha, &g_rc.flags))
            g_rc.hadLayered = false;
    }

    g_menuHold = true;
    SetWindowLongPtrW(h, GWL_EXSTYLE, g_rc.ex | WS_EX_LAYERED);
    SetLayeredWindowAttributes(h, 0, 1, LWA_ALPHA);
    SetWindowPos(h, HWND_TOPMOST, wr.left + (cur.x - p.x), wr.top + (cur.y - p.y), 0, 0,
                 SWP_NOSIZE | SWP_NOACTIVATE);
    SetCloak(h, false);

    if (WindowFromPoint(cur) != h) {
        Wh_Log(L"Menu: bar is not under the cursor, aborted");
        EndClick(h);
        return;
    }

    // MOUSEEVENTF_* означают физические кнопки. Если пользователь поменял кнопки
    // местами (SM_SWAPBUTTON), система превратит физическую правую в логическую
    // левую, а нам нужен именно логический левый клик (WM_LBUTTONDOWN/UP).
    const bool swapped = GetSystemMetrics(SM_SWAPBUTTON) != 0;
    const DWORD downFlag = swapped ? MOUSEEVENTF_RIGHTDOWN : MOUSEEVENTF_LEFTDOWN;
    const DWORD upFlag   = swapped ? MOUSEEVENTF_RIGHTUP   : MOUSEEVENTF_LEFTUP;

    INPUT in[2] = {};
    in[0].type = INPUT_MOUSE;
    in[0].mi.dwFlags = downFlag;
    in[1].type = INPUT_MOUSE;
    in[1].mi.dwFlags = upFlag;
    if (SendInput(2, in, sizeof(INPUT)) != 2) {
        Wh_Log(L"Menu: SendInput failed (%lu)", GetLastError());
        EndClick(h);
    }
}

// Рабочий поток: левый клик по значку
static void TriggerTrayMenu() {
    HWND bar = g_bar;
    if (!bar || !g_menuMsg || g_menuHold) return;
    PostMessageW(bar, g_menuMsg, 0, 0);
}

// ---------------------------------------------------------------- bar window
static LRESULT CALLBACK BarSubclassProc(HWND h, UINT m, WPARAM w, LPARAM l,
                                        DWORD_PTR dwRefData) {
    if (g_menuMsg && m == g_menuMsg) {
        StartClick(h);
        return 0;
    }

    if (g_menuHold) {
        if (m == WM_LBUTTONUP) {
            // если меню открывается здесь, вызов вернётся после его закрытия
            LRESULT r = DefSubclassProc(h, m, w, l);
            EndClick(h);
            return r;
        }
        if (m == WM_LBUTTONDOWN) {
            LRESULT r = DefSubclassProc(h, m, w, l);
            // если отпускание уже поглощено меню, дожидаться больше нечего
            MSG pk;
            if (g_menuHold && !PeekMessageW(&pk, h, WM_LBUTTONUP, WM_LBUTTONUP, PM_NOREMOVE))
                EndClick(h);
            return r;
        }
    }

    switch (m) {
    case WM_WINDOWPOSCHANGING:
        // скрываем до показа, чтобы панель не мелькала
        if ((((WINDOWPOS*)l)->flags & SWP_SHOWWINDOW) && TrayLikely()) HideBar(h);
        break;
    case WM_SHOWWINDOW:
        if (w && TrayLikely()) HideBar(h);
        break;
    case WM_PAINT:
    case WM_PRINT:
    case WM_PRINTCLIENT: {
        if (g_paintDepth++ == 0) g_pass[0] = 0;
        LRESULT r = DefSubclassProc(h, m, w, l);
        if (--g_paintDepth == 0 && g_pass[0]) CommitText(g_pass);
        return r;
    }
    case WM_NCDESTROY: {
        g_menuHold = false;
        LRESULT r = DefSubclassProc(h, m, w, l);
        if (g_bar == h) {
            g_bar = nullptr;
            g_barThread = 0;
        }
        RequestSync();
        return r;
    }
    }

    LRESULT r = DefSubclassProc(h, m, w, l);
    if (m == WM_SHOWWINDOW || m == WM_WINDOWPOSCHANGED) {
        // панель снова показана чем-то ещё: прячем повторно
        if (IsWindowVisible(h) && TrayLikely() && !IsCloaked(h)) HideBar(h);
        if (m == WM_SHOWWINDOW ||
            (((WINDOWPOS*)l)->flags & (SWP_SHOWWINDOW | SWP_HIDEWINDOW)))
            RequestSync();
    }
    return r;
}

// Заставить панель перерисоваться, чтобы перехватить её текст
static void ForceRepaint() {
    if (g_capturing) return;
    HWND bar = g_bar;
    if (!bar) return;
    RECT rc;
    if (!GetWindowRect(bar, &rc)) return;
    int w = rc.right - rc.left, h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0 || w > 4096 || h > 4096) return;
    g_capturing = true;
    LONG seen = g_textSeen;
    RedrawWindow(bar, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
    if (g_textSeen == seen) {
        HDC sdc = GetDC(nullptr);
        HDC mdc = CreateCompatibleDC(sdc);
        HBITMAP bmp = CreateCompatibleBitmap(sdc, w, h);
        if (mdc && bmp) {
            HGDIOBJ old = SelectObject(mdc, bmp);
            PrintWindow(bar, mdc, 0);
            if (g_textSeen == seen) PrintWindow(bar, mdc, 2 /*PW_RENDERFULLCONTENT*/);
            SelectObject(mdc, old);
        }
        if (bmp) DeleteObject(bmp);
        if (mdc) DeleteDC(mdc);
        ReleaseDC(nullptr, sdc);
    }
    g_capEnd = GetTickCount();
    g_capturing = false;
}

static void AttachBar(HWND bar) {
    if (g_bar) return;
    DWORD tid = GetWindowThreadProcessId(bar, nullptr);
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(bar, BarSubclassProc, 0)) {
        Wh_Log(L"Failed to subclass language bar");
        return;
    }
    g_barThread = tid;
    g_bar = bar;
    g_prevVisible = false;
    Wh_Log(L"Language bar attached");
    RequestSync();
}

static void TryAttach() {
    if (g_bar) return;
    HWND bar = FindWindowW(kBarClass, kBarTitle);
    if (!bar) return;
    DWORD pid = 0;
    GetWindowThreadProcessId(bar, &pid);
    if (pid != GetCurrentProcessId()) return;
    AttachBar(bar);
}

static void DetachBar() {
    HWND bar = g_bar;
    g_bar = nullptr;
    if (!bar) return;
    g_menuHold = false;
    ShowBar(bar);
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(bar, BarSubclassProc);
    g_barThread = 0;
}

// ---------------------------------------------------------------- icon
static int IconSize() {
    HWND tb = FindWindowW(L"Shell_TrayWnd", nullptr);
    UINT dpi = tb ? GetDpiForWindow(tb) : GetDpiForSystem();
    if (!dpi) dpi = 96;
    int s = GetSystemMetricsForDpi(SM_CXSMICON, dpi);
    return s < 16 ? 16 : s;
}

static bool IsLightTaskbar() {
    DWORD v = 0, sz = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &sz) == ERROR_SUCCESS)
        return v != 0;
    return false;
}

static HICON MakeIcon(const wchar_t* text, bool light) {
    const int sz = IconSize();
    const int len = lstrlenW(text);
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = sz;
    bi.bmiHeader.biHeight = -sz;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) return nullptr;
    void* bits = nullptr;
    HBITMAP color = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    DWORD* tmp = (DWORD*)malloc((size_t)sz * sz * 4);
    if (!color || !bits || !tmp) {
        if (color) DeleteObject(color);
        free(tmp);
        DeleteDC(dc);
        return nullptr;
    }
    DWORD* px = (DWORD*)bits;
    const size_t bytes = (size_t)sz * sz * 4;
    HGDIOBJ oldBmp = SelectObject(dc, color);
    SetBkMode(dc, OPAQUE);
    SetBkColor(dc, RGB(0, 0, 0));
    SetTextColor(dc, RGB(255, 255, 255));
    SetTextAlign(dc, TA_LEFT | TA_TOP);

    // самый крупный шрифт, при котором текст влезает в значок
    HFONT font = nullptr;
    HGDIOBJ oldFont = nullptr;
    for (int hgt = sz; hgt >= 6; hgt--) {
        HFONT f = CreateFontW(-hgt, 0, 0, 0, kFontWeight, 0, 0, 0, DEFAULT_CHARSET,
                              OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                              DEFAULT_PITCH | FF_DONTCARE, kFontName);
        if (!f) break;
        HGDIOBJ o = SelectObject(dc, f);
        SIZE ext = {};
        GetTextExtentPoint32W(dc, text, len, &ext);
        if ((ext.cx <= sz && ext.cy <= sz) || hgt == 6) {
            font = f;
            oldFont = o;
            break;
        }
        SelectObject(dc, o);
        DeleteObject(f);
    }
    memset(px, 0, bytes);
    TextOutW(dc, 0, 0, text, len);
    GdiFlush();
    memcpy(tmp, px, bytes);

    // границы текста
    int x0 = sz, y0 = sz, x1 = -1, y1 = -1;
    for (int y = 0; y < sz; y++) {
        for (int x = 0; x < sz; x++) {
            if (tmp[y * sz + x] & 0x00FFFFFF) {
                if (x < x0) x0 = x;
                if (x > x1) x1 = x;
                if (y < y0) y0 = y;
                if (y > y1) y1 = y;
            }
        }
    }
    int dx = 0, dy = 0;
    if (x1 >= x0 && y1 >= y0) {
        dx = (sz - (x1 - x0 + 1)) / 2 - x0;
        dy = (sz - (y1 - y0 + 1)) / 2 - y0;
    }

    // сдвиг на целое число пикселей + покрытие -> альфа
    for (int y = 0; y < sz; y++) {
        for (int x = 0; x < sz; x++) {
            int sx = x - dx, sy = y - dy;
            DWORD v = (sx >= 0 && sx < sz && sy >= 0 && sy < sz) ? tmp[sy * sz + sx] : 0;
            DWORD r = (v >> 16) & 255, g = (v >> 8) & 255, b = v & 255;
            if (light) {
                DWORD a = (r + g + b) / 3;
                px[y * sz + x] = a << 24;                 // чёрный текст
            } else {
                DWORD a = r > g ? r : g;
                if (b > a) a = b;
                px[y * sz + x] = (a << 24) | (r << 16) | (g << 8) | b;  // premultiplied
            }
        }
    }
    free(tmp);
    SelectObject(dc, oldBmp);

    int stride = ((sz + 15) / 16) * 2;
    BYTE* mb = (BYTE*)calloc((size_t)stride * sz, 1);
    HBITMAP mask = mb ? CreateBitmap(sz, sz, 1, 1, mb) : nullptr;
    HICON icon = nullptr;
    if (mask) {
        ICONINFO ii = {};
        ii.fIcon = TRUE;
        ii.hbmMask = mask;
        ii.hbmColor = color;
        icon = CreateIconIndirect(&ii);
    }
    if (mask) DeleteObject(mask);
    free(mb);
    if (font) {
        SelectObject(dc, oldFont);
        DeleteObject(font);
    }
    DeleteObject(color);
    DeleteDC(dc);
    return icon;
}

// ---------------------------------------------------------------- layout helpers
static HKL CurrentHkl() {
    HWND fg = g_lastFg;
    if (!fg || !IsWindow(fg)) fg = GetForegroundWindow();
    DWORD tid = fg ? GetWindowThreadProcessId(fg, nullptr) : 0;
    return GetKeyboardLayout(tid);
}

// Начальный текст, пока панель ещё ничего не нарисовала: RUS -> RU, ENU -> EN
static bool LayoutText(wchar_t out[3]) {
    HKL hkl = CurrentHkl();
    wchar_t ab[16] = L"";
    if (!GetLocaleInfoW(MAKELCID(LOWORD((UINT_PTR)hkl), SORT_DEFAULT),
                        LOCALE_SABBREVLANGNAME, ab, 16))
        return false;
    if (!iswalpha(ab[0]) || !iswalpha(ab[1])) return false;
    out[0] = ab[0];
    out[1] = ab[1];
    out[2] = 0;
    CharUpperBuffW(out, 2);
    return true;
}

static void BuildTip(wchar_t* out, size_t cap, const wchar_t* text) {
    HKL hkl = CurrentHkl();
    wchar_t name[64] = L"";
    if (!GetLocaleInfoW(MAKELCID(LOWORD((UINT_PTR)hkl), SORT_DEFAULT),
                        LOCALE_SLOCALIZEDLANGUAGENAME, name, 64))
        wcscpy(name, text);
    wcsncpy(out, name, cap - 1);
    out[cap - 1] = 0;
}

// always=true: послать NIM_DELETE, даже если мы считаем, что значка нет
// (он мог остаться в трее, например после TaskbarCreated)
static void DeleteIcon(bool always = false) {
    if ((g_iconAdded || always) && g_hwnd) {
        NOTIFYICONDATAW nid = {};
        nid.cbSize = sizeof(nid);
        nid.hWnd = g_hwnd;
        nid.uID = 1;
        Shell_NotifyIconW(NIM_DELETE, &nid);
    }
    g_iconAdded = false;
    g_iconV4 = false;
    g_iconText[0] = 0;
    g_lastTip[0] = 0;
}

static void SetIconVersion4() {
    NOTIFYICONDATAW nid = {};
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_hwnd;
    nid.uID = 1;
    nid.uVersion = NOTIFYICON_VERSION_4;
    g_iconV4 = Shell_NotifyIconW(NIM_SETVERSION, &nid) != FALSE;
    if (!g_iconV4) Wh_Log(L"NIM_SETVERSION failed");
}

// ---------------------------------------------------------------- reconcile
// Единая точка решения. Инвариант: значок есть только пока панель скрыта.
static void ReconcileImpl(bool force) {
    HWND bar = g_bar;
    if (!bar || !g_hwnd) {
        DeleteIcon();
        return;
    }

    bool vis = IsWindowVisible(bar) != FALSE;
    bool shown = vis && !g_prevVisible;
    g_prevVisible = vis;
    if (!vis) {              // панель отключена пользователем
        DeleteIcon();
        return;
    }
    if (shown) ForceRepaint();

    if (!FindWindowW(L"Shell_TrayWnd", nullptr)) {   // трея нет: ничего не делаем
        ShowBar(bar);
        DeleteIcon();
        return;
    }
    if (!force && !g_iconAdded && g_addFailed && GetTickCount() - g_addFailTick < 3000)
        return;

    // 1. скрыть панель; не вышло -> значка быть не должно
    if (!HideBar(bar)) {
        DeleteIcon();
        return;
    }

    // 2. значок
    wchar_t text[3];
    AcquireSRWLockExclusive(&g_textLock);
    wcscpy(text, g_text);
    ReleaseSRWLockExclusive(&g_textLock);
    if (!text[0]) {
        if (!LayoutText(text)) {
            ShowBar(bar);
            return;
        }
    }

    wchar_t tip[128];
    BuildTip(tip, 128, text);
    bool light = IsLightTaskbar();

    bool imgChanged = force || !g_iconAdded || wcscmp(text, g_iconText) != 0 || light != g_iconLight;
    bool tipChanged = wcscmp(tip, g_lastTip) != 0;
    if (!imgChanged && !tipChanged) return;

    HICON icon = nullptr;
    if (imgChanged) {
        icon = MakeIcon(text, light);
        if (!icon) {
            if (!g_iconAdded) ShowBar(bar);
            return;
        }
    }

    NOTIFYICONDATAW nid = {};
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_hwnd;
    nid.uID = 1;
    nid.uFlags = NIF_TIP | NIF_SHOWTIP | NIF_MESSAGE;
    nid.uCallbackMessage = WM_TRAYICON;
    wcsncpy(nid.szTip, tip, 127);
    if (icon) {
        nid.uFlags |= NIF_ICON;
        nid.hIcon = icon;
    }

    const bool wasAdded = g_iconAdded;
    bool opAdd = !wasAdded;   // какая операция реально выполнилась успешно
    bool ok = Shell_NotifyIconW(wasAdded ? NIM_MODIFY : NIM_ADD, &nid) != FALSE;
    if (!ok) {
        // состояние трея разошлось с нашим представлением: пробуем обратную операцию
        // (значок уже есть -> MODIFY, значка нет -> ADD)
        if (!icon) {
            icon = MakeIcon(text, light);
            if (icon) {
                nid.uFlags |= NIF_ICON;
                nid.hIcon = icon;
                imgChanged = true;
            }
        }
        if (icon) {
            opAdd = wasAdded;
            ok = Shell_NotifyIconW(wasAdded ? NIM_ADD : NIM_MODIFY, &nid) != FALSE;
            Wh_Log(L"Tray: %s failed, fallback %s", wasAdded ? L"MODIFY" : L"ADD",
                   ok ? L"ok" : L"failed too");
        }
    }
    if (icon) DestroyIcon(icon);

    if (ok) {
        if (opAdd) SetIconVersion4();   // после каждого NIM_ADD версию нужно ставить заново
        g_iconAdded = true;
        g_addFailed = false;
        if (imgChanged) {
            wcscpy(g_iconText, text);
            g_iconLight = light;
        }
        wcscpy(g_lastTip, tip);
    } else {
        // значка нет -> панель должна остаться видимой
        g_iconAdded = false;
        g_addFailed = true;
        g_addFailTick = GetTickCount();
        ShowBar(bar);
        Wh_Log(L"Shell_NotifyIcon failed, bar restored");
    }
}

static void Reconcile(bool force) {
    if (g_reconciling) return;
    g_reconciling = true;
    ReconcileImpl(force);
    g_reconciling = false;
}

static void RequestSync() {
    HWND w = g_hwnd;
    if (!w) return;
    if (InterlockedExchange(&g_syncPosted, 1) == 0) {
        if (!PostMessageW(w, WM_SYNC, 0, 0)) g_syncPosted = 0;
    }
}

// ---------------------------------------------------------------- events
static void CALLBACK BarEventProc(HWINEVENTHOOK, DWORD ev, HWND, LONG idObj, LONG, DWORD, DWORD) {
    if (idObj == OBJID_CURSOR) return;
    if (!g_bar) {
        if (ev == EVENT_OBJECT_CREATE || ev == EVENT_OBJECT_SHOW) TryAttach();
        return;
    }
    if (g_menuHold) return;
    if (g_capturing || GetTickCount() - g_capEnd < 20) return;
    if (!IsWindowVisible(g_bar)) return;
    if (g_hideFailed) RequestSync();   // повторная попытка скрыть
    ForceRepaint();
}

static void CALLBACK FgEventProc(HWINEVENTHOOK, DWORD, HWND hwnd, LONG idObj, LONG, DWORD, DWORD) {
    if (idObj != OBJID_WINDOW || !hwnd) return;
    wchar_t cls[64] = L"";
    GetClassNameW(hwnd, cls, 64);
    if (!wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd") ||
        !wcscmp(cls, L"NotifyIconOverflowWindow") ||
        !wcscmp(cls, L"TopLevelWindowForOverflowXamlIsland"))
        return;
    g_lastFg = hwnd;
    Reconcile(false);
}

static LRESULT CALLBACK MainWndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_TEXT:
        Reconcile(false);
        return 0;
    case WM_SYNC:
        InterlockedExchange(&g_syncPosted, 0);
        Reconcile(false);
        return 0;
    case WM_TRAYICON: {
        UINT ev = LOWORD(l);
        // в версии 4 левый клик приходит как NIN_SELECT; без версии 4 — как WM_LBUTTONUP.
        // Повторы отсекает g_menuHold.
        if (ev == NIN_SELECT || ev == NIN_KEYSELECT || (!g_iconV4 && ev == WM_LBUTTONUP))
            TriggerTrayMenu();
        return 0;
    }
    case WM_SETTINGCHANGE:
        if (l && lstrcmpW((LPCWSTR)l, L"ImmersiveColorSet") == 0) Reconcile(false);
        break;
    case WM_CLOSE:
        DestroyWindow(h);
        return 0;
    case WM_DESTROY:
        if (g_hookBar) { UnhookWinEvent(g_hookBar); g_hookBar = nullptr; }
        if (g_hookFg) { UnhookWinEvent(g_hookFg); g_hookFg = nullptr; }
        DetachBar();
        DeleteIcon(true);
        PostQuitMessage(0);
        return 0;
    default:
        if (g_taskbarCreated && m == g_taskbarCreated) {
            // старый значок мог пережить это сообщение: удаляем его в любом случае,
            // затем добавляем заново
            DeleteIcon(true);
            g_addFailed = false;
            Reconcile(true);
            return 0;
        }
    }
    return DefWindowProcW(h, m, w, l);
}

static DWORD WINAPI WorkerThread(LPVOID) {
    WaitForSingleObject(g_readyEvent, 3000);  // ждём применения хуков
    if (g_quit) return 0;
    HINSTANCE inst = GetModuleHandleW(nullptr);
    WNDCLASSW wc = {};
    wc.lpfnWndProc = MainWndProc;
    wc.hInstance = inst;
    wc.lpszClassName = kWndClass;
    RegisterClassW(&wc);
    g_taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    HWND hwnd = CreateWindowExW(0, kWndClass, L"", WS_POPUP, 0, 0, 0, 0,
                                nullptr, nullptr, inst, nullptr);
    if (!hwnd) return 0;
    if (g_taskbarCreated)
        ChangeWindowMessageFilterEx(hwnd, g_taskbarCreated, MSGFLT_ALLOW, nullptr);
    g_hwnd = hwnd;
    g_hookBar = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_VALUECHANGE, nullptr,
                                BarEventProc, GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);
    g_hookFg = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                               FgEventProc, 0, 0,
                               WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    if (g_quit) {
        DestroyWindow(hwnd);
    } else {
        TryAttach();     // панель могла быть создана до запуска мода
        RequestSync();
    }
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    g_hwnd = nullptr;
    UnregisterClassW(kWndClass, inst);
    return 0;
}

// ---------------------------------------------------------------- Windhawk entry points
BOOL Wh_ModInit() {
    g_menuMsg = RegisterWindowMessageW(L"WH_LangBarTrayIndicator_ShowMenu");
    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    Wh_SetFunctionHook((void*)ExtTextOutW, (void*)ExtTextOutW_hook, (void**)&ExtTextOutW_orig);
    g_thread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
    return g_thread != nullptr;
}

void Wh_ModAfterInit() {
    if (g_readyEvent) SetEvent(g_readyEvent);
}

void Wh_ModUninit() {
    g_quit = true;
    if (g_readyEvent) SetEvent(g_readyEvent);
    if (HWND w = g_hwnd) PostMessageW(w, WM_CLOSE, 0, 0);
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);   // поток обязан завершиться до выгрузки кода
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_readyEvent) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
    }
}

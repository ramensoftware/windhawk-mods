// ==WindhawkMod==
// @id              shadowguard-tray
// @name            ShadowGuard - Custom Privacy Shield
// @description     Tray privacy shield with custom wallpaper, PIN unlock, and emergency override.
// @version         1.2.0
// @author          Ankit Kumar Panda
// @github          https://github.com/Ankit-ku-panda
// @include         windhawk.exe
// @compilerOptions -lgdi32 -lgdiplus -lcomdlg32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# ShadowGuard - Custom Privacy Shield

- Choose a JPG, PNG, BMP, or GIF wallpaper from the tray menu.
- Set/change a 4-12 digit PIN while the guard is off.
- Normal disable requires the PIN. Ctrl+Alt+Down opens the PIN unlock prompt.
- Ctrl+Alt+Up is an emergency override and releases the shield without the PIN.
- While the guard is active, the tray menu does not show Exit.
- Wallpaper and PIN settings use Windhawk storage and are shared by all users
  of the PC.

This is a manual screen cover, not webcam/AI anti-peeping detection.
The PIN is a convenience lock, not a tamper-proof security boundary. The
emergency shortcut intentionally bypasses it. The PIN hash is stored locally.
*/
// ==/WindhawkModReadme==

#include <commdlg.h>
#include <gdiplus.h>
#include <shellapi.h>
#include <stdint.h>
#include <strsafe.h>
#include <wchar.h>
#include <windows.h>

using namespace Gdiplus;

static constexpr UINT WM_TRAY_CALLBACK = WM_APP + 10;
static constexpr UINT TRAY_ICON_ID = 1;
static constexpr UINT HOTKEY_EMERGENCY = 1;
static constexpr UINT HOTKEY_UNLOCK = 2;
static constexpr UINT MENU_ENABLE = 40001;
static constexpr UINT MENU_DISABLE = 40002;
static constexpr UINT MENU_PIN = 40003;
static constexpr UINT MENU_WALLPAPER = 40004;
static constexpr UINT MENU_EXIT = 40005;
static constexpr int ID_PIN_EDIT = 41001;

static const wchar_t* kMainClass = L"ShadowGuardTrayMainWindow";
static const wchar_t* kShieldClass = L"ShadowGuardPrivacyOverlay";
static const wchar_t* kPinClass = L"ShadowGuardPinDialog";
static HWND g_mainWnd = nullptr;
static HWND g_shieldWnd = nullptr;
static HWND g_pinWnd = nullptr;
static HWND g_pinEdit = nullptr;
static HANDLE g_thread = nullptr;
static HICON g_trayIcon = nullptr;
static NOTIFYICONDATAW g_nid = {};
static UINT g_taskbarCreated = 0;
static bool g_guardEnabled = false;
static bool g_trayAdded = false;
static bool g_pinDialogDone = false;
static bool g_pinDialogCancelled = false;
static bool g_pinDialogSetting = false;
static bool g_emergencyHotkeyRegistered = false;
static bool g_unlockHotkeyRegistered = false;
static ULONG_PTR g_gdiplusToken = 0;
static wchar_t g_wallpaper[MAX_PATH] = {};
static wchar_t g_pinHash[32] = {};
static wchar_t g_pinInput[64] = {};
static HFONT g_pinFont = nullptr;
static bool g_pinFontOwned = false;

static uint64_t HashPin(const wchar_t* s) {
    // FNV-1a hash: local deterrence only, not cryptographic password storage.
    uint64_t h = 1469598103934665603ULL;
    while (*s) {
        h ^= (uint16_t)*s++;
        h *= 1099511628211ULL;
    }
    return h;
}

static void HashToText(const wchar_t* pin, wchar_t* out, size_t cch) {
    StringCchPrintfW(out, cch, L"%016llX", (unsigned long long)HashPin(pin));
}

static void LoadSettings() {
    Wh_GetStringValue(L"Wallpaper", g_wallpaper, ARRAYSIZE(g_wallpaper));
    Wh_GetStringValue(L"PinHash", g_pinHash, ARRAYSIZE(g_pinHash));
}

static bool SaveWallpaper() {
    return Wh_SetStringValue(L"Wallpaper", g_wallpaper) != FALSE;
}
static bool SavePinHash() {
    return Wh_SetStringValue(L"PinHash", g_pinHash) != FALSE;
}

static void UpdateTrayIcon() {
    if (!g_mainWnd)
        return;
    if (!g_trayIcon) {
        g_trayIcon = LoadIconW(nullptr, IDI_SHIELD);
        if (!g_trayIcon)
            g_trayIcon = LoadIconW(nullptr, IDI_WARNING);
    }
    g_nid.cbSize = sizeof(g_nid);
    g_nid.hWnd = g_mainWnd;
    g_nid.uID = TRAY_ICON_ID;
    g_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    g_nid.uCallbackMessage = WM_TRAY_CALLBACK;
    g_nid.hIcon = g_trayIcon;
    StringCchCopyW(g_nid.szTip, ARRAYSIZE(g_nid.szTip),
                   g_guardEnabled ? L"ShadowGuard - Shield ACTIVE"
                                  : L"ShadowGuard - Shield OFF");
    if (!Shell_NotifyIconW(g_trayAdded ? NIM_MODIFY : NIM_ADD, &g_nid)) {
        if (Shell_NotifyIconW(NIM_ADD, &g_nid))
            g_trayAdded = true;
    } else
        g_trayAdded = true;
}

static void PaintShield(HWND hwnd) {
    PAINTSTRUCT ps = {};
    HDC hdc = BeginPaint(hwnd, &ps);
    RECT rc = {};
    GetClientRect(hwnd, &rc);
    bool drewImage = false;
    if (g_wallpaper[0]) {
        Image img(g_wallpaper);
        if (img.GetLastStatus() == Ok && img.GetWidth() && img.GetHeight()) {
            Graphics graphics(hdc);
            graphics.SetInterpolationMode(InterpolationModeHighQualityBicubic);
            const double sx = (double)(rc.right - rc.left) / img.GetWidth();
            const double sy = (double)(rc.bottom - rc.top) / img.GetHeight();
            const double scale = (sx > sy) ? sx : sy;
            const int dw = (int)(img.GetWidth() * scale),
                      dh = (int)(img.GetHeight() * scale);
            const int dx = (rc.right - dw) / 2, dy = (rc.bottom - dh) / 2;
            graphics.DrawImage(&img, dx, dy, dw, dh);
            drewImage = true;
        }
    }
    if (!drewImage) {
        HBRUSH bg = CreateSolidBrush(RGB(5, 10, 24));
        FillRect(hdc, &rc, bg);
        DeleteObject(bg);
    }
    // Dark translucent-style panel (opaque blend for reliable readability).
    RECT panel = {rc.right / 2 - 300, rc.bottom / 2 - 105, rc.right / 2 + 300,
                  rc.bottom / 2 + 125};
    HBRUSH panelBrush = CreateSolidBrush(RGB(7, 16, 34));
    FillRect(hdc, &panel, panelBrush);
    DeleteObject(panelBrush);
    RECT accent = {panel.left, panel.top, panel.right, panel.top + 5};
    HBRUSH cyan = CreateSolidBrush(RGB(0, 220, 255));
    FillRect(hdc, &accent, cyan);
    DeleteObject(cyan);
    SetBkMode(hdc, TRANSPARENT);
    HFONT title =
        CreateFontW(34, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                    OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                    DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HFONT body =
        CreateFontW(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                    CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HFONT hint =
        CreateFontW(15, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                    CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    SelectObject(hdc, title);
    SetTextColor(hdc, RGB(0, 220, 255));
    RECT t = panel;
    t.top += 28;
    t.bottom = t.top + 52;
    DrawTextW(hdc, L"SHADOWGUARD", -1, &t,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(hdc, body);
    SetTextColor(hdc, RGB(244, 248, 255));
    RECT b = panel;
    b.top = t.bottom + 12;
    b.bottom = b.top + 38;
    DrawTextW(hdc, L"PRIVACY SHIELD ACTIVE", -1, &b,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(hdc, hint);
    SetTextColor(hdc, RGB(175, 195, 220));
    RECT h = panel;
    h.top = b.bottom + 10;
    h.bottom = h.top + 62;
    DrawTextW(hdc, L"Click anywhere or press Ctrl + Alt + Down to unlock", -1,
              &h, DT_CENTER | DT_VCENTER | DT_WORDBREAK);
    DeleteObject(title);
    DeleteObject(body);
    DeleteObject(hint);
    EndPaint(hwnd, &ps);
}

static bool AskForUnlock();

static LRESULT CALLBACK ShieldProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_PAINT) {
        PaintShield(hwnd);
        return 0;
    }
    if (msg == WM_ERASEBKGND)
        return 1;
    if (msg == WM_LBUTTONUP) {
        PostMessageW(g_mainWnd, WM_COMMAND, MAKEWPARAM(MENU_DISABLE, 0), 0);
        return 0;
    }
    if (msg == WM_CLOSE)
        return 0;
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static void UnregisterShieldHotkeys() {
    if (g_emergencyHotkeyRegistered) {
        UnregisterHotKey(g_mainWnd, HOTKEY_EMERGENCY);
        g_emergencyHotkeyRegistered = false;
    }
    if (g_unlockHotkeyRegistered) {
        UnregisterHotKey(g_mainWnd, HOTKEY_UNLOCK);
        g_unlockHotkeyRegistered = false;
    }
}

static void ShowShield(bool show) {
    if (show) {
        if (g_guardEnabled)
            return;
        if (!g_shieldWnd) {
            WNDCLASSW wc = {};
            wc.lpfnWndProc = ShieldProc;
            wc.hInstance = GetModuleHandleW(nullptr);
            wc.lpszClassName = kShieldClass;
            wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
            RegisterClassW(&wc);
            g_shieldWnd =
                CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, kShieldClass,
                                L"ShadowGuard Privacy Shield", WS_POPUP,
                                GetSystemMetrics(SM_XVIRTUALSCREEN),
                                GetSystemMetrics(SM_YVIRTUALSCREEN),
                                GetSystemMetrics(SM_CXVIRTUALSCREEN),
                                GetSystemMetrics(SM_CYVIRTUALSCREEN), nullptr,
                                nullptr, GetModuleHandleW(nullptr), nullptr);
        }
        if (!g_shieldWnd) {
            MessageBoxW(g_mainWnd, L"Could not create the privacy shield.",
                        L"ShadowGuard", MB_ICONERROR | MB_TOPMOST);
            return;
        }

        if (!RegisterHotKey(g_mainWnd, HOTKEY_EMERGENCY, MOD_CONTROL | MOD_ALT,
                            VK_UP)) {
            DWORD error = GetLastError();
            wchar_t message[160] = {};
            StringCchPrintfW(
                message, ARRAYSIZE(message),
                L"Could not register Ctrl+Alt+Up (error %lu). The shield "
                L"was not enabled.",
                error);
            MessageBoxW(g_mainWnd, message, L"ShadowGuard",
                        MB_ICONWARNING | MB_TOPMOST);
            return;
        }
        g_emergencyHotkeyRegistered = true;
        if (!RegisterHotKey(g_mainWnd, HOTKEY_UNLOCK, MOD_CONTROL | MOD_ALT,
                            VK_DOWN)) {
            DWORD error = GetLastError();
            UnregisterShieldHotkeys();
            wchar_t message[160] = {};
            StringCchPrintfW(
                message, ARRAYSIZE(message),
                L"Could not register Ctrl+Alt+Down (error %lu). The shield "
                L"was not enabled.",
                error);
            MessageBoxW(g_mainWnd, message, L"ShadowGuard",
                        MB_ICONWARNING | MB_TOPMOST);
            return;
        }
        g_unlockHotkeyRegistered = true;
        g_guardEnabled = true;
        ShowWindow(g_shieldWnd, SW_SHOW);
        SetWindowPos(g_shieldWnd, HWND_TOPMOST,
                     GetSystemMetrics(SM_XVIRTUALSCREEN),
                     GetSystemMetrics(SM_YVIRTUALSCREEN),
                     GetSystemMetrics(SM_CXVIRTUALSCREEN),
                     GetSystemMetrics(SM_CYVIRTUALSCREEN),
                     SWP_SHOWWINDOW | SWP_NOACTIVATE);
        InvalidateRect(g_shieldWnd, nullptr, TRUE);
    } else {
        g_guardEnabled = false;
        UnregisterShieldHotkeys();
        if (g_shieldWnd)
            ShowWindow(g_shieldWnd, SW_HIDE);
    }
    UpdateTrayIcon();
}

static int ScaleForDpi(int value, UINT dpi) {
    return MulDiv(value, static_cast<int>(dpi), 96);
}

static LRESULT CALLBACK PinProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_CREATE: {
            UINT dpi = GetDpiForWindow(hwnd);
            NONCLIENTMETRICSW metrics = {};
            metrics.cbSize = sizeof(metrics);
            if (SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS,
                                           sizeof(metrics), &metrics, 0, dpi)) {
                g_pinFont = CreateFontIndirectW(&metrics.lfMessageFont);
                g_pinFontOwned = g_pinFont != nullptr;
            }
            if (!g_pinFont)
                g_pinFont = (HFONT)GetStockObject(DEFAULT_GUI_FONT);

            CreateWindowW(L"STATIC",
                          g_pinDialogSetting ? L"Create a new 4-12 digit PIN"
                                             : L"Enter your PIN to unlock",
                          WS_CHILD | WS_VISIBLE | SS_CENTER,
                          ScaleForDpi(20, dpi), ScaleForDpi(18, dpi),
                          ScaleForDpi(340, dpi), ScaleForDpi(30, dpi), hwnd,
                          nullptr, nullptr, nullptr);
            g_pinEdit = CreateWindowExW(
                WS_EX_CLIENTEDGE, L"EDIT", L"",
                WS_CHILD | WS_VISIBLE | ES_PASSWORD | ES_AUTOHSCROLL |
                    ES_NUMBER | WS_TABSTOP,
                ScaleForDpi(55, dpi), ScaleForDpi(58, dpi),
                ScaleForDpi(270, dpi), ScaleForDpi(32, dpi), hwnd,
                (HMENU)(INT_PTR)ID_PIN_EDIT, nullptr, nullptr);
            CreateWindowW(L"BUTTON", L"Continue",
                          WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
                          ScaleForDpi(85, dpi), ScaleForDpi(108, dpi),
                          ScaleForDpi(110, dpi), ScaleForDpi(34, dpi), hwnd,
                          (HMENU)(INT_PTR)IDOK, nullptr, nullptr);
            CreateWindowW(L"BUTTON", L"Cancel",
                          WS_CHILD | WS_VISIBLE | WS_TABSTOP,
                          ScaleForDpi(205, dpi), ScaleForDpi(108, dpi),
                          ScaleForDpi(90, dpi), ScaleForDpi(34, dpi), hwnd,
                          (HMENU)(INT_PTR)IDCANCEL, nullptr, nullptr);
            for (HWND child = GetWindow(hwnd, GW_CHILD); child;
                 child = GetWindow(child, GW_HWNDNEXT)) {
                SendMessageW(child, WM_SETFONT, (WPARAM)g_pinFont, TRUE);
            }
            SetFocus(g_pinEdit);
            return 0;
        }
        case WM_COMMAND:
            if (LOWORD(wp) == IDOK) {
                GetWindowTextW(g_pinEdit, g_pinInput, ARRAYSIZE(g_pinInput));
                g_pinDialogDone = true;
                g_pinDialogCancelled = false;
                DestroyWindow(hwnd);
                return 0;
            }
            if (LOWORD(wp) == IDCANCEL) {
                g_pinDialogDone = true;
                g_pinDialogCancelled = true;
                DestroyWindow(hwnd);
                return 0;
            }
            break;
        case WM_CLOSE:
            g_pinDialogDone = true;
            g_pinDialogCancelled = true;
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            g_pinDialogDone = true;
            g_pinWnd = nullptr;
            g_pinEdit = nullptr;
            if (g_pinFontOwned)
                DeleteObject(g_pinFont);
            g_pinFont = nullptr;
            g_pinFontOwned = false;
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static bool PromptCode(const wchar_t* title,
                       bool setting,
                       wchar_t* out,
                       size_t outCount) {
    if (g_pinWnd) {
        SetForegroundWindow(g_pinWnd);
        return false;
    }
    static bool registered = false;
    if (!registered) {
        WNDCLASSW wc = {};
        wc.lpfnWndProc = PinProc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.lpszClassName = kPinClass;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        RegisterClassW(&wc);
        registered = true;
    }
    g_pinDialogSetting = setting;
    g_pinDialogDone = false;
    g_pinDialogCancelled = true;
    g_pinInput[0] = 0;
    g_pinWnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_DLGMODALFRAME, kPinClass, title,
        WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_VISIBLE | WS_CLIPCHILDREN,
        CW_USEDEFAULT, CW_USEDEFAULT, 380, 190, g_mainWnd, nullptr,
        GetModuleHandleW(nullptr), nullptr);
    if (!g_pinWnd)
        return false;
    UINT dpi = GetDpiForWindow(g_pinWnd);
    RECT windowRect = {0, 0, ScaleForDpi(380, dpi), ScaleForDpi(190, dpi)};
    DWORD style = (DWORD)GetWindowLongPtrW(g_pinWnd, GWL_STYLE);
    DWORD exStyle = (DWORD)GetWindowLongPtrW(g_pinWnd, GWL_EXSTYLE);
    AdjustWindowRectExForDpi(&windowRect, style, FALSE, exStyle, dpi);
    int windowWidth = windowRect.right - windowRect.left;
    int windowHeight = windowRect.bottom - windowRect.top;
    SetWindowPos(g_pinWnd, HWND_TOPMOST, 0, 0, windowWidth, windowHeight,
                 SWP_NOMOVE | SWP_NOACTIVATE);
    RECT r;
    GetWindowRect(g_pinWnd, &r);
    int sw = GetSystemMetrics(SM_CXSCREEN), sh = GetSystemMetrics(SM_CYSCREEN);
    SetWindowPos(g_pinWnd, HWND_TOPMOST, (sw - (r.right - r.left)) / 2,
                 (sh - (r.bottom - r.top)) / 2, 0, 0,
                 SWP_NOSIZE | SWP_SHOWWINDOW);
    MSG msg = {};
    while (!g_pinDialogDone) {
        BOOL result = GetMessageW(&msg, nullptr, 0, 0);
        if (result <= 0) {
            if (result == 0)
                PostQuitMessage((int)msg.wParam);
            break;
        }
        if (!IsDialogMessageW(g_pinWnd, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    if (g_pinDialogCancelled)
        return false;
    StringCchCopyW(out, outCount, g_pinInput);
    return true;
}

static bool AskForUnlock() {
    if (!g_pinHash[0]) {
        ShowShield(false);
        return true;
    }
    wchar_t entered[64] = {}, hash[32] = {};
    if (!PromptCode(L"ShadowGuard - Unlock", false, entered,
                    ARRAYSIZE(entered)))
        return false;
    HashToText(entered, hash, ARRAYSIZE(hash));
    if (_wcsicmp(hash, g_pinHash) == 0) {
        ShowShield(false);
        return true;
    }
    MessageBoxW(g_mainWnd,
                L"Incorrect PIN. The privacy shield is still active.",
                L"ShadowGuard", MB_ICONWARNING | MB_TOPMOST);
    return false;
}

static void SetOrChangePin() {
    wchar_t entered[64] = {}, confirm[64] = {}, hash[32] = {};
    if (g_pinHash[0]) {
        wchar_t old[64] = {}, oldHash[32] = {};
        if (!PromptCode(L"ShadowGuard - Verify current PIN", false, old,
                        ARRAYSIZE(old)))
            return;
        HashToText(old, oldHash, ARRAYSIZE(oldHash));
        if (_wcsicmp(oldHash, g_pinHash) != 0) {
            MessageBoxW(g_mainWnd, L"Incorrect current PIN.", L"ShadowGuard",
                        MB_ICONWARNING | MB_TOPMOST);
            return;
        }
    }
    if (!PromptCode(L"ShadowGuard - Set PIN", true, entered,
                    ARRAYSIZE(entered)))
        return;
    size_t len = wcslen(entered);
    if (len < 4 || len > 12) {
        MessageBoxW(g_mainWnd, L"PIN must contain 4 to 12 digits.",
                    L"ShadowGuard", MB_ICONWARNING | MB_TOPMOST);
        return;
    }
    if (!PromptCode(L"ShadowGuard - Confirm PIN", true, confirm,
                    ARRAYSIZE(confirm)))
        return;
    if (wcscmp(entered, confirm) != 0) {
        MessageBoxW(g_mainWnd, L"PINs do not match.", L"ShadowGuard",
                    MB_ICONWARNING | MB_TOPMOST);
        return;
    }
    HashToText(entered, hash, ARRAYSIZE(hash));
    wchar_t previousHash[ARRAYSIZE(g_pinHash)] = {};
    StringCchCopyW(previousHash, ARRAYSIZE(previousHash), g_pinHash);
    StringCchCopyW(g_pinHash, ARRAYSIZE(g_pinHash), hash);
    if (!SavePinHash()) {
        StringCchCopyW(g_pinHash, ARRAYSIZE(g_pinHash), previousHash);
        MessageBoxW(g_mainWnd, L"Could not save the ShadowGuard PIN.",
                    L"ShadowGuard", MB_ICONERROR | MB_TOPMOST);
        return;
    }
    MessageBoxW(g_mainWnd, L"Your ShadowGuard PIN has been saved.",
                L"ShadowGuard", MB_ICONINFORMATION | MB_TOPMOST);
}

static void ChooseWallpaper() {
    OPENFILENAMEW ofn = {};
    wchar_t path[MAX_PATH] = {};
    StringCchCopyW(path, ARRAYSIZE(path), g_wallpaper);
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_mainWnd;
    ofn.lpstrFile = path;
    ofn.nMaxFile = ARRAYSIZE(path);
    ofn.lpstrFilter =
        L"Image files\0*.jpg;*.jpeg;*.png;*.bmp;*.gif\0All files\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    ofn.lpstrTitle = L"Choose ShadowGuard wallpaper";
    if (GetOpenFileNameW(&ofn)) {
        wchar_t previousWallpaper[ARRAYSIZE(g_wallpaper)] = {};
        StringCchCopyW(previousWallpaper, ARRAYSIZE(previousWallpaper),
                       g_wallpaper);
        StringCchCopyW(g_wallpaper, ARRAYSIZE(g_wallpaper), path);
        if (!SaveWallpaper()) {
            StringCchCopyW(g_wallpaper, ARRAYSIZE(g_wallpaper),
                           previousWallpaper);
            MessageBoxW(g_mainWnd, L"Could not save the ShadowGuard wallpaper.",
                        L"ShadowGuard", MB_ICONERROR | MB_TOPMOST);
        }
        if (g_shieldWnd)
            InvalidateRect(g_shieldWnd, nullptr, TRUE);
    }
}

static void ShowTrayMenu() {
    HMENU menu = CreatePopupMenu();
    if (!menu)
        return;
    AppendMenuW(menu, MF_STRING | (g_guardEnabled ? MF_GRAYED : 0), MENU_ENABLE,
                L"Enable privacy shield");
    AppendMenuW(menu, MF_STRING | (!g_guardEnabled ? MF_GRAYED : 0),
                MENU_DISABLE, L"Disable privacy shield (PIN)");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, MENU_PIN,
                g_pinHash[0] ? L"Change unlock PIN..." : L"Set unlock PIN...");
    AppendMenuW(menu, MF_STRING, MENU_WALLPAPER, L"Choose guard wallpaper...");
    if (!g_guardEnabled) {
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(menu, MF_STRING, MENU_EXIT, L"Exit ShadowGuard");
    }
    POINT pt = {};
    GetCursorPos(&pt);
    SetForegroundWindow(g_mainWnd);
    TrackPopupMenu(menu, TPM_RIGHTBUTTON | TPM_BOTTOMALIGN | TPM_LEFTALIGN,
                   pt.x, pt.y, 0, g_mainWnd, nullptr);
    DestroyMenu(menu);
    PostMessageW(g_mainWnd, WM_NULL, 0, 0);
}

static LRESULT CALLBACK MainProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (g_taskbarCreated && msg == g_taskbarCreated) {
        g_trayAdded = false;
        UpdateTrayIcon();
        return 0;
    }
    switch (msg) {
        case WM_TRAY_CALLBACK:
            if (LOWORD(lp) == WM_LBUTTONUP || LOWORD(lp) == NIN_SELECT) {
                if (g_guardEnabled)
                    AskForUnlock();
                else
                    ShowShield(true);
                return 0;
            }
            if (LOWORD(lp) == WM_RBUTTONUP || LOWORD(lp) == WM_CONTEXTMENU) {
                ShowTrayMenu();
                return 0;
            }
            break;
        case WM_HOTKEY:
            if (wp == HOTKEY_EMERGENCY) {
                ShowShield(false);
                return 0;
            }
            if (wp == HOTKEY_UNLOCK && g_guardEnabled) {
                AskForUnlock();
                return 0;
            }
            break;
        case WM_COMMAND:
            switch (LOWORD(wp)) {
                case MENU_ENABLE:
                    ShowShield(true);
                    return 0;
                case MENU_DISABLE:
                    if (g_guardEnabled)
                        AskForUnlock();
                    return 0;
                case MENU_PIN:
                    if (!g_guardEnabled)
                        SetOrChangePin();
                    return 0;
                case MENU_WALLPAPER:
                    if (!g_guardEnabled)
                        ChooseWallpaper();
                    return 0;
                case MENU_EXIT:
                    if (!g_guardEnabled)
                        DestroyWindow(hwnd);
                    return 0;
            }
            break;
        case WM_DESTROY:
            UnregisterShieldHotkeys();
            if (g_trayAdded) {
                Shell_NotifyIconW(NIM_DELETE, &g_nid);
                g_trayAdded = false;
            }
            if (g_shieldWnd) {
                DestroyWindow(g_shieldWnd);
                g_shieldWnd = nullptr;
            }
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static DWORD WINAPI TrayThread(LPVOID) {
    GdiplusStartupInput gdiplusStartupInput;
    if (GdiplusStartup(&g_gdiplusToken, &gdiplusStartupInput, nullptr) != Ok)
        g_gdiplusToken = 0;
    LoadSettings();
    g_taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    WNDCLASSW wc = {};
    wc.lpfnWndProc = MainProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kMainClass;
    RegisterClassW(&wc);
    g_mainWnd = CreateWindowExW(WS_EX_TOOLWINDOW, kMainClass, L"ShadowGuard",
                                WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                                GetModuleHandleW(nullptr), nullptr);
    if (!g_mainWnd) {
        if (g_gdiplusToken)
            GdiplusShutdown(g_gdiplusToken);
        return 1;
    }
    UpdateTrayIcon();
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    UnregisterShieldHotkeys();
    g_mainWnd = nullptr;
    if (g_gdiplusToken)
        GdiplusShutdown(g_gdiplusToken);
    return 0;
}

BOOL WhTool_ModInit() {
    g_thread = CreateThread(nullptr, 0, TrayThread, nullptr, 0, nullptr);
    return g_thread != nullptr;
}
void WhTool_ModSettingsChanged() {}
void WhTool_ModUninit() {
    if (g_mainWnd) {
        PostMessageW(g_mainWnd, WM_HOTKEY, HOTKEY_EMERGENCY, 0);
        PostMessageW(g_mainWnd, WM_COMMAND, MAKEWPARAM(MENU_EXIT, 0), 0);
    }
    if (g_thread) {
        WaitForSingleObject(g_thread, 3000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
}

// clang-format off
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
// clang-format on

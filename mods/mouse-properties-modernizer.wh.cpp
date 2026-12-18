// ==WindhawkMod==
// @id              mouse-properties-modernizer
// @name            Mouse Properties WinUI Modernizer
// @description     Modernizes the Control Panel Mouse Properties (main.cpl) dialog with WinUI 3 controls, settings cards, and automatic Light/Dark mode
// @version         1.0
// @author          wdhairyaa
// @github          https://github.com/wdhairyaa
// @license         MIT
// @include         rundll32.exe
// @compilerOptions -lcomctl32 -ldwmapi -lgdi32 -lgdiplus -luxtheme -ladvapi32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Mouse Properties WinUI Modernizer

Modernizes the classic Control Panel **Mouse Properties** (`main.cpl`) dialog in
Windows 11 to match **WinUI 3 / Fluent Design** aesthetics, with automatic
Light and Dark mode support.

## Features
- **Automatic Light & Dark Mode:** Follows your Windows app theme (`AppsUseLightTheme`) and updates live when you switch themes or accent colors, with optional manual Light/Dark overrides.
- **WinUI 3 Window & Title Bar:** Applies Windows 11 rounded corners, immersive dark title bar, and seamless caption styling via `DwmSetWindowAttribute`.
- **WinUI 3 Settings Cards & Spacing:** Reflows group boxes into elevated rounded WinUI 3 cards with generous vertical spacing, `Segoe UI` typography, and non-overlapping headers.
- **WinUI 3 Controls:**
  - **Tabs (`SysTabControl32`):** Padded borderless tab bar with hover and active pills.
  - **Buttons, Checkboxes & Radio Buttons:** Anti-aliased GDI+ WinUI controls without clipping, plus an accent-filled primary button (`OK`).
  - **Sliders (`msctls_trackbar32`):** WinUI-style rounded track with active accent fill and circular thumb.
  - **Pointers & Scheme Picker:** Custom WinUI `ComboBox` + custom-painted WinUI `ComboLBox` dropdown flyout, plus lossless `DrawIconEx`-captured cursor icons in the Customize list.
  - **Wheel & Hardware:** WinUI `Edit`, `msctls_updown32` steppers, and custom-drawn `SysListView32` device list with themed header.

## Before
![Before](https://raw.githubusercontent.com/wdhairyaa/windhawk-mod-assets/main/mouse-properties-modernizer/before.png)

## After (Light Mode)
![After (Light Mode)](https://raw.githubusercontent.com/wdhairyaa/windhawk-mod-assets/main/mouse-properties-modernizer/after-light.png)

## After (Dark Mode)
![After (Dark Mode)](https://raw.githubusercontent.com/wdhairyaa/windhawk-mod-assets/main/mouse-properties-modernizer/after-dark.png)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- themeMode: auto
  $name: Theme mode
  $description: Choose whether to follow Windows Light/Dark mode automatically or force a specific theme.
  $options:
  - auto: Automatic (follow Windows app theme)
  - dark: Always Dark
  - light: Always Light
- accentPrimaryButtons: true
  $name: Accent-colored default buttons
  $description: Fill the default/primary button (such as OK) with your Windows accent color.
- settingsCards: true
  $name: Render group boxes as WinUI cards
  $description: Replace classic etched group boxes with elevated WinUI 3 settings cards.
- debugLogging: false
  $name: Enable verbose debug logging
  $description: Log window subclassing and theme updates to Windhawk's log output.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <commctrl.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <prsht.h>
#include <uxtheme.h>
#include <vssym32.h>
#include <windowsx.h>

#include <algorithm>
#include <atomic>
#include <cwchar>
#include <mutex>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

// ---------------------------------------------------------------------------
// Settings & Theme State
// ---------------------------------------------------------------------------

enum class ThemeModeSetting {
    Auto,
    Dark,
    Light,
};

struct ModSettings {
    std::atomic<ThemeModeSetting> themeMode{ThemeModeSetting::Auto};
    std::atomic<bool> accentPrimaryButtons{true};
    std::atomic<bool> settingsCards{true};
    std::atomic<bool> debugLogging{false};
};

ModSettings g_settings;

struct ThemePalette {
    bool isDark = false;

    COLORREF windowBg = 0;
    COLORREF cardBg = 0;
    COLORREF cardBorder = 0;
    COLORREF controlBg = 0;
    COLORREF controlHoverBg = 0;
    COLORREF controlPressedBg = 0;
    COLORREF controlBorder = 0;
    COLORREF controlBorderStrong = 0;
    COLORREF inputBg = 0;
    COLORREF textPrimary = 0;
    COLORREF textSecondary = 0;
    COLORREF textDisabled = 0;
    COLORREF accent = 0;
    COLORREF accentHover = 0;
    COLORREF accentPressed = 0;
    COLORREF accentText = 0;
    COLORREF tabHoverBg = 0;
    COLORREF trackBg = 0;
    COLORREF thumbOuter = 0;
    COLORREF selectionBg = 0;
};

ThemePalette g_palette;
std::mutex g_stateMutex;

HBRUSH g_windowBgBrush = nullptr;
HBRUSH g_cardBgBrush = nullptr;
HBRUSH g_inputBgBrush = nullptr;

ULONG_PTR g_gdiplusToken = 0;
std::atomic<bool> g_gdiplusStarted{false};

// Undocumented uxtheme.dll ordinals for Win32 Dark Mode (Windows 10 1903+ / 11)
enum PreferredAppMode {
    PAM_DEFAULT = 0,
    PAM_ALLOW_DARK = 1,
    PAM_FORCE_DARK = 2,
    PAM_FORCE_LIGHT = 3,
    PAM_MAX = 4
};

using FnSetPreferredAppMode = PreferredAppMode(WINAPI*)(PreferredAppMode appMode);
using FnAllowDarkModeForWindow = BOOL(WINAPI*)(HWND hwnd, BOOL allow);
using FnFlushMenuThemes = void(WINAPI*)();
using FnRefreshImmersiveColorPolicyState = void(WINAPI*)();

FnSetPreferredAppMode g_SetPreferredAppMode = nullptr;
FnAllowDarkModeForWindow g_AllowDarkModeForWindow = nullptr;
FnFlushMenuThemes g_FlushMenuThemes = nullptr;
FnRefreshImmersiveColorPolicyState g_RefreshImmersiveColorPolicyState = nullptr;

void InitUxThemeDarkModeAPIs() {
    static std::once_flag once;
    std::call_once(once, []() {
        HMODULE hUxTheme = LoadLibraryW(L"uxtheme.dll");
        if (!hUxTheme) return;
        g_AllowDarkModeForWindow = reinterpret_cast<FnAllowDarkModeForWindow>(
            GetProcAddress(hUxTheme, MAKEINTRESOURCEA(133)));
        g_SetPreferredAppMode = reinterpret_cast<FnSetPreferredAppMode>(
            GetProcAddress(hUxTheme, MAKEINTRESOURCEA(135)));
        g_FlushMenuThemes = reinterpret_cast<FnFlushMenuThemes>(
            GetProcAddress(hUxTheme, MAKEINTRESOURCEA(136)));
        g_RefreshImmersiveColorPolicyState = reinterpret_cast<FnRefreshImmersiveColorPolicyState>(
            GetProcAddress(hUxTheme, MAKEINTRESOURCEA(104)));
    });
}

void LogDebug(PCWSTR fmt, ...) {
    if (!g_settings.debugLogging.load()) return;
    WCHAR buf[512];
    va_list args;
    va_start(args, fmt);
    _vsnwprintf_s(buf, ARRAYSIZE(buf), _TRUNCATE, fmt, args);
    va_end(args);
    Wh_Log(L"%s", buf);
}

void LoadSettings() {
    PCWSTR modeStr = Wh_GetStringSetting(L"themeMode");
    if (modeStr) {
        if (wcscmp(modeStr, L"dark") == 0) {
            g_settings.themeMode = ThemeModeSetting::Dark;
        } else if (wcscmp(modeStr, L"light") == 0) {
            g_settings.themeMode = ThemeModeSetting::Light;
        } else {
            g_settings.themeMode = ThemeModeSetting::Auto;
        }
        Wh_FreeStringSetting(modeStr);
    } else {
        g_settings.themeMode = ThemeModeSetting::Auto;
    }

    g_settings.accentPrimaryButtons = Wh_GetIntSetting(L"accentPrimaryButtons") != 0;
    g_settings.settingsCards = Wh_GetIntSetting(L"settingsCards") != 0;
    g_settings.debugLogging = Wh_GetIntSetting(L"debugLogging") != 0;
}

bool QuerySystemDarkMode() {
    ThemeModeSetting mode = g_settings.themeMode.load();
    if (mode == ThemeModeSetting::Dark) return true;
    if (mode == ThemeModeSetting::Light) return false;

    DWORD value = 1;
    DWORD size = sizeof(value);
    LSTATUS status = RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"AppsUseLightTheme",
        RRF_RT_REG_DWORD,
        nullptr,
        &value,
        &size);
    if (status == ERROR_SUCCESS) {
        return value == 0;
    }
    return false;
}

COLORREF AdjustColor(COLORREF c, int delta) {
    auto clamp = [](int v) -> BYTE {
        return static_cast<BYTE>(std::max(0, std::min(255, v)));
    };
    return RGB(
        clamp(GetRValue(c) + delta),
        clamp(GetGValue(c) + delta),
        clamp(GetBValue(c) + delta));
}

bool IsColorLight(COLORREF c) {
    double lum = (0.299 * GetRValue(c) + 0.587 * GetGValue(c) + 0.114 * GetBValue(c)) / 255.0;
    return lum > 0.55;
}

COLORREF QuerySystemAccentColor(bool isDark) {
    DWORD abgr = 0;
    DWORD size = sizeof(abgr);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\DWM",
            L"AccentColor",
            RRF_RT_REG_DWORD,
            nullptr,
            &abgr,
            &size) == ERROR_SUCCESS &&
        abgr != 0) {
        COLORREF base = RGB(abgr & 0xFF, (abgr >> 8) & 0xFF, (abgr >> 16) & 0xFF);
        if (isDark && !IsColorLight(base)) {
            return AdjustColor(base, 48);
        }
        return base;
    }
    return isDark ? RGB(96, 205, 255) : RGB(0, 103, 192);
}

void RebuildThemePalette() {
    std::lock_guard<std::mutex> lock(g_stateMutex);

    bool isDark = QuerySystemDarkMode();
    COLORREF accent = QuerySystemAccentColor(isDark);

    g_palette.isDark = isDark;
    g_palette.accent = accent;
    g_palette.accentHover = isDark ? AdjustColor(accent, -16) : AdjustColor(accent, 16);
    g_palette.accentPressed = isDark ? AdjustColor(accent, -32) : AdjustColor(accent, -18);
    g_palette.accentText = IsColorLight(accent) ? RGB(0, 0, 0) : RGB(255, 255, 255);

    if (isDark) {
        g_palette.windowBg = RGB(32, 32, 32);           // #202020
        g_palette.cardBg = RGB(43, 43, 43);             // #2B2B2B
        g_palette.cardBorder = RGB(58, 58, 58);         // #3A3A3A
        g_palette.controlBg = RGB(52, 52, 52);          // #343434
        g_palette.controlHoverBg = RGB(62, 62, 62);     // #3E3E3E
        g_palette.controlPressedBg = RGB(45, 45, 45);   // #2D2D2D
        g_palette.controlBorder = RGB(75, 75, 75);      // #4B4B4B
        g_palette.controlBorderStrong = RGB(155, 155, 155);
        g_palette.inputBg = RGB(40, 40, 40);            // #282828
        g_palette.textPrimary = RGB(255, 255, 255);
        g_palette.textSecondary = RGB(195, 195, 195);
        g_palette.textDisabled = RGB(120, 120, 120);
        g_palette.tabHoverBg = RGB(50, 50, 50);
        g_palette.trackBg = RGB(102, 102, 102);
        g_palette.thumbOuter = RGB(69, 69, 69);
        g_palette.selectionBg = RGB(58, 58, 58);
    } else {
        g_palette.windowBg = RGB(243, 243, 243);        // #F3F3F3
        g_palette.cardBg = RGB(251, 251, 251);          // #FBFBFB
        g_palette.cardBorder = RGB(229, 229, 229);      // #E5E5E5
        g_palette.controlBg = RGB(254, 254, 254);       // #FEFEFE
        g_palette.controlHoverBg = RGB(246, 246, 246);  // #F6F6F6
        g_palette.controlPressedBg = RGB(238, 238, 238);
        g_palette.controlBorder = RGB(209, 209, 209);   // #D1D1D1
        g_palette.controlBorderStrong = RGB(134, 134, 134);
        g_palette.inputBg = RGB(255, 255, 255);
        g_palette.textPrimary = RGB(27, 27, 27);        // #1B1B1B
        g_palette.textSecondary = RGB(92, 92, 92);      // #5C5C5C
        g_palette.textDisabled = RGB(158, 158, 158);
        g_palette.tabHoverBg = RGB(234, 234, 234);
        g_palette.trackBg = RGB(158, 158, 158);
        g_palette.thumbOuter = RGB(255, 255, 255);
        g_palette.selectionBg = RGB(232, 232, 232);
    }

    if (g_windowBgBrush) DeleteObject(g_windowBgBrush);
    if (g_cardBgBrush) DeleteObject(g_cardBgBrush);
    if (g_inputBgBrush) DeleteObject(g_inputBgBrush);

    g_windowBgBrush = CreateSolidBrush(g_palette.windowBg);
    g_cardBgBrush = CreateSolidBrush(g_palette.cardBg);
    g_inputBgBrush = CreateSolidBrush(g_palette.inputBg);

    InitUxThemeDarkModeAPIs();
    if (g_RefreshImmersiveColorPolicyState) {
        g_RefreshImmersiveColorPolicyState();
    }
    if (g_SetPreferredAppMode) {
        g_SetPreferredAppMode(isDark ? PAM_FORCE_DARK : PAM_FORCE_LIGHT);
    }
    if (g_FlushMenuThemes) {
        g_FlushMenuThemes();
    }
}

Gdiplus::Color ToGdipColor(COLORREF c, BYTE alpha = 255) {
    return Gdiplus::Color(alpha, GetRValue(c), GetGValue(c), GetBValue(c));
}

void AddRoundedRectPath(Gdiplus::GraphicsPath& path, const Gdiplus::RectF& r, float radius) {
    float d = radius * 2.0f;
    if (d > r.Width) d = r.Width;
    if (d > r.Height) d = r.Height;
    if (d <= 0.1f) {
        path.AddRectangle(r);
        return;
    }
    path.AddArc(r.X, r.Y, d, d, 180.0f, 90.0f);
    path.AddArc(r.X + r.Width - d, r.Y, d, d, 270.0f, 90.0f);
    path.AddArc(r.X + r.Width - d, r.Y + r.Height - d, d, d, 0.0f, 90.0f);
    path.AddArc(r.X, r.Y + r.Height - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

UINT GetWindowDpiSafe(HWND hwnd) {
    using FnGetDpiForWindow = UINT(WINAPI*)(HWND);
    static FnGetDpiForWindow fn = reinterpret_cast<FnGetDpiForWindow>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    if (fn && hwnd) {
        UINT dpi = fn(hwnd);
        if (dpi > 0) return dpi;
    }
    HDC hdc = GetDC(hwnd);
    UINT dpi = hdc ? static_cast<UINT>(GetDeviceCaps(hdc, LOGPIXELSX)) : 96;
    if (hdc) ReleaseDC(hwnd, hdc);
    return dpi > 0 ? dpi : 96;
}

int ScaleForDpi(HWND hwnd, int px) {
    return MulDiv(px, static_cast<int>(GetWindowDpiSafe(hwnd)), 96);
}

float ScaleForDpiF(HWND hwnd, float px) {
    return px * (static_cast<float>(GetWindowDpiSafe(hwnd)) / 96.0f);
}

HFONT CreateWinUIFont(HWND hwnd, int pointPx, int weight) {
    LOGFONTW lf{};
    lf.lfHeight = -ScaleForDpi(hwnd, pointPx);
    lf.lfWeight = weight;
    lf.lfQuality = CLEARTYPE_QUALITY;
    lf.lfCharSet = DEFAULT_CHARSET;
    wcscpy_s(lf.lfFaceName, L"Segoe UI");
    return CreateFontIndirectW(&lf);
}

std::wstring GetWindowTextStr(HWND hwnd) {
    int len = GetWindowTextLengthW(hwnd);
    if (len <= 0) return {};
    std::wstring s(static_cast<size_t>(len), L'\0');
    GetWindowTextW(hwnd, s.data(), len + 1);
    return s;
}

std::wstring GetClassNameStr(HWND hwnd) {
    WCHAR cls[128] = {};
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) > 0) {
        return cls;
    }
    return {};
}

// ---------------------------------------------------------------------------
// DrawIconEx Hook (Lossless icon capture for Pointers Customize ListBox)
// ---------------------------------------------------------------------------

using FnDrawIconEx = BOOL(WINAPI*)(HDC hdc, int xLeft, int yTop, HICON hIcon, int cxWidth,
                                   int cyWidth, UINT istepIfAniCur, HBRUSH hbrFlickerFreeDraw,
                                   UINT diFlags);
FnDrawIconEx g_origDrawIconEx = nullptr;

thread_local bool g_capturingListBoxIcon = false;
thread_local HICON g_capturedIcon = nullptr;
thread_local int g_capturedCx = 0;
thread_local int g_capturedCy = 0;

BOOL WINAPI HookedDrawIconEx(HDC hdc, int xLeft, int yTop, HICON hIcon, int cxWidth,
                             int cyWidth, UINT istepIfAniCur, HBRUSH hbrFlickerFreeDraw,
                             UINT diFlags) {
    if (g_capturingListBoxIcon && hIcon) {
        g_capturedIcon = hIcon;
        g_capturedCx = cxWidth;
        g_capturedCy = cyWidth;
        return TRUE;
    }
    return g_origDrawIconEx(hdc, xLeft, yTop, hIcon, cxWidth, cyWidth, istepIfAniCur,
                            hbrFlickerFreeDraw, diFlags);
}

// ---------------------------------------------------------------------------
// Subclass Management & State
// ---------------------------------------------------------------------------

constexpr UINT_PTR kSubclassId = 0x57494E55;  // 'WINU'

struct ControlState {
    bool hovered = false;
    bool pressed = false;
    bool trackingMouse = false;
    int hoveredTab = -1;
    int upDownHotPart = 0;   // 0=none, 1=up, 2=down
    int hotListItem = -1;    // for ComboLBox hover tracking
    bool hoveringScrollbar = false;
    bool draggingScrollbar = false;
    int wheelAccum = 0;
};

std::unordered_map<HWND, ControlState> g_controlStates;
std::unordered_set<HWND> g_trackedDialogs;
std::unordered_set<HWND> g_reflowedPages;
std::unordered_set<HWND> g_subclassedAux;
std::atomic<HWND> g_mainPropSheet{nullptr};
std::atomic<bool> g_sheetExpanded{false};
std::atomic<HHOOK> g_cbtHook{nullptr};

ControlState& GetControlState(HWND hwnd) {
    return g_controlStates[hwnd];
}

void TrackMouseLeave(HWND hwnd, ControlState& st) {
    if (!st.trackingMouse) {
        TRACKMOUSEEVENT tme{};
        tme.cbSize = sizeof(tme);
        tme.dwFlags = TME_LEAVE;
        tme.hwndTrack = hwnd;
        if (TrackMouseEvent(&tme)) {
            st.trackingMouse = true;
        }
    }
}

void ApplyDwmToTopLevelWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    if ((GetWindowLongW(hwnd, GWL_STYLE) & WS_CHILD) != 0) return;

    BOOL dark = g_palette.isDark ? TRUE : FALSE;
    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));

    DWM_WINDOW_CORNER_PREFERENCE corner = DWMWCP_ROUND;
    DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));

    COLORREF captionColor = g_palette.windowBg;
    DwmSetWindowAttribute(hwnd, DWMWA_CAPTION_COLOR, &captionColor, sizeof(captionColor));

    COLORREF textColor = g_palette.textPrimary;
    DwmSetWindowAttribute(hwnd, DWMWA_TEXT_COLOR, &textColor, sizeof(textColor));

    if (g_AllowDarkModeForWindow) {
        g_AllowDarkModeForWindow(hwnd, dark);
    }

    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

bool IsControlInsideGroupBox(HWND hwnd) {
    HWND parent = GetParent(hwnd);
    if (!parent) return false;

    RECT rcCtrl{};
    GetWindowRect(hwnd, &rcCtrl);
    POINT ptCenter{(rcCtrl.left + rcCtrl.right) / 2, (rcCtrl.top + rcCtrl.bottom) / 2};

    HWND child = GetWindow(parent, GW_CHILD);
    while (child) {
        if (child != hwnd) {
            std::wstring cls = GetClassNameStr(child);
            if (_wcsicmp(cls.c_str(), L"Button") == 0) {
                LONG style = GetWindowLongW(child, GWL_STYLE);
                if ((style & BS_TYPEMASK) == BS_GROUPBOX) {
                    RECT rcGroup{};
                    GetWindowRect(child, &rcGroup);
                    if (PtInRect(&rcGroup, ptCenter)) {
                        return true;
                    }
                }
            }
        }
        child = GetWindow(child, GW_HWNDNEXT);
    }
    return false;
}

void ApplyThemeToChildControl(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    std::wstring cls = GetClassNameStr(hwnd);
    BOOL dark = g_palette.isDark ? TRUE : FALSE;

    if (g_AllowDarkModeForWindow) {
        g_AllowDarkModeForWindow(hwnd, dark);
    }

    if (_wcsicmp(cls.c_str(), L"ComboBox") == 0) {
        SetWindowTheme(hwnd, dark ? L"DarkMode_CFD" : L"CFD", nullptr);
    } else if (_wcsicmp(cls.c_str(), L"Edit") == 0 ||
               _wcsicmp(cls.c_str(), L"ListBox") == 0 ||
               _wcsicmp(cls.c_str(), L"ComboLBox") == 0) {
        SetWindowTheme(hwnd, dark ? L"DarkMode_Explorer" : L"Explorer", nullptr);
    } else if (_wcsicmp(cls.c_str(), L"SysListView32") == 0) {
        SetWindowTheme(hwnd, dark ? L"DarkMode_Explorer" : L"Explorer", nullptr);
        ListView_SetBkColor(hwnd, g_palette.inputBg);
        ListView_SetTextBkColor(hwnd, g_palette.inputBg);
        ListView_SetTextColor(hwnd, g_palette.textPrimary);
        HWND header = ListView_GetHeader(hwnd);
        if (header) {
            if (g_AllowDarkModeForWindow) g_AllowDarkModeForWindow(header, dark);
            SetWindowTheme(header, L"", L"");
        }
    } else if (_wcsicmp(cls.c_str(), L"ScrollBar") == 0 ||
               _wcsicmp(cls.c_str(), L"tooltips_class32") == 0) {
        SetWindowTheme(hwnd, dark ? L"DarkMode_Explorer" : L"Explorer", nullptr);
    }
}

void RefreshAllWindowThemes();
void ModernizeWindowTree(HWND root);

void ConfigureTabControlPadding(HWND tab) {
    if (!tab || !IsWindow(tab)) return;
    TabCtrl_SetPadding(tab, ScaleForDpi(tab, 14), ScaleForDpi(tab, 7));
    TabCtrl_SetMinTabWidth(tab, ScaleForDpi(tab, 62));
    HFONT hFont = reinterpret_cast<HFONT>(SendMessageW(tab, WM_GETFONT, 0, 0));
    if (hFont) {
        SendMessageW(tab, WM_SETFONT, reinterpret_cast<WPARAM>(hFont), TRUE);
    }
}

// ---------------------------------------------------------------------------
// Page Layout Reflow (Card header padding + inter-card vertical spacing)
// ---------------------------------------------------------------------------

void ReflowPropertyPageForCards(HWND page) {
    if (!page || !IsWindow(page)) return;
    if ((GetWindowLongW(page, GWL_STYLE) & WS_CHILD) == 0) return;
    if (g_reflowedPages.find(page) != g_reflowedPages.end()) return;
    g_reflowedPages.insert(page);

    HWND child = GetWindow(page, GW_CHILD);
    while (child) {
        if (_wcsicmp(GetClassNameStr(child).c_str(), L"Button") == 0) {
            LONG style = GetWindowLongW(child, GWL_STYLE);
            LONG btnType = style & BS_TYPEMASK;
            bool isCheckOrRadio = (btnType == BS_CHECKBOX || btnType == BS_AUTOCHECKBOX ||
                                   btnType == BS_3STATE || btnType == BS_AUTO3STATE ||
                                   btnType == BS_RADIOBUTTON || btnType == BS_AUTORADIOBUTTON);
            if (isCheckOrRadio && (style & BS_MULTILINE) == 0) {
                RECT rc{};
                GetWindowRect(child, &rc);
                MapWindowPoints(HWND_DESKTOP, page, reinterpret_cast<LPPOINT>(&rc), 2);
                int minH = ScaleForDpi(page, 20);
                int curH = rc.bottom - rc.top;
                if (curH < minH) {
                    int diff = minH - curH;
                    SetWindowPos(child, nullptr, rc.left, rc.top - diff / 2,
                                 rc.right - rc.left, minH, SWP_NOZORDER | SWP_NOACTIVATE);
                }
            }
        }
        child = GetWindow(child, GW_HWNDNEXT);
    }

    if (!g_settings.settingsCards.load()) return;

    struct GroupInfo {
        HWND hwnd;
        RECT rc;
    };
    std::vector<GroupInfo> groups;

    child = GetWindow(page, GW_CHILD);
    while (child) {
        if (_wcsicmp(GetClassNameStr(child).c_str(), L"Button") == 0) {
            if ((GetWindowLongW(child, GWL_STYLE) & BS_TYPEMASK) == BS_GROUPBOX) {
                RECT rc{};
                GetWindowRect(child, &rc);
                MapWindowPoints(HWND_DESKTOP, page, reinterpret_cast<LPPOINT>(&rc), 2);
                groups.push_back({child, rc});
            }
        }
        child = GetWindow(child, GW_HWNDNEXT);
    }

    if (groups.empty()) return;

    std::sort(groups.begin(), groups.end(),
              [](const GroupInfo& a, const GroupInfo& b) { return a.rc.top < b.rc.top; });

    int extraPerCard = ScaleForDpi(page, 14);
    int cardGap = ScaleForDpi(page, 8);
    int totalExtra = static_cast<int>(groups.size()) * extraPerCard +
                     std::max(0, static_cast<int>(groups.size()) - 1) * cardGap;

    HWND sheet = GetParent(page);
    if (sheet && !g_sheetExpanded.exchange(true)) {
        int sheetExtra = ScaleForDpi(sheet, 66);
        RECT rcSheet{};
        GetWindowRect(sheet, &rcSheet);
        SetWindowPos(sheet, nullptr, 0, 0,
                     rcSheet.right - rcSheet.left,
                     (rcSheet.bottom - rcSheet.top) + sheetExtra,
                     SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);

        HWND sChild = GetWindow(sheet, GW_CHILD);
        while (sChild) {
            std::wstring cls = GetClassNameStr(sChild);
            RECT rc{};
            GetWindowRect(sChild, &rc);
            MapWindowPoints(HWND_DESKTOP, sheet, reinterpret_cast<LPPOINT>(&rc), 2);
            if (_wcsicmp(cls.c_str(), L"SysTabControl32") == 0) {
                SetWindowPos(sChild, nullptr, 0, 0,
                             rc.right - rc.left,
                             (rc.bottom - rc.top) + sheetExtra,
                             SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
                ConfigureTabControlPadding(sChild);
            } else if (_wcsicmp(cls.c_str(), L"Button") == 0) {
                SetWindowPos(sChild, nullptr, rc.left, rc.top + sheetExtra, 0, 0,
                             SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
            }
            sChild = GetWindow(sChild, GW_HWNDNEXT);
        }
    }

    RECT rcPage{};
    GetWindowRect(page, &rcPage);
    MapWindowPoints(HWND_DESKTOP, sheet, reinterpret_cast<LPPOINT>(&rcPage), 2);
    int tabOffset = 0;
    if (sheet) {
        HWND tab = FindWindowExW(sheet, nullptr, L"SysTabControl32", nullptr);
        if (tab) {
            RECT rcTabDisplay{};
            GetClientRect(tab, &rcTabDisplay);
            TabCtrl_AdjustRect(tab, FALSE, &rcTabDisplay);
            MapWindowPoints(tab, sheet, reinterpret_cast<LPPOINT>(&rcTabDisplay), 2);
            if (rcTabDisplay.top > rcPage.top) {
                tabOffset = rcTabDisplay.top - rcPage.top;
            }
        }
    }

    SetWindowPos(page, nullptr, rcPage.left, rcPage.top + tabOffset,
                 rcPage.right - rcPage.left,
                 (rcPage.bottom - rcPage.top) + totalExtra,
                 SWP_NOZORDER | SWP_NOACTIVATE);

    child = GetWindow(page, GW_CHILD);
    while (child) {
        bool isGroup = false;
        if (_wcsicmp(GetClassNameStr(child).c_str(), L"Button") == 0) {
            if ((GetWindowLongW(child, GWL_STYLE) & BS_TYPEMASK) == BS_GROUPBOX) {
                isGroup = true;
            }
        }
        if (!isGroup) {
            RECT rc{};
            GetWindowRect(child, &rc);
            MapWindowPoints(HWND_DESKTOP, page, reinterpret_cast<LPPOINT>(&rc), 2);
            POINT pt{(rc.left + rc.right) / 2, (rc.top + rc.bottom) / 2};

            int shift = 0;
            bool foundGroup = false;
            for (size_t i = 0; i < groups.size(); ++i) {
                if (PtInRect(&groups[i].rc, pt)) {
                    shift = static_cast<int>(i + 1) * extraPerCard +
                            static_cast<int>(i) * cardGap;
                    foundGroup = true;
                    break;
                }
            }
            if (!foundGroup) {
                int passedGroups = 0;
                for (const auto& grp : groups) {
                    if (pt.y > grp.rc.bottom) {
                        ++passedGroups;
                    }
                }
                if (passedGroups > 0) {
                    shift = passedGroups * extraPerCard + (passedGroups - 1) * cardGap;
                }
            }

            if (shift != 0) {
                SetWindowPos(child, nullptr, rc.left, rc.top + shift, 0, 0,
                             SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
            }
        }
        child = GetWindow(child, GW_HWNDNEXT);
    }

    for (size_t i = 0; i < groups.size(); ++i) {
        const RECT& r = groups[i].rc;
        int topShift = static_cast<int>(i) * (extraPerCard + cardGap);
        SetWindowPos(groups[i].hwnd, nullptr,
                     r.left, r.top + topShift,
                     r.right - r.left,
                     (r.bottom - r.top) + extraPerCard,
                     SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

// ---------------------------------------------------------------------------
// Custom GDI+ Control Painters
// ---------------------------------------------------------------------------

void PaintPushButton(HWND hwnd, HDC hdc, const ControlState& st) {
    RECT rc{};
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    LONG style = GetWindowLongW(hwnd, GWL_STYLE);
    bool enabled = (style & WS_DISABLED) == 0;
    bool isDefault = ((style & BS_TYPEMASK) == BS_DEFPUSHBUTTON);
    bool useAccent = isDefault && g_settings.accentPrimaryButtons.load() && enabled;
    bool focused = (GetFocus() == hwnd);

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

    {
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);

        bool inCard = g_settings.settingsCards.load() && IsControlInsideGroupBox(hwnd);
        g.Clear(ToGdipColor(inCard ? g_palette.cardBg : g_palette.windowBg));

        float pad = 1.0f;
        Gdiplus::RectF rf(pad, pad, static_cast<float>(w) - 2.0f * pad,
                          static_cast<float>(h) - 2.0f * pad);
        float radius = ScaleForDpiF(hwnd, 4.0f);

        COLORREF fill = g_palette.controlBg;
        COLORREF border = g_palette.controlBorder;

        if (!enabled) {
            fill = g_palette.isDark ? RGB(48, 48, 48) : RGB(245, 245, 245);
            border = g_palette.isDark ? RGB(60, 60, 60) : RGB(225, 225, 225);
        } else if (useAccent) {
            fill = st.pressed ? g_palette.accentPressed
                              : (st.hovered ? g_palette.accentHover : g_palette.accent);
            border = fill;
        } else {
            fill = st.pressed ? g_palette.controlPressedBg
                              : (st.hovered ? g_palette.controlHoverBg : g_palette.controlBg);
            if (focused) border = g_palette.accent;
        }

        Gdiplus::GraphicsPath path;
        AddRoundedRectPath(path, rf, radius);
        Gdiplus::SolidBrush fillBrush(ToGdipColor(fill));
        g.FillPath(&fillBrush, &path);

        Gdiplus::Pen borderPen(ToGdipColor(border), 1.0f);
        g.DrawPath(&borderPen, &path);
    }

    HFONT hFont = reinterpret_cast<HFONT>(SendMessageW(hwnd, WM_GETFONT, 0, 0));
    HGDIOBJ oldFont = hFont ? SelectObject(memDC, hFont) : nullptr;
    SetBkMode(memDC, TRANSPARENT);
    COLORREF txtColor = !enabled ? g_palette.textDisabled
                                 : (useAccent ? g_palette.accentText : g_palette.textPrimary);
    SetTextColor(memDC, txtColor);

    std::wstring text = GetWindowTextStr(hwnd);
    if (!text.empty()) {
        DrawTextW(memDC, text.c_str(), static_cast<int>(text.size()), &rc,
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
    if (oldFont) SelectObject(memDC, oldFont);

    BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);
}

void PaintGroupBoxCard(HWND hwnd, HDC hdc) {
    RECT rc{};
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

    {
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.Clear(ToGdipColor(g_palette.windowBg));

        Gdiplus::RectF rf(0.5f, 0.5f, static_cast<float>(w) - 1.5f,
                          static_cast<float>(h) - 1.5f);
        float radius = ScaleForDpiF(hwnd, 8.0f);

        Gdiplus::GraphicsPath path;
        AddRoundedRectPath(path, rf, radius);
        Gdiplus::SolidBrush cardBrush(ToGdipColor(g_palette.cardBg));
        g.FillPath(&cardBrush, &path);

        Gdiplus::Pen borderPen(ToGdipColor(g_palette.cardBorder), 1.0f);
        g.DrawPath(&borderPen, &path);
    }

    std::wstring text = GetWindowTextStr(hwnd);
    if (!text.empty()) {
        HFONT winuiHeaderFont = CreateWinUIFont(hwnd, 13, FW_SEMIBOLD);
        HGDIOBJ oldFont = SelectObject(memDC, winuiHeaderFont);
        SetBkMode(memDC, TRANSPARENT);
        SetTextColor(memDC, g_palette.textPrimary);

        RECT rcText{ScaleForDpi(hwnd, 14), ScaleForDpi(hwnd, 8),
                    w - ScaleForDpi(hwnd, 14), ScaleForDpi(hwnd, 28)};
        DrawTextW(memDC, text.c_str(), static_cast<int>(text.size()), &rcText,
                  DT_LEFT | DT_TOP | DT_SINGLELINE | DT_END_ELLIPSIS);
        SelectObject(memDC, oldFont);
        DeleteObject(winuiHeaderFont);
    }

    BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);
}

void PaintCheckOrRadioButton(HWND hwnd, HDC hdc, const ControlState& st, bool isRadio) {
    RECT rc{};
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    LONG style = GetWindowLongW(hwnd, GWL_STYLE);
    bool enabled = (style & WS_DISABLED) == 0;
    LRESULT checkState = SendMessageW(hwnd, BM_GETCHECK, 0, 0);
    bool checked = (checkState == BST_CHECKED);
    bool indeterminate = (checkState == BST_INDETERMINATE);

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

    bool inCard = g_settings.settingsCards.load() && IsControlInsideGroupBox(hwnd);
    COLORREF bg = inCard ? g_palette.cardBg : g_palette.windowBg;

    int maxFit = std::max(10, h - ScaleForDpi(hwnd, 4));
    int boxSize = std::min(ScaleForDpi(hwnd, 16), maxFit);
    int leftPad = ScaleForDpi(hwnd, 3);
    int gap = ScaleForDpi(hwnd, 8);

    {
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.Clear(ToGdipColor(bg));

        float bx = static_cast<float>(leftPad);
        float by = static_cast<float>(h - boxSize) / 2.0f;
        float bs = static_cast<float>(boxSize);

        if (isRadio) {
            Gdiplus::RectF circle(bx, by, bs, bs);
            if (checked) {
                COLORREF fill = enabled
                                    ? (st.pressed ? g_palette.accentPressed
                                                  : (st.hovered ? g_palette.accentHover
                                                                : g_palette.accent))
                                    : g_palette.textDisabled;
                Gdiplus::SolidBrush accentBrush(ToGdipColor(fill));
                g.FillEllipse(&accentBrush, circle);

                float dotSize = bs * 0.44f;
                Gdiplus::RectF inner(bx + (bs - dotSize) / 2.0f,
                                     by + (bs - dotSize) / 2.0f, dotSize, dotSize);
                Gdiplus::SolidBrush dotBrush(ToGdipColor(g_palette.accentText));
                g.FillEllipse(&dotBrush, inner);
            } else {
                COLORREF fill = st.pressed ? g_palette.controlPressedBg
                                           : (st.hovered ? g_palette.controlHoverBg
                                                         : g_palette.controlBg);
                COLORREF border = enabled ? g_palette.controlBorderStrong : g_palette.textDisabled;
                Gdiplus::SolidBrush fillBrush(ToGdipColor(fill));
                g.FillEllipse(&fillBrush, circle);
                Gdiplus::Pen borderPen(ToGdipColor(border), 1.2f);
                g.DrawEllipse(&borderPen, circle);
            }
        } else {
            Gdiplus::RectF box(bx, by, bs, bs);
            float radius = ScaleForDpiF(hwnd, 4.0f);
            Gdiplus::GraphicsPath path;
            AddRoundedRectPath(path, box, radius);

            if (checked || indeterminate) {
                COLORREF fill = enabled
                                    ? (st.pressed ? g_palette.accentPressed
                                                  : (st.hovered ? g_palette.accentHover
                                                                : g_palette.accent))
                                    : g_palette.textDisabled;
                Gdiplus::SolidBrush accentBrush(ToGdipColor(fill));
                g.FillPath(&accentBrush, &path);

                Gdiplus::Pen checkPen(ToGdipColor(g_palette.accentText),
                                      ScaleForDpiF(hwnd, 1.7f));
                checkPen.SetStartCap(Gdiplus::LineCapRound);
                checkPen.SetEndCap(Gdiplus::LineCapRound);
                checkPen.SetLineJoin(Gdiplus::LineJoinRound);

                if (checked) {
                    Gdiplus::PointF pts[3] = {
                        {bx + bs * 0.24f, by + bs * 0.52f},
                        {bx + bs * 0.43f, by + bs * 0.72f},
                        {bx + bs * 0.78f, by + bs * 0.30f},
                    };
                    g.DrawLines(&checkPen, pts, 3);
                } else {
                    g.DrawLine(&checkPen, bx + bs * 0.25f, by + bs * 0.5f,
                               bx + bs * 0.75f, by + bs * 0.5f);
                }
            } else {
                COLORREF fill = st.pressed ? g_palette.controlPressedBg
                                           : (st.hovered ? g_palette.controlHoverBg
                                                         : g_palette.controlBg);
                COLORREF border = enabled ? g_palette.controlBorderStrong : g_palette.textDisabled;
                Gdiplus::SolidBrush fillBrush(ToGdipColor(fill));
                g.FillPath(&fillBrush, &path);
                Gdiplus::Pen borderPen(ToGdipColor(border), 1.2f);
                g.DrawPath(&borderPen, &path);
            }
        }
    }

    std::wstring text = GetWindowTextStr(hwnd);
    if (!text.empty()) {
        HFONT hFont = reinterpret_cast<HFONT>(SendMessageW(hwnd, WM_GETFONT, 0, 0));
        HGDIOBJ oldFont = hFont ? SelectObject(memDC, hFont) : nullptr;
        SetBkMode(memDC, TRANSPARENT);
        SetTextColor(memDC, enabled ? g_palette.textPrimary : g_palette.textDisabled);

        RECT rcText{leftPad + boxSize + gap, 0, w, h};
        UINT fmt = (style & BS_MULTILINE) ? (DT_LEFT | DT_WORDBREAK)
                                          : (DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        DrawTextW(memDC, text.c_str(), static_cast<int>(text.size()), &rcText, fmt);
        if (oldFont) SelectObject(memDC, oldFont);
    }

    BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);
}

void PaintWinUITrackbar(HWND hwnd, HDC hdc, const ControlState& st) {
    RECT rc{};
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    LONG style = GetWindowLongW(hwnd, GWL_STYLE);
    bool enabled = (style & WS_DISABLED) == 0;
    if ((style & TBS_VERT) != 0) return;

    RECT rcChannel{};
    SendMessageW(hwnd, TBM_GETCHANNELRECT, 0, reinterpret_cast<LPARAM>(&rcChannel));

    int minPos = static_cast<int>(SendMessageW(hwnd, TBM_GETRANGEMIN, 0, 0));
    int maxPos = static_cast<int>(SendMessageW(hwnd, TBM_GETRANGEMAX, 0, 0));
    int pos = static_cast<int>(SendMessageW(hwnd, TBM_GETPOS, 0, 0));
    float frac = (maxPos > minPos)
                     ? static_cast<float>(pos - minPos) / static_cast<float>(maxPos - minPos)
                     : 0.0f;
    frac = std::max(0.0f, std::min(1.0f, frac));

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

    bool inCard = g_settings.settingsCards.load() && IsControlInsideGroupBox(hwnd);
    COLORREF bg = inCard ? g_palette.cardBg : g_palette.windowBg;

    {
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.Clear(ToGdipColor(bg));

        float trackH = ScaleForDpiF(hwnd, 4.0f);
        float trackLeft = static_cast<float>(rcChannel.left);
        float trackWidth = std::max(10.0f, static_cast<float>(rcChannel.right - rcChannel.left));
        float cy = static_cast<float>(h) / 2.0f;
        float trackTop = cy - trackH / 2.0f;

        Gdiplus::RectF rfTrack(trackLeft, trackTop, trackWidth, trackH);
        Gdiplus::GraphicsPath trackPath;
        AddRoundedRectPath(trackPath, rfTrack, trackH / 2.0f);
        Gdiplus::SolidBrush trackBrush(ToGdipColor(g_palette.trackBg));
        g.FillPath(&trackBrush, &trackPath);

        float thumbCenterX = trackLeft + frac * trackWidth;
        float activeW = std::max(0.0f, thumbCenterX - trackLeft);
        if (activeW > 1.0f) {
            Gdiplus::RectF rfActive(trackLeft, trackTop, activeW, trackH);
            Gdiplus::GraphicsPath activePath;
            AddRoundedRectPath(activePath, rfActive, trackH / 2.0f);
            Gdiplus::SolidBrush accentBrush(
                ToGdipColor(enabled ? g_palette.accent : g_palette.textDisabled));
            g.FillPath(&accentBrush, &activePath);
        }

        float outerR = ScaleForDpiF(hwnd, 9.0f);
        float innerR = ScaleForDpiF(hwnd, st.pressed ? 4.0f : (st.hovered ? 6.0f : 5.0f));

        Gdiplus::RectF rfOuter(thumbCenterX - outerR, cy - outerR, outerR * 2.0f, outerR * 2.0f);
        Gdiplus::SolidBrush outerBrush(ToGdipColor(g_palette.thumbOuter));
        g.FillEllipse(&outerBrush, rfOuter);

        Gdiplus::Pen outerBorder(ToGdipColor(g_palette.controlBorder), 1.0f);
        g.DrawEllipse(&outerBorder, rfOuter);

        Gdiplus::RectF rfInner(thumbCenterX - innerR, cy - innerR, innerR * 2.0f, innerR * 2.0f);
        Gdiplus::SolidBrush innerBrush(
            ToGdipColor(enabled ? g_palette.accent : g_palette.textDisabled));
        g.FillEllipse(&innerBrush, rfInner);
    }

    BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);
}

void PaintWinUITabControl(HWND hwnd, HDC hdc, const ControlState& st) {
    RECT rc{};
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

    int count = TabCtrl_GetItemCount(hwnd);
    int curSel = TabCtrl_GetCurSel(hwnd);

    RECT rcDisplay = rc;
    TabCtrl_AdjustRect(hwnd, FALSE, &rcDisplay);

    {
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.Clear(ToGdipColor(g_palette.windowBg));

        float stripBottom = static_cast<float>(rcDisplay.top) - 2.0f;
        Gdiplus::Pen sepPen(ToGdipColor(g_palette.cardBorder), 1.0f);
        g.DrawLine(&sepPen, 0.0f, stripBottom, static_cast<float>(w), stripBottom);

        for (int i = 0; i < count; ++i) {
            RECT rcItem{};
            if (!TabCtrl_GetItemRect(hwnd, i, &rcItem)) continue;

            bool selected = (i == curSel);
            bool hovered = (i == st.hoveredTab);

            Gdiplus::RectF rf(
                static_cast<float>(rcItem.left) + 2.0f,
                static_cast<float>(rcItem.top) + 2.0f,
                static_cast<float>(rcItem.right - rcItem.left) - 4.0f,
                static_cast<float>(rcItem.bottom - rcItem.top) - 4.0f);

            if (selected || hovered) {
                COLORREF pill = selected ? g_palette.cardBg : g_palette.tabHoverBg;
                Gdiplus::GraphicsPath path;
                AddRoundedRectPath(path, rf, ScaleForDpiF(hwnd, 5.0f));
                Gdiplus::SolidBrush pillBrush(ToGdipColor(pill));
                g.FillPath(&pillBrush, &path);

                if (selected) {
                    Gdiplus::Pen borderPen(ToGdipColor(g_palette.cardBorder), 1.0f);
                    g.DrawPath(&borderPen, &path);
                }
            }
        }
    }

    HFONT winuiFont = CreateWinUIFont(hwnd, 13, FW_NORMAL);
    HGDIOBJ oldFont = SelectObject(memDC, winuiFont);
    SetBkMode(memDC, TRANSPARENT);

    for (int i = 0; i < count; ++i) {
        RECT rcItem{};
        if (!TabCtrl_GetItemRect(hwnd, i, &rcItem)) continue;

        WCHAR text[128] = {};
        TCITEMW tci{};
        tci.mask = TCIF_TEXT;
        tci.pszText = text;
        tci.cchTextMax = ARRAYSIZE(text);
        if (!TabCtrl_GetItem(hwnd, i, &tci)) continue;

        bool selected = (i == curSel);
        SetTextColor(memDC, selected ? g_palette.textPrimary : g_palette.textSecondary);
        DrawTextW(memDC, text, -1, &rcItem, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
    SelectObject(memDC, oldFont);
    DeleteObject(winuiFont);

    BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);
}

void PaintWinUIComboBox(HWND hwnd, HDC hdc, const ControlState& st) {
    RECT rc{};
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    LONG style = GetWindowLongW(hwnd, GWL_STYLE);
    bool enabled = (style & WS_DISABLED) == 0;
    bool focused = (GetFocus() == hwnd);
    bool dropped = (SendMessageW(hwnd, CB_GETDROPPEDSTATE, 0, 0) != 0);

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

    bool inCard = g_settings.settingsCards.load() && IsControlInsideGroupBox(hwnd);
    COLORREF parentBg = inCard ? g_palette.cardBg : g_palette.windowBg;

    {
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.Clear(ToGdipColor(parentBg));

        Gdiplus::RectF rf(0.5f, 0.5f, static_cast<float>(w) - 1.5f,
                          static_cast<float>(h) - 1.5f);
        float radius = ScaleForDpiF(hwnd, 4.0f);

        COLORREF fill = !enabled ? (g_palette.isDark ? RGB(48, 48, 48) : RGB(245, 245, 245))
                                 : (dropped ? g_palette.controlPressedBg
                                            : (st.hovered ? g_palette.controlHoverBg
                                                          : g_palette.controlBg));
        COLORREF border = focused ? g_palette.accent : g_palette.controlBorder;

        Gdiplus::GraphicsPath path;
        AddRoundedRectPath(path, rf, radius);
        Gdiplus::SolidBrush fillBrush(ToGdipColor(fill));
        g.FillPath(&fillBrush, &path);

        Gdiplus::Pen borderPen(ToGdipColor(border), 1.0f);
        g.DrawPath(&borderPen, &path);

        float cx = static_cast<float>(w) - ScaleForDpiF(hwnd, 14.0f);
        float cy = static_cast<float>(h) / 2.0f;
        float aw = ScaleForDpiF(hwnd, 4.0f);
        float ah = ScaleForDpiF(hwnd, 2.2f);
        Gdiplus::Pen chevPen(ToGdipColor(enabled ? g_palette.textSecondary : g_palette.textDisabled),
                             ScaleForDpiF(hwnd, 1.3f));
        chevPen.SetStartCap(Gdiplus::LineCapRound);
        chevPen.SetEndCap(Gdiplus::LineCapRound);
        chevPen.SetLineJoin(Gdiplus::LineJoinRound);
        Gdiplus::PointF pts[3] = {{cx - aw, cy - ah}, {cx, cy + ah}, {cx + aw, cy - ah}};
        g.DrawLines(&chevPen, pts, 3);
    }

    int sel = static_cast<int>(SendMessageW(hwnd, CB_GETCURSEL, 0, 0));
    std::wstring text;
    if (sel != CB_ERR) {
        int len = static_cast<int>(SendMessageW(hwnd, CB_GETLBTEXTLEN, sel, 0));
        if (len > 0) {
            text.resize(static_cast<size_t>(len));
            SendMessageW(hwnd, CB_GETLBTEXT, sel, reinterpret_cast<LPARAM>(text.data()));
        }
    } else {
        text = GetWindowTextStr(hwnd);
    }

    if (!text.empty()) {
        HFONT winuiFont = CreateWinUIFont(hwnd, 12, FW_NORMAL);
        HGDIOBJ oldFont = SelectObject(memDC, winuiFont);
        SetBkMode(memDC, TRANSPARENT);
        SetTextColor(memDC, enabled ? g_palette.textPrimary : g_palette.textDisabled);

        RECT rcText{ScaleForDpi(hwnd, 10), 0, w - ScaleForDpi(hwnd, 26), h};
        DrawTextW(memDC, text.c_str(), static_cast<int>(text.size()), &rcText,
                  DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        SelectObject(memDC, oldFont);
        DeleteObject(winuiFont);
    }

    BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);
}

void PaintWinUIComboLBox(HWND hwnd, HDC hdc, const ControlState& st) {
    RECT rc{};
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

    int count = static_cast<int>(SendMessageW(hwnd, LB_GETCOUNT, 0, 0));
    int topIdx = static_cast<int>(SendMessageW(hwnd, LB_GETTOPINDEX, 0, 0));
    int curSel = static_cast<int>(SendMessageW(hwnd, LB_GETCURSEL, 0, 0));
    int itemH = static_cast<int>(SendMessageW(hwnd, LB_GETITEMHEIGHT, 0, 0));
    if (itemH <= 0) itemH = ScaleForDpi(hwnd, 26);

    int visCount = std::max(1, h / itemH);
    bool hasScroll = (count > visCount);
    int scrollZoneW = hasScroll ? ScaleForDpi(hwnd, 12) : 0;
    int contentW = std::max(1, w - scrollZoneW);

    {
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.Clear(ToGdipColor(g_palette.cardBg));

        for (int i = topIdx; i < count; ++i) {
            int y = (i - topIdx) * itemH;
            if (y >= h) break;

            bool selected = (i == curSel);
            bool hot = (i == st.hotListItem);
            if (selected || hot) {
                Gdiplus::RectF rf(ScaleForDpiF(hwnd, 4.0f),
                                  static_cast<float>(y) + ScaleForDpiF(hwnd, 2.0f),
                                  static_cast<float>(contentW) - ScaleForDpiF(hwnd, 8.0f),
                                  static_cast<float>(itemH) - ScaleForDpiF(hwnd, 4.0f));
                Gdiplus::GraphicsPath path;
                AddRoundedRectPath(path, rf, ScaleForDpiF(hwnd, 4.0f));
                Gdiplus::SolidBrush pillBr(
                    ToGdipColor(hot ? g_palette.controlHoverBg : g_palette.selectionBg));
                g.FillPath(&pillBr, &path);
            }
        }

        // WinUI 3 thin overlay pill scrollbar
        if (hasScroll) {
            float trackPadY = ScaleForDpiF(hwnd, 4.0f);
            float trackH = std::max(10.0f, static_cast<float>(h) - 2.0f * trackPadY);
            float thumbH = std::max(ScaleForDpiF(hwnd, 20.0f),
                                    trackH * (static_cast<float>(visCount) /
                                              static_cast<float>(count)));
            int maxTop = std::max(1, count - visCount);
            float scrollFrac = std::min(1.0f, std::max(0.0f,
                                                       static_cast<float>(topIdx) /
                                                           static_cast<float>(maxTop)));
            float thumbY = trackPadY + scrollFrac * (trackH - thumbH);

            float thumbW = (st.hoveringScrollbar || st.draggingScrollbar)
                               ? ScaleForDpiF(hwnd, 6.0f)
                               : ScaleForDpiF(hwnd, 3.5f);
            float thumbX = static_cast<float>(w) - ScaleForDpiF(hwnd, 4.0f) - thumbW;

            Gdiplus::RectF rfThumb(thumbX, thumbY, thumbW, thumbH);
            Gdiplus::GraphicsPath thumbPath;
            AddRoundedRectPath(thumbPath, rfThumb, thumbW / 2.0f);
            BYTE alpha = (st.hoveringScrollbar || st.draggingScrollbar) ? 190 : 120;
            Gdiplus::SolidBrush thumbBr(ToGdipColor(g_palette.textSecondary, alpha));
            g.FillPath(&thumbBr, &thumbPath);
        }
    }

    HFONT winuiFont = CreateWinUIFont(hwnd, 12, FW_NORMAL);
    HGDIOBJ oldFont = SelectObject(memDC, winuiFont);
    SetBkMode(memDC, TRANSPARENT);
    SetTextColor(memDC, g_palette.textPrimary);

    for (int i = topIdx; i < count; ++i) {
        int y = (i - topIdx) * itemH;
        if (y >= h) break;

        int tlen = static_cast<int>(SendMessageW(hwnd, LB_GETTEXTLEN, i, 0));
        if (tlen > 0) {
            std::wstring text(static_cast<size_t>(tlen), L'\0');
            SendMessageW(hwnd, LB_GETTEXT, i, reinterpret_cast<LPARAM>(text.data()));
            RECT rcText{ScaleForDpi(hwnd, 14), y, contentW - ScaleForDpi(hwnd, 8), y + itemH};
            DrawTextW(memDC, text.c_str(), static_cast<int>(text.size()), &rcText,
                      DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        }
    }
    SelectObject(memDC, oldFont);
    DeleteObject(winuiFont);

    BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);
}

void PaintWinUIUpDown(HWND hwnd, HDC hdc, const ControlState& st) {
    RECT rc{};
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

    {
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.Clear(ToGdipColor(g_palette.inputBg));

        float halfH = static_cast<float>(h) / 2.0f;

        auto drawHalf = [&](int part, float y, float hh) {
            COLORREF bg = g_palette.controlBg;
            if (st.upDownHotPart == part) {
                bg = st.pressed ? g_palette.controlPressedBg : g_palette.controlHoverBg;
            }
            Gdiplus::RectF rf(0.5f, y + 0.5f, static_cast<float>(w) - 1.5f, hh - 1.0f);
            Gdiplus::GraphicsPath path;
            AddRoundedRectPath(path, rf, ScaleForDpiF(hwnd, 3.0f));
            Gdiplus::SolidBrush br(ToGdipColor(bg));
            g.FillPath(&br, &path);

            Gdiplus::Pen borderPen(ToGdipColor(g_palette.controlBorder), 1.0f);
            g.DrawPath(&borderPen, &path);

            float cx = static_cast<float>(w) / 2.0f;
            float cy = y + hh / 2.0f;
            float aw = ScaleForDpiF(hwnd, 3.5f);
            float ah = ScaleForDpiF(hwnd, 2.0f);
            Gdiplus::Pen chevPen(ToGdipColor(g_palette.textPrimary), ScaleForDpiF(hwnd, 1.3f));
            chevPen.SetStartCap(Gdiplus::LineCapRound);
            chevPen.SetEndCap(Gdiplus::LineCapRound);
            chevPen.SetLineJoin(Gdiplus::LineJoinRound);
            if (part == 1) {
                Gdiplus::PointF pts[3] = {{cx - aw, cy + ah}, {cx, cy - ah}, {cx + aw, cy + ah}};
                g.DrawLines(&chevPen, pts, 3);
            } else {
                Gdiplus::PointF pts[3] = {{cx - aw, cy - ah}, {cx, cy + ah}, {cx + aw, cy - ah}};
                g.DrawLines(&chevPen, pts, 3);
            }
        };

        drawHalf(1, 0.0f, halfH);
        drawHalf(2, halfH, static_cast<float>(h) - halfH);
    }

    BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);
}

void FloodFillWhiteCornersInDIB(HDC hdc, int w, int h, COLORREF targetColor) {
    if (w <= 0 || h <= 0) return;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HDC tmpDC = CreateCompatibleDC(hdc);
    HBITMAP dib = CreateDIBSection(tmpDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        if (dib) DeleteObject(dib);
        DeleteDC(tmpDC);
        return;
    }

    HGDIOBJ old = SelectObject(tmpDC, dib);
    BitBlt(tmpDC, 0, 0, w, h, hdc, 0, 0, SRCCOPY);

    DWORD* px = static_cast<DWORD*>(bits);
    DWORD replacement = (static_cast<DWORD>(GetRValue(targetColor)) << 16) |
                        (static_cast<DWORD>(GetGValue(targetColor)) << 8) |
                        static_cast<DWORD>(GetBValue(targetColor));

    auto isNearWhite = [](DWORD c) {
        BYTE r = static_cast<BYTE>((c >> 16) & 0xFF);
        BYTE g = static_cast<BYTE>((c >> 8) & 0xFF);
        BYTE b = static_cast<BYTE>(c & 0xFF);
        return r >= 240 && g >= 240 && b >= 240;
    };

    std::vector<uint8_t> visited(static_cast<size_t>(w) * static_cast<size_t>(h), 0);
    std::queue<int> q;
    auto pushIfWhite = [&](int x, int y) {
        if (x < 0 || x >= w || y < 0 || y >= h) return;
        int idx = y * w + x;
        if (visited[idx]) return;
        if (isNearWhite(px[idx])) {
            visited[idx] = 1;
            q.push(idx);
        }
    };

    pushIfWhite(0, 0);
    pushIfWhite(w - 1, 0);
    pushIfWhite(0, h - 1);
    pushIfWhite(w - 1, h - 1);

    while (!q.empty()) {
        int idx = q.front();
        q.pop();
        px[idx] = replacement;
        int x = idx % w;
        int y = idx / w;
        pushIfWhite(x - 1, y);
        pushIfWhite(x + 1, y);
        pushIfWhite(x, y - 1);
        pushIfWhite(x, y + 1);
    }

    BitBlt(hdc, 0, 0, w, h, tmpDC, 0, 0, SRCCOPY);
    SelectObject(tmpDC, old);
    DeleteObject(dib);
    DeleteDC(tmpDC);
}

// ---------------------------------------------------------------------------
// Subclass Procedures
// ---------------------------------------------------------------------------

LRESULT CALLBACK DialogSubclassProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                    UINT_PTR uIdSubclass, DWORD_PTR) {
    switch (uMsg) {
        case WM_INITDIALOG: {
            LRESULT res = DefSubclassProc(hwnd, uMsg, wParam, lParam);
            ReflowPropertyPageForCards(hwnd);
            ModernizeWindowTree(hwnd);
            return res;
        }
        case WM_SHOWWINDOW: {
            if (wParam && (GetWindowLongW(hwnd, GWL_STYLE) & WS_CHILD) == 0) {
                ApplyDwmToTopLevelWindow(hwnd);
            }
            break;
        }
        case WM_NCACTIVATE: {
            if ((GetWindowLongW(hwnd, GWL_STYLE) & WS_CHILD) == 0) {
                ApplyDwmToTopLevelWindow(hwnd);
            }
            break;
        }
        case WM_ERASEBKGND: {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            RECT rc{};
            GetClientRect(hwnd, &rc);
            FillRect(hdc, &rc, g_windowBgBrush);
            return 1;
        }
        case WM_CTLCOLORDLG: {
            return reinterpret_cast<LRESULT>(g_windowBgBrush);
        }
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLORBTN: {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            HWND ctrl = reinterpret_cast<HWND>(lParam);
            SetBkMode(hdc, TRANSPARENT);
            bool enabled = IsWindowEnabled(ctrl) != FALSE;
            SetTextColor(hdc, enabled ? g_palette.textPrimary : g_palette.textDisabled);

            bool inCard = g_settings.settingsCards.load() && IsControlInsideGroupBox(ctrl);
            SetBkColor(hdc, inCard ? g_palette.cardBg : g_palette.windowBg);
            return reinterpret_cast<LRESULT>(inCard ? g_cardBgBrush : g_windowBgBrush);
        }
        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX: {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            SetTextColor(hdc, g_palette.textPrimary);
            SetBkColor(hdc, g_palette.inputBg);
            return reinterpret_cast<LRESULT>(g_inputBgBrush);
        }
        case WM_NOTIFY: {
            auto* nmhdr = reinterpret_cast<NMHDR*>(lParam);
            if (nmhdr && nmhdr->code == NM_CUSTOMDRAW &&
                _wcsicmp(GetClassNameStr(nmhdr->hwndFrom).c_str(), L"SysListView32") == 0) {
                auto* cd = reinterpret_cast<NMLVCUSTOMDRAW*>(lParam);
                if (cd->nmcd.dwDrawStage == CDDS_PREPAINT) {
                    return CDRF_NOTIFYITEMDRAW;
                }
                if (cd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT) {
                    HWND lv = nmhdr->hwndFrom;
                    int item = static_cast<int>(cd->nmcd.dwItemSpec);
                    RECT rcRow{};
                    ListView_GetItemRect(lv, item, &rcRow, LVIR_BOUNDS);
                    int w = rcRow.right - rcRow.left;
                    int h = rcRow.bottom - rcRow.top;
                    if (w > 0 && h > 0) {
                        bool selected =
                            (ListView_GetItemState(lv, item, LVIS_SELECTED) & LVIS_SELECTED) != 0;
                        bool hot = (cd->nmcd.uItemState & CDIS_HOT) != 0;

                        HDC hdc = cd->nmcd.hdc;
                        HBRUSH bgBr = CreateSolidBrush(g_palette.inputBg);
                        FillRect(hdc, &rcRow, bgBr);
                        DeleteObject(bgBr);

                        if (selected || hot) {
                            Gdiplus::Graphics g(hdc);
                            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
                            Gdiplus::RectF rf(
                                static_cast<float>(rcRow.left) + ScaleForDpiF(lv, 3.0f),
                                static_cast<float>(rcRow.top) + 1.0f,
                                static_cast<float>(w) - ScaleForDpiF(lv, 6.0f),
                                static_cast<float>(h) - 2.0f);
                            Gdiplus::GraphicsPath p;
                            AddRoundedRectPath(p, rf, ScaleForDpiF(lv, 4.0f));
                            Gdiplus::SolidBrush pillBr(ToGdipColor(
                                selected ? g_palette.selectionBg : g_palette.controlHoverBg));
                            g.FillPath(&pillBr, &p);

                            if (selected) {
                                float indW = ScaleForDpiF(lv, 3.0f);
                                float indH = static_cast<float>(h) * 0.55f;
                                Gdiplus::RectF rfInd(
                                    rf.X + ScaleForDpiF(lv, 2.0f),
                                    static_cast<float>(rcRow.top) +
                                        (static_cast<float>(h) - indH) / 2.0f,
                                    indW, indH);
                                Gdiplus::GraphicsPath ip;
                                AddRoundedRectPath(ip, rfInd, indW / 2.0f);
                                Gdiplus::SolidBrush accBr(ToGdipColor(g_palette.accent));
                                g.FillPath(&accBr, &ip);
                            }
                        }

                        // Draw item icon
                        LVITEMW lvi{};
                        lvi.mask = LVIF_IMAGE;
                        lvi.iItem = item;
                        ListView_GetItem(lv, &lvi);
                        HIMAGELIST himl = ListView_GetImageList(lv, LVSIL_SMALL);
                        if (himl && lvi.iImage >= 0) {
                            int iconW = 0, iconH = 0;
                            ImageList_GetIconSize(himl, &iconW, &iconH);
                            int ix = rcRow.left + ScaleForDpi(lv, 10);
                            int iy = rcRow.top + (h - iconH) / 2;
                            ImageList_Draw(himl, lvi.iImage, hdc, ix, iy, ILD_TRANSPARENT);
                        }

                        // Draw columns
                        HFONT winuiFont = CreateWinUIFont(lv, 12, FW_NORMAL);
                        HGDIOBJ oldFont = SelectObject(hdc, winuiFont);
                        SetBkMode(hdc, TRANSPARENT);
                        SetTextColor(hdc, g_palette.textPrimary);

                        HWND header = ListView_GetHeader(lv);
                        int colCount = header ? Header_GetItemCount(header) : 1;
                        for (int col = 0; col < colCount; ++col) {
                            RECT rcSub{};
                            ListView_GetSubItemRect(lv, item, col, LVIR_LABEL, &rcSub);
                            WCHAR buf[256] = {};
                            ListView_GetItemText(lv, item, col, buf, ARRAYSIZE(buf));
                            rcSub.left += ScaleForDpi(lv, col == 0 ? 6 : 8);
                            rcSub.right -= ScaleForDpi(lv, 6);
                            DrawTextW(hdc, buf, -1, &rcSub,
                                      DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                        }
                        SelectObject(hdc, oldFont);
                        DeleteObject(winuiFont);
                    }
                    return CDRF_SKIPDEFAULT;
                }
            }
            break;
        }
        case WM_DRAWITEM: {
            auto* dis = reinterpret_cast<DRAWITEMSTRUCT*>(lParam);
            if (dis && dis->CtlType == ODT_LISTBOX && dis->hwndItem) {
                int w = dis->rcItem.right - dis->rcItem.left;
                int h = dis->rcItem.bottom - dis->rcItem.top;
                if (w > 0 && h > 0) {
                    bool selected = (dis->itemState & ODS_SELECTED) != 0;
                    COLORREF bgCol = selected ? g_palette.selectionBg : g_palette.inputBg;

                    HDC memDC = CreateCompatibleDC(dis->hDC);
                    HBITMAP memBmp = CreateCompatibleBitmap(dis->hDC, w, h);
                    HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

                    // Capture the exact HICON/HCURSOR via HookedDrawIconEx without white background
                    HDC scratchDC = CreateCompatibleDC(dis->hDC);
                    HBITMAP scratchBmp = CreateCompatibleBitmap(dis->hDC, w, h);
                    HGDIOBJ oldScratch = SelectObject(scratchDC, scratchBmp);

                    DRAWITEMSTRUCT copy = *dis;
                    copy.hDC = scratchDC;
                    copy.rcItem = {0, 0, w, h};
                    copy.itemState &= ~(ODS_SELECTED | ODS_FOCUS);

                    g_capturedIcon = nullptr;
                    g_capturedCx = 0;
                    g_capturedCy = 0;
                    g_capturingListBoxIcon = true;
                    LRESULT res = DefSubclassProc(hwnd, uMsg, wParam,
                                                  reinterpret_cast<LPARAM>(&copy));
                    g_capturingListBoxIcon = false;

                    HICON captured = g_capturedIcon;
                    int capCx = g_capturedCx;
                    int capCy = g_capturedCy;

                    // Fill clean theme background
                    HBRUSH bgBr = CreateSolidBrush(bgCol);
                    RECT rcFull{0, 0, w, h};
                    FillRect(memDC, &rcFull, bgBr);
                    DeleteObject(bgBr);

                    int iconZoneW = ScaleForDpi(hwnd, 44);
                    int iconX = std::max(0, w - iconZoneW);

                    if (captured && g_origDrawIconEx) {
                        int rawW = capCx > 0 ? capCx : ScaleForDpi(hwnd, 32);
                        int rawH = capCy > 0 ? capCy : ScaleForDpi(hwnd, 32);
                        int maxSide = std::min(iconZoneW - ScaleForDpi(hwnd, 6),
                                               h - ScaleForDpi(hwnd, 4));
                        int side = std::max(1, std::min({rawW, rawH, maxSide}));
                        int ix = iconX + (iconZoneW - side) / 2;
                        int iy = (h - side) / 2;
                        g_origDrawIconEx(memDC, ix, iy, captured, side, side, 0, nullptr,
                                         DI_NORMAL);
                    } else if (iconX < w) {
                        // Fallback if DrawIconEx wasn't used
                        BitBlt(memDC, iconX, 0, w - iconX, h, scratchDC, iconX, 0, SRCCOPY);
                    }

                    SelectObject(scratchDC, oldScratch);
                    DeleteObject(scratchBmp);
                    DeleteDC(scratchDC);

                    // Draw crisp native Segoe UI ClearType text directly on theme background
                    if (dis->itemID != static_cast<UINT>(-1)) {
                        int tlen = static_cast<int>(
                            SendMessageW(dis->hwndItem, LB_GETTEXTLEN, dis->itemID, 0));
                        if (tlen > 0) {
                            std::wstring itemText(static_cast<size_t>(tlen), L'\0');
                            SendMessageW(dis->hwndItem, LB_GETTEXT, dis->itemID,
                                         reinterpret_cast<LPARAM>(itemText.data()));
                            HFONT winuiFont = CreateWinUIFont(hwnd, 12, FW_NORMAL);
                            HGDIOBJ oldFont = SelectObject(memDC, winuiFont);
                            SetBkMode(memDC, TRANSPARENT);
                            SetTextColor(memDC, g_palette.textPrimary);
                            RECT rcText{ScaleForDpi(hwnd, 12), 0, iconX - ScaleForDpi(hwnd, 4), h};
                            DrawTextW(memDC, itemText.c_str(), static_cast<int>(itemText.size()),
                                      &rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                            SelectObject(memDC, oldFont);
                            DeleteObject(winuiFont);
                        }
                    }

                    if (selected) {
                        Gdiplus::Graphics g(memDC);
                        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
                        float indW = ScaleForDpiF(hwnd, 3.0f);
                        float indH = static_cast<float>(h) * 0.55f;
                        Gdiplus::RectF rfInd(ScaleForDpiF(hwnd, 3.0f),
                                             (static_cast<float>(h) - indH) / 2.0f, indW, indH);
                        Gdiplus::GraphicsPath p;
                        AddRoundedRectPath(p, rfInd, indW / 2.0f);
                        Gdiplus::SolidBrush br(ToGdipColor(g_palette.accent));
                        g.FillPath(&br, &p);
                    }

                    BitBlt(dis->hDC, dis->rcItem.left, dis->rcItem.top, w, h, memDC, 0, 0, SRCCOPY);
                    SelectObject(memDC, oldBmp);
                    DeleteObject(memBmp);
                    DeleteDC(memDC);
                    return res;
                }
            }
            break;
        }
        case WM_SETTINGCHANGE: {
            if (lParam && _wcsicmp(reinterpret_cast<PCWSTR>(lParam), L"ImmersiveColorSet") == 0) {
                LogDebug(L"ImmersiveColorSet changed; refreshing Mouse Properties theme");
                RebuildThemePalette();
                RefreshAllWindowThemes();
            }
            break;
        }
        case WM_DWMCOLORIZATIONCOLORCHANGED: {
            RebuildThemePalette();
            RefreshAllWindowThemes();
            break;
        }
        case WM_NCDESTROY: {
            g_trackedDialogs.erase(hwnd);
            g_reflowedPages.erase(hwnd);
            if (g_mainPropSheet.load() == hwnd) {
                g_mainPropSheet = nullptr;
                g_sheetExpanded = false;
            }
            RemoveWindowSubclass(hwnd, DialogSubclassProc, uIdSubclass);
            break;
        }
    }
    return DefSubclassProc(hwnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK ButtonSubclassProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                    UINT_PTR uIdSubclass, DWORD_PTR) {
    LONG style = GetWindowLongW(hwnd, GWL_STYLE);
    LONG btnType = (style & BS_TYPEMASK);

    bool isPush = (btnType == BS_PUSHBUTTON || btnType == BS_DEFPUSHBUTTON);
    bool isCheck = (btnType == BS_CHECKBOX || btnType == BS_AUTOCHECKBOX ||
                    btnType == BS_3STATE || btnType == BS_AUTO3STATE);
    bool isRadio = (btnType == BS_RADIOBUTTON || btnType == BS_AUTORADIOBUTTON);
    bool isGroup = (btnType == BS_GROUPBOX);

    if ((style & (BS_ICON | BS_BITMAP)) != 0 || btnType == BS_OWNERDRAW) {
        return DefSubclassProc(hwnd, uMsg, wParam, lParam);
    }

    ControlState& st = GetControlState(hwnd);

    switch (uMsg) {
        case WM_MOUSEMOVE: {
            if (!st.hovered) {
                st.hovered = true;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            TrackMouseLeave(hwnd, st);
            break;
        }
        case WM_MOUSELEAVE: {
            st.hovered = false;
            st.pressed = false;
            st.trackingMouse = false;
            InvalidateRect(hwnd, nullptr, FALSE);
            break;
        }
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_ENABLE:
        case BM_SETSTYLE:
        case WM_SETFOCUS:
        case WM_KILLFOCUS: {
            if (isPush || isCheck || isRadio) {
                if (uMsg == WM_LBUTTONDOWN) st.pressed = true;
                if (uMsg == WM_LBUTTONUP) st.pressed = false;
                SendMessageW(hwnd, WM_SETREDRAW, FALSE, 0);
                LRESULT res = DefSubclassProc(hwnd, uMsg, wParam, lParam);
                SendMessageW(hwnd, WM_SETREDRAW, TRUE, 0);
                InvalidateRect(hwnd, nullptr, FALSE);
                UpdateWindow(hwnd);
                return res;
            }
            break;
        }
        case WM_ERASEBKGND: {
            if (isPush || isCheck || isRadio || (isGroup && g_settings.settingsCards.load())) {
                return 1;
            }
            break;
        }
        case WM_PAINT: {
            if (isPush) {
                PAINTSTRUCT ps{};
                HDC hdc = BeginPaint(hwnd, &ps);
                PaintPushButton(hwnd, hdc, st);
                EndPaint(hwnd, &ps);
                return 0;
            }
            if (isGroup && g_settings.settingsCards.load()) {
                PAINTSTRUCT ps{};
                HDC hdc = BeginPaint(hwnd, &ps);
                PaintGroupBoxCard(hwnd, hdc);
                EndPaint(hwnd, &ps);
                return 0;
            }
            if (isCheck || isRadio) {
                PAINTSTRUCT ps{};
                HDC hdc = BeginPaint(hwnd, &ps);
                PaintCheckOrRadioButton(hwnd, hdc, st, isRadio);
                EndPaint(hwnd, &ps);
                return 0;
            }
            break;
        }
        case WM_NCDESTROY: {
            g_controlStates.erase(hwnd);
            RemoveWindowSubclass(hwnd, ButtonSubclassProc, uIdSubclass);
            break;
        }
    }
    return DefSubclassProc(hwnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK TrackbarSubclassProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                      UINT_PTR uIdSubclass, DWORD_PTR) {
    LONG style = GetWindowLongW(hwnd, GWL_STYLE);
    if ((style & TBS_VERT) != 0) {
        return DefSubclassProc(hwnd, uMsg, wParam, lParam);
    }

    ControlState& st = GetControlState(hwnd);

    switch (uMsg) {
        case WM_MOUSEMOVE: {
            if (!st.hovered) {
                st.hovered = true;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            TrackMouseLeave(hwnd, st);
            break;
        }
        case WM_MOUSELEAVE: {
            st.hovered = false;
            st.pressed = false;
            st.trackingMouse = false;
            InvalidateRect(hwnd, nullptr, FALSE);
            break;
        }
        case WM_LBUTTONDOWN: {
            st.pressed = true;
            InvalidateRect(hwnd, nullptr, FALSE);
            break;
        }
        case WM_LBUTTONUP: {
            st.pressed = false;
            InvalidateRect(hwnd, nullptr, FALSE);
            break;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            PaintWinUITrackbar(hwnd, hdc, st);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_NCDESTROY: {
            g_controlStates.erase(hwnd);
            RemoveWindowSubclass(hwnd, TrackbarSubclassProc, uIdSubclass);
            break;
        }
    }
    return DefSubclassProc(hwnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK TabControlSubclassProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                        UINT_PTR uIdSubclass, DWORD_PTR) {
    ControlState& st = GetControlState(hwnd);

    switch (uMsg) {
        case WM_MOUSEMOVE: {
            TCHITTESTINFO hti{};
            hti.pt.x = GET_X_LPARAM(lParam);
            hti.pt.y = GET_Y_LPARAM(lParam);
            int hit = TabCtrl_HitTest(hwnd, &hti);
            if (hit != st.hoveredTab) {
                st.hoveredTab = hit;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            TrackMouseLeave(hwnd, st);
            break;
        }
        case WM_MOUSELEAVE: {
            st.hoveredTab = -1;
            st.trackingMouse = false;
            InvalidateRect(hwnd, nullptr, FALSE);
            break;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            PaintWinUITabControl(hwnd, hdc, st);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_NCDESTROY: {
            g_controlStates.erase(hwnd);
            RemoveWindowSubclass(hwnd, TabControlSubclassProc, uIdSubclass);
            break;
        }
    }
    return DefSubclassProc(hwnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK ComboBoxSubclassProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                      UINT_PTR uIdSubclass, DWORD_PTR) {
    LONG style = GetWindowLongW(hwnd, GWL_STYLE);
    if ((style & CBS_DROPDOWNLIST) != CBS_DROPDOWNLIST) {
        return DefSubclassProc(hwnd, uMsg, wParam, lParam);
    }

    ControlState& st = GetControlState(hwnd);

    switch (uMsg) {
        case WM_MOUSEMOVE: {
            if (!st.hovered) {
                st.hovered = true;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            TrackMouseLeave(hwnd, st);
            break;
        }
        case WM_MOUSELEAVE: {
            st.hovered = false;
            st.trackingMouse = false;
            InvalidateRect(hwnd, nullptr, FALSE);
            break;
        }
        case WM_CTLCOLORLISTBOX: {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            SetTextColor(hdc, g_palette.textPrimary);
            SetBkColor(hdc, g_palette.cardBg);
            return reinterpret_cast<LRESULT>(g_cardBgBrush);
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            PaintWinUIComboBox(hwnd, hdc, st);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_NCDESTROY: {
            g_controlStates.erase(hwnd);
            RemoveWindowSubclass(hwnd, ComboBoxSubclassProc, uIdSubclass);
            break;
        }
    }
    return DefSubclassProc(hwnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK ComboLBoxSubclassProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                       UINT_PTR uIdSubclass, DWORD_PTR) {
    ControlState& st = GetControlState(hwnd);

    auto scrollToTop = [&](int newTop) {
        int count = static_cast<int>(SendMessageW(hwnd, LB_GETCOUNT, 0, 0));
        RECT rc{};
        GetClientRect(hwnd, &rc);
        int itemH = static_cast<int>(SendMessageW(hwnd, LB_GETITEMHEIGHT, 0, 0));
        if (itemH <= 0) itemH = ScaleForDpi(hwnd, 26);
        int visCount = std::max(1, static_cast<int>(rc.bottom - rc.top) / itemH);
        int maxTop = std::max(0, count - visCount);
        newTop = std::max(0, std::min(maxTop, newTop));

        SendMessageW(hwnd, WM_SETREDRAW, FALSE, 0);
        SendMessageW(hwnd, LB_SETTOPINDEX, newTop, 0);
        SendMessageW(hwnd, WM_SETREDRAW, TRUE, 0);
        RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
    };

    switch (uMsg) {
        case WM_SHOWWINDOW: {
            LONG style = GetWindowLongW(hwnd, GWL_STYLE);
            if (style & WS_VSCROLL) {
                SetWindowLongW(hwnd, GWL_STYLE, style & ~WS_VSCROLL);
            }
            st.hotListItem = -1;
            st.draggingScrollbar = false;
            st.hoveringScrollbar = false;
            st.wheelAccum = 0;
            if (wParam) {
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            break;
        }
        case WM_WINDOWPOSCHANGED: {
            LRESULT res = DefSubclassProc(hwnd, uMsg, wParam, lParam);
            auto* wp = reinterpret_cast<WINDOWPOS*>(lParam);
            if (wp && (wp->flags & SWP_SHOWWINDOW)) {
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return res;
        }
        case WM_WINDOWPOSCHANGING: {
            LONG style = GetWindowLongW(hwnd, GWL_STYLE);
            if (style & WS_VSCROLL) {
                SetWindowLongW(hwnd, GWL_STYLE, style & ~WS_VSCROLL);
            }
            auto* wp = reinterpret_cast<WINDOWPOS*>(lParam);
            if (wp && (wp->flags & SWP_NOSIZE) == 0) {
                int maxH = ScaleForDpi(hwnd, 270);
                if (wp->cy > maxH) {
                    wp->cy = maxH;
                }
            }
            break;
        }
        case WM_LBUTTONDOWN: {
            RECT rc{};
            GetClientRect(hwnd, &rc);
            int w = rc.right - rc.left;
            int h = rc.bottom - rc.top;
            int x = GET_X_LPARAM(lParam);
            int y = GET_Y_LPARAM(lParam);
            int count = static_cast<int>(SendMessageW(hwnd, LB_GETCOUNT, 0, 0));
            int itemH = static_cast<int>(SendMessageW(hwnd, LB_GETITEMHEIGHT, 0, 0));
            if (itemH <= 0) itemH = ScaleForDpi(hwnd, 26);
            int visCount = std::max(1, h / itemH);
            if (count > visCount && x >= w - ScaleForDpi(hwnd, 14) && x <= w) {
                st.draggingScrollbar = true;
                SetCapture(hwnd);
                float frac = static_cast<float>(y) / static_cast<float>(std::max(1, h));
                int newTop = static_cast<int>(frac * (count - visCount) + 0.5f);
                scrollToTop(newTop);
                return 0;
            }
            SendMessageW(hwnd, WM_SETREDRAW, FALSE, 0);
            LRESULT res = DefSubclassProc(hwnd, uMsg, wParam, lParam);
            SendMessageW(hwnd, WM_SETREDRAW, TRUE, 0);
            RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
            return res;
        }
        case WM_LBUTTONUP: {
            if (st.draggingScrollbar) {
                st.draggingScrollbar = false;
                if (GetCapture() == hwnd) ReleaseCapture();
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }
            SendMessageW(hwnd, WM_SETREDRAW, FALSE, 0);
            LRESULT res = DefSubclassProc(hwnd, uMsg, wParam, lParam);
            SendMessageW(hwnd, WM_SETREDRAW, TRUE, 0);
            if (IsWindow(hwnd)) {
                RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
            }
            return res;
        }
        case WM_MOUSEMOVE: {
            RECT rc{};
            GetClientRect(hwnd, &rc);
            int w = rc.right - rc.left;
            int h = rc.bottom - rc.top;
            int x = GET_X_LPARAM(lParam);
            int y = GET_Y_LPARAM(lParam);
            int count = static_cast<int>(SendMessageW(hwnd, LB_GETCOUNT, 0, 0));
            int itemH = static_cast<int>(SendMessageW(hwnd, LB_GETITEMHEIGHT, 0, 0));
            if (itemH <= 0) itemH = ScaleForDpi(hwnd, 26);
            int visCount = std::max(1, h / itemH);

            if (st.draggingScrollbar) {
                float frac = static_cast<float>(y) / static_cast<float>(std::max(1, h));
                int newTop = static_cast<int>(frac * (count - visCount) + 0.5f);
                scrollToTop(newTop);
                return 0;
            }

            bool onScroll = (count > visCount && x >= w - ScaleForDpi(hwnd, 14) && x <= w);
            bool needRedraw = false;
            if (onScroll != st.hoveringScrollbar) {
                st.hoveringScrollbar = onScroll;
                needRedraw = true;
            }

            int hit = -1;
            if (!onScroll && x >= 0 && x < w && y >= 0 && y < h) {
                int topIdx = static_cast<int>(SendMessageW(hwnd, LB_GETTOPINDEX, 0, 0));
                hit = topIdx + y / itemH;
                if (hit < 0 || hit >= count) hit = -1;
            }
            if (hit != st.hotListItem) {
                st.hotListItem = hit;
                needRedraw = true;
            }
            if (needRedraw) {
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            TrackMouseLeave(hwnd, st);
            if ((wParam & MK_LBUTTON) == 0) {
                return 0;
            }
            SendMessageW(hwnd, WM_SETREDRAW, FALSE, 0);
            LRESULT res = DefSubclassProc(hwnd, uMsg, wParam, lParam);
            SendMessageW(hwnd, WM_SETREDRAW, TRUE, 0);
            RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
            return res;
        }
        case WM_MOUSEWHEEL: {
            st.wheelAccum += GET_WHEEL_DELTA_WPARAM(wParam);
            constexpr int kDeltaPerItem = 60;
            int itemsToScroll = -(st.wheelAccum / kDeltaPerItem);
            if (itemsToScroll != 0) {
                st.wheelAccum %= kDeltaPerItem;
                int topIdx = static_cast<int>(SendMessageW(hwnd, LB_GETTOPINDEX, 0, 0));
                scrollToTop(topIdx + itemsToScroll);
            }
            return 0;
        }
        case WM_VSCROLL:
        case WM_KEYDOWN: {
            SendMessageW(hwnd, WM_SETREDRAW, FALSE, 0);
            LRESULT res = DefSubclassProc(hwnd, uMsg, wParam, lParam);
            SendMessageW(hwnd, WM_SETREDRAW, TRUE, 0);
            RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
            return res;
        }
        case WM_MOUSELEAVE: {
            st.hotListItem = -1;
            st.hoveringScrollbar = false;
            st.trackingMouse = false;
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }
        case WM_NCPAINT: {
            HDC hdc = GetWindowDC(hwnd);
            if (hdc) {
                RECT rc{};
                GetWindowRect(hwnd, &rc);
                RECT rcFrame{0, 0, rc.right - rc.left, rc.bottom - rc.top};
                HBRUSH br = CreateSolidBrush(g_palette.cardBorder);
                FrameRect(hdc, &rcFrame, br);
                DeleteObject(br);
                ReleaseDC(hwnd, hdc);
            }
            return 0;
        }
        case WM_PRINTCLIENT: {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            if (hdc) {
                PaintWinUIComboLBox(hwnd, hdc, st);
            }
            return 0;
        }
        case WM_PRINT: {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            if (hdc) {
                if ((lParam & (PRF_CLIENT | PRF_ERASEBKGND)) != 0) {
                    POINT ptOld{};
                    RECT rcClient{};
                    GetClientRect(hwnd, &rcClient);
                    MapWindowPoints(hwnd, HWND_DESKTOP, reinterpret_cast<LPPOINT>(&rcClient), 1);
                    RECT rcWin{};
                    GetWindowRect(hwnd, &rcWin);
                    int ox = rcClient.left - rcWin.left;
                    int oy = rcClient.top - rcWin.top;
                    OffsetViewportOrgEx(hdc, ox, oy, &ptOld);
                    PaintWinUIComboLBox(hwnd, hdc, st);
                    SetViewportOrgEx(hdc, ptOld.x, ptOld.y, nullptr);
                }
                if ((lParam & PRF_NONCLIENT) != 0) {
                    RECT rcWin{};
                    GetWindowRect(hwnd, &rcWin);
                    RECT rcFrame{0, 0, rcWin.right - rcWin.left, rcWin.bottom - rcWin.top};
                    HBRUSH br = CreateSolidBrush(g_palette.cardBorder);
                    FrameRect(hdc, &rcFrame, br);
                    DeleteObject(br);
                }
            }
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            PaintWinUIComboLBox(hwnd, hdc, st);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_NCDESTROY: {
            g_controlStates.erase(hwnd);
            RemoveWindowSubclass(hwnd, ComboLBoxSubclassProc, uIdSubclass);
            break;
        }
    }
    return DefSubclassProc(hwnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK UpDownSubclassProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                    UINT_PTR uIdSubclass, DWORD_PTR) {
    ControlState& st = GetControlState(hwnd);

    switch (uMsg) {
        case WM_MOUSEMOVE: {
            RECT rc{};
            GetClientRect(hwnd, &rc);
            int y = GET_Y_LPARAM(lParam);
            int part = (y < (rc.bottom - rc.top) / 2) ? 1 : 2;
            if (part != st.upDownHotPart) {
                st.upDownHotPart = part;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            TrackMouseLeave(hwnd, st);
            break;
        }
        case WM_MOUSELEAVE: {
            st.upDownHotPart = 0;
            st.pressed = false;
            st.trackingMouse = false;
            InvalidateRect(hwnd, nullptr, FALSE);
            break;
        }
        case WM_LBUTTONDOWN: {
            st.pressed = true;
            InvalidateRect(hwnd, nullptr, FALSE);
            break;
        }
        case WM_LBUTTONUP: {
            st.pressed = false;
            InvalidateRect(hwnd, nullptr, FALSE);
            break;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            PaintWinUIUpDown(hwnd, hdc, st);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_NCDESTROY: {
            g_controlStates.erase(hwnd);
            RemoveWindowSubclass(hwnd, UpDownSubclassProc, uIdSubclass);
            break;
        }
    }
    return DefSubclassProc(hwnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK BorderedInputSubclassProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                           UINT_PTR uIdSubclass, DWORD_PTR) {
    bool isEdit = (_wcsicmp(GetClassNameStr(hwnd).c_str(), L"Edit") == 0);
    switch (uMsg) {
        case WM_NCPAINT: {
            LRESULT res = DefSubclassProc(hwnd, uMsg, wParam, lParam);
            HDC hdc = GetWindowDC(hwnd);
            if (hdc) {
                RECT rc{};
                GetWindowRect(hwnd, &rc);
                int w = rc.right - rc.left;
                int h = rc.bottom - rc.top;
                RECT rcFrame{0, 0, w, h};
                HBRUSH br = CreateSolidBrush(g_palette.controlBorder);
                FrameRect(hdc, &rcFrame, br);
                DeleteObject(br);

                if (isEdit && GetFocus() == hwnd) {
                    RECT rcBottom{1, h - ScaleForDpi(hwnd, 2), w - 1, h};
                    HBRUSH acc = CreateSolidBrush(g_palette.accent);
                    FillRect(hdc, &rcBottom, acc);
                    DeleteObject(acc);
                }
                ReleaseDC(hwnd, hdc);
            }
            return res;
        }
        case WM_SETFOCUS:
        case WM_KILLFOCUS: {
            if (isEdit) {
                RedrawWindow(hwnd, nullptr, nullptr, RDW_FRAME | RDW_INVALIDATE);
            }
            break;
        }
        case WM_NCDESTROY: {
            g_subclassedAux.erase(hwnd);
            RemoveWindowSubclass(hwnd, BorderedInputSubclassProc, uIdSubclass);
            break;
        }
    }
    return DefSubclassProc(hwnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK StaticAssetSubclassProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                         UINT_PTR uIdSubclass, DWORD_PTR) {
    switch (uMsg) {
        case WM_NCPAINT: {
            LONG ex = GetWindowLongW(hwnd, GWL_EXSTYLE);
            LONG st = GetWindowLongW(hwnd, GWL_STYLE);
            if ((ex & WS_EX_CLIENTEDGE) || (st & WS_BORDER) || (st & SS_SUNKEN)) {
                HDC hdc = GetWindowDC(hwnd);
                if (hdc) {
                    RECT rc{};
                    GetWindowRect(hwnd, &rc);
                    RECT rcFrame{0, 0, rc.right - rc.left, rc.bottom - rc.top};
                    HBRUSH br = CreateSolidBrush(g_palette.cardBorder);
                    FrameRect(hdc, &rcFrame, br);
                    DeleteObject(br);
                    ReleaseDC(hwnd, hdc);
                    return 0;
                }
            }
            break;
        }
        case WM_PAINT: {
            LONG st = GetWindowLongW(hwnd, GWL_STYLE);
            LONG ssType = st & SS_TYPEMASK;
            bool isImageStatic =
                (ssType == SS_BITMAP || ssType == SS_ICON || ssType == SS_ENHMETAFILE ||
                 ssType == SS_OWNERDRAW || GetWindowTextLengthW(hwnd) == 0);
            if (g_palette.isDark && isImageStatic) {
                LRESULT res = DefSubclassProc(hwnd, uMsg, wParam, lParam);
                RECT rc{};
                GetClientRect(hwnd, &rc);
                int w = rc.right - rc.left;
                int h = rc.bottom - rc.top;
                if (w > 16 && h > 16) {
                    HDC hdc = GetDC(hwnd);
                    if (hdc) {
                        bool inCard =
                            g_settings.settingsCards.load() && IsControlInsideGroupBox(hwnd);
                        COLORREF bg = inCard ? g_palette.cardBg : g_palette.windowBg;
                        FloodFillWhiteCornersInDIB(hdc, w, h, bg);
                        ReleaseDC(hwnd, hdc);
                    }
                }
                return res;
            }
            break;
        }
        case WM_NCDESTROY: {
            g_subclassedAux.erase(hwnd);
            RemoveWindowSubclass(hwnd, StaticAssetSubclassProc, uIdSubclass);
            break;
        }
    }
    return DefSubclassProc(hwnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK HeaderSubclassProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                    UINT_PTR uIdSubclass, DWORD_PTR) {
    switch (uMsg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rc{};
            GetClientRect(hwnd, &rc);
            int w = rc.right - rc.left;
            int h = rc.bottom - rc.top;
            if (w > 0 && h > 0) {
                HDC memDC = CreateCompatibleDC(hdc);
                HBITMAP memBmp = CreateCompatibleBitmap(hdc, w, h);
                HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

                HBRUSH bgBr = CreateSolidBrush(g_palette.cardBg);
                FillRect(memDC, &rc, bgBr);
                DeleteObject(bgBr);

                HFONT hFont = CreateWinUIFont(hwnd, 12, FW_SEMIBOLD);
                HGDIOBJ oldFont = SelectObject(memDC, hFont);
                SetBkMode(memDC, TRANSPARENT);
                SetTextColor(memDC, g_palette.textSecondary);

                HPEN divPen = CreatePen(PS_SOLID, 1, g_palette.cardBorder);
                HGDIOBJ oldPen = SelectObject(memDC, divPen);

                int count = Header_GetItemCount(hwnd);
                for (int i = 0; i < count; ++i) {
                    RECT rcItem{};
                    if (!Header_GetItemRect(hwnd, i, &rcItem)) continue;

                    WCHAR text[128] = {};
                    HDITEMW hdi{};
                    hdi.mask = HDI_TEXT;
                    hdi.pszText = text;
                    hdi.cchTextMax = ARRAYSIZE(text);
                    if (Header_GetItem(hwnd, i, &hdi)) {
                        RECT rcText = rcItem;
                        rcText.left += ScaleForDpi(hwnd, 8);
                        rcText.right -= ScaleForDpi(hwnd, 4);
                        DrawTextW(memDC, text, -1, &rcText,
                                  DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                    }
                    MoveToEx(memDC, rcItem.right - 1, ScaleForDpi(hwnd, 4), nullptr);
                    LineTo(memDC, rcItem.right - 1, h - ScaleForDpi(hwnd, 4));
                }

                MoveToEx(memDC, 0, h - 1, nullptr);
                LineTo(memDC, w, h - 1);

                SelectObject(memDC, oldPen);
                DeleteObject(divPen);
                SelectObject(memDC, oldFont);
                DeleteObject(hFont);

                BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
                SelectObject(memDC, oldBmp);
                DeleteObject(memBmp);
                DeleteDC(memDC);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_NCDESTROY: {
            g_subclassedAux.erase(hwnd);
            RemoveWindowSubclass(hwnd, HeaderSubclassProc, uIdSubclass);
            break;
        }
    }
    return DefSubclassProc(hwnd, uMsg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Window Discovery & Subclass Installation
// ---------------------------------------------------------------------------

void AttachModernizerToWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    std::wstring cls = GetClassNameStr(hwnd);

    if (cls == L"#32770") {
        if (g_trackedDialogs.find(hwnd) == g_trackedDialogs.end()) {
            g_trackedDialogs.insert(hwnd);
            SetWindowSubclass(hwnd, DialogSubclassProc, kSubclassId, 0);
            if ((GetWindowLongW(hwnd, GWL_STYLE) & WS_CHILD) == 0) {
                g_mainPropSheet = hwnd;
                ApplyDwmToTopLevelWindow(hwnd);
            }
            LogDebug(L"Subclassed dialog HWND=%p", hwnd);
        }
        return;
    }

    if (_wcsicmp(cls.c_str(), L"ComboLBox") == 0) {
        ApplyThemeToChildControl(hwnd);
        SendMessageW(hwnd, LB_SETITEMHEIGHT, 0, ScaleForDpi(hwnd, 26));
        DWM_WINDOW_CORNER_PREFERENCE corner = DWMWCP_ROUND;
        DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));
        if (g_controlStates.find(hwnd) == g_controlStates.end()) {
            g_controlStates[hwnd] = ControlState{};
            SetWindowSubclass(hwnd, ComboLBoxSubclassProc, kSubclassId, 0);
        }
        return;
    }

    if (_wcsicmp(cls.c_str(), L"Button") == 0) {
        if (g_controlStates.find(hwnd) == g_controlStates.end()) {
            g_controlStates[hwnd] = ControlState{};
            SetWindowSubclass(hwnd, ButtonSubclassProc, kSubclassId, 0);
        }
    } else if (_wcsicmp(cls.c_str(), L"msctls_trackbar32") == 0) {
        if (g_controlStates.find(hwnd) == g_controlStates.end()) {
            g_controlStates[hwnd] = ControlState{};
            SetWindowSubclass(hwnd, TrackbarSubclassProc, kSubclassId, 0);
        }
    } else if (_wcsicmp(cls.c_str(), L"SysTabControl32") == 0) {
        if (g_controlStates.find(hwnd) == g_controlStates.end()) {
            g_controlStates[hwnd] = ControlState{};
            ConfigureTabControlPadding(hwnd);
            SetWindowSubclass(hwnd, TabControlSubclassProc, kSubclassId, 0);
        }
    } else if (_wcsicmp(cls.c_str(), L"ComboBox") == 0) {
        ApplyThemeToChildControl(hwnd);
        SendMessageW(hwnd, CB_SETITEMHEIGHT, 0, ScaleForDpi(hwnd, 26));
        SendMessageW(hwnd, CB_SETMINVISIBLE, 10, 0);
        if (g_controlStates.find(hwnd) == g_controlStates.end()) {
            g_controlStates[hwnd] = ControlState{};
            SetWindowSubclass(hwnd, ComboBoxSubclassProc, kSubclassId, 0);
        }
    } else if (_wcsicmp(cls.c_str(), L"msctls_updown32") == 0) {
        if (g_controlStates.find(hwnd) == g_controlStates.end()) {
            g_controlStates[hwnd] = ControlState{};
            SetWindowSubclass(hwnd, UpDownSubclassProc, kSubclassId, 0);
        }
    } else if (_wcsicmp(cls.c_str(), L"SysHeader32") == 0) {
        if (g_subclassedAux.find(hwnd) == g_subclassedAux.end()) {
            g_subclassedAux.insert(hwnd);
            SetWindowSubclass(hwnd, HeaderSubclassProc, kSubclassId, 0);
        }
    } else if (_wcsicmp(cls.c_str(), L"Static") == 0) {
        LONG st = GetWindowLongW(hwnd, GWL_STYLE);
        LONG ex = GetWindowLongW(hwnd, GWL_EXSTYLE);
        LONG ssType = st & SS_TYPEMASK;
        if (ssType == SS_BITMAP || ssType == SS_ICON || ssType == SS_ENHMETAFILE ||
            ssType == SS_OWNERDRAW || (ex & WS_EX_CLIENTEDGE) || (st & WS_BORDER) ||
            (st & SS_SUNKEN) || GetWindowTextLengthW(hwnd) == 0) {
            if (g_subclassedAux.find(hwnd) == g_subclassedAux.end()) {
                g_subclassedAux.insert(hwnd);
                SetWindowSubclass(hwnd, StaticAssetSubclassProc, kSubclassId, 0);
            }
        }
    } else {
        ApplyThemeToChildControl(hwnd);
        if (_wcsicmp(cls.c_str(), L"Edit") == 0 ||
            _wcsicmp(cls.c_str(), L"ListBox") == 0 ||
            _wcsicmp(cls.c_str(), L"SysListView32") == 0) {
            if (g_subclassedAux.find(hwnd) == g_subclassedAux.end()) {
                g_subclassedAux.insert(hwnd);
                SetWindowSubclass(hwnd, BorderedInputSubclassProc, kSubclassId, 0);
            }
        }
        if (_wcsicmp(cls.c_str(), L"SysListView32") == 0) {
            HWND header = ListView_GetHeader(hwnd);
            if (header && g_subclassedAux.find(header) == g_subclassedAux.end()) {
                g_subclassedAux.insert(header);
                SetWindowSubclass(header, HeaderSubclassProc, kSubclassId, 0);
            }
        }
    }
}

BOOL CALLBACK EnumChildModernizeProc(HWND hwnd, LPARAM) {
    AttachModernizerToWindow(hwnd);
    return TRUE;
}

BOOL CALLBACK EnumChildRefreshThemeProc(HWND child, LPARAM) {
    ApplyThemeToChildControl(child);
    return TRUE;
}

void ModernizeWindowTree(HWND root) {
    if (!root || !IsWindow(root)) return;
    AttachModernizerToWindow(root);
    EnumChildWindows(root, EnumChildModernizeProc, 0);
    RedrawWindow(root, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_FRAME);
}

void RefreshAllWindowThemes() {
    for (HWND dlg : g_trackedDialogs) {
        if (!IsWindow(dlg)) continue;
        if ((GetWindowLongW(dlg, GWL_STYLE) & WS_CHILD) == 0) {
            ApplyDwmToTopLevelWindow(dlg);
        }
        EnumChildWindows(dlg, EnumChildRefreshThemeProc, 0);
        RedrawWindow(dlg, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_FRAME);
    }
}

LRESULT CALLBACK CbtHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HCBT_CREATEWND) {
        HWND hwnd = reinterpret_cast<HWND>(wParam);
        AttachModernizerToWindow(hwnd);
    } else if (nCode == HCBT_ACTIVATE) {
        HWND hwnd = reinterpret_cast<HWND>(wParam);
        std::wstring cls = GetClassNameStr(hwnd);
        if (cls == L"#32770") {
            ModernizeWindowTree(hwnd);
        }
    }
    return CallNextHookEx(g_cbtHook.load(), nCode, wParam, lParam);
}

void EnsureGdiPlusStarted() {
    if (!g_gdiplusStarted.exchange(true)) {
        Gdiplus::GdiplusStartupInput input;
        if (Gdiplus::GdiplusStartup(&g_gdiplusToken, &input, nullptr) != Gdiplus::Ok) {
            g_gdiplusStarted = false;
        }
    }
}

void EnsureCbtHookOnCurrentThread() {
    if (g_cbtHook.load()) return;
    EnsureGdiPlusStarted();
    RebuildThemePalette();

    DWORD tid = GetCurrentThreadId();
    HHOOK hook = SetWindowsHookExW(WH_CBT, CbtHookProc, nullptr, tid);
    if (hook) {
        HHOOK expected = nullptr;
        if (!g_cbtHook.compare_exchange_strong(expected, hook)) {
            UnhookWindowsHookEx(hook);
        } else {
            LogDebug(L"Installed WH_CBT hook on thread %lu", tid);
        }
    }
}

BOOL CALLBACK EnumExistingThreadWindowsProc(HWND hwnd, LPARAM) {
    DWORD pid = 0;
    DWORD tid = GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId() && tid == GetCurrentThreadId()) {
        std::wstring cls = GetClassNameStr(hwnd);
        if (cls == L"#32770") {
            ModernizeWindowTree(hwnd);
        }
    }
    return TRUE;
}

// ---------------------------------------------------------------------------
// LoadLibraryExW Hook (Detects when main.cpl is loaded into rundll32.exe)
// ---------------------------------------------------------------------------

using FnLoadLibraryExW = HMODULE(WINAPI*)(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags);
FnLoadLibraryExW g_origLoadLibraryExW = nullptr;

bool EndsWithInsensitive(PCWSTR str, PCWSTR suffix) {
    if (!str || !suffix) return false;
    size_t len = wcslen(str);
    size_t slen = wcslen(suffix);
    if (len < slen) return false;
    return _wcsicmp(str + (len - slen), suffix) == 0;
}

HMODULE WINAPI HookedLoadLibraryExW(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    HMODULE mod = g_origLoadLibraryExW(lpLibFileName, hFile, dwFlags);
    if (mod && (dwFlags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE |
                           LOAD_LIBRARY_AS_IMAGE_RESOURCE)) == 0) {
        if (EndsWithInsensitive(lpLibFileName, L"main.cpl") || GetModuleHandleW(L"main.cpl")) {
            EnsureCbtHookOnCurrentThread();
        }
    }
    return mod;
}

}  // namespace

// ---------------------------------------------------------------------------
// Windhawk Entry Points
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing Mouse Properties WinUI Modernizer v1.0");
    LoadSettings();
    InitUxThemeDarkModeAPIs();
    RebuildThemePalette();

    HMODULE hKernelBase = GetModuleHandleW(L"kernelbase.dll");
    void* pLoadLibraryExW =
        hKernelBase
            ? reinterpret_cast<void*>(GetProcAddress(hKernelBase, "LoadLibraryExW"))
            : reinterpret_cast<void*>(LoadLibraryExW);
    if (!pLoadLibraryExW ||
        !Wh_SetFunctionHook(pLoadLibraryExW,
                            reinterpret_cast<void*>(HookedLoadLibraryExW),
                            reinterpret_cast<void**>(&g_origLoadLibraryExW))) {
        Wh_Log(L"Failed to hook LoadLibraryExW");
        return FALSE;
    }

    if (!Wh_SetFunctionHook(reinterpret_cast<void*>(DrawIconEx),
                            reinterpret_cast<void*>(HookedDrawIconEx),
                            reinterpret_cast<void**>(&g_origDrawIconEx))) {
        Wh_Log(L"Failed to hook user32!DrawIconEx");
        return FALSE;
    }

    if (GetModuleHandleW(L"main.cpl")) {
        EnsureCbtHookOnCurrentThread();
        EnumWindows(EnumExistingThreadWindowsProc, 0);
    }

    return TRUE;
}

void Wh_ModUninit() {
    HHOOK hook = g_cbtHook.exchange(nullptr);
    if (hook) {
        UnhookWindowsHookEx(hook);
    }

    for (const auto& entry : g_controlStates) {
        HWND hwnd = entry.first;
        if (!IsWindow(hwnd)) continue;
        std::wstring cls = GetClassNameStr(hwnd);
        if (_wcsicmp(cls.c_str(), L"Button") == 0) {
            RemoveWindowSubclass(hwnd, ButtonSubclassProc, kSubclassId);
        } else if (_wcsicmp(cls.c_str(), L"msctls_trackbar32") == 0) {
            RemoveWindowSubclass(hwnd, TrackbarSubclassProc, kSubclassId);
        } else if (_wcsicmp(cls.c_str(), L"SysTabControl32") == 0) {
            RemoveWindowSubclass(hwnd, TabControlSubclassProc, kSubclassId);
        } else if (_wcsicmp(cls.c_str(), L"ComboBox") == 0) {
            RemoveWindowSubclass(hwnd, ComboBoxSubclassProc, kSubclassId);
        } else if (_wcsicmp(cls.c_str(), L"ComboLBox") == 0) {
            RemoveWindowSubclass(hwnd, ComboLBoxSubclassProc, kSubclassId);
        } else if (_wcsicmp(cls.c_str(), L"msctls_updown32") == 0) {
            RemoveWindowSubclass(hwnd, UpDownSubclassProc, kSubclassId);
        }
    }
    g_controlStates.clear();

    for (HWND hwnd : g_subclassedAux) {
        if (!IsWindow(hwnd)) continue;
        std::wstring cls = GetClassNameStr(hwnd);
        if (_wcsicmp(cls.c_str(), L"SysHeader32") == 0) {
            RemoveWindowSubclass(hwnd, HeaderSubclassProc, kSubclassId);
        } else if (_wcsicmp(cls.c_str(), L"Static") == 0) {
            RemoveWindowSubclass(hwnd, StaticAssetSubclassProc, kSubclassId);
        } else {
            RemoveWindowSubclass(hwnd, BorderedInputSubclassProc, kSubclassId);
        }
    }
    g_subclassedAux.clear();

    for (HWND hwnd : g_trackedDialogs) {
        if (!IsWindow(hwnd)) continue;
        RemoveWindowSubclass(hwnd, DialogSubclassProc, kSubclassId);
        RedrawWindow(hwnd, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_FRAME);
    }
    g_trackedDialogs.clear();
    g_reflowedPages.clear();

    if (g_windowBgBrush) {
        DeleteObject(g_windowBgBrush);
        g_windowBgBrush = nullptr;
    }
    if (g_cardBgBrush) {
        DeleteObject(g_cardBgBrush);
        g_cardBgBrush = nullptr;
    }
    if (g_inputBgBrush) {
        DeleteObject(g_inputBgBrush);
        g_inputBgBrush = nullptr;
    }

    if (g_gdiplusStarted.exchange(false)) {
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    RebuildThemePalette();
    RefreshAllWindowThemes();
}

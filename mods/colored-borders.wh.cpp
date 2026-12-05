// ==WindhawkMod==
// @id              colored-borders
// @name            Colored Window Borders
// @description     Customize active/inactive window border colors independent of accent color
// @version         1.0.0
// @author          grable
// @github          https://github.com/grable0
// @include         *
// @exclude         devenv.exe
// @exclude         chrome.exe
// @exclude         brave.exe
// @exclude         msedge.exe
// @compilerOptions -ldwmapi -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
*(forked from: invisible-borders by **Bo0ii**)*

# Colored Window Borders

Customize active & inactive window border colors independent of the accent color

## Common Usage

Handy for when one wants Accent color on titlebars but not on the border as well.
For best effect enable `Show accent color on titlebars and window borders` in settings and optionally set `AccentColorInactive` registry value at `HKEY_CURRENT_USER\Software\Microsoft\Windows\DWM`.

## Features

- **Colored Borders**: Changes border color while keeping frame structure
- **Active / Inactive**: Changes border color based on window state
- **Preserves Rounded Corners**: Keeps window frame intact for corner rendering
- **Universal**: Works with all applications
- **Lightweight**: Minimal performance impact

## Compatibility

- Windows 11 (all versions)
- Requires DWM (Desktop Window Manager) to be enabled
- Recommended adding any **Chrome** based browser to the exclusion list (if not *chrome.exe* or *brave.exe*) as it could cause black screens and excessive cpu usage when fighting with it

## License

MIT License - Feel free to modify and distribute
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- SpecialWindows: false
  $name: Apply to Special Windows
  $description: Also apply to special windows like dialogs
- ActiveBorderColor: "#3D3D40"
  $name: Active Border Color
  $description: "Valid color format is #RRGGBB or #RGB (default: #3D3D40)"
- InactiveBorderColor: "#1D1D20"
  $name: Inactive Border Color
  $description: "Valid color format is #RRGGBB or #RGB (default: #1D1D20)" 
*/
// ==/WindhawkModSettings==

#include <dwmapi.h>
#include <windhawk_api.h>
#include <stdio.h>

#define LO(x)  ((x) & 0xFFFF)

const DWORD ColorDefault = DWMWA_COLOR_DEFAULT;

bool SpecialWindows = false;
DWORD BorderColor = 0x003d3d40;
DWORD InactiveColor = 0x001d1d20;

BOOL IsValidWindow(HWND hwnd) {
    DWORD dwStyle = GetWindowLongPtr(hwnd, GWL_STYLE);
    // Better exclude context menus
    return (dwStyle & WS_THICKFRAME) == WS_THICKFRAME ||
           (dwStyle & WS_CAPTION) == WS_CAPTION ||
           (SpecialWindows && (dwStyle & WS_OVERLAPPED) == WS_OVERLAPPED && (dwStyle & WS_POPUP) != WS_POPUP);
}

BOOL IsActiveWindow(HWND hwnd) {
    return GetForegroundWindow() == hwnd;
}

using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t DwmSetWindowAttribute_orig;
HRESULT WINAPI DwmSetWindowAttribute_hook(HWND hwnd, DWORD dwAttribute, LPCVOID pvAttribute, DWORD cbAttribute) {
    if (dwAttribute == DWMWA_BORDER_COLOR && IsValidWindow(hwnd)) {
        Wh_Log(L"Intercepted DWMWA_BORDER_COLOR - setting color");
        // Override with colored border
        DWORD color = IsActiveWindow(hwnd) ? BorderColor : InactiveColor;
        return DwmSetWindowAttribute_orig(hwnd, dwAttribute, &color, sizeof(color));
    }

    return DwmSetWindowAttribute_orig(hwnd, dwAttribute, pvAttribute, cbAttribute);
}

void SetBorderColor( HWND hwnd, BOOL active)
{
    if (!IsValidWindow(hwnd))
        return;

    Wh_Log(L"Setting colored border");
    DWORD color = active ? BorderColor : InactiveColor;    
    DwmSetWindowAttribute_orig(hwnd, DWMWA_BORDER_COLOR, &color, sizeof(color));
}

using DefWindowProcA_t = decltype(&DefWindowProcA);
DefWindowProcA_t DefWindowProcA_orig;
LRESULT WINAPI DefWindowProcA_hook(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    LRESULT result = DefWindowProcA_orig(hWnd, uMsg, wParam, lParam);

    switch (uMsg) {
        case WM_ACTIVATE:
            SetBorderColor( hWnd, LOWORD(wParam) != WA_INACTIVE);
            break;
        case WM_NCACTIVATE:
            SetBorderColor( hWnd, wParam);
            break;        
        case WM_DWMCOLORIZATIONCOLORCHANGED:
            SetBorderColor( hWnd, IsActiveWindow(hWnd));
            break;
    }

    return result;
}

using DefWindowProcW_t = decltype(&DefWindowProcW);
DefWindowProcW_t DefWindowProcW_orig;
LRESULT WINAPI DefWindowProcW_hook(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    LRESULT result = DefWindowProcW_orig(hWnd, uMsg, wParam, lParam);

    switch (uMsg) {
        case WM_ACTIVATE:
            SetBorderColor( hWnd, LO(wParam) != WA_INACTIVE);
            break;
        case WM_NCACTIVATE:
            SetBorderColor( hWnd, wParam);
            break;        
        case WM_DWMCOLORIZATIONCOLORCHANGED:
            SetBorderColor( hWnd, IsActiveWindow(hWnd));
            break;
    }

    return result;
}

using DefDlgProcA_t = decltype(&DefDlgProcA);
DefDlgProcA_t DefDlgProcA_orig;
LRESULT WINAPI DefDlgProcA_hook(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    LRESULT result = DefDlgProcA_orig(hWnd, uMsg, wParam, lParam);

    switch (uMsg) {
        case WM_NCACTIVATE:
            SetBorderColor( hWnd, wParam);
            break;   
    }

    return result;
}

using DefDlgProcW_t = decltype(&DefDlgProcW);
DefDlgProcW_t DefDlgProcW_orig;
LRESULT WINAPI DefDlgProcW_hook(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    LRESULT result = DefDlgProcW_orig(hWnd, uMsg, wParam, lParam);

    switch (uMsg) {
        case WM_NCACTIVATE:
            SetBorderColor( hWnd, wParam);
            break;   
    }

    return result;
}

BOOL CALLBACK EnableEnumWindowsCallback(HWND hWnd, LPARAM lParam) {
    DWORD pid = lParam;

    DWORD wPid = 0;
    GetWindowThreadProcessId(hWnd, &wPid);

    if (pid == wPid) {
        SetBorderColor( hWnd, IsActiveWindow(hWnd));
    }

    return TRUE;
}

BOOL CALLBACK DisableEnumWindowsCallback(HWND hWnd, LPARAM lParam) {
    DWORD pid = lParam;
    DWORD wPid = 0;
    GetWindowThreadProcessId(hWnd, &wPid);

    if (pid == wPid && IsValidWindow(hWnd))
        DwmSetWindowAttribute_orig(hWnd, DWMWA_BORDER_COLOR, &ColorDefault, sizeof(ColorDefault));

    return TRUE;
}

DWORD GetColorSetting( const wchar_t* name) {
    const wchar_t* s = Wh_GetStringSetting(name);
    int len = wcslen(s);
    unsigned int r, g, b;
    DWORD color;
    if (len == 4 && swscanf( s, L"#%1x%1x%1x", &r, &g, &b) == 3) {
        color = RGB(r * 0x11, g * 0x11, b * 0x11);
    } else if (len == 7 && swscanf( s, L"#%2x%2x%2x", &r, &g, &b) == 3) {
        color = RGB(r,g,b);
    } else {
        // invalid color, setting purple to signal to user
        color = RGB(255,0,255);
    }
    Wh_FreeStringSetting(s);
    return color;
}

void update_settings() {
    SpecialWindows = Wh_GetIntSetting(L"SpecialWindows");
    BorderColor = GetColorSetting(L"ActiveBorderColor");
    InactiveColor = GetColorSetting(L"InactiveBorderColor");
}

BOOL Wh_ModInit() {
    Wh_Log(L"Init - Colored Borders");

    update_settings();

    Wh_SetFunctionHook(
        (void *)DwmSetWindowAttribute,
        (void *)DwmSetWindowAttribute_hook,
        (void **)&DwmSetWindowAttribute_orig);

    Wh_SetFunctionHook(
        (void *)DefWindowProcW,
        (void *)DefWindowProcW_hook,
        (void **)&DefWindowProcW_orig
    );

    Wh_SetFunctionHook(
        (void *)DefWindowProcA,
        (void *)DefWindowProcA_hook,
        (void **)&DefWindowProcA_orig
    );

    Wh_SetFunctionHook(
        (void *)DefDlgProcW,
        (void *)DefDlgProcW_hook,
        (void **)&DefDlgProcW_orig
    );

    Wh_SetFunctionHook(
        (void *)DefDlgProcA,
        (void *)DefDlgProcA_hook,
        (void **)&DefDlgProcA_orig
    );

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L"AfterInit - Applying colored borders");
    EnumWindows(EnableEnumWindowsCallback, GetCurrentProcessId());
}

void Wh_ModBeforeUninit() {
    Wh_Log(L"BeforeUninit - Restoring default borders");
    EnumWindows(DisableEnumWindowsCallback, GetCurrentProcessId());
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"SettingsChanged");
    EnumWindows(DisableEnumWindowsCallback, GetCurrentProcessId());
    update_settings();
    EnumWindows(EnableEnumWindowsCallback, GetCurrentProcessId());
}

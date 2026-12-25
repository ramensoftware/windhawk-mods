// ==WindhawkMod==
// @id              nexora-windows11-ui
// @name            NEXORA Windows 11 Near-Black UI
// @description     Near-black DWM title bars, light title text, and rounded corners for supported windows.
// @version         1.2.0
// @author          NEXORA
// @github          https://github.com/ADGEDZZZZZZZSSSSSSBBBBBBBBBBBBBBB
// @include         explorer.exe
// @include         StartMenuExperienceHost.exe
// @include         ShellExperienceHost.exe
// @include         SearchHost.exe
// @include         ApplicationFrameHost.exe
// @architecture    x86-64
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# NEXORA Windows 11 Near-Black UI

A near-black look for window title bars on Windows 11.

## Features
- Near-black title bar (RGB 10, 10, 12)
- Light title text (RGB 242, 242, 242)
- Dark gray window border (RGB 32, 32, 36)
- Rounded corners

## Notes
- Title bar and border colors require Windows 11 (build 22000 or later).
- Only the processes listed in the mod's include list are affected.
- Apps that draw their own title bar, such as File Explorer tabs, may not
  change.
- Disabling the mod restores the default colors and corners. Dark mode stays
  on until the window is reopened.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- captionColor: "#0A0A0C"
  $name: Title bar color
  $description: "Format: #RRGGBB"
- textColor: "#F2F2F2"
  $name: Title text color
  $description: "Format: #RRGGBB"
- borderColor: "#202024"
  $name: Window border color
  $description: "Format: #RRGGBB"
- roundCorners: true
  $name: Rounded corners
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <wchar.h>

// DWM attributes. Numeric values keep compatibility with older Windows SDK headers.
static const DWORD NEXORA_DWMWA_USE_IMMERSIVE_DARK_MODE = 20;
static const DWORD NEXORA_DWMWA_WINDOW_CORNER_PREFERENCE = 33;
static const DWORD NEXORA_DWMWA_BORDER_COLOR = 34;
static const DWORD NEXORA_DWMWA_CAPTION_COLOR = 35;
static const DWORD NEXORA_DWMWA_TEXT_COLOR = 36;

// Current values, loaded from the mod settings.
static COLORREF g_captionColor = RGB(10, 10, 12);
static COLORREF g_textColor = RGB(242, 242, 242);
static COLORREF g_borderColor = RGB(32, 32, 36);
static bool g_roundCorners = true;

static const COLORREF NEXORA_COLOR_DEFAULT = 0xFFFFFFFF;

static const DWORD NEXORA_CORNER_DEFAULT = 0;
static const DWORD NEXORA_CORNER_ROUND = 2;

// Resolve DwmSetWindowAttribute dynamically. This avoids requiring the
// declaration from a particular Windows SDK version or a static DWM import.
typedef HRESULT (WINAPI* DwmSetWindowAttributeFn)(
    HWND hwnd,
    DWORD attribute,
    LPCVOID value,
    DWORD valueSize
);

static HMODULE g_dwmModule = nullptr;
static DwmSetWindowAttributeFn g_dwmSetWindowAttribute = nullptr;

static bool InitializeDwm() {
    g_dwmModule = LoadLibraryW(L"dwmapi.dll");
    if (!g_dwmModule) {
        Wh_Log(L"NEXORA: could not load dwmapi.dll.");
        return false;
    }

    g_dwmSetWindowAttribute =
        reinterpret_cast<DwmSetWindowAttributeFn>(
            GetProcAddress(g_dwmModule, "DwmSetWindowAttribute")
        );

    if (!g_dwmSetWindowAttribute) {
        Wh_Log(L"NEXORA: DwmSetWindowAttribute is unavailable.");
        FreeLibrary(g_dwmModule);
        g_dwmModule = nullptr;
        return false;
    }

    return true;
}

static void SetDwmAttribute(
    HWND hwnd,
    DWORD attribute,
    const void* value,
    DWORD valueSize
) {
    if (g_dwmSetWindowAttribute) {
        // Unsupported attributes just return an error, which is safe to ignore.
        g_dwmSetWindowAttribute(hwnd, attribute, value, valueSize);
    }
}

// Only top-level windows of this process that have a title bar.
static bool IsSupportedWindow(HWND hwnd) {
    DWORD processId = 0;
    GetWindowThreadProcessId(hwnd, &processId);
    if (processId != GetCurrentProcessId()) {
        return false;
    }

    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if (style & WS_CHILD) {
        return false;
    }

    return (style & WS_CAPTION) == WS_CAPTION;
}

// Parses "#RRGGBB". Returns the fallback if the text is invalid.
static COLORREF ReadColorSetting(PCWSTR name, COLORREF fallback) {
    PCWSTR text = Wh_GetStringSetting(name);
    COLORREF color = fallback;

    if (wcslen(text) == 7 && text[0] == L'#' &&
        wcsspn(text + 1, L"0123456789abcdefABCDEF") == 6) {
        unsigned long rgb = wcstoul(text + 1, nullptr, 16);
        color = RGB((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF);
    } else {
        Wh_Log(L"NEXORA: invalid color in setting %s.", name);
    }

    Wh_FreeStringSetting(text);
    return color;
}

static void LoadSettings() {
    g_captionColor = ReadColorSetting(L"captionColor", RGB(10, 10, 12));
    g_textColor = ReadColorSetting(L"textColor", RGB(242, 242, 242));
    g_borderColor = ReadColorSetting(L"borderColor", RGB(32, 32, 36));
    g_roundCorners = Wh_GetIntSetting(L"roundCorners") != 0;
}

static void ApplyStyle(HWND hwnd) {
    if (!IsSupportedWindow(hwnd)) {
        return;
    }

    BOOL darkMode = TRUE;
    SetDwmAttribute(hwnd, NEXORA_DWMWA_USE_IMMERSIVE_DARK_MODE,
                    &darkMode, sizeof(darkMode));
    SetDwmAttribute(hwnd, NEXORA_DWMWA_WINDOW_CORNER_PREFERENCE,
                    g_roundCorners ? &NEXORA_CORNER_ROUND
                                   : &NEXORA_CORNER_DEFAULT,
                    sizeof(DWORD));
    SetDwmAttribute(hwnd, NEXORA_DWMWA_BORDER_COLOR,
                    &g_borderColor, sizeof(g_borderColor));
    SetDwmAttribute(hwnd, NEXORA_DWMWA_CAPTION_COLOR,
                    &g_captionColor, sizeof(g_captionColor));
    SetDwmAttribute(hwnd, NEXORA_DWMWA_TEXT_COLOR,
                    &g_textColor, sizeof(g_textColor));
}

static void RestoreStyle(HWND hwnd) {
    if (!IsSupportedWindow(hwnd)) {
        return;
    }

    // Dark mode is left as is, because the window may have been dark already.
    SetDwmAttribute(hwnd, NEXORA_DWMWA_WINDOW_CORNER_PREFERENCE,
                    &NEXORA_CORNER_DEFAULT, sizeof(NEXORA_CORNER_DEFAULT));
    SetDwmAttribute(hwnd, NEXORA_DWMWA_BORDER_COLOR,
                    &NEXORA_COLOR_DEFAULT, sizeof(NEXORA_COLOR_DEFAULT));
    SetDwmAttribute(hwnd, NEXORA_DWMWA_CAPTION_COLOR,
                    &NEXORA_COLOR_DEFAULT, sizeof(NEXORA_COLOR_DEFAULT));
    SetDwmAttribute(hwnd, NEXORA_DWMWA_TEXT_COLOR,
                    &NEXORA_COLOR_DEFAULT, sizeof(NEXORA_COLOR_DEFAULT));
}

static BOOL CALLBACK ApplyWindowProc(HWND hwnd, LPARAM) {
    ApplyStyle(hwnd);
    return TRUE;
}

static BOOL CALLBACK RestoreWindowProc(HWND hwnd, LPARAM) {
    RestoreStyle(hwnd);
    return TRUE;
}

// Style windows created after the mod is loaded.
using CreateWindowExW_t = decltype(&CreateWindowExW);
static CreateWindowExW_t CreateWindowExW_Original = nullptr;

static HWND WINAPI CreateWindowExW_Hook(
    DWORD exStyle, LPCWSTR className, LPCWSTR windowName, DWORD style,
    int x, int y, int width, int height,
    HWND parent, HMENU menu, HINSTANCE instance, LPVOID param
) {
    HWND hwnd = CreateWindowExW_Original(
        exStyle, className, windowName, style, x, y, width, height,
        parent, menu, instance, param
    );

    if (hwnd) {
        DWORD lastError = GetLastError();
        ApplyStyle(hwnd);
        SetLastError(lastError);
    }

    return hwnd;
}

BOOL Wh_ModInit() {
    Wh_Log(L"NEXORA: init");

    if (!InitializeDwm()) {
        return FALSE;
    }

    LoadSettings();

    if (!Wh_SetFunctionHook(
            reinterpret_cast<void*>(CreateWindowExW),
            reinterpret_cast<void*>(CreateWindowExW_Hook),
            reinterpret_cast<void**>(&CreateWindowExW_Original))) {
        Wh_Log(L"NEXORA: could not hook CreateWindowExW.");
        FreeLibrary(g_dwmModule);
        g_dwmModule = nullptr;
        return FALSE;
    }

    return TRUE;
}

// Style windows that were already open.
void Wh_ModAfterInit() {
    EnumWindows(ApplyWindowProc, 0);
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    EnumWindows(ApplyWindowProc, 0);
}

void Wh_ModUninit() {
    Wh_Log(L"NEXORA: uninit");

    EnumWindows(RestoreWindowProc, 0);

    g_dwmSetWindowAttribute = nullptr;
    if (g_dwmModule) {
        FreeLibrary(g_dwmModule);
        g_dwmModule = nullptr;
    }
}

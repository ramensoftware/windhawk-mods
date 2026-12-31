// ==WindhawkMod==
// @id              absolute-color-theme
// @name            Absolute Color Theme (UWP Icons + Selection & Accent)
// @description     Pick any HEX color to unify Windows 11 selection/accent colors (locked against resets) and redirect UWP/Store/Settings PNG icons to a themed cache without modifying system files.
// @version         1.2.0
// @author          Seniireeshk0
// @github          https://github.com/Seniireeshk0
// @include         StartMenuExperienceHost.exe
// @include         ShellExperienceHost.exe
// @include         SearchHost.exe
// @include         SearchApp.exe
// @include         SystemSettings.exe
// @include         ApplicationFrameHost.exe
// @include         explorer.exe
// @compilerOptions -ladvapi32 -luser32 -lgdi32 -lwtsapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Absolute Color Theme (UWP Icons + Selection & Accent)

Unify your Windows 11 look around **any HEX color** from your wallpaper:

- **Locked Selection & Accent Color:** Derives a balanced HSL palette from your
  chosen HEX color (`#RRGGBB`), updates `Hilight`, `HotTrackingColor`,
  `MenuHilight`, and Windows 11 `AccentPalette`, and applies them live via
  `SetSysColors` so Windows never resets your selection box back to blue.
- **Safe UWP / Store / Settings Icon Redirection:** Hooks `CreateFileW` and
  `CreateFile2` to redirect read-only `.png` icon loads from `\WindowsApps\`,
  `\SystemApps\`, and `\ImmersiveControlPanel\` to your pre-recolored cache
  folder without touching any signed Windows system files.
- **Companion Icon Generator:** Pair with `AbsoluteThemeEngine.ps1` from
  [github.com/Seniireeshk0/windhawk-absolute-color-theme](https://github.com/Seniireeshk0/windhawk-absolute-color-theme)
  to automatically recolor Desktop, Start Menu, File Explorer, Taskbar, and UWP
  icons whenever you change the HEX color in **Settings**.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- accentColor: "#886CC4"
  $name: Theme Color (HEX)
  $description: "Any HEX color, e.g. #886CC4 (Lunar Purple), #E11D48 (Crimson), #10B981 (Emerald), #38BDF8 (Cyan), #F59E0B (Amber)"
- recolorUwpIcons: true
  $name: Redirect UWP & Settings App Icons
  $description: Redirects UWP/Store/Settings PNG icons in Start Menu to the themed PNG cache.
- enforceSelectionColor: true
  $name: Lock Selection & Accent Color
  $description: Applies matching selection highlight and accent colors via SetSysColors and guards against Windows resets.
- uwpCacheDir: "C:\\ProgramData\\LunarIcons\\uwp_cache"
  $name: UWP Icon Cache Directory
  $description: Folder containing pre-recolored uwp_<fnv1a64>.png files (must be readable by ALL APPLICATION PACKAGES).
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <wtsapi32.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cwctype>
#include <string>

struct Rgb {
    uint8_t r, g, b;
};

struct ModSettings {
    std::wstring accentColor;
    std::wstring uwpCacheDir;
    bool recolorUwpIcons;
    bool enforceSelectionColor;
};

static ModSettings g_settings = {
    L"#886CC4",
    L"C:\\ProgramData\\LunarIcons\\uwp_cache",
    true,
    true,
};
static std::wstring g_lastAppliedColor;
static HANDLE g_watcherThread = nullptr;
static std::atomic<HWND> g_watcherHwnd{nullptr};
static std::atomic<bool> g_applyingColors{false};

// Live hooked SysColor values & brushes for Explorer (immune to sign-in/sleep theme resets!)
static std::atomic<COLORREF> g_crHighlight{RGB(136, 108, 196)};
static std::atomic<COLORREF> g_crHotlight{RGB(172, 146, 226)};
static std::atomic<COLORREF> g_crMenuHilight{RGB(120, 92, 182)};
static HBRUSH g_brHighlight = nullptr;
static HBRUSH g_brHotlight = nullptr;
static HBRUSH g_brMenuHilight = nullptr;

static bool IsExplorerProcess() {
    wchar_t path[MAX_PATH];
    DWORD n = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (n == 0) return false;
    const wchar_t* name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    return _wcsicmp(name, L"explorer.exe") == 0;
}

static bool ParseHexColor(const std::wstring& s, Rgb& out) {
    size_t start = (!s.empty() && s[0] == L'#') ? 1 : 0;
    if (s.size() - start < 6) return false;
    unsigned int val = 0;
    for (size_t i = 0; i < 6; i++) {
        wchar_t c = s[start + i];
        unsigned int d = 0;
        if (c >= L'0' && c <= L'9') d = c - L'0';
        else if (c >= L'a' && c <= L'f') d = 10 + (c - L'a');
        else if (c >= L'A' && c <= L'F') d = 10 + (c - L'A');
        else return false;
        val = (val << 4) | d;
    }
    out.r = (uint8_t)((val >> 16) & 0xFF);
    out.g = (uint8_t)((val >> 8) & 0xFF);
    out.b = (uint8_t)(val & 0xFF);
    return true;
}

static void RgbToHsl(Rgb c, double& h, double& s, double& l) {
    double r = c.r / 255.0, g = c.g / 255.0, b = c.b / 255.0;
    double mx = std::max({r, g, b}), mn = std::min({r, g, b});
    l = (mx + mn) / 2.0;
    if (mx == mn) {
        h = s = 0.0;
    } else {
        double d = mx - mn;
        s = l > 0.5 ? d / (2.0 - mx - mn) : d / (mx + mn);
        if (mx == r) h = (g - b) / d + (g < b ? 6.0 : 0.0);
        else if (mx == g) h = (b - r) / d + 2.0;
        else h = (r - g) / d + 4.0;
        h /= 6.0;
    }
}

static double Hue2Rgb(double p, double q, double t) {
    if (t < 0.0) t += 1.0;
    if (t > 1.0) t -= 1.0;
    if (t < 1.0 / 6.0) return p + (q - p) * 6.0 * t;
    if (t < 1.0 / 2.0) return q;
    if (t < 2.0 / 3.0) return p + (q - p) * (2.0 / 3.0 - t) * 6.0;
    return p;
}

static Rgb HslToRgb(double h, double s, double l) {
    double r, g, b;
    if (s == 0.0) {
        r = g = b = l;
    } else {
        double q = l < 0.5 ? l * (1.0 + s) : l + s - l * s;
        double p = 2.0 * l - q;
        r = Hue2Rgb(p, q, h + 1.0 / 3.0);
        g = Hue2Rgb(p, q, h);
        b = Hue2Rgb(p, q, h - 1.0 / 3.0);
    }
    return {
        (uint8_t)std::round(std::clamp(r, 0.0, 1.0) * 255.0),
        (uint8_t)std::round(std::clamp(g, 0.0, 1.0) * 255.0),
        (uint8_t)std::round(std::clamp(b, 0.0, 1.0) * 255.0),
    };
}

static void UpdateCachedColorsAndBrushes(const std::wstring& hexStr) {
    Rgb base = {0x88, 0x6C, 0xC4};
    ParseHexColor(hexStr, base);
    double h = 0, s = 0, l = 0;
    RgbToHsl(base, h, s, l);
    Rgb hiFill = HslToRgb(h, std::min(s, 0.55), 0.58);
    Rgb hiBorder = HslToRgb(h, std::min(s, 0.62), 0.73);
    Rgb hiMenu = HslToRgb(h, std::min(s, 0.50), 0.52);

    COLORREF cHi = RGB(hiFill.r, hiFill.g, hiFill.b);
    COLORREF cHot = RGB(hiBorder.r, hiBorder.g, hiBorder.b);
    COLORREF cMn = RGB(hiMenu.r, hiMenu.g, hiMenu.b);

    g_crHighlight.store(cHi);
    g_crHotlight.store(cHot);
    g_crMenuHilight.store(cMn);

    HBRUSH old1 = g_brHighlight;
    HBRUSH old2 = g_brHotlight;
    HBRUSH old3 = g_brMenuHilight;
    g_brHighlight = CreateSolidBrush(cHi);
    g_brHotlight = CreateSolidBrush(cHot);
    g_brMenuHilight = CreateSolidBrush(cMn);
    if (old1) DeleteObject(old1);
    if (old2) DeleteObject(old2);
    if (old3) DeleteObject(old3);
}

static void SetRegSz(HKEY root, LPCWSTR subKey, LPCWSTR name, const wchar_t* val) {
    HKEY hKey = nullptr;
    if (RegCreateKeyExW(root, subKey, 0, nullptr, 0, KEY_SET_VALUE, nullptr, &hKey, nullptr) == ERROR_SUCCESS) {
        RegSetValueExW(hKey, name, 0, REG_SZ, (const BYTE*)val, (DWORD)((wcslen(val) + 1) * sizeof(wchar_t)));
        RegCloseKey(hKey);
    }
}

static void SetRegDword(HKEY root, LPCWSTR subKey, LPCWSTR name, DWORD val) {
    HKEY hKey = nullptr;
    if (RegCreateKeyExW(root, subKey, 0, nullptr, 0, KEY_SET_VALUE, nullptr, &hKey, nullptr) == ERROR_SUCCESS) {
        RegSetValueExW(hKey, name, 0, REG_DWORD, (const BYTE*)&val, sizeof(DWORD));
        RegCloseKey(hKey);
    }
}

static void ApplySelectionAndAccentNative(const std::wstring& hexStr) {
    if (!IsExplorerProcess() || !g_settings.enforceSelectionColor) return;
    Rgb base = {0x88, 0x6C, 0xC4};
    ParseHexColor(hexStr, base);

    double h = 0, s = 0, l = 0;
    RgbToHsl(base, h, s, l);

    Rgb hiFill = HslToRgb(h, std::min(s, 0.55), 0.58);
    Rgb hiBorder = HslToRgb(h, std::min(s, 0.62), 0.73);
    Rgb hiMenu = HslToRgb(h, std::min(s, 0.50), 0.52);

    // Disable AutoColorization so Windows doesn't overwrite our color
    SetRegDword(HKEY_CURRENT_USER, L"Control Panel\\Desktop", L"AutoColorization", 0);

    wchar_t buf[32];
    _snwprintf_s(buf, 32, _TRUNCATE, L"%u %u %u", hiFill.r, hiFill.g, hiFill.b);
    SetRegSz(HKEY_CURRENT_USER, L"Control Panel\\Colors", L"Hilight", buf);
    _snwprintf_s(buf, 32, _TRUNCATE, L"%u %u %u", hiBorder.r, hiBorder.g, hiBorder.b);
    SetRegSz(HKEY_CURRENT_USER, L"Control Panel\\Colors", L"HotTrackingColor", buf);
    _snwprintf_s(buf, 32, _TRUNCATE, L"%u %u %u", hiMenu.r, hiMenu.g, hiMenu.b);
    SetRegSz(HKEY_CURRENT_USER, L"Control Panel\\Colors", L"MenuHilight", buf);

    DWORD abgr = ((DWORD)0xFF << 24) | ((DWORD)hiFill.b << 16) | ((DWORD)hiFill.g << 8) | hiFill.r;
    DWORD argb = ((DWORD)0xC4 << 24) | ((DWORD)hiFill.r << 16) | ((DWORD)hiFill.g << 8) | hiFill.b;
    SetRegDword(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"AccentColor", abgr);
    SetRegDword(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"ColorizationColor", argb);
    SetRegDword(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"ColorizationAfterglow", argb);
    SetRegDword(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent", L"AccentColorMenu", abgr);
    SetRegDword(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\History\\Colors", L"ColorHistory0", abgr & 0x00FFFFFF);

    // 8-shade Windows 11 AccentPalette (Light2 at index 1 is the primary Dark Mode accent for toggles/buttons/pills)
    double lums[8] = {0.84, 0.72, 0.63, 0.54, 0.43, 0.33, 0.23, 0.14};
    double palSat = std::min(std::max(s * 1.45, 0.62), 0.80);
    BYTE pal[32] = {};
    for (int i = 0; i < 8; i++) {
        Rgb c = HslToRgb(h, palSat, lums[i]);
        pal[i * 4 + 0] = c.r;
        pal[i * 4 + 1] = c.g;
        pal[i * 4 + 2] = c.b;
        pal[i * 4 + 3] = 0;
    }
    DWORD abgrStart = ((DWORD)0xFF << 24) | ((DWORD)pal[4 * 4 + 2] << 16) | ((DWORD)pal[4 * 4 + 1] << 8) | pal[4 * 4 + 0];
    SetRegDword(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent", L"StartColorMenu", abgrStart);
    HKEY hAcc = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent",
                        0, nullptr, 0, KEY_SET_VALUE, nullptr, &hAcc, nullptr) == ERROR_SUCCESS) {
        RegSetValueExW(hAcc, L"AccentPalette", 0, REG_BINARY, pal, sizeof(pal));
        RegCloseKey(hAcc);
    }

    int els[3] = {COLOR_HIGHLIGHT, COLOR_HOTLIGHT, COLOR_MENUHILIGHT};
    COLORREF cols[3] = {
        RGB(hiFill.r, hiFill.g, hiFill.b),
        RGB(hiBorder.r, hiBorder.g, hiBorder.b),
        RGB(hiMenu.r, hiMenu.g, hiMenu.b),
    };
    g_applyingColors.store(true);
    SetSysColors(3, els, cols);

    DWORD_PTR res = 0;
    SendMessageTimeoutW(HWND_BROADCAST, WM_SYSCOLORCHANGE, 0, 0, SMTO_ABORTIFHUNG, 1000, &res);
    SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0, (LPARAM)L"ImmersiveColorSet", SMTO_ABORTIFHUNG, 1000, &res);
    g_applyingColors.store(false);
}

static LRESULT CALLBACK ColorGuardWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_WTSSESSION_CHANGE && wParam == WTS_SESSION_UNLOCK) {
        Sleep(800);
        ApplySelectionAndAccentNative(g_settings.accentColor);
    } else if (msg == WM_POWERBROADCAST && (wParam == PBT_APMRESUMEAUTOMATIC || wParam == PBT_APMRESUMESUSPEND)) {
        Sleep(1200);
        ApplySelectionAndAccentNative(g_settings.accentColor);
    } else if (msg == WM_SYSCOLORCHANGE && !g_applyingColors.load()) {
        Rgb base = {0x88, 0x6C, 0xC4};
        ParseHexColor(g_settings.accentColor, base);
        double h = 0, s = 0, l = 0;
        RgbToHsl(base, h, s, l);
        Rgb hiFill = HslToRgb(h, std::min(s, 0.55), 0.58);
        if (GetSysColor(COLOR_HIGHLIGHT) != RGB(hiFill.r, hiFill.g, hiFill.b)) {
            ApplySelectionAndAccentNative(g_settings.accentColor);
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static DWORD WINAPI ColorGuardThreadProc(LPVOID) {
    // Wait briefly after Explorer starts so Windows finishes its logon theme init, then enforce SetSysColors globally
    Sleep(2500);
    ApplySelectionAndAccentNative(g_settings.accentColor);

    WNDCLASSW wc = {};
    wc.lpfnWndProc = ColorGuardWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"WhAbsoluteColorGuardWnd";
    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(0, wc.lpszClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
    if (!hwnd) return 0;
    g_watcherHwnd.store(hwnd);
    WTSRegisterSessionNotification(hwnd, NOTIFY_FOR_THIS_SESSION);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    WTSUnRegisterSessionNotification(hwnd);
    DestroyWindow(hwnd);
    g_watcherHwnd.store(nullptr);
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    return 0;
}

static void LaunchCompanionEngineIfPresent(const std::wstring& hexColor) {
    if (!IsExplorerProcess()) return;
    wchar_t localAppData[MAX_PATH] = {};
    if (GetEnvironmentVariableW(L"LOCALAPPDATA", localAppData, MAX_PATH) == 0) return;

    const wchar_t* candidates[2] = {
        L"\\AbsoluteColorTheme\\AbsoluteThemeEngine.ps1",
        L"\\LunarIcons\\AbsoluteThemeEngine.ps1",
    };
    std::wstring scriptPath;
    for (int i = 0; i < 2; i++) {
        std::wstring p = std::wstring(localAppData) + candidates[i];
        if (GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES) {
            scriptPath = p;
            break;
        }
    }
    if (scriptPath.empty()) return;

    wchar_t cmd[1024];
    _snwprintf_s(cmd, 1024, _TRUNCATE,
        L"powershell.exe -NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File \"%ls\" -HexColor \"%ls\"",
        scriptPath.c_str(), hexColor.c_str());

    STARTUPINFOW si = {};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi = {};
    if (CreateProcessW(nullptr, cmd, nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
}

static uint64_t Fnv1a64Lower(const wchar_t* s) {
    uint64_t hash = 14695981039346656037ULL;
    while (*s) {
        wchar_t c = towlower(*s++);
        if (c == L'/') c = L'\\';
        hash ^= (uint8_t)(c & 0xFF);
        hash *= 1099511628211ULL;
        hash ^= (uint8_t)((c >> 8) & 0xFF);
        hash *= 1099511628211ULL;
    }
    return hash;
}

static bool TryRedirectUwpPng(LPCWSTR lpFileName, wchar_t* outPath, size_t outCap) {
    if (!g_settings.recolorUwpIcons || !lpFileName || !lpFileName[0]) return false;

    size_t len = wcslen(lpFileName);
    if (len < 16 || len >= 500) return false;

    wchar_t lower[512];
    for (size_t i = 0; i <= len; i++) {
        wchar_t c = towlower(lpFileName[i]);
        lower[i] = (c == L'/') ? L'\\' : c;
    }

    // Redirect Windows Settings PRI bundle (contains 900+ colored sidebar & header icons)
    if (wcsstr(lower, L"\\windows.ui.settingsappthreshold.pri") != nullptr &&
        wcsstr(lower, L"\\uwp_cache\\") == nullptr) {
        _snwprintf_s(outPath, outCap, _TRUNCATE,
            L"%ls\\Windows.UI.SettingsAppThreshold.pri",
            g_settings.uwpCacheDir.c_str());
        if (GetFileAttributesW(outPath) != INVALID_FILE_ATTRIBUTES) {
            return true;
        }
        return false;
    }

    if (lower[len - 4] != L'.' ||
        lower[len - 3] != L'p' ||
        lower[len - 2] != L'n' ||
        lower[len - 1] != L'g') {
        return false;
    }

    const wchar_t* rel = nullptr;
    const wchar_t* m = wcsstr(lower, L"\\windowsapps\\");
    if (m) rel = m + 13;
    else if ((m = wcsstr(lower, L"\\systemapps\\")) != nullptr) rel = m + 12;
    else if ((m = wcsstr(lower, L"\\immersivecontrolpanel\\")) != nullptr) rel = m + 1;
    else return false;

    uint64_t h = Fnv1a64Lower(rel);
    _snwprintf_s(outPath, outCap, _TRUNCATE,
        L"%ls\\uwp_%016llx.png",
        g_settings.uwpCacheDir.c_str(),
        (unsigned long long)h);

    DWORD attr = GetFileAttributesW(outPath);
    return (attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY));
}

static void LoadSettings(bool isSettingsChange) {
    PCWSTR hex = Wh_GetStringSetting(L"accentColor");
    g_settings.accentColor = (hex && hex[0]) ? hex : L"#886CC4";
    Wh_FreeStringSetting(hex);

    PCWSTR cache = Wh_GetStringSetting(L"uwpCacheDir");
    g_settings.uwpCacheDir = (cache && cache[0]) ? cache : L"C:\\ProgramData\\LunarIcons\\uwp_cache";
    Wh_FreeStringSetting(cache);

    g_settings.recolorUwpIcons = Wh_GetIntSetting(L"recolorUwpIcons") != 0;
    g_settings.enforceSelectionColor = Wh_GetIntSetting(L"enforceSelectionColor") != 0;

    UpdateCachedColorsAndBrushes(g_settings.accentColor);
    ApplySelectionAndAccentNative(g_settings.accentColor);
    if (isSettingsChange && g_settings.accentColor != g_lastAppliedColor) {
        g_lastAppliedColor = g_settings.accentColor;
        LaunchCompanionEngineIfPresent(g_settings.accentColor);
    } else if (g_lastAppliedColor.empty()) {
        g_lastAppliedColor = g_settings.accentColor;
    }
}

using CreateFileW_t = decltype(&CreateFileW);
static CreateFileW_t CreateFileW_Original = nullptr;

static HANDLE WINAPI CreateFileW_Hook(
    LPCWSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode,
    LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition,
    DWORD dwFlagsAndAttributes, HANDLE hTemplateFile) {
    if ((dwDesiredAccess & GENERIC_WRITE) == 0 && dwCreationDisposition == OPEN_EXISTING) {
        wchar_t redirected[MAX_PATH];
        if (TryRedirectUwpPng(lpFileName, redirected, MAX_PATH)) {
            return CreateFileW_Original(
                redirected, dwDesiredAccess, dwShareMode,
                lpSecurityAttributes, dwCreationDisposition, dwFlagsAndAttributes, hTemplateFile);
        }
    }
    return CreateFileW_Original(
        lpFileName, dwDesiredAccess, dwShareMode,
        lpSecurityAttributes, dwCreationDisposition, dwFlagsAndAttributes, hTemplateFile);
}

using CreateFile2_t = decltype(&CreateFile2);
static CreateFile2_t CreateFile2_Original = nullptr;

static HANDLE WINAPI CreateFile2_Hook(
    LPCWSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode,
    DWORD dwCreationDisposition, LPCREATEFILE2_EXTENDED_PARAMETERS pCreateExParams) {
    if ((dwDesiredAccess & GENERIC_WRITE) == 0 && dwCreationDisposition == OPEN_EXISTING) {
        wchar_t redirected[MAX_PATH];
        if (TryRedirectUwpPng(lpFileName, redirected, MAX_PATH)) {
            return CreateFile2_Original(
                redirected, dwDesiredAccess, dwShareMode, dwCreationDisposition, pCreateExParams);
        }
    }
    return CreateFile2_Original(
        lpFileName, dwDesiredAccess, dwShareMode, dwCreationDisposition, pCreateExParams);
}

using GetSysColor_t = decltype(&GetSysColor);
static GetSysColor_t GetSysColor_Original = nullptr;

static DWORD WINAPI GetSysColor_Hook(int nIndex) {
    if (g_settings.enforceSelectionColor) {
        if (nIndex == COLOR_HIGHLIGHT) return g_crHighlight.load();
        if (nIndex == COLOR_HOTLIGHT) return g_crHotlight.load();
        if (nIndex == COLOR_MENUHILIGHT) return g_crMenuHilight.load();
    }
    return GetSysColor_Original(nIndex);
}

using GetSysColorBrush_t = decltype(&GetSysColorBrush);
static GetSysColorBrush_t GetSysColorBrush_Original = nullptr;

static HBRUSH WINAPI GetSysColorBrush_Hook(int nIndex) {
    if (g_settings.enforceSelectionColor) {
        if (nIndex == COLOR_HIGHLIGHT && g_brHighlight) return g_brHighlight;
        if (nIndex == COLOR_HOTLIGHT && g_brHotlight) return g_brHotlight;
        if (nIndex == COLOR_MENUHILIGHT && g_brMenuHilight) return g_brMenuHilight;
    }
    return GetSysColorBrush_Original(nIndex);
}

BOOL Wh_ModInit() {
    LoadSettings(false);
    if (IsExplorerProcess()) {
        HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
        if (hUser32) {
            void* pGetSysColor = (void*)GetProcAddress(hUser32, "GetSysColor");
            void* pGetSysColorBrush = (void*)GetProcAddress(hUser32, "GetSysColorBrush");
            if (pGetSysColor) Wh_SetFunctionHook(pGetSysColor, (void*)GetSysColor_Hook, (void**)&GetSysColor_Original);
            if (pGetSysColorBrush) Wh_SetFunctionHook(pGetSysColorBrush, (void*)GetSysColorBrush_Hook, (void**)&GetSysColorBrush_Original);
        }
        if (g_settings.enforceSelectionColor) {
            g_watcherThread = CreateThread(nullptr, 0, ColorGuardThreadProc, nullptr, 0, nullptr);
        }
    }
    HMODULE hKernelBase = GetModuleHandleW(L"kernelbase.dll");
    if (!hKernelBase) return FALSE;
    void* pCreateFileW = (void*)GetProcAddress(hKernelBase, "CreateFileW");
    void* pCreateFile2 = (void*)GetProcAddress(hKernelBase, "CreateFile2");
    if (pCreateFileW) Wh_SetFunctionHook(pCreateFileW, (void*)CreateFileW_Hook, (void**)&CreateFileW_Original);
    if (pCreateFile2) Wh_SetFunctionHook(pCreateFile2, (void*)CreateFile2_Hook, (void**)&CreateFile2_Original);
    Wh_Log(L"absolute-color-theme 1.2.0 initialized (color=%ls)", g_settings.accentColor.c_str());
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings(true);
    Wh_Log(L"absolute-color-theme settings updated (color=%ls)", g_settings.accentColor.c_str());
}

void Wh_ModUninit() {
    HWND hwnd = g_watcherHwnd.load();
    if (hwnd) {
        PostMessageW(hwnd, WM_QUIT, 0, 0);
    }
    if (g_watcherThread) {
        WaitForSingleObject(g_watcherThread, 2000);
        CloseHandle(g_watcherThread);
        g_watcherThread = nullptr;
    }
    if (g_brHighlight) { DeleteObject(g_brHighlight); g_brHighlight = nullptr; }
    if (g_brHotlight) { DeleteObject(g_brHotlight); g_brHotlight = nullptr; }
    if (g_brMenuHilight) { DeleteObject(g_brMenuHilight); g_brMenuHilight = nullptr; }
    Wh_Log(L"absolute-color-theme 1.2.0 uninitialized");
}

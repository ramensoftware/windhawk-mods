// ==WindhawkMod==
// @id              terminal-app-updater
// @name            Terminal App Updater
// @description     Tray icon with numeric badge that scans for winget updates and opens a sleek Windows 11-style panel to update individual, selected, or all apps in your terminal.
// @version         1.0.0
// @author          rockinggreninja-bot
// @github          https://github.com/rockinggreninja-bot
// @include         explorer.exe
// @compilerOptions -ld2d1 -ldwrite -ldwmapi -lshell32 -lole32 -luser32 -lgdi32 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Terminal App Updater

A lightweight system tray utility inside `explorer.exe` that periodically checks
for outdated apps with `winget`, displays a **numeric badge** in the top-right
corner of the tray icon, and opens a modern Windows 11-style flyout panel when
clicked.

## Features
- **Always-in-tray icon** with crisp, dynamically rendered numeric badge (`1`–`99`, or `99+`)
- **Modern Direct2D flyout panel** with Windows 11 rounded corners, automatic light/dark theme, and accent color support
- **Update individually, selected, or all** directly in your preferred terminal (`wt.exe`, `pwsh.exe`, `powershell.exe`, or `cmd.exe`)
- **Right-click an app row** to update as Administrator, copy its package ID, or ignore it
- **Auto-rescan after updating** when the launched terminal window closes
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- scanIntervalHours: 4
  $name: Scan interval (hours)
  $description: How often to automatically check for available updates in the background.
- startupDelaySeconds: 25
  $name: Startup delay (seconds)
  $description: Delay before running the first scan after explorer.exe starts.
- terminal: wt.exe
  $name: Terminal executable
  $description: Preferred terminal used to run updates (falls back to PowerShell if wt.exe is not found).
  $options:
  - wt.exe: Windows Terminal (wt.exe)
  - pwsh.exe: PowerShell 7 (pwsh.exe)
  - powershell.exe: Windows PowerShell (powershell.exe)
  - cmd.exe: Command Prompt (cmd.exe)
- keepTerminalOpen: true
  $name: Keep terminal open after update
  $description: Keep the terminal window open when updates finish so you can review output.
- includeUnknown: false
  $name: Include unknown versions
  $description: Pass --include-unknown to winget upgrade.
- acceptAgreements: true
  $name: Auto-accept package agreements
  $description: Pass --accept-package-agreements to winget upgrade.
- notifyNewUpdates: true
  $name: Notify when new updates are found
  $description: Show a Windows notification when new app updates are detected.
- ignoredIds: ""
  $name: Ignored package IDs
  $description: Comma-separated list of winget package IDs to skip (e.g. Microsoft.Edge,Foo.Bar).
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <dwmapi.h>
#include <d2d1.h>
#include <dwrite.h>
#include <windowsx.h>
#include <wrl/client.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwctype>
#include <mutex>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif
#ifndef DWMWA_SYSTEMBACKDROP_TYPE
#define DWMWA_SYSTEMBACKDROP_TYPE 38
#endif
#ifndef DWMWCP_ROUND
#define DWMWCP_ROUND 2
#endif
#ifndef DWMSBT_TRANSIENTWINDOW
#define DWMSBT_TRANSIENTWINDOW 3
#endif

using Microsoft::WRL::ComPtr;

// ---------------------------------------------------------------------------
// Constants & Messages
// ---------------------------------------------------------------------------

constexpr UINT WM_APP_TRAY_CALLBACK  = WM_APP + 101;
constexpr UINT WM_APP_SCAN_COMPLETE  = WM_APP + 102;
constexpr UINT WM_APP_SCAN_STARTED   = WM_APP + 103;
constexpr UINT WM_APP_UNINIT_CLOSE   = WM_APP + 104;

constexpr UINT TRAY_ICON_ID          = 0x47A1;

constexpr UINT IDM_TRAY_OPEN         = 1001;
constexpr UINT IDM_TRAY_CHECK_NOW    = 1002;
constexpr UINT IDM_TRAY_UPDATE_ALL   = 1003;
constexpr UINT IDM_TRAY_UPDATE_ADMIN = 1004;
constexpr UINT IDM_TRAY_CLEAR_IGNORED = 1005;

constexpr UINT IDM_ROW_UPDATE        = 2001;
constexpr UINT IDM_ROW_UPDATE_ADMIN  = 2002;
constexpr UINT IDM_ROW_COPY_ID       = 2003;
constexpr UINT IDM_ROW_IGNORE        = 2004;

constexpr WCHAR kMsgWindowClass[]    = L"WH_TermAppUpdater_MsgWnd";
constexpr WCHAR kPanelWindowClass[]  = L"WH_TermAppUpdater_PanelWnd";
constexpr WCHAR kSingleMutexName[]   = L"Local\\WH_TermAppUpdater_Mutex_v1";

// Panel layout metrics (in DIPs)
constexpr float kPanelWidth          = 424.0f;
constexpr float kHeaderHeight        = 68.0f;
constexpr float kSelectBarHeight     = 36.0f;
constexpr float kFooterHeight        = 62.0f;
constexpr float kRowHeight           = 64.0f;
constexpr float kListMaxHeight       = 384.0f;
constexpr float kListEmptyHeight     = 196.0f;
constexpr float kPaddingX            = 16.0f;
constexpr float kScrollbarWidth      = 5.0f;
constexpr UINT_PTR kTimerAnimScan    = 1;
constexpr UINT_PTR kTimerTooltip     = 2;
constexpr UINT_PTR kTimerTrayRetry   = 3;

// ---------------------------------------------------------------------------
// Data Types
// ---------------------------------------------------------------------------

struct UpdateItem {
    std::wstring name;
    std::wstring id;
    std::wstring version;
    std::wstring available;
    std::wstring source;
    bool selected = false;
};

struct Settings {
    int scanIntervalHours = 4;
    int startupDelaySeconds = 25;
    std::wstring terminal = L"wt.exe";
    bool keepTerminalOpen = true;
    bool includeUnknown = false;
    bool acceptAgreements = true;
    bool notifyNewUpdates = true;
    std::set<std::wstring> ignoredIds;
};

struct Theme {
    bool isDark = true;
    D2D1_COLOR_F bg;
    D2D1_COLOR_F surface;
    D2D1_COLOR_F surfaceHover;
    D2D1_COLOR_F border;
    D2D1_COLOR_F divider;
    D2D1_COLOR_F textPrimary;
    D2D1_COLOR_F textSecondary;
    D2D1_COLOR_F accent;
    D2D1_COLOR_F accentHover;
    D2D1_COLOR_F accentText;
    D2D1_COLOR_F btnBg;
    D2D1_COLOR_F btnHover;
    D2D1_COLOR_F btnBorder;
    D2D1_COLOR_F disabledText;
    D2D1_COLOR_F scrollThumb;
    D2D1_COLOR_F errorText;
};

struct HitZone {
    enum Type {
        None,
        RefreshBtn,
        AdminBtn,
        SelectAll,
        RowBody,
        RowCheckbox,
        RowUpdateBtn,
        UpdateSelectedBtn,
        UpdateAllBtn,
        EmptyCheckBtn,
        Scrollbar
    };
    Type type = None;
    int index = -1;
};

// ---------------------------------------------------------------------------
// Global State
// ---------------------------------------------------------------------------

static HANDLE g_singleMutex = nullptr;
static bool g_isOwner = false;

static HINSTANCE g_hInstance = nullptr;
static HANDLE g_uiThread = nullptr;
static HANDLE g_scanThread = nullptr;
static HANDLE g_stopEvent = nullptr;
static HANDLE g_scanNowEvent = nullptr;
static std::atomic<DWORD> g_uiThreadId{0};

static HWND g_msgHwnd = nullptr;
static HWND g_panelHwnd = nullptr;
static HICON g_currentTrayIcon = nullptr;
static bool g_trayIconAdded = false;
static UINT g_wmTaskbarCreated = 0;

static std::mutex g_stateMutex;
static Settings g_settings;
static std::vector<UpdateItem> g_updates;
static std::set<std::wstring> g_sessionIgnored;
static std::set<std::wstring> g_notifiedKeys;
static std::wstring g_lastError;
static bool g_isScanning = false;
static bool g_hasScannedOnce = false;
static ULONGLONG g_lastScanTick = 0;
static HANDLE g_activeScanProcess = nullptr;

// Direct2D resources (UI thread only)
static ComPtr<ID2D1Factory> g_d2dFactory;
static ComPtr<IDWriteFactory> g_dwriteFactory;
static ComPtr<ID2D1HwndRenderTarget> g_rt;
static ComPtr<ID2D1SolidColorBrush> g_brush;
static ComPtr<IDWriteTextFormat> g_fmtTitle;
static ComPtr<IDWriteTextFormat> g_fmtSubtitle;
static ComPtr<IDWriteTextFormat> g_fmtRowName;
static ComPtr<IDWriteTextFormat> g_fmtRowMeta;
static ComPtr<IDWriteTextFormat> g_fmtButton;
static ComPtr<IDWriteTextFormat> g_fmtButtonBold;
static ComPtr<IDWriteTextFormat> g_fmtIcon;
static ComPtr<IDWriteTextFormat> g_fmtCenter;

// Panel interaction state (UI thread only)
static Theme g_theme;
static float g_dpiScale = 1.0f;
static float g_scrollOffset = 0.0f;
static float g_maxScroll = 0.0f;
static HitZone g_hover;
static bool g_contextMenuOpen = false;
static bool g_draggingScrollbar = false;
static float g_dragStartY = 0.0f;
static float g_dragStartScroll = 0.0f;
static float g_scanAnimPhase = 0.0f;
static bool g_tooltipVisible = false;
static HitZone g_tooltipZone;
static std::vector<UpdateItem> g_uiItems;
static bool g_uiScanning = false;
static bool g_uiHasScannedOnce = false;
static std::wstring g_uiError;
static ULONGLONG g_uiLastScanTick = 0;

// ---------------------------------------------------------------------------
// String & Helper Utilities
// ---------------------------------------------------------------------------

static std::wstring ToLower(std::wstring s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](wchar_t c) { return static_cast<wchar_t>(std::towlower(c)); });
    return s;
}

static std::wstring Trim(const std::wstring& s) {
    size_t start = 0;
    while (start < s.size() && std::iswspace(s[start])) start++;
    size_t end = s.size();
    while (end > start && std::iswspace(s[end - 1])) end--;
    return s.substr(start, end - start);
}

static std::wstring Utf8ToWide(const std::string& input) {
    if (input.empty()) return {};
    int needed = MultiByteToWideChar(CP_UTF8, 0, input.data(), (int)input.size(), nullptr, 0);
    if (needed <= 0) {
        needed = MultiByteToWideChar(CP_ACP, 0, input.data(), (int)input.size(), nullptr, 0);
        if (needed <= 0) return {};
        std::wstring out(needed, L'\0');
        MultiByteToWideChar(CP_ACP, 0, input.data(), (int)input.size(), out.data(), needed);
        return out;
    }
    std::wstring out(needed, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, input.data(), (int)input.size(), out.data(), needed);
    return out;
}

static std::wstring EscapePowerShellSingleQuoted(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size() + 4);
    for (wchar_t c : s) {
        if (c == L'\'') out += L"''";
        else out += c;
    }
    return out;
}

static std::set<std::wstring> ParseCommaList(const std::wstring& raw) {
    std::set<std::wstring> result;
    std::wstringstream ss(raw);
    std::wstring token;
    while (std::getline(ss, token, L',')) {
        token = ToLower(Trim(token));
        if (!token.empty()) {
            result.insert(token);
        }
    }
    return result;
}

static std::wstring ReadSettingString(PCWSTR name, PCWSTR fallback) {
    PCWSTR val = Wh_GetStringSetting(name);
    std::wstring out = (val && val[0]) ? val : fallback;
    if (val) Wh_FreeStringSetting(val);
    return out;
}

static std::wstring GetIgnoredFilePath() {
    wchar_t localAppData[MAX_PATH]{};
    if (GetEnvironmentVariableW(L"LOCALAPPDATA", localAppData, MAX_PATH) == 0) return {};
    std::wstring dir = std::wstring(localAppData) + L"\\WindhawkTerminalAppUpdater";
    CreateDirectoryW(dir.c_str(), nullptr);
    return dir + L"\\ignored.txt";
}

static void LoadPersistentIgnored() {
    std::wstring path = GetIgnoredFilePath();
    if (path.empty()) return;
    HANDLE hFile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return;

    DWORD size = GetFileSize(hFile, nullptr);
    std::string raw;
    if (size > 0 && size < 1024 * 1024) {
        raw.resize(size);
        DWORD read = 0;
        if (!ReadFile(hFile, raw.data(), size, &read, nullptr)) raw.clear();
        else raw.resize(read);
    }
    CloseHandle(hFile);

    std::wstring wide = Utf8ToWide(raw);
    std::wstringstream ss(wide);
    std::wstring line;
    std::lock_guard<std::mutex> lock(g_stateMutex);
    while (std::getline(ss, line)) {
        line = ToLower(Trim(line));
        if (!line.empty()) g_sessionIgnored.insert(line);
    }
}

static void SavePersistentIgnoredLocked() {
    std::wstring path = GetIgnoredFilePath();
    if (path.empty()) return;

    std::wstring content;
    for (const auto& id : g_sessionIgnored) {
        content += id + L"\r\n";
    }
    std::string bytes;
    if (!content.empty()) {
        int needed = WideCharToMultiByte(CP_UTF8, 0, content.data(), (int)content.size(),
                                         nullptr, 0, nullptr, nullptr);
        if (needed > 0) {
            bytes.resize(needed);
            WideCharToMultiByte(CP_UTF8, 0, content.data(), (int)content.size(),
                                bytes.data(), needed, nullptr, nullptr);
        }
    }

    HANDLE hFile = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                               CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return;
    if (!bytes.empty()) {
        DWORD written = 0;
        WriteFile(hFile, bytes.data(), (DWORD)bytes.size(), &written, nullptr);
    }
    CloseHandle(hFile);
}

static void LoadSettings() {
    Settings s;
    s.scanIntervalHours = std::clamp(Wh_GetIntSetting(L"scanIntervalHours"), 1, 168);
    s.startupDelaySeconds = std::clamp(Wh_GetIntSetting(L"startupDelaySeconds"), 0, 600);
    s.terminal = ReadSettingString(L"terminal", L"wt.exe");
    s.keepTerminalOpen = Wh_GetIntSetting(L"keepTerminalOpen") != 0;
    s.includeUnknown = Wh_GetIntSetting(L"includeUnknown") != 0;
    s.acceptAgreements = Wh_GetIntSetting(L"acceptAgreements") != 0;
    s.notifyNewUpdates = Wh_GetIntSetting(L"notifyNewUpdates") != 0;

    PCWSTR ignored = Wh_GetStringSetting(L"ignoredIds");
    if (ignored) {
        s.ignoredIds = ParseCommaList(ignored);
        Wh_FreeStringSetting(ignored);
    }

    std::lock_guard<std::mutex> lock(g_stateMutex);
    g_settings = std::move(s);
}

static bool IsLightTheme() {
    DWORD value = 0;
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &size) == ERROR_SUCCESS) {
        return value != 0;
    }
    return false;
}

static D2D1_COLOR_F GetWindowsAccentColor() {
    DWORD abgr = 0;
    DWORD size = sizeof(abgr);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\DWM",
                     L"AccentColor", RRF_RT_REG_DWORD, nullptr, &abgr, &size) == ERROR_SUCCESS) {
        float r = ((abgr >> 0) & 0xFF) / 255.0f;
        float g = ((abgr >> 8) & 0xFF) / 255.0f;
        float b = ((abgr >> 16) & 0xFF) / 255.0f;
        return D2D1::ColorF(r, g, b, 1.0f);
    }
    return D2D1::ColorF(0.0f, 0.47f, 0.83f, 1.0f);
}

static D2D1_COLOR_F Lighten(D2D1_COLOR_F c, float amount) {
    return D2D1::ColorF(
        std::clamp(c.r + amount, 0.0f, 1.0f),
        std::clamp(c.g + amount, 0.0f, 1.0f),
        std::clamp(c.b + amount, 0.0f, 1.0f),
        c.a
    );
}

static Theme BuildTheme() {
    Theme t;
    t.isDark = !IsLightTheme();
    D2D1_COLOR_F accent = GetWindowsAccentColor();
    t.accent = accent;
    t.accentHover = t.isDark ? Lighten(accent, 0.08f) : Lighten(accent, -0.07f);
    t.accentText = D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f);

    if (t.isDark) {
        t.bg            = D2D1::ColorF(0.125f, 0.125f, 0.125f, 0.96f);
        t.surface       = D2D1::ColorF(0.17f,  0.17f,  0.17f,  0.85f);
        t.surfaceHover  = D2D1::ColorF(1.0f,   1.0f,   1.0f,   0.07f);
        t.border        = D2D1::ColorF(1.0f,   1.0f,   1.0f,   0.14f);
        t.divider       = D2D1::ColorF(1.0f,   1.0f,   1.0f,   0.08f);
        t.textPrimary   = D2D1::ColorF(0.97f,  0.97f,  0.97f,  1.0f);
        t.textSecondary = D2D1::ColorF(0.68f,  0.68f,  0.68f,  1.0f);
        t.btnBg         = D2D1::ColorF(1.0f,   1.0f,   1.0f,   0.08f);
        t.btnHover      = D2D1::ColorF(1.0f,   1.0f,   1.0f,   0.14f);
        t.btnBorder     = D2D1::ColorF(1.0f,   1.0f,   1.0f,   0.12f);
        t.disabledText  = D2D1::ColorF(0.45f,  0.45f,  0.45f,  1.0f);
        t.scrollThumb   = D2D1::ColorF(1.0f,   1.0f,   1.0f,   0.26f);
        t.errorText     = D2D1::ColorF(1.0f,   0.45f,  0.45f,  1.0f);
    } else {
        t.bg            = D2D1::ColorF(0.97f,  0.97f,  0.97f,  0.97f);
        t.surface       = D2D1::ColorF(1.0f,   1.0f,   1.0f,   0.90f);
        t.surfaceHover  = D2D1::ColorF(0.0f,   0.0f,   0.0f,   0.04f);
        t.border        = D2D1::ColorF(0.0f,   0.0f,   0.0f,   0.12f);
        t.divider       = D2D1::ColorF(0.0f,   0.0f,   0.0f,   0.07f);
        t.textPrimary   = D2D1::ColorF(0.10f,  0.10f,  0.10f,  1.0f);
        t.textSecondary = D2D1::ColorF(0.38f,  0.38f,  0.38f,  1.0f);
        t.btnBg         = D2D1::ColorF(1.0f,   1.0f,   1.0f,   0.90f);
        t.btnHover      = D2D1::ColorF(0.0f,   0.0f,   0.0f,   0.06f);
        t.btnBorder     = D2D1::ColorF(0.0f,   0.0f,   0.0f,   0.14f);
        t.disabledText  = D2D1::ColorF(0.62f,  0.62f,  0.62f,  1.0f);
        t.scrollThumb   = D2D1::ColorF(0.0f,   0.0f,   0.0f,   0.25f);
        t.errorText     = D2D1::ColorF(0.76f,  0.15f,  0.15f,  1.0f);
    }
    return t;
}

static std::wstring FormatElapsed(ULONGLONG lastTick) {
    if (lastTick == 0) return L"Not checked yet";
    ULONGLONG secs = (GetTickCount64() - lastTick) / 1000;
    if (secs < 10) return L"Just now";
    if (secs < 60) return std::to_wstring(secs) + L"s ago";
    ULONGLONG mins = secs / 60;
    if (mins < 60) return std::to_wstring(mins) + L"m ago";
    ULONGLONG hrs = mins / 60;
    return std::to_wstring(hrs) + L"h ago";
}

// ---------------------------------------------------------------------------
// Dynamic High-DPI Tray Icon Generator (with Numeric Badge on Icon Head)
// ---------------------------------------------------------------------------

static inline void BlendPixel(uint32_t* px, int w, int h, int x, int y,
                              float r, float g, float b, float a) {
    if (x < 0 || y < 0 || x >= w || y >= h || a <= 0.001f) return;
    uint32_t dst = px[y * w + x];
    float da = ((dst >> 24) & 0xFF) / 255.0f;
    float dr = ((dst >> 16) & 0xFF) / 255.0f;
    float dg = ((dst >> 8) & 0xFF) / 255.0f;
    float db = ((dst >> 0) & 0xFF) / 255.0f;

    float outA = a + da * (1.0f - a);
    float outR = r * a + dr * (1.0f - a);
    float outG = g * a + dg * (1.0f - a);
    float outB = b * a + db * (1.0f - a);

    uint8_t A = (uint8_t)std::clamp(outA * 255.0f, 0.0f, 255.0f);
    uint8_t R = (uint8_t)std::clamp(outR * 255.0f, 0.0f, 255.0f);
    uint8_t G = (uint8_t)std::clamp(outG * 255.0f, 0.0f, 255.0f);
    uint8_t B = (uint8_t)std::clamp(outB * 255.0f, 0.0f, 255.0f);
    px[y * w + x] = ((uint32_t)A << 24) | ((uint32_t)R << 16) | ((uint32_t)G << 8) | B;
}

static float SdfRoundedBox(float px, float py, float cx, float cy, float hx, float hy, float r) {
    float dx = fabsf(px - cx) - (hx - r);
    float dy = fabsf(py - cy) - (hy - r);
    float ox = std::max(dx, 0.0f);
    float oy = std::max(dy, 0.0f);
    return sqrtf(ox * ox + oy * oy) + std::min(std::max(dx, dy), 0.0f) - r;
}

static float SdfSegment(float px, float py, float ax, float ay, float bx, float by) {
    float pax = px - ax, pay = py - ay;
    float bax = bx - ax, bay = by - ay;
    float h = std::clamp((pax * bax + pay * bay) / (bax * bax + bay * bay + 1e-6f), 0.0f, 1.0f);
    float dx = pax - bax * h;
    float dy = pay - bay * h;
    return sqrtf(dx * dx + dy * dy);
}

static HICON CreateBadgeTrayIcon(int count) {
    const int size = std::max(32, GetSystemMetrics(SM_CXICON));
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size; // top-down
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HDC screenDc = GetDC(nullptr);
    HBITMAP colorBmp = CreateDIBSection(screenDc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HBITMAP maskBmp = CreateBitmap(size, size, 1, 1, nullptr);
    ReleaseDC(nullptr, screenDc);

    if (!colorBmp || !maskBmp || !bits) {
        if (colorBmp) DeleteObject(colorBmp);
        if (maskBmp) DeleteObject(maskBmp);
        return nullptr;
    }

    uint32_t* px = static_cast<uint32_t*>(bits);
    memset(px, 0, (size_t)size * (size_t)size * 4);

    // Draw base icon: crisp rounded package/update square with downward arrow
    bool darkTaskbar = !IsLightTheme();
    float baseR = darkTaskbar ? 0.94f : 0.16f;
    float baseG = darkTaskbar ? 0.94f : 0.16f;
    float baseB = darkTaskbar ? 0.94f : 0.18f;
    if (count == 0) {
        baseR = darkTaskbar ? 0.72f : 0.34f;
        baseG = darkTaskbar ? 0.72f : 0.34f;
        baseB = darkTaskbar ? 0.75f : 0.37f;
    }

    float s = (float)size;
    float boxCx = s * 0.44f;
    float boxCy = s * 0.56f;
    float boxH  = s * 0.31f;
    float boxR  = s * 0.08f;
    float stroke = std::max(1.8f, s * 0.075f);

    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            float fx = x + 0.5f;
            float fy = y + 0.5f;

            // Rounded box outline
            float dBox = fabsf(SdfRoundedBox(fx, fy, boxCx, boxCy, boxH, boxH, boxR)) - stroke * 0.48f;
            if (dBox < 1.0f) {
                float a = std::clamp(0.5f - dBox, 0.0f, 1.0f);
                BlendPixel(px, size, size, x, y, baseR, baseG, baseB, a);
            }

            // Downward arrow stem
            float arrowTop = boxCy - boxH * 0.48f;
            float arrowTip = boxCy + boxH * 0.48f;
            float dStem = SdfSegment(fx, fy, boxCx, arrowTop, boxCx, arrowTip - stroke * 0.2f) - stroke * 0.46f;
            // Arrow head chevrons
            float headW = boxH * 0.44f;
            float headY = arrowTip - boxH * 0.40f;
            float dLeft = SdfSegment(fx, fy, boxCx - headW, headY, boxCx, arrowTip) - stroke * 0.46f;
            float dRight = SdfSegment(fx, fy, boxCx + headW, headY, boxCx, arrowTip) - stroke * 0.46f;
            float dArrow = std::min({dStem, dLeft, dRight});
            if (dArrow < 1.0f) {
                float a = std::clamp(0.5f - dArrow, 0.0f, 1.0f);
                BlendPixel(px, size, size, x, y, baseR, baseG, baseB, a);
            }
        }
    }

    // Draw numeric badge in the top-right head if count > 0
    if (count > 0) {
        std::wstring text = count > 99 ? L"99+" : std::to_wstring(count);
        bool wide = text.size() >= 2;
        bool veryWide = text.size() >= 3;

        float badgeCy = s * 0.27f;
        float badgeHy = s * 0.245f;
        float badgeHx = veryWide ? s * 0.34f : (wide ? s * 0.285f : s * 0.245f);
        float badgeCx = s - badgeHx - s * 0.02f;

        // Clear small halo so badge pops sharply over icon box
        float haloExpand = s * 0.055f;
        for (int y = 0; y < size; y++) {
            for (int x = 0; x < size; x++) {
                float dHalo = SdfRoundedBox(x + 0.5f, y + 0.5f, badgeCx, badgeCy,
                                            badgeHx + haloExpand, badgeHy + haloExpand, badgeHy + haloExpand);
                if (dHalo < 0.8f) {
                    float clearA = std::clamp(0.5f - dHalo, 0.0f, 1.0f);
                    float keep = 1.0f - clearA;
                    uint32_t dst = px[y * size + x];
                    uint8_t A = (uint8_t)(((dst >> 24) & 0xFF) * keep);
                    uint8_t R = (uint8_t)(((dst >> 16) & 0xFF) * keep);
                    uint8_t G = (uint8_t)(((dst >> 8) & 0xFF) * keep);
                    uint8_t B = (uint8_t)(((dst >> 0) & 0xFF) * keep);
                    px[y * size + x] = ((uint32_t)A << 24) | ((uint32_t)R << 16) | ((uint32_t)G << 8) | B;
                }
            }
        }

        // Badge pill fill (vibrant coral-red for high visibility)
        const float br = 0.91f, bg = 0.22f, bb = 0.22f;
        for (int y = 0; y < size; y++) {
            for (int x = 0; x < size; x++) {
                float d = SdfRoundedBox(x + 0.5f, y + 0.5f, badgeCx, badgeCy, badgeHx, badgeHy, badgeHy);
                if (d < 1.0f) {
                    float a = std::clamp(0.5f - d, 0.0f, 1.0f);
                    BlendPixel(px, size, size, x, y, br, bg, bb, a);
                }
            }
        }

        // Render crisp white text via scratch monochrome DIB mask
        void* txtBits = nullptr;
        HDC memDc = CreateCompatibleDC(nullptr);
        HBITMAP txtBmp = CreateDIBSection(memDc, &bi, DIB_RGB_COLORS, &txtBits, nullptr, 0);
        if (memDc && txtBmp && txtBits) {
            HGDIOBJ oldBmp = SelectObject(memDc, txtBmp);
            memset(txtBits, 0, (size_t)size * (size_t)size * 4);

            int fontPx = (int)std::round(s * (veryWide ? 0.30f : (wide ? 0.35f : 0.40f)));
            HFONT font = CreateFontW(-fontPx, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                                     DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                     ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
            HGDIOBJ oldFont = SelectObject(memDc, font);
            SetBkMode(memDc, TRANSPARENT);
            SetTextColor(memDc, RGB(255, 255, 255));

            RECT rc;
            rc.left = (LONG)std::floor(badgeCx - badgeHx);
            rc.right = (LONG)std::ceil(badgeCx + badgeHx);
            rc.top = (LONG)std::floor(badgeCy - badgeHy - 1);
            rc.bottom = (LONG)std::ceil(badgeCy + badgeHy);
            DrawTextW(memDc, text.c_str(), (int)text.size(), &rc,
                      DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOCLIP);

            GdiFlush();
            uint32_t* tpx = static_cast<uint32_t*>(txtBits);
            for (int y = 0; y < size; y++) {
                for (int x = 0; x < size; x++) {
                    uint32_t c = tpx[y * size + x];
                    float cov = ((c >> 16) & 0xFF) / 255.0f; // white on black
                    if (cov > 0.02f) {
                        BlendPixel(px, size, size, x, y, 1.0f, 1.0f, 1.0f, cov);
                    }
                }
            }

            SelectObject(memDc, oldFont);
            SelectObject(memDc, oldBmp);
            DeleteObject(font);
        }
        if (txtBmp) DeleteObject(txtBmp);
        if (memDc) DeleteDC(memDc);
    }

    ICONINFO ii{};
    ii.fIcon = TRUE;
    ii.hbmMask = maskBmp;
    ii.hbmColor = colorBmp;
    HICON icon = CreateIconIndirect(&ii);

    DeleteObject(colorBmp);
    DeleteObject(maskBmp);
    return icon;
}

static void UpdateTrayIcon() {
    if (!g_msgHwnd) return;

    int count = 0;
    bool scanning = false;
    std::wstring preview;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        count = (int)g_updates.size();
        scanning = g_isScanning;
        for (int i = 0; i < std::min(count, 3); i++) {
            if (!preview.empty()) preview += L", ";
            preview += g_updates[i].name;
        }
    }

    HICON newIcon = CreateBadgeTrayIcon(count);
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_msgHwnd;
    nid.uID = TRAY_ICON_ID;
    nid.uFlags = NIF_MESSAGE | NIF_TIP | (newIcon ? NIF_ICON : 0);
    nid.uCallbackMessage = WM_APP_TRAY_CALLBACK;
    nid.hIcon = newIcon ? newIcon : g_currentTrayIcon;

    std::wstring tip;
    if (scanning) {
        tip = L"Scanning for app updates...";
    } else if (count == 0) {
        tip = L"All apps up to date";
    } else {
        tip = std::to_wstring(count) + (count == 1 ? L" update available" : L" updates available");
        if (!preview.empty()) {
            tip += L"\n" + preview;
            if (count > 3) tip += L", ...";
        }
    }
    wcsncpy_s(nid.szTip, tip.c_str(), _TRUNCATE);

    bool addedNow = false;
    if (!g_trayIconAdded) {
        addedNow = (Shell_NotifyIconW(NIM_ADD, &nid) != FALSE);
        g_trayIconAdded = addedNow;
        if (!addedNow) {
            SetTimer(g_msgHwnd, kTimerTrayRetry, 2000, nullptr);
        } else {
            KillTimer(g_msgHwnd, kTimerTrayRetry);
        }
    } else {
        if (!Shell_NotifyIconW(NIM_MODIFY, &nid)) {
            // Taskbar may have restarted; try re-adding cleanly
            g_trayIconAdded = false;
            addedNow = (Shell_NotifyIconW(NIM_ADD, &nid) != FALSE);
            g_trayIconAdded = addedNow;
            if (!addedNow) {
                SetTimer(g_msgHwnd, kTimerTrayRetry, 2000, nullptr);
            }
        }
    }

    if (newIcon) {
        if (g_currentTrayIcon) DestroyIcon(g_currentTrayIcon);
        g_currentTrayIcon = newIcon;
    }
}

static void RemoveTrayIcon() {
    if (g_msgHwnd && g_trayIconAdded) {
        NOTIFYICONDATAW nid{};
        nid.cbSize = sizeof(nid);
        nid.hWnd = g_msgHwnd;
        nid.uID = TRAY_ICON_ID;
        Shell_NotifyIconW(NIM_DELETE, &nid);
        g_trayIconAdded = false;
    }
    if (g_currentTrayIcon) {
        DestroyIcon(g_currentTrayIcon);
        g_currentTrayIcon = nullptr;
    }
}

// ---------------------------------------------------------------------------
// Winget Output Parsing & Background Scanner
// ---------------------------------------------------------------------------

static std::wstring ResolveWingetPath() {
    wchar_t localAppData[MAX_PATH]{};
    if (GetEnvironmentVariableW(L"LOCALAPPDATA", localAppData, MAX_PATH) > 0) {
        std::wstring candidate = std::wstring(localAppData) + L"\\Microsoft\\WindowsApps\\winget.exe";
        DWORD attr = GetFileAttributesW(candidate.c_str());
        if (attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY)) {
            return candidate;
        }
    }
    wchar_t found[MAX_PATH]{};
    if (SearchPathW(nullptr, L"winget.exe", nullptr, MAX_PATH, found, nullptr) > 0) {
        return found;
    }
    return L"winget.exe";
}

static std::vector<UpdateItem> ParseWingetUpgradeOutput(
    const std::string& rawUtf8,
    const std::set<std::wstring>& ignoredConfig,
    const std::set<std::wstring>& ignoredSession) {

    std::vector<UpdateItem> results;
    std::wstring wide = Utf8ToWide(rawUtf8);

    // Split on \n, strip trailing \r (Windows CRLF), and discard spinner frames before inner \r
    std::vector<std::wstring> lines;
    for (size_t at = 0; at < wide.size();) {
        size_t end = wide.find(L'\n', at);
        if (end == std::wstring::npos) end = wide.size();
        std::wstring line = wide.substr(at, end - at);
        while (!line.empty() && line.back() == L'\r') {
            line.pop_back();
        }
        size_t innerCr = line.rfind(L'\r');
        if (innerCr != std::wstring::npos) {
            line = line.substr(innerCr + 1);
        }
        lines.push_back(std::move(line));
        at = end + 1;
    }

    // Find the dashed separator line (e.g. "--------------------------------------")
    int sepIdx = -1;
    for (size_t i = 0; i < lines.size(); i++) {
        std::wstring t = Trim(lines[i]);
        if (t.size() >= 20) {
            size_t dashes = std::count(t.begin(), t.end(), L'-');
            if (dashes >= t.size() * 9 / 10) {
                sepIdx = (int)i;
                break;
            }
        }
    }
    if (sepIdx < 1) return results;

    // Locate column start offsets from the header line directly above the separator
    const std::wstring& header = lines[sepIdx - 1];
    std::vector<std::pair<size_t, size_t>> cols;
    size_t pos = 0;
    while (pos < header.size()) {
        while (pos < header.size() && std::iswspace(header[pos])) pos++;
        if (pos >= header.size()) break;
        size_t start = pos;
        while (pos < header.size() && !std::iswspace(header[pos])) pos++;
        cols.emplace_back(start, pos);
    }

    // Need at least Name, Id, Version, Available
    if (cols.size() < 4) return results;

    auto extractCol = [](const std::wstring& line, size_t start, size_t nextStart) -> std::wstring {
        if (start >= line.size()) return {};
        size_t len = (nextStart == std::wstring::npos || nextStart > line.size())
                         ? (line.size() - start)
                         : (nextStart - start);
        return Trim(line.substr(start, len));
    };

    for (size_t i = (size_t)sepIdx + 1; i < lines.size(); i++) {
        std::wstring trimmed = Trim(lines[i]);
        if (trimmed.empty()) continue;

        // Footer messages like "5 upgrades available." don't have a column-aligned ID
        if (lines[i].size() <= cols[1].first) continue;

        std::wstring name = extractCol(lines[i], cols[0].first, cols[1].first);
        std::wstring id   = extractCol(lines[i], cols[1].first, cols[2].first);
        std::wstring ver  = extractCol(lines[i], cols[2].first, cols[3].first);
        std::wstring avail = extractCol(
            lines[i], cols[3].first, cols.size() >= 5 ? cols[4].first : std::wstring::npos);
        std::wstring src = cols.size() >= 5
                               ? extractCol(lines[i], cols[4].first, std::wstring::npos)
                               : L"winget";

        // Skip malformed rows or footer prose
        if (id.empty() || avail.empty() || id.find(L' ') != std::wstring::npos) continue;
        if (name.empty()) name = id;
        if (src.empty()) src = L"winget";

        std::wstring idLower = ToLower(id);
        if (ignoredConfig.count(idLower) || ignoredSession.count(idLower)) continue;

        UpdateItem item;
        item.name = name;
        item.id = id;
        item.version = ver;
        item.available = avail;
        item.source = src;
        results.push_back(std::move(item));
    }

    return results;
}

static bool RunWingetScan() {
    Settings s;
    std::set<std::wstring> ignoredSession;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_isScanning) return false;
        g_isScanning = true;
        s = g_settings;
        ignoredSession = g_sessionIgnored;
    }

    if (g_msgHwnd) PostMessageW(g_msgHwnd, WM_APP_SCAN_STARTED, 0, 0);

    std::wstring wingetPath = ResolveWingetPath();
    std::wstring cmd = L"\"" + wingetPath + L"\" upgrade --accept-source-agreements --disable-interactivity";
    if (s.includeUnknown) cmd += L" --include-unknown";

    SECURITY_ATTRIBUTES sa{};
    sa.nLength = sizeof(sa);
    sa.bInheritHandle = TRUE;

    HANDLE readPipe = nullptr;
    HANDLE writePipe = nullptr;
    if (!CreatePipe(&readPipe, &writePipe, &sa, 0)) {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_isScanning = false;
        g_hasScannedOnce = true;
        g_lastError = L"Failed to create stdout pipe.";
        if (g_msgHwnd) PostMessageW(g_msgHwnd, WM_APP_SCAN_COMPLETE, 0, 0);
        return false;
    }
    SetHandleInformation(readPipe, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    si.hStdOutput = writePipe;
    si.hStdError = writePipe;
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);

    PROCESS_INFORMATION pi{};
    std::vector<wchar_t> cmdBuf(cmd.begin(), cmd.end());
    cmdBuf.push_back(L'\0');

    BOOL ok = CreateProcessW(nullptr, cmdBuf.data(), nullptr, nullptr, TRUE,
                             CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi);
    CloseHandle(writePipe);

    if (!ok) {
        CloseHandle(readPipe);
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_isScanning = false;
        g_hasScannedOnce = true;
        g_lastError = L"winget not found or failed to launch.";
        if (g_msgHwnd) PostMessageW(g_msgHwnd, WM_APP_SCAN_COMPLETE, 0, 0);
        return false;
    }

    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_activeScanProcess = pi.hProcess;
    }

    std::string output;
    char buffer[4096];
    DWORD bytesRead = 0;
    while (ReadFile(readPipe, buffer, sizeof(buffer), &bytesRead, nullptr) && bytesRead > 0) {
        output.append(buffer, bytesRead);
        if (WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) {
            break;
        }
    }
    CloseHandle(readPipe);

    WaitForSingleObject(pi.hProcess, 2000);
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_activeScanProcess = nullptr;
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);

    if (WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_isScanning = false;
        return false;
    }

    auto parsed = ParseWingetUpgradeOutput(output, s.ignoredIds, ignoredSession);

    bool hasNewUpdates = false;
    std::wstring newTitle;
    std::wstring newBody;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        // Preserve checkboxes for items that are still listed
        std::set<std::wstring> prevSelected;
        for (const auto& item : g_updates) {
            if (item.selected) prevSelected.insert(ToLower(item.id));
        }
        std::vector<std::wstring> newlyFound;
        std::set<std::wstring> currentKeys;
        for (auto& item : parsed) {
            std::wstring key = ToLower(item.id) + L"@" + item.available;
            currentKeys.insert(key);
            item.selected = prevSelected.count(ToLower(item.id)) > 0;
            if (s.notifyNewUpdates && g_notifiedKeys.count(key) == 0) {
                newlyFound.push_back(item.name);
            }
        }
        g_notifiedKeys = std::move(currentKeys);
        if (!newlyFound.empty()) {
            hasNewUpdates = true;
            newTitle = (newlyFound.size() == 1)
                           ? L"1 app update available"
                           : (std::to_wstring(newlyFound.size()) + L" app updates available");
            for (size_t i = 0; i < std::min<size_t>(newlyFound.size(), 3); i++) {
                if (!newBody.empty()) newBody += L", ";
                newBody += newlyFound[i];
            }
            if (newlyFound.size() > 3) newBody += L", ...";
            newBody += L"\nClick the tray icon to review and install.";
        }
        g_updates = std::move(parsed);
        g_isScanning = false;
        g_hasScannedOnce = true;
        g_lastScanTick = GetTickCount64();
        g_lastError.clear();
    }

    if (g_msgHwnd) PostMessageW(g_msgHwnd, WM_APP_SCAN_COMPLETE, 0, 0);
    if (hasNewUpdates && g_msgHwnd && g_trayIconAdded) {
        NOTIFYICONDATAW b{};
        b.cbSize = sizeof(b);
        b.hWnd = g_msgHwnd;
        b.uID = TRAY_ICON_ID;
        b.uFlags = NIF_INFO;
        b.dwInfoFlags = NIIF_INFO;
        wcsncpy_s(b.szInfoTitle, newTitle.c_str(), _TRUNCATE);
        wcsncpy_s(b.szInfo, newBody.c_str(), _TRUNCATE);
        Shell_NotifyIconW(NIM_MODIFY, &b);
    }
    return true;
}

static DWORD WINAPI ScanThreadProc(LPVOID) {
    DWORD startupMs = 0;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        startupMs = (DWORD)g_settings.startupDelaySeconds * 1000;
    }

    HANDLE handles[2] = {g_stopEvent, g_scanNowEvent};
    if (startupMs > 0) {
        DWORD w = WaitForMultipleObjects(2, handles, FALSE, startupMs);
        if (w == WAIT_OBJECT_0) return 0;
    }

    while (true) {
        RunWingetScan();

        DWORD intervalMs = 4 * 3600 * 1000;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            intervalMs = (DWORD)g_settings.scanIntervalHours * 3600 * 1000;
        }

        DWORD w = WaitForMultipleObjects(2, handles, FALSE, intervalMs);
        if (w == WAIT_OBJECT_0) break;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Terminal Launcher & Auto-Rescan Watcher
// ---------------------------------------------------------------------------

static bool ExecutableExistsOnPath(const std::wstring& exe) {
    wchar_t found[MAX_PATH];
    return SearchPathW(nullptr, exe.c_str(), nullptr, MAX_PATH, found, nullptr) > 0;
}

static DWORD WINAPI WaitTerminalWatcherProc(LPVOID param) {
    HANDLE proc = static_cast<HANDLE>(param);
    if (proc) {
        HANDLE waitHandles[2] = {g_stopEvent, proc};
        DWORD res = WaitForMultipleObjects(2, waitHandles, FALSE, INFINITE);
        CloseHandle(proc);
        if (res == WAIT_OBJECT_0 + 1 && g_scanNowEvent) {
            SetEvent(g_scanNowEvent);
        }
    }
    return 0;
}

static std::string WideToUtf8(const std::wstring& input) {
    if (input.empty()) return {};
    int needed = WideCharToMultiByte(CP_UTF8, 0, input.data(), (int)input.size(), nullptr, 0, nullptr, nullptr);
    if (needed <= 0) return {};
    std::string out(needed, '\0');
    WideCharToMultiByte(CP_UTF8, 0, input.data(), (int)input.size(), out.data(), needed, nullptr, nullptr);
    return out;
}

static std::wstring WriteTempScriptFile(const std::wstring& ext, const std::wstring& content, bool utf8Bom) {
    wchar_t tempDir[MAX_PATH]{};
    if (GetTempPathW(MAX_PATH, tempDir) == 0) return {};

    std::wstring path = std::wstring(tempDir) + L"wh-app-updater-" +
                        std::to_wstring(GetTickCount64()) + ext;

    HANDLE hFile = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                               CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return {};

    std::string bytes = WideToUtf8(content);
    DWORD written = 0;
    if (utf8Bom) {
        static const unsigned char kBom[3] = {0xEF, 0xBB, 0xBF};
        WriteFile(hFile, kBom, 3, &written, nullptr);
    }
    if (!bytes.empty()) {
        WriteFile(hFile, bytes.data(), (DWORD)bytes.size(), &written, nullptr);
    }
    CloseHandle(hFile);
    return path;
}

static void LaunchTerminalUpdate(const std::vector<UpdateItem>& items, bool asAdmin) {
    if (items.empty()) return;

    Settings s;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        s = g_settings;
    }

    std::wstring extraFlags = L" --accept-source-agreements";
    if (s.acceptAgreements) extraFlags += L" --accept-package-agreements";
    if (s.includeUnknown) extraFlags += L" --include-unknown";

    std::wstring term = s.terminal;
    if (ToLower(term) == L"wt.exe" && !ExecutableExistsOnPath(L"wt.exe")) {
        term = ExecutableExistsOnPath(L"pwsh.exe") ? L"pwsh.exe" : L"powershell.exe";
    }

    bool useCmd = (ToLower(term) == L"cmd.exe");
    std::wstring file;
    std::wstring params;

    std::wstring wingetPath = ResolveWingetPath();
    std::wstring wingetCmd = (wingetPath.find(L' ') != std::wstring::npos)
                                 ? (L"\"" + wingetPath + L"\"")
                                 : wingetPath;

    if (useCmd) {
        std::wstring bat = L"@echo off\r\n"
                           L"chcp 65001 >nul\r\n"
                           L"title App Updates\r\n"
                           L"set OK=0\r\n"
                           L"set FAIL=0\r\n";
        for (size_t i = 0; i < items.size(); i++) {
            std::wstring step = std::to_wstring(i + 1) + L"/" + std::to_wstring(items.size());
            bat += L"echo.\r\n"
                   L"echo ============================================================\r\n"
                   L"echo [" + step + L"] Updating " + items[i].name + L" (" + items[i].id + L")...\r\n"
                   L"echo ============================================================\r\n" +
                   wingetCmd + L" upgrade --id \"" + items[i].id + L"\" --exact" + extraFlags + L"\r\n"
                   L"if %ERRORLEVEL%==0 (\r\n"
                   L"  echo [OK] Successfully updated " + items[i].name + L"\r\n"
                   L"  set /a OK+=1\r\n"
                   L") else (\r\n"
                   L"  echo [FAILED] Could not update " + items[i].name + L" (exit code %ERRORLEVEL%)\r\n"
                   L"  set /a FAIL+=1\r\n"
                   L")\r\n";
        }
        bat += L"echo.\r\n"
               L"echo ============================================================\r\n"
               L"echo Summary: %OK% succeeded, %FAIL% failed\r\n"
               L"echo ============================================================\r\n"
               L"del \"%~f0\" >nul 2>&1\r\n";

        std::wstring scriptPath = WriteTempScriptFile(L".cmd", bat, false);
        if (scriptPath.empty()) return;
        file = L"cmd.exe";
        params = (s.keepTerminalOpen ? L"/k \"" : L"/c \"") + scriptPath + L"\"";
    } else {
        std::wstring escapedWinget = EscapePowerShellSingleQuoted(wingetPath);
        std::wstring ps =
            L"$ErrorActionPreference = 'Continue'\r\n"
            L"$OutputEncoding = [Console]::OutputEncoding = [System.Text.UTF8Encoding]::new()\r\n"
            L"$Host.UI.RawUI.WindowTitle = 'App Updates'\r\n"
            L"$succeeded = 0\r\n"
            L"$skipped = 0\r\n"
            L"$failed = 0\r\n"
            L"$items = @(\r\n";

        for (size_t i = 0; i < items.size(); i++) {
            std::wstring escapedName = EscapePowerShellSingleQuoted(items[i].name);
            std::wstring escapedId = EscapePowerShellSingleQuoted(items[i].id);
            ps += L"    @{ Name = '" + escapedName + L"'; Id = '" + escapedId + L"' }\r\n";
        }

        ps +=
            L")\r\n"
            L"$total = $items.Count\r\n"
            L"for ($i = 0; $i -lt $total; $i++) {\r\n"
            L"    $app = $items[$i]\r\n"
            L"    $num = $i + 1\r\n"
            L"    Write-Host ''\r\n"
            L"    Write-Host '============================================================' -ForegroundColor DarkGray\r\n"
            L"    Write-Host \"[$num/$total] Updating $($app.Name) ($($app.Id))...\" -ForegroundColor Cyan\r\n"
            L"    Write-Host '============================================================' -ForegroundColor DarkGray\r\n"
            L"    & '" + escapedWinget + L"' upgrade --id $app.Id --exact" + extraFlags + L"\r\n"
            L"    $code = $LASTEXITCODE\r\n"
            L"    if ($code -eq 0) {\r\n"
            L"        Write-Host \"[OK] Successfully updated $($app.Name)!\" -ForegroundColor Green\r\n"
            L"        $succeeded++\r\n"
            L"    } elseif ($code -eq -1978335189) {\r\n"
            L"        Write-Host \"[SKIP] $($app.Name) is already up to date.\" -ForegroundColor Yellow\r\n"
            L"        $skipped++\r\n"
            L"    } else {\r\n"
            L"        Write-Host \"[FAILED] $($app.Name) failed (exit code $code).\" -ForegroundColor Red\r\n"
            L"        $failed++\r\n"
            L"    }\r\n"
            L"}\r\n"
            L"Write-Host ''\r\n"
            L"Write-Host '============================================================' -ForegroundColor DarkGray\r\n"
            L"Write-Host \"All done!  Updated: $succeeded  |  Skipped: $skipped  |  Failed: $failed\" -ForegroundColor Green\r\n"
            L"Write-Host '============================================================' -ForegroundColor DarkGray\r\n"
            L"Remove-Item -LiteralPath $PSCommandPath -Force -ErrorAction SilentlyContinue\r\n";

        std::wstring scriptPath = WriteTempScriptFile(L".ps1", ps, true);
        if (scriptPath.empty()) return;

        std::wstring shellExe = ExecutableExistsOnPath(L"pwsh.exe") ? L"pwsh.exe" : L"powershell.exe";
        if (ToLower(term) == L"powershell.exe") shellExe = L"powershell.exe";
        else if (ToLower(term) == L"pwsh.exe" && ExecutableExistsOnPath(L"pwsh.exe")) shellExe = L"pwsh.exe";

        std::wstring noExit = s.keepTerminalOpen ? L"-NoExit " : L"";
        std::wstring psArgs = noExit + L"-ExecutionPolicy Bypass -File \"" + scriptPath + L"\"";
        if (ToLower(term) == L"wt.exe") {
            file = L"wt.exe";
            params = L"new-tab --title \"App Updates\" " + shellExe + L" " + psArgs;
        } else {
            file = shellExe;
            params = psArgs;
        }
    }

    SHELLEXECUTEINFOW sei{};
    sei.cbSize = sizeof(sei);
    sei.fMask = SEE_MASK_NOCLOSEPROCESS;
    sei.lpVerb = asAdmin ? L"runas" : L"open";
    sei.lpFile = file.c_str();
    sei.lpParameters = params.c_str();
    sei.nShow = SW_SHOWNORMAL;

    if (ShellExecuteExW(&sei) && sei.hProcess) {
        HANDLE watcher = CreateThread(nullptr, 0, WaitTerminalWatcherProc, sei.hProcess, 0, nullptr);
        if (watcher) CloseHandle(watcher);
        else CloseHandle(sei.hProcess);
    }
}

// ---------------------------------------------------------------------------
// Panel Geometry Helpers (DIPs)
// ---------------------------------------------------------------------------

static float ComputePanelHeightDip(size_t itemCount) {
    if (itemCount == 0) {
        return kHeaderHeight + kListEmptyHeight;
    }
    float listH = std::min((float)itemCount * kRowHeight, kListMaxHeight);
    return kHeaderHeight + kSelectBarHeight + listH + kFooterHeight;
}

static D2D1_RECT_F GetListRect(float panelH, bool hasItems) {
    float top = hasItems ? (kHeaderHeight + kSelectBarHeight) : kHeaderHeight;
    float bottom = hasItems ? (panelH - kFooterHeight) : panelH;
    return D2D1::RectF(0.0f, top, kPanelWidth, bottom);
}

static D2D1_RECT_F GetRefreshBtnRect() {
    return D2D1::RectF(kPanelWidth - 48.0f, 18.0f, kPanelWidth - 16.0f, 50.0f);
}

static D2D1_RECT_F GetAdminBtnRect() {
    return D2D1::RectF(kPanelWidth - 86.0f, 18.0f, kPanelWidth - 54.0f, 50.0f);
}

static D2D1_RECT_F GetSelectAllRect() {
    return D2D1::RectF(kPaddingX, kHeaderHeight + 5.0f, 170.0f, kHeaderHeight + kSelectBarHeight - 5.0f);
}

static D2D1_RECT_F GetUpdateSelectedBtnRect(float panelH) {
    float y = panelH - kFooterHeight + 13.0f;
    return D2D1::RectF(kPaddingX, y, (kPanelWidth - 10.0f) * 0.5f, y + 36.0f);
}

static D2D1_RECT_F GetUpdateAllBtnRect(float panelH) {
    float y = panelH - kFooterHeight + 13.0f;
    return D2D1::RectF((kPanelWidth + 10.0f) * 0.5f, y, kPanelWidth - kPaddingX, y + 36.0f);
}

static D2D1_RECT_F GetEmptyCheckBtnRect(float panelH) {
    auto listRc = GetListRect(panelH, false);
    float cx = kPanelWidth * 0.5f;
    float btnTop = listRc.top + 132.0f;
    return D2D1::RectF(cx - 60.0f, btnTop, cx + 60.0f, btnTop + 34.0f);
}

static D2D1_RECT_F GetRowRect(int index, float listTop) {
    float top = listTop + (float)index * kRowHeight - g_scrollOffset;
    return D2D1::RectF(12.0f, top + 3.0f, kPanelWidth - 14.0f, top + kRowHeight - 3.0f);
}

static D2D1_RECT_F GetRowCheckboxRect(const D2D1_RECT_F& rowRc) {
    float cy = (rowRc.top + rowRc.bottom) * 0.5f;
    return D2D1::RectF(rowRc.left + 12.0f, cy - 9.0f, rowRc.left + 30.0f, cy + 9.0f);
}

static D2D1_RECT_F GetRowUpdateBtnRect(const D2D1_RECT_F& rowRc) {
    float cy = (rowRc.top + rowRc.bottom) * 0.5f;
    return D2D1::RectF(rowRc.right - 78.0f, cy - 14.0f, rowRc.right - 10.0f, cy + 14.0f);
}

static bool PtInD2DRect(float x, float y, const D2D1_RECT_F& r) {
    return x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
}

static bool GetScrollbarThumbRect(float panelH, D2D1_RECT_F* outThumb) {
    if (g_maxScroll <= 0.5f || g_uiItems.empty()) return false;
    auto listRc = GetListRect(panelH, true);
    float viewH = listRc.bottom - listRc.top;
    float totalH = (float)g_uiItems.size() * kRowHeight;
    float thumbH = std::max(28.0f, viewH * (viewH / totalH));
    float trackH = viewH - thumbH - 8.0f;
    float frac = std::clamp(g_scrollOffset / g_maxScroll, 0.0f, 1.0f);
    float y = listRc.top + 4.0f + frac * trackH;
    *outThumb = D2D1::RectF(kPanelWidth - 3.0f - kScrollbarWidth, y, kPanelWidth - 3.0f, y + thumbH);
    return true;
}

// ---------------------------------------------------------------------------
// Direct2D Device & Rendering
// ---------------------------------------------------------------------------

static bool EnsureD2DFactories() {
    if (!g_d2dFactory) {
        if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                     __uuidof(ID2D1Factory), nullptr,
                                     reinterpret_cast<void**>(g_d2dFactory.GetAddressOf())))) {
            return false;
        }
    }
    if (!g_dwriteFactory) {
        if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,
                                       __uuidof(IDWriteFactory),
                                       reinterpret_cast<IUnknown**>(g_dwriteFactory.GetAddressOf())))) {
            return false;
        }

        auto makeFmt = [](float size, DWRITE_FONT_WEIGHT weight, IDWriteTextFormat** out,
                          DWRITE_TEXT_ALIGNMENT align = DWRITE_TEXT_ALIGNMENT_LEADING,
                          const wchar_t* family = L"Segoe UI") {
            g_dwriteFactory->CreateTextFormat(family, nullptr, weight,
                                              DWRITE_FONT_STYLE_NORMAL,
                                              DWRITE_FONT_STRETCH_NORMAL,
                                              size, L"en-us", out);
            if (*out) {
                (*out)->SetTextAlignment(align);
                (*out)->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                (*out)->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
                ComPtr<IDWriteInlineObject> ellipsis;
                if (SUCCEEDED(g_dwriteFactory->CreateEllipsisTrimmingSign(*out, &ellipsis))) {
                    (*out)->SetTrimming(&trim, ellipsis.Get());
                }
            }
        };

        makeFmt(16.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, &g_fmtTitle);
        makeFmt(11.5f, DWRITE_FONT_WEIGHT_NORMAL,    &g_fmtSubtitle);
        makeFmt(13.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, &g_fmtRowName);
        makeFmt(11.5f, DWRITE_FONT_WEIGHT_NORMAL,    &g_fmtRowMeta);
        makeFmt(12.0f, DWRITE_FONT_WEIGHT_MEDIUM,    &g_fmtButton, DWRITE_TEXT_ALIGNMENT_CENTER);
        makeFmt(12.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, &g_fmtButtonBold, DWRITE_TEXT_ALIGNMENT_CENTER);
        makeFmt(13.0f, DWRITE_FONT_WEIGHT_NORMAL,    &g_fmtIcon, DWRITE_TEXT_ALIGNMENT_CENTER, L"Segoe MDL2 Assets");
        makeFmt(13.0f, DWRITE_FONT_WEIGHT_NORMAL,    &g_fmtCenter, DWRITE_TEXT_ALIGNMENT_CENTER);
    }
    return true;
}

static bool EnsureRenderTarget(HWND hwnd) {
    if (!EnsureD2DFactories()) return false;
    RECT rc;
    GetClientRect(hwnd, &rc);
    D2D1_SIZE_U size = D2D1::SizeU(std::max<LONG>(1, rc.right - rc.left),
                                   std::max<LONG>(1, rc.bottom - rc.top));

    if (!g_rt) {
        D2D1_RENDER_TARGET_PROPERTIES rtProps = D2D1::RenderTargetProperties();
        rtProps.dpiX = 96.0f * g_dpiScale;
        rtProps.dpiY = 96.0f * g_dpiScale;
        rtProps.pixelFormat = D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED);

        D2D1_HWND_RENDER_TARGET_PROPERTIES hwndProps =
            D2D1::HwndRenderTargetProperties(hwnd, size);
        if (FAILED(g_d2dFactory->CreateHwndRenderTarget(rtProps, hwndProps, &g_rt))) {
            return false;
        }
        g_rt->CreateSolidColorBrush(g_theme.textPrimary, &g_brush);
    } else {
        g_rt->SetDpi(96.0f * g_dpiScale, 96.0f * g_dpiScale);
        g_rt->Resize(size);
    }
    return true;
}

static void SyncUiSnapshot() {
    std::lock_guard<std::mutex> lock(g_stateMutex);
    g_uiItems = g_updates;
    g_uiScanning = g_isScanning;
    g_uiHasScannedOnce = g_hasScannedOnce;
    g_uiError = g_lastError;
    g_uiLastScanTick = g_lastScanTick;
}

static UINT SafeGetDpiForWindow(HWND hwnd) {
    using FnGetDpiForWindow = UINT(WINAPI*)(HWND);
    static FnGetDpiForWindow fn = reinterpret_cast<FnGetDpiForWindow>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    if (fn) {
        UINT d = fn(hwnd);
        if (d > 0) return d;
    }
    HDC hdc = GetDC(hwnd);
    UINT d = hdc ? (UINT)GetDeviceCaps(hdc, LOGPIXELSX) : 96;
    if (hdc) ReleaseDC(hwnd, hdc);
    return d > 0 ? d : 96;
}

static void ResizeAndPositionPanel() {
    if (!g_panelHwnd) return;

    UINT dpi = SafeGetDpiForWindow(g_panelHwnd);
    g_dpiScale = dpi / 96.0f;

    float panelH = ComputePanelHeightDip(g_uiItems.size());
    bool hasItems = !g_uiItems.empty();
    auto listRc = GetListRect(panelH, hasItems);
    float totalH = (float)g_uiItems.size() * kRowHeight;
    g_maxScroll = hasItems ? std::max(0.0f, totalH - (listRc.bottom - listRc.top)) : 0.0f;
    g_scrollOffset = std::clamp(g_scrollOffset, 0.0f, g_maxScroll);

    int wPx = (int)std::round(kPanelWidth * g_dpiScale);
    int hPx = (int)std::round(panelH * g_dpiScale);

    // Always dock on the right side above the taskbar (like Windows 11 Notification Center)
    RECT work{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);

    POINT pt{};
    if (GetCursorPos(&pt)) {
        HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{sizeof(mi)};
        if (GetMonitorInfoW(mon, &mi)) {
            work = mi.rcWork;
        }
    }

    int margin = (int)std::round(12.0f * g_dpiScale);
    int x = (int)work.right - wPx - margin;
    int y = (int)work.bottom - hPx - margin;
    if (x < (int)work.left + margin) x = (int)work.left + margin;
    if (y < (int)work.top + margin) y = (int)work.top + margin;

    SetWindowPos(g_panelHwnd, HWND_TOPMOST, x, y, wPx, hPx, SWP_NOACTIVATE);
}

static void DrawCheckbox(const D2D1_RECT_F& rc, bool checked, bool hovered) {
    D2D1_ROUNDED_RECT rr{rc, 4.0f, 4.0f};
    if (checked) {
        g_brush->SetColor(hovered ? g_theme.accentHover : g_theme.accent);
        g_rt->FillRoundedRectangle(rr, g_brush.Get());
        g_brush->SetColor(g_theme.accentText);
        float w = rc.right - rc.left;
        float h = rc.bottom - rc.top;
        g_rt->DrawLine(D2D1::Point2F(rc.left + w * 0.24f, rc.top + h * 0.52f),
                       D2D1::Point2F(rc.left + w * 0.43f, rc.top + h * 0.72f),
                       g_brush.Get(), 1.9f);
        g_rt->DrawLine(D2D1::Point2F(rc.left + w * 0.43f, rc.top + h * 0.72f),
                       D2D1::Point2F(rc.left + w * 0.78f, rc.top + h * 0.30f),
                       g_brush.Get(), 1.9f);
    } else {
        g_brush->SetColor(hovered ? g_theme.surfaceHover : g_theme.btnBg);
        g_rt->FillRoundedRectangle(rr, g_brush.Get());
        g_brush->SetColor(hovered ? g_theme.textSecondary : g_theme.border);
        g_rt->DrawRoundedRectangle(rr, g_brush.Get(), 1.2f);
    }
}

static D2D1_COLOR_F PickAvatarColor(const std::wstring& key, bool isDark) {
    static const D2D1_COLOR_F kDarkPalette[] = {
        D2D1::ColorF(0.20f, 0.48f, 0.85f, 1.0f), // Blue
        D2D1::ColorF(0.16f, 0.62f, 0.52f, 1.0f), // Teal
        D2D1::ColorF(0.54f, 0.36f, 0.80f, 1.0f), // Violet
        D2D1::ColorF(0.84f, 0.42f, 0.24f, 1.0f), // Coral
        D2D1::ColorF(0.24f, 0.58f, 0.36f, 1.0f), // Emerald
        D2D1::ColorF(0.78f, 0.32f, 0.50f, 1.0f), // Rose
        D2D1::ColorF(0.76f, 0.54f, 0.16f, 1.0f), // Amber
        D2D1::ColorF(0.22f, 0.55f, 0.72f, 1.0f), // Sky
    };
    static const D2D1_COLOR_F kLightPalette[] = {
        D2D1::ColorF(0.14f, 0.42f, 0.78f, 1.0f),
        D2D1::ColorF(0.10f, 0.52f, 0.44f, 1.0f),
        D2D1::ColorF(0.46f, 0.28f, 0.72f, 1.0f),
        D2D1::ColorF(0.78f, 0.35f, 0.18f, 1.0f),
        D2D1::ColorF(0.18f, 0.50f, 0.30f, 1.0f),
        D2D1::ColorF(0.70f, 0.24f, 0.42f, 1.0f),
        D2D1::ColorF(0.68f, 0.46f, 0.10f, 1.0f),
        D2D1::ColorF(0.16f, 0.47f, 0.64f, 1.0f),
    };
    size_t hash = 2166136261u;
    for (wchar_t c : key) {
        hash ^= (size_t)c;
        hash *= 16777619u;
    }
    size_t idx = hash % 8;
    return isDark ? kDarkPalette[idx] : kLightPalette[idx];
}

static D2D1_COLOR_F WithAlpha(D2D1_COLOR_F c, float a) {
    return D2D1::ColorF(c.r, c.g, c.b, a);
}

static std::wstring GetTooltipTextForZone(const HitZone& hz, int selectedCount) {
    switch (hz.type) {
        case HitZone::AdminBtn:
            return L"Update all as Administrator";
        case HitZone::RefreshBtn:
            return g_uiScanning ? L"Scanning\u2026" : L"Check for updates now";
        case HitZone::RowUpdateBtn:
            if (hz.index >= 0 && hz.index < (int)g_uiItems.size()) {
                return L"Update " + g_uiItems[hz.index].name;
            }
            return L"Update this app";
        case HitZone::UpdateSelectedBtn:
            return selectedCount > 0 ? L"Update selected apps in terminal"
                                     : L"Check one or more apps first";
        case HitZone::UpdateAllBtn:
            return g_uiItems.empty() ? L"No pending updates"
                                     : L"Update all apps in terminal";
        case HitZone::EmptyCheckBtn:
            return L"Scan winget for updates";
        default:
            return {};
    }
}

static bool GetTooltipAnchorRect(const HitZone& hz, float panelH, D2D1_RECT_F* outRc, bool* preferAbove) {
    *preferAbove = false;
    switch (hz.type) {
        case HitZone::AdminBtn:
            *outRc = GetAdminBtnRect();
            return true;
        case HitZone::RefreshBtn:
            *outRc = GetRefreshBtnRect();
            return true;
        case HitZone::UpdateSelectedBtn:
            *outRc = GetUpdateSelectedBtnRect(panelH);
            *preferAbove = true;
            return true;
        case HitZone::UpdateAllBtn:
            *outRc = GetUpdateAllBtnRect(panelH);
            *preferAbove = true;
            return true;
        case HitZone::EmptyCheckBtn:
            *outRc = GetEmptyCheckBtnRect(panelH);
            *preferAbove = true;
            return true;
        case HitZone::RowUpdateBtn: {
            if (hz.index < 0 || hz.index >= (int)g_uiItems.size()) return false;
            auto listRc = GetListRect(panelH, !g_uiItems.empty());
            auto rowRc = GetRowRect(hz.index, listRc.top);
            *outRc = GetRowUpdateBtnRect(rowRc);
            *preferAbove = true;
            return true;
        }
        default:
            return false;
    }
}

static void DrawTooltip(float panelH, int selectedCount) {
    if (!g_tooltipVisible || !g_dwriteFactory) return;
    std::wstring text = GetTooltipTextForZone(g_tooltipZone, selectedCount);
    if (text.empty()) return;

    D2D1_RECT_F anchor{};
    bool preferAbove = false;
    if (!GetTooltipAnchorRect(g_tooltipZone, panelH, &anchor, &preferAbove)) return;

    // Measure text width using DirectWrite
    ComPtr<IDWriteTextLayout> layout;
    if (FAILED(g_dwriteFactory->CreateTextLayout(
            text.c_str(), (UINT32)text.size(), g_fmtSubtitle.Get(),
            260.0f, 32.0f, &layout))) {
        return;
    }
    DWRITE_TEXT_METRICS metrics{};
    layout->GetMetrics(&metrics);

    float padX = 10.0f;
    float tipW = std::min(260.0f, std::ceil(metrics.width) + padX * 2.0f);
    float tipH = 26.0f;
    float anchorCx = (anchor.left + anchor.right) * 0.5f;

    float x = anchorCx - tipW * 0.5f;
    x = std::clamp(x, 8.0f, kPanelWidth - tipW - 8.0f);

    float y = preferAbove ? (anchor.top - tipH - 6.0f) : (anchor.bottom + 6.0f);
    if (y < 6.0f) y = anchor.bottom + 6.0f;
    if (y + tipH > panelH - 6.0f) y = anchor.top - tipH - 6.0f;

    D2D1_RECT_F tipRc = D2D1::RectF(x, y, x + tipW, y + tipH);

    // Soft drop shadow
    D2D1_RECT_F shadowRc = D2D1::RectF(x, y + 2.0f, x + tipW, y + tipH + 2.0f);
    g_brush->SetColor(D2D1::ColorF(0.0f, 0.0f, 0.0f, g_theme.isDark ? 0.42f : 0.16f));
    g_rt->FillRoundedRectangle(D2D1::RoundedRect(shadowRc, 6.0f, 6.0f), g_brush.Get());

    // Tooltip surface
    g_brush->SetColor(g_theme.isDark ? D2D1::ColorF(0.18f, 0.18f, 0.19f, 0.98f)
                                     : D2D1::ColorF(0.99f, 0.99f, 0.99f, 0.99f));
    g_rt->FillRoundedRectangle(D2D1::RoundedRect(tipRc, 6.0f, 6.0f), g_brush.Get());
    g_brush->SetColor(g_theme.border);
    g_rt->DrawRoundedRectangle(D2D1::RoundedRect(tipRc, 6.0f, 6.0f), g_brush.Get(), 1.0f);

    g_brush->SetColor(g_theme.textPrimary);
    g_fmtSubtitle->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    g_rt->DrawTextW(text.c_str(), (UINT32)text.size(), g_fmtSubtitle.Get(), tipRc, g_brush.Get());
    g_fmtSubtitle->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
}

static void DrawPanel(HWND hwnd) {
    if (!EnsureRenderTarget(hwnd)) return;

    float panelH = ComputePanelHeightDip(g_uiItems.size());
    bool hasItems = !g_uiItems.empty();
    int selectedCount = 0;
    for (const auto& item : g_uiItems) {
        if (item.selected) selectedCount++;
    }

    g_rt->BeginDraw();
    g_rt->SetTransform(D2D1::Matrix3x2F::Identity());
    g_rt->Clear(g_theme.bg);

    // Subtle header band for layered Windows 11 look
    D2D1_COLOR_F headerBand = g_theme.isDark
                                  ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.03f)
                                  : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.55f);
    g_brush->SetColor(headerBand);
    g_rt->FillRectangle(D2D1::RectF(0.0f, 0.0f, kPanelWidth, kHeaderHeight), g_brush.Get());

    // Footer band (only when updates are available)
    float footerTop = panelH - kFooterHeight;
    if (hasItems) {
        g_brush->SetColor(headerBand);
        g_rt->FillRectangle(D2D1::RectF(0.0f, footerTop, kPanelWidth, panelH), g_brush.Get());
    }

    // Subtle outer border
    D2D1_ROUNDED_RECT outer{D2D1::RectF(0.5f, 0.5f, kPanelWidth - 0.5f, panelH - 0.5f), 8.0f, 8.0f};
    g_brush->SetColor(g_theme.border);
    g_rt->DrawRoundedRectangle(outer, g_brush.Get(), 1.0f);

    // ---------------- Header ----------------
    // Accent update icon tile
    D2D1_RECT_F iconTile = D2D1::RectF(kPaddingX, 16.0f, kPaddingX + 36.0f, 52.0f);
    g_brush->SetColor(WithAlpha(g_theme.accent, g_theme.isDark ? 0.22f : 0.14f));
    g_rt->FillRoundedRectangle(D2D1::RoundedRect(iconTile, 9.0f, 9.0f), g_brush.Get());
    g_brush->SetColor(WithAlpha(g_theme.accent, g_theme.isDark ? 0.45f : 0.30f));
    g_rt->DrawRoundedRectangle(D2D1::RoundedRect(iconTile, 9.0f, 9.0f), g_brush.Get(), 1.0f);
    g_brush->SetColor(g_theme.accent);
    g_rt->DrawTextW(L"\uE895", 1, g_fmtIcon.Get(), iconTile, g_brush.Get());

    float titleX = iconTile.right + 12.0f;
    g_brush->SetColor(g_theme.textPrimary);
    g_rt->DrawTextW(L"App Updates", 11, g_fmtTitle.Get(),
                    D2D1::RectF(titleX, 13.0f, titleX + 104.0f, 36.0f), g_brush.Get());

    // Count pill badge next to title
    if (hasItems) {
        std::wstring cntStr = std::to_wstring(g_uiItems.size());
        float pillW = std::max(24.0f, 14.0f + (float)cntStr.size() * 7.5f);
        D2D1_RECT_F pillRc = D2D1::RectF(titleX + 102.0f, 15.0f, titleX + 102.0f + pillW, 34.0f);
        g_brush->SetColor(WithAlpha(g_theme.accent, g_theme.isDark ? 0.26f : 0.16f));
        g_rt->FillRoundedRectangle(D2D1::RoundedRect(pillRc, 9.5f, 9.5f), g_brush.Get());
        g_brush->SetColor(g_theme.accent);
        g_rt->DrawTextW(cntStr.c_str(), (UINT32)cntStr.size(), g_fmtButtonBold.Get(), pillRc, g_brush.Get());
    }

    std::wstring subtitle;
    if (g_uiScanning && hasItems) {
        subtitle = L"Refreshing list\u2026";
    } else if (g_uiScanning) {
        subtitle = L"Scanning winget for updates\u2026";
    } else if (!g_uiError.empty()) {
        subtitle = g_uiError;
    } else if (!g_uiHasScannedOnce) {
        subtitle = L"Waiting for first scan\u2026";
    } else if (g_uiItems.empty()) {
        subtitle = L"All apps up to date \u00B7 " + FormatElapsed(g_uiLastScanTick);
    } else {
        subtitle = L"Ready to install \u00B7 Checked " + FormatElapsed(g_uiLastScanTick);
    }
    g_brush->SetColor(!g_uiError.empty() && !g_uiScanning ? g_theme.errorText : g_theme.textSecondary);
    g_rt->DrawTextW(subtitle.c_str(), (UINT32)subtitle.size(), g_fmtSubtitle.Get(),
                    D2D1::RectF(titleX, 36.0f, kPanelWidth - 94.0f, 54.0f), g_brush.Get());

    // Admin Update All icon button (shield \uE83D)
    {
        auto rc = GetAdminBtnRect();
        bool hov = (g_hover.type == HitZone::AdminBtn);
        g_brush->SetColor(hov ? g_theme.btnHover : g_theme.btnBg);
        g_rt->FillRoundedRectangle(D2D1::RoundedRect(rc, 7.0f, 7.0f), g_brush.Get());
        g_brush->SetColor(hov ? g_theme.btnBorder : g_theme.divider);
        g_rt->DrawRoundedRectangle(D2D1::RoundedRect(rc, 7.0f, 7.0f), g_brush.Get(), 1.0f);
        g_brush->SetColor(hasItems ? g_theme.textPrimary : g_theme.disabledText);
        g_rt->DrawTextW(L"\uE83D", 1, g_fmtIcon.Get(), rc, g_brush.Get());
    }

    // Refresh icon button (\uE72C)
    {
        auto rc = GetRefreshBtnRect();
        bool hov = (g_hover.type == HitZone::RefreshBtn);
        g_brush->SetColor(hov ? g_theme.btnHover
                              : (g_uiScanning ? WithAlpha(g_theme.accent, 0.16f) : g_theme.btnBg));
        g_rt->FillRoundedRectangle(D2D1::RoundedRect(rc, 7.0f, 7.0f), g_brush.Get());
        g_brush->SetColor(g_uiScanning ? WithAlpha(g_theme.accent, 0.45f)
                                       : (hov ? g_theme.btnBorder : g_theme.divider));
        g_rt->DrawRoundedRectangle(D2D1::RoundedRect(rc, 7.0f, 7.0f), g_brush.Get(), 1.0f);
        g_brush->SetColor(g_uiScanning ? g_theme.accent : g_theme.textPrimary);
        g_rt->DrawTextW(L"\uE72C", 1, g_fmtIcon.Get(), rc, g_brush.Get());
    }

    // Header divider
    g_brush->SetColor(g_theme.divider);
    g_rt->DrawLine(D2D1::Point2F(0.0f, kHeaderHeight),
                   D2D1::Point2F(kPanelWidth, kHeaderHeight), g_brush.Get(), 1.0f);

    // Indeterminate sliding progress bar while scanning
    if (g_uiScanning) {
        g_rt->PushAxisAlignedClip(D2D1::RectF(0.0f, kHeaderHeight - 1.5f, kPanelWidth, kHeaderHeight + 1.5f),
                                  D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        float segW = kPanelWidth * 0.32f;
        float x = -segW + g_scanAnimPhase * (kPanelWidth + segW);
        g_brush->SetColor(g_theme.accent);
        g_rt->FillRoundedRectangle(
            D2D1::RoundedRect(D2D1::RectF(x, kHeaderHeight - 1.25f, x + segW, kHeaderHeight + 1.25f), 1.25f, 1.25f),
            g_brush.Get());
        g_rt->PopAxisAlignedClip();
    }

    // ---------------- Content ----------------
    auto listRc = GetListRect(panelH, hasItems);
    if (!hasItems) {
        float cx = kPanelWidth * 0.5f;
        float top = listRc.top + (g_uiScanning ? 38.0f : 26.0f);

        // Soft circular status icon
        float iconCy = top + 22.0f;
        D2D1_ELLIPSE circle{D2D1::Point2F(cx, iconCy), 22.0f, 22.0f};
        D2D1_COLOR_F statusColor = g_uiScanning ? g_theme.accent
                                 : (!g_uiError.empty() ? g_theme.errorText
                                                       : D2D1::ColorF(0.18f, 0.72f, 0.42f, 1.0f));
        g_brush->SetColor(WithAlpha(statusColor, g_theme.isDark ? 0.18f : 0.12f));
        g_rt->FillEllipse(circle, g_brush.Get());
        g_brush->SetColor(statusColor);
        const wchar_t* glyph = g_uiScanning ? L"\uE895" : (!g_uiError.empty() ? L"\uE783" : L"\uE73E");
        g_rt->DrawTextW(glyph, 1, g_fmtIcon.Get(),
                        D2D1::RectF(cx - 22.0f, iconCy - 22.0f, cx + 22.0f, iconCy + 22.0f), g_brush.Get());

        std::wstring mainMsg = g_uiScanning ? L"Checking for updates\u2026"
                             : (!g_uiError.empty() ? L"Unable to check updates"
                                                   : L"Everything is up to date");
        g_brush->SetColor(g_theme.textPrimary);
        g_rt->DrawTextW(mainMsg.c_str(), (UINT32)mainMsg.size(), g_fmtButtonBold.Get(),
                        D2D1::RectF(kPaddingX, iconCy + 30.0f, kPanelWidth - kPaddingX, iconCy + 54.0f),
                        g_brush.Get());

        std::wstring subMsg = g_uiScanning ? L"Reading package list from winget"
                            : (!g_uiError.empty() ? L"Click below to try again"
                                                  : L"All installed winget packages are current");
        g_fmtSubtitle->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        g_brush->SetColor(g_theme.textSecondary);
        g_rt->DrawTextW(subMsg.c_str(), (UINT32)subMsg.size(), g_fmtSubtitle.Get(),
                        D2D1::RectF(kPaddingX, iconCy + 52.0f, kPanelWidth - kPaddingX, iconCy + 72.0f),
                        g_brush.Get());
        g_fmtSubtitle->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);

        if (!g_uiScanning) {
            auto btnRc = GetEmptyCheckBtnRect(panelH);
            bool hov = (g_hover.type == HitZone::EmptyCheckBtn);
            g_brush->SetColor(WithAlpha(g_theme.accent, hov ? (g_theme.isDark ? 0.28f : 0.20f)
                                                            : (g_theme.isDark ? 0.14f : 0.08f)));
            g_rt->FillRoundedRectangle(D2D1::RoundedRect(btnRc, 7.0f, 7.0f), g_brush.Get());
            g_brush->SetColor(WithAlpha(g_theme.accent, hov ? 0.85f : 0.45f));
            g_rt->DrawRoundedRectangle(D2D1::RoundedRect(btnRc, 7.0f, 7.0f), g_brush.Get(), 1.0f);
            g_brush->SetColor(g_theme.isDark ? Lighten(g_theme.accent, 0.22f) : g_theme.accent);
            g_rt->DrawTextW(L"Check Now", 9, g_fmtButtonBold.Get(), btnRc, g_brush.Get());
        }
    } else {
        // Select-all bar
        bool allSelected = (selectedCount == (int)g_uiItems.size());
        auto saRc = GetSelectAllRect();
        float saCy = (kHeaderHeight + kHeaderHeight + kSelectBarHeight) * 0.5f;
        D2D1_RECT_F cbRc = D2D1::RectF(saRc.left + 8.0f, saCy - 9.0f, saRc.left + 26.0f, saCy + 9.0f);
        DrawCheckbox(cbRc, allSelected, g_hover.type == HitZone::SelectAll);

        std::wstring saLabel = L"Select all (" + std::to_wstring(g_uiItems.size()) + L")";
        g_brush->SetColor(g_theme.textSecondary);
        g_rt->DrawTextW(saLabel.c_str(), (UINT32)saLabel.size(), g_fmtSubtitle.Get(),
                        D2D1::RectF(cbRc.right + 10.0f, kHeaderHeight, 210.0f, kHeaderHeight + kSelectBarHeight),
                        g_brush.Get());

        if (selectedCount > 0) {
            std::wstring selLabel = std::to_wstring(selectedCount) + L" selected";
            float spW = 76.0f;
            D2D1_RECT_F spRc = D2D1::RectF(kPanelWidth - kPaddingX - spW, saCy - 10.0f,
                                           kPanelWidth - kPaddingX, saCy + 10.0f);
            g_brush->SetColor(WithAlpha(g_theme.accent, g_theme.isDark ? 0.22f : 0.14f));
            g_rt->FillRoundedRectangle(D2D1::RoundedRect(spRc, 10.0f, 10.0f), g_brush.Get());
            g_brush->SetColor(g_theme.accent);
            g_rt->DrawTextW(selLabel.c_str(), (UINT32)selLabel.size(), g_fmtButton.Get(), spRc, g_brush.Get());
        }

        // Scrollable card list clipped
        g_rt->PushAxisAlignedClip(listRc, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        for (int i = 0; i < (int)g_uiItems.size(); i++) {
            auto rowRc = GetRowRect(i, listRc.top);
            if (rowRc.bottom < listRc.top || rowRc.top > listRc.bottom) continue;

            const auto& item = g_uiItems[i];
            bool rowHov = (g_hover.index == i &&
                           (g_hover.type == HitZone::RowBody ||
                            g_hover.type == HitZone::RowCheckbox ||
                            g_hover.type == HitZone::RowUpdateBtn));

            D2D1_ROUNDED_RECT cardRR = D2D1::RoundedRect(rowRc, 8.0f, 8.0f);
            if (item.selected) {
                g_brush->SetColor(WithAlpha(g_theme.accent, g_theme.isDark ? 0.14f : 0.08f));
                g_rt->FillRoundedRectangle(cardRR, g_brush.Get());
                g_brush->SetColor(WithAlpha(g_theme.accent, g_theme.isDark ? 0.42f : 0.30f));
                g_rt->DrawRoundedRectangle(cardRR, g_brush.Get(), 1.0f);
                // Crisp left accent indicator bar
                g_brush->SetColor(g_theme.accent);
                g_rt->FillRoundedRectangle(
                    D2D1::RoundedRect(D2D1::RectF(rowRc.left + 1.5f, rowRc.top + 12.0f,
                                                  rowRc.left + 4.5f, rowRc.bottom - 12.0f), 1.5f, 1.5f),
                    g_brush.Get());
            } else {
                g_brush->SetColor(rowHov ? g_theme.surfaceHover : g_theme.surface);
                g_rt->FillRoundedRectangle(cardRR, g_brush.Get());
                g_brush->SetColor(rowHov ? g_theme.border : g_theme.divider);
                g_rt->DrawRoundedRectangle(cardRR, g_brush.Get(), 1.0f);
            }

            // Checkbox
            auto rcb = GetRowCheckboxRect(rowRc);
            DrawCheckbox(rcb, item.selected, g_hover.type == HitZone::RowCheckbox && g_hover.index == i);

            // Colored monogram avatar
            float cy = (rowRc.top + rowRc.bottom) * 0.5f;
            D2D1_RECT_F avRc = D2D1::RectF(rcb.right + 10.0f, cy - 16.0f, rcb.right + 42.0f, cy + 16.0f);
            D2D1_COLOR_F avColor = PickAvatarColor(item.id, g_theme.isDark);
            g_brush->SetColor(WithAlpha(avColor, g_theme.isDark ? 0.28f : 0.16f));
            g_rt->FillRoundedRectangle(D2D1::RoundedRect(avRc, 8.0f, 8.0f), g_brush.Get());
            wchar_t initial[2] = {L'?', L'\0'};
            for (wchar_t ch : item.name) {
                if (std::iswalnum(ch)) {
                    initial[0] = (wchar_t)std::towupper(ch);
                    break;
                }
            }
            g_brush->SetColor(g_theme.isDark ? Lighten(avColor, 0.28f) : avColor);
            g_rt->DrawTextW(initial, 1, g_fmtButtonBold.Get(), avRc, g_brush.Get());

            // Per-row Update button
            auto uBtn = GetRowUpdateBtnRect(rowRc);
            bool btnHov = (g_hover.type == HitZone::RowUpdateBtn && g_hover.index == i);
            g_brush->SetColor(btnHov ? g_theme.accent : g_theme.btnBg);
            g_rt->FillRoundedRectangle(D2D1::RoundedRect(uBtn, 6.0f, 6.0f), g_brush.Get());
            if (!btnHov) {
                g_brush->SetColor(g_theme.btnBorder);
                g_rt->DrawRoundedRectangle(D2D1::RoundedRect(uBtn, 6.0f, 6.0f), g_brush.Get(), 1.0f);
            }
            g_brush->SetColor(btnHov ? g_theme.accentText : g_theme.textPrimary);
            g_rt->DrawTextW(L"Update", 6, g_fmtButtonBold.Get(), uBtn, g_brush.Get());

            // Text
            float textLeft = avRc.right + 11.0f;
            float textRight = uBtn.left - 10.0f;
            g_brush->SetColor(g_theme.textPrimary);
            g_rt->DrawTextW(item.name.c_str(), (UINT32)item.name.size(), g_fmtRowName.Get(),
                            D2D1::RectF(textLeft, rowRc.top + 8.0f, textRight, rowRc.top + 30.0f),
                            g_brush.Get());

            // Version line: old → new (accent pill) · source
            std::wstring verArrow = item.version + L" \u2192 " + item.available;
            g_brush->SetColor(g_theme.textSecondary);
            g_rt->DrawTextW(verArrow.c_str(), (UINT32)verArrow.size(), g_fmtRowMeta.Get(),
                            D2D1::RectF(textLeft, rowRc.top + 29.0f, textRight, rowRc.bottom - 7.0f),
                            g_brush.Get());
        }
        g_rt->PopAxisAlignedClip();

        // Scrollbar thumb
        D2D1_RECT_F thumbRc{};
        if (GetScrollbarThumbRect(panelH, &thumbRc)) {
            g_brush->SetColor(g_theme.scrollThumb);
            g_rt->FillRoundedRectangle(D2D1::RoundedRect(thumbRc, 2.5f, 2.5f), g_brush.Get());
        }
    }

    // ---------------- Footer (hidden when 0 updates) ----------------
    if (hasItems) {
        g_brush->SetColor(g_theme.divider);
        g_rt->DrawLine(D2D1::Point2F(0.0f, footerTop),
                       D2D1::Point2F(kPanelWidth, footerTop), g_brush.Get(), 1.0f);

        // Update Selected button
        {
            auto rc = GetUpdateSelectedBtnRect(panelH);
            bool enabled = selectedCount > 0;
            bool hov = enabled && (g_hover.type == HitZone::UpdateSelectedBtn);
            g_brush->SetColor(hov ? g_theme.btnHover : g_theme.btnBg);
            g_rt->FillRoundedRectangle(D2D1::RoundedRect(rc, 7.0f, 7.0f), g_brush.Get());
            g_brush->SetColor(enabled ? g_theme.btnBorder : g_theme.divider);
            g_rt->DrawRoundedRectangle(D2D1::RoundedRect(rc, 7.0f, 7.0f), g_brush.Get(), 1.0f);
            g_brush->SetColor(enabled ? g_theme.textPrimary : g_theme.disabledText);
            std::wstring lbl = L"Update Selected (" + std::to_wstring(selectedCount) + L")";
            g_rt->DrawTextW(lbl.c_str(), (UINT32)lbl.size(), g_fmtButton.Get(), rc, g_brush.Get());
        }

        // Update All primary accent button
        {
            auto rc = GetUpdateAllBtnRect(panelH);
            bool enabled = !g_uiItems.empty();
            bool hov = enabled && (g_hover.type == HitZone::UpdateAllBtn);
            if (enabled) {
                g_brush->SetColor(hov ? g_theme.accentHover : g_theme.accent);
            } else {
                g_brush->SetColor(g_theme.btnBg);
            }
            g_rt->FillRoundedRectangle(D2D1::RoundedRect(rc, 7.0f, 7.0f), g_brush.Get());
            g_brush->SetColor(enabled ? g_theme.accentText : g_theme.disabledText);
            std::wstring lbl = L"Update All (" + std::to_wstring(g_uiItems.size()) + L")";
            g_rt->DrawTextW(lbl.c_str(), (UINT32)lbl.size(), g_fmtButtonBold.Get(), rc, g_brush.Get());
        }
    }

    // Hover tooltip overlay (drawn last so it sits above everything)
    DrawTooltip(panelH, selectedCount);

    HRESULT hr = g_rt->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) {
        g_brush.Reset();
        g_rt.Reset();
    }
}

static HitZone HitTestPanel(float x, float y) {
    HitZone hz;
    float panelH = ComputePanelHeightDip(g_uiItems.size());
    bool hasItems = !g_uiItems.empty();

    if (PtInD2DRect(x, y, GetRefreshBtnRect())) {
        hz.type = HitZone::RefreshBtn;
        return hz;
    }
    if (PtInD2DRect(x, y, GetAdminBtnRect())) {
        hz.type = HitZone::AdminBtn;
        return hz;
    }
    if (hasItems && PtInD2DRect(x, y, GetUpdateSelectedBtnRect(panelH))) {
        hz.type = HitZone::UpdateSelectedBtn;
        return hz;
    }
    if (hasItems && PtInD2DRect(x, y, GetUpdateAllBtnRect(panelH))) {
        hz.type = HitZone::UpdateAllBtn;
        return hz;
    }

    if (!hasItems) {
        if (!g_uiScanning && PtInD2DRect(x, y, GetEmptyCheckBtnRect(panelH))) {
            hz.type = HitZone::EmptyCheckBtn;
        }
        return hz;
    }

    if (PtInD2DRect(x, y, GetSelectAllRect())) {
        hz.type = HitZone::SelectAll;
        return hz;
    }

    D2D1_RECT_F thumbRc{};
    if (GetScrollbarThumbRect(panelH, &thumbRc) && PtInD2DRect(x, y, thumbRc)) {
        hz.type = HitZone::Scrollbar;
        return hz;
    }

    auto listRc = GetListRect(panelH, true);
    if (PtInD2DRect(x, y, listRc)) {
        for (int i = 0; i < (int)g_uiItems.size(); i++) {
            auto rowRc = GetRowRect(i, listRc.top);
            if (PtInD2DRect(x, y, rowRc)) {
                hz.index = i;
                if (PtInD2DRect(x, y, GetRowUpdateBtnRect(rowRc))) {
                    hz.type = HitZone::RowUpdateBtn;
                } else if (PtInD2DRect(x, y, GetRowCheckboxRect(rowRc))) {
                    hz.type = HitZone::RowCheckbox;
                } else {
                    hz.type = HitZone::RowBody;
                }
                return hz;
            }
        }
    }
    return hz;
}

static void SetItemSelectedInState(const std::wstring& id, bool selected) {
    std::lock_guard<std::mutex> lock(g_stateMutex);
    std::wstring low = ToLower(id);
    for (auto& item : g_updates) {
        if (ToLower(item.id) == low) {
            item.selected = selected;
            break;
        }
    }
}

static void SetAllSelectedInState(bool selected) {
    std::lock_guard<std::mutex> lock(g_stateMutex);
    for (auto& item : g_updates) {
        item.selected = selected;
    }
}

static void CopyTextToClipboard(HWND hwnd, const std::wstring& text) {
    if (!OpenClipboard(hwnd)) return;
    EmptyClipboard();
    size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (mem) {
        void* ptr = GlobalLock(mem);
        if (ptr) {
            memcpy(ptr, text.c_str(), bytes);
            GlobalUnlock(mem);
            SetClipboardData(CF_UNICODETEXT, mem);
        } else {
            GlobalFree(mem);
        }
    }
    CloseClipboard();
}

static void IgnoreItemPersistently(const std::wstring& id) {
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        std::wstring low = ToLower(id);
        g_sessionIgnored.insert(low);
        SavePersistentIgnoredLocked();
        g_updates.erase(std::remove_if(g_updates.begin(), g_updates.end(),
                                       [&](const UpdateItem& it) { return ToLower(it.id) == low; }),
                        g_updates.end());
    }
    SyncUiSnapshot();
    UpdateTrayIcon();
    ResizeAndPositionPanel();
    if (g_panelHwnd) InvalidateRect(g_panelHwnd, nullptr, FALSE);
}

static void ClearPersistentIgnored() {
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_sessionIgnored.clear();
        SavePersistentIgnoredLocked();
    }
    if (g_scanNowEvent) SetEvent(g_scanNowEvent);
}

static void ShowPanel() {
    if (!g_panelHwnd) return;
    g_theme = BuildTheme();
    BOOL dark = g_theme.isDark ? TRUE : FALSE;
    DwmSetWindowAttribute(g_panelHwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));

    // Automatically trigger a fresh scan every time the panel is opened
    if (g_scanNowEvent) {
        bool alreadyScanning = false;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            alreadyScanning = g_isScanning;
        }
        if (!alreadyScanning) {
            SetEvent(g_scanNowEvent);
        }
    }

    SyncUiSnapshot();
    ResizeAndPositionPanel();
    ShowWindow(g_panelHwnd, SW_SHOW);
    SetForegroundWindow(g_panelHwnd);
    if (g_uiScanning) {
        g_scanAnimPhase = 0.0f;
        SetTimer(g_panelHwnd, kTimerAnimScan, 30, nullptr);
    }
    InvalidateRect(g_panelHwnd, nullptr, FALSE);
}

static void HidePanel() {
    if (g_panelHwnd && IsWindowVisible(g_panelHwnd)) {
        KillTimer(g_panelHwnd, kTimerAnimScan);
        KillTimer(g_panelHwnd, kTimerTooltip);
        g_tooltipVisible = false;
        g_tooltipZone = HitZone{};
        ShowWindow(g_panelHwnd, SW_HIDE);
    }
}

static void TogglePanel() {
    if (!g_panelHwnd) return;
    if (IsWindowVisible(g_panelHwnd)) HidePanel();
    else ShowPanel();
}

static void ShowRowContextMenu(HWND hwnd, int index, POINT screenPt) {
    if (index < 0 || index >= (int)g_uiItems.size()) return;
    UpdateItem target = g_uiItems[index];

    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    AppendMenuW(menu, MF_STRING, IDM_ROW_UPDATE, L"Update");
    AppendMenuW(menu, MF_STRING, IDM_ROW_UPDATE_ADMIN, L"Update as Administrator");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, IDM_ROW_COPY_ID, L"Copy package ID");
    AppendMenuW(menu, MF_STRING, IDM_ROW_IGNORE, L"Ignore this app");

    g_contextMenuOpen = true;
    UINT cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, screenPt.x, screenPt.y, 0, hwnd, nullptr);
    g_contextMenuOpen = false;
    DestroyMenu(menu);

    switch (cmd) {
        case IDM_ROW_UPDATE:
            HidePanel();
            LaunchTerminalUpdate({target}, false);
            break;
        case IDM_ROW_UPDATE_ADMIN:
            HidePanel();
            LaunchTerminalUpdate({target}, true);
            break;
        case IDM_ROW_COPY_ID:
            CopyTextToClipboard(hwnd, target.id);
            break;
        case IDM_ROW_IGNORE:
            IgnoreItemPersistently(target.id);
            break;
    }
}

static void ShowTrayContextMenu(HWND hwnd) {
    POINT pt{};
    GetCursorPos(&pt);

    size_t count = 0;
    size_t ignoredCount = 0;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        count = g_updates.size();
        ignoredCount = g_sessionIgnored.size();
    }

    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    AppendMenuW(menu, MF_STRING, IDM_TRAY_OPEN, L"Open App Updates");
    AppendMenuW(menu, MF_STRING, IDM_TRAY_CHECK_NOW, L"Check for Updates Now");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    std::wstring updAll = L"Update All (" + std::to_wstring(count) + L")";
    AppendMenuW(menu, MF_STRING | (count == 0 ? MF_GRAYED : 0), IDM_TRAY_UPDATE_ALL, updAll.c_str());
    AppendMenuW(menu, MF_STRING | (count == 0 ? MF_GRAYED : 0), IDM_TRAY_UPDATE_ADMIN, L"Update All as Admin");
    if (ignoredCount > 0) {
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        std::wstring restoreLbl = L"Restore ignored apps (" + std::to_wstring(ignoredCount) + L")";
        AppendMenuW(menu, MF_STRING, IDM_TRAY_CLEAR_IGNORED, restoreLbl.c_str());
    }

    SetForegroundWindow(hwnd);
    UINT cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, hwnd, nullptr);
    DestroyMenu(menu);

    switch (cmd) {
        case IDM_TRAY_OPEN:
            ShowPanel();
            break;
        case IDM_TRAY_CHECK_NOW:
            if (g_scanNowEvent) SetEvent(g_scanNowEvent);
            break;
        case IDM_TRAY_CLEAR_IGNORED:
            ClearPersistentIgnored();
            break;
        case IDM_TRAY_UPDATE_ALL:
        case IDM_TRAY_UPDATE_ADMIN: {
            std::vector<UpdateItem> copy;
            {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                copy = g_updates;
            }
            LaunchTerminalUpdate(copy, cmd == IDM_TRAY_UPDATE_ADMIN);
            break;
        }
    }
}

// ---------------------------------------------------------------------------
// Window Procedures
// ---------------------------------------------------------------------------

static LRESULT CALLBACK PanelWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(hwnd, &ps);
            DrawPanel(hwnd);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_TIMER:
            if (wParam == kTimerAnimScan) {
                if (g_uiScanning) {
                    g_scanAnimPhase += 0.032f;
                    if (g_scanAnimPhase > 1.0f) g_scanAnimPhase = 0.0f;
                    InvalidateRect(hwnd, nullptr, FALSE);
                } else {
                    KillTimer(hwnd, kTimerAnimScan);
                }
            } else if (wParam == kTimerTooltip) {
                KillTimer(hwnd, kTimerTooltip);
                if (g_hover.type != HitZone::None && g_hover.type != HitZone::Scrollbar &&
                    g_hover.type != HitZone::RowBody && g_hover.type != HitZone::RowCheckbox &&
                    g_hover.type != HitZone::SelectAll) {
                    g_tooltipVisible = true;
                    g_tooltipZone = g_hover;
                    InvalidateRect(hwnd, nullptr, FALSE);
                }
            }
            return 0;

        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT) {
                bool interactive = (g_hover.type != HitZone::None && g_hover.type != HitZone::Scrollbar);
                SetCursor(LoadCursorW(nullptr, interactive ? IDC_HAND : IDC_ARROW));
                return TRUE;
            }
            break;

        case WM_ERASEBKGND:
            return 1;

        case WM_MOUSEMOVE: {
            float x = GET_X_LPARAM(lParam) / g_dpiScale;
            float y = GET_Y_LPARAM(lParam) / g_dpiScale;

            if (g_draggingScrollbar && g_maxScroll > 0.5f) {
                float panelH = ComputePanelHeightDip(g_uiItems.size());
                auto listRc = GetListRect(panelH, true);
                float viewH = listRc.bottom - listRc.top;
                float totalH = (float)g_uiItems.size() * kRowHeight;
                float thumbH = std::max(28.0f, viewH * (viewH / totalH));
                float trackH = std::max(1.0f, viewH - thumbH - 8.0f);
                float dy = y - g_dragStartY;
                g_scrollOffset = std::clamp(g_dragStartScroll + (dy / trackH) * g_maxScroll,
                                            0.0f, g_maxScroll);
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }

            HitZone hz = HitTestPanel(x, y);
            if (hz.type != g_hover.type || hz.index != g_hover.index) {
                g_hover = hz;
                bool hasTip = (hz.type == HitZone::AdminBtn || hz.type == HitZone::RefreshBtn ||
                               hz.type == HitZone::RowUpdateBtn || hz.type == HitZone::UpdateSelectedBtn ||
                               hz.type == HitZone::UpdateAllBtn || hz.type == HitZone::EmptyCheckBtn);
                g_tooltipVisible = false;
                KillTimer(hwnd, kTimerTooltip);
                if (hasTip) {
                    SetTimer(hwnd, kTimerTooltip, 380, nullptr);
                }
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&tme);
            return 0;
        }

        case WM_MOUSELEAVE:
            g_hover = HitZone{};
            KillTimer(hwnd, kTimerTooltip);
            g_tooltipVisible = false;
            g_tooltipZone = HitZone{};
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;

        case WM_LBUTTONDOWN: {
            KillTimer(hwnd, kTimerTooltip);
            g_tooltipVisible = false;
            float x = GET_X_LPARAM(lParam) / g_dpiScale;
            float y = GET_Y_LPARAM(lParam) / g_dpiScale;
            HitZone hz = HitTestPanel(x, y);

            switch (hz.type) {
                case HitZone::Scrollbar:
                    g_draggingScrollbar = true;
                    g_dragStartY = y;
                    g_dragStartScroll = g_scrollOffset;
                    SetCapture(hwnd);
                    break;

                case HitZone::RefreshBtn:
                case HitZone::EmptyCheckBtn:
                    if (g_scanNowEvent) SetEvent(g_scanNowEvent);
                    break;

                case HitZone::AdminBtn:
                    if (!g_uiItems.empty()) {
                        auto copy = g_uiItems;
                        HidePanel();
                        LaunchTerminalUpdate(copy, true);
                    }
                    break;

                case HitZone::SelectAll: {
                    bool allSel = !g_uiItems.empty() &&
                                  std::all_of(g_uiItems.begin(), g_uiItems.end(),
                                              [](const UpdateItem& it) { return it.selected; });
                    bool next = !allSel;
                    SetAllSelectedInState(next);
                    for (auto& it : g_uiItems) it.selected = next;
                    InvalidateRect(hwnd, nullptr, FALSE);
                    break;
                }

                case HitZone::RowCheckbox:
                case HitZone::RowBody:
                    if (hz.index >= 0 && hz.index < (int)g_uiItems.size()) {
                        auto& it = g_uiItems[hz.index];
                        it.selected = !it.selected;
                        SetItemSelectedInState(it.id, it.selected);
                        InvalidateRect(hwnd, nullptr, FALSE);
                    }
                    break;

                case HitZone::RowUpdateBtn:
                    if (hz.index >= 0 && hz.index < (int)g_uiItems.size()) {
                        UpdateItem target = g_uiItems[hz.index];
                        HidePanel();
                        LaunchTerminalUpdate({target}, false);
                    }
                    break;

                case HitZone::UpdateSelectedBtn: {
                    std::vector<UpdateItem> chosen;
                    for (const auto& it : g_uiItems) {
                        if (it.selected) chosen.push_back(it);
                    }
                    if (!chosen.empty()) {
                        HidePanel();
                        LaunchTerminalUpdate(chosen, false);
                    }
                    break;
                }

                case HitZone::UpdateAllBtn:
                    if (!g_uiItems.empty()) {
                        auto copy = g_uiItems;
                        HidePanel();
                        LaunchTerminalUpdate(copy, false);
                    }
                    break;

                default:
                    break;
            }
            return 0;
        }

        case WM_LBUTTONUP:
            if (g_draggingScrollbar) {
                g_draggingScrollbar = false;
                ReleaseCapture();
            }
            return 0;

        case WM_RBUTTONUP: {
            float x = GET_X_LPARAM(lParam) / g_dpiScale;
            float y = GET_Y_LPARAM(lParam) / g_dpiScale;
            HitZone hz = HitTestPanel(x, y);
            if (hz.index >= 0 && hz.index < (int)g_uiItems.size()) {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ClientToScreen(hwnd, &pt);
                ShowRowContextMenu(hwnd, hz.index, pt);
            }
            return 0;
        }

        case WM_MOUSEWHEEL: {
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            if (g_maxScroll > 0.5f) {
                g_scrollOffset = std::clamp(g_scrollOffset - (delta / 120.0f) * kRowHeight * 0.75f,
                                            0.0f, g_maxScroll);
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) {
                HidePanel();
                return 0;
            }
            break;

        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE && !g_contextMenuOpen) {
                HidePanel();
            }
            return 0;

        case WM_DESTROY:
            g_brush.Reset();
            g_rt.Reset();
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static LRESULT CALLBACK MsgWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (g_wmTaskbarCreated != 0 && msg == g_wmTaskbarCreated) {
        // Explorer taskbar was created or restarted: re-add the tray icon
        g_trayIconAdded = false;
        UpdateTrayIcon();
        return 0;
    }

    switch (msg) {
        case WM_TIMER:
            if (wParam == kTimerTrayRetry) {
                if (g_trayIconAdded) {
                    KillTimer(hwnd, kTimerTrayRetry);
                } else {
                    UpdateTrayIcon();
                }
            }
            return 0;

        case WM_APP_TRAY_CALLBACK:
            switch (LOWORD(lParam)) {
                case WM_LBUTTONUP:
                    TogglePanel();
                    break;
                case WM_RBUTTONUP:
                    ShowTrayContextMenu(hwnd);
                    break;
                case NIN_BALLOONUSERCLICK:
                    ShowPanel();
                    break;
            }
            return 0;

        case WM_APP_SCAN_STARTED:
        case WM_APP_SCAN_COMPLETE:
            UpdateTrayIcon();
            if (g_panelHwnd && IsWindowVisible(g_panelHwnd)) {
                SyncUiSnapshot();
                if (g_uiScanning) {
                    SetTimer(g_panelHwnd, kTimerAnimScan, 30, nullptr);
                } else {
                    KillTimer(g_panelHwnd, kTimerAnimScan);
                }
                ResizeAndPositionPanel();
                InvalidateRect(g_panelHwnd, nullptr, FALSE);
            }
            return 0;

        case WM_APP_UNINIT_CLOSE:
            KillTimer(hwnd, kTimerTrayRetry);
            RemoveTrayIcon();
            if (g_panelHwnd) {
                DestroyWindow(g_panelHwnd);
                g_panelHwnd = nullptr;
            }
            DestroyWindow(hwnd);
            g_msgHwnd = nullptr;
            PostQuitMessage(0);
            return 0;

        case WM_SETTINGCHANGE:
            UpdateTrayIcon();
            if (g_panelHwnd && IsWindowVisible(g_panelHwnd)) {
                g_theme = BuildTheme();
    g_wmTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
                BOOL dark = g_theme.isDark ? TRUE : FALSE;
                DwmSetWindowAttribute(g_panelHwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
                InvalidateRect(g_panelHwnd, nullptr, FALSE);
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// UI Thread
// ---------------------------------------------------------------------------

static DWORD WINAPI UiThreadProc(LPVOID) {
    g_uiThreadId = GetCurrentThreadId();
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    g_theme = BuildTheme();
    g_wmTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");

    WNDCLASSEXW msgCls{};
    msgCls.cbSize = sizeof(msgCls);
    msgCls.lpfnWndProc = MsgWndProc;
    msgCls.hInstance = g_hInstance;
    msgCls.lpszClassName = kMsgWindowClass;
    RegisterClassExW(&msgCls);

    WNDCLASSEXW panelCls{};
    panelCls.cbSize = sizeof(panelCls);
    panelCls.lpfnWndProc = PanelWndProc;
    panelCls.hInstance = g_hInstance;
    panelCls.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    panelCls.lpszClassName = kPanelWindowClass;
    RegisterClassExW(&panelCls);

    g_msgHwnd = CreateWindowExW(0, kMsgWindowClass, L"", 0, 0, 0, 0, 0,
                                HWND_MESSAGE, nullptr, g_hInstance, nullptr);

    g_panelHwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
                                  kPanelWindowClass, L"App Updates",
                                  WS_POPUP, 0, 0, 400, 300,
                                  nullptr, nullptr, g_hInstance, nullptr);

    if (g_panelHwnd) {
        DWORD corner = DWMWCP_ROUND;
        DwmSetWindowAttribute(g_panelHwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));
        BOOL dark = g_theme.isDark ? TRUE : FALSE;
        DwmSetWindowAttribute(g_panelHwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
        DWORD backdrop = DWMSBT_TRANSIENTWINDOW;
        DwmSetWindowAttribute(g_panelHwnd, DWMWA_SYSTEMBACKDROP_TYPE, &backdrop, sizeof(backdrop));
    }

    UpdateTrayIcon();

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnregisterClassW(kPanelWindowClass, g_hInstance);
    UnregisterClassW(kMsgWindowClass, g_hInstance);

    g_fmtTitle.Reset();
    g_fmtSubtitle.Reset();
    g_fmtRowName.Reset();
    g_fmtRowMeta.Reset();
    g_fmtButton.Reset();
    g_fmtButtonBold.Reset();
    g_fmtIcon.Reset();
    g_fmtCenter.Reset();
    g_brush.Reset();
    g_rt.Reset();
    g_dwriteFactory.Reset();
    g_d2dFactory.Reset();

    CoUninitialize();
    return 0;
}

// ---------------------------------------------------------------------------
// Windhawk Mod Entry Points
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    g_hInstance = GetModuleHandleW(nullptr);

    // Ensure only one explorer.exe process owns the tray icon
    g_singleMutex = CreateMutexW(nullptr, TRUE, kSingleMutexName);
    if (!g_singleMutex || GetLastError() == ERROR_ALREADY_EXISTS) {
        if (g_singleMutex) {
            CloseHandle(g_singleMutex);
            g_singleMutex = nullptr;
        }
        g_isOwner = false;
        return TRUE;
    }
    g_isOwner = true;

    LoadSettings();
    LoadPersistentIgnored();

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_scanNowEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);

    g_uiThread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, nullptr);
    g_scanThread = CreateThread(nullptr, 0, ScanThreadProc, nullptr, 0, nullptr);

    return TRUE;
}

void Wh_ModUninit() {
    if (!g_isOwner) return;

    if (g_stopEvent) SetEvent(g_stopEvent);

    // Terminate any lingering hidden winget process so uninit doesn't hang
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_activeScanProcess) {
            TerminateProcess(g_activeScanProcess, 0);
        }
    }

    if (g_scanThread) {
        WaitForSingleObject(g_scanThread, 5000);
        CloseHandle(g_scanThread);
        g_scanThread = nullptr;
    }

    if (g_msgHwnd) {
        PostMessageW(g_msgHwnd, WM_APP_UNINIT_CLOSE, 0, 0);
    }
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, 5000);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_scanNowEvent) {
        CloseHandle(g_scanNowEvent);
        g_scanNowEvent = nullptr;
    }

    if (g_singleMutex) {
        ReleaseMutex(g_singleMutex);
        CloseHandle(g_singleMutex);
        g_singleMutex = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    if (!g_isOwner) return;
    LoadSettings();
    LoadPersistentIgnored();
    if (g_scanNowEvent) SetEvent(g_scanNowEvent);
}

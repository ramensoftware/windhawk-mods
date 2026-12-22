// ==WindhawkMod==
// @id              timetrack
// @name            TimeTrack
// @description     Digital wellbeing and daily screen time dashboard for Windows with per-app stats, icons, and 7-day trends
// @version         1.0.0
// @author          Dev-StudioCode
// @github          https://github.com/Dev-StudioCode
// @homepage        https://github.com/Dev-StudioCode/TimeTrack
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -ladvapi32 -ld2d1 -ldwmapi -ldwrite -lgdi32 -lole32 -lshell32 -lshlwapi -luser32 -luuid -lversion -lwindowscodecs -lwtsapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# TimeTrack

![TimeTrack Dark and Light Fluent Dashboard](https://raw.githubusercontent.com/Dev-StudioCode/TimeTrack/main/preview.png)

A sleek, native digital wellbeing and screen time dashboard for Windows. Click
the TimeTrack tray icon to open an interactive Windows 11 Fluent flyout showing
your daily screen time ring, unlock counter, 7-day activity chart, and real-time
per-application usage with app icons and progress bars.

Runs in an isolated Windhawk tool process (`windhawk.exe`) without injecting
into `explorer.exe` or other applications, with zero telemetry and strictly
local per-user storage.

### Features
* **Interactive Fluent Flyout Dashboard (Left-Click Tray Icon):**
  * **Daily Screen Time & Goal Ring:** Live timer, daily goal progress arc,
    PC unlock count, and comparison against yesterday.
  * **7-Day Activity Chart:** Visual bar chart comparing today against the past
    6 days, with hover inspection for exact daily totals and a daily goal line.
  * **Top Apps Breakdown:** Automatically resolves real application icons and
    friendly product names (such as `Google Chrome`, `VSCodium`, `WhatsApp`)
    with proportional share bars, percentages, and focus switch counts.
  * **Quick Controls:** Pause/resume tracking, open data folder, inline
    two-step reset, and scroll through all tracked apps.
  * **Adaptive Theme:** Matches Windows 10/11 Dark or Light mode automatically
    (or overrides via settings) using Direct2D, DirectWrite, and DWM rounded
    corners.
* **Smart Inactivity, Lock & Shutdown Detection:** Automatically pauses when
  idle, locked (`Win + L`), or on a secure desktop, and ignores empty desktop /
  taskbar clicks so `File Explorer` stats stay accurate.
* **Per-User Local Storage:** Saves daily metrics per Windows account (isolated
  by user SID with a protected DACL) inside Windhawk's mod storage folder, with
  automatic midnight rollover into `history/YYYY-MM-DD.json`.
* **Zero Telemetry & Low Overhead:** 100% offline native C++ with hardware-ready
  Direct2D rendering only while the flyout is open.

### Settings
* **Inactivity timeout (seconds):** Seconds without mouse or keyboard input
  before screen time pauses (default: `120`, range `5`-`86400`).
* **Auto-save interval (seconds):** Frequency to flush updated daily metrics to
  disk (default: `30`, range `5`-`3600`).
* **Daily screen time goal (minutes):** Target daily screen time shown in the
  progress ring and 7-day chart (default: `240` = 4h, `0` to disable).
* **Dashboard theme:** `Auto` (match Windows), `Dark`, or `Light`.
* **Show system tray icon:** Toggle the TimeTrack tray icon visibility.

---

Source Code & Support: [GitHub Repository](https://github.com/Dev-StudioCode/TimeTrack)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- idleThresholdSeconds: 120
  $name: 'Inactivity timeout (seconds)'
  $description: 'Pause screen time counting when no keyboard or mouse activity is detected for this duration (5 to 86400 seconds).'
- saveIntervalSeconds: 30
  $name: 'Auto-save interval (seconds)'
  $description: 'How often in seconds to save updated daily stats to disk (5 to 3600 seconds).'
- dailyGoalMinutes: 240
  $name: 'Daily screen time goal (minutes)'
  $description: 'Target daily screen time in minutes shown in the progress ring and 7-day chart (0 to disable, up to 1440).'
- themeMode: auto
  $name: 'Dashboard theme'
  $description: 'Color theme used for the TimeTrack tray flyout dashboard.'
  $options:
    - auto: 'Match Windows theme (Auto)'
    - dark: 'Dark (Deep Slate)'
    - light: 'Light'
- showTrayIcon: true
  $name: 'Show system tray icon'
  $description: 'Display the TimeTrack tray icon in the Windows taskbar notification area.'
*/
// ==/WindhawkModSettings==

// clang-format off
#include <windows.h>
#include <d2d1.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <sddl.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <strsafe.h>
#include <wincodec.h>
#include <wtsapi32.h>
// clang-format on

#if __has_include(<windhawk_tool_mod.h>)
#include <windhawk_tool_mod.h>
#endif

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cwchar>
#include <cwctype>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

// ---------------------------------------------------------------------------
// Constants & Message IDs
// ---------------------------------------------------------------------------
constexpr UINT WM_TRAYICON = WM_USER + 101;
constexpr UINT WM_APP_STOP = WM_APP + 1;

constexpr UINT_PTR ID_MENU_OPEN_DASHBOARD = 2001;
constexpr UINT_PTR ID_MENU_TOGGLE_PAUSE = 2002;
constexpr UINT_PTR ID_MENU_OPEN_FOLDER = 2003;
constexpr UINT_PTR ID_MENU_RESET_CONFIRM = 2004;

constexpr DWORD kMaxJsonLoadBytes = 10 * 1024 * 1024;  // 10 MiB safety cap
constexpr size_t kMaxCachedIcons = 64;
constexpr WCHAR kTrayWndClass[] = L"TimeTrackTrayWndClass";
constexpr WCHAR kFlyoutWndClass[] = L"TimeTrackFlyoutWndClass";

// DWM attributes declared numerically for MinGW compatibility across SDKs.
constexpr DWORD kDwmwaUseImmersiveDarkMode = 20;
constexpr DWORD kDwmwaWindowCornerPreference = 33;
constexpr DWORD kDwmwaBorderColor = 34;
constexpr DWORD kDwmwcpRound = 2;

// Layout constants in DIPs (96-DPI logical pixels).
constexpr float kFlyoutWidthDip = 384.0f;
constexpr float kOuterPadDip = 16.0f;
constexpr float kCardGapDip = 10.0f;
constexpr float kCardPadDip = 14.0f;
constexpr float kCardRadiusDip = 12.0f;
constexpr float kHeaderHeightDip = 34.0f;
constexpr float kHeroCardHeightDip = 114.0f;
constexpr float kChartCardHeightDip = 116.0f;
constexpr float kAppRowHeightDip = 40.0f;
constexpr float kAppRowGapDip = 6.0f;
constexpr int kMaxVisibleAppRows = 5;
constexpr float kFooterHeightDip = 26.0f;

// ---------------------------------------------------------------------------
// Data Models
// ---------------------------------------------------------------------------
enum class ThemeMode {
    Auto,
    Dark,
    Light,
};

struct ModSettings {
    int idleThresholdSeconds = 120;
    int saveIntervalSeconds = 30;
    int dailyGoalMinutes = 240;
    ThemeMode themeMode = ThemeMode::Auto;
    bool showTrayIcon = true;
};

struct AppUsageRecord {
    std::wstring exeName;
    uint32_t activeSeconds = 0;
    uint32_t focusCount = 0;
};

struct DailyStats {
    std::wstring dateString;  // YYYY-MM-DD
    uint32_t totalScreenTimeSeconds = 0;
    uint32_t unlockCount = 1;
    std::unordered_map<std::wstring, AppUsageRecord> apps;  // key: lower exe
};

struct DaySummary {
    std::wstring dateString;
    std::wstring shortLabel;  // M, T, W... or Today
    std::wstring fullLabel;   // Mon 12/21
    uint32_t totalSeconds = 0;
};

struct AppDisplayMeta {
    std::wstring friendlyName;
    std::wstring exePath;
    IWICBitmapSource* wicIcon = nullptr;
    bool iconAttempted = false;
};

struct ThemePalette {
    bool isDark = true;
    D2D1_COLOR_F canvas{};
    D2D1_COLOR_F card{};
    D2D1_COLOR_F cardBorder{};
    D2D1_COLOR_F hoverBg{};
    D2D1_COLOR_F trackBg{};
    D2D1_COLOR_F textPrimary{};
    D2D1_COLOR_F textSecondary{};
    D2D1_COLOR_F textMuted{};
    D2D1_COLOR_F accentPrimary{};
    D2D1_COLOR_F accentSecondary{};
    D2D1_COLOR_F emerald{};
    D2D1_COLOR_F amber{};
    D2D1_COLOR_F coral{};
    D2D1_COLOR_F barMuted{};
    COLORREF dwmBorder = 0;
};

// ---------------------------------------------------------------------------
// Module State (worker-thread owned except g_trayHwndAtomic)
// ---------------------------------------------------------------------------
ModSettings g_settings;
DailyStats g_dailyStats;
std::array<DaySummary, 6> g_past6Days;
std::wstring g_currentActiveAppKey;
std::wstring g_currentActiveAppDisplay;
std::unordered_map<std::wstring, AppDisplayMeta> g_appMetaCache;

bool g_isUserIdle = false;
bool g_isSessionLocked = false;
bool g_isSystemSuspended = false;
bool g_isManuallyPaused = false;
bool g_statsDirty = false;
bool g_storageReady = false;

std::wstring g_storageDirectory;
std::wstring g_todayJsonPath;
std::wstring g_historyDirectory;

HANDLE g_stopEvent = nullptr;
HANDLE g_settingsChangedEvent = nullptr;
HANDLE g_workerThread = nullptr;
std::atomic<HWND> g_trayHwndAtomic{nullptr};

HWND g_trayHwnd = nullptr;
HWND g_flyoutHwnd = nullptr;
NOTIFYICONDATAW g_nid = {};
HICON g_trayIcon = nullptr;
bool g_ownsTrayIcon = false;
bool g_trayIconAdded = false;
bool g_wtsRegistered = false;
bool g_trayClassRegistered = false;
bool g_flyoutClassRegistered = false;
UINT g_msgTaskbarCreated = 0;
std::wstring g_lastTrayTip;

// Direct2D / DirectWrite / WIC resources
ID2D1Factory* g_d2dFactory = nullptr;
IDWriteFactory* g_dwriteFactory = nullptr;
IWICImagingFactory* g_wicFactory = nullptr;
ID2D1HwndRenderTarget* g_renderTarget = nullptr;
std::unordered_map<std::wstring, ID2D1Bitmap*> g_d2dIconCache;

IDWriteTextFormat* g_fmtTitle = nullptr;
IDWriteTextFormat* g_fmtSection = nullptr;
IDWriteTextFormat* g_fmtHeroValue = nullptr;
IDWriteTextFormat* g_fmtHeroSec = nullptr;
IDWriteTextFormat* g_fmtRingPct = nullptr;
IDWriteTextFormat* g_fmtBody = nullptr;
IDWriteTextFormat* g_fmtBodyBold = nullptr;
IDWriteTextFormat* g_fmtSmall = nullptr;
IDWriteTextFormat* g_fmtSmallRight = nullptr;
IDWriteTextFormat* g_fmtCenterSmall = nullptr;
UINT g_textFormatsDpi = 0;

// Flyout interaction state
float g_flyoutDpiScale = 1.0f;
bool g_flyoutVisible = false;
int g_appScrollOffset = 0;
int g_hoveredBarIndex = -1;
int g_hoveredAppRow = -1;
bool g_hoverPauseBtn = false;
bool g_hoverFolderBtn = false;
bool g_hoverResetBtn = false;
bool g_resetConfirmArmed = false;
ULONGLONG g_resetArmExpiresMs = 0;
ULONGLONG g_lastDeactivateHideMs = 0;
bool g_mouseTracking = false;

D2D1_RECT_F g_pauseBtnRect{};
D2D1_RECT_F g_folderBtnRect{};
D2D1_RECT_F g_resetBtnRect{};
D2D1_RECT_F g_appsListRect{};
std::array<D2D1_RECT_F, 7> g_chartBarRects{};
int g_visibleAppRowsRendered = 0;

// ---------------------------------------------------------------------------
// Utility Helpers
// ---------------------------------------------------------------------------
template <typename T>
void SafeRelease(T*& ptr) {
    if (ptr) {
        ptr->Release();
        ptr = nullptr;
    }
}

std::wstring ToLowerAscii(const std::wstring& input) {
    std::wstring out = input;
    for (WCHAR& ch : out) {
        ch = static_cast<WCHAR>(std::towlower(ch));
    }
    return out;
}

std::wstring StripExeExtension(const std::wstring& exeName) {
    size_t dot = exeName.rfind(L'.');
    if (dot != std::wstring::npos &&
        _wcsicmp(exeName.c_str() + dot, L".exe") == 0) {
        return exeName.substr(0, dot);
    }
    return exeName;
}

bool IsValidDateString(const std::wstring& s) {
    if (s.size() != 10) {
        return false;
    }
    for (size_t i = 0; i < 10; ++i) {
        if (i == 4 || i == 7) {
            if (s[i] != L'-') {
                return false;
            }
        } else if (s[i] < L'0' || s[i] > L'9') {
            return false;
        }
    }
    return true;
}

std::wstring FormatDateString(const SYSTEMTIME& st) {
    WCHAR buffer[32];
    StringCchPrintfW(buffer, ARRAYSIZE(buffer), L"%04u-%02u-%02u",
                     static_cast<unsigned>(st.wYear),
                     static_cast<unsigned>(st.wMonth),
                     static_cast<unsigned>(st.wDay));
    return std::wstring(buffer);
}

std::wstring GetCurrentDateString() {
    SYSTEMTIME st{};
    GetLocalTime(&st);
    return FormatDateString(st);
}

std::wstring GetCurrentTimestampString() {
    SYSTEMTIME st{};
    GetLocalTime(&st);
    WCHAR buffer[64];
    StringCchPrintfW(buffer, ARRAYSIZE(buffer),
                     L"%04u-%02u-%02u %02u:%02u:%02u",
                     static_cast<unsigned>(st.wYear),
                     static_cast<unsigned>(st.wMonth),
                     static_cast<unsigned>(st.wDay),
                     static_cast<unsigned>(st.wHour),
                     static_cast<unsigned>(st.wMinute),
                     static_cast<unsigned>(st.wSecond));
    return std::wstring(buffer);
}

std::wstring FormatDuration(uint32_t totalSeconds, bool includeSeconds = false) {
    uint32_t hours = totalSeconds / 3600;
    uint32_t minutes = (totalSeconds % 3600) / 60;
    uint32_t seconds = totalSeconds % 60;

    WCHAR buffer[64];
    if (hours > 0) {
        if (includeSeconds) {
            StringCchPrintfW(buffer, ARRAYSIZE(buffer), L"%uh %um %us", hours,
                             minutes, seconds);
        } else {
            StringCchPrintfW(buffer, ARRAYSIZE(buffer), L"%uh %um", hours,
                             minutes);
        }
    } else if (minutes > 0) {
        if (includeSeconds) {
            StringCchPrintfW(buffer, ARRAYSIZE(buffer), L"%um %us", minutes,
                             seconds);
        } else {
            StringCchPrintfW(buffer, ARRAYSIZE(buffer), L"%um", minutes);
        }
    } else {
        StringCchPrintfW(buffer, ARRAYSIZE(buffer), L"%us", seconds);
    }
    return std::wstring(buffer);
}

std::wstring TruncateWithEllipsis(const std::wstring& s, size_t maxChars) {
    if (s.size() <= maxChars || maxChars < 4) {
        return s;
    }
    return s.substr(0, maxChars - 3) + L"...";
}

D2D1_COLOR_F Rgba(uint8_t r, uint8_t g, uint8_t b, float a = 1.0f) {
    return D2D1_COLOR_F{r / 255.0f, g / 255.0f, b / 255.0f, a};
}

bool PointInRect(float x, float y, const D2D1_RECT_F& r) {
    return x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
}

bool IsSystemDarkTheme() {
    DWORD value = 0;  // 0 = dark mode, 1 = light mode
    DWORD size = sizeof(value);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value,
            &size) == ERROR_SUCCESS) {
        return value == 0;
    }
    return true;
}

ThemePalette GetActivePalette() {
    bool useDark = true;
    if (g_settings.themeMode == ThemeMode::Dark) {
        useDark = true;
    } else if (g_settings.themeMode == ThemeMode::Light) {
        useDark = false;
    } else {
        useDark = IsSystemDarkTheme();
    }

    ThemePalette p;
    p.isDark = useDark;
    if (useDark) {
        p.canvas = Rgba(0x0F, 0x14, 0x1E);
        p.card = Rgba(0x18, 0x20, 0x30);
        p.cardBorder = Rgba(0xFF, 0xFF, 0xFF, 0.08f);
        p.hoverBg = Rgba(0xFF, 0xFF, 0xFF, 0.08f);
        p.trackBg = Rgba(0xFF, 0xFF, 0xFF, 0.08f);
        p.textPrimary = Rgba(0xF1, 0xF5, 0xF9);
        p.textSecondary = Rgba(0x94, 0xA3, 0xB8);
        p.textMuted = Rgba(0x64, 0x74, 0x8B);
        p.accentPrimary = Rgba(0x38, 0xBD, 0xF8);
        p.accentSecondary = Rgba(0x81, 0x8C, 0xF8);
        p.emerald = Rgba(0x34, 0xD3, 0x99);
        p.amber = Rgba(0xFB, 0xBF, 0x24);
        p.coral = Rgba(0xF8, 0x71, 0x71);
        p.barMuted = Rgba(0x47, 0x55, 0x69);
        p.dwmBorder = RGB(0x2A, 0x34, 0x47);
    } else {
        p.canvas = Rgba(0xF3, 0xF6, 0xFA);
        p.card = Rgba(0xFF, 0xFF, 0xFF);
        p.cardBorder = Rgba(0x0F, 0x17, 0x2A, 0.09f);
        p.hoverBg = Rgba(0x0F, 0x17, 0x2A, 0.06f);
        p.trackBg = Rgba(0x0F, 0x17, 0x2A, 0.08f);
        p.textPrimary = Rgba(0x0F, 0x17, 0x2A);
        p.textSecondary = Rgba(0x47, 0x55, 0x69);
        p.textMuted = Rgba(0x64, 0x74, 0x8B);
        p.accentPrimary = Rgba(0x02, 0x84, 0xC7);
        p.accentSecondary = Rgba(0x4F, 0x46, 0xE5);
        p.emerald = Rgba(0x05, 0x96, 0x69);
        p.amber = Rgba(0xD9, 0x77, 0x06);
        p.coral = Rgba(0xDC, 0x26, 0x26);
        p.barMuted = Rgba(0xCB, 0xD5, 0xE1);
        p.dwmBorder = RGB(0xCB, 0xD5, 0xE1);
    }
    return p;
}

D2D1_COLOR_F AppRankColor(size_t rank, const ThemePalette& pal) {
    switch (rank % 6) {
        case 0:
            return pal.accentPrimary;
        case 1:
            return pal.accentSecondary;
        case 2:
            return pal.emerald;
        case 3:
            return pal.amber;
        case 4:
            return pal.isDark ? Rgba(0xF4, 0x72, 0xB6) : Rgba(0xDB, 0x27, 0x77);
        default:
            return pal.textSecondary;
    }
}

// ---------------------------------------------------------------------------
// JSON Helpers
// ---------------------------------------------------------------------------
std::wstring EscapeJsonString(const std::wstring& input) {
    std::wstring out;
    out.reserve(input.size() + 8);
    for (WCHAR ch : input) {
        switch (ch) {
            case L'\"':
                out += L"\\\"";
                break;
            case L'\\':
                out += L"\\\\";
                break;
            case L'\b':
                out += L"\\b";
                break;
            case L'\f':
                out += L"\\f";
                break;
            case L'\n':
                out += L"\\n";
                break;
            case L'\r':
                out += L"\\r";
                break;
            case L'\t':
                out += L"\\t";
                break;
            default:
                if (ch < 32) {
                    WCHAR hexBuf[8];
                    StringCchPrintfW(hexBuf, ARRAYSIZE(hexBuf), L"\\u%04x",
                                     static_cast<unsigned>(ch));
                    out += hexBuf;
                } else {
                    out += ch;
                }
                break;
        }
    }
    return out;
}

bool ParseJsonStringAt(const std::wstring& json,
                       size_t quoteStart,
                       std::wstring& outValue,
                       size_t& outAfterQuote) {
    if (quoteStart >= json.size() || json[quoteStart] != L'\"') {
        return false;
    }
    outValue.clear();
    size_t i = quoteStart + 1;
    while (i < json.size()) {
        WCHAR ch = json[i];
        if (ch == L'\"') {
            outAfterQuote = i + 1;
            return true;
        }
        if (ch == L'\\') {
            ++i;
            if (i >= json.size()) {
                return false;
            }
            WCHAR esc = json[i];
            switch (esc) {
                case L'\"':
                    outValue += L'\"';
                    break;
                case L'\\':
                    outValue += L'\\';
                    break;
                case L'/':
                    outValue += L'/';
                    break;
                case L'b':
                    outValue += L'\b';
                    break;
                case L'f':
                    outValue += L'\f';
                    break;
                case L'n':
                    outValue += L'\n';
                    break;
                case L'r':
                    outValue += L'\r';
                    break;
                case L't':
                    outValue += L'\t';
                    break;
                case L'u':
                    if (i + 4 < json.size()) {
                        WCHAR hex[5] = {json[i + 1], json[i + 2], json[i + 3],
                                        json[i + 4], L'\0'};
                        outValue += static_cast<WCHAR>(
                            std::wcstoul(hex, nullptr, 16));
                        i += 4;
                    }
                    break;
                default:
                    outValue += esc;
                    break;
            }
        } else {
            outValue += ch;
        }
        ++i;
    }
    return false;
}

bool ParseUintFieldInRange(const std::wstring& json,
                           size_t rangeStart,
                           size_t rangeEnd,
                           const std::wstring& keyToken,
                           uint32_t& outValue) {
    size_t pos = json.find(keyToken, rangeStart);
    if (pos == std::wstring::npos || pos >= rangeEnd) {
        return false;
    }
    size_t valStart = pos + keyToken.size();
    while (valStart < rangeEnd &&
           (json[valStart] == L' ' || json[valStart] == L'\t')) {
        ++valStart;
    }
    if (valStart >= rangeEnd || json[valStart] < L'0' ||
        json[valStart] > L'9') {
        return false;
    }
    unsigned long parsed = std::wcstoul(json.c_str() + valStart, nullptr, 10);
    outValue = static_cast<uint32_t>(parsed);
    return true;
}

bool ReadUtf8FileText(const std::wstring& path, std::wstring& outText) {
    HANDLE hFile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                               nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL,
                               nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        return false;
    }

    LARGE_INTEGER fileSize64{};
    if (!GetFileSizeEx(hFile, &fileSize64) || fileSize64.QuadPart <= 0 ||
        fileSize64.QuadPart > kMaxJsonLoadBytes) {
        CloseHandle(hFile);
        return false;
    }

    DWORD fileSize = static_cast<DWORD>(fileSize64.QuadPart);
    std::string rawBytes(fileSize, '\0');
    DWORD bytesRead = 0;
    BOOL readOk = ReadFile(hFile, rawBytes.data(), fileSize, &bytesRead, nullptr);
    CloseHandle(hFile);

    if (!readOk || bytesRead == 0) {
        return false;
    }
    rawBytes.resize(bytesRead);

    int wideLen = MultiByteToWideChar(CP_UTF8, 0, rawBytes.data(),
                                      static_cast<int>(rawBytes.size()),
                                      nullptr, 0);
    if (wideLen <= 0) {
        return false;
    }

    outText.assign(static_cast<size_t>(wideLen), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, rawBytes.data(),
                        static_cast<int>(rawBytes.size()), outText.data(),
                        wideLen);
    return true;
}

// ---------------------------------------------------------------------------
// Per-User Storage Management & Persistence
// ---------------------------------------------------------------------------
std::wstring CurrentUserSid() {
    std::wstring result;
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        Wh_Log(L"OpenProcessToken failed, error %lu", GetLastError());
        return result;
    }

    DWORD size = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &size);
    if (size > 0) {
        std::vector<BYTE> buf(size);
        if (GetTokenInformation(token, TokenUser, buf.data(), size, &size)) {
            LPWSTR sid = nullptr;
            const auto* tokenUser =
                reinterpret_cast<const TOKEN_USER*>(buf.data());
            if (ConvertSidToStringSidW(tokenUser->User.Sid, &sid)) {
                result = sid;
                LocalFree(sid);
            } else {
                Wh_Log(L"ConvertSidToStringSidW failed, error %lu",
                       GetLastError());
            }
        } else {
            Wh_Log(L"GetTokenInformation failed, error %lu", GetLastError());
        }
    }

    CloseHandle(token);
    return result;
}

bool EnsureDirectory(const std::wstring& dir, PCWSTR sddl = nullptr) {
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, FALSE};
    PSECURITY_DESCRIPTOR sd = nullptr;
    if (sddl && ConvertStringSecurityDescriptorToSecurityDescriptorW(
                    sddl, SDDL_REVISION_1, &sd, nullptr)) {
        sa.lpSecurityDescriptor = sd;
    } else if (sddl) {
        Wh_Log(L"Couldn't build folder permissions (error %lu); using default",
               GetLastError());
    }

    bool ok = CreateDirectoryW(dir.c_str(), sd ? &sa : nullptr) != FALSE ||
              GetLastError() == ERROR_ALREADY_EXISTS;
    if (!ok) {
        Wh_Log(L"CreateDirectoryW(%s) failed, error %lu", dir.c_str(),
               GetLastError());
    }
    if (sd) {
        LocalFree(sd);
    }
    return ok;
}

bool InitializeStoragePaths() {
    g_storageReady = false;
    g_storageDirectory.clear();
    g_todayJsonPath.clear();
    g_historyDirectory.clear();

    WCHAR basePath[MAX_PATH] = {};
    if (!Wh_GetModStoragePath(basePath, ARRAYSIZE(basePath)) ||
        basePath[0] == L'\0') {
        Wh_Log(L"Wh_GetModStoragePath failed; tracking without persistence");
        return false;
    }

    std::wstring baseDir = basePath;
    if (!EnsureDirectory(baseDir)) {
        return false;
    }

    std::wstring sid = CurrentUserSid();
    if (sid.empty()) {
        Wh_Log(L"CurrentUserSid failed; tracking without persistence");
        return false;
    }

    std::wstring userDir = baseDir + L"\\" + sid;
    std::wstring sddl =
        L"D:P(A;OICI;FA;;;" + sid + L")(A;OICI;FA;;;SY)(A;OICI;FA;;;BA)";
    if (!EnsureDirectory(userDir, sddl.c_str())) {
        return false;
    }

    std::wstring historyDir = userDir + L"\\history";
    if (!EnsureDirectory(historyDir)) {
        return false;
    }

    g_storageDirectory = userDir;
    g_todayJsonPath = userDir + L"\\timetrack_today.json";
    g_historyDirectory = historyDir;
    g_storageReady = true;
    return true;
}

bool SaveDailyStatsSnapshot(const std::wstring& targetPath,
                            const DailyStats& snapshot) {
    if (!g_storageReady || targetPath.empty() || snapshot.dateString.empty()) {
        return false;
    }

    std::vector<AppUsageRecord> sortedApps;
    sortedApps.reserve(snapshot.apps.size());
    for (const auto& pair : snapshot.apps) {
        sortedApps.push_back(pair.second);
    }

    std::sort(sortedApps.begin(), sortedApps.end(),
              [](const AppUsageRecord& a, const AppUsageRecord& b) {
                  return a.activeSeconds > b.activeSeconds;
              });

    std::wostringstream ss;
    ss << L"{\n";
    ss << L"  \"date\": \"" << EscapeJsonString(snapshot.dateString)
       << L"\",\n";
    ss << L"  \"totalScreenTimeSeconds\": " << snapshot.totalScreenTimeSeconds
       << L",\n";
    ss << L"  \"totalScreenTimeFormatted\": \""
       << EscapeJsonString(FormatDuration(snapshot.totalScreenTimeSeconds, true))
       << L"\",\n";
    ss << L"  \"unlockCount\": " << snapshot.unlockCount << L",\n";
    ss << L"  \"lastUpdated\": \""
       << EscapeJsonString(GetCurrentTimestampString()) << L"\",\n";
    ss << L"  \"appCount\": " << sortedApps.size() << L",\n";
    ss << L"  \"apps\": [\n";

    for (size_t i = 0; i < sortedApps.size(); ++i) {
        const auto& app = sortedApps[i];
        ss << L"    {\n";
        ss << L"      \"exe\": \"" << EscapeJsonString(app.exeName) << L"\",\n";
        ss << L"      \"seconds\": " << app.activeSeconds << L",\n";
        ss << L"      \"formatted\": \""
           << EscapeJsonString(FormatDuration(app.activeSeconds)) << L"\",\n";
        ss << L"      \"focusCount\": " << app.focusCount << L"\n";
        ss << L"    }" << (i + 1 < sortedApps.size() ? L"," : L"") << L"\n";
    }

    ss << L"  ]\n";
    ss << L"}\n";

    std::wstring jsonContent = ss.str();
    int utf8Len = WideCharToMultiByte(
        CP_UTF8, 0, jsonContent.data(), static_cast<int>(jsonContent.size()),
        nullptr, 0, nullptr, nullptr);
    if (utf8Len <= 0) {
        return false;
    }

    std::string utf8Buffer(static_cast<size_t>(utf8Len), '\0');
    WideCharToMultiByte(CP_UTF8, 0, jsonContent.data(),
                        static_cast<int>(jsonContent.size()), utf8Buffer.data(),
                        utf8Len, nullptr, nullptr);

    std::wstring tempPath = targetPath + L".tmp";
    HANDLE hFile = CreateFileW(tempPath.c_str(), GENERIC_WRITE, 0, nullptr,
                               CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        return false;
    }

    DWORD bytesWritten = 0;
    BOOL writeOk = WriteFile(hFile, utf8Buffer.data(),
                             static_cast<DWORD>(utf8Buffer.size()),
                             &bytesWritten, nullptr);
    CloseHandle(hFile);

    if (!writeOk || bytesWritten != utf8Buffer.size()) {
        DeleteFileW(tempPath.c_str());
        return false;
    }

    if (!MoveFileExW(tempPath.c_str(), targetPath.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(tempPath.c_str());
        return false;
    }

    return true;
}

void FlushTodayStatsToFile() {
    if (!g_storageReady) {
        return;
    }
    if (SaveDailyStatsSnapshot(g_todayJsonPath, g_dailyStats)) {
        g_statsDirty = false;
    }
}

void LoadRecentHistoryTotals() {
    static constexpr const WCHAR* kDayLetters[7] = {L"Su", L"M",  L"Tu", L"W",
                                                    L"Th", L"F",  L"Sa"};
    static constexpr const WCHAR* kDayShort[7] = {L"Sun", L"Mon", L"Tue", L"Wed",
                                                  L"Thu", L"Fri", L"Sat"};

    SYSTEMTIME nowLocal{};
    GetLocalTime(&nowLocal);
    FILETIME nowFt{};
    SystemTimeToFileTime(&nowLocal, &nowFt);

    ULARGE_INTEGER nowUl{};
    nowUl.LowPart = nowFt.dwLowDateTime;
    nowUl.HighPart = nowFt.dwHighDateTime;

    constexpr ULONGLONG kTicksPerDay = 86400ULL * 10000000ULL;

    for (size_t i = 0; i < 6; ++i) {
        int daysAgo = 6 - static_cast<int>(i);
        ULARGE_INTEGER pastUl = nowUl;
        pastUl.QuadPart -= static_cast<ULONGLONG>(daysAgo) * kTicksPerDay;

        FILETIME pastFt{};
        pastFt.dwLowDateTime = pastUl.LowPart;
        pastFt.dwHighDateTime = pastUl.HighPart;

        SYSTEMTIME pastSt{};
        FileTimeToSystemTime(&pastFt, &pastSt);

        DaySummary& day = g_past6Days[i];
        day.dateString = FormatDateString(pastSt);
        int dow = (pastSt.wDayOfWeek <= 6) ? pastSt.wDayOfWeek : 0;
        day.shortLabel = kDayLetters[dow];

        WCHAR fullBuf[32];
        StringCchPrintfW(fullBuf, ARRAYSIZE(fullBuf), L"%s %u/%u",
                         kDayShort[dow], static_cast<unsigned>(pastSt.wMonth),
                         static_cast<unsigned>(pastSt.wDay));
        day.fullLabel = fullBuf;
        day.totalSeconds = 0;

        if (!g_storageReady) {
            continue;
        }

        std::wstring json;
        std::wstring histPath =
            g_historyDirectory + L"\\" + day.dateString + L".json";
        if (ReadUtf8FileText(histPath, json)) {
            size_t appsPos = json.find(L"\"apps\": [");
            size_t limit =
                (appsPos != std::wstring::npos) ? appsPos : json.size();
            ParseUintFieldInRange(json, 0, limit,
                                  L"\"totalScreenTimeSeconds\":",
                                  day.totalSeconds);
        }
    }
}

void LoadTodayStatsFromFile() {
    std::wstring todayStr = GetCurrentDateString();
    g_dailyStats.dateString = todayStr;
    g_dailyStats.totalScreenTimeSeconds = 0;
    g_dailyStats.unlockCount = 1;
    g_dailyStats.apps.clear();

    if (!g_storageReady) {
        LoadRecentHistoryTotals();
        return;
    }

    std::wstring json;
    if (!ReadUtf8FileText(g_todayJsonPath, json)) {
        LoadRecentHistoryTotals();
        return;
    }

    const std::wstring dateKey = L"\"date\": \"";
    size_t datePos = json.find(dateKey);
    if (datePos != std::wstring::npos) {
        std::wstring fileDate;
        size_t afterQuote = 0;
        if (ParseJsonStringAt(json, datePos + dateKey.size() - 1, fileDate,
                              afterQuote) &&
            IsValidDateString(fileDate) && fileDate != todayStr) {
            std::wstring archivePath =
                g_historyDirectory + L"\\" + fileDate + L".json";
            MoveFileExW(g_todayJsonPath.c_str(), archivePath.c_str(),
                        MOVEFILE_REPLACE_EXISTING);
            LoadRecentHistoryTotals();
            return;
        }
    }

    size_t appsArrayPos = json.find(L"\"apps\": [");
    size_t headerLimit =
        (appsArrayPos != std::wstring::npos) ? appsArrayPos : json.size();
    ParseUintFieldInRange(json, 0, headerLimit,
                          L"\"totalScreenTimeSeconds\":",
                          g_dailyStats.totalScreenTimeSeconds);
    ParseUintFieldInRange(json, 0, headerLimit, L"\"unlockCount\":",
                          g_dailyStats.unlockCount);

    if (appsArrayPos != std::wstring::npos) {
        size_t curPos = appsArrayPos;
        const std::wstring exeKey = L"\"exe\": \"";
        while (true) {
            size_t exePos = json.find(exeKey, curPos);
            if (exePos == std::wstring::npos) {
                break;
            }

            std::wstring exeName;
            size_t exeEnd = 0;
            if (!ParseJsonStringAt(json, exePos + exeKey.size() - 1, exeName,
                                   exeEnd)) {
                break;
            }

            size_t objEnd = json.find(L'}', exeEnd);
            if (objEnd == std::wstring::npos) {
                break;
            }

            uint32_t seconds = 0;
            ParseUintFieldInRange(json, exeEnd, objEnd, L"\"seconds\":",
                                  seconds);

            uint32_t focusCount = 1;
            ParseUintFieldInRange(json, exeEnd, objEnd, L"\"focusCount\":",
                                  focusCount);

            if (!exeName.empty()) {
                std::wstring key = ToLowerAscii(exeName);
                auto& record = g_dailyStats.apps[key];
                record.exeName = exeName;
                record.activeSeconds += seconds;
                record.focusCount += focusCount;
            }

            curPos = objEnd + 1;
        }
    }

    LoadRecentHistoryTotals();
}

// ---------------------------------------------------------------------------
// Friendly App Name & Real Icon Resolution
// ---------------------------------------------------------------------------
std::wstring ReadExeFriendlyName(const std::wstring& exePath,
                                 const std::wstring& exeName) {
    if (_wcsicmp(exeName.c_str(), L"explorer.exe") == 0) {
        return L"File Explorer";
    }
    if (!exePath.empty()) {
        DWORD dummy = 0;
        DWORD verSize = GetFileVersionInfoSizeW(exePath.c_str(), &dummy);
        if (verSize > 0) {
            std::vector<BYTE> buf(verSize);
            if (GetFileVersionInfoW(exePath.c_str(), 0, verSize, buf.data())) {
                struct LangCodePage {
                    WORD language;
                    WORD codePage;
                };
                LangCodePage* trans = nullptr;
                UINT transBytes = 0;
                if (VerQueryValueW(buf.data(), L"\\VarFileInfo\\Translation",
                                   reinterpret_cast<LPVOID*>(&trans),
                                   &transBytes) &&
                    trans && transBytes >= sizeof(LangCodePage)) {
                    const WCHAR* fields[] = {L"FileDescription",
                                             L"ProductName"};
                    for (const WCHAR* field : fields) {
                        WCHAR subBlock[64];
                        StringCchPrintfW(subBlock, ARRAYSIZE(subBlock),
                                         L"\\StringFileInfo\\%04x%04x\\%s",
                                         trans[0].language, trans[0].codePage,
                                         field);
                        LPWSTR val = nullptr;
                        UINT valLen = 0;
                        if (VerQueryValueW(buf.data(), subBlock,
                                           reinterpret_cast<LPVOID*>(&val),
                                           &valLen) &&
                            val && valLen > 1 && val[0] != L'\0') {
                            std::wstring name(val);
                            // Trim trailing whitespace
                            while (!name.empty() &&
                                   std::iswspace(name.back())) {
                                name.pop_back();
                            }
                            if (!name.empty()) {
                                return name;
                            }
                        }
                    }
                }
            }
        }
    }
    return StripExeExtension(exeName);
}

IWICBitmapSource* ConvertHiconToWicBitmap(HICON hIcon) {
    if (!hIcon || !g_wicFactory) {
        return nullptr;
    }

    IWICBitmap* wicBmp = nullptr;
    if (FAILED(g_wicFactory->CreateBitmapFromHICON(hIcon, &wicBmp)) ||
        !wicBmp) {
        return nullptr;
    }

    IWICFormatConverter* converter = nullptr;
    HRESULT hr = g_wicFactory->CreateFormatConverter(&converter);
    if (SUCCEEDED(hr) && converter) {
        hr = converter->Initialize(wicBmp, GUID_WICPixelFormat32bppPBGRA,
                                   WICBitmapDitherTypeNone, nullptr, 0.0,
                                   WICBitmapPaletteTypeCustom);
        wicBmp->Release();
        if (SUCCEEDED(hr)) {
            return converter;
        }
        converter->Release();
        return nullptr;
    }
    wicBmp->Release();
    return nullptr;
}

void UpdateAppMetadataCache(const std::wstring& key,
                            const std::wstring& exeName,
                            const std::wstring& exePath,
                            HWND hwnd) {
    auto& meta = g_appMetaCache[key];
    if (meta.exePath.empty() && !exePath.empty()) {
        meta.exePath = exePath;
    }
    if (meta.friendlyName.empty()) {
        meta.friendlyName = ReadExeFriendlyName(meta.exePath, exeName);
    }

    if (meta.wicIcon || meta.iconAttempted ||
        g_appMetaCache.size() > kMaxCachedIcons) {
        return;
    }

    meta.iconAttempted = true;

    // 1. Try live window icon first (handles UWP apps like WhatsApp/Settings).
    if (hwnd && IsWindow(hwnd)) {
        DWORD_PTR iconRes = 0;
        if (SendMessageTimeoutW(hwnd, WM_GETICON, ICON_BIG, 0,
                                SMTO_ABORTIFHUNG, 60, &iconRes) &&
            iconRes) {
            meta.wicIcon =
                ConvertHiconToWicBitmap(reinterpret_cast<HICON>(iconRes));
        }
        if (!meta.wicIcon) {
            ULONG_PTR clsIcon = GetClassLongPtrW(hwnd, GCLP_HICON);
            if (clsIcon) {
                meta.wicIcon =
                    ConvertHiconToWicBitmap(reinterpret_cast<HICON>(clsIcon));
            }
        }
    }

    // 2. Fallback to executable shell icon.
    if (!meta.wicIcon && !meta.exePath.empty()) {
        SHFILEINFOW sfi{};
        if (SHGetFileInfoW(meta.exePath.c_str(), 0, &sfi, sizeof(sfi),
                           SHGFI_ICON | SHGFI_LARGEICON) &&
            sfi.hIcon) {
            meta.wicIcon = ConvertHiconToWicBitmap(sfi.hIcon);
            DestroyIcon(sfi.hIcon);
        }
    }
}

std::wstring GetFriendlyAppName(const std::wstring& exeName) {
    std::wstring key = ToLowerAscii(exeName);
    auto it = g_appMetaCache.find(key);
    if (it != g_appMetaCache.end() && !it->second.friendlyName.empty()) {
        return it->second.friendlyName;
    }

    // Try resolving from common Windows system path on demand for cached history.
    if (_wcsicmp(exeName.c_str(), L"explorer.exe") == 0) {
        return L"File Explorer";
    }
    return StripExeExtension(exeName);
}

// ---------------------------------------------------------------------------
// Active Window & Process Resolution
// ---------------------------------------------------------------------------
bool GetProcessImageByPid(DWORD pid,
                          std::wstring& outExeName,
                          std::wstring& outFullPath) {
    if (pid == 0) {
        return false;
    }

    HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProcess) {
        return false;
    }

    WCHAR fullPath[1024];
    DWORD pathSize = ARRAYSIZE(fullPath);
    bool ok = false;

    if (QueryFullProcessImageNameW(hProcess, 0, fullPath, &pathSize)) {
        PCWSTR fileName = PathFindFileNameW(fullPath);
        if (fileName && *fileName) {
            outExeName = fileName;
            outFullPath = fullPath;
            ok = true;
        }
    }

    CloseHandle(hProcess);
    return ok;
}

struct UwpChildSearch {
    DWORD hostPid;
    DWORD coreWindowPid;
    HWND coreWindowHwnd;
    DWORD fallbackPid;
    HWND fallbackHwnd;
};

BOOL CALLBACK EnumUwpChildProc(HWND hChild, LPARAM lParam) {
    auto* search = reinterpret_cast<UwpChildSearch*>(lParam);
    DWORD childPid = 0;
    GetWindowThreadProcessId(hChild, &childPid);
    if (childPid == 0 || childPid == search->hostPid) {
        return TRUE;
    }

    WCHAR className[64] = {};
    if (GetClassNameW(hChild, className, ARRAYSIZE(className)) > 0 &&
        wcscmp(className, L"Windows.UI.Core.CoreWindow") == 0) {
        search->coreWindowPid = childPid;
        search->coreWindowHwnd = hChild;
        return FALSE;
    }

    if (search->fallbackPid == 0) {
        search->fallbackPid = childPid;
        search->fallbackHwnd = hChild;
    }
    return TRUE;
}

bool IsIgnoredShellSurface(HWND hwnd, const std::wstring& exeName) {
    if (_wcsicmp(exeName.c_str(), L"LockApp.exe") == 0) {
        return true;
    }
    if (_wcsicmp(exeName.c_str(), L"explorer.exe") == 0) {
        WCHAR cls[64] = {};
        if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) > 0) {
            if (wcscmp(cls, L"Shell_TrayWnd") == 0 ||
                wcscmp(cls, L"NotifyIconOverflowWindow") == 0 ||
                wcscmp(cls, L"TopLevelWindowForOverflowXamlIsland") == 0 ||
                wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0) {
                return true;
            }
        }
    }
    return false;
}

bool ResolveForegroundApp(std::wstring& outExeName,
                          std::wstring& outExePath,
                          HWND& outTargetHwnd) {
    HWND hwnd = GetForegroundWindow();
    if (!hwnd || !IsWindow(hwnd)) {
        return false;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == 0 || pid == GetCurrentProcessId()) {
        return false;
    }

    if (!GetProcessImageByPid(pid, outExeName, outExePath)) {
        return false;
    }

    outTargetHwnd = hwnd;

    if (_wcsicmp(outExeName.c_str(), L"ApplicationFrameHost.exe") == 0) {
        UwpChildSearch search{pid, 0, nullptr, 0, nullptr};
        EnumChildWindows(hwnd, EnumUwpChildProc,
                         reinterpret_cast<LPARAM>(&search));
        DWORD resolvedPid =
            search.coreWindowPid ? search.coreWindowPid : search.fallbackPid;
        if (resolvedPid != 0) {
            std::wstring childName;
            std::wstring childPath;
            if (GetProcessImageByPid(resolvedPid, childName, childPath)) {
                outExeName = childName;
                outExePath = childPath;
                if (search.coreWindowHwnd) {
                    outTargetHwnd = search.coreWindowHwnd;
                } else if (search.fallbackHwnd) {
                    outTargetHwnd = search.fallbackHwnd;
                }
            }
        }
    }

    if (IsIgnoredShellSurface(hwnd, outExeName)) {
        return false;
    }

    return !outExeName.empty();
}

// ---------------------------------------------------------------------------
// User Inactivity & Lock Detection
// ---------------------------------------------------------------------------
bool CheckIsUserIdle(int thresholdSeconds) {
    if (g_isManuallyPaused || g_isSystemSuspended || g_isSessionLocked) {
        return true;
    }

    HDESK hDesk = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS);
    if (!hDesk) {
        return true;
    }
    CloseDesktop(hDesk);

    LASTINPUTINFO lii = {};
    lii.cbSize = sizeof(LASTINPUTINFO);
    if (!GetLastInputInfo(&lii)) {
        return false;
    }

    // GetTickCount() matches LASTINPUTINFO.dwTime (32-bit tick counter).
    DWORD currentTick = GetTickCount();
    DWORD idleMs = currentTick - lii.dwTime;
    return idleMs >= static_cast<DWORD>(thresholdSeconds) * 1000U;
}

// ---------------------------------------------------------------------------
// Tracking Tick
// ---------------------------------------------------------------------------
void OnTrackingTick(uint32_t elapsedSeconds) {
    std::wstring currentDate = GetCurrentDateString();
    if (g_dailyStats.dateString.empty()) {
        g_dailyStats.dateString = currentDate;
    } else if (g_dailyStats.dateString != currentDate) {
        if (g_storageReady && IsValidDateString(g_dailyStats.dateString)) {
            std::wstring archivePath = g_historyDirectory + L"\\" +
                                       g_dailyStats.dateString + L".json";
            SaveDailyStatsSnapshot(archivePath, g_dailyStats);
        }

        g_dailyStats.dateString = currentDate;
        g_dailyStats.totalScreenTimeSeconds = 0;
        g_dailyStats.unlockCount = 1;
        g_dailyStats.apps.clear();
        g_currentActiveAppKey.clear();
        g_currentActiveAppDisplay.clear();

        if (g_storageReady) {
            SaveDailyStatsSnapshot(g_todayJsonPath, g_dailyStats);
        }
        g_statsDirty = false;
        LoadRecentHistoryTotals();
    }

    g_isUserIdle = CheckIsUserIdle(g_settings.idleThresholdSeconds);
    if (g_isUserIdle) {
        return;
    }

    std::wstring activeExe;
    std::wstring activePath;
    HWND targetHwnd = nullptr;
    if (!ResolveForegroundApp(activeExe, activePath, targetHwnd)) {
        return;
    }

    std::wstring activeKey = ToLowerAscii(activeExe);
    UpdateAppMetadataCache(activeKey, activeExe, activePath, targetHwnd);

    g_dailyStats.totalScreenTimeSeconds += elapsedSeconds;

    auto& record = g_dailyStats.apps[activeKey];
    if (record.exeName.empty()) {
        record.exeName = activeExe;
        record.activeSeconds = 0;
        record.focusCount = 0;
    }

    if (activeKey != g_currentActiveAppKey) {
        record.focusCount++;
        record.exeName = activeExe;
        g_currentActiveAppKey = activeKey;
        g_currentActiveAppDisplay = activeExe;
    }

    record.activeSeconds += elapsedSeconds;
    g_statsDirty = true;
}

// ---------------------------------------------------------------------------
// Direct2D / DirectWrite Flyout Rendering
// ---------------------------------------------------------------------------
void ReleaseD2DTargetAndBitmaps() {
    for (auto& pair : g_d2dIconCache) {
        SafeRelease(pair.second);
    }
    g_d2dIconCache.clear();
    SafeRelease(g_renderTarget);
}

void ReleaseTextFormats() {
    SafeRelease(g_fmtTitle);
    SafeRelease(g_fmtSection);
    SafeRelease(g_fmtHeroValue);
    SafeRelease(g_fmtHeroSec);
    SafeRelease(g_fmtRingPct);
    SafeRelease(g_fmtBody);
    SafeRelease(g_fmtBodyBold);
    SafeRelease(g_fmtSmall);
    SafeRelease(g_fmtSmallRight);
    SafeRelease(g_fmtCenterSmall);
    g_textFormatsDpi = 0;
}

bool EnsureGraphicsFactories() {
    if (!g_d2dFactory) {
        if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                     &g_d2dFactory))) {
            return false;
        }
    }
    if (!g_dwriteFactory) {
        if (FAILED(DWriteCreateFactory(
                DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                reinterpret_cast<IUnknown**>(&g_dwriteFactory)))) {
            return false;
        }
    }
    if (!g_wicFactory) {
        CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                         IID_PPV_ARGS(&g_wicFactory));
    }
    return true;
}

bool EnsureTextFormats(UINT dpi) {
    if (!g_dwriteFactory) {
        return false;
    }
    if (g_fmtTitle && g_textFormatsDpi == dpi) {
        return true;
    }
    ReleaseTextFormats();

    auto makeFmt = [&](float sizePt,
                       DWRITE_FONT_WEIGHT weight,
                       DWRITE_TEXT_ALIGNMENT align,
                       DWRITE_PARAGRAPH_ALIGNMENT valign,
                       bool ellipsis,
                       IDWriteTextFormat** out) -> bool {
        HRESULT hr = g_dwriteFactory->CreateTextFormat(
            L"Segoe UI", nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, sizePt, L"", out);
        if (FAILED(hr) || !*out) {
            return false;
        }
        (*out)->SetTextAlignment(align);
        (*out)->SetParagraphAlignment(valign);
        (*out)->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        if (ellipsis) {
            IDWriteInlineObject* trimSign = nullptr;
            if (SUCCEEDED(
                    g_dwriteFactory->CreateEllipsisTrimmingSign(*out,
                                                                &trimSign)) &&
                trimSign) {
                DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0,
                                     0};
                (*out)->SetTrimming(&trim, trimSign);
                trimSign->Release();
            }
        }
        return true;
    };

    bool ok =
        makeFmt(14.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                DWRITE_TEXT_ALIGNMENT_LEADING, DWRITE_PARAGRAPH_ALIGNMENT_CENTER,
                false, &g_fmtTitle) &&
        makeFmt(9.5f, DWRITE_FONT_WEIGHT_BOLD, DWRITE_TEXT_ALIGNMENT_LEADING,
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER, false, &g_fmtSection) &&
        makeFmt(24.0f, DWRITE_FONT_WEIGHT_BOLD, DWRITE_TEXT_ALIGNMENT_LEADING,
                DWRITE_PARAGRAPH_ALIGNMENT_NEAR, false, &g_fmtHeroValue) &&
        makeFmt(11.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                DWRITE_TEXT_ALIGNMENT_LEADING, DWRITE_PARAGRAPH_ALIGNMENT_NEAR,
                false, &g_fmtHeroSec) &&
        makeFmt(13.0f, DWRITE_FONT_WEIGHT_BOLD, DWRITE_TEXT_ALIGNMENT_CENTER,
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER, false, &g_fmtRingPct) &&
        makeFmt(11.0f, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_LEADING,
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true, &g_fmtBody) &&
        makeFmt(11.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                DWRITE_TEXT_ALIGNMENT_LEADING, DWRITE_PARAGRAPH_ALIGNMENT_CENTER,
                true, &g_fmtBodyBold) &&
        makeFmt(9.5f, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_LEADING,
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true, &g_fmtSmall) &&
        makeFmt(9.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                DWRITE_TEXT_ALIGNMENT_TRAILING,
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER, false, &g_fmtSmallRight) &&
        makeFmt(9.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_CENTER,
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER, false, &g_fmtCenterSmall);

    if (ok) {
        g_textFormatsDpi = dpi;
    } else {
        ReleaseTextFormats();
    }
    return ok;
}

ID2D1Bitmap* GetOrCreateD2DIcon(const std::wstring& appKey) {
    if (!g_renderTarget) {
        return nullptr;
    }
    auto d2dIt = g_d2dIconCache.find(appKey);
    if (d2dIt != g_d2dIconCache.end()) {
        return d2dIt->second;
    }

    auto metaIt = g_appMetaCache.find(appKey);
    if (metaIt == g_appMetaCache.end() || !metaIt->second.wicIcon) {
        return nullptr;
    }

    ID2D1Bitmap* bmp = nullptr;
    if (SUCCEEDED(g_renderTarget->CreateBitmapFromWicBitmap(
            metaIt->second.wicIcon, nullptr, &bmp)) &&
        bmp) {
        g_d2dIconCache[appKey] = bmp;
        return bmp;
    }
    return nullptr;
}

void DrawArcRing(ID2D1RenderTarget* rt,
                 D2D1_POINT_2F center,
                 float radius,
                 float thickness,
                 float fraction,
                 const D2D1_COLOR_F& color) {
    if (fraction <= 0.001f || !g_d2dFactory) {
        return;
    }
    if (fraction >= 0.999f) {
        ID2D1SolidColorBrush* brush = nullptr;
        if (SUCCEEDED(rt->CreateSolidColorBrush(color, &brush)) && brush) {
            rt->DrawEllipse(D2D1_ELLIPSE{center, radius, radius}, brush,
                            thickness);
            brush->Release();
        }
        return;
    }

    constexpr float kPi = 3.1415926535f;
    float startAngle = -kPi * 0.5f;
    float sweep = std::clamp(fraction, 0.0f, 1.0f) * 2.0f * kPi;
    float endAngle = startAngle + sweep;

    D2D1_POINT_2F startPt{center.x + radius * std::cos(startAngle),
                          center.y + radius * std::sin(startAngle)};
    D2D1_POINT_2F endPt{center.x + radius * std::cos(endAngle),
                        center.y + radius * std::sin(endAngle)};

    ID2D1PathGeometry* geo = nullptr;
    if (FAILED(g_d2dFactory->CreatePathGeometry(&geo)) || !geo) {
        return;
    }

    ID2D1GeometrySink* sink = nullptr;
    if (SUCCEEDED(geo->Open(&sink)) && sink) {
        sink->BeginFigure(startPt, D2D1_FIGURE_BEGIN_HOLLOW);
        D2D1_ARC_SEGMENT arc{};
        arc.point = endPt;
        arc.size = D2D1_SIZE_F{radius, radius};
        arc.rotationAngle = 0.0f;
        arc.sweepDirection = D2D1_SWEEP_DIRECTION_CLOCKWISE;
        arc.arcSize =
            (sweep > kPi) ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL;
        sink->AddArc(arc);
        sink->EndFigure(D2D1_FIGURE_END_OPEN);
        sink->Close();
        sink->Release();
    }

    ID2D1SolidColorBrush* brush = nullptr;
    ID2D1StrokeStyle* strokeStyle = nullptr;
    D2D1_STROKE_STYLE_PROPERTIES strokeProps{};
    strokeProps.startCap = D2D1_CAP_STYLE_ROUND;
    strokeProps.endCap = D2D1_CAP_STYLE_ROUND;
    g_d2dFactory->CreateStrokeStyle(&strokeProps, nullptr, 0, &strokeStyle);

    if (SUCCEEDED(rt->CreateSolidColorBrush(color, &brush)) && brush) {
        rt->DrawGeometry(geo, brush, thickness, strokeStyle);
        brush->Release();
    }
    if (strokeStyle) {
        strokeStyle->Release();
    }
    geo->Release();
}

void DrawTextBox(ID2D1RenderTarget* rt,
                 const std::wstring& text,
                 IDWriteTextFormat* fmt,
                 const D2D1_RECT_F& rect,
                 const D2D1_COLOR_F& color) {
    if (!fmt || text.empty()) {
        return;
    }
    ID2D1SolidColorBrush* brush = nullptr;
    if (SUCCEEDED(rt->CreateSolidColorBrush(color, &brush)) && brush) {
        rt->DrawText(text.c_str(), static_cast<UINT32>(text.size()), fmt, rect,
                     brush);
        brush->Release();
    }
}

void DrawHeaderIcons(ID2D1RenderTarget* rt,
                     const ThemePalette& pal,
                     const D2D1_RECT_F& pauseRect,
                     const D2D1_RECT_F& folderRect) {
    ID2D1SolidColorBrush* hoverBrush = nullptr;
    ID2D1SolidColorBrush* iconBrush = nullptr;
    rt->CreateSolidColorBrush(pal.hoverBg, &hoverBrush);
    rt->CreateSolidColorBrush(pal.textSecondary, &iconBrush);

    if (g_hoverPauseBtn && hoverBrush) {
        rt->FillRoundedRectangle(D2D1_ROUNDED_RECT{pauseRect, 6.0f, 6.0f},
                                 hoverBrush);
    }
    if (iconBrush) {
        float cx = (pauseRect.left + pauseRect.right) * 0.5f;
        float cy = (pauseRect.top + pauseRect.bottom) * 0.5f;
        if (g_isManuallyPaused && g_d2dFactory) {
            // Play triangle
            ID2D1PathGeometry* tri = nullptr;
            if (SUCCEEDED(g_d2dFactory->CreatePathGeometry(&tri)) && tri) {
                ID2D1GeometrySink* sink = nullptr;
                if (SUCCEEDED(tri->Open(&sink)) && sink) {
                    sink->BeginFigure(D2D1_POINT_2F{cx - 3.5f, cy - 5.0f},
                                      D2D1_FIGURE_BEGIN_FILLED);
                    sink->AddLine(D2D1_POINT_2F{cx + 5.5f, cy});
                    sink->AddLine(D2D1_POINT_2F{cx - 3.5f, cy + 5.0f});
                    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                    sink->Close();
                    sink->Release();
                }
                ID2D1SolidColorBrush* playBrush = nullptr;
                if (SUCCEEDED(rt->CreateSolidColorBrush(pal.emerald,
                                                        &playBrush)) &&
                    playBrush) {
                    rt->FillGeometry(tri, playBrush);
                    playBrush->Release();
                }
                tri->Release();
            }
        } else {
            // Pause bars
            rt->FillRoundedRectangle(
                D2D1_ROUNDED_RECT{{cx - 4.0f, cy - 5.0f, cx - 1.5f, cy + 5.0f},
                                  1.0f,
                                  1.0f},
                iconBrush);
            rt->FillRoundedRectangle(
                D2D1_ROUNDED_RECT{{cx + 1.5f, cy - 5.0f, cx + 4.0f, cy + 5.0f},
                                  1.0f,
                                  1.0f},
                iconBrush);
        }
    }

    if (g_hoverFolderBtn && hoverBrush) {
        rt->FillRoundedRectangle(D2D1_ROUNDED_RECT{folderRect, 6.0f, 6.0f},
                                 hoverBrush);
    }
    if (iconBrush) {
        float cx = (folderRect.left + folderRect.right) * 0.5f;
        float cy = (folderRect.top + folderRect.bottom) * 0.5f;
        D2D1_RECT_F body{cx - 6.0f, cy - 3.0f, cx + 6.0f, cy + 5.0f};
        rt->DrawRoundedRectangle(D2D1_ROUNDED_RECT{body, 1.5f, 1.5f}, iconBrush,
                                 1.4f);
        rt->FillRectangle(
            D2D1_RECT_F{cx - 6.0f, cy - 5.0f, cx - 0.5f, cy - 3.0f}, iconBrush);
    }

    SafeRelease(hoverBrush);
    SafeRelease(iconBrush);
}

std::vector<AppUsageRecord> GetSortedTodayApps() {
    std::vector<AppUsageRecord> sorted;
    sorted.reserve(g_dailyStats.apps.size());
    for (const auto& pair : g_dailyStats.apps) {
        if (pair.second.activeSeconds > 0) {
            sorted.push_back(pair.second);
        }
    }
    std::sort(sorted.begin(), sorted.end(),
              [](const AppUsageRecord& a, const AppUsageRecord& b) {
                  return a.activeSeconds > b.activeSeconds;
              });
    return sorted;
}

float ComputeFlyoutHeightDip(size_t appCount) {
    int visibleRows = (std::min)(
        kMaxVisibleAppRows, static_cast<int>((std::max)(size_t{1}, appCount)));
    float appsInnerHeight =
        30.0f + visibleRows * kAppRowHeightDip +
        (std::max)(0, visibleRows - 1) * kAppRowGapDip + 4.0f;
    float appsCardHeight = kCardPadDip * 2.0f + appsInnerHeight;

    return kOuterPadDip * 2.0f + kHeaderHeightDip + kCardGapDip +
           kHeroCardHeightDip + kCardGapDip + kChartCardHeightDip +
           kCardGapDip + appsCardHeight + kCardGapDip + kFooterHeightDip;
}

void UpdateFlyoutDwmChrome(HWND hwnd, const ThemePalette& pal) {
    BOOL dark = pal.isDark ? TRUE : FALSE;
    DwmSetWindowAttribute(hwnd, kDwmwaUseImmersiveDarkMode, &dark, sizeof(dark));
    DWORD corner = kDwmwcpRound;
    DwmSetWindowAttribute(hwnd, kDwmwaWindowCornerPreference, &corner,
                          sizeof(corner));
    DwmSetWindowAttribute(hwnd, kDwmwaBorderColor, &pal.dwmBorder,
                          sizeof(pal.dwmBorder));
}

void RenderFlyout(HWND hwnd) {
    if (!EnsureGraphicsFactories()) {
        return;
    }
    UINT dpi = GetDpiForWindow(hwnd);
    if (dpi == 0) {
        dpi = 96;
    }
    g_flyoutDpiScale = dpi / 96.0f;
    if (!EnsureTextFormats(dpi)) {
        return;
    }

    RECT rcClient{};
    GetClientRect(hwnd, &rcClient);
    D2D1_SIZE_U pixelSize{
        static_cast<UINT32>((std::max)(1L, rcClient.right - rcClient.left)),
        static_cast<UINT32>((std::max)(1L, rcClient.bottom - rcClient.top))};

    if (!g_renderTarget) {
        D2D1_RENDER_TARGET_PROPERTIES rtProps{};
        rtProps.type = D2D1_RENDER_TARGET_TYPE_DEFAULT;
        rtProps.dpiX = static_cast<float>(dpi);
        rtProps.dpiY = static_cast<float>(dpi);

        D2D1_HWND_RENDER_TARGET_PROPERTIES hwndProps{};
        hwndProps.hwnd = hwnd;
        hwndProps.pixelSize = pixelSize;

        if (FAILED(g_d2dFactory->CreateHwndRenderTarget(rtProps, hwndProps,
                                                        &g_renderTarget)) ||
            !g_renderTarget) {
            return;
        }
    } else {
        g_renderTarget->Resize(pixelSize);
    }

    if (g_resetConfirmArmed && GetTickCount64() > g_resetArmExpiresMs) {
        g_resetConfirmArmed = false;
    }

    ThemePalette pal = GetActivePalette();
    UpdateFlyoutDwmChrome(hwnd, pal);

    auto sortedApps = GetSortedTodayApps();
    int totalApps = static_cast<int>(sortedApps.size());
    int maxOffset = (std::max)(0, totalApps - kMaxVisibleAppRows);
    g_appScrollOffset = std::clamp(g_appScrollOffset, 0, maxOffset);

    ID2D1SolidColorBrush* cardBrush = nullptr;
    ID2D1SolidColorBrush* borderBrush = nullptr;
    ID2D1SolidColorBrush* trackBrush = nullptr;
    ID2D1SolidColorBrush* hoverBrush = nullptr;
    ID2D1SolidColorBrush* accentBrush = nullptr;
    g_renderTarget->CreateSolidColorBrush(pal.card, &cardBrush);
    g_renderTarget->CreateSolidColorBrush(pal.cardBorder, &borderBrush);
    g_renderTarget->CreateSolidColorBrush(pal.trackBg, &trackBrush);
    g_renderTarget->CreateSolidColorBrush(pal.hoverBg, &hoverBrush);
    g_renderTarget->CreateSolidColorBrush(pal.accentPrimary, &accentBrush);

    g_renderTarget->BeginDraw();
    g_renderTarget->Clear(pal.canvas);

    const float contentWidth = kFlyoutWidthDip - kOuterPadDip * 2.0f;
    float y = kOuterPadDip;

    // 1. Header Bar
    {
        // Mini clock icon badge
        D2D1_POINT_2F iconCenter{kOuterPadDip + 10.0f,
                                 y + kHeaderHeightDip * 0.5f};
        if (accentBrush) {
            g_renderTarget->DrawEllipse(D2D1_ELLIPSE{iconCenter, 8.0f, 8.0f},
                                        accentBrush, 2.0f);
            g_renderTarget->DrawLine(
                iconCenter, D2D1_POINT_2F{iconCenter.x, iconCenter.y - 4.2f},
                accentBrush, 1.8f);
            g_renderTarget->DrawLine(
                iconCenter, D2D1_POINT_2F{iconCenter.x + 3.5f, iconCenter.y},
                accentBrush, 1.8f);
        }

        DrawTextBox(g_renderTarget, L"TimeTrack", g_fmtTitle,
                    D2D1_RECT_F{kOuterPadDip + 26.0f, y, kOuterPadDip + 130.0f,
                                y + kHeaderHeightDip},
                    pal.textPrimary);

        // Status pill
        std::wstring statusLabel = L"Active";
        D2D1_COLOR_F statusColor = pal.emerald;
        if (g_isManuallyPaused) {
            statusLabel = L"Paused";
            statusColor = pal.amber;
        } else if (g_isUserIdle) {
            statusLabel = L"Idle";
            statusColor = pal.amber;
        }

        D2D1_RECT_F pillRect{kOuterPadDip + 120.0f, y + 7.0f,
                             kOuterPadDip + 184.0f, y + kHeaderHeightDip - 7.0f};
        if (trackBrush) {
            g_renderTarget->FillRoundedRectangle(
                D2D1_ROUNDED_RECT{pillRect, 10.0f, 10.0f}, trackBrush);
        }
        ID2D1SolidColorBrush* dotBrush = nullptr;
        if (SUCCEEDED(g_renderTarget->CreateSolidColorBrush(statusColor,
                                                            &dotBrush)) &&
            dotBrush) {
            g_renderTarget->FillEllipse(
                D2D1_ELLIPSE{D2D1_POINT_2F{pillRect.left + 11.0f,
                                           (pillRect.top + pillRect.bottom) * 0.5f},
                             3.2f, 3.2f},
                dotBrush);
            dotBrush->Release();
        }
        DrawTextBox(g_renderTarget, statusLabel, g_fmtSmall,
                    D2D1_RECT_F{pillRect.left + 18.0f, pillRect.top,
                                pillRect.right - 4.0f, pillRect.bottom},
                    pal.textSecondary);

        float rightEdge = kOuterPadDip + contentWidth;
        g_folderBtnRect = D2D1_RECT_F{rightEdge - 28.0f, y + 3.0f, rightEdge,
                                      y + kHeaderHeightDip - 3.0f};
        g_pauseBtnRect =
            D2D1_RECT_F{rightEdge - 62.0f, y + 3.0f, rightEdge - 34.0f,
                        y + kHeaderHeightDip - 3.0f};
        DrawHeaderIcons(g_renderTarget, pal, g_pauseBtnRect, g_folderBtnRect);
    }

    y += kHeaderHeightDip + kCardGapDip;

    // 2. Hero Card (Ring + Today Total + Unlocks + vs Yesterday)
    {
        D2D1_RECT_F heroCard{kOuterPadDip, y, kOuterPadDip + contentWidth,
                             y + kHeroCardHeightDip};
        if (cardBrush) {
            g_renderTarget->FillRoundedRectangle(
                D2D1_ROUNDED_RECT{heroCard, kCardRadiusDip, kCardRadiusDip},
                cardBrush);
        }
        if (borderBrush) {
            g_renderTarget->DrawRoundedRectangle(
                D2D1_ROUNDED_RECT{heroCard, kCardRadiusDip, kCardRadiusDip},
                borderBrush, 1.0f);
        }

        // Radial Progress Ring
        const float ringRadius = 34.0f;
        D2D1_POINT_2F ringCenter{heroCard.left + kCardPadDip + 40.0f,
                                 heroCard.top + kHeroCardHeightDip * 0.5f};
        if (trackBrush) {
            g_renderTarget->DrawEllipse(
                D2D1_ELLIPSE{ringCenter, ringRadius, ringRadius}, trackBrush,
                7.0f);
        }

        uint32_t totalSec = g_dailyStats.totalScreenTimeSeconds;
        uint32_t goalSec =
            static_cast<uint32_t>((std::max)(0, g_settings.dailyGoalMinutes)) *
            60U;
        float progress = 0.0f;
        D2D1_COLOR_F ringColor = pal.accentPrimary;
        std::wstring ringText;

        if (goalSec > 0) {
            progress = static_cast<float>(totalSec) / static_cast<float>(goalSec);
            uint32_t pct = static_cast<uint32_t>(std::lround(progress * 100.0f));
            if (progress >= 1.0f) {
                ringColor = pal.coral;
            } else if (progress >= 0.8f) {
                ringColor = pal.amber;
            }
            WCHAR pctBuf[16];
            StringCchPrintfW(pctBuf, ARRAYSIZE(pctBuf), L"%u%%", pct);
            ringText = pctBuf;
        } else {
            progress = (totalSec > 0) ? 1.0f : 0.0f;
            WCHAR appBuf[16];
            StringCchPrintfW(appBuf, ARRAYSIZE(appBuf), L"%zu",
                             sortedApps.size());
            ringText = appBuf;
        }

        DrawArcRing(g_renderTarget, ringCenter, ringRadius, 7.0f,
                    (std::min)(1.0f, progress), ringColor);
        DrawTextBox(
            g_renderTarget, ringText, g_fmtRingPct,
            D2D1_RECT_F{ringCenter.x - 28.0f, ringCenter.y - 16.0f,
                        ringCenter.x + 28.0f, ringCenter.y + 4.0f},
            pal.textPrimary);
        DrawTextBox(
            g_renderTarget, (goalSec > 0) ? L"OF GOAL" : L"APPS",
            g_fmtCenterSmall,
            D2D1_RECT_F{ringCenter.x - 28.0f, ringCenter.y + 4.0f,
                        ringCenter.x + 28.0f, ringCenter.y + 20.0f},
            pal.textMuted);

        // Right metrics column
        float colLeft = heroCard.left + kCardPadDip + 96.0f;
        float colRight = heroCard.right - kCardPadDip;
        DrawTextBox(g_renderTarget, L"TODAY'S SCREEN TIME", g_fmtSection,
                    D2D1_RECT_F{colLeft, heroCard.top + 13.0f, colRight,
                                heroCard.top + 28.0f},
                    pal.textMuted);

        // Split main h/m and live seconds
        uint32_t hrs = totalSec / 3600;
        uint32_t mins = (totalSec % 3600) / 60;
        uint32_t secs = totalSec % 60;
        WCHAR mainTimeBuf[32];
        WCHAR secBuf[16];
        if (hrs > 0) {
            StringCchPrintfW(mainTimeBuf, ARRAYSIZE(mainTimeBuf), L"%uh %um",
                             hrs, mins);
            StringCchPrintfW(secBuf, ARRAYSIZE(secBuf), L"%02us", secs);
        } else {
            StringCchPrintfW(mainTimeBuf, ARRAYSIZE(mainTimeBuf), L"%um", mins);
            StringCchPrintfW(secBuf, ARRAYSIZE(secBuf), L"%02us", secs);
        }

        DrawTextBox(g_renderTarget, mainTimeBuf, g_fmtHeroValue,
                    D2D1_RECT_F{colLeft, heroCard.top + 29.0f, colRight - 40.0f,
                                heroCard.top + 64.0f},
                    pal.textPrimary);

        // Measure main time width via IDWriteTextLayout to place seconds neatly
        float secLeft = colLeft + 74.0f;
        if (g_dwriteFactory && g_fmtHeroValue) {
            IDWriteTextLayout* layout = nullptr;
            if (SUCCEEDED(g_dwriteFactory->CreateTextLayout(
                    mainTimeBuf,
                    static_cast<UINT32>(wcslen(mainTimeBuf)), g_fmtHeroValue,
                    colRight - colLeft, 40.0f, &layout)) &&
                layout) {
                DWRITE_TEXT_METRICS metrics{};
                if (SUCCEEDED(layout->GetMetrics(&metrics))) {
                    secLeft = colLeft + metrics.width + 6.0f;
                }
                layout->Release();
            }
        }
        DrawTextBox(g_renderTarget, secBuf, g_fmtHeroSec,
                    D2D1_RECT_F{secLeft, heroCard.top + 43.0f, colRight,
                                heroCard.top + 64.0f},
                    pal.textSecondary);

        // Sub-row: Unlocks + vs Yesterday
        WCHAR unlockBuf[32];
        StringCchPrintfW(unlockBuf, ARRAYSIZE(unlockBuf), L"%u %s",
                         g_dailyStats.unlockCount,
                         (g_dailyStats.unlockCount == 1) ? L"unlock"
                                                         : L"unlocks");

        uint32_t ydaySec = g_past6Days[5].totalSeconds;
        std::wstring deltaText = L"No prior day";
        D2D1_COLOR_F deltaColor = pal.textMuted;
        if (ydaySec > 0) {
            if (totalSec <= ydaySec) {
                uint32_t diff = ydaySec - totalSec;
                deltaText = L"-" + FormatDuration(diff) + L" vs yday";
                deltaColor = pal.emerald;
            } else {
                uint32_t diff = totalSec - ydaySec;
                deltaText = L"+" + FormatDuration(diff) + L" vs yday";
                deltaColor = pal.amber;
            }
        }

        DrawTextBox(g_renderTarget, unlockBuf, g_fmtSmall,
                    D2D1_RECT_F{colLeft, heroCard.top + 67.0f, colLeft + 84.0f,
                                heroCard.top + 84.0f},
                    pal.textSecondary);
        DrawTextBox(g_renderTarget, deltaText, g_fmtSmall,
                    D2D1_RECT_F{colLeft + 84.0f, heroCard.top + 67.0f, colRight,
                                heroCard.top + 84.0f},
                    deltaColor);

        std::wstring goalText = (goalSec > 0)
                                    ? (L"Goal: " + FormatDuration(goalSec))
                                    : L"Daily goal disabled";
        DrawTextBox(g_renderTarget, goalText, g_fmtSmall,
                    D2D1_RECT_F{colLeft, heroCard.top + 85.0f, colRight,
                                heroCard.top + 102.0f},
                    pal.textMuted);
    }

    y += kHeroCardHeightDip + kCardGapDip;

    // 3. Last 7 Days Bar Chart Card
    {
        D2D1_RECT_F chartCard{kOuterPadDip, y, kOuterPadDip + contentWidth,
                              y + kChartCardHeightDip};
        if (cardBrush) {
            g_renderTarget->FillRoundedRectangle(
                D2D1_ROUNDED_RECT{chartCard, kCardRadiusDip, kCardRadiusDip},
                cardBrush);
        }
        if (borderBrush) {
            g_renderTarget->DrawRoundedRectangle(
                D2D1_ROUNDED_RECT{chartCard, kCardRadiusDip, kCardRadiusDip},
                borderBrush, 1.0f);
        }

        std::array<DaySummary, 7> week;
        for (size_t i = 0; i < 6; ++i) {
            week[i] = g_past6Days[i];
        }
        week[6].dateString = g_dailyStats.dateString;
        week[6].shortLabel = L"Today";
        week[6].fullLabel = L"Today";
        week[6].totalSeconds = g_dailyStats.totalScreenTimeSeconds;

        uint32_t sumSec = 0;
        uint32_t maxSec = 600;  // 10m floor so empty chart scales sensibly
        uint32_t goalSec =
            static_cast<uint32_t>((std::max)(0, g_settings.dailyGoalMinutes)) *
            60U;
        if (goalSec > 0) {
            maxSec = (std::max)(maxSec, goalSec);
        }
        for (const auto& d : week) {
            sumSec += d.totalSeconds;
            maxSec = (std::max)(maxSec, d.totalSeconds);
        }
        uint32_t avgSec = sumSec / 7;

        DrawTextBox(g_renderTarget, L"LAST 7 DAYS", g_fmtSection,
                    D2D1_RECT_F{chartCard.left + kCardPadDip,
                                chartCard.top + 10.0f,
                                chartCard.left + 140.0f, chartCard.top + 26.0f},
                    pal.textMuted);

        std::wstring chartRightLabel;
        D2D1_COLOR_F chartRightColor = pal.textSecondary;
        if (g_hoveredBarIndex >= 0 && g_hoveredBarIndex < 7) {
            const auto& hd = week[static_cast<size_t>(g_hoveredBarIndex)];
            chartRightLabel =
                hd.fullLabel + L": " + FormatDuration(hd.totalSeconds);
            chartRightColor = pal.accentPrimary;
        } else {
            chartRightLabel = L"7d avg: " + FormatDuration(avgSec);
        }
        DrawTextBox(g_renderTarget, chartRightLabel, g_fmtSmallRight,
                    D2D1_RECT_F{chartCard.left + 130.0f, chartCard.top + 10.0f,
                                chartCard.right - kCardPadDip,
                                chartCard.top + 26.0f},
                    chartRightColor);

        float plotLeft = chartCard.left + kCardPadDip;
        float plotRight = chartCard.right - kCardPadDip;
        float plotTop = chartCard.top + 34.0f;
        float plotBottom = chartCard.bottom - 26.0f;
        float plotHeight = plotBottom - plotTop;
        float slotWidth = (plotRight - plotLeft) / 7.0f;
        float barWidth = 26.0f;

        // Subtle dashed reference line (goal if set, else 7-day average)
        uint32_t refSec = (goalSec > 0) ? goalSec : avgSec;
        if (refSec > 0 && g_d2dFactory) {
            float refRatio =
                std::clamp(static_cast<float>(refSec) / maxSec, 0.0f, 1.0f);
            float refY = plotBottom - refRatio * plotHeight;
            ID2D1StrokeStyle* dashed = nullptr;
            D2D1_STROKE_STYLE_PROPERTIES dsp{};
            dsp.dashStyle = D2D1_DASH_STYLE_DASH;
            g_d2dFactory->CreateStrokeStyle(&dsp, nullptr, 0, &dashed);
            ID2D1SolidColorBrush* refBrush = nullptr;
            if (SUCCEEDED(g_renderTarget->CreateSolidColorBrush(pal.textMuted,
                                                                &refBrush)) &&
                refBrush) {
                refBrush->SetOpacity(0.45f);
                g_renderTarget->DrawLine(D2D1_POINT_2F{plotLeft, refY},
                                         D2D1_POINT_2F{plotRight, refY},
                                         refBrush, 1.0f, dashed);
                refBrush->Release();
            }
            if (dashed) {
                dashed->Release();
            }
        }

        for (size_t i = 0; i < 7; ++i) {
            float cx = plotLeft + slotWidth * (static_cast<float>(i) + 0.5f);
            float barLeft = cx - barWidth * 0.5f;
            float barRight = cx + barWidth * 0.5f;

            g_chartBarRects[i] =
                D2D1_RECT_F{barLeft - 4.0f, plotTop, barRight + 4.0f,
                            chartCard.bottom - 6.0f};

            bool isHovered = (g_hoveredBarIndex == static_cast<int>(i));
            if (isHovered && hoverBrush) {
                g_renderTarget->FillRoundedRectangle(
                    D2D1_ROUNDED_RECT{
                        D2D1_RECT_F{barLeft - 3.0f, plotTop - 2.0f,
                                    barRight + 3.0f, plotBottom + 2.0f},
                        5.0f, 5.0f},
                    hoverBrush);
            }

            float ratio =
                static_cast<float>(week[i].totalSeconds) / maxSec;
            float barH = (week[i].totalSeconds > 0)
                             ? (std::max)(4.0f, ratio * plotHeight)
                             : 3.0f;
            D2D1_RECT_F barRect{barLeft, plotBottom - barH, barRight,
                                plotBottom};

            D2D1_COLOR_F barColor = pal.barMuted;
            if (i == 6) {
                barColor = (goalSec > 0 && week[i].totalSeconds >= goalSec)
                               ? pal.coral
                               : pal.accentPrimary;
            } else if (isHovered) {
                barColor = pal.accentSecondary;
            } else if (week[i].totalSeconds == 0) {
                barColor = pal.trackBg;
            }

            ID2D1SolidColorBrush* barBrush = nullptr;
            if (SUCCEEDED(g_renderTarget->CreateSolidColorBrush(barColor,
                                                                &barBrush)) &&
                barBrush) {
                g_renderTarget->FillRoundedRectangle(
                    D2D1_ROUNDED_RECT{barRect, 4.0f, 4.0f}, barBrush);
                barBrush->Release();
            }

            DrawTextBox(g_renderTarget, week[i].shortLabel, g_fmtCenterSmall,
                        D2D1_RECT_F{barLeft - 6.0f, plotBottom + 4.0f,
                                    barRight + 6.0f, chartCard.bottom - 6.0f},
                        (i == 6 || isHovered) ? pal.textPrimary : pal.textMuted);
        }
    }

    y += kChartCardHeightDip + kCardGapDip;

    // 4. Top Apps Today Card
    {
        int visibleRows = (std::min)(
            kMaxVisibleAppRows, static_cast<int>((std::max)(size_t{1},
                                                            sortedApps.size())));
        float appsInnerHeight =
            30.0f + visibleRows * kAppRowHeightDip +
            (std::max)(0, visibleRows - 1) * kAppRowGapDip + 4.0f;
        float appsCardHeight = kCardPadDip * 2.0f + appsInnerHeight;

        D2D1_RECT_F appsCard{kOuterPadDip, y, kOuterPadDip + contentWidth,
                             y + appsCardHeight};
        if (cardBrush) {
            g_renderTarget->FillRoundedRectangle(
                D2D1_ROUNDED_RECT{appsCard, kCardRadiusDip, kCardRadiusDip},
                cardBrush);
        }
        if (borderBrush) {
            g_renderTarget->DrawRoundedRectangle(
                D2D1_ROUNDED_RECT{appsCard, kCardRadiusDip, kCardRadiusDip},
                borderBrush, 1.0f);
        }

        DrawTextBox(g_renderTarget, L"TOP APPS TODAY", g_fmtSection,
                    D2D1_RECT_F{appsCard.left + kCardPadDip,
                                appsCard.top + 11.0f,
                                appsCard.left + 160.0f, appsCard.top + 27.0f},
                    pal.textMuted);

        WCHAR countBuf[48];
        if (totalApps > kMaxVisibleAppRows) {
            StringCchPrintfW(countBuf, ARRAYSIZE(countBuf),
                             L"%d-%d of %d apps", g_appScrollOffset + 1,
                             (std::min)(totalApps,
                                        g_appScrollOffset + kMaxVisibleAppRows),
                             totalApps);
        } else {
            StringCchPrintfW(countBuf, ARRAYSIZE(countBuf), L"%d %s",
                             totalApps, (totalApps == 1) ? L"app" : L"apps");
        }
        DrawTextBox(g_renderTarget, countBuf, g_fmtSmallRight,
                    D2D1_RECT_F{appsCard.left + 160.0f, appsCard.top + 11.0f,
                                appsCard.right - kCardPadDip,
                                appsCard.top + 27.0f},
                    pal.textMuted);

        float rowLeft = appsCard.left + kCardPadDip;
        float rowRight = appsCard.right - kCardPadDip;
        float rowY = appsCard.top + kCardPadDip + 28.0f;
        g_appsListRect =
            D2D1_RECT_F{appsCard.left, rowY, appsCard.right,
                        appsCard.bottom - kCardPadDip};
        g_visibleAppRowsRendered = 0;

        if (sortedApps.empty()) {
            DrawTextBox(
                g_renderTarget,
                L"Use any application to start building today's breakdown.",
                g_fmtSmall,
                D2D1_RECT_F{rowLeft, rowY, rowRight, rowY + kAppRowHeightDip},
                pal.textSecondary);
        } else {
            uint32_t maxAppSec = (std::max)(1U, sortedApps[0].activeSeconds);
            uint32_t totalScreenSec =
                (std::max)(1U, g_dailyStats.totalScreenTimeSeconds);

            for (int r = 0; r < visibleRows; ++r) {
                int idx = g_appScrollOffset + r;
                if (idx >= totalApps) {
                    break;
                }
                g_visibleAppRowsRendered++;
                const auto& app = sortedApps[static_cast<size_t>(idx)];
                std::wstring appKey = ToLowerAscii(app.exeName);
                std::wstring friendly = GetFriendlyAppName(app.exeName);
                D2D1_COLOR_F rankColor =
                    AppRankColor(static_cast<size_t>(idx), pal);

                D2D1_RECT_F rowRect{rowLeft - 4.0f, rowY - 2.0f,
                                    rowRight + 4.0f,
                                    rowY + kAppRowHeightDip - 2.0f};
                bool rowHovered = (g_hoveredAppRow == r);
                if (rowHovered && hoverBrush) {
                    g_renderTarget->FillRoundedRectangle(
                        D2D1_ROUNDED_RECT{rowRect, 8.0f, 8.0f}, hoverBrush);
                }

                // App icon (24x24) or styled monogram tile
                D2D1_RECT_F iconRect{rowLeft, rowY + 6.0f, rowLeft + 24.0f,
                                     rowY + 30.0f};
                ID2D1Bitmap* iconBmp = GetOrCreateD2DIcon(appKey);
                if (iconBmp) {
                    g_renderTarget->DrawBitmap(
                        iconBmp, iconRect, 1.0f,
                        D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                } else {
                    ID2D1SolidColorBrush* tileBrush = nullptr;
                    D2D1_COLOR_F tileFill = rankColor;
                    tileFill.a = 0.22f;
                    if (SUCCEEDED(g_renderTarget->CreateSolidColorBrush(
                            tileFill, &tileBrush)) &&
                        tileBrush) {
                        g_renderTarget->FillRoundedRectangle(
                            D2D1_ROUNDED_RECT{iconRect, 6.0f, 6.0f}, tileBrush);
                        tileBrush->Release();
                    }
                    std::wstring initial =
                        friendly.empty() ? L"?" : friendly.substr(0, 1);
                    initial[0] = static_cast<WCHAR>(std::towupper(initial[0]));
                    DrawTextBox(g_renderTarget, initial, g_fmtCenterSmall,
                                iconRect, rankColor);
                }

                float textLeft = rowLeft + 34.0f;
                float textRight = rowRight;

                uint32_t sharePct = static_cast<uint32_t>(std::lround(
                    (static_cast<double>(app.activeSeconds) * 100.0) /
                    totalScreenSec));
                WCHAR statBuf[64];
                if (rowHovered) {
                    StringCchPrintfW(statBuf, ARRAYSIZE(statBuf),
                                     L"%s  (%u%%, %ux)",
                                     FormatDuration(app.activeSeconds).c_str(),
                                     sharePct, app.focusCount);
                } else {
                    StringCchPrintfW(statBuf, ARRAYSIZE(statBuf),
                                     L"%s  %u%%",
                                     FormatDuration(app.activeSeconds).c_str(),
                                     sharePct);
                }

                DrawTextBox(g_renderTarget, friendly, g_fmtBodyBold,
                            D2D1_RECT_F{textLeft, rowY + 1.0f,
                                        textRight - 108.0f, rowY + 21.0f},
                            pal.textPrimary);
                DrawTextBox(g_renderTarget, statBuf, g_fmtSmallRight,
                            D2D1_RECT_F{textRight - 115.0f, rowY + 1.0f,
                                        textRight, rowY + 21.0f},
                            rowHovered ? pal.textPrimary : pal.textSecondary);

                // Progress bar
                D2D1_RECT_F barBg{textLeft, rowY + 25.0f, textRight,
                                  rowY + 30.0f};
                if (trackBrush) {
                    g_renderTarget->FillRoundedRectangle(
                        D2D1_ROUNDED_RECT{barBg, 2.5f, 2.5f}, trackBrush);
                }

                float fillRatio =
                    static_cast<float>(app.activeSeconds) / maxAppSec;
                float fillWidth = (std::max)(
                    5.0f, fillRatio * (barBg.right - barBg.left));
                D2D1_RECT_F barFill{barBg.left, barBg.top,
                                    barBg.left + fillWidth, barBg.bottom};
                ID2D1SolidColorBrush* fillBrush = nullptr;
                if (SUCCEEDED(g_renderTarget->CreateSolidColorBrush(
                        rankColor, &fillBrush)) &&
                    fillBrush) {
                    g_renderTarget->FillRoundedRectangle(
                        D2D1_ROUNDED_RECT{barFill, 2.5f, 2.5f}, fillBrush);
                    fillBrush->Release();
                }

                rowY += kAppRowHeightDip + kAppRowGapDip;
            }
        }

        y += appsCardHeight + kCardGapDip;
    }

    // 5. Footer Bar
    {
        std::wstring footerLeft =
            g_isManuallyPaused
                ? L"Tracking paused"
                : (g_storageReady ? L"100% local & offline"
                                  : L"In-memory mode (storage unavailable)");
        DrawTextBox(g_renderTarget, footerLeft, g_fmtSmall,
                    D2D1_RECT_F{kOuterPadDip, y, kOuterPadDip + 220.0f,
                                y + kFooterHeightDip},
                    pal.textMuted);

        float rightEdge = kOuterPadDip + contentWidth;
        g_resetBtnRect = D2D1_RECT_F{rightEdge - 108.0f, y + 1.0f, rightEdge,
                                     y + kFooterHeightDip - 1.0f};
        if (g_hoverResetBtn && hoverBrush) {
            g_renderTarget->FillRoundedRectangle(
                D2D1_ROUNDED_RECT{g_resetBtnRect, 6.0f, 6.0f}, hoverBrush);
        }
        std::wstring resetLabel =
            g_resetConfirmArmed ? L"Confirm Reset?" : L"Reset Today";
        D2D1_COLOR_F resetColor =
            g_resetConfirmArmed
                ? pal.coral
                : (g_hoverResetBtn ? pal.textPrimary : pal.textSecondary);
        DrawTextBox(g_renderTarget, resetLabel, g_fmtSmallRight,
                    D2D1_RECT_F{g_resetBtnRect.left + 4.0f,
                                g_resetBtnRect.top, g_resetBtnRect.right - 6.0f,
                                g_resetBtnRect.bottom},
                    resetColor);
    }

    HRESULT hrEnd = g_renderTarget->EndDraw();
    if (hrEnd == D2DERR_RECREATE_TARGET) {
        ReleaseD2DTargetAndBitmaps();
    }

    SafeRelease(cardBrush);
    SafeRelease(borderBrush);
    SafeRelease(trackBrush);
    SafeRelease(hoverBrush);
    SafeRelease(accentBrush);
}

void PositionAndShowFlyout() {
    if (!g_flyoutHwnd) {
        return;
    }

    auto sortedApps = GetSortedTodayApps();
    float heightDip = ComputeFlyoutHeightDip(sortedApps.size());

    UINT dpi = GetDpiForWindow(g_trayHwnd ? g_trayHwnd : g_flyoutHwnd);
    if (dpi == 0) {
        dpi = 96;
    }
    float scale = dpi / 96.0f;
    int widthPx = static_cast<int>(std::lround(kFlyoutWidthDip * scale));
    int heightPx = static_cast<int>(std::lround(heightDip * scale));

    POINT anchor{};
    RECT iconRect{};
    NOTIFYICONIDENTIFIER nii{};
    nii.cbSize = sizeof(nii);
    nii.hWnd = g_trayHwnd;
    nii.uID = 1;
    if (g_trayIconAdded && SUCCEEDED(Shell_NotifyIconGetRect(&nii, &iconRect))) {
        anchor.x = (iconRect.left + iconRect.right) / 2;
        anchor.y = (iconRect.top + iconRect.bottom) / 2;
    } else {
        GetCursorPos(&anchor);
        iconRect = RECT{anchor.x, anchor.y, anchor.x, anchor.y};
    }

    HMONITOR hMon = MonitorFromPoint(anchor, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(hMon, &mi);
    RECT work = mi.rcWork;

    int margin = static_cast<int>(std::lround(10.0f * scale));
    int x = anchor.x - widthPx / 2;
    int y = work.bottom - heightPx - margin;

    if (iconRect.top >= work.bottom - 20) {
        // Bottom taskbar
        y = work.bottom - heightPx - margin;
    } else if (iconRect.bottom <= work.top + 20) {
        // Top taskbar
        y = work.top + margin;
    } else if (iconRect.right <= work.left + 20) {
        // Left taskbar
        x = work.left + margin;
        y = anchor.y - heightPx / 2;
    } else if (iconRect.left >= work.right - 20) {
        // Right taskbar
        x = work.right - widthPx - margin;
        y = anchor.y - heightPx / 2;
    }

    x = std::clamp(x, static_cast<int>(work.left + margin),
                   static_cast<int>(work.right - widthPx - margin));
    y = std::clamp(y, static_cast<int>(work.top + margin),
                   static_cast<int>(work.bottom - heightPx - margin));

    g_appScrollOffset = 0;
    g_hoveredBarIndex = -1;
    g_hoveredAppRow = -1;
    g_hoverPauseBtn = false;
    g_hoverFolderBtn = false;
    g_hoverResetBtn = false;
    g_resetConfirmArmed = false;

    SetWindowPos(g_flyoutHwnd, HWND_TOPMOST, x, y, widthPx, heightPx,
                 SWP_SHOWWINDOW);
    SetForegroundWindow(g_flyoutHwnd);
    g_flyoutVisible = true;
    InvalidateRect(g_flyoutHwnd, nullptr, FALSE);
}

void HideFlyout(bool fromDeactivate = false) {
    if (g_flyoutHwnd && g_flyoutVisible) {
        ShowWindow(g_flyoutHwnd, SW_HIDE);
        g_flyoutVisible = false;
        g_resetConfirmArmed = false;
        if (fromDeactivate) {
            g_lastDeactivateHideMs = GetTickCount64();
        }
        ReleaseD2DTargetAndBitmaps();
    }
}

void ToggleFlyout() {
    if (g_flyoutVisible) {
        HideFlyout();
    } else if (GetTickCount64() - g_lastDeactivateHideMs >= 250) {
        PositionAndShowFlyout();
    }
}

// ---------------------------------------------------------------------------
// Tray Icon Drawing & Lifecycle
// ---------------------------------------------------------------------------
HICON CreateClockTrayIcon() {
    int size = GetSystemMetrics(SM_CXSMICON);
    if (size < 16) {
        size = 16;
    } else if (size > 64) {
        size = 64;
    }

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP hColor =
        CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!hColor || !bits) {
        if (hColor) {
            DeleteObject(hColor);
        }
        return nullptr;
    }

    HBITMAP hMask = CreateBitmap(size, size, 1, 1, nullptr);
    if (!hMask) {
        DeleteObject(hColor);
        return nullptr;
    }

    auto* pixels = static_cast<uint32_t*>(bits);
    const float center = (size - 1) * 0.5f;
    const float outerRadius = size * 0.46f;
    const float innerRingRadius = size * 0.34f;
    const float handThickness = (std::max)(0.8f, size * 0.065f);

    auto blendPixel = [](uint8_t bgR,
                         uint8_t bgG,
                         uint8_t bgB,
                         uint8_t bgA,
                         uint8_t fgR,
                         uint8_t fgG,
                         uint8_t fgB,
                         float alpha) -> uint32_t {
        float a = std::clamp(alpha, 0.0f, 1.0f);
        float outA = a + (bgA / 255.0f) * (1.0f - a);
        uint8_t r = static_cast<uint8_t>(fgR * a + bgR * (1.0f - a));
        uint8_t g = static_cast<uint8_t>(fgG * a + bgG * (1.0f - a));
        uint8_t b = static_cast<uint8_t>(fgB * a + bgB * (1.0f - a));
        uint8_t finalA =
            static_cast<uint8_t>(std::clamp(outA * 255.0f, 0.0f, 255.0f));
        return (static_cast<uint32_t>(finalA) << 24) |
               (static_cast<uint32_t>(r) << 16) |
               (static_cast<uint32_t>(g) << 8) | static_cast<uint32_t>(b);
    };

    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            float dx = x - center;
            float dy = y - center;
            float dist = std::sqrt(dx * dx + dy * dy);

            uint32_t px = 0;
            if (dist < outerRadius + 1.0f) {
                float discAlpha =
                    std::clamp(outerRadius + 0.5f - dist, 0.0f, 1.0f);
                uint8_t discA = static_cast<uint8_t>(discAlpha * 235.0f);
                px = (static_cast<uint32_t>(discA) << 24) |
                     (0x18U << 16) | (0x20U << 8) | 0x2CU;

                float ringOuter =
                    std::clamp(outerRadius - dist + 0.3f, 0.0f, 1.0f);
                float ringInner =
                    std::clamp(dist - innerRingRadius + 0.5f, 0.0f, 1.0f);
                float ringAlpha = (std::min)(ringOuter, ringInner) * discAlpha;
                if (ringAlpha > 0.01f) {
                    px = blendPixel(0x18, 0x20, 0x2C, discA, 0x38, 0xBD, 0xF8,
                                    ringAlpha);
                }

                float vDistX = std::fabs(dx);
                bool inVertSpan = (dy <= handThickness * 0.5f) &&
                                  (dy >= -innerRingRadius * 0.72f);
                float vertAlpha = inVertSpan
                                      ? std::clamp(handThickness - vDistX + 0.4f,
                                                   0.0f, 1.0f)
                                      : 0.0f;

                float hDistY = std::fabs(dy);
                bool inHorizSpan = (dx >= -handThickness * 0.5f) &&
                                   (dx <= innerRingRadius * 0.56f);
                float horizAlpha =
                    inHorizSpan
                        ? std::clamp(handThickness - hDistY + 0.4f, 0.0f, 1.0f)
                        : 0.0f;

                float handAlpha = (std::max)(vertAlpha, horizAlpha);
                if (handAlpha > 0.01f) {
                    uint8_t bgA = static_cast<uint8_t>((px >> 24) & 0xFF);
                    uint8_t bgR = static_cast<uint8_t>((px >> 16) & 0xFF);
                    uint8_t bgG = static_cast<uint8_t>((px >> 8) & 0xFF);
                    uint8_t bgB = static_cast<uint8_t>(px & 0xFF);
                    px = blendPixel(bgR, bgG, bgB, bgA, 0xF8, 0xFA, 0xFC,
                                    handAlpha);
                }
            }
            pixels[y * size + x] = px;
        }
    }

    ICONINFO ii = {};
    ii.fIcon = TRUE;
    ii.hbmMask = hMask;
    ii.hbmColor = hColor;
    HICON hIcon = CreateIconIndirect(&ii);

    DeleteObject(hColor);
    DeleteObject(hMask);
    return hIcon;
}

void EnsureTrayIconInitialized() {
    if (!g_trayIcon) {
        g_trayIcon = CreateClockTrayIcon();
        if (g_trayIcon) {
            g_ownsTrayIcon = true;
        } else {
            g_trayIcon = LoadIconW(
                nullptr, reinterpret_cast<LPCWSTR>(IDI_APPLICATION));
            g_ownsTrayIcon = false;
        }
    }
}

void RemoveTrayIcon() {
    if (g_trayIconAdded && g_trayHwnd) {
        Shell_NotifyIconW(NIM_DELETE, &g_nid);
        g_trayIconAdded = false;
    }
    g_lastTrayTip.clear();
}

void UpdateTrayTooltip() {
    if (!g_trayIconAdded || !g_trayHwnd) {
        return;
    }

    std::wstring activeDisplay = g_currentActiveAppDisplay.empty()
                                     ? L"None"
                                     : GetFriendlyAppName(g_currentActiveAppDisplay);
    std::wstring durationStr =
        FormatDuration(g_dailyStats.totalScreenTimeSeconds);
    std::wstring shortApp = TruncateWithEllipsis(activeDisplay, 48);

    WCHAR tip[128];
    if (g_isManuallyPaused) {
        StringCchPrintfW(tip, ARRAYSIZE(tip),
                         L"TimeTrack: %s (Paused)\nClick to open dashboard",
                         durationStr.c_str());
    } else if (g_isUserIdle) {
        StringCchPrintfW(tip, ARRAYSIZE(tip),
                         L"TimeTrack: %s (Idle)\nActive: %s",
                         durationStr.c_str(), shortApp.c_str());
    } else {
        StringCchPrintfW(tip, ARRAYSIZE(tip), L"TimeTrack: %s\nActive: %s",
                         durationStr.c_str(), shortApp.c_str());
    }

    if (g_lastTrayTip == tip) {
        return;
    }

    g_lastTrayTip = tip;
    StringCchCopyW(g_nid.szTip, ARRAYSIZE(g_nid.szTip), tip);
    Shell_NotifyIconW(NIM_MODIFY, &g_nid);
}

void SyncTrayIconVisibility() {
    if (!g_trayHwnd) {
        return;
    }

    if (g_settings.showTrayIcon && !g_trayIconAdded) {
        EnsureTrayIconInitialized();
        ZeroMemory(&g_nid, sizeof(g_nid));
        g_nid.cbSize = sizeof(NOTIFYICONDATAW);
        g_nid.hWnd = g_trayHwnd;
        g_nid.uID = 1;
        g_nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
        g_nid.uCallbackMessage = WM_TRAYICON;
        g_nid.hIcon = g_trayIcon;
        StringCchCopyW(g_nid.szTip, ARRAYSIZE(g_nid.szTip),
                       L"TimeTrack: Starting...");

        if (Shell_NotifyIconW(NIM_ADD, &g_nid)) {
            g_trayIconAdded = true;
            g_lastTrayTip.clear();
            UpdateTrayTooltip();
        }
    } else if (!g_settings.showTrayIcon && g_trayIconAdded) {
        RemoveTrayIcon();
    }
}

void ShowTrayContextMenu(HWND hWnd) {
    POINT pt{};
    GetCursorPos(&pt);

    HMENU hMenu = CreatePopupMenu();
    if (!hMenu) {
        return;
    }

    AppendMenuW(hMenu, MF_STRING, ID_MENU_OPEN_DASHBOARD,
                L"Open TimeTrack Dashboard");
    AppendMenuW(hMenu, MF_STRING, ID_MENU_TOGGLE_PAUSE,
                g_isManuallyPaused ? L"Resume Tracking" : L"Pause Tracking");
    AppendMenuW(hMenu, MF_SEPARATOR, 0, nullptr);

    UINT openFlags = MF_STRING | (g_storageReady ? 0 : MF_DISABLED);
    AppendMenuW(hMenu, openFlags, ID_MENU_OPEN_FOLDER, L"Open Data Folder");

    HMENU hResetSubmenu = CreatePopupMenu();
    if (hResetSubmenu) {
        AppendMenuW(hResetSubmenu, MF_STRING, ID_MENU_RESET_CONFIRM,
                    L"Confirm Reset Today's Stats");
        AppendMenuW(hMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(hResetSubmenu),
                    L"Reset Today's Stats");
    }

    SetForegroundWindow(hWnd);
    TrackPopupMenu(hMenu, TPM_RIGHTBUTTON | TPM_BOTTOMALIGN, pt.x, pt.y, 0,
                   hWnd, nullptr);
    PostMessageW(hWnd, WM_NULL, 0, 0);
    DestroyMenu(hMenu);
}

void ResetTodayStats() {
    g_dailyStats.totalScreenTimeSeconds = 0;
    g_dailyStats.apps.clear();
    g_currentActiveAppKey.clear();
    g_currentActiveAppDisplay.clear();
    g_appScrollOffset = 0;
    g_resetConfirmArmed = false;
    g_statsDirty = true;
    FlushTodayStatsToFile();
    UpdateTrayTooltip();
    if (g_flyoutVisible && g_flyoutHwnd) {
        PositionAndShowFlyout();
    }
}

// ---------------------------------------------------------------------------
// Settings Loader
// ---------------------------------------------------------------------------
void LoadModSettings() {
    int idleThreshold = Wh_GetIntSetting(L"idleThresholdSeconds");
    if (idleThreshold <= 0) {
        idleThreshold = 120;
    } else if (idleThreshold < 5) {
        idleThreshold = 5;
    } else if (idleThreshold > 86400) {
        idleThreshold = 86400;
    }

    int saveInterval = Wh_GetIntSetting(L"saveIntervalSeconds");
    if (saveInterval <= 0) {
        saveInterval = 30;
    } else if (saveInterval < 5) {
        saveInterval = 5;
    } else if (saveInterval > 3600) {
        saveInterval = 3600;
    }

    int goalMinutes = Wh_GetIntSetting(L"dailyGoalMinutes");
    if (goalMinutes < 0) {
        goalMinutes = 240;
    } else if (goalMinutes > 1440) {
        goalMinutes = 1440;
    }

    ThemeMode themeMode = ThemeMode::Auto;
    PCWSTR rawTheme = Wh_GetStringSetting(L"themeMode");
    if (rawTheme) {
        if (_wcsicmp(rawTheme, L"dark") == 0) {
            themeMode = ThemeMode::Dark;
        } else if (_wcsicmp(rawTheme, L"light") == 0) {
            themeMode = ThemeMode::Light;
        }
        Wh_FreeStringSetting(rawTheme);
    }

    g_settings.idleThresholdSeconds = idleThreshold;
    g_settings.saveIntervalSeconds = saveInterval;
    g_settings.dailyGoalMinutes = goalMinutes;
    g_settings.themeMode = themeMode;
    g_settings.showTrayIcon = Wh_GetIntSetting(L"showTrayIcon") != 0;
}

// ---------------------------------------------------------------------------
// Flyout & Tray Window Procedures
// ---------------------------------------------------------------------------
LRESULT CALLBACK FlyoutWndProc(HWND hWnd,
                               UINT uMsg,
                               WPARAM wParam,
                               LPARAM lParam) {
    switch (uMsg) {
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            BeginPaint(hWnd, &ps);
            RenderFlyout(hWnd);
            EndPaint(hWnd, &ps);
            return 0;
        }

        case WM_ERASEBKGND:
            return 1;

        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE) {
                HideFlyout(true);
            }
            return 0;

        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) {
                HideFlyout();
            }
            return 0;

        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT) {
                bool hand = g_hoverPauseBtn || g_hoverFolderBtn ||
                            g_hoverResetBtn || g_hoveredBarIndex >= 0;
                SetCursor(LoadCursorW(nullptr, hand ? IDC_HAND : IDC_ARROW));
                return TRUE;
            }
            break;

        case WM_MOUSEMOVE: {
            if (!g_mouseTracking) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hWnd, 0};
                TrackMouseEvent(&tme);
                g_mouseTracking = true;
            }
            float mx =
                static_cast<float>(static_cast<short>(LOWORD(lParam))) /
                g_flyoutDpiScale;
            float my =
                static_cast<float>(static_cast<short>(HIWORD(lParam))) /
                g_flyoutDpiScale;

            bool oldPause = g_hoverPauseBtn;
            bool oldFolder = g_hoverFolderBtn;
            bool oldReset = g_hoverResetBtn;
            int oldBar = g_hoveredBarIndex;
            int oldRow = g_hoveredAppRow;

            g_hoverPauseBtn = PointInRect(mx, my, g_pauseBtnRect);
            g_hoverFolderBtn =
                g_storageReady && PointInRect(mx, my, g_folderBtnRect);
            g_hoverResetBtn = PointInRect(mx, my, g_resetBtnRect);

            g_hoveredBarIndex = -1;
            for (int i = 0; i < 7; ++i) {
                if (PointInRect(mx, my, g_chartBarRects[static_cast<size_t>(i)])) {
                    g_hoveredBarIndex = i;
                    break;
                }
            }

            g_hoveredAppRow = -1;
            if (PointInRect(mx, my, g_appsListRect) &&
                g_visibleAppRowsRendered > 0) {
                float relY = my - g_appsListRect.top;
                int rowIdx = static_cast<int>(
                    relY / (kAppRowHeightDip + kAppRowGapDip));
                if (rowIdx >= 0 && rowIdx < g_visibleAppRowsRendered) {
                    g_hoveredAppRow = rowIdx;
                }
            }

            if (oldPause != g_hoverPauseBtn ||
                oldFolder != g_hoverFolderBtn ||
                oldReset != g_hoverResetBtn || oldBar != g_hoveredBarIndex ||
                oldRow != g_hoveredAppRow) {
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            g_mouseTracking = false;
            g_hoverPauseBtn = false;
            g_hoverFolderBtn = false;
            g_hoverResetBtn = false;
            g_hoveredBarIndex = -1;
            g_hoveredAppRow = -1;
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;

        case WM_MOUSEWHEEL: {
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            auto sortedApps = GetSortedTodayApps();
            int maxOffset = (std::max)(
                0, static_cast<int>(sortedApps.size()) - kMaxVisibleAppRows);
            int nextOffset =
                std::clamp(g_appScrollOffset + (delta < 0 ? 1 : -1), 0,
                           maxOffset);
            if (nextOffset != g_appScrollOffset) {
                g_appScrollOffset = nextOffset;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_LBUTTONUP: {
            float mx =
                static_cast<float>(static_cast<short>(LOWORD(lParam))) /
                g_flyoutDpiScale;
            float my =
                static_cast<float>(static_cast<short>(HIWORD(lParam))) /
                g_flyoutDpiScale;

            if (PointInRect(mx, my, g_pauseBtnRect)) {
                g_isManuallyPaused = !g_isManuallyPaused;
                g_isUserIdle = g_isManuallyPaused;
                UpdateTrayTooltip();
                InvalidateRect(hWnd, nullptr, FALSE);
            } else if (g_storageReady && PointInRect(mx, my, g_folderBtnRect)) {
                HideFlyout();
                ShellExecuteW(nullptr, L"open", g_storageDirectory.c_str(),
                              nullptr, nullptr, SW_SHOWNORMAL);
            } else if (PointInRect(mx, my, g_resetBtnRect)) {
                if (!g_resetConfirmArmed) {
                    g_resetConfirmArmed = true;
                    g_resetArmExpiresMs = GetTickCount64() + 4000;
                    InvalidateRect(hWnd, nullptr, FALSE);
                } else {
                    ResetTodayStats();
                }
            } else if (g_resetConfirmArmed) {
                g_resetConfirmArmed = false;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK TrayWndProc(HWND hWnd,
                             UINT uMsg,
                             WPARAM wParam,
                             LPARAM lParam) {
    if (g_msgTaskbarCreated != 0 && uMsg == g_msgTaskbarCreated) {
        g_trayIconAdded = false;
        SyncTrayIconVisibility();
        return 0;
    }

    switch (uMsg) {
        case WM_TRAYICON:
            if (lParam == WM_LBUTTONUP) {
                ToggleFlyout();
            } else if (lParam == WM_RBUTTONUP) {
                HideFlyout();
                ShowTrayContextMenu(hWnd);
            }
            return 0;

        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case ID_MENU_OPEN_DASHBOARD:
                    if (!g_flyoutVisible) {
                        PositionAndShowFlyout();
                    }
                    break;

                case ID_MENU_TOGGLE_PAUSE:
                    g_isManuallyPaused = !g_isManuallyPaused;
                    g_isUserIdle = g_isManuallyPaused;
                    UpdateTrayTooltip();
                    if (g_flyoutVisible && g_flyoutHwnd) {
                        InvalidateRect(g_flyoutHwnd, nullptr, FALSE);
                    }
                    break;

                case ID_MENU_OPEN_FOLDER:
                    if (g_storageReady) {
                        ShellExecuteW(nullptr, L"open",
                                      g_storageDirectory.c_str(), nullptr,
                                      nullptr, SW_SHOWNORMAL);
                    }
                    break;

                case ID_MENU_RESET_CONFIRM:
                    ResetTodayStats();
                    break;
            }
            return 0;

        case WM_WTSSESSION_CHANGE:
            if (wParam == WTS_SESSION_LOCK ||
                wParam == WTS_CONSOLE_DISCONNECT ||
                wParam == WTS_REMOTE_DISCONNECT) {
                g_isSessionLocked = true;
                g_isUserIdle = true;
                HideFlyout();
                UpdateTrayTooltip();
                if (g_statsDirty) {
                    FlushTodayStatsToFile();
                }
            } else if (wParam == WTS_SESSION_UNLOCK ||
                       wParam == WTS_CONSOLE_CONNECT ||
                       wParam == WTS_REMOTE_CONNECT) {
                if (g_isSessionLocked) {
                    g_dailyStats.unlockCount++;
                    g_statsDirty = true;
                }
                g_isSessionLocked = false;
            }
            return 0;

        case WM_POWERBROADCAST:
            if (wParam == PBT_APMSUSPEND) {
                g_isSystemSuspended = true;
                g_isUserIdle = true;
                HideFlyout();
                if (g_statsDirty) {
                    FlushTodayStatsToFile();
                }
            } else if (wParam == PBT_APMRESUMEAUTOMATIC ||
                       wParam == PBT_APMRESUMESUSPEND) {
                g_isSystemSuspended = false;
            }
            return 0;

        case WM_ENDSESSION:
            if (wParam && g_statsDirty) {
                FlushTodayStatsToFile();
            }
            return 0;

        case WM_SETTINGCHANGE:
            if (g_flyoutVisible && g_flyoutHwnd) {
                InvalidateRect(g_flyoutHwnd, nullptr, FALSE);
            }
            return 0;

        case WM_APP_STOP:
            PostQuitMessage(0);
            return 0;

        case WM_DESTROY:
            RemoveTrayIcon();
            return 0;
    }

    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

void CleanupWorkerResources(HINSTANCE hInst) {
    g_trayHwndAtomic.store(nullptr);
    HideFlyout();
    RemoveTrayIcon();

    ReleaseD2DTargetAndBitmaps();
    ReleaseTextFormats();

    for (auto& pair : g_appMetaCache) {
        SafeRelease(pair.second.wicIcon);
    }
    g_appMetaCache.clear();

    SafeRelease(g_wicFactory);
    SafeRelease(g_dwriteFactory);
    SafeRelease(g_d2dFactory);

    if (g_wtsRegistered && g_trayHwnd) {
        WTSUnRegisterSessionNotification(g_trayHwnd);
        g_wtsRegistered = false;
    }

    if (g_flyoutHwnd) {
        DestroyWindow(g_flyoutHwnd);
        g_flyoutHwnd = nullptr;
    }

    if (g_trayHwnd) {
        DestroyWindow(g_trayHwnd);
        g_trayHwnd = nullptr;
    }

    if (g_flyoutClassRegistered) {
        UnregisterClassW(kFlyoutWndClass, hInst);
        g_flyoutClassRegistered = false;
    }

    if (g_trayClassRegistered) {
        UnregisterClassW(kTrayWndClass, hInst);
        g_trayClassRegistered = false;
    }

    if (g_trayIcon) {
        if (g_ownsTrayIcon) {
            DestroyIcon(g_trayIcon);
        }
        g_trayIcon = nullptr;
        g_ownsTrayIcon = false;
    }
}

DWORD WINAPI TimeTrackWorkerThread(LPVOID) {
    HRESULT hrCom = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    LoadModSettings();
    InitializeStoragePaths();
    EnsureGraphicsFactories();
    LoadTodayStatsFromFile();

    HINSTANCE hInst = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(TimeTrackWorkerThread), &hInst);

    WNDCLASSEXW trayWc = {};
    trayWc.cbSize = sizeof(WNDCLASSEXW);
    trayWc.lpfnWndProc = TrayWndProc;
    trayWc.hInstance = hInst;
    trayWc.lpszClassName = kTrayWndClass;
    if (RegisterClassExW(&trayWc)) {
        g_trayClassRegistered = true;
    }

    WNDCLASSEXW flyoutWc = {};
    flyoutWc.cbSize = sizeof(WNDCLASSEXW);
    flyoutWc.style = CS_HREDRAW | CS_VREDRAW;
    flyoutWc.lpfnWndProc = FlyoutWndProc;
    flyoutWc.hInstance = hInst;
    flyoutWc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    flyoutWc.lpszClassName = kFlyoutWndClass;
    if (RegisterClassExW(&flyoutWc)) {
        g_flyoutClassRegistered = true;
    }

    g_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    g_trayHwnd = CreateWindowExW(WS_EX_TOOLWINDOW, kTrayWndClass,
                                 L"TimeTrackTrayWnd", WS_POPUP, 0, 0, 0, 0,
                                 nullptr, nullptr, hInst, nullptr);
    if (!g_trayHwnd) {
        Wh_Log(L"Failed to create TimeTrack tray window (error %lu)",
               GetLastError());
        CleanupWorkerResources(hInst);
        if (SUCCEEDED(hrCom)) {
            CoUninitialize();
        }
        return 1;
    }

    g_flyoutHwnd = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kFlyoutWndClass, L"TimeTrack",
        WS_POPUP, 0, 0, 384, 480, g_trayHwnd, nullptr, hInst, nullptr);

    g_trayHwndAtomic.store(g_trayHwnd);
    g_wtsRegistered =
        WTSRegisterSessionNotification(g_trayHwnd, NOTIFY_FOR_THIS_SESSION) !=
        FALSE;

    SyncTrayIconVisibility();

    const HANDLE events[] = {g_stopEvent, g_settingsChangedEvent};
    ULONGLONG lastTickMs = GetTickCount64();
    ULONGLONG nextTickMs = lastTickMs + 1000;
    ULONGLONG pendingMs = 0;
    int saveCounter = 0;

    while (WaitForSingleObject(g_stopEvent, 0) != WAIT_OBJECT_0) {
        ULONGLONG nowMs = GetTickCount64();
        DWORD waitMs =
            (nowMs >= nextTickMs) ? 0 : static_cast<DWORD>(nextTickMs - nowMs);

        DWORD waitResult = MsgWaitForMultipleObjectsEx(
            2, events, waitMs, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (waitResult == WAIT_OBJECT_0 || waitResult == WAIT_FAILED) {
            break;
        }

        if (waitResult == WAIT_OBJECT_0 + 1) {
            LoadModSettings();
            SyncTrayIconVisibility();
            UpdateTrayTooltip();
            if (g_flyoutVisible && g_flyoutHwnd) {
                InvalidateRect(g_flyoutHwnd, nullptr, FALSE);
            }
        }

        MSG msg{};
        for (int n = 0; n < 64 && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE);
             ++n) {
            if (msg.message == WM_QUIT) {
                goto shutdown;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        nowMs = GetTickCount64();
        if (nowMs >= nextTickMs) {
            ULONGLONG elapsedMs = nowMs - lastTickMs;
            lastTickMs = nowMs;

            if (elapsedMs > 5000) {
                pendingMs = 0;
                elapsedMs = 1000;
            }

            pendingMs += elapsedMs;
            uint32_t elapsedSec = static_cast<uint32_t>(pendingMs / 1000);
            pendingMs %= 1000;
            if (elapsedSec == 0) {
                elapsedSec = 1;
            }

            nextTickMs += 1000;
            if (nextTickMs <= nowMs) {
                nextTickMs = nowMs + 1000;
            }

            OnTrackingTick(elapsedSec);
            UpdateTrayTooltip();
            if (g_flyoutVisible && g_flyoutHwnd) {
                InvalidateRect(g_flyoutHwnd, nullptr, FALSE);
            }

            saveCounter += static_cast<int>(elapsedSec);
            if (saveCounter >= g_settings.saveIntervalSeconds) {
                saveCounter = 0;
                if (g_statsDirty) {
                    FlushTodayStatsToFile();
                }
            }
        }
    }

shutdown:
    if (g_statsDirty) {
        FlushTodayStatsToFile();
    }
    CleanupWorkerResources(hInst);

    if (SUCCEEDED(hrCom)) {
        CoUninitialize();
    }
    return 0;
}

void CloseHandleIfSet(HANDLE& handle) {
    if (handle) {
        CloseHandle(handle);
        handle = nullptr;
    }
}

}  // namespace

// ---------------------------------------------------------------------------
// Windhawk Tool Mod Lifecycle Callbacks
// ---------------------------------------------------------------------------
BOOL WhTool_ModInit() {
    Wh_Log(L"TimeTrack initializing...");

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_settingsChangedEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_stopEvent && g_settingsChangedEvent) {
        g_workerThread =
            CreateThread(nullptr, 0, TimeTrackWorkerThread, nullptr, 0, nullptr);
    }

    if (g_workerThread) {
        Wh_Log(L"TimeTrack initialized successfully.");
        return TRUE;
    }

    Wh_Log(L"Failed to launch TimeTrack background worker thread.");
    CloseHandleIfSet(g_settingsChangedEvent);
    CloseHandleIfSet(g_stopEvent);
    return FALSE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L"TimeTrack settings changed.");
    if (g_settingsChangedEvent) {
        SetEvent(g_settingsChangedEvent);
    }
}

void WhTool_ModUninit() {
    Wh_Log(L"TimeTrack uninitializing...");

    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }

    if (HWND hwnd = g_trayHwndAtomic.load()) {
        PostMessageW(hwnd, WM_CANCELMODE, 0, 0);
        PostMessageW(hwnd, WM_APP_STOP, 0, 0);
    }

    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, 5000);
        CloseHandleIfSet(g_workerThread);
    }

    CloseHandleIfSet(g_settingsChangedEvent);
    CloseHandleIfSet(g_stopEvent);

    Wh_Log(L"TimeTrack uninitialized.");
}

// clang-format off
#if !__has_include(<windhawk_tool_mod.h>)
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
#endif
// clang-format on

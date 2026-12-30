// ==WindhawkMod==
// @id              dot-reminder-wallpaper
// @name            Dot Reminder Wallpaper
// @description     Draws a minimalist daily dot-grid countdown behind desktop icons with Material 3 Expressive captions and light/dark themes
// @version         1.0.0
// @author          Aman Bele
// @github          https://github.com/onenonlyaman
// @homepage        https://github.com/onenonlyaman/dot-reminder-wallpaper
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ld2d1 -ldwrite -lwindowscodecs -ld3d11 -ldcomp -lole32 -luuid -luser32 -ladvapi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Dot Reminder Wallpaper

Renders a minimalist daily dot-grid countdown as a live overlay directly behind
your desktop icons, with **Material 3 Expressive** styled captions, tonal
containers, crisp Direct2D vector icons, tabular numerals, and dynamic system
font pairing.

![Expressive Pills (Dark)](https://raw.githubusercontent.com/onenonlyaman/dot-reminder-wallpaper/main/assets/expressive-pills-dark.png)

![Expressive Banner (Light)](https://raw.githubusercontent.com/onenonlyaman/dot-reminder-wallpaper/main/assets/expressive-banner-light.png)

## Features

- **Non-persistent**: Draws on a click-through child window inside `WorkerW`
  behind the desktop icons. Never modifies your Windows wallpaper, fit mode,
  slideshow, or Spotlight—everything vanishes cleanly when the mod is disabled
  or unloaded.
- **100% offline & lightweight**: Renders per-monitor native-resolution bitmaps
  in memory using Direct2D, DirectWrite, and WIC, with zero wallpaper PNGs on
  disk, zero network calls, and zero internal symbol hooks or PDB downloads.
  (Installed font names are cached in Windhawk's mod storage for dropdowns.)
- **Event-driven updates**: Performs an initial render on startup and sleeps on
  a DST-aware waitable timer until local `00:00:02`. Updates automatically on
  resume, clock/timezone changes, display changes, Windows dark/light mode
  switches, and live settings saves.
- **Dynamic dark & light themes**: Follows `SystemUsesLightTheme` in `auto`
  mode, deriving Material 3 tonal containers from your accent color seed.

## Caption Styles

- **Expressive Pills** (`expressive-pills`): Tonal capsule chips with an
  accent-tinted countdown container, inline circular progress ring, title
  badge, and target-date pill.
- **Expressive Banner** (`expressive-banner`): Unified elevated rounded card
  pairing a bold countdown numeral, metadata row, and linear progress track.
- **Editorial** (`editorial`): Borderless typographic centerpiece with tight
  display tracking, uppercase metadata, inline vector icons, and minimal
  progress ring.
- **Classic** (`classic`): Renders your custom `captionFormat` template with
  tabular numerals, custom fonts, weights, and tracking.

## Date Defaults

- Blank `startDate` defaults to January 1 of the current year (or January 1 of
  `targetDate`'s year if an explicit `targetDate` is in a different year).
- Blank `targetDate` defaults to December 31 of the start year.
- Date ranges are capped at 3,660 days (10 years) so dots remain legible and
  fast to render.

## Classic Template Placeholders (`captionFormat`)

`{title}`, `{remaining}`, `{elapsed}`, `{total}`, `{past}`, `{percent}`,
`{percent1}`, `{target}`, `{start}`, `{today}`, `{year}`, `{targetYear}`,
`{dayLabel}`, `{elapsedLabel}`, `{totalLabel}`, `{pastLabel}`, `{status}`,
`{sep}` (auto-trimmed/collapsed), `{nl}`.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- targetDate: ""
  $name: Target Date (YYYY-MM-DD)
  $description: End date for the dot grid countdown. Blank defaults to Dec 31 of the start year.
- startDate: ""
  $name: Start Date (YYYY-MM-DD)
  $description: Optional start date. Blank defaults to Jan 1 of the current year (or target year when targetDate is explicitly set).
- title: ""
  $name: Title
  $description: Optional label displayed in expressive captions and via {title} in classic mode.
- themeMode: auto
  $name: Theme Mode
  $description: Choose dark, light, or follow the Windows mode theme automatically.
  $options:
    - auto: Auto (Follow Windows Theme)
    - dark: Dark
    - light: Light
- fillMode: elapsed
  $name: Dot Fill Mode
  $description: Choose whether elapsed days or remaining days use the primary solid dot color.
  $options:
    - elapsed: Elapsed Filled / Remaining Dim
    - remaining: Remaining Filled / Elapsed Dim
- horizontalAlign: center
  $name: Horizontal Alignment
  $description: Horizontal alignment of the dot grid and caption within safe margins.
  $options:
    - center: Center
    - left: Left
    - right: Right
- showCaption: true
  $name: Show Caption
  $description: Render the caption area near the dot grid.
- captionStyle: expressive-pills
  $name: Caption Style
  $description: Select Material 3 Expressive pills, banner card, borderless editorial typography, or classic template.
  $options:
    - expressive-pills: Expressive Pills (M3 Tonal Chips)
    - expressive-banner: Expressive Banner (M3 Surface Card)
    - editorial: Editorial (Borderless Type + Icons)
    - classic: Classic (Custom Template)
- captionPosition: bottom
  $name: Caption Position
  $description: Place the caption above or below the dot grid.
  $options:
    - bottom: Below Grid
    - top: Above Grid
- captionCornerStyle: pill
  $name: Caption Corner Style
  $description: Corner roundness for Material 3 Expressive chips and cards.
  $options:
    - pill: Full Pill
    - rounded: Rounded (M3 Large)
    - subtle: Subtle
- showCaptionIcons: true
  $name: Show Vector Icons
  $description: Draw crisp rounded Direct2D vector icons inside expressive and editorial captions.
- showProgressVisual: true
  $name: Show Progress Indicator
  $description: Render an inline circular progress ring or linear rounded progress bar in expressive/editorial modes.
- captionDisplayFontFamily: ""
  $name: Display Font Family
  $description: Preinstalled font for titles and hero numbers. Blank auto-selects Segoe UI Variable Display or Caption Font Family.
  #! $dynamicSelect: true
- captionFontFamily: "Segoe UI Variable Text"
  $name: Caption Font Family
  $description: Preinstalled system font family for labels, dates, and classic captions.
  #! $dynamicSelect: true
- captionEmphasisWeight: extrabold
  $name: Display / Number Weight
  $description: Font weight for emphasized countdown numerals and titles.
  $options:
    - medium: Medium
    - semibold: SemiBold
    - bold: Bold
    - extrabold: ExtraBold
    - black: Black
- captionFontWeight: medium
  $name: Label / Body Weight
  $description: Font weight for supporting labels, units, and dates.
  $options:
    - light: Light
    - regular: Regular
    - medium: Medium
    - semibold: SemiBold
    - bold: Bold
- captionFontSize: 0
  $name: Caption Font Size
  $description: Base caption font size in pixels. Set to 0 to scale automatically with monitor height.
- captionLetterSpacing: -1
  $name: Display Letter Spacing (1/100 em)
  $description: Character tracking for display numerals and titles (-10 tight to +20 wide).
- captionLineSpacing: 125
  $name: Caption Line Spacing (%)
  $description: Line height multiplier as a percentage for classic multi-line captions (100 to 250).
- captionFormat: "{title}{sep}{remaining} {dayLabel} left{sep}{percent}%{sep}{target}"
  $name: Classic Caption Format
  $description: Template used in Classic caption style.
- gridColumns: 0
  $name: Grid Columns
  $description: Set to 0 for automatic aspect-ratio-aware column selection, or a positive integer to fix columns.
- dotScale: 100
  $name: Grid Scale (%)
  $description: Overall scale of the dot matrix inside safe margins (50 to 150).
- showTodayHalo: true
  $name: Today Halo Ring
  $description: Draw a subtle outer halo ring around today's dot.
- backgroundColor: ""
  $name: Custom Background Color (#RRGGBB)
  $description: Optional hex override for the overlay background.
- filledDotColor: ""
  $name: Custom Primary Dot Color (#RRGGBB)
  $description: Optional hex override for active/filled dots.
- dimDotColor: ""
  $name: Custom Dim Dot Color (#RRGGBB)
  $description: Optional hex override for inactive/dim dots.
- todayColor: ""
  $name: Custom Today Dot Color (#RRGGBB)
  $description: Optional hex override for today's highlight dot and M3 tonal accent seed.
- captionTextColor: ""
  $name: Custom Caption Color (#RRGGBB)
  $description: Optional hex override for primary caption ink.
*/
// ==/WindhawkModSettings==

#include <windhawk_api.h>
#include <windhawk_utils.h>

#include <windows.h>
#include <d2d1.h>
#include <d3d11.h>
#include <dcomp.h>
#include <dwrite.h>
#include <dwrite_1.h>
#include <dxgi1_2.h>
#include <wincodec.h>
#include <wrl/client.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace {

using Microsoft::WRL::ComPtr;

#ifndef WS_EX_NOREDIRECTIONBITMAP
#define WS_EX_NOREDIRECTIONBITMAP 0x00200000L
#endif

constexpr wchar_t kBroadcastClassName[] = L"DotReminderBroadcastWindow";
constexpr wchar_t kOverlayClassName[] = L"DotReminderDesktopOverlay";
constexpr wchar_t kFontSettingPath[] = L"captionFontFamily";
constexpr wchar_t kDisplayFontSettingPath[] = L"captionDisplayFontFamily";
constexpr wchar_t kFontOptCountKey[] = L"cachedFontOptionCount";
constexpr UINT kDebounceTimerId = 1;
constexpr UINT kRetryTimerId = 2;
constexpr UINT kAppSwapBuffers = WM_APP + 1;
constexpr UINT kAppCleanup = WM_APP + 2;
constexpr UINT kAppScheduleRetry = WM_APP + 3;
constexpr DWORD kDebounceDelayMs = 250;
constexpr DWORD kInitialRetryDelayMs = 2000;
constexpr DWORD kMaxRetryDelayMs = 60000;
constexpr int kMaxAutoRetries = 5;
constexpr DWORD kShellPollIntervalMs = 500;
constexpr int kMidnightBufferSeconds = 2;
constexpr int64_t kMaxTotalDays = 3660;
constexpr float kPi = 3.14159265358979323846f;

struct CivilDate {
    int year = 2026;
    unsigned month = 1;
    unsigned day = 1;

    bool operator==(const CivilDate& other) const noexcept {
        return year == other.year && month == other.month && day == other.day;
    }
};

struct ColorRgb {
    uint8_t r = 0;
    uint8_t g = 0;
    uint8_t b = 0;
    bool valid = false;
};

enum class ThemeMode {
    Auto,
    Dark,
    Light,
};

enum class FillMode {
    Elapsed,
    Remaining,
};

enum class HorizontalAlign {
    Center,
    Left,
    Right,
};

enum class CaptionPosition {
    Bottom,
    Top,
};

enum class CaptionStyle {
    ExpressivePills,
    ExpressiveBanner,
    Editorial,
    Classic,
};

enum class CornerStyle {
    Pill,
    Rounded,
    Subtle,
};

struct ModSettings {
    std::wstring targetDateRaw;
    std::wstring startDateRaw;
    std::wstring title;
    ThemeMode themeMode = ThemeMode::Auto;
    FillMode fillMode = FillMode::Elapsed;
    HorizontalAlign horizontalAlign = HorizontalAlign::Center;
    bool showCaption = true;
    CaptionStyle captionStyle = CaptionStyle::ExpressivePills;
    std::wstring captionFormat;
    CaptionPosition captionPosition = CaptionPosition::Bottom;
    CornerStyle captionCornerStyle = CornerStyle::Pill;
    bool showCaptionIcons = true;
    bool showProgressVisual = true;
    std::wstring captionDisplayFontFamily;
    std::wstring captionFontFamily;
    int captionFontSize = 0;
    DWRITE_FONT_WEIGHT captionEmphasisWeight = DWRITE_FONT_WEIGHT_EXTRA_BOLD;
    DWRITE_FONT_WEIGHT captionFontWeight = DWRITE_FONT_WEIGHT_MEDIUM;
    int captionLetterSpacing = -1;
    int captionLineSpacing = 125;
    int gridColumns = 0;
    int dotScale = 100;
    bool showTodayHalo = true;
    ColorRgb backgroundColor;
    ColorRgb filledDotColor;
    ColorRgb dimDotColor;
    ColorRgb todayColor;
    ColorRgb captionTextColor;
};

struct ResolvedPalette {
    bool isLight = false;
    D2D1_COLOR_F background{};
    D2D1_COLOR_F filledDot{};
    D2D1_COLOR_F dimDot{};
    D2D1_COLOR_F todayDot{};
    D2D1_COLOR_F todayHalo{};
    D2D1_COLOR_F onSurface{};
    D2D1_COLOR_F onSurfaceVariant{};
    D2D1_COLOR_F surfaceContainer{};
    D2D1_COLOR_F surfaceContainerHigh{};
    D2D1_COLOR_F outlineVariant{};
    D2D1_COLOR_F primaryContainer{};
    D2D1_COLOR_F primaryContainerOutline{};
    D2D1_COLOR_F onPrimaryContainer{};
    D2D1_COLOR_F progressTrack{};
};

struct ProgressMetrics {
    CivilDate today{};
    CivilDate start{};
    CivilDate target{};
    int64_t totalDays = 1;
    int64_t elapsedDays = 0;
    int64_t remainingDays = 0;
    int64_t pastDays = 0;
    int64_t todayIndex = -1;
    double percent = 0.0;
    std::wstring status;
};

struct MonitorRectTarget {
    std::wstring deviceName;
    RECT screenRect{};
    int localX = 0;
    int localY = 0;
    int width = 0;
    int height = 0;
};

struct RenderedMonitorBuffer {
    std::wstring deviceName;
    int localX = 0;
    int localY = 0;
    int width = 0;
    int height = 0;
    std::vector<uint8_t> pixels;
};

struct MonitorVisual {
    std::wstring deviceName;
    ComPtr<IDCompositionVisual> visual;
    ComPtr<IDCompositionSurface> surface;
    int width = 0;
    int height = 0;
    int localX = 0;
    int localY = 0;
};

[[clang::no_destroy]] ComPtr<ID3D11Device> g_d3dDevice;
[[clang::no_destroy]] ComPtr<ID3D11DeviceContext> g_d3dContext;
[[clang::no_destroy]] ComPtr<IDXGIDevice> g_dxgiDevice;
[[clang::no_destroy]] ComPtr<IDCompositionDevice> g_dcompDevice;
[[clang::no_destroy]] ComPtr<IDCompositionTarget> g_dcompTarget;
[[clang::no_destroy]] ComPtr<IDCompositionVisual> g_dcompVisual;
[[clang::no_destroy]] std::optional<std::vector<MonitorVisual>>
    g_monitorVisuals;

struct RunFromThreadParam {
    using Callback = void (*)(void*);
    Callback proc = nullptr;
    void* context = nullptr;
};

class GlobalState {
   public:
    CRITICAL_SECTION lock{};
    bool lockInitialized = false;
    HANDLE stopEvent = nullptr;
    HANDLE refreshEvent = nullptr;
    HANDLE midnightTimer = nullptr;
    HANDLE workerThread = nullptr;
    std::atomic<HWND> broadcastWindow{nullptr};
    std::atomic<HWND> overlayWindow{nullptr};
    std::atomic<HWND> workerWParent{nullptr};
    bool overlayClassRegistered = false;
    std::atomic<bool> unloading{false};
    std::atomic<bool> recreatingOverlay{false};
    std::atomic<bool> needsRender{false};
    std::atomic<int> retryCount{0};
    ModSettings settings{};
    uint64_t settingsVersion = 0;
    std::wstring lastRenderKey;
    std::vector<RenderedMonitorBuffer> pendingBuffers;
    bool hasPendingBuffers = false;
    bool fontsPopulated = false;
};

GlobalState g_state;
UINT g_runFromThreadMsg = 0;

HMODULE GetCurrentModuleHandle() noexcept {
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&GetCurrentModuleHandle),
                            &module)) {
        return nullptr;
    }
    return module;
}

bool RunFromWindowThread(HWND hwnd,
                         RunFromThreadParam::Callback proc,
                         void* context) {
    DWORD targetPid = 0;
    DWORD targetThreadId = GetWindowThreadProcessId(hwnd, &targetPid);
    if (!targetThreadId || targetPid != GetCurrentProcessId()) {
        return false;
    }
    if (targetThreadId == GetCurrentThreadId()) {
        proc(context);
        return true;
    }

    if (!g_runFromThreadMsg) {
        g_runFromThreadMsg =
            RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
        if (!g_runFromThreadMsg) {
            return false;
        }
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int code, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (code == HC_ACTION) {
                const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp && cwp->message == g_runFromThreadMsg) {
                    auto* param =
                        reinterpret_cast<RunFromThreadParam*>(cwp->lParam);
                    if (param && param->proc) {
                        param->proc(param->context);
                    }
                }
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        },
        nullptr, targetThreadId);
    if (!hook) {
        return false;
    }

    RunFromThreadParam param{proc, context};
    SendMessageW(hwnd, g_runFromThreadMsg, 0,
                 reinterpret_cast<LPARAM>(&param));
    UnhookWindowsHookEx(hook);
    return true;
}

std::wstring TrimWhitespace(std::wstring_view input) {
    size_t start = 0;
    while (start < input.size() && std::iswspace(input[start])) {
        ++start;
    }
    size_t end = input.size();
    while (end > start && std::iswspace(input[end - 1])) {
        --end;
    }
    return std::wstring(input.substr(start, end - start));
}

std::wstring ToUpperString(const std::wstring& input) {
    std::wstring out = input;
    for (wchar_t& ch : out) {
        ch = static_cast<wchar_t>(std::towupper(ch));
    }
    return out;
}

std::wstring ReadStringSetting(PCWSTR name) {
    auto value = WindhawkUtils::StringSetting::make(name);
    return value.get();
}

bool IsLeapYear(int year) noexcept {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

unsigned DaysInMonth(int year, unsigned month) noexcept {
    static constexpr unsigned kDays[12] = {31, 28, 31, 30, 31, 30,
                                           31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12) {
        return 0;
    }
    if (month == 2 && IsLeapYear(year)) {
        return 29;
    }
    return kDays[month - 1];
}

int64_t DaysFromCivil(CivilDate date) noexcept {
    int64_t y = static_cast<int64_t>(date.year) - (date.month <= 2 ? 1 : 0);
    const int64_t era = (y >= 0 ? y : y - 399) / 400;
    const uint64_t yoe = static_cast<uint64_t>(y - era * 400);
    const uint64_t m = date.month;
    const uint64_t d = date.day;
    const uint64_t doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    const uint64_t doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + static_cast<int64_t>(doe) - 719468;
}

CivilDate CivilFromDays(int64_t z) noexcept {
    z += 719468;
    const int64_t era = (z >= 0 ? z : z - 146096) / 146097;
    const uint64_t doe = static_cast<uint64_t>(z - era * 146097);
    const uint64_t yoe =
        (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    int64_t y = static_cast<int64_t>(yoe) + era * 400;
    const uint64_t doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const uint64_t mp = (5 * doy + 2) / 153;
    const uint64_t d = doy - (153 * mp + 2) / 5 + 1;
    const uint64_t m = mp + (mp < 10 ? 3 : -9);
    y += (m <= 2 ? 1 : 0);
    return {static_cast<int>(y), static_cast<unsigned>(m),
            static_cast<unsigned>(d)};
}

bool ParseIsoDate(const std::wstring& raw, CivilDate* out) noexcept {
    std::wstring trimmed = TrimWhitespace(raw);
    if (trimmed.size() != 10 || trimmed[4] != L'-' || trimmed[7] != L'-') {
        return false;
    }
    for (size_t i = 0; i < trimmed.size(); ++i) {
        if (i == 4 || i == 7) {
            continue;
        }
        if (trimmed[i] < L'0' || trimmed[i] > L'9') {
            return false;
        }
    }
    int year = (trimmed[0] - L'0') * 1000 + (trimmed[1] - L'0') * 100 +
               (trimmed[2] - L'0') * 10 + (trimmed[3] - L'0');
    unsigned month =
        static_cast<unsigned>((trimmed[5] - L'0') * 10 + (trimmed[6] - L'0'));
    unsigned day =
        static_cast<unsigned>((trimmed[8] - L'0') * 10 + (trimmed[9] - L'0'));
    if (year < 1 || year > 9999 || month < 1 || month > 12) {
        return false;
    }
    unsigned dim = DaysInMonth(year, month);
    if (day < 1 || day > dim) {
        return false;
    }
    if (out) {
        *out = {year, month, day};
    }
    return true;
}

std::wstring FormatIsoDate(CivilDate date) {
    wchar_t buf[32]{};
    swprintf_s(buf, L"%04d-%02u-%02u", date.year, date.month, date.day);
    return buf;
}

std::wstring FormatShortDate(CivilDate date) {
    static constexpr PCWSTR kMonths[12] = {L"Jan", L"Feb", L"Mar", L"Apr",
                                           L"May", L"Jun", L"Jul", L"Aug",
                                           L"Sep", L"Oct", L"Nov", L"Dec"};
    if (date.month < 1 || date.month > 12) {
        return FormatIsoDate(date);
    }
    wchar_t buf[32]{};
    swprintf_s(buf, L"%s %u, %04d", kMonths[date.month - 1], date.day,
               date.year);
    return buf;
}

CivilDate GetLocalToday() noexcept {
    SYSTEMTIME st{};
    GetLocalTime(&st);
    return {static_cast<int>(st.wYear), static_cast<unsigned>(st.wMonth),
            static_cast<unsigned>(st.wDay)};
}

int HexDigitValue(wchar_t ch) noexcept {
    if (ch >= L'0' && ch <= L'9') {
        return ch - L'0';
    }
    if (ch >= L'a' && ch <= L'f') {
        return 10 + (ch - L'a');
    }
    if (ch >= L'A' && ch <= L'F') {
        return 10 + (ch - L'A');
    }
    return -1;
}

ColorRgb ParseHexColor(const std::wstring& raw) noexcept {
    std::wstring trimmed = TrimWhitespace(raw);
    if (trimmed.empty()) {
        return {};
    }
    if (trimmed[0] == L'#') {
        trimmed.erase(trimmed.begin());
    }
    if (trimmed.size() != 6) {
        return {};
    }
    int vals[6]{};
    for (int i = 0; i < 6; ++i) {
        vals[i] = HexDigitValue(trimmed[i]);
        if (vals[i] < 0) {
            return {};
        }
    }
    return {static_cast<uint8_t>(vals[0] * 16 + vals[1]),
            static_cast<uint8_t>(vals[2] * 16 + vals[3]),
            static_cast<uint8_t>(vals[4] * 16 + vals[5]), true};
}

D2D1_COLOR_F ToD2DColor(uint8_t r,
                        uint8_t g,
                        uint8_t b,
                        float a = 1.0f) noexcept {
    return D2D1::ColorF(static_cast<float>(r) / 255.0f,
                        static_cast<float>(g) / 255.0f,
                        static_cast<float>(b) / 255.0f, a);
}

D2D1_COLOR_F MixColor(D2D1_COLOR_F a,
                      D2D1_COLOR_F b,
                      float t,
                      float alpha = 1.0f) noexcept {
    t = std::clamp(t, 0.0f, 1.0f);
    return D2D1::ColorF(a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t,
                        a.b + (b.b - a.b) * t, alpha);
}

D2D1_COLOR_F ApplyColorOverride(ColorRgb overrideColor,
                                uint8_t defR,
                                uint8_t defG,
                                uint8_t defB,
                                float a = 1.0f) noexcept {
    if (overrideColor.valid) {
        return ToD2DColor(overrideColor.r, overrideColor.g, overrideColor.b, a);
    }
    return ToD2DColor(defR, defG, defB, a);
}

bool IsSystemLightTheme() noexcept {
    DWORD value = 0;
    DWORD dataSize = sizeof(value);
    LONG status = RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &dataSize);
    if (status == ERROR_SUCCESS) {
        return value != 0;
    }
    dataSize = sizeof(value);
    status = RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &dataSize);
    return status == ERROR_SUCCESS && value != 0;
}

ResolvedPalette ResolvePalette(const ModSettings& settings) noexcept {
    bool isLight = false;
    switch (settings.themeMode) {
        case ThemeMode::Light:
            isLight = true;
            break;
        case ThemeMode::Dark:
            isLight = false;
            break;
        case ThemeMode::Auto:
            isLight = IsSystemLightTheme();
            break;
    }

    const D2D1_COLOR_F white = D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f);
    const D2D1_COLOR_F black = D2D1::ColorF(0.0f, 0.0f, 0.0f, 1.0f);

    ResolvedPalette p{};
    p.isLight = isLight;
    if (isLight) {
        p.background = ApplyColorOverride(settings.backgroundColor, 247, 246, 242);
        p.filledDot = ApplyColorOverride(settings.filledDotColor, 28, 28, 30);
        p.dimDot = ApplyColorOverride(settings.dimDotColor, 220, 218, 211);
        p.todayDot = ApplyColorOverride(settings.todayColor, 224, 90, 43);
        p.todayHalo = ApplyColorOverride(settings.todayColor, 224, 90, 43, 0.24f);
        p.onSurface = settings.captionTextColor.valid
                          ? ToD2DColor(settings.captionTextColor.r,
                                       settings.captionTextColor.g,
                                       settings.captionTextColor.b)
                          : ToD2DColor(24, 24, 27);
        p.onSurfaceVariant = MixColor(p.background, p.onSurface, 0.60f, 1.0f);
        p.surfaceContainer = MixColor(p.background, black, 0.048f, 1.0f);
        p.surfaceContainerHigh = MixColor(p.background, black, 0.088f, 1.0f);
        p.outlineVariant = MixColor(p.background, black, 0.11f, 0.90f);
        p.primaryContainer = MixColor(p.background, p.todayDot, 0.15f, 1.0f);
        p.primaryContainerOutline =
            MixColor(p.background, p.todayDot, 0.34f, 0.95f);
        p.onPrimaryContainer = MixColor(p.todayDot, black, 0.24f, 1.0f);
        p.progressTrack = MixColor(p.background, black, 0.12f, 1.0f);
    } else {
        p.background = ApplyColorOverride(settings.backgroundColor, 15, 15, 17);
        p.filledDot = ApplyColorOverride(settings.filledDotColor, 228, 228, 231);
        p.dimDot = ApplyColorOverride(settings.dimDotColor, 44, 44, 50);
        p.todayDot = ApplyColorOverride(settings.todayColor, 249, 115, 22);
        p.todayHalo = ApplyColorOverride(settings.todayColor, 249, 115, 22, 0.28f);
        p.onSurface = settings.captionTextColor.valid
                          ? ToD2DColor(settings.captionTextColor.r,
                                       settings.captionTextColor.g,
                                       settings.captionTextColor.b)
                          : ToD2DColor(242, 242, 247);
        p.onSurfaceVariant = MixColor(p.background, p.onSurface, 0.64f, 1.0f);
        p.surfaceContainer = MixColor(p.background, white, 0.062f, 1.0f);
        p.surfaceContainerHigh = MixColor(p.background, white, 0.105f, 1.0f);
        p.outlineVariant = MixColor(p.background, white, 0.12f, 0.85f);
        p.primaryContainer = MixColor(p.background, p.todayDot, 0.19f, 1.0f);
        p.primaryContainerOutline =
            MixColor(p.background, p.todayDot, 0.42f, 0.95f);
        p.onPrimaryContainer = MixColor(p.todayDot, white, 0.34f, 1.0f);
        p.progressTrack = MixColor(p.surfaceContainerHigh, white, 0.14f, 1.0f);
    }
    return p;
}

DWRITE_FONT_WEIGHT ParseFontWeight(const std::wstring& value,
                                   DWRITE_FONT_WEIGHT fallback) noexcept {
    if (value == L"light") {
        return DWRITE_FONT_WEIGHT_LIGHT;
    }
    if (value == L"regular") {
        return DWRITE_FONT_WEIGHT_REGULAR;
    }
    if (value == L"medium") {
        return DWRITE_FONT_WEIGHT_MEDIUM;
    }
    if (value == L"semibold") {
        return DWRITE_FONT_WEIGHT_SEMI_BOLD;
    }
    if (value == L"bold") {
        return DWRITE_FONT_WEIGHT_BOLD;
    }
    if (value == L"extrabold") {
        return DWRITE_FONT_WEIGHT_EXTRA_BOLD;
    }
    if (value == L"black") {
        return DWRITE_FONT_WEIGHT_BLACK;
    }
    return fallback;
}

ModSettings LoadSettingsFromWindhawk() {
    ModSettings s{};
    s.targetDateRaw = TrimWhitespace(ReadStringSetting(L"targetDate"));
    s.startDateRaw = TrimWhitespace(ReadStringSetting(L"startDate"));
    s.title = TrimWhitespace(ReadStringSetting(L"title"));

    std::wstring themeRaw = TrimWhitespace(ReadStringSetting(L"themeMode"));
    if (themeRaw == L"light") {
        s.themeMode = ThemeMode::Light;
    } else if (themeRaw == L"dark") {
        s.themeMode = ThemeMode::Dark;
    } else {
        s.themeMode = ThemeMode::Auto;
    }

    std::wstring fillRaw = TrimWhitespace(ReadStringSetting(L"fillMode"));
    s.fillMode =
        (fillRaw == L"remaining") ? FillMode::Remaining : FillMode::Elapsed;

    std::wstring alignRaw = TrimWhitespace(ReadStringSetting(L"horizontalAlign"));
    if (alignRaw == L"left") {
        s.horizontalAlign = HorizontalAlign::Left;
    } else if (alignRaw == L"right") {
        s.horizontalAlign = HorizontalAlign::Right;
    } else {
        s.horizontalAlign = HorizontalAlign::Center;
    }

    s.showCaption = Wh_GetIntSetting(L"showCaption") != 0;

    std::wstring styleRaw = TrimWhitespace(ReadStringSetting(L"captionStyle"));
    if (styleRaw == L"expressive-banner") {
        s.captionStyle = CaptionStyle::ExpressiveBanner;
    } else if (styleRaw == L"editorial") {
        s.captionStyle = CaptionStyle::Editorial;
    } else if (styleRaw == L"classic") {
        s.captionStyle = CaptionStyle::Classic;
    } else {
        s.captionStyle = CaptionStyle::ExpressivePills;
    }

    s.captionFormat = ReadStringSetting(L"captionFormat");
    if (TrimWhitespace(s.captionFormat).empty()) {
        s.captionFormat =
            L"{title}{sep}{remaining} {dayLabel} left{sep}{percent}%{sep}{target}";
    }

    std::wstring posRaw = TrimWhitespace(ReadStringSetting(L"captionPosition"));
    s.captionPosition =
        (posRaw == L"top") ? CaptionPosition::Top : CaptionPosition::Bottom;

    std::wstring cornerRaw =
        TrimWhitespace(ReadStringSetting(L"captionCornerStyle"));
    if (cornerRaw == L"rounded") {
        s.captionCornerStyle = CornerStyle::Rounded;
    } else if (cornerRaw == L"subtle") {
        s.captionCornerStyle = CornerStyle::Subtle;
    } else {
        s.captionCornerStyle = CornerStyle::Pill;
    }

    s.showCaptionIcons = Wh_GetIntSetting(L"showCaptionIcons") != 0;
    s.showProgressVisual = Wh_GetIntSetting(L"showProgressVisual") != 0;

    s.captionDisplayFontFamily =
        TrimWhitespace(ReadStringSetting(L"captionDisplayFontFamily"));
    s.captionFontFamily = TrimWhitespace(ReadStringSetting(L"captionFontFamily"));
    if (s.captionFontFamily.empty()) {
        s.captionFontFamily = L"Segoe UI Variable Text";
    }

    s.captionEmphasisWeight = ParseFontWeight(
        TrimWhitespace(ReadStringSetting(L"captionEmphasisWeight")),
        DWRITE_FONT_WEIGHT_EXTRA_BOLD);
    s.captionFontWeight = ParseFontWeight(
        TrimWhitespace(ReadStringSetting(L"captionFontWeight")),
        DWRITE_FONT_WEIGHT_MEDIUM);

    s.captionFontSize = std::clamp(Wh_GetIntSetting(L"captionFontSize"), 0, 200);
    s.captionLetterSpacing =
        std::clamp(Wh_GetIntSetting(L"captionLetterSpacing"), -10, 20);
    s.captionLineSpacing =
        std::clamp(Wh_GetIntSetting(L"captionLineSpacing"), 100, 250);

    s.gridColumns = std::max(0, Wh_GetIntSetting(L"gridColumns"));
    int rawScale = Wh_GetIntSetting(L"dotScale");
    s.dotScale = (rawScale <= 0) ? 100 : std::clamp(rawScale, 50, 150);

    s.showTodayHalo = Wh_GetIntSetting(L"showTodayHalo") != 0;

    s.backgroundColor = ParseHexColor(ReadStringSetting(L"backgroundColor"));
    s.filledDotColor = ParseHexColor(ReadStringSetting(L"filledDotColor"));
    s.dimDotColor = ParseHexColor(ReadStringSetting(L"dimDotColor"));
    s.todayColor = ParseHexColor(ReadStringSetting(L"todayColor"));
    s.captionTextColor = ParseHexColor(ReadStringSetting(L"captionTextColor"));

    return s;
}

bool ComputeProgress(const ModSettings& settings,
                     CivilDate today,
                     ProgressMetrics* out) {
    if (!out) {
        return false;
    }

    CivilDate start{};
    CivilDate target{};

    bool hasExplicitStart = !settings.startDateRaw.empty();
    bool hasExplicitTarget = !settings.targetDateRaw.empty();

    if (hasExplicitTarget && !ParseIsoDate(settings.targetDateRaw, &target)) {
        Wh_Log(L"Invalid targetDate setting: %s",
               settings.targetDateRaw.c_str());
        return false;
    }

    if (hasExplicitStart && !ParseIsoDate(settings.startDateRaw, &start)) {
        Wh_Log(L"Invalid startDate setting: %s", settings.startDateRaw.c_str());
        return false;
    }

    if (!hasExplicitStart) {
        start = hasExplicitTarget ? CivilDate{target.year, 1, 1}
                                  : CivilDate{today.year, 1, 1};
    }

    if (!hasExplicitTarget) {
        target = {start.year, 12, 31};
    }

    int64_t startNum = DaysFromCivil(start);
    int64_t targetNum = DaysFromCivil(target);
    int64_t todayNum = DaysFromCivil(today);

    if (targetNum < startNum) {
        Wh_Log(L"Invalid range: targetDate (%s) precedes startDate (%s)",
               FormatIsoDate(target).c_str(), FormatIsoDate(start).c_str());
        return false;
    }

    int64_t totalDays = targetNum - startNum + 1;
    if (totalDays > kMaxTotalDays) {
        Wh_Log(L"Date range of %lld days exceeds cap of %lld days; clamping targetDate",
               static_cast<long long>(totalDays),
               static_cast<long long>(kMaxTotalDays));
        targetNum = startNum + kMaxTotalDays - 1;
        target = CivilFromDays(targetNum);
        totalDays = kMaxTotalDays;
    }

    ProgressMetrics m{};
    m.today = today;
    m.start = start;
    m.target = target;
    m.totalDays = totalDays;

    if (todayNum < startNum) {
        m.elapsedDays = 0;
        m.remainingDays = targetNum - todayNum;
        m.pastDays = 0;
        m.todayIndex = -1;
        m.percent = 0.0;
        m.status = L"Not started";
    } else if (todayNum > targetNum) {
        m.elapsedDays = m.totalDays;
        m.remainingDays = 0;
        m.pastDays = todayNum - targetNum;
        m.todayIndex = -1;
        m.percent = 100.0;
        m.status = L"Target reached";
    } else {
        m.todayIndex = todayNum - startNum;
        m.elapsedDays = m.todayIndex;
        m.remainingDays = targetNum - todayNum;
        m.pastDays = 0;
        m.percent = (static_cast<double>(m.todayIndex + 1) /
                     static_cast<double>(m.totalDays)) *
                    100.0;
        m.status = (m.remainingDays == 0) ? L"Target reached" : L"In progress";
    }

    *out = m;
    return true;
}

std::wstring FormatPercentCompact(double percent) {
    wchar_t buf[32]{};
    double clamped = std::clamp(percent, 0.0, 100.0);
    double rounded = std::round(clamped * 10.0) / 10.0;
    if (std::fabs(rounded - std::round(rounded)) < 0.05) {
        swprintf_s(buf, L"%.0f%%", rounded);
    } else {
        swprintf_s(buf, L"%.1f%%", rounded);
    }
    return buf;
}

std::wstring ResolveCaptionText(const ModSettings& settings,
                                const ProgressMetrics& m) {
    constexpr wchar_t kSepSentinel = L'\x1F';

    wchar_t pctInt[32]{};
    wchar_t pctOne[32]{};
    swprintf_s(pctInt, L"%d", static_cast<int>(std::llround(m.percent)));
    swprintf_s(pctOne, L"%.1f", m.percent);

    struct Token {
        PCWSTR key;
        std::wstring value;
    };

    const std::vector<Token> tokens = {
        {L"{title}", settings.title},
        {L"{remaining}", std::to_wstring(m.remainingDays)},
        {L"{elapsed}", std::to_wstring(m.elapsedDays)},
        {L"{total}", std::to_wstring(m.totalDays)},
        {L"{past}", std::to_wstring(m.pastDays)},
        {L"{percent}", pctInt},
        {L"{percent1}", pctOne},
        {L"{target}", FormatIsoDate(m.target)},
        {L"{start}", FormatIsoDate(m.start)},
        {L"{today}", FormatIsoDate(m.today)},
        {L"{year}", std::to_wstring(m.today.year)},
        {L"{targetYear}", std::to_wstring(m.target.year)},
        {L"{dayLabel}", m.remainingDays == 1 ? L"day" : L"days"},
        {L"{elapsedLabel}", m.elapsedDays == 1 ? L"day" : L"days"},
        {L"{totalLabel}", m.totalDays == 1 ? L"day" : L"days"},
        {L"{pastLabel}", m.pastDays == 1 ? L"day" : L"days"},
        {L"{status}", m.status},
        {L"{sep}", std::wstring(1, kSepSentinel)},
        {L"{nl}", L"\n"},
    };

    std::wstring expanded;
    const std::wstring& fmt = settings.captionFormat;
    size_t i = 0;
    while (i < fmt.size()) {
        bool matched = false;
        if (fmt[i] == L'{') {
            for (const auto& token : tokens) {
                size_t keyLen = wcslen(token.key);
                if (fmt.compare(i, keyLen, token.key) == 0) {
                    expanded.append(token.value);
                    i += keyLen;
                    matched = true;
                    break;
                }
            }
        }
        if (!matched) {
            expanded.push_back(fmt[i]);
            ++i;
        }
    }

    std::wstring normalized;
    size_t lineStart = 0;
    while (lineStart <= expanded.size()) {
        size_t nlPos = expanded.find(L'\n', lineStart);
        std::wstring_view line =
            (nlPos == std::wstring::npos)
                ? std::wstring_view(expanded).substr(lineStart)
                : std::wstring_view(expanded).substr(lineStart,
                                                     nlPos - lineStart);

        std::vector<std::wstring> parts;
        size_t segStart = 0;
        while (segStart <= line.size()) {
            size_t sepPos = line.find(kSepSentinel, segStart);
            std::wstring_view seg =
                (sepPos == std::wstring_view::npos)
                    ? line.substr(segStart)
                    : line.substr(segStart, sepPos - segStart);
            std::wstring trimmed = TrimWhitespace(seg);
            if (!trimmed.empty()) {
                parts.push_back(std::move(trimmed));
            }
            if (sepPos == std::wstring_view::npos) {
                break;
            }
            segStart = sepPos + 1;
        }

        if (!normalized.empty() && !parts.empty()) {
            normalized.push_back(L'\n');
        }
        for (size_t p = 0; p < parts.size(); ++p) {
            if (p > 0) {
                normalized.append(L"  \u00B7  ");
            }
            normalized.append(parts[p]);
        }

        if (nlPos == std::wstring::npos) {
            break;
        }
        lineStart = nlPos + 1;
    }

    return normalized;
}

std::wstring MakeDynamicSelectKey(PCWSTR settingPath, PCWSTR value) {
    std::wstring key = L"::wh_select_option::";
    key.append(settingPath);
    key.append(L"::");
    key.append(value);
    return key;
}

bool PopulateInstalledFontOptions() {
    ComPtr<IDWriteFactory> dwriteFactory;
    HRESULT hr = DWriteCreateFactory(
        DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
        reinterpret_cast<IUnknown**>(dwriteFactory.ReleaseAndGetAddressOf()));
    if (FAILED(hr) || !dwriteFactory) {
        Wh_Log(L"DWriteCreateFactory failed during font enumeration: 0x%08X",
               hr);
        return false;
    }

    ComPtr<IDWriteFontCollection> fontCollection;
    hr = dwriteFactory->GetSystemFontCollection(
        fontCollection.ReleaseAndGetAddressOf(), TRUE);
    if (FAILED(hr) || !fontCollection) {
        Wh_Log(L"GetSystemFontCollection failed: 0x%08X", hr);
        return false;
    }

    wchar_t userLocale[LOCALE_NAME_MAX_LENGTH]{};
    GetUserDefaultLocaleName(userLocale, LOCALE_NAME_MAX_LENGTH);

    UINT32 count = fontCollection->GetFontFamilyCount();
    std::vector<std::wstring> families;
    families.reserve(count);

    for (UINT32 i = 0; i < count; ++i) {
        ComPtr<IDWriteFontFamily> family;
        if (FAILED(fontCollection->GetFontFamily(
                i, family.ReleaseAndGetAddressOf())) ||
            !family) {
            continue;
        }
        ComPtr<IDWriteLocalizedStrings> names;
        if (FAILED(family->GetFamilyNames(names.ReleaseAndGetAddressOf())) ||
            !names) {
            continue;
        }

        UINT32 index = 0;
        BOOL exists = FALSE;
        if (userLocale[0] != L'\0') {
            names->FindLocaleName(userLocale, &index, &exists);
        }
        if (!exists) {
            names->FindLocaleName(L"en-us", &index, &exists);
        }
        if (!exists) {
            index = 0;
        }

        UINT32 len = 0;
        if (FAILED(names->GetStringLength(index, &len)) || len == 0) {
            continue;
        }
        std::wstring name(len + 1, L'\0');
        if (SUCCEEDED(names->GetString(index, name.data(), len + 1))) {
            name.resize(len);
            families.push_back(std::move(name));
        }
    }

    std::sort(families.begin(), families.end(),
              [](const std::wstring& a, const std::wstring& b) {
                  return CompareStringOrdinal(a.c_str(), -1, b.c_str(), -1,
                                              TRUE) == CSTR_LESS_THAN;
              });
    families.erase(
        std::unique(families.begin(), families.end(),
                    [](const std::wstring& a, const std::wstring& b) {
                        return CompareStringOrdinal(a.c_str(), -1, b.c_str(),
                                                    -1, TRUE) == CSTR_EQUAL;
                    }),
        families.end());

    int prevCount = Wh_GetIntValue(kFontOptCountKey, 0);
    std::vector<std::wstring> prevFamilies;
    prevFamilies.reserve(std::max(0, prevCount));
    wchar_t prevKey[48]{};
    wchar_t prevVal[256]{};
    for (int i = 0; i < prevCount; ++i) {
        swprintf_s(prevKey, L"cachedFontOption_%d", i);
        size_t len = Wh_GetStringValue(prevKey, prevVal, ARRAYSIZE(prevVal));
        if (len > 0) {
            prevFamilies.emplace_back(prevVal, len);
        }
    }

    if (prevFamilies == families && prevCount == static_cast<int>(families.size())) {
        return true;
    }

    for (const auto& oldName : prevFamilies) {
        Wh_DeleteValue(
            MakeDynamicSelectKey(kFontSettingPath, oldName.c_str()).c_str());
        Wh_DeleteValue(
            MakeDynamicSelectKey(kDisplayFontSettingPath, oldName.c_str())
                .c_str());
    }
    for (int i = static_cast<int>(families.size()); i < prevCount; ++i) {
        swprintf_s(prevKey, L"cachedFontOption_%d", i);
        Wh_DeleteValue(prevKey);
    }

    Wh_SetStringValue(MakeDynamicSelectKey(kDisplayFontSettingPath, L"").c_str(),
                      L"Auto (Match System Display / Body Font)");
    int savedCount = 0;
    for (const auto& familyName : families) {
        Wh_SetStringValue(
            MakeDynamicSelectKey(kFontSettingPath, familyName.c_str()).c_str(),
            familyName.c_str());
        Wh_SetStringValue(
            MakeDynamicSelectKey(kDisplayFontSettingPath, familyName.c_str())
                .c_str(),
            familyName.c_str());
        swprintf_s(prevKey, L"cachedFontOption_%d", savedCount);
        Wh_SetStringValue(prevKey, familyName.c_str());
        ++savedCount;
    }
    Wh_SetIntValue(kFontOptCountKey, savedCount);
    return true;
}

bool FontFamilyExists(IDWriteFontCollection* fontCollection,
                      const std::wstring& familyName) noexcept {
    if (!fontCollection || familyName.empty()) {
        return false;
    }
    UINT32 index = 0;
    BOOL exists = FALSE;
    return SUCCEEDED(fontCollection->FindFamilyName(familyName.c_str(), &index,
                                                    &exists)) &&
           exists;
}

std::wstring ResolveBodyFont(IDWriteFactory* dwriteFactory,
                             const std::wstring& requested) {
    ComPtr<IDWriteFontCollection> fc;
    if (FAILED(dwriteFactory->GetSystemFontCollection(
            fc.ReleaseAndGetAddressOf(), FALSE)) ||
        !fc) {
        return L"Segoe UI";
    }
    if (FontFamilyExists(fc.Get(), requested)) {
        return requested;
    }
    if (FontFamilyExists(fc.Get(), L"Segoe UI Variable Text")) {
        return L"Segoe UI Variable Text";
    }
    return L"Segoe UI";
}

std::wstring ResolveDisplayFont(IDWriteFactory* dwriteFactory,
                                const std::wstring& requestedDisplay,
                                const std::wstring& resolvedBody) {
    ComPtr<IDWriteFontCollection> fc;
    if (FAILED(dwriteFactory->GetSystemFontCollection(
            fc.ReleaseAndGetAddressOf(), FALSE)) ||
        !fc) {
        return resolvedBody;
    }
    if (!requestedDisplay.empty()) {
        if (FontFamilyExists(fc.Get(), requestedDisplay)) {
            return requestedDisplay;
        }
        Wh_Log(L"Requested display font '%s' not found; using '%s'",
               requestedDisplay.c_str(), resolvedBody.c_str());
    }
    if (resolvedBody == L"Segoe UI Variable Text" &&
        FontFamilyExists(fc.Get(), L"Segoe UI Variable Display")) {
        return L"Segoe UI Variable Display";
    }
    return resolvedBody;
}

struct MeasuredText {
    ComPtr<IDWriteTextLayout> layout;
    float width = 0.0f;
    float height = 0.0f;
};

MeasuredText BuildTextLayout(IDWriteFactory* dwriteFactory,
                             const std::wstring& text,
                             const std::wstring& fontFamily,
                             DWRITE_FONT_WEIGHT weight,
                             float fontSize,
                             float letterSpacingEm = 0.0f,
                             bool tabularFigures = false,
                             float maxWidth = 4096.0f,
                             float maxHeight = 512.0f) {
    MeasuredText out{};
    if (text.empty()) {
        return out;
    }

    ComPtr<IDWriteTextFormat> format;
    HRESULT hr = dwriteFactory->CreateTextFormat(
        fontFamily.c_str(), nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
        DWRITE_FONT_STRETCH_NORMAL, fontSize, L"",
        format.ReleaseAndGetAddressOf());
    if (FAILED(hr) || !format) {
        return out;
    }

    format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    hr = dwriteFactory->CreateTextLayout(
        text.c_str(), static_cast<UINT32>(text.size()), format.Get(), maxWidth,
        maxHeight, out.layout.ReleaseAndGetAddressOf());
    if (FAILED(hr) || !out.layout) {
        return out;
    }

    const DWRITE_TEXT_RANGE fullRange{0, static_cast<UINT32>(text.size())};
    if (tabularFigures) {
        ComPtr<IDWriteTypography> typography;
        if (SUCCEEDED(dwriteFactory->CreateTypography(
                typography.ReleaseAndGetAddressOf())) &&
            typography) {
            DWRITE_FONT_FEATURE tnum{};
            tnum.nameTag = DWRITE_FONT_FEATURE_TAG_TABULAR_FIGURES;
            tnum.parameter = 1;
            typography->AddFontFeature(tnum);
            out.layout->SetTypography(typography.Get(), fullRange);
        }
    }

    if (std::fabs(letterSpacingEm) > 0.0001f) {
        ComPtr<IDWriteTextLayout1> layout1;
        if (SUCCEEDED(out.layout.As(&layout1)) && layout1) {
            float spacingDip = fontSize * letterSpacingEm;
            layout1->SetCharacterSpacing(spacingDip * 0.5f, spacingDip * 0.5f,
                                         0.0f, fullRange);
        }
    }

    DWRITE_TEXT_METRICS metrics{};
    if (SUCCEEDED(out.layout->GetMetrics(&metrics))) {
        out.width = metrics.widthIncludingTrailingWhitespace;
        out.height = metrics.height;
    }
    return out;
}

void DrawSparkleIcon(ID2D1RenderTarget* rt,
                     ID2D1Factory* d2dFactory,
                     float cx,
                     float cy,
                     float radius,
                     ID2D1Brush* brush) {
    ComPtr<ID2D1PathGeometry> path;
    if (FAILED(d2dFactory->CreatePathGeometry(path.ReleaseAndGetAddressOf())) ||
        !path) {
        return;
    }
    ComPtr<ID2D1GeometrySink> sink;
    if (FAILED(path->Open(sink.ReleaseAndGetAddressOf())) || !sink) {
        return;
    }
    const float inner = radius * 0.24f;
    sink->BeginFigure(D2D1::Point2F(cx, cy - radius), D2D1_FIGURE_BEGIN_FILLED);
    sink->AddQuadraticBezier(
        D2D1::QuadraticBezierSegment(D2D1::Point2F(cx + inner, cy - inner),
                                     D2D1::Point2F(cx + radius, cy)));
    sink->AddQuadraticBezier(
        D2D1::QuadraticBezierSegment(D2D1::Point2F(cx + inner, cy + inner),
                                     D2D1::Point2F(cx, cy + radius)));
    sink->AddQuadraticBezier(
        D2D1::QuadraticBezierSegment(D2D1::Point2F(cx - inner, cy + inner),
                                     D2D1::Point2F(cx - radius, cy)));
    sink->AddQuadraticBezier(
        D2D1::QuadraticBezierSegment(D2D1::Point2F(cx - inner, cy - inner),
                                     D2D1::Point2F(cx, cy - radius)));
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    if (SUCCEEDED(sink->Close())) {
        rt->FillGeometry(path.Get(), brush);
    }
}

void DrawClockIcon(ID2D1RenderTarget* rt,
                   float cx,
                   float cy,
                   float radius,
                   float strokeWidth,
                   ID2D1Brush* brush,
                   ID2D1StrokeStyle* strokeStyle) {
    rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), radius, radius), brush,
                    strokeWidth, strokeStyle);
    rt->DrawLine(D2D1::Point2F(cx, cy - radius * 0.52f),
                 D2D1::Point2F(cx, cy + radius * 0.04f), brush, strokeWidth,
                 strokeStyle);
    rt->DrawLine(D2D1::Point2F(cx, cy + radius * 0.04f),
                 D2D1::Point2F(cx + radius * 0.42f, cy + radius * 0.28f),
                 brush, strokeWidth, strokeStyle);
}

void DrawCheckCircleIcon(ID2D1RenderTarget* rt,
                         ID2D1Factory* d2dFactory,
                         float cx,
                         float cy,
                         float radius,
                         float strokeWidth,
                         ID2D1Brush* brush,
                         ID2D1StrokeStyle* strokeStyle) {
    rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), radius, radius), brush,
                    strokeWidth, strokeStyle);
    ComPtr<ID2D1PathGeometry> check;
    if (FAILED(d2dFactory->CreatePathGeometry(check.ReleaseAndGetAddressOf())) ||
        !check) {
        return;
    }
    ComPtr<ID2D1GeometrySink> sink;
    if (FAILED(check->Open(sink.ReleaseAndGetAddressOf())) || !sink) {
        return;
    }
    sink->BeginFigure(
        D2D1::Point2F(cx - radius * 0.44f, cy + radius * 0.02f),
        D2D1_FIGURE_BEGIN_HOLLOW);
    sink->AddLine(D2D1::Point2F(cx - radius * 0.12f, cy + radius * 0.34f));
    sink->AddLine(D2D1::Point2F(cx + radius * 0.46f, cy - radius * 0.30f));
    sink->EndFigure(D2D1_FIGURE_END_OPEN);
    if (SUCCEEDED(sink->Close())) {
        rt->DrawGeometry(check.Get(), brush, strokeWidth, strokeStyle);
    }
}

void DrawCalendarIcon(ID2D1RenderTarget* rt,
                      float cx,
                      float cy,
                      float radius,
                      float strokeWidth,
                      ID2D1Brush* brush,
                      ID2D1Brush* accentBrush,
                      ID2D1StrokeStyle* strokeStyle) {
    float left = cx - radius * 0.88f;
    float right = cx + radius * 0.88f;
    float top = cy - radius * 0.68f;
    float bottom = cy + radius * 0.90f;
    float corner = radius * 0.28f;
    rt->DrawRoundedRectangle(
        D2D1::RoundedRect(D2D1::RectF(left, top, right, bottom), corner, corner),
        brush, strokeWidth, strokeStyle);
    float headerY = top + (bottom - top) * 0.36f;
    rt->DrawLine(D2D1::Point2F(left, headerY), D2D1::Point2F(right, headerY),
                 brush, strokeWidth, strokeStyle);
    rt->DrawLine(D2D1::Point2F(cx - radius * 0.40f, top - radius * 0.24f),
                 D2D1::Point2F(cx - radius * 0.40f, top + radius * 0.12f),
                 brush, strokeWidth, strokeStyle);
    rt->DrawLine(D2D1::Point2F(cx + radius * 0.40f, top - radius * 0.24f),
                 D2D1::Point2F(cx + radius * 0.40f, top + radius * 0.12f),
                 brush, strokeWidth, strokeStyle);
    rt->FillEllipse(
        D2D1::Ellipse(D2D1::Point2F(cx, headerY + (bottom - headerY) * 0.52f),
                      radius * 0.20f, radius * 0.20f),
        accentBrush);
}

void DrawProgressRing(ID2D1RenderTarget* rt,
                      ID2D1Factory* d2dFactory,
                      float cx,
                      float cy,
                      float radius,
                      float strokeWidth,
                      double percent,
                      ID2D1Brush* trackBrush,
                      ID2D1Brush* fillBrush,
                      ID2D1StrokeStyle* strokeStyle) {
    rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), radius, radius),
                    trackBrush, strokeWidth);
    double frac = std::clamp(percent / 100.0, 0.0, 1.0);
    if (frac <= 0.002) {
        return;
    }
    if (frac >= 0.998) {
        rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), radius, radius),
                        fillBrush, strokeWidth);
        return;
    }

    float startAngle = -kPi * 0.5f;
    float sweepAngle = static_cast<float>(frac * 2.0 * kPi);
    float endAngle = startAngle + sweepAngle;

    D2D1_POINT_2F startPt{cx + std::cos(startAngle) * radius,
                          cy + std::sin(startAngle) * radius};
    D2D1_POINT_2F endPt{cx + std::cos(endAngle) * radius,
                        cy + std::sin(endAngle) * radius};

    ComPtr<ID2D1PathGeometry> arc;
    if (FAILED(d2dFactory->CreatePathGeometry(arc.ReleaseAndGetAddressOf())) ||
        !arc) {
        return;
    }
    ComPtr<ID2D1GeometrySink> sink;
    if (FAILED(arc->Open(sink.ReleaseAndGetAddressOf())) || !sink) {
        return;
    }
    sink->BeginFigure(startPt, D2D1_FIGURE_BEGIN_HOLLOW);
    sink->AddArc(D2D1::ArcSegment(
        endPt, D2D1::SizeF(radius, radius), 0.0f,
        D2D1_SWEEP_DIRECTION_CLOCKWISE,
        sweepAngle > kPi ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL));
    sink->EndFigure(D2D1_FIGURE_END_OPEN);
    if (SUCCEEDED(sink->Close())) {
        rt->DrawGeometry(arc.Get(), fillBrush, strokeWidth, strokeStyle);
    }
}

void DrawLinearProgressBar(ID2D1RenderTarget* rt,
                           D2D1_RECT_F rect,
                           double percent,
                           ID2D1Brush* trackBrush,
                           ID2D1Brush* fillBrush) {
    float h = rect.bottom - rect.top;
    float r = h * 0.5f;
    rt->FillRoundedRectangle(D2D1::RoundedRect(rect, r, r), trackBrush);
    double frac = std::clamp(percent / 100.0, 0.0, 1.0);
    if (frac <= 0.002) {
        return;
    }
    float fillW = std::max(h, (rect.right - rect.left) * static_cast<float>(frac));
    D2D1_RECT_F fillRect = D2D1::RectF(
        rect.left, rect.top, std::min(rect.right, rect.left + fillW), rect.bottom);
    rt->FillRoundedRectangle(D2D1::RoundedRect(fillRect, r, r), fillBrush);
}

float ComputeCornerRadius(float height, CornerStyle style) noexcept {
    switch (style) {
        case CornerStyle::Pill:
            return height * 0.5f;
        case CornerStyle::Rounded:
            return std::min(height * 0.34f, 22.0f);
        case CornerStyle::Subtle:
            return std::min(height * 0.18f, 10.0f);
    }
    return height * 0.5f;
}

float EstimateCaptionBandHeight(const ModSettings& settings,
                                const std::wstring& classicCaption,
                                float dpiScale,
                                float baseFontSize) noexcept {
    if (!settings.showCaption) {
        return 0.0f;
    }
    switch (settings.captionStyle) {
        case CaptionStyle::ExpressivePills:
            return std::max(52.0f * dpiScale, baseFontSize * 2.55f);
        case CaptionStyle::ExpressiveBanner:
            return std::max(84.0f * dpiScale, baseFontSize * 4.10f);
        case CaptionStyle::Editorial:
            return std::max(70.0f * dpiScale, baseFontSize * 3.35f);
        case CaptionStyle::Classic: {
            if (classicCaption.empty()) {
                return 0.0f;
            }
            size_t lines =
                1 + static_cast<size_t>(std::count(classicCaption.begin(),
                                                   classicCaption.end(), L'\n'));
            float lineH =
                baseFontSize *
                (static_cast<float>(settings.captionLineSpacing) / 100.0f);
            return lineH * static_cast<float>(lines) + 8.0f * dpiScale;
        }
    }
    return 0.0f;
}

struct GridLayout {
    int cols = 1;
    int rows = 1;
    float pitch = 10.0f;
    float radius = 3.0f;
    float gridLeft = 0.0f;
    float gridTop = 0.0f;
    float gridWidth = 0.0f;
    float gridHeight = 0.0f;
    float captionTop = 0.0f;
    float captionHeight = 0.0f;
    float fontSize = 18.0f;
    float dpiScale = 1.0f;
};

GridLayout ComputeLayout(int width,
                         int height,
                         int64_t totalDays,
                         const ModSettings& settings,
                         const std::wstring& classicCaption) noexcept {
    GridLayout layout{};
    const float fw = static_cast<float>(width);
    const float fh = static_cast<float>(height);
    layout.dpiScale = std::max(0.75f, fh / 1080.0f);

    const float marginX = std::max(56.0f * layout.dpiScale, fw * 0.08f);
    const float marginTop = std::max(56.0f * layout.dpiScale, fh * 0.10f);
    const float marginBottom = std::max(72.0f * layout.dpiScale, fh * 0.12f);

    layout.fontSize =
        (settings.captionFontSize > 0)
            ? static_cast<float>(settings.captionFontSize)
            : std::clamp(20.0f * layout.dpiScale, 13.0f, 40.0f);

    const bool hasCaption =
        settings.showCaption &&
        (settings.captionStyle != CaptionStyle::Classic ||
         !classicCaption.empty());

    layout.captionHeight =
        hasCaption ? EstimateCaptionBandHeight(settings, classicCaption,
                                               layout.dpiScale, layout.fontSize)
                   : 0.0f;
    const float captionGap =
        hasCaption ? std::max(28.0f * layout.dpiScale, fh * 0.036f) : 0.0f;

    const float safeW = std::max(100.0f, fw - marginX * 2.0f);
    const float safeH =
        std::max(100.0f, fh - marginTop - marginBottom - layout.captionHeight -
                             captionGap);

    const float scaleFactor = static_cast<float>(settings.dotScale) / 100.0f;
    const float targetW = safeW * std::min(1.0f, scaleFactor);
    const float targetH = safeH * std::min(1.0f, scaleFactor);

    const int count = static_cast<int>(std::max<int64_t>(1, totalDays));
    if (settings.gridColumns > 0) {
        layout.cols = std::clamp(settings.gridColumns, 1, count);
        layout.rows = (count + layout.cols - 1) / layout.cols;
        layout.pitch = std::min(targetW / static_cast<float>(layout.cols),
                                targetH / static_cast<float>(layout.rows));
    } else {
        const float aspect = targetW / targetH;
        int approxCols =
            std::max(1, static_cast<int>(std::round(std::sqrt(count * aspect))));
        int minCols = std::max(1, approxCols / 2);
        int maxCols = std::min(count, approxCols * 2 + 4);

        float bestScore = -1.0f;
        int bestCols = approxCols;
        for (int c = minCols; c <= maxCols; ++c) {
            int r = (count + c - 1) / c;
            float pitch = std::min(targetW / static_cast<float>(c),
                                   targetH / static_cast<float>(r));
            float fillRatio =
                static_cast<float>(count) / static_cast<float>(c * r);
            float score = pitch * (0.85f + 0.15f * fillRatio);
            if (score > bestScore) {
                bestScore = score;
                bestCols = c;
            }
        }
        layout.cols = bestCols;
        layout.rows = (count + layout.cols - 1) / layout.cols;
        layout.pitch = std::min(targetW / static_cast<float>(layout.cols),
                                targetH / static_cast<float>(layout.rows));
    }

    const float maxPitch = 72.0f * layout.dpiScale;
    layout.pitch = std::min(layout.pitch, maxPitch);
    if (scaleFactor > 1.0f) {
        float expandedPitch = layout.pitch * scaleFactor;
        float capPitch = std::min(safeW / static_cast<float>(layout.cols),
                                  safeH / static_cast<float>(layout.rows));
        layout.pitch = std::min(expandedPitch, capPitch);
    }

    layout.radius =
        std::clamp(layout.pitch * 0.29f, 1.4f, 22.0f * layout.dpiScale);
    layout.gridWidth = layout.pitch * static_cast<float>(layout.cols);
    layout.gridHeight = layout.pitch * static_cast<float>(layout.rows);

    switch (settings.horizontalAlign) {
        case HorizontalAlign::Left:
            layout.gridLeft = marginX;
            break;
        case HorizontalAlign::Right:
            layout.gridLeft = fw - marginX - layout.gridWidth;
            break;
        case HorizontalAlign::Center:
            layout.gridLeft = (fw - layout.gridWidth) * 0.5f;
            break;
    }

    const float blockHeight =
        layout.gridHeight + captionGap + layout.captionHeight;
    const float verticalOrigin =
        marginTop +
        std::max(0.0f, (fh - marginTop - marginBottom - blockHeight) * 0.5f);

    if (hasCaption && settings.captionPosition == CaptionPosition::Top) {
        layout.captionTop = verticalOrigin;
        layout.gridTop = verticalOrigin + layout.captionHeight + captionGap;
    } else {
        layout.gridTop = verticalOrigin;
        layout.captionTop = verticalOrigin + layout.gridHeight + captionGap;
    }

    return layout;
}

void GetAlignedSpanBounds(int width,
                          const GridLayout& layout,
                          float* outLeft,
                          float* outRight) noexcept {
    const float halfPitch = layout.pitch * 0.5f;
    const float dotEdgeInset = std::max(0.0f, halfPitch - layout.radius);
    const float marginX = std::max(56.0f * layout.dpiScale,
                                   static_cast<float>(width) * 0.08f);
    *outLeft = layout.gridLeft + dotEdgeInset;
    *outRight = layout.gridLeft + layout.gridWidth - dotEdgeInset;
    if (*outRight - *outLeft < 240.0f * layout.dpiScale) {
        *outLeft = marginX;
        *outRight = static_cast<float>(width) - marginX;
    }
}

void RenderExpressivePillsCaption(ID2D1RenderTarget* rt,
                                  ID2D1Factory* d2dFactory,
                                  IDWriteFactory* dwriteFactory,
                                  ID2D1StrokeStyle* roundStroke,
                                  int width,
                                  const GridLayout& layout,
                                  const ModSettings& settings,
                                  const ProgressMetrics& metrics,
                                  const ResolvedPalette& palette,
                                  const std::wstring& displayFont,
                                  const std::wstring& bodyFont) {
    ComPtr<ID2D1SolidColorBrush> surfaceBrush;
    ComPtr<ID2D1SolidColorBrush> surfaceHighBrush;
    ComPtr<ID2D1SolidColorBrush> outlineBrush;
    ComPtr<ID2D1SolidColorBrush> primaryContBrush;
    ComPtr<ID2D1SolidColorBrush> primaryContOutlineBrush;
    ComPtr<ID2D1SolidColorBrush> onPrimaryContBrush;
    ComPtr<ID2D1SolidColorBrush> onSurfaceBrush;
    ComPtr<ID2D1SolidColorBrush> onSurfaceVarBrush;
    ComPtr<ID2D1SolidColorBrush> accentBrush;
    ComPtr<ID2D1SolidColorBrush> trackBrush;

    if (FAILED(rt->CreateSolidColorBrush(
            palette.surfaceContainer, surfaceBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.surfaceContainerHigh,
            surfaceHighBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.outlineVariant, outlineBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.primaryContainer,
            primaryContBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.primaryContainerOutline,
            primaryContOutlineBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.onPrimaryContainer,
            onPrimaryContBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.onSurface, onSurfaceBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.onSurfaceVariant,
            onSurfaceVarBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.todayDot, accentBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.progressTrack, trackBrush.ReleaseAndGetAddressOf()))) {
        return;
    }

    const float scale = layout.dpiScale;
    const float base = layout.fontSize;
    const float letterEm =
        static_cast<float>(settings.captionLetterSpacing) / 100.0f;
    const float pillH = std::max(46.0f * scale, base * 2.38f);
    const float pillPadX = pillH * 0.42f;
    const float pillGap = 12.0f * scale;
    const float iconSize = pillH * 0.36f;
    const float iconGap = 9.0f * scale;
    const float inlineGap = 6.0f * scale;
    const float strokeW = std::max(1.0f, 1.15f * scale);
    const float iconStrokeW = std::max(1.5f, 1.85f * scale);

    enum class PillKind {
        Title,
        Countdown,
        Progress,
        Target,
    };

    struct PillItem {
        PillKind kind = PillKind::Title;
        MeasuredText primary;
        MeasuredText secondary;
        float width = 0.0f;
        bool hasIcon = false;
        bool hasRing = false;
    };

    std::vector<PillItem> pills;

    if (!settings.title.empty()) {
        PillItem p{};
        p.kind = PillKind::Title;
        p.hasIcon = settings.showCaptionIcons;
        p.primary = BuildTextLayout(dwriteFactory, settings.title, displayFont,
                                    settings.captionEmphasisWeight, base * 0.96f,
                                    letterEm, false);
        p.width = pillPadX * 2.0f + p.primary.width +
                  (p.hasIcon ? (iconSize + iconGap) : 0.0f);
        pills.push_back(std::move(p));
    }

    {
        PillItem p{};
        p.kind = PillKind::Countdown;
        p.hasIcon = settings.showCaptionIcons;
        if (metrics.remainingDays == 0 && metrics.pastDays == 0) {
            p.primary = BuildTextLayout(
                dwriteFactory, L"Target reached", displayFont,
                settings.captionEmphasisWeight, base * 0.94f, letterEm * 0.5f,
                false);
            p.width = pillPadX * 2.0f + p.primary.width +
                      (p.hasIcon ? (iconSize + iconGap) : 0.0f);
        } else {
            std::wstring heroNum = std::to_wstring(metrics.remainingDays);
            std::wstring unit =
                metrics.remainingDays == 1 ? L"day left" : L"days left";
            if (metrics.remainingDays == 0 && metrics.pastDays > 0) {
                heroNum = L"+" + std::to_wstring(metrics.pastDays);
                unit = metrics.pastDays == 1 ? L"day past" : L"days past";
            }
            p.primary = BuildTextLayout(
                dwriteFactory, heroNum, displayFont,
                settings.captionEmphasisWeight, base * 1.10f, letterEm, true);
            p.secondary = BuildTextLayout(dwriteFactory, unit, bodyFont,
                                          settings.captionFontWeight,
                                          base * 0.84f, 0.01f, false);
            p.width = pillPadX * 2.0f + p.primary.width + inlineGap +
                      p.secondary.width +
                      (p.hasIcon ? (iconSize + iconGap) : 0.0f);
        }
        pills.push_back(std::move(p));
    }

    {
        PillItem p{};
        p.kind = PillKind::Progress;
        p.hasRing = settings.showProgressVisual;
        std::wstring pctText = FormatPercentCompact(metrics.percent);
        std::wstring ratio = std::to_wstring(metrics.elapsedDays +
                                             (metrics.todayIndex >= 0 ? 1 : 0)) +
                             L"/" + std::to_wstring(metrics.totalDays);
        p.primary = BuildTextLayout(dwriteFactory, pctText, displayFont,
                                    settings.captionEmphasisWeight, base * 0.94f,
                                    letterEm * 0.5f, true);
        p.secondary = BuildTextLayout(dwriteFactory, ratio, bodyFont,
                                      settings.captionFontWeight, base * 0.80f,
                                      0.01f, true);
        p.width = pillPadX * 2.0f + p.primary.width + inlineGap * 1.1f +
                  p.secondary.width + (p.hasRing ? (iconSize + iconGap) : 0.0f);
        pills.push_back(std::move(p));
    }

    {
        PillItem p{};
        p.kind = PillKind::Target;
        p.hasIcon = settings.showCaptionIcons;
        p.primary = BuildTextLayout(dwriteFactory, FormatShortDate(metrics.target),
                                    bodyFont, settings.captionFontWeight,
                                    base * 0.88f, 0.005f, true);
        p.width = pillPadX * 2.0f + p.primary.width +
                  (p.hasIcon ? (iconSize + iconGap) : 0.0f);
        pills.push_back(std::move(p));
    }

    float totalWidth = 0.0f;
    for (size_t i = 0; i < pills.size(); ++i) {
        totalWidth += pills[i].width;
        if (i > 0) {
            totalWidth += pillGap;
        }
    }

    float spanLeft = 0.0f;
    float spanRight = 0.0f;
    GetAlignedSpanBounds(width, layout, &spanLeft, &spanRight);

    float startX = 0.0f;
    switch (settings.horizontalAlign) {
        case HorizontalAlign::Left:
            startX = spanLeft;
            break;
        case HorizontalAlign::Right:
            startX = spanRight - totalWidth;
            break;
        case HorizontalAlign::Center:
            startX = (static_cast<float>(width) - totalWidth) * 0.5f;
            break;
    }
    const float minEdge = 24.0f * scale;
    startX = std::clamp(
        startX, minEdge,
        std::max(minEdge, static_cast<float>(width) - minEdge - totalWidth));

    const float pillTop =
        layout.captionTop + (layout.captionHeight - pillH) * 0.5f;
    const float pillCY = pillTop + pillH * 0.5f;
    const float cornerR = ComputeCornerRadius(pillH, settings.captionCornerStyle);

    float x = startX;
    for (const auto& p : pills) {
        D2D1_RECT_F rect = D2D1::RectF(x, pillTop, x + p.width, pillTop + pillH);
        D2D1_ROUNDED_RECT rounded = D2D1::RoundedRect(rect, cornerR, cornerR);

        ID2D1Brush* fill = surfaceBrush.Get();
        ID2D1Brush* border = outlineBrush.Get();
        ID2D1Brush* mainInk = onSurfaceBrush.Get();
        ID2D1Brush* subInk = onSurfaceVarBrush.Get();

        if (p.kind == PillKind::Title) {
            fill = surfaceHighBrush.Get();
        } else if (p.kind == PillKind::Countdown) {
            fill = primaryContBrush.Get();
            border = primaryContOutlineBrush.Get();
            mainInk = onPrimaryContBrush.Get();
            subInk = onPrimaryContBrush.Get();
        }

        rt->FillRoundedRectangle(rounded, fill);
        rt->DrawRoundedRectangle(rounded, border, strokeW);

        float cursorX = x + pillPadX;
        if (p.hasIcon) {
            float iconCX = cursorX + iconSize * 0.5f;
            float iconR = iconSize * 0.45f;
            if (p.kind == PillKind::Title) {
                DrawSparkleIcon(rt, d2dFactory, iconCX, pillCY, iconR * 1.05f,
                                accentBrush.Get());
            } else if (p.kind == PillKind::Countdown) {
                if (metrics.remainingDays == 0) {
                    DrawCheckCircleIcon(rt, d2dFactory, iconCX, pillCY, iconR,
                                        iconStrokeW, mainInk, roundStroke);
                } else {
                    DrawClockIcon(rt, iconCX, pillCY, iconR, iconStrokeW,
                                  mainInk, roundStroke);
                }
            } else if (p.kind == PillKind::Target) {
                DrawCalendarIcon(rt, iconCX, pillCY, iconR, iconStrokeW,
                                 onSurfaceVarBrush.Get(), accentBrush.Get(),
                                 roundStroke);
            }
            cursorX += iconSize + iconGap;
        } else if (p.hasRing) {
            float iconCX = cursorX + iconSize * 0.5f;
            float iconR = iconSize * 0.44f;
            DrawProgressRing(rt, d2dFactory, iconCX, pillCY, iconR,
                             std::max(2.0f, 2.5f * scale), metrics.percent,
                             trackBrush.Get(), accentBrush.Get(), roundStroke);
            cursorX += iconSize + iconGap;
        }

        if (p.primary.layout) {
            float py = pillCY - p.primary.height * 0.5f;
            rt->DrawTextLayout(D2D1::Point2F(cursorX, py), p.primary.layout.Get(),
                               mainInk);
            cursorX += p.primary.width;
        }
        if (p.secondary.layout) {
            cursorX += (p.kind == PillKind::Progress) ? inlineGap * 1.1f : inlineGap;
            float sy = pillCY - p.secondary.height * 0.5f + base * 0.04f;
            rt->DrawTextLayout(D2D1::Point2F(cursorX, sy),
                               p.secondary.layout.Get(), subInk);
        }

        x += p.width + pillGap;
    }
}

void RenderExpressiveBannerCaption(ID2D1RenderTarget* rt,
                                   ID2D1Factory* d2dFactory,
                                   IDWriteFactory* dwriteFactory,
                                   ID2D1StrokeStyle* roundStroke,
                                   int width,
                                   const GridLayout& layout,
                                   const ModSettings& settings,
                                   const ProgressMetrics& metrics,
                                   const ResolvedPalette& palette,
                                   const std::wstring& displayFont,
                                   const std::wstring& bodyFont) {
    ComPtr<ID2D1SolidColorBrush> surfaceBrush;
    ComPtr<ID2D1SolidColorBrush> outlineBrush;
    ComPtr<ID2D1SolidColorBrush> badgeBrush;
    ComPtr<ID2D1SolidColorBrush> onSurfaceBrush;
    ComPtr<ID2D1SolidColorBrush> onSurfaceVarBrush;
    ComPtr<ID2D1SolidColorBrush> onPrimaryContBrush;
    ComPtr<ID2D1SolidColorBrush> accentBrush;
    ComPtr<ID2D1SolidColorBrush> trackBrush;

    if (FAILED(rt->CreateSolidColorBrush(
            palette.surfaceContainer, surfaceBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.outlineVariant, outlineBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.primaryContainer, badgeBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.onSurface, onSurfaceBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.onSurfaceVariant,
            onSurfaceVarBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.onPrimaryContainer,
            onPrimaryContBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.todayDot, accentBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.progressTrack, trackBrush.ReleaseAndGetAddressOf()))) {
        return;
    }

    const float scale = layout.dpiScale;
    const float base = layout.fontSize;
    const float letterEm =
        static_cast<float>(settings.captionLetterSpacing) / 100.0f;

    float spanLeft = 0.0f;
    float spanRight = 0.0f;
    GetAlignedSpanBounds(width, layout, &spanLeft, &spanRight);
    const float maxCardW = spanRight - spanLeft;
    const float cardW =
        std::clamp(maxCardW, 420.0f * scale, std::max(420.0f * scale, maxCardW));
    const float cardH = layout.captionHeight;

    float cardLeft = spanLeft;
    if (settings.horizontalAlign == HorizontalAlign::Right) {
        cardLeft = spanRight - cardW;
    } else if (settings.horizontalAlign == HorizontalAlign::Center) {
        cardLeft = (static_cast<float>(width) - cardW) * 0.5f;
    }

    const float cardTop = layout.captionTop;
    const float cornerR =
        ComputeCornerRadius(cardH * 0.62f, settings.captionCornerStyle);
    D2D1_RECT_F cardRect =
        D2D1::RectF(cardLeft, cardTop, cardLeft + cardW, cardTop + cardH);
    rt->FillRoundedRectangle(D2D1::RoundedRect(cardRect, cornerR, cornerR),
                             surfaceBrush.Get());
    rt->DrawRoundedRectangle(D2D1::RoundedRect(cardRect, cornerR, cornerR),
                             outlineBrush.Get(), std::max(1.0f, 1.15f * scale));

    const float padX = std::max(22.0f * scale, cardH * 0.28f);
    const float padY = std::max(14.0f * scale, cardH * 0.18f);
    const float barH =
        settings.showProgressVisual ? std::max(6.0f * scale, cardH * 0.075f) : 0.0f;
    const float contentTop = cardTop + padY * 0.72f;
    const float contentBottom =
        cardTop + cardH - padY * 0.72f - (barH > 0.0f ? (barH + 13.0f * scale) : 0.0f);
    const float contentCY = (contentTop + contentBottom) * 0.5f;

    float leftX = cardLeft + padX;
    if (settings.showCaptionIcons) {
        float badgeSize = std::min(44.0f * scale, (contentBottom - contentTop) * 0.96f);
        float bTop = contentCY - badgeSize * 0.5f;
        float bR = badgeSize * 0.34f;
        rt->FillRoundedRectangle(
            D2D1::RoundedRect(
                D2D1::RectF(leftX, bTop, leftX + badgeSize, bTop + badgeSize),
                bR, bR),
            badgeBrush.Get());
        if (metrics.remainingDays == 0) {
            DrawCheckCircleIcon(rt, d2dFactory, leftX + badgeSize * 0.5f,
                                contentCY, badgeSize * 0.25f,
                                std::max(1.6f, 2.0f * scale),
                                onPrimaryContBrush.Get(), roundStroke);
        } else {
            DrawSparkleIcon(rt, d2dFactory, leftX + badgeSize * 0.5f, contentCY,
                            badgeSize * 0.26f, onPrimaryContBrush.Get());
        }
        leftX += badgeSize + 15.0f * scale;
    }

    std::wstring heading =
        settings.title.empty() ? ToUpperString(metrics.status) : settings.title;
    std::wstring subline =
        FormatShortDate(metrics.start) + L"  \u2192  " +
        FormatShortDate(metrics.target) + L"  \u00B7  " +
        FormatPercentCompact(metrics.percent);

    MeasuredText headingT = BuildTextLayout(
        dwriteFactory, heading, displayFont, settings.captionEmphasisWeight,
        settings.title.empty() ? base * 0.88f : base * 1.12f,
        settings.title.empty() ? 0.06f : letterEm, false);
    MeasuredText sublineT = BuildTextLayout(
        dwriteFactory, subline, bodyFont, settings.captionFontWeight,
        base * 0.80f, 0.01f, true);

    float leftBlockH = headingT.height + 2.0f * scale + sublineT.height;
    float ly = contentCY - leftBlockH * 0.5f;
    if (headingT.layout) {
        rt->DrawTextLayout(D2D1::Point2F(leftX, ly), headingT.layout.Get(),
                           onSurfaceBrush.Get());
        ly += headingT.height + 2.0f * scale;
    }
    if (sublineT.layout) {
        rt->DrawTextLayout(D2D1::Point2F(leftX, ly), sublineT.layout.Get(),
                           onSurfaceVarBrush.Get());
    }

    std::wstring heroNum = std::to_wstring(metrics.remainingDays);
    std::wstring heroLabel =
        (metrics.remainingDays == 0)
            ? L"TARGET REACHED"
            : (metrics.remainingDays == 1 ? L"DAY LEFT" : L"DAYS LEFT");
    if (metrics.remainingDays == 0 && metrics.pastDays > 0) {
        heroNum = L"+" + std::to_wstring(metrics.pastDays);
        heroLabel = metrics.pastDays == 1 ? L"DAY PAST" : L"DAYS PAST";
    }

    MeasuredText heroT = BuildTextLayout(
        dwriteFactory, heroNum, displayFont, settings.captionEmphasisWeight,
        base * 1.72f, letterEm, true);
    MeasuredText heroLabelT = BuildTextLayout(
        dwriteFactory, heroLabel, bodyFont, DWRITE_FONT_WEIGHT_BOLD,
        base * 0.62f, 0.09f, false);

    float rightX = cardLeft + cardW - padX;
    if (metrics.remainingDays == 0 && metrics.pastDays == 0) {
        MeasuredText doneT = BuildTextLayout(
            dwriteFactory, L"TARGET REACHED", displayFont,
            settings.captionEmphasisWeight, base * 0.92f, 0.06f, false);
        if (doneT.layout) {
            rightX -= doneT.width;
            float dy = contentCY - doneT.height * 0.5f;
            rt->DrawTextLayout(D2D1::Point2F(rightX, dy), doneT.layout.Get(),
                               onPrimaryContBrush.Get());
        }
    } else {
        if (heroLabelT.layout) {
            rightX -= heroLabelT.width;
            float hy = contentCY - heroLabelT.height * 0.5f + base * 0.16f;
            rt->DrawTextLayout(D2D1::Point2F(rightX, hy), heroLabelT.layout.Get(),
                               onSurfaceVarBrush.Get());
            rightX -= 10.0f * scale;
        }
        if (heroT.layout) {
            rightX -= heroT.width;
            float ny = contentCY - heroT.height * 0.5f;
            rt->DrawTextLayout(D2D1::Point2F(rightX, ny), heroT.layout.Get(),
                               onPrimaryContBrush.Get());
        }
    }

    if (barH > 0.0f) {
        D2D1_RECT_F barRect = D2D1::RectF(
            cardLeft + padX, cardTop + cardH - padY * 0.58f - barH,
            cardLeft + cardW - padX, cardTop + cardH - padY * 0.58f);
        DrawLinearProgressBar(rt, barRect, metrics.percent, trackBrush.Get(),
                              accentBrush.Get());
    }
}

void RenderEditorialCaption(ID2D1RenderTarget* rt,
                            ID2D1Factory* d2dFactory,
                            IDWriteFactory* dwriteFactory,
                            ID2D1StrokeStyle* roundStroke,
                            int width,
                            const GridLayout& layout,
                            const ModSettings& settings,
                            const ProgressMetrics& metrics,
                            const ResolvedPalette& palette,
                            const std::wstring& displayFont,
                            const std::wstring& bodyFont) {
    ComPtr<ID2D1SolidColorBrush> onSurfaceBrush;
    ComPtr<ID2D1SolidColorBrush> onSurfaceVarBrush;
    ComPtr<ID2D1SolidColorBrush> accentBrush;
    ComPtr<ID2D1SolidColorBrush> trackBrush;

    if (FAILED(rt->CreateSolidColorBrush(
            palette.onSurface, onSurfaceBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.onSurfaceVariant,
            onSurfaceVarBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.todayDot, accentBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.progressTrack, trackBrush.ReleaseAndGetAddressOf()))) {
        return;
    }

    const float scale = layout.dpiScale;
    const float base = layout.fontSize;
    const float letterEm =
        static_cast<float>(settings.captionLetterSpacing) / 100.0f;

    std::wstring heroText = std::to_wstring(metrics.remainingDays);
    std::wstring heroUnit =
        (metrics.remainingDays == 0)
            ? L"TARGET REACHED"
            : (metrics.remainingDays == 1 ? L"DAY LEFT" : L"DAYS LEFT");
    bool isExactReached = (metrics.remainingDays == 0 && metrics.pastDays == 0);
    if (isExactReached) {
        heroText.clear();
    } else if (metrics.remainingDays == 0 && metrics.pastDays > 0) {
        heroText = L"+" + std::to_wstring(metrics.pastDays);
        heroUnit = metrics.pastDays == 1 ? L"DAY PAST" : L"DAYS PAST";
    }

    MeasuredText titleT =
        settings.title.empty()
            ? MeasuredText{}
            : BuildTextLayout(dwriteFactory, settings.title, displayFont,
                              settings.captionEmphasisWeight, base * 1.48f,
                              letterEm, false);
    MeasuredText heroT =
        isExactReached
            ? MeasuredText{}
            : BuildTextLayout(dwriteFactory, heroText, displayFont,
                              settings.captionEmphasisWeight, base * 1.56f,
                              letterEm, true);
    MeasuredText unitT = BuildTextLayout(
        dwriteFactory, heroUnit, bodyFont, DWRITE_FONT_WEIGHT_BOLD,
        isExactReached ? base * 0.90f : base * 0.68f, 0.10f, false);

    std::wstring metaLine =
        FormatPercentCompact(metrics.percent) + L"  \u00B7  " +
        FormatShortDate(metrics.start) + L" \u2192 " +
        FormatShortDate(metrics.target);
    MeasuredText metaT = BuildTextLayout(
        dwriteFactory, metaLine, bodyFont, settings.captionFontWeight,
        base * 0.80f, 0.02f, true);

    const float iconSize = base * 0.90f;
    const float gap = 10.0f * scale;
    float topRowW = (heroT.layout ? (heroT.width + gap * 0.7f) : 0.0f) + unitT.width;
    if (settings.showCaptionIcons) {
        topRowW += iconSize + gap * 0.8f;
    }
    if (titleT.layout) {
        topRowW += titleT.width + gap * 2.2f;
    }

    const float ringSize = settings.showProgressVisual ? (base * 0.90f) : 0.0f;
    float metaRowW =
        metaT.width + (ringSize > 0.0f ? (ringSize + gap * 0.8f) : 0.0f);

    float spanLeft = 0.0f;
    float spanRight = 0.0f;
    GetAlignedSpanBounds(width, layout, &spanLeft, &spanRight);

    auto alignX = [&](float rowW) -> float {
        switch (settings.horizontalAlign) {
            case HorizontalAlign::Left:
                return spanLeft;
            case HorizontalAlign::Right:
                return spanRight - rowW;
            case HorizontalAlign::Center:
                return (static_cast<float>(width) - rowW) * 0.5f;
        }
        return spanLeft;
    };

    float topRowH = std::max(heroT.height, titleT.height);
    float totalH = topRowH + 6.0f * scale + metaT.height;
    float topY = layout.captionTop + (layout.captionHeight - totalH) * 0.5f;
    float topCY = topY + topRowH * 0.5f;

    float x = alignX(topRowW);
    if (settings.showCaptionIcons) {
        if (metrics.remainingDays == 0) {
            DrawCheckCircleIcon(rt, d2dFactory, x + iconSize * 0.5f, topCY,
                                iconSize * 0.44f, std::max(1.6f, 2.0f * scale),
                                accentBrush.Get(), roundStroke);
        } else {
            DrawSparkleIcon(rt, d2dFactory, x + iconSize * 0.5f, topCY,
                            iconSize * 0.46f, accentBrush.Get());
        }
        x += iconSize + gap * 0.8f;
    }

    if (titleT.layout) {
        rt->DrawTextLayout(
            D2D1::Point2F(x, topCY - titleT.height * 0.5f),
            titleT.layout.Get(), onSurfaceBrush.Get());
        x += titleT.width + gap * 2.2f;
        rt->FillEllipse(
            D2D1::Ellipse(D2D1::Point2F(x - gap * 1.1f, topCY),
                          2.2f * scale, 2.2f * scale),
            onSurfaceVarBrush.Get());
    }

    if (heroT.layout) {
        rt->DrawTextLayout(D2D1::Point2F(x, topCY - heroT.height * 0.5f),
                           heroT.layout.Get(), accentBrush.Get());
        x += heroT.width + gap * 0.7f;
    }
    rt->DrawTextLayout(
        D2D1::Point2F(x, topCY - unitT.height * 0.5f +
                             (isExactReached ? 0.0f : base * 0.16f)),
        unitT.layout.Get(),
        isExactReached ? accentBrush.Get() : onSurfaceVarBrush.Get());

    float metaY = topY + topRowH + 6.0f * scale;
    float metaCY = metaY + metaT.height * 0.5f;
    float mx = alignX(metaRowW);
    if (ringSize > 0.0f) {
        DrawProgressRing(rt, d2dFactory, mx + ringSize * 0.5f, metaCY,
                         ringSize * 0.40f, std::max(1.8f, 2.2f * scale),
                         metrics.percent, trackBrush.Get(), accentBrush.Get(),
                         roundStroke);
        mx += ringSize + gap * 0.8f;
    }
    rt->DrawTextLayout(D2D1::Point2F(mx, metaY), metaT.layout.Get(),
                       onSurfaceVarBrush.Get());
}

void RenderClassicCaption(ID2D1RenderTarget* rt,
                          IDWriteFactory* dwriteFactory,
                          int width,
                          const GridLayout& layout,
                          const ModSettings& settings,
                          const ResolvedPalette& palette,
                          const std::wstring& bodyFont,
                          const std::wstring& captionText) {
    if (captionText.empty()) {
        return;
    }
    ComPtr<ID2D1SolidColorBrush> textBrush;
    if (FAILED(rt->CreateSolidColorBrush(
            palette.onSurfaceVariant, textBrush.ReleaseAndGetAddressOf()))) {
        return;
    }
    ComPtr<IDWriteTextFormat> textFormat;
    if (FAILED(dwriteFactory->CreateTextFormat(
            bodyFont.c_str(), nullptr, settings.captionFontWeight,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
            layout.fontSize, L"", textFormat.ReleaseAndGetAddressOf())) ||
        !textFormat) {
        return;
    }

    DWRITE_TEXT_ALIGNMENT textAlign = DWRITE_TEXT_ALIGNMENT_CENTER;
    if (settings.horizontalAlign == HorizontalAlign::Left) {
        textAlign = DWRITE_TEXT_ALIGNMENT_LEADING;
    } else if (settings.horizontalAlign == HorizontalAlign::Right) {
        textAlign = DWRITE_TEXT_ALIGNMENT_TRAILING;
    }
    textFormat->SetTextAlignment(textAlign);
    textFormat->SetParagraphAlignment(
        settings.captionPosition == CaptionPosition::Top
            ? DWRITE_PARAGRAPH_ALIGNMENT_FAR
            : DWRITE_PARAGRAPH_ALIGNMENT_NEAR);

    float lineSpacing =
        layout.fontSize *
        (static_cast<float>(settings.captionLineSpacing) / 100.0f);
    textFormat->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM, lineSpacing,
                               layout.fontSize * 0.85f);

    float textLeft = 0.0f;
    float textRight = 0.0f;
    GetAlignedSpanBounds(width, layout, &textLeft, &textRight);
    const float boxMargin =
        std::max(56.0f * layout.dpiScale, static_cast<float>(width) * 0.08f);
    if (settings.horizontalAlign == HorizontalAlign::Center) {
        textLeft = boxMargin;
        textRight = static_cast<float>(width) - boxMargin;
    }

    ComPtr<IDWriteTextLayout> textLayout;
    if (SUCCEEDED(dwriteFactory->CreateTextLayout(
            captionText.c_str(), static_cast<UINT32>(captionText.size()),
            textFormat.Get(), std::max(100.0f, textRight - textLeft),
            layout.captionHeight, textLayout.ReleaseAndGetAddressOf())) &&
        textLayout) {
        const DWRITE_TEXT_RANGE fullRange{0,
                                          static_cast<UINT32>(captionText.size())};
        ComPtr<IDWriteTypography> typography;
        if (SUCCEEDED(dwriteFactory->CreateTypography(
                typography.ReleaseAndGetAddressOf())) &&
            typography) {
            DWRITE_FONT_FEATURE tnum{};
            tnum.nameTag = DWRITE_FONT_FEATURE_TAG_TABULAR_FIGURES;
            tnum.parameter = 1;
            typography->AddFontFeature(tnum);
            textLayout->SetTypography(typography.Get(), fullRange);
        }
        float letterEm =
            static_cast<float>(settings.captionLetterSpacing) / 100.0f;
        if (std::fabs(letterEm) > 0.0001f) {
            ComPtr<IDWriteTextLayout1> layout1;
            if (SUCCEEDED(textLayout.As(&layout1)) && layout1) {
                float spacingDip = layout.fontSize * letterEm;
                layout1->SetCharacterSpacing(spacingDip * 0.5f,
                                             spacingDip * 0.5f, 0.0f,
                                             fullRange);
            }
        }
        rt->DrawTextLayout(D2D1::Point2F(textLeft, layout.captionTop),
                           textLayout.Get(), textBrush.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
}

bool ShouldStop() noexcept {
    return g_state.stopEvent &&
           WaitForSingleObject(g_state.stopEvent, 0) == WAIT_OBJECT_0;
}

bool RenderMonitorToWicBitmap(int width,
                              int height,
                              const ModSettings& settings,
                              const ProgressMetrics& metrics,
                              const ResolvedPalette& palette,
                              const std::wstring& classicCaption,
                              IWICImagingFactory** outWicFactory,
                              IWICBitmap** outBitmap) {
    if (width <= 0 || height <= 0 || !outWicFactory || !outBitmap) {
        return false;
    }

    ComPtr<IWICImagingFactory> wicFactory;
    HRESULT hr = CoCreateInstance(
        CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
        __uuidof(IWICImagingFactory),
        reinterpret_cast<void**>(wicFactory.ReleaseAndGetAddressOf()));
    if (FAILED(hr) || !wicFactory) {
        Wh_Log(L"CoCreateInstance(CLSID_WICImagingFactory) failed: 0x%08X", hr);
        return false;
    }

    ComPtr<IWICBitmap> wicBitmap;
    hr = wicFactory->CreateBitmap(
        static_cast<UINT>(width), static_cast<UINT>(height),
        GUID_WICPixelFormat32bppPBGRA, WICBitmapCacheOnDemand,
        wicBitmap.ReleaseAndGetAddressOf());
    if (FAILED(hr) || !wicBitmap) {
        Wh_Log(L"CreateBitmap(%dx%d) failed: 0x%08X", width, height, hr);
        return false;
    }

    ComPtr<ID2D1Factory> d2dFactory;
    hr = D2D1CreateFactory(
        D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory), nullptr,
        reinterpret_cast<void**>(d2dFactory.ReleaseAndGetAddressOf()));
    if (FAILED(hr) || !d2dFactory) {
        Wh_Log(L"D2D1CreateFactory failed: 0x%08X", hr);
        return false;
    }

    D2D1_RENDER_TARGET_PROPERTIES rtProps = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_SOFTWARE,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                          D2D1_ALPHA_MODE_PREMULTIPLIED));

    ComPtr<ID2D1RenderTarget> rt;
    hr = d2dFactory->CreateWicBitmapRenderTarget(
        wicBitmap.Get(), rtProps, rt.ReleaseAndGetAddressOf());
    if (FAILED(hr) || !rt) {
        Wh_Log(L"CreateWicBitmapRenderTarget failed: 0x%08X", hr);
        return false;
    }

    rt->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);

    ComPtr<ID2D1SolidColorBrush> filledBrush;
    ComPtr<ID2D1SolidColorBrush> dimBrush;
    ComPtr<ID2D1SolidColorBrush> todayBrush;
    ComPtr<ID2D1SolidColorBrush> haloBrush;

    if (FAILED(rt->CreateSolidColorBrush(
            palette.filledDot, filledBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.dimDot, dimBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.todayDot, todayBrush.ReleaseAndGetAddressOf())) ||
        FAILED(rt->CreateSolidColorBrush(
            palette.todayHalo, haloBrush.ReleaseAndGetAddressOf()))) {
        Wh_Log(L"CreateSolidColorBrush failed");
        return false;
    }

    ComPtr<ID2D1StrokeStyle> roundStroke;
    D2D1_STROKE_STYLE_PROPERTIES strokeProps = D2D1::StrokeStyleProperties(
        D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
        D2D1_LINE_JOIN_ROUND);
    d2dFactory->CreateStrokeStyle(strokeProps, nullptr, 0,
                                  roundStroke.ReleaseAndGetAddressOf());

    const GridLayout layout = ComputeLayout(width, height, metrics.totalDays,
                                            settings, classicCaption);

    rt->BeginDraw();
    rt->Clear(palette.background);

    const float halfPitch = layout.pitch * 0.5f;
    for (int64_t i = 0; i < metrics.totalDays; ++i) {
        if ((i % (static_cast<int64_t>(layout.cols) * 8)) == 0 && ShouldStop()) {
            rt->EndDraw();
            return false;
        }
        int row = static_cast<int>(i / layout.cols);
        int col = static_cast<int>(i % layout.cols);
        float cx = layout.gridLeft + static_cast<float>(col) * layout.pitch +
                   halfPitch;
        float cy = layout.gridTop + static_cast<float>(row) * layout.pitch +
                   halfPitch;

        if (i == metrics.todayIndex) {
            if (settings.showTodayHalo && layout.radius >= 2.5f) {
                float haloRadius =
                    std::min(halfPitch * 0.92f, layout.radius * 1.65f);
                rt->FillEllipse(
                    D2D1::Ellipse(D2D1::Point2F(cx, cy), haloRadius, haloRadius),
                    haloBrush.Get());
            }
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), layout.radius,
                                          layout.radius),
                            todayBrush.Get());
            continue;
        }

        bool isElapsed = (metrics.todayIndex >= 0) ? (i < metrics.todayIndex)
                                                   : (metrics.pastDays > 0);
        bool useFilled = (settings.fillMode == FillMode::Elapsed) ? isElapsed
                                                                  : !isElapsed;
        rt->FillEllipse(
            D2D1::Ellipse(D2D1::Point2F(cx, cy), layout.radius, layout.radius),
            useFilled ? filledBrush.Get() : dimBrush.Get());
    }

    if (settings.showCaption) {
        ComPtr<IDWriteFactory> dwriteFactory;
        hr = DWriteCreateFactory(
            DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
            reinterpret_cast<IUnknown**>(
                dwriteFactory.ReleaseAndGetAddressOf()));
        if (SUCCEEDED(hr) && dwriteFactory) {
            std::wstring bodyFont = ResolveBodyFont(
                dwriteFactory.Get(), settings.captionFontFamily);
            std::wstring displayFont = ResolveDisplayFont(
                dwriteFactory.Get(), settings.captionDisplayFontFamily,
                bodyFont);

            switch (settings.captionStyle) {
                case CaptionStyle::ExpressivePills:
                    RenderExpressivePillsCaption(
                        rt.Get(), d2dFactory.Get(), dwriteFactory.Get(),
                        roundStroke.Get(), width, layout, settings, metrics,
                        palette, displayFont, bodyFont);
                    break;
                case CaptionStyle::ExpressiveBanner:
                    RenderExpressiveBannerCaption(
                        rt.Get(), d2dFactory.Get(), dwriteFactory.Get(),
                        roundStroke.Get(), width, layout, settings, metrics,
                        palette, displayFont, bodyFont);
                    break;
                case CaptionStyle::Editorial:
                    RenderEditorialCaption(
                        rt.Get(), d2dFactory.Get(), dwriteFactory.Get(),
                        roundStroke.Get(), width, layout, settings, metrics,
                        palette, displayFont, bodyFont);
                    break;
                case CaptionStyle::Classic:
                    RenderClassicCaption(rt.Get(), dwriteFactory.Get(), width,
                                         layout, settings, palette, bodyFont,
                                         classicCaption);
                    break;
            }
        }
    }

    hr = rt->EndDraw();
    if (FAILED(hr)) {
        Wh_Log(L"Direct2D EndDraw failed: 0x%08X", hr);
        return false;
    }

    *outWicFactory = wicFactory.Detach();
    *outBitmap = wicBitmap.Detach();
    return true;
}

bool RenderMonitorToBuffer(const MonitorRectTarget& mon,
                           const ModSettings& settings,
                           const ProgressMetrics& metrics,
                           const ResolvedPalette& palette,
                           const std::wstring& classicCaption,
                           RenderedMonitorBuffer* outBuffer) {
    ComPtr<IWICImagingFactory> wicFactory;
    ComPtr<IWICBitmap> wicBitmap;
    if (!RenderMonitorToWicBitmap(mon.width, mon.height, settings, metrics,
                                  palette, classicCaption,
                                  wicFactory.ReleaseAndGetAddressOf(),
                                  wicBitmap.ReleaseAndGetAddressOf())) {
        return false;
    }

    UINT stride = static_cast<UINT>(mon.width) * 4;
    UINT bufferSize = stride * static_cast<UINT>(mon.height);
    outBuffer->deviceName = mon.deviceName;
    outBuffer->localX = mon.localX;
    outBuffer->localY = mon.localY;
    outBuffer->width = mon.width;
    outBuffer->height = mon.height;
    outBuffer->pixels.resize(bufferSize);

    HRESULT hr =
        wicBitmap->CopyPixels(nullptr, stride, bufferSize, outBuffer->pixels.data());
    if (FAILED(hr)) {
        Wh_Log(L"CopyPixels failed: 0x%08X", hr);
        return false;
    }
    return true;
}

HWND GetProgmanWindow() noexcept {
    HWND progman = FindWindowW(L"Progman", nullptr);
    if (!progman) {
        return nullptr;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(progman, &pid);
    if (pid != GetCurrentProcessId()) {
        return nullptr;
    }
    return progman;
}

bool IsWindowClassName(HWND hwnd, PCWSTR expected) noexcept {
    if (!hwnd) {
        return false;
    }
    wchar_t cls[64]{};
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) {
        return false;
    }
    return CompareStringOrdinal(cls, -1, expected, -1, TRUE) == CSTR_EQUAL;
}

bool IsOwnedByCurrentProcess(HWND hwnd) noexcept {
    if (!hwnd) {
        return false;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return pid == GetCurrentProcessId();
}

HWND FindDesktopDefViewHost(HWND* outDefView, HWND* outSiblingWorkerW) {
    if (outDefView) {
        *outDefView = nullptr;
    }
    if (outSiblingWorkerW) {
        *outSiblingWorkerW = nullptr;
    }

    struct SearchCtx {
        HWND host = nullptr;
        HWND defView = nullptr;
        HWND siblingWorkerW = nullptr;
    } ctx{};

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            if (!IsOwnedByCurrentProcess(hWnd)) {
                return TRUE;
            }
            if (!IsWindowClassName(hWnd, L"Progman") &&
                !IsWindowClassName(hWnd, L"WorkerW")) {
                return TRUE;
            }
            HWND dv = FindWindowExW(hWnd, nullptr, L"SHELLDLL_DefView", nullptr);
            if (!dv || !IsOwnedByCurrentProcess(dv)) {
                return TRUE;
            }
            auto* c = reinterpret_cast<SearchCtx*>(lParam);
            c->host = hWnd;
            c->defView = dv;
            HWND worker = FindWindowExW(nullptr, hWnd, L"WorkerW", nullptr);
            if (worker && IsOwnedByCurrentProcess(worker)) {
                c->siblingWorkerW = worker;
            }
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&ctx));

    if (outDefView) {
        *outDefView = ctx.defView;
    }
    if (outSiblingWorkerW) {
        *outSiblingWorkerW = ctx.siblingWorkerW;
    }
    return ctx.host;
}

HWND FindDesktopOverlayParent(HWND* outDefView) {
    if (outDefView) {
        *outDefView = nullptr;
    }
    HWND hProgman = GetProgmanWindow();
    if (!hProgman) {
        return nullptr;
    }

    HWND defView = nullptr;
    HWND siblingWorkerW = nullptr;
    HWND host = FindDesktopDefViewHost(&defView, &siblingWorkerW);
    if (!host || !defView) {
        return nullptr;
    }

    if (!siblingWorkerW) {
        SendMessageW(hProgman, 0x052C, 0xD, 0);
        SendMessageW(hProgman, 0x052C, 0xD, 1);
        host = FindDesktopDefViewHost(&defView, &siblingWorkerW);
        if (!host || !defView) {
            return nullptr;
        }
    }

    if (!siblingWorkerW) {
        SendMessageW(hProgman, 0x052C, 0, 0);
        host = FindDesktopDefViewHost(&defView, &siblingWorkerW);
        if (!host || !defView) {
            return nullptr;
        }
    }

    HWND chosen = siblingWorkerW;
    if (!chosen) {
        HWND childWorkerW =
            FindWindowExW(hProgman, nullptr, L"WorkerW", nullptr);
        if (childWorkerW && IsOwnedByCurrentProcess(childWorkerW)) {
            chosen = childWorkerW;
        }
    }
    if (!chosen) {
        chosen = hProgman;
    }

    if (outDefView) {
        *outDefView = defView;
    }
    return chosen;
}

void ReleaseDCompResources() {
    if (g_monitorVisuals) {
        if (g_dcompVisual) {
            for (auto& mv : *g_monitorVisuals) {
                if (mv.visual) {
                    g_dcompVisual->RemoveVisual(mv.visual.Get());
                }
            }
        }
        g_monitorVisuals.reset();
    }
    g_dcompVisual.Reset();
    g_dcompTarget.Reset();
    g_dcompDevice.Reset();
    g_dxgiDevice.Reset();
    g_d3dContext.Reset();
    g_d3dDevice.Reset();
}

void ResetRetryBudget() noexcept {
    g_state.retryCount.store(0);
}

void RequestDelayedRetry() {
    g_state.needsRender.store(true);
    if (g_state.unloading.load()) {
        return;
    }

    int attempt = g_state.retryCount.load();
    while (attempt < kMaxAutoRetries) {
        if (g_state.retryCount.compare_exchange_weak(attempt, attempt + 1)) {
            break;
        }
    }
    if (attempt >= kMaxAutoRetries) {
        Wh_Log(L"Reached max automatic retry count (%d); waiting for next event",
               kMaxAutoRetries);
        return;
    }

    DWORD shift = static_cast<DWORD>(std::min(attempt, 5));
    DWORD delayMs =
        std::min(kMaxRetryDelayMs, kInitialRetryDelayMs << shift);
    HWND broadcast = g_state.broadcastWindow.load();
    if (broadcast && IsWindow(broadcast)) {
        PostMessageW(broadcast, kAppScheduleRetry,
                     static_cast<WPARAM>(delayMs), 0);
    }
}

void PreserveBuffersForRetry(std::vector<RenderedMonitorBuffer>&& buffers) {
    if (buffers.empty() || !g_state.lockInitialized) {
        return;
    }
    EnterCriticalSection(&g_state.lock);
    if (!g_state.hasPendingBuffers) {
        g_state.pendingBuffers = std::move(buffers);
        g_state.hasPendingBuffers = true;
    }
    LeaveCriticalSection(&g_state.lock);
}

bool EnsureDCompInitialized(HWND hwnd) {
    if (g_dcompDevice && g_dcompTarget && g_dcompVisual) {
        return true;
    }

    ReleaseDCompResources();

    const UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
    HRESULT hr = D3D11CreateDevice(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags, nullptr, 0,
        D3D11_SDK_VERSION, g_d3dDevice.ReleaseAndGetAddressOf(), nullptr,
        g_d3dContext.ReleaseAndGetAddressOf());
    if (FAILED(hr)) {
        hr = D3D11CreateDevice(
            nullptr, D3D_DRIVER_TYPE_WARP, nullptr, flags, nullptr, 0,
            D3D11_SDK_VERSION, g_d3dDevice.ReleaseAndGetAddressOf(), nullptr,
            g_d3dContext.ReleaseAndGetAddressOf());
        if (FAILED(hr)) {
            Wh_Log(L"D3D11CreateDevice (hardware+WARP) failed: 0x%08X", hr);
            return false;
        }
    }

    hr = g_d3dDevice.As(&g_dxgiDevice);
    if (FAILED(hr)) {
        Wh_Log(L"QueryInterface(IDXGIDevice) failed: 0x%08X", hr);
        ReleaseDCompResources();
        return false;
    }

    hr = DCompositionCreateDevice(
        g_dxgiDevice.Get(), __uuidof(IDCompositionDevice),
        reinterpret_cast<void**>(g_dcompDevice.ReleaseAndGetAddressOf()));
    if (FAILED(hr)) {
        Wh_Log(L"DCompositionCreateDevice failed: 0x%08X", hr);
        ReleaseDCompResources();
        return false;
    }

    hr = g_dcompDevice->CreateTargetForHwnd(
        hwnd, TRUE, g_dcompTarget.ReleaseAndGetAddressOf());
    if (FAILED(hr)) {
        Wh_Log(L"CreateTargetForHwnd failed: 0x%08X", hr);
        ReleaseDCompResources();
        return false;
    }

    hr = g_dcompDevice->CreateVisual(g_dcompVisual.ReleaseAndGetAddressOf());
    if (FAILED(hr)) {
        Wh_Log(L"CreateVisual failed: 0x%08X", hr);
        ReleaseDCompResources();
        return false;
    }

    hr = g_dcompTarget->SetRoot(g_dcompVisual.Get());
    if (FAILED(hr)) {
        Wh_Log(L"SetRoot failed: 0x%08X", hr);
        ReleaseDCompResources();
        return false;
    }

    return true;
}

void ApplyPendingBuffersOnOverlayThread(HWND hwnd) {
    std::vector<RenderedMonitorBuffer> incoming;
    EnterCriticalSection(&g_state.lock);
    if (g_state.hasPendingBuffers) {
        incoming = std::move(g_state.pendingBuffers);
        g_state.hasPendingBuffers = false;
    }
    LeaveCriticalSection(&g_state.lock);

    if (incoming.empty()) {
        return;
    }

    HWND parent = g_state.workerWParent.load();
    if (parent && IsWindow(parent)) {
        RECT parentRc{};
        GetClientRect(parent, &parentRc);
        int parentW = parentRc.right - parentRc.left;
        int parentH = parentRc.bottom - parentRc.top;
        if (parentW > 0 && parentH > 0) {
            SetWindowPos(hwnd, nullptr, 0, 0, parentW, parentH,
                         SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }

    if (!EnsureDCompInitialized(hwnd)) {
        PreserveBuffersForRetry(std::move(incoming));
        RequestDelayedRetry();
        return;
    }

    if (!g_monitorVisuals) {
        g_monitorVisuals.emplace();
    }

    auto findOrCreateVisual =
        [](const std::wstring& deviceName) -> MonitorVisual* {
        for (auto& mv : *g_monitorVisuals) {
            if (mv.deviceName == deviceName) {
                return &mv;
            }
        }
        MonitorVisual created{};
        created.deviceName = deviceName;
        HRESULT vHr = g_dcompDevice->CreateVisual(
            created.visual.ReleaseAndGetAddressOf());
        if (FAILED(vHr) || !created.visual) {
            Wh_Log(L"CreateVisual for monitor %s failed: 0x%08X",
                   deviceName.c_str(), vHr);
            return nullptr;
        }
        HRESULT aHr =
            g_dcompVisual->AddVisual(created.visual.Get(), FALSE, nullptr);
        if (FAILED(aHr)) {
            Wh_Log(L"AddVisual for monitor %s failed: 0x%08X",
                   deviceName.c_str(), aHr);
            return nullptr;
        }
        g_monitorVisuals->push_back(std::move(created));
        return &g_monitorVisuals->back();
    };

    for (auto it = g_monitorVisuals->begin(); it != g_monitorVisuals->end();) {
        bool stillPresent = false;
        for (const auto& buf : incoming) {
            if (buf.deviceName == it->deviceName) {
                stillPresent = true;
                break;
            }
        }
        if (!stillPresent) {
            if (it->visual) {
                g_dcompVisual->RemoveVisual(it->visual.Get());
            }
            it = g_monitorVisuals->erase(it);
        } else {
            ++it;
        }
    }

    bool anyFailed = false;
    bool deviceLost = false;

    for (const auto& buf : incoming) {
        if (buf.width <= 0 || buf.height <= 0 || buf.pixels.empty()) {
            continue;
        }

        MonitorVisual* mv = findOrCreateVisual(buf.deviceName);
        if (!mv) {
            anyFailed = true;
            continue;
        }

        if (!mv->surface || mv->width != buf.width ||
            mv->height != buf.height) {
            mv->surface.Reset();
            HRESULT sHr = g_dcompDevice->CreateSurface(
                static_cast<UINT>(buf.width), static_cast<UINT>(buf.height),
                DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED,
                mv->surface.ReleaseAndGetAddressOf());
            if (FAILED(sHr) || !mv->surface) {
                Wh_Log(L"CreateSurface(%s %dx%d) failed: 0x%08X",
                       buf.deviceName.c_str(), buf.width, buf.height, sHr);
                if (sHr == DXGI_ERROR_DEVICE_REMOVED ||
                    sHr == DXGI_ERROR_DEVICE_RESET) {
                    deviceLost = true;
                }
                anyFailed = true;
                continue;
            }
            mv->width = buf.width;
            mv->height = buf.height;
            mv->visual->SetContent(mv->surface.Get());
        }

        if (mv->localX != buf.localX || mv->localY != buf.localY) {
            mv->visual->SetOffsetX(static_cast<float>(buf.localX));
            mv->visual->SetOffsetY(static_cast<float>(buf.localY));
            mv->localX = buf.localX;
            mv->localY = buf.localY;
        }

        RECT updateRect{0, 0, buf.width, buf.height};
        ComPtr<ID3D11Texture2D> surfaceTex;
        POINT offset{};
        HRESULT bHr = mv->surface->BeginDraw(
            &updateRect, __uuidof(ID3D11Texture2D),
            reinterpret_cast<void**>(surfaceTex.ReleaseAndGetAddressOf()),
            &offset);
        if (FAILED(bHr) || !surfaceTex) {
            Wh_Log(L"IDCompositionSurface::BeginDraw(%s) failed: 0x%08X",
                   buf.deviceName.c_str(), bHr);
            if (bHr == DXGI_ERROR_DEVICE_REMOVED ||
                bHr == DXGI_ERROR_DEVICE_RESET) {
                deviceLost = true;
            }
            anyFailed = true;
            continue;
        }

        const UINT srcStride = static_cast<UINT>(buf.width) * 4;
        D3D11_BOX dstBox{};
        dstBox.left = static_cast<UINT>(offset.x);
        dstBox.top = static_cast<UINT>(offset.y);
        dstBox.right = static_cast<UINT>(offset.x + buf.width);
        dstBox.bottom = static_cast<UINT>(offset.y + buf.height);
        dstBox.front = 0;
        dstBox.back = 1;

        g_d3dContext->UpdateSubresource(surfaceTex.Get(), 0, &dstBox,
                                        buf.pixels.data(), srcStride, 0);
        surfaceTex.Reset();

        HRESULT eHr = mv->surface->EndDraw();
        if (FAILED(eHr)) {
            Wh_Log(L"IDCompositionSurface::EndDraw(%s) failed: 0x%08X",
                   buf.deviceName.c_str(), eHr);
            if (eHr == DXGI_ERROR_DEVICE_REMOVED ||
                eHr == DXGI_ERROR_DEVICE_RESET) {
                deviceLost = true;
            }
            anyFailed = true;
        }
    }

    if (deviceLost) {
        ReleaseDCompResources();
        PreserveBuffersForRetry(std::move(incoming));
        RequestDelayedRetry();
        return;
    }

    HRESULT cHr = g_dcompDevice->Commit();
    if (FAILED(cHr)) {
        Wh_Log(L"IDCompositionDevice::Commit failed: 0x%08X", cHr);
        if (cHr == DXGI_ERROR_DEVICE_REMOVED ||
            cHr == DXGI_ERROR_DEVICE_RESET) {
            ReleaseDCompResources();
        }
        PreserveBuffersForRetry(std::move(incoming));
        RequestDelayedRetry();
        return;
    }

    if (anyFailed) {
        PreserveBuffersForRetry(std::move(incoming));
        RequestDelayedRetry();
        return;
    }

    ResetRetryBudget();
}

LRESULT CALLBACK OverlayWindowProc(HWND hwnd,
                                   UINT msg,
                                   WPARAM wParam,
                                   LPARAM lParam) {
    switch (msg) {
        case kAppSwapBuffers:
            ApplyPendingBuffersOnOverlayThread(hwnd);
            return 0;
        case kAppCleanup:
            ReleaseDCompResources();
            DestroyWindow(hwnd);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            BeginPaint(hwnd, &ps);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_NCDESTROY:
            ReleaseDCompResources();
            g_state.overlayWindow.store(nullptr);
            if (!g_state.unloading.load() &&
                !g_state.recreatingOverlay.load()) {
                g_state.needsRender.store(true);
                if (g_state.refreshEvent) {
                    SetEvent(g_state.refreshEvent);
                }
            }
            break;
        default:
            break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

bool EnsureOverlayWindowCreated() {
    HWND defView = nullptr;
    HWND hWorkerW = FindDesktopOverlayParent(&defView);
    if (!hWorkerW) {
        return false;
    }

    HWND existing = g_state.overlayWindow.load();
    if (existing && IsWindow(existing)) {
        if (GetParent(existing) == hWorkerW) {
            return true;
        }
        g_state.recreatingOverlay.store(true);
        SendMessageW(existing, kAppCleanup, 0, 0);
        g_state.recreatingOverlay.store(false);
        g_state.overlayWindow.store(nullptr);
        g_state.workerWParent.store(nullptr);
        g_state.lastRenderKey.clear();
    }

    struct CreateCtx {
        HWND parent = nullptr;
        HWND defView = nullptr;
        bool ok = false;
    } ctx{hWorkerW, defView, false};

    RunFromWindowThread(
        hWorkerW,
        [](void* raw) {
            auto* c = static_cast<CreateCtx*>(raw);
            HMODULE mod = GetCurrentModuleHandle();
            if (!mod) {
                Wh_Log(L"GetCurrentModuleHandle failed");
                return;
            }

            if (!g_state.overlayClassRegistered) {
                WNDCLASSEXW wc{};
                wc.cbSize = sizeof(wc);
                wc.lpfnWndProc = OverlayWindowProc;
                wc.hInstance = mod;
                wc.lpszClassName = kOverlayClassName;
                if (RegisterClassExW(&wc) == 0) {
                    Wh_Log(L"RegisterClassExW(%s) failed: %lu",
                           kOverlayClassName, GetLastError());
                    return;
                }
                g_state.overlayClassRegistered = true;
            }

            RECT parentRc{};
            GetClientRect(c->parent, &parentRc);
            int width = parentRc.right - parentRc.left;
            int height = parentRc.bottom - parentRc.top;

            HWND hwnd = CreateWindowExW(
                WS_EX_NOREDIRECTIONBITMAP | WS_EX_TRANSPARENT |
                    WS_EX_NOACTIVATE,
                kOverlayClassName, L"", WS_CHILD | WS_VISIBLE | WS_DISABLED, 0,
                0, width, height, c->parent, nullptr, mod, nullptr);
            if (!hwnd) {
                Wh_Log(L"CreateWindowExW(%s) failed: %lu", kOverlayClassName,
                       GetLastError());
                return;
            }

            if (c->defView && GetParent(c->defView) == c->parent) {
                SetWindowPos(hwnd, c->defView, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            }

            g_state.overlayWindow.store(hwnd);
            g_state.workerWParent.store(c->parent);
            c->ok = true;
        },
        &ctx);

    if (ctx.ok) {
        g_state.lastRenderKey.clear();
    }
    return ctx.ok;
}

std::vector<MonitorRectTarget> EnumerateMonitorsForParent(HWND parentWnd) {
    struct EnumCtx {
        HWND parent = nullptr;
        std::vector<MonitorRectTarget> targets;
    } ctx{parentWnd, {}};

    EnumDisplayMonitors(
        nullptr, nullptr,
        [](HMONITOR hMon, HDC, LPRECT, LPARAM lParam) -> BOOL {
            auto* c = reinterpret_cast<EnumCtx*>(lParam);
            MONITORINFOEXW mi{};
            mi.cbSize = sizeof(mi);
            if (!GetMonitorInfoW(hMon, &mi)) {
                return TRUE;
            }
            int w = mi.rcMonitor.right - mi.rcMonitor.left;
            int h = mi.rcMonitor.bottom - mi.rcMonitor.top;
            if (w <= 0 || h <= 0) {
                return TRUE;
            }
            POINT pts[2] = {{mi.rcMonitor.left, mi.rcMonitor.top},
                            {mi.rcMonitor.right, mi.rcMonitor.bottom}};
            MapWindowPoints(HWND_DESKTOP, c->parent, pts, 2);
            c->targets.push_back(
                {mi.szDevice, mi.rcMonitor, pts[0].x, pts[0].y, w, h});
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));

    return ctx.targets;
}

std::wstring BuildRenderKey(const ModSettings& settings,
                            const ProgressMetrics& metrics,
                            const ResolvedPalette& palette,
                            const std::wstring& classicCaption,
                            const std::vector<MonitorRectTarget>& monitors,
                            uint64_t settingsVersion) {
    wchar_t header[320]{};
    swprintf_s(
        header,
        L"v%llu|l%d|t%s|s%s|g%s|f%d|a%d|p%d|cs%d|cr%d|ic%d|pv%d",
        static_cast<unsigned long long>(settingsVersion), palette.isLight ? 1 : 0,
        FormatIsoDate(metrics.today).c_str(),
        FormatIsoDate(metrics.start).c_str(),
        FormatIsoDate(metrics.target).c_str(),
        static_cast<int>(settings.fillMode),
        static_cast<int>(settings.horizontalAlign),
        static_cast<int>(settings.captionPosition),
        static_cast<int>(settings.captionStyle),
        static_cast<int>(settings.captionCornerStyle),
        settings.showCaptionIcons ? 1 : 0,
        settings.showProgressVisual ? 1 : 0);
    std::wstring key = header;
    for (const auto& mon : monitors) {
        wchar_t monBuf[128]{};
        swprintf_s(monBuf, L"|%d,%d,%dx%d", mon.localX, mon.localY, mon.width,
                   mon.height);
        key.append(mon.deviceName);
        key.append(monBuf);
    }
    key.push_back(L'|');
    key.append(settings.title);
    key.push_back(L'|');
    key.append(classicCaption);
    return key;
}

void UpdateOverlay() {
    if (ShouldStop() || !EnsureOverlayWindowCreated()) {
        return;
    }

    ModSettings settings{};
    uint64_t settingsVersion = 0;
    EnterCriticalSection(&g_state.lock);
    settings = g_state.settings;
    settingsVersion = g_state.settingsVersion;
    LeaveCriticalSection(&g_state.lock);

    CivilDate today = GetLocalToday();
    ProgressMetrics metrics{};
    if (!ComputeProgress(settings, today, &metrics)) {
        return;
    }

    ResolvedPalette palette = ResolvePalette(settings);
    std::wstring classicCaption =
        (settings.showCaption && settings.captionStyle == CaptionStyle::Classic)
            ? ResolveCaptionText(settings, metrics)
            : L"";

    auto monitors = EnumerateMonitorsForParent(g_state.workerWParent.load());
    if (monitors.empty()) {
        return;
    }

    std::wstring key = BuildRenderKey(settings, metrics, palette,
                                      classicCaption, monitors, settingsVersion);
    bool forced = g_state.needsRender.exchange(false);
    if (!forced && key == g_state.lastRenderKey) {
        return;
    }

    bool canReuseBuffers = false;
    if (forced && key == g_state.lastRenderKey) {
        EnterCriticalSection(&g_state.lock);
        canReuseBuffers = g_state.hasPendingBuffers;
        LeaveCriticalSection(&g_state.lock);
    }

    if (!canReuseBuffers) {
        std::vector<RenderedMonitorBuffer> rendered;
        rendered.reserve(monitors.size());

        for (const auto& mon : monitors) {
            if (ShouldStop()) {
                return;
            }
            RenderedMonitorBuffer buf{};
            if (RenderMonitorToBuffer(mon, settings, metrics, palette,
                                      classicCaption, &buf)) {
                rendered.push_back(std::move(buf));
            }
        }

        if (ShouldStop() || rendered.empty()) {
            return;
        }

        EnterCriticalSection(&g_state.lock);
        g_state.pendingBuffers = std::move(rendered);
        g_state.hasPendingBuffers = true;
        LeaveCriticalSection(&g_state.lock);
    }

    HWND overlay = g_state.overlayWindow.load();
    if (overlay && IsWindow(overlay)) {
        if (PostMessageW(overlay, kAppSwapBuffers, 0, 0)) {
            g_state.lastRenderKey = std::move(key);
        } else {
            RequestDelayedRetry();
        }
    } else {
        RequestDelayedRetry();
    }
}

void ArmNextMidnightTimer() {
    if (!g_state.midnightTimer) {
        return;
    }

    CivilDate today = GetLocalToday();
    CivilDate tomorrow = CivilFromDays(DaysFromCivil(today) + 1);

    SYSTEMTIME localNext{};
    localNext.wYear = static_cast<WORD>(tomorrow.year);
    localNext.wMonth = static_cast<WORD>(tomorrow.month);
    localNext.wDay = static_cast<WORD>(tomorrow.day);
    localNext.wHour = 0;
    localNext.wMinute = 0;
    localNext.wSecond = static_cast<WORD>(kMidnightBufferSeconds);
    localNext.wMilliseconds = 0;

    SYSTEMTIME utcNext{};
    FILETIME utcFt{};
    if (!TzSpecificLocalTimeToSystemTime(nullptr, &localNext, &utcNext) ||
        !SystemTimeToFileTime(&utcNext, &utcFt)) {
        Wh_Log(L"Failed to compute next DST-aware midnight timer");
        return;
    }

    LARGE_INTEGER dueUtc{};
    dueUtc.LowPart = utcFt.dwLowDateTime;
    dueUtc.HighPart = static_cast<LONG>(utcFt.dwHighDateTime);
    if (!SetWaitableTimer(g_state.midnightTimer, &dueUtc, 0, nullptr, nullptr,
                          FALSE)) {
        Wh_Log(L"SetWaitableTimer failed: %lu", GetLastError());
    }
}

bool WaitForOwnedProgman() {
    while (!ShouldStop()) {
        HWND progman = GetProgmanWindow();
        if (progman && FindDesktopDefViewHost(nullptr, nullptr)) {
            return true;
        }
        HWND anyProgman = FindWindowW(L"Progman", nullptr);
        if (anyProgman) {
            DWORD ownerPid = 0;
            GetWindowThreadProcessId(anyProgman, &ownerPid);
            if (ownerPid != 0 && ownerPid != GetCurrentProcessId()) {
                return false;
            }
        }
        if (WaitForSingleObject(g_state.stopEvent, kShellPollIntervalMs) ==
            WAIT_OBJECT_0) {
            return false;
        }
    }
    return false;
}

void ScheduleDebouncedRefresh(HWND hwnd) {
    ResetRetryBudget();
    KillTimer(hwnd, kRetryTimerId);
    SetTimer(hwnd, kDebounceTimerId, kDebounceDelayMs, nullptr);
}

LRESULT CALLBACK BroadcastWindowProc(HWND hwnd,
                                     UINT msg,
                                     WPARAM wParam,
                                     LPARAM lParam) {
    switch (msg) {
        case kAppScheduleRetry: {
            DWORD delayMs = std::clamp(static_cast<DWORD>(wParam),
                                       kInitialRetryDelayMs, kMaxRetryDelayMs);
            SetTimer(hwnd, kRetryTimerId, delayMs, nullptr);
            return 0;
        }
        case WM_TIMER:
            if (wParam == kDebounceTimerId || wParam == kRetryTimerId) {
                KillTimer(hwnd, wParam);
                if (g_state.refreshEvent) {
                    SetEvent(g_state.refreshEvent);
                }
                return 0;
            }
            break;
        case WM_SETTINGCHANGE:
            if (lParam != 0) {
                PCWSTR area = reinterpret_cast<PCWSTR>(lParam);
                if (CompareStringOrdinal(area, -1, L"ImmersiveColorSet", -1,
                                         TRUE) == CSTR_EQUAL) {
                    ScheduleDebouncedRefresh(hwnd);
                }
            }
            break;
        case WM_DISPLAYCHANGE:
        case WM_TIMECHANGE:
            ScheduleDebouncedRefresh(hwnd);
            break;
        case WM_POWERBROADCAST:
            if (wParam == PBT_APMRESUMEAUTOMATIC ||
                wParam == PBT_APMRESUMESUSPEND) {
                ScheduleDebouncedRefresh(hwnd);
            }
            break;
        default:
            break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    if (!WaitForOwnedProgman()) {
        return 0;
    }

    HRESULT comHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool uninitCom = SUCCEEDED(comHr);

    if (!g_state.fontsPopulated) {
        g_state.fontsPopulated = PopulateInstalledFontOptions();
    }

    HMODULE mod = GetCurrentModuleHandle();
    bool broadcastClassRegistered = false;
    HWND hwnd = nullptr;

    if (mod) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = BroadcastWindowProc;
        wc.hInstance = mod;
        wc.lpszClassName = kBroadcastClassName;
        if (RegisterClassExW(&wc) != 0) {
            broadcastClassRegistered = true;
            hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                                   kBroadcastClassName, L"", WS_POPUP, 0, 0, 0,
                                   0, nullptr, nullptr, mod, nullptr);
            g_state.broadcastWindow.store(hwnd);
        } else {
            Wh_Log(L"RegisterClassExW(%s) failed: %lu", kBroadcastClassName,
                   GetLastError());
        }
    }

    UpdateOverlay();
    ArmNextMidnightTimer();

    HANDLE waitHandles[3] = {g_state.stopEvent, g_state.refreshEvent,
                             g_state.midnightTimer};
    DWORD handleCount = g_state.midnightTimer ? 3 : 2;

    bool running = true;
    while (running) {
        DWORD waitResult = MsgWaitForMultipleObjects(
            handleCount, waitHandles, FALSE, INFINITE, QS_ALLINPUT);

        if (waitResult == WAIT_OBJECT_0) {
            running = false;
        } else if (waitResult == WAIT_OBJECT_0 + 1) {
            UpdateOverlay();
            ArmNextMidnightTimer();
        } else if (handleCount == 3 && waitResult == WAIT_OBJECT_0 + 2) {
            ResetRetryBudget();
            UpdateOverlay();
            ArmNextMidnightTimer();
        } else if (waitResult == WAIT_OBJECT_0 + handleCount) {
            MSG msg{};
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) {
                    running = false;
                    break;
                }
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        } else if (waitResult == WAIT_FAILED) {
            Wh_Log(L"MsgWaitForMultipleObjects failed: %lu", GetLastError());
            running = false;
        }
    }

    if (hwnd) {
        DestroyWindow(hwnd);
        g_state.broadcastWindow.store(nullptr);
    }
    if (broadcastClassRegistered && mod) {
        UnregisterClassW(kBroadcastClassName, mod);
    }

    if (uninitCom) {
        CoUninitialize();
    }
    return 0;
}

}  // namespace

BOOL Wh_ModInit() {
    InitializeCriticalSection(&g_state.lock);
    g_state.lockInitialized = true;

    g_state.stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_state.refreshEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_state.midnightTimer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    if (!g_state.stopEvent || !g_state.refreshEvent || !g_state.midnightTimer) {
        Wh_Log(L"Failed to create synchronization objects: %lu",
               GetLastError());
        if (g_state.midnightTimer) {
            CloseHandle(g_state.midnightTimer);
            g_state.midnightTimer = nullptr;
        }
        if (g_state.refreshEvent) {
            CloseHandle(g_state.refreshEvent);
            g_state.refreshEvent = nullptr;
        }
        if (g_state.stopEvent) {
            CloseHandle(g_state.stopEvent);
            g_state.stopEvent = nullptr;
        }
        DeleteCriticalSection(&g_state.lock);
        g_state.lockInitialized = false;
        return FALSE;
    }

    g_state.settings = LoadSettingsFromWindhawk();
    g_state.settingsVersion = 1;
    return TRUE;
}

void Wh_ModAfterInit() {
    g_state.workerThread =
        CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    if (!g_state.workerThread) {
        Wh_Log(L"Failed to create worker thread: %lu", GetLastError());
    }
}

void Wh_ModSettingsChanged() {
    if (!g_state.lockInitialized) {
        return;
    }
    ModSettings updated = LoadSettingsFromWindhawk();
    EnterCriticalSection(&g_state.lock);
    g_state.settings = std::move(updated);
    ++g_state.settingsVersion;
    LeaveCriticalSection(&g_state.lock);

    ResetRetryBudget();
    if (g_state.refreshEvent) {
        SetEvent(g_state.refreshEvent);
    }
}

void Wh_ModBeforeUninit() {
    g_state.unloading.store(true);
    if (g_state.stopEvent) {
        SetEvent(g_state.stopEvent);
    }
    if (g_state.workerThread) {
        WaitForSingleObject(g_state.workerThread, INFINITE);
        CloseHandle(g_state.workerThread);
        g_state.workerThread = nullptr;
    }
}

void Wh_ModUninit() {
    HWND overlay = g_state.overlayWindow.load();
    if (overlay && IsWindow(overlay)) {
        SendMessageW(overlay, kAppCleanup, 0, 0);
    }
    if (g_state.overlayClassRegistered) {
        HMODULE mod = GetCurrentModuleHandle();
        if (mod) {
            UnregisterClassW(kOverlayClassName, mod);
        }
        g_state.overlayClassRegistered = false;
    }
    g_state.overlayWindow.store(nullptr);
    g_state.workerWParent.store(nullptr);

    if (g_state.midnightTimer) {
        CloseHandle(g_state.midnightTimer);
        g_state.midnightTimer = nullptr;
    }
    if (g_state.refreshEvent) {
        CloseHandle(g_state.refreshEvent);
        g_state.refreshEvent = nullptr;
    }
    if (g_state.stopEvent) {
        CloseHandle(g_state.stopEvent);
        g_state.stopEvent = nullptr;
    }
    if (g_state.lockInitialized) {
        DeleteCriticalSection(&g_state.lock);
        g_state.lockInitialized = false;
    }
}

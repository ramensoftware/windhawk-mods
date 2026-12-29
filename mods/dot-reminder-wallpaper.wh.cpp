// ==WindhawkMod==
// @id              dot-reminder-wallpaper
// @name            Dot Reminder Wallpaper
// @description     Generates a minimalist daily dot-grid countdown wallpaper offline with Material 3 Expressive captions and light/dark themes
// @version         1.0.0
// @author          Aman Bele
// @github          https://github.com/onenonlyaman
// @homepage        https://github.com/onenonlyaman/dot-reminder-wallpaper
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ld2d1 -ldwrite -lwindowscodecs -lole32 -luuid -lgdi32 -luser32 -ladvapi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Dot Reminder Wallpaper

Generates a minimalist daily dot-grid desktop wallpaper completely offline, with
**Material 3 Expressive** styled captions, tonal containers, crisp Direct2D
vector icons, tabular numerals, and dynamic system font pairing.

![Expressive Pills (Dark)](https://raw.githubusercontent.com/onenonlyaman/dot-reminder-wallpaper/main/assets/expressive-pills-dark.png)

![Expressive Banner (Light)](https://raw.githubusercontent.com/onenonlyaman/dot-reminder-wallpaper/main/assets/expressive-banner-light.png)

## Features

- Runs strictly in the primary `explorer.exe` shell process (secondary folder
  windows exit immediately).
- Generates native physical-resolution PNGs per monitor via Direct2D,
  DirectWrite, and WIC, applied with `IDesktopWallpaper`.
- Checks once on startup and sleeps on a kernel waitable timer until local
  `00:00:02`. Updates automatically on resume, clock/timezone changes, display
  changes, Windows dark/light theme switches, and live settings updates.
- Supports dynamic **Dark** and **Light** themes with tonal containers derived
  from your accent color seed.
- Persists and optionally restores the original wallpaper when disabled.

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

- Blank `startDate` defaults to next New Year (`(currentYear + 1)-01-01`).
- Blank `targetDate` defaults to `12-31` of the start year.
- If `targetDate` is explicitly set earlier than next New Year and `startDate`
  is blank, `startDate` resolves to `01-01` of `targetDate`'s year.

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
  $description: End date for the dot grid countdown. Blank defaults to Dec 31 of the default start year.
- startDate: ""
  $name: Start Date (YYYY-MM-DD)
  $description: Optional start date. Blank defaults to next New Year (or Jan 1 of target year if target is earlier).
- title: ""
  $name: Title
  $description: Optional label displayed in expressive captions and via {title} in classic mode.
- themeMode: auto
  $name: Theme Mode
  $description: Choose dark, light, or follow the Windows app theme automatically.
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
- restoreOnDisable: true
  $name: Restore Wallpaper on Disable
  $description: Restore the previously active wallpaper when this mod is disabled or uninstalled.
- backgroundColor: ""
  $name: Custom Background Color (#RRGGBB)
  $description: Optional hex override for the wallpaper background.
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

#if !defined(_WIN32_WINNT) || _WIN32_WINNT < 0x0A00
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif
#if !defined(NTDDI_VERSION) || NTDDI_VERSION < 0x0A000000
#undef NTDDI_VERSION
#define NTDDI_VERSION 0x0A000000
#endif

#include <windhawk_api.h>

#include <windows.h>
#include <d2d1.h>
#include <dwrite.h>
#include <dwrite_1.h>
#include <shobjidl.h>
#include <wincodec.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cwchar>
#include <cwctype>
#include <string>
#include <vector>

namespace {

constexpr wchar_t kWindowClassName[] = L"DotReminderWallpaperHiddenWindow";
constexpr wchar_t kFontSettingPath[] = L"captionFontFamily";
constexpr wchar_t kDisplayFontSettingPath[] = L"captionDisplayFontFamily";
constexpr wchar_t kStorageHasOriginal[] = L"hasSavedOriginal";
constexpr wchar_t kStorageOriginalCount[] = L"originalMonitorCount";
constexpr wchar_t kStorageOriginalFallback[] = L"originalWallpaperFallback";
constexpr wchar_t kStorageOriginalPosition[] = L"originalPosition";
constexpr UINT kDebounceTimerId = 1;
constexpr DWORD kDebounceDelayMs = 250;
constexpr DWORD kShellWaitTimeoutMs = 30000;
constexpr DWORD kShellPollIntervalMs = 200;
constexpr int kMidnightBufferSeconds = 2;
constexpr float kPi = 3.14159265358979323846f;

template <typename T>
class ComPtr {
   public:
    ComPtr() noexcept = default;
    explicit ComPtr(T* ptr) noexcept : ptr_(ptr) {}
    ComPtr(const ComPtr& other) noexcept : ptr_(other.ptr_) {
        if (ptr_) {
            ptr_->AddRef();
        }
    }
    ComPtr(ComPtr&& other) noexcept : ptr_(other.ptr_) {
        other.ptr_ = nullptr;
    }
    ~ComPtr() { Reset(); }

    ComPtr& operator=(const ComPtr& other) noexcept {
        if (this != &other) {
            Reset();
            ptr_ = other.ptr_;
            if (ptr_) {
                ptr_->AddRef();
            }
        }
        return *this;
    }

    ComPtr& operator=(ComPtr&& other) noexcept {
        if (this != &other) {
            Reset();
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    T* Get() const noexcept { return ptr_; }
    T* operator->() const noexcept { return ptr_; }
    explicit operator bool() const noexcept { return ptr_ != nullptr; }

    T** ReleaseAndGetAddressOf() noexcept {
        Reset();
        return &ptr_;
    }

    void Reset() noexcept {
        if (ptr_) {
            ptr_->Release();
            ptr_ = nullptr;
        }
    }

   private:
    T* ptr_ = nullptr;
};

struct CivilDate {
    int year = 2027;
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
    bool restoreOnDisable = true;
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
    D2D1_COLOR_F captionText{};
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

struct MonitorTarget {
    std::wstring id;
    int index = 0;
    int width = 0;
    int height = 0;
};

struct CachedMonitorRender {
    std::wstring monitorId;
    std::wstring renderKey;
    std::wstring activePath;
    int activeSlot = 0;
};

class GlobalState {
   public:
    CRITICAL_SECTION lock{};
    bool lockInitialized = false;
    HANDLE stopEvent = nullptr;
    HANDLE refreshEvent = nullptr;
    HANDLE midnightTimer = nullptr;
    HANDLE workerThread = nullptr;
    HWND hiddenWindow = nullptr;
    ModSettings settings{};
    uint64_t settingsVersion = 0;
    std::vector<CachedMonitorRender> cache{};
    bool fontsPopulated = false;
};

GlobalState g_state;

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
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring result = raw ? raw : L"";
    if (raw) {
        Wh_FreeStringSetting(raw);
    }
    return result;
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
        L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &dataSize);
    if (status != ERROR_SUCCESS) {
        return false;
    }
    return value != 0;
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
        p.captionText = p.onSurfaceVariant;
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
        p.captionText = p.onSurfaceVariant;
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

    s.captionFontSize = Wh_GetIntSetting(L"captionFontSize");
    s.captionFontSize = std::clamp(s.captionFontSize, 0, 200);

    s.captionLetterSpacing = Wh_GetIntSetting(L"captionLetterSpacing");
    s.captionLetterSpacing = std::clamp(s.captionLetterSpacing, -10, 20);

    s.captionLineSpacing = Wh_GetIntSetting(L"captionLineSpacing");
    if (s.captionLineSpacing < 100) {
        s.captionLineSpacing = 125;
    } else if (s.captionLineSpacing > 250) {
        s.captionLineSpacing = 250;
    }

    s.gridColumns = Wh_GetIntSetting(L"gridColumns");
    if (s.gridColumns < 0) {
        s.gridColumns = 0;
    }

    s.dotScale = Wh_GetIntSetting(L"dotScale");
    if (s.dotScale <= 0) {
        s.dotScale = 100;
    }
    s.dotScale = std::clamp(s.dotScale, 50, 150);

    s.showTodayHalo = Wh_GetIntSetting(L"showTodayHalo") != 0;
    s.restoreOnDisable = Wh_GetIntSetting(L"restoreOnDisable") != 0;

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

    CivilDate nextNewYear{today.year + 1, 1, 1};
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
        start = nextNewYear;
        if (hasExplicitTarget &&
            DaysFromCivil(target) < DaysFromCivil(start)) {
            start = {target.year, 1, 1};
        }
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

    ProgressMetrics m{};
    m.today = today;
    m.start = start;
    m.target = target;
    m.totalDays = targetNum - startNum + 1;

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

    auto makeOptionStorageName = [](PCWSTR settingPath, PCWSTR value) {
        std::wstring optionName = L"::wh_select_option::";
        optionName.append(settingPath);
        optionName.append(L"::");
        optionName.append(value);
        return optionName;
    };

    constexpr PCWSTR kFontOptCountKey = L"cachedFontOptionCount";
    int prevCount = Wh_GetIntValue(kFontOptCountKey, 0);
    wchar_t prevKey[48]{};
    wchar_t prevVal[256]{};
    for (int i = 0; i < prevCount; ++i) {
        swprintf_s(prevKey, L"cachedFontOption_%d", i);
        size_t len = Wh_GetStringValue(prevKey, prevVal, ARRAYSIZE(prevVal));
        if (len > 0) {
            Wh_DeleteValue(
                makeOptionStorageName(kFontSettingPath, prevVal).c_str());
            Wh_DeleteValue(
                makeOptionStorageName(kDisplayFontSettingPath, prevVal).c_str());
        }
        Wh_DeleteValue(prevKey);
    }

    Wh_SetStringValue(makeOptionStorageName(kDisplayFontSettingPath, L"").c_str(),
                      L"Auto (Match System Display / Body Font)");
    int savedCount = 0;
    for (const auto& familyName : families) {
        Wh_SetStringValue(
            makeOptionStorageName(kFontSettingPath, familyName.c_str()).c_str(),
            familyName.c_str());
        Wh_SetStringValue(
            makeOptionStorageName(kDisplayFontSettingPath, familyName.c_str())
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
        if (SUCCEEDED(out.layout->QueryInterface(
                __uuidof(IDWriteTextLayout1),
                reinterpret_cast<void**>(layout1.ReleaseAndGetAddressOf()))) &&
            layout1) {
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
    startX = std::clamp(startX, minEdge,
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
            if (SUCCEEDED(textLayout->QueryInterface(
                    __uuidof(IDWriteTextLayout1),
                    reinterpret_cast<void**>(
                        layout1.ReleaseAndGetAddressOf()))) &&
                layout1) {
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

bool SaveWicBitmapToPngAtomic(IWICImagingFactory* wicFactory,
                              IWICBitmap* bitmap,
                              const std::wstring& destinationPath) {
    std::wstring tempPath = destinationPath + L".tmp";

    ComPtr<IWICStream> stream;
    HRESULT hr = wicFactory->CreateStream(stream.ReleaseAndGetAddressOf());
    if (FAILED(hr) || !stream) {
        Wh_Log(L"CreateStream failed: 0x%08X", hr);
        return false;
    }

    hr = stream->InitializeFromFilename(tempPath.c_str(), GENERIC_WRITE);
    if (FAILED(hr)) {
        Wh_Log(L"InitializeFromFilename failed for %s: 0x%08X", tempPath.c_str(),
               hr);
        return false;
    }

    ComPtr<IWICBitmapEncoder> encoder;
    hr = wicFactory->CreateEncoder(GUID_ContainerFormatPng, nullptr,
                                   encoder.ReleaseAndGetAddressOf());
    if (FAILED(hr) || !encoder) {
        Wh_Log(L"CreateEncoder failed: 0x%08X", hr);
        DeleteFileW(tempPath.c_str());
        return false;
    }

    hr = encoder->Initialize(stream.Get(), WICBitmapEncoderNoCache);
    if (FAILED(hr)) {
        Wh_Log(L"Encoder Initialize failed: 0x%08X", hr);
        DeleteFileW(tempPath.c_str());
        return false;
    }

    ComPtr<IWICBitmapFrameEncode> frame;
    hr = encoder->CreateNewFrame(frame.ReleaseAndGetAddressOf(), nullptr);
    if (FAILED(hr) || !frame) {
        Wh_Log(L"CreateNewFrame failed: 0x%08X", hr);
        DeleteFileW(tempPath.c_str());
        return false;
    }

    hr = frame->Initialize(nullptr);
    if (FAILED(hr)) {
        Wh_Log(L"Frame Initialize failed: 0x%08X", hr);
        DeleteFileW(tempPath.c_str());
        return false;
    }

    UINT width = 0;
    UINT height = 0;
    bitmap->GetSize(&width, &height);
    hr = frame->SetSize(width, height);
    if (FAILED(hr)) {
        DeleteFileW(tempPath.c_str());
        return false;
    }

    WICPixelFormatGUID format = GUID_WICPixelFormat32bppBGRA;
    hr = frame->SetPixelFormat(&format);
    if (FAILED(hr)) {
        DeleteFileW(tempPath.c_str());
        return false;
    }

    hr = frame->WriteSource(bitmap, nullptr);
    if (FAILED(hr)) {
        Wh_Log(L"WriteSource failed: 0x%08X", hr);
        DeleteFileW(tempPath.c_str());
        return false;
    }

    hr = frame->Commit();
    if (FAILED(hr)) {
        DeleteFileW(tempPath.c_str());
        return false;
    }

    hr = encoder->Commit();
    if (FAILED(hr)) {
        DeleteFileW(tempPath.c_str());
        return false;
    }

    stream.Reset();
    encoder.Reset();
    frame.Reset();

    if (!MoveFileExW(tempPath.c_str(), destinationPath.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        Wh_Log(L"MoveFileExW failed for %s: %lu", destinationPath.c_str(),
               GetLastError());
        DeleteFileW(tempPath.c_str());
        return false;
    }

    return true;
}

bool RenderWallpaperPng(int width,
                        int height,
                        const ModSettings& settings,
                        const ProgressMetrics& metrics,
                        const ResolvedPalette& palette,
                        const std::wstring& classicCaption,
                        const std::wstring& outputPath) {
    if (width <= 0 || height <= 0) {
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

    return SaveWicBitmapToPngAtomic(wicFactory.Get(), wicBitmap.Get(),
                                    outputPath);
}

std::wstring GetStorageDirectory() {
    wchar_t buffer[MAX_PATH * 2]{};
    size_t len = Wh_GetModStoragePath(buffer, ARRAYSIZE(buffer));
    if (len == 0) {
        return L"";
    }
    CreateDirectoryW(buffer, nullptr);
    return std::wstring(buffer, len);
}

bool PathStartsWithNoCase(const std::wstring& path,
                          const std::wstring& prefix) noexcept {
    if (prefix.empty() || path.size() < prefix.size()) {
        return false;
    }
    return CompareStringOrdinal(path.c_str(), static_cast<int>(prefix.size()),
                                prefix.c_str(), static_cast<int>(prefix.size()),
                                TRUE) == CSTR_EQUAL;
}

bool FileExists(const std::wstring& path) noexcept {
    DWORD attrs = GetFileAttributesW(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES &&
           (attrs & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

std::wstring MakeIndexedStorageKey(PCWSTR prefix, int index) {
    wchar_t buf[64]{};
    swprintf_s(buf, L"%s_%d", prefix, index);
    return buf;
}

std::wstring ReadStorageString(PCWSTR name) {
    wchar_t buf[MAX_PATH * 4]{};
    size_t len = Wh_GetStringValue(name, buf, ARRAYSIZE(buf));
    return std::wstring(buf, len);
}

void SaveOriginalWallpaperIfNeeded(IDesktopWallpaper* desktopWallpaper,
                                   const std::wstring& storageDir) {
    if (Wh_GetIntValue(kStorageHasOriginal, 0) != 0) {
        return;
    }

    DESKTOP_WALLPAPER_POSITION pos = DWPOS_FILL;
    if (SUCCEEDED(desktopWallpaper->GetPosition(&pos))) {
        Wh_SetIntValue(kStorageOriginalPosition, static_cast<int>(pos));
    }

    UINT count = 0;
    if (SUCCEEDED(desktopWallpaper->GetMonitorDevicePathCount(&count)) &&
        count > 0) {
        int savedCount = 0;
        for (UINT i = 0; i < count; ++i) {
            LPWSTR monitorId = nullptr;
            if (FAILED(desktopWallpaper->GetMonitorDevicePathAt(i, &monitorId)) ||
                !monitorId) {
                continue;
            }
            LPWSTR wpPath = nullptr;
            if (SUCCEEDED(desktopWallpaper->GetWallpaper(monitorId, &wpPath)) &&
                wpPath) {
                std::wstring wpStr(wpPath);
                if (!PathStartsWithNoCase(wpStr, storageDir)) {
                    Wh_SetStringValue(
                        MakeIndexedStorageKey(L"origMonId", savedCount).c_str(),
                        monitorId);
                    Wh_SetStringValue(
                        MakeIndexedStorageKey(L"origMonPath", savedCount).c_str(),
                        wpStr.c_str());
                    ++savedCount;
                }
                CoTaskMemFree(wpPath);
            }
            CoTaskMemFree(monitorId);
        }
        Wh_SetIntValue(kStorageOriginalCount, savedCount);
    }

    wchar_t fallbackPath[MAX_PATH * 2]{};
    if (SystemParametersInfoW(SPI_GETDESKWALLPAPER, ARRAYSIZE(fallbackPath),
                              fallbackPath, 0)) {
        std::wstring fb(fallbackPath);
        if (!PathStartsWithNoCase(fb, storageDir)) {
            Wh_SetStringValue(kStorageOriginalFallback, fb.c_str());
        }
    }

    Wh_SetIntValue(kStorageHasOriginal, 1);
}

void RestoreOriginalWallpaper() {
    if (Wh_GetIntValue(kStorageHasOriginal, 0) == 0) {
        return;
    }

    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool uninitCom = SUCCEEDED(hr);

    ComPtr<IDesktopWallpaper> desktopWallpaper;
    HRESULT wpHr = CoCreateInstance(
        CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
        __uuidof(IDesktopWallpaper),
        reinterpret_cast<void**>(desktopWallpaper.ReleaseAndGetAddressOf()));

    int savedCount = Wh_GetIntValue(kStorageOriginalCount, 0);
    if (SUCCEEDED(wpHr) && desktopWallpaper) {
        int savedPos = Wh_GetIntValue(kStorageOriginalPosition, -1);
        if (savedPos >= DWPOS_CENTER && savedPos <= DWPOS_SPAN) {
            desktopWallpaper->SetPosition(
                static_cast<DESKTOP_WALLPAPER_POSITION>(savedPos));
        }

        bool restoredAny = false;
        for (int i = 0; i < savedCount; ++i) {
            std::wstring monId = ReadStorageString(
                MakeIndexedStorageKey(L"origMonId", i).c_str());
            std::wstring wpPath = ReadStorageString(
                MakeIndexedStorageKey(L"origMonPath", i).c_str());
            if (!monId.empty() && (wpPath.empty() || FileExists(wpPath))) {
                if (SUCCEEDED(desktopWallpaper->SetWallpaper(monId.c_str(),
                                                             wpPath.c_str()))) {
                    restoredAny = true;
                }
            }
        }

        if (!restoredAny) {
            std::wstring fb = ReadStorageString(kStorageOriginalFallback);
            if (!fb.empty() && FileExists(fb)) {
                desktopWallpaper->SetWallpaper(nullptr, fb.c_str());
            }
        }
        desktopWallpaper.Reset();
    } else {
        std::wstring fb = ReadStorageString(kStorageOriginalFallback);
        if (!fb.empty() && FileExists(fb)) {
            SystemParametersInfoW(SPI_SETDESKWALLPAPER, 0,
                                  const_cast<LPWSTR>(fb.c_str()),
                                  SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);
        }
    }

    for (int i = 0; i < savedCount; ++i) {
        Wh_DeleteValue(MakeIndexedStorageKey(L"origMonId", i).c_str());
        Wh_DeleteValue(MakeIndexedStorageKey(L"origMonPath", i).c_str());
    }
    Wh_DeleteValue(kStorageOriginalCount);
    Wh_DeleteValue(kStorageOriginalFallback);
    Wh_DeleteValue(kStorageOriginalPosition);
    Wh_DeleteValue(kStorageHasOriginal);
    if (uninitCom) {
        CoUninitialize();
    }
}

std::wstring BuildRenderKey(const ModSettings& settings,
                            const ProgressMetrics& metrics,
                            const ResolvedPalette& palette,
                            const std::wstring& classicCaption,
                            const MonitorTarget& monitor,
                            uint64_t settingsVersion) {
    wchar_t header[320]{};
    swprintf_s(
        header,
        L"v%llu|m%d|%dx%d|l%d|t%s|s%s|g%s|f%d|a%d|p%d|cs%d|cr%d|ic%d|pv%d",
        static_cast<unsigned long long>(settingsVersion), monitor.index,
        monitor.width, monitor.height, palette.isLight ? 1 : 0,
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
    key.push_back(L'|');
    key.append(monitor.id);
    key.push_back(L'|');
    key.append(settings.title);
    key.push_back(L'|');
    key.append(classicCaption);
    return key;
}

CachedMonitorRender* FindOrCreateCache(const std::wstring& monitorId) {
    for (auto& entry : g_state.cache) {
        if (entry.monitorId == monitorId) {
            return &entry;
        }
    }
    g_state.cache.push_back({monitorId, L"", L"", 0});
    return &g_state.cache.back();
}

void UpdateWallpapers() {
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

    std::wstring storageDir = GetStorageDirectory();
    if (storageDir.empty()) {
        Wh_Log(L"Wh_GetModStoragePath returned empty path");
        return;
    }

    ResolvedPalette palette = ResolvePalette(settings);
    std::wstring classicCaption =
        (settings.showCaption && settings.captionStyle == CaptionStyle::Classic)
            ? ResolveCaptionText(settings, metrics)
            : L"";

    ComPtr<IDesktopWallpaper> desktopWallpaper;
    HRESULT wpHr = CoCreateInstance(
        CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
        __uuidof(IDesktopWallpaper),
        reinterpret_cast<void**>(desktopWallpaper.ReleaseAndGetAddressOf()));

    if (SUCCEEDED(wpHr) && desktopWallpaper) {
        SaveOriginalWallpaperIfNeeded(desktopWallpaper.Get(), storageDir);

        std::vector<MonitorTarget> monitors;
        UINT monCount = 0;
        if (SUCCEEDED(desktopWallpaper->GetMonitorDevicePathCount(&monCount))) {
            for (UINT i = 0; i < monCount; ++i) {
                LPWSTR monId = nullptr;
                if (FAILED(desktopWallpaper->GetMonitorDevicePathAt(i, &monId)) ||
                    !monId) {
                    continue;
                }
                RECT rc{};
                HRESULT rcHr = desktopWallpaper->GetMonitorRECT(monId, &rc);
                if (SUCCEEDED(rcHr)) {
                    int w = rc.right - rc.left;
                    int h = rc.bottom - rc.top;
                    if (w > 0 && h > 0) {
                        monitors.push_back(
                            {monId, static_cast<int>(i), w, h});
                    }
                }
                CoTaskMemFree(monId);
            }
        }

        if (!monitors.empty()) {
            DESKTOP_WALLPAPER_POSITION pos = DWPOS_CENTER;
            if (FAILED(desktopWallpaper->GetPosition(&pos)) ||
                pos != DWPOS_FILL) {
                desktopWallpaper->SetPosition(DWPOS_FILL);
            }

            for (const auto& mon : monitors) {
                std::wstring key =
                    BuildRenderKey(settings, metrics, palette, classicCaption,
                                   mon, settingsVersion);
                CachedMonitorRender* cached = FindOrCreateCache(mon.id);
                if (cached->renderKey == key && FileExists(cached->activePath)) {
                    continue;
                }

                int nextSlot = cached->activeSlot == 0 ? 1 : 0;
                wchar_t fileName[64]{};
                swprintf_s(fileName, L"\\wallpaper_%d_%c.png", mon.index,
                           nextSlot == 0 ? L'a' : L'b');
                std::wstring outputPath = storageDir + fileName;

                if (!RenderWallpaperPng(mon.width, mon.height, settings, metrics,
                                        palette, classicCaption, outputPath)) {
                    Wh_Log(L"Failed to render monitor %d (%dx%d)", mon.index,
                           mon.width, mon.height);
                    continue;
                }

                HRESULT setHr = desktopWallpaper->SetWallpaper(
                    mon.id.c_str(), outputPath.c_str());
                if (SUCCEEDED(setHr)) {
                    std::wstring previousPath = cached->activePath;
                    cached->activePath = outputPath;
                    cached->activeSlot = nextSlot;
                    cached->renderKey = key;
                    if (!previousPath.empty() && previousPath != outputPath) {
                        DeleteFileW(previousPath.c_str());
                    }
                } else {
                    Wh_Log(
                        L"IDesktopWallpaper::SetWallpaper failed for monitor %d: 0x%08X",
                        mon.index, setHr);
                }
            }
            return;
        }
    } else {
        Wh_Log(L"IDesktopWallpaper unavailable (0x%08X); using SPI fallback",
               wpHr);
    }

    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);
    MonitorTarget primary{L"__primary__", 0, screenW, screenH};
    std::wstring key = BuildRenderKey(settings, metrics, palette, classicCaption,
                                      primary, settingsVersion);
    CachedMonitorRender* cached = FindOrCreateCache(primary.id);
    if (cached->renderKey == key && FileExists(cached->activePath)) {
        return;
    }

    int nextSlot = cached->activeSlot == 0 ? 1 : 0;
    wchar_t fileName[64]{};
    swprintf_s(fileName, L"\\wallpaper_primary_%c.png",
               nextSlot == 0 ? L'a' : L'b');
    std::wstring outputPath = storageDir + fileName;

    if (RenderWallpaperPng(screenW, screenH, settings, metrics, palette,
                           classicCaption, outputPath)) {
        if (SystemParametersInfoW(SPI_SETDESKWALLPAPER, 0,
                                  const_cast<LPWSTR>(outputPath.c_str()),
                                  SPIF_UPDATEINIFILE | SPIF_SENDCHANGE)) {
            std::wstring previousPath = cached->activePath;
            cached->activePath = outputPath;
            cached->activeSlot = nextSlot;
            cached->renderKey = key;
            if (!previousPath.empty() && previousPath != outputPath) {
                DeleteFileW(previousPath.c_str());
            }
        }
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

    FILETIME localFt{};
    FILETIME utcFt{};
    if (!SystemTimeToFileTime(&localNext, &localFt) ||
        !LocalFileTimeToFileTime(&localFt, &utcFt)) {
        Wh_Log(L"Failed to compute next local midnight timer");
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

bool IsCurrentProcessPrimaryShell() noexcept {
    DWORD currentPid = GetCurrentProcessId();
    HWND shellWnd = GetShellWindow();
    if (shellWnd) {
        DWORD pid = 0;
        GetWindowThreadProcessId(shellWnd, &pid);
        if (pid == currentPid) {
            return true;
        }
    }
    HWND trayWnd = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (trayWnd) {
        DWORD pid = 0;
        GetWindowThreadProcessId(trayWnd, &pid);
        if (pid == currentPid) {
            return true;
        }
    }
    return false;
}

bool WaitForPrimaryShellOwnership() {
    DWORD startTick = GetTickCount();
    while (true) {
        if (IsCurrentProcessPrimaryShell()) {
            return true;
        }
        HWND trayWnd = FindWindowW(L"Shell_TrayWnd", nullptr);
        if (trayWnd) {
            DWORD ownerPid = 0;
            GetWindowThreadProcessId(trayWnd, &ownerPid);
            if (ownerPid != 0 && ownerPid != GetCurrentProcessId()) {
                return false;
            }
        }
        if (GetTickCount() - startTick >= kShellWaitTimeoutMs) {
            return false;
        }
        if (WaitForSingleObject(g_state.stopEvent, kShellPollIntervalMs) ==
            WAIT_OBJECT_0) {
            return false;
        }
    }
}

void ScheduleDebouncedRefresh(HWND hwnd) {
    SetTimer(hwnd, kDebounceTimerId, kDebounceDelayMs, nullptr);
}

LRESULT CALLBACK HiddenWindowProc(HWND hwnd,
                                  UINT msg,
                                  WPARAM wParam,
                                  LPARAM lParam) {
    switch (msg) {
        case WM_TIMER:
            if (wParam == kDebounceTimerId) {
                KillTimer(hwnd, kDebounceTimerId);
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
    if (!WaitForPrimaryShellOwnership()) {
        return 0;
    }

    HRESULT comHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool uninitCom = SUCCEEDED(comHr);

    if (!g_state.fontsPopulated) {
        g_state.fontsPopulated = PopulateInstalledFontOptions();
    }

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = HiddenWindowProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kWindowClassName;
    ATOM classAtom = RegisterClassExW(&wc);

    HWND hwnd = nullptr;
    if (classAtom != 0 || GetLastError() == ERROR_CLASS_ALREADY_EXISTS) {
        hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                               kWindowClassName, L"", WS_POPUP, 0, 0, 0, 0,
                               nullptr, nullptr, wc.hInstance, nullptr);
        g_state.hiddenWindow = hwnd;
    } else {
        Wh_Log(L"RegisterClassExW failed: %lu", GetLastError());
    }

    UpdateWallpapers();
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
            UpdateWallpapers();
            ArmNextMidnightTimer();
        } else if (handleCount == 3 && waitResult == WAIT_OBJECT_0 + 2) {
            UpdateWallpapers();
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
        g_state.hiddenWindow = nullptr;
    }
    if (classAtom != 0) {
        UnregisterClassW(kWindowClassName, wc.hInstance);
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

    if (g_state.refreshEvent) {
        SetEvent(g_state.refreshEvent);
    }
}

void Wh_ModBeforeUninit() {
    if (g_state.stopEvent) {
        SetEvent(g_state.stopEvent);
    }
    if (g_state.workerThread) {
        WaitForSingleObject(g_state.workerThread, 10000);
        CloseHandle(g_state.workerThread);
        g_state.workerThread = nullptr;
    }
}

void Wh_ModUninit() {
    bool shouldRestore = false;
    if (g_state.lockInitialized) {
        EnterCriticalSection(&g_state.lock);
        shouldRestore = g_state.settings.restoreOnDisable;
        LeaveCriticalSection(&g_state.lock);
    }

    if (shouldRestore && GetSystemMetrics(SM_SHUTTINGDOWN) == 0 &&
        IsCurrentProcessPrimaryShell()) {
        RestoreOriginalWallpaper();
    }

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

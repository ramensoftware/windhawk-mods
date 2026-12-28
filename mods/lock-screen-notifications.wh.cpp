// ==WindhawkMod==
// @id              lock-screen-notifications
// @name            Lock Screen Notifications
// @description     ÃƒÆ’Ã‚Â°Ãƒâ€¦Ã‚Â¸ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÂ¢Ã¢â€šÂ¬Ã‚Â Shows Windows notifications on the Windows 11 lock screen as a scrollable iPhone-style glass stack. Styles, accent colors, dismiss/clear, and real app icons.
// @version         1.1
// @author          yxxxxs5
// @github          https://github.com/yxxxxs5
// @license         GPL-3.0-only
// @include         LockApp.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lpowrprof -ldwrite -ld2d1
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Lock Screen Notifications

Shows real Windows notifications on the Windows 11 lock screen (LockApp) as a scrollable iPhone-style glass stack.

![Preview](https://raw.githubusercontent.com/yxxxxs5/assets/main/preview.png)

## Features
- Real Windows app notifications
- Scrollable iPhone-style notification stack
- Glass styles: Liquid glass (MacOS), Acrylic (Windows 10), Mica (Windows 11), Clear, Dark, Dark glass, Solid
- Accent colors
- Blur/tint/border controls
- Solid banner color
- Dismiss / Clear all
- Shows notification time
- Real app icons

## Companion helper required
This mod reads notifications from LockApp's package temp folder:
`%LOCALAPPDATA%\Packages\Microsoft.LockApp_cw5n1h2txyewy\TempState\ios_notifs.txt`

A companion helper must run in the user session to collect Windows notifications and write that feed.
The helper source/exe is included in `helper/` (`ios_notify_feed.cpp`, `ios_notify_feed.exe`).

Feed format (UTF-16, tab-separated, one line per notification):
`id<TAB>app<TAB>title<TAB>body<TAB>time<TAB>iconFile`

- `time`: `DD/MM HH:MM`
- `iconFile`: icon filename in the same TempState folder (optional)

## Files used
- `ios_notifs.txt` (read): notification feed written by helper
- `ios_dismissed.txt` (read/write): dismissed notification IDs

## Credits
- Based on [Lock Screen Clock Styler](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/lock-screen-clock-styler.wh.cpp) by ali0zdas (GPL-3.0-only)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- glassStyle: liquid
  $name: "Theme / Card style"
  $options:
  - liquid: Liquid glass (MacOS)
  - acrylic: Acrylic (Windows 10)
  - mica: Mica (Windows 11)
  - clear: Clear
  - dark: Dark
  - darkGlass: Dark glass
  - solid: Solid
- accentColor: white
  $name: "Theme / Accent color"
  $options:
  - white: White
  - red: Red
  - orange: Orange
  - yellow: Yellow
  - green: Green
  - blue: Blue
  - purple: Purple
  - pink: Pink
  - black: Black
- liquidGlassBlur: true
  $name: "Theme / Blur enabled"
- blurIntensity: 10
  $name: "Theme / Blur intensity (0-100)"
- tintIntensity: 0
  $name: "Theme / Tint/chromatic intensity (0-100)"
- borderStrength: 80
  $name: "Theme / Border strength (0-100)"
- solidBannerColor: dark
  $name: "Theme / Solid banner color"
  $options:
  - dark: Dark
  - white: White
  - red: Red
  - orange: Orange
  - yellow: Yellow
  - green: Green
  - blue: Blue
  - purple: Purple
  - pink: Pink
  - black: Black
*/
// ==/WindhawkModSettings==

#include <windows.h>
#undef GetCurrentTime
#include <powrprof.h>
#include <d2d1.h>
#include <d2d1effects.h>
#include <dwrite.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Documents.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

namespace wge = winrt::Windows::Graphics::Effects;
namespace wuc = winrt::Windows::UI::Composition;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxd = winrt::Windows::UI::Xaml::Documents;
namespace wuxh = winrt::Windows::UI::Xaml::Hosting;
namespace wuxi = winrt::Windows::UI::Xaml::Input;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuxmi = winrt::Windows::UI::Xaml::Media::Imaging;
namespace wuxs = winrt::Windows::UI::Xaml::Shapes;
namespace wu = winrt::Windows::UI;
namespace wf = winrt::Windows::Foundation;

struct PixelThemeSettings {
    std::wstring dotShape;
    wu::Color ledColor;
    bool showBackplate;
    int backplateOpacity;
};

struct VerticalThemeSettings {
    std::wstring variant;
    int rowSpacing;
    int minuteOpacity;
    bool hasCustomTextColor;
    wu::Color textColor;
    std::wstring fontFamily;
    bool showShadow;
    int liquidGlass;
};

struct FlipThemeSettings {
    int cornerRadius;
    bool showSplitSeam;
    bool hasCustomDigitColor;
    wu::Color digitColor;
};

struct MinimalistThemeSettings {
    std::wstring fontWeight;
    bool hasCustomTextColor;
    wu::Color textColor;
    std::wstring fontFamily;
    bool showShadow;
    int liquidGlass;
    int verticalStretch;
};

struct CyberpunkThemeSettings {
    std::wstring colorPreset;
    bool showHeaderBar;
    int chassisOpacity;
};

struct AnsiThemeSettings {
    std::wstring colorPreset;
    bool showPromptBar;
    bool showGlow;
    int cardOpacity;
};

// Mod Configuration Settings
struct ModSettings {
    std::wstring clockStyle;
    std::wstring timeFormat;
    bool showSeconds;
    int glassOpacity;
    int clockFontSize;
    int verticalOffset;
    std::wstring clockAlignment;
    bool hideDefaultWidgets;
    bool showDateCapsule;
    bool showBatteryStatus;
    PixelThemeSettings pixel;
    VerticalThemeSettings vertical;
    FlipThemeSettings flip;
    MinimalistThemeSettings minimalist;
    CyberpunkThemeSettings cyberpunk;
    AnsiThemeSettings ansi;
} g_settings;

inline bool IsVerticalStyle(const std::wstring& style) {
    return style == L"vertical";
}

inline bool IsMacosGlassStyle(const std::wstring& style) {
    return style == L"macosStencil" ||
           style == L"macosTall" ||
           style == L"macosRails";
}

inline std::wstring ReadStringSetting(const wchar_t* name, const wchar_t* fallback = L"") {
    auto val = WindhawkUtils::StringSetting::make(name);
    if (!val.get() || !*val.get()) return fallback;
    std::wstring s(val.get());
    size_t start = s.find_first_not_of(L" \t\r\n");
    if (start == std::wstring::npos) return fallback;
    size_t end = s.find_last_not_of(L" \t\r\n");
    return s.substr(start, end - start + 1);
}

inline int HexCharToInt(wchar_t c) {
    if (c >= L'0' && c <= L'9') return c - L'0';
    if (c >= L'a' && c <= L'f') return c - L'a' + 10;
    if (c >= L'A' && c <= L'F') return c - L'A' + 10;
    return -1;
}

inline bool TryParseHexColor(const std::wstring& input, wu::Color& outColor) {
    if (input.empty()) return false;
    std::wstring hex = (input[0] == L'#') ? input.substr(1) : input;
    if (hex.size() == 3) {
        int r = HexCharToInt(hex[0]);
        int g = HexCharToInt(hex[1]);
        int b = HexCharToInt(hex[2]);
        if (r < 0 || g < 0 || b < 0) return false;
        outColor = wu::ColorHelper::FromArgb(255, (uint8_t)(r * 17), (uint8_t)(g * 17), (uint8_t)(b * 17));
        return true;
    }
    if (hex.size() != 6 && hex.size() != 8) return false;
    uint8_t bytes[4] = { 255, 0, 0, 0 };
    size_t offset = (hex.size() == 8) ? 0 : 1;
    for (size_t i = 0; i < hex.size(); i += 2) {
        int hi = HexCharToInt(hex[i]);
        int lo = HexCharToInt(hex[i + 1]);
        if (hi < 0 || lo < 0) return false;
        bytes[offset + (i / 2)] = (uint8_t)((hi << 4) | lo);
    }
    outColor = wu::ColorHelper::FromArgb(bytes[0], bytes[1], bytes[2], bytes[3]);
    return true;
}

inline bool ResolveColorSetting(const std::wstring& input, wu::Color& outColor) {
    if (input.empty() || input == L"default") return false;
    if (input == L"white")   { outColor = wu::Colors::White(); return true; }
    if (input == L"black")   { outColor = wu::ColorHelper::FromArgb(255, 18, 18, 18); return true; }
    if (input == L"silver")  { outColor = wu::ColorHelper::FromArgb(255, 200, 208, 216); return true; }
    if (input == L"red")     { outColor = wu::ColorHelper::FromArgb(255, 239, 68, 68); return true; }
    if (input == L"orange")  { outColor = wu::ColorHelper::FromArgb(255, 249, 115, 22); return true; }
    if (input == L"yellow")  { outColor = wu::ColorHelper::FromArgb(255, 250, 204, 21); return true; }
    if (input == L"cyan")    { outColor = wu::ColorHelper::FromArgb(255, 0, 245, 255); return true; }
    if (input == L"blue")    { outColor = wu::ColorHelper::FromArgb(255, 96, 165, 250); return true; }
    if (input == L"green")   { outColor = wu::ColorHelper::FromArgb(255, 0, 255, 136); return true; }
    if (input == L"amber")   { outColor = wu::ColorHelper::FromArgb(255, 255, 176, 0); return true; }
    if (input == L"coral")   { outColor = wu::ColorHelper::FromArgb(255, 255, 90, 95); return true; }
    if (input == L"magenta") { outColor = wu::ColorHelper::FromArgb(255, 255, 59, 154); return true; }
    if (input == L"violet")  { outColor = wu::ColorHelper::FromArgb(255, 167, 139, 250); return true; }
    return TryParseHexColor(input, outColor);
}

inline winrt::Windows::UI::Text::FontWeight ResolveFontWeight(
    const std::wstring& key,
    winrt::Windows::UI::Text::FontWeight fallback)
{
    if (key == L"thin") return winrt::Windows::UI::Text::FontWeights::Thin();
    if (key == L"light") return winrt::Windows::UI::Text::FontWeights::Light();
    if (key == L"normal") return winrt::Windows::UI::Text::FontWeights::Normal();
    if (key == L"semibold") return winrt::Windows::UI::Text::FontWeights::SemiBold();
    if (key == L"bold") return winrt::Windows::UI::Text::FontWeights::Bold();
    return fallback;
}

bool DetectSystemIs12Hour() {
    WCHAR fmt[64] = {0};
    if (GetLocaleInfoW(LOCALE_USER_DEFAULT, LOCALE_SSHORTTIME, fmt, ARRAYSIZE(fmt)) > 0 ||
        GetLocaleInfoW(LOCALE_USER_DEFAULT, LOCALE_STIMEFORMAT, fmt, ARRAYSIZE(fmt)) > 0) {
        // Ignore single-quoted literal text (e.g. French "HH 'h' mm") when scanning tokens
        bool inQuote = false;
        for (size_t i = 0; fmt[i] != L'\0'; ++i) {
            if (fmt[i] == L'\'') {
                inQuote = !inQuote;
                continue;
            }
            if (inQuote) continue;
            if (fmt[i] == L'H') return false; // 24-hour
            if (fmt[i] == L'h') return true;  // 12-hour
        }
    }
    return false;
}

static std::wstring g_notifGlassStyle = L"liquid";
static std::wstring g_notifAccentColor = L"white";
static bool g_notifLiquidBlur = true;
static std::wstring g_notifSolidColor = L"dark";
static int g_notifBlurIntensity = 10;
static int g_notifTintIntensity = 0;
static int g_notifBorderStrength = 80;

// Loads every setting. Before the UI hook is installed this may run on any
// thread; afterwards it must run on the lock screen UI thread.
void LoadSettings() {
    g_notifGlassStyle = ReadStringSetting(L"glassStyle", L"liquid");
    g_notifAccentColor = ReadStringSetting(L"accentColor", L"white");
    g_notifLiquidBlur = Wh_GetIntSetting(L"liquidGlassBlur") == 0 ? false : true;
    g_notifSolidColor = ReadStringSetting(L"solidBannerColor", L"dark");
    g_notifBlurIntensity = Wh_GetIntSetting(L"blurIntensity");
    if (g_notifBlurIntensity < 0 || g_notifBlurIntensity > 100) g_notifBlurIntensity = 10;
    g_notifTintIntensity = Wh_GetIntSetting(L"tintIntensity");
    if (g_notifTintIntensity < 0 || g_notifTintIntensity > 100) g_notifTintIntensity = 0;
    g_notifBorderStrength = Wh_GetIntSetting(L"borderStrength");
    if (g_notifBorderStrength < 0 || g_notifBorderStrength > 100) g_notifBorderStrength = 80;
}

// Strong XAML references. These belong to the lock screen UI thread and must
// never be released by CRT static destructors at process exit. They are marked
// no_destroy and released manually from the UI thread in TeardownOnUiThread().
[[clang::no_destroy]] wuxc::Grid g_lockRootGrid{ nullptr };
[[clang::no_destroy]] wux::UIElement g_activeClockElement{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_hourTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_hourBotTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_minTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_minBotTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_secTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_secBotTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_ampmTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_dateTextBlock{ nullptr };

// Minimalist Sonoma (Clean Typography) Theme State
[[clang::no_destroy]] wuxc::TextBlock g_macosTimeTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_macosShadowTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_macosDateTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_macosDateShadowBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_macosAmPmShadowBlock{ nullptr };

// macOS Liquid Glass Vector Themes State
struct GlassEffectHost {
    wuxc::Grid host{ nullptr };
    wuc::CompositionMaskBrush maskBrush{ nullptr };
    wuc::DropShadow dropShadow{ nullptr };
};

struct GlassDigitSlot {
    wuxc::Grid container{ nullptr };
    wuxc::Grid glassHost{ nullptr };
    wuxs::Path mainPath{ nullptr };
    GlassEffectHost effectHost;
    wchar_t lastChar = 0;
};

// DirectWrite Vector Glyph Context (shared by Minimalist Sonoma and Vertical Clocks Liquid Glass)
struct DWriteFontContext {
    winrt::com_ptr<IDWriteFontFace> fontFace;
    winrt::com_ptr<ID2D1Factory> d2dFactory;
    double emSize = 100.0;
    double designUnitsPerEm = 2048.0;
    double capHeightDip = 72.0;
    double padX = 12.0;
    double padY = 12.0;
    double slotH = 100.0;
    double baselineY = 84.0;
    double tabularAdvanceDip = 60.0;
    double colonAdvanceDip = 24.0;
    double extraCharSpacingDip = 0.0;
    bool valid = false;
};

[[clang::no_destroy]] std::optional<DWriteFontContext> g_macosDWriteCtx;
[[clang::no_destroy]] std::optional<std::vector<GlassDigitSlot>> g_macosDigitSlots;

[[clang::no_destroy]] std::optional<std::vector<GlassEffectHost>> g_glassEffectHosts;
[[clang::no_destroy]] std::optional<std::vector<GlassDigitSlot>> g_macosVectorSlots;
[[clang::no_destroy]] wuxc::TextBlock g_macosVectorDateTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_macosVectorDateShadowBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_macosVectorAmPmShadowBlock{ nullptr };

// Vertical Stack Clock Themes State
[[clang::no_destroy]] wuxc::TextBlock g_verticalHourText{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_verticalHourShadow{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_verticalMinText{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_verticalMinShadow{ nullptr };
[[clang::no_destroy]] std::optional<DWriteFontContext> g_verticalHourDWriteCtx;
[[clang::no_destroy]] std::optional<DWriteFontContext> g_verticalMinDWriteCtx;
[[clang::no_destroy]] wuxs::Path g_verticalHourPath{ nullptr };
[[clang::no_destroy]] wuxs::Path g_verticalMinPath{ nullptr };
[[clang::no_destroy]] std::optional<GlassEffectHost> g_verticalHourGlassHost;
[[clang::no_destroy]] std::optional<GlassEffectHost> g_verticalMinGlassHost;
double g_verticalGlassRowW = 0.0;
int g_verticalGlassAlign = 0; // 0 = center, -1 = left, 1 = right

// Battery Capsule State
[[clang::no_destroy]] wuxc::Border g_batteryCapsule{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_batteryIconText{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_batteryStatusText{ nullptr };

// Cyberpunk HUD Pulsing State
[[clang::no_destroy]] wuxc::TextBlock g_cyberSlash1{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_cyberSlash2{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_cyberLiveLabel{ nullptr };

// ANSI Shadow (Terminal ASCII) State
[[clang::no_destroy]] wuxc::TextBlock g_ansiArtTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_ansiShadowTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_ansiCursorTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::Grid g_ansiShadowHost{ nullptr };
[[clang::no_destroy]] wuxm::SolidColorBrush g_ansiPrimaryBrush{ nullptr };
[[clang::no_destroy]] wuxm::SolidColorBrush g_ansiShadowBrush{ nullptr };

// Elements whose Visibility this mod changed. The original local value is kept
// so it can be restored without overwriting Windows' own bindings/state.
struct TrackedElement {
    wux::FrameworkElement element{ nullptr };
    winrt::Windows::Foundation::IInspectable originalValue{ nullptr };
    bool hadLocalValue = false;
};

// no_destroy: releasing these vectors in a CRT destructor at process exit would
// release XAML objects off the UI thread. Wrapped in std::optional and reset on
// the UI thread so their buffers are guaranteed to be freed.
[[clang::no_destroy]] std::optional<std::vector<TrackedElement>> g_hiddenClockElements;
[[clang::no_destroy]] std::optional<std::vector<TrackedElement>> g_hiddenWidgetElements;

// Dirty-checking time cache for high-efficiency rendering (eliminates redundant DirectWrite invalidations)
struct TimeCache {
    int lastDisplayHour = -1;
    int lastMinute = -1;
    int lastSecond = -1;
    int lastDay = -1;
    int lastMonth = -1;
    int lastYear = -1;
    std::wstring lastAmPm;
    std::wstring lastDateStr;
    std::wstring lastMacosTime;
    std::wstring lastMacosDate;
    std::wstring lastMacosVectorDate;
    std::wstring lastVerticalHour;
    std::wstring lastVerticalMin;
    std::wstring lastAnsiBanner;
    int lastBatteryPct = -1;
    bool lastIsCharging = false;

    void Invalidate() {
        lastDisplayHour = -1;
        lastMinute = -1;
        lastSecond = -1;
        lastDay = -1;
        lastMonth = -1;
        lastYear = -1;
        lastAmPm.clear();
        lastDateStr.clear();
        lastMacosTime.clear();
        lastMacosDate.clear();
        lastMacosVectorDate.clear();
        lastVerticalHour.clear();
        lastVerticalMin.clear();
        lastAnsiBanner.clear();
        lastBatteryPct = -1;
        lastIsCharging = false;
    }
} g_timeCache;

// 7x11 Dot Matrix Font Table for Digits 0 to 9 with 2-Dot Stroke Thickness
// Each digit consists of 11 rows; each row uses the lower 7 bits (bit 6 = col 0, bit 0 = col 6).
static const uint8_t FONT_7x11[10][11] = {
    // 0
    { 0b0111110,
      0b1111111,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1111111,
      0b0111110 },
    // 1
    { 0b0011100,
      0b0111100,
      0b0001100,
      0b0001100,
      0b0001100,
      0b0001100,
      0b0001100,
      0b0001100,
      0b0001100,
      0b0111110,
      0b0111110 },
    // 2
    { 0b0111110,
      0b1111111,
      0b0000011,
      0b0000011,
      0b0000011,
      0b0111111,
      0b1111110,
      0b1100000,
      0b1100000,
      0b1111111,
      0b1111111 },
    // 3
    { 0b0111110,
      0b1111111,
      0b0000011,
      0b0000011,
      0b0000011,
      0b0011110,
      0b0000011,
      0b0000011,
      0b0000011,
      0b1111111,
      0b0111110 },
    // 4
    { 0b1100011,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1111111,
      0b1111111,
      0b0000011,
      0b0000011,
      0b0000011,
      0b0000011 },
    // 5
    { 0b1111111,
      0b1111111,
      0b1100000,
      0b1100000,
      0b1111110,
      0b0111111,
      0b0000011,
      0b0000011,
      0b0000011,
      0b1111111,
      0b0111110 },
    // 6
    { 0b0111110,
      0b1111111,
      0b1100000,
      0b1100000,
      0b1111110,
      0b1111111,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1111111,
      0b0111110 },
    // 7
    { 0b1111111,
      0b1111111,
      0b0000011,
      0b0000011,
      0b0000110,
      0b0001100,
      0b0011000,
      0b0011000,
      0b0110000,
      0b0110000,
      0b0110000 },
    // 8
    { 0b0111110,
      0b1111111,
      0b1100011,
      0b1100011,
      0b1100011,
      0b0111110,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1111111,
      0b0111110 },
    // 9
    { 0b0111110,
      0b1111111,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1111111,
      0b0111111,
      0b0000011,
      0b0000011,
      0b1111111,
      0b0111110 }
};

// Pixel Clock State
struct PixelDigitGrid {
    std::vector<wuxs::Shape> dots; // 77 dots per digit (7 cols x 11 rows)
    int lastVal = -1; // Cached last rendered digit to avoid redundant updates
};
// no_destroy: the six dot vectors hold XAML Shape references and must only be
// reset from the UI thread (see ResetClockElementReferences()).
[[clang::no_destroy]] std::optional<std::array<PixelDigitGrid, 6>> g_pixelDigits; // H1, H2, M1, M2, S1, S2
[[clang::no_destroy]] wuxm::SolidColorBrush g_brushActiveDot{ nullptr };
[[clang::no_destroy]] wuxm::SolidColorBrush g_brushInactiveDot{ nullptr };

// Win32 Battery Status Helper
struct BatteryInfo {
    bool hasBattery = false;
    bool isCharging = false;
    int percentage = -1;
};

BatteryInfo GetCurrentBatteryInfo() {
    BatteryInfo info;
    SYSTEM_POWER_STATUS sps;
    if (GetSystemPowerStatus(&sps)) {
        // BatteryFlag 128 means "no system battery"; the unknown value (255)
        // also has that bit set. BatteryFlag 8 means "charging".
        if ((sps.BatteryFlag & 128) == 0 && sps.BatteryLifePercent <= 100) {
            info.hasBattery = true;
            info.percentage = (int)sps.BatteryLifePercent;
            info.isCharging = (sps.BatteryFlag & 8) != 0;
        }
    }
    return info;
}

// Build Universal Frosted Battery & Power Status Capsule
wux::UIElement CreateBatteryCapsule(bool alignLeft, bool isDarkTheme = false) {
    auto batteryInfo = GetCurrentBatteryInfo();
    if (!batteryInfo.hasBattery) {
        return nullptr; // Desktop PC without battery: do not render
    }

    wuxc::Border capsule;
    capsule.Name(L"WindhawkBatteryCapsule");
    if (isDarkTheme) {
        capsule.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(210, 14, 14, 14)));
        capsule.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(40, 255, 255, 255)));
    } else {
        capsule.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(32, 255, 255, 255)));
        capsule.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(55, 255, 255, 255)));
    }
    capsule.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
    capsule.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(10.0));
    capsule.Padding(wux::Thickness{ 12.0, 4.0, 14.0, 4.0 });
    capsule.Margin(wux::Thickness{ alignLeft ? 6.0 : 0.0, 12.0, 0.0, 0.0 });
    capsule.HorizontalAlignment(alignLeft ? wux::HorizontalAlignment::Left : wux::HorizontalAlignment::Center);

    wuxc::StackPanel panel;
    panel.Orientation(wuxc::Orientation::Horizontal);
    panel.VerticalAlignment(wux::VerticalAlignment::Center);

    wuxc::TextBlock iconText;
    iconText.Name(L"WindhawkBatteryIconText");
    iconText.Text(batteryInfo.isCharging ? L"ÃƒÆ’Ã‚Â¢Ãƒâ€¦Ã‚Â¡Ãƒâ€šÃ‚Â¡ " : L"ÃƒÆ’Ã‚Â°Ãƒâ€¦Ã‚Â¸ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¹ ");
    iconText.FontSize(12.5);
    iconText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Display"));
    iconText.Foreground(batteryInfo.isCharging 
        ? wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(255, 252, 238, 10)) // Gold / Yellow
        : wuxm::SolidColorBrush(wu::Colors::White()));
    iconText.VerticalAlignment(wux::VerticalAlignment::Center);
    panel.Children().Append(iconText);

    wuxc::TextBlock statusText;
    statusText.Name(L"WindhawkBatteryStatusText");
    WCHAR buf[32];
    swprintf_s(buf, L"%d%%", batteryInfo.percentage);
    statusText.Text(buf);
    statusText.FontSize(12.5);
    statusText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
    statusText.FontWeight(winrt::Windows::UI::Text::FontWeights::Medium());
    statusText.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(235, 255, 255, 255)));
    statusText.VerticalAlignment(wux::VerticalAlignment::Center);
    panel.Children().Append(statusText);

    capsule.Child(panel);
    g_batteryCapsule = capsule;
    g_batteryIconText = iconText;
    g_batteryStatusText = statusText;
    return capsule;
}

// Helper to apply root horizontal and vertical alignments (supports topCenter macOS & bottomLeft Sonoma styles)
void ApplyAlignmentAndMargin(wuxc::Grid& rootContainer) {
    if (g_settings.clockAlignment == L"topCenter") {
        rootContainer.HorizontalAlignment(wux::HorizontalAlignment::Center);
        rootContainer.VerticalAlignment(wux::VerticalAlignment::Top);
        rootContainer.Margin(wux::Thickness{ 0.0, 96.0 + (double)g_settings.verticalOffset, 0.0, 0.0 });
    } else if (g_settings.clockAlignment == L"left") {
        rootContainer.HorizontalAlignment(wux::HorizontalAlignment::Left);
        rootContainer.VerticalAlignment(wux::VerticalAlignment::Center);
        rootContainer.Margin(wux::Thickness{ 80.0, (double)g_settings.verticalOffset, 0.0, 0.0 });
    } else if (g_settings.clockAlignment == L"right") {
        rootContainer.HorizontalAlignment(wux::HorizontalAlignment::Right);
        rootContainer.VerticalAlignment(wux::VerticalAlignment::Center);
        rootContainer.Margin(wux::Thickness{ 0.0, (double)g_settings.verticalOffset, 80.0, 0.0 });
    } else if (g_settings.clockAlignment == L"bottomLeft") {
        rootContainer.HorizontalAlignment(wux::HorizontalAlignment::Left);
        rootContainer.VerticalAlignment(wux::VerticalAlignment::Bottom);
        rootContainer.Margin(wux::Thickness{ 80.0, 0.0, 0.0, 80.0 + (double)g_settings.verticalOffset });
    } else {
        rootContainer.HorizontalAlignment(wux::HorizontalAlignment::Center);
        rootContainer.VerticalAlignment(wux::VerticalAlignment::Center);
        rootContainer.Margin(wux::Thickness{ 0.0, (double)g_settings.verticalOffset, 0.0, 0.0 });
    }
}

// ANSI Shadow 6-row box-drawing glyph table for digits '0'..'9' (index 0..9) and ':' (index 10)
static const wchar_t* const ANSI_SHADOW_GLYPHS[11][6] = {
    // 0
    { L" ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â ",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â",
      L" ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â " },
    // 1
    { L" ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“",
      L" ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“",
      L" ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“",
      L" ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â" },
    // 2
    { L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â ",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â",
      L" ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â ",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â" },
    // 3
    { L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â ",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â",
      L" ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â",
      L" ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â " },
    // 4
    { L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â  ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“  ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“",
      L"     ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“",
      L"     ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â" },
    // 5
    { L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â" },
    // 6
    { L" ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â ",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â ",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â ",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â",
      L" ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â " },
    // 7
    { L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“",
      L"    ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â",
      L"   ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â ",
      L"   ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“  ",
      L"   ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â  " },
    // 8
    { L" ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â ",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â",
      L" ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â " },
    // 9
    { L" ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â ",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“",
      L" ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“",
      L" ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â",
      L" ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â " },
    // :
    { L"   ",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â",
      L"ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚ÂÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â",
      L"   " }
};

inline std::wstring BuildAnsiShadowBanner(const std::wstring& timeStr) {
    std::wstring result;
    result.reserve(320);
    for (int row = 0; row < 6; row++) {
        if (row > 0) result += L"\n";
        bool firstGlyph = true;
        for (wchar_t ch : timeStr) {
            int idx = -1;
            if (ch >= L'0' && ch <= L'9') idx = ch - L'0';
            else if (ch == L':') idx = 10;
            if (idx < 0) continue;
            if (!firstGlyph) result += L"\u00A0";
            for (const wchar_t* p = ANSI_SHADOW_GLYPHS[idx][row]; *p; ++p) {
                result += (*p == L' ') ? L'\u00A0' : *p;
            }
            firstGlyph = false;
        }
    }
    return result;
}

// Populate ANSI Shadow TextBlock with two-tone Runs: solid blocks (ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ) use primaryBrush,
// box-drawing shadow strokes (ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‹Å“ ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€¦Ã‚Â¡ ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¢Ãƒâ€šÃ‚Â) use shadowBrush for crisp 3D depth.
inline void SetAnsiShadowRuns(wuxc::TextBlock& tb, const std::wstring& banner,
                              const wuxm::SolidColorBrush& primaryBrush,
                              const wuxm::SolidColorBrush& shadowBrush) {
    auto inlines = tb.Inlines();
    inlines.Clear();
    if (!primaryBrush || !shadowBrush) {
        tb.Text(banner);
        return;
    }

    auto isPrimaryChar = [](wchar_t ch) {
        return ch == L'ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“Ãƒâ€¹Ã¢â‚¬Â ' || ch == L' ' || ch == L'\u00A0' || ch == L'\n';
    };

    size_t i = 0;
    const size_t n = banner.size();
    while (i < n) {
        bool primary = isPrimaryChar(banner[i]);
        size_t start = i;
        while (i < n && isPrimaryChar(banner[i]) == primary) {
            i++;
        }
        wuxd::Run run;
        run.Text(banner.substr(start, i - start));
        run.Foreground(primary ? primaryBrush : shadowBrush);
        inlines.Append(run);
    }
}

// Update single pixel digit dots (7x11 matrix) with dirty-checking
void SetPixelDigitValue(PixelDigitGrid& digitRef, int val) {
    if (val < 0 || val > 9 || digitRef.dots.size() != 77 || !g_brushActiveDot || !g_brushInactiveDot) {
        return;
    }
    if (digitRef.lastVal == val) {
        return; // Value unchanged; skip re-applying brushes to 77 Ellipses
    }
    digitRef.lastVal = val;

    const uint8_t* rows = FONT_7x11[val];
    for (int r = 0; r < 11; r++) {
        uint8_t rowBits = rows[r];
        for (int c = 0; c < 7; c++) {
            bool active = (rowBits & (1 << (6 - c))) != 0;
            int idx = r * 7 + c;
            digitRef.dots[idx].Fill(active ? g_brushActiveDot : g_brushInactiveDot);
        }
    }
}

void UpdateMacOSVectorClock(int displayHour, int minute, int second, bool is12h);
void UpdateMacosGlassClock(int displayHour, int minute, int second, bool is12h);
void UpdateVerticalVectorClock(int displayHour, int minute, bool hourChanged, bool minuteChanged);

// Update Time and Date with dirty-checking cache (eliminates 95%+ redundant DirectWrite passes)
struct NotifItem {
    std::wstring id;
    std::wstring app;
    std::wstring title;
    std::wstring body;
    std::wstring time;
    std::wstring icon;
};

static std::wstring g_notifSignature;

[[clang::no_destroy]] static wuxc::ScrollViewer g_notifScroll{ nullptr };
static double g_savedScrollOffset = 0.0;
static std::vector<std::wstring> g_dismissedNotifIds;
static std::wstring NotifBaseDir();

static std::wstring GetModStorageDir() {
    try {
        PCWSTR p = Wh_GetModStoragePath();
        if (!p || !*p) return {};
        std::wstring s = p;
        if (!s.empty() && s.back() != L'\\' && s.back() != L'/') s += L'\\';
        CreateDirectoryW(s.c_str(), nullptr);
        return s;
    } catch (...) {
        return {};
    }
}

static std::wstring GetDismissedFilePath() {
    std::wstring dir = GetModStorageDir();
    if (dir.empty()) return {};
    return dir + L"ios_dismissed.txt";
}

static void WriteDismissedNotifFile() {
    std::wstring path = GetDismissedFilePath();
    if (path.empty()) return;
    std::wstring content;
    for (auto const& id : g_dismissedNotifIds) content += id + L"\n";
    HANDLE f = CreateFileW(path.c_str(), GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    DWORD written = 0;
    WriteFile(f, content.data(), (DWORD)(content.size() * sizeof(wchar_t)), &written, nullptr);
    CloseHandle(f);
}

static void LoadDismissedNotifFile() {
    std::wstring path = GetDismissedFilePath();
    if (path.empty()) return;
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    DWORD size = GetFileSize(f, nullptr);
    if (size == INVALID_FILE_SIZE || size < 2) { CloseHandle(f); return; }
    std::string bytes(size, '\0');
    DWORD read = 0;
    if (!ReadFile(f, bytes.data(), size, &read, nullptr)) { CloseHandle(f); return; }
    CloseHandle(f);
    size_t start = (read >= 2 && (unsigned char)bytes[0] == 0xFF && (unsigned char)bytes[1] == 0xFE) ? 2 : 0;
    std::wstring data((read - start) / 2, L'\0');
    memcpy(data.data(), bytes.data() + start, data.size() * 2);
    g_dismissedNotifIds.clear();
    size_t pos = 0;
    while (pos < data.size()) {
        size_t e = data.find(L'\n', pos);
        if (e == std::wstring::npos) e = data.size();
        std::wstring id = data.substr(pos, e - pos);
        pos = e + 1;
        while (!id.empty() && (id.back() == L'\r' || id.back() == L' ')) id.pop_back();
        if (id.empty()) continue;
        bool exists = false;
        for (auto const& d : g_dismissedNotifIds) { if (d == id) { exists = true; break; } }
        if (!exists) g_dismissedNotifIds.push_back(id);
    }
}

static void AttachToTree();

static void DismissNotifById(const std::wstring& id) {
    for (auto const& d : g_dismissedNotifIds) {
        if (d == id) return;
    }
    g_dismissedNotifIds.push_back(id);
    WriteDismissedNotifFile();
    g_notifSignature.clear();
    if (g_lockRootGrid && g_activeClockElement) {
        try {
            uint32_t idx = 0;
            if (g_lockRootGrid.Children().IndexOf(g_activeClockElement, idx)) {
                g_lockRootGrid.Children().RemoveAt(idx);
            }
        } catch (...) {}
        g_activeClockElement = nullptr;
        try { AttachToTree(); } catch (...) {}
    }
}

static std::wstring NotifBaseDir() {
    try {
        static std::wstring cached;
        if (!cached.empty()) return cached;
        cached = std::wstring(winrt::Windows::Storage::ApplicationData::Current().TemporaryFolder().Path()) + L"\\";
        return cached;
    } catch (...) {
        return {};
    }
}


static std::wstring ReadNotifFeedFile() {
    std::wstring path = NotifBaseDir() + L"ios_notifs.txt";
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) {
        return L"";
    }
    DWORD sz = GetFileSize(f, nullptr);
    if (sz == INVALID_FILE_SIZE || sz < 2) {
        CloseHandle(f);
        return L"";
    }
    std::string bytes(sz, '\0');
    DWORD read = 0;
    if (!ReadFile(f, bytes.data(), sz, &read, nullptr) || read < 2) {
        CloseHandle(f);
        return L"";
    }
    CloseHandle(f);
    size_t start = 0;
    if (read >= 2 && (unsigned char)bytes[0] == 0xFF && (unsigned char)bytes[1] == 0xFE) {
        start = 2; // UTF-16LE BOM
    }
    size_t wcharCount = (read - start) / 2;
    std::wstring out(wcharCount, L'\0');
    memcpy(out.data(), bytes.data() + start, wcharCount * 2);
    return out;
}

static std::vector<NotifItem> ParseNotifFeed(const std::wstring& data) {
    std::vector<NotifItem> items;
    size_t pos = 0;
    while (pos < data.size() && items.size() < 60) {
        size_t end = data.find(L'\n', pos);
        if (end == std::wstring::npos) end = data.size();
        std::wstring line = data.substr(pos, end - pos);
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        pos = end + 1;
        if (line.empty()) continue;

        std::vector<std::wstring> fields;
        size_t p = 0;
        while (p <= line.size()) {
            size_t t = line.find(L'\t', p);
            if (t == std::wstring::npos) {
                fields.push_back(line.substr(p));
                break;
            }
            fields.push_back(line.substr(p, t - p));
            p = t + 1;
        }
        if (fields.size() < 5) continue;

        NotifItem it;
        it.id = fields[0];
        it.app = fields[1];
        it.title = fields[2];
        it.body = fields[3];
        it.time = fields[4];
        if (fields.size() > 5) it.icon = fields[5];
        while (!it.icon.empty() && (it.icon.back() == L'\r' || it.icon.back() == L' ' || it.icon.back() == L'\t')) {
            it.icon.pop_back();
        }

        std::wstring lower = it.app + L" " + it.title + L" " + it.body;
        for (auto& c : lower) c = (wchar_t)towlower(c);
        if (lower.find(L"startup app notification") != std::wstring::npos) continue;
        if (lower.find(L"add your startup") != std::wstring::npos) continue;

        bool dismissed = false;
        for (auto const& d : g_dismissedNotifIds) {
            if (d == it.id) { dismissed = true; break; }
        }
        if (dismissed) continue;

        items.push_back(std::move(it));
    }
    return items;
}

static void DismissAllNotifs() {
    std::wstring feed = ReadNotifFeedFile();
    auto items = ParseNotifFeed(feed);
    bool added = false;
    for (auto const& it : items) {
        bool exists = false;
        for (auto const& d : g_dismissedNotifIds) { if (d == it.id) { exists = true; break; } }
        if (!exists) { g_dismissedNotifIds.push_back(it.id); added = true; }
    }
    if (!added && items.empty()) {
        // nothing
    }
    WriteDismissedNotifFile();
    g_notifSignature.clear();
    if (g_lockRootGrid && g_activeClockElement) {
        try {
            uint32_t idx = 0;
            if (g_lockRootGrid.Children().IndexOf(g_activeClockElement, idx)) {
                g_lockRootGrid.Children().RemoveAt(idx);
            }
        } catch (...) {}
        g_activeClockElement = nullptr;
        try { AttachToTree(); } catch (...) {}
    }
}


static std::wstring GetNotifSectionLabel(const std::wstring& timeStr) {
    // timeStr format: DD/MM HH:MM
    SYSTEMTIME now;
    GetLocalTime(&now);
    int day = 0, month = 0;
    if (swscanf_s(timeStr.c_str(), L"%d/%d", &day, &month) != 2) {
        return L"Earlier";
    }
    // Build a SYSTEMTIME for the notification date (assume current year, adjust if needed)
    SYSTEMTIME n = {};
    n.wYear = now.wYear;
    n.wMonth = (WORD)month;
    n.wDay = (WORD)day;
    FILETIME nft = {}, nnowft = {};
    // normalize "now" to date only
    SYSTEMTIME today = now;
    today.wHour = 0; today.wMinute = 0; today.wSecond = 0; today.wMilliseconds = 0;
    SystemTimeToFileTime(&today, &nnowft);
    SYSTEMTIME nday = n;
    nday.wHour = 0; nday.wMinute = 0; nday.wSecond = 0; nday.wMilliseconds = 0;
    if (!SystemTimeToFileTime(&nday, &nft)) return L"Earlier";

    ULARGE_INTEGER a{}, b{};
    a.LowPart = nft.dwLowDateTime; a.HighPart = nft.dwHighDateTime;
    b.LowPart = nnowft.dwLowDateTime; b.HighPart = nnowft.dwHighDateTime;
    long long diffDays = 0;
    if (b.QuadPart >= a.QuadPart) diffDays = (long long)((b.QuadPart - a.QuadPart) / 864000000000ULL);
    else diffDays = -(long long)((a.QuadPart - b.QuadPart) / 864000000000ULL);

    if (diffDays == 0) return L"Today";
    if (diffDays == 1) return L"Yesterday";
    if (diffDays > 1 && diffDays < 7) {
        static const wchar_t* days[] = { L"Sunday", L"Monday", L"Tuesday", L"Wednesday", L"Thursday", L"Friday", L"Saturday" };
        FILETIME ft = nft;
        SYSTEMTIME st = {};
        FileTimeToSystemTime(&ft, &st);
        return days[st.wDayOfWeek % 7];
    }
    // older than a week: "14 Dec. 2026"
    static const wchar_t* months[] = { L"Jan.", L"Feb.", L"Mar.", L"Apr.", L"May", L"Jun.", L"Jul.", L"Aug.", L"Sep.", L"Oct.", L"Nov.", L"Dec." };
    int mi = month - 1;
    if (mi < 0 || mi > 11) mi = 0;
    wchar_t buf[64];
    swprintf_s(buf, L"%d %s %d", day, months[mi], (int)n.wYear);
    return buf;
}

static wux::UIElement BuildNotificationElement() {
    wuxc::Grid root;
    root.Name(L"WindhawkNotifRoot");
    root.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    root.VerticalAlignment(wux::VerticalAlignment::Stretch);
    root.Margin(wux::Thickness{ 0.0, 260.0, 0.0, 0.0 });


    wuxc::ScrollViewer scroll;
    scroll.VerticalScrollBarVisibility(wuxc::ScrollBarVisibility::Hidden);
    scroll.HorizontalScrollBarVisibility(wuxc::ScrollBarVisibility::Disabled);
    scroll.VerticalScrollMode(wuxc::ScrollMode::Enabled);
    scroll.HorizontalScrollMode(wuxc::ScrollMode::Disabled);
    scroll.IsVerticalRailEnabled(true);
    scroll.IsScrollInertiaEnabled(true);
    scroll.MaxHeight(365.0);
    scroll.Height(365.0);
    scroll.Width(980.0);
    g_notifScroll = scroll;

    wuxc::StackPanel panel;
    panel.Orientation(wuxc::Orientation::Vertical);
    panel.Spacing(8.0);
    // All visual cards ignore pointer input so the Windows lock screen password
    // / PIN UI remains fully clickable. Only the small X hit targets accept taps.
    panel.IsHitTestVisible(false);

    LoadDismissedNotifFile();
    std::wstring feed = ReadNotifFeedFile();
    g_notifSignature = feed;
    auto items = ParseNotifFeed(feed);

    // Top light reflection: bright near the top edge, fades out quickly.
    auto makeTopSheen = []() {
        wuxm::LinearGradientBrush brush;
        brush.StartPoint(wf::Point{ 0.0, 0.0 });
        brush.EndPoint(wf::Point{ 0.0, 1.0 });
        wuxm::GradientStop gs0; gs0.Color(wu::ColorHelper::FromArgb(52, 255, 255, 255)); gs0.Offset(0.0);
        wuxm::GradientStop gs1; gs1.Color(wu::ColorHelper::FromArgb(10, 255, 255, 255)); gs1.Offset(0.35);
        wuxm::GradientStop gs2; gs2.Color(wu::ColorHelper::FromArgb(0, 255, 255, 255)); gs2.Offset(1.0);
        brush.GradientStops().Append(gs0);
        brush.GradientStops().Append(gs1);
        brush.GradientStops().Append(gs2);
        return brush;
    };

    auto accentColor = []() -> wu::Color {
        std::wstring c = g_notifAccentColor;
        for (auto& ch : c) ch = (wchar_t)towlower(ch);
        if (c == L"red") return wu::ColorHelper::FromArgb(255, 255, 90, 90);
        if (c == L"orange") return wu::ColorHelper::FromArgb(255, 255, 160, 70);
        if (c == L"yellow") return wu::ColorHelper::FromArgb(255, 255, 220, 90);
        if (c == L"green") return wu::ColorHelper::FromArgb(255, 110, 255, 160);
        if (c == L"blue") return wu::ColorHelper::FromArgb(255, 110, 170, 255);
        if (c == L"purple") return wu::ColorHelper::FromArgb(255, 180, 130, 255);
        if (c == L"pink") return wu::ColorHelper::FromArgb(255, 255, 140, 200);
        if (c == L"black") return wu::ColorHelper::FromArgb(255, 40, 40, 40);
        return wu::ColorHelper::FromArgb(255, 255, 255, 255);
    };
    // Card background style (setting: glassStyle).
    auto makeGlassBrush = [&]() {
        std::wstring style = g_notifGlassStyle;
        for (auto& c : style) c = (wchar_t)towlower(c);
        try {
            if (style == L"solid") {
                std::wstring c = g_notifSolidColor;
                for (auto& ch : c) ch = (wchar_t)towlower(ch);
                wu::Color sc = wu::ColorHelper::FromArgb(220, 28, 28, 32); // dark default
                if (c == L"white") sc = wu::ColorHelper::FromArgb(230, 245, 245, 245);
                else if (c == L"red") sc = wu::ColorHelper::FromArgb(220, 180, 50, 50);
                else if (c == L"orange") sc = wu::ColorHelper::FromArgb(220, 210, 120, 40);
                else if (c == L"yellow") sc = wu::ColorHelper::FromArgb(220, 210, 190, 60);
                else if (c == L"green") sc = wu::ColorHelper::FromArgb(220, 50, 140, 80);
                else if (c == L"blue") sc = wu::ColorHelper::FromArgb(220, 50, 100, 180);
                else if (c == L"purple") sc = wu::ColorHelper::FromArgb(220, 110, 70, 170);
                else if (c == L"pink") sc = wu::ColorHelper::FromArgb(220, 200, 90, 150);
                else if (c == L"black") sc = wu::ColorHelper::FromArgb(230, 18, 18, 18);
                return wuxm::Brush(wuxm::SolidColorBrush(sc));
            }
            if (style == L"dark") {
                return wuxm::Brush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(120, 20, 20, 24)));
            }
            if (style == L"clear") {
                return wuxm::Brush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(18, 255, 255, 255)));
            }
            wuxm::AcrylicBrush acrylic;
            acrylic.BackgroundSource(wuxm::AcrylicBackgroundSource::HostBackdrop);
            if (style == L"darkglass") {
                acrylic.TintColor(wu::ColorHelper::FromArgb(255, 20, 20, 24));
                acrylic.TintOpacity(0.35);
                acrylic.TintLuminosityOpacity(winrt::box_value(0.20).as<wf::IReference<double>>());
                acrylic.FallbackColor(wu::ColorHelper::FromArgb(140, 24, 24, 28));
                return wuxm::Brush(acrylic);
            }
            if (style == L"mica") {
                // Best-effort mica-like look on LockApp XAML (Acrylic fallback).
                acrylic.TintColor(wu::ColorHelper::FromArgb(255, 32, 32, 36));
                acrylic.TintOpacity(0.55);
                acrylic.TintLuminosityOpacity(winrt::box_value(0.65).as<wf::IReference<double>>());
                acrylic.FallbackColor(wu::ColorHelper::FromArgb(180, 36, 36, 40));
                return wuxm::Brush(acrylic);
            }
            acrylic.TintColor(wu::ColorHelper::FromArgb(255, 255, 255, 255));
            if (style == L"acrylic") {
                acrylic.TintOpacity(0.15);
                acrylic.TintLuminosityOpacity(winrt::box_value(0.35).as<wf::IReference<double>>());
                acrylic.FallbackColor(wu::ColorHelper::FromArgb(40, 30, 30, 34));
            } else {
                // liquid (default)
                if (!g_notifLiquidBlur) {
                    return wuxm::Brush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb((uint8_t)(18 + (g_notifTintIntensity * 1.2)), 255, 255, 255)));
                }
                double tint = std::clamp(g_notifTintIntensity / 100.0, 0.0, 1.0) * 0.60;
                double blur = std::clamp(g_notifBlurIntensity / 100.0, 0.0, 1.0);
                acrylic.TintColor(wu::ColorHelper::FromArgb(255, 255, 255, 255));
                acrylic.TintOpacity(tint);
                acrylic.TintLuminosityOpacity(winrt::box_value(blur).as<wf::IReference<double>>());
                acrylic.FallbackColor(wu::ColorHelper::FromArgb((uint8_t)(10 + blur * 60), 255, 255, 255));
                return wuxm::Brush(acrylic);
            }
            return wuxm::Brush(acrylic);
        } catch (...) {
            return wuxm::Brush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(20, 255, 255, 255)));
        }
    };


    // Strong drop shadow for notification banners.
    auto makeBottomShadow = []() {
        wuxm::LinearGradientBrush brush;
        brush.StartPoint(wf::Point{ 0.0, 0.0 });
        brush.EndPoint(wf::Point{ 0.0, 1.0 });
        wuxm::GradientStop gs0; gs0.Color(wu::ColorHelper::FromArgb(165, 5, 6, 14)); gs0.Offset(0.0);
        wuxm::GradientStop gs1; gs1.Color(wu::ColorHelper::FromArgb(0, 5, 6, 14)); gs1.Offset(1.0);
        brush.GradientStops().Append(gs0);
        brush.GradientStops().Append(gs1);
        return brush;
    };

    if (items.empty()) {
        wuxc::Grid emptyWrap;
        emptyWrap.Margin(wux::Thickness{ 0.0, 12.0, 0.0, 12.0 });
        wuxc::Border emptyShadow;
        emptyShadow.Height(14.0);
        emptyShadow.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(8.0));
        emptyShadow.VerticalAlignment(wux::VerticalAlignment::Bottom);
        emptyShadow.Margin(wux::Thickness{ 10.0, 0.0, 10.0, -12.0 });
        emptyShadow.Background(makeBottomShadow());
        emptyShadow.IsHitTestVisible(false);
        emptyWrap.Children().Append(emptyShadow);
        wuxc::Border emptyCard;
        auto acEmpty = accentColor();
        emptyCard.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(20.0));
        emptyCard.Background(makeGlassBrush());
        emptyCard.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(175, acEmpty.R, acEmpty.G, acEmpty.B)));
        emptyCard.BorderThickness(wux::Thickness{ 1.5, 1.5, 1.5, 1.5 });
        emptyCard.Padding(wux::Thickness{ 28.0, 14.0, 28.0, 14.0 });
        wuxc::Grid emptyInner;
        wuxc::TextBlock empty;
        empty.Text(winrt::hstring(L"No notifications"));
        empty.FontSize(16.0);
        empty.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
        empty.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
        empty.HorizontalAlignment(wux::HorizontalAlignment::Center);
        emptyInner.Children().Append(empty);
        emptyCard.Child(emptyInner);
        emptyWrap.Children().Append(emptyCard);
        panel.Children().Append(emptyWrap);
    }

    wuxc::StackPanel xStack;
    xStack.Orientation(wuxc::Orientation::Vertical);
    xStack.Spacing(8.0);

    std::wstring lastSection;
    for (auto const& item : items) {
        std::wstring section = GetNotifSectionLabel(item.time);
        if (section != lastSection) {
            wuxc::TextBlock hdr;
            hdr.Text(winrt::hstring(section));
            hdr.FontSize(15.0);
            hdr.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
            hdr.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(245, 255, 255, 255)));
            hdr.Margin(wux::Thickness{ 8.0, 4.0, 0.0, 0.0 });
            hdr.Height(24.0);
            panel.Children().Append(hdr);

            wuxc::Grid hdrSpacer;
            hdrSpacer.Height(24.0);
            hdrSpacer.Margin(wux::Thickness{ 0.0, 4.0, 0.0, 0.0 });
            xStack.Children().Append(hdrSpacer);
            lastSection = section;
        }
        // Soft shadow under the card.
        wuxc::Grid cardShadow;
        cardShadow.Margin(wux::Thickness{ 0.0, 2.0, 0.0, 8.0 });
        wuxc::Border dropShadow;
        dropShadow.Height(18.0);
        dropShadow.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(10.0));
        dropShadow.VerticalAlignment(wux::VerticalAlignment::Bottom);
        dropShadow.Margin(wux::Thickness{ 10.0, 0.0, 10.0, -12.0 });
        dropShadow.Background(makeBottomShadow());
        dropShadow.IsHitTestVisible(false);
        cardShadow.Children().Append(dropShadow);

        // Clean transparent blurred banner with white outline.
        wuxc::Border card;
        card.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(20.0));
        auto ac = accentColor();
        uint8_t borderA = (uint8_t)std::clamp((int)(g_notifBorderStrength * 2.55), 0, 255);
        card.Background(makeGlassBrush());
        card.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(borderA, ac.R, ac.G, ac.B)));
        card.BorderThickness(wux::Thickness{ 1.2, 1.2, 1.2, 1.2 });
        card.Padding(wux::Thickness{ 16.0, 12.0, 16.0, 12.0 });
        card.Height(132.0);

        wuxc::Grid cardInner;

        wuxc::Grid grid;
        wuxc::ColumnDefinition c0; c0.Width(wux::GridLengthHelper::FromPixels(56));
        wuxc::ColumnDefinition c1; c1.Width(wux::GridLengthHelper::FromValueAndType(1, wux::GridUnitType::Star));
        grid.ColumnDefinitions().Append(c0);
        grid.ColumnDefinitions().Append(c1);

        wuxc::Border iconWrap;
        iconWrap.Width(48.0);
        iconWrap.Height(48.0);
        iconWrap.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(12.0));
        iconWrap.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(255, 118, 118, 128)));
        iconWrap.VerticalAlignment(wux::VerticalAlignment::Top);
        iconWrap.Margin(wux::Thickness{ 0.0, 2.0, 0.0, 0.0 });
        iconWrap.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(70, 255, 255, 255)));
        iconWrap.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });

        bool iconSet = false;
        if (!item.icon.empty()) {
            try {
                std::wstring uriStr = L"ms-appdata:///temp/" + item.icon;
                wuxmi::BitmapImage bmp;
                bmp.UriSource(wf::Uri(winrt::hstring(uriStr)));
                wuxc::Image img;
                img.Source(bmp);
                img.Width(48.0);
                img.Height(48.0);
                img.Stretch(wuxm::Stretch::UniformToFill);
                iconWrap.Child(img);
                iconSet = true;
            } catch (...) {
                iconSet = false;
            }
        }
        if (!iconSet) {
            wuxc::TextBlock initial;
            std::wstring letter = item.app.empty() ? L"?" : item.app.substr(0, 1);
            initial.Text(winrt::hstring(letter));
            initial.FontSize(20.0);
            initial.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
            initial.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
            initial.HorizontalAlignment(wux::HorizontalAlignment::Center);
            initial.VerticalAlignment(wux::VerticalAlignment::Center);
            iconWrap.Child(initial);
        }
        wuxc::Grid::SetColumn(iconWrap, 0);
        grid.Children().Append(iconWrap);

        wuxc::StackPanel text;
        text.Orientation(wuxc::Orientation::Vertical);
        text.Margin(wux::Thickness{ 12.0, 0.0, 0.0, 0.0 });
        text.Spacing(2.0);

        wuxc::Grid topRow;
        wuxc::ColumnDefinition t0; t0.Width(wux::GridLengthHelper::FromValueAndType(1, wux::GridUnitType::Star));
        wuxc::ColumnDefinition t1; t1.Width(wux::GridLengthHelper::Auto());
        wuxc::ColumnDefinition t2; t2.Width(wux::GridLengthHelper::Auto());
        topRow.ColumnDefinitions().Append(t0);
        topRow.ColumnDefinitions().Append(t1);
        topRow.ColumnDefinitions().Append(t2);

        wuxc::TextBlock appTb;
        appTb.Text(winrt::hstring(item.app));
        appTb.FontSize(13.0);
        appTb.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
        appTb.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
        wuxc::Grid::SetColumn(appTb, 0);
        topRow.Children().Append(appTb);

        std::wstring clockOnly = item.time;
        size_t sp = item.time.find(L' ');
        if (sp != std::wstring::npos && sp + 1 < item.time.size()) clockOnly = item.time.substr(sp + 1);
        wuxc::TextBlock timeTb;
        timeTb.Text(winrt::hstring(clockOnly));
        timeTb.FontSize(12.0);
        timeTb.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(235, 245, 245, 250)));
        timeTb.HorizontalAlignment(wux::HorizontalAlignment::Right);
        timeTb.Margin(wux::Thickness{ 0.0, 0.0, 38.0, 0.0 });
        wuxc::Grid::SetColumn(timeTb, 1);
        topRow.Children().Append(timeTb);

        // X hit targets are in the separate xStack overlay below.
        text.Children().Append(topRow);

        if (!item.title.empty()) {
            wuxc::TextBlock titleTb;
            titleTb.Text(winrt::hstring(item.title));
            titleTb.FontSize(15.0);
            titleTb.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
            titleTb.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
            titleTb.TextWrapping(wux::TextWrapping::NoWrap);
            text.Children().Append(titleTb);
        }
        if (!item.body.empty()) {
            wuxc::TextBlock bodyTb;
            bodyTb.Text(winrt::hstring(item.body));
            bodyTb.FontSize(13.0);
            bodyTb.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(235, 248, 248, 252)));
            bodyTb.TextWrapping(wux::TextWrapping::Wrap);
            bodyTb.MaxLines(1);
            text.Children().Append(bodyTb);
        }

        wuxc::Grid::SetColumn(text, 1);
        grid.Children().Append(text);
        cardInner.Children().Append(grid);

        card.Child(cardInner);
        cardShadow.Children().Append(card);
        panel.Children().Append(cardShadow);

        // Separate hit target for X (only this small badge accepts input, so
        // the lock screen password / PIN area stays fully responsive).
        wuxc::Grid xRow;
        xRow.Height(132.0);
        xRow.Margin(wux::Thickness{ 0.0, 2.0, 0.0, 8.0 });
        wuxc::Border closeBtn;
        closeBtn.Width(24.0);
        closeBtn.Height(24.0);
        closeBtn.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(12.0));
        try {
            wuxm::AcrylicBrush ab;
            ab.BackgroundSource(wuxm::AcrylicBackgroundSource::HostBackdrop);
            ab.TintColor(wu::ColorHelper::FromArgb(255, 255, 255, 255));
            ab.TintOpacity(0.0);
            ab.TintLuminosityOpacity(winrt::box_value(0.18).as<wf::IReference<double>>());
            ab.FallbackColor(wu::ColorHelper::FromArgb(40, 255, 255, 255));
            closeBtn.Background(ab);
        } catch (...) {
            closeBtn.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(40, 255, 255, 255)));
        }
        closeBtn.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(160, 255, 255, 255)));
        closeBtn.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
        closeBtn.HorizontalAlignment(wux::HorizontalAlignment::Right);
        closeBtn.VerticalAlignment(wux::VerticalAlignment::Top);
        // Beside the clock/time (top-right header area)
        closeBtn.Margin(wux::Thickness{ 0.0, 8.0, 12.0, 0.0 });
        wuxc::TextBlock closeX;
        closeX.Text(winrt::hstring(L"\u2715"));
        closeX.HorizontalAlignment(wux::HorizontalAlignment::Center);
        closeX.VerticalAlignment(wux::VerticalAlignment::Center);
        closeBtn.Child(closeX);
        std::wstring dismissId = item.id;
        closeBtn.Tapped(wuxi::TappedEventHandler([dismissId](winrt::Windows::Foundation::IInspectable const&,
                                                            wuxi::TappedRoutedEventArgs const& e) {
            try { e.Handled(true); } catch (...) {}
            DismissNotifById(dismissId);
        }));
        closeBtn.PointerPressed(wuxi::PointerEventHandler([](winrt::Windows::Foundation::IInspectable const&,
                                                             wuxi::PointerRoutedEventArgs const& e) {
            try { e.Handled(true); } catch (...) {}
        }));
        xRow.Children().Append(closeBtn);

        xStack.Children().Append(xRow);
    }

    wuxc::Grid scrollContent;
    scrollContent.Children().Append(panel);
    scrollContent.Children().Append(xStack);
    scroll.Content(scrollContent);
    try {
        double off = g_savedScrollOffset;
        if (off > 0) scroll.ChangeView(nullptr, winrt::box_value(off).as<wf::IReference<double>>(), nullptr);
    } catch (...) {}

    // Glass scroll line
    wuxc::Grid scrollTrack;
    scrollTrack.Width(6.0);
    scrollTrack.Margin(wux::Thickness{ 4.0, 10.0, 4.0, 10.0 });
    scrollTrack.HorizontalAlignment(wux::HorizontalAlignment::Center);
    scrollTrack.VerticalAlignment(wux::VerticalAlignment::Stretch);
    wuxc::Border trackBg;
    trackBg.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(3.0));
    trackBg.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(28, 255, 255, 255)));
    trackBg.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(55, 255, 255, 255)));
    trackBg.BorderThickness(wux::Thickness{ 0.5, 0.5, 0.5, 0.5 });
    trackBg.IsHitTestVisible(false);
    scrollTrack.Children().Append(trackBg);
    wuxc::Border thumb;
    thumb.Width(6.0);
    thumb.MinHeight(28.0);
    thumb.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(3.0));
    thumb.VerticalAlignment(wux::VerticalAlignment::Top);
    thumb.HorizontalAlignment(wux::HorizontalAlignment::Center);
    thumb.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(120, 255, 255, 255)));
    thumb.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(180, 255, 255, 255)));
    thumb.BorderThickness(wux::Thickness{ 0.8, 0.8, 0.8, 0.8 });
    thumb.IsHitTestVisible(false);
    scrollTrack.Children().Append(thumb);
    // iPhone-like fade + scale + glass scroll thumb.
    auto applyScrollFade = [weakScroll = winrt::make_weak(scroll),
                            weakPanel = winrt::make_weak(panel),
                            weakXStack = winrt::make_weak(xStack),
                            weakThumb = winrt::make_weak(thumb),
                            weakTrack = winrt::make_weak(scrollTrack)]() {
        try {
            auto scroll = weakScroll.get();
            auto panel = weakPanel.get();
            auto xStack = weakXStack.get();
            auto thumb = weakThumb.get();
            auto scrollTrack = weakTrack.get();
            if (!scroll || !panel || !xStack || !thumb || !scrollTrack) return;
            double viewH = scroll.ActualHeight();
            if (viewH <= 0) viewH = scroll.Height();
            auto fadeFor = [&](wuxc::StackPanel const& sp) {
                uint32_t n = sp.Children().Size();
                for (uint32_t i = 0; i < n; i++) {
                    auto child = sp.Children().GetAt(i).try_as<wux::FrameworkElement>();
                    if (!child) continue;
                    double h = child.ActualHeight();
                    if (h <= 0) h = 113.0;
                    auto pt = child.TransformToVisual(scroll).TransformPoint(wf::Point{ 0, 0 });
                    double top = pt.Y;
                    double bottom = top + h;
                    double fade = 80.0;
                    double opacity = 1.0;
                    if (top < 0) {
                        opacity = (bottom <= 0) ? 0.0 : std::clamp(bottom / fade, 0.10, 1.0);
                    } else if (bottom > viewH) {
                        opacity = (top >= viewH) ? 0.0 : std::clamp((viewH - top) / fade, 0.10, 1.0);
                    } else {
                        double topDist = top;
                        double botDist = viewH - bottom;
                        double edge = 22.0;
                        if (topDist < edge) opacity = std::min(opacity, 0.72 + 0.28 * (topDist / edge));
                        if (botDist < edge) opacity = std::min(opacity, 0.72 + 0.28 * (botDist / edge));
                    }
                    child.Opacity(opacity);
                    // subtle scale for iPhone feel
                    double scale = 0.96 + 0.04 * opacity;
                    wuxm::ScaleTransform st;
                    st.ScaleX(scale);
                    st.ScaleY(scale);
                    st.CenterX(child.ActualWidth() > 0 ? child.ActualWidth() / 2.0 : 490.0);
                    st.CenterY(h / 2.0);
                    child.RenderTransform(st);
                }
            };
            fadeFor(panel);
            fadeFor(xStack);

            // Update glass thumb
            double extent = scroll.ExtentHeight();
            double viewport = scroll.ViewportHeight();
            if (viewport <= 0) viewport = viewH;
            double trackH = scrollTrack.ActualHeight();
            if (trackH <= 0) trackH = viewH - 20.0;
            if (extent > viewport && trackH > 0) {
                double ratio = viewport / extent;
                double thumbH = std::max(28.0, trackH * ratio);
                thumb.Height(thumbH);
                double maxOffset = extent - viewport;
                double offset = scroll.VerticalOffset();
                double t = (maxOffset > 0) ? (offset / maxOffset) : 0.0;
                double maxTop = trackH - thumbH;
                thumb.Margin(wux::Thickness{ 0, maxTop * t, 0, 0 });
                thumb.Opacity(1.0);
            } else {
                thumb.Height(trackH > 0 ? trackH : 28.0);
                thumb.Margin(wux::Thickness{ 0, 0, 0, 0 });
                thumb.Opacity(0.35);
            }
        } catch (...) {}
    };
    applyScrollFade();
    scroll.ViewChanged([applyScrollFade](winrt::Windows::Foundation::IInspectable const&,
                                         wuxc::ScrollViewerViewChangedEventArgs const&) {
        applyScrollFade();
    });
    scroll.LayoutUpdated([applyScrollFade](winrt::Windows::Foundation::IInspectable const&,
                                           winrt::Windows::Foundation::IInspectable const&) {
        applyScrollFade();
    });

    wuxc::RowDefinition rr0; rr0.Height(wux::GridLengthHelper::FromValueAndType(1, wux::GridUnitType::Star));
    wuxc::RowDefinition rr1; rr1.Height(wux::GridLengthHelper::Auto());
    root.RowDefinitions().Append(rr0);
    root.RowDefinitions().Append(rr1);

    wuxc::Grid contentRow;
    contentRow.HorizontalAlignment(wux::HorizontalAlignment::Center);
    wuxc::ColumnDefinition sc0; sc0.Width(wux::GridLengthHelper::FromPixels(980));
    wuxc::ColumnDefinition sc1; sc1.Width(wux::GridLengthHelper::Auto());
    contentRow.ColumnDefinitions().Append(sc0);
    contentRow.ColumnDefinitions().Append(sc1);
    wuxc::Grid::SetColumn(scroll, 0);
    contentRow.Children().Append(scroll);
    wuxc::StackPanel rightCol;
    rightCol.Orientation(wuxc::Orientation::Vertical);
    rightCol.Spacing(10.0);
    rightCol.VerticalAlignment(wux::VerticalAlignment::Top);
    rightCol.Margin(wux::Thickness{ 6.0, 8.0, 0.0, 0.0 });

    wuxc::Border clearAllBtn;
    clearAllBtn.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(10.0));
    clearAllBtn.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(35, 255, 255, 255)));
    clearAllBtn.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(140, 255, 255, 255)));
    clearAllBtn.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
    clearAllBtn.Padding(wux::Thickness{ 10.0, 6.0, 10.0, 6.0 });
    wuxc::StackPanel clearRow;
    clearRow.Orientation(wuxc::Orientation::Horizontal);
    clearRow.Spacing(6.0);
    wuxc::TextBlock trashIcon;
    trashIcon.Text(winrt::hstring(L"\uE74D"));
    trashIcon.FontFamily(wuxm::FontFamily(L"Segoe MDL2 Assets"));
    trashIcon.FontSize(13.0);
    trashIcon.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
    trashIcon.VerticalAlignment(wux::VerticalAlignment::Center);
    wuxc::TextBlock clearText;
    clearText.Text(winrt::hstring(L"Clear all"));
    clearText.FontSize(14.0);
    clearText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
    clearText.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
    clearText.VerticalAlignment(wux::VerticalAlignment::Center);
    clearRow.Children().Append(trashIcon);
    clearRow.Children().Append(clearText);
    clearAllBtn.Child(clearRow);
    clearAllBtn.Tapped(wuxi::TappedEventHandler([](winrt::Windows::Foundation::IInspectable const&,
                                                   wuxi::TappedRoutedEventArgs const& e) {
        try { e.Handled(true); } catch (...) {}
        try { DismissAllNotifs(); } catch (...) {}
    }));
    clearAllBtn.PointerPressed(wuxi::PointerEventHandler([](winrt::Windows::Foundation::IInspectable const&,
                                                            wuxi::PointerRoutedEventArgs const& e) {
        try { e.Handled(true); } catch (...) {}
    }));
    rightCol.Children().Append(clearAllBtn);

    scrollTrack.Margin(wux::Thickness{ 6.0, 0.0, 0.0, 10.0 });
    scrollTrack.Height(300.0);
    rightCol.Children().Append(scrollTrack);

    wuxc::Grid::SetColumn(rightCol, 1);
    contentRow.Children().Append(rightCol);

    contentRow.VerticalAlignment(wux::VerticalAlignment::Top);
    wuxc::Grid::SetRow(contentRow, 0);
    root.Children().Append(contentRow);
    return root;
}
static void RefreshNotificationsIfChanged() {
    std::wstring feed = ReadNotifFeedFile();
    if (feed == g_notifSignature) {
        return;
    }
    g_notifSignature = feed;
    if (!g_lockRootGrid || !g_activeClockElement) {
        return;
    }
    // Preserve scroll position across rebuild.
    try { if (g_notifScroll) g_savedScrollOffset = g_notifScroll.VerticalOffset(); } catch (...) {}
    // Rebuild immediately.
    try {
        uint32_t index = 0;
        if (g_lockRootGrid.Children().IndexOf(g_activeClockElement, index)) {
            g_lockRootGrid.Children().RemoveAt(index);
        }
    } catch (...) {}
    g_activeClockElement = nullptr;
    try { AttachToTree(); } catch (...) {}
}

void UpdateTimeAndDate() {
    RefreshNotificationsIfChanged();
    return;
// Factory function for selected clock style
wux::UIElement BuildClockElement() {
    return BuildNotificationElement();
}

// ---------------------------------------------------------------------------
// UI thread discovery and synchronous dispatch
// ---------------------------------------------------------------------------

std::atomic<HWND> g_coreWindow{ nullptr };
std::atomic<HHOOK> g_getMessageHook{ nullptr };
std::atomic<bool> g_settingsDirty{ false };
HANDLE g_stopEvent = nullptr;
HANDLE g_workerThread = nullptr;

// ---------------------------------------------------------------------------
// Power management and display state tracking
// ---------------------------------------------------------------------------

#ifndef DEVICE_NOTIFY_CALLBACK
#define DEVICE_NOTIFY_CALLBACK 2
#endif

#ifndef PBT_APMSUSPEND
#define PBT_APMSUSPEND 0x0004
#endif

#ifndef PBT_APMRESUMEAUTOMATIC
#define PBT_APMRESUMEAUTOMATIC 0x0012
#endif

#ifndef PBT_APMRESUMESUSPEND
#define PBT_APMRESUMESUSPEND 0x0007
#endif

#ifndef PBT_POWERSETTINGCHANGE
#define PBT_POWERSETTINGCHANGE 0x8013
#endif

typedef ULONG(CALLBACK* DEVICE_NOTIFY_CALLBACK_ROUTINE)(PVOID Context,
                                                        ULONG Type,
                                                        PVOID Setting);

typedef struct _DEVICE_NOTIFY_SUBSCRIBE_PARAMETERS {
    DEVICE_NOTIFY_CALLBACK_ROUTINE Callback;
    PVOID Context;
} DEVICE_NOTIFY_SUBSCRIBE_PARAMETERS, *PDEVICE_NOTIFY_SUBSCRIBE_PARAMETERS;

// GUID_CONSOLE_DISPLAY_STATE {6FE69556-704A-47A0-8F24-C28D936FDA47}
static constexpr GUID GUID_CONSOLE_DISPLAY_STATE_LOCAL = {
    0x6fe69556,
    0x704a,
    0x47a0,
    {0x8f, 0x24, 0xc2, 0x8d, 0x93, 0x6f, 0xda, 0x47}};

static constexpr ULONGLONG kWakeGracePeriodMs = 1500;

std::atomic<bool> g_isDisplayOn{true};
std::atomic<bool> g_isSystemAwake{true};
std::atomic<ULONGLONG> g_resumeTimeMs{0};
HPOWERNOTIFY g_hDisplayNotify = nullptr;
HPOWERNOTIFY g_hSuspendResumeNotify = nullptr;

ULONG CALLBACK SuspendResumeCallback(PVOID /*context*/,
                                     ULONG type,
                                     PVOID /*setting*/) {
    if (type == PBT_APMSUSPEND) {
        Wh_Log(L"Power notification: System suspending (PBT_APMSUSPEND).");
        g_isSystemAwake.store(false);
    } else if (type == PBT_APMRESUMEAUTOMATIC || type == PBT_APMRESUMESUSPEND) {
        Wh_Log(L"Power notification: System resumed (type=0x%x).", type);
        g_isSystemAwake.store(true);
        g_resumeTimeMs.store(GetTickCount64());
        g_settingsDirty.store(true);
    }
    return 0;
}

ULONG CALLBACK DisplaySettingCallback(PVOID /*context*/,
                                      ULONG type,
                                      PVOID setting) {
    if (type == PBT_POWERSETTINGCHANGE && setting) {
        auto* pbs = reinterpret_cast<const POWERBROADCAST_SETTING*>(setting);
        if (pbs->DataLength >= sizeof(DWORD)) {
            DWORD state = *reinterpret_cast<const DWORD*>(pbs->Data);
            if (state == 0) {
                Wh_Log(L"Display notification: Console display is OFF.");
                g_isDisplayOn.store(false);
            } else if (state == 1) {
                bool wasOff = !g_isDisplayOn.exchange(true);
                Wh_Log(L"Display notification: Console display is ON (wasOff=%d).", wasOff);
                if (wasOff) {
                    g_resumeTimeMs.store(GetTickCount64());
                    g_settingsDirty.store(true);
                }
            } else {
                // state == 2 is DISPLAY_DIMMED (pre-sleep): do not trigger a UI rebuild
                Wh_Log(L"Display notification: Console display is DIMMED (state=%u).", state);
            }
        }
    }
    return 0;
}

UINT g_runOnUiThreadMessage = 0;

using RunOnUiThreadProc = void(WINAPI*)(PVOID);

struct RunOnUiThreadParam {
    RunOnUiThreadProc proc;
    PVOID param;
    bool ran;
};

// WH_CALLWNDPROC hook used by RunOnUiThread(). It runs on the target UI thread
// before the window procedure sees the message.
LRESULT CALLBACK RunOnUiThreadHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const CWPSTRUCT* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (cwp && cwp->message == g_runOnUiThreadMessage) {
            auto* p = reinterpret_cast<RunOnUiThreadParam*>(cwp->lParam);
            if (p && p->proc) {
                try {
                    p->proc(p->param);
                    p->ran = true;
                } catch (winrt::hresult_error const& e) {
                    Wh_Log(L"UI task failed: %s", e.message().c_str());
                } catch (...) {
                    Wh_Log(L"UI task failed with an unknown error.");
                }
            }
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

// Runs proc on the thread that owns hWnd and returns only after it has
// finished. Mixing this with queued dispatcher callbacks is not allowed: the
// synchronous path is the only way to guarantee that no mod code is left
// behind when the DLL is unloaded.
bool RunOnUiThread(HWND hWnd, RunOnUiThreadProc proc, PVOID param) {
    if (!hWnd || !proc) {
        return false;
    }

    DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (!threadId) {
        return false;
    }

    if (threadId == GetCurrentThreadId()) {
        proc(param);
        return true;
    }

    static std::mutex s_runMutex;
    std::lock_guard<std::mutex> lock(s_runMutex);

    if (!g_runOnUiThreadMessage) {
        return false;
    }

    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunOnUiThreadHookProc, nullptr, threadId);
    if (!hook) {
        Wh_Log(L"SetWindowsHookEx(WH_CALLWNDPROC) failed: %u", GetLastError());
        return false;
    }

    RunOnUiThreadParam p{ proc, param, false };
    SendMessageW(hWnd, g_runOnUiThreadMessage, 0, reinterpret_cast<LPARAM>(&p));
    UnhookWindowsHookEx(hook);
    return p.ran;
}

// ---------------------------------------------------------------------------
// Visual tree helpers
// ---------------------------------------------------------------------------

bool IsClockAttached() {
    if (!g_activeClockElement) {
        return false;
    }
    try {
        return wuxm::VisualTreeHelper::GetParent(g_activeClockElement) != nullptr;
    } catch (...) {
        return false;
    }
}

// Restores the local Visibility value that existed before this mod hid an
// element. ClearValue() is used when the element had no local value, which
// keeps Windows' own bindings and visual states intact.
void RestoreTrackedElements(std::optional<std::vector<TrackedElement>>& trackedOpt) {
    if (!trackedOpt) {
        return;
    }
    auto prop = wux::UIElement::VisibilityProperty();
    for (auto& trackedElement : *trackedOpt) {
        if (!trackedElement.element) {
            continue;
        }
        try {
            if (trackedElement.hadLocalValue) {
                trackedElement.element.SetValue(prop, trackedElement.originalValue);
            } else {
                trackedElement.element.ClearValue(prop);
            }
        } catch (...) {
            // If restoring the saved value fails, at least remove our local
            // value so Windows can re-evaluate its own bindings and states.
            try {
                trackedElement.element.ClearValue(prop);
            } catch (...) {}
        }
    }
    trackedOpt.reset();
}

// Keeps the tracking list in sync with the current tree and hides only the
// elements that are actually supposed to be hidden.
void SyncTrackedElements(std::optional<std::vector<TrackedElement>>& trackedOpt,
                         std::vector<wux::FrameworkElement> const& found,
                         bool shouldHide) {
    if (trackedOpt) {
        auto& tracked = *trackedOpt;
        tracked.erase(
            std::remove_if(tracked.begin(), tracked.end(),
                           [&found](TrackedElement const& trackedElement) {
                               if (!trackedElement.element) {
                                   return true;
                               }
                               return std::none_of(
                                   found.begin(), found.end(),
                                   [&trackedElement](wux::FrameworkElement const& element) {
                                       return element == trackedElement.element;
                                   });
                           }),
            tracked.end());
    }

    if (!shouldHide) {
        RestoreTrackedElements(trackedOpt);
        return;
    }

    if (!trackedOpt) {
        trackedOpt.emplace();
    }
    auto& tracked = *trackedOpt;

    auto prop = wux::UIElement::VisibilityProperty();
    for (auto const& element : found) {
        if (!element) {
            continue;
        }

        bool alreadyTracked = std::any_of(
            tracked.begin(), tracked.end(),
            [&element](TrackedElement const& trackedElement) {
                return trackedElement.element == element;
            });
        if (alreadyTracked) {
            continue;
        }

        TrackedElement trackedElement;
        trackedElement.element = element;
        try {
            auto localValue = element.ReadLocalValue(prop);
            trackedElement.hadLocalValue =
                !(localValue == wux::DependencyProperty::UnsetValue());
            if (trackedElement.hadLocalValue) {
                trackedElement.originalValue = localValue;
            }
        } catch (...) {
            trackedElement.hadLocalValue = false;
        }

        tracked.push_back(trackedElement);
        try {
            element.Visibility(wux::Visibility::Collapsed);
        } catch (...) {}
    }

    // Re-assert the value on every scan. Local values normally win over visual
    // states, but re-applying is cheap and keeps the element hidden if Windows
    // replaces the tree or resets the property.
    for (auto& trackedElement : tracked) {
        try {
            trackedElement.element.Visibility(wux::Visibility::Collapsed);
        } catch (...) {}
    }

    if (tracked.empty()) {
        trackedOpt.reset();
    }
}

// ---------------------------------------------------------------------------
// Clock element management
// ---------------------------------------------------------------------------

void RemoveActiveClockElement() {
    if (!g_activeClockElement) {
        return;
    }
    if (g_lockRootGrid) {
        uint32_t index = 0;
        try {
            if (g_lockRootGrid.Children().IndexOf(g_activeClockElement, index)) {
                g_lockRootGrid.Children().RemoveAt(index);
            }
        } catch (...) {}
    }
    g_activeClockElement = nullptr;
}

// Releases every strong XAML reference. Must run on the lock screen UI thread.
void ResetClockElementReferences() {
    g_notifScroll = nullptr;
}

void RestoreDefaultElements() {
    (void)0;
}

struct ScanResult {
    wuxc::Grid root{ nullptr };
    bool hasLockRoot = false;
    bool hasMainPage = false;
    std::vector<wux::FrameworkElement> clockElements;
    std::vector<wux::FrameworkElement> widgetElements;
};

void ScanNode(wux::DependencyObject const& node, ScanResult& result, int depth) {
    if (!node || depth > 96) {
        return;
    }

    // Our own clock contains hundreds of Ellipses in the pixel style. There is
    // nothing to find inside it, so skip the whole subtree.
    if (g_activeClockElement && node == g_activeClockElement) {
        return;
    }

    if (auto element = node.try_as<wux::FrameworkElement>()) {
        auto name = element.Name();

        if (name == L"LockRootGrid") {
            if (!result.hasLockRoot) {
                if (auto grid = element.try_as<wuxc::Grid>()) {
                    result.root = grid;
                    result.hasLockRoot = true;
                }
            }
        } else if (name == L"MainPageContainer") {
            if (!result.hasMainPage) {
                if (auto grid = element.try_as<wuxc::Grid>()) {
                    if (!result.hasLockRoot) {
                        result.root = grid;
                    }
                    result.hasMainPage = true;
                }
            }
        } else if (name == L"TimeAndDatePanel" || name == L"Time" || name == L"Date") {
            result.clockElements.push_back(element);
        } else if (name == L"AdaptiveCardDetailContainer" ||
                   name == L"DetailTextPanel" || name == L"LockWidgetCanvas") {
            result.widgetElements.push_back(element);
        }
    }

    int childCount = 0;
    try {
        childCount = wuxm::VisualTreeHelper::GetChildrenCount(node);
    } catch (...) {
        return;
    }
    for (int i = 0; i < childCount; i++) {
        try {
            ScanNode(wuxm::VisualTreeHelper::GetChild(node, i), result, depth + 1);
        } catch (...) {}
    }
}

// Finds the lock screen root and the stock clock/widget elements, then injects
// or refreshes the selected clock. Must run on the lock screen UI thread.
void AttachToTree() {
    if (!g_isSystemAwake.load() || !g_isDisplayOn.load()) {
        return;
    }

    wux::Window currentWindow{nullptr};
    try {
        currentWindow = wux::Window::Current();
        if (!currentWindow || !currentWindow.Visible()) {
            return;
        }
    } catch (...) {
        return;
    }

    wux::UIElement content{nullptr};
    try {
        content = currentWindow.Content();
    } catch (...) {
        return;
    }
    if (!content) {
        return;
    }

    ScanResult scan;
    ScanNode(content, scan, 0);
    if (!scan.root) {
        // The tree is still being built; the next tick will retry.
        return;
    }

    bool sameRoot = (g_lockRootGrid == scan.root);
    if (!sameRoot) {
        RemoveActiveClockElement();
        ResetClockElementReferences();
        g_lockRootGrid = scan.root;
        g_timeCache.Invalidate();
        Wh_Log(L"Attached to the lock screen visual tree.");
    }


    if (!g_activeClockElement || !IsClockAttached()) {
        RemoveActiveClockElement();
        ResetClockElementReferences();
        g_timeCache.Invalidate();

        try {
            g_activeClockElement = BuildClockElement();
            if (g_activeClockElement) {
                g_lockRootGrid.Children().Append(g_activeClockElement);
                Wh_Log(L"Clock injected: style=%s, seconds=%d",
                       g_settings.clockStyle.c_str(), g_settings.showSeconds);
            }
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"Failed to inject clock: %s", e.message().c_str());
            g_activeClockElement = nullptr;
        } catch (...) {
            Wh_Log(L"Failed to inject clock: unknown error.");
            g_activeClockElement = nullptr;
        }
    }

    UpdateTimeAndDate();
}

// Reloads settings and rebuilds the clock on the UI thread.
void WINAPI RebuildOnUiThread(PVOID) {
    g_settingsDirty = false;
    LoadSettings();
    RestoreDefaultElements();
    RemoveActiveClockElement();
    ResetClockElementReferences();
    g_timeCache.Invalidate();
    g_lockRootGrid = nullptr;
    AttachToTree();
    Wh_Log(L"Settings applied on the lock screen UI thread.");
}

// ---------------------------------------------------------------------------
// Periodic UI work
// ---------------------------------------------------------------------------

ULONGLONG g_lastUiTick = 0;
ULONGLONG g_lastFullScan = 0;

void OnUiThreadTick() {
    if (!g_isSystemAwake.load() || !g_isDisplayOn.load()) {
        return;
    }

    ULONGLONG now = GetTickCount64();
    ULONGLONG resumeTime = g_resumeTimeMs.load();
    if (resumeTime != 0 && (now < resumeTime || (now - resumeTime) < kWakeGracePeriodMs)) {
        return;
    }

    int intervalMs = 500;
    if ((now - g_lastUiTick) < static_cast<ULONGLONG>(intervalMs)) {
        return;
    }

    HWND coreWnd = g_coreWindow.load();
    if (!coreWnd || !IsWindow(coreWnd) || !IsWindowVisible(coreWnd)) {
        return;
    }

    try {
        auto currentWindow = wux::Window::Current();
        if (!currentWindow || !currentWindow.Visible()) {
            return;
        }
    } catch (...) {
        return;
    }

    g_lastUiTick = now;

    if (g_settingsDirty.exchange(false)) {
        try {
            RebuildOnUiThread(nullptr);
        } catch (...) {
            g_settingsDirty = true;
            throw;
        }
        return;
    }

    bool hasClockStyle = (g_settings.clockStyle != L"defaultOnly");
    bool needScan = (!g_lockRootGrid || (hasClockStyle && !g_activeClockElement) ||
                     (now - g_lastFullScan) >= 3000);
    if (needScan) {
        g_lastFullScan = now;
        AttachToTree();
    } else {
        RefreshNotificationsIfChanged();
    }
}

LRESULT CALLBACK GetMessageHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        try {
            OnUiThreadTick();
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"UI tick failed: %s", e.message().c_str());
        } catch (...) {
            Wh_Log(L"UI tick failed with an unknown error.");
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Teardown and worker thread
// ---------------------------------------------------------------------------

void WINAPI TeardownOnUiThread(PVOID) {
    // Unhook from the UI thread: no WH_GETMESSAGE callback can be executing at
    // the same time on this thread, so it is safe for the DLL to unload next.
    HHOOK hook = g_getMessageHook.exchange(nullptr);
    if (hook) {
        UnhookWindowsHookEx(hook);
    }

    RestoreDefaultElements();
    RemoveActiveClockElement();
    ResetClockElementReferences();
    g_lockRootGrid = nullptr;
    g_timeCache.Invalidate();
    Wh_Log(L"UI teardown complete.");
}

BOOL CALLBACK FindCoreWindowProc(HWND hWnd, LPARAM lParam) {
    DWORD processId = 0;
    GetWindowThreadProcessId(hWnd, &processId);
    if (processId != GetCurrentProcessId()) {
        return TRUE;
    }

    WCHAR className[128];
    if (GetClassNameW(hWnd, className, ARRAYSIZE(className)) > 0 &&
        _wcsicmp(className, L"Windows.UI.Core.CoreWindow") == 0) {
        *reinterpret_cast<HWND*>(lParam) = hWnd;
        return FALSE;
    }
    return TRUE;
}

HWND FindCoreWindow() {
    HWND found = nullptr;
    EnumWindows(FindCoreWindowProc, reinterpret_cast<LPARAM>(&found));
    return found;
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    // Wait for LockApp's CoreWindow, then install the message hook on its
    // thread. Retry until the window exists or the mod is unloaded.
    while (WaitForSingleObject(g_stopEvent, 250) == WAIT_TIMEOUT) {
        if (g_getMessageHook.load()) {
            break;
        }

        if (!g_isSystemAwake.load() || !g_isDisplayOn.load()) {
            continue;
        }

        HWND window = FindCoreWindow();
        if (!window || !IsWindowVisible(window)) {
            continue;
        }

        DWORD threadId = GetWindowThreadProcessId(window, nullptr);
        HHOOK hook = SetWindowsHookExW(WH_GETMESSAGE, GetMessageHookProc, nullptr, threadId);
        if (hook) {
            g_coreWindow = window;
            g_getMessageHook = hook;
            Wh_Log(L"Installed WH_GETMESSAGE hook on UI thread %u (hwnd=%p).",
                   threadId, window);
            break;
        }
        Wh_Log(L"SetWindowsHookEx(WH_GETMESSAGE) failed: %u", GetLastError());
    }

    // Wake the UI thread periodically. The hook itself throttles updates to
    // 500 ms when seconds are shown and to 1000 ms otherwise.
    while (WaitForSingleObject(g_stopEvent, 500) == WAIT_TIMEOUT) {
        if (!g_isSystemAwake.load() || !g_isDisplayOn.load()) {
            continue;
        }

        ULONGLONG now = GetTickCount64();
        ULONGLONG resumeTime = g_resumeTimeMs.load();
        if (resumeTime != 0 && (now < resumeTime || (now - resumeTime) < kWakeGracePeriodMs)) {
            continue;
        }

        HWND window = g_coreWindow.load();
        if (!window) {
            continue;
        }
        if (!IsWindow(window)) {
            Wh_Log(L"The lock screen window disappeared; stopping the worker.");
            break;
        }
        if (!IsWindowVisible(window)) {
            continue;
        }
        PostMessageW(window, WM_NULL, 0, 0);
    }

    return 0;
}

// ---------------------------------------------------------------------------
// Windhawk lifecycle
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    Wh_Log(L"Lock Screen Notifications initializing (Wh_ModInit)...");

    LoadSettings();

    g_runOnUiThreadMessage =
        RegisterWindowMessageW(L"Windhawk_LockScreenClockStyler_RunOnUiThread_v1");
    if (!g_runOnUiThreadMessage) {
        Wh_Log(L"RegisterWindowMessageW failed: %u", GetLastError());
        return FALSE;
    }

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) {
        Wh_Log(L"CreateEventW failed: %u", GetLastError());
        return FALSE;
    }

    g_coreWindow = nullptr;
    g_getMessageHook = nullptr;
    g_settingsDirty = false;
    g_isDisplayOn = true;
    g_isSystemAwake = true;
    g_resumeTimeMs = 0;

    // Register for console display state (on/off) notifications
    DEVICE_NOTIFY_SUBSCRIBE_PARAMETERS displayParams = {DisplaySettingCallback, nullptr};
    DWORD dispRes = PowerSettingRegisterNotification(
        &GUID_CONSOLE_DISPLAY_STATE_LOCAL,
        DEVICE_NOTIFY_CALLBACK,
        reinterpret_cast<HANDLE>(&displayParams),
        &g_hDisplayNotify);
    if (dispRes != ERROR_SUCCESS) {
        Wh_Log(L"PowerSettingRegisterNotification failed: %u", dispRes);
        g_hDisplayNotify = nullptr;
    }

    // Register for system suspend / resume notifications
    DEVICE_NOTIFY_SUBSCRIBE_PARAMETERS suspendParams = {SuspendResumeCallback, nullptr};
    g_hSuspendResumeNotify = RegisterSuspendResumeNotification(
        reinterpret_cast<HANDLE>(&suspendParams),
        DEVICE_NOTIFY_CALLBACK);
    if (!g_hSuspendResumeNotify) {
        Wh_Log(L"RegisterSuspendResumeNotification failed: %u", GetLastError());
        g_hSuspendResumeNotify = nullptr;
    }

    g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    if (!g_workerThread) {
        Wh_Log(L"CreateThread failed: %u", GetLastError());
        if (g_hDisplayNotify) {
            PowerSettingUnregisterNotification(g_hDisplayNotify);
            g_hDisplayNotify = nullptr;
        }
        if (g_hSuspendResumeNotify) {
            UnregisterSuspendResumeNotification(g_hSuspendResumeNotify);
            g_hSuspendResumeNotify = nullptr;
        }
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Lock Screen Notifications uninitializing (Wh_ModUninit)...");

    if (g_hDisplayNotify) {
        PowerSettingUnregisterNotification(g_hDisplayNotify);
        g_hDisplayNotify = nullptr;
    }
    if (g_hSuspendResumeNotify) {
        UnregisterSuspendResumeNotification(g_hSuspendResumeNotify);
        g_hSuspendResumeNotify = nullptr;
    }

    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }

    HWND window = g_coreWindow.load();
    HHOOK hook = g_getMessageHook.load();
    if (window && hook && IsWindow(window)) {
        // Synchronous. When this returns, TeardownOnUiThread has finished and
        // the WH_GETMESSAGE hook has been removed from the UI thread.
        if (!RunOnUiThread(window, TeardownOnUiThread, nullptr)) {
            Wh_Log(L"Failed to run teardown on the UI thread.");
            HHOOK remainingHook = g_getMessageHook.exchange(nullptr);
            if (remainingHook) {
                UnhookWindowsHookEx(remainingHook);
            }
            // XAML objects are intentionally left alone here. They belong to
            // the UI thread and releasing them from this thread would be unsafe.
        }
    } else {
        HHOOK remainingHook = g_getMessageHook.exchange(nullptr);
        if (remainingHook) {
            UnhookWindowsHookEx(remainingHook);
        }
    }

    g_coreWindow = nullptr;
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }

    Wh_Log(L"Lock Screen Clock Styler uninitialized.");
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Mod settings changed (Wh_ModSettingsChanged)...");

    HWND window = g_coreWindow.load();
    HHOOK hook = g_getMessageHook.load();
    if (hook) {
        // The UI hook is active, so g_settings must only be modified on the
        // lock screen UI thread.
        if (window && IsWindow(window) &&
            RunOnUiThread(window, RebuildOnUiThread, nullptr)) {
            return;
        }
        // The UI thread did not process the synchronous task. Let the next
        // tick retry instead of touching XAML state or settings from here.
        Wh_Log(L"Deferring settings change to the UI thread.");
        g_settingsDirty = true;
    } else {
        // Not attached yet: the first UI tick reloads settings on the UI
        // thread (RebuildOnUiThread), so don't touch g_settings from here.
        g_settingsDirty = true;
    }
}

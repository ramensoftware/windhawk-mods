// ==WindhawkMod==
// @id              lock-screen-notifications
// @name            Lock Screen Notifications
// @description     ðŸ”” Shows Windows notifications on the Windows 11 lock screen as a scrollable iPhone-style glass stack. Styles, accent colors, dismiss/clear, and real app icons.
// @version         1.1
// @author          Opencode & nooby1887
// @github          https://github.com/nooby1887-afk
// @license         GPL-3.0-only
// @include         LockApp.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lpowrprof -ldwrite -ld2d1
// ==/WindhawkMod==
//
// Based on Lock Screen Clock Styler (GPL-3.0-only) by ali0zdas.
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/lock-screen-clock-styler.wh.cpp
//

// ==WindhawkModReadme==
/*
# ðŸ”” Lock Screen Notifications

Shows real Windows notifications on the Windows 11 lock screen (LockApp) as a scrollable iPhone-style glass stack.

![Preview](https://github.com/user-attachments/assets/300fd2ca-0c71-444f-9791-dca240418fa4)

## âœ¨ Features
- ðŸ”” Real Windows app notifications
- ðŸ“œ Scrollable iPhone-style notification stack
- ðŸªŸ Glass styles: Liquid glass, Acrylic, Mica, Clear, Dark, Dark glass, Solid
- ðŸŽ¨ Accent colors
- âŒ Dismiss / Clear all
- ðŸ•’ Shows notification time
- ðŸ–¼ï¸ Real app icons

## âš™ï¸ Companion helper required
This mod reads notifications from:
`%LOCALAPPDATA%\Packages\Microsoft.LockApp_cw5n1h2txyewy\TempState\ios_notifs.txt`

A companion helper must run in the user session to collect Windows notifications and write that feed.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- glassStyle: liquid
  $name: Card style
  $options:
  - liquid: Liquid glass
  - acrylic: Acrylic
  - mica: Mica (Windows 11)
  - clear: Clear
  - dark: Dark
  - darkGlass: Dark glass
  - solid: Solid
- accentColor: white
  $name: Accent color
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

// Loads every setting. Before the UI hook is installed this may run on any
// thread; afterwards it must run on the lock screen UI thread.
void LoadSettings() {
    g_settings.clockStyle = ReadStringSetting(L"clockStyle", L"defaultOnly");
    g_notifGlassStyle = ReadStringSetting(L"glassStyle", L"liquid");
    g_notifAccentColor = ReadStringSetting(L"accentColor", L"white");
    // Migrate legacy "aura" users seamlessly to Minimalist Sonoma ("macos")
    if (g_settings.clockStyle == L"aura") {
        g_settings.clockStyle = L"macos";
    }

    // Migrate legacy vertical clock styles seamlessly to unified "vertical" + variant
    std::wstring legacyVerticalVariant;
    if (g_settings.clockStyle == L"verticalBahnschrift") {
        g_settings.clockStyle = L"vertical";
        legacyVerticalVariant = L"bahnschrift";
    } else if (g_settings.clockStyle == L"verticalSegoe") {
        g_settings.clockStyle = L"vertical";
        legacyVerticalVariant = L"segoe";
    } else if (g_settings.clockStyle == L"verticalImpact") {
        g_settings.clockStyle = L"vertical";
        legacyVerticalVariant = L"impact";
    }

    if (g_settings.clockStyle != L"pixel" && g_settings.clockStyle != L"flip" &&
        g_settings.clockStyle != L"vintage" && g_settings.clockStyle != L"macos" &&
        g_settings.clockStyle != L"macosStencil" && g_settings.clockStyle != L"macosTall" &&
        g_settings.clockStyle != L"macosRails" &&
        g_settings.clockStyle != L"cyberpunk" && g_settings.clockStyle != L"ansiShadow" &&
        g_settings.clockStyle != L"vertical" &&
        g_settings.clockStyle != L"defaultOnly") {
        g_settings.clockStyle = L"pixel";
    }

    std::wstring rawTimeFormat = ReadStringSetting(L"timeFormat", L"auto");
    if (rawTimeFormat == L"24h" || rawTimeFormat == L"12h") {
        g_settings.timeFormat = rawTimeFormat;
    } else {
        g_settings.timeFormat = DetectSystemIs12Hour() ? L"12h" : L"24h";
    }

    // 2-row vertical stack clocks have no seconds display.
    // "auto" follows the theme default (off for Minimalist Sonoma, macOS Liquid Glass styles, and flip clocks;
    // on for Retro Pixel, ANSI Shadow, and Cyberpunk HUD).
    bool isVertical = IsVerticalStyle(g_settings.clockStyle);
    bool supportsSeconds = !isVertical;
    std::wstring rawShowSeconds = ReadStringSetting(L"showSeconds", L"auto");
    if (rawShowSeconds == L"on" || rawShowSeconds == L"1") {
        g_settings.showSeconds = supportsSeconds;
    } else if (rawShowSeconds == L"off" || rawShowSeconds == L"0") {
        g_settings.showSeconds = false;
    } else {
        bool autoOff = (g_settings.clockStyle == L"macos" ||
                        g_settings.clockStyle == L"flip" ||
                        g_settings.clockStyle == L"vintage" ||
                        IsMacosGlassStyle(g_settings.clockStyle));
        g_settings.showSeconds = supportsSeconds && !autoOff;
    }

    g_settings.glassOpacity = Wh_GetIntSetting(L"flipSettings.glassOpacity");
    if (g_settings.glassOpacity < 0) g_settings.glassOpacity = 0;
    if (g_settings.glassOpacity > 255) g_settings.glassOpacity = 255;

    int fontSetting = Wh_GetIntSetting(L"clockFontSize");
    if (fontSetting <= 0) {
        if (g_settings.clockStyle == L"macos") {
            fontSetting = 95;
        } else if (g_settings.clockStyle == L"macosTall") {
            fontSetting = 100;
        } else if (IsMacosGlassStyle(g_settings.clockStyle)) {
            fontSetting = 90;
        } else if (g_settings.clockStyle == L"flip" || g_settings.clockStyle == L"vintage") {
            fontSetting = 140;
        } else if (g_settings.clockStyle == L"pixel" || g_settings.clockStyle == L"ansiShadow" || isVertical) {
            fontSetting = 155;
        } else {
            fontSetting = 165;
        }
    }
    if (fontSetting < 20) fontSetting = 20;
    if (fontSetting > 300) fontSetting = 300;
    g_settings.clockFontSize = fontSetting;

    g_settings.verticalOffset = Wh_GetIntSetting(L"verticalOffset");
    if (g_settings.verticalOffset < -200) g_settings.verticalOffset = -200;
    if (g_settings.verticalOffset > 400) g_settings.verticalOffset = 400;

    std::wstring rawAlign = ReadStringSetting(L"clockAlignment", L"auto");
    if (rawAlign != L"auto" && rawAlign != L"topCenter" && rawAlign != L"center" &&
        rawAlign != L"bottomLeft" && rawAlign != L"left" && rawAlign != L"right") {
        rawAlign = L"auto";
    }

    // "auto" maps to the theme default; an explicit choice is always honored.
    g_settings.clockAlignment = (rawAlign == L"auto")
        ? (g_settings.clockStyle == L"macos"
            ? L"bottomLeft"
            : (IsMacosGlassStyle(g_settings.clockStyle) ? L"topCenter" : L"center"))
        : rawAlign;

    g_settings.hideDefaultWidgets = Wh_GetIntSetting(L"hideDefaultWidgets") != 0;
    g_settings.showDateCapsule = Wh_GetIntSetting(L"showDateCapsule") != 0;
    g_settings.showBatteryStatus = Wh_GetIntSetting(L"showBatteryStatus") != 0;

    // 1. Retro Pixel settings group
    g_settings.pixel.dotShape = ReadStringSetting(L"pixelSettings.dotShape", L"circle");
    if (g_settings.pixel.dotShape != L"circle" &&
        g_settings.pixel.dotShape != L"square" &&
        g_settings.pixel.dotShape != L"rounded") {
        g_settings.pixel.dotShape = L"circle";
    }
    if (!ResolveColorSetting(ReadStringSetting(L"pixelSettings.ledColor", L"default"), g_settings.pixel.ledColor)) {
        g_settings.pixel.ledColor = wu::Colors::White();
    }
    g_settings.pixel.showBackplate = Wh_GetIntSetting(L"pixelSettings.showBackplate") != 0;
    g_settings.pixel.backplateOpacity = Wh_GetIntSetting(L"pixelSettings.backplateOpacity");
    if (g_settings.pixel.backplateOpacity < 0) g_settings.pixel.backplateOpacity = 0;
    if (g_settings.pixel.backplateOpacity > 255) g_settings.pixel.backplateOpacity = 255;

    // 2. Vertical Stack settings group
    std::wstring configuredVerticalVariant = ReadStringSetting(L"verticalSettings.variant", L"bahnschrift");
    if (configuredVerticalVariant != L"bahnschrift" &&
        configuredVerticalVariant != L"segoe" &&
        configuredVerticalVariant != L"impact") {
        configuredVerticalVariant = L"bahnschrift";
    }
    if (!legacyVerticalVariant.empty() && configuredVerticalVariant == L"bahnschrift") {
        g_settings.vertical.variant = legacyVerticalVariant;
    } else {
        g_settings.vertical.variant = configuredVerticalVariant;
    }
    g_settings.vertical.rowSpacing = Wh_GetIntSetting(L"verticalSettings.rowSpacing");
    if (g_settings.vertical.rowSpacing < -60) g_settings.vertical.rowSpacing = -60;
    if (g_settings.vertical.rowSpacing > 120) g_settings.vertical.rowSpacing = 120;
    g_settings.vertical.minuteOpacity = Wh_GetIntSetting(L"verticalSettings.minuteOpacity");
    if (g_settings.vertical.minuteOpacity != 0) {
        if (g_settings.vertical.minuteOpacity < 10) g_settings.vertical.minuteOpacity = 10;
        if (g_settings.vertical.minuteOpacity > 100) g_settings.vertical.minuteOpacity = 100;
    }
    g_settings.vertical.hasCustomTextColor =
        ResolveColorSetting(ReadStringSetting(L"verticalSettings.textColor", L"default"), g_settings.vertical.textColor);
    g_settings.vertical.fontFamily = ReadStringSetting(L"verticalSettings.fontFamily", L"default");
    if (g_settings.vertical.fontFamily == L"default") g_settings.vertical.fontFamily.clear();
    g_settings.vertical.showShadow = Wh_GetIntSetting(L"verticalSettings.showShadow") != 0;
    g_settings.vertical.liquidGlass = Wh_GetIntSetting(L"verticalSettings.liquidGlass");
    if (g_settings.vertical.liquidGlass < 0) g_settings.vertical.liquidGlass = 0;
    if (g_settings.vertical.liquidGlass > 100) g_settings.vertical.liquidGlass = 100;

    // 3. Flip Clock settings group
    g_settings.flip.cornerRadius = Wh_GetIntSetting(L"flipSettings.cornerRadius");
    if (g_settings.flip.cornerRadius < -1) g_settings.flip.cornerRadius = -1;
    if (g_settings.flip.cornerRadius > 48) g_settings.flip.cornerRadius = 48;
    g_settings.flip.showSplitSeam = Wh_GetIntSetting(L"flipSettings.showSplitSeam") != 0;
    g_settings.flip.hasCustomDigitColor =
        ResolveColorSetting(ReadStringSetting(L"flipSettings.digitColor", L"default"), g_settings.flip.digitColor);

    // 4. Minimalist Sonoma & Aura settings group
    g_settings.minimalist.fontWeight = ReadStringSetting(L"minimalistSettings.fontWeight", L"default");
    if (g_settings.minimalist.fontWeight != L"default" &&
        g_settings.minimalist.fontWeight != L"thin" &&
        g_settings.minimalist.fontWeight != L"light" &&
        g_settings.minimalist.fontWeight != L"normal" &&
        g_settings.minimalist.fontWeight != L"semibold" &&
        g_settings.minimalist.fontWeight != L"bold") {
        g_settings.minimalist.fontWeight = L"default";
    }
    g_settings.minimalist.hasCustomTextColor =
        ResolveColorSetting(ReadStringSetting(L"minimalistSettings.textColor", L"default"), g_settings.minimalist.textColor);
    g_settings.minimalist.fontFamily = ReadStringSetting(L"minimalistSettings.fontFamily", L"default");
    if (g_settings.minimalist.fontFamily == L"default") g_settings.minimalist.fontFamily.clear();
    g_settings.minimalist.showShadow = Wh_GetIntSetting(L"minimalistSettings.showShadow") != 0;
    g_settings.minimalist.liquidGlass = Wh_GetIntSetting(L"minimalistSettings.liquidGlass");
    if (g_settings.minimalist.liquidGlass < -1) g_settings.minimalist.liquidGlass = -1;
    if (g_settings.minimalist.liquidGlass > 100) g_settings.minimalist.liquidGlass = 100;
    g_settings.minimalist.verticalStretch = Wh_GetIntSetting(L"minimalistSettings.verticalStretch");
    if (g_settings.minimalist.verticalStretch == 0) g_settings.minimalist.verticalStretch = 175;
    if (g_settings.minimalist.verticalStretch < 100) g_settings.minimalist.verticalStretch = 100;
    if (g_settings.minimalist.verticalStretch > 240) g_settings.minimalist.verticalStretch = 240;

    // 5. Cyberpunk HUD settings group
    g_settings.cyberpunk.colorPreset = ReadStringSetting(L"cyberpunkSettings.colorPreset", L"default");
    if (g_settings.cyberpunk.colorPreset != L"default" &&
        g_settings.cyberpunk.colorPreset != L"matrix" &&
        g_settings.cyberpunk.colorPreset != L"crimson" &&
        g_settings.cyberpunk.colorPreset != L"violet") {
        g_settings.cyberpunk.colorPreset = L"default";
    }
    g_settings.cyberpunk.showHeaderBar = Wh_GetIntSetting(L"cyberpunkSettings.showHeaderBar") != 0;
    g_settings.cyberpunk.chassisOpacity = Wh_GetIntSetting(L"cyberpunkSettings.chassisOpacity");
    if (g_settings.cyberpunk.chassisOpacity < 0) g_settings.cyberpunk.chassisOpacity = 0;
    if (g_settings.cyberpunk.chassisOpacity > 255) g_settings.cyberpunk.chassisOpacity = 255;

    // 6. ANSI Shadow (Terminal ASCII) settings group
    g_settings.ansi.colorPreset = ReadStringSetting(L"ansiSettings.colorPreset", L"amber");
    if (g_settings.ansi.colorPreset != L"amber" &&
        g_settings.ansi.colorPreset != L"green" &&
        g_settings.ansi.colorPreset != L"cyan" &&
        g_settings.ansi.colorPreset != L"white") {
        g_settings.ansi.colorPreset = L"amber";
    }
    g_settings.ansi.showPromptBar = Wh_GetIntSetting(L"ansiSettings.showPromptBar") != 0;
    g_settings.ansi.showGlow = Wh_GetIntSetting(L"ansiSettings.showGlow") != 0;
    g_settings.ansi.cardOpacity = Wh_GetIntSetting(L"ansiSettings.cardOpacity");
    if (g_settings.ansi.cardOpacity < 0) g_settings.ansi.cardOpacity = 0;
    if (g_settings.ansi.cardOpacity > 255) g_settings.ansi.cardOpacity = 255;

    Wh_Log(L"Settings loaded: style=%s, fmt=%s, showSec=%d, opacity=%d, font=%d, vertOffset=%d, align=%s, hideWidgets=%d, showBattery=%d",
           g_settings.clockStyle.c_str(), g_settings.timeFormat.c_str(), g_settings.showSeconds, g_settings.glassOpacity,
           g_settings.clockFontSize, g_settings.verticalOffset, g_settings.clockAlignment.c_str(), g_settings.hideDefaultWidgets, g_settings.showBatteryStatus);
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
    iconText.Text(batteryInfo.isCharging ? L"âš¡ " : L"ðŸ”‹ ");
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
    { L" â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•— ",
      L"â–ˆâ–ˆâ•”â•â–ˆâ–ˆâ–ˆâ–ˆâ•—",
      L"â–ˆâ–ˆâ•‘â–ˆâ–ˆâ•”â–ˆâ–ˆâ•‘",
      L"â–ˆâ–ˆâ–ˆâ–ˆâ•”â•â–ˆâ–ˆâ•‘",
      L"â•šâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•”â•",
      L" â•šâ•â•â•â•â•â• " },
    // 1
    { L" â–ˆâ–ˆâ•—",
      L"â–ˆâ–ˆâ–ˆâ•‘",
      L"â•šâ–ˆâ–ˆâ•‘",
      L" â–ˆâ–ˆâ•‘",
      L" â–ˆâ–ˆâ•‘",
      L" â•šâ•â•" },
    // 2
    { L"â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•— ",
      L"â•šâ•â•â•â•â–ˆâ–ˆâ•—",
      L" â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•”â•",
      L"â–ˆâ–ˆâ•”â•â•â•â• ",
      L"â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•—",
      L"â•šâ•â•â•â•â•â•â•" },
    // 3
    { L"â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•— ",
      L"â•šâ•â•â•â•â–ˆâ–ˆâ•—",
      L" â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•”â•",
      L" â•šâ•â•â•â–ˆâ–ˆâ•—",
      L"â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•”â•",
      L"â•šâ•â•â•â•â•â• " },
    // 4
    { L"â–ˆâ–ˆâ•—  â–ˆâ–ˆâ•—",
      L"â–ˆâ–ˆâ•‘  â–ˆâ–ˆâ•‘",
      L"â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•‘",
      L"â•šâ•â•â•â•â–ˆâ–ˆâ•‘",
      L"     â–ˆâ–ˆâ•‘",
      L"     â•šâ•â•" },
    // 5
    { L"â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•—",
      L"â–ˆâ–ˆâ•”â•â•â•â•â•",
      L"â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•—",
      L"â•šâ•â•â•â•â–ˆâ–ˆâ•‘",
      L"â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•‘",
      L"â•šâ•â•â•â•â•â•â•" },
    // 6
    { L" â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•— ",
      L"â–ˆâ–ˆâ•”â•â•â•â•â• ",
      L"â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•— ",
      L"â–ˆâ–ˆâ•”â•â•â•â–ˆâ–ˆâ•—",
      L"â•šâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•”â•",
      L" â•šâ•â•â•â•â•â• " },
    // 7
    { L"â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•—",
      L"â•šâ•â•â•â•â–ˆâ–ˆâ•‘",
      L"    â–ˆâ–ˆâ•”â•",
      L"   â–ˆâ–ˆâ•”â• ",
      L"   â–ˆâ–ˆâ•‘  ",
      L"   â•šâ•â•  " },
    // 8
    { L" â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•— ",
      L"â–ˆâ–ˆâ•”â•â•â–ˆâ–ˆâ•—",
      L"â•šâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•”â•",
      L"â–ˆâ–ˆâ•”â•â•â–ˆâ–ˆâ•—",
      L"â•šâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•”â•",
      L" â•šâ•â•â•â•â• " },
    // 9
    { L" â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•— ",
      L"â–ˆâ–ˆâ•”â•â•â–ˆâ–ˆâ•—",
      L"â•šâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•‘",
      L" â•šâ•â•â•â–ˆâ–ˆâ•‘",
      L" â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ•”â•",
      L" â•šâ•â•â•â•â• " },
    // :
    { L"   ",
      L"â–ˆâ–ˆâ•—",
      L"â•šâ•â•",
      L"â–ˆâ–ˆâ•—",
      L"â•šâ•â•",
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

// Populate ANSI Shadow TextBlock with two-tone Runs: solid blocks (â–ˆ) use primaryBrush,
// box-drawing shadow strokes (â•” â•— â•‘ â•š â• â•) use shadowBrush for crisp 3D depth.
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
        return ch == L'â–ˆ' || ch == L' ' || ch == L'\u00A0' || ch == L'\n';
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
static std::atomic<bool> g_replyTypingActive{ false };
static std::wstring g_replyTypedText;
static std::wstring g_replyTargetId;
static std::wstring g_replyTargetCtx;
static std::atomic<bool> g_replyTextDirty{ false };
static winrt::weak_ref<wuxc::TextBlock> g_replyTextBlock;
static std::wstring g_lastReplyShown;

static std::wstring g_notifGlassStyle = L"liquid";
static std::wstring g_notifAccentColor = L"white";
static wuxc::StackPanel g_notifPanel{ nullptr };
static wuxc::ScrollViewer g_notifScroll{ nullptr };
static double g_savedScrollOffset = 0.0;
static std::vector<std::wstring> g_dismissedNotifIds;
static std::wstring NotifBaseDir();
static void SavePendingReplyFile(const std::wstring& typed, const std::wstring& ctx);
static void SetReplyTypingFlag(bool on);

static void WriteDismissedNotifFile() {
    std::wstring path = NotifBaseDir() + L"ios_dismissed.txt";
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
    std::wstring path = NotifBaseDir() + L"ios_dismissed.txt";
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
        g_notifPanel = nullptr;
        try { AttachToTree(); } catch (...) {}
    }
}

static std::wstring NotifBaseDir() {
    wchar_t buf[MAX_PATH] = {};
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", buf, MAX_PATH);
    if (n > 0 && n < MAX_PATH) {
        return std::wstring(buf) + L"\\Packages\\Microsoft.LockApp_cw5n1h2txyewy\\TempState\\";
    }
    return L"";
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
        g_notifPanel = nullptr;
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

    // Lock banner: full-width black gradient down + lock icon + text.
    wuxc::Grid lockBanner;
    lockBanner.Name(L"WindhawkLockBanner");
    lockBanner.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    lockBanner.VerticalAlignment(wux::VerticalAlignment::Bottom);
    lockBanner.Margin(wux::Thickness{ 0.0, 18.0, 0.0, 0.0 });
    lockBanner.Visibility(wux::Visibility::Collapsed);
    lockBanner.IsHitTestVisible(false);
    wuxc::Canvas::SetZIndex(lockBanner, 999);

    wuxc::Border lockGrad;
    lockGrad.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    lockGrad.Height(90.0);
    lockGrad.IsHitTestVisible(false);
    {
        wuxm::LinearGradientBrush gb;
        gb.StartPoint(wf::Point{ 0.0, 0.0 });
        gb.EndPoint(wf::Point{ 0.0, 1.0 });
        wuxm::GradientStop g0; g0.Color(wu::ColorHelper::FromArgb(0, 0, 0, 0)); g0.Offset(0.0);
        wuxm::GradientStop g1; g1.Color(wu::ColorHelper::FromArgb(70, 0, 0, 0)); g1.Offset(1.0);
        gb.GradientStops().Append(g0);
        gb.GradientStops().Append(g1);
        lockGrad.Background(gb);
    }
    lockBanner.Children().Append(lockGrad);

    wuxc::StackPanel lockStack;
    lockStack.Orientation(wuxc::Orientation::Vertical);
    lockStack.HorizontalAlignment(wux::HorizontalAlignment::Center);
    lockStack.VerticalAlignment(wux::VerticalAlignment::Bottom);
    lockStack.Margin(wux::Thickness{ 0.0, 0.0, 0.0, 4.0 });
    lockStack.Spacing(4.0);
    wuxc::Grid lockIconWrap;
    lockIconWrap.Width(56.0);
    lockIconWrap.Height(56.0);
    lockIconWrap.HorizontalAlignment(wux::HorizontalAlignment::Center);
    // White glow behind lock icon
    for (int gi = 0; gi < 3; gi++) {
        wuxc::Border glow;
        double s = 30.0 + gi * 12.0;
        glow.Width(s); glow.Height(s);
        glow.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(s / 2));
        uint8_t a = (uint8_t)(60 - gi * 16);
        glow.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(a, 255, 255, 255)));
        glow.HorizontalAlignment(wux::HorizontalAlignment::Center);
        glow.VerticalAlignment(wux::VerticalAlignment::Center);
        glow.IsHitTestVisible(false);
        lockIconWrap.Children().Append(glow);
    }
    wuxc::Border lockIconBtn;
    lockIconBtn.Width(44.0);
    lockIconBtn.Height(44.0);
    lockIconBtn.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(1, 0, 0, 0))); // hit target
    lockIconBtn.HorizontalAlignment(wux::HorizontalAlignment::Center);
    lockIconBtn.VerticalAlignment(wux::VerticalAlignment::Center);
    wuxc::TextBlock lockIcon;
    lockIcon.Text(winrt::hstring(L"\uE72E"));
    lockIcon.FontFamily(wuxm::FontFamily(L"Segoe MDL2 Assets"));
    lockIcon.FontSize(24.0);
    lockIcon.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(255, 30, 30, 30)));
    lockIcon.HorizontalAlignment(wux::HorizontalAlignment::Center);
    lockIcon.VerticalAlignment(wux::VerticalAlignment::Center);
    lockIconBtn.Background(wuxm::SolidColorBrush(wu::Colors::White()));
    lockIconBtn.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(22.0));
    lockIconBtn.Child(lockIcon);
    lockIconWrap.Children().Append(lockIconBtn);
    lockStack.Children().Append(lockIconWrap);


    wuxc::TextBlock lockText;
    lockText.Text(winrt::hstring(L"Press spacebar to unlock"));
    lockText.FontSize(16.0);
    lockText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
    lockText.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(240, 255, 255, 255)));
    lockText.HorizontalAlignment(wux::HorizontalAlignment::Center);
    lockText.IsHitTestVisible(false);
    lockStack.Children().Append(lockText);
    lockBanner.Children().Append(lockStack);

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

    // Card background style (setting: glassStyle).
    auto makeGlassBrush = []() {
        std::wstring style = g_notifGlassStyle;
        for (auto& c : style) c = (wchar_t)towlower(c);
        try {
            if (style == L"solid") {
                return wuxm::Brush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(210, 28, 28, 32)));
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
                acrylic.TintOpacity(0.0);
                acrylic.TintLuminosityOpacity(winrt::box_value(0.10).as<wf::IReference<double>>());
                acrylic.FallbackColor(wu::ColorHelper::FromArgb(0, 255, 255, 255));
            }
            return wuxm::Brush(acrylic);
        } catch (...) {
            return wuxm::Brush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(20, 255, 255, 255)));
        }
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
        return wu::ColorHelper::FromArgb(255, 255, 255, 255); // white default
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
        emptyCard.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(20.0));
        emptyCard.Background(makeGlassBrush());
        emptyCard.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(175, 255, 255, 255)));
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
        card.Background(makeGlassBrush());
        card.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(210, ac.R, ac.G, ac.B)));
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

        // Reply (safe handoff): WhatsApp only.
        bool isWhatsApp = false;
        {
            std::wstring appLower = item.app;
            for (auto& c : appLower) c = (wchar_t)towlower(c);
            if (appLower.find(L"whatsapp") != std::wstring::npos) isWhatsApp = true;
        }
        wuxc::TextBlock replyPh;
        wuxc::TextBlock sendIcon;
        if (isWhatsApp) {
            wuxc::Grid replyRow;
            replyRow.Margin(wux::Thickness{ 0.0, 6.0, 0.0, 0.0 });
            wuxc::ColumnDefinition rr0; rr0.Width(wux::GridLengthHelper::FromValueAndType(1, wux::GridUnitType::Star));
            wuxc::ColumnDefinition rr1; rr1.Width(wux::GridLengthHelper::Auto());
            replyRow.ColumnDefinitions().Append(rr0);
            replyRow.ColumnDefinitions().Append(rr1);

            wuxc::Border replyBox;
            replyBox.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(14.0));
            replyBox.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(28, 255, 255, 255)));
            replyBox.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(120, 255, 255, 255)));
            replyBox.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
            replyBox.Padding(wux::Thickness{ 10.0, 5.0, 10.0, 5.0 });
            replyPh.Text(winrt::hstring(L"Type a reply, then tap send"));
            replyPh.FontSize(12.0);
            replyPh.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(150, 245, 245, 250)));
            replyBox.Child(replyPh);
            wuxc::Grid::SetColumn(replyBox, 0);
            replyRow.Children().Append(replyBox);

            wuxc::Border sendBtn;
            sendBtn.Width(26.0);
            sendBtn.Height(26.0);
            sendBtn.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(13.0));
            sendBtn.Margin(wux::Thickness{ 8.0, 0.0, 0.0, 0.0 });
            sendBtn.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(45, 255, 255, 255)));
            sendBtn.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(140, 255, 255, 255)));
            sendBtn.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
            sendIcon.Text(winrt::hstring(L"\uE724")); // send
            sendIcon.FontFamily(wuxm::FontFamily(L"Segoe MDL2 Assets"));
            sendIcon.FontSize(11.0);
            sendIcon.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
            sendIcon.HorizontalAlignment(wux::HorizontalAlignment::Center);
            sendIcon.VerticalAlignment(wux::VerticalAlignment::Center);
            sendBtn.Child(sendIcon);
            wuxc::Grid::SetColumn(sendBtn, 1);
            replyRow.Children().Append(sendBtn);

            // Visual reply row is replaced by the hittable overlay TextBox below.
            // (Do not append replyRow to avoid duplicate inputs.)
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

        // WhatsApp reply box + send (tap to type via hook, Enter to queue, no auto-send).
        {
            std::wstring appLower = item.app;
            for (auto& c : appLower) c = (wchar_t)towlower(c);
            if (appLower.find(L"whatsapp") != std::wstring::npos) {
                std::wstring ctx = item.app + L"\n" + item.title + L"\n" + item.body;

                wuxc::Grid replyOverlay;
                replyOverlay.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
                replyOverlay.VerticalAlignment(wux::VerticalAlignment::Bottom);
                replyOverlay.Height(44.0);
                replyOverlay.Margin(wux::Thickness{ 70.0, 0.0, 10.0, 6.0 });
                replyOverlay.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(1, 0, 0, 0)));
                wuxc::ColumnDefinition ro0; ro0.Width(wux::GridLengthHelper::FromValueAndType(1, wux::GridUnitType::Star));
                wuxc::ColumnDefinition ro1; ro1.Width(wux::GridLengthHelper::Auto());
                replyOverlay.ColumnDefinitions().Append(ro0);
                replyOverlay.ColumnDefinitions().Append(ro1);

                bool isActive = (GetFileAttributesW((NotifBaseDir() + L"ios_reply_typing.txt").c_str()) != INVALID_FILE_ATTRIBUTES);

                wuxc::Border inputBg;
                inputBg.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(14.0));
                inputBg.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(isActive ? 80 : 28, 255, 255, 255)));
                inputBg.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(isActive ? 255 : 120, isActive ? 170 : 255, isActive ? 255 : 255, isActive ? 190 : 255)));
                inputBg.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
                inputBg.Padding(wux::Thickness{ 10.0, 0.0, 10.0, 0.0 });
                wuxc::TextBlock replyPh;
                if (isActive) {
                    std::wstring shown = g_replyTypedText;
                    try {
                        std::wstring bpath = NotifBaseDir() + L"ios_reply_buffer.txt";
                        HANDLE f = CreateFileW(bpath.c_str(), GENERIC_READ, FILE_SHARE_READ|FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
                        if (f != INVALID_HANDLE_VALUE) {
                            DWORD sz = GetFileSize(f, nullptr);
                            if (sz >= 2 && sz < 65536) {
                                std::wstring buf;
                                buf.resize(sz / sizeof(wchar_t));
                                DWORD rd = 0;
                                if (ReadFile(f, buf.data(), sz, &rd, nullptr) && rd >= 2) {
                                    buf.resize(rd / sizeof(wchar_t));
                                    if (!buf.empty() && buf[0] == 0xFEFF) buf.erase(buf.begin());
                                    shown = buf;
                                }
                            }
                            CloseHandle(f);
                        }
                    } catch (...) {}
                    shown = shown.empty() ? L"Type now...|" : (shown + L"|");
                    replyPh.Text(winrt::hstring(shown));
                    replyPh.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
                    replyPh.FontSize(13.0);
                } else {
                    replyPh.Text(winrt::hstring(L"Tap here to type reply (Enter=queue Esc=cancel)"));
                    replyPh.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(190, 245, 245, 250)));
                }
                replyPh.FontSize(12.0);
                replyPh.VerticalAlignment(wux::VerticalAlignment::Center);
                inputBg.Child(replyPh);
                g_replyTextBlock = replyPh;
                g_lastReplyShown.clear();
                wuxc::Grid::SetColumn(inputBg, 0);
                replyOverlay.Children().Append(inputBg);

                wuxc::Border queueBtn;
                queueBtn.Width(30.0);
                queueBtn.Height(30.0);
                queueBtn.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(15.0));
                queueBtn.Margin(wux::Thickness{ 8.0, 0.0, 0.0, 0.0 });
                queueBtn.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(45, 255, 255, 255)));
                queueBtn.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(140, 255, 255, 255)));
                queueBtn.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
                wuxc::TextBlock queueIcon;
                queueIcon.Text(winrt::hstring(L"\uE724"));
                queueIcon.FontFamily(wuxm::FontFamily(L"Segoe MDL2 Assets"));
                queueIcon.FontSize(12.0);
                queueIcon.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
                queueIcon.HorizontalAlignment(wux::HorizontalAlignment::Center);
                queueIcon.VerticalAlignment(wux::VerticalAlignment::Center);
                queueBtn.Child(queueIcon);
                wuxc::Grid::SetColumn(queueBtn, 1);
                replyOverlay.Children().Append(queueBtn);

                std::wstring notifId = item.id;
                auto replyPhCopy = replyPh;
                auto queueIconCopy = queueIcon;
                auto saveReply = [ctx, replyPhCopy, queueIconCopy]() mutable {
                    std::wstring typed = g_replyTypedText;
                    // Prefer live buffer written by the external key gate.
                    try {
                        std::wstring bpath = NotifBaseDir() + L"ios_reply_buffer.txt";
                        HANDLE f = CreateFileW(bpath.c_str(), GENERIC_READ, FILE_SHARE_READ|FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
                        if (f != INVALID_HANDLE_VALUE) {
                            DWORD sz = GetFileSize(f, nullptr);
                            if (sz >= 2 && sz < 65536) {
                                std::wstring buf;
                                buf.resize(sz / sizeof(wchar_t));
                                DWORD rd = 0;
                                if (ReadFile(f, buf.data(), sz, &rd, nullptr) && rd >= 2) {
                                    buf.resize(rd / sizeof(wchar_t));
                                    if (!buf.empty() && buf[0] == 0xFEFF) buf.erase(buf.begin());
                                    if (!buf.empty()) typed = buf;
                                }
                            }
                            CloseHandle(f);
                        }
                    } catch (...) {}
                    // trim
                    while (!typed.empty() && (typed.back() == L' ' || typed.back() == L'\t' || typed.back() == L'\r' || typed.back() == L'\n')) typed.pop_back();
                    size_t start = 0; while (start < typed.size() && (typed[start] == L' ' || typed[start] == L'\t')) start++;
                    if (start > 0) typed = typed.substr(start);
                    g_replyTypingActive.store(false);
                    g_replyTypedText.clear();
                    g_replyTargetId.clear();
                    g_replyTargetCtx.clear();
                    SetReplyTypingFlag(false);
                    bool ok = false;
                    try {
                        SavePendingReplyFile(typed, ctx);
                        ok = true;
                    } catch (...) {}
                    try {
                        if (ok) {
                            replyPhCopy.Text(winrt::hstring(typed.empty() ? L"\u2713 Saved (no text). Opens WhatsApp on unlock" : (L"\u2713 Saved: " + typed.substr(0, 40) + (typed.size() > 40 ? L"..." : L"") + L" (paste on unlock)")));
                            replyPhCopy.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(230, 170, 255, 190)));
                            queueIconCopy.Text(winrt::hstring(L"\uE73E"));
                            queueIconCopy.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(255, 170, 255, 190)));
                        } else {
                            replyPhCopy.Text(winrt::hstring(L"Could not save - tap again"));
                        }
                    } catch (...) {}
                };

                auto beginType = [notifId, ctx]() mutable {
                    g_replyTypingActive.store(true);
                    g_replyTargetId = notifId;
                    g_replyTargetCtx = ctx;
                    g_replyTypedText.clear();
                    g_replyTextDirty.store(true);
                    g_notifSignature.clear(); // force rebuild on next scan/tick
                    SetReplyTypingFlag(true);
                    try {
                        std::wstring base = NotifBaseDir();
                        // write context/buffer for external key gate
                        {
                            std::wstring cpath = base + L"ios_reply_ctx.txt";
                            HANDLE cf = CreateFileW(cpath.c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
                            if (cf != INVALID_HANDLE_VALUE) {
                                unsigned char bom[2] = {0xFF,0xFE}; DWORD w=0; WriteFile(cf,bom,2,&w,nullptr);
                                WriteFile(cf, ctx.data(), (DWORD)(ctx.size()*sizeof(wchar_t)), &w, nullptr);
                                CloseHandle(cf);
                            }
                        }
                        {
                            std::wstring bpath = base + L"ios_reply_buffer.txt";
                            HANDLE bf = CreateFileW(bpath.c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
                            if (bf != INVALID_HANDLE_VALUE) { unsigned char bom[2]={0xFF,0xFE}; DWORD w=0; WriteFile(bf,bom,2,&w,nullptr); CloseHandle(bf); }
                        }
                        HANDLE lg = CreateFileW((base + L"ios_reply_tap_debug.txt").c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
                        if (lg != INVALID_HANDLE_VALUE) { const char* msg = "tap\r\n"; DWORD w3=0; WriteFile(lg,msg,(DWORD)strlen(msg),&w3,nullptr); CloseHandle(lg); }
                    } catch (...) {}
                };

                // Tap box to start typing.
                auto beginType2 = beginType;
                inputBg.Tapped(wuxi::TappedEventHandler([beginType2](winrt::Windows::Foundation::IInspectable const&,
                                                              wuxi::TappedRoutedEventArgs const& e) mutable {
                    try { e.Handled(true); } catch (...) {}
                    beginType2();
                }));
                inputBg.PointerPressed(wuxi::PointerEventHandler([](winrt::Windows::Foundation::IInspectable const&,
                                                                    wuxi::PointerRoutedEventArgs const& e) {
                    try { e.Handled(true); } catch (...) {}
                }));
                replyOverlay.Tapped(wuxi::TappedEventHandler([beginType](winrt::Windows::Foundation::IInspectable const&,
                                                              wuxi::TappedRoutedEventArgs const& e) mutable {
                    try { e.Handled(true); } catch (...) {}
                    beginType();
                }));
                replyOverlay.PointerPressed(wuxi::PointerEventHandler([](winrt::Windows::Foundation::IInspectable const&,
                                                                    wuxi::PointerRoutedEventArgs const& e) {
                    try { e.Handled(true); } catch (...) {}
                }));
                auto beginType3 = beginType;
                replyOverlay.PointerReleased(wuxi::PointerEventHandler([beginType3](winrt::Windows::Foundation::IInspectable const&,
                                                                    wuxi::PointerRoutedEventArgs const& e) mutable {
                    try { e.Handled(true); } catch (...) {}
                    beginType3();
                }));
                // Tap send to queue.
                queueBtn.Tapped(wuxi::TappedEventHandler([saveReply](winrt::Windows::Foundation::IInspectable const&,
                                                              wuxi::TappedRoutedEventArgs const& e) mutable {
                    try { e.Handled(true); } catch (...) {}
                    saveReply();
                }));
                queueBtn.PointerPressed(wuxi::PointerEventHandler([](winrt::Windows::Foundation::IInspectable const&,
                                                                    wuxi::PointerRoutedEventArgs const& e) {
                    try { e.Handled(true); } catch (...) {}
                }));

                xRow.Children().Append(replyOverlay);
            }
        }
        xStack.Children().Append(xRow);
    }

    wuxc::Grid scrollContent;
    scrollContent.Children().Append(panel);
    scrollContent.Children().Append(xStack);
    scroll.Content(scrollContent);
    g_notifPanel = panel;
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
    auto applyScrollFade = [scroll, panel, xStack, thumb, scrollTrack]() {
        try {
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

    wuxc::StackPanel nav;
    nav.Orientation(wuxc::Orientation::Vertical);
    nav.Spacing(8.0);
    nav.Margin(wux::Thickness{ 10.0, 8.0, 0.0, 0.0 });
    nav.VerticalAlignment(wux::VerticalAlignment::Top);
    auto makeScrollBtn = [](const wchar_t* glyph, double delta) {
        wuxc::Border btn;
        btn.Width(30.0);
        btn.Height(30.0);
        btn.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(10.0));
        btn.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(28, 255, 255, 255)));
        btn.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(165, 255, 255, 255)));
        btn.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
        wuxc::TextBlock glyphTb;
        glyphTb.Text(winrt::hstring(glyph));
        glyphTb.FontSize(12.0);
        glyphTb.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
        glyphTb.HorizontalAlignment(wux::HorizontalAlignment::Center);
        glyphTb.VerticalAlignment(wux::VerticalAlignment::Center);
        btn.Child(glyphTb);
        btn.Tapped(wuxi::TappedEventHandler([delta](winrt::Windows::Foundation::IInspectable const&,
                                                    wuxi::TappedRoutedEventArgs const&) {
            try {
                auto sv = g_notifScroll;
                if (!sv) return;
                double next = sv.VerticalOffset() + delta;
                double maxV = sv.ScrollableHeight();
                if (next < 0.0) next = 0.0;
                if (next > maxV) next = maxV;
                sv.ChangeView(nullptr, winrt::box_value(next).as<wf::IReference<double>>(), nullptr);
            } catch (...) {}
        }));
        return btn;
    };
    nav.Children().Append(makeScrollBtn(L"â–²", -260.0));
    nav.Children().Append(makeScrollBtn(L"â–¼", 260.0));
    contentRow.VerticalAlignment(wux::VerticalAlignment::Top);
    wuxc::Grid::SetRow(contentRow, 0);
    root.Children().Append(contentRow);
    wuxc::Grid::SetRow(lockBanner, 1);
    root.Children().Append(lockBanner);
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
    g_notifPanel = nullptr;
    try { AttachToTree(); } catch (...) {}
}

void UpdateTimeAndDate() {
    RefreshNotificationsIfChanged();
    return;

    SYSTEMTIME st;
    GetLocalTime(&st);

    bool is12h = (g_settings.timeFormat == L"12h");
    int rawHour = st.wHour;
    int displayHour = rawHour;
    bool isPM = (rawHour >= 12);
    const wchar_t* ampmStr = isPM ? L"PM" : L"AM";
    if (is12h) {
        displayHour = rawHour % 12;
        if (displayHour == 0) displayHour = 12;
    }

    bool hourChanged = (displayHour != g_timeCache.lastDisplayHour);
    bool minuteChanged = (st.wMinute != g_timeCache.lastMinute);
    bool secondChanged = (st.wSecond != g_timeCache.lastSecond);
    bool ampmChanged = (g_timeCache.lastAmPm != ampmStr);
    bool dateChanged = (st.wDay != g_timeCache.lastDay || st.wMonth != g_timeCache.lastMonth || st.wYear != g_timeCache.lastYear);

    if (g_ampmTextBlock && ampmChanged) {
        g_ampmTextBlock.Text(ampmStr);
        if (g_macosAmPmShadowBlock) {
            g_macosAmPmShadowBlock.Text(ampmStr);
        }
        if (g_macosVectorAmPmShadowBlock) {
            g_macosVectorAmPmShadowBlock.Text(ampmStr);
        }
    }
    // Update the cache even when the current style renders AM/PM inside its
    // main text. Otherwise "ampmChanged" stays true and defeats dirty checking.
    g_timeCache.lastAmPm = ampmStr;

    if (g_settings.clockStyle == L"pixel") {
        if (g_pixelDigits) {
            int h1 = displayHour / 10;
            int h2 = displayHour % 10;
            int m1 = st.wMinute / 10;
            int m2 = st.wMinute % 10;

            SetPixelDigitValue((*g_pixelDigits)[0], h1);
            SetPixelDigitValue((*g_pixelDigits)[1], h2);
            SetPixelDigitValue((*g_pixelDigits)[2], m1);
            SetPixelDigitValue((*g_pixelDigits)[3], m2);

            if (g_settings.showSeconds) {
                int s1 = st.wSecond / 10;
                int s2 = st.wSecond % 10;
                SetPixelDigitValue((*g_pixelDigits)[4], s1);
                SetPixelDigitValue((*g_pixelDigits)[5], s2);
            }
        }
    } else if (g_settings.clockStyle == L"macos") {
        bool shouldUpdateTime = g_settings.showSeconds ? secondChanged : (minuteChanged || hourChanged);
        if (g_macosDigitSlots && (shouldUpdateTime || g_timeCache.lastDisplayHour == -1)) {
            UpdateMacOSVectorClock(displayHour, st.wMinute, st.wSecond, is12h);
        } else if (g_macosTimeTextBlock && (shouldUpdateTime || g_timeCache.lastMacosTime.empty())) {
            WCHAR timeBuf[32];
            if (is12h) {
                if (g_settings.showSeconds) {
                    swprintf_s(timeBuf, L"%d:%02d:%02d", displayHour, st.wMinute, st.wSecond);
                } else {
                    swprintf_s(timeBuf, L"%d:%02d", displayHour, st.wMinute);
                }
            } else {
                if (g_settings.showSeconds) {
                    swprintf_s(timeBuf, L"%02d:%02d:%02d", displayHour, st.wMinute, st.wSecond);
                } else {
                    swprintf_s(timeBuf, L"%02d:%02d", displayHour, st.wMinute);
                }
            }
            g_macosTimeTextBlock.Text(timeBuf);
            if (g_macosShadowTextBlock) {
                g_macosShadowTextBlock.Text(timeBuf);
            }
            g_timeCache.lastMacosTime = timeBuf;
        }

        if (g_macosDateTextBlock && (dateChanged || g_timeCache.lastMacosDate.empty())) {
            WCHAR dateBuf[128];
            if (GetDateFormatW(LOCALE_USER_DEFAULT, 0, &st, L"dddd, d MMMM", dateBuf, ARRAYSIZE(dateBuf)) == 0) {
                GetDateFormatW(LOCALE_USER_DEFAULT, DATE_LONGDATE, &st, nullptr, dateBuf, ARRAYSIZE(dateBuf));
            }
            g_macosDateTextBlock.Text(dateBuf);
            if (g_macosDateShadowBlock) {
                g_macosDateShadowBlock.Text(dateBuf);
            }
            g_timeCache.lastMacosDate = dateBuf;
        }
    } else if (IsMacosGlassStyle(g_settings.clockStyle)) {
        bool shouldUpdateTime = g_settings.showSeconds ? secondChanged : (minuteChanged || hourChanged);
        if (shouldUpdateTime || g_timeCache.lastDisplayHour == -1) {
            UpdateMacosGlassClock(displayHour, st.wMinute, st.wSecond, is12h);
        }

        if (g_macosVectorDateTextBlock && (dateChanged || g_timeCache.lastMacosVectorDate.empty())) {
            WCHAR dateBuf[128];
            if (GetDateFormatW(LOCALE_USER_DEFAULT, 0, &st, L"ddd MMM d", dateBuf, ARRAYSIZE(dateBuf)) == 0) {
                GetDateFormatW(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &st, nullptr, dateBuf, ARRAYSIZE(dateBuf));
            }
            g_macosVectorDateTextBlock.Text(dateBuf);
            if (g_macosVectorDateShadowBlock) {
                g_macosVectorDateShadowBlock.Text(dateBuf);
            }
            g_timeCache.lastMacosVectorDate = dateBuf;
        }
    } else if (IsVerticalStyle(g_settings.clockStyle)) {
        if (g_verticalHourPath || g_verticalMinPath) {
            UpdateVerticalVectorClock(displayHour, st.wMinute, hourChanged, minuteChanged);
        } else {
            if (g_verticalHourText && (hourChanged || g_timeCache.lastVerticalHour.empty())) {
                WCHAR hourBuf[8];
                swprintf_s(hourBuf, L"%02d", displayHour);
                g_verticalHourText.Text(hourBuf);
                if (g_verticalHourShadow) {
                    g_verticalHourShadow.Text(hourBuf);
                }
                g_timeCache.lastVerticalHour = hourBuf;
            }

            if (g_verticalMinText && (minuteChanged || g_timeCache.lastVerticalMin.empty())) {
                WCHAR minBuf[8];
                swprintf_s(minBuf, L"%02d", st.wMinute);
                g_verticalMinText.Text(minBuf);
                if (g_verticalMinShadow) {
                    g_verticalMinShadow.Text(minBuf);
                }
                g_timeCache.lastVerticalMin = minBuf;
            }
        }
    } else if (g_settings.clockStyle == L"ansiShadow") {
        if (g_ansiArtTextBlock && (hourChanged || minuteChanged || g_timeCache.lastAnsiBanner.empty())) {
            WCHAR timeBuf[16];
            if (is12h) {
                swprintf_s(timeBuf, L"%d:%02d", displayHour, st.wMinute);
            } else {
                swprintf_s(timeBuf, L"%02d:%02d", displayHour, st.wMinute);
            }
            std::wstring banner = BuildAnsiShadowBanner(timeBuf);
            SetAnsiShadowRuns(g_ansiArtTextBlock, banner, g_ansiPrimaryBrush, g_ansiShadowBrush);
            if (g_ansiShadowTextBlock) {
                g_ansiShadowTextBlock.Text(banner);
            }
            g_timeCache.lastAnsiBanner = banner;
        }

        if (g_secTextBlock && g_settings.showSeconds && secondChanged) {
            WCHAR secBuf[8];
            swprintf_s(secBuf, L":%02d", st.wSecond);
            g_secTextBlock.Text(secBuf);
        }

        if (g_ansiCursorTextBlock && secondChanged) {
            g_ansiCursorTextBlock.Opacity((st.wSecond % 2 == 0) ? 0.95 : 0.15);
        }
    } else {
        // Flip Clock, Retro Vintage, Cyberpunk HUD
        if (g_hourTextBlock && hourChanged) {
            WCHAR hourBuf[8];
            // Text-based 12-hour clocks omit the leading zero consistently.
            if (is12h) {
                swprintf_s(hourBuf, L"%d", displayHour);
            } else {
                swprintf_s(hourBuf, L"%02d", displayHour);
            }
            g_hourTextBlock.Text(hourBuf);
            if (g_hourBotTextBlock) {
                g_hourBotTextBlock.Text(hourBuf);
            }
        }

        if (g_minTextBlock && minuteChanged) {
            WCHAR minBuf[8];
            swprintf_s(minBuf, L"%02d", st.wMinute);
            g_minTextBlock.Text(minBuf);
            if (g_minBotTextBlock) {
                g_minBotTextBlock.Text(minBuf);
            }
        }

        if (g_secTextBlock && g_settings.showSeconds && secondChanged) {
            WCHAR secBuf[8];
            swprintf_s(secBuf, L"%02d", st.wSecond);
            g_secTextBlock.Text(secBuf);
            if (g_secBotTextBlock) {
                g_secBotTextBlock.Text(secBuf);
            }
        }

        // Cyberpunk HUD Tactical Separator Pulse
        if (g_settings.clockStyle == L"cyberpunk" && secondChanged) {
            bool pulseState = (st.wSecond % 2 == 0);
            if (g_cyberSlash1) {
                g_cyberSlash1.Opacity(pulseState ? 1.0 : 0.35);
            }
            if (g_cyberSlash2) {
                g_cyberSlash2.Opacity(pulseState ? 1.0 : 0.35);
            }
            if (g_cyberLiveLabel) {
                g_cyberLiveLabel.Opacity(pulseState ? 1.0 : 0.55);
            }
        }
    }

    // Update the date cache even when the current style has no date capsule.
    // Otherwise "dateChanged" stays true forever for the Sonoma style, which
    // would format and assign the date on every tick.
    if (dateChanged) {
        g_timeCache.lastDay = st.wDay;
        g_timeCache.lastMonth = st.wMonth;
        g_timeCache.lastYear = st.wYear;
    }

    if (g_dateTextBlock && g_settings.showDateCapsule && (dateChanged || g_timeCache.lastDateStr.empty())) {
        WCHAR dateBuf[128] = {0};
        bool isVertical = IsVerticalStyle(g_settings.clockStyle);
        bool formatted = false;
        if (isVertical) {
            // Preserves natural locale word order (e.g. "31 Ekim Cumartesi", "Saturday, October 31", "10æœˆ31æ—¥ æ˜ŸæœŸå…­")
            // by taking system long date and removing the redundant 4-digit year.
            WCHAR rawDate[128];
            if (GetDateFormatW(LOCALE_USER_DEFAULT, DATE_LONGDATE, &st, nullptr, rawDate, ARRAYSIZE(rawDate)) > 0) {
                WCHAR yearStr[16];
                swprintf_s(yearStr, L"%d", st.wYear);
                std::wstring s(rawDate);
                size_t pos = s.find(yearStr);
                if (pos != std::wstring::npos) {
                    size_t eraseStart = pos;
                    size_t eraseCount = wcslen(yearStr);
                    if (eraseStart + eraseCount < s.size() && (s[eraseStart + eraseCount] == L'å¹´' || s[eraseStart + eraseCount] == L'ë…„')) {
                        eraseCount++;
                    }
                    if (eraseStart + eraseCount + 3 <= s.size()) {
                        if (s.substr(eraseStart + eraseCount, 3) == L" Ð³." || s.substr(eraseStart + eraseCount, 3) == L" Ñ€.") {
                            eraseCount += 3;
                        }
                    }
                    if (eraseStart >= 2 && s[eraseStart - 2] == L',' && s[eraseStart - 1] == L' ') {
                        eraseStart -= 2;
                        eraseCount += 2;
                    } else if (eraseStart >= 1 && s[eraseStart - 1] == L' ') {
                        eraseStart -= 1;
                        eraseCount += 1;
                    } else if (eraseStart + eraseCount < s.size() && s[eraseStart + eraseCount] == L' ') {
                        eraseCount += 1;
                    }
                    s.erase(eraseStart, eraseCount);
                    while (!s.empty() && (s.front() == L' ' || s.front() == L',')) s.erase(s.begin());
                    while (!s.empty() && (s.back() == L' ' || s.back() == L',')) s.pop_back();
                }
                if (!s.empty()) {
                    wcsncpy_s(dateBuf, s.c_str(), _TRUNCATE);
                    formatted = true;
                }
            }
        }
        if (formatted ||
            GetDateFormatW(LOCALE_USER_DEFAULT, DATE_LONGDATE, &st, nullptr, dateBuf, ARRAYSIZE(dateBuf)) > 0) {
            g_dateTextBlock.Text(dateBuf);
            g_timeCache.lastDateStr = dateBuf;
        }
    }

    // Battery percentage and power status update
    if (g_batteryStatusText && g_settings.showBatteryStatus && (minuteChanged || g_timeCache.lastBatteryPct == -1)) {
        auto bInfo = GetCurrentBatteryInfo();
        if (bInfo.hasBattery) {
            if (bInfo.percentage != g_timeCache.lastBatteryPct || bInfo.isCharging != g_timeCache.lastIsCharging) {
                WCHAR bBuf[32];
                if (g_settings.clockStyle == L"cyberpunk") {
                    swprintf_s(bBuf, bInfo.isCharging ? L"PWR: %d%% [CHG]" : L"BAT: %d%%", bInfo.percentage);
                } else {
                    swprintf_s(bBuf, L"%d%%", bInfo.percentage);
                }
                g_batteryStatusText.Text(bBuf);
                if (g_batteryIconText) {
                    g_batteryIconText.Text(bInfo.isCharging ? L"âš¡ " : L"ðŸ”‹ ");
                    g_batteryIconText.Foreground(bInfo.isCharging 
                        ? wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(255, 252, 238, 10))
                        : wuxm::SolidColorBrush(wu::Colors::White()));
                }
                g_timeCache.lastBatteryPct = bInfo.percentage;
                g_timeCache.lastIsCharging = bInfo.isCharging;
            }
        }
    }

    g_timeCache.lastDisplayHour = displayHour;
    g_timeCache.lastMinute = st.wMinute;
    g_timeCache.lastSecond = st.wSecond;
}

// Build Single Flip Card Element (Two physically split upper/lower flaps with clean scissors-cut gap)
wuxc::Grid CreateFlipCard(double width, double height, double cornerRadius, double fontSize,
                          wuxc::TextBlock& outTopText, wuxc::TextBlock& outBotText,
                          const wchar_t* textName, bool isHourCard = false) {
    wuxc::Grid card;
    card.Width(width);
    card.Height(height);

    double seamGap = g_settings.flip.showSplitSeam ? 4.0 : 0.0;
    double halfHeight = (height - seamGap) / 2.0;
    double innerCutRadius = g_settings.flip.showSplitSeam ? 2.0 : 0.0;
    wu::Color digitColor = g_settings.flip.hasCustomDigitColor
        ? g_settings.flip.digitColor
        : wu::Colors::White();

    // Trim the TextBlock line box strictly to [capHeight, baseline] with equal
    // vertical padding for rounded glyph overshoot (e.g. 0, 8). With default
    // TextLineBounds::Full, Segoe UI Variable's full line box (~1.33 * fontSize)
    // exceeds cardHeight and gets top-clamped by XAML Grid layout, pushing
    // digits far below the split line. Tight bounds keep DesiredSize well inside
    // the card and align the digit midpoint to the exact card center.
    double verticalPad = fontSize * 0.04;

    // --- 1. TOP FLAP (upper half card & digits) ---
    wuxc::Grid topContainer;
    topContainer.Width(width);
    topContainer.Height(height);

    wuxm::RectangleGeometry topClip;
    topClip.Rect(winrt::Windows::Foundation::Rect{ 0.0f, 0.0f, (float)width, (float)halfHeight });
    topContainer.Clip(topClip);

    // Top flap acrylic body & border: rounded top corners, 2 px inner cut,
    // open bottom edge.
    wuxc::Border topFlap;
    topFlap.Width(width);
    topFlap.Height(halfHeight);
    topFlap.VerticalAlignment(wux::VerticalAlignment::Top);
    topFlap.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb((uint8_t)g_settings.glassOpacity, 255, 255, 255)));
    topFlap.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(80, 255, 255, 255)));
    topFlap.BorderThickness(wux::Thickness{ 1.5, 1.5, 1.5, 0.0 });
    topFlap.CornerRadius(wux::CornerRadiusHelper::FromRadii(cornerRadius, cornerRadius, innerCutRadius, innerCutRadius));
    topContainer.Children().Append(topFlap);

    // Top digit: centered in the card; the lower half is clipped at the split.
    wuxc::TextBlock topText;
    topText.Name(textName);
    topText.FontSize(fontSize);
    topText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Display"));
    topText.FontWeight(winrt::Windows::UI::Text::FontWeights::ExtraBold());
    topText.Foreground(wuxm::SolidColorBrush(digitColor));
    topText.HorizontalAlignment(wux::HorizontalAlignment::Center);
    topText.VerticalAlignment(wux::VerticalAlignment::Center);
    topText.TextLineBounds(wux::TextLineBounds::Tight);
    topText.Padding(wux::Thickness{ 0.0, verticalPad, 0.0, verticalPad });
    wuxd::Typography::SetNumeralAlignment(topText, wux::FontNumeralAlignment::Tabular);
    topContainer.Children().Append(topText);

    // AM/PM badge on the clock card (12-hour format, top-left of the top flap).
    if (isHourCard && g_settings.timeFormat == L"12h") {
        wuxc::Border ampmBadge;
        ampmBadge.HorizontalAlignment(wux::HorizontalAlignment::Left);
        ampmBadge.VerticalAlignment(wux::VerticalAlignment::Top);
        ampmBadge.Margin(wux::Thickness{ 14.0, 12.0, 0.0, 0.0 });
        ampmBadge.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(45, 255, 255, 255)));
        ampmBadge.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(75, 255, 255, 255)));
        ampmBadge.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
        ampmBadge.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(6.0));
        ampmBadge.Padding(wux::Thickness{ 7.0, 2.0, 7.0, 2.0 });

        wuxc::TextBlock ampmText;
        ampmText.Name(L"WindhawkFlipAmPmText");
        ampmText.FontSize(12.0);
        ampmText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
        ampmText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
        ampmText.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
        ampmBadge.Child(ampmText);

        topContainer.Children().Append(ampmBadge);
        g_ampmTextBlock = ampmText;
    }

    // --- 2. BOTTOM FLAP (lower half card & digits) ---
    wuxc::Grid botContainer;
    botContainer.Width(width);
    botContainer.Height(height);

    wuxm::RectangleGeometry botClip;
    botClip.Rect(winrt::Windows::Foundation::Rect{ 0.0f, (float)(halfHeight + seamGap), (float)width, (float)halfHeight });
    botContainer.Clip(botClip);

    // Bottom flap acrylic body & border: 2 px inner cut, rounded bottom
    // corners, open top edge.
    wuxc::Border bottomFlap;
    bottomFlap.Width(width);
    bottomFlap.Height(halfHeight);
    bottomFlap.VerticalAlignment(wux::VerticalAlignment::Bottom);
    bottomFlap.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb((uint8_t)g_settings.glassOpacity, 255, 255, 255)));
    bottomFlap.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(80, 255, 255, 255)));
    bottomFlap.BorderThickness(wux::Thickness{ 1.5, 0.0, 1.5, 1.5 });
    bottomFlap.CornerRadius(wux::CornerRadiusHelper::FromRadii(innerCutRadius, innerCutRadius, cornerRadius, cornerRadius));
    botContainer.Children().Append(bottomFlap);

    // Bottom digit: same center coordinates as the top digit; the upper half
    // is clipped at the split.
    std::wstring botName = std::wstring(textName) + L"_Bot";
    wuxc::TextBlock botText;
    botText.Name(botName);
    botText.FontSize(fontSize);
    botText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Display"));
    botText.FontWeight(winrt::Windows::UI::Text::FontWeights::ExtraBold());
    botText.Foreground(wuxm::SolidColorBrush(digitColor));
    botText.HorizontalAlignment(wux::HorizontalAlignment::Center);
    botText.VerticalAlignment(wux::VerticalAlignment::Center);
    botText.TextLineBounds(wux::TextLineBounds::Tight);
    botText.Padding(wux::Thickness{ 0.0, verticalPad, 0.0, verticalPad });
    wuxd::Typography::SetNumeralAlignment(botText, wux::FontNumeralAlignment::Tabular);
    botContainer.Children().Append(botText);

    card.Children().Append(topContainer);
    card.Children().Append(botContainer);

    outTopText = topText;
    outBotText = botText;
    return card;
}

// Build Flip Clock UI Element
wux::UIElement BuildFlipClockElement() {
    wuxc::Grid rootContainer;
    rootContainer.Name(L"WindhawkFlipClockContainer");
    ApplyAlignmentAndMargin(rootContainer);

    wuxc::StackPanel verticalLayout;
    verticalLayout.Orientation(wuxc::Orientation::Vertical);
    verticalLayout.HorizontalAlignment(wux::HorizontalAlignment::Center);

    wuxc::StackPanel cardsLayout;
    cardsLayout.Orientation(wuxc::Orientation::Horizontal);
    cardsLayout.HorizontalAlignment(wux::HorizontalAlignment::Center);
    cardsLayout.Spacing(22.0);

    // Near-square large chunky card proportions (aspect ratio ~0.99)
    double cardWidth = (double)g_settings.clockFontSize * 2.02;
    double cardHeight = (double)g_settings.clockFontSize * 2.05;
    double flipFontSize = (double)g_settings.clockFontSize * 1.72;
    double cornerRad = (g_settings.flip.cornerRadius >= 0) ? (double)g_settings.flip.cornerRadius : 22.0;

    // 1. Hour Card
    auto hourCard = CreateFlipCard(cardWidth, cardHeight, cornerRad, flipFontSize, g_hourTextBlock, g_hourBotTextBlock, L"WindhawkFlipHourText", true);
    cardsLayout.Children().Append(hourCard);

    // 2. Minute Card
    auto minCard = CreateFlipCard(cardWidth, cardHeight, cornerRad, flipFontSize, g_minTextBlock, g_minBotTextBlock, L"WindhawkFlipMinText", false);
    cardsLayout.Children().Append(minCard);

    // 3. Seconds Card (when Show Seconds is enabled)
    if (g_settings.showSeconds) {
        auto secCard = CreateFlipCard(cardWidth, cardHeight, cornerRad, flipFontSize, g_secTextBlock, g_secBotTextBlock, L"WindhawkFlipSecText", false);
        cardsLayout.Children().Append(secCard);
    }

    verticalLayout.Children().Append(cardsLayout);

    // Date Capsule
    if (g_settings.showDateCapsule) {
        wuxc::Border dateCapsule;
        dateCapsule.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(35, 255, 255, 255)));
        dateCapsule.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(60, 255, 255, 255)));
        dateCapsule.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
        dateCapsule.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(12.0));
        dateCapsule.Padding(wux::Thickness{ 20.0, 8.0, 20.0, 8.0 });
        dateCapsule.Margin(wux::Thickness{ 0.0, 18.0, 0.0, 0.0 });
        dateCapsule.HorizontalAlignment(wux::HorizontalAlignment::Center);

        wuxc::TextBlock dateText;
        dateText.Name(L"WindhawkFlipDateText");
        dateText.FontSize(18.0);
        dateText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
        dateText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
        dateText.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(240, 255, 255, 255)));
        dateText.HorizontalAlignment(wux::HorizontalAlignment::Center);

        dateCapsule.Child(dateText);
        verticalLayout.Children().Append(dateCapsule);
        g_dateTextBlock = dateText;
    }

    // Battery Capsule (if enabled and laptop battery present)
    if (g_settings.showBatteryStatus) {
        auto batteryCapsule = CreateBatteryCapsule(false);
        if (batteryCapsule) {
            verticalLayout.Children().Append(batteryCapsule);
        }
    }

    rootContainer.Children().Append(verticalLayout);
    UpdateTimeAndDate();

    return rootContainer;
}

// Build Single Vintage Flip Card Element (Retro Mechanical Airport/Station Solari Style)
wuxc::Grid CreateVintageFlipCard(double width, double height, double cornerRadius, double fontSize, wuxc::TextBlock& outText, const wchar_t* textName, bool isHourCard = false) {
    wuxc::Grid card;
    card.Width(width);
    card.Height(height);

    // Fliqlo matte charcoal black flap body (#0e0e0e) - frameless matte finish.
    wuxc::Border flapBackplate;
    flapBackplate.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(242, 14, 14, 14)));
    flapBackplate.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(cornerRadius));

    // Fliqlo Original Matte Light Silver Digit Typography (#b9b9b9 / rgb(185, 185, 185))
    wu::Color vintageDigitColor = g_settings.flip.hasCustomDigitColor
        ? g_settings.flip.digitColor
        : wu::ColorHelper::FromArgb(255, 185, 185, 185);
    wuxc::TextBlock cardText;
    cardText.Name(textName);
    cardText.FontSize(fontSize);
    cardText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Display"));
    cardText.FontWeight(winrt::Windows::UI::Text::FontWeights::ExtraBold());
    cardText.Foreground(wuxm::SolidColorBrush(vintageDigitColor));
    cardText.HorizontalAlignment(wux::HorizontalAlignment::Center);
    cardText.VerticalAlignment(wux::VerticalAlignment::Center);
    double verticalPad = fontSize * 0.04;
    cardText.TextLineBounds(wux::TextLineBounds::Tight);
    cardText.Padding(wux::Thickness{ 0.0, verticalPad, 0.0, verticalPad });
    wuxd::Typography::SetNumeralAlignment(cardText, wux::FontNumeralAlignment::Tabular);

    // Center Mechanical Split: Upper shadow + Lower light catch bevel + Side axle hinge clips
    wuxc::Grid splitSeam;
    splitSeam.Height(10.0);
    splitSeam.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    splitSeam.VerticalAlignment(wux::VerticalAlignment::Center);

    // Deep shadow groove centered exactly at card vertical midpoint (y = [4, 6] inside 10 px Grid)
    wuxs::Rectangle shadowGroove;
    shadowGroove.Height(2.0);
    shadowGroove.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    shadowGroove.VerticalAlignment(wux::VerticalAlignment::Center);
    shadowGroove.Fill(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(255, 0, 0, 0)));
    shadowGroove.Margin(wux::Thickness{ 4.0, 0.0, 4.0, 0.0 });

    // Subtle edge highlight on bottom flap immediately beneath the groove (y = [6, 7])
    wuxs::Rectangle bevelHighlight;
    bevelHighlight.Height(1.0);
    bevelHighlight.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    bevelHighlight.VerticalAlignment(wux::VerticalAlignment::Top);
    bevelHighlight.Fill(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(40, 255, 255, 255)));
    bevelHighlight.Margin(wux::Thickness{ 4.0, 6.0, 4.0, 0.0 });

    splitSeam.Children().Append(shadowGroove);
    splitSeam.Children().Append(bevelHighlight);

    // Left and Right Axle Clips (Mechanical hinge pins)
    wuxs::Rectangle leftClip;
    leftClip.Width(4.0);
    leftClip.Height(9.0);
    leftClip.RadiusX(1.0);
    leftClip.RadiusY(1.0);
    leftClip.HorizontalAlignment(wux::HorizontalAlignment::Left);
    leftClip.VerticalAlignment(wux::VerticalAlignment::Center);
    leftClip.Fill(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(240, 8, 8, 8)));

    wuxs::Rectangle rightClip;
    rightClip.Width(4.0);
    rightClip.Height(9.0);
    rightClip.RadiusX(1.0);
    rightClip.RadiusY(1.0);
    rightClip.HorizontalAlignment(wux::HorizontalAlignment::Right);
    rightClip.VerticalAlignment(wux::VerticalAlignment::Center);
    rightClip.Fill(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(240, 8, 8, 8)));

    splitSeam.Children().Append(leftClip);
    splitSeam.Children().Append(rightClip);

    card.Children().Append(flapBackplate);
    card.Children().Append(cardText);
    if (g_settings.flip.showSplitSeam) {
        card.Children().Append(splitSeam);
    }
    outText = cardText;

    // Vintage Mechanical AM/PM Tag on Hour Card (12h format)
    if (isHourCard && g_settings.timeFormat == L"12h") {
        wuxc::Border ampmBadge;
        ampmBadge.HorizontalAlignment(wux::HorizontalAlignment::Left);
        ampmBadge.VerticalAlignment(wux::VerticalAlignment::Top);
        ampmBadge.Margin(wux::Thickness{ 12.0, 10.0, 0.0, 0.0 });
        ampmBadge.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(245, 14, 14, 14)));
        ampmBadge.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(4.0));
        ampmBadge.Padding(wux::Thickness{ 6.0, 1.5, 6.0, 1.5 });

        wuxc::TextBlock ampmText;
        ampmText.Name(L"WindhawkVintageAmPmText");
        ampmText.FontSize(11.0);
        ampmText.FontFamily(wuxm::FontFamily(L"Consolas"));
        ampmText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
        ampmText.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
        ampmBadge.Child(ampmText);

        card.Children().Append(ampmBadge);
        g_ampmTextBlock = ampmText;
    }

    return card;
}

// Build Retro Vintage Flip Clock UI Element
wux::UIElement BuildVintageClockElement() {
    wuxc::Grid rootContainer;
    rootContainer.Name(L"WindhawkVintageClockContainer");
    ApplyAlignmentAndMargin(rootContainer);

    wuxc::StackPanel verticalLayout;
    verticalLayout.Orientation(wuxc::Orientation::Vertical);
    verticalLayout.HorizontalAlignment(wux::HorizontalAlignment::Center);

    wuxc::StackPanel cardsLayout;
    cardsLayout.Orientation(wuxc::Orientation::Horizontal);
    cardsLayout.HorizontalAlignment(wux::HorizontalAlignment::Center);
    cardsLayout.Spacing(20.0);

    // Near-square large chunky card proportions (aspect ratio ~0.99)
    double cardWidth = (double)g_settings.clockFontSize * 2.02;
    double cardHeight = (double)g_settings.clockFontSize * 2.05;
    double flipFontSize = (double)g_settings.clockFontSize * 1.72;
    double cornerRad = (g_settings.flip.cornerRadius >= 0) ? (double)g_settings.flip.cornerRadius : 18.0;

    // 1. Hour Card
    auto hourCard = CreateVintageFlipCard(cardWidth, cardHeight, cornerRad, flipFontSize, g_hourTextBlock, L"WindhawkVintageHourText", true);
    cardsLayout.Children().Append(hourCard);

    // 2. Minute Card
    auto minCard = CreateVintageFlipCard(cardWidth, cardHeight, cornerRad, flipFontSize, g_minTextBlock, L"WindhawkVintageMinText", false);
    cardsLayout.Children().Append(minCard);

    // 3. Seconds Card (when Show Seconds is enabled)
    if (g_settings.showSeconds) {
        auto secCard = CreateVintageFlipCard(cardWidth, cardHeight, cornerRad, flipFontSize, g_secTextBlock, L"WindhawkVintageSecText", false);
        cardsLayout.Children().Append(secCard);
    }

    verticalLayout.Children().Append(cardsLayout);

    // Vintage Date Plate (Fliqlo Matte Dark Style)
    if (g_settings.showDateCapsule) {
        wuxc::Border dateCapsule;
        dateCapsule.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(220, 14, 14, 14)));
        dateCapsule.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(8.0));
        dateCapsule.Padding(wux::Thickness{ 22.0, 7.0, 22.0, 7.0 });
        dateCapsule.Margin(wux::Thickness{ 0.0, 18.0, 0.0, 0.0 });
        dateCapsule.HorizontalAlignment(wux::HorizontalAlignment::Center);

        wuxc::TextBlock dateText;
        dateText.Name(L"WindhawkVintageDateText");
        dateText.FontSize(18.0);
        dateText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
        dateText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
        dateText.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(240, 185, 185, 185)));
        dateText.HorizontalAlignment(wux::HorizontalAlignment::Center);

        dateCapsule.Child(dateText);
        verticalLayout.Children().Append(dateCapsule);
        g_dateTextBlock = dateText;
    }

    // Battery Capsule (if enabled and laptop battery present)
    if (g_settings.showBatteryStatus) {
        auto batteryCapsule = CreateBatteryCapsule(false, true);
        if (batteryCapsule) {
            verticalLayout.Children().Append(batteryCapsule);
        }
    }

    rootContainer.Children().Append(verticalLayout);
    UpdateTimeAndDate();

    return rootContainer;
}

// Build Cyberpunk Sci-Fi HUD Terminal Clock Element (Authentic Netrunner / Tactical Cyberpunk HUD)
wux::UIElement BuildCyberpunkClockElement() {
    wuxc::Grid rootContainer;
    rootContainer.Name(L"WindhawkCyberpunkHUDContainer");
    ApplyAlignmentAndMargin(rootContainer);

    wuxc::StackPanel verticalLayout;
    verticalLayout.Orientation(wuxc::Orientation::Vertical);
    verticalLayout.HorizontalAlignment(wux::HorizontalAlignment::Center);

    // Resolve tactical palette based on user preset
    wu::Color colPrimary = wu::ColorHelper::FromArgb(255, 0, 245, 255);    // Electric Neon Cyan
    wu::Color colAccent1 = wu::ColorHelper::FromArgb(255, 252, 238, 10);   // Acid Yellow
    wu::Color colAccent2 = wu::ColorHelper::FromArgb(255, 255, 0, 128);    // Hot Magenta
    wu::Color colDigits  = wu::ColorHelper::FromArgb(255, 235, 252, 255);  // Electric White-Cyan
    if (g_settings.cyberpunk.colorPreset == L"matrix") {
        colPrimary = wu::ColorHelper::FromArgb(255, 0, 255, 136);
        colAccent1 = wu::ColorHelper::FromArgb(255, 180, 255, 120);
        colAccent2 = wu::ColorHelper::FromArgb(255, 0, 210, 106);
        colDigits  = wu::ColorHelper::FromArgb(255, 220, 255, 235);
    } else if (g_settings.cyberpunk.colorPreset == L"crimson") {
        colPrimary = wu::ColorHelper::FromArgb(255, 255, 176, 0);
        colAccent1 = wu::ColorHelper::FromArgb(255, 255, 45, 85);
        colAccent2 = wu::ColorHelper::FromArgb(255, 255, 120, 0);
        colDigits  = wu::ColorHelper::FromArgb(255, 255, 235, 235);
    } else if (g_settings.cyberpunk.colorPreset == L"violet") {
        colPrimary = wu::ColorHelper::FromArgb(255, 0, 245, 255);
        colAccent1 = wu::ColorHelper::FromArgb(255, 191, 90, 242);
        colAccent2 = wu::ColorHelper::FromArgb(255, 168, 85, 247);
        colDigits  = wu::ColorHelper::FromArgb(255, 242, 235, 255);
    }
    auto withAlpha = [](wu::Color c, uint8_t a) {
        return wu::ColorHelper::FromArgb(a, c.R, c.G, c.B);
    };

    // Outer Tactical HUD Bracket Frame
    wuxc::Grid hudFrame;
    hudFrame.HorizontalAlignment(wux::HorizontalAlignment::Center);
    hudFrame.VerticalAlignment(wux::VerticalAlignment::Center);

    // 1. Dark Obsidian Glass Chassis with Neon Edge
    wuxc::Border chassis;
    chassis.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb((uint8_t)g_settings.cyberpunk.chassisOpacity, 8, 10, 18)));
    chassis.BorderBrush(wuxm::SolidColorBrush(withAlpha(colPrimary, 130)));
    chassis.BorderThickness(wux::Thickness{ 1.5, 1.5, 1.5, 1.5 });
    chassis.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(6.0));
    chassis.Padding(wux::Thickness{ 32.0, 18.0, 32.0, 20.0 });

    wuxc::StackPanel hudContent;
    hudContent.Orientation(wuxc::Orientation::Vertical);
    hudContent.HorizontalAlignment(wux::HorizontalAlignment::Center);

    // --- TOP CYBER HEADER BAR ---
    if (g_settings.cyberpunk.showHeaderBar) {
        wuxc::Grid topBar;
        topBar.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        topBar.Margin(wux::Thickness{ 0.0, 0.0, 0.0, 14.0 });

        // Left Tag: [ SYS.LOC // TIME_SYNC ]
        wuxc::TextBlock topTag;
        topTag.Text(L"SYS.LOC // TIME_SYNC");
        topTag.FontSize(11.0);
        topTag.FontFamily(wuxm::FontFamily(L"Consolas"));
        topTag.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
        topTag.Foreground(wuxm::SolidColorBrush(withAlpha(colPrimary, 220)));
        topTag.HorizontalAlignment(wux::HorizontalAlignment::Left);
        topTag.VerticalAlignment(wux::VerticalAlignment::Center);

        // Right Telemetry Blocks: 3 Primary + 1 Accent1
        wuxc::StackPanel telemetryPills;
        telemetryPills.Orientation(wuxc::Orientation::Horizontal);
        telemetryPills.HorizontalAlignment(wux::HorizontalAlignment::Right);
        telemetryPills.VerticalAlignment(wux::VerticalAlignment::Center);

        wuxc::TextBlock liveLabel;
        liveLabel.Text(L"ONLINE ");
        liveLabel.FontSize(10.0);
        liveLabel.FontFamily(wuxm::FontFamily(L"Consolas"));
        liveLabel.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
        liveLabel.Foreground(wuxm::SolidColorBrush(withAlpha(colAccent1, 220)));
        liveLabel.VerticalAlignment(wux::VerticalAlignment::Center);
        telemetryPills.Children().Append(liveLabel);
        g_cyberLiveLabel = liveLabel;

        for (int i = 0; i < 3; i++) {
            wuxs::Rectangle pill;
            pill.Width(6.0);
            pill.Height(9.0);
            pill.RadiusX(1.0);
            pill.RadiusY(1.0);
            pill.Margin(wux::Thickness{ 2.0, 0.0, 0.0, 0.0 });
            pill.Fill(wuxm::SolidColorBrush(withAlpha(colPrimary, 230)));
            telemetryPills.Children().Append(pill);
        }
        wuxs::Rectangle yellowPill;
        yellowPill.Width(6.0);
        yellowPill.Height(9.0);
        yellowPill.RadiusX(1.0);
        yellowPill.RadiusY(1.0);
        yellowPill.Margin(wux::Thickness{ 2.0, 0.0, 0.0, 0.0 });
        yellowPill.Fill(wuxm::SolidColorBrush(withAlpha(colAccent1, 250)));
        telemetryPills.Children().Append(yellowPill);

        // Tactical laptop battery telemetry (if battery present)
        auto bInfo = GetCurrentBatteryInfo();
        if (g_settings.showBatteryStatus && bInfo.hasBattery) {
            wuxc::Border cyberBat;
            cyberBat.Background(wuxm::SolidColorBrush(withAlpha(colPrimary, 40)));
            cyberBat.BorderBrush(wuxm::SolidColorBrush(withAlpha(colPrimary, 90)));
            cyberBat.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
            cyberBat.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(3.0));
            cyberBat.Padding(wux::Thickness{ 6.0, 1.0, 6.0, 1.0 });
            cyberBat.Margin(wux::Thickness{ 6.0, 0.0, 0.0, 0.0 });
            cyberBat.VerticalAlignment(wux::VerticalAlignment::Center);

            wuxc::TextBlock batText;
            batText.Name(L"WindhawkCyberBatteryText");
            WCHAR bBuf[32];
            swprintf_s(bBuf, bInfo.isCharging ? L"PWR: %d%% [CHG]" : L"BAT: %d%%", bInfo.percentage);
            batText.Text(bBuf);
            batText.FontSize(9.5);
            batText.FontFamily(wuxm::FontFamily(L"Consolas"));
            batText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
            batText.Foreground(wuxm::SolidColorBrush(withAlpha(colPrimary, 240)));
            cyberBat.Child(batText);
            telemetryPills.Children().Append(cyberBat);
            g_batteryStatusText = batText;
        }

        topBar.Children().Append(topTag);
        topBar.Children().Append(telemetryPills);
        hudContent.Children().Append(topBar);

        // Top Header Divider
        wuxs::Rectangle headerDivider;
        headerDivider.Height(1.0);
        headerDivider.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        headerDivider.Fill(wuxm::SolidColorBrush(withAlpha(colPrimary, 70)));
        headerDivider.Margin(wux::Thickness{ 0.0, 0.0, 0.0, 16.0 });
        hudContent.Children().Append(headerDivider);
    }

    // --- CENTER DIGITS DISPLAY ---
    wuxc::StackPanel digitsPanel;
    digitsPanel.Orientation(wuxc::Orientation::Horizontal);
    digitsPanel.HorizontalAlignment(wux::HorizontalAlignment::Center);
    digitsPanel.VerticalAlignment(wux::VerticalAlignment::Center);

    double numFontSize = (double)g_settings.clockFontSize * 1.05;
    double digitBlockWidth = numFontSize * 1.28;

    // Hour
    wuxc::TextBlock hourText;
    hourText.Name(L"WindhawkCyberHourText");
    hourText.FontSize(numFontSize);
    hourText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Display"));
    hourText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
    hourText.Foreground(wuxm::SolidColorBrush(colDigits));
    hourText.Width(digitBlockWidth);
    hourText.TextAlignment(wux::TextAlignment::Center);
    wuxd::Typography::SetNumeralAlignment(hourText, wux::FontNumeralAlignment::Tabular);
    digitsPanel.Children().Append(hourText);
    g_hourTextBlock = hourText;

    // Slashes 1 (//)
    wuxc::TextBlock slash1;
    slash1.Text(L" // ");
    slash1.FontSize(numFontSize * 0.7);
    slash1.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Display"));
    slash1.FontWeight(winrt::Windows::UI::Text::FontWeights::Light());
    slash1.Foreground(wuxm::SolidColorBrush(withAlpha(colAccent1, 230)));
    slash1.VerticalAlignment(wux::VerticalAlignment::Center);
    slash1.Margin(wux::Thickness{ 4.0, 0.0, 4.0, 0.0 });
    digitsPanel.Children().Append(slash1);
    g_cyberSlash1 = slash1;

    // Minute
    wuxc::TextBlock minText;
    minText.Name(L"WindhawkCyberMinText");
    minText.FontSize(numFontSize);
    minText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Display"));
    minText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
    minText.Foreground(wuxm::SolidColorBrush(colDigits));
    minText.Width(digitBlockWidth);
    minText.TextAlignment(wux::TextAlignment::Center);
    wuxd::Typography::SetNumeralAlignment(minText, wux::FontNumeralAlignment::Tabular);
    digitsPanel.Children().Append(minText);
    g_minTextBlock = minText;

    // Seconds (if enabled)
    if (g_settings.showSeconds) {
        wuxc::TextBlock slash2;
        slash2.Text(L" // ");
        slash2.FontSize(numFontSize * 0.7);
        slash2.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Display"));
        slash2.FontWeight(winrt::Windows::UI::Text::FontWeights::Light());
        slash2.Foreground(wuxm::SolidColorBrush(withAlpha(colAccent2, 240)));
        slash2.VerticalAlignment(wux::VerticalAlignment::Center);
        slash2.Margin(wux::Thickness{ 4.0, 0.0, 4.0, 0.0 });
        digitsPanel.Children().Append(slash2);
        g_cyberSlash2 = slash2;

        wuxc::TextBlock secText;
        secText.Name(L"WindhawkCyberSecText");
        secText.FontSize(numFontSize);
        secText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Display"));
        secText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
        secText.Foreground(wuxm::SolidColorBrush(colDigits));
        secText.Width(digitBlockWidth);
        secText.TextAlignment(wux::TextAlignment::Center);
        wuxd::Typography::SetNumeralAlignment(secText, wux::FontNumeralAlignment::Tabular);
        digitsPanel.Children().Append(secText);
        g_secTextBlock = secText;
    }

    hudContent.Children().Append(digitsPanel);

    // Bottom Scanline Bar (Dotted / Segmented Laser Track)
    wuxs::Rectangle scanline;
    scanline.Height(2.0);
    scanline.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    scanline.Fill(wuxm::SolidColorBrush(withAlpha(colPrimary, 90)));
    scanline.Margin(wux::Thickness{ 0.0, 14.0, 0.0, 14.0 });
    hudContent.Children().Append(scanline);

    // --- BOTTOM TELEMETRY DATE & AM/PM BAR ---
    bool is12h = (g_settings.timeFormat == L"12h");
    if (g_settings.showDateCapsule || is12h) {
        wuxc::StackPanel bottomBar;
        bottomBar.Orientation(wuxc::Orientation::Horizontal);
        bottomBar.HorizontalAlignment(wux::HorizontalAlignment::Center);
        bottomBar.VerticalAlignment(wux::VerticalAlignment::Center);

        if (g_settings.showDateCapsule) {
            // Telemetry Tag Badge
            wuxc::Border tagBadge;
            tagBadge.Background(wuxm::SolidColorBrush(withAlpha(colAccent1, 235)));
            tagBadge.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(3.0));
            tagBadge.Padding(wux::Thickness{ 7.0, 2.0, 7.0, 2.0 });
            tagBadge.Margin(wux::Thickness{ 0.0, 0.0, 10.0, 0.0 });
            tagBadge.VerticalAlignment(wux::VerticalAlignment::Center);

            wuxc::TextBlock tagText;
            tagText.Text(L"DATE.LOG");
            tagText.FontSize(11.0);
            tagText.FontFamily(wuxm::FontFamily(L"Consolas"));
            tagText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
            tagText.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(255, 10, 12, 18))); // Deep Black
            tagBadge.Child(tagText);
            bottomBar.Children().Append(tagBadge);

            // Date String
            wuxc::TextBlock dateText;
            dateText.Name(L"WindhawkCyberDateText");
            dateText.FontSize(15.0);
            dateText.FontFamily(wuxm::FontFamily(L"Consolas"));
            dateText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
            dateText.Foreground(wuxm::SolidColorBrush(withAlpha(colPrimary, 240)));
            dateText.VerticalAlignment(wux::VerticalAlignment::Center);
            bottomBar.Children().Append(dateText);
            g_dateTextBlock = dateText;
        }

        if (is12h) {
            wuxc::Border ampmBadge;
            ampmBadge.Background(wuxm::SolidColorBrush(withAlpha(colPrimary, 50)));
            ampmBadge.BorderBrush(wuxm::SolidColorBrush(withAlpha(colPrimary, 180)));
            ampmBadge.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
            ampmBadge.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(4.0));
            ampmBadge.Padding(wux::Thickness{ 8.0, 2.5, 8.0, 2.5 });
            ampmBadge.Margin(wux::Thickness{ g_settings.showDateCapsule ? 12.0 : 0.0, 0.0, 0.0, 0.0 });
            ampmBadge.VerticalAlignment(wux::VerticalAlignment::Center);

            wuxc::TextBlock ampmText;
            ampmText.Name(L"WindhawkCyberAmPmText");
            ampmText.FontSize(12.0);
            ampmText.FontFamily(wuxm::FontFamily(L"Consolas"));
            ampmText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
            ampmText.Foreground(wuxm::SolidColorBrush(colPrimary));
            ampmBadge.Child(ampmText);
            bottomBar.Children().Append(ampmBadge);
            g_ampmTextBlock = ampmText;
        }

        hudContent.Children().Append(bottomBar);
    }

    chassis.Child(hudContent);
    hudFrame.Children().Append(chassis);

    // --- TACTICAL HUD CORNER ACCENTS (4 Tactical Chamfer Brackets) ---
    // 1. Top-Left L-bracket
    wuxc::Grid cornerTL;
    cornerTL.HorizontalAlignment(wux::HorizontalAlignment::Left);
    cornerTL.VerticalAlignment(wux::VerticalAlignment::Top);
    cornerTL.Margin(wux::Thickness{ -2.0, -2.0, 0.0, 0.0 });
    wuxs::Rectangle tlH;
    tlH.Width(16.0); tlH.Height(3.0);
    tlH.Fill(wuxm::SolidColorBrush(colAccent1));
    tlH.HorizontalAlignment(wux::HorizontalAlignment::Left);
    tlH.VerticalAlignment(wux::VerticalAlignment::Top);
    wuxs::Rectangle tlV;
    tlV.Width(3.0); tlV.Height(16.0);
    tlV.Fill(wuxm::SolidColorBrush(colAccent1));
    tlV.HorizontalAlignment(wux::HorizontalAlignment::Left);
    tlV.VerticalAlignment(wux::VerticalAlignment::Top);
    cornerTL.Children().Append(tlH);
    cornerTL.Children().Append(tlV);
    hudFrame.Children().Append(cornerTL);

    // 2. Top-Right Accent
    wuxc::Grid cornerTR;
    cornerTR.HorizontalAlignment(wux::HorizontalAlignment::Right);
    cornerTR.VerticalAlignment(wux::VerticalAlignment::Top);
    cornerTR.Margin(wux::Thickness{ 0.0, -2.0, -2.0, 0.0 });
    wuxs::Rectangle trH;
    trH.Width(16.0); trH.Height(3.0);
    trH.Fill(wuxm::SolidColorBrush(colAccent2));
    trH.HorizontalAlignment(wux::HorizontalAlignment::Right);
    trH.VerticalAlignment(wux::VerticalAlignment::Top);
    wuxs::Rectangle trV;
    trV.Width(3.0); trV.Height(16.0);
    trV.Fill(wuxm::SolidColorBrush(colAccent2));
    trV.HorizontalAlignment(wux::HorizontalAlignment::Right);
    trV.VerticalAlignment(wux::VerticalAlignment::Top);
    cornerTR.Children().Append(trH);
    cornerTR.Children().Append(trV);
    hudFrame.Children().Append(cornerTR);

    // 3. Bottom-Left Accent
    wuxc::Grid cornerBL;
    cornerBL.HorizontalAlignment(wux::HorizontalAlignment::Left);
    cornerBL.VerticalAlignment(wux::VerticalAlignment::Bottom);
    cornerBL.Margin(wux::Thickness{ -2.0, 0.0, 0.0, -2.0 });
    wuxs::Rectangle blH;
    blH.Width(16.0); blH.Height(3.0);
    blH.Fill(wuxm::SolidColorBrush(colPrimary));
    blH.HorizontalAlignment(wux::HorizontalAlignment::Left);
    blH.VerticalAlignment(wux::VerticalAlignment::Bottom);
    wuxs::Rectangle blV;
    blV.Width(3.0); blV.Height(16.0);
    blV.Fill(wuxm::SolidColorBrush(colPrimary));
    blV.HorizontalAlignment(wux::HorizontalAlignment::Left);
    blV.VerticalAlignment(wux::VerticalAlignment::Bottom);
    cornerBL.Children().Append(blH);
    cornerBL.Children().Append(blV);
    hudFrame.Children().Append(cornerBL);

    // 4. Bottom-Right Accent
    wuxc::Grid cornerBR;
    cornerBR.HorizontalAlignment(wux::HorizontalAlignment::Right);
    cornerBR.VerticalAlignment(wux::VerticalAlignment::Bottom);
    cornerBR.Margin(wux::Thickness{ 0.0, 0.0, -2.0, -2.0 });
    wuxs::Rectangle brH;
    brH.Width(16.0); brH.Height(3.0);
    brH.Fill(wuxm::SolidColorBrush(colPrimary));
    brH.HorizontalAlignment(wux::HorizontalAlignment::Right);
    brH.VerticalAlignment(wux::VerticalAlignment::Bottom);
    wuxs::Rectangle brV;
    brV.Width(3.0); brV.Height(16.0);
    brV.Fill(wuxm::SolidColorBrush(colPrimary));
    brV.HorizontalAlignment(wux::HorizontalAlignment::Right);
    brV.VerticalAlignment(wux::VerticalAlignment::Bottom);
    cornerBR.Children().Append(brH);
    cornerBR.Children().Append(brV);
    hudFrame.Children().Append(cornerBR);

    verticalLayout.Children().Append(hudFrame);
    rootContainer.Children().Append(verticalLayout);

    UpdateTimeAndDate();

    return rootContainer;
}

// Create a single LED dot shape (circle, square, or rounded square)
wuxs::Shape CreatePixelDot(double dotSize, const wuxm::Brush& fill) {
    if (g_settings.pixel.dotShape == L"square" || g_settings.pixel.dotShape == L"rounded") {
        wuxs::Rectangle rect;
        rect.Width(dotSize);
        rect.Height(dotSize);
        double rad = (g_settings.pixel.dotShape == L"rounded") ? (dotSize * 0.25) : 0.0;
        rect.RadiusX(rad);
        rect.RadiusY(rad);
        rect.Fill(fill);
        rect.HorizontalAlignment(wux::HorizontalAlignment::Center);
        rect.VerticalAlignment(wux::VerticalAlignment::Center);
        return rect;
    }
    wuxs::Ellipse dot;
    dot.Width(dotSize);
    dot.Height(dotSize);
    dot.Fill(fill);
    dot.HorizontalAlignment(wux::HorizontalAlignment::Center);
    dot.VerticalAlignment(wux::VerticalAlignment::Center);
    return dot;
}

// Build Pixel Digit Grid Helper (7 cols x 11 rows, 77 dots)
wuxc::Grid CreatePixelDigitGrid(PixelDigitGrid& digitRef, double dotSize, double spacing) {
    wuxc::Grid grid;
    for (int c = 0; c < 7; c++) {
        wuxc::ColumnDefinition colDef;
        colDef.Width(wux::GridLengthHelper::FromPixels(dotSize + spacing));
        grid.ColumnDefinitions().Append(colDef);
    }
    for (int r = 0; r < 11; r++) {
        wuxc::RowDefinition rowDef;
        rowDef.Height(wux::GridLengthHelper::FromPixels(dotSize + spacing));
        grid.RowDefinitions().Append(rowDef);
    }

    digitRef.dots.clear();
    digitRef.dots.reserve(77);

    for (int r = 0; r < 11; r++) {
        for (int c = 0; c < 7; c++) {
            wuxs::Shape dot = CreatePixelDot(dotSize, g_brushInactiveDot);
            wuxc::Grid::SetRow(dot, r);
            wuxc::Grid::SetColumn(dot, c);
            grid.Children().Append(dot);
            digitRef.dots.push_back(dot);
        }
    }
    return grid;
}

// Build Pixel Colon Helper (2 cols x 11 rows, 4 rows x 2 dots active per colon point)
wuxc::Grid CreatePixelColon(double dotSize, double spacing) {
    wuxc::Grid grid;
    for (int c = 0; c < 2; c++) {
        wuxc::ColumnDefinition colDef;
        colDef.Width(wux::GridLengthHelper::FromPixels(dotSize + spacing));
        grid.ColumnDefinitions().Append(colDef);
    }
    for (int r = 0; r < 11; r++) {
        wuxc::RowDefinition rowDef;
        rowDef.Height(wux::GridLengthHelper::FromPixels(dotSize + spacing));
        grid.RowDefinitions().Append(rowDef);
    }

    for (int r = 0; r < 11; r++) {
        for (int c = 0; c < 2; c++) {
            bool isColonDot = (r == 2 || r == 3 || r == 7 || r == 8);
            wuxs::Shape dot = CreatePixelDot(dotSize, isColonDot ? g_brushActiveDot : g_brushInactiveDot);
            wuxc::Grid::SetRow(dot, r);
            wuxc::Grid::SetColumn(dot, c);
            grid.Children().Append(dot);
        }
    }
    return grid;
}

// Build Retro Pixel / LED Dot Matrix Clock Element
wux::UIElement BuildPixelClockElement() {
    wuxc::Grid rootContainer;
    rootContainer.Name(L"WindhawkPixelClockContainer");
    ApplyAlignmentAndMargin(rootContainer);

    // High-contrast brushes: 100% active LED color, subtle 6% ambient inactive dots
    wu::Color ledCol = g_settings.pixel.ledColor;
    g_brushActiveDot = wuxm::SolidColorBrush(ledCol);
    g_brushInactiveDot = wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(15, ledCol.R, ledCol.G, ledCol.B));

    // Dark frosted acrylic backplate for perfect contrast on any wallpaper
    wuxc::Border darkBackplate;
    darkBackplate.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb((uint8_t)g_settings.pixel.backplateOpacity, 10, 14, 22)));
    darkBackplate.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(15, 255, 255, 255)));
    darkBackplate.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
    darkBackplate.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(20.0));
    darkBackplate.Padding(wux::Thickness{ 26.0, 24.0, 26.0, 24.0 });
    darkBackplate.HorizontalAlignment(wux::HorizontalAlignment::Center);

    wuxc::StackPanel verticalLayout;
    verticalLayout.Orientation(wuxc::Orientation::Vertical);
    verticalLayout.HorizontalAlignment(wux::HorizontalAlignment::Center);

    wuxc::StackPanel matrixLayout;
    matrixLayout.Orientation(wuxc::Orientation::Horizontal);
    matrixLayout.HorizontalAlignment(wux::HorizontalAlignment::Center);
    matrixLayout.VerticalAlignment(wux::VerticalAlignment::Center);

    // Scale dot size appropriately for 7x11 double-pixel thickness
    double dotSize = (double)g_settings.clockFontSize * 0.100;
    double spacing = dotSize * 0.35;
    double digitGap = dotSize * 1.3;
    double colonGap = dotSize * 1.0;

    auto& digits = g_pixelDigits.emplace();

    // H1 & H2
    auto h1 = CreatePixelDigitGrid(digits[0], dotSize, spacing);
    auto h2 = CreatePixelDigitGrid(digits[1], dotSize, spacing);
    h1.Margin(wux::Thickness{ 0.0, 0.0, digitGap, 0.0 });
    h2.Margin(wux::Thickness{ 0.0, 0.0, colonGap, 0.0 });
    matrixLayout.Children().Append(h1);
    matrixLayout.Children().Append(h2);

    // Colon 1 (between hours and minutes)
    auto colon1 = CreatePixelColon(dotSize, spacing);
    colon1.Margin(wux::Thickness{ 0.0, 0.0, colonGap, 0.0 });
    matrixLayout.Children().Append(colon1);

    // M1 & M2
    auto m1 = CreatePixelDigitGrid(digits[2], dotSize, spacing);
    auto m2 = CreatePixelDigitGrid(digits[3], dotSize, spacing);
    m1.Margin(wux::Thickness{ 0.0, 0.0, digitGap, 0.0 });
    matrixLayout.Children().Append(m1);
    matrixLayout.Children().Append(m2);

    // Optional Seconds (HH:MM:SS format at the same scale and alignment)
    if (g_settings.showSeconds) {
        m2.Margin(wux::Thickness{ 0.0, 0.0, colonGap, 0.0 });

        // Colon 2 (between minutes and seconds)
        auto colon2 = CreatePixelColon(dotSize, spacing);
        colon2.Margin(wux::Thickness{ 0.0, 0.0, colonGap, 0.0 });
        matrixLayout.Children().Append(colon2);

        // S1 & S2
        auto s1 = CreatePixelDigitGrid(digits[4], dotSize, spacing);
        auto s2 = CreatePixelDigitGrid(digits[5], dotSize, spacing);
        s1.Margin(wux::Thickness{ 0.0, 0.0, digitGap, 0.0 });
        matrixLayout.Children().Append(s1);
        matrixLayout.Children().Append(s2);
    }

    verticalLayout.Children().Append(matrixLayout);

    // Date & 12-Hour AM/PM Indicator Row (keeps LED dot matrix centered and symmetrical)
    bool is12h = (g_settings.timeFormat == L"12h");
    if (g_settings.showDateCapsule || is12h) {
        wuxc::StackPanel bottomInfoRow;
        bottomInfoRow.Orientation(wuxc::Orientation::Horizontal);
        bottomInfoRow.HorizontalAlignment(wux::HorizontalAlignment::Center);
        bottomInfoRow.VerticalAlignment(wux::VerticalAlignment::Center);
        bottomInfoRow.Margin(wux::Thickness{ 0.0, 22.0, 0.0, 0.0 });

        if (g_settings.showDateCapsule) {
            wuxc::TextBlock dateText;
            dateText.Name(L"WindhawkPixelDateText");
            dateText.FontSize(19.0);
            dateText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
            dateText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
            dateText.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(235, 255, 255, 255)));
            dateText.VerticalAlignment(wux::VerticalAlignment::Center);

            bottomInfoRow.Children().Append(dateText);
            g_dateTextBlock = dateText;
        }

        if (is12h) {
            wuxc::Border ampmBadge;
            ampmBadge.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(32, ledCol.R, ledCol.G, ledCol.B)));
            ampmBadge.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(115, ledCol.R, ledCol.G, ledCol.B)));
            ampmBadge.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
            ampmBadge.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(6.0));
            ampmBadge.Padding(wux::Thickness{ 8.0, 2.5, 8.0, 2.5 });
            ampmBadge.Margin(wux::Thickness{ g_settings.showDateCapsule ? 12.0 : 0.0, 0.0, 0.0, 0.0 });
            ampmBadge.VerticalAlignment(wux::VerticalAlignment::Center);

            wuxc::TextBlock ampmText;
            ampmText.Name(L"WindhawkPixelAmPmText");
            ampmText.FontSize(13.0);
            ampmText.FontFamily(wuxm::FontFamily(L"Consolas"));
            ampmText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
            ampmText.Foreground(wuxm::SolidColorBrush(ledCol));
            ampmBadge.Child(ampmText);
            bottomInfoRow.Children().Append(ampmBadge);
            g_ampmTextBlock = ampmText;
        }

        verticalLayout.Children().Append(bottomInfoRow);
    }

    // Battery Capsule (if enabled and laptop battery present)
    if (g_settings.showBatteryStatus) {
        auto batteryCapsule = CreateBatteryCapsule(false);
        if (batteryCapsule) {
            verticalLayout.Children().Append(batteryCapsule);
        }
    }

    if (g_settings.pixel.showBackplate) {
        darkBackplate.Child(verticalLayout);
        rootContainer.Children().Append(darkBackplate);
    } else {
        rootContainer.Children().Append(verticalLayout);
    }

    UpdateTimeAndDate();

    return rootContainer;
}

// ---------------------------------------------------------------------------
// Shared Liquid Glass Engine (Windows.UI.Composition Backdrop + Specular Rim)
// ---------------------------------------------------------------------------

enum GRAPHICS_EFFECT_PROPERTY_MAPPING {
    GRAPHICS_EFFECT_PROPERTY_MAPPING_UNKNOWN = 0,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT = 1,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORX = 2,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORY = 3,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORZ = 4,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORW = 5,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_RECT_TO_VECTOR4 = 6,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_RADIANS_TO_DEGREES = 7,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLORMATRIX_ALPHA_MODE = 8,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR3 = 9,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR4 = 10
};

struct IGraphicsEffectD2D1Interop : IUnknown {
    virtual HRESULT __stdcall GetEffectId(GUID* id) noexcept = 0;
    virtual HRESULT __stdcall GetNamedPropertyMapping(
        LPCWSTR name, UINT* index, GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept = 0;
    virtual HRESULT __stdcall GetPropertyCount(UINT* count) noexcept = 0;
    virtual HRESULT __stdcall GetProperty(UINT index, void** value) noexcept = 0;
    virtual HRESULT __stdcall GetSource(UINT index, void** source) noexcept = 0;
    virtual HRESULT __stdcall GetSourceCount(UINT* count) noexcept = 0;
};

namespace winrt::impl {
    template <>
    inline constexpr winrt::guid guid_v<IGraphicsEffectD2D1Interop>{
        0x2FC57384, 0xA068, 0x44D7, { 0xA3, 0x31, 0x30, 0x98, 0x2F, 0xCF, 0x71, 0x77 }
    };
}

// Inline effect CLSIDs (avoids external -ldxguid/-ld2d1 symbol linkage)
static constexpr GUID kClsidD2D1GaussianBlur = {
    0x1feb6d69, 0x2fe6, 0x4ac9, { 0x8c, 0x58, 0x1d, 0x7f, 0x93, 0xe7, 0xa6, 0xa5 }
};
static constexpr GUID kClsidD2D1Saturation = {
    0x5cb2d9cf, 0x327d, 0x459f, { 0xa0, 0xce, 0x40, 0xc0, 0xb2, 0x08, 0x6b, 0xf7 }
};

struct GlassGaussianBlurEffect : winrt::implements<
    GlassGaussianBlurEffect,
    wge::IGraphicsEffect,
    wge::IGraphicsEffectSource,
    IGraphicsEffectD2D1Interop>
{
    winrt::hstring m_name{ L"GlassBlur" };
    float m_blurAmount = 8.0f;
    wge::IGraphicsEffectSource m_source{ nullptr };

    GlassGaussianBlurEffect(float blurAmount, wge::IGraphicsEffectSource const& source)
        : m_blurAmount(blurAmount), m_source(source) {}

    winrt::hstring Name() const { return m_name; }
    void Name(winrt::hstring const& value) { m_name = value; }

    HRESULT __stdcall GetEffectId(GUID* id) noexcept override {
        if (!id) return E_POINTER;
        *id = kClsidD2D1GaussianBlur;
        return S_OK;
    }

    HRESULT __stdcall GetNamedPropertyMapping(
        LPCWSTR name, UINT* index, GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!name || !index || !mapping) return E_POINTER;
        if (wcscmp(name, L"BlurAmount") == 0) {
            *index = D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION;
            *mapping = GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT __stdcall GetPropertyCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = 3;
        return S_OK;
    }

    HRESULT __stdcall GetProperty(UINT index, void** value) noexcept override {
        if (!value) return E_POINTER;
        *value = nullptr;
        try {
            winrt::Windows::Foundation::IInspectable pv{ nullptr };
            if (index == D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION) {
                pv = winrt::Windows::Foundation::PropertyValue::CreateSingle(m_blurAmount);
            } else if (index == D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION) {
                pv = winrt::Windows::Foundation::PropertyValue::CreateUInt32(1u); // Balanced
            } else if (index == D2D1_GAUSSIANBLUR_PROP_BORDER_MODE) {
                pv = winrt::Windows::Foundation::PropertyValue::CreateUInt32((uint32_t)D2D1_BORDER_MODE_HARD);
            } else {
                return E_INVALIDARG;
            }
            *value = winrt::detach_abi(pv);
            return S_OK;
        } catch (...) {
            return E_FAIL;
        }
    }

    HRESULT __stdcall GetSource(UINT index, void** source) noexcept override {
        if (!source) return E_POINTER;
        *source = nullptr;
        if (index != 0 || !m_source) return E_INVALIDARG;
        wge::IGraphicsEffectSource copy = m_source;
        *source = winrt::detach_abi(copy);
        return S_OK;
    }

    HRESULT __stdcall GetSourceCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = 1;
        return S_OK;
    }
};

struct GlassSaturationEffect : winrt::implements<
    GlassSaturationEffect,
    wge::IGraphicsEffect,
    wge::IGraphicsEffectSource,
    IGraphicsEffectD2D1Interop>
{
    winrt::hstring m_name{ L"GlassSat" };
    float m_saturation = 1.25f;
    wge::IGraphicsEffectSource m_source{ nullptr };

    GlassSaturationEffect(float saturation, wge::IGraphicsEffectSource const& source)
        : m_saturation(saturation), m_source(source) {}

    winrt::hstring Name() const { return m_name; }
    void Name(winrt::hstring const& value) { m_name = value; }

    HRESULT __stdcall GetEffectId(GUID* id) noexcept override {
        if (!id) return E_POINTER;
        *id = kClsidD2D1Saturation;
        return S_OK;
    }

    HRESULT __stdcall GetNamedPropertyMapping(
        LPCWSTR name, UINT* index, GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!name || !index || !mapping) return E_POINTER;
        if (wcscmp(name, L"Saturation") == 0) {
            *index = 0; // D2D1_SATURATION_PROP_SATURATION
            *mapping = GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT __stdcall GetPropertyCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = 1;
        return S_OK;
    }

    HRESULT __stdcall GetProperty(UINT index, void** value) noexcept override {
        if (!value) return E_POINTER;
        *value = nullptr;
        if (index != 0) return E_INVALIDARG;
        try {
            auto pv = winrt::Windows::Foundation::PropertyValue::CreateSingle(m_saturation);
            *value = winrt::detach_abi(pv);
            return S_OK;
        } catch (...) {
            return E_FAIL;
        }
    }

    HRESULT __stdcall GetSource(UINT index, void** source) noexcept override {
        if (!source) return E_POINTER;
        *source = nullptr;
        if (index != 0 || !m_source) return E_INVALIDARG;
        wge::IGraphicsEffectSource copy = m_source;
        *source = winrt::detach_abi(copy);
        return S_OK;
    }

    HRESULT __stdcall GetSourceCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = 1;
        return S_OK;
    }
};

inline int GetEffectiveLiquidGlass(const std::wstring& style) {
    if (g_settings.minimalist.liquidGlass >= 0) {
        return g_settings.minimalist.liquidGlass;
    }
    return (style == L"macos") ? 80 : 85;
}

inline uint8_t LerpByte(int a, int b, double t) {
    int v = (int)std::lround((double)a + ((double)b - (double)a) * t);
    if (v < 0) v = 0;
    if (v > 255) v = 255;
    return (uint8_t)v;
}

wuxm::Brush CreateLiquidGlassFillBrush(wu::Color baseColor, int glassLevel) {
    if (glassLevel <= 0) {
        return wuxm::SolidColorBrush(baseColor);
    }

    double t = (double)glassLevel / 100.0; // 0 = solid, 1 = ultra crystal glass
    // 4-stop lens-like glass gradient: crisp top-left catchlight -> crystal clear core -> soft bottom caustic bounce
    uint8_t a0 = LerpByte(baseColor.A, 150, t);
    uint8_t a1 = LerpByte(baseColor.A, 34, t);
    uint8_t a2 = LerpByte(baseColor.A, 44, t);
    uint8_t a3 = LerpByte(baseColor.A, 120, t);

    uint8_t rHi = LerpByte(baseColor.R, 255, 0.45 * t);
    uint8_t gHi = LerpByte(baseColor.G, 255, 0.45 * t);
    uint8_t bHi = LerpByte(baseColor.B, 255, 0.45 * t);

    wuxm::LinearGradientBrush grad;
    grad.StartPoint({ 0.0f, 0.0f });
    grad.EndPoint({ 1.0f, 1.0f });

    wuxm::GradientStop s0;
    s0.Offset(0.0);
    s0.Color(wu::ColorHelper::FromArgb(a0, rHi, gHi, bHi));

    wuxm::GradientStop s1;
    s1.Offset(0.28);
    s1.Color(wu::ColorHelper::FromArgb(a1, baseColor.R, baseColor.G, baseColor.B));

    wuxm::GradientStop s2;
    s2.Offset(0.72);
    s2.Color(wu::ColorHelper::FromArgb(a2, baseColor.R, baseColor.G, baseColor.B));

    wuxm::GradientStop s3;
    s3.Offset(1.0);
    s3.Color(wu::ColorHelper::FromArgb(a3, rHi, gHi, bHi));

    grad.GradientStops().Append(s0);
    grad.GradientStops().Append(s1);
    grad.GradientStops().Append(s2);
    grad.GradientStops().Append(s3);
    return grad;
}

wuxm::Brush CreateLiquidGlassRimBrush(wu::Color baseColor, int glassLevel) {
    double t = (double)glassLevel / 100.0;
    uint8_t rHi = LerpByte(baseColor.R, 255, 0.80);
    uint8_t gHi = LerpByte(baseColor.G, 255, 0.80);
    uint8_t bHi = LerpByte(baseColor.B, 255, 0.80);

    uint8_t aTop = (uint8_t)std::clamp((int)std::lround(155.0 + 100.0 * t), 0, 255);
    uint8_t aMid = (uint8_t)std::clamp((int)std::lround(55.0 + 40.0 * t), 0, 125);
    uint8_t aBot = (uint8_t)std::clamp((int)std::lround(115.0 + 105.0 * t), 0, 225);

    wuxm::LinearGradientBrush rim;
    rim.StartPoint({ 0.0f, 0.0f });
    rim.EndPoint({ 1.0f, 1.0f });

    wuxm::GradientStop s0;
    s0.Offset(0.0);
    s0.Color(wu::ColorHelper::FromArgb(aTop, rHi, gHi, bHi));

    wuxm::GradientStop s1;
    s1.Offset(0.46);
    s1.Color(wu::ColorHelper::FromArgb(aMid, baseColor.R, baseColor.G, baseColor.B));

    wuxm::GradientStop s2;
    s2.Offset(1.0);
    s2.Color(wu::ColorHelper::FromArgb(aBot, rHi, gHi, bHi));

    rim.GradientStops().Append(s0);
    rim.GradientStops().Append(s1);
    rim.GradientStops().Append(s2);
    return rim;
}

wuc::CompositionBrush CreateBlurredBackdropBrush(wuc::Compositor const& compositor, int glassLevel) {
    float t = (float)glassLevel / 100.0f;
    float blurRadius = 3.5f + 13.5f * t;
    float saturation = 1.12f + 0.30f * t;

    try {
        wuc::CompositionEffectSourceParameter sourceParam(L"Backdrop");
        auto blurEffect = winrt::make<GlassGaussianBlurEffect>(blurRadius, sourceParam);
        auto satEffect = winrt::make<GlassSaturationEffect>(saturation, blurEffect);
        auto factory = compositor.CreateEffectFactory(satEffect);
        if (factory) {
            auto effectBrush = factory.CreateBrush();
            if (effectBrush) {
                effectBrush.SetSourceParameter(L"Backdrop", compositor.CreateBackdropBrush());
                return effectBrush;
            }
        }
    } catch (...) {
        Wh_Log(L"Liquid Glass D2D1 effect graph unavailable; falling back to raw backdrop.");
    }

    try {
        return compositor.CreateBackdropBrush();
    } catch (...) {
        return nullptr;
    }
}

GlassEffectHost AttachLiquidGlassBackdrop(
    wuxc::Grid& hostGrid,
    wuc::CompositionBrush const& alphaMask,
    int glassLevel,
    bool showShadow,
    float shadowBlur = 18.0f,
    float shadowOffsetY = 4.0f)
{
    GlassEffectHost result;
    if (!hostGrid || !alphaMask || (glassLevel <= 0 && !showShadow)) {
        return result;
    }

    try {
        auto hostVisual = wuxh::ElementCompositionPreview::GetElementVisual(hostGrid);
        auto compositor = hostVisual.Compositor();
        auto container = compositor.CreateContainerVisual();
        container.RelativeSizeAdjustment({ 1.0f, 1.0f });

        if (showShadow) {
            auto dropShadow = compositor.CreateDropShadow();
            dropShadow.Color(wu::ColorHelper::FromArgb(165, 0, 0, 0));
            dropShadow.BlurRadius(shadowBlur);
            dropShadow.Opacity(0.85f);
            dropShadow.Offset({ 0.0f, shadowOffsetY, 0.0f });
            dropShadow.Mask(alphaMask);

            auto shadowVisual = compositor.CreateSpriteVisual();
            shadowVisual.RelativeSizeAdjustment({ 1.0f, 1.0f });
            shadowVisual.Shadow(dropShadow);
            container.Children().InsertAtBottom(shadowVisual);
            result.dropShadow = dropShadow;
        }

        if (glassLevel > 0) {
            float t = (float)glassLevel / 100.0f;
            auto backdrop = CreateBlurredBackdropBrush(compositor, glassLevel);
            if (backdrop) {
                auto maskBrush = compositor.CreateMaskBrush();
                maskBrush.Source(backdrop);
                maskBrush.Mask(alphaMask);

                auto glassVisual = compositor.CreateSpriteVisual();
                glassVisual.RelativeSizeAdjustment({ 1.0f, 1.0f });
                glassVisual.Opacity(0.70f + 0.30f * t);
                glassVisual.Brush(maskBrush);
                container.Children().InsertAtTop(glassVisual);
                result.maskBrush = maskBrush;
            }
        }

        wuxh::ElementCompositionPreview::SetElementChildVisual(hostGrid, container);
        result.host = hostGrid;
        if (!g_glassEffectHosts) {
            g_glassEffectHosts.emplace();
        }
        g_glassEffectHosts->push_back(result);
    } catch (...) {
        Wh_Log(L"Failed to attach Liquid Glass Composition visual.");
    }

    return result;
}

// ---------------------------------------------------------------------------
// DirectWrite Vector Glyph-to-PathGeometry Engine
// Converts any installed Windows font's glyphs into exact XAML PathGeometry
// outlines so Sonoma and Vertical Clocks share the same genuine Liquid Glass
// (Fill + specular Stroke rim + CompositionBackdropBrush) pipeline as macOS Liquid Glass.
// ---------------------------------------------------------------------------

winrt::com_ptr<IDWriteFactory> GetSharedDWriteFactory() {
    winrt::com_ptr<IDWriteFactory> factory;
    HRESULT hr = DWriteCreateFactory(
        DWRITE_FACTORY_TYPE_SHARED,
        __uuidof(IDWriteFactory),
        reinterpret_cast<IUnknown**>(factory.put()));
    return SUCCEEDED(hr) ? factory : nullptr;
}

winrt::com_ptr<ID2D1Factory> CreateD2D1Factory() {
    winrt::com_ptr<ID2D1Factory> factory;
    HRESULT hr = D2D1CreateFactory(
        D2D1_FACTORY_TYPE_MULTI_THREADED,
        __uuidof(ID2D1Factory),
        nullptr,
        reinterpret_cast<void**>(factory.put()));
    return SUCCEEDED(hr) ? factory : nullptr;
}

class XamlPathGeometrySink final : public IDWriteGeometrySink {
public:
    XamlPathGeometrySink(wuxm::PathGeometry const& geometry, float offsetX, float offsetY)
        : m_geometry(geometry), m_offsetX(offsetX), m_offsetY(offsetY) {}

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) override {
        if (!ppvObject) return E_POINTER;
        if (riid == __uuidof(IUnknown) ||
            riid == __uuidof(ID2D1SimplifiedGeometrySink) ||
            riid == __uuidof(IDWriteGeometrySink)) {
            *ppvObject = static_cast<IDWriteGeometrySink*>(this);
            return S_OK;
        }
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }

    ULONG STDMETHODCALLTYPE AddRef() override { return 1; }
    ULONG STDMETHODCALLTYPE Release() override { return 1; }

    void STDMETHODCALLTYPE SetFillMode(D2D1_FILL_MODE fillMode) noexcept override {
        try {
            m_geometry.FillRule(fillMode == D2D1_FILL_MODE_WINDING
                ? wuxm::FillRule::Nonzero
                : wuxm::FillRule::EvenOdd);
        } catch (...) {}
    }

    void STDMETHODCALLTYPE SetSegmentFlags(D2D1_PATH_SEGMENT) noexcept override {}

    void STDMETHODCALLTYPE BeginFigure(D2D1_POINT_2F startPoint, D2D1_FIGURE_BEGIN figureBegin) noexcept override {
        try {
            m_currentFigure = wuxm::PathFigure();
            m_currentFigure.StartPoint({ startPoint.x + m_offsetX, startPoint.y + m_offsetY });
            m_currentFigure.IsFilled(figureBegin == D2D1_FIGURE_BEGIN_FILLED);
        } catch (...) {
            m_currentFigure = nullptr;
        }
    }

    void STDMETHODCALLTYPE AddLines(const D2D1_POINT_2F* points, UINT32 pointsCount) noexcept override {
        if (!m_currentFigure || !points) return;
        try {
            auto segs = m_currentFigure.Segments();
            for (UINT32 i = 0; i < pointsCount; ++i) {
                wuxm::LineSegment seg;
                seg.Point({ points[i].x + m_offsetX, points[i].y + m_offsetY });
                segs.Append(seg);
            }
        } catch (...) {}
    }

    void STDMETHODCALLTYPE AddBeziers(const D2D1_BEZIER_SEGMENT* beziers, UINT32 beziersCount) noexcept override {
        if (!m_currentFigure || !beziers) return;
        try {
            auto segs = m_currentFigure.Segments();
            for (UINT32 i = 0; i < beziersCount; ++i) {
                wuxm::BezierSegment seg;
                seg.Point1({ beziers[i].point1.x + m_offsetX, beziers[i].point1.y + m_offsetY });
                seg.Point2({ beziers[i].point2.x + m_offsetX, beziers[i].point2.y + m_offsetY });
                seg.Point3({ beziers[i].point3.x + m_offsetX, beziers[i].point3.y + m_offsetY });
                segs.Append(seg);
            }
        } catch (...) {}
    }

    void STDMETHODCALLTYPE EndFigure(D2D1_FIGURE_END figureEnd) noexcept override {
        if (!m_currentFigure) return;
        try {
            m_currentFigure.IsClosed(figureEnd == D2D1_FIGURE_END_CLOSED);
            m_geometry.Figures().Append(m_currentFigure);
        } catch (...) {}
        m_currentFigure = nullptr;
    }

    HRESULT STDMETHODCALLTYPE Close() noexcept override { return S_OK; }

private:
    wuxm::PathGeometry m_geometry;
    wuxm::PathFigure m_currentFigure{ nullptr };
    float m_offsetX = 0.0f;
    float m_offsetY = 0.0f;
};

DWriteFontContext CreateDWriteFontContext(
    const wchar_t* fontFamilyName,
    uint16_t weight,
    double emSize,
    int charSpacing = 0)
{
    DWriteFontContext ctx;
    ctx.emSize = emSize;

    auto factory = GetSharedDWriteFactory();
    if (!factory) return ctx;

    winrt::com_ptr<IDWriteFontCollection> collection;
    if (FAILED(factory->GetSystemFontCollection(collection.put(), FALSE)) || !collection) {
        return ctx;
    }

    UINT32 familyIndex = 0;
    BOOL exists = FALSE;
    const wchar_t* candidates[] = {
        fontFamilyName,
        L"Segoe UI Variable Display",
        L"Segoe UI"
    };
    for (const wchar_t* name : candidates) {
        if (!name || !*name) continue;
        if (SUCCEEDED(collection->FindFamilyName(name, &familyIndex, &exists)) && exists) {
            break;
        }
    }
    if (!exists) {
        familyIndex = 0;
    }

    winrt::com_ptr<IDWriteFontFamily> family;
    if (FAILED(collection->GetFontFamily(familyIndex, family.put())) || !family) {
        return ctx;
    }

    winrt::com_ptr<IDWriteFont> font;
    if (FAILED(family->GetFirstMatchingFont(
            static_cast<DWRITE_FONT_WEIGHT>(weight),
            DWRITE_FONT_STRETCH_NORMAL,
            DWRITE_FONT_STYLE_NORMAL,
            font.put())) || !font) {
        return ctx;
    }

    if (FAILED(font->CreateFontFace(ctx.fontFace.put())) || !ctx.fontFace) {
        return ctx;
    }

    DWRITE_FONT_METRICS fm{};
    ctx.fontFace->GetMetrics(&fm);
    ctx.designUnitsPerEm = (fm.designUnitsPerEm > 0) ? (double)fm.designUnitsPerEm : 2048.0;
    double scale = ctx.emSize / ctx.designUnitsPerEm;

    ctx.capHeightDip = (fm.capHeight > 0 ? (double)fm.capHeight : (double)fm.ascent * 0.72) * scale;
    ctx.padX = std::max(8.0, ctx.emSize * 0.08);
    ctx.padY = std::max(10.0, ctx.emSize * 0.10);
    ctx.slotH = ctx.capHeightDip + 2.0 * ctx.padY;
    ctx.baselineY = ctx.padY + ctx.capHeightDip;
    ctx.extraCharSpacingDip = (double)charSpacing * ctx.emSize / 1000.0;

    // Measure '0'..'9' for tabular advance and ':' for colon advance
    UINT32 digitCodepoints[10];
    UINT16 digitGlyphs[10]{};
    DWRITE_GLYPH_METRICS digitMetrics[10]{};
    for (int i = 0; i < 10; ++i) digitCodepoints[i] = (UINT32)(L'0' + i);
    if (SUCCEEDED(ctx.fontFace->GetGlyphIndices(digitCodepoints, 10, digitGlyphs)) &&
        SUCCEEDED(ctx.fontFace->GetDesignGlyphMetrics(digitGlyphs, 10, digitMetrics, FALSE))) {
        double maxAdv = 0.0;
        for (int i = 0; i < 10; ++i) {
            maxAdv = std::max(maxAdv, (double)digitMetrics[i].advanceWidth * scale);
        }
        ctx.tabularAdvanceDip = (maxAdv > 1.0) ? maxAdv : (ctx.emSize * 0.56);
    } else {
        ctx.tabularAdvanceDip = ctx.emSize * 0.56;
    }

    UINT32 colonCp = (UINT32)L':';
    UINT16 colonGlyph = 0;
    DWRITE_GLYPH_METRICS colonMetric{};
    if (SUCCEEDED(ctx.fontFace->GetGlyphIndices(&colonCp, 1, &colonGlyph)) &&
        SUCCEEDED(ctx.fontFace->GetDesignGlyphMetrics(&colonGlyph, 1, &colonMetric, FALSE)) &&
        colonMetric.advanceWidth > 0) {
        ctx.colonAdvanceDip = (double)colonMetric.advanceWidth * scale;
    } else {
        ctx.colonAdvanceDip = ctx.emSize * 0.25;
    }

    ctx.d2dFactory = CreateD2D1Factory();
    ctx.valid = true;
    return ctx;
}

// Extracts a glyph run and runs Direct2D Outline() to merge overlapping variable-font
// contours (e.g., Bahnschrift '4') so stroked Liquid Glass rims have zero internal seams.
void ExtractCleanGlyphRunToXaml(
    IDWriteFontFace* fontFace,
    ID2D1Factory* d2dFactory,
    FLOAT emSize,
    const UINT16* glyphIndices,
    const FLOAT* glyphAdvances,
    const DWRITE_GLYPH_OFFSET* glyphOffsets,
    UINT32 glyphCount,
    wuxm::PathGeometry const& outGeom,
    float offsetX,
    float offsetY)
{
    XamlPathGeometrySink xamlSink(outGeom, offsetX, offsetY);

    if (d2dFactory) {
        winrt::com_ptr<ID2D1PathGeometry> d2dPath;
        if (SUCCEEDED(d2dFactory->CreatePathGeometry(d2dPath.put())) && d2dPath) {
            winrt::com_ptr<ID2D1GeometrySink> d2dSink;
            if (SUCCEEDED(d2dPath->Open(d2dSink.put())) && d2dSink) {
                HRESULT hrGlyph = fontFace->GetGlyphRunOutline(
                    emSize, glyphIndices, glyphAdvances, glyphOffsets, glyphCount,
                    FALSE, FALSE, d2dSink.get());
                HRESULT hrClose = d2dSink->Close();
                if (SUCCEEDED(hrGlyph) && SUCCEEDED(hrClose)) {
                    if (SUCCEEDED(d2dPath->Outline(nullptr, &xamlSink))) {
                        return;
                    }
                }
            }
        }
    }

    // Fallback: emit directly if Direct2D Outline() is unavailable
    fontFace->GetGlyphRunOutline(
        emSize, glyphIndices, glyphAdvances, glyphOffsets, glyphCount,
        FALSE, FALSE, &xamlSink);
}

wuxm::PathGeometry BuildDWriteSingleGlyphGeometry(
    const DWriteFontContext& ctx,
    wchar_t ch,
    double slotW)
{
    wuxm::PathGeometry geom;
    if (!ctx.valid || !ctx.fontFace) return geom;

    UINT32 cp = (UINT32)ch;
    UINT16 gid = 0;
    if (FAILED(ctx.fontFace->GetGlyphIndices(&cp, 1, &gid))) return geom;

    DWRITE_GLYPH_METRICS gm{};
    double glyphAdvDip = (ch == L':') ? ctx.colonAdvanceDip : ctx.tabularAdvanceDip;
    if (SUCCEEDED(ctx.fontFace->GetDesignGlyphMetrics(&gid, 1, &gm, FALSE)) && gm.advanceWidth > 0) {
        glyphAdvDip = (double)gm.advanceWidth * ctx.emSize / ctx.designUnitsPerEm;
    }

    float offsetX = (float)((slotW - glyphAdvDip) * 0.5);
    // Optically center the colon relative to uppercase numerals (matching macOS/iOS lock screen)
    float offsetY = (float)(ctx.baselineY - (ch == L':' ? ctx.capHeightDip * 0.07 : 0.0));

    FLOAT adv = (FLOAT)glyphAdvDip;
    DWRITE_GLYPH_OFFSET go{ 0.0f, 0.0f };
    ExtractCleanGlyphRunToXaml(
        ctx.fontFace.get(), ctx.d2dFactory.get(), (FLOAT)ctx.emSize, &gid, &adv, &go, 1, geom, offsetX, offsetY);
    return geom;
}

wuxm::PathGeometry BuildDWriteStringGeometry(
    const DWriteFontContext& ctx,
    const std::wstring& text,
    double rowW,
    int alignMode) // -1 = left, 0 = center, 1 = right
{
    wuxm::PathGeometry geom;
    if (!ctx.valid || !ctx.fontFace || text.empty()) return geom;

    UINT32 count = (UINT32)text.size();
    std::vector<UINT32> codepoints(count);
    std::vector<UINT16> glyphs(count, 0);
    std::vector<DWRITE_GLYPH_METRICS> metrics(count);
    for (UINT32 i = 0; i < count; ++i) codepoints[i] = (UINT32)text[i];

    if (FAILED(ctx.fontFace->GetGlyphIndices(codepoints.data(), count, glyphs.data()))) {
        return geom;
    }
    bool hasMetrics = SUCCEEDED(ctx.fontFace->GetDesignGlyphMetrics(glyphs.data(), count, metrics.data(), FALSE));
    double scale = ctx.emSize / ctx.designUnitsPerEm;

    std::vector<FLOAT> advances(count);
    std::vector<DWRITE_GLYPH_OFFSET> offsets(count, DWRITE_GLYPH_OFFSET{ 0.0f, 0.0f });
    double totalW = 0.0;
    for (UINT32 i = 0; i < count; ++i) {
        double rawAdv = (hasMetrics && metrics[i].advanceWidth > 0)
            ? ((double)metrics[i].advanceWidth * scale)
            : ctx.tabularAdvanceDip;
        double cellAdv = ctx.tabularAdvanceDip;
        offsets[i].advanceOffset = (FLOAT)((cellAdv - rawAdv) * 0.5);
        double step = cellAdv + (i + 1 < count ? ctx.extraCharSpacingDip : 0.0);
        advances[i] = (FLOAT)step;
        totalW += step;
    }

    double startX = (rowW - totalW) * 0.5;
    if (alignMode < 0) startX = ctx.padX;
    else if (alignMode > 0) startX = std::max(ctx.padX, rowW - ctx.padX - totalW);

    ExtractCleanGlyphRunToXaml(
        ctx.fontFace.get(),
        ctx.d2dFactory.get(),
        (FLOAT)ctx.emSize,
        glyphs.data(),
        advances.data(),
        offsets.data(),
        count,
        geom,
        (float)startX,
        (float)ctx.baselineY);
    return geom;
}

void UpdateMacOSVectorClock(int displayHour, int minute, int second, bool is12h) {
    if (!g_macosDigitSlots || !g_macosDWriteCtx || !g_macosDWriteCtx->valid) return;

    bool showSec = g_settings.showSeconds;
    wchar_t chars[8] = {
        (wchar_t)(L'0' + (displayHour / 10)),
        (wchar_t)(L'0' + (displayHour % 10)),
        L':',
        (wchar_t)(L'0' + (minute / 10)),
        (wchar_t)(L'0' + (minute % 10)),
        L':',
        (wchar_t)(L'0' + (second / 10)),
        (wchar_t)(L'0' + (second % 10))
    };

    bool hideLeadingZero = is12h && (displayHour < 10);
    size_t count = std::min(g_macosDigitSlots->size(), showSec ? (size_t)8 : (size_t)5);
    const auto& ctx = *g_macosDWriteCtx;

    for (size_t i = 0; i < count; ++i) {
        auto& slot = (*g_macosDigitSlots)[i];
        if (!slot.container || !slot.mainPath) continue;

        if (i == 0 && hideLeadingZero) {
            slot.container.Visibility(wux::Visibility::Collapsed);
            slot.lastChar = 0;
            continue;
        }
        slot.container.Visibility(wux::Visibility::Visible);

        wchar_t ch = chars[i];
        if (slot.lastChar == ch) continue;
        slot.lastChar = ch;

        double slotW = slot.mainPath.Width();
        slot.mainPath.Data(BuildDWriteSingleGlyphGeometry(ctx, ch, slotW));

        try {
            auto mask = slot.mainPath.GetAlphaMask();
            if (slot.effectHost.maskBrush) {
                slot.effectHost.maskBrush.Mask(mask);
            }
            if (slot.effectHost.dropShadow) {
                slot.effectHost.dropShadow.Mask(mask);
            }
        } catch (...) {}
    }
}

void UpdateVerticalVectorClock(int displayHour, int minute, bool hourChanged, bool minuteChanged) {
    if (g_verticalHourPath && g_verticalHourDWriteCtx && g_verticalHourDWriteCtx->valid &&
        (hourChanged || g_timeCache.lastVerticalHour.empty())) {
        WCHAR hourBuf[8];
        swprintf_s(hourBuf, L"%02d", displayHour);
        g_verticalHourPath.Data(BuildDWriteStringGeometry(
            *g_verticalHourDWriteCtx, hourBuf, g_verticalGlassRowW, g_verticalGlassAlign));
        if (g_verticalHourGlassHost) {
            try {
                auto mask = g_verticalHourPath.GetAlphaMask();
                if (g_verticalHourGlassHost->maskBrush) g_verticalHourGlassHost->maskBrush.Mask(mask);
                if (g_verticalHourGlassHost->dropShadow) g_verticalHourGlassHost->dropShadow.Mask(mask);
            } catch (...) {}
        }
        g_timeCache.lastVerticalHour = hourBuf;
    }

    if (g_verticalMinPath && g_verticalMinDWriteCtx && g_verticalMinDWriteCtx->valid &&
        (minuteChanged || g_timeCache.lastVerticalMin.empty())) {
        WCHAR minBuf[8];
        swprintf_s(minBuf, L"%02d", minute);
        g_verticalMinPath.Data(BuildDWriteStringGeometry(
            *g_verticalMinDWriteCtx, minBuf, g_verticalGlassRowW, g_verticalGlassAlign));
        if (g_verticalMinGlassHost) {
            try {
                auto mask = g_verticalMinPath.GetAlphaMask();
                if (g_verticalMinGlassHost->maskBrush) g_verticalMinGlassHost->maskBrush.Mask(mask);
                if (g_verticalMinGlassHost->dropShadow) g_verticalMinGlassHost->dropShadow.Mask(mask);
            } catch (...) {}
        }
        g_timeCache.lastVerticalMin = minBuf;
    }
}

// Build Minimalist Sonoma (Liquid Glass Vector Typography) Clock Element
wux::UIElement BuildMacOSClockElement() {
    wuxc::Grid rootContainer;
    rootContainer.Name(L"WindhawkMacOSClockContainer");
    ApplyAlignmentAndMargin(rootContainer);

    bool isLeft = (g_settings.clockAlignment == L"left" || g_settings.clockAlignment == L"bottomLeft");
    bool isRight = (g_settings.clockAlignment == L"right");
    auto hAlign = isLeft ? wux::HorizontalAlignment::Left
                : (isRight ? wux::HorizontalAlignment::Right : wux::HorizontalAlignment::Center);
    auto tAlign = isLeft ? wux::TextAlignment::Left
                : (isRight ? wux::TextAlignment::Right : wux::TextAlignment::Center);
    int glassLevel = GetEffectiveLiquidGlass(L"macos");

    wuxc::StackPanel verticalLayout;
    verticalLayout.Orientation(wuxc::Orientation::Vertical);
    verticalLayout.HorizontalAlignment(hAlign);

    const wchar_t* macosFontFam = g_settings.minimalist.fontFamily.empty()
        ? L"Segoe UI Variable Display"
        : g_settings.minimalist.fontFamily.c_str();
    auto macosTimeWeight = ResolveFontWeight(g_settings.minimalist.fontWeight, winrt::Windows::UI::Text::FontWeights::SemiBold());
    wu::Color macosTextColor = g_settings.minimalist.hasCustomTextColor
        ? g_settings.minimalist.textColor
        : wu::Colors::White();
    wu::Color macosDateColor = g_settings.minimalist.hasCustomTextColor
        ? wu::ColorHelper::FromArgb(240, macosTextColor.R, macosTextColor.G, macosTextColor.B)
        : wu::ColorHelper::FromArgb(240, 255, 255, 255);

    // 1. macOS Date & 12-Hour AM/PM Header (Positioned elegantly ABOVE the time)
    bool is12h = (g_settings.timeFormat == L"12h");
    if (g_settings.showDateCapsule || is12h) {
        wuxc::Grid dateLayerGrid;
        dateLayerGrid.HorizontalAlignment(hAlign);
        dateLayerGrid.Margin(wux::Thickness{ 0.0, 0.0, 0.0, 6.0 });

        double dateFontSize = (double)g_settings.clockFontSize * 0.23;
        if (dateFontSize < 18.0) dateFontSize = 18.0;

        auto buildHeaderRow = [&](bool isShadow) {
            wuxc::StackPanel row;
            row.Orientation(wuxc::Orientation::Horizontal);
            row.HorizontalAlignment(hAlign);
            row.VerticalAlignment(wux::VerticalAlignment::Center);
            if (isShadow) {
                row.Margin(wux::Thickness{ 0.0, 1.5, 0.0, 0.0 });
            }

            if (g_settings.showDateCapsule) {
                wuxc::TextBlock dateText;
                if (!isShadow) {
                    dateText.Name(L"WindhawkMacOSDateText");
                }
                dateText.FontSize(dateFontSize);
                dateText.FontFamily(wuxm::FontFamily(macosFontFam));
                dateText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
                dateText.Foreground(isShadow
                    ? wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(75, 0, 0, 0))
                    : wuxm::SolidColorBrush(macosDateColor));
                dateText.VerticalAlignment(wux::VerticalAlignment::Center);
                row.Children().Append(dateText);

                if (isShadow) {
                    g_macosDateShadowBlock = dateText;
                } else {
                    g_macosDateTextBlock = dateText;
                }
            }

            if (g_settings.showDateCapsule && is12h) {
                wuxc::TextBlock sepText;
                sepText.Text(L"  â€¢  ");
                sepText.FontSize(dateFontSize * 0.92);
                sepText.FontFamily(wuxm::FontFamily(macosFontFam));
                sepText.FontWeight(winrt::Windows::UI::Text::FontWeights::Normal());
                sepText.Foreground(wuxm::SolidColorBrush(
                    isShadow
                        ? wu::ColorHelper::FromArgb(50, 0, 0, 0)
                        : wu::ColorHelper::FromArgb(150, macosTextColor.R, macosTextColor.G, macosTextColor.B)));
                sepText.VerticalAlignment(wux::VerticalAlignment::Center);
                row.Children().Append(sepText);
            }

            if (is12h) {
                wuxc::TextBlock ampmText;
                if (!isShadow) {
                    ampmText.Name(L"WindhawkMacOSAmPmText");
                }
                ampmText.FontSize(dateFontSize * 0.92);
                ampmText.FontFamily(wuxm::FontFamily(macosFontFam));
                ampmText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
                ampmText.Foreground(isShadow
                    ? wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(75, 0, 0, 0))
                    : wuxm::SolidColorBrush(macosDateColor));
                ampmText.VerticalAlignment(wux::VerticalAlignment::Center);
                row.Children().Append(ampmText);

                if (isShadow) {
                    g_macosAmPmShadowBlock = ampmText;
                } else {
                    g_ampmTextBlock = ampmText;
                }
            }

            return row;
        };

        if (g_settings.minimalist.showShadow) {
            dateLayerGrid.Children().Append(buildHeaderRow(true));
        }
        dateLayerGrid.Children().Append(buildHeaderRow(false));
        verticalLayout.Children().Append(dateLayerGrid);
    }

    // 2. macOS Sonoma Vector Typography Time Display (DirectWrite -> XAML Path + Liquid Glass)
    double timeFontSize = (double)g_settings.clockFontSize * 1.55;
    auto dwCtx = CreateDWriteFontContext(macosFontFam, macosTimeWeight.Weight, timeFontSize, 0);

    if (dwCtx.valid) {
        g_macosDWriteCtx = dwCtx;
        bool showSec = g_settings.showSeconds;
        size_t slotCount = showSec ? 8 : 5;
        g_macosDigitSlots.emplace();
        g_macosDigitSlots->reserve(slotCount);

        wuxc::StackPanel digitsRow;
        digitsRow.Orientation(wuxc::Orientation::Horizontal);
        digitsRow.HorizontalAlignment(hAlign);
        digitsRow.VerticalAlignment(wux::VerticalAlignment::Center);
        digitsRow.Spacing(0.0);

        double rimThickness = std::clamp(timeFontSize * 0.011, 1.2, 2.2);
        // Cancel per-slot padX between adjacent slots so digits sit at exact natural advance width
        double slotOverlapX = dwCtx.padX;

        for (size_t i = 0; i < slotCount; ++i) {
            bool isColon = (i == 2 || i == 5);
            wchar_t seedChar = isColon ? L':' : L'0';
            double adv = isColon ? dwCtx.colonAdvanceDip : dwCtx.tabularAdvanceDip;
            double slotW = adv + 2.0 * dwCtx.padX;

            wuxc::Grid slotContainer;
            slotContainer.Width(slotW);
            slotContainer.Height(dwCtx.slotH);
            slotContainer.Margin(wux::Thickness{ -slotOverlapX, 0.0, -slotOverlapX, 0.0 });

            wuxc::Grid glassHost;
            glassHost.Width(slotW);
            glassHost.Height(dwCtx.slotH);
            slotContainer.Children().Append(glassHost);

            wuxs::Path path;
            path.Width(slotW);
            path.Height(dwCtx.slotH);
            path.Stretch(wuxm::Stretch::None);
            path.Fill(CreateLiquidGlassFillBrush(macosTextColor, glassLevel));
            if (glassLevel > 0) {
                path.Stroke(CreateLiquidGlassRimBrush(macosTextColor, glassLevel));
                path.StrokeThickness(rimThickness);
                path.StrokeLineJoin(wuxm::PenLineJoin::Round);
            }
            path.Data(BuildDWriteSingleGlyphGeometry(dwCtx, seedChar, slotW));
            slotContainer.Children().Append(path);

            GlassDigitSlot slot;
            slot.container = slotContainer;
            slot.glassHost = glassHost;
            slot.mainPath = path;
            slot.lastChar = 0;
            slot.effectHost = AttachLiquidGlassBackdrop(
                glassHost,
                path.GetAlphaMask(),
                glassLevel,
                g_settings.minimalist.showShadow,
                18.0f,
                4.0f);

            g_macosDigitSlots->push_back(std::move(slot));
            digitsRow.Children().Append(slotContainer);
        }

        verticalLayout.Children().Append(digitsRow);
    } else {
        // Safe fallback to TextBlock if DirectWrite is unavailable
        wuxc::Grid timeLayerGrid;
        timeLayerGrid.HorizontalAlignment(hAlign);

        if (g_settings.minimalist.showShadow) {
            wuxc::TextBlock timeShadow;
            timeShadow.FontSize(timeFontSize);
            timeShadow.FontFamily(wuxm::FontFamily(macosFontFam));
            timeShadow.FontWeight(macosTimeWeight);
            timeShadow.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(80, 0, 0, 0)));
            timeShadow.HorizontalAlignment(hAlign);
            timeShadow.TextAlignment(tAlign);
            timeShadow.Margin(wux::Thickness{ 0.0, 3.5, 0.0, 0.0 });
            wuxd::Typography::SetNumeralAlignment(timeShadow, wux::FontNumeralAlignment::Tabular);
            timeLayerGrid.Children().Append(timeShadow);
            g_macosShadowTextBlock = timeShadow;
        }

        wuxc::TextBlock timeText;
        timeText.Name(L"WindhawkMacOSTimeText");
        timeText.FontSize(timeFontSize);
        timeText.FontFamily(wuxm::FontFamily(macosFontFam));
        timeText.FontWeight(macosTimeWeight);
        timeText.Foreground(wuxm::SolidColorBrush(macosTextColor));
        timeText.HorizontalAlignment(hAlign);
        timeText.TextAlignment(tAlign);
        wuxd::Typography::SetNumeralAlignment(timeText, wux::FontNumeralAlignment::Tabular);
        timeText.Text(L"00:00");
        timeLayerGrid.Children().Append(timeText);
        g_macosTimeTextBlock = timeText;

        verticalLayout.Children().Append(timeLayerGrid);
    }

    // 3. macOS Sleek Battery Capsule (Underneath time if enabled)
    if (g_settings.showBatteryStatus) {
        auto batteryCapsule = CreateBatteryCapsule(isLeft);
        if (batteryCapsule) {
            verticalLayout.Children().Append(batteryCapsule);
        }
    }

    rootContainer.Children().Append(verticalLayout);
    UpdateTimeAndDate();

    return rootContainer;
}

// ---------------------------------------------------------------------------
// macOS Liquid Glass Vector Clock Engine (Custom Vector Glyph Outlines)
// Supports Stencil, Tall/Stretch (with stretch + weight + centered circular colon),
// and Rails with optical kerning via negative slot margins.
// Outlines are self-contained custom vector paths inspired by modern lock screen
// typography (no external or proprietary TTF font files are used).
// ---------------------------------------------------------------------------

inline winrt::Windows::Foundation::Point Pt(double x, double y) {
    return { (float)x, (float)y };
}

// Locale-independent ASCII floating-point parser for glyph path commands
bool ParseAsciiDouble(const char*& p, double& outVal) {
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n' || *p == ',') ++p;
    if (!*p) return false;
    bool neg = false;
    if (*p == '-') { neg = true; ++p; }
    else if (*p == '+') { ++p; }
    if (!(*p >= '0' && *p <= '9') && *p != '.') return false;
    double val = 0.0;
    while (*p >= '0' && *p <= '9') {
        val = val * 10.0 + (double)(*p - '0');
        ++p;
    }
    if (*p == '.') {
        ++p;
        double frac = 0.1;
        while (*p >= '0' && *p <= '9') {
            val += (double)(*p - '0') * frac;
            frac *= 0.1;
            ++p;
        }
    }
    outVal = neg ? -val : val;
    return true;
}

struct VectorGlyphData {
    double advanceRatio; // advance width relative to cap height (1000 units)
    const char* pathData;
};

static constexpr VectorGlyphData kStencilGlyphs[11] = {
    // '0'
    { 0.8821, "M 250.8 499.4 Q 250.8 358.2 287.1 274.8 Q 323.4 192.1 390 169.9 Q 414.2 160.5 414.2 138.3 L 414.2 25.4 Q 414.2 11.9 408.1 5.9 Q 401.4 -0.2 383.2 1.8 Q 278.4 15.3 203.7 77.8 Q 128.4 141 86.7 248.6 Q 45.7 355.5 45.7 499.4 Q 45.7 643.3 86.7 749.5 Q 127.7 856.4 203.7 920.3 Q 280.4 984.8 383.2 997.6 Q 401.4 999.6 408.1 993.6 Q 414.2 987.5 414.2 974.1 L 414.2 861.1 Q 414.2 838.9 390 828.8 Q 323.4 807.3 287.1 724 Q 250.8 641.3 250.8 499.4 Z M 631.3 499.4 Q 631.3 640.6 595.7 724 Q 559.4 806.7 492.2 828.8 Q 468 838.9 468 861.1 L 468 974.1 Q 468 987.5 474.7 993.6 Q 481.4 999.6 498.9 997.6 Q 602.4 984.8 679.1 920.3 Q 755.1 856.4 796.1 749.5 Q 837.1 643.3 837.1 499.4 Q 837.1 355.5 796.1 248.6 Q 754.4 141 679.1 77.8 Q 604.4 15.3 498.9 1.8 Q 481.4 -0.2 474.7 5.9 Q 468 11.9 468 25.4 L 468 138.3 Q 468 160.5 492.2 169.9 Q 559.4 192.1 595.7 274.8 Q 631.3 359.5 631.3 499.4 Z" },
    // '1'
    { 0.5601, "M 310 984.8 L 445.1 984.8 Q 477.4 984.8 477.4 951.9 L 477.4 47.6 Q 477.4 14.6 444.4 14.6 L 309.3 14.6 Q 277 14.6 277 47.6 L 277 951.9 Q 277 984.8 310 984.8 Z M 70.6 340 L 197 252 Q 213.8 240.5 220.5 229.8 Q 227.3 219 227.3 196.2 L 227.3 98.7 Q 227.3 79.2 213.1 73.1 Q 199 67.1 184.2 77.2 L 55.8 167.2 Q 25.5 188.8 25.5 228.4 L 25.5 321.9 Q 25.5 340 40.3 344.8 Q 55.8 350.8 70.6 340 Z" },
    // '2'
    { 0.8129, "M 355 164.6 Q 379.9 156.5 379.9 132.3 L 379.9 25.4 Q 379.9 -2.9 350.3 1.2 Q 266.9 11.3 201.7 48.9 Q 137.8 85.9 98.8 144.4 Q 59.8 201.5 51.8 274.8 Q 49.8 297 57.8 305.8 Q 65.9 314.5 80.7 314.5 L 209.1 314.5 Q 220.5 314.5 229.9 308.4 Q 238.7 302.4 241.4 284.2 Q 248.1 239.9 279 208.3 Q 307.9 178 355 164.6 Z M 94.8 984.8 L 133.1 984.8 Q 146.6 984.8 155.3 980.1 Q 166.1 975.4 172.1 969.4 L 539.9 625.8 Q 628.7 541.8 674.4 484.6 Q 719.4 427.5 736.9 379 Q 753.7 332.6 753.7 281.5 Q 753.7 204.2 717.4 143.7 Q 680.4 83.2 615.9 46.2 Q 549.3 8.6 462.6 0.5 Q 433.7 -2.2 433.7 26.1 L 433.7 134.3 Q 433.7 155.8 454.5 162.5 Q 485.4 171.3 509 190.8 Q 530.5 209.6 543.9 235.2 Q 556 261.4 556 294.3 Q 556 326.6 543.3 356.9 Q 530.5 387.1 496.9 426.8 Q 464.6 464.4 401.4 524.9 L 90.1 820.8 Q 71.9 836.9 66.6 851.7 Q 61.9 865.2 61.9 886 L 61.9 951.9 Q 61.9 984.8 94.8 984.8 Z M 299.2 984.8 L 734.9 984.8 Q 767.2 984.8 767.2 951.9 L 767.2 855.7 Q 767.2 823.5 734.9 823.5 L 434.3 823.5 Q 408.1 823.5 391.3 838.3 L 283.7 936.4 Q 270.3 947.9 270.3 961.3 Q 270.3 970.7 277.7 978.1 Q 284.4 984.8 299.2 984.8 Z" },
    // '3'
    { 0.8337, "M 98.2 289.6 L 219.9 289.6 Q 245.4 289.6 254.2 264.7 Q 265.6 222.4 293.8 198.2 Q 322.7 172.6 367.1 162.5 Q 390.6 156.5 390.6 130.3 L 390.6 24.7 Q 390.6 11.3 384.6 4.5 Q 377.9 -1.5 359.7 0.5 Q 281 9.2 217.8 43.5 Q 156 76.5 117 130.9 Q 78.7 183.4 67.2 255.3 Q 64.5 274.8 74.6 282.2 Q 84 289.6 98.2 289.6 Z M 363.1 999 Q 381.2 1000.3 387.9 994.2 Q 394 988.2 394 974.7 L 394 869.9 Q 394 857.1 389.3 849.7 Q 383.9 841.6 369.8 838.3 Q 334.2 830.9 310 816.7 Q 283.1 801.3 266.3 780.4 Q 248.1 758.3 241.4 734 Q 233.3 709.8 209.1 709.8 L 77.3 709.8 Q 64.5 709.8 53.8 717.2 Q 43 724 47.1 745.5 Q 57.8 813.4 100.2 867.8 Q 142.5 923.7 208.4 955.9 Q 277.7 990.2 363.1 999 Z M 479.4 999 Q 575.5 990.2 648.2 951.2 Q 719.4 914.2 759.1 853.1 Q 798.8 791.9 798.8 715.9 Q 798.8 638.6 757.1 578.7 Q 714 519.6 639.4 488.6 Q 629.3 483.3 629.3 475.2 Q 629.3 467.8 640.8 460.4 Q 698.6 428.1 730.9 375.7 Q 762.5 323.9 762.5 256.7 Q 762.5 186.7 728.2 132.3 Q 692.5 77.8 629.3 43.5 Q 565.5 9.9 475.4 0.5 Q 458.5 -1.5 451.2 4.5 Q 444.4 11.3 444.4 24.7 L 444.4 132.3 Q 444.4 155.8 468.6 163.9 Q 498.9 170.6 522.4 186.7 Q 544.6 203.6 556 225.7 Q 567.5 249.9 567.5 280.2 Q 567.5 319.9 547.3 350.1 Q 527.1 380.4 490.1 396.5 Q 453.8 413.3 402.7 413.3 L 324.1 413.3 Q 291.1 413.3 291.1 445.6 L 291.1 531.7 Q 291.1 564.6 324.1 564.6 L 405.4 564.6 Q 495.5 564.6 546 600.9 Q 595.7 638.6 595.7 705.1 Q 595.7 739.4 580.2 767 Q 565.5 793.9 537.2 811.4 Q 510.3 829.5 471.3 837.6 Q 457.9 841 453.2 848.3 Q 447.8 857.1 447.8 869.9 L 447.8 974.7 Q 447.8 988.2 454.5 994.2 Q 461.2 1000.3 479.4 999 Z" },
    // '4'
    { 0.8492, "M 65.2 806.7 L 431 806.7 Q 463.3 806.7 463.3 773.7 L 463.3 678.9 Q 463.3 646 431 646 L 238.7 646 Q 226.6 646 222.6 639.2 Q 218.5 632.5 225.9 621.1 L 443.1 276.2 Q 457.2 254.7 460.6 239.2 Q 463.3 225.7 463.3 200.9 L 463.3 52.9 Q 463.3 22 435.7 22 Q 422.9 22 416.2 28.7 Q 407.4 36.1 398.7 50.9 L 47.1 612.3 Q 32.3 635.2 32.3 662.8 L 32.3 773.7 Q 32.3 806.7 65.2 806.7 Z M 550 984.8 L 675 984.8 Q 707.3 984.8 707.3 951.9 L 707.3 830.9 Q 707.3 806.7 731.5 806.7 L 801.4 806.7 Q 833.7 806.7 833.7 773.7 L 833.7 678.9 Q 833.7 646 801.4 646 L 731.5 646 Q 707.3 646 707.3 621.8 L 707.3 47.6 Q 707.3 14.6 674.4 14.6 L 550 14.6 Q 517 14.6 517 47.6 L 517 951.9 Q 517 984.8 550 984.8 Z" },
    // '5'
    { 0.8216, "M 359.7 176 L 698.6 176 Q 730.9 176 730.9 143 L 730.9 46.9 Q 730.9 14.6 698.6 14.6 L 369.1 14.6 Q 337.5 14.6 334.8 45.6 L 327.4 142.4 Q 324.1 176 359.7 176 Z M 465.9 834.9 Q 452.5 838.9 447.1 846.3 Q 442.4 853.7 442.4 867.2 L 442.4 974.1 Q 442.4 987.5 449.8 993.6 Q 456.5 1000.3 475.4 997.6 Q 570.8 986.2 640.1 941.8 Q 711.4 896.1 750.4 824.8 Q 790 752.9 790 662.1 Q 790 568.6 748.3 496.7 Q 706.6 426.1 632.7 384.4 Q 559.4 344.1 462.6 344.1 Q 412.2 344.1 365.8 357.5 Q 319.4 371.6 285.1 394.5 Q 271 403.2 262.2 399.9 Q 252.8 397.2 254.2 381.7 L 280.4 53.6 Q 281.7 34.1 275 24.7 Q 267.6 14.6 248.1 14.6 L 158.7 14.6 Q 133.8 14.6 123 25.4 Q 111.6 36.8 109.6 56.3 L 70.6 547.1 Q 67.9 584.1 102.2 584.1 L 212.5 584.1 Q 226.6 584.1 237.3 578.7 Q 248.8 572.7 254.2 565.3 Q 285.8 524.9 325.4 507.5 Q 365.8 489.3 414.8 489.3 Q 468 489.3 509.6 511.5 Q 550 533.7 572.8 572.7 Q 595.7 611.7 595.7 663.4 Q 595.7 706.5 580.2 742.8 Q 563.4 779.8 535.2 802 Q 504.9 826.2 465.9 834.9 Z M 364.4 834.9 Q 320 824.8 289.1 795.9 Q 257.5 766.3 246.8 728.7 Q 242 714.5 232.6 710.5 Q 222.6 707.2 213.8 707.2 L 83.4 706.5 Q 48.4 706.5 53.1 742.8 Q 64.5 810.7 104.2 864.5 Q 143.2 918.3 208.4 953.9 Q 273 989.5 356.3 998.3 Q 375.2 1000.3 381.9 993.6 Q 388.6 987.5 388.6 974.1 L 388.6 866.5 Q 388.6 855.1 383.2 846.3 Q 377.9 838.3 364.4 834.9 Z" },
    // '6'
    { 0.8667, "M 507.6 1.2 Q 478 -2.2 478 30.1 L 478 127.6 Q 478 143.7 483.4 152.5 Q 488.8 161.9 504.3 166.6 Q 537.2 171.3 560.7 192.1 Q 584.3 212.3 598.4 241.9 Q 615.9 269.4 648.2 269.4 L 770.5 269.4 Q 784 269.4 795.4 260 Q 806.8 250.6 800.8 231.8 Q 771.2 133 695.2 73.1 Q 617.9 11.9 507.6 1.2 Z M 392.7 1.2 Q 284.4 14.6 206.4 79.2 Q 129.1 143.7 87.4 252.6 Q 45.7 362.2 45.7 508.1 Q 45.7 600.9 63.9 679.6 Q 82 758.3 120.4 822.8 Q 164.1 895.4 233.3 941.8 Q 301.9 988.2 396 999.6 Q 421.6 1001.6 421.6 976.1 L 421.6 868.5 Q 421.6 846.3 396.7 838.3 Q 360.4 828.2 332.1 804 Q 303.9 779.8 287.8 744.8 Q 271.6 710.5 271.6 669.5 Q 271.6 620.4 295.8 582.1 Q 318.7 543.8 359.7 521.6 Q 399.4 500.1 449.1 500.1 Q 499.6 500.1 540.6 521.6 Q 580.9 544.4 603.8 582.8 Q 626.6 621.8 626.6 671.5 Q 626.6 711.9 610.5 745.5 Q 594.4 780.4 566.1 803.3 Q 537.9 827.5 501.6 837.6 Q 478 845 478 871.2 L 478 976.1 Q 478 1003 503.6 999.6 Q 596.4 988.9 670.3 942.5 Q 742.3 896.8 783.3 824.8 Q 824.3 752.9 824.3 660.8 Q 824.3 570.7 784 498.7 Q 743 428.1 670.3 387.1 Q 597.7 346.8 501.6 346.8 Q 452.5 346.8 410.1 357.5 Q 365.1 369 331.5 389.1 Q 296.5 409.3 268.3 440.9 Q 258.9 450.3 250.8 446.9 Q 242.7 443.6 243.4 431.5 Q 248.8 363.6 265.6 308.4 Q 282.4 253.3 315.3 215.7 Q 347.6 177.3 394 164.6 Q 421.6 156.5 421.6 128.3 L 421.6 28.1 Q 421.6 -2.9 392.7 1.2 Z" },
    // '7'
    { 0.7564, "M 68.6 176 L 453.8 176 Q 473.3 176 483.4 155.8 L 543.3 40.2 Q 549.3 28.7 545.3 21.3 Q 540.6 14.6 529.1 14.6 L 68.6 14.6 Q 35.6 14.6 35.6 46.9 L 35.6 143 Q 35.6 176 68.6 176 Z M 154 984.8 L 292.5 984.8 Q 324.1 984.8 339.5 954.6 L 711.4 217 Q 723.5 191.5 726.1 175.3 Q 729.5 155.1 729.5 138.3 L 729.5 46.9 Q 729.5 14.6 697.2 14.6 L 626.6 14.6 Q 610.5 14.6 603.8 26.7 L 131.8 946.5 Q 123.7 962 129.8 973.4 Q 135.1 984.8 154 984.8 Z" },
    // '8'
    { 0.8492, "M 366.4 999 Q 384.6 1000.3 391.3 994.2 Q 398 989.5 398 975.4 L 398 874.6 Q 398 862.5 393.3 855.7 Q 388.6 849 374.5 845 Q 314.7 832.9 279.7 794.6 Q 243.4 757.6 243.4 703.8 Q 243.4 650 279.7 610.3 Q 316 570.7 376.5 559.9 Q 398 554.5 398 534.4 L 398 429.5 Q 398 418 392.7 412.7 Q 388.6 408.6 376.5 405.3 Q 328.8 394.5 299.2 359.5 Q 269.6 325.9 269.6 278.2 Q 269.6 231.8 297.9 198.8 Q 326.1 166.6 372.5 154.5 Q 387.3 149.8 392.7 142.4 Q 398 135.6 398 124.2 L 398 24 Q 398 10.6 391.3 4.5 Q 384.6 -1.5 367.1 0.5 Q 279.7 9.2 211.8 45.6 Q 145.9 80.5 108.2 136.3 Q 70.6 192.1 70.6 261.4 Q 70.6 323.2 101.5 372.3 Q 131.8 421.4 186.2 457 Q 197.7 464.4 197.7 472.5 Q 197.7 481.9 185.6 488.6 Q 117.7 523.6 78 581.4 Q 39 639.2 39 715.2 Q 39 793.2 80 853.1 Q 121 914.9 195 951.9 Q 270.3 990.2 366.4 999 Z M 482.8 999 Q 580.2 990.2 655.5 951.9 Q 728.2 914.9 769.8 853.1 Q 810.9 793.2 810.9 715.2 Q 810.9 639.2 771.9 581.4 Q 732.9 524.3 664.3 488.6 Q 652.2 481.9 652.2 472.5 Q 652.2 463.8 662.9 457 Q 718.1 422.1 748.3 372.3 Q 778.6 323.2 778.6 261.4 Q 778.6 191.5 741.6 136.3 Q 704 80.5 638.1 45.6 Q 570.2 9.2 482.8 0.5 Q 464.6 -1.5 458.5 4.5 Q 451.8 10.6 451.8 24 L 451.8 124.2 Q 451.8 135.6 457.2 142.4 Q 462.6 149.8 477.4 154.5 Q 523.1 166.6 551.3 198.8 Q 579.6 231.8 579.6 278.2 Q 579.6 326.6 550.7 359.5 Q 521.1 394.5 473.3 405.3 Q 461.2 408.6 457.2 412.7 Q 451.8 418 451.8 429.5 L 451.8 534.4 Q 451.8 554.5 473.3 559.9 Q 533.9 570.7 570.2 610.3 Q 605.8 650 605.8 703.8 Q 605.8 756.9 570.2 794.6 Q 535.2 832.9 475.4 845 Q 461.2 849 456.5 855.7 Q 451.8 862.5 451.8 874.6 L 451.8 975.4 Q 451.8 989.5 458.5 994.2 Q 465.3 1000.3 482.8 999 Z" },
    // '9'
    { 0.8667, "M 359 999 Q 388.6 1002.3 388.6 970 L 388.6 871.9 Q 388.6 855.7 383.9 847 Q 379.2 838.9 362.4 833.6 Q 329.5 827.5 305.9 807.3 Q 282.4 787.2 268.3 757.6 Q 250.8 730 218.5 730 L 96.1 730 Q 82.7 730 71.9 738.8 Q 59.8 748.2 65.9 768.3 Q 95.5 866.5 172.1 926.3 Q 248.8 985.5 359 999 Z M 474 998.3 Q 582.9 985.5 660.9 920.3 Q 738.2 855.7 779.9 746.8 Q 820.9 638.6 820.9 491.3 Q 820.9 398.5 802.8 319.9 Q 784.6 241.2 746.3 176.7 Q 702.6 104 634 57.7 Q 564.8 11.9 470.6 0.5 Q 445.1 -2.9 445.1 24 L 445.1 130.9 Q 445.1 153.1 470 161.2 Q 506.3 171.3 534.5 195.5 Q 562.8 219.7 578.9 254 Q 595 289.6 595 330.6 Q 595 378.4 571.5 417.4 Q 547.3 456.4 507.6 477.9 Q 467.3 500.1 417.5 500.1 Q 367.1 500.1 326.8 477.9 Q 286.4 455.7 263.6 416.7 Q 240 377.7 240 327.9 Q 240 287.6 256.2 253.3 Q 273 219 300.5 196.2 Q 329.5 172.6 365.1 162.5 Q 388.6 154.5 388.6 128.3 L 388.6 23.4 Q 388.6 -2.9 363.1 0.5 Q 269.6 11.3 197 57 Q 125.1 102 83.4 175.3 Q 42.4 247.3 42.4 339.4 Q 42.4 429.5 83.4 500.7 Q 123.7 572 197 612.3 Q 268.9 653.4 365.1 653.4 Q 412.2 653.4 456.5 641.9 Q 501.6 630.5 535.9 610.3 Q 571.5 588.8 598.4 559.2 Q 607.8 548.5 615.9 551.8 Q 624.6 555.2 623.3 568.6 Q 619.2 633.2 601.8 690.3 Q 583.6 746.1 552 783.8 Q 520.4 821.5 472.7 834.9 Q 445.1 844.3 445.1 871.2 L 445.1 972.1 Q 445.1 1002.3 474 998.3 Z" },
    // ':'
    { 0.3187, "M 159.3 377.7 Q 205.1 377.7 236.7 346.1 Q 268.3 314.5 268.3 268.8 Q 268.3 223.7 236.7 192.1 Q 205.1 160.5 159.3 160.5 Q 114.3 160.5 82.7 192.1 Q 50.4 223.7 50.4 268.8 Q 50.4 315.2 82.7 346.1 Q 114.3 377.7 159.3 377.7 Z M 159.3 858.4 Q 205.7 858.4 236.7 826.2 Q 268.3 794.6 268.3 749.5 Q 268.3 705.1 236.7 672.2 Q 205.1 640.6 159.3 640.6 Q 114.3 640.6 82.7 672.2 Q 50.4 704.5 50.4 749.5 Q 50.4 795.2 82.7 826.2 Q 114.3 858.4 159.3 858.4 Z" },
};

static constexpr VectorGlyphData kTallGlyphs[11] = {
    // '0'
    { 0.3388, "M 170.4 1000 Q 132.1 1000 101.3 982.9 Q 70.5 965.8 53 931.9 Q 35.6 898 35.6 848 L 35.6 152 Q 35.6 102 53 68.1 Q 70.5 34.2 101.3 17.1 Q 132.1 0 170.4 0 Q 208.8 0 238.9 17.1 Q 269 34.2 286.1 68.1 Q 303.2 102 303.2 152 L 303.2 848 Q 303.2 898 286.1 931.9 Q 269 965.8 238.9 982.9 Q 208.8 1000 170.4 1000 Z M 169.1 927.4 Q 186.2 927.4 198.2 918.9 Q 210.1 910.3 216.3 893.9 Q 222.5 877.5 222.5 854.9 L 222.5 145.1 Q 222.5 122.5 216.3 106.1 Q 210.1 89.7 198.2 81.1 Q 186.2 72.6 169.1 72.6 Q 152.6 72.6 140.7 81.1 Q 128.7 89.7 122.2 106.1 Q 115.7 122.5 115.7 145.1 L 115.7 854.9 Q 115.7 877.5 122.2 893.9 Q 128.7 910.3 140.7 918.9 Q 152.6 927.4 169.1 927.4 Z" },
    // '1'
    { 0.2444, "M 123.2 993.8 L 123.2 98.6 L 121.1 98.6 L 24 182.1 L 24 92.4 L 122.5 6.2 L 201.2 6.2 L 201.2 993.8 Z" },
    // '2'
    { 0.3210, "M 33.5 993.8 L 33.5 935.7 L 134.2 605.7 Q 160.2 515.4 175.6 450.4 Q 191 385.4 197.8 331.6 Q 204.7 277.9 204.7 222.5 L 204.7 137.6 Q 204.7 117 198.8 102.7 Q 193 88.3 182.4 80.4 Q 171.8 72.6 156.7 72.6 Q 141.7 72.6 131.1 80.8 Q 120.5 89 115 104 Q 109.5 119.1 109.5 140.3 L 109.5 327.2 L 31.5 327.2 L 31.5 141.7 Q 31.5 99.9 45.9 67.8 Q 60.2 35.6 88 17.8 Q 115.7 0 156.7 0 Q 197.1 0 225.5 17.5 Q 253.9 34.9 269 66.4 Q 284.1 97.9 284.1 139.6 L 284.1 219 Q 284.1 275.8 275.8 333.3 Q 267.6 390.8 248.5 464.4 Q 229.3 538 198.5 642.7 L 116.0 920.6 L 290.9 920.6 L 290.9 993.8 Z" },
    // '3'
    { 0.3299, "M 165.6 1000 Q 123.2 1000 93.8 982.2 Q 64.3 964.4 49.3 931.2 Q 34.2 898 34.2 853.5 L 34.2 693.4 L 111.6 693.4 L 111.6 856.9 Q 111.6 880.2 118.1 896 Q 124.6 911.7 136.2 919.9 Q 147.8 928.1 165 928.1 Q 181.4 928.1 193.4 919.9 Q 205.3 911.7 211.5 895.6 Q 217.7 879.5 217.7 856.9 L 217.7 594.1 Q 217.7 554.4 200.9 535.6 Q 184.1 516.8 152.6 516.8 L 120.5 516.8 L 120.5 446.3 L 151.3 446.3 Q 169.7 446.3 183.4 438.4 Q 197.1 430.5 204.3 414.1 Q 211.5 397.7 211.5 373.7 L 211.5 137.6 Q 211.5 116.4 205.7 101.6 Q 199.9 86.9 188.9 79.1 Q 178 71.2 163.6 71.2 Q 147.8 71.2 136.9 79.1 Q 125.9 86.9 120.5 101.6 Q 115 116.4 115 137.6 L 115 298.4 L 37.6 298.4 L 37.6 140.3 Q 37.6 98.6 52.4 67.1 Q 67.1 35.6 95.1 17.8 Q 123.2 0 163.6 0 Q 204 0 232.7 17.5 Q 261.5 34.9 276.2 66.4 Q 290.9 97.9 290.9 140.3 L 290.9 352.5 Q 290.9 390.1 282.3 416.8 Q 273.8 443.5 256.7 458.6 Q 239.6 473.6 214.9 477.1 L 214.9 479.8 Q 255.3 483.9 276.9 517.1 Q 298.4 550.3 298.4 610.5 L 298.4 853.5 Q 298.4 898 282 930.9 Q 265.6 963.7 235.8 981.9 Q 206 1000 165.6 1000 Z" },
    // '4'
    { 0.3552, "M 195.8 993.8 L 195.8 794.7 L 28.1 794.7 L 28.1 721.4 Q 37.6 651.6 46.5 587.6 Q 55.4 523.6 65.4 458.9 Q 75.3 394.3 86.6 325.1 Q 97.9 256 111.2 177.6 Q 124.6 99.2 141 6.2 L 272.4 6.2 L 272.4 722.1 L 330.6 722.1 L 330.6 794.7 L 272.4 794.7 L 272.4 993.8 Z M 100.6 722.1 L 195.8 722.1 L 196.4 76.7 L 191.6 76.7 Q 180 147.2 169.4 213.2 Q 158.8 279.3 149.6 342.6 Q 140.3 405.9 132.1 466.1 Q 123.9 526.4 116.4 584.5 Q 108.8 642.7 101.3 700.2 Z" },
    // '5'
    { 0.3320, "M 166.3 1000 Q 125.3 1000 96.2 981.5 Q 67.1 963 52 929.2 Q 37 895.3 37 849.4 L 37 709.1 L 116.4 709.1 L 116.4 856.3 Q 116.4 878.9 122.2 894.9 Q 128 911 139.6 919.2 Q 151.3 927.4 166.3 927.4 Q 182.1 927.4 193.4 919.2 Q 204.7 911 210.8 894.9 Q 217 878.9 217 856.3 L 217 488.7 Q 217 465.4 210.8 450 Q 204.7 434.6 193.7 426.1 Q 182.8 417.5 167.7 417.5 Q 145.1 417.5 131.1 436 Q 117 454.5 117 486.7 Q 117 509.9 117 533.5 Q 117 557.2 117 580.4 L 43.1 580.4 L 53.4 6.2 L 285.4 6.2 L 285.4 80.1 L 124.6 80.1 L 117.7 400.4 L 119.8 400.4 Q 125.3 387.4 135.9 375.8 Q 146.5 364.1 161.9 356.6 Q 177.3 349.1 197.8 349.1 Q 228.6 349.1 250.9 365.2 Q 273.1 381.2 285.1 411.4 Q 297.1 441.5 297.1 484.6 L 297.1 849.4 Q 297.1 896.6 281.3 930.2 Q 265.6 963.7 236.5 981.9 Q 207.4 1000 166.3 1000 Z" },
    // '6'
    { 0.3313, "M 167.7 1000 Q 136.2 1000 111.9 989.4 Q 87.6 978.8 70.5 958.9 Q 53.4 939.1 44.5 911 Q 35.6 883 35.6 847.4 L 35.6 147.8 Q 35.6 102.7 51 69.5 Q 66.4 36.3 95.8 18.1 Q 125.3 0 166.3 0 Q 206 0 234.8 17.8 Q 263.5 35.6 278.9 68.8 Q 294.3 102 294.3 147.2 L 294.3 276.5 L 217 276.5 L 217 140.3 Q 217 119.1 210.8 104 Q 204.7 89 193.7 80.8 Q 182.8 72.6 167 72.6 Q 149.9 72.6 138.6 81.1 Q 127.3 89.7 121.8 105.1 Q 116.4 120.5 116.4 141.7 L 116.4 402.5 L 118.4 402.5 Q 123.9 388.8 134.5 376.5 Q 145.1 364.1 160.8 355.6 Q 176.6 347 198.5 347 Q 228.6 347 251.5 363.1 Q 274.5 379.2 287.1 409 Q 299.8 438.7 299.8 481.2 L 299.8 848 Q 299.8 895.3 284.1 929.2 Q 268.3 963 238.5 981.5 Q 208.8 1000 167.7 1000 Z M 167.7 926.8 Q 182.8 926.8 194.4 918.9 Q 206 911 212.9 895.6 Q 219.7 880.2 219.7 856.9 L 219.7 488.7 Q 219.7 466.1 212.9 451.1 Q 206 436 194.7 428.1 Q 183.4 420.3 168.4 420.3 Q 152 420.3 140.3 428.8 Q 128.7 437.4 122.5 452.8 Q 116.4 468.2 116.4 488.7 L 116.4 856.3 Q 116.4 879.5 123.2 895.3 Q 130 911 141.7 918.9 Q 153.3 926.8 167.7 926.8 Z" },
    // '7'
    { 0.2971, "M 55.4 993.8 L 197.1 81.5 L 197.1 79.4 L 21.9 79.4 L 21.9 6.2 L 273.1 6.2 L 273.1 83.5 L 133.5 993.8 Z" },
    // '8'
    { 0.3388, "M 169.7 1000 Q 125.9 1000 95.5 981.5 Q 65 963 49.3 929.5 Q 33.5 896 33.5 850.8 L 33.5 605.7 Q 33.5 568.8 42.1 541.4 Q 50.7 514 68.1 496.6 Q 85.6 479.1 110.9 470.9 L 110.9 468.9 Q 78 457.9 59.2 426.8 Q 40.4 395.6 40.4 339.5 L 40.4 144.4 Q 40.4 100.6 55.4 68.1 Q 70.5 35.6 99.2 17.8 Q 128 0 169.7 0 Q 210.8 0 239.6 17.8 Q 268.3 35.6 283.4 67.8 Q 298.4 99.9 298.4 144.4 L 298.4 339.5 Q 298.4 395.6 279.6 426.8 Q 260.8 457.9 227.2 468.9 L 227.2 470.9 Q 253.3 479.1 270.7 496.6 Q 288.2 514 297.1 541.4 Q 306 568.8 306 605.7 L 306 850.8 Q 306 896.6 289.9 930.2 Q 273.8 963.7 243.3 981.9 Q 212.9 1000 169.7 1000 Z M 169.7 928.1 Q 186.9 928.1 199.5 919.6 Q 212.2 911 218.7 895.6 Q 225.2 880.2 225.2 858.3 L 225.2 577.7 Q 225.2 555.8 218.7 540.7 Q 212.2 525.7 199.9 517.1 Q 187.5 508.6 169.7 508.6 Q 152 508.6 139.6 517.1 Q 127.3 525.7 120.8 540.7 Q 114.3 555.8 114.3 577.7 L 114.3 858.3 Q 114.3 880.2 120.8 895.6 Q 127.3 911 139.6 919.6 Q 152 928.1 169.7 928.1 Z M 169.7 439.4 Q 185.5 439.4 196.4 432.2 Q 207.4 425.1 213.2 410.3 Q 219 395.6 219 373.7 L 219 136.2 Q 219 115.7 213.2 101 Q 207.4 86.2 196.4 78.7 Q 185.5 71.2 169.7 71.2 Q 154 71.2 143.1 78.7 Q 132.1 86.2 126.3 100.6 Q 120.5 115 120.5 136.2 L 120.5 373.7 Q 120.5 394.9 125.9 409.7 Q 131.4 424.4 142.7 431.9 Q 154 439.4 169.7 439.4 Z" },
    // '9'
    { 0.3313, "M 162.9 0 Q 194.4 0 219 10.6 Q 243.7 21.2 260.8 41.1 Q 277.9 60.9 286.4 89 Q 295 117 295 152.6 L 295 852.2 Q 295 897.3 279.6 930.5 Q 264.2 963.7 234.8 981.9 Q 205.3 1000 164.3 1000 Q 124.6 1000 95.8 982.2 Q 67.1 964.4 52 931.2 Q 37 898 37 852.8 L 37 723.5 L 113.6 723.5 L 113.6 859.7 Q 113.6 880.9 119.8 896 Q 125.9 911 137.2 919.2 Q 148.5 927.4 164.3 927.4 Q 180.7 927.4 192 918.9 Q 203.3 910.3 208.8 894.9 Q 214.2 879.5 214.2 858.3 L 214.2 597.5 L 212.2 597.5 Q 207.4 611.2 196.8 623.5 Q 186.2 635.9 170.1 644.4 Q 154 653 132.8 653 Q 102 653 79.4 636.9 Q 56.8 620.8 44.1 591 Q 31.5 561.3 31.5 518.8 L 31.5 152 Q 31.5 104.7 47.2 70.8 Q 63 37 92.7 18.5 Q 122.5 0 162.9 0 Z M 162.9 73.2 Q 147.8 73.2 136.2 81.1 Q 124.6 89 118.1 104.4 Q 111.6 119.8 111.6 143.1 L 111.6 511.3 Q 111.6 533.9 118.1 548.9 Q 124.6 564 135.9 571.9 Q 147.2 579.7 162.2 579.7 Q 179.3 579.7 190.6 571.2 Q 201.9 562.6 208.1 547.2 Q 214.2 531.8 214.2 511.3 L 214.2 143.7 Q 214.2 120.5 207.7 104.7 Q 201.2 89 189.6 81.1 Q 178 73.2 162.9 73.2 Z" },
    // ':'
    { 0.1848, "M 92.4 374.0 Q 69.8 374.0 54.4 358.3 Q 39.0 342.6 39.0 320.0 Q 39.0 296.8 54.4 281.4 Q 69.8 266.0 92.4 266.0 Q 115.0 266.0 130.0 281.4 Q 145.1 296.8 145.1 320.0 Q 145.1 342.6 130.0 358.3 Q 115.0 374.0 92.4 374.0 Z M 92.4 734.0 Q 69.8 734.0 54.4 718.3 Q 39.0 702.6 39.0 680.0 Q 39.0 656.8 54.4 641.4 Q 69.8 626.0 92.4 626.0 Q 115.0 626.0 130.0 641.4 Q 145.1 656.8 145.1 680.0 Q 145.1 702.6 130.0 718.3 Q 115.0 734.0 92.4 734.0 Z" },
};

static constexpr VectorGlyphData kRailsGlyphs[11] = {
    // '0'
    { 0.8184, "M 363.3 970.7 L 363.3 1000 L 367.3 1000 Q 546.9 1000 649.4 873.6 Q 751.8 748.5 751.8 501 Q 751.8 253.5 649.4 128.4 Q 546.9 2.7 367.3 2.7 L 363.3 2.7 L 363.3 31.9 L 367.3 31.9 Q 526.9 31.9 621.4 152.4 Q 715.9 272.8 715.9 501 Q 715.9 729.2 621.4 849.6 Q 526.3 970.7 367.3 970.7 Z M 586.8 822.4 Q 668.7 713.9 668.7 501 Q 668.7 288.1 586.8 179.6 Q 505 71.2 367.3 71.2 Q 228.9 71.2 148.4 179.6 Q 66.5 288.1 66.5 501 Q 66.5 713.9 148.4 822.4 Q 229.5 931.5 367.3 931.5 Q 505 931.5 586.8 822.4 Z M 367.3 898.2 Q 246.2 898.2 175 796.4 Q 103.1 695.3 103.1 501 Q 103.1 306.7 175 205.6 Q 246.2 104.5 367.3 104.5 Q 489 104.5 560.9 205.6 Q 632.1 306.7 632.1 501 Q 632.1 695.3 560.9 796.4 Q 489 898.2 367.3 898.2 Z M 371.3 858.9 L 371.3 829.7 L 367.3 829.7 Q 284.8 829.7 236.2 745.2 Q 187 660.7 187 501 Q 187 341.3 236.2 256.8 Q 284.8 173 367.3 173 L 371.3 173 L 371.3 143.7 L 367.3 143.7 Q 268.1 143.7 209.6 232.2 Q 150.4 321.4 150.4 501 Q 150.4 680.6 209.6 769.8 Q 268.8 858.9 367.3 858.9 Z" },
    // '1'
    { 0.4923, "M 277.4 981.4 L 312 981.4 L 312 21.3 L 277.4 21.3 Z M 395.9 21.3 L 361.3 21.3 L 361.3 981.4 L 395.9 981.4 Z M 232.2 103.1 L 232.2 64.5 L 19.3 200.3 L 19.3 238.9 Z M 232.2 154.4 L 19.3 290.1 L 19.3 328.7 L 232.2 192.9 Z" },
    // '2'
    { 0.7432, "M 81.2 875.6 L 81.2 908.2 L 692.6 908.2 L 692.6 875.6 L 127.1 875.6 L 435.8 548.9 Q 517 462.4 546.9 401.9 Q 577.5 340 577.5 274.8 Q 577.5 214.9 546.2 167.7 Q 514.3 121.8 457.8 95.1 Q 401.2 69.2 327.3 69.2 Q 252.8 69.2 194.9 99.1 Q 137.1 129.1 104.5 181.6 Q 71.2 234.9 71.2 302.1 L 71.2 310 L 107.1 310 L 107.1 302.1 Q 107.1 243.5 135.7 198.9 Q 165 153 214.2 127.7 Q 263.5 101.8 327.3 101.8 Q 423.2 101.8 481.7 149.7 Q 540.9 198.9 540.9 274.8 Q 540.9 332 513.6 389.9 Q 487 446.4 412.5 525 Z M 81.8 948.1 L 81.8 981.4 L 692.6 981.4 L 692.6 948.1 Z M 155 301.4 L 155 310 L 191 310 L 191 301.4 Q 191 246.8 231.5 208.9 Q 271.5 171 327.3 171 L 331.3 171 L 331.3 141.7 L 327.3 141.7 Q 252.8 141.7 204.3 186.3 Q 155 231.5 155 301.4 Z M 477.7 568.9 L 221.6 838.3 L 266.1 838.3 L 504.3 592.8 Q 566.2 528.9 599.5 479 Q 633.4 428.5 647.4 378.6 Q 661.3 329.3 661.3 274.8 Q 661.3 192.9 620.1 130.4 Q 579.5 69.9 503.7 34.6 Q 429.8 0 327.3 0 L 322.7 0 L 322.7 29.3 L 327.3 29.3 Q 415.2 29.3 483 60.5 Q 548.9 91.8 587.5 147.7 Q 624.8 204.3 624.8 274.8 Q 624.8 324 611.4 369.9 Q 598.8 413.8 566.2 461.7 Q 532.9 511.6 477.7 568.9 Z" },
    // '3'
    { 0.7731, "M 348.6 970.7 L 348.6 1000 L 352.6 1000 Q 462.4 1000 542.2 963.4 Q 624.1 926.8 668.7 861.6 Q 713.2 797.1 713.2 709.2 Q 713.2 610.1 663.3 544.9 Q 612.1 479.7 523 461.7 L 523.6 487 Q 600.1 459.7 640.1 401.9 Q 681.3 343.3 681.3 266.1 Q 681.3 145.7 590.2 73.9 Q 499 2.7 345.3 2.7 L 341.3 2.7 L 341.3 31.9 L 345.3 31.9 Q 433.8 31.9 501.7 61.2 Q 568.2 89.8 605.5 143 Q 642.7 196.3 642.7 266.1 Q 642.7 341.3 602.1 395.9 Q 561.5 450.4 488.4 471.7 L 488.4 482.4 Q 569.5 493 622.8 556.2 Q 674.7 620.1 674.7 709.2 Q 674.7 785.1 633.4 844.3 Q 591.5 904.2 519.6 936.8 Q 447.1 970.7 352.6 970.7 Z M 79.8 282.1 L 116.4 282.1 Q 119.1 200.9 182.3 151.7 Q 244.8 103.1 345.3 103.1 Q 437.1 103.1 493.7 147.7 Q 550.9 192.9 550.9 266.1 Q 550.9 338 497.7 381.9 Q 445.1 426.5 358 426.5 L 285.4 426.5 L 285.4 459.1 L 358 459.1 Q 463.7 459.1 526.3 406.5 Q 588.8 354.6 588.8 266.1 Q 588.8 179.6 521.6 124.4 Q 454.4 69.9 345.3 69.9 Q 268.1 69.9 210.2 96.5 Q 151.7 123.1 117.1 171 Q 83.2 217.6 79.8 282.1 Z M 163 282.1 L 198.9 282.1 Q 201.6 235.5 244.8 203.6 Q 286.8 171.7 345.3 171.7 L 350 171.7 L 350 142.4 L 345.3 142.4 Q 267.5 142.4 217.6 180.3 Q 167 218.9 163 282.1 Z M 179 709.2 L 143 709.2 Q 147.7 777.1 204.9 818.4 Q 261.5 858.9 352.6 858.9 L 356.6 858.9 L 356.6 829.7 L 352.6 829.7 Q 280.1 829.7 232.2 795.7 Q 184.3 763.1 179 709.2 Z M 95.8 709.2 L 59.9 709.2 Q 62.5 811 143 870.9 Q 221.6 931.5 352.6 931.5 Q 433.1 931.5 493 902.9 Q 553.6 874.9 587.5 825 Q 620.8 774.5 620.8 709.2 Q 620.8 611.4 550.9 556.9 Q 481.7 502.3 358 502.3 L 285.4 502.3 L 285.4 534.9 L 358 534.9 Q 463.7 534.9 523 581.5 Q 582.8 628.7 582.8 709.2 Q 582.8 793.7 519 845.6 Q 455.8 898.2 352.6 898.2 Q 238.2 898.2 169 847 Q 99.8 795.7 95.8 709.2 Z" },
    // '4'
    { 0.7725, "M 33.3 684 L 33.3 716.6 L 473.1 716.6 L 473.1 684 L 72.5 684 Q 143 564.9 240.2 415.8 Q 340 264.1 459.7 89.2 L 459.7 24 Q 406.5 100.5 314.7 239.5 Q 256.8 327.3 168.3 466.4 Q 107.8 560.9 33.3 684 Z M 155 649.4 L 191.6 649.4 Q 211.6 614.1 232.2 580.2 Q 247.5 554.9 295.4 478.4 Q 342 405.2 365.3 369.3 Q 423.8 280.8 426.5 276.8 Q 453.8 236.2 462.4 225.5 L 462.4 167.7 Q 395.9 263.5 341.3 347.3 Q 282.1 438.5 233.5 517 Q 192.9 582.8 155 649.4 Z M 33.3 765.8 L 33.3 798.4 L 473.1 798.4 L 473.1 765.8 Z M 507.7 21.3 L 507.7 981.4 L 542.2 981.4 L 542.2 21.3 Z M 591.5 21.3 L 591.5 716.6 L 745.8 716.6 L 745.8 684 L 626.1 684 L 626.1 21.3 Z M 591.5 765.8 L 591.5 981.4 L 626.1 981.4 L 626.1 798.4 L 745.8 798.4 L 745.8 765.8 Z" },
    // '5'
    { 0.7678, "M 497.7 897.5 Q 558.9 864.3 594.1 805.1 Q 628.7 746.5 628.7 670 Q 628.7 593.5 596.1 534.9 Q 563.5 477 505.7 442.4 Q 447.1 409.2 373.3 409.2 Q 321.4 409.2 275.4 430.5 Q 230.2 452.4 204.3 490.4 L 246.2 53.9 L 664.7 53.9 L 664.7 21.3 L 212.2 21.3 L 161 560.2 L 192.3 560.2 Q 248.2 445.1 373.3 445.1 Q 438.5 445.1 487 473.7 Q 536.3 503 564.9 552.9 Q 592.8 604.1 592.8 670 Q 592.8 736.5 562.9 787.8 Q 531.6 840.3 479 868.9 Q 425.8 898.2 356.6 898.2 Q 254.2 898.2 187.6 846.3 Q 119.8 793.7 113.1 709.9 L 76.5 709.9 Q 79.2 774.5 117.1 825 Q 154.4 874.9 215.6 902.9 Q 276.8 931.5 356.6 931.5 Q 436.5 931.5 497.7 897.5 Z M 358 858.9 L 361.9 858.9 L 361.9 829.7 L 358 829.7 Q 292.1 829.7 247.5 796.4 Q 202.9 763.8 196.9 709.9 L 160.3 709.9 Q 165 776.4 219.6 817.7 Q 274.1 858.9 358 858.9 Z M 129.7 21.3 L 78.5 560.2 L 114.4 560.2 L 165.7 21.3 Z M 352 970.7 L 352 1000 L 356.6 1000 Q 464.4 1000 545.6 958.1 Q 626.1 917.5 671.3 841.7 Q 715.9 767.1 715.9 666 Q 715.9 564.9 674.7 489.7 Q 632.7 416.5 556.9 375.2 Q 481 335.3 376.6 335.3 L 366.6 335.3 Q 359.9 335.3 356.6 336 L 356.6 364.6 L 372.6 364.6 Q 467.1 364.6 535.6 401.2 Q 604.8 438.5 642.7 506.3 Q 680 574.9 680 666 Q 680 755.8 639.4 824.4 Q 598.8 893.5 525.6 932.1 Q 453.1 970.7 356.6 970.7 Z M 285.4 93.8 L 282.8 126.4 L 664.7 126.4 L 664.7 93.8 Z" },
    // '6'
    { 0.7898, "M 368.6 926.8 Q 450.4 926.8 513 894.2 Q 574.9 862.9 611.4 805.1 Q 646.7 747.8 646.7 674 Q 646.7 594.8 611.4 533.6 Q 576.2 473.7 513 438.5 Q 450.4 403.9 368.6 403.9 Q 294.1 403.9 232.9 439.1 Q 171 475.7 136.4 536.3 Q 100.5 596.8 100.5 674 Q 100.5 745.8 136.4 802.4 Q 171 860.3 232.9 893.5 Q 294.1 926.8 368.6 926.8 Z M 369.3 854.3 L 373.9 854.3 L 373.9 825.7 L 369.3 825.7 Q 300.1 825.7 256.8 783.1 Q 212.2 740.5 212.2 676.6 Q 212.2 602.8 256.8 554.2 Q 300.7 505.7 369.3 505.7 L 373.9 505.7 L 373.9 476.4 L 369.3 476.4 Q 312 476.4 269.5 503 Q 226.2 529.6 200.9 574.9 Q 176.3 619.4 176.3 676.6 Q 176.3 751.2 230.2 802.4 Q 284.1 854.3 369.3 854.3 Z M 368.6 894.2 Q 303.4 894.2 250.2 864.9 Q 198.3 836.3 167 786.4 Q 136.4 737.2 136.4 674 Q 136.4 605.5 167 552.2 Q 198.9 497.7 250.2 467.7 Q 302.7 437.1 368.6 437.1 Q 439.1 437.1 494.3 467.1 Q 548.9 497 580.2 550.2 Q 610.8 603.5 610.8 674 Q 610.8 739.2 580.2 788.4 Q 549.6 838.3 494.3 866.3 Q 439.1 894.2 368.6 894.2 Z M 364.6 966.7 L 364.6 996 L 368.6 996 Q 477.7 996 558.9 956.1 Q 640.7 915.5 685.3 843.6 Q 729.9 771.1 729.9 674 Q 729.9 570.9 685.3 495.7 Q 640.7 421.2 558.9 377.2 Q 478.4 335.3 368.6 335.3 L 364.6 335.3 L 364.6 364.6 L 368.6 364.6 Q 464.4 364.6 537.6 403.9 Q 610.8 443.1 652 512.3 Q 693.3 582.8 693.3 674 Q 693.3 759.8 652 826.3 Q 611.4 892.2 537.6 929.5 Q 464.4 966.7 368.6 966.7 Z M 135.1 471.7 L 164.3 443.8 Q 169.7 364.6 195.6 305.4 Q 221.6 244.2 266.1 209.6 Q 310.7 174.3 368.6 174.3 L 373.3 174.3 L 373.3 145 L 368.6 145 Q 297.4 145 246.2 187.6 Q 194.3 230.2 165.7 304.1 Q 137.1 377.2 135.1 471.7 Z M 66.5 517.6 L 66.5 583.5 L 92.5 528.9 Q 95.1 331.3 169 217.6 Q 242.2 105.8 368.6 105.8 Q 421.8 105.8 469.7 125.1 Q 515 145 546.2 179 Q 576.8 214.2 581.5 256.8 L 617.4 256.8 Q 611.4 206.3 576.2 163.7 Q 540.3 121.8 486.4 97.1 Q 432.5 72.5 368.6 72.5 Q 276.1 72.5 208.3 126.4 Q 140.4 181 103.8 280.8 Q 66.5 381.2 66.5 517.6 Z M 665.3 256.8 L 701.3 256.8 Q 695.9 182.3 651.4 125.7 Q 607.5 69.9 533.6 36.6 Q 461.7 4 368.6 4 L 364.6 4 L 364.6 33.3 L 368.6 33.3 Q 447.1 33.3 513.6 62.5 Q 579.5 91.8 620.1 142.4 Q 660 192.3 665.3 256.8 Z" },
    // '7'
    { 0.6873, "M 610.1 53.9 L 137.7 981.4 L 179 981.4 L 644 53.9 L 644 21.3 L 43.2 21.3 L 43.2 53.9 Z M 644 151.7 L 230.9 981.4 L 271.5 981.4 L 644 223.6 Z M 43.2 97.8 L 43.2 130.4 L 519.6 130.4 L 536.9 97.8 Z" },
    // '8'
    { 0.7804, "M 337.3 970.7 L 337.3 1000 L 342 1000 Q 452.4 1000 536.3 964.1 Q 620.8 927.5 667.3 863.6 Q 713.9 799.1 713.9 714.6 Q 713.9 636.1 664.7 566.9 Q 614.8 497.7 520.3 477 L 521 493 Q 599.5 464.4 640.7 401.9 Q 682 340.7 682 274.1 Q 682 191.6 639.4 131.1 Q 596.1 69.2 520.3 35.9 Q 443.8 2 342 2 L 337.3 2 L 337.3 24 L 342 24 Q 431.1 24 499 56.6 Q 568.2 89.8 606.8 145 Q 646 202.3 646 274.1 Q 646 348 601.5 403.2 Q 556.9 459.1 488.4 475.7 L 488.4 495.7 Q 541.6 503.7 583.5 534.3 Q 626.1 564.9 652 612.1 Q 678 659.3 678 714.6 Q 678 787.8 634.7 846.3 Q 590.2 904.9 515 937.5 Q 438.5 970.7 342 970.7 Z M 563.5 164.3 Q 530.9 117.8 473.7 90.5 Q 417.8 63.9 342 63.9 Q 265.5 63.9 209.6 90.5 Q 152.4 117.1 119.1 164.3 Q 86.5 210.9 86.5 274.1 Q 86.5 336 119.1 382.6 Q 152.4 429.8 209.6 456.4 Q 265.5 483 342 483 Q 417.8 483 473.7 456.4 Q 530.9 429.1 563.5 382.6 Q 595.5 336 595.5 274.1 Q 595.5 212.2 563.5 164.3 Z M 123.1 274.1 Q 123.1 196.3 184.3 147 Q 245.5 97.8 342 97.8 Q 405.9 97.8 455.1 120.4 Q 503.7 143 532.9 183.6 Q 560.9 223.6 560.9 274.1 Q 560.9 354 500.3 403.9 Q 439.1 453.8 342 453.8 Q 244.8 453.8 183.6 403.9 Q 123.1 355.3 123.1 274.1 Z M 209.6 274.1 Q 209.6 228.2 247.5 197.6 Q 284.1 167 342 167 L 346 167 L 346 137.7 L 342 137.7 Q 267.5 137.7 220.2 175.6 Q 173 213.6 173 274.1 Q 173 336 220.2 375.2 Q 267.5 414.5 342 414.5 L 346 414.5 L 346 385.2 L 342 385.2 Q 284.8 385.2 247.5 353.3 Q 209.6 322.7 209.6 274.1 Z M 627.4 709.2 Q 627.4 611.4 553.6 558.2 Q 480.4 505.7 342 505.7 Q 213.6 505.7 140.4 560.9 Q 66.5 616.8 66.5 713.9 Q 66.5 813.7 141.1 872.3 Q 216.2 931.5 342 931.5 Q 425.8 931.5 489.7 902.9 Q 554.2 874.3 590.8 823.7 Q 627.4 774.5 627.4 709.2 Z M 102.5 713.9 Q 102.5 632.7 168.3 583.5 Q 232.9 534.9 342 534.9 Q 459.1 534.9 525.6 581.5 Q 591.5 628.7 591.5 709.2 Q 591.5 763.1 559.5 806.4 Q 526.3 850.3 471.1 873.6 Q 415.2 898.2 342 898.2 Q 232.9 898.2 168.3 847.6 Q 102.5 797.7 102.5 713.9 Z M 231.5 635.4 Q 274.8 604.1 342 604.1 L 346 604.1 L 346 574.9 L 342 574.9 Q 254.2 574.9 203.6 612.8 Q 153 650.7 153 715.9 Q 153 781.8 203.6 820.4 Q 254.2 858.9 342 858.9 L 346 858.9 L 346 829.7 L 342 829.7 Q 274.1 829.7 231.5 797.7 Q 189 765.8 189 715.9 Q 189 666 231.5 635.4 Z" },
    // '9'
    { 0.7898, "M 324.7 930.1 Q 471.1 930.1 553.6 810.4 Q 635.4 691.3 635.4 478.4 Q 635.4 368.6 600.8 276.8 Q 566.2 184.3 498.3 127.7 Q 429.8 71.9 328 71.9 Q 252.8 71.9 192.3 105.8 Q 130.4 140.4 95.8 197.6 Q 59.9 255.5 59.9 328 Q 59.9 405.2 95.8 465.7 Q 130.4 526.9 192.3 563.5 Q 252.8 599.5 328 599.5 Q 395.2 599.5 450.4 575.5 Q 505.7 552.2 543.6 507.7 Q 581.5 462.4 595.5 399.9 Q 599.5 438.5 599.5 478.4 Q 599.5 678 527.6 787.8 Q 455.8 897.5 324.7 897.5 Q 227.5 897.5 170.3 855 Q 111.1 813 100.5 734.5 L 64.5 734.5 Q 74.5 827 143.7 878.2 Q 212.9 930.1 324.7 930.1 Z M 324.7 858.3 L 328.7 858.3 L 328.7 828.3 L 324.7 828.3 Q 272.8 828.3 232.2 800.4 Q 191.6 773.8 184.3 734.5 L 148.4 734.5 Q 154.4 787.1 205.6 822.4 Q 256.8 858.3 324.7 858.3 Z M 324.7 635.4 L 324.7 664.7 L 334.7 664.7 Q 409.2 664.7 473.1 636.1 Q 538.9 606.8 564.2 563.5 L 568.2 526.3 Q 534.9 580.2 473.1 607.5 Q 409.8 635.4 324.7 635.4 Z M 328.7 526.9 L 332.7 526.9 L 332.7 497.7 L 328.7 497.7 Q 262.1 497.7 216.9 447.8 Q 171 398.5 171 326 Q 171 261.5 216.9 217.6 Q 262.1 173.7 328.7 173.7 L 332.7 173.7 L 332.7 144.4 L 328.7 144.4 Q 244.8 144.4 190.3 195.6 Q 135.7 246.2 135.7 326 Q 135.7 383.9 161 429.1 Q 186.3 475 229.5 501 Q 273.5 526.9 328.7 526.9 Z M 328 566.2 Q 262.8 566.2 209.6 534.9 Q 157.7 504.3 126.4 449.1 Q 95.8 395.9 95.8 328 Q 95.8 264.8 126.4 214.2 Q 157.7 163 209.6 134.4 Q 262.8 105.1 328 105.1 Q 395.9 105.1 451.1 136.4 Q 504.3 167.7 538.3 221.6 Q 570.2 275.4 570.2 342 Q 570.2 405.2 538.9 456.4 Q 506.3 508.3 452.4 536.9 Q 397.2 566.2 328 566.2 Z M 320.7 970.1 L 320.7 999.3 L 324.7 999.3 Q 514.3 999.3 618.8 862.9 Q 723.2 727.9 723.2 478.4 Q 723.2 252.2 619.4 127.7 Q 515.6 3.3 328 3.3 L 324 3.3 L 324 32.6 L 328 32.6 Q 437.8 32.6 518.3 87.2 Q 598.1 141.7 643.4 241.5 Q 687.3 342 687.3 478.4 Q 687.3 632.1 644 742.5 Q 600.8 852.3 519 911.5 Q 438.5 970.1 324.7 970.1 Z" },
    // ':'
    { 0.3200, "M 123.8 366.6 L 123.8 391.9 Q 178.3 391.9 216.2 356 Q 253.5 320 253.5 268.8 Q 253.5 217.6 216.2 181.6 Q 178.3 145.7 123.8 145.7 L 123.8 171 Q 167.7 172.3 194.9 199.6 Q 222.9 228.2 222.9 268.8 Q 222.9 309.4 194.9 337.3 Q 166.3 365.3 123.8 366.6 Z M 79.2 713.2 Q 59.9 732.5 59.9 758.5 Q 59.9 784.4 79.2 803.7 Q 97.8 822.4 123.8 822.4 Q 149.7 822.4 168.3 803.7 Q 187 785.1 187 758.5 Q 187 731.9 168.3 713.2 Q 149.7 694.6 123.8 694.6 Q 97.8 694.6 79.2 713.2 Z M 99.1 782.4 Q 89.2 771.1 89.2 758.5 Q 89.2 745.8 99.1 734.5 Q 109.1 723.9 123.8 723.9 Q 138.4 723.9 148.4 734.5 Q 157.7 745.8 157.7 758.5 Q 157.7 771.1 148.4 782.4 Q 138.4 793.1 123.8 793.1 Q 109.1 793.1 99.1 782.4 Z M 123.8 856.3 L 123.8 881.6 Q 178.3 881.6 216.2 845.6 Q 253.5 809.7 253.5 758.5 Q 253.5 707.3 216.2 671.3 Q 178.3 635.4 123.8 635.4 L 123.8 660.7 Q 167.7 662 194.9 689.3 Q 222.9 718.6 222.9 758.5 Q 222.9 799.1 194.9 827 Q 166.3 855 123.8 856.3 Z M 79.2 223.6 Q 59.9 242.8 59.9 268.8 Q 59.9 294.7 79.2 314 Q 97.8 332.7 123.8 332.7 Q 149.7 332.7 168.3 314 Q 187 295.4 187 268.8 Q 187 242.2 168.3 223.6 Q 149.7 204.9 123.8 204.9 Q 97.8 204.9 79.2 223.6 Z M 99.1 292.7 Q 89.2 281.4 89.2 268.8 Q 89.2 256.2 99.1 244.8 Q 109.1 234.2 123.8 234.2 Q 138.4 234.2 148.4 244.8 Q 157.7 256.2 157.7 268.8 Q 157.7 281.4 148.4 292.7 Q 138.4 303.4 123.8 303.4 Q 109.1 303.4 99.1 292.7 Z" },
};


inline int VectorGlyphIndex(wchar_t ch) {
    if (ch >= L'0' && ch <= L'9') return (int)(ch - L'0');
    if (ch == L':') return 10;
    return 0;
}

inline const VectorGlyphData& GetVectorGlyph(const std::wstring& style, wchar_t ch) {
    int idx = VectorGlyphIndex(ch);
    if (style == L"macosTall") return kTallGlyphs[idx];
    if (style == L"macosRails") return kRailsGlyphs[idx];
    return kStencilGlyphs[idx];
}

inline double GetVectorTabularAdvanceRatio(const std::wstring& style) {
    const VectorGlyphData* tbl = (style == L"macosTall") ? kTallGlyphs
                            : (style == L"macosRails") ? kRailsGlyphs
                                                       : kStencilGlyphs;
    double maxAdv = 0.0;
    for (int i = 0; i < 10; ++i) {
        if (tbl[i].advanceRatio > maxAdv) maxAdv = tbl[i].advanceRatio;
    }
    return maxAdv;
}

inline void GetTallWeightOffset(double stretchRatio, double& outOx, double& outOy) {
    const auto& fw = g_settings.minimalist.fontWeight;
    double ox = 0.0;
    if (fw == L"thin") ox = -11.0;
    else if (fw == L"light") ox = -5.0;
    else if (fw == L"semibold") ox = 7.0;
    else if (fw == L"bold") ox = 13.0;
    else ox = 0.0; // default / normal: base contour at 175% stretch

    // Compensate vertical bar thickness for verticalStretch so horizontal bars and
    // vertical stems remain optically uniform from 100% to 240% across all weights.
    double oy = ((36.3 + ox) / stretchRatio) - 36.3;
    oy = std::clamp(oy, -19.0, 19.0);
    outOx = ox;
    outOy = oy;
}

struct ParsedGlyphSeg {
    bool isQuad = false;
    double x1 = 0.0, y1 = 0.0;
    double x2 = 0.0, y2 = 0.0;
};

struct ParsedGlyphContour {
    double startX = 0.0, startY = 0.0;
    std::vector<ParsedGlyphSeg> segs;
};

inline std::pair<double, double> OutwardUnitNormal(double dx, double dy) {
    double len = std::hypot(dx, dy);
    if (len < 1e-6) return { 0.0, 0.0 };
    // TrueType outer contours become CCW in Y-down; outward normal is (dy, -dx)/len
    return { dy / len, -dx / len };
}

inline std::pair<double, double> MiterOffset(
    std::pair<double, double> n1,
    std::pair<double, double> n2,
    double ox,
    double oy)
{
    double mx = n1.first + n2.first;
    double my = n1.second + n2.second;
    double mlen = std::hypot(mx, my);
    if (mlen < 1e-4) return { n1.first * ox, n1.second * oy };
    double dot = n1.first * n2.first + n1.second * n2.second;
    double denom = std::max(0.65, 1.0 + dot);
    double sx = mx / denom;
    double sy = my / denom;
    double slen = std::hypot(sx, sy);
    double maxMiter = (dot < -0.45) ? 1.08 : 1.42;
    if (slen > maxMiter) {
        sx = (sx / slen) * maxMiter;
        sy = (sy / slen) * maxMiter;
    }
    return { sx * ox, sy * oy };
}

wuxm::PathGeometry BuildVectorPathGeometry(
    const char* d,
    double scaleX,
    double scaleY,
    double padX,
    double padY,
    double offsetX = 0.0,
    double offsetY = 0.0,
    bool isTallColon = false)
{
    wuxm::PathGeometry geom;
    geom.FillRule(wuxm::FillRule::Nonzero);

    bool hasOffset = (std::abs(offsetX) > 1e-5 || std::abs(offsetY) > 1e-5);
    const char* p = d;

    // Parse all contours (automatically appending explicit closing edge if last endpoint != start)
    std::vector<ParsedGlyphContour> contours;
    ParsedGlyphContour current;
    bool inContour = false;

    auto finishContour = [&]() {
        if (!inContour || current.segs.empty()) {
            current = ParsedGlyphContour{};
            inContour = false;
            return;
        }
        const auto& last = current.segs.back();
        if (std::hypot(last.x2 - current.startX, last.y2 - current.startY) > 0.01) {
            current.segs.push_back({ false, 0.0, 0.0, current.startX, current.startY });
        }
        contours.push_back(std::move(current));
        current = ParsedGlyphContour{};
        inContour = false;
    };

    while (*p) {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n' || *p == ',') ++p;
        if (!*p) break;
        char cmd = *p++;
        if (cmd == 'M') {
            double x = 0.0, y = 0.0;
            if (!ParseAsciiDouble(p, x) || !ParseAsciiDouble(p, y)) break;
            finishContour();
            current.startX = x;
            current.startY = y;
            inContour = true;
        } else if (cmd == 'L' && inContour) {
            double x = 0.0, y = 0.0;
            if (!ParseAsciiDouble(p, x) || !ParseAsciiDouble(p, y)) break;
            current.segs.push_back({ false, 0.0, 0.0, x, y });
        } else if (cmd == 'Q' && inContour) {
            double x1 = 0.0, y1 = 0.0, x2 = 0.0, y2 = 0.0;
            if (!ParseAsciiDouble(p, x1) || !ParseAsciiDouble(p, y1) ||
                !ParseAsciiDouble(p, x2) || !ParseAsciiDouble(p, y2)) break;
            current.segs.push_back({ true, x1, y1, x2, y2 });
        } else if (cmd == 'Z' && inContour) {
            finishContour();
        }
    }
    finishContour();

    for (const auto& c : contours) {
        size_t n = c.segs.size();
        if (n == 0) continue;

        // Keep tall colon dots perfectly circular and vertically centered regardless of verticalStretch
        double cyAnchor = (isTallColon && c.startY < 500.0) ? 320.0 : 680.0;
        auto MapPt = [&](double x, double y) -> winrt::Windows::Foundation::Point {
            if (isTallColon) {
                return Pt(padX + x * scaleX, padY + cyAnchor * scaleY + (y - cyAnchor) * scaleX);
            }
            return Pt(padX + x * scaleX, padY + y * scaleY);
        };

        if (!hasOffset) {
            wuxm::PathFigure fig;
            fig.IsFilled(true);
            fig.IsClosed(true);
            fig.StartPoint(MapPt(c.startX, c.startY));
            for (const auto& s : c.segs) {
                if (!s.isQuad) {
                    wuxm::LineSegment seg;
                    seg.Point(MapPt(s.x2, s.y2));
                    fig.Segments().Append(seg);
                } else {
                    wuxm::QuadraticBezierSegment seg;
                    seg.Point1(MapPt(s.x1, s.y1));
                    seg.Point2(MapPt(s.x2, s.y2));
                    fig.Segments().Append(seg);
                }
            }
            geom.Figures().Append(fig);
            continue;
        }

        double ox = isTallColon ? (offsetX * 0.65) : offsetX;
        double oy = isTallColon ? (offsetX * 0.65) : offsetY;

        std::vector<std::pair<double, double>> pts;
        pts.reserve(n + 1);
        pts.emplace_back(c.startX, c.startY);

        std::vector<std::pair<double, double>> startNorms;
        std::vector<std::pair<double, double>> endNorms;
        startNorms.reserve(n);
        endNorms.reserve(n);

        double px = c.startX, py = c.startY;
        for (size_t i = 0; i < n; ++i) {
            const auto& s = c.segs[i];
            if (!s.isQuad) {
                auto nv = OutwardUnitNormal(s.x2 - px, s.y2 - py);
                startNorms.push_back(nv);
                endNorms.push_back(nv);
                px = s.x2;
                py = s.y2;
            } else {
                auto nv1 = OutwardUnitNormal(s.x1 - px, s.y1 - py);
                auto nv2 = OutwardUnitNormal(s.x2 - s.x1, s.y2 - s.y1);
                if (nv1.first * nv1.first + nv1.second * nv1.second < 1e-6) {
                    nv1 = OutwardUnitNormal(s.x2 - px, s.y2 - py);
                }
                if (nv2.first * nv2.first + nv2.second * nv2.second < 1e-6) {
                    nv2 = nv1;
                }
                startNorms.push_back(nv1);
                endNorms.push_back(nv2);
                px = s.x2;
                py = s.y2;
            }
            pts.emplace_back(px, py);
        }

        std::vector<std::pair<double, double>> offPts;
        offPts.reserve(n + 1);
        for (size_t i = 0; i <= n; ++i) {
            size_t prevIdx = (i == 0) ? (n - 1) : (i - 1);
            size_t nextIdx = (i == n) ? 0 : i;
            auto sh = MiterOffset(endNorms[prevIdx], startNorms[nextIdx], ox, oy);
            offPts.emplace_back(pts[i].first + sh.first, pts[i].second + sh.second);
        }

        struct OffsetSeg {
            bool isQuad = false;
            double x0 = 0.0, y0 = 0.0;
            double x1 = 0.0, y1 = 0.0;
            double x2 = 0.0, y2 = 0.0;
        };

        std::vector<OffsetSeg> osegs;
        osegs.reserve(n);
        for (size_t i = 0; i < n; ++i) {
            const auto& s = c.segs[i];
            OffsetSeg os;
            os.isQuad = s.isQuad;
            os.x0 = offPts[i].first;
            os.y0 = offPts[i].second;
            os.x2 = offPts[i + 1].first;
            os.y2 = offPts[i + 1].second;
            if (s.isQuad) {
                auto shQ = MiterOffset(startNorms[i], endNorms[i], ox, oy);
                os.x1 = s.x1 + shQ.first;
                os.y1 = s.y1 + shQ.second;
            }
            osegs.push_back(os);
        }

        // Remove local self-intersecting offset loops at acute concave notches and
        // narrow inner counters (e.g. '4' apex, '1'/'5'/'6'/'9' crotches at Bold/SemiBold).
        auto segIntersect = [](double ax, double ay, double bx, double by,
                               double cx, double cy, double dx, double dy,
                               double& outT, double& outU, double& outIx, double& outIy) -> bool {
            double rx = bx - ax, ry = by - ay;
            double sx = dx - cx, sy = dy - cy;
            double denom = rx * sy - ry * sx;
            if (std::abs(denom) < 1e-6) return false;
            double qpx = cx - ax, qpy = cy - ay;
            double t = (qpx * sy - qpy * sx) / denom;
            double u = (qpx * ry - qpy * rx) / denom;
            if (t > 1e-4 && t < 1.0 - 1e-4 && u > 1e-4 && u < 1.0 - 1e-4) {
                outT = t;
                outU = u;
                outIx = ax + t * rx;
                outIy = ay + t * ry;
                return true;
            }
            return false;
        };

        for (int pass = 0; pass < 16; ++pass) {
            size_t m = osegs.size();
            if (m < 4) break;
            bool trimmed = false;
            size_t maxGap = std::min<size_t>(8, m / 2);
            for (size_t gap = 2; gap <= maxGap && !trimmed; ++gap) {
                for (size_t i = 0; i < m; ++i) {
                    size_t j = (i + gap) % m;
                    double t = 0.0, u = 0.0, ix = 0.0, iy = 0.0;
                    if (segIntersect(osegs[i].x0, osegs[i].y0, osegs[i].x2, osegs[i].y2,
                                     osegs[j].x0, osegs[j].y0, osegs[j].x2, osegs[j].y2,
                                     t, u, ix, iy)) {
                        if (osegs[i].isQuad) {
                            osegs[i].x1 = osegs[i].x0 + (osegs[i].x1 - osegs[i].x0) * t;
                            osegs[i].y1 = osegs[i].y0 + (osegs[i].y1 - osegs[i].y0) * t;
                        }
                        osegs[i].x2 = ix;
                        osegs[i].y2 = iy;

                        if (osegs[j].isQuad) {
                            osegs[j].x1 = osegs[j].x1 + (osegs[j].x2 - osegs[j].x1) * u;
                            osegs[j].y1 = osegs[j].y1 + (osegs[j].y2 - osegs[j].y1) * u;
                        }
                        osegs[j].x0 = ix;
                        osegs[j].y0 = iy;

                        // Keep all segments EXCEPT the (gap - 1) inverted ones strictly between i and j
                        std::vector<OffsetSeg> nextSegs;
                        nextSegs.reserve(m - (gap - 1));
                        for (size_t k = 0; k < m; ++k) {
                            size_t dist = (k + m - i) % m;
                            if (dist > 0 && dist < gap) continue;
                            nextSegs.push_back(osegs[k]);
                        }
                        osegs = std::move(nextSegs);
                        trimmed = true;
                        break;
                    }
                }
            }
            if (!trimmed) break;
        }

        if (osegs.empty()) continue;

        wuxm::PathFigure fig;
        fig.IsFilled(true);
        fig.IsClosed(true);
        fig.StartPoint(MapPt(osegs[0].x0, osegs[0].y0));
        for (const auto& os : osegs) {
            if (!os.isQuad) {
                wuxm::LineSegment seg;
                seg.Point(MapPt(os.x2, os.y2));
                fig.Segments().Append(seg);
            } else {
                wuxm::QuadraticBezierSegment seg;
                seg.Point1(MapPt(os.x1, os.y1));
                seg.Point2(MapPt(os.x2, os.y2));
                fig.Segments().Append(seg);
            }
        }
        geom.Figures().Append(fig);
    }

    return geom;
}

struct VectorLayoutMetrics {
    double scaleX = 0.1;
    double scaleY = 0.1;
    double padX = 2.0;
    double padY = 2.0;
    double slotH = 150.0;
    double slotOverlapX = 0.0; // negative horizontal margin on each side of a slot
    double offsetX = 0.0;
    double offsetY = 0.0;
};

VectorLayoutMetrics ComputeVectorLayoutMetrics(const std::wstring& style, bool showSec) {
    VectorLayoutMetrics m;
    double scale = showSec ? 0.80 : 1.0;
    double baseSize = (double)g_settings.clockFontSize * scale;

    if (style == L"macosTall") {
        double nativeCapH = baseSize * 2.05;
        double stretchRatio = (double)g_settings.minimalist.verticalStretch / 175.0;
        m.scaleX = nativeCapH / 1000.0;
        m.scaleY = m.scaleX * stretchRatio;
        GetTallWeightOffset(stretchRatio, m.offsetX, m.offsetY);
        double extraPadX = std::max(0.0, m.offsetX) * m.scaleX * 1.5;
        double extraPadY = std::max(0.0, m.offsetY) * m.scaleY * 1.5;
        m.padX = 2.5 + extraPadX;
        m.padY = 2.5 + extraPadY;
        m.slotH = 1000.0 * m.scaleY + 2.0 * m.padY;
        double trackPx = nativeCapH * 0.015;
        m.slotOverlapX = m.padX - (trackPx * 0.5);
    } else if (style == L"macosRails") {
        double capH = baseSize * 1.38;
        m.scaleX = capH / 1000.0;
        m.scaleY = m.scaleX;
        m.padX = 2.0;
        m.padY = 2.0;
        m.slotH = capH + 2.0 * m.padY;
        // Tight optical tracking for Rails style
        double trackPx = -capH * 0.030;
        m.slotOverlapX = m.padX - (trackPx * 0.5);
    } else {
        double capH = baseSize * 1.38;
        m.scaleX = capH / 1000.0;
        m.scaleY = m.scaleX;
        m.padX = 2.5;
        m.padY = 2.5;
        m.slotH = capH + 2.0 * m.padY;
        // Tight optical tracking for Stencil style
        double trackPx = -capH * 0.022;
        m.slotOverlapX = m.padX - (trackPx * 0.5);
    }
    return m;
}

void UpdateMacosGlassClock(int displayHour, int minute, int second, bool is12h) {
    if (!g_macosVectorSlots) return;

    const std::wstring& style = g_settings.clockStyle;
    bool showSec = g_settings.showSeconds;

    wchar_t chars[8] = {
        (wchar_t)(L'0' + (displayHour / 10)),
        (wchar_t)(L'0' + (displayHour % 10)),
        L':',
        (wchar_t)(L'0' + (minute / 10)),
        (wchar_t)(L'0' + (minute % 10)),
        L':',
        (wchar_t)(L'0' + (second / 10)),
        (wchar_t)(L'0' + (second % 10))
    };

    bool hideLeadingZero = is12h && (displayHour < 10);
    size_t count = std::min(g_macosVectorSlots->size(), showSec ? (size_t)8 : (size_t)5);
    auto m = ComputeVectorLayoutMetrics(style, showSec);

    for (size_t i = 0; i < count; ++i) {
        auto& slot = (*g_macosVectorSlots)[i];
        if (!slot.container || !slot.mainPath) continue;

        if (i == 0 && hideLeadingZero) {
            slot.container.Visibility(wux::Visibility::Collapsed);
            slot.lastChar = 0;
            continue;
        }
        slot.container.Visibility(wux::Visibility::Visible);

        wchar_t ch = chars[i];
        if (slot.lastChar == ch) continue;
        slot.lastChar = ch;

        const auto& gd = GetVectorGlyph(style, ch);
        bool isColon = (ch == L':');
        double effectiveAdv = (showSec && !isColon) ? GetVectorTabularAdvanceRatio(style) : gd.advanceRatio;
        double slotW = effectiveAdv * 1000.0 * m.scaleX + 2.0 * m.padX;
        double centerShiftX = (showSec && !isColon)
            ? ((effectiveAdv - gd.advanceRatio) * 1000.0 * m.scaleX * 0.5)
            : 0.0;
        slot.container.Width(slotW);
        if (slot.glassHost) slot.glassHost.Width(slotW);
        slot.mainPath.Width(slotW);

        bool isTallColon = (style == L"macosTall" && isColon);
        auto geom = BuildVectorPathGeometry(
            gd.pathData, m.scaleX, m.scaleY, m.padX + centerShiftX, m.padY, m.offsetX, m.offsetY, isTallColon);
        slot.mainPath.Data(geom);

        try {
            auto mask = slot.mainPath.GetAlphaMask();
            if (slot.effectHost.maskBrush) {
                slot.effectHost.maskBrush.Mask(mask);
            }
            if (slot.effectHost.dropShadow) {
                slot.effectHost.dropShadow.Mask(mask);
            }
        } catch (...) {}
    }
}

wux::UIElement BuildMacosGlassClockElement(const std::wstring& style) {
    wuxc::Grid rootContainer;
    rootContainer.Name(L"WindhawkMacosGlassClockContainer");
    ApplyAlignmentAndMargin(rootContainer);

    bool isLeft = (g_settings.clockAlignment == L"left" || g_settings.clockAlignment == L"bottomLeft");
    bool isRight = (g_settings.clockAlignment == L"right");
    auto hAlign = isLeft ? wux::HorizontalAlignment::Left
                         : (isRight ? wux::HorizontalAlignment::Right : wux::HorizontalAlignment::Center);

    int glassLevel = GetEffectiveLiquidGlass(style);
    wu::Color baseColor = g_settings.minimalist.hasCustomTextColor
        ? g_settings.minimalist.textColor
        : wu::Colors::White();

    wuxc::StackPanel verticalLayout;
    verticalLayout.Orientation(wuxc::Orientation::Vertical);
    verticalLayout.HorizontalAlignment(hAlign);

    // 1. Lock Screen Date & Optional AM/PM Header ABOVE the clock
    bool is12h = (g_settings.timeFormat == L"12h");
    if (g_settings.showDateCapsule || is12h) {
        wuxc::Grid dateLayerGrid;
        dateLayerGrid.HorizontalAlignment(hAlign);
        dateLayerGrid.Margin(wux::Thickness{ 0.0, 0.0, 0.0, 12.0 });

        double dateFontSize = (double)g_settings.clockFontSize * 0.21;
        if (dateFontSize < 18.0) dateFontSize = 18.0;

        wu::Color dateColor = g_settings.minimalist.hasCustomTextColor
            ? wu::ColorHelper::FromArgb(245, baseColor.R, baseColor.G, baseColor.B)
            : wu::ColorHelper::FromArgb(245, 255, 255, 255);

        auto buildHeaderRow = [&](bool isShadow) {
            wuxc::StackPanel row;
            row.Orientation(wuxc::Orientation::Horizontal);
            row.HorizontalAlignment(hAlign);
            row.VerticalAlignment(wux::VerticalAlignment::Center);
            if (isShadow) {
                row.Margin(wux::Thickness{ 0.0, 1.5, 0.0, 0.0 });
            }

            if (g_settings.showDateCapsule) {
                wuxc::TextBlock dateText;
                if (!isShadow) dateText.Name(L"WindhawkMacosDateText");
                dateText.FontSize(dateFontSize);
                dateText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Display"));
                dateText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
                dateText.Foreground(isShadow
                    ? wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(75, 0, 0, 0))
                    : wuxm::SolidColorBrush(dateColor));
                dateText.VerticalAlignment(wux::VerticalAlignment::Center);
                row.Children().Append(dateText);
                if (isShadow) g_macosVectorDateShadowBlock = dateText;
                else g_macosVectorDateTextBlock = dateText;
            }

            if (g_settings.showDateCapsule && is12h) {
                wuxc::TextBlock sepText;
                sepText.Text(L"  â€¢  ");
                sepText.FontSize(dateFontSize * 0.90);
                sepText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Display"));
                sepText.Foreground(wuxm::SolidColorBrush(
                    isShadow
                        ? wu::ColorHelper::FromArgb(55, 0, 0, 0)
                        : wu::ColorHelper::FromArgb(165, baseColor.R, baseColor.G, baseColor.B)));
                sepText.VerticalAlignment(wux::VerticalAlignment::Center);
                row.Children().Append(sepText);
            }

            if (is12h) {
                wuxc::TextBlock ampmText;
                if (!isShadow) ampmText.Name(L"WindhawkMacosAmPmText");
                ampmText.FontSize(dateFontSize * 0.90);
                ampmText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Display"));
                ampmText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
                ampmText.Foreground(isShadow
                    ? wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(75, 0, 0, 0))
                    : wuxm::SolidColorBrush(dateColor));
                ampmText.VerticalAlignment(wux::VerticalAlignment::Center);
                row.Children().Append(ampmText);
                if (isShadow) g_macosVectorAmPmShadowBlock = ampmText;
                else g_ampmTextBlock = ampmText;
            }
            return row;
        };

        if (g_settings.minimalist.showShadow) {
            dateLayerGrid.Children().Append(buildHeaderRow(true));
        }
        dateLayerGrid.Children().Append(buildHeaderRow(false));
        verticalLayout.Children().Append(dateLayerGrid);
    }

    // 2. Exact Vector Digit Slots Row (HH:MM or HH:MM:SS)
    bool showSec = g_settings.showSeconds;
    bool isRails = (style == L"macosRails");
    auto m = ComputeVectorLayoutMetrics(style, showSec);

    wuxc::StackPanel digitsRow;
    digitsRow.Orientation(wuxc::Orientation::Horizontal);
    digitsRow.HorizontalAlignment(hAlign);
    digitsRow.VerticalAlignment(wux::VerticalAlignment::Center);
    digitsRow.Spacing(0.0);

    size_t slotCount = showSec ? 8 : 5;
    g_macosVectorSlots.emplace();
    g_macosVectorSlots->reserve(slotCount);

    double rimThickness = isRails ? 0.9 : (style == L"macosTall" ? 1.6 : 1.9);

    for (size_t i = 0; i < slotCount; ++i) {
        bool isColon = (i == 2 || i == 5);
        wchar_t seedChar = isColon ? L':' : L'0';
        const auto& gd = GetVectorGlyph(style, seedChar);
        double effectiveAdv = (showSec && !isColon) ? GetVectorTabularAdvanceRatio(style) : gd.advanceRatio;
        double slotW = effectiveAdv * 1000.0 * m.scaleX + 2.0 * m.padX;
        double centerShiftX = (showSec && !isColon)
            ? ((effectiveAdv - gd.advanceRatio) * 1000.0 * m.scaleX * 0.5)
            : 0.0;

        wuxc::Grid slotContainer;
        slotContainer.Width(slotW);
        slotContainer.Height(m.slotH);
        slotContainer.Margin(wux::Thickness{ -m.slotOverlapX, 0.0, -m.slotOverlapX, 0.0 });

        wuxc::Grid glassHost;
        glassHost.Width(slotW);
        glassHost.Height(m.slotH);
        slotContainer.Children().Append(glassHost);

        wuxs::Path path;
        path.Width(slotW);
        path.Height(m.slotH);
        path.Stretch(wuxm::Stretch::None);
        path.Fill(CreateLiquidGlassFillBrush(baseColor, glassLevel));
        if (glassLevel > 0) {
            path.Stroke(CreateLiquidGlassRimBrush(baseColor, glassLevel));
            path.StrokeThickness(rimThickness);
            path.StrokeLineJoin(wuxm::PenLineJoin::Round);
        }

        // Seed initial geometry before GetAlphaMask()
        bool isTallColon = (style == L"macosTall" && isColon);
        path.Data(BuildVectorPathGeometry(
            gd.pathData, m.scaleX, m.scaleY, m.padX + centerShiftX, m.padY, m.offsetX, m.offsetY, isTallColon));
        slotContainer.Children().Append(path);

        GlassDigitSlot slot;
        slot.container = slotContainer;
        slot.glassHost = glassHost;
        slot.mainPath = path;
        slot.lastChar = 0;
        slot.effectHost = AttachLiquidGlassBackdrop(
            glassHost,
            path.GetAlphaMask(),
            glassLevel,
            g_settings.minimalist.showShadow,
            isRails ? 12.0f : 20.0f,
            4.5f);

        g_macosVectorSlots->push_back(std::move(slot));
        digitsRow.Children().Append(slotContainer);
    }

    verticalLayout.Children().Append(digitsRow);

    // 3. Battery Capsule (if enabled and laptop battery present)
    if (g_settings.showBatteryStatus) {
        auto batteryCapsule = CreateBatteryCapsule(isLeft);
        if (batteryCapsule) {
            verticalLayout.Children().Append(batteryCapsule);
        }
    }

    rootContainer.Children().Append(verticalLayout);
    UpdateTimeAndDate();

    return rootContainer;
}

// ---------------------------------------------------------------------------
// Vertical Stack Clock Builder (Bahnschrift, Segoe UI Dual Weight, Impact)
// ---------------------------------------------------------------------------

wux::UIElement BuildVerticalClockHelper(
    const wchar_t* containerName,
    const wchar_t* fontFamilyName,
    double fontScaleFactor,
    winrt::Windows::UI::Text::FontWeight hourWeight,
    winrt::Windows::UI::Text::FontWeight minWeight,
    wu::Color hourColor,
    wu::Color minColor,
    wu::Color shadowHourColor,
    wu::Color shadowMinColor,
    double shadowOffsetY,
    double spacingOverlapFactor,
    int charSpacing)
{
    wuxc::Grid rootContainer;
    rootContainer.Name(containerName);
    ApplyAlignmentAndMargin(rootContainer);

    bool isLeftAligned = (g_settings.clockAlignment == L"left" || g_settings.clockAlignment == L"bottomLeft");
    bool isRightAligned = (g_settings.clockAlignment == L"right");
    auto horizAlignment = isLeftAligned ? wux::HorizontalAlignment::Left
                        : (isRightAligned ? wux::HorizontalAlignment::Right : wux::HorizontalAlignment::Center);
    auto textAlignment = isLeftAligned ? wux::TextAlignment::Left
                       : (isRightAligned ? wux::TextAlignment::Right : wux::TextAlignment::Center);

    wuxc::StackPanel verticalLayout;
    verticalLayout.Orientation(wuxc::Orientation::Vertical);
    verticalLayout.HorizontalAlignment(horizAlignment);

    // 1. Date Capsule (Positioned above vertical clock digits)
    if (g_settings.showDateCapsule) {
        wuxc::Border capsule;
        capsule.Name(L"WindhawkVerticalDateCapsule");
        capsule.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(32, 255, 255, 255)));
        capsule.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(52, 255, 255, 255)));
        capsule.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
        capsule.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(18.0));
        capsule.Padding(wux::Thickness{ 18.0, 5.0, 18.0, 5.0 });
        capsule.Margin(wux::Thickness{ 0.0, 0.0, 0.0, 14.0 });
        capsule.HorizontalAlignment(horizAlignment);

        wuxc::StackPanel panel;
        panel.Orientation(wuxc::Orientation::Horizontal);
        panel.VerticalAlignment(wux::VerticalAlignment::Center);

        wuxc::TextBlock dateText;
        dateText.Name(L"WindhawkVerticalDateText");
        dateText.FontSize(16.0);
        dateText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
        dateText.FontWeight(winrt::Windows::UI::Text::FontWeights::Medium());
        dateText.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(250, 255, 255, 255)));
        panel.Children().Append(dateText);
        g_dateTextBlock = dateText;

        if (g_settings.timeFormat == L"12h") {
            wuxc::TextBlock sepText;
            sepText.FontSize(15.0);
            sepText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
            sepText.FontWeight(winrt::Windows::UI::Text::FontWeights::Normal());
            sepText.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(160, 255, 255, 255)));
            sepText.Text(L"  â€¢  ");
            panel.Children().Append(sepText);

            wuxc::TextBlock ampmText;
            ampmText.Name(L"WindhawkVerticalAmPmText");
            ampmText.FontSize(15.0);
            ampmText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
            ampmText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
            ampmText.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
            panel.Children().Append(ampmText);
            g_ampmTextBlock = ampmText;
        }

        capsule.Child(panel);
        verticalLayout.Children().Append(capsule);
    } else if (g_settings.timeFormat == L"12h") {
        // Dedicated AM/PM capsule if date capsule is disabled
        wuxc::Border ampmCapsule;
        ampmCapsule.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(32, 255, 255, 255)));
        ampmCapsule.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(52, 255, 255, 255)));
        ampmCapsule.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
        ampmCapsule.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(12.0));
        ampmCapsule.Padding(wux::Thickness{ 14.0, 4.0, 14.0, 4.0 });
        ampmCapsule.Margin(wux::Thickness{ 0.0, 0.0, 0.0, 12.0 });
        ampmCapsule.HorizontalAlignment(horizAlignment);

        wuxc::TextBlock ampmText;
        ampmText.Name(L"WindhawkVerticalAmPmText");
        ampmText.FontSize(14.0);
        ampmText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
        ampmText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
        ampmText.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
        ampmCapsule.Child(ampmText);
        verticalLayout.Children().Append(ampmCapsule);
        g_ampmTextBlock = ampmText;
    }

    // 2. Vertical Clock Digits (Row 1: Hour, Row 2: Minute)
    double fontSize = (double)g_settings.clockFontSize * fontScaleFactor;
    const wchar_t* effectiveFont = g_settings.vertical.fontFamily.empty()
        ? fontFamilyName
        : g_settings.vertical.fontFamily.c_str();
    wu::Color effHourColor = g_settings.vertical.hasCustomTextColor
        ? g_settings.vertical.textColor
        : hourColor;
    wu::Color effMinColor = g_settings.vertical.hasCustomTextColor
        ? g_settings.vertical.textColor
        : minColor;
    if (g_settings.vertical.minuteOpacity > 0) {
        effMinColor.A = (uint8_t)((g_settings.vertical.minuteOpacity * 255 + 50) / 100);
    }

    int vGlass = g_settings.vertical.liquidGlass;
    bool builtVectorVertical = false;
    if (vGlass > 0) {
        auto hourCtx = CreateDWriteFontContext(effectiveFont, hourWeight.Weight, fontSize, charSpacing);
        auto minCtx = CreateDWriteFontContext(effectiveFont, minWeight.Weight, fontSize, charSpacing);
        if (hourCtx.valid && minCtx.valid) {
            builtVectorVertical = true;
            double hourRowW = 2.0 * hourCtx.tabularAdvanceDip + std::max(0.0, hourCtx.extraCharSpacingDip) + 2.0 * hourCtx.padX;
            double minRowW = 2.0 * minCtx.tabularAdvanceDip + std::max(0.0, minCtx.extraCharSpacingDip) + 2.0 * minCtx.padX;
            double rowW = std::max(hourRowW, minRowW);
            int alignMode = isLeftAligned ? -1 : (isRightAligned ? 1 : 0);

            g_verticalHourDWriteCtx = hourCtx;
            g_verticalMinDWriteCtx = minCtx;
            g_verticalGlassRowW = rowW;
            g_verticalGlassAlign = alignMode;

            double rimThickness = std::clamp(fontSize * 0.010, 1.3, 2.2);

            // Hour Row Vector Liquid Glass
            wuxc::Grid hourGrid;
            hourGrid.Width(rowW);
            hourGrid.Height(hourCtx.slotH);
            hourGrid.HorizontalAlignment(horizAlignment);

            wuxc::Grid hourGlassHost;
            hourGlassHost.Width(rowW);
            hourGlassHost.Height(hourCtx.slotH);
            hourGrid.Children().Append(hourGlassHost);

            wuxs::Path hourPath;
            hourPath.Name(L"WindhawkVerticalHourPath");
            hourPath.Width(rowW);
            hourPath.Height(hourCtx.slotH);
            hourPath.Stretch(wuxm::Stretch::None);
            hourPath.Fill(CreateLiquidGlassFillBrush(effHourColor, vGlass));
            hourPath.Stroke(CreateLiquidGlassRimBrush(effHourColor, vGlass));
            hourPath.StrokeThickness(rimThickness);
            hourPath.StrokeLineJoin(wuxm::PenLineJoin::Round);
            hourPath.Data(BuildDWriteStringGeometry(hourCtx, L"00", rowW, alignMode));
            hourGrid.Children().Append(hourPath);
            g_verticalHourPath = hourPath;

            g_verticalHourGlassHost = AttachLiquidGlassBackdrop(
                hourGlassHost, hourPath.GetAlphaMask(), vGlass, g_settings.vertical.showShadow, 20.0f, (float)shadowOffsetY);

            verticalLayout.Children().Append(hourGrid);

            // Minute Row Vector Liquid Glass
            wuxc::Grid minGrid;
            minGrid.Width(rowW);
            minGrid.Height(minCtx.slotH);
            minGrid.HorizontalAlignment(horizAlignment);
            // Compensate for per-row padY so vector rows stack cleanly without excessive gap or overlap
            double minMarginTop = (-hourCtx.padY * 1.15) + (double)g_settings.vertical.rowSpacing;
            minGrid.Margin(wux::Thickness{ 0.0, minMarginTop, 0.0, 0.0 });

            wuxc::Grid minGlassHost;
            minGlassHost.Width(rowW);
            minGlassHost.Height(minCtx.slotH);
            minGrid.Children().Append(minGlassHost);

            wuxs::Path minPath;
            minPath.Name(L"WindhawkVerticalMinPath");
            minPath.Width(rowW);
            minPath.Height(minCtx.slotH);
            minPath.Stretch(wuxm::Stretch::None);
            minPath.Fill(CreateLiquidGlassFillBrush(effMinColor, vGlass));
            minPath.Stroke(CreateLiquidGlassRimBrush(effMinColor, vGlass));
            minPath.StrokeThickness(rimThickness);
            minPath.StrokeLineJoin(wuxm::PenLineJoin::Round);
            minPath.Data(BuildDWriteStringGeometry(minCtx, L"00", rowW, alignMode));
            minGrid.Children().Append(minPath);
            g_verticalMinPath = minPath;

            g_verticalMinGlassHost = AttachLiquidGlassBackdrop(
                minGlassHost, minPath.GetAlphaMask(), vGlass, g_settings.vertical.showShadow, 20.0f, (float)shadowOffsetY);

            verticalLayout.Children().Append(minGrid);
        }
    }

    if (!builtVectorVertical) {
        // Hour Row Layer Grid
        wuxc::Grid hourGrid;
        hourGrid.HorizontalAlignment(horizAlignment);

        if (g_settings.vertical.showShadow) {
            wuxc::TextBlock hourShadow;
            hourShadow.FontSize(fontSize);
            hourShadow.FontFamily(wuxm::FontFamily(effectiveFont));
            hourShadow.FontWeight(hourWeight);
            hourShadow.Foreground(wuxm::SolidColorBrush(shadowHourColor));
            hourShadow.HorizontalAlignment(horizAlignment);
            hourShadow.TextAlignment(textAlignment);
            hourShadow.Margin(wux::Thickness{ 0.0, shadowOffsetY, 0.0, 0.0 });
            if (charSpacing != 0) hourShadow.CharacterSpacing(charSpacing);
            wuxd::Typography::SetNumeralAlignment(hourShadow, wux::FontNumeralAlignment::Tabular);
            hourGrid.Children().Append(hourShadow);
            g_verticalHourShadow = hourShadow;
        }

        wuxc::TextBlock hourText;
        hourText.Name(L"WindhawkVerticalHourText");
        hourText.FontSize(fontSize);
        hourText.FontFamily(wuxm::FontFamily(effectiveFont));
        hourText.FontWeight(hourWeight);
        hourText.Foreground(wuxm::SolidColorBrush(effHourColor));
        hourText.HorizontalAlignment(horizAlignment);
        hourText.TextAlignment(textAlignment);
        if (charSpacing != 0) hourText.CharacterSpacing(charSpacing);
        wuxd::Typography::SetNumeralAlignment(hourText, wux::FontNumeralAlignment::Tabular);
        hourGrid.Children().Append(hourText);
        g_verticalHourText = hourText;

        verticalLayout.Children().Append(hourGrid);

        // Minute Row Layer Grid (with overlap factor + optional user spacing offset)
        wuxc::Grid minGrid;
        minGrid.HorizontalAlignment(horizAlignment);
        double minMarginTop = (-fontSize * spacingOverlapFactor) + (double)g_settings.vertical.rowSpacing;
        minGrid.Margin(wux::Thickness{ 0.0, minMarginTop, 0.0, 0.0 });

        if (g_settings.vertical.showShadow) {
            wuxc::TextBlock minShadow;
            minShadow.FontSize(fontSize);
            minShadow.FontFamily(wuxm::FontFamily(effectiveFont));
            minShadow.FontWeight(minWeight);
            minShadow.Foreground(wuxm::SolidColorBrush(shadowMinColor));
            minShadow.HorizontalAlignment(horizAlignment);
            minShadow.TextAlignment(textAlignment);
            minShadow.Margin(wux::Thickness{ 0.0, shadowOffsetY, 0.0, 0.0 });
            if (charSpacing != 0) minShadow.CharacterSpacing(charSpacing);
            wuxd::Typography::SetNumeralAlignment(minShadow, wux::FontNumeralAlignment::Tabular);
            minGrid.Children().Append(minShadow);
            g_verticalMinShadow = minShadow;
        }

        wuxc::TextBlock minText;
        minText.Name(L"WindhawkVerticalMinText");
        minText.FontSize(fontSize);
        minText.FontFamily(wuxm::FontFamily(effectiveFont));
        minText.FontWeight(minWeight);
        minText.Foreground(wuxm::SolidColorBrush(effMinColor));
        minText.HorizontalAlignment(horizAlignment);
        minText.TextAlignment(textAlignment);
        if (charSpacing != 0) minText.CharacterSpacing(charSpacing);
        wuxd::Typography::SetNumeralAlignment(minText, wux::FontNumeralAlignment::Tabular);
        minGrid.Children().Append(minText);
        g_verticalMinText = minText;

        verticalLayout.Children().Append(minGrid);
    }

    // 3. Battery Capsule (Below minutes if enabled)
    if (g_settings.showBatteryStatus) {
        auto batteryCapsule = CreateBatteryCapsule(isLeftAligned);
        if (batteryCapsule) {
            verticalLayout.Children().Append(batteryCapsule);
        }
    }

    rootContainer.Children().Append(verticalLayout);
    UpdateTimeAndDate();

    return rootContainer;
}

// 1. Vertical Pixel / Nothing OS (Bahnschrift DIN Norm)
wux::UIElement BuildVerticalBahnschriftClockElement() {
    return BuildVerticalClockHelper(
        L"WindhawkVerticalBahnschriftContainer",
        L"Bahnschrift",
        1.25, // Scaled for prominent vertical 2-row presence
        winrt::Windows::UI::Text::FontWeights::SemiBold(),
        winrt::Windows::UI::Text::FontWeights::SemiBold(),
        wu::Colors::White(),
        wu::ColorHelper::FromArgb(192, 255, 255, 255), // Subtle contrast for minutes (75% opacity)
        wu::ColorHelper::FromArgb(100, 0, 0, 0),
        wu::ColorHelper::FromArgb(80, 0, 0, 0),
        4.0,
        0.18, // Compact vertical line spacing
        -25   // -2.5% em letter-spacing
    );
}

// 2. Vertical Modern / Dual Weight (Segoe UI Variable)
wux::UIElement BuildVerticalSegoeClockElement() {
    return BuildVerticalClockHelper(
        L"WindhawkVerticalSegoeContainer",
        L"Segoe UI Variable Display",
        1.25, // Scaled for prominent vertical 2-row presence
        winrt::Windows::UI::Text::FontWeights::SemiBold(),   // Hour bold
        winrt::Windows::UI::Text::FontWeights::ExtraLight(), // Minute light (high-contrast dual-weight matching preview font-weight: 200)
        wu::Colors::White(),
        wu::ColorHelper::FromArgb(215, 255, 255, 255),
        wu::ColorHelper::FromArgb(90, 0, 0, 0),
        wu::ColorHelper::FromArgb(70, 0, 0, 0),
        4.0,
        0.16,
        -30
    );
}

// 3. Vertical Poster / Heavy Impact (Impact)
wux::UIElement BuildVerticalImpactClockElement() {
    return BuildVerticalClockHelper(
        L"WindhawkVerticalImpactContainer",
        L"Impact",
        1.30, // Proportional scaling for condensed poster glyphs
        winrt::Windows::UI::Text::FontWeights::Normal(),
        winrt::Windows::UI::Text::FontWeights::Normal(),
        wu::Colors::White(),
        wu::Colors::White(),
        wu::ColorHelper::FromArgb(130, 0, 0, 0),
        wu::ColorHelper::FromArgb(130, 0, 0, 0),
        5.0,
        0.22, // Tight line spacing for poster aesthetic
        10    // Slight positive tracking
    );
}

// Build ANSI Shadow (Terminal ASCII) Clock Element
wux::UIElement BuildAnsiShadowClockElement() {
    wuxc::Grid rootContainer;
    rootContainer.Name(L"WindhawkAnsiShadowContainer");
    ApplyAlignmentAndMargin(rootContainer);

    // Resolve terminal color palette
    wu::Color colPrimary = wu::ColorHelper::FromArgb(255, 251, 191, 36);   // Amber CRT (Default)
    wu::Color colAccent  = wu::ColorHelper::FromArgb(255, 253, 230, 138);
    if (g_settings.ansi.colorPreset == L"green") {
        colPrimary = wu::ColorHelper::FromArgb(255, 0, 255, 0);            // Matrix Green (Classic Windows CMD)
        colAccent  = wu::ColorHelper::FromArgb(255, 128, 255, 128);
    } else if (g_settings.ansi.colorPreset == L"cyan") {
        colPrimary = wu::ColorHelper::FromArgb(255, 34, 211, 238);         // Cyber Cyan
        colAccent  = wu::ColorHelper::FromArgb(255, 165, 243, 252);
    } else if (g_settings.ansi.colorPreset == L"white") {
        colPrimary = wu::ColorHelper::FromArgb(255, 248, 250, 252);        // Classic Monochrome
        colAccent  = wu::ColorHelper::FromArgb(255, 203, 213, 225);
    }

    auto withAlpha = [](wu::Color c, uint8_t a) {
        return wu::ColorHelper::FromArgb(a, c.R, c.G, c.B);
    };

    wuxc::StackPanel outerLayout;
    outerLayout.Orientation(wuxc::Orientation::Vertical);
    outerLayout.HorizontalAlignment(wux::HorizontalAlignment::Center);

    wuxc::StackPanel cardContent;
    cardContent.Orientation(wuxc::Orientation::Vertical);
    cardContent.HorizontalAlignment(wux::HorizontalAlignment::Center);

    wuxm::FontFamily monoFont(L"Cascadia Mono, Consolas");
    double asciiFontSize = std::max(8.0, (double)g_settings.clockFontSize * 0.175);
    double scale = std::clamp(asciiFontSize / 28.875, 0.7, 1.8);

    // Two-tone phosphor brushes for 3D ANSI Shadow depth (solid blocks vs box-drawing strokes)
    g_ansiPrimaryBrush = wuxm::SolidColorBrush(colPrimary);
    g_ansiShadowBrush = wuxm::SolidColorBrush(withAlpha(colPrimary, 145));

    // Top terminal prompt bar (plus right-side AM/PM & :SS indicators)
    bool hasRightIndicators = (g_settings.timeFormat == L"12h") || g_settings.showSeconds;
    if (g_settings.ansi.showPromptBar || hasRightIndicators) {
        wuxc::Grid headerBar;
        headerBar.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        headerBar.Margin(wux::Thickness{ 0.0, 0.0, 0.0, 11.0 * scale });

        if (g_settings.ansi.showPromptBar) {
            wuxc::ColumnDefinition colLeft;
            colLeft.Width(wux::GridLengthHelper::FromValueAndType(1.0, wux::GridUnitType::Star));
            wuxc::ColumnDefinition colRight;
            colRight.Width(wux::GridLengthHelper::Auto());
            headerBar.ColumnDefinitions().Append(colLeft);
            headerBar.ColumnDefinitions().Append(colRight);

            wuxc::StackPanel promptRow;
            promptRow.Orientation(wuxc::Orientation::Horizontal);
            promptRow.HorizontalAlignment(wux::HorizontalAlignment::Left);
            promptRow.VerticalAlignment(wux::VerticalAlignment::Center);
            promptRow.Margin(wux::Thickness{ 0.0, 0.0, hasRightIndicators ? (20.0 * scale) : 0.0, 0.0 });

            wuxc::TextBlock promptText;
            promptText.Name(L"WindhawkAnsiPromptText");
            promptText.Text(L"PS C:\\Windows\\LockApp> clock --ansi ");
            promptText.FontSize(13.0 * scale);
            promptText.FontFamily(monoFont);
            promptText.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(145, 255, 255, 255)));
            promptText.VerticalAlignment(wux::VerticalAlignment::Center);
            promptRow.Children().Append(promptText);

            wuxc::TextBlock cursorText;
            cursorText.Name(L"WindhawkAnsiCursorText");
            cursorText.Text(L"â–ˆ");
            cursorText.FontSize(12.5 * scale);
            cursorText.FontFamily(monoFont);
            cursorText.Foreground(wuxm::SolidColorBrush(colPrimary));
            cursorText.VerticalAlignment(wux::VerticalAlignment::Center);
            promptRow.Children().Append(cursorText);
            g_ansiCursorTextBlock = cursorText;

            wuxc::Grid::SetColumn(promptRow, 0);
            headerBar.Children().Append(promptRow);
        }

        if (hasRightIndicators) {
            wuxc::StackPanel rightStatus;
            rightStatus.Orientation(wuxc::Orientation::Horizontal);
            rightStatus.HorizontalAlignment(wux::HorizontalAlignment::Right);
            rightStatus.VerticalAlignment(wux::VerticalAlignment::Center);

            if (g_settings.timeFormat == L"12h") {
                wuxc::Border ampmPill;
                ampmPill.Background(wuxm::SolidColorBrush(withAlpha(colPrimary, 36)));
                ampmPill.BorderBrush(wuxm::SolidColorBrush(withAlpha(colPrimary, 110)));
                ampmPill.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
                ampmPill.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(4.0));
                ampmPill.Padding(wux::Thickness{ 6.0 * scale, 1.0 * scale, 6.0 * scale, 1.0 * scale });
                ampmPill.Margin(wux::Thickness{ 0.0, 0.0, g_settings.showSeconds ? (8.0 * scale) : 0.0, 0.0 });
                ampmPill.VerticalAlignment(wux::VerticalAlignment::Center);

                wuxc::TextBlock ampmText;
                ampmText.Name(L"WindhawkAnsiAmPmText");
                ampmText.FontSize(11.5 * scale);
                ampmText.FontFamily(monoFont);
                ampmText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
                ampmText.Foreground(wuxm::SolidColorBrush(colAccent));
                ampmPill.Child(ampmText);
                rightStatus.Children().Append(ampmPill);
                g_ampmTextBlock = ampmText;
            }

            if (g_settings.showSeconds) {
                wuxc::TextBlock secText;
                secText.Name(L"WindhawkAnsiSecText");
                secText.FontSize(13.5 * scale);
                secText.FontFamily(monoFont);
                secText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
                secText.Foreground(wuxm::SolidColorBrush(colAccent));
                secText.VerticalAlignment(wux::VerticalAlignment::Center);
                rightStatus.Children().Append(secText);
                g_secTextBlock = secText;
            }

            if (g_settings.ansi.showPromptBar) {
                wuxc::Grid::SetColumn(rightStatus, 1);
            }
            headerBar.Children().Append(rightStatus);
        }

        cardContent.Children().Append(headerBar);
    }

    bool hasCard = g_settings.ansi.cardOpacity > 0;

    // Center 6-line ANSI Shadow ASCII banner with optional Composition phosphor glow
    // Native Composition Visual.Scale(1.0, 1.10, 1.0) avoids XAML RenderTransform surface
    // clipping of Composition DropShadow while preserving gapless box-drawing continuity.
    wuxc::Grid artGrid;
    artGrid.HorizontalAlignment(wux::HorizontalAlignment::Center);
    artGrid.Margin(wux::Thickness{ 0.0, 0.0, 0.0, asciiFontSize * 0.60 });
    try {
        auto artVisual = wuxh::ElementCompositionPreview::GetElementVisual(artGrid);
        artVisual.Scale(winrt::Windows::Foundation::Numerics::float3{ 1.0f, 1.10f, 1.0f });
    } catch (...) {
        Wh_Log(L"Failed to apply Composition vertical scale for ANSI Shadow");
    }

    wuxc::Grid shadowHost;
    shadowHost.Name(L"WindhawkAnsiGlowHost");
    shadowHost.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    shadowHost.VerticalAlignment(wux::VerticalAlignment::Stretch);
    shadowHost.IsHitTestVisible(false);
    if (g_settings.ansi.showGlow) {
        artGrid.Children().Append(shadowHost);
        g_ansiShadowHost = shadowHost;
    }

    // Contrast shadow whenever floating without card (preserves legibility on bright wallpapers even with glow)
    if (!hasCard) {
        wuxc::TextBlock shadowArt;
        shadowArt.Name(L"WindhawkAnsiShadowGlowText");
        shadowArt.FontSize(asciiFontSize);
        shadowArt.FontFamily(monoFont);
        shadowArt.FontWeight(winrt::Windows::UI::Text::FontWeights::Normal());
        shadowArt.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(g_settings.ansi.showGlow ? 120 : 155, 0, 0, 0)));
        shadowArt.LineStackingStrategy(wux::LineStackingStrategy::BlockLineHeight);
        shadowArt.LineHeight(asciiFontSize * 1.0);
        shadowArt.TextAlignment(wux::TextAlignment::Left);
        shadowArt.HorizontalAlignment(wux::HorizontalAlignment::Center);
        shadowArt.Margin(wux::Thickness{ 0.0, 2.0, 0.0, 0.0 });
        artGrid.Children().Append(shadowArt);
        g_ansiShadowTextBlock = shadowArt;
    }

    wuxc::TextBlock mainArt;
    mainArt.Name(L"WindhawkAnsiMainText");
    mainArt.FontSize(asciiFontSize);
    mainArt.FontFamily(monoFont);
    mainArt.FontWeight(winrt::Windows::UI::Text::FontWeights::Normal());
    mainArt.Foreground(g_ansiPrimaryBrush);
    mainArt.LineStackingStrategy(wux::LineStackingStrategy::BlockLineHeight);
    mainArt.LineHeight(asciiFontSize * 1.0);
    mainArt.TextAlignment(wux::TextAlignment::Left);
    mainArt.HorizontalAlignment(wux::HorizontalAlignment::Center);
    artGrid.Children().Append(mainArt);
    g_ansiArtTextBlock = mainArt;

    if (g_settings.ansi.showGlow) {
        try {
            auto hostVisual = wuxh::ElementCompositionPreview::GetElementVisual(shadowHost);
            auto compositor = hostVisual.Compositor();

            auto dropShadow = compositor.CreateDropShadow();
            dropShadow.Color(colPrimary);
            dropShadow.BlurRadius(16.0f);
            dropShadow.Opacity(0.75f);
            dropShadow.Offset(winrt::Windows::Foundation::Numerics::float3{ 0.0f, 0.0f, 0.0f });
            dropShadow.Mask(mainArt.GetAlphaMask());

            auto shadowVisual = compositor.CreateSpriteVisual();
            shadowVisual.RelativeSizeAdjustment(winrt::Windows::Foundation::Numerics::float2{ 1.0f, 1.0f });
            shadowVisual.Shadow(dropShadow);
            wuxh::ElementCompositionPreview::SetElementChildVisual(shadowHost, shadowVisual);
        } catch (...) {
            Wh_Log(L"Failed to attach Composition phosphor glow for ANSI Shadow");
        }
    }

    cardContent.Children().Append(artGrid);

    // Date display (inside terminal footer when card is active, or centered below)
    if (g_settings.showDateCapsule) {
        if (hasCard) {
            wuxs::Rectangle divider;
            divider.Height(1.0);
            divider.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
            divider.Fill(wuxm::SolidColorBrush(withAlpha(colPrimary, (uint8_t)std::min(45, g_settings.ansi.cardOpacity))));
            divider.Margin(wux::Thickness{ 0.0, 15.4 * scale, 0.0, 11.0 * scale });
            cardContent.Children().Append(divider);
        }

        wuxc::TextBlock dateText;
        dateText.Name(L"WindhawkAnsiDateText");
        dateText.FontSize(14.5 * scale);
        dateText.FontFamily(monoFont);
        dateText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
        dateText.Foreground(wuxm::SolidColorBrush(withAlpha(colAccent, 220)));
        dateText.HorizontalAlignment(wux::HorizontalAlignment::Center);
        if (!hasCard) {
            dateText.Margin(wux::Thickness{ 0.0, 17.6 * scale, 0.0, 0.0 });
        }
        cardContent.Children().Append(dateText);
        g_dateTextBlock = dateText;
    }

    if (hasCard) {
        // Reserve full 4-digit clock width so narrow digits like '1' never shrink or jitter the card
        cardContent.MinWidth(asciiFontSize * 23.5);

        wuxc::Border terminalCard;
        terminalCard.Name(L"WindhawkAnsiTerminalCard");
        terminalCard.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb((uint8_t)g_settings.ansi.cardOpacity, 8, 12, 20)));
        terminalCard.BorderBrush(wuxm::SolidColorBrush(withAlpha(colPrimary, (uint8_t)std::min(65, g_settings.ansi.cardOpacity))));
        terminalCard.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
        terminalCard.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(12.0));
        terminalCard.Padding(wux::Thickness{ 26.0 * scale, 19.8 * scale, 26.0 * scale, 19.8 * scale });
        terminalCard.HorizontalAlignment(wux::HorizontalAlignment::Center);
        terminalCard.Child(cardContent);
        outerLayout.Children().Append(terminalCard);
    } else {
        outerLayout.Children().Append(cardContent);
    }

    // Battery Capsule (if enabled and laptop battery present)
    if (g_settings.showBatteryStatus) {
        auto batteryCapsule = CreateBatteryCapsule(false, true);
        if (batteryCapsule) {
            outerLayout.Children().Append(batteryCapsule);
        }
    }

    rootContainer.Children().Append(outerLayout);
    UpdateTimeAndDate();

    return rootContainer;
}

// Factory function for selected clock style
wux::UIElement BuildClockElement() {
    return BuildNotificationElement();
}

// ---------------------------------------------------------------------------
// UI thread discovery and synchronous dispatch
// ---------------------------------------------------------------------------

std::atomic<HWND> g_coreWindow{ nullptr };
static std::atomic<HWND> g_lockCoreHwnd{ nullptr };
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
    g_hourTextBlock = nullptr;
    g_hourBotTextBlock = nullptr;
    g_minTextBlock = nullptr;
    g_minBotTextBlock = nullptr;
    g_secTextBlock = nullptr;
    g_secBotTextBlock = nullptr;
    g_ampmTextBlock = nullptr;
    g_macosTimeTextBlock = nullptr;
    g_macosShadowTextBlock = nullptr;
    g_macosDateTextBlock = nullptr;
    g_macosDateShadowBlock = nullptr;
    g_macosAmPmShadowBlock = nullptr;
    g_macosVectorDateTextBlock = nullptr;
    g_macosVectorDateShadowBlock = nullptr;
    g_macosVectorAmPmShadowBlock = nullptr;
    if (g_glassEffectHosts) {
        for (auto& entry : *g_glassEffectHosts) {
            if (entry.host) {
                try {
                    wuxh::ElementCompositionPreview::SetElementChildVisual(entry.host, nullptr);
                } catch (...) {}
                entry.host = nullptr;
            }
            entry.maskBrush = nullptr;
            entry.dropShadow = nullptr;
        }
        g_glassEffectHosts.reset();
    }
    if (g_macosDigitSlots) {
        for (auto& slot : *g_macosDigitSlots) {
            if (slot.glassHost) {
                try {
                    wuxh::ElementCompositionPreview::SetElementChildVisual(slot.glassHost, nullptr);
                } catch (...) {}
                slot.glassHost = nullptr;
            }
            slot.effectHost.host = nullptr;
            slot.effectHost.maskBrush = nullptr;
            slot.effectHost.dropShadow = nullptr;
            slot.mainPath = nullptr;
            slot.container = nullptr;
        }
        g_macosDigitSlots.reset();
    }
    g_macosDWriteCtx.reset();
    if (g_macosVectorSlots) {
        for (auto& slot : *g_macosVectorSlots) {
            if (slot.glassHost) {
                try {
                    wuxh::ElementCompositionPreview::SetElementChildVisual(slot.glassHost, nullptr);
                } catch (...) {}
                slot.glassHost = nullptr;
            }
            slot.effectHost.host = nullptr;
            slot.effectHost.maskBrush = nullptr;
            slot.effectHost.dropShadow = nullptr;
            slot.mainPath = nullptr;
            slot.container = nullptr;
        }
        g_macosVectorSlots.reset();
    }
    g_verticalHourText = nullptr;
    g_verticalHourShadow = nullptr;
    g_verticalMinText = nullptr;
    g_verticalMinShadow = nullptr;
    if (g_verticalHourGlassHost) {
        if (g_verticalHourGlassHost->host) {
            try {
                wuxh::ElementCompositionPreview::SetElementChildVisual(g_verticalHourGlassHost->host, nullptr);
            } catch (...) {}
        }
        g_verticalHourGlassHost.reset();
    }
    if (g_verticalMinGlassHost) {
        if (g_verticalMinGlassHost->host) {
            try {
                wuxh::ElementCompositionPreview::SetElementChildVisual(g_verticalMinGlassHost->host, nullptr);
            } catch (...) {}
        }
        g_verticalMinGlassHost.reset();
    }
    g_verticalHourPath = nullptr;
    g_verticalMinPath = nullptr;
    g_verticalHourDWriteCtx.reset();
    g_verticalMinDWriteCtx.reset();
    g_batteryCapsule = nullptr;
    g_batteryIconText = nullptr;
    g_batteryStatusText = nullptr;
    g_cyberSlash1 = nullptr;
    g_cyberSlash2 = nullptr;
    g_cyberLiveLabel = nullptr;
    if (g_ansiShadowHost) {
        try {
            wuxh::ElementCompositionPreview::SetElementChildVisual(g_ansiShadowHost, nullptr);
        } catch (...) {}
        g_ansiShadowHost = nullptr;
    }
    g_ansiArtTextBlock = nullptr;
    g_ansiShadowTextBlock = nullptr;
    g_ansiCursorTextBlock = nullptr;
    g_ansiPrimaryBrush = nullptr;
    g_ansiShadowBrush = nullptr;
    g_dateTextBlock = nullptr;

    g_pixelDigits.reset();
    g_brushActiveDot = nullptr;
    g_brushInactiveDot = nullptr;
}

void RestoreDefaultElements() {
    RestoreTrackedElements(g_hiddenClockElements);
    RestoreTrackedElements(g_hiddenWidgetElements);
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

    bool hideClock = false;
    SyncTrackedElements(g_hiddenClockElements, scan.clockElements, hideClock);
    SyncTrackedElements(g_hiddenWidgetElements, scan.widgetElements, false);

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

    bool typingNow = (GetFileAttributesW((NotifBaseDir() + L"ios_reply_typing.txt").c_str()) != INVALID_FILE_ATTRIBUTES);
    if (g_replyTypingActive.load() != typingNow) {
        g_replyTypingActive.store(typingNow);
        g_replyTextDirty.store(true);
    }
    int intervalMs = typingNow ? 200 : (g_settings.showSeconds ? 500 : 1000);
    bool forceTick = g_replyTextDirty.load() || g_settingsDirty.load() || typingNow;
    if (!forceTick && (now - g_lastUiTick) < static_cast<ULONGLONG>(intervalMs)) {
        return;
    }

    HWND coreWnd = g_coreWindow.load();
    if (!coreWnd || !IsWindow(coreWnd) || !IsWindowVisible(coreWnd)) {
        return;
    }
    g_lockCoreHwnd.store(coreWnd);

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
            // Keep the request alive so the next tick retries the rebuild.
            g_settingsDirty = true;
            throw;
        }
        return;
    }
    if (g_replyTextDirty.exchange(false)) {
        try { AttachToTree(); } catch (...) { g_replyTextDirty.store(true); }
        return;
    }

    if (typingNow) {
        try {
            auto tb = g_replyTextBlock.get();
            if (tb) {
                std::wstring shown;
                std::wstring bpath = NotifBaseDir() + L"ios_reply_buffer.txt";
                HANDLE f = CreateFileW(bpath.c_str(), GENERIC_READ, FILE_SHARE_READ|FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
                if (f != INVALID_HANDLE_VALUE) {
                    DWORD sz = GetFileSize(f, nullptr);
                    if (sz >= 2 && sz < 65536) {
                        std::wstring buf;
                        buf.resize(sz / sizeof(wchar_t));
                        DWORD rd = 0;
                        if (ReadFile(f, buf.data(), sz, &rd, nullptr) && rd >= 2) {
                            buf.resize(rd / sizeof(wchar_t));
                            if (!buf.empty() && buf[0] == 0xFEFF) buf.erase(buf.begin());
                            shown = buf;
                        }
                    }
                    CloseHandle(f);
                }
                shown = shown.empty() ? L"Type now...|" : (shown + L"|");
                if (shown != g_lastReplyShown) {
                    g_lastReplyShown = shown;
                    tb.Text(winrt::hstring(shown));
                    tb.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
                }
            } else {
                // No textblock ref (e.g. rebuild missed) - force rebuild.
                g_replyTextDirty.store(true);
            }
        } catch (...) {
            g_replyTextDirty.store(true);
        }
        // Still allow clock update? no, keep it light.
        return;
    }

    bool hasClockStyle = (g_settings.clockStyle != L"defaultOnly");
    bool needScan = (!g_lockRootGrid || (hasClockStyle && !g_activeClockElement) ||
                     (now - g_lastFullScan) >= 3000);
    if (needScan) {
        g_lastFullScan = now;
        AttachToTree();
    } else {
        // Always refresh notifications when feed changes (clock mode too).
        RefreshNotificationsIfChanged();
        if (hasClockStyle) {
            UpdateTimeAndDate();
        }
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

// Keyboard/mouse gating is handled by the single external low-level hook
// (C:\temp\lock_key_gate.ps1) so hooks never race or swallow keys before
// the reply buffer can capture them.

static void SetReplyTypingFlag(bool on) {
    try {
        std::wstring path = NotifBaseDir() + L"ios_reply_typing.txt";
        if (on) {
            HANDLE f = CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
            if (f != INVALID_HANDLE_VALUE) { const char* msg = "1"; DWORD w=0; WriteFile(f,msg,1,&w,nullptr); CloseHandle(f); }
        } else {
            DeleteFileW(path.c_str());
        }
    } catch (...) {}
}

static void SavePendingReplyFile(const std::wstring& typed, const std::wstring& ctx) {
    try {
        std::wstring base = NotifBaseDir();
        std::wstring path = base + L"ios_pending_reply.txt";
        std::wstring tmp = base + L"ios_pending_reply.tmp";
        std::wstring payload = L"REPLYTEXT:" + typed + L"\n" + ctx;
        HANDLE f = CreateFileW(tmp.c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (f != INVALID_HANDLE_VALUE) {
            unsigned char bom[2] = {0xFF, 0xFE};
            DWORD w = 0; WriteFile(f, bom, 2, &w, nullptr);
            WriteFile(f, payload.data(), (DWORD)(payload.size() * sizeof(wchar_t)), &w, nullptr);
            FlushFileBuffers(f);
            CloseHandle(f);
            DeleteFileW(path.c_str());
            if (!MoveFileW(tmp.c_str(), path.c_str())) {
                HANDLE f2 = CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
                if (f2 != INVALID_HANDLE_VALUE) {
                    DWORD w2 = 0; WriteFile(f2, bom, 2, &w2, nullptr);
                    WriteFile(f2, payload.data(), (DWORD)(payload.size() * sizeof(wchar_t)), &w2, nullptr);
                    FlushFileBuffers(f2); CloseHandle(f2);
                }
            }
        }
        HANDLE lg = CreateFileW((base + L"ios_reply_tap_debug.txt").c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (lg != INVALID_HANDLE_VALUE) { const char* msg = "ok\r\n"; DWORD w3=0; WriteFile(lg,msg,(DWORD)strlen(msg),&w3,nullptr); CloseHandle(lg); }
    } catch (...) {}
}

BOOL Wh_ModInit() {
    Wh_Log(L"Lock Screen Clock Styler initializing (Wh_ModInit)...");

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
    Wh_Log(L"Lock Screen Clock Styler uninitializing (Wh_ModUninit)...");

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
















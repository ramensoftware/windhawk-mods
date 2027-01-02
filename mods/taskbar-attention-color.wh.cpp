// ==WindhawkMod==
// @id              taskbar-attention-color
// @name            Taskbar Attention Highlight Color
// @name:zh-CN      自定义任务栏提醒高亮
// @description     Customize the color and opacity of the taskbar attention highlight, border, and running indicator (Windows 11 only).
// @description:zh-CN 自定义任务栏提醒高亮背景、边框以及运行指示器的颜色与透明度（仅支持 Windows 11）。
// @version         1.0.0
// @author          OdinAas
// @github          https://github.com/OdinAas123
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject
// @license         MIT
// ==/WindhawkMod==
// Source code is published under the MIT License.

// ==WindhawkModReadme==
/*
# Taskbar Attention Highlight Color

> Windows 11 only.

Customize the color and opacity of the taskbar attention highlight background, border, and bottom running indicator shown when an app has unread messages or requests attention.

### How to use

1. Install the mod and open its settings. Adjust the six options as needed:
   - **Highlight color / Background opacity**: color and opacity of the attention background (opacity 0-100; lower is more transparent).
   - **Border color / Border opacity**: color and opacity of the attention border.
   - **Indicator color / Indicator opacity**: color and opacity of the bottom running indicator bar (set opacity to 0 to hide it).
2. Save the settings. Changes apply immediately. If a taskbar button does not update right away, restart **Windows Explorer** once (Task Manager → Windows Explorer → Restart).
3. Colors accept `#RGB` or `#RRGGBB`, for example `#2E7CD6` or `#FFF`. Opacity is 0-100.
4. Compatible with **Windows 11 Taskbar Styler** can be used simultaneously

### Global style and Local styles

- **Enable global style** (on by default): applies the six global color/opacity options above to taskbar buttons without a matching local style (or to all apps when local styles are disabled).
- **Enable local styles** (off by default): add entries under **Local styles**. Each entry applies to one app and can override the global style.
- When both are enabled, a matching local style is used first; apps without a matching entry fall back to the global style.
- If only local styles are enabled, apps without a matching entry keep the default Windows style.
- In **App name or AppID**, enter the app name shown on the taskbar (for example `QQ`, `微信`, `钉钉`) or its AppID (for example `ali.dingtalk.release`, `MSEdge`). Matching is case-insensitive and ignores a trailing `.exe`. If several entries match the same app, the first entry wins. The AppID is the taskbar button's UI Automation `AutomationId` with the `Appid:` prefix removed.

### Notes

- **Windows 11 (x64) only.**
- If you use other taskbar-customization mods and see display issues, temporarily disable the other taskbar mods to troubleshoot.
- Invalid color values (for example, a 5-digit hex value) are ignored and the previous valid color is kept.
- If changing opacity seems to have no effect, make sure the taskbar button is actually in an unread/attention state.

### Difference from Windows 11 Taskbar Styler

Windows 11 Taskbar Styler can also restyle taskbar attention states, including per-app styles, by writing XAML visual-state style rules. This mod is a small, dedicated alternative for users who want simple controls without writing XAML rules: it provides one global color/opacity set plus per-app entries matched by taskbar app name or AppID. Both mods can be used at the same time.

# 自定义任务栏未读高亮

> 仅限 Windows 11 使用。

自定义任务栏上应用有未读消息/请求注意时的高亮背景、边框和底部短横指示条的颜色与透明度。

## 使用说明

1. 安装本模组并打开设置，按需调整以下 6 项：
   - **高亮颜色 / 背景透明度**：未读高亮背景的颜色与透明度（透明度 0-100，越小越透明）。
   - **边框颜色 / 边框透明度**：高亮外圈边框的颜色与透明度。
   - **横条颜色 / 横条透明度**：按钮底部短横指示条的颜色与透明度（透明度设为 0 时横条不显示）。
2. 点击保存设置。设置会立即生效；如果个别任务栏按钮没有立刻变化，重启一次“Windows 资源管理器”（任务管理器 → Windows 资源管理器 → 重新启动）即可。
3. 颜色支持 `#RGB` 或 `#RRGGBB`，例如 `#2E7CD6`、`#FFF`；透明度范围为 0-100。
4. 已兼容 **Windows 11 Taskbar Styler** 可同时使用

### 全局样式与局部样式

- **启用全局样式**（默认开启）：没有匹配到局部样式的任务栏按钮使用上面的 6 项全局颜色/透明度设置（关闭局部样式时，所有应用都使用全局样式）。
- **启用局部样式**（默认关闭）：在**局部样式**中添加条目。每个条目对应一个应用，可覆盖全局样式。
- 两者同时开启时，匹配到的局部样式优先；未匹配到局部条目的应用回退到全局样式。
- 只开启局部样式而未开启全局样式时，未匹配到局部条目的应用保持默认系统样式。
- **应用名称或 AppID** 填写任务栏上显示的应用名称（例如 `QQ`、`微信`、`钉钉`），或该应用的 AppID（例如 `ali.dingtalk.release`、`MSEdge`）。匹配不区分大小写，并忽略末尾的 `.exe`；多个条目匹配同一应用时，使用最上面的条目。AppID 即任务栏按钮的 UI Automation `AutomationId` 去掉 `Appid:` 前缀后的部分。

## 注意事项

- **仅限 Windows 11（x64）使用**
- 如果同时安装了其他修改任务栏的模组，出现显示异常时请先临时禁用其他任务栏模组排查。
- 颜色格式写错（例如 5 位十六进制）会被忽略并保持上一次的有效颜色。
- 修改透明度后如果看起来没有变化，请确认任务栏按钮当前确实处于未读/请求注意状态。

### 与 Windows 11 Taskbar Styler 的区别

Windows 11 Taskbar Styler 也可以通过编写 XAML 视觉状态样式规则来修改任务栏提醒高亮状态（包括按应用设置样式）。本模组是一个小型、专用的替代方案，面向希望用简单设置、不想编写 XAML 规则的用户：它提供一组全局颜色/透明度设置，并可按任务栏应用名称或 AppID 为单个应用添加样式条目。两者可以同时使用。

## 效果展示 / Demo

原任务栏默认高亮效果（浅色主题） / Native Default Effect (Light Theme)

![原样式一](https://raw.githubusercontent.com/OdinAas123/-/main/original-style-1.png)

原任务栏默认高亮效果（深色主题） / Native Default Effect (Dark Theme)

![原样式二](https://raw.githubusercontent.com/OdinAas123/-/main/original-style-2.png)

自定义样式一（浅色主题）： / Style 1 (Light Theme):

![样式一](https://raw.githubusercontent.com/OdinAas123/-/main/style-5.png)

自定义样式二（深色主题）： / Style 2: (Dark Theme)

![样式二](https://raw.githubusercontent.com/OdinAas123/-/main/style-1.png)

自定义样式三： / Style 3: 

![样式三](https://raw.githubusercontent.com/OdinAas123/-/main/style-2.png)

自定义样式四： / Style 4: 

![样式四](https://raw.githubusercontent.com/OdinAas123/-/main/style-3.png)

自定义样式五： / Style 5: 

![样式五](https://raw.githubusercontent.com/OdinAas123/-/main/style-4.png)

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- enableGlobalStyle: true
  $name: Enable global style
  $name:zh-CN: 启用全局样式
  $description: >-
    Use the global style below for taskbar buttons that do not have a matching
    local style (or when local styles are disabled).
  $description:zh-CN: >-
    为没有匹配到局部样式的任务栏按钮使用下面的全局样式（关闭局部样式时，所有应用都使用全局样式）。
- enableLocalStyles: false
  $name: Enable local styles
  $name:zh-CN: 启用局部样式
  $description: >-
    When enabled, a taskbar button whose app matches an entry in Local styles
    uses that entry's style first; other apps fall back to the global style (if
    enabled) or to the system default style.
  $description:zh-CN: >-
    开启后，任务栏按钮所属应用如果匹配“局部样式”里的条目，就优先使用该条目的样式；未匹配的应用回退到全局样式（若开启全局样式），否则使用系统默认样式。
- highlightColor: "#2E7CD6"
  $name: Global highlight color
  $name:zh-CN: 全局高亮颜色
  $description: Hex color, for example #2E7CD6 (global unread highlight background)
  $description:zh-CN: 十六进制颜色，例如 #2E7CD6（全局样式的高亮背景）
- backgroundOpacity: 50
  $name: Global background opacity
  $name:zh-CN: 全局背景透明度
  $description: 0-100, lower is more transparent (affects the global highlight background only)
  $description:zh-CN: 0-100，数值越小越透明（只影响全局样式的高亮背景）
- borderColor: "#2E7CD6"
  $name: Global border color
  $name:zh-CN: 全局边框颜色
  $description: Hex color, for example #2E7CD6; use #FFFFFF or #FFF for white
  $description:zh-CN: 十六进制颜色，如 #2E7CD6；白色写 #FFFFFF 或 #FFF
- borderOpacity: 100
  $name: Global border opacity
  $name:zh-CN: 全局边框透明度
  $description: 0-100, lower is more transparent (affects the global border only)
  $description:zh-CN: 0-100，数值越小越透明（只影响全局样式的边框）
- indicatorColor: "#2E7CD6"
  $name: Global indicator color
  $name:zh-CN: 全局横条颜色
  $description: Hex color, for example #2E7CD6 (the short bottom running indicator bar)
  $description:zh-CN: 十六进制颜色，例如 #2E7CD6（按钮底部短横指示条的颜色）
- indicatorOpacity: 100
  $name: Global indicator opacity
  $name:zh-CN: 全局横条透明度
  $description: 0-100, lower is more transparent (affects the global bottom running indicator only; 0 hides it)
  $description:zh-CN: 0-100，数值越小越透明（只影响全局样式的底部短横指示条；0 表示不显示）
- localStyles:
  - - app: ""
      $name: App name or AppID
      $name:zh-CN: 应用名称或 AppID
      $description: >-
        Taskbar app name (for example QQ, 微信, 钉钉) or AppID (for example QQ,
        ali.dingtalk.release, MSEdge). Matching ignores case.
      $description:zh-CN: >-
        任务栏上显示的应用名称（例如 QQ、微信、钉钉）或 AppID（例如 QQ、ali.dingtalk.release、MSEdge）。匹配不区分大小写。
    - highlightColor: "#2E7CD6"
      $name: Highlight color
      $name:zh-CN: 高亮颜色
      $description: Hex color, for example #2E7CD6 (this app's unread highlight background)
      $description:zh-CN: 十六进制颜色，例如 #2E7CD6（该应用的高亮背景）
    - backgroundOpacity: 50
      $name: Background opacity
      $name:zh-CN: 背景透明度
      $description: 0-100, lower is more transparent
      $description:zh-CN: 0-100，数值越小越透明
    - borderColor: "#2E7CD6"
      $name: Border color
      $name:zh-CN: 边框颜色
      $description: Hex color, for example #2E7CD6; use #FFFFFF or #FFF for white
      $description:zh-CN: 十六进制颜色，如 #2E7CD6；白色写 #FFFFFF 或 #FFF
    - borderOpacity: 100
      $name: Border opacity
      $name:zh-CN: 边框透明度
      $description: 0-100, lower is more transparent
      $description:zh-CN: 0-100，数值越小越透明
    - indicatorColor: "#2E7CD6"
      $name: Indicator color
      $name:zh-CN: 横条颜色
      $description: Hex color, for example #2E7CD6 (the short bottom running indicator bar)
      $description:zh-CN: 十六进制颜色，例如 #2E7CD6（按钮底部短横指示条的颜色）
    - indicatorOpacity: 100
      $name: Indicator opacity
      $name:zh-CN: 横条透明度
      $description: 0-100, lower is more transparent; 0 hides it
      $description:zh-CN: 0-100，数值越小越透明；0 表示不显示
  $name: Local styles
  $name:zh-CN: 局部样式
  $description: >-
    Per-app styles. Each entry applies to one app. If several entries match the
    same app, the first entry wins.
  $description:zh-CN: >-
    按应用单独设置样式。每个条目对应一个应用；如果多个条目匹配同一应用，使用最上面的条目。
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>

#include <algorithm>
#include <atomic>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;
namespace wxc = winrt::Windows::UI::Xaml::Controls;
namespace wxs = winrt::Windows::UI::Xaml::Shapes;
namespace wxm = winrt::Windows::UI::Xaml::Media;
namespace wu = winrt::Windows::UI;

namespace {

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

struct StyleColors {
    BYTE backgroundR = 0x2E;
    BYTE backgroundG = 0x7C;
    BYTE backgroundB = 0xD6;
    int backgroundOpacity = 50;

    BYTE borderR = 0x2E;
    BYTE borderG = 0x7C;
    BYTE borderB = 0xD6;
    int borderOpacity = 100;

    BYTE indicatorR = 0x2E;
    BYTE indicatorG = 0x7C;
    BYTE indicatorB = 0xD6;
    int indicatorOpacity = 100;

    static BYTE ToAlpha(int opacity) {
        int value = std::clamp(opacity, 0, 100);
        return static_cast<BYTE>(value * 255 / 100);
    }

    wu::Color BackgroundColor() const {
        return wu::Color{ToAlpha(backgroundOpacity), backgroundR, backgroundG,
                         backgroundB};
    }

    wu::Color BorderColor() const {
        return wu::Color{ToAlpha(borderOpacity), borderR, borderG, borderB};
    }

    wu::Color IndicatorColor() const {
        return wu::Color{ToAlpha(indicatorOpacity), indicatorR, indicatorG,
                         indicatorB};
    }
};

struct LocalStyle {
    std::wstring app;
    StyleColors colors;
};

struct Settings {
    bool globalEnabled = true;
    bool localEnabled = false;
    StyleColors global;
    std::vector<LocalStyle> localStyles;
};

Settings g_settings;
std::atomic<bool> g_settingsPending{false};

static std::wstring TrimWhitespace(std::wstring_view text) {
    auto isSpace = [](wchar_t c) {
        return c == L' ' || c == L'\t' || c == L'\r' || c == L'\n';
    };
    size_t begin = 0;
    size_t end = text.size();
    while (begin < end && isSpace(text[begin])) ++begin;
    while (end > begin && isSpace(text[end - 1])) --end;
    return std::wstring(text.substr(begin, end - begin));
}

static bool EqualsIgnoreCase(std::wstring_view a, std::wstring_view b) {
    if (a.size() != b.size()) return false;
    if (a.empty()) return true;
    return CompareStringOrdinal(a.data(), static_cast<int>(a.size()), b.data(),
                                static_cast<int>(b.size()), TRUE) == CSTR_EQUAL;
}

static bool EndsWithIgnoreCase(std::wstring_view text,
                               std::wstring_view suffix) {
    if (suffix.size() > text.size()) return false;
    return EqualsIgnoreCase(text.substr(text.size() - suffix.size()), suffix);
}

static std::wstring StripExeSuffix(std::wstring_view name) {
    if (EndsWithIgnoreCase(name, L".exe")) {
        return std::wstring(name.substr(0, name.size() - 4));
    }
    return std::wstring(name);
}

static std::wstring BaseName(std::wstring_view path) {
    size_t pos = path.find_last_of(L"\\/");
    if (pos == std::wstring_view::npos) {
        return std::wstring(path);
    }
    return std::wstring(path.substr(pos + 1));
}

static BYTE HexDigit(wchar_t c) {
    if (c >= L'0' && c <= L'9') return static_cast<BYTE>(c - L'0');
    if (c >= L'a' && c <= L'f') return static_cast<BYTE>(c - L'a' + 10);
    if (c >= L'A' && c <= L'F') return static_cast<BYTE>(c - L'A' + 10);
    return 0;
}

static bool IsHexDigit(wchar_t c) {
    return (c >= L'0' && c <= L'9') || (c >= L'a' && c <= L'f') ||
           (c >= L'A' && c <= L'F');
}

// Parses #RGB or #RRGGBB (the leading # is optional). Returns false and leaves
// the output untouched for any other length or invalid characters.
static bool ParseHexColor(PCWSTR hex, BYTE& r, BYTE& g, BYTE& b) {
    if (!hex) return false;

    PCWSTR p = hex;
    while (*p == L' ' || *p == L'\t') ++p;
    if (*p == L'#') ++p;

    int len = 0;
    while (p[len] && p[len] != L' ' && p[len] != L'\t') ++len;

    if (len != 3 && len != 6) return false;
    for (int i = 0; i < len; ++i) {
        if (!IsHexDigit(p[i])) return false;
    }

    if (len == 3) {
        r = static_cast<BYTE>(HexDigit(p[0]) * 17);
        g = static_cast<BYTE>(HexDigit(p[1]) * 17);
        b = static_cast<BYTE>(HexDigit(p[2]) * 17);
    } else {
        r = static_cast<BYTE>((HexDigit(p[0]) << 4) | HexDigit(p[1]));
        g = static_cast<BYTE>((HexDigit(p[2]) << 4) | HexDigit(p[3]));
        b = static_cast<BYTE>((HexDigit(p[4]) << 4) | HexDigit(p[5]));
    }
    return true;
}

static void LoadSettings() {
    g_settings.globalEnabled = Wh_GetIntSetting(L"enableGlobalStyle") != 0;
    g_settings.localEnabled = Wh_GetIntSetting(L"enableLocalStyles") != 0;

    {
        WindhawkUtils::StringSetting setting =
            WindhawkUtils::StringSetting::make(L"highlightColor");
        ParseHexColor(setting.get(), g_settings.global.backgroundR,
                      g_settings.global.backgroundG,
                      g_settings.global.backgroundB);
    }
    g_settings.global.backgroundOpacity =
        Wh_GetIntSetting(L"backgroundOpacity");

    {
        WindhawkUtils::StringSetting setting =
            WindhawkUtils::StringSetting::make(L"borderColor");
        ParseHexColor(setting.get(), g_settings.global.borderR,
                      g_settings.global.borderG, g_settings.global.borderB);
    }
    g_settings.global.borderOpacity = Wh_GetIntSetting(L"borderOpacity");

    {
        WindhawkUtils::StringSetting setting =
            WindhawkUtils::StringSetting::make(L"indicatorColor");
        ParseHexColor(setting.get(), g_settings.global.indicatorR,
                      g_settings.global.indicatorG,
                      g_settings.global.indicatorB);
    }
    g_settings.global.indicatorOpacity =
        Wh_GetIntSetting(L"indicatorOpacity");

    g_settings.localStyles.clear();
    for (int i = 0; i < 64; ++i) {
        std::wstring app;
        {
            WindhawkUtils::StringSetting setting =
                WindhawkUtils::StringSetting::make(L"localStyles[%d].app", i);
            app = TrimWhitespace(
                std::wstring_view(setting.get()));
        }
        if (app.empty()) {
            break;
        }

        LocalStyle entry;
        entry.app = std::move(app);

        {
            WindhawkUtils::StringSetting setting =
                WindhawkUtils::StringSetting::make(
                    L"localStyles[%d].highlightColor", i);
            ParseHexColor(setting.get(), entry.colors.backgroundR,
                          entry.colors.backgroundG,
                          entry.colors.backgroundB);
        }
        entry.colors.backgroundOpacity = Wh_GetIntSetting(
            L"localStyles[%d].backgroundOpacity", i);

        {
            WindhawkUtils::StringSetting setting =
                WindhawkUtils::StringSetting::make(
                    L"localStyles[%d].borderColor", i);
            ParseHexColor(setting.get(), entry.colors.borderR,
                          entry.colors.borderG, entry.colors.borderB);
        }
        entry.colors.borderOpacity =
            Wh_GetIntSetting(L"localStyles[%d].borderOpacity", i);

        {
            WindhawkUtils::StringSetting setting =
                WindhawkUtils::StringSetting::make(
                    L"localStyles[%d].indicatorColor", i);
            ParseHexColor(setting.get(), entry.colors.indicatorR,
                          entry.colors.indicatorG,
                          entry.colors.indicatorB);
        }
        entry.colors.indicatorOpacity =
            Wh_GetIntSetting(L"localStyles[%d].indicatorOpacity", i);

        g_settings.localStyles.push_back(std::move(entry));
    }
}

// ---------------------------------------------------------------------------
// Brushes and replaced VisualState setters
// ---------------------------------------------------------------------------

// These XAML objects are created and updated only on the taskbar UI thread.
// They are reset explicitly in UninitOnUiThread.
[[clang::no_destroy]] wxm::SolidColorBrush g_backgroundBrush{nullptr};
[[clang::no_destroy]] wxm::SolidColorBrush g_borderBrush{nullptr};
[[clang::no_destroy]] wxm::SolidColorBrush g_indicatorBrush{nullptr};

struct LocalBrushSet {
    wxm::SolidColorBrush background{nullptr};
    wxm::SolidColorBrush border{nullptr};
    wxm::SolidColorBrush indicator{nullptr};
};

[[clang::no_destroy]] std::optional<std::vector<LocalBrushSet>>
    g_localBrushSets;

static bool EnsureBrush(wxm::SolidColorBrush& brush, wu::Color color) {
    if (!brush) {
        brush = wxm::SolidColorBrush(color);
    } else {
        brush.Color(color);
    }
    return true;
}

static bool EnsureBrushes() {
    try {
        EnsureBrush(g_backgroundBrush, g_settings.global.BackgroundColor());
        EnsureBrush(g_borderBrush, g_settings.global.BorderColor());
        EnsureBrush(g_indicatorBrush, g_settings.global.IndicatorColor());

        if (!g_localBrushSets) {
            g_localBrushSets.emplace();
        }
        auto& sets = *g_localBrushSets;
        while (sets.size() < g_settings.localStyles.size()) {
            sets.emplace_back();
        }
        for (size_t i = 0; i < g_settings.localStyles.size(); ++i) {
            const StyleColors& colors = g_settings.localStyles[i].colors;
            EnsureBrush(sets[i].background, colors.BackgroundColor());
            EnsureBrush(sets[i].border, colors.BorderColor());
            EnsureBrush(sets[i].indicator, colors.IndicatorColor());
        }
        return true;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"EnsureBrushes failed: %08X %s", ex.code(),
               ex.message().c_str());
    } catch (...) {
    }
    return false;
}

enum : int {
    kCatBackground = 0,
    kCatBorder = 1,
    kCatIndicator = 2,
    kCatOther = 3,
};

constexpr int kStyleNone = -2;
constexpr int kStyleGlobal = -1;

static wxm::SolidColorBrush BrushForCategory(int styleIndex, int category) {
    if (styleIndex == kStyleGlobal) {
        switch (category) {
            case kCatBackground:
                return g_backgroundBrush;
            case kCatBorder:
                return g_borderBrush;
            case kCatIndicator:
                return g_indicatorBrush;
            default:
                return nullptr;
        }
    }

    if (styleIndex >= 0 && g_localBrushSets &&
        static_cast<size_t>(styleIndex) < g_localBrushSets->size()) {
        const LocalBrushSet& brushes = (*g_localBrushSets)[styleIndex];
        switch (category) {
            case kCatBackground:
                return brushes.background;
            case kCatBorder:
                return brushes.border;
            case kCatIndicator:
                return brushes.indicator;
            default:
                return nullptr;
        }
    }

    return nullptr;
}

static bool SameDp(wux::DependencyProperty const& a,
                   wux::DependencyProperty const& b) {
    if (!a || !b) return false;
    return winrt::get_abi(a) == winrt::get_abi(b);
}

static int CategorizeSetter(wux::Setter const& setter,
                            winrt::hstring& propText) {
    int category = kCatOther;

    try {
        auto dp = setter.Property();
        if (dp) {
            if (SameDp(dp, wxc::Border::BackgroundProperty()) ||
                SameDp(dp, wxc::Panel::BackgroundProperty())) {
                category = kCatBackground;
                propText = L"Background";
            } else if (SameDp(dp, wxc::Border::BorderBrushProperty())) {
                category = kCatBorder;
                propText = L"BorderBrush";
            } else if (SameDp(dp, wxs::Shape::FillProperty())) {
                category = kCatIndicator;
                propText = L"Fill";
            } else if (SameDp(dp, wxs::Shape::StrokeProperty())) {
                category = kCatBorder;
                propText = L"Stroke";
            }
        }
    } catch (...) {
    }

    // Some setters use Target="Element.Property"; Property() can be null then.
    winrt::hstring targetPathText;
    try {
        auto target = setter.Target();
        if (target) {
            auto path = target.Path();
            if (path) {
                targetPathText = path.Path();
            }
        }
    } catch (...) {
    }

    if (category == kCatOther && !targetPathText.empty()) {
        std::wstring_view path(targetPathText.c_str(), targetPathText.size());
        if (path.find(L"BorderBrush") != std::wstring_view::npos) {
            category = kCatBorder;
        } else if (path.find(L"Background") != std::wstring_view::npos) {
            category = kCatBackground;
        } else if (path.find(L"Fill") != std::wstring_view::npos) {
            category = kCatIndicator;
        } else if (path.find(L"Stroke") != std::wstring_view::npos) {
            category = kCatBorder;
        }
        propText = targetPathText;
    }

    if (propText.empty()) propText = L"(unknown)";
    return category;
}

struct ReplacedSetter {
    winrt::weak_ref<wux::Setter> setter;
    wf::IInspectable original{nullptr};
};

// ---------------------------------------------------------------------------
// Per-app identity and style selection
// ---------------------------------------------------------------------------

struct AppIdentity {
    std::wstring appId;
    std::wstring displayName;
};

static std::wstring ParseAutomationAppId(winrt::hstring const& automationId) {
    std::wstring value = TrimWhitespace(
        std::wstring_view(automationId.c_str(), automationId.size()));
    if (value.size() >= 6 &&
        CompareStringOrdinal(value.c_str(), 6, L"Appid:", 6, TRUE) ==
            CSTR_EQUAL) {
        value = TrimWhitespace(std::wstring_view(value).substr(6));
    }
    return value;
}

static std::wstring CleanDisplayName(std::wstring_view rawName) {
    std::wstring name = TrimWhitespace(rawName);
    size_t dash = name.find(L" - ");
    if (dash != std::wstring::npos) {
        name.resize(dash);
    }

    static constexpr std::wstring_view kPinnedSuffixes[] = {
        L" 已固定", L" 已釘選", L" Pinned", L" pinned"};
    for (std::wstring_view suffix : kPinnedSuffixes) {
        if (EndsWithIgnoreCase(name, suffix)) {
            name.resize(name.size() - suffix.size());
            break;
        }
    }
    return TrimWhitespace(name);
}

static AppIdentity GetAppIdentity(wux::FrameworkElement const& element) {
    AppIdentity identity;
    if (!element) return identity;

    try {
        winrt::hstring automationId =
            wux::Automation::AutomationProperties::GetAutomationId(element);
        identity.appId = ParseAutomationAppId(automationId);
    } catch (...) {
    }

    try {
        winrt::hstring name =
            wux::Automation::AutomationProperties::GetName(element);
        identity.displayName = CleanDisplayName(
            std::wstring_view(name.c_str(), name.size()));
    } catch (...) {
    }

    return identity;
}

static bool MatchesAppEntry(std::wstring_view entry,
                            AppIdentity const& identity) {
    std::wstring e = TrimWhitespace(entry);
    if (e.empty()) return false;
    std::wstring eStem = StripExeSuffix(e);

    if (!identity.appId.empty()) {
        std::wstring_view appId(identity.appId);
        if (EqualsIgnoreCase(e, appId) || EqualsIgnoreCase(eStem, appId)) {
            return true;
        }

        std::wstring appIdBase = BaseName(appId);
        if (EqualsIgnoreCase(e, appIdBase)) {
            return true;
        }
        std::wstring appIdStem = StripExeSuffix(appIdBase);
        if (EqualsIgnoreCase(e, appIdStem) ||
            EqualsIgnoreCase(eStem, appIdStem) ||
            EqualsIgnoreCase(eStem, appIdBase)) {
            return true;
        }
    }

    if (!identity.displayName.empty()) {
        if (EqualsIgnoreCase(e, identity.displayName) ||
            EqualsIgnoreCase(eStem, identity.displayName)) {
            return true;
        }
    }

    return false;
}

static int FindLocalStyleIndex(AppIdentity const& identity) {
    if (!g_settings.localEnabled) return -1;
    for (size_t i = 0; i < g_settings.localStyles.size(); ++i) {
        if (MatchesAppEntry(g_settings.localStyles[i].app, identity)) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

static int ResolveStyleIndex(AppIdentity const& identity) {
    int localIndex = FindLocalStyleIndex(identity);
    if (localIndex >= 0) {
        return localIndex;
    }
    return g_settings.globalEnabled ? kStyleGlobal : kStyleNone;
}

// std::optional so it can be explicitly reset on the taskbar UI thread on
// unload; a bare [[clang::no_destroy]] vector would keep the buffer forever.
[[clang::no_destroy]] std::optional<std::vector<ReplacedSetter>> g_replacedSetters;

int g_replaceFailLogCount = 0;

static bool IsNameAttention(winrt::hstring const& name) {
    return std::wstring_view(name.c_str(), name.size())
               .find(L"RequestingAttention") != std::wstring_view::npos;
}

static int FindReplacedSetterIndex(wux::Setter const& setter) {
    if (!g_replacedSetters) return -1;
    for (size_t i = 0; i < g_replacedSetters->size(); ++i) {
        auto s = (*g_replacedSetters)[i].setter.get();
        if (s && s == setter) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

static void ProcessVisualStateGroup(wux::VisualStateGroup const& group,
                                    int styleIndex) {
    for (auto const& state : group.States()) {
        winrt::hstring stateName = state.Name();
        if (!IsNameAttention(stateName)) continue;

        for (auto const& setterBase : state.Setters()) {
            auto setter = setterBase.try_as<wux::Setter>();
            if (!setter) continue;

            wf::IInspectable value{nullptr};
            try {
                value = setter.Value();
            } catch (...) {
            }
            if (!value) continue;

            auto originalBrush = value.try_as<wxm::SolidColorBrush>();
            if (!originalBrush) continue;

            winrt::hstring propText;
            int category = CategorizeSetter(setter, propText);
            if (category == kCatOther) continue;

            int existingIndex = FindReplacedSetterIndex(setter);

            if (styleIndex == kStyleNone) {
                if (existingIndex < 0) continue;

                try {
                    wf::IInspectable original =
                        (*g_replacedSetters)[existingIndex].original;
                    if (original) {
                        setter.Value(original);
                    }
                    g_replacedSetters->erase(
                        g_replacedSetters->begin() + existingIndex);
                } catch (winrt::hresult_error const& ex) {
                    if (g_replaceFailLogCount < 10) {
                        ++g_replaceFailLogCount;
                        Wh_Log(L"Failed to restore setter (%08X): state=%s "
                               L"prop=%s",
                               ex.code(), stateName.c_str(), propText.c_str());
                    }
                } catch (...) {
                }
                continue;
            }

            wxm::SolidColorBrush replacement =
                BrushForCategory(styleIndex, category);
            if (!replacement) continue;

            if (existingIndex >= 0) {
                if (winrt::get_abi(originalBrush) ==
                    winrt::get_abi(replacement)) {
                    continue;
                }
                try {
                    setter.Value(wf::IInspectable{replacement});
                } catch (winrt::hresult_error const& ex) {
                    if (g_replaceFailLogCount < 10) {
                        ++g_replaceFailLogCount;
                        Wh_Log(L"Failed to replace setter (%08X): state=%s "
                               L"prop=%s category=%d",
                               ex.code(), stateName.c_str(), propText.c_str(),
                               category);
                    }
                } catch (...) {
                }
                continue;
            }

            if (winrt::get_abi(originalBrush) ==
                winrt::get_abi(replacement)) {
                continue;
            }

            try {
                setter.Value(wf::IInspectable{replacement});
            } catch (winrt::hresult_error const& ex) {
                if (g_replaceFailLogCount < 10) {
                    ++g_replaceFailLogCount;
                    Wh_Log(L"Failed to replace setter (%08X): state=%s prop=%s "
                           L"category=%d",
                           ex.code(), stateName.c_str(), propText.c_str(),
                           category);
                }
                continue;
            } catch (...) {
                continue;
            }

            if (!g_replacedSetters) g_replacedSetters.emplace();
            std::erase_if(*g_replacedSetters, [&](ReplacedSetter const& entry) {
                auto s = entry.setter.get();
                return !s || s == setter;  // Dead, or replaced again: keep the newest original.
            });
            g_replacedSetters->push_back({winrt::make_weak(setter), value});
        }
    }
}

static void ProcessButtonElement(wux::FrameworkElement const& button,
                                 int styleIndex) {
    if (!button) return;

    std::vector<wux::FrameworkElement> stack;
    stack.push_back(button);

    int visited = 0;
    while (!stack.empty() && visited < 512) {
        wux::FrameworkElement element = stack.back();
        stack.pop_back();
        ++visited;

        try {
            auto groups =
                wux::VisualStateManager::GetVisualStateGroups(element);
            for (auto const& group : groups) {
                ProcessVisualStateGroup(group, styleIndex);
            }
        } catch (winrt::hresult_error const& ex) {
            static int groupErrorLogs = 0;
            if (groupErrorLogs < 5) {
                ++groupErrorLogs;
                Wh_Log(L"GetVisualStateGroups failed: %08X %s", ex.code(),
                       ex.message().c_str());
            }
        } catch (...) {
        }

        int childCount = 0;
        try {
            childCount = wxm::VisualTreeHelper::GetChildrenCount(element);
        } catch (...) {
            childCount = 0;
        }

        for (int i = 0; i < childCount; ++i) {
            try {
                auto child = wxm::VisualTreeHelper::GetChild(element, i);
                if (auto childElement = child.try_as<wux::FrameworkElement>()) {
                    stack.push_back(childElement);
                }
            } catch (...) {
            }
        }
    }
}

// Track realized taskbar buttons so that settings changes can re-select the
// right style (local, global, or system default) for each button immediately.
[[clang::no_destroy]]
std::optional<std::vector<winrt::weak_ref<wux::FrameworkElement>>>
    g_trackedButtons;

static void TrackButton(wux::FrameworkElement const& button) {
    if (!button) return;
    if (!g_trackedButtons) {
        g_trackedButtons.emplace();
    }
    auto& tracked = *g_trackedButtons;
    std::erase_if(tracked,
                  [](auto const& weak) { return !weak.get(); });
    for (auto const& weak : tracked) {
        if (auto existing = weak.get()) {
            if (existing == button) return;
        }
    }
    if (tracked.size() < 128) {
        tracked.push_back(winrt::make_weak(button));
    }
}

static void ReapplyTrackedButtons() {
    if (!g_trackedButtons) return;
    std::erase_if(*g_trackedButtons,
                  [](auto const& weak) { return !weak.get(); });
    for (auto const& weak : *g_trackedButtons) {
        if (auto button = weak.get()) {
            AppIdentity identity = GetAppIdentity(button);
            ProcessButtonElement(button, ResolveStyleIndex(identity));
        }
    }
}

AppIdentity g_hoveredButtonIdentity;

static void ApplyPendingSettingsOnUiThread() {
    if (g_settingsPending.exchange(false)) {
        LoadSettings();
        EnsureBrushes();
        ReapplyTrackedButtons();
    }
}

// Check whether any visual state of the button subtree is currently a
// PointerOver state. The taskbar updates VisualStates for blinking unread apps
// too, so the hovered app has to be identified by its PointerOver state.
static bool ButtonHasPointerOverState(wux::FrameworkElement const& button) {
    if (!button) return false;

    std::vector<wux::FrameworkElement> stack;
    stack.push_back(button);

    int visited = 0;
    while (!stack.empty() && visited < 512) {
        wux::FrameworkElement element = stack.back();
        stack.pop_back();
        ++visited;

        try {
            auto groups =
                wux::VisualStateManager::GetVisualStateGroups(element);
            for (auto const& group : groups) {
                auto state = group.CurrentState();
                if (state) {
                    winrt::hstring stateName = state.Name();
                    std::wstring_view stateNameView(stateName.c_str(),
                                                    stateName.size());
                    // Ignore the stale InactivePointerOver state that some
                    // non-hovered buttons report; a hovered attention button
                    // uses RequestingAttentionPointerOver (or a related
                    // WindowSharing/Multi variant).
                    if (stateNameView != L"InactivePointerOver" &&
                        stateNameView.find(L"PointerOver") !=
                            std::wstring_view::npos) {
                        return true;
                    }
                }
            }
        } catch (...) {
        }

        int childCount = 0;
        try {
            childCount = wxm::VisualTreeHelper::GetChildrenCount(element);
        } catch (...) {
            childCount = 0;
        }
        for (int i = 0; i < childCount; ++i) {
            try {
                auto child = wxm::VisualTreeHelper::GetChild(element, i);
                if (auto childElement = child.try_as<wux::FrameworkElement>()) {
                    stack.push_back(childElement);
                }
            } catch (...) {
            }
        }
    }

    return false;
}

// ---------------------------------------------------------------------------
// Taskbar.View.dll hook
// ---------------------------------------------------------------------------

using TaskListButton_UpdateVisualStates_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateVisualStates_t TaskListButton_UpdateVisualStates_Original =
    nullptr;

using TaskItemThumbnailView_UpdateVisualStates_t = void(WINAPI*)(void* pThis);
TaskItemThumbnailView_UpdateVisualStates_t
    TaskItemThumbnailView_UpdateVisualStates_Original = nullptr;

void WINAPI TaskItemThumbnailView_UpdateVisualStates_Hook(void* pThis) {
    // The hover thumbnail preview is a separate TaskItemThumbnailView element
    // with its own RequestingAttention visual states. Replace those setters too
    // so the preview window follows the configured highlight color.
    try {
        if (pThis && TaskItemThumbnailView_UpdateVisualStates_Original) {
            ApplyPendingSettingsOnUiThread();
            if (EnsureBrushes()) {
                // TaskItemThumbnailView stores its XAML element pointer at +8.
                void* elementIUnknownPtr =
                    *reinterpret_cast<void**>(static_cast<char*>(pThis) + 8);
                if (elementIUnknownPtr) {
                    wf::IUnknown elementUnknown{nullptr};
                    winrt::copy_from_abi(elementUnknown, elementIUnknownPtr);
                    auto element =
                        elementUnknown.as<wux::FrameworkElement>();
                    int styleIndex =
                        ResolveStyleIndex(g_hoveredButtonIdentity);
                    ProcessButtonElement(element, styleIndex);
                }
            }
        }
    } catch (winrt::hresult_error const& ex) {
        static int hookErrorLogs = 0;
        if (hookErrorLogs < 5) {
            ++hookErrorLogs;
            Wh_Log(L"Thumbnail UpdateVisualStates hook failed: %08X %s",
                   ex.code(), ex.message().c_str());
        }
    } catch (...) {
    }

    if (TaskItemThumbnailView_UpdateVisualStates_Original) {
        TaskItemThumbnailView_UpdateVisualStates_Original(pThis);
    }
}

void WINAPI TaskListButton_UpdateVisualStates_Hook(void* pThis) {
    // Replace the attention-state setters before the original function applies
    // the current visual state. This makes transitions enter with our brushes
    // and leave cleanly with the system's normal brushes, without local-value
    // overrides that could get left behind.
    wux::FrameworkElement button{nullptr};
    AppIdentity identity;
    try {
        if (pThis && TaskListButton_UpdateVisualStates_Original) {
            ApplyPendingSettingsOnUiThread();
            if (EnsureBrushes()) {
                void* taskListButtonIUnknownPtr = (void**)pThis + 3;
                wf::IUnknown taskListButtonIUnknown{nullptr};
                winrt::copy_from_abi(taskListButtonIUnknown,
                                     taskListButtonIUnknownPtr);
                button =
                    taskListButtonIUnknown.as<wux::FrameworkElement>();
                TrackButton(button);
                identity = GetAppIdentity(button);
                ProcessButtonElement(button, ResolveStyleIndex(identity));
            }
        }
    } catch (winrt::hresult_error const& ex) {
        static int hookErrorLogs = 0;
        if (hookErrorLogs < 5) {
            ++hookErrorLogs;
            Wh_Log(L"UpdateVisualStates hook failed: %08X %s", ex.code(),
                   ex.message().c_str());
        }
    } catch (...) {
    }

    if (TaskListButton_UpdateVisualStates_Original) {
        TaskListButton_UpdateVisualStates_Original(pThis);
    }

    try {
        if (button && ButtonHasPointerOverState(button)) {
            g_hoveredButtonIdentity = identity;
        }
    } catch (...) {
    }
}

static bool HookTaskbarViewDllSymbols(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"},
            &TaskListButton_UpdateVisualStates_Original,
            TaskListButton_UpdateVisualStates_Hook,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskItemThumbnailView::UpdateVisualStates(void))"},
            &TaskItemThumbnailView_UpdateVisualStates_Original,
            TaskItemThumbnailView_UpdateVisualStates_Hook,
            true,
        },
    };

    if (!HookSymbols(module, taskbarViewHooks, ARRAYSIZE(taskbarViewHooks))) {
        Wh_Log(L"HookSymbols failed for Taskbar.View.dll");
        return false;
    }
    return true;
}

static HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }
    return module;
}

std::atomic<bool> g_taskbarViewDllLoaded{false};

void HandleLoadedTaskbarViewModule(HMODULE module) {
    if (module && !g_taskbarViewDllLoaded.load() &&
        GetTaskbarViewModuleHandle() == module &&
        !g_taskbarViewDllLoaded.exchange(true)) {
        Wh_Log(L"Taskbar.View.dll loaded");
        if (HookTaskbarViewDllSymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR libFileName,
                                   HANDLE file,
                                   DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(libFileName, file, flags);
    if (module) {
        HandleLoadedTaskbarViewModule(module);
    }
    return module;
}

// ---------------------------------------------------------------------------
// Window/thread helpers
// ---------------------------------------------------------------------------

HWND FindTaskbarWnd() {
    HWND taskbarWnd = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD processId = 0;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &processId) &&
                processId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&taskbarWnd));
    return taskbarWnd;
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    };

    DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (threadId == 0) return false;

    if (threadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    auto* param =
                        reinterpret_cast<RUN_FROM_WINDOW_THREAD_PARAM*>(
                            cwp->lParam);
                    param->proc(param->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, threadId);
    if (!hook) return false;

    RUN_FROM_WINDOW_THREAD_PARAM param{proc, procParam};
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0,
                reinterpret_cast<LPARAM>(&param));
    UnhookWindowsHookEx(hook);
    return true;
}

// ---------------------------------------------------------------------------
// UI thread operations
// ---------------------------------------------------------------------------

void UninitOnUiThread() {
    if (g_replacedSetters) {
        for (auto& entry : *g_replacedSetters) {
            try {
                if (auto setter = entry.setter.get()) {
                    if (entry.original) {
                        setter.Value(entry.original);
                    }
                }
            } catch (...) {
            }
        }
        g_replacedSetters.reset();
    }

    try {
        if (g_trackedButtons) {
            g_trackedButtons->clear();
            g_trackedButtons.reset();
        }
        g_backgroundBrush = nullptr;
        g_borderBrush = nullptr;
        g_indicatorBrush = nullptr;
        if (g_localBrushSets) {
            for (auto& set : *g_localBrushSets) {
                set.background = nullptr;
                set.border = nullptr;
                set.indicator = nullptr;
            }
            g_localBrushSets.reset();
        }
    } catch (...) {
    }
    g_hoveredButtonIdentity = {};
}

}  // namespace

// ---------------------------------------------------------------------------
// Windhawk lifecycle
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    Wh_Log(L"Taskbar Attention Highlight Color: Init");

    // Only read plain setting values here. XAML objects are created later on
    // the taskbar UI thread, inside the TaskListButton hook.
    LoadSettings();

    if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
        g_taskbarViewDllLoaded = true;
        if (!HookTaskbarViewDllSymbols(taskbarViewModule)) {
            return FALSE;
        }
    } else {
        HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
        auto loadLibraryExW =
            reinterpret_cast<decltype(&LoadLibraryExW)>(
                GetProcAddress(kernelBaseModule, "LoadLibraryExW"));
        if (!loadLibraryExW ||
            !WindhawkUtils::SetFunctionHook(loadLibraryExW, LoadLibraryExW_Hook,
                                            &LoadLibraryExW_Original)) {
            Wh_Log(L"Failed to hook LoadLibraryExW");
            return FALSE;
        }
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_taskbarViewDllLoaded.load()) {
        if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
            if (!g_taskbarViewDllLoaded.exchange(true)) {
                Wh_Log(L"Taskbar.View.dll already loaded after init");
                if (HookTaskbarViewDllSymbols(taskbarViewModule)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }
}

void Wh_ModSettingsChanged() {
    HWND taskbarWnd = FindTaskbarWnd();
    if (!taskbarWnd ||
        !RunFromWindowThread(
            taskbarWnd,
            [](PVOID) {
                LoadSettings();
                EnsureBrushes();
                ReapplyTrackedButtons();
            },
            nullptr)) {
        // The taskbar UI thread isn't available right now; apply the settings
        // on the next TaskListButton/thumbnail hook instead.
        g_settingsPending.store(true);
    }
}

void Wh_ModUninit() {
    Wh_Log(L"Taskbar Attention Highlight Color: Uninit");

    HWND taskbarWnd = FindTaskbarWnd();
    if (!taskbarWnd) {
        // XAML objects can only be released on their own UI thread. If there
        // is no taskbar window, Explorer is already shutting down.
        Wh_Log(L"Taskbar window not found; skipping UI cleanup");
        return;
    }

    RunFromWindowThread(
        taskbarWnd, [](PVOID) { UninitOnUiThread(); }, nullptr);
}
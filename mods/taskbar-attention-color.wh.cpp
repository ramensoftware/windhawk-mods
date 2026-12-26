// ==WindhawkMod==
// @id              taskbar-attention-color
// @name            自定义任务栏未读高亮
// @description     Only for Windows 11: customize the color and opacity of the taskbar attention highlight, border, and running indicator.
// @version         1.0.0
// @author          OdinAas
// @github          https://github.com/OdinAas123
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lgdi32 -lole32 -loleaut32 -lruntimeobject -lshlwapi
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# 自定义任务栏未读高亮

> 仅限 Windows 11 使用（ios等其他系统不支持）。

自定义任务栏上应用有未读消息/请求注意时的高亮背景、边框和底部短横指示条的颜色。

## 使用说明

1. 安装本模组并打开设置，按需调整以下 6 项：
   - **高亮颜色 / 背景透明度**：未读高亮背景的颜色与透明度（透明度 0-100，越小越透明）。
   - **边框颜色 / 边框透明度**：高亮外圈边框的颜色与透明度。
   - **横条颜色 / 横条透明度**：按钮底部短横指示条的颜色与透明度（透明度设为 0 时横条不显示）。
2. 点击保存设置。设置会立即生效；如果个别任务栏按钮没有立刻变化，重启一次“Windows 资源管理器”（任务管理器 → Windows 资源管理器 → 重新启动）即可。
3. 颜色支持 `#RGB` 或 `#RRGGBB`，例如 `#2E7CD6`、`#FFF`；透明度范围为 0-100。
4. 已兼容 **Windows 11 Taskbar Styler** 可同时使用

## 注意事项

- **仅限 Windows 11（x64）使用**
- 请勿把 Windows 11 Taskbar Styler 的 “XAML diagnostics consumer handling” 改为 `Allow`，否则 Taskbar Styler 会失效，任务栏可能变黑。
- 如果同时安装了其他修改任务栏的模组，出现显示异常时请先临时禁用其他任务栏模组排查。
- 颜色格式写错（例如 5 位十六进制）会被忽略并保持上一次的有效颜色。
- 修改透明度后如果看起来没有变化，请确认任务栏按钮当前确实处于未读/请求注意状态。

# Custom Taskbar Unread Highlight
> Windows 11 only. Windows 10 is not supported.

Customize the color and opacity of the taskbar attention highlight background, border, and bottom running indicator shown when an app has unread messages or requests attention.

### How to use

1. Install the mod and open its settings. Adjust the six options as needed:
   - **Highlight color / Background opacity**: color and opacity of the attention background (opacity 0-100; lower is more transparent).
   - **Border color / Border opacity**: color and opacity of the attention border.
   - **Indicator color / Indicator opacity**: color and opacity of the bottom running indicator bar (set opacity to 0 to hide it).
2. Save the settings. Changes apply immediately. If a taskbar button does not update right away, restart **Windows Explorer** once (Task Manager → Windows Explorer → Restart).
3. Colors accept `#RGB` or `#RRGGBB`, for example `#2E7CD6` or `#FFF`. Opacity is 0-100.
4. Compatible with **Windows 11 Taskbar Styler** can be used simultaneously
### Notes

- **Windows 11 (x64) only.** Not supported on iOS and other systems.
- Do not set Windows 11 Taskbar Styler's "XAML diagnostics consumer handling" to `Allow`; doing so will break Taskbar Styler and may turn the taskbar black.
- If you use other taskbar-customization mods and see display issues, temporarily disable the other taskbar mods to troubleshoot.
- Invalid color values (for example, a 5-digit hex value) are ignored and the previous valid color is kept.
- If changing opacity seems to have no effect, make sure the taskbar button is actually in an unread/attention state.

## 效果展示 /Demo

原任务栏默认高亮效果 /Native Default Effect

![原任务栏](https://raw.githubusercontent.com/OdinAas123/-/main/original-taskbar.png)

自定义后的样式一 /Style 1

![样式一](https://raw.githubusercontent.com/OdinAas123/-/main/modified.png)

自定义后的样式二 /Style 2

![样式二](https://raw.githubusercontent.com/OdinAas123/-/main/style-1.png)

自定义后的样式三 /Style 3

![样式三](https://raw.githubusercontent.com/OdinAas123/-/main/style-2.png)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- highlightColor: "#2E7CD6"
  $name: 高亮颜色
  $description: 十六进制颜色，例如 #2E7CD6（用于高亮背景）
- backgroundOpacity: 50
  $name: 背景透明度
  $description: 0-100，数值越小越透明（只影响高亮背景）
- borderColor: "#2E7CD6"
  $name: 边框颜色
  $description: 十六进制颜色，如 #2E7CD6；白色写 #FFFFFF 或 #FFF（原来那圈红框的颜色）
- borderOpacity: 100
  $name: 边框透明度
  $description: 0-100，数值越小越透明（只影响边框）
- indicatorColor: "#2E7CD6"
  $name: 横条颜色
  $description: 十六进制颜色，例如 #2E7CD6（按钮底部短横指示条的颜色）
- indicatorOpacity: 100
  $name: 横条透明度
  $description: 0-100，数值越小越透明（只影响底部短横指示条）
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <ocidl.h>
#include <Unknwn.h>
#include <xamlom.h>
#include <combaseapi.h>
#include <shlwapi.h>
#include <tlhelp32.h>
#include <memory>
#include <string_view>
#include <vector>
#include <functional>
#include <unordered_set>

#undef GetCurrentTime

#include <weakreference.h>
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.Media.h>

namespace wf = winrt::Windows::Foundation;
namespace wu = winrt::Windows::UI;
namespace wuc = winrt::Windows::UI::Core;
namespace wux = winrt::Windows::UI::Xaml;
namespace wxc = winrt::Windows::UI::Xaml::Controls;
namespace wxs = winrt::Windows::UI::Xaml::Shapes;
namespace wxm = winrt::Windows::UI::Xaml::Media;

namespace {

// ---------------------------------------------------------------------------
// 设置读取：这里只做纯数字/字符串解析，绝不创建任何 XAML 对象
// （XAML 对象只能在界面线程里创建，否则会让 explorer 崩溃）
// ---------------------------------------------------------------------------
struct Settings {
    BYTE r = 46;
    BYTE g = 124;
    BYTE b = 214;
    int bgOpacity = 50;  // 0-100

    BYTE br = 46;  // 边框颜色（默认和高亮色一致）
    BYTE bgr = 124;
    BYTE bgb = 214;
    int borderOpacity = 100;  // 0-100

    BYTE ir = 46;  // 底部横条颜色（默认和高亮色一致）
    BYTE ig = 124;
    BYTE ib = 214;
    int indicatorOpacity = 100;  // 0-100

    wu::Color BackgroundColor() const {
        int op = bgOpacity;
        if (op < 0) op = 0;
        if (op > 100) op = 100;
        BYTE a = (BYTE)(op * 255 / 100);
        return wu::Color{a, r, g, b};
    }
    wu::Color BorderColor() const {
        int op = borderOpacity;
        if (op < 0) op = 0;
        if (op > 100) op = 100;
        BYTE a = (BYTE)(op * 255 / 100);
        return wu::Color{a, br, bgr, bgb};
    }
    wu::Color BarColor() const {
        int op = indicatorOpacity;
        if (op < 0) op = 0;
        if (op > 100) op = 100;
        BYTE a = (BYTE)(op * 255 / 100);
        return wu::Color{a, ir, ig, ib};
    }
};

Settings g_settings;
bool g_brushDirty = true;  // 设置变了，需要重建画刷

// 三个自定义画刷：只在界面线程里创建/更新颜色（不重建对象，保证 Setter 里引用的对象一直有效）
[[clang::no_destroy]] wxm::SolidColorBrush g_bgBrush{nullptr};
[[clang::no_destroy]] wxm::SolidColorBrush g_borderBrush{nullptr};
[[clang::no_destroy]] wxm::SolidColorBrush g_barBrush{nullptr};
// 记下界面线程的调度器，改设置时用它把“重建画刷”投递回界面线程
[[clang::no_destroy]] wuc::CoreDispatcher g_dispatcher{nullptr};

static BYTE HexDigit(wchar_t c) {
    if (c >= L'0' && c <= L'9') return (BYTE)(c - L'0');
    if (c >= L'a' && c <= L'f') return (BYTE)(c - L'a' + 10);
    if (c >= L'A' && c <= L'F') return (BYTE)(c - L'A' + 10);
    return 0;
}

static bool IsHexDigit(wchar_t c) {
    return (c >= L'0' && c <= L'9') || (c >= L'a' && c <= L'f') ||
           (c >= L'A' && c <= L'F');
}

// 解析 #RGB / #RRGGBB（# 可省略）形式的颜色字符串；格式不对就保持原值不变
static void ParseHexColor(PCWSTR hex, BYTE& r, BYTE& g, BYTE& b) {
    if (!hex) return;
    PCWSTR p = hex;
    while (*p == L' ' || *p == L'\t') ++p;
    if (*p == L'#') ++p;
    int len = 0;
    while (p[len] && p[len] != L' ' && p[len] != L'\t') ++len;
    for (int i = 0; i < len; ++i) {
        if (!IsHexDigit(p[i])) return;  // 有非法字符，忽略这次输入
    }
    if (len == 3) {
        // 简写 #RGB → 每位重复一次，例如 #FFF = #FFFFFF
        r = (BYTE)(HexDigit(p[0]) * 17);
        g = (BYTE)(HexDigit(p[1]) * 17);
        b = (BYTE)(HexDigit(p[2]) * 17);
    } else if (len >= 6) {
        r = (BYTE)((HexDigit(p[0]) << 4) | HexDigit(p[1]));
        g = (BYTE)((HexDigit(p[2]) << 4) | HexDigit(p[3]));
        b = (BYTE)((HexDigit(p[4]) << 4) | HexDigit(p[5]));
    }
}

void LoadSettings() {
    PCWSTR hex = Wh_GetStringSetting(L"highlightColor");
    ParseHexColor(hex, g_settings.r, g_settings.g, g_settings.b);
    Wh_FreeStringSetting(hex);
    g_settings.bgOpacity = Wh_GetIntSetting(L"backgroundOpacity");

    PCWSTR borderHex = Wh_GetStringSetting(L"borderColor");
    ParseHexColor(borderHex, g_settings.br, g_settings.bgr, g_settings.bgb);
    Wh_FreeStringSetting(borderHex);
    g_settings.borderOpacity = Wh_GetIntSetting(L"borderOpacity");

    PCWSTR indicatorHex = Wh_GetStringSetting(L"indicatorColor");
    // 从旧版本升级后第一次加载时，新设置项在注册表里还不存在，
    // Wh_GetIntSetting 会返回 0（会让横条意外变透明）。只有读到颜色设置
    //（说明用户/引擎已经保存过新设置）时才采用 indicatorOpacity，否则用默认 100。
    bool hasIndicatorSettings = indicatorHex && indicatorHex[0] != L'\0';
    ParseHexColor(indicatorHex, g_settings.ir, g_settings.ig, g_settings.ib);
    Wh_FreeStringSetting(indicatorHex);
    g_settings.indicatorOpacity =
        hasIndicatorSettings ? Wh_GetIntSetting(L"indicatorOpacity") : 100;

    g_brushDirty = true;
}

HMODULE GetCurrentModuleHandle() {
    HMODULE module = nullptr;
    if (!GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           L"", &module)) {
        return nullptr;
    }
    return module;
}

// ---------------------------------------------------------------------------
// 状态覆写：只针对“请求注意（未读）”视觉状态
// ---------------------------------------------------------------------------
bool NameHasAttention(winrt::hstring const& name) {
    return std::wstring_view(name.c_str(), name.size())
               .find(L"RequestingAttention") != std::wstring_view::npos;
}

// ---------------------------------------------------------------------------
// v0.5 核心：直接改“系统未读状态自带的画刷”的颜色
// 系统进入未读状态时把自己那支红/粉画刷刷到元素上，离开时自己换回去。
// 我们不去碰元素，而是把系统那支画刷的颜色改掉，所以：
//   1) 离开未读状态系统换回普通画刷，绝不会残留蓝色；
//   2) 多窗口后面那张卡片用的状态画刷也一起被改色，不会还是红的。
// 下面这套“改元素本地值”的旧方案保留下来，只在画刷改不了（被冻结等）时兜底。
// ---------------------------------------------------------------------------
enum : int {
    kCatBackground = 0,  // 高亮底色
    kCatBorder = 1,      // 高亮边框（那圈红框）
    kCatIndicator = 2,   // 底部短横条
    kCatOther = 3,       // 没认出来的画刷属性，统一按高亮色（不透明）处理
};

PCWSTR CatLabel(int cat) {
    switch (cat) {
        case kCatBackground:
            return L"背景";
        case kCatBorder:
            return L"边框";
        case kCatIndicator:
            return L"横条";
        default:
            return L"其它";
    }
}

wu::Color TargetColorForCategory(int cat) {
    switch (cat) {
        case kCatBackground:
            return g_settings.BackgroundColor();
        case kCatBorder:
            return g_settings.BorderColor();
        default:
            return g_settings.BarColor();
    }
}

winrt::hstring DescribeColor(wu::Color c) {
    WCHAR buf[32];
    wsprintf(buf, L"#%02X%02X%02X%02X", (int)c.A, (int)c.R, (int)c.G, (int)c.B);
    return buf;
}

void EnsureBrushes();  // 前置声明（定义在后面）

// 每种分类对应的自有画刷（白色字之外的颜色都从设置来）
wxm::SolidColorBrush OurBrushForCategory(int cat) {
    switch (cat) {
        case kCatBackground:
            return g_bgBrush;
        case kCatBorder:
            return g_borderBrush;
        default:
            return g_barBrush;
    }
}

// 记录被我们替换过 Value 的 Setter，卸载时换回原值
struct ReplacedSetter {
    wux::Setter setter{nullptr};
    wf::IInspectable original{nullptr};
};
[[clang::no_destroy]] std::vector<ReplacedSetter> g_replacedSetters;
int g_replaceFailLogCount = 0;

bool ReplacedSetterExists(wux::Setter const& setter) {
    PVOID tag = winrt::get_abi(setter);
    for (auto& r : g_replacedSetters) {
        if (winrt::get_abi(r.setter) == tag) return true;
    }
    return false;
}

struct BrushSlot {
    wxm::SolidColorBrush brush{nullptr};
    int category = kCatOther;
    wu::Color original{0, 0, 0, 0};
    bool failed = false;  // 画刷被冻结等，改不了
};

[[clang::no_destroy]] std::vector<BrushSlot> g_brushSlots;
[[clang::no_destroy]] std::vector<PVOID> g_recoloredGroups;  // 已被改画刷方案接管的组
[[clang::no_destroy]] std::vector<PVOID> g_processedGroups;  // 已检查过的组

bool IsGroupRecolored(wux::VisualStateGroup const& g) {
    PVOID tag = winrt::get_abi(g);
    for (PVOID p : g_recoloredGroups) {
        if (p == tag) return true;
    }
    return false;
}

bool IsGroupProcessed(wux::VisualStateGroup const& g) {
    PVOID tag = winrt::get_abi(g);
    for (PVOID p : g_processedGroups) {
        if (p == tag) return true;
    }
    return false;
}

BrushSlot* FindSlot(wxm::SolidColorBrush const& brush) {
    PVOID tag = winrt::get_abi(brush);
    for (auto& s : g_brushSlots) {
        if (winrt::get_abi(s.brush) == tag) return &s;
    }
    return nullptr;
}

// 把某个画刷槽的颜色设成当前设置对应的颜色
bool ApplySlotColor(BrushSlot& s, bool logFail) {
    if (s.failed) return false;
    wu::Color want = TargetColorForCategory(s.category);
    try {
        s.brush.Color(want);
        return true;
    } catch (winrt::hresult_error const& ex) {
        s.failed = true;
        if (logFail) {
            Wh_Log(L"[%s] 改画刷颜色失败 %08X: %s（该组改用旧方案）",
                   CatLabel(s.category), ex.code(), ex.message().c_str());
        }
        return false;
    } catch (...) {
        s.failed = true;
        return false;
    }
}

bool SameDp(wux::DependencyProperty const& a,
            wux::DependencyProperty const& b) {
    if (!a || !b) return false;
    return winrt::get_abi(a) == winrt::get_abi(b);
}

// 判断一个 Setter 改的是哪个属性，返回类别；propText 用于日志
int CategorizeSetter(wux::Setter const& setter, winrt::hstring& propText) {
    int cat = kCatOther;
    try {
        auto dp = setter.Property();
        if (dp) {
            if (SameDp(dp, wxc::Border::BackgroundProperty()) ||
                SameDp(dp, wxc::Panel::BackgroundProperty())) {
                cat = kCatBackground;
                propText = L"Background";
            } else if (SameDp(dp, wxc::Border::BorderBrushProperty())) {
                cat = kCatBorder;
                propText = L"BorderBrush";
            } else if (SameDp(dp, wxs::Shape::FillProperty())) {
                cat = kCatIndicator;
                propText = L"Fill";
            } else if (SameDp(dp, wxs::Shape::StrokeProperty())) {
                cat = kCatBorder;
                propText = L"Stroke";
            }
        }
    } catch (...) {
    }

    // 有的 Setter 用 Target="某元素.属性" 的写法：Property() 可能为空，改看路径文字
    winrt::hstring targetPathText;
    try {
        auto targetPropPath = setter.Target();
        if (targetPropPath) {
            auto propPath = targetPropPath.Path();
            if (propPath) {
                targetPathText = propPath.Path();
            }
        }
    } catch (...) {
    }
    if (cat == kCatOther && !targetPathText.empty()) {
        std::wstring_view sv(targetPathText.c_str(), targetPathText.size());
        if (sv.find(L"BorderBrush") != std::wstring_view::npos) {
            cat = kCatBorder;
            propText = targetPathText;
        } else if (sv.find(L"Background") != std::wstring_view::npos) {
            cat = kCatBackground;
            propText = targetPathText;
        } else if (sv.find(L"Fill") != std::wstring_view::npos) {
            cat = kCatIndicator;
            propText = targetPathText;
        } else if (sv.find(L"Stroke") != std::wstring_view::npos) {
            cat = kCatBorder;
            propText = targetPathText;
        } else {
            propText = targetPathText;
        }
    }
    if (propText.empty()) propText = L"(未知属性)";
    return cat;
}

// 检查一个元素的视觉状态组：
// 1) 优先把“未读状态”里 Setter 的 Value 直接换成我们自己的画刷
//    （背景 / 边框 / 横条各用各的独立画刷，边框颜色和透明度才能单独调）；
// 2) 如果 Setter 改不了（被冻结），退回改系统原画刷的颜色。
void ProcessElementVisualStates(wux::FrameworkElement const& fe) {
    try {
        // 记下界面线程调度器，改设置时用它把“更新画刷颜色”投递回界面线程
        if (!g_dispatcher) {
            try {
                g_dispatcher = fe.Dispatcher();
            } catch (...) {
            }
        }
        bool onUiThread = false;
        try {
            onUiThread = fe.Dispatcher().HasThreadAccess();
        } catch (...) {
        }
        if (!onUiThread) return;  // 创建画刷/改 Setter 都必须在界面线程

        EnsureBrushes();
        if (!g_bgBrush || !g_borderBrush || !g_barBrush) return;

        auto groups = wux::VisualStateManager::GetVisualStateGroups(fe);
        for (auto const& g : groups) {
            if (IsGroupProcessed(g)) continue;
            g_processedGroups.push_back(winrt::get_abi(g));

            bool anyAttention = false;
            bool anyRecolored = false;
            int newCount = 0;
            int replacedCount = 0;
            for (auto const& state : g.States()) {
                winrt::hstring stateName = state.Name();
                if (!NameHasAttention(stateName)) continue;
                anyAttention = true;

                for (auto const& sb : state.Setters()) {
                    auto setter = sb.try_as<wux::Setter>();
                    if (!setter) continue;
                    wf::IInspectable val{nullptr};
                    try {
                        val = setter.Value();
                    } catch (...) {
                    }
                    if (!val) continue;
                    auto scb = val.try_as<wxm::SolidColorBrush>();
                    if (!scb) {
                        // 不是纯色画刷（比如 CornerRadius、Visibility 之类），跳过
                        continue;
                    }
                    winrt::hstring propText;
                    int cat = CategorizeSetter(setter, propText);

                    wxm::SolidColorBrush our = OurBrushForCategory(cat);
                    if (our && winrt::get_abi(scb) == winrt::get_abi(our)) {
                        // 已经换成我们的画刷了
                        anyRecolored = true;
                        continue;
                    }

                    // 优先方案：把 Setter 的 Value 换成我们自己的画刷
                    if (our && !ReplacedSetterExists(setter)) {
                        try {
                            wf::IInspectable ourInspectable{our};
                            setter.Value(ourInspectable);
                            g_replacedSetters.push_back({setter, val});
                            ++replacedCount;
                            anyRecolored = true;
                            Wh_Log(L"已替换未读状态画刷: 状态=%s 属性=%s 分类=%s（原=%s）",
                                   stateName.c_str(), propText.c_str(),
                                   CatLabel(cat),
                                   DescribeColor(scb.Color()).c_str());
                            continue;
                        } catch (winrt::hresult_error const& ex) {
                            if (g_replaceFailLogCount < 10) {
                                ++g_replaceFailLogCount;
                                Wh_Log(L"Setter 改不了 Value(%08X)，改用改原画刷颜色: "
                                       L"状态=%s 属性=%s 分类=%s",
                                       ex.code(), stateName.c_str(),
                                       propText.c_str(), CatLabel(cat));
                            }
                        } catch (...) {
                            if (g_replaceFailLogCount < 10) {
                                ++g_replaceFailLogCount;
                                Wh_Log(L"Setter 改不了 Value，改用改原画刷颜色: "
                                       L"状态=%s 属性=%s",
                                       stateName.c_str(), propText.c_str());
                            }
                        }
                    }

                    // 兜底方案：改系统原画刷的颜色
                    BrushSlot* slot = FindSlot(scb);
                    if (!slot) {
                        BrushSlot s;
                        s.brush = scb;
                        s.category = cat;
                        try {
                            s.original = scb.Color();
                        } catch (...) {
                        }
                        g_brushSlots.push_back(s);
                        slot = &g_brushSlots.back();
                        ++newCount;
                        Wh_Log(L"找到未读状态画刷: 状态=%s 属性=%s 分类=%s 原色=%s",
                               stateName.c_str(), propText.c_str(),
                               CatLabel(cat),
                               DescribeColor(slot->original).c_str());
                    } else if (slot->category != cat) {
                        Wh_Log(L"注意: 同一支系统画刷同时用于%s和%s（改原画刷颜色时无法分别设色）",
                               CatLabel(slot->category), CatLabel(cat));
                    }
                    if (ApplySlotColor(*slot, true)) {
                        anyRecolored = true;
                    }
                }
            }

            if (anyAttention) {
                if (anyRecolored) {
                    g_recoloredGroups.push_back(winrt::get_abi(g));
                    if (newCount > 0 || replacedCount > 0) {
                        Wh_Log(L"视觉状态组 %s 已接管（替换 Setter 画刷 %d 个，改原画刷 %d 个）",
                               g.Name().c_str(), replacedCount, newCount);
                    }
                } else if (newCount == 0) {
                    // 组里有名字带 RequestingAttention 的状态但不含纯色画刷
                    // （例如只改间距/圆角的 MarginStates），无需处理
                } else {
                    Wh_Log(L"视觉状态组 %s 的画刷全部改色失败（可能被冻结）",
                           g.Name().c_str());
                }
            }
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"ProcessElementVisualStates 失败 %08X: %s", ex.code(),
               ex.message().c_str());
    } catch (...) {
    }
}

// 被接管的目标种类
enum : int {
    kKindBackground = 0,   // Border#BackgroundElement.Background（半透明）
    kKindBorderBrush = 1,  // Border#BackgroundElement.BorderBrush（不透明，原来那圈红框）
    kKindIndicator = 2,    // Rectangle#RunningIndicator.Fill（不透明）
};

PCWSTR KindLabel(int kind) {
    switch (kind) {
        case kKindBackground:
            return L"背景";
        case kKindBorderBrush:
            return L"边框";
        default:
            return L"横条";
    }
}

// 每个“被接管的元素属性”一条记录：element 的 dp 属性在 group 进入注意状态时改色
struct Target {
    wux::DependencyObject element{nullptr};
    wux::DependencyProperty dp{nullptr};
    wux::VisualStateGroup group{nullptr};
    int kind = kKindBackground;
    int64_t propToken = 0;
    winrt::event_token stateToken{};
    bool stateTokenValid = false;
    bool initialSyncDone = false;   // 登记后的第一次状态同步是否已经做过
    bool localAppliedByUs = false;  // 当前本地值是不是我们主动写进去的兜底色
    winrt::hstring lastLoggedState;
};

// 只在界面线程里访问；用 no_destroy 防止 DLL 卸载时的静态析构碰到已失效的 XAML 对象
[[clang::no_destroy]] std::vector<std::unique_ptr<Target>> g_targets;
bool g_applying = false;  // 我们自己正在写属性时，忽略由此触发的回调

// 在界面线程里确保画刷存在且颜色最新。
// 注意：只更新 Color，不重建对象——因为状态 Setter 里引用的是画刷对象本身，
// 换新对象 Setter 就指向旧对象了，改设置就不会生效。
void EnsureBrushes() {
    try {
        if (!g_bgBrush) {
            g_bgBrush = wxm::SolidColorBrush(g_settings.BackgroundColor());
        } else {
            g_bgBrush.Color(g_settings.BackgroundColor());
        }
        if (!g_borderBrush) {
            g_borderBrush = wxm::SolidColorBrush(g_settings.BorderColor());
        } else {
            g_borderBrush.Color(g_settings.BorderColor());
        }
        if (!g_barBrush) {
            g_barBrush = wxm::SolidColorBrush(g_settings.BarColor());
        } else {
            g_barBrush.Color(g_settings.BarColor());
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"EnsureBrushes 失败 %08X: %s", ex.code(), ex.message().c_str());
    } catch (...) {
    }
    g_brushDirty = false;
}

bool GroupHasAttentionStates(wux::VisualStateGroup const& group,
                             bool isBackground) {
    try {
        for (auto const& state : group.States()) {
            winrt::hstring name = state.Name();
            if (isBackground) {
                if (NameHasAttention(name)) return true;
            } else {
                if (name == L"RequestingAttentionRunningIndicator") return true;
            }
        }
    } catch (...) {
    }
    return false;
}

bool IsAttentionState(Target const* t) {
    try {
        auto state = t->group.CurrentState();
        if (!state) return false;
        winrt::hstring name = state.Name();
        if (t->kind == kKindIndicator) {
            return name == L"RequestingAttentionRunningIndicator";
        }
        return NameHasAttention(name);
    } catch (...) {
        return false;
    }
}

wxm::SolidColorBrush BrushFor(Target const* t) {
    if (t->kind == kKindBackground) return g_bgBrush;
    if (t->kind == kKindBorderBrush) return g_borderBrush;
    return g_barBrush;
}

// 把属性值简述成可读文字（日志用）
winrt::hstring DescribeValue(wf::IInspectable const& v) {
    if (!v) return L"null";
    try {
        if (auto scb = v.try_as<wxm::SolidColorBrush>()) {
            auto c = scb.Color();
            WCHAR buf[72];
            wsprintf(buf, L"SolidColorBrush #%02X%02X%02X%02X", (int)c.A,
                     (int)c.R, (int)c.G, (int)c.B);
            return buf;
        }
        return winrt::get_class_name(v);
    } catch (...) {
        return L"?";
    }
}

// 注意：这里看的是“本地值”（ReadLocalValue），不是当前生效值（GetValue）。
// 只有本地值是我们的画刷时才算“我们写的还在”。如果只看生效值，会出现：
// 系统状态值暂时盖住蓝色 → 我们误判成“已还原”没去清 → 系统一换状态，
// 我们留在本地值里的蓝色又冒出来（最小化后一直蓝就是这个原因）。
bool IsOurBrushOn(Target const* t) {
    wxm::SolidColorBrush brush = BrushFor(t);
    if (!brush) return false;
    try {
        auto cur = t->element.ReadLocalValue(t->dp);
        return cur && winrt::get_abi(cur) == winrt::get_abi(brush);
    } catch (...) {
        return false;
    }
}

void ApplyTarget(Target* t) {
    wxm::SolidColorBrush brush = BrushFor(t);
    if (!brush) return;
    if (IsOurBrushOn(t)) {
        t->localAppliedByUs = true;
        return;  // 本地值已经是我们的颜色，不重复写
    }
    Wh_Log(L"[%s] 写入自定义颜色", KindLabel(t->kind));
    bool ok = false;
    g_applying = true;
    try {
        t->element.SetValue(t->dp, brush);
        ok = true;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"SetValue 失败 %08X: %s", ex.code(), ex.message().c_str());
    } catch (...) {
    }
    g_applying = false;
    if (ok) t->localAppliedByUs = true;
}

// 离开注意状态时，只要本地值还是我们写的画刷就清掉，让系统恢复原样
void ClearTarget(Target* t) {
    if (!IsOurBrushOn(t)) {
        t->localAppliedByUs = false;
        return;
    }
    Wh_Log(L"[%s] 清除自定义颜色，恢复系统原样", KindLabel(t->kind));
    g_applying = true;
    try {
        t->element.ClearValue(t->dp);
        t->localAppliedByUs = false;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"ClearValue 失败 %08X: %s", ex.code(), ex.message().c_str());
    } catch (...) {
    }
    g_applying = false;
}

// 让某个元素当前的颜色与它所在的状态组保持一致
void SyncTarget(Target* t, bool logStateChange) {
    if (g_applying) return;
    try {
        bool attention = IsAttentionState(t);
        if (logStateChange) {
            winrt::hstring stateName;
            if (auto state = t->group.CurrentState()) {
                stateName = state.Name();
            }
            if (stateName != t->lastLoggedState) {
                t->lastLoggedState = stateName;
                winrt::hstring localDesc;
                try {
                    localDesc = DescribeValue(t->element.ReadLocalValue(t->dp));
                } catch (...) {
                    localDesc = L"?";
                }
                Wh_Log(L"[%s] 状态 → %s（%s；本地值=%s）", KindLabel(t->kind),
                       stateName.empty() ? L"(无)" : stateName.c_str(),
                       attention ? L"未读中" : L"非未读", localDesc.c_str());
            }
        }
        if (attention) {
            // 底部横条平时不要再往元素上写本地值：未读颜色已经由替换后的
            // VisualState Setter 负责；本地值优先级比状态 Setter 高，长期留在
            // 元素上会导致退出未读后横条颜色清不掉（高亮完横条残留）。
            // 只有“登记时就已经在未读状态”这种情况，因为改 Setter.Value 不会
            // 重新应用当前状态，才需要补写一次本地值作为兜底。
            if (t->kind == kKindIndicator) {
                if (!t->initialSyncDone) {
                    ApplyTarget(t);
                }
            } else {
                ApplyTarget(t);
            }
        } else {
            ClearTarget(t);
        }
        t->initialSyncDone = true;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"SyncTarget 失败 %08X: %s", ex.code(), ex.message().c_str());
    } catch (...) {
    }
}

void RegisterTarget(wux::FrameworkElement const& element,
                    wux::DependencyProperty const& dp,
                    wux::VisualStateGroup const& group,
                    int kind) {
    wux::DependencyObject dobj = element.try_as<wux::DependencyObject>();
    if (!dobj) return;

    PVOID tag = winrt::get_abi(dobj);
    PVOID dpTag = winrt::get_abi(dp);
    for (auto& t : g_targets) {
        if (winrt::get_abi(t->element) == tag && winrt::get_abi(t->dp) == dpTag) {
            return;  // 这个元素属性已经接管过
        }
    }

    // 安全闸：所有 XAML 操作（包括创建画刷）都必须在界面线程里做。
    // 不在界面线程就什么都不碰，避免跨线程操作让 explorer 崩溃。
    bool onUiThread = false;
    try {
        onUiThread = dobj.Dispatcher().HasThreadAccess();
    } catch (...) {
    }
    if (!onUiThread) {
        static bool logged = false;
        if (!logged) {
            logged = true;
            Wh_Log(L"当前不在界面线程，跳过（不会改任何颜色）");
        }
        return;
    }

    EnsureBrushes();
    if (!g_bgBrush || !g_barBrush) return;

    auto t = std::make_unique<Target>();
    t->element = dobj;
    t->dp = dp;
    t->group = group;
    t->kind = kind;
    Target* raw = t.get();

    // 属性被系统刷回时，由回调把自定义颜色重新写回去
    try {
        t->propToken = dobj.RegisterPropertyChangedCallback(
            dp, [raw](wux::DependencyObject const&,
                      wux::DependencyProperty const&) {
                SyncTarget(raw, false);
            });
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"注册属性监听失败 %08X: %s", ex.code(), ex.message().c_str());
        return;
    }

    // 状态切换时同步一次（进入未读 → 写蓝色；离开未读 → 还原）
    try {
        t->stateToken = group.CurrentStateChanged(
            [raw](wf::IInspectable const&,
                  wux::VisualStateChangedEventArgs const&) {
                SyncTarget(raw, true);
            });
        t->stateTokenValid = true;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"注册状态监听失败 %08X: %s", ex.code(), ex.message().c_str());
    }

    // 记下界面线程调度器，供改设置时用
    try {
        if (!g_dispatcher) {
            g_dispatcher = dobj.Dispatcher();
        }
    } catch (...) {
    }

    g_targets.push_back(std::move(t));
    Wh_Log(L"已接管 %s（%s）", element.Name().c_str(), KindLabel(kind));
    SyncTarget(raw, true);
}

// 在整棵子树里按名字找后代元素（限制深度，避免跑太远）
wux::FrameworkElement FindDescendant(wux::DependencyObject const& root,
                                     PCWSTR name,
                                     int maxDepth) {
    std::vector<wux::DependencyObject> cur;
    cur.push_back(root);
    for (int d = 0; d < maxDepth && !cur.empty(); ++d) {
        std::vector<wux::DependencyObject> next;
        for (auto& node : cur) {
            int count = 0;
            try {
                count = wxm::VisualTreeHelper::GetChildrenCount(node);
            } catch (...) {
                count = 0;
            }
            for (int i = 0; i < count; ++i) {
                wux::DependencyObject child{nullptr};
                try {
                    child = wxm::VisualTreeHelper::GetChild(node, i);
                } catch (...) {
                }
                if (!child) continue;
                if (auto fe = child.try_as<wux::FrameworkElement>()) {
                    if (fe.Name() == name) return fe;
                }
                next.push_back(child);
            }
        }
        cur = std::move(next);
    }
    return nullptr;
}

// 从元素往上找最近一个带指定名字、且含请求注意状态的视觉状态组
wux::VisualStateGroup FindAncestorGroup(wux::DependencyObject start,
                                         PCWSTR groupName,
                                         bool isBackground) {
    wux::DependencyObject cur = start;
    for (int depth = 0; depth < 40 && cur; ++depth) {
        if (auto fe = cur.try_as<wux::FrameworkElement>()) {
            try {
                auto groups = wux::VisualStateManager::GetVisualStateGroups(fe);
                for (auto const& g : groups) {
                    if (g.Name() == groupName &&
                        GroupHasAttentionStates(g, isBackground)) {
                        return g;
                    }
                }
            } catch (...) {
            }
        }
        try {
            cur = wxm::VisualTreeHelper::GetParent(cur);
        } catch (...) {
            break;
        }
    }
    return nullptr;
}

// 把 BackgroundElement 的“背景”和“边框”两个属性都接管（边框就是原来那圈红框）
void RegisterBackgroundElement(wux::FrameworkElement const& fe,
                               wux::VisualStateGroup const& group) {
    auto border = fe.try_as<wxc::Border>();
    if (!border) {
        Wh_Log(L"BackgroundElement 的类型不是 Border: %s",
               winrt::get_class_name(fe).c_str());
        return;
    }
    static bool loggedDetail = false;
    if (!loggedDetail) {
        loggedDetail = true;
        try {
            auto th = border.BorderThickness();
            winrt::hstring brushDesc = DescribeValue(border.BorderBrush());
            Wh_Log(L"BackgroundElement 现状: BorderThickness=%d,%d,%d,%d "
                   L"BorderBrush=%s",
                   (int)th.Left, (int)th.Top, (int)th.Right, (int)th.Bottom,
                   brushDesc.c_str());
        } catch (...) {
        }
    }
    RegisterTarget(fe, wxc::Border::BackgroundProperty(), group,
                   kKindBackground);
    RegisterTarget(fe, wxc::Border::BorderBrushProperty(), group,
                   kKindBorderBrush);
}

void RegisterRunningIndicator(wux::FrameworkElement const& fe,
                              wux::VisualStateGroup const& group) {
    if (!fe.try_as<wxs::Rectangle>()) {
        Wh_Log(L"RunningIndicator 的类型不是 Rectangle: %s",
               winrt::get_class_name(fe).c_str());
        return;
    }
    RegisterTarget(fe, wxs::Shape::FillProperty(), group, kKindIndicator);
}

// 注意：这里只给底部横条做“本地值兜底”，不要给 BackgroundElement 注册兜底。
// 背景/边框继续只靠替换 Setter.Value：如果在父元素的 CommonStates 组被替换前
// 先给 BackgroundElement 注册了本地值，最小化/取消未读时本地值可能没清干净，
// 就会重新出现“应用最小化后整块高亮残留成蓝色”的 BUG。
void TryRegisterByName(wux::FrameworkElement const& fe) {
    if (fe.Name() != L"RunningIndicator") return;
    if (auto group = FindAncestorGroup(fe, L"RunningIndicatorStates", false)) {
        RegisterRunningIndicator(fe, group);
    }
}

// 如果这个元素自己带着 RunningIndicatorStates 组，就在子树里找横条子元素
void TryRegisterFromHost(wux::FrameworkElement const& fe) {
    try {
        auto groups = wux::VisualStateManager::GetVisualStateGroups(fe);
        for (auto const& g : groups) {
            if (g.Name() == L"RunningIndicatorStates" &&
                GroupHasAttentionStates(g, false)) {
                // 横条除替换 Setter.Value 外，再直接接管 Rectangle#RunningIndicator.Fill。
                // 如果按钮在替换 Setter 之前就已经进入未读状态，系统不会重新读取
                // Setter.Value，只靠替换 Setter 横条会继续显示原厂粉红色；这里在
                // 当前状态是未读时直接把横条写成自定义颜色，离开状态时再清掉本地值。
                if (auto child = FindDescendant(fe, L"RunningIndicator", 12)) {
                    RegisterRunningIndicator(child, g);
                }
            }
        }
    } catch (...) {
    }
}

void HandleElementAdded(wux::FrameworkElement const& fe) {
    // 背景、边框走“替换 Setter.Value 画刷”方案（离开未读状态由系统自己换回，不残留）。
    ProcessElementVisualStates(fe);
    // 只对底部横条加一层本地值兜底：如果进入未读状态早于 Setter 替换，当前状态
    // 不会重读 Setter.Value，需要直接接管 Rectangle#RunningIndicator.Fill 的本地值。
    TryRegisterByName(fe);
    TryRegisterFromHost(fe);
}

// 设置改动后（在界面线程执行）：更新所有已登记画刷的颜色，并刷新旧方案的兜底目标
void RefreshAllTargets() {
    try {
        for (auto& s : g_brushSlots) {
            ApplySlotColor(s, false);
        }
        EnsureBrushes();
        for (auto& t : g_targets) {
            SyncTarget(t.get(), false);
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"RefreshAllTargets 失败 %08X: %s", ex.code(),
               ex.message().c_str());
    } catch (...) {
    }
}

// 卸载时（在界面线程执行）：把系统画刷颜色还原、撤掉所有监听并把旧方案写的颜色清掉
void UninitOnUiThread() {
    // 把我们替换过的 Setter 换回系统原来的画刷
    for (auto& r : g_replacedSetters) {
        try {
            if (r.setter && r.original) {
                r.setter.Value(r.original);
            }
        } catch (...) {
        }
    }
    g_replacedSetters.clear();

    for (auto& s : g_brushSlots) {
        try {
            if (s.brush) {
                s.brush.Color(s.original);
            }
        } catch (...) {
        }
    }
    g_brushSlots.clear();
    g_recoloredGroups.clear();
    g_processedGroups.clear();

    for (auto& t : g_targets) {
        try {
            if (t->stateTokenValid) {
                t->group.CurrentStateChanged(t->stateToken);
            }
        } catch (...) {
        }
        try {
            t->element.UnregisterPropertyChangedCallback(t->dp, t->propToken);
        } catch (...) {
        }
        try {
            if (IsOurBrushOn(t.get())) {
                t->element.ClearValue(t->dp);
            }
        } catch (...) {
        }
    }
    g_targets.clear();
}

// ---------------------------------------------------------------------------
// 可视化树监听
// ---------------------------------------------------------------------------
[[clang::no_destroy]] winrt::com_ptr<struct VisualTreeWatcher> g_watcher;
SRWLOCK g_watcherLock = SRWLOCK_INIT;

winrt::com_ptr<VisualTreeWatcher> ExchangeWatcher(
    winrt::com_ptr<VisualTreeWatcher> watcher) {
    AcquireSRWLockExclusive(&g_watcherLock);
    std::swap(g_watcher, watcher);
    ReleaseSRWLockExclusive(&g_watcherLock);
    return watcher;
}

struct VisualTreeWatcher
    : winrt::implements<VisualTreeWatcher, IVisualTreeServiceCallback2,
                        winrt::non_agile> {
    explicit VisualTreeWatcher(winrt::com_ptr<IUnknown> site)
        : m_diagnostics(site.as<IXamlDiagnostics>()) {
        // 照官方做法：在新线程上 Advise，避免在 UI 线程调用时卡住
        HANDLE thread = CreateThread(
            nullptr, 0,
            [](LPVOID param) -> DWORD {
                auto self = reinterpret_cast<VisualTreeWatcher*>(param);
                auto service = self->m_diagnostics.as<IVisualTreeService3>();
                HRESULT hr = service->AdviseVisualTreeChange(self);
                if (FAILED(hr)) {
                    Wh_Log(L"AdviseVisualTreeChange failed: %08X", hr);
                }
                self->Release();
                return 0;
            },
            this, 0, nullptr);
        if (thread) {
            AddRef();
            CloseHandle(thread);
        }
    }

    void Unadvise() {
        if (m_diagnostics) {
            m_diagnostics.as<IVisualTreeService3>()->UnadviseVisualTreeChange(
                this);
        }
    }

    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(
        ParentChildRelation, VisualElement element,
        VisualMutationType mutationType) override try {
        if (mutationType != Add) {
            return S_OK;
        }

        wf::IInspectable inspectable;
        HRESULT hr = m_diagnostics->GetIInspectableFromHandle(
            element.Handle,
            reinterpret_cast<::IInspectable**>(winrt::put_abi(inspectable)));
        if (FAILED(hr)) {
            return S_OK;
        }

        if (auto fe = inspectable.try_as<wux::FrameworkElement>()) {
            try {
                HandleElementAdded(fe);
            } catch (winrt::hresult_error const& ex) {
                Wh_Log(L"HandleElementAdded 失败 %08X: %s", ex.code(),
                       ex.message().c_str());
            } catch (...) {
            }
        }
        return S_OK;
    } catch (...) {
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle,
                                                   VisualElementState,
                                                   LPCWSTR) noexcept override {
        return S_OK;
    }

private:
    winrt::com_ptr<IXamlDiagnostics> m_diagnostics;
};

// ---------------------------------------------------------------------------
// TAP（XAML 分析提供方）注册
// ---------------------------------------------------------------------------
// {C85D8CC7-5463-40E8-A432-F5916B6427E5}
static constexpr CLSID CLSID_WindhawkTAP = {
    0xc85d8cc7, 0x5463, 0x40e8,
    {0xa4, 0x32, 0xf5, 0x91, 0x6b, 0x64, 0x27, 0xe5}};

class WindhawkTAP
    : public winrt::implements<WindhawkTAP, IObjectWithSite,
                               winrt::non_agile> {
public:
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* pUnkSite) override {
        if (auto previous = ExchangeWatcher(nullptr)) {
            previous->Unadvise();
        }
        m_site.copy_from(pUnkSite);
        if (m_site) {
            FreeLibrary(GetCurrentModuleHandle());
            ExchangeWatcher(winrt::make_self<VisualTreeWatcher>(m_site));
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetSite(REFIID riid, void** ppvSite) noexcept override {
        return m_site.as(riid, ppvSite);
    }

private:
    winrt::com_ptr<IUnknown> m_site;
};

template <class T>
struct SimpleFactory
    : winrt::implements<SimpleFactory<T>, IClassFactory, winrt::non_agile> {
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* pUnkOuter, REFIID riid,
                                            void** ppvObject) override {
        if (pUnkOuter) {
            return CLASS_E_NOAGGREGATION;
        }
        *ppvObject = nullptr;
        return winrt::make<T>().as(riid, ppvObject);
    }
    HRESULT STDMETHODCALLTYPE LockServer(BOOL) noexcept override {
        return S_OK;
    }
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"

__declspec(dllexport)
_Use_decl_annotations_ STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid,
                                                LPVOID* ppv) try {
    if (rclsid == CLSID_WindhawkTAP) {
        return winrt::make<SimpleFactory<WindhawkTAP>>().as(riid, ppv);
    }
    return CLASS_E_CLASSNOTAVAILABLE;
} catch (...) {
    return winrt::to_hresult();
}

__declspec(dllexport)
_Use_decl_annotations_ STDAPI DllCanUnloadNow() {
    return winrt::get_module_lock() ? S_FALSE : S_OK;
}

#pragma clang diagnostic pop

// ---------------------------------------------------------------------------
// 把 TAP 注入到任务栏所在的 XAML 实例
// ---------------------------------------------------------------------------
using PFN_INITIALIZE_XAML_DIAGNOSTICS_EX = decltype(&InitializeXamlDiagnosticsEx);

HRESULT InjectWindhawkTAP() noexcept {
    HMODULE module = GetCurrentModuleHandle();
    if (!module) {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    WCHAR location[MAX_PATH];
    if (GetModuleFileName(module, location, ARRAYSIZE(location)) == 0) {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    const HMODULE wux(LoadLibraryEx(L"Windows.UI.Xaml.dll", nullptr,
                                     LOAD_LIBRARY_SEARCH_SYSTEM32));
    if (!wux) {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    const auto ixde = reinterpret_cast<PFN_INITIALIZE_XAML_DIAGNOSTICS_EX>(
        GetProcAddress(wux, "InitializeXamlDiagnosticsEx"));
    if (!ixde) {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    HRESULT hr = S_OK;
    for (int i = 0; i < 10000; ++i) {
        WCHAR connectionName[256];
        wsprintf(connectionName, L"VisualDiagConnection%d", i + 1);
        hr = ixde(connectionName, GetCurrentProcessId(), L"", location,
                  CLSID_WindhawkTAP, nullptr);
        if (hr != HRESULT_FROM_WIN32(ERROR_NOT_FOUND)) {
            break;
        }
    }
    return hr;
}

// ---------------------------------------------------------------------------
// 与 Windows 11 Taskbar Styler 共存（v0.7）
// ---------------------------------------------------------------------------
// Windows 的 XAML 诊断（TAP）同一时间只允许一个使用方。Taskbar Styler 启用时，
// 它会自己占用任务栏线程的 XAML 诊断，并且它的 hook 会拦截其他模组的
// InitializeXamlDiagnosticsEx 调用并弹窗询问。
// 做法：检测到 Styler 已加载时，不调用 InitializeXamlDiagnosticsEx，而是找到
// Styler 的 VisualTreeWatcher::OnVisualTreeChange 回调并挂一个 hook，在它处理
// 完同一个元素之后，我们也处理一遍。这样任务栏线程上始终只有 Styler 一个
// XAML 诊断使用方：Styler 正常工作，我们也不会触发它的弹窗。
// ---------------------------------------------------------------------------

enum class TapMode {
    Unknown,        // 还没决定
    OwnTap,         // 没有 Taskbar Styler：沿用旧方案，自己注入 TAP
    StylerBridge,   // 有 Taskbar Styler：挂接它的回调，不自己注入 TAP
    StylerDisabled, // 有 Taskbar Styler，但没找到/挂不上它的回调：保持不动，避免弹窗
};

TapMode g_tapMode = TapMode::Unknown;
SRWLOCK g_tapModeLock = SRWLOCK_INIT;
HMODULE g_stylerModule = nullptr;
std::atomic<bool> g_needRootBackfill{false};
std::atomic<int> g_backfillResultCount{0};
void* AcquireStylerWatcher(HMODULE styler);
void ReleaseComObject(void* obj);
IXamlDiagnostics* GetStylerDiagnostics(void* watcher);
void ProcessFrameworkElementTree(wux::FrameworkElement const& root);

// Styler 1.11.2 的 VisualTreeWatcher::OnVisualTreeChange 函数地址（RVA）。
// 用函数开头的固定指令序列校验；如果以后 Styler 更新导致 RVA 变了，
// 会退回到扫描 .text 查找同样的开头指令序列。
constexpr DWORD kStylerOnVtcKnownRva = 0x3C50;
const BYTE kStylerOnVtcSignature[] = {
    0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x55, 0x53,  // push r15,r14,rsi,rdi,rbp,rbx
    0x48, 0x83, 0xEC, 0x68,                          // sub rsp, 68h
    0x44, 0x89, 0xCB,                                // mov ebx, r9d (mutationType)
    0x4C, 0x89, 0xC6,                                // mov rsi, r8  (VisualElement)
    0x48, 0x89, 0xD7,                                // mov rdi, rdx (ParentChildRelation)
    0x49, 0x89, 0xCE,                                // mov r14, rcx (this)
};

// Styler 1.11.2 的 VisualTreeWatcher 对象里 m_XamlDiagnostics 的偏移。
// 源码里 m_XamlDiagnostics 是第一个成员；反汇编 Styler DLL 确认在 this+0x18。
constexpr size_t kStylerDiagnosticsOffset = 0x18;

// 在 explorer.exe 里找到已加载的 Windows 11 Taskbar Styler 模组 DLL
HMODULE FindTaskbarStylerModule() {
    static constexpr WCHAR kPrefix[] = L"windows-11-taskbar-styler_";
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE,
                                           GetCurrentProcessId());
    if (snap == INVALID_HANDLE_VALUE) {
        return nullptr;
    }
    MODULEENTRY32W me{};
    me.dwSize = sizeof(me);
    HMODULE found = nullptr;
    if (Module32FirstW(snap, &me)) {
        do {
            if (_wcsnicmp(me.szModule, kPrefix,
                          ARRAYSIZE(kPrefix) - 1) == 0) {
                found = me.hModule;
                break;
            }
        } while (Module32NextW(snap, &me));
    }
    CloseHandle(snap);
    return found;
}

// 找到 Styler DLL 的 .text 节
static bool GetTextSection(HMODULE mod, BYTE** textStart, SIZE_T* textSize) {
    if (!mod) return false;
    auto* base = reinterpret_cast<BYTE*>(mod);
    auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return false;
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return false;
    auto* sec = IMAGE_FIRST_SECTION(nt);
    for (WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++sec) {
        if (memcmp(sec->Name, ".text", 5) == 0) {
            *textStart = base + sec->VirtualAddress;
            *textSize = sec->Misc.VirtualSize;
            return true;
        }
    }
    return false;
}

// 在 Styler 模组里找 VisualTreeWatcher::OnVisualTreeChange 的地址
void* FindStylerOnVisualTreeChange(HMODULE mod) {
    // 优先用 Styler DLL 的导出符号（带版本后缀的 C++ 名字），这样 Styler 重新
    // 编译导致函数地址变化时也能找到；找不到再退回已知 RVA 和 .text 特征码扫描。
    if (void* exported = (void*)GetProcAddress(
            mod,
            "_ZN17VisualTreeWatcher18OnVisualTreeChangeE19ParentChildRelation"
            "13VisualElement18VisualMutationType")) {
        return exported;
    }

    BYTE* text = nullptr;
    SIZE_T textSize = 0;
    if (!GetTextSection(mod, &text, &textSize)) return nullptr;

    // 先试已知版本 1.11.2 的地址
    if (kStylerOnVtcKnownRva + sizeof(kStylerOnVtcSignature) <= textSize &&
        memcmp(text + kStylerOnVtcKnownRva, kStylerOnVtcSignature,
               sizeof(kStylerOnVtcSignature)) == 0) {
        return text + kStylerOnVtcKnownRva;
    }

    // 版本更新后：在整个 .text 里找同样的函数开头指令序列
    const SIZE_T sigLen = sizeof(kStylerOnVtcSignature);
    for (SIZE_T off = 0; off + sigLen <= textSize; ++off) {
        if (text[off] == kStylerOnVtcSignature[0] &&
            memcmp(text + off, kStylerOnVtcSignature, sigLen) == 0) {
            return text + off;
        }
    }
    return nullptr;
}

using StylerOnVisualTreeChange_t = HRESULT(STDMETHODCALLTYPE*)(
    void* self, ParentChildRelation relation, VisualElement element,
    VisualMutationType mutationType);
StylerOnVisualTreeChange_t g_stylerOnVTCOriginal = nullptr;

// 挂在 Styler 的 OnVisualTreeChange 上：先让 Styler 自己处理完，再取出同一个
// 元素执行我们的改色逻辑（用 Styler 已经持有的 IXamlDiagnostics 把 handle 换成元素）
HRESULT STDMETHODCALLTYPE StylerOnVisualTreeChange_Hook(
    void* self, ParentChildRelation relation, VisualElement element,
    VisualMutationType mutationType) {
    HRESULT hr = S_OK;
    if (g_stylerOnVTCOriginal) {
        hr = g_stylerOnVTCOriginal(self, relation, element, mutationType);
    }

    if (mutationType != Add || !self) {
        return hr;
    }

    try {
        IXamlDiagnostics* diag = *reinterpret_cast<IXamlDiagnostics**>(
            reinterpret_cast<BYTE*>(self) + kStylerDiagnosticsOffset);
        if (!diag) return hr;

        wf::IInspectable inspectable;
        HRESULT getHr = diag->GetIInspectableFromHandle(
            element.Handle,
            reinterpret_cast<::IInspectable**>(winrt::put_abi(inspectable)));
        if (FAILED(getHr) || !inspectable) return hr;

        if (auto fe = inspectable.try_as<wux::FrameworkElement>()) {
            try {
                HandleElementAdded(fe);
            } catch (winrt::hresult_error const& ex) {
                Wh_Log(L"伴生模式处理元素失败 %08X: %s", ex.code(),
                       ex.message().c_str());
            } catch (...) {
            }

            // 如果热重载时的现有元素补扫没能拿到元素，就等下一次界面元素
            // 回调出现时，从这个新元素向上找到任务栏根元素，再整棵树补扫一遍。
            if (g_needRootBackfill.exchange(false)) {
                try {
                    InstanceHandle seed = element.Handle;
                    wuc::CoreDispatcher dispatcher = fe.Dispatcher();
                    if (dispatcher) {
                        dispatcher.TryRunAsync(
                            wuc::CoreDispatcherPriority::Normal, [seed]() {
                                void* watcherObj =
                                    AcquireStylerWatcher(g_stylerModule);
                                if (!watcherObj) return;
                                IXamlDiagnostics* diag2 =
                                    GetStylerDiagnostics(watcherObj);
                                if (diag2) {
                                    try {
                                        wf::IInspectable seedObj{nullptr};
                                        if (SUCCEEDED(
                                                diag2->GetIInspectableFromHandle(
                                                    seed,
                                                    reinterpret_cast<
                                                        ::IInspectable**>(
                                                        winrt::put_abi(
                                                            seedObj)))) &&
                                            seedObj) {
                                            if (auto seedFe =
                                                    seedObj.try_as<
                                                        wux::FrameworkElement>()) {
                                                wux::DependencyObject cur =
                                                    seedFe;
                                                for (int i = 0; i < 64;
                                                     ++i) {
                                                    wux::DependencyObject
                                                        parent{nullptr};
                                                    try {
                                                        parent =
                                                            wxm::VisualTreeHelper::
                                                                GetParent(cur);
                                                    } catch (...) {
                                                    }
                                                    if (!parent) break;
                                                    cur = parent;
                                                }
                                                if (auto root = cur.try_as<
                                                        wux::FrameworkElement>()) {
                                                    Wh_Log(L"伴生模式补扫："
                                                           L"从新元素向上找到"
                                                           L"根元素，开始整树"
                                                           L"补扫");
                                                    ProcessFrameworkElementTree(
                                                        root);
                                                }
                                            }
                                        }
                                    } catch (...) {
                                    }
                                    diag2->Release();
                                }
                                ReleaseComObject(watcherObj);
                            });
                    }
                } catch (...) {
                }
            }
        }
    } catch (...) {
    }

    return hr;
}

// 检测并决定模式：有 Taskbar Styler 就挂它的回调，没有才自己注入 TAP
TapMode DecideTapMode() {
    AcquireSRWLockExclusive(&g_tapModeLock);
    if (g_tapMode == TapMode::Unknown) {
        HMODULE styler = FindTaskbarStylerModule();
        if (!styler) {
            g_tapMode = TapMode::OwnTap;
            Wh_Log(L"未检测到 Windows 11 Taskbar Styler，使用自注入 TAP 模式");
        } else {
            g_tapMode = TapMode::StylerDisabled;  // 先按失败保护，成功再改
            void* fn = FindStylerOnVisualTreeChange(styler);
            if (!fn) {
                Wh_Log(L"检测到 Taskbar Styler，但没找到它的回调函数（版本可能变了），"
                       L"为避免弹窗不自己注入 TAP");
            } else if (Wh_SetFunctionHook(
                           fn, (void*)StylerOnVisualTreeChange_Hook,
                           (void**)&g_stylerOnVTCOriginal) &&
                       Wh_ApplyHookOperations()) {
                g_stylerModule = styler;
                g_tapMode = TapMode::StylerBridge;
                Wh_Log(L"检测到 Windows 11 Taskbar Styler：已切换为伴生模式，"
                       L"共享它的 XAML 回调，不再自己注入 TAP");
            } else {
                Wh_Log(L"挂接 Taskbar Styler 回调失败，为避免弹窗不自己注入 TAP");
            }
        }
    }
    TapMode mode = g_tapMode;
    ReleaseSRWLockExclusive(&g_tapModeLock);
    return mode;
}

// ---------------------------------------------------------------------------
// 找到任务栏 / XAML 宿主窗口，并在其所属线程上执行注入
// ---------------------------------------------------------------------------
std::vector<HWND> GetXamlHostWnds() {
    std::vector<HWND> result;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD pid = 0;
            if (!GetWindowThreadProcessId(hWnd, &pid) || pid != GetCurrentProcessId()) {
                return TRUE;
            }
            WCHAR className[32];
            if (GetClassName(hWnd, className, ARRAYSIZE(className)) == 0) {
                return TRUE;
            }
            if (_wcsicmp(className, L"XamlExplorerHostIslandWindow") == 0 ||
                _wcsicmp(className, L"Shell_InputSwitchTopLevelWindow") == 0) {
                reinterpret_cast<std::vector<HWND>*>(lParam)->push_back(hWnd);
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&result));
    return result;
}

// 递归在后代窗口里按类名查找
static HWND FindChildByClass(HWND parent, PCWSTR className) {
    HWND found = nullptr;
    std::function<BOOL(HWND)> walk = [&](HWND h) -> BOOL {
        WCHAR cls[64];
        if (GetClassName(h, cls, ARRAYSIZE(cls)) &&
            _wcsicmp(cls, className) == 0) {
            found = h;
            return FALSE;
        }
        HWND child = FindWindowEx(h, nullptr, nullptr, nullptr);
        while (child) {
            if (!walk(child)) {
                return FALSE;
            }
            child = FindWindowEx(h, child, nullptr, nullptr);
        }
        return TRUE;
    };
    walk(parent);
    return found;
}

HWND GetTaskbarUiWnd() {
    HWND hTaskbarWnd = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD pid = 0;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &pid) &&
                pid == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));

    if (!hTaskbarWnd) {
        return nullptr;
    }
    return FindChildByClass(
        hTaskbarWnd, L"Windows.UI.Composition.DesktopWindowContentBridge");
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID);

bool RunFromWindowThread(HWND hWnd, RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    static const UINT msg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_taskbar-attention-color");

    DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (threadId == 0) {
        return false;
    }
    if (threadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    struct Param {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    } param{proc, procParam};

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == msg) {
                    const auto* p = reinterpret_cast<const Param*>(cwp->lParam);
                    p->proc(p->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, 0, 0);
        },
        nullptr, threadId);
    if (!hook) {
        return false;
    }

    SendMessage(hWnd, msg, 0, reinterpret_cast<LPARAM>(&param));
    UnhookWindowsHookEx(hook);
    return true;
}

// ---------------------------------------------------------------------------
// 伴生模式补扫（v0.8）：在已经运行的 explorer.exe 里重新加载模组时，任务栏按钮
// 早就创建完了，不会再触发 OnVisualTreeChange(Add)。这里借用 Styler 持有的
// IXamlDiagnostics 对现有元素补做一遍处理，让“重新加载模组”不用重启资源管理器
// 也能立刻改色。
// ---------------------------------------------------------------------------
using UnknownAddRef_t = ULONG(STDMETHODCALLTYPE*)(void*);
using UnknownRelease_t = ULONG(STDMETHODCALLTYPE*)(void*);

void AddRefComObject(void* obj) {
    if (!obj) return;
    auto* vtbl = *reinterpret_cast<void***>(obj);
    if (vtbl && vtbl[1]) {
        reinterpret_cast<UnknownAddRef_t>(vtbl[1])(obj);
    }
}

void ReleaseComObject(void* obj) {
    if (!obj) return;
    auto* vtbl = *reinterpret_cast<void***>(obj);
    if (vtbl && vtbl[2]) {
        reinterpret_cast<UnknownRelease_t>(vtbl[2])(obj);
    }
}

// 从 Styler 导出的 g_visualTreeWatcher 全局变量取得它的 watcher 对象（已 AddRef）。
// Styler 源码里这是一个 winrt::com_ptr<VisualTreeWatcher>，指向堆上的对象；
// 导出表里可以直接按名字取到变量地址。
void* AcquireStylerWatcher(HMODULE styler) {
    if (!styler) return nullptr;
    auto watcherVar =
        (void* const*)GetProcAddress(styler, "g_visualTreeWatcher");
    if (!watcherVar) return nullptr;
    auto lockVar =
        (PSRWLOCK)GetProcAddress(styler, "g_visualTreeWatcherLock");
    void* watcher = nullptr;
    if (lockVar) AcquireSRWLockShared(lockVar);
    watcher = *watcherVar;
    if (watcher) AddRefComObject(watcher);
    if (lockVar) ReleaseSRWLockShared(lockVar);
    return watcher;
}

IXamlDiagnostics* GetStylerDiagnostics(void* watcher) {
    if (!watcher) return nullptr;
    IXamlDiagnostics* diag = *reinterpret_cast<IXamlDiagnostics**>(
        reinterpret_cast<BYTE*>(watcher) + kStylerDiagnosticsOffset);
    if (diag) diag->AddRef();
    return diag;
}

// 兜底：从根元素递归遍历整棵界面树并逐个检查视觉状态组
void ProcessFrameworkElementTree(wux::FrameworkElement const& root) {
    try {
        std::vector<wux::FrameworkElement> stack;
        stack.push_back(root);
        int visited = 0;
        while (!stack.empty() && visited < 20000) {
            auto fe = stack.back();
            stack.pop_back();
            ++visited;
            HandleElementAdded(fe);
            int n = 0;
            try {
                n = wxm::VisualTreeHelper::GetChildrenCount(fe);
            } catch (...) {
                n = 0;
            }
            for (int i = 0; i < n; ++i) {
                wux::DependencyObject child{nullptr};
                try {
                    child = wxm::VisualTreeHelper::GetChild(fe, i);
                } catch (...) {
                }
                if (auto cfe = child.try_as<wux::FrameworkElement>()) {
                    stack.push_back(cfe);
                }
            }
        }
        Wh_Log(L"伴生模式补扫：从根元素遍历了 %d 个界面元素", visited);
    } catch (...) {
    }
}

// 在任务栏界面线程里执行：用 Styler 的 IXamlDiagnostics 找出现有元素并改色
void BackfillFromStylerOnUiThread(PVOID param) {
    void* watcher = param;
    if (!watcher) return;
    IXamlDiagnostics* diag = GetStylerDiagnostics(watcher);
    if (!diag) {
        Wh_Log(L"伴生模式补扫：拿不到 Styler 的诊断接口");
        return;
    }

    unsigned int handleCount = 0;
    int feCount = 0;
    bool hitOk = false;
    try {
        InstanceHandle* handles = nullptr;
        // 传一个足够大的矩形，让 HitTest 返回整棵界面树里所有元素
        RECT all = {-100000, -100000, 100000, 100000};
        HRESULT hr = diag->HitTest(all, &handleCount, &handles);
        if (SUCCEEDED(hr) && handles) {
            hitOk = true;
            for (unsigned int i = 0; i < handleCount; ++i) {
                wf::IInspectable inspectable{nullptr};
                HRESULT ghr = diag->GetIInspectableFromHandle(
                    handles[i],
                    reinterpret_cast<::IInspectable**>(
                        winrt::put_abi(inspectable)));
                if (SUCCEEDED(ghr) && inspectable) {
                    if (auto fe = inspectable.try_as<wux::FrameworkElement>()) {
                        HandleElementAdded(fe);
                        ++feCount;
                    }
                }
            }
            CoTaskMemFree(handles);
        } else {
            Wh_Log(L"伴生模式补扫：HitTest 返回 %08X", hr);
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"伴生模式补扫 HitTest 异常 %08X: %s", ex.code(),
               ex.message().c_str());
    } catch (...) {
    }
    Wh_Log(L"伴生模式补扫：HitTest 句柄=%u，界面元素=%d", handleCount, feCount);
    g_backfillResultCount.store(feCount);

    // 极少数情况下 HitTest 没结果，再试 GetUiLayer 返回的根/诊断层
    if (!hitOk || feCount == 0) {
        try {
            wf::IInspectable layer{nullptr};
            HRESULT hr = diag->GetUiLayer(
                reinterpret_cast<::IInspectable**>(winrt::put_abi(layer)));
            if (SUCCEEDED(hr) && layer) {
                wux::DependencyObject cur = layer.try_as<wux::DependencyObject>();
                for (int depth = 0; depth < 64 && cur; ++depth) {
                    wux::DependencyObject parent{nullptr};
                    try {
                        parent = wxm::VisualTreeHelper::GetParent(cur);
                    } catch (...) {
                    }
                    if (!parent) break;
                    cur = parent;
                }
                if (auto root = cur.try_as<wux::FrameworkElement>()) {
                    Wh_Log(L"伴生模式补扫：改用 GetUiLayer 根元素遍历");
                    ProcessFrameworkElementTree(root);
                }
            } else {
                Wh_Log(L"伴生模式补扫：GetUiLayer 返回 %08X", hr);
            }
        } catch (...) {
        }
    }

    diag->Release();
}

// 任务栏已存在时（热重载 / 重新启用模组）立即补扫一遍
void TryBackfillExistingTaskbarElements() {
    if (!g_stylerModule) return;
    HWND hTaskbarUiWnd = GetTaskbarUiWnd();
    if (!hTaskbarUiWnd) {
        Wh_Log(L"伴生模式补扫：任务栏窗口还没创建，等 Styler 的新元素回调");
        return;
    }
    void* watcher = AcquireStylerWatcher(g_stylerModule);
    if (!watcher) {
        Wh_Log(L"伴生模式补扫：暂时取不到 Styler 的 watcher，等新元素回调");
        return;
    }
    Wh_Log(L"伴生模式补扫：检测到任务栏已存在，开始重查现有按钮");
    g_backfillResultCount.store(0);
    BOOL posted = RunFromWindowThread(
        hTaskbarUiWnd,
        [](PVOID p) {
            BackfillFromStylerOnUiThread(p);
            ReleaseComObject(p);
        },
        watcher);
    if (!posted) {
        Wh_Log(L"伴生模式补扫：投递到任务栏线程失败");
        ReleaseComObject(watcher);
    }
    if (!posted || g_backfillResultCount.load() <= 0) {
        g_needRootBackfill.store(true);
        Wh_Log(L"伴生模式补扫：暂时没取到现有元素，等下一次界面变化时"
               L"从根元素补扫");
    }
}

static void InjectOnWindowThread(HWND hWnd) {
    RunFromWindowThread(hWnd,
                        [](PVOID) {
                            HRESULT hr = InjectWindhawkTAP();
                            Wh_Log(L"注入 TAP 返回: %08X", hr);
                        },
                        nullptr);
}

void InjectOnExistingWindows() {
    int count = 0;
    if (HWND hTaskbarUiWnd = GetTaskbarUiWnd()) {
        Wh_Log(L"找到任务栏内容桥窗口");
        InjectOnWindowThread(hTaskbarUiWnd);
        ++count;
    } else {
        Wh_Log(L"未找到任务栏内容桥窗口");
    }
    for (HWND hHost : GetXamlHostWnds()) {
        Wh_Log(L"找到 XAML 宿主窗口");
        InjectOnWindowThread(hHost);
        ++count;
    }
    Wh_Log(L"本次共处理 %d 个窗口", count);
}

// 捕获后创建的 XAML 宿主窗口，补注入
using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle, LPCWSTR lpClassName,
                                 LPCWSTR lpWindowName, DWORD dwStyle, int X,
                                 int Y, int nWidth, int nHeight,
                                 HWND hWndParent, HMENU hMenu,
                                 HINSTANCE hInstance, PVOID lpParam) {
    HWND hWnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                         dwStyle, X, Y, nWidth, nHeight,
                                         hWndParent, hMenu, hInstance, lpParam);
    if (!hWnd) {
        return hWnd;
    }

    WCHAR realClass[64] = {0};
    GetClassName(hWnd, realClass, ARRAYSIZE(realClass));
    if (_wcsicmp(realClass, L"Windows.UI.Composition.DesktopWindowContentBridge") == 0 ||
        _wcsicmp(realClass, L"XamlExplorerHostIslandWindow") == 0 ||
        _wcsicmp(realClass, L"Shell_InputSwitchTopLevelWindow") == 0) {
        Wh_Log(L"捕获到新建宿主窗口: %s", realClass);
        if (DecideTapMode() == TapMode::OwnTap) {
            HRESULT hr = InjectWindhawkTAP();
            Wh_Log(L"补注入 TAP 返回: %08X", hr);
        } else {
            Wh_Log(L"伴生模式（或保护模式）：跳过自己注入 TAP");
        }
    }
    return hWnd;
}

}  // namespace

// ---------------------------------------------------------------------------
// Windhawk 生命周期钩子
// ---------------------------------------------------------------------------
BOOL Wh_ModInit() {
    Wh_Log(L"任务栏未读高亮改色: Init");
    // 这里只读设置，不创建任何 XAML 对象（XAML 对象只能在界面线程里创建）
    LoadSettings();

    Wh_SetFunctionHook((void*)CreateWindowExW,
                       (void*)CreateWindowExW_Hook,
                       (void**)&CreateWindowExW_Original);
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L"任务栏未读高亮改色: AfterInit");
    // 先决定运行模式：检测到 Taskbar Styler 就挂它的回调（不自己注入 TAP，
    // 避免触发 Styler 的弹窗并抢走它的 XAML 诊断）；否则走原来的自注入 TAP。
    TapMode mode = DecideTapMode();
    if (mode == TapMode::OwnTap) {
        InjectOnExistingWindows();
    } else if (mode == TapMode::StylerBridge) {
        Wh_Log(L"AfterInit：Taskbar Styler 伴生模式已启用，等待它的界面元素回调");
        // 如果任务栏早就创建好了（在 Windhawk 里热重载/重新启用模组），
        // 之前的按钮不会再有 Add 回调，这里主动补扫一遍现有按钮。
        TryBackfillExistingTaskbarElements();
    } else {
        Wh_Log(L"AfterInit：未启用自注入 TAP（保护模式）");
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"任务栏未读高亮改色: SettingsChanged");
    LoadSettings();

    // 重建画刷并刷新要在界面线程里做：通过调度器投递过去
    wuc::CoreDispatcher dispatcher = g_dispatcher;
    if (dispatcher) {
        try {
            dispatcher.TryRunAsync(wuc::CoreDispatcherPriority::Normal,
                                   []() { RefreshAllTargets(); });
        } catch (...) {
        }
    }
}

void Wh_ModUninit() {
    Wh_Log(L"任务栏未读高亮改色: Uninit");

    // 监听是在界面线程上挂的，也得在界面线程上摘掉：
    // 否则残留的回调会指向已卸载的代码，系统下次调用时就可能崩溃。
    bool ran = false;
    if (HWND hTaskbarUiWnd = GetTaskbarUiWnd()) {
        if (RunFromWindowThread(
                hTaskbarUiWnd, [](PVOID) { UninitOnUiThread(); }, nullptr)) {
            ran = true;
        }
    }
    for (HWND hHost : GetXamlHostWnds()) {
        if (RunFromWindowThread(hHost, [](PVOID) { UninitOnUiThread(); },
                                nullptr)) {
            ran = true;
        }
    }
    if (!ran) {
        try {
            UninitOnUiThread();
        } catch (...) {
        }
    }

    if (auto watcher = ExchangeWatcher(nullptr)) {
        watcher->Unadvise();
    }
}
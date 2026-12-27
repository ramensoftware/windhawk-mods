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

### Notes

- **Windows 11 (x64) only.**
- Do not set "XAML diagnostics consumer handling" to `Allow`; doing so will break Taskbar Styler and may turn the taskbar black.
- If you use other taskbar-customization mods and see display issues, temporarily disable the other taskbar mods to troubleshoot.
- Invalid color values (for example, a 5-digit hex value) are ignored and the previous valid color is kept.
- If changing opacity seems to have no effect, make sure the taskbar button is actually in an unread/attention state.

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

## 注意事项

- **仅限 Windows 11（x64）使用**
- 请勿把 “XAML diagnostics consumer handling” 改为 `Allow`，否则 Taskbar Styler 会失效，任务栏可能变黑。
- 如果同时安装了其他修改任务栏的模组，出现显示异常时请先临时禁用其他任务栏模组排查。
- 颜色格式写错（例如 5 位十六进制）会被忽略并保持上一次的有效颜色。
- 修改透明度后如果看起来没有变化，请确认任务栏按钮当前确实处于未读/请求注意状态。

## 效果展示 / Demo

原任务栏默认高亮效果 / Native Default Effect

![原任务栏](https://raw.githubusercontent.com/OdinAas123/-/main/original-taskbar.png)

自定义后的样式一 / Style 1

![样式一](https://raw.githubusercontent.com/OdinAas123/-/main/modified.png)

自定义后的样式二 / Style 2

![样式二](https://raw.githubusercontent.com/OdinAas123/-/main/style-1.png)

自定义后的样式三 / Style 3

![样式三](https://raw.githubusercontent.com/OdinAas123/-/main/style-2.png)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- highlightColor: "#2E7CD6"
  $name: Highlight color
  $name:zh-CN: 高亮颜色
  $description: Hex color, for example #2E7CD6 (unread highlight background)
  $description:zh-CN: 十六进制颜色，例如 #2E7CD6（用于高亮背景）
- backgroundOpacity: 50
  $name: Background opacity
  $name:zh-CN: 背景透明度
  $description: 0-100, lower is more transparent (affects the highlight background only)
  $description:zh-CN: 0-100，数值越小越透明（只影响高亮背景）
- borderColor: "#2E7CD6"
  $name: Border color
  $name:zh-CN: 边框颜色
  $description: Hex color, for example #2E7CD6; use #FFFFFF or #FFF for white
  $description:zh-CN: 十六进制颜色，如 #2E7CD6；白色写 #FFFFFF 或 #FFF（原来那圈红框的颜色）
- borderOpacity: 100
  $name: Border opacity
  $name:zh-CN: 边框透明度
  $description: 0-100, lower is more transparent (affects the border only)
  $description:zh-CN: 0-100，数值越小越透明（只影响边框）
- indicatorColor: "#2E7CD6"
  $name: Indicator color
  $name:zh-CN: 横条颜色
  $description: Hex color, for example #2E7CD6 (the short bottom running indicator bar)
  $description:zh-CN: 十六进制颜色，例如 #2E7CD6（按钮底部短横指示条的颜色）
- indicatorOpacity: 100
  $name: Indicator opacity
  $name:zh-CN: 横条透明度
  $description: 0-100, lower is more transparent (affects the bottom running indicator only; 0 hides it)
  $description:zh-CN: 0-100，数值越小越透明（只影响底部短横指示条；0 表示不显示）
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>

#include <algorithm>
#include <atomic>
#include <optional>
#include <string_view>
#include <vector>

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>

namespace wf = winrt::Windows::Foundation;
namespace wuc = winrt::Windows::UI::Core;
namespace wux = winrt::Windows::UI::Xaml;
namespace wxc = winrt::Windows::UI::Xaml::Controls;
namespace wxs = winrt::Windows::UI::Xaml::Shapes;
namespace wxm = winrt::Windows::UI::Xaml::Media;
namespace wu = winrt::Windows::UI;

namespace {

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

struct Settings {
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

Settings g_settings;
std::atomic<bool> g_settingsPending{false};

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
    {
        WindhawkUtils::StringSetting setting =
            WindhawkUtils::StringSetting::make(L"highlightColor");
        ParseHexColor(setting.get(), g_settings.backgroundR,
                      g_settings.backgroundG, g_settings.backgroundB);
    }
    g_settings.backgroundOpacity = Wh_GetIntSetting(L"backgroundOpacity");

    {
        WindhawkUtils::StringSetting setting =
            WindhawkUtils::StringSetting::make(L"borderColor");
        ParseHexColor(setting.get(), g_settings.borderR, g_settings.borderG,
                      g_settings.borderB);
    }
    g_settings.borderOpacity = Wh_GetIntSetting(L"borderOpacity");

    {
        WindhawkUtils::StringSetting setting =
            WindhawkUtils::StringSetting::make(L"indicatorColor");
        ParseHexColor(setting.get(), g_settings.indicatorR,
                      g_settings.indicatorG, g_settings.indicatorB);
    }
    g_settings.indicatorOpacity = Wh_GetIntSetting(L"indicatorOpacity");
}

// ---------------------------------------------------------------------------
// Brushes and replaced VisualState setters
// ---------------------------------------------------------------------------

// These XAML objects are created and updated only on the taskbar UI thread.
// They are reset explicitly in UninitOnUiThread.
[[clang::no_destroy]] wxm::SolidColorBrush g_backgroundBrush{nullptr};
[[clang::no_destroy]] wxm::SolidColorBrush g_borderBrush{nullptr};
[[clang::no_destroy]] wxm::SolidColorBrush g_indicatorBrush{nullptr};

static bool EnsureBrushes() {
    try {
        if (!g_backgroundBrush) {
            g_backgroundBrush =
                wxm::SolidColorBrush(g_settings.BackgroundColor());
        } else {
            g_backgroundBrush.Color(g_settings.BackgroundColor());
        }
        if (!g_borderBrush) {
            g_borderBrush = wxm::SolidColorBrush(g_settings.BorderColor());
        } else {
            g_borderBrush.Color(g_settings.BorderColor());
        }
        if (!g_indicatorBrush) {
            g_indicatorBrush = wxm::SolidColorBrush(g_settings.IndicatorColor());
        } else {
            g_indicatorBrush.Color(g_settings.IndicatorColor());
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

static wxm::SolidColorBrush BrushForCategory(int category) {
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
    wux::Setter setter{nullptr};
    wf::IInspectable original{nullptr};
};

// std::optional so it can be explicitly reset on the taskbar UI thread on
// unload; a bare [[clang::no_destroy]] vector would keep the buffer forever.
[[clang::no_destroy]] std::optional<std::vector<ReplacedSetter>> g_replacedSetters;

int g_replaceFailLogCount = 0;

static bool IsNameAttention(winrt::hstring const& name) {
    return std::wstring_view(name.c_str(), name.size())
               .find(L"RequestingAttention") != std::wstring_view::npos;
}

static bool ReplacedSetterExists(wux::Setter const& setter) {
    if (!g_replacedSetters) return false;
    PVOID tag = winrt::get_abi(setter);
    for (auto const& entry : *g_replacedSetters) {
        if (winrt::get_abi(entry.setter) == tag) return true;
    }
    return false;
}

static void ProcessVisualStateGroup(wux::VisualStateGroup const& group) {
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

            wxm::SolidColorBrush replacement = BrushForCategory(category);
            if (!replacement) continue;
            if (winrt::get_abi(originalBrush) ==
                winrt::get_abi(replacement)) {
                continue;
            }
            if (ReplacedSetterExists(setter)) continue;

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
            g_replacedSetters->push_back({setter, value});
        }
    }
}

static void ProcessButtonElement(wux::FrameworkElement const& button) {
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
                ProcessVisualStateGroup(group);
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
            if (g_settingsPending.exchange(false)) {
                LoadSettings();
            }
            if (EnsureBrushes()) {
                // TaskItemThumbnailView stores its XAML element pointer at +8.
                void* elementIUnknownPtr =
                    *reinterpret_cast<void**>(static_cast<char*>(pThis) + 8);
                if (elementIUnknownPtr) {
                    wf::IUnknown elementUnknown{nullptr};
                    winrt::copy_from_abi(elementUnknown, elementIUnknownPtr);
                    auto element =
                        elementUnknown.as<wux::FrameworkElement>();
                    ProcessButtonElement(element);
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
    try {
        if (pThis && TaskListButton_UpdateVisualStates_Original) {
            if (g_settingsPending.exchange(false)) {
                LoadSettings();
            }
            if (EnsureBrushes()) {
                void* taskListButtonIUnknownPtr = (void**)pThis + 3;
                wf::IUnknown taskListButtonIUnknown{nullptr};
                winrt::copy_from_abi(taskListButtonIUnknown,
                                     taskListButtonIUnknownPtr);
                auto button =
                    taskListButtonIUnknown.as<wux::FrameworkElement>();
                ProcessButtonElement(button);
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
}

static bool HookTaskbarViewDllSymbols(HMODULE module) {
    // Taskbar.View.dll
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
                if (entry.setter && entry.original) {
                    entry.setter.Value(entry.original);
                }
            } catch (...) {
            }
        }
        g_replacedSetters.reset();
    }

    try {
        g_backgroundBrush = nullptr;
        g_borderBrush = nullptr;
        g_indicatorBrush = nullptr;
    } catch (...) {
    }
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

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    HWND taskbarWnd = FindTaskbarWnd();
    if (!taskbarWnd ||
        !RunFromWindowThread(
            taskbarWnd,
            [](PVOID) {
                LoadSettings();
                EnsureBrushes();
            },
            nullptr)) {
        // The taskbar UI thread isn't available right now; apply the settings
        // on the next TaskListButton hook instead.
        g_settingsPending.store(true);
    }
    return TRUE;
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

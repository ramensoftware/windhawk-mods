// ==WindhawkMod==
// @id              taskbar-custom-menu
// @name            任务栏自定义菜单
// @description     在 Windows 11 任务栏右键菜单中加入可自由编排的命令入口，支持程序、系统位置、快捷键、主题切换和多层子菜单
// @version         2.0
// @author          hyrinx
// @github          https://github.com/hyrinx
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lversion -luser32 -ladvapi32 -lshell32
// ==/WindhawkMod==

#pragma region 区域 1｜Windhawk 模组说明区
// Windhawk 直接读取这里的 README 和设置结构；元数据位于文件最上方。

// 1.2 用户说明（README）
// ==WindhawkModReadme==
/*
# 任务栏自定义菜单

在 Windows 11 任务栏空白处的原生右键菜单顶部直接加入自定义项目。每个设置项占一行，缩进表示层级，命令列写 > 表示它是一个可展开的子菜单。

## 一行一个菜单项

图标|名称|命令 或 名称|命令

- **图标**：Segoe Fluent Icons 的四位十六进制码位，例如 E72C，也可以写 U+E72C。首段符合这个格式时识别为图标；否则整段识别为名称，并省略图标。
- **名称**：菜单中显示的文字。如果名称本身恰好是四个十六进制字符，可在最前面加一个竖线强制省略图标，例如 |FACE|notepad.exe。
- **命令**：这一项执行的内容。没有图标时，命令里的管道符会完整保留，无需转义。
- **分隔线**：整行单独写一个 -。
- **子菜单**：命令列写一个 >，随后缩进的项目就是它的子项。
- **缩进**：顶层不缩进；每行开头加两个空格表示深入一级，最多 8 级。制表符按两个空格计算。

默认配置：

~~~text
E72C|重启资源管理器|taskkill /f /im explorer.exe >nul 2>nul & start "" explorer.exe
E793|主题切换|>
  切换系统主题|wh:toggle-theme-system
  切换应用主题|wh:toggle-theme-apps
  全局深色模式|wh:theme-dark
  全局浅色模式|wh:theme-light
E706|切换深浅色模式|wh:toggle-theme
~~~

「主题切换」命令列是 >，后面四个带两个前导空格的项目就是它的直接子项。这些子项省略了图标，所以直接以名称开头。下一个顶层项目「切换深浅色模式」重新顶格，因此自动结束前面的子菜单。再增加两个空格就是再深一层；子项缩进必须逐级增加，不能从顶层直接跳到第三级。

省略图标时直接写名称；需要明确保留四位十六进制名称时，在最前面加 |：

~~~text
打开下载文件夹|shell:Downloads
自定义子菜单|>
  网络设置|shell:ms-settings:network
  查看 IP 配置|cmd:ipconfig
|FACE|notepad.exe
~~~

## 命令写法

| 命令形式 | 用途 | 示例 |
|----------|------|------|
| 直接写 | 运行程序或命令；单个程序正常显示，复杂命令行由隐藏的 cmd.exe 执行 | notepad.exe；taskkill /f /im explorer.exe >nul 2>nul & start "" explorer.exe |
| shell: | 用默认程序打开网页、系统设置、文件夹或文档 | shell:https://example.com；shell:ms-settings:network；shell:Downloads |
| cmd: | 打开可见命令提示符并保留窗口 | cmd:ipconfig /all |
| key: | 向当前前台窗口发送快捷键 | key:ctrl+shift+esc；key:win+e；key:ctrl+plus |
| wh: | 内置 Windows 主题操作 | 共 9 条命令，全部列表见下 |

### 内置命令（wh:）

| 命令 | 作用 |
|------|------|
| wh:toggle-theme | 系统与应用整体切换深浅色 |
| wh:toggle-theme-system | 只切换系统的深浅色 |
| wh:toggle-theme-apps | 只切换应用的深浅色 |
| wh:theme-light | 系统与应用整体设为浅色 |
| wh:theme-dark | 系统与应用整体设为深色 |
| wh:theme-system-light | 只把系统设为浅色 |
| wh:theme-system-dark | 只把系统设为深色 |
| wh:theme-apps-light | 只把应用设为浅色 |
| wh:theme-apps-dark | 只把应用设为深色 |

快捷键修饰键支持 ctrl、alt、shift、win；按键支持 f1～f24、单个字符，以及 esc、enter、tab、space、backspace、delete、insert、home、end、pageup、pagedown、方向键、printscreen、capslock、numlock、scrolllock。加号写 plus，也支持 comma、minus、period、slash、backslash、semicolon、apostrophe、grave、bracketleft、bracketright。带 Shift 的标点会自动补上 Shift；也可以使用虚拟键码形式，例如 key:ctrl+alt+84。

### 主题命令的系统影响

`wh:` 主题命令只在用户点击对应菜单项时运行。它们会在当前用户的注册表项 `HKCU\Software\Microsoft\Windows\CurrentVersion\Themes\Personalize` 中写入 `SystemUsesLightTheme` 和/或 `AppsUseLightTheme`，随后广播 `WM_SETTINGCHANGE`（`ImmersiveColorSet`）。这是与 Windows 设置相同的持久用户偏好：模组被停用或卸载后，已经选择的主题会继续保持。默认配置包含五个 `wh:` 项目；不需要时可直接删除这些行。

## 与相近模组的区别

- **Taskbar System Utilities** 也提供任务栏系统工具和自定义条目。本模组专注于把整套右键菜单写成一目了然的缩进行，支持最多 8 层的任意嵌套子菜单、`key:` 快捷键、`wh:` 主题操作和菜单内配置诊断。
- **Taskbar Restart Explorer** 专注于重启资源管理器。本模组把重启 Explorer 仅作为可删除的普通默认示例，同时提供子菜单、其他程序和主题命令。
- **Theme Toggler Tray** 从系统托盘切换主题；本模组的主题命令是任务栏右键菜单中的可选动作。

任务栏菜单注入思路参考了 Taskbar Restart Explorer 与 Taskbar System Utilities，感谢原作者公开实现。

## 配置检查

每次打开任务栏右键菜单时都会重新读取列表，修改后下一次打开菜单立即生效，无需重启资源管理器。格式错误、未知图标、无效快捷键、未知主题、错误缩进、缺失的 >、空子菜单等问题，会在菜单中的对应位置显示为不可点击的「配置错误」提示；其他正确项目照常显示，原因同时写入模组日志。提示中的编号对应列表中的第几项。
*/
// ==/WindhawkModReadme==

// 1.3 设置结构（行式菜单配置）
// ==WindhawkModSettings==
/*
- customItems:
  - "E72C|重启资源管理器|taskkill /f /im explorer.exe >nul 2>nul & start \"\" explorer.exe"
  - "E793|主题切换|>"
  - "  切换系统主题|wh:toggle-theme-system"
  - "  切换应用主题|wh:toggle-theme-apps"
  - "  全局深色模式|wh:theme-dark"
  - "  全局浅色模式|wh:theme-light"
  - "E706|切换深浅色模式|wh:toggle-theme"
  $name: 自定义菜单项
  $description: "每行一项。顶层直接写「图标|名称|命令」；省略图标时写「名称|命令」，子项前方每层加两个空格。命令为 > 表示子菜单，整行写 - 表示分隔线。支持普通程序/命令行，以及 shell: 打开位置、cmd: 可见命令行、key: 发送快捷键、wh: 主题操作。详见模组详情。"
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <shellapi.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/base.h>

#include <array>
#include <atomic>
#include <cwctype>
#include <string>
#include <string_view>
#include <vector>

// ---------------------------------------------------------------------------
// 1.4 公共依赖与类型别名（供后续各区域共用）
// ---------------------------------------------------------------------------
namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxcp = winrt::Windows::UI::Xaml::Controls::Primitives;
namespace wuxi = winrt::Windows::UI::Xaml::Input;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
#pragma endregion // 区域 1

#pragma region 区域 2｜核心菜单创建区
// 把 customItems 解析成菜单树，校验配置，创建原生菜单项并注入任务栏。

// ---------------------------------------------------------------------------
// 2.1 常量和菜单注入状态
// ---------------------------------------------------------------------------
static constexpr wchar_t kItemNamePrefix[] = L"WindhawkCustomMenuItem";
static constexpr wchar_t kSeparatorNamePrefix[] = L"WindhawkCustomMenuSeparator";
static constexpr wchar_t kWarningNamePrefix[] = L"WindhawkCustomMenuWarning";
static constexpr wchar_t kInternalCommandPrefix[] = L"wh:";
static constexpr wchar_t kShellCommandPrefix[] = L"shell:";
static constexpr wchar_t kCmdCommandPrefix[] = L"cmd:";
static constexpr wchar_t kKeyCommandPrefix[] = L"key:";
static constexpr int kMaxMenuItems = 200;
static constexpr int kMaxMenuDepth = 8;

thread_local int g_taskbarSettingsMenuDepth = 0;
thread_local bool g_currentMenuInjected = false;
std::atomic<bool> g_unloading = false;

// 点击执行和异步派发由区域 3 实现，这里先声明区域 2 注册的事件处理函数。
void RunCommandAsync(const std::wstring &command);
void OnMenuEntryClick(wf::IInspectable const &sender,
                      wux::RoutedEventArgs const &args);

// ---------------------------------------------------------------------------
// 2.2 字符串、快捷键语法与图标解析
// ---------------------------------------------------------------------------
std::wstring Trim(const std::wstring &value)
{
    size_t begin = value.find_first_not_of(L" \t\r\n");
    if (begin == std::wstring::npos)
    {
        return {};
    }

    size_t end = value.find_last_not_of(L" \t\r\n");
    return value.substr(begin, end - begin + 1);
}

bool StartsWith(const std::wstring &value, const std::wstring &prefix)
{
    return value.size() >= prefix.size() &&
           value.compare(0, prefix.size(), prefix) == 0;
}

std::wstring ToLowerW(std::wstring value)
{
    for (wchar_t &ch : value)
    {
        if (ch >= L'A' && ch <= L'Z')
        {
            ch = static_cast<wchar_t>(ch - L'A' + L'a');
        }
    }

    return value;
}

constexpr std::uint32_t kHotkeyCtrl = 1u << 0;
constexpr std::uint32_t kHotkeyAlt = 1u << 1;
constexpr std::uint32_t kHotkeyShift = 1u << 2;
constexpr std::uint32_t kHotkeyWin = 1u << 3;

struct HotkeySpec
{
    std::uint32_t modifiers = 0;
    std::uint8_t vk = 0;
    bool extended = false;
};

bool IsExtendedVirtualKey(std::uint8_t vk)
{
    switch (vk)
    {
    case VK_PRIOR:
    case VK_NEXT:
    case VK_END:
    case VK_HOME:
    case VK_LEFT:
    case VK_UP:
    case VK_RIGHT:
    case VK_DOWN:
    case VK_INSERT:
    case VK_DELETE:
    case VK_LWIN:
    case VK_RWIN:
    case VK_APPS:
    case VK_DIVIDE:
    case VK_NUMLOCK:
        return true;
    default:
        return false;
    }
}

bool ParseCharacterKey(wchar_t ch,
                       std::uint8_t &vk,
                       bool &extended,
                       std::uint32_t &modifiers)
{
    SHORT scan = VkKeyScanW(ch);
    if (scan == -1)
    {
        return false;
    }

    vk = static_cast<std::uint8_t>(LOBYTE(scan));
    extended = false;

    // VkKeyScanW 的高字节表示输入该字符还需要的修饰键。
    BYTE state = HIBYTE(scan);
    if (state & 1)
    {
        modifiers |= kHotkeyShift;
    }
    if (state & 2)
    {
        modifiers |= kHotkeyCtrl;
    }
    if (state & 4)
    {
        modifiers |= kHotkeyAlt;
    }

    return vk != 0;
}

bool ParseHotkeyKey(const std::wstring &original,
                    const std::wstring &lower,
                    std::uint8_t &vk,
                    bool &extended,
                    std::uint32_t &modifiers)
{
    if (original.size() == 1)
    {
        return ParseCharacterKey(original[0], vk, extended, modifiers);
    }

    bool digits = !lower.empty();
    for (wchar_t ch : lower)
    {
        if (!iswdigit(ch))
        {
            digits = false;
            break;
        }
    }

    if (digits)
    {
        unsigned long numericVk = wcstoul(lower.c_str(), nullptr, 10);
        if (numericVk == 0 || numericVk > 0xFE)
        {
            return false;
        }

        vk = static_cast<std::uint8_t>(numericVk);
        extended = IsExtendedVirtualKey(vk);
        return true;
    }

    if (lower[0] == L'f')
    {
        wchar_t *end = nullptr;
        unsigned long number = wcstoul(lower.c_str() + 1, &end, 10);
        if (end && *end == L'\0' && number >= 1 && number <= 24)
        {
            vk = static_cast<std::uint8_t>(VK_F1 + number - 1);
            extended = false;
            return true;
        }
    }

    struct NamedCharacter
    {
        const wchar_t *name;
        wchar_t character;
    };
    static const NamedCharacter kNamedCharacters[] = {
        {L"plus", L'+'},
        {L"comma", L','},
        {L"minus", L'-'},
        {L"period", L'.'},
        {L"slash", L'/'},
        {L"backslash", L'\\'},
        {L"semicolon", L';'},
        {L"apostrophe", L'\''},
        {L"grave", L'`'},
        {L"bracketleft", L'['},
        {L"bracketright", L']'},
    };
    for (const auto &entry : kNamedCharacters)
    {
        if (lower == entry.name)
        {
            return ParseCharacterKey(entry.character, vk, extended,
                                     modifiers);
        }
    }

    struct NamedKey
    {
        const wchar_t *name;
        std::uint8_t vk;
        bool extended;
    };
    static const NamedKey kNamedKeys[] = {
        {L"esc", VK_ESCAPE, false},
        {L"escape", VK_ESCAPE, false},
        {L"enter", VK_RETURN, false},
        {L"return", VK_RETURN, false},
        {L"tab", VK_TAB, false},
        {L"space", VK_SPACE, false},
        {L"spacebar", VK_SPACE, false},
        {L"backspace", VK_BACK, false},
        {L"delete", VK_DELETE, true},
        {L"del", VK_DELETE, true},
        {L"insert", VK_INSERT, true},
        {L"ins", VK_INSERT, true},
        {L"home", VK_HOME, true},
        {L"end", VK_END, true},
        {L"pageup", VK_PRIOR, true},
        {L"pagedown", VK_NEXT, true},
        {L"up", VK_UP, true},
        {L"down", VK_DOWN, true},
        {L"left", VK_LEFT, true},
        {L"right", VK_RIGHT, true},
        {L"printscreen", VK_SNAPSHOT, true},
        {L"capslock", VK_CAPITAL, false},
        {L"numlock", VK_NUMLOCK, true},
        {L"scrolllock", VK_SCROLL, false},
    };
    for (const auto &entry : kNamedKeys)
    {
        if (lower == entry.name)
        {
            vk = entry.vk;
            extended = entry.extended;
            return true;
        }
    }

    return false;
}

bool ParseHotkeySequence(const std::wstring &raw,
                         HotkeySpec &hotkey,
                         std::wstring *error = nullptr)
{
    hotkey = {};
    std::wstring spec = Trim(raw);
    if (spec.empty())
    {
        if (error)
        {
            *error = L"快捷键内容不能为空";
        }
        return false;
    }

    bool hasKey = false;
    size_t start = 0;
    while (start <= spec.size())
    {
        size_t plus = spec.find(L'+', start);
        std::wstring token = Trim(plus == std::wstring::npos
                                      ? spec.substr(start)
                                      : spec.substr(start, plus - start));
        if (token.empty())
        {
            if (error)
            {
                *error = L"存在空键名；加号键请写 plus";
            }
            return false;
        }

        std::wstring lower = ToLowerW(token);
        std::uint32_t modifier = 0;
        if (lower == L"ctrl" || lower == L"control")
        {
            modifier = kHotkeyCtrl;
        }
        else if (lower == L"alt")
        {
            modifier = kHotkeyAlt;
        }
        else if (lower == L"shift")
        {
            modifier = kHotkeyShift;
        }
        else if (lower == L"win" || lower == L"meta" ||
                 lower == L"windows")
        {
            modifier = kHotkeyWin;
        }

        if (modifier)
        {
            hotkey.modifiers |= modifier;
        }
        else
        {
            if (hasKey)
            {
                if (error)
                {
                    *error = L"只能指定一个非修饰按键";
                }
                return false;
            }

            std::uint32_t characterModifiers = 0;
            if (!ParseHotkeyKey(token, lower, hotkey.vk, hotkey.extended,
                                characterModifiers))
            {
                if (error)
                {
                    *error = L"不支持的按键：" + token;
                }
                return false;
            }

            hotkey.modifiers |= characterModifiers;
            hasKey = true;
        }

        if (plus == std::wstring::npos)
        {
            break;
        }
        start = plus + 1;
    }

    if (!hasKey)
    {
        if (error)
        {
            *error = L"快捷键至少需要一个非修饰按键";
        }
        return false;
    }

    return true;
}

bool ParseGlyph(const std::wstring &raw, wchar_t &glyph)
{
    std::wstring spec = Trim(raw);
    glyph = 0;
    if (spec.empty())
    {
        return true;
    }

    if (spec.size() > 2 && (spec[0] == L'U' || spec[0] == L'u') &&
        spec[1] == L'+')
    {
        spec.erase(0, 2);
    }

    if (spec.empty() || spec.size() > 6)
    {
        return false;
    }

    unsigned int codePoint = 0;
    for (wchar_t ch : spec)
    {
        if (!iswxdigit(ch))
        {
            return false;
        }

        unsigned int digit = (ch >= L'0' && ch <= L'9')
                                 ? static_cast<unsigned int>(ch - L'0')
                                 : static_cast<unsigned int>(
                                       towlower(ch) - L'a' + 10);
        codePoint = codePoint * 16 + digit;
    }

    if (codePoint == 0 || codePoint > 0xFFFF)
    {
        return false;
    }

    glyph = static_cast<wchar_t>(codePoint);
    return true;
}

// ---------------------------------------------------------------------------
// 2.3 原生菜单控件识别
// ---------------------------------------------------------------------------
bool HasNamePrefix(wuxc::MenuFlyoutItemBase const &baseItem,
                   const wchar_t *prefix)
{
    try
    {
        if (auto frameworkElement = baseItem.try_as<wux::FrameworkElement>())
        {
            auto name = frameworkElement.Name();
            std::wstring_view nameView(name.c_str(), name.size());
            std::wstring_view prefixView(prefix);
            return nameView.substr(0, prefixView.size()) == prefixView;
        }
    }
    catch (...)
    {
    }

    return false;
}

bool IsSeparator(wuxc::MenuFlyoutItemBase const &baseItem)
{
    try
    {
        return !!baseItem.try_as<wuxc::MenuFlyoutSeparator>();
    }
    catch (...)
    {
    }

    return false;
}

// ---------------------------------------------------------------------------
// 2.4 配置模型、菜单树构建与配置校验
// ---------------------------------------------------------------------------
enum class MenuAction
{
    Run,
    Open,
    Terminal,
    Hotkey,
    Builtin,
    Submenu,
    Separator,
};

// 内置命令由独立区域注册；核心菜单只依赖下面两个窄接口。
bool IsBuiltinCommandSupported(const std::wstring &name);
bool ExecuteBuiltinCommand(const std::wstring &name);

enum class MenuEntryKind
{
    Action,
    Submenu,
    Separator,
    Warning,
};

struct MenuEntry
{
    MenuEntryKind kind = MenuEntryKind::Action;
    std::wstring text;
    std::wstring command;
    wchar_t glyph = 0;
    std::vector<MenuEntry> children;
};

struct RawMenuItem
{
    int sourceIndex = 0;
    int depth = 0;
    MenuAction action = MenuAction::Run;
    std::wstring label;
    std::wstring value;
    wchar_t glyph = 0;
    std::wstring error;
};

std::wstring ItemPrefix(int sourceIndex)
{
    return L"第 " + std::to_wstring(sourceIndex + 1) + L" 项：";
}

MenuEntry MakeWarning(const std::wstring &message)
{
    Wh_Log(L"Menu configuration: %s", message.c_str());

    MenuEntry entry;
    entry.kind = MenuEntryKind::Warning;
    entry.text = L"配置错误 · " + message;
    return entry;
}

void ValidateMenuItem(RawMenuItem &item)
{
    if (item.action == MenuAction::Separator)
    {
        return;
    }

    if (item.label.empty())
    {
        item.error += L"缺少显示名称";
    }

    switch (item.action)
    {
    case MenuAction::Run:
        if (item.value.empty())
        {
            if (!item.error.empty())
            {
                item.error += L"；";
            }
            item.error += L"命令不能为空；子菜单请在命令列写 >";
        }
        break;

    case MenuAction::Open:
        if (item.value.empty())
        {
            if (!item.error.empty())
            {
                item.error += L"；";
            }
            item.error += L"缺少要打开的位置";
        }
        break;

    case MenuAction::Terminal:
        break;

    case MenuAction::Hotkey:
    {
        HotkeySpec hotkey;
        std::wstring error;
        if (!ParseHotkeySequence(item.value, hotkey, &error))
        {
            if (!item.error.empty())
            {
                item.error += L"；";
            }
            item.error += error;
        }
        break;
    }

    case MenuAction::Builtin:
        if (!IsBuiltinCommandSupported(item.value))
        {
            if (!item.error.empty())
            {
                item.error += L"；";
            }
            item.error += L"未知内置命令：wh:" + item.value;
        }
        break;

    case MenuAction::Submenu:
        if (item.depth >= kMaxMenuDepth - 1)
        {
            if (!item.error.empty())
            {
                item.error += L"；";
            }
            item.error += L"最深层级不能再创建子菜单";
        }
        break;

    case MenuAction::Separator:
        break;
    }
}

std::wstring MakeInvocationTag(const RawMenuItem &item)
{
    switch (item.action)
    {
    case MenuAction::Run:
        return item.value;
    case MenuAction::Open:
        return L"shell:" + item.value;
    case MenuAction::Terminal:
        return L"cmd:" + item.value;
    case MenuAction::Hotkey:
        return L"key:" + item.value;
    case MenuAction::Builtin:
        return kInternalCommandPrefix + item.value;
    default:
        return {};
    }
}

void SkipDescendants(const std::vector<RawMenuItem> &items,
                     size_t &index,
                     int parentDepth)
{
    while (index < items.size() && items[index].depth > parentDepth)
    {
        ++index;
    }
}

void BuildMenuLevel(const std::vector<RawMenuItem> &items,
                    size_t &index,
                    int parentDepth,
                    std::vector<MenuEntry> &output)
{
    while (index < items.size())
    {
        const RawMenuItem &item = items[index];
        if (item.depth <= parentDepth)
        {
            return;
        }

        const int expectedDepth = parentDepth + 1;
        if (item.depth != expectedDepth)
        {
            output.push_back(MakeWarning(
                ItemPrefix(item.sourceIndex) + L"层级跳跃：这里应为第 " +
                std::to_wstring(expectedDepth + 1) + L" 级，实际写了第 " +
                std::to_wstring(item.depth + 1) + L" 级"));
            int badDepth = item.depth;
            ++index;
            SkipDescendants(items, index, badDepth);
            continue;
        }

        if (!item.error.empty())
        {
            output.push_back(
                MakeWarning(ItemPrefix(item.sourceIndex) + item.error));
            int errorDepth = item.depth;
            ++index;
            SkipDescendants(items, index, errorDepth);
            continue;
        }

        if (item.action == MenuAction::Submenu)
        {
            MenuEntry submenu;
            submenu.kind = MenuEntryKind::Submenu;
            submenu.text = item.label;
            submenu.glyph = item.glyph;

            ++index;
            BuildMenuLevel(items, index, item.depth, submenu.children);

            if (submenu.children.empty())
            {
                submenu.children.push_back(MakeWarning(
                    L"「" + item.label + L"」没有可用的子项"));
            }

            output.push_back(std::move(submenu));
            continue;
        }

        MenuEntry entry;
        entry.kind = item.action == MenuAction::Separator
                         ? MenuEntryKind::Separator
                         : MenuEntryKind::Action;
        entry.text = item.label;
        entry.command = MakeInvocationTag(item);
        entry.glyph = item.glyph;
        output.push_back(std::move(entry));
        ++index;

        // 非子菜单项后面出现更深层级时，整段都是无主配置，明确指出而不是吞掉。
        while (index < items.size() && items[index].depth > item.depth)
        {
            const RawMenuItem &orphan = items[index];
            output.push_back(MakeWarning(
                ItemPrefix(orphan.sourceIndex) +
                L"上一项不是子菜单，不能放在更深层级"));
            int orphanDepth = orphan.depth;
            ++index;
            SkipDescendants(items, index, orphanDepth);
        }
    }
}

bool LooksLikeIconCode(const std::wstring &raw)
{
    std::wstring spec = Trim(raw);
    if (spec.size() > 2 && (spec[0] == L'U' || spec[0] == L'u') &&
        spec[1] == L'+')
    {
        spec.erase(0, 2);
    }

    if (spec.size() != 4)
    {
        return false;
    }

    for (wchar_t ch : spec)
    {
        if (!iswxdigit(ch))
        {
            return false;
        }
    }

    return true;
}

void AddMenuItemError(RawMenuItem &item, const std::wstring &message)
{
    if (!item.error.empty())
    {
        item.error += L"；";
    }
    item.error += message;
}

RawMenuItem ParseCustomItemLine(const std::wstring &raw, int sourceIndex)
{
    RawMenuItem item;
    item.sourceIndex = sourceIndex;

    size_t cursor = 0;
    int indentColumns = 0;
    while (cursor < raw.size() && (raw[cursor] == L' ' || raw[cursor] == L'\t'))
    {
        indentColumns += raw[cursor] == L'\t' ? 2 : 1;
        ++cursor;
    }

    if (indentColumns % 2 != 0)
    {
        AddMenuItemError(item, L"缩进必须是两个空格的整数倍");
    }

    int depth = indentColumns / 2;
    if (depth >= kMaxMenuDepth)
    {
        AddMenuItemError(item, L"缩进过深，最多支持 " +
                                   std::to_wstring(kMaxMenuDepth) +
                                   L" 级菜单");
        item.depth = 0;
    }
    else
    {
        item.depth = depth;
    }

    std::wstring content = Trim(raw.substr(cursor));

    // 顶层或缩进后的单独 "-" 即为分隔线。
    if (content == L"-")
    {
        item.action = MenuAction::Separator;
        return item;
    }

    size_t firstSeparator = content.find(L'|');
    if (firstSeparator == std::wstring::npos)
    {
        AddMenuItemError(item,
                         L"格式错误，应为：图标|名称|命令，或省略图标的：名称|命令");
        return item;
    }

    std::wstring firstField = Trim(content.substr(0, firstSeparator));
    std::wstring icon;
    std::wstring label;
    std::wstring command;

    // 空的首字段或四字符十六进制码位表示有三列。
    // 其他首字段视为省略图标，后面的全部内容都是命令，因此管道符无需转义。
    if (firstField.empty() || LooksLikeIconCode(firstField))
    {
        size_t secondSeparator = content.find(L'|', firstSeparator + 1);
        if (secondSeparator == std::wstring::npos)
        {
            AddMenuItemError(item, L"图标项格式错误，应为：图标|名称|命令");
            return item;
        }

        icon = firstField;
        label = Trim(content.substr(firstSeparator + 1,
                                    secondSeparator - firstSeparator - 1));
        command = Trim(content.substr(secondSeparator + 1));
    }
    else
    {
        label = firstField;
        command = Trim(content.substr(firstSeparator + 1));
    }

    item.label = label;

    if (!ParseGlyph(icon, item.glyph))
    {
        AddMenuItemError(item, L"图标格式无效：" + icon);
        item.glyph = 0;
    }

    if (command == L">")
    {
        item.action = MenuAction::Submenu;
    }
    else if (StartsWith(command, kShellCommandPrefix))
    {
        item.action = MenuAction::Open;
        item.value = Trim(command.substr(
            std::wstring_view(kShellCommandPrefix).size()));
    }
    else if (StartsWith(command, kCmdCommandPrefix))
    {
        item.action = MenuAction::Terminal;
        item.value = Trim(command.substr(
            std::wstring_view(kCmdCommandPrefix).size()));
    }
    else if (StartsWith(command, kKeyCommandPrefix))
    {
        item.action = MenuAction::Hotkey;
        item.value = Trim(command.substr(
            std::wstring_view(kKeyCommandPrefix).size()));
    }
    else if (StartsWith(command, kInternalCommandPrefix))
    {
        item.action = MenuAction::Builtin;
        item.value = Trim(command.substr(
            std::wstring_view(kInternalCommandPrefix).size()));
    }
    else
    {
        item.action = MenuAction::Run;
        item.value = command;
    }

    return item;
}

std::vector<MenuEntry> BuildMenuEntries()
{
    std::vector<RawMenuItem> configured;
    int emptyRun = 0;

    for (int i = 0; i < kMaxMenuItems; ++i)
    {
        PCWSTR raw = Wh_GetStringSetting(L"customItems[%d]", i);
        std::wstring line = raw ? raw : L"";
        if (raw)
        {
            Wh_FreeStringSetting(raw);
        }

        if (Trim(line).empty())
        {
            if (++emptyRun >= 3)
            {
                break;
            }
            continue;
        }

        emptyRun = 0;
        configured.push_back(ParseCustomItemLine(line, i));
    }

    for (RawMenuItem &item : configured)
    {
        if (item.error.empty())
        {
            ValidateMenuItem(item);
        }
    }

    std::vector<MenuEntry> entries;
    size_t index = 0;
    BuildMenuLevel(configured, index, -1, entries);
    return entries;
}
// ---------------------------------------------------------------------------
// 2.5 原生菜单项构建与注入
// ---------------------------------------------------------------------------
using MenuFlyoutItemBaseVector_Append_t =
    void(__cdecl *)(void *pThis, wuxc::MenuFlyoutItemBase const &item);
MenuFlyoutItemBaseVector_Append_t MenuFlyoutItemBaseVector_Append_Original;

wuxc::FontIcon CreateFluentIcon(wchar_t glyph)
{
    wuxc::FontIcon icon;
    icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
    icon.Glyph(winrt::hstring{std::wstring(1, glyph)});
    icon.FontSize(16);
    return icon;
}

// 递归构建一个菜单项，返回投影对象。
// entry.children 非空时构建子菜单容器（MenuFlyoutSubItem）；
// 分隔线、普通菜单项分别返回对应类型。
// nameBase 用于生成唯一 Name，子项用「父级名_序号」命名。
wuxc::MenuFlyoutItemBase MakeMenuEntryItem(const MenuEntry &entry,
                                           const std::wstring &nameBase)
{
    if (entry.kind == MenuEntryKind::Separator)
    {
        wuxc::MenuFlyoutSeparator separator;
        separator.Name(winrt::hstring{kSeparatorNamePrefix + nameBase});
        separator.Tag(winrt::box_value(winrt::hstring{
            kSeparatorNamePrefix + nameBase}));
        return separator;
    }

    if (entry.kind == MenuEntryKind::Warning)
    {
        wuxc::MenuFlyoutItem warning;
        warning.Name(winrt::hstring{kWarningNamePrefix + nameBase});
        warning.Text(winrt::hstring{entry.text});
        warning.IsEnabled(false);
        return warning;
    }

    // 子菜单容器
    if (entry.kind == MenuEntryKind::Submenu)
    {
        wuxc::MenuFlyoutSubItem subItem;
        subItem.Name(winrt::hstring{kItemNamePrefix + nameBase});
        subItem.Text(winrt::hstring{entry.text});

        if (entry.glyph)
        {
            subItem.Icon(CreateFluentIcon(entry.glyph));
        }

        auto subMenuItems = subItem.Items();

        for (size_t i = 0; i < entry.children.size(); i++)
        {
            subMenuItems.Append(MakeMenuEntryItem(
                entry.children[i], nameBase + L"_" + std::to_wstring(i)));
        }

        return subItem;
    }

    // 普通菜单项
    wuxc::MenuFlyoutItem item;
    item.Name(winrt::hstring{kItemNamePrefix + nameBase});
    item.Text(winrt::hstring{entry.text});
    item.Tag(winrt::box_value(winrt::hstring{entry.command}));

    if (entry.glyph)
    {
        item.Icon(CreateFluentIcon(entry.glyph));
    }

    item.Click(wux::RoutedEventHandler{&OnMenuEntryClick});
    return item;
}

void InjectMenuEntries(void *vectorThis)
{
    std::vector<MenuEntry> entries = BuildMenuEntries();

    if (entries.empty())
    {
        g_currentMenuInjected = true;
        Wh_Log(L"No enabled menu items to inject");
        return;
    }

    for (size_t i = 0; i < entries.size(); i++)
    {
        MenuFlyoutItemBaseVector_Append_Original(
            vectorThis,
            MakeMenuEntryItem(entries[i], std::to_wstring(i)));
    }

    g_currentMenuInjected = true;
    Wh_Log(L"Injected %d menu items", static_cast<int>(entries.size()));
}

// Newer Windows 11 builds can fill the menu without calling the Append
// wrapper. At that point the native items already exist, so insert the custom
// entries at the top of the MenuFlyout's item vector immediately before show.
void InjectMenuEntriesDirect(wuxc::MenuFlyout const &menu)
{
    auto items = menu.Items();
    if (!items)
    {
        return;
    }

    for (auto const &menuItem : items)
    {
        if (HasNamePrefix(menuItem, kItemNamePrefix) ||
            HasNamePrefix(menuItem, kWarningNamePrefix))
        {
            g_currentMenuInjected = true;
            return;
        }
    }

    std::vector<MenuEntry> entries = BuildMenuEntries();
    g_currentMenuInjected = true;

    if (entries.empty())
    {
        Wh_Log(L"No enabled menu items to inject");
        return;
    }

    for (size_t i = 0; i < entries.size(); ++i)
    {
        items.InsertAt(static_cast<uint32_t>(i),
                       MakeMenuEntryItem(entries[i], std::to_wstring(i)));
    }

    Wh_Log(L"Injected %d menu items before show",
           static_cast<int>(entries.size()));
}

// ---------------------------------------------------------------------------
// 2.6 任务栏菜单 Hook 回调与上下文状态
// ---------------------------------------------------------------------------
void __cdecl MenuFlyoutItemBaseVector_Append_Hook(
    void *pThis,
    wuxc::MenuFlyoutItemBase const &item)
{
    if (g_taskbarSettingsMenuDepth > 0 && !g_currentMenuInjected &&
        !g_unloading.load(std::memory_order_acquire))
    {
        try
        {
            if (!IsSeparator(item) && !HasNamePrefix(item, kItemNamePrefix) &&
                !HasNamePrefix(item, kSeparatorNamePrefix) &&
                !HasNamePrefix(item, kWarningNamePrefix))
            {
                InjectMenuEntries(pThis);
            }
        }
        catch (...)
        {
            Wh_Log(L"Taskbar menu injection failed; skipping injection");
        }
    }

    if (MenuFlyoutItemBaseVector_Append_Original)
    {
        MenuFlyoutItemBaseVector_Append_Original(pThis, item);
    }
}

using FlyoutBase_ShowAt_t =
    void(__cdecl *)(void *pThis,
                    wux::DependencyObject const &placementTarget,
                    wuxcp::FlyoutShowOptions const &showOptions);

FlyoutBase_ShowAt_t MenuFlyout_ShowAt_Original;
FlyoutBase_ShowAt_t FlyoutBase_ShowAt_Original;

void InjectBeforeMenuShow(void *pThis)
{
    if (g_taskbarSettingsMenuDepth <= 0 || g_currentMenuInjected ||
        g_unloading.load(std::memory_order_acquire))
    {
        return;
    }

    try
    {
        auto const &flyout =
            *reinterpret_cast<wuxcp::FlyoutBase const *>(pThis);
        if (auto menu = flyout.try_as<wuxc::MenuFlyout>())
        {
            InjectMenuEntriesDirect(menu);
        }
    }
    catch (...)
    {
        g_currentMenuInjected = false;
        Wh_Log(L"Taskbar menu injection before show failed");
    }
}

void __cdecl MenuFlyout_ShowAt_Hook(
    void *pThis,
    wux::DependencyObject const &placementTarget,
    wuxcp::FlyoutShowOptions const &showOptions)
{
    InjectBeforeMenuShow(pThis);
    MenuFlyout_ShowAt_Original(pThis, placementTarget, showOptions);
}

void __cdecl FlyoutBase_ShowAt_Hook(
    void *pThis,
    wux::DependencyObject const &placementTarget,
    wuxcp::FlyoutShowOptions const &showOptions)
{
    InjectBeforeMenuShow(pThis);
    FlyoutBase_ShowAt_Original(pThis, placementTarget, showOptions);
}

struct ScopedTaskbarSettingsMenuBuild
{
    bool outer = false;

    ScopedTaskbarSettingsMenuBuild()
    {
        outer = g_taskbarSettingsMenuDepth++ == 0;
        if (outer)
        {
            g_currentMenuInjected = false;
        }
    }

    ~ScopedTaskbarSettingsMenuBuild()
    {
        if (outer && !g_currentMenuInjected)
        {
            Wh_Log(L"Skipping injection: no menu item append observed");
        }

        g_taskbarSettingsMenuDepth--;
    }
};

using ContextMenus_ShowTaskbarSettingsContextMenu_t =
    void(__cdecl *)(wux::FrameworkElement const &target,
                    void *taskbarSettings,
                    wuxi::ContextRequestedEventArgs const &args,
                    unsigned long long options);
ContextMenus_ShowTaskbarSettingsContextMenu_t
    ContextMenus_ShowTaskbarSettingsContextMenu_Original;

void __cdecl ContextMenus_ShowTaskbarSettingsContextMenu_Hook(
    wux::FrameworkElement const &target,
    void *taskbarSettings,
    wuxi::ContextRequestedEventArgs const &args,
    unsigned long long options)
{
    ScopedTaskbarSettingsMenuBuild scopedBuild;

    ContextMenus_ShowTaskbarSettingsContextMenu_Original(
        target, taskbarSettings, args, options);
}

// Newer Windows 11 builds removed the TaskbarSettings parameter.
using ContextMenus_ShowTaskbarSettingsContextMenuNoSettings_t =
    void(__cdecl *)(wux::FrameworkElement const &target,
                    wuxi::ContextRequestedEventArgs const &args,
                    unsigned long long options);
ContextMenus_ShowTaskbarSettingsContextMenuNoSettings_t
    ContextMenus_ShowTaskbarSettingsContextMenuNoSettings_Original;

void __cdecl ContextMenus_ShowTaskbarSettingsContextMenuNoSettings_Hook(
    wux::FrameworkElement const &target,
    wuxi::ContextRequestedEventArgs const &args,
    unsigned long long options)
{
    ScopedTaskbarSettingsMenuBuild scopedBuild;

    ContextMenus_ShowTaskbarSettingsContextMenuNoSettings_Original(
        target, args, options);
}
#pragma endregion // 区域 2

#pragma region 区域 3｜命令运行与分发基础设施
// 只负责通用执行能力：启动进程、发送快捷键、分发命令与异步回调。

// ---------------------------------------------------------------------------
// 3.1 外部进程启动
// ---------------------------------------------------------------------------
bool RunDetachedCommandLine(const std::wstring &commandLine, bool showWindow)
{
    if (commandLine.empty())
    {
        return false;
    }

    std::wstring mutableCommandLine = commandLine;

    STARTUPINFOW si = {};
    si.cb = sizeof(si);

    DWORD flags = CREATE_NEW_PROCESS_GROUP;

    if (!showWindow)
    {
        si.dwFlags = STARTF_USESHOWWINDOW;
        si.wShowWindow = SW_HIDE;
        flags |= CREATE_NO_WINDOW;
    }

    PROCESS_INFORMATION pi = {};

    if (!CreateProcessW(nullptr, &mutableCommandLine[0], nullptr, nullptr,
                        FALSE, flags, nullptr, nullptr, &si, &pi))
    {
        Wh_Log(L"CreateProcessW failed: %lu (%s)", GetLastError(),
               commandLine.c_str());
        return false;
    }

    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return true;
}

// ---------------------------------------------------------------------------
// 3.2 快捷键发送
// ---------------------------------------------------------------------------
bool SendHotkeySequence(const HotkeySpec &hotkey)
{
    struct ModifierKey
    {
        std::uint32_t flag;
        WORD vk;
        bool extended;
    };
    static const ModifierKey kModifiers[] = {
        {kHotkeyCtrl, VK_LCONTROL, false},
        {kHotkeyAlt, VK_LMENU, false},
        {kHotkeyShift, VK_LSHIFT, false},
        {kHotkeyWin, VK_LWIN, true},
    };

    // 最多 4 个修饰键按下 + 主键按下/抬起 + 4 个修饰键抬起。
    std::array<INPUT, 10> inputs = {};
    size_t inputCount = 0;
    auto addKey = [&](WORD vk, bool extended, bool keyUp)
    {
        INPUT input = {};
        input.type = INPUT_KEYBOARD;
        input.ki.wVk = vk;
        input.ki.dwFlags = (extended ? KEYEVENTF_EXTENDEDKEY : 0) |
                           (keyUp ? KEYEVENTF_KEYUP : 0);
        inputs[inputCount++] = input;
    };

    for (const auto &modifier : kModifiers)
    {
        if (hotkey.modifiers & modifier.flag)
        {
            addKey(modifier.vk, modifier.extended, false);
        }
    }
    addKey(hotkey.vk, hotkey.extended, false);
    addKey(hotkey.vk, hotkey.extended, true);
    for (auto it = std::rbegin(kModifiers); it != std::rend(kModifiers);
         ++it)
    {
        if (hotkey.modifiers & it->flag)
        {
            addKey(it->vk, it->extended, true);
        }
    }

    UINT sent = SendInput(static_cast<UINT>(inputCount), inputs.data(),
                          sizeof(INPUT));
    if (sent != inputCount)
    {
        Wh_Log(L"SendInput failed: sent %u of %zu (error %lu)", sent,
               inputCount, GetLastError());
        return false;
    }

    return true;
}

// ---------------------------------------------------------------------------
// 3.3 命令识别与分发
// ---------------------------------------------------------------------------
void RunExternalCommand(const std::wstring &command)
{
    if (command.empty())
    {
        return;
    }

    // 是已存在的文件路径：直接以正常窗口启动
    if (GetFileAttributesW(command.c_str()) != INVALID_FILE_ATTRIBUTES)
    {
        RunDetachedCommandLine(L"\"" + command + L"\"", true);
        return;
    }

    // 单一命令名（无空格/重定向/管道，如 notepad.exe）：交给系统在 PATH 中搜索并正常显示
    bool simpleCommand = true;

    for (wchar_t ch : command)
    {
        if (ch == L' ' || ch == L'\t' || ch == L'|' || ch == L'&' ||
            ch == L'>' || ch == L'<' || ch == L'=' || ch == L'^')
        {
            simpleCommand = false;
            break;
        }
    }

    if (simpleCommand)
    {
        RunDetachedCommandLine(command, true);
        return;
    }

    // 其余按命令行处理（隐藏控制台窗口）
    RunDetachedCommandLine(L"cmd.exe /d /c " + command, false);
}

void RunShellTarget(const std::wstring &target)
{
    if (target.empty())
    {
        return;
    }

    std::wstring resolved = target;

    // 不含 scheme（冒号）时视为已知文件夹别名（如 Downloads、Documents），交给 ShellExecute 需补上 shell: 前缀才能识别
    if (resolved.find(L':') == std::wstring::npos)
    {
        resolved = L"shell:" + resolved;
    }

    INT_PTR result = reinterpret_cast<INT_PTR>(ShellExecuteW(
        nullptr, L"open", resolved.c_str(), nullptr, nullptr, SW_SHOWNORMAL));

    if (result <= 32)
    {
        Wh_Log(L"ShellExecuteW failed: %d (%s)", static_cast<int>(result),
               target.c_str());
    }
}

void ExecuteEntryCommand(const std::wstring &command)
{
    if (command.empty())
    {
        return;
    }

    if (StartsWith(command, kShellCommandPrefix))
    {
        RunShellTarget(
            Trim(command.substr(std::wstring_view(kShellCommandPrefix).size())));
        return;
    }

    // cmd: 打开可见的命令行窗口执行，/k 使窗口执行后保持，便于查看输出
    if (StartsWith(command, kCmdCommandPrefix))
    {
        RunDetachedCommandLine(
            L"cmd.exe /k " +
                Trim(command.substr(std::wstring_view(kCmdCommandPrefix).size())),
            true);
        return;
    }

    // key: 向当前前台窗口发送快捷键组合，如 key:ctrl+shift+esc / key:win+e
    if (StartsWith(command, kKeyCommandPrefix))
    {
        HotkeySpec hotkey;
        std::wstring error;
        if (!ParseHotkeySequence(
                Trim(command.substr(std::wstring_view(kKeyCommandPrefix).size())),
                hotkey, &error))
        {
            Wh_Log(L"Invalid hotkey: %s", error.c_str());
            return;
        }
        SendHotkeySequence(hotkey);
        return;
    }

    if (StartsWith(command, kInternalCommandPrefix))
    {
        std::wstring name = Trim(command.substr(
            std::wstring_view(kInternalCommandPrefix).size()));
        if (!ExecuteBuiltinCommand(name))
        {
            Wh_Log(L"Unknown built-in command: %s", command.c_str());
        }

        return;
    }

    RunExternalCommand(command);
}

// ---------------------------------------------------------------------------
// 3.4 异步命令执行
// ---------------------------------------------------------------------------
struct AsyncCommandPayload
{
    std::wstring command;
};

// Cleanup group lets Wh_ModUninit wait for submitted callbacks before
// Windhawk unmaps the DLL. The SRW lock closes the submit/drain race.
SRWLOCK g_threadpoolLock = SRWLOCK_INIT;
TP_CALLBACK_ENVIRON g_threadpoolEnvironment = {};
PTP_CLEANUP_GROUP g_threadpoolCleanupGroup = nullptr;

VOID CALLBACK AsyncCommandCallback(PTP_CALLBACK_INSTANCE, PVOID param)
{
    auto payload = static_cast<AsyncCommandPayload *>(param);
    std::wstring command = std::move(payload->command);
    delete payload;

    ExecuteEntryCommand(command);
}

void RunCommandAsync(const std::wstring &command)
{
    auto payload = new AsyncCommandPayload{command};

    bool submitted = false;
    bool unloading = false;

    AcquireSRWLockShared(&g_threadpoolLock);
    unloading = g_unloading.load(std::memory_order_acquire);
    if (!unloading && g_threadpoolCleanupGroup)
    {
        submitted = TrySubmitThreadpoolCallback(
                        AsyncCommandCallback, payload,
                        &g_threadpoolEnvironment) != FALSE;
    }
    ReleaseSRWLockShared(&g_threadpoolLock);

    if (!submitted)
    {
        delete payload;
        if (!unloading)
        {
            ExecuteEntryCommand(command);
        }
    }
}

// ---------------------------------------------------------------------------
// 3.5 菜单项点击回调
// ---------------------------------------------------------------------------
void OnMenuEntryClick(wf::IInspectable const &sender,
                      wux::RoutedEventArgs const &)
{
    try
    {
        auto item = sender.try_as<wuxc::MenuFlyoutItem>();
        if (!item)
        {
            return;
        }

        auto tag = item.Tag();
        if (!tag)
        {
            return;
        }

        std::wstring command{std::wstring_view{
            winrt::unbox_value<winrt::hstring>(tag)}};

        RunCommandAsync(command);
    }
    catch (...)
    {
        Wh_Log(L"Menu item click failed");
    }
}
#pragma endregion // 区域 3

#pragma region 区域 4｜内置命令区
// 所有 wh: 内置命令在这里独立注册和实现。新增内置命令只需扩展本区域。

// ---------------------------------------------------------------------------
// 4.1 内置命令注册表（扩展入口）
// ---------------------------------------------------------------------------
using BuiltinCommandHandler = void (*)(const std::wstring &parameter);

struct BuiltinCommandRegistration
{
    const wchar_t *name;
    BuiltinCommandHandler handler;
    const wchar_t *parameter;
};

void ExecuteThemeBuiltin(const std::wstring &action);

static constexpr BuiltinCommandRegistration kBuiltinCommands[] = {
    {L"toggle-theme", ExecuteThemeBuiltin, L"toggle"},
    {L"toggle-theme-system", ExecuteThemeBuiltin, L"toggle-system"},
    {L"toggle-theme-apps", ExecuteThemeBuiltin, L"toggle-apps"},
    {L"theme-light", ExecuteThemeBuiltin, L"light"},
    {L"theme-dark", ExecuteThemeBuiltin, L"dark"},
    {L"theme-system-light", ExecuteThemeBuiltin, L"light-system"},
    {L"theme-system-dark", ExecuteThemeBuiltin, L"dark-system"},
    {L"theme-apps-light", ExecuteThemeBuiltin, L"light-apps"},
    {L"theme-apps-dark", ExecuteThemeBuiltin, L"dark-apps"},
};

const BuiltinCommandRegistration *FindBuiltinCommand(
    const std::wstring &name)
{
    for (const auto &registration : kBuiltinCommands)
    {
        if (name == registration.name)
        {
            return &registration;
        }
    }

    return nullptr;
}

bool IsBuiltinCommandSupported(const std::wstring &name)
{
    return FindBuiltinCommand(name) != nullptr;
}

bool ExecuteBuiltinCommand(const std::wstring &name)
{
    const BuiltinCommandRegistration *registration =
        FindBuiltinCommand(name);
    if (!registration)
    {
        return false;
    }

    registration->handler(registration->parameter);
    return true;
}

// ---------------------------------------------------------------------------
// 4.2 Windows 主题命令（主题内部功能集中在这里）
// ---------------------------------------------------------------------------
static constexpr wchar_t kPersonalizeKey[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";

enum class ThemeTarget
{
    Both,
    System,
    Apps,
};

DWORD ReadDwordValue(const wchar_t *valueName, DWORD fallback)
{
    DWORD value = 0;
    DWORD size = sizeof(value);
    DWORD type = 0;

    if (RegGetValueW(HKEY_CURRENT_USER, kPersonalizeKey, valueName,
                     RRF_RT_REG_DWORD, &type, &value, &size) != ERROR_SUCCESS)
    {
        return fallback;
    }

    return value;
}

bool WriteThemeValues(ThemeTarget target, DWORD value)
{
    HKEY key = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, kPersonalizeKey, 0, nullptr, 0,
                        KEY_SET_VALUE, nullptr, &key, nullptr) != ERROR_SUCCESS)
    {
        return false;
    }

    bool systemApplied = false;
    bool appsApplied = false;

    if (target == ThemeTarget::Both || target == ThemeTarget::System)
    {
        systemApplied =
            RegSetValueExW(key, L"SystemUsesLightTheme", 0, REG_DWORD,
                           reinterpret_cast<const BYTE *>(&value),
                           sizeof(value)) == ERROR_SUCCESS;
    }

    if (target == ThemeTarget::Both || target == ThemeTarget::Apps)
    {
        appsApplied =
            RegSetValueExW(key, L"AppsUseLightTheme", 0, REG_DWORD,
                           reinterpret_cast<const BYTE *>(&value),
                           sizeof(value)) == ERROR_SUCCESS;
    }

    RegCloseKey(key);
    return systemApplied || appsApplied;
}

void NotifyImmersiveColorSet()
{
    SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0,
                        reinterpret_cast<LPARAM>(L"ImmersiveColorSet"),
                        SMTO_ABORTIFHUNG, 2000, nullptr);
}

bool ToggleTheme(ThemeTarget target)
{
    const wchar_t *baseValueName = target == ThemeTarget::Apps
                                       ? L"AppsUseLightTheme"
                                       : L"SystemUsesLightTheme";

    DWORD current = ReadDwordValue(baseValueName, 1);
    DWORD next = current ? 0 : 1;
    bool applied = WriteThemeValues(target, next);

    Wh_Log(L"Toggle theme -> %lu (%s)", next, applied ? L"ok" : L"failed");
    if (applied)
    {
        NotifyImmersiveColorSet();
    }

    return applied;
}

bool ApplyTheme(ThemeTarget target, bool light)
{
    DWORD value = light ? 1 : 0;
    bool applied = WriteThemeValues(target, value);

    Wh_Log(L"Apply theme target=%d %s (%s)", static_cast<int>(target),
           light ? L"light" : L"dark", applied ? L"ok" : L"failed");
    if (applied)
    {
        NotifyImmersiveColorSet();
    }

    return applied;
}

void ExecuteThemeBuiltin(const std::wstring &action)
{
    if (action == L"toggle")
    {
        ToggleTheme(ThemeTarget::Both);
    }
    else if (action == L"toggle-system")
    {
        ToggleTheme(ThemeTarget::System);
    }
    else if (action == L"toggle-apps")
    {
        ToggleTheme(ThemeTarget::Apps);
    }
    else if (action == L"light")
    {
        ApplyTheme(ThemeTarget::Both, true);
    }
    else if (action == L"dark")
    {
        ApplyTheme(ThemeTarget::Both, false);
    }
    else if (action == L"light-system")
    {
        ApplyTheme(ThemeTarget::System, true);
    }
    else if (action == L"dark-system")
    {
        ApplyTheme(ThemeTarget::System, false);
    }
    else if (action == L"light-apps")
    {
        ApplyTheme(ThemeTarget::Apps, true);
    }
    else if (action == L"dark-apps")
    {
        ApplyTheme(ThemeTarget::Apps, false);
    }
}
#pragma endregion // 区域 4

#pragma region 区域 5｜模组加载区
// 识别任务栏模块，安装符号 Hook，并实现 Windhawk 生命周期入口。

// ---------------------------------------------------------------------------
// 5.1 系统版本与任务栏模块信息
// ---------------------------------------------------------------------------
std::atomic<bool> g_taskbarViewModuleHooked = false;

using RtlGetVersion_t = LONG(WINAPI *)(OSVERSIONINFOW *versionInfo);

DWORD GetWindowsBuild()
{
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    auto rtlGetVersion = ntdll ? reinterpret_cast<RtlGetVersion_t>(
                                     GetProcAddress(ntdll, "RtlGetVersion"))
                               : nullptr;
    if (!rtlGetVersion)
    {
        return 0;
    }

    OSVERSIONINFOW versionInfo = {};
    versionInfo.dwOSVersionInfoSize = sizeof(versionInfo);

    if (rtlGetVersion(&versionInfo) != 0)
    {
        return 0;
    }

    Wh_Log(L"Windows version: %lu.%lu.%lu", versionInfo.dwMajorVersion,
           versionInfo.dwMinorVersion, versionInfo.dwBuildNumber);

    return versionInfo.dwBuildNumber;
}

HMODULE GetTaskbarViewModuleHandle()
{
    HMODULE module = GetModuleHandleW(L"Taskbar.View.dll");
    if (!module)
    {
        module = GetModuleHandleW(L"ExplorerExtensions.dll");
    }

    return module;
}

// ---------------------------------------------------------------------------
// 5.2 符号查找与 Hook 安装
// ---------------------------------------------------------------------------
bool HookTaskbarViewDllSymbols(HMODULE module)
{
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {
                LR"(void __cdecl winrt::Taskbar::implementation::ContextMenus::ShowTaskbarSettingsContextMenu(struct winrt::Windows::UI::Xaml::FrameworkElement const &,struct winrt::WindowsUdk::UI::Shell::TaskbarSettings const &,struct winrt::Windows::UI::Xaml::Input::ContextRequestedEventArgs const &,unsigned __int64))",
            },
            &ContextMenus_ShowTaskbarSettingsContextMenu_Original,
            ContextMenus_ShowTaskbarSettingsContextMenu_Hook,
            true,  // optional: only one of the two overloads exists
        },
        {
            {
                LR"(void __cdecl winrt::Taskbar::implementation::ContextMenus::ShowTaskbarSettingsContextMenu(struct winrt::Windows::UI::Xaml::FrameworkElement const &,struct winrt::Windows::UI::Xaml::Input::ContextRequestedEventArgs const &,unsigned __int64))",
            },
            &ContextMenus_ShowTaskbarSettingsContextMenuNoSettings_Original,
            ContextMenus_ShowTaskbarSettingsContextMenuNoSettings_Hook,
            true,  // optional: newer Windows 11 builds only
        },
        {
            {
                LR"(public: __cdecl winrt::impl::consume_Windows_Foundation_Collections_IVector<struct winrt::Windows::Foundation::Collections::IVector<struct winrt::Windows::UI::Xaml::Controls::MenuFlyoutItemBase>,struct winrt::Windows::UI::Xaml::Controls::MenuFlyoutItemBase>::Append(struct winrt::Windows::UI::Xaml::Controls::MenuFlyoutItemBase const &)const )",
            },
            &MenuFlyoutItemBaseVector_Append_Original,
            MenuFlyoutItemBaseVector_Append_Hook,
            true,  // optional: may be unused on newer builds
        },
        {
            {
                LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_Controls_Primitives_IFlyoutBase5<struct winrt::Windows::UI::Xaml::Controls::MenuFlyout>::ShowAt(struct winrt::Windows::UI::Xaml::DependencyObject const &,struct winrt::Windows::UI::Xaml::Controls::Primitives::FlyoutShowOptions const &)const )",
            },
            &MenuFlyout_ShowAt_Original,
            MenuFlyout_ShowAt_Hook,
            true,  // optional: newer Windows 11 builds only
        },
        {
            {
                LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_Controls_Primitives_IFlyoutBase5<struct winrt::Windows::UI::Xaml::Controls::Primitives::FlyoutBase>::ShowAt(struct winrt::Windows::UI::Xaml::DependencyObject const &,struct winrt::Windows::UI::Xaml::Controls::Primitives::FlyoutShowOptions const &)const )",
            },
            &FlyoutBase_ShowAt_Original,
            FlyoutBase_ShowAt_Hook,
            true,  // optional: newer Windows 11 builds only
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks)))
    {
        Wh_Log(L"Skipping injection: missing symbols");
        return false;
    }

    if (!ContextMenus_ShowTaskbarSettingsContextMenu_Original &&
        !ContextMenus_ShowTaskbarSettingsContextMenuNoSettings_Original)
    {
        Wh_Log(L"No supported taskbar context menu entry point found");
        return false;
    }

    if (!MenuFlyoutItemBaseVector_Append_Original &&
        !MenuFlyout_ShowAt_Original && !FlyoutBase_ShowAt_Original)
    {
        Wh_Log(L"No supported taskbar menu injection point found");
        return false;
    }

    Wh_Log(L"Hook installed: taskbar context menu");

    return true;
}

void HandleLoadedModuleIfTaskbarView(HMODULE module,
                                     LPCWSTR loadedFileName,
                                     bool applyHookOperations)
{
    if (!module ||
        g_taskbarViewModuleHooked.load(std::memory_order_acquire))
    {
        return;
    }

    if (GetTaskbarViewModuleHandle() != module)
    {
        return;
    }

    if (g_taskbarViewModuleHooked.exchange(true,
                                           std::memory_order_acq_rel))
    {
        return;
    }

    Wh_Log(L"Taskbar module loaded via LoadLibraryExW: %s",
           loadedFileName ? loadedFileName : L"<null>");

    if (HookTaskbarViewDllSymbols(module))
    {
        if (applyHookOperations)
        {
            Wh_ApplyHookOperations();
        }
    }
    else
    {
        Wh_Log(L"Skipping injection: unsupported build or missing symbols");
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags)
{
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);

    if (module &&
        !g_taskbarViewModuleHooked.load(std::memory_order_acquire))
    {
        HandleLoadedModuleIfTaskbarView(module, lpLibFileName, true);
    }

    return module;
}

// ---------------------------------------------------------------------------
// 5.3 Windhawk 生命周期入口
// ---------------------------------------------------------------------------
BOOL Wh_ModInit()
{
    Wh_Log(L"Init");

    g_unloading.store(false, std::memory_order_release);
    InitializeThreadpoolEnvironment(&g_threadpoolEnvironment);
    PTP_CLEANUP_GROUP cleanupGroup = CreateThreadpoolCleanupGroup();
    if (cleanupGroup)
    {
        SetThreadpoolCallbackCleanupGroup(&g_threadpoolEnvironment,
                                          cleanupGroup, nullptr);
        AcquireSRWLockExclusive(&g_threadpoolLock);
        g_threadpoolCleanupGroup = cleanupGroup;
        ReleaseSRWLockExclusive(&g_threadpoolLock);
    }
    else
    {
        Wh_Log(L"CreateThreadpoolCleanupGroup failed: %lu", GetLastError());
    }

    DWORD build = GetWindowsBuild();
    if (build && build < 22000)
    {
        Wh_Log(L"Skipping injection: unsupported build %lu", build);
        return TRUE;
    }

    if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle())
    {
        if (!HookTaskbarViewDllSymbols(taskbarViewModule))
        {
            Wh_Log(L"Skipping injection: missing symbols");
            return TRUE;
        }

        g_taskbarViewModuleHooked.store(true, std::memory_order_release);
        Wh_Log(L"Taskbar view module already loaded; loader hook skipped");
        return TRUE;
    }

    Wh_Log(L"Taskbar view module not loaded yet");

    HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
    auto loadLibraryExW = kernelBase ? reinterpret_cast<LoadLibraryExW_t>(
                                           GetProcAddress(kernelBase,
                                                          "LoadLibraryExW"))
                                     : nullptr;
    if (!loadLibraryExW)
    {
        Wh_Log(L"LoadLibraryExW not found; hook not installed");
        return TRUE;
    }

    if (WindhawkUtils::SetFunctionHook(loadLibraryExW, LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original))
    {
        Wh_Log(L"Hook installed: LoadLibraryExW");
    }
    else
    {
        Wh_Log(L"LoadLibraryExW hook install failed");
    }

    return TRUE;
}

void Wh_ModAfterInit()
{
    Wh_Log(L"AfterInit");

    if (!g_taskbarViewModuleHooked.load(std::memory_order_acquire))
    {
        if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle())
        {
            if (!g_taskbarViewModuleHooked.exchange(
                    true, std::memory_order_acq_rel))
            {
                Wh_Log(L"Taskbar view module found after init");

                if (HookTaskbarViewDllSymbols(taskbarViewModule))
                {
                    Wh_ApplyHookOperations();
                }
                else
                {
                    Wh_Log(L"Skipping injection: missing symbols");
                }
            }
        }
    }
}

void Wh_ModSettingsChanged()
{
    Wh_Log(L"Settings changed; menu items are rebuilt on next menu open");
}

void Wh_ModBeforeUninit()
{
    g_unloading.store(true, std::memory_order_release);
}

void Wh_ModUninit()
{
    Wh_Log(L"Uninit");

    g_unloading.store(true, std::memory_order_release);

    PTP_CLEANUP_GROUP cleanupGroup = nullptr;
    AcquireSRWLockExclusive(&g_threadpoolLock);
    cleanupGroup = g_threadpoolCleanupGroup;
    g_threadpoolCleanupGroup = nullptr;
    ReleaseSRWLockExclusive(&g_threadpoolLock);

    if (cleanupGroup)
    {
        CloseThreadpoolCleanupGroupMembers(cleanupGroup, FALSE, nullptr);
        CloseThreadpoolCleanupGroup(cleanupGroup);
        DestroyThreadpoolEnvironment(&g_threadpoolEnvironment);
        Wh_Log(L"Thread pool callbacks drained");
    }
}
#pragma endregion // 区域 5

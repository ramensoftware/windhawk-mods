// ==WindhawkMod==
// @id              winx-menu-editor
// @name            Win+X Menu Editor
// @name:zh-CN      Win+X 菜单编辑器
// @description     Customize the native Windows 11 Win+X menu with an ordered list, custom commands (including Windows Terminal PowerShell & Admin presets), and power submenu controls
// @description:zh-CN 使用有序列表自定义 Windows 11 原版 Win+X 菜单：上下调整顺序、隐藏或重命名原生项，自由添加自定义程序（预置 Windows 终端版 PowerShell 及管理员项）与分隔线，并可定制电源子菜单
// @version         1.0.0
// @author          unfly93
// @github          https://github.com/unfly93
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -DWIN32_LEAN_AND_MEAN -lcomctl32 -lruntimeobject -lole32 -loleaut32 -lshell32 -lshlwapi -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Win+X Menu Editor

Customize the native Windows 11 **Win+X** menu (right-click the Start button)
with a compact, Visual-mode-friendly configuration layout.

![Win+X Menu Editor preview](https://raw.githubusercontent.com/unfly93/winx-menu-editor/main/preview.png)

## How it differs from Quick Link Menu

`Quick Link Menu` focuses on offering a built-in catalog of shortcuts while
keeping the stock Windows menu structure and order. **Win+X Menu Editor** is
designed as a free-form layout and custom command-line editor:

- **Full-menu reordering:** Freely reorder, hide, or insert separators anywhere
  across all native Win+X items and custom commands.
- **Arbitrary custom commands:** Launch any executable, `.msc`, `.cpl`, URI, or
  command with custom arguments, working directory, optional UAC elevation, and
  optional `&` access keys (e.g. launching Windows PowerShell inside Windows
  Terminal).
- **Native item renaming:** Override display labels of individual stock items
  while preserving their native access keys (or assigning a new one with `&`)
  and leaving unmodified items native.
- **Lossless stock restoration:** Reinsert deleted native items back into their
  original Windows 11 positions without removing or displacing custom commands.

## Features

- **Unified ordering (`menuOrder`).** Reorder native items, separators, and
  custom commands in one list using up/down arrows, or remove a row to hide it.
  Custom commands are matched directly by **Display name** (no slot numbers to
  cross-reference, and no fixed 10-slot cap). Because matching uses the
  normalized Display name, renaming a custom command without updating its
  `menuOrder` entry detaches that row and falls back to auto-appending the
  enabled command at the bottom of the menu.
- **Windows Terminal PowerShell presets.** Includes ready-to-enable
  **Windows PowerShell** and **Windows PowerShell (Admin)** presets targeting
  Windows Terminal's built-in profile GUID
  (`wt.exe -p "{61c54bbd-c2c6-5271-96e7-009a87ff44bf}"`) so they keep working
  even if the profile is renamed. Both are disabled by default to avoid
  duplicating the stock Terminal entries on a fresh Windows 11 install; enable
  either preset in **Custom commands** to show it right below Terminal (Admin).
- **Access key (`&`) support.** Renamed stock items automatically keep their
  native Win+X access keys unless overridden with `&`, and custom commands can
  define access keys by prefixing a letter with `&` (use `&&` for a literal `&`).
- **Automatic fallback & lossless stock restoration.**
  - Any enabled command in `customItems` omitted from `menuOrder` is
    automatically appended to the end of the menu so nothing is silently lost.
  - Enable **Restore removed stock items (keep custom items)**
    (`restoreMissingStockItems`) under **General settings** to automatically
    reinsert deleted native Win+X items at their original Windows 11 positions
    without removing or displacing your custom commands.
- **Native fidelity & safe restore.** Unmodified stock items reuse the original
  XAML elements (preserving native access keys, system display language, and
  dynamic *Update and shut down* items). When the menu closes, the original
  Win+X menu is restored cleanly.
- **Optional power submenu & stock renames.** Customize the *Shut down or sign
  out* submenu (including an optional *Lock* action) or rename specific stock
  items without cluttering the main layout.

## Usage

1. Install or compile this mod in [Windhawk](https://windhawk.net/).
2. Open the mod's **Settings** tab.
3. Configure your commands under **Custom commands**, and use **Win+X menu
   order** to reorder, hide, or insert native items, separators, and **Custom
   command** rows (by entering the matching Display name). Changes take effect
   immediately without restarting Explorer.

## Compatibility

Requires Windows 11 (x64; ARM64 untested) with the standard XAML Win+X menu. Mods that replace the Windows 11 Win+X menu with the legacy Windows 10 Win32 menu, as well as **Quick Link Menu** (quick-link-menu), are incompatible (both hook FlyoutBase::ShowAt and rewrite the same Win+X menu). Compatible with Windhawk 1.7.3+ (uses `#! $showIf` / `#! $hideIf`
compatibility annotations that activate automatically on Windhawk 2.0+).

## Credits

- Based on `Quick_Link_Menu` from [CTravkin/DSN_Windhawk_Mods](https://github.com/CTravkin/DSN_Windhawk_Mods).
- Licensed under the MIT License.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- menuOrder:
  - - item: installedApps
      $name: "Menu item"
      $name:zh-CN: "菜单项"
      $options:
        - installedApps: "Installed apps"
        - mobilityCenter: "Mobility Center (laptops only)"
        - powerOptions: "Power Options"
        - eventViewer: "Event Viewer"
        - system: "System"
        - deviceManager: "Device Manager"
        - networkConnections: "Network Connections"
        - diskManagement: "Disk Management"
        - computerManagement: "Computer Management"
        - terminal: "Terminal"
        - terminalAdmin: "Terminal (Admin)"
        - taskManager: "Task Manager"
        - settings: "Settings"
        - fileExplorer: "File Explorer"
        - search: "Search"
        - run: "Run"
        - powerMenu: "Shut down or sign out (submenu)"
        - desktop: "Desktop"
        - separator: "──────── Separator ────────"
        - custom: "Custom command (match by name)"
      $options:zh-CN:
        - installedApps: "已安装的应用"
        - mobilityCenter: "移动中心（仅部分笔记本）"
        - powerOptions: "电源选项"
        - eventViewer: "事件查看器"
        - system: "系统"
        - deviceManager: "设备管理器"
        - networkConnections: "网络连接"
        - diskManagement: "磁盘管理"
        - computerManagement: "计算机管理"
        - terminal: "终端"
        - terminalAdmin: "终端 (管理员)"
        - taskManager: "任务管理器"
        - settings: "设置"
        - fileExplorer: "文件资源管理器"
        - search: "搜索"
        - run: "运行"
        - powerMenu: "关机或注销（子菜单）"
        - desktop: "桌面"
        - separator: "──────── 分隔线 ────────"
        - custom: "自定义程序（按名称匹配）"
    - customName: ""
      $name: "Custom command name"
      $name:zh-CN: "自定义程序名称"
      $description: "Only used when Menu item is set to Custom command. Enter the Display name from Custom commands below (case-insensitive; & access-key markers are ignored). If you rename a custom command later, update this field too or it will detach and auto-append at the bottom"
      $description:zh-CN: "仅在上方选为“自定义程序”时填写，需与下方“自定义程序列表”中的显示名称一致（不区分大小写，自动忽略 & 快捷键标记）。若后续修改了该自定义程序的显示名称，需同步更新此处，否则会脱离当前位置并自动追加到菜单末尾"
      #! $showIf: {item: custom}
  - - item: mobilityCenter
    - customName: ""
  - - item: powerOptions
    - customName: ""
  - - item: eventViewer
    - customName: ""
  - - item: system
    - customName: ""
  - - item: deviceManager
    - customName: ""
  - - item: networkConnections
    - customName: ""
  - - item: diskManagement
    - customName: ""
  - - item: computerManagement
    - customName: ""
  - - item: terminal
    - customName: ""
  - - item: terminalAdmin
    - customName: ""
  - - item: custom
    - customName: "Windows PowerShell"
  - - item: custom
    - customName: "Windows PowerShell (Admin)"
  - - item: separator
    - customName: ""
  - - item: taskManager
    - customName: ""
  - - item: settings
    - customName: ""
  - - item: fileExplorer
    - customName: ""
  - - item: search
    - customName: ""
  - - item: run
    - customName: ""
  - - item: separator
    - customName: ""
  - - item: powerMenu
    - customName: ""
  - - item: desktop
    - customName: ""
  $name: "Win+X menu order"
  $name:zh-CN: "Win+X 菜单显示与顺序"
  $description: "Ordered list controlling what appears in Win+X and in what order. Remove a row to hide it; use up/down to reorder; pick Custom command and enter its Display name to place any entry from Custom commands below"
  $description:zh-CN: "每一项对应 Win+X 中的一行，直接上下移动调顺序、删除即隐藏；选为“自定义程序”并填写对应名称，即可将下方任意自定义程序排到此处"

- customItems:
  - - enabled: false
      $name: "Enabled"
      $name:zh-CN: "启用"
    - name: "Windows PowerShell"
      $name: "Display name"
      $name:zh-CN: "显示名称"
      $description: "Menu label. Prefix a letter with & to set a Win+X access key (e.g. 'Windows &PowerShell'; use && for a literal &). Note: menuOrder matches by this name—if you rename it, update the matching menuOrder entry too or it will auto-append at the bottom"
      $description:zh-CN: "菜单显示文字；在字母前加 & 可设置 Win+X 快捷键（如 'Windows &PowerShell' 或 '终端 (&P)'，两个 && 表示字面 &）。注意：上方排序列表按此名称匹配，改名后需同步更新对应行，否则会自动追加到菜单末尾"
      #! $showIf: {enabled: true}
    - target: "wt.exe"
      $name: "Target path / command / URI"
      $name:zh-CN: "目标路径 / 命令 / URI"
      $description: "Supports exe, msc, cpl, lnk, folder paths, ms-settings: URIs, and environment variables"
      $description:zh-CN: "支持 exe、msc、cpl、lnk、文件夹、ms-settings: URI 及环境变量"
      #! $showIf: {enabled: true}
    - arguments: '-p "{61c54bbd-c2c6-5271-96e7-009a87ff44bf}"'
      $name: "Arguments"
      $name:zh-CN: "启动参数"
      #! $showIf: {enabled: true}
    - workingDirectory: ""
      $name: "Working directory (optional)"
      $name:zh-CN: "起始工作目录（可选）"
      $description: "Optional starting directory. Has no effect on wt.exe; for Windows Terminal pass -d \"<path>\" in Arguments instead"
      $description:zh-CN: "可选的起始工作目录。对 wt.exe 无效，Windows 终端请在启动参数中使用 -d \"<路径>\""
      #! $showIf: {enabled: true}
    - runAsAdmin: false
      $name: "Run as administrator"
      $name:zh-CN: "以管理员身份运行"
      $description: "Launches elevated via UAC (runas)"
      $description:zh-CN: "开启后通过 UAC 提权（runas）启动"
      #! $showIf: {enabled: true}
  - - enabled: false
    - name: "Windows PowerShell (Admin)"
    - target: "wt.exe"
    - arguments: '-p "{61c54bbd-c2c6-5271-96e7-009a87ff44bf}"'
    - workingDirectory: ""
    - runAsAdmin: true
  $name: "Custom commands"
  $name:zh-CN: "自定义程序列表"
  $description: "Matched by Display name in Win+X menu order above. Enabled items omitted from menuOrder are automatically appended at the bottom. Both PowerShell presets are off by default; enable them to show them below Terminal (Admin)"
  $description:zh-CN: "通过显示名称与上方排序列表中的“自定义程序”行匹配；已启用但未加入排序列表的项会自动追加到菜单末尾。预置的两个 PowerShell 项默认关闭，勾选启用即可显示在终端 (管理员) 下方"

- powerSubmenu:
  - customize: false
    $name: "Customize power submenu"
    $name:zh-CN: "启用“关机或注销”子菜单定制"
    $description: "Off by default to reuse the native submenu untouched"
    $description:zh-CN: "默认关闭以直接复用系统原版电源子菜单；开启后可按下方开关隐藏选项或添加“锁定”"
  - signOut: true
    $name: "Sign out"
    $name:zh-CN: "注销"
    #! $showIf: {customize: true}
  - sleep: true
    $name: "Sleep"
    $name:zh-CN: "睡眠"
    #! $showIf: {customize: true}
  - hibernate: true
    $name: "Hibernate"
    $name:zh-CN: "休眠"
    #! $showIf: {customize: true}
  - shutdown: true
    $name: "Shut down (including Update and shut down)"
    $name:zh-CN: "关机（含“更新并关机”）"
    #! $showIf: {customize: true}
  - restart: true
    $name: "Restart (including Update and restart)"
    $name:zh-CN: "重启（含“更新并重启”）"
    #! $showIf: {customize: true}
  - addLock: false
    $name: "Add Lock"
    $name:zh-CN: "额外添加“锁定”"
    #! $showIf: {customize: true}
  $name: "Power submenu"
  $name:zh-CN: "“关机或注销”子菜单设置"

- stockRenames:
  - - item: none
      $name: "Stock item"
      $name:zh-CN: "要重命名的原生项"
      $options:
        - none: "(None)"
        - installedApps: "Installed apps"
        - mobilityCenter: "Mobility Center"
        - powerOptions: "Power Options"
        - eventViewer: "Event Viewer"
        - system: "System"
        - deviceManager: "Device Manager"
        - networkConnections: "Network Connections"
        - diskManagement: "Disk Management"
        - computerManagement: "Computer Management"
        - terminal: "Terminal"
        - terminalAdmin: "Terminal (Admin)"
        - taskManager: "Task Manager"
        - settings: "Settings"
        - fileExplorer: "File Explorer"
        - search: "Search"
        - run: "Run"
        - powerMenu: "Shut down or sign out"
        - desktop: "Desktop"
      $options:zh-CN:
        - none: "（无）"
        - installedApps: "已安装的应用"
        - mobilityCenter: "移动中心"
        - powerOptions: "电源选项"
        - eventViewer: "事件查看器"
        - system: "系统"
        - deviceManager: "设备管理器"
        - networkConnections: "网络连接"
        - diskManagement: "磁盘管理"
        - computerManagement: "计算机管理"
        - terminal: "终端"
        - terminalAdmin: "终端 (管理员)"
        - taskManager: "任务管理器"
        - settings: "设置"
        - fileExplorer: "文件资源管理器"
        - search: "搜索"
        - run: "运行"
        - powerMenu: "关机或注销"
        - desktop: "桌面"
    - newName: ""
      $name: "New display name"
      $name:zh-CN: "新显示名称"
      $description: "Preserves the native access key by default. Prefix a letter with & to define a new access key (use && for a literal &)"
      $description:zh-CN: "默认保留系统原版快捷键；在字母前加 & 可指定新快捷键（两个 && 表示字面 &）"
      #! $hideIf: {item: none}
  $name: "Rename stock items (optional)"
  $name:zh-CN: "原生项重命名（可选）"
  $description: "Only add rows for native Win+X items you want to rename"
  $description:zh-CN: "仅在需要修改某个原生项的显示文字时添加，默认无需配置"

- general:
  - restoreMissingStockItems: false
    $name: "Restore removed stock items (keep custom items)"
    $name:zh-CN: "恢复被删除的原生菜单项（保留自定义项）"
    $description: "When enabled, stock Win+X items removed from menuOrder are automatically reinserted at their native Windows 11 positions without removing or displacing your custom commands"
    $description:zh-CN: "开启后，自动将从排序列表中删掉的系统原生项按 Win11 原版位置插回菜单，不会删除或打乱你添加的自定义程序位置"
  - cleanSeparators: true
    $name: "Clean up redundant separators"
    $name:zh-CN: "自动清理冗余分隔线"
  - fallbackOnEmpty: true
    $name: "Fall back to stock menu if empty"
    $name:zh-CN: "菜单为空时回退系统原版"
  - keepUnknownStockItems: true
    $name: "Append unrecognized stock items"
    $name:zh-CN: "末尾保留未识别的系统原生项"
  $name: "General settings"
  $name:zh-CN: "常规设置"
*/
// ==/WindhawkModSettings==

#include <shellapi.h>
#include <shlwapi.h>
#include <windhawk_utils.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.Automation.Provider.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Media.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cwctype>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace X = winrt::Windows::UI::Xaml;
namespace C = X::Controls;
namespace P = C::Primitives;
namespace AP = X::Automation::Peers;
namespace AV = X::Automation::Provider;

namespace {

enum class StockId : size_t {
    InstalledApps = 0,
    MobilityCenter,
    PowerOptions,
    EventViewer,
    System,
    DeviceManager,
    NetworkConnections,
    DiskManagement,
    ComputerManagement,
    Terminal,
    TerminalAdmin,
    TaskManager,
    Settings,
    FileExplorer,
    Search,
    Run,
    PowerMenu,
    Desktop,
    Count,
    Unknown = Count,
};

constexpr size_t kStockCount = static_cast<size_t>(StockId::Count);

struct StockSpec {
    StockId id;
    PCWSTR keyName;
    int canonicalGroup;
    std::array<unsigned, 4> resourceIds;
    bool isSubmenu;
};

// Ordered in canonical Windows 11 Win+X order (Groups 0, 1, and 2).
constexpr std::array<StockSpec, kStockCount> kStockSpecs = {{
    {StockId::InstalledApps,      L"installedApps",      0, {10946, 10911, 0, 0},         false},
    {StockId::MobilityCenter,     L"mobilityCenter",     0, {10927, 0, 0, 0},             false},
    {StockId::PowerOptions,       L"powerOptions",       0, {10913, 0, 0, 0},             false},
    {StockId::EventViewer,        L"eventViewer",        0, {10914, 0, 0, 0},             false},
    {StockId::System,             L"system",             0, {10915, 0, 0, 0},             false},
    {StockId::DeviceManager,      L"deviceManager",      0, {10916, 0, 0, 0},             false},
    {StockId::NetworkConnections, L"networkConnections", 0, {10912, 0, 0, 0},             false},
    {StockId::DiskManagement,     L"diskManagement",     0, {10917, 0, 0, 0},             false},
    {StockId::ComputerManagement, L"computerManagement", 0, {10918, 0, 0, 0},             false},
    {StockId::Terminal,           L"terminal",           0, {10960, 10944, 10928, 10919}, false},
    {StockId::TerminalAdmin,      L"terminalAdmin",      0, {10961, 10945, 10929, 10920}, false},
    {StockId::TaskManager,        L"taskManager",        1, {10921, 0, 0, 0},             false},
    {StockId::Settings,           L"settings",           1, {10922, 0, 0, 0},             false},
    {StockId::FileExplorer,       L"fileExplorer",       1, {10923, 0, 0, 0},             false},
    {StockId::Search,             L"search",             1, {10924, 0, 0, 0},             false},
    {StockId::Run,                L"run",                1, {10925, 0, 0, 0},             false},
    {StockId::PowerMenu,          L"powerMenu",          2, {10930, 0, 0, 0},             true},
    {StockId::Desktop,            L"desktop",            2, {10926, 0, 0, 0},             false},
}};

enum class PowerActionId {
    Unknown,
    SignOut,
    Sleep,
    Hibernate,
    Shutdown,
    Restart,
};

struct CustomCommand {
    bool enabled{true};
    std::wstring name;
    std::wstring target;
    std::wstring arguments;
    std::wstring workingDirectory;
    bool runAsAdmin{};
};

struct PowerSettings {
    bool customize{false};
    bool signOut{true};
    bool sleep{true};
    bool hibernate{true};
    bool shutdown{true};
    bool restart{true};
    bool addLock{false};

    bool ShouldRebuild() const noexcept {
        return customize && (!signOut || !sleep || !hibernate || !shutdown || !restart || addLock);
    }
};

struct MenuOrderEntry {
    std::wstring item;
    std::wstring customName;
};

struct Settings {
    bool restoreMissingStockItems{false};
    bool cleanSeparators{true};
    bool fallbackOnEmpty{true};
    bool keepUnknownStockItems{true};
    PowerSettings power;
    std::vector<MenuOrderEntry> menuOrder;
    std::vector<CustomCommand> customItems;
    std::array<std::wstring, kStockCount> stockRenames;
};

struct SubmenuCleanup {
    std::vector<X::XamlRoot> roots;
    std::vector<C::MenuFlyoutItemBase> items;
    ULONGLONG retryUntil{};
};

struct MenuSession {
    C::MenuFlyout menu{nullptr};
    std::vector<C::MenuFlyoutItemBase> original;
    bool menuChanged{};
    bool closing{};
    SubmenuCleanup submenus;
    std::vector<C::MenuFlyoutItem::Click_revoker> clicks;
    P::FlyoutBase::Opened_revoker opened;
    P::FlyoutBase::Closing_revoker closingEvent;
    P::FlyoutBase::Closed_revoker closed;
};

[[clang::no_destroy]] std::unique_ptr<MenuSession> session;
// Holds XAML references that must be released on the taskbar thread.
[[clang::no_destroy]] std::optional<std::vector<SubmenuCleanup>> pendingSubmenuCleanups;
winrt::weak_ref<C::MenuFlyout> observedMenu;
[[clang::no_destroy]] P::FlyoutBase::Opening_revoker openingHandler;

std::mutex settingsLock;
Settings settings;
std::atomic<bool> unloading;
HWND trayWindow;
HWND subclassRetryWindow;
std::atomic<DWORD> trayThread;
UINT setupMessage;
constexpr WPARAM kActionCleanup = 0;
constexpr WPARAM kActionInstall = 1;
constexpr WPARAM kActionSweepSubmenus = 2;
bool subclassPresent;
constexpr DWORD kTaskbarRetryInterval = 250;
constexpr DWORD kTaskbarSlowRetryInterval = 2'000;
constexpr ULONGLONG kTaskbarFastRetryDuration = 60'000;
PTP_TIMER taskbarStartupTimer;
ULONGLONG taskbarFastRetryDeadline;
SRWLOCK taskbarStartupLock = SRWLOCK_INIT;

using ShowAtFn = HRESULT(WINAPI*)(void*, void*);
using ShowAtOptionsFn = HRESULT(WINAPI*)(void*, void*, void*);
ShowAtFn originalShowAt;
ShowAtOptionsFn originalShowAtOptions;

std::wstring Trim(std::wstring_view text) {
    size_t start = 0;
    while (start < text.size() && std::iswspace(text[start])) ++start;
    size_t end = text.size();
    while (end > start && std::iswspace(text[end - 1])) --end;
    return std::wstring(text.substr(start, end - start));
}

std::wstring StripOuterQuotes(std::wstring text) {
    if (text.size() >= 2 && text.front() == L'"' && text.back() == L'"') {
        return text.substr(1, text.size() - 2);
    }
    return text;
}

bool EqualsInsensitive(std::wstring_view a, std::wstring_view b) {
    if (a.size() != b.size()) return false;
    return CompareStringOrdinal(a.data(), static_cast<int>(a.size()),
                                b.data(), static_cast<int>(b.size()), TRUE) == CSTR_EQUAL;
}

bool EndsWithInsensitive(std::wstring_view value, std::wstring_view suffix) {
    if (value.size() < suffix.size()) return false;
    return CompareStringOrdinal(value.data() + value.size() - suffix.size(),
                                static_cast<int>(suffix.size()),
                                suffix.data(), static_cast<int>(suffix.size()), TRUE) == CSTR_EQUAL;
}

std::wstring MenuCaption(std::wstring_view text) {
    // Strip trailing CJK access-key suffix like " (&R)" or "(&R)".
    auto suffix = text.rfind(L'(');
    if (suffix != text.npos && text.ends_with(L')')) {
        auto key = text.substr(suffix + 1, text.size() - suffix - 2);
        if (key.starts_with(L'&')) key.remove_prefix(1);
        if (key.size() == 1 && key.front() >= L'A' && key.front() <= L'Z') {
            while (suffix && text[suffix - 1] == L' ') --suffix;
            text = text.substr(0, suffix);
        }
    }
    std::wstring caption(text);
    std::erase(caption, L'&');
    return caption;
}

std::wstring Normalize(std::wstring_view text) {
    auto normalized = MenuCaption(text);
    std::erase_if(normalized, [](wchar_t ch) { return ch == L'\u200e' || ch == L'\u200f'; });
    normalized = Trim(normalized);
    if (!normalized.empty()) {
        CharLowerBuffW(normalized.data(), static_cast<DWORD>(normalized.size()));
    }
    return normalized;
}

StockId ParseStockId(std::wstring_view value) {
    const auto trimmed = Trim(value);
    if (trimmed.empty() || EqualsInsensitive(trimmed, L"none")) return StockId::Unknown;
    for (auto const& spec : kStockSpecs) {
        if (EqualsInsensitive(trimmed, spec.keyName)) return spec.id;
    }
    return StockId::Unknown;
}

struct LabelWithAccessKey {
    std::wstring text;
    std::wstring accessKey;
};

// Parses '&' access-key markers ("Windows &PowerShell" -> text "Windows PowerShell", key "P").
// Use "&&" for a literal '&'. An '&' followed by whitespace/punctuation is kept literally.
LabelWithAccessKey ParseAccessKeyLabel(std::wstring_view raw) {
    LabelWithAccessKey result;
    result.text.reserve(raw.size());
    for (size_t i = 0; i < raw.size(); ++i) {
        if (raw[i] == L'&' && i + 1 < raw.size()) {
            const wchar_t next = raw[i + 1];
            if (next == L'&') {
                result.text.push_back(L'&');
                ++i;
            } else if (std::iswalnum(next)) {
                if (result.accessKey.empty()) {
                    wchar_t upper[2]{next, L'\0'};
                    CharUpperBuffW(upper, 1);
                    result.accessKey.assign(1, upper[0]);
                }
                result.text.push_back(next);
                ++i;
            } else {
                result.text.push_back(L'&');
            }
        } else {
            result.text.push_back(raw[i]);
        }
    }
    return result;
}

std::wstring NormalizeCustomName(std::wstring_view raw) {
    auto parsed = ParseAccessKeyLabel(raw);
    auto trimmed = Trim(parsed.text);
    if (!trimmed.empty()) {
        CharLowerBuffW(trimmed.data(), static_cast<DWORD>(trimmed.size()));
    }
    return trimmed;
}

void ApplyAccessKey(X::UIElement const& element, std::wstring_view accessKey) {
    if (!element || accessKey.empty()) return;
    const winrt::hstring key(accessKey);
    element.AccessKey(key);
    X::Automation::AutomationProperties::SetAccessKey(element, key);
}

std::wstring SystemPath(std::wstring_view name) {
    wchar_t directory[MAX_PATH]{};
    const auto size = GetSystemDirectoryW(directory, ARRAYSIZE(directory));
    if (!size || size >= ARRAYSIZE(directory)) return {};
    auto path = std::wstring(directory) + L'\\' + std::wstring(name);
    std::replace(path.begin(), path.end(), L'/', L'\\');
    return path;
}

std::wstring ExpandEnv(std::wstring_view input) {
    if (input.empty()) return {};
    std::wstring src(input);
    const DWORD needed = ExpandEnvironmentStringsW(src.c_str(), nullptr, 0);
    if (!needed) return src;
    std::wstring out(needed, L'\0');
    const DWORD written = ExpandEnvironmentStringsW(src.c_str(), out.data(), needed);
    if (!written || written > needed) return src;
    if (!out.empty() && out.back() == L'\0') out.pop_back();
    return out;
}

std::wstring IndirectString(PCWSTR token) {
    wchar_t result[512]{};
    if (FAILED(SHLoadIndirectString(token, result, ARRAYSIZE(result), nullptr))) return {};
    return result;
}

std::wstring SystemString(std::wstring_view reference) {
    const auto token = L"@%SystemRoot%\\System32\\" + std::wstring(reference);
    auto result = IndirectString(token.c_str());
    if (reference.starts_with(L"twinui.pcshell.dll,")) return MenuCaption(result);
    return result;
}

std::wstring Twinui(unsigned id) {
    return SystemString(L"twinui.pcshell.dll,-" + std::to_wstring(id));
}

bool MatchesPowerCaption(std::wstring_view caption, std::wstring_view pattern) {
    if (pattern.empty()) return false;
    for (auto slot = pattern.find(L"%u"); slot != pattern.npos; slot = pattern.find(L"%u")) {
        if (!caption.starts_with(pattern.substr(0, slot))) return false;
        caption.remove_prefix(slot);
        const auto digits = caption.find_first_not_of(L"0123456789");
        if (digits == 0) return false;
        caption.remove_prefix(digits == caption.npos ? caption.size() : digits);
        pattern.remove_prefix(slot + 2);
    }
    return caption == pattern;
}

struct PowerPattern {
    PowerActionId action;
    std::wstring pattern;
};

std::vector<PowerPattern> const& PowerPatterns() {
    static const std::vector<PowerPattern> patterns = [] {
        std::vector<PowerPattern> list;
        const auto add = [&](PowerActionId action, std::wstring_view caption) {
            auto norm = Normalize(caption);
            if (!norm.empty()) list.push_back({action, std::move(norm)});
        };
        add(PowerActionId::SignOut, SystemString(L"shell32.dll,-51523"));
        add(PowerActionId::SignOut, SystemString(L"shutdownux.dll,-3041"));
        add(PowerActionId::Sleep, SystemString(L"authui.dll,-3019"));
        add(PowerActionId::Sleep, SystemString(L"shutdownux.dll,-3020"));
        add(PowerActionId::Hibernate, SystemString(L"authui.dll,-3022"));
        add(PowerActionId::Hibernate, SystemString(L"shutdownux.dll,-3023"));
        add(PowerActionId::Shutdown, SystemString(L"authui.dll,-3013"));
        add(PowerActionId::Shutdown, SystemString(L"shutdownux.dll,-3014"));
        add(PowerActionId::Restart, SystemString(L"authui.dll,-3016"));
        add(PowerActionId::Restart, SystemString(L"shutdownux.dll,-3017"));

        // Windows Update variants ("Update and shut down" / "Update and restart" + estimated durations).
        add(PowerActionId::Shutdown, SystemString(L"shutdownux.dll,-3026"));
        add(PowerActionId::Restart, SystemString(L"shutdownux.dll,-3030"));
        for (unsigned offset = 0; offset < 32; offset += 4) {
            add(PowerActionId::Shutdown, SystemString(L"shutdownux.dll,-" + std::to_wstring(3150 + offset)));
            add(PowerActionId::Restart, SystemString(L"shutdownux.dll,-" + std::to_wstring(3152 + offset)));
        }
        return list;
    }();
    return patterns;
}

PowerActionId IdentifyPowerAction(std::wstring_view caption) {
    const auto norm = Normalize(caption);
    if (norm.empty()) return PowerActionId::Unknown;
    for (auto const& entry : PowerPatterns()) {
        if (MatchesPowerCaption(norm, entry.pattern)) return entry.action;
    }
    return PowerActionId::Unknown;
}

std::wstring const& LockCaption() {
    static const std::wstring cached = []() -> std::wstring {
        auto label = IndirectString(L"@{windows?ms-resource://windows.ui.logon/resources/Lock/Text}");
        if (!label.empty()) return label;
        wchar_t locale[LOCALE_NAME_MAX_LENGTH]{};
        if (LCIDToLocaleName(MAKELCID(GetUserDefaultUILanguage(), SORT_DEFAULT), locale, ARRAYSIZE(locale), 0) &&
            std::wstring_view(locale).starts_with(L"zh")) {
            return L"锁定";
        }
        return L"Lock";
    }();
    return cached;
}

struct StockTitleCache {
    std::array<std::vector<std::wstring>, kStockCount> titles;
    std::wstring powerTitle;
};

StockTitleCache const& GetStockTitleCache() {
    static const StockTitleCache cache = [] {
        StockTitleCache built;
        for (auto const& spec : kStockSpecs) {
            auto& list = built.titles[static_cast<size_t>(spec.id)];
            for (unsigned resId : spec.resourceIds) {
                if (!resId) continue;
                auto norm = Normalize(Twinui(resId));
                if (!norm.empty() && std::ranges::find(list, norm) == list.end()) {
                    list.push_back(std::move(norm));
                }
            }
        }
        built.powerTitle = Normalize(Twinui(10930));
        return built;
    }();
    return cache;
}

StockId IdentifyStockRow(C::MenuFlyoutItemBase const& item) {
    const auto& cache = GetStockTitleCache();
    if (auto sub = item.try_as<C::MenuFlyoutSubItem>()) {
        const auto title = Normalize(sub.Text());
        if (!title.empty() && title == cache.powerTitle) return StockId::PowerMenu;
        return StockId::Unknown;
    }
    auto leaf = item.try_as<C::MenuFlyoutItem>();
    if (!leaf) return StockId::Unknown;
    const auto title = Normalize(leaf.Text());
    if (title.empty()) return StockId::Unknown;
    for (auto const& spec : kStockSpecs) {
        if (spec.isSubmenu) continue;
        auto const& candidates = cache.titles[static_cast<size_t>(spec.id)];
        if (std::ranges::find(candidates, title) != candidates.end()) return spec.id;
    }
    return StockId::Unknown;
}

void LoadSettings() {
    Settings next;
    next.restoreMissingStockItems = Wh_GetIntSetting(L"general.restoreMissingStockItems") != 0;
    next.cleanSeparators = Wh_GetIntSetting(L"general.cleanSeparators") != 0;
    next.fallbackOnEmpty = Wh_GetIntSetting(L"general.fallbackOnEmpty") != 0;
    next.keepUnknownStockItems = Wh_GetIntSetting(L"general.keepUnknownStockItems") != 0;

    next.power.customize = Wh_GetIntSetting(L"powerSubmenu.customize") != 0;
    next.power.signOut = Wh_GetIntSetting(L"powerSubmenu.signOut") != 0;
    next.power.sleep = Wh_GetIntSetting(L"powerSubmenu.sleep") != 0;
    next.power.hibernate = Wh_GetIntSetting(L"powerSubmenu.hibernate") != 0;
    next.power.shutdown = Wh_GetIntSetting(L"powerSubmenu.shutdown") != 0;
    next.power.restart = Wh_GetIntSetting(L"powerSubmenu.restart") != 0;
    next.power.addLock = Wh_GetIntSetting(L"powerSubmenu.addLock") != 0;

    constexpr int kMaxMenuEntries = 256;
    for (int i = 0; i < kMaxMenuEntries; ++i) {
        auto item = Trim(WindhawkUtils::StringSetting::make(L"menuOrder[%d].item", i).get());
        auto customName = Trim(WindhawkUtils::StringSetting::make(L"menuOrder[%d].customName", i).get());
        if (item.empty() && customName.empty()) break;
        if (!item.empty()) {
            next.menuOrder.push_back({std::move(item), std::move(customName)});
        }
    }

    int emptyStreak = 0;
    for (int i = 0; i < kMaxMenuEntries; ++i) {
        CustomCommand cmd;
        cmd.enabled = Wh_GetIntSetting(L"customItems[%d].enabled", i) != 0;
        cmd.name = Trim(WindhawkUtils::StringSetting::make(L"customItems[%d].name", i).get());
        cmd.target = Trim(WindhawkUtils::StringSetting::make(L"customItems[%d].target", i).get());
        cmd.arguments = Trim(WindhawkUtils::StringSetting::make(L"customItems[%d].arguments", i).get());
        cmd.workingDirectory = Trim(WindhawkUtils::StringSetting::make(L"customItems[%d].workingDirectory", i).get());
        cmd.runAsAdmin = Wh_GetIntSetting(L"customItems[%d].runAsAdmin", i) != 0;

        const bool completelyEmpty = !cmd.enabled && !cmd.runAsAdmin &&
                                     cmd.name.empty() && cmd.target.empty() &&
                                     cmd.arguments.empty() && cmd.workingDirectory.empty();
        if (completelyEmpty) {
            if (++emptyStreak >= 3) break;
        } else {
            emptyStreak = 0;
        }
        next.customItems.push_back(std::move(cmd));
    }
    while (!next.customItems.empty()) {
        auto const& last = next.customItems.back();
        if (!last.enabled && !last.runAsAdmin && last.name.empty() &&
            last.target.empty() && last.arguments.empty() && last.workingDirectory.empty()) {
            next.customItems.pop_back();
        } else {
            break;
        }
    }

    for (int i = 0; i < 64; ++i) {
        const auto itemStr = WindhawkUtils::StringSetting::make(L"stockRenames[%d].item", i);
        if (!*itemStr.get()) break;
        const StockId id = ParseStockId(itemStr.get());
        if (id == StockId::Unknown) continue;
        auto newName = Trim(WindhawkUtils::StringSetting::make(L"stockRenames[%d].newName", i).get());
        if (!newName.empty()) {
            next.stockRenames[static_cast<size_t>(id)] = std::move(newName);
        }
    }

    std::lock_guard guard(settingsLock);
    settings = std::move(next);
}

Settings ReadSettings() {
    std::lock_guard guard(settingsLock);
    return settings;
}

template<typename Provider>
Provider GetProvider(X::UIElement const& item, AP::PatternInterface pattern) {
    auto peer = AP::FrameworkElementAutomationPeer::CreatePeerForElement(item);
    return peer ? peer.GetPattern(pattern).try_as<Provider>() : nullptr;
}

void InvokeOriginalItem(C::MenuFlyout const& menu, C::MenuFlyoutItem const& original) {
    if (!original) return;
    if (auto invoke = GetProvider<AV::IInvokeProvider>(original, AP::PatternInterface::Invoke)) {
        invoke.Invoke();
        if (menu) menu.Hide();
    } else {
        Wh_Log(L"could not invoke original Win+X item '%ls'", original.Text().c_str());
    }
}

DWORD LaunchCustomCommand(std::wstring_view rawTarget, std::wstring_view rawArgs,
                          std::wstring_view rawWorkDir, bool runAsAdmin) {
    std::wstring target = StripOuterQuotes(Trim(ExpandEnv(rawTarget)));
    std::wstring args = Trim(ExpandEnv(rawArgs));
    std::wstring workDir = StripOuterQuotes(Trim(ExpandEnv(rawWorkDir)));
    if (target.empty()) return ERROR_INVALID_PARAMETER;

    std::wstring file = target;
    std::wstring parameters = args;

    if (EndsWithInsensitive(target, L".msc")) {
        std::wstring mscPath = target;
        if (mscPath.find(L'\\') == std::wstring::npos && mscPath.find(L'/') == std::wstring::npos) {
            auto candidate = SystemPath(mscPath);
            if (!candidate.empty() && GetFileAttributesW(candidate.c_str()) != INVALID_FILE_ATTRIBUTES) {
                mscPath = std::move(candidate);
            }
        }
        file = SystemPath(L"mmc.exe");
        parameters = L"\"" + mscPath + L"\"";
        if (!args.empty()) {
            parameters += L' ';
            parameters += args;
        }
    } else if (EndsWithInsensitive(target, L".cpl")) {
        file = SystemPath(L"control.exe");
        parameters = L"\"" + target + L"\"";
        if (!args.empty()) {
            parameters += L' ';
            parameters += args;
        }
    }

    SHELLEXECUTEINFOW info{};
    info.cbSize = sizeof(info);
    info.fMask = SEE_MASK_ASYNCOK;
    info.lpVerb = runAsAdmin ? L"runas" : L"open";
    info.lpFile = file.c_str();
    info.lpParameters = parameters.empty() ? nullptr : parameters.c_str();
    info.lpDirectory = workDir.empty() ? nullptr : workDir.c_str();
    info.nShow = SW_SHOWNORMAL;

    if (ShellExecuteExW(&info)) return ERROR_SUCCESS;
    const auto err = GetLastError();
    return err ? err : ERROR_GEN_FAILURE;
}

void RememberSubmenuRoot(SubmenuCleanup& cleanup, X::XamlRoot const& root) {
    if (root && std::ranges::find(cleanup.roots, root) == cleanup.roots.end()) {
        cleanup.roots.push_back(root);
    }
}

bool ContainsOwnedSubmenu(X::DependencyObject const& child, SubmenuCleanup const& cleanup) {
    if (!child) return false;
    if (const auto presenter = child.try_as<C::MenuFlyoutPresenter>()) {
        for (auto const& item : presenter.Items()) {
            if (std::ranges::find(cleanup.items, item) != cleanup.items.end()) return true;
        }
        return false;
    }
    for (int index = 0; index < X::Media::VisualTreeHelper::GetChildrenCount(child); ++index) {
        if (ContainsOwnedSubmenu(X::Media::VisualTreeHelper::GetChild(child, index), cleanup)) return true;
    }
    return false;
}

std::vector<P::Popup> FindSubmenuPopups(SubmenuCleanup& cleanup) {
    std::vector<P::Popup> owned;
    if (cleanup.items.empty()) return owned;
    for (auto const& item : cleanup.items) RememberSubmenuRoot(cleanup, item.XamlRoot());
    for (auto const& root : cleanup.roots) {
        for (auto const& popup : X::Media::VisualTreeHelper::GetOpenPopupsForXamlRoot(root)) {
            if (std::ranges::find(owned, popup) == owned.end() && ContainsOwnedSubmenu(popup.Child(), cleanup)) {
                owned.push_back(popup);
            }
        }
    }
    return owned;
}

void ClosePopupWindows(std::vector<P::Popup> const& popups) noexcept {
    for (auto const& popup : popups) {
        try {
            if (popup.IsOpen()) popup.IsOpen(false);
        } catch (...) {
            Wh_Log(L"could not close submenu popup");
        }
    }
}

constexpr UINT kSubmenuSweepInterval = 100;
constexpr ULONGLONG kSubmenuCleanupWindow = 750;

UINT_PTR SubmenuCleanupTimerId() noexcept {
    return reinterpret_cast<UINT_PTR>(&pendingSubmenuCleanups);
}

void ClosePendingSubmenuPopups(bool retry = true) noexcept {
    if (!pendingSubmenuCleanups) return;
    auto pending = std::exchange(*pendingSubmenuCleanups, {});
    for (auto& cleanup : pending) {
        try {
            ClosePopupWindows(FindSubmenuPopups(cleanup));
        } catch (...) {
            Wh_Log(L"could not inspect detached submenu popups");
        }
        if (pendingSubmenuCleanups && retry && !unloading && GetTickCount64() < cleanup.retryUntil) {
            try {
                pendingSubmenuCleanups->push_back(std::move(cleanup));
            } catch (...) {
            }
        }
    }
    if (pendingSubmenuCleanups && pendingSubmenuCleanups->empty() && trayWindow) {
        KillTimer(trayWindow, SubmenuCleanupTimerId());
    }
}

void QueueSubmenuCleanup(SubmenuCleanup&& cleanup) noexcept {
    if (!pendingSubmenuCleanups || cleanup.items.empty()) return;
    try {
        const bool first = pendingSubmenuCleanups->empty();
        cleanup.retryUntil = GetTickCount64() + kSubmenuCleanupWindow;
        pendingSubmenuCleanups->push_back(std::move(cleanup));
        if (unloading || !trayWindow ||
            (first && !SetTimer(trayWindow, SubmenuCleanupTimerId(), kSubmenuSweepInterval, nullptr))) {
            ClosePendingSubmenuPopups(false);
        } else if (first && !PostMessageW(trayWindow, setupMessage, kActionSweepSubmenus, 0)) {
            ClosePendingSubmenuPopups();
        }
    } catch (...) {
    }
}

void CloseSubmenus(MenuSession& active) noexcept {
    active.closing = true;
    try {
        ClosePopupWindows(FindSubmenuPopups(active.submenus));
    } catch (...) {
    }
}

void Restore() noexcept {
    auto old = std::move(session);
    if (!old) return;
    CloseSubmenus(*old);
    try {
        if (old->menuChanged) old->menu.Items().ReplaceAll(old->original);
    } catch (...) {
        Wh_Log(L"could not restore original Win+X menu");
    }
    QueueSubmenuCleanup(std::move(old->submenus));
}

struct StockMenu {
    std::vector<C::MenuFlyoutItemBase> originalItems;
    std::vector<C::MenuFlyoutItemBase> byId;
    std::vector<C::MenuFlyoutItemBase> unknownItems;
    C::MenuFlyoutSubItem power{nullptr};

    StockMenu() : byId(kStockCount, C::MenuFlyoutItemBase{nullptr}) {}
};

std::optional<StockMenu> ReadStockMenu(C::MenuFlyout const& menu) {
    const auto items = menu.Items();
    if (items.Size() < 5) return std::nullopt;

    StockMenu stock;
    for (auto const& item : items) {
        stock.originalItems.push_back(item);
        if (item.try_as<C::MenuFlyoutSeparator>()) continue;

        const StockId id = IdentifyStockRow(item);
        if (id != StockId::Unknown) {
            if (!stock.byId[static_cast<size_t>(id)]) {
                stock.byId[static_cast<size_t>(id)] = item;
            }
            if (id == StockId::PowerMenu) {
                stock.power = item.try_as<C::MenuFlyoutSubItem>();
            }
        } else {
            stock.unknownItems.push_back(item);
        }
    }

    if (!stock.power ||
        !stock.byId[static_cast<size_t>(StockId::TaskManager)] ||
        !stock.byId[static_cast<size_t>(StockId::FileExplorer)] ||
        !stock.byId[static_cast<size_t>(StockId::Run)]) {
        return std::nullopt;
    }
    return stock;
}

C::MenuFlyoutItem CreateCommandLeaf(MenuSession& pending, CustomCommand const& cmd) {
    if (!cmd.enabled || cmd.name.empty() || cmd.target.empty()) return nullptr;
    const auto label = ParseAccessKeyLabel(cmd.name);
    const auto displayText = Trim(label.text);
    if (displayText.empty()) return nullptr;
    C::MenuFlyoutItem leaf;
    leaf.Text(displayText);
    ApplyAccessKey(leaf, label.accessKey);

    auto owner = &pending;
    pending.clicks.push_back(leaf.Click(winrt::auto_revoke,
        [owner, target = cmd.target, arguments = cmd.arguments,
         workingDirectory = cmd.workingDirectory, runAsAdmin = cmd.runAsAdmin](
            winrt::Windows::Foundation::IInspectable const&, X::RoutedEventArgs const&) {
            if (unloading || session.get() != owner) return;
            try {
                auto menu = owner->menu;
                if (menu) menu.Hide();
                const DWORD err = LaunchCustomCommand(target, arguments, workingDirectory, runAsAdmin);
                if (err != ERROR_SUCCESS && err != ERROR_CANCELLED) {
                    Wh_Log(L"failed to launch '%ls' (Win32 error %lu)", target.c_str(), err);
                }
            } catch (...) {
                Wh_Log(L"custom command click handler failed");
            }
        }));
    return leaf;
}

LabelWithAccessKey ResolveStockLabel(winrt::hstring const& origText, winrt::hstring const& origAccessKey,
                                     std::wstring_view customName, bool preserveStockAccessKey) {
    LabelWithAccessKey out;
    if (!customName.empty()) {
        auto parsed = ParseAccessKeyLabel(customName);
        auto trimmed = Trim(parsed.text);
        out.text = trimmed.empty() ? std::wstring(std::wstring_view(origText)) : std::move(trimmed);
        if (!parsed.accessKey.empty()) {
            out.accessKey = std::move(parsed.accessKey);
        } else if (preserveStockAccessKey && !origAccessKey.empty()) {
            out.accessKey.assign(std::wstring_view(origAccessKey));
        }
    } else {
        out.text.assign(std::wstring_view(origText));
        if (preserveStockAccessKey && !origAccessKey.empty()) {
            out.accessKey.assign(std::wstring_view(origAccessKey));
        }
    }
    return out;
}

C::MenuFlyoutItem CreateProxyLeaf(MenuSession& pending, C::MenuFlyoutItem const& original,
                                  std::wstring_view customName, bool preserveStockAccessKey) {
    const auto resolved = ResolveStockLabel(original.Text(), original.AccessKey(),
                                            customName, preserveStockAccessKey);
    C::MenuFlyoutItem leaf;
    leaf.Text(resolved.text);
    leaf.IsEnabled(original.IsEnabled());
    ApplyAccessKey(leaf, resolved.accessKey);
    auto owner = &pending;
    pending.clicks.push_back(leaf.Click(winrt::auto_revoke,
        [owner, original](winrt::Windows::Foundation::IInspectable const&, X::RoutedEventArgs const&) {
            if (unloading || session.get() != owner) return;
            try {
                InvokeOriginalItem(owner->menu, original);
            } catch (...) {
                Wh_Log(L"original item proxy click failed");
            }
        }));
    return leaf;
}

bool PowerActionAllowed(PowerActionId action, PowerSettings const& cfg) {
    switch (action) {
    case PowerActionId::SignOut:   return cfg.signOut;
    case PowerActionId::Sleep:     return cfg.sleep;
    case PowerActionId::Hibernate: return cfg.hibernate;
    case PowerActionId::Shutdown:  return cfg.shutdown;
    case PowerActionId::Restart:   return cfg.restart;
    case PowerActionId::Unknown:   return true;
    }
    return true;
}

C::MenuFlyoutSubItem BuildCustomPowerSubmenu(MenuSession& pending, C::MenuFlyoutSubItem const& stockPower,
                                             PowerSettings const& cfg, std::wstring_view customName,
                                             bool preserveStockAccessKey) {
    const auto resolved = ResolveStockLabel(stockPower.Text(), stockPower.AccessKey(),
                                            customName, preserveStockAccessKey);
    C::MenuFlyoutSubItem sub;
    sub.Text(resolved.text);
    ApplyAccessKey(sub, resolved.accessKey);

    if (cfg.customize && cfg.addLock) {
        C::MenuFlyoutItem lockItem;
        lockItem.Text(LockCaption());
        auto owner = &pending;
        pending.clicks.push_back(lockItem.Click(winrt::auto_revoke,
            [owner](winrt::Windows::Foundation::IInspectable const&, X::RoutedEventArgs const&) {
                if (unloading || session.get() != owner) return;
                try {
                    auto menu = owner->menu;
                    if (menu) menu.Hide();
                    if (!LockWorkStation()) {
                        Wh_Log(L"LockWorkStation failed (%lu)", GetLastError());
                    }
                } catch (...) {
                }
            }));
        sub.Items().Append(lockItem);
        pending.submenus.items.push_back(lockItem);
    }

    for (auto const& row : stockPower.Items()) {
        if (row.try_as<C::MenuFlyoutSeparator>()) {
            C::MenuFlyoutSeparator sep;
            sub.Items().Append(sep);
            pending.submenus.items.push_back(sep);
            continue;
        }
        auto origItem = row.try_as<C::MenuFlyoutItem>();
        if (!origItem) continue;
        if (cfg.customize) {
            const auto action = IdentifyPowerAction(origItem.Text());
            if (!PowerActionAllowed(action, cfg)) continue;
        }

        auto proxy = CreateProxyLeaf(pending, origItem, L"", preserveStockAccessKey);
        sub.Items().Append(proxy);
        pending.submenus.items.push_back(proxy);
    }

    if (sub.Items().Size() == 0) return nullptr;
    return sub;
}

std::optional<size_t> FindStockTokenPos(std::vector<MenuOrderEntry> const& order, StockId target) {
    for (size_t i = 0; i < order.size(); ++i) {
        if (ParseStockId(order[i].item) == target) return i;
    }
    return std::nullopt;
}

bool IsSeparatorToken(std::wstring_view token) {
    return EqualsInsensitive(Trim(token), L"separator");
}

// Reinserts missing native Win+X stock items at their canonical relative positions
// while preserving all user custom items and their current placement.
std::vector<MenuOrderEntry> BuildEffectiveOrder(Settings const& cfg, StockMenu const& stock) {
    std::vector<MenuOrderEntry> order = cfg.menuOrder;
    if (!cfg.restoreMissingStockItems) return order;

    for (size_t cIdx = 0; cIdx < kStockCount; ++cIdx) {
        auto const& spec = kStockSpecs[cIdx];
        if (!stock.byId[cIdx]) continue;
        if (FindStockTokenPos(order, spec.id)) continue;

        const MenuOrderEntry stockEntry{spec.keyName, {}};
        const MenuOrderEntry sepEntry{L"separator", {}};
        const int group = spec.canonicalGroup;

        // 1. Prefer right after the nearest preceding stock item in the SAME native group.
        std::optional<size_t> sameGroupPrev;
        for (size_t p = cIdx; p-- > 0 && kStockSpecs[p].canonicalGroup == group;) {
            if (auto pos = FindStockTokenPos(order, kStockSpecs[p].id)) {
                sameGroupPrev = pos;
                break;
            }
        }
        if (sameGroupPrev) {
            order.insert(order.begin() + static_cast<ptrdiff_t>(*sameGroupPrev + 1), stockEntry);
            continue;
        }

        // 2. Otherwise, right before the nearest following stock item in the SAME native group.
        std::optional<size_t> sameGroupNext;
        for (size_t n = cIdx + 1; n < kStockCount && kStockSpecs[n].canonicalGroup == group; ++n) {
            if (auto pos = FindStockTokenPos(order, kStockSpecs[n].id)) {
                sameGroupNext = pos;
                break;
            }
        }
        if (sameGroupNext) {
            order.insert(order.begin() + static_cast<ptrdiff_t>(*sameGroupNext), stockEntry);
            continue;
        }

        // 3. Whole group was absent: anchor after the nearest preceding stock item from an earlier group,
        //    stepping past any custom commands attached to that group so their placement stays intact.
        std::optional<size_t> prevGroupPos;
        for (size_t p = cIdx; p-- > 0;) {
            if (auto pos = FindStockTokenPos(order, kStockSpecs[p].id)) {
                prevGroupPos = pos;
                break;
            }
        }
        if (prevGroupPos) {
            size_t insertAt = *prevGroupPos + 1;
            while (insertAt < order.size() &&
                   ParseStockId(order[insertAt].item) == StockId::Unknown &&
                   !IsSeparatorToken(order[insertAt].item)) {
                ++insertAt;
            }
            const std::array<MenuOrderEntry, 3> block = {sepEntry, stockEntry, sepEntry};
            order.insert(order.begin() + static_cast<ptrdiff_t>(insertAt), block.begin(), block.end());
            continue;
        }

        // 4. Otherwise, anchor before the nearest following stock item from a later group.
        std::optional<size_t> nextGroupPos;
        for (size_t n = cIdx + 1; n < kStockCount; ++n) {
            if (auto pos = FindStockTokenPos(order, kStockSpecs[n].id)) {
                nextGroupPos = pos;
                break;
            }
        }
        if (nextGroupPos) {
            size_t insertAt = *nextGroupPos;
            while (insertAt > 0 && IsSeparatorToken(order[insertAt - 1].item)) {
                --insertAt;
            }
            const std::array<MenuOrderEntry, 2> block = {stockEntry, sepEntry};
            order.insert(order.begin() + static_cast<ptrdiff_t>(insertAt), block.begin(), block.end());
            continue;
        }

        // 5. No stock items exist in the list at all: append cleanly after existing custom items.
        if (!order.empty() && !IsSeparatorToken(order.back().item)) {
            order.push_back(sepEntry);
        }
        order.push_back(stockEntry);
    }

    return order;
}

bool MenuItemsEquivalent(C::MenuFlyoutItemBase const& a, C::MenuFlyoutItemBase const& b) {
    if (a == b) return true;
    return static_cast<bool>(a.try_as<C::MenuFlyoutSeparator>()) &&
           static_cast<bool>(b.try_as<C::MenuFlyoutSeparator>());
}

void TryPatchMenu(C::MenuFlyout const& menu) {
    auto nativeMenu = ReadStockMenu(menu);
    if (!nativeMenu) return;
    const auto& stock = *nativeMenu;
    const auto cfg = ReadSettings();

    const auto effectiveOrder = BuildEffectiveOrder(cfg, stock);

    Wh_Log(L"stock=%lu, order=%lu (effective=%lu), custom=%lu, restore=%d",
           static_cast<unsigned long>(stock.originalItems.size()),
           static_cast<unsigned long>(cfg.menuOrder.size()),
           static_cast<unsigned long>(effectiveOrder.size()),
           static_cast<unsigned long>(cfg.customItems.size()),
           cfg.restoreMissingStockItems ? 1 : 0);
    for (auto const& spec : kStockSpecs) {
        if (stock.byId[static_cast<size_t>(spec.id)]) {
            Wh_Log(L"  recognized stock: %ls", spec.keyName);
        }
    }

    if (effectiveOrder.empty() && cfg.customItems.empty()) return;

    auto pending = std::make_unique<MenuSession>();
    pending->menu = menu;
    pending->original = stock.originalItems;

    std::array<bool, kStockCount> usedOriginal{};
    std::vector<std::wstring> customNormalizedNames;
    customNormalizedNames.reserve(cfg.customItems.size());
    for (auto const& cmd : cfg.customItems) {
        customNormalizedNames.push_back(NormalizeCustomName(cmd.name));
    }
    std::vector<bool> customReferenced(cfg.customItems.size(), false);
    std::vector<C::MenuFlyoutItemBase> assembled;
    assembled.reserve(effectiveOrder.size() + cfg.customItems.size() + stock.unknownItems.size());

    auto findCustomByName = [&](std::wstring_view rawName) -> std::optional<size_t> {
        const auto targetName = NormalizeCustomName(rawName);
        if (targetName.empty()) return std::nullopt;
        std::optional<size_t> firstMatch;
        for (size_t i = 0; i < customNormalizedNames.size(); ++i) {
            if (customNormalizedNames[i] != targetName) continue;
            if (!firstMatch) firstMatch = i;
            if (!customReferenced[i]) return i;
        }
        return firstMatch;
    };

    for (auto const& entry : effectiveOrder) {
        const auto token = Trim(entry.item);
        if (token.empty()) continue;

        if (IsSeparatorToken(token)) {
            assembled.push_back(C::MenuFlyoutSeparator());
            continue;
        }

        if (EqualsInsensitive(token, L"custom")) {
            if (auto idx = findCustomByName(entry.customName)) {
                customReferenced[*idx] = true;
                if (auto leaf = CreateCommandLeaf(*pending, cfg.customItems[*idx])) {
                    assembled.push_back(leaf);
                }
            }
            continue;
        }

        const StockId id = ParseStockId(token);
        if (id != StockId::Unknown) {
            const size_t idx = static_cast<size_t>(id);
            auto origElement = stock.byId[idx];
            if (!origElement) continue;

            const bool alreadyUsed = usedOriginal[idx];
            auto const& rename = cfg.stockRenames[idx];
            C::MenuFlyoutItemBase built{nullptr};

            if (id == StockId::PowerMenu) {
                const bool needRebuild = alreadyUsed || cfg.power.ShouldRebuild() || !rename.empty();
                if (needRebuild) {
                    built = BuildCustomPowerSubmenu(*pending, stock.power, cfg.power, rename, !alreadyUsed);
                } else {
                    built = origElement;
                    usedOriginal[idx] = true;
                }
            } else if (alreadyUsed || !rename.empty()) {
                if (auto origLeaf = origElement.try_as<C::MenuFlyoutItem>()) {
                    built = CreateProxyLeaf(*pending, origLeaf, rename, !alreadyUsed);
                }
            } else {
                built = origElement;
                usedOriginal[idx] = true;
            }

            if (built) assembled.push_back(built);
            continue;
        }
    }

    // Fallback: auto-append any enabled custom command that wasn't referenced in menuOrder.
    for (size_t i = 0; i < cfg.customItems.size(); ++i) {
        if (customReferenced[i]) continue;
        if (auto leaf = CreateCommandLeaf(*pending, cfg.customItems[i])) {
            assembled.push_back(leaf);
        }
    }

    if (cfg.keepUnknownStockItems && !stock.unknownItems.empty()) {
        for (auto const& extra : stock.unknownItems) {
            assembled.push_back(extra);
        }
    }

    if (cfg.cleanSeparators) {
        std::vector<C::MenuFlyoutItemBase> cleaned;
        cleaned.reserve(assembled.size());
        for (auto const& elem : assembled) {
            const bool isSep = static_cast<bool>(elem.try_as<C::MenuFlyoutSeparator>());
            if (isSep) {
                if (cleaned.empty() || cleaned.back().try_as<C::MenuFlyoutSeparator>()) continue;
            }
            cleaned.push_back(elem);
        }
        while (!cleaned.empty() && cleaned.back().try_as<C::MenuFlyoutSeparator>()) {
            cleaned.pop_back();
        }
        assembled = std::move(cleaned);
    }

    const bool hasAnyCommand = std::ranges::any_of(assembled, [](C::MenuFlyoutItemBase const& elem) {
        return !elem.try_as<C::MenuFlyoutSeparator>();
    });
    if (!hasAnyCommand && cfg.fallbackOnEmpty) return;

    const bool identical = assembled.size() == stock.originalItems.size() &&
                           std::equal(assembled.begin(), assembled.end(), stock.originalItems.begin(),
                                      MenuItemsEquivalent);
    if (identical) return;

    pending->opened = menu.Opened(winrt::auto_revoke,
        [owner = pending.get()](winrt::Windows::Foundation::IInspectable const&,
                                winrt::Windows::Foundation::IInspectable const&) {
            if (unloading || session.get() != owner) return;
            try {
                if (owner->menu.Items().Size() > 0) {
                    RememberSubmenuRoot(owner->submenus, owner->menu.Items().GetAt(0).XamlRoot());
                }
            } catch (...) {
            }
        });
    pending->closingEvent = menu.Closing(winrt::auto_revoke,
        [owner = pending.get()](P::FlyoutBase const&, P::FlyoutBaseClosingEventArgs const&) {
            if (session.get() == owner && !owner->closing) CloseSubmenus(*owner);
        });
    pending->closed = menu.Closed(winrt::auto_revoke,
        [owner = pending.get()](winrt::Windows::Foundation::IInspectable const&,
                                winrt::Windows::Foundation::IInspectable const&) {
            if (session.get() == owner) Restore();
        });

    session = std::move(pending);
    session->menuChanged = true;
    menu.Items().ReplaceAll(assembled);
}

void ObserveMenu(C::MenuFlyout const& menu) {
    if (!menu || menu == observedMenu.get() || (session && menu == session->menu) ||
        menu.IsOpen() || !ReadStockMenu(menu)) {
        return;
    }

    auto weak = winrt::make_weak(menu);
    openingHandler = menu.Opening(winrt::auto_revoke,
        [weak](winrt::Windows::Foundation::IInspectable const&,
               winrt::Windows::Foundation::IInspectable const&) {
            if (unloading) return;
            C::MenuFlyout activeMenu{nullptr};
            try {
                activeMenu = weak.get();
                if (!activeMenu) return;
                if (session && session->closing) Restore();
                if (!session) TryPatchMenu(activeMenu);
            } catch (...) {
                if (activeMenu && session && session->menu == activeMenu) Restore();
                Wh_Log(L"failed to customize Win+X menu");
            }
        });
    observedMenu = std::move(weak);
}

template<typename Interface>
C::MenuFlyout Inspect(void* abi) noexcept {
    if (unloading || GetCurrentThreadId() != trayThread) return nullptr;
    C::MenuFlyout menu{nullptr};
    try {
        Interface flyout{nullptr};
        winrt::copy_from_abi(flyout, abi);
        menu = flyout.template try_as<C::MenuFlyout>();
        ObserveMenu(menu);
    } catch (...) {
        Wh_Log(L"failed to observe Win+X menu");
    }
    return menu;
}

HRESULT WINAPI HookShowAt(void* self, void* target) {
    const auto menu = Inspect<P::IFlyoutBase>(self);
    const auto result = originalShowAt(self, target);
    if (FAILED(result) && menu && session && session->menu == menu) Restore();
    return result;
}

HRESULT WINAPI HookShowAtOptions(void* self, void* target, void* options) {
    const auto menu = Inspect<P::IFlyoutBase5>(self);
    const auto result = originalShowAtOptions(self, target, options);
    if (FAILED(result) && menu && session && session->menu == menu) Restore();
    return result;
}

enum class TaskbarSetup : LRESULT { Unanswered, Failed, Ready, WaitForXaml };

TaskbarSetup InstallHooks() {
    void* show{};
    void* showOptions{};
    try {
        C::MenuFlyout sample;
        const auto base = sample.as<P::IFlyoutBase>();
        const auto options = sample.as<P::IFlyoutBase5>();
        // Vtable slots for IFlyoutBase::ShowAt and IFlyoutBase5::ShowAt(target, options).
        show = (*reinterpret_cast<void***>(winrt::get_abi(base)))[14];
        showOptions = (*reinterpret_cast<void***>(winrt::get_abi(options)))[12];
    } catch (winrt::hresult_error const& error) {
        if (error.code() == RPC_E_WRONG_THREAD || error.code() == CO_E_NOTINITIALIZED) {
            return TaskbarSetup::WaitForXaml;
        }
        throw;
    }

    if (show == showOptions) {
        Wh_Log(L"ShowAt hook targets unexpectedly share the same address");
        return TaskbarSetup::Failed;
    }
    if (!WindhawkUtils::SetFunctionHook(reinterpret_cast<ShowAtFn>(show), HookShowAt, &originalShowAt)) {
        Wh_Log(L"could not register ShowAt hook");
        return TaskbarSetup::Failed;
    }
    const bool optionsHook = WindhawkUtils::SetFunctionHook(
        reinterpret_cast<ShowAtOptionsFn>(showOptions), HookShowAtOptions, &originalShowAtOptions);
    if (optionsHook && Wh_ApplyHookOperations()) {
        pendingSubmenuCleanups.emplace();
        return TaskbarSetup::Ready;
    }

    Wh_Log(L"hook setup failed during %ls",
           optionsHook ? L"hook application" : L"ShowAt(options) registration");
    const bool removedOptions = !optionsHook || Wh_RemoveFunctionHook(showOptions);
    const bool removedShow = Wh_RemoveFunctionHook(show);
    const bool appliedRemoval = Wh_ApplyHookOperations();
    if (!removedOptions || !removedShow || !appliedRemoval) {
        Wh_Log(L"could not roll back hooks");
    }
    return TaskbarSetup::Failed;
}

LRESULT CALLBACK TraySubclass(HWND window, UINT message, WPARAM action, LPARAM data, DWORD_PTR) {
    if (message == setupMessage) {
        if (action == kActionSweepSubmenus) {
            ClosePendingSubmenuPopups();
            return 0;
        }
        if (action == kActionInstall) {
            try {
                return static_cast<LRESULT>(unloading ? TaskbarSetup::Failed : InstallHooks());
            } catch (winrt::hresult_error const& error) {
                Wh_Log(L"XAML hook setup failed (HRESULT 0x%08lX)",
                       static_cast<unsigned long>(error.code().value));
            } catch (...) {
                Wh_Log(L"hook setup failed with an unexpected exception");
            }
            return static_cast<LRESULT>(TaskbarSetup::Failed);
        }

        // kActionCleanup
        try {
            openingHandler.revoke();
            observedMenu = {};
            if (session) {
                auto menu = session->menu;
                menu.Hide();
            }
        } catch (...) {
            Wh_Log(L"taskbar cleanup failed");
        }
        Restore();
        ClosePendingSubmenuPopups(false);
        pendingSubmenuCleanups.reset();
        return 0;
    }
    if (window == trayWindow) {
        if (message == WM_TIMER && action == SubmenuCleanupTimerId()) {
            ClosePendingSubmenuPopups();
            return 0;
        }
        if (message == WM_NCDESTROY) {
            KillTimer(window, SubmenuCleanupTimerId());
            pendingSubmenuCleanups.reset();
        }
    }
    return DefSubclassProc(window, message, action, data);
}

bool FinishTaskbarStartup() noexcept {
    const HWND window = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid{};
    const DWORD thread = window ? GetWindowThreadProcessId(window, &pid) : 0;
    if (!thread) {
        subclassRetryWindow = nullptr;
        return false;
    }
    // Ignore secondary Explorer processes that do not host the taskbar.
    if (pid != GetCurrentProcessId() || unloading) return true;
    if (!GetModuleHandleW(L"Windows.UI.Xaml.dll")) return false;

    subclassPresent = WindhawkUtils::SetWindowSubclassFromAnyThread(window, TraySubclass, 0);
    if (!subclassPresent) {
        if (FindWindowW(L"Shell_TrayWnd", nullptr) != window) {
            subclassRetryWindow = nullptr;
            return false;
        }
        if (std::exchange(subclassRetryWindow, window) != window) return false;
        Wh_Log(L"could not attach to taskbar after retrying");
        return true;
    }
    subclassRetryWindow = nullptr;

    const auto result = static_cast<TaskbarSetup>(SendMessageW(window, setupMessage, kActionInstall, 0));
    if (result == TaskbarSetup::Ready) {
        trayWindow = window;
        trayThread = thread;
        return true;
    }
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(window, TraySubclass);
    subclassPresent = false;
    if (result == TaskbarSetup::WaitForXaml) return false;
    if (result != TaskbarSetup::Failed) {
        if (FindWindowW(L"Shell_TrayWnd", nullptr) != window) return false;
        Wh_Log(L"unexpected setup result (%lld)", static_cast<long long>(result));
    }
    return true;
}

void ArmTaskbarTimer(PTP_TIMER timer, DWORD interval) {
    LARGE_INTEGER delay;
    delay.QuadPart = -static_cast<LONGLONG>(interval) * 10'000;
    FILETIME due{delay.LowPart, static_cast<DWORD>(delay.HighPart)};
    SetThreadpoolTimer(timer, &due, interval, 50);
}

void CALLBACK WaitForTaskbar(PTP_CALLBACK_INSTANCE, PVOID, PTP_TIMER timer) noexcept {
    if (!TryAcquireSRWLockExclusive(&taskbarStartupLock)) return;
    if (!unloading && IsThreadpoolTimerSet(timer)) {
        if (FinishTaskbarStartup()) {
            SetThreadpoolTimer(timer, nullptr, 0, 0);
        } else if (taskbarFastRetryDeadline && GetTickCount64() >= taskbarFastRetryDeadline) {
            taskbarFastRetryDeadline = 0;
            Wh_Log(L"initialization still pending; retrying every two seconds");
            ArmTaskbarTimer(timer, kTaskbarSlowRetryInterval);
        }
    }
    ReleaseSRWLockExclusive(&taskbarStartupLock);
}

}  // namespace

BOOL Wh_ModInit() {
    const HWND window = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid{};
    if (window && GetWindowThreadProcessId(window, &pid) && pid != GetCurrentProcessId()) return FALSE;
    setupMessage = RegisterWindowMessageW(L"Windhawk.WinXMenuEditor.Setup");
    if (!setupMessage) return FALSE;
    LoadSettings();
    return TRUE;
}

void Wh_ModAfterInit() {
    if (FinishTaskbarStartup()) return;

    taskbarStartupTimer = CreateThreadpoolTimer(WaitForTaskbar, nullptr, nullptr);
    if (!taskbarStartupTimer) {
        Wh_Log(L"could not schedule taskbar initialization");
        return;
    }
    taskbarFastRetryDeadline = GetTickCount64() + kTaskbarFastRetryDuration;
    ArmTaskbarTimer(taskbarStartupTimer, kTaskbarRetryInterval);
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModBeforeUninit() {
    unloading = true;
    if (taskbarStartupTimer) {
        AcquireSRWLockExclusive(&taskbarStartupLock);
        SetThreadpoolTimer(taskbarStartupTimer, nullptr, 0, 0);
        ReleaseSRWLockExclusive(&taskbarStartupLock);
        WaitForThreadpoolTimerCallbacks(taskbarStartupTimer, TRUE);
        CloseThreadpoolTimer(taskbarStartupTimer);
        taskbarStartupTimer = nullptr;
    }
    if (subclassPresent && IsWindow(trayWindow)) {
        SendMessageW(trayWindow, setupMessage, kActionCleanup, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(trayWindow, TraySubclass);
    }
}

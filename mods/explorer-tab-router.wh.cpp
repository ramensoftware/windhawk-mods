// ==WindhawkMod==
// @id              explorer-tab-router
// @name            Explorer Tab Router
// @name:zh-CN      资源管理器页签路由
// @description     Reuse and activate Explorer folder tabs, preserve file selection and explicit new windows
// @description:zh-CN 复用并切换资源管理器页签，保留文件选中状态和明确的新窗口操作
// @version         1.1.7
// @author          afate123
// @github          https://github.com/afate123
// @license         MIT
// @architecture    x86-64
// @include         explorer.exe
// @include         rundll32.exe
// @compilerOptions -lole32 -loleaut32 -lshlwapi -lshell32 -luuid -lbcrypt
// ==/WindhawkMod==

/*
MIT License

Copyright (c) ALMAS CP
Copyright (c) Explorer Tab Router contributors
Copyright (c) 2026 AFuatK
Copyright (c) 2026 zcfchina

Routing refinements adapted from Explorer Smart Tabs 2.0.4 (AFuatK).
Window presentation adapted from zcfchina's PRs #1 and #3.
Direct folder creation adapted from AFuatK's PR #2.

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*/

// clang-format off
// ==WindhawkModReadme==
/*
# Explorer Tab Router / 资源管理器页签路由

![External folder requests become tabs; reopening reuses a tab / 外部打开转为页签，重复请求复用页签](https://raw.githubusercontent.com/afate123/windhawk-mods/d3c374a386345b893a2318a483ff1adb0690dd2f/assets/explorer-tab-router.gif)

## English

Explorer Tab Router keeps ordinary folder-opening requests together in Windows 11 File Explorer while preserving explicit requests for a separate window.

### Behavior

- **Open a folder externally:** reuse and activate an existing tab for that folder. If the folder is not open, route the new folder window into a tab in an existing Explorer window.
- **Show a file in its folder:** activate the matching folder tab and preserve the requested file selection.
- **Open in new tab from a folder context menu:** create a new tab and switch to it automatically, including when that folder already has another tab. Middle-click, background tab creation, and restored tabs keep their native activation behavior.
- **Open in new window:** keep the explicitly requested window separate.
- **Hold Shift while opening a folder:** bypass ordinary window-to-tab routing and keep a separate window.

On supported Explorer builds, the router opens new tabs directly at the requested folder. One preloaded window per process can remain transparent and off the taskbar until needed. See [AFuatK’s direct-tab proposal](https://github.com/afate123/windhawk-mods/pull/2) and [zcfchina’s preloading fix](https://github.com/afate123/windhawk-mods/pull/3).

Routing and window presentation improvements draw on [AFuatK’s work](https://github.com/ramensoftware/windhawk-mods/pull/9017) and [zcfchina’s contribution](https://github.com/afate123/windhawk-mods/pull/1).

Enable the mod in Windhawk, then use File Explorer and other applications normally. Folder routing and tab activation do not require a separate application list. Control Panel and unsupported shell locations are allowed to remain in their own windows.

### Settings

Window routing, matching-tab reuse during routing, folder-menu new-tab activation, and ShellWindows lookup activation can be enabled independently. All four are enabled by default.

By default, the router prefers the active Explorer window and reuses tabs across windows. Home reuse and display preference are opt-in. The tab limit applies only to routed additions. Keeping the window in the background still allows tab switching.

Path filters match whole components. Enter a full path such as C:\Projects, %USERPROFILE%\Downloads, a Shell alias such as shell:Downloads, or a ::{GUID} parsing name. Include-only mode needs at least one valid path. An empty list in that mode routes nothing.

The lookup compatibility option is needed by some external folder-opening and file-reveal requests. The ShellWindows query interface does not say whether a caller intends to open a folder or only inspect it. With this option enabled, a successful read-only query can also switch tabs. Disable it if query-triggered activation is undesirable; some external requests will then no longer switch an existing tab. Delayed lookup activation is canceled if the user switches to another foreground window or selects a different tab before it runs.

### Source and conflicting mods

This mod builds on the routing approach introduced by [Explorer Single Window Tabs](https://windhawk.net/mods/explorer-single-window-tabs) by [ALMAS CP](https://github.com/almas-cp). It adds existing-tab reuse and activation, file-selection preservation, explicit-window handling, automatic new-tab activation, and managed presentation recovery.

**Disable Explorer Single Window Tabs and Explorer Smart Tabs before enabling Explorer Tab Router.**

### Compatibility and limitations

Windows 11 x64 with native File Explorer tabs is required. This mod uses internal shell symbols, which are checked when it loads. A future Windows update can require a compatibility update.

For routing between Explorer processes, use windows on the same desktop and at the same privilege level. Mixing ordinary and elevated Explorer windows is outside the supported configuration.

Ctrl+N and dragging a tab into a separate window can create frames without the explicit folder-menu intent this mod recognizes. Those frames may be routed back into tabs. Disable window routing when you need to retain them as separate windows.

Some requests are handled through a temporary transparent Explorer window before routing completes. This is not a guarantee of entirely window-free navigation. If a request cannot be completed safely, the temporary window is restored instead of discarding the request. Window presentation state, including existing layered transparency, is restored on recovery.

Tab activation resolves the target window handle against Explorer's current tab order and issues one verified selection command. It does not step through unrelated tabs. If the required internal activation symbols are unavailable or the tab changes during resolution, activation fails safely; a routing failure restores the original window. Navigation completion uses browser events with bounded direct-view checks for providers that omit events.

If tab navigation cannot be confirmed before the timeout, the original window is restored. A slow location, such as a network share, can finish loading in the tab later and leave both copies open.

The mod is distributed under the MIT license.

## 简体中文

资源管理器页签路由将普通的文件夹打开请求集中到 Windows 11 资源管理器页签中，同时保留明确要求打开独立窗口的操作。

### 使用行为

- **从外部应用打开文件夹：** 已有相同目录页签时，复用并切换过去；尚未打开时，将新目录窗口转入现有资源管理器的页签。
- **在文件夹中显示文件：** 切换到对应目录页签，并保留目标文件的选中状态。
- **文件夹右键菜单中的“在新标签页中打开”：** 新建页签并自动切换，即使相同目录已有其他页签。中键、其他后台创建及启动恢复的页签保持系统原有的激活行为。
- **在新窗口中打开：** 保留明确请求的独立窗口。
- **按住 Shift 打开文件夹：** 绕过普通窗口转页签行为，保留独立窗口。

在 Windhawk 中启用后即可正常使用，不需要逐个添加应用名单。控制面板及不支持的 Shell 位置可以保持独立窗口。

### 设置

窗口转页签、路由时复用相同目录、文件夹菜单新页签自动激活、ShellWindows 查询命中后激活，可分别开关；默认全部启用。

查询兼容开关用于部分外部打开目录和文件定位请求。ShellWindows 查询接口不区分“打开文件夹”和“只检查是否已打开”，因此启用后，成功的纯查询也可能切换页签。若不希望查询触发切换，可关闭此项；部分外部请求也会因此不再自动切换已有页签。延迟执行查询激活前，若用户已转到其他前台窗口或切换了不同页签，会取消这次延迟激活。

默认优先使用活动窗口，跨窗口复用页签。主页复用和同屏优先需要单独开启。数量上限仅限制路由新增的页签。关闭窗口置前后仍可切换页签。

路径列表按完整目录名匹配，支持 C:\Projects、%USERPROFILE%\Downloads、shell:Downloads 和 ::{GUID} 解析名。仅包含模式至少需要一个有效路径，列表为空时所有目录均不路由。

在支持的资源管理器版本上，路由器会尝试让新标签直接打开目标目录。每个进程最多保留一个透明且不显示任务栏按钮的预加载窗口，直到需要使用。感谢 [AFuatK 的直接打开方案](https://github.com/afate123/windhawk-mods/pull/2) 和 [zcfchina 的预加载修复](https://github.com/afate123/windhawk-mods/pull/3)。

路由和窗口显示改进参考了 [AFuatK 的方案](https://github.com/ramensoftware/windhawk-mods/pull/9017) 和 [zcfchina 的贡献](https://github.com/afate123/windhawk-mods/pull/1)。

### 来源与冲突提示

本 mod 基于 [ALMAS CP](https://github.com/almas-cp) 的 [Explorer Single Window Tabs](https://windhawk.net/mods/explorer-single-window-tabs) 路由思路扩展，增加已有页签复用与切换、文件选中保留、明确的新窗口请求识别、新页签自动激活，以及窗口状态恢复管理。

**启用本模组前，请先停用 Explorer Single Window Tabs 和 Explorer Smart Tabs，避免路由冲突。**

### 兼容性与限制

需要 Windows 11 x64 以及支持原生页签的资源管理器。加载时会检查所需的系统内部符号，未来 Windows 更新可能需要同步更新兼容实现。

在资源管理器进程之间路由时，请使用同一桌面、相同权限级别的窗口；混用普通权限和管理员权限的资源管理器窗口不属于支持范围。

Ctrl+N 和将页签拖出为独立窗口，可能不携带本 mod 能识别的文件夹菜单意图，因此产生的窗口仍可能被合并回页签；需要保留这些独立窗口时，可关闭窗口转页签设置。

部分请求会先经过临时透明窗口，再完成页签路由，因此不保证整个过程完全不创建窗口。无法安全完成时会恢复临时窗口，避免丢弃打开请求；恢复时会还原原有窗口显示状态，包括已有的分层透明属性。

页签切换会先按窗口句柄查找当前页签位置，再发出一次经过验证的切换命令，不再逐个显示其他页签。所需内部接口缺失或查找期间目标发生变化时，会安全终止激活；路由失败时恢复原窗口。导航完成优先使用浏览器事件；缺少事件时只进行有限次直接视图检查。

如果超时前无法确认页签导航完成，会恢复原窗口。网络共享等加载较慢的位置可能随后在页签中打开，此时两处都会保留该目录。

本 mod 使用 MIT 许可。

*/
// ==/WindhawkModReadme==
// clang-format on

// clang-format off
// ==WindhawkModSettings==
/*
- mergeWindows: true
  $name: Route ordinary folder windows into tabs
  $name:zh-CN: 将普通文件夹窗口转入页签
- reuseTabs: true
  $name: Reuse matching tabs while routing
  $name:zh-CN: 路由时复用已有相同目录页签
- activateNewTabs: true
  $name: Activate new tabs opened from folder context menus
  $name:zh-CN: 自动切换文件夹右键菜单打开的新页签
- activateShellLookups: true
  $name: Activate shell lookup matches (compatibility)
  $name:zh-CN: 激活 Shell 查询命中的页签（兼容功能）
  $description: Needed by some external open/reveal requests. Shell lookups do not identify user intent, so a read-only query can also activate a matching tab. Disable to prevent lookup-triggered activation.
  $description:zh-CN: 部分外部打开和文件定位请求需要此功能。Shell 查询不提供用户意图，因此纯查询也可能激活对应页签；关闭后不再由查询触发切换。
- deduplicateInTargetOnly: false
  $name: "Limit duplicate checks to the target window"
  $name:zh-CN: "仅在目标窗口内检查重复页签"
  $description: "Only reuse a matching tab in the window chosen for this request. Other windows are left alone."
  $description:zh-CN: "只在本次接收文件夹的窗口内复用相同目录页签，其他窗口不参与去重。"
- preferSameMonitor: false
  $name: "Prefer the display of the initiating foreground window"
  $name:zh-CN: "优先使用操作时前台窗口所在的显示器"
  $description: "Prefer an eligible window on the display of the foreground app when opening the folder."
  $description:zh-CN: "优先使用打开目录时前台应用所在屏幕上的可用窗口。"
- firstWindow: false
  $name: "Use the first eligible window instead of preferring the active one"
  $name:zh-CN: "优先使用首个可用窗口，关闭时优先当前活动窗口"
  $description: "Use the first eligible Explorer window in the search order."
  $description:zh-CN: "按查找顺序选择第一个可用的资源管理器窗口。"
- reuseHomeTab: false
  $name: "Reuse a single idle Home tab with no selection"
  $name:zh-CN: "复用唯一且没有选中项目的空闲主页页签"
  $description: "Navigate an idle Home tab only if it is the sole tab and has nothing selected."
  $description:zh-CN: "仅在窗口只剩一个空闲主页页签且未选中任何项目时复用它。"
- ctrlBypassDeduplicate: false
  $name: "Hold Ctrl to skip matching-tab reuse"
  $name:zh-CN: "按住 Ctrl 跳过已有页签复用"
  $description: "Hold Ctrl to skip duplicate checks. The folder can still open as a tab."
  $description:zh-CN: "按住 Ctrl 时跳过重复目录检查，仍允许打开为页签。"
- ignoreShift: false
  $name: "Ignore Shift when deciding whether to route"
  $name:zh-CN: "路由时忽略 Shift 键"
  $description: "Keep routing even when Shift is held. Explicit new-window commands still take priority."
  $description:zh-CN: "按住 Shift 时仍执行路由，明确的新窗口命令仍优先。"
- keepInBackground: false
  $name: "Do not request foreground activation (tabs can still switch)"
  $name:zh-CN: "不将目标窗口置前（仍可切换页签）"
  $description: "Skip foreground activation requests from the router. The selected tab can still change."
  $description:zh-CN: "路由时不主动将窗口置前，窗口内仍可切换页签。"
- skipVirtualFolders: false
  $name: "Skip virtual shell folders"
  $name:zh-CN: "跳过虚拟文件夹"
  $description: "Leave virtual Shell locations such as Home in their own windows."
  $description:zh-CN: "主页等虚拟 Shell 位置保留独立窗口。"
- maxTabsPerWindow: 0
  $name: "Tab limit for new tabs per window (0 unlimited, up to 100)"
  $name:zh-CN: "每个窗口新建页签上限（0 不限，最大 100）"
  $description: "Only limits tabs added by the router. Manual tabs remain unrestricted. Zero disables the limit."
  $description:zh-CN: "只限制路由新增的页签，手动新建不受限制。填 0 表示不限。"
- includeOnly: false
  $name: "Only route listed paths (empty list routes none)"
  $name:zh-CN: "仅路由列表中的路径（空列表不路由任何目录）"
  $description: "Only route matches in the path list. An empty list disables routing for all folders."
  $description:zh-CN: "仅路由路径列表命中的目录。列表为空时所有目录均不路由。"
- matchSubfolders: false
  $name: "Also match subfolders"
  $name:zh-CN: "同时匹配子文件夹"
  $description: "Include descendants of each entry. A similarly named sibling does not match."
  $description:zh-CN: "同时匹配列表中目录的所有下级目录，不匹配名称前缀相同的同级目录。"
- filterPaths: [""]
  $name: "Paths (excluded by default, absolute or Shell paths, up to 64)"
  $name:zh-CN: "路径列表（默认排除，填写绝对路径或 Shell 地址，最多 64 条）"
  $description: "Use full paths, %USERPROFILE%\\Downloads, shell:Downloads or ::{GUID}. Paths copied with surrounding quotes are accepted. Matches are excluded by default."
  $description:zh-CN: "支持完整路径、%USERPROFILE%\\Downloads、shell:Downloads 和 ::{GUID}。支持带双引号的复制路径，默认排除列表中的目录。"
*/
// ==/WindhawkModSettings==
// clang-format on

#include <bcrypt.h>
#include <exdisp.h>
#include <exdispid.h>
#include <ocidl.h>
#include <olectl.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <windhawk_utils.h>
#include <windows.h>
#include <wrl/client.h>
#include <cwchar>
#include <iterator>

#include <algorithm>
#include <array>
#include <atomic>
#include <condition_variable>
#include <deque>
#include <functional>
#include <limits>
#include <memory>
#include <mutex>
#include <new>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct RouteOptions {
    bool deduplicateAcrossWindows = true;
    bool preferSameMonitor = false;
    bool firstWindow = false;
    bool reuseHomeTab = false;
    bool includeVirtualFolders = true;
    int maxTabsPerWindow = 0;
    bool includeOnly = false;
    bool matchSubfolders = false;
    std::vector<std::wstring> paths;
};

static std::wstring FilterName(std::wstring path) {
    for (auto& ch : path)
        if (ch == L'/') ch = L'\\';
    while (!path.empty() && path.back() == L'\\') path.pop_back();
    return path;
}

static bool EqualName(std::wstring_view a, std::wstring_view b) {
    return a.size() == b.size() && !a.empty() &&
           CompareStringOrdinal(a.data(), static_cast<int>(a.size()),
                                b.data(), static_cast<int>(b.size()), TRUE) == CSTR_EQUAL;
}

static bool RouteAllowed(const RouteOptions& opts, std::wstring_view name) {
    if (!opts.includeVirtualFolders &&
        (EqualName(name.substr(0, 3), L"::{") || EqualName(name.substr(0, 6), L"shell:")))
        return false;
    if (opts.paths.empty()) return !opts.includeOnly;
    auto normalized = FilterName(std::wstring(name));
    const std::wstring_view path(normalized);
    for (const auto& item : opts.paths) {
        if ((path.size() == item.size() ||
             (opts.matchSubfolders && path.size() > item.size() &&
              path[item.size()] == L'\\')) &&
            EqualName(path.substr(0, item.size()), item))
            return opts.includeOnly;
    }
    return !opts.includeOnly;
}

static std::mutex g_policyLock;
static std::shared_ptr<const RouteOptions> g_policy = std::make_shared<RouteOptions>();
static std::shared_ptr<const RouteOptions> Options() {
    std::lock_guard lock(g_policyLock);
    return g_policy;
}

// Resolve settings only on the COM-initialized router worker. Avoid Shell
// lookups for filesystem paths: an offline UNC share must not stall routing.
static std::wstring ResolveFilter(std::wstring text) {
    if (text.size() > 32767) return {};
    constexpr wchar_t spaces[] = L" \t\r\n\v\f\u3000";
    const auto first = text.find_first_not_of(spaces);
    if (first == std::wstring::npos) return {};
    text = text.substr(first, text.find_last_not_of(spaces) - first + 1);
    if (text.size() >= 2 && text.front() == L'"' && text.back() == L'"')
        text = text.substr(1, text.size() - 2);
    if (text.empty() || text.find(L'"') != std::wstring::npos) return {};
    if (text.find(L'%') != std::wstring::npos) {
        DWORD size = ExpandEnvironmentStringsW(text.c_str(), nullptr, 0);
        if (!size || size > 32768) return {};
        std::wstring expanded(size, L'\0');
        DWORD used = ExpandEnvironmentStringsW(text.c_str(), expanded.data(), size);
        if (!used || used > size) return {};
        expanded.resize(used - 1);
        text = std::move(expanded);
    }
    if (text.starts_with(L"::{") ||
        (text.size() >= 6 && EqualName(std::wstring_view(text).substr(0,6), L"shell:"))) {
        PIDLIST_ABSOLUTE pidl = nullptr;
        PWSTR raw = nullptr;
        HRESULT hr = SHParseDisplayName(text.c_str(), nullptr, &pidl, 0, nullptr);
        if (SUCCEEDED(hr) && pidl)
            hr = SHGetNameFromIDList(pidl, SIGDN_DESKTOPABSOLUTEPARSING, &raw);
        CoTaskMemFree(pidl);
        std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> name(raw, CoTaskMemFree);
        if (SUCCEEDED(hr) && raw && *raw) return FilterName(raw);
        return text.starts_with(L"::{") ? FilterName(text) : std::wstring{};
    }
    std::replace(text.begin(), text.end(), L'/', L'\\');
    if (!text.starts_with(L"\\\\") &&
        !(text.size() >= 3 && text[1] == L':' && text[2] == L'\\')) return {};
    DWORD size = GetFullPathNameW(text.c_str(), 0, nullptr, nullptr);
    if (!size || size > 32768) return {};
    std::wstring full(size, L'\0');
    DWORD used = GetFullPathNameW(text.c_str(), size, full.data(), nullptr);
    if (!used || used >= size) return {};
    full.resize(used);
    return FilterName(std::move(full));
}

static std::shared_ptr<const RouteOptions> WorkerOptions() {
    // Keep the old snapshot alive until after the new one is resolved.
    // Shell parsing can pump messages, so never hold the policy mutex here.
    static std::shared_ptr<const RouteOptions> source, resolved;
    auto current = Options();
    if (current->paths.empty()) return current;
    if (source == current) return resolved;
    auto next = std::make_shared<RouteOptions>(*current);
    next->paths.clear();
    for (const auto& item : current->paths) {
        auto path = ResolveFilter(item);
        if (!path.empty()) next->paths.push_back(std::move(path));
        else Wh_Log(L"Unrecognized folder filter");
    }
    source = current;
    resolved = next;
    return next;
}

struct RouterSettings {
    std::atomic<bool> mergeWindows{true};
    std::atomic<bool> reuseTabs{true};
    std::atomic<bool> activateNewTabs{true};
    std::atomic<bool> activateShellLookups{true};
    std::atomic<bool> shiftOpensNewWindow{true};
    std::atomic<bool> ctrlBypassDeduplicate{false};
    std::atomic<bool> focusWindow{true};
};
static RouterSettings g_settings;
static void LoadSettings() {
    g_settings.mergeWindows = Wh_GetIntSetting(L"mergeWindows") != 0;
    g_settings.reuseTabs = Wh_GetIntSetting(L"reuseTabs") != 0;
    g_settings.activateNewTabs = Wh_GetIntSetting(L"activateNewTabs") != 0;
    g_settings.activateShellLookups =
        Wh_GetIntSetting(L"activateShellLookups") != 0;
    auto opts = std::make_shared<RouteOptions>();
    opts->deduplicateAcrossWindows = Wh_GetIntSetting(L"deduplicateInTargetOnly") == 0;
    opts->preferSameMonitor = Wh_GetIntSetting(L"preferSameMonitor") != 0;
    opts->firstWindow = Wh_GetIntSetting(L"firstWindow") != 0;
    opts->reuseHomeTab = Wh_GetIntSetting(L"reuseHomeTab") != 0;
    g_settings.ctrlBypassDeduplicate = Wh_GetIntSetting(L"ctrlBypassDeduplicate") != 0;
    g_settings.shiftOpensNewWindow = Wh_GetIntSetting(L"ignoreShift") == 0;
    g_settings.focusWindow = Wh_GetIntSetting(L"keepInBackground") == 0;
    opts->includeVirtualFolders = Wh_GetIntSetting(L"skipVirtualFolders") == 0;
    opts->maxTabsPerWindow = std::clamp(Wh_GetIntSetting(L"maxTabsPerWindow"), 0, 100);
    opts->includeOnly = Wh_GetIntSetting(L"includeOnly") != 0;
    opts->matchSubfolders = Wh_GetIntSetting(L"matchSubfolders") != 0;
    for (int i = 0; i < 64; ++i) {
        auto value = WindhawkUtils::StringSetting::make(L"filterPaths[%d]", i);
        if (!*value.get()) continue;
        std::wstring path(value.get());
        if (!path.empty()) opts->paths.push_back(std::move(path));
    }
    std::lock_guard lock(g_policyLock);
    g_policy = std::move(opts);
}

namespace etr {
inline bool HasWindowClass(HWND window, PCWSTR expected) noexcept {
    wchar_t name[64]{};
    return GetClassNameW(window, name, static_cast<int>(std::size(name))) &&
           wcscmp(name, expected) == 0;
}

inline constexpr wchar_t kAwaitShowProperty[] = L"ETR.AwaitFirstShow";
inline constexpr wchar_t kRedirectingProperty[] = L"ETR.Redirecting";
inline constexpr wchar_t kConstructionShowProperty[] = L"ETR.ConstructionShow";

inline bool IsStagingFrame(HWND window) noexcept {
    if (GetPropW(window, kRedirectingProperty) ||
        GetPropW(window, kConstructionShowProperty))
        return true;
    BYTE alpha = 255;
    DWORD flags = 0;
    if (GetLayeredWindowAttributes(window, nullptr, &alpha, &flags))
        return (flags & LWA_ALPHA) && alpha == 0;
    // A newly allocated layered tool frame may not have alpha metadata yet.
    // It must not become another rapid open's destination.
    constexpr LONG_PTR pendingStyle = WS_EX_LAYERED | WS_EX_TOOLWINDOW;
    return (GetWindowLongPtrW(window, GWL_EXSTYLE) & pendingStyle) == pendingStyle;
}
inline bool CanHostFrame(HWND frame, HWND excluded = nullptr) noexcept {
    return frame && frame != GetAncestor(excluded, GA_ROOT) &&
           HasWindowClass(frame, L"CabinetWClass") && IsWindowVisible(frame) &&
           !IsStagingFrame(frame);
}
inline int TabCount(HWND frame) {
    int count = 0;
    for (HWND tab = nullptr;
         (tab = FindWindowExW(frame, tab, L"ShellTabWindowClass", nullptr));)
        ++count;
    return count;
}
inline bool IsHome(std::wstring_view name) {
    return EqualName(name, L"::{F874310E-B6B7-47DC-BC84-B9E6B38F5903}") ||
           EqualName(name, L"shell:::{F874310E-B6B7-47DC-BC84-B9E6B38F5903}");
}
}  // namespace etr

// Link bcrypt, ole32 and shell32. Win11 x64, same desktop / integrity level.
// Initialize once before publishing the instance to other threads. Publish
// anchors must be top-level windows. Explicitly call Close before destroying
// the instance; its destructor deliberately performs no Win32 cleanup. Caller
// must join users before destruction. The 128 property cap is a soft concurrent
// limit: racing publishers can transiently exceed it by the number of in-flight
// publishers.
namespace etr {
enum class IntentPropertyKind { Window, Tab, MenuWindow };

class IntentPropertyChannel {
    static constexpr wchar_t kNamespace[] = L"ETR.Intent.1.";
    static constexpr ULONGLONG kLifetime = 10000;
    static constexpr size_t kCapacity = 128;
    std::atomic<bool> ready_{false};
    std::atomic<bool> closing_{false};
    std::atomic<ULONGLONG> sequence_{0};
    wchar_t
        origin_[40]{};  // Immutable after Initialize; Close never clears it.

    struct Candidate {
        std::wstring name;
        ULONGLONG expiry;
    };
    struct Snapshot {
        std::vector<Candidate> items;
        const wchar_t* prefix = kNamespace;
        size_t prefixLength = std::size(kNamespace) - 1;
        bool failed = false;
    };
    static BOOL CALLBACK Collect(HWND,
                                 LPWSTR name,
                                 HANDLE value,
                                 ULONG_PTR data) noexcept {
        auto& snapshot = *reinterpret_cast<Snapshot*>(data);
        if (IS_INTRESOURCE(name) ||
            std::wcsncmp(name, snapshot.prefix, snapshot.prefixLength))
            return TRUE;
        try {
            snapshot.items.push_back(
                {name,
                 static_cast<ULONGLONG>(reinterpret_cast<ULONG_PTR>(value))});
        } catch (...) {
            snapshot.failed = true;
            return FALSE;
        }
        return TRUE;
    }
    static bool Read(HWND anchor, Snapshot& snapshot) noexcept {
        // EnumPropsEx returns -1 for a window with no properties as well as
        // some errors; SetProp/RemoveProp remain the authority for those cases.
        EnumPropsExW(anchor, Collect, reinterpret_cast<LPARAM>(&snapshot));
        return !snapshot.failed;
    }
    static bool ValidKind(IntentPropertyKind kind) noexcept {
        return kind == IntentPropertyKind::Window ||
               kind == IntentPropertyKind::MenuWindow ||
               kind == IntentPropertyKind::Tab;
    }
    static wchar_t KindLetter(IntentPropertyKind kind) noexcept {
        if (kind == IntentPropertyKind::MenuWindow) return L'M';
        return kind == IntentPropertyKind::Window ? L'W' : L'T';
    }
    static bool Hash(PCIDLIST_ABSOLUTE pidl, wchar_t (&hex)[65]) noexcept {
        if (!pidl)
            return false;
        // System-provided, valid PIDLs are required. Include the terminating
        // item.
        const UINT bytes = ILGetSize(pidl);
        if (bytes < sizeof(USHORT))
            return false;
        unsigned char digest[32]{};
        const NTSTATUS status =
            BCryptHash(BCRYPT_SHA256_ALG_HANDLE, nullptr, 0,
                       reinterpret_cast<PUCHAR>(const_cast<ITEMIDLIST*>(pidl)),
                       bytes, digest, sizeof(digest));
        if (status < 0)
            return false;
        constexpr wchar_t digits[] = L"0123456789abcdef";
        for (size_t i = 0; i < sizeof(digest); ++i) {
            hex[2 * i] = digits[digest[i] >> 4];
            hex[2 * i + 1] = digits[digest[i] & 15];
        }
        hex[64] = L'\0';
        return true;
    }
    static std::wstring Prefix(IntentPropertyKind kind, const wchar_t* hash) {
        std::wstring name = kNamespace;
        name += KindLetter(kind);
        name += L'.';
        name += hash;
        name += L'.';
        return name;
    }
    ULONGLONG Next() noexcept {
        ULONGLONG previous = sequence_.load(std::memory_order_relaxed);
        do {
            if (previous == std::numeric_limits<ULONGLONG>::max())
                return 0;
        } while (!sequence_.compare_exchange_weak(previous, previous + 1,
                                                  std::memory_order_relaxed));
        return previous + 1;
    }
    static size_t Prune(HWND anchor,
                        Snapshot& snapshot,
                        ULONGLONG now) noexcept {
        size_t active = 0;
        for (const auto& item : snapshot.items) {
            if (!item.expiry || item.expiry <= now)
                RemovePropW(anchor, item.name.c_str());
            else
                ++active;
        }
        return active;
    }
    struct Scan {
        IntentPropertyChannel* self;
        const wchar_t* prefix;
        size_t prefixLength;
        ULONGLONG now;
        bool consumed = false;
    };
    static BOOL CALLBACK ConsumeWindow(HWND window, LPARAM data) noexcept {
        auto& scan = *reinterpret_cast<Scan*>(data);
        if (HasWindowClass(window, L"CabinetWClass"))
            scan.consumed = scan.self->ConsumePrefix(
                window, scan.prefix, scan.prefixLength, scan.now);
        return !scan.consumed;
    }
    bool ConsumePrefix(HWND anchor,
                       const wchar_t* prefix,
                       size_t length,
                       ULONGLONG now) noexcept {
        if (Closing())
            return false;
        Snapshot snapshot;
        snapshot.prefix = prefix;
        snapshot.prefixLength = length;
        if (!Read(anchor, snapshot))
            return false;
        for (const auto& item : snapshot.items) {
            if (Closing())
                return false;
            // RemoveProp atomically returns the exact unique-name ticket.
            const auto expiry =
                static_cast<ULONGLONG>(reinterpret_cast<ULONG_PTR>(
                    RemovePropW(anchor, item.name.c_str())));
            if (expiry > now)
                return true;
        }
        return false;
    }
    struct Cleanup {
        const IntentPropertyChannel* self;
        bool all;
        IntentPropertyKind kind;
        ULONGLONG token;
    };
    static BOOL CALLBACK CleanupWindow(HWND window, LPARAM data) noexcept {
        auto& cleanup = *reinterpret_cast<Cleanup*>(data);
        // The callback catches every allocation failure. No property is changed
        // during EnumPropsEx itself; partial snapshots are safe to clean too.
        try {
            Snapshot snapshot;
            Read(window, snapshot);
            if (snapshot.items.empty())
                return TRUE;
            std::wstring suffix = L".";
            suffix += cleanup.self->origin_;
            suffix += L'.';
            if (!cleanup.all)
                suffix += std::to_wstring(cleanup.token);
            for (const auto& item : snapshot.items) {
                constexpr size_t kindOffset = std::size(kNamespace) - 1;
                constexpr size_t originOffset = kindOffset + 2 + 64;
                if (item.name.size() <= originOffset ||
                    item.name[originOffset] != L'.')
                    continue;
                if (cleanup.all) {
                    if (item.name.compare(originOffset, suffix.size(),
                                          suffix) == 0)
                        RemovePropW(window, item.name.c_str());
                } else if (item.name[kindOffset] == KindLetter(cleanup.kind) &&
                           item.name.compare(originOffset, std::wstring::npos,
                                             suffix) == 0)
                    RemovePropW(window, item.name.c_str());
            }
        } catch (...) { /* Best effort; tickets expire independently in 10s. */
        }
        return TRUE;
    }

   public:
    IntentPropertyChannel() noexcept = default;
    ~IntentPropertyChannel() = default;  // Never perform Win32 calls at unload.
    IntentPropertyChannel(const IntentPropertyChannel&) = delete;
    IntentPropertyChannel& operator=(const IntentPropertyChannel&) = delete;

    bool Initialize() noexcept {
        static_assert(sizeof(ULONG_PTR) == sizeof(ULONGLONG),
                      "Intent channel requires x64");
        if (Closing())
            return false;
        if (Ready())
            return true;
        GUID guid{};
        if (FAILED(CoCreateGuid(&guid)) ||
            !StringFromGUID2(guid, origin_,
                             static_cast<int>(std::size(origin_))))
            return false;
        ready_.store(true, std::memory_order_release);
        return true;
    }
    bool Ready() const noexcept {
        return ready_.load(std::memory_order_acquire) && !Closing();
    }
    bool Closing() const noexcept {
        return closing_.load(std::memory_order_acquire);
    }

    ULONGLONG Publish(HWND anchor,
                      IntentPropertyKind kind,
                      PCIDLIST_ABSOLUTE pidl,
                      ULONGLONG now) noexcept {
        if (!Ready() || !anchor || !ValidKind(kind) ||
            now > std::numeric_limits<ULONGLONG>::max() - kLifetime)
            return 0;
        wchar_t hash[65];
        if (!Hash(pidl, hash))
            return 0;
        try {
            Snapshot before;
            if (!Read(anchor, before) ||
                Prune(anchor, before, now) >= kCapacity || Closing())
                return 0;
            const ULONGLONG token = Next();
            if (!token)
                return 0;
            std::wstring name = Prefix(kind, hash);
            name += origin_;
            name += L'.';
            name += std::to_wstring(token);
            if (Closing() ||
                !SetPropW(anchor, name.c_str(),
                          reinterpret_cast<HANDLE>(
                              static_cast<ULONG_PTR>(now + kLifetime))))
                return 0;
            // Always undo a late insertion if Close raced the enumeration.
            if (Closing()) {
                RemovePropW(anchor, name.c_str());
                return 0;
            }
            Snapshot after;
            if (!Read(anchor, after) || Prune(anchor, after, now) > kCapacity ||
                Closing()) {
                RemovePropW(anchor, name.c_str());
                return 0;
            }
            return token;
        } catch (...) {
            return 0;
        }
    }
    bool ConsumeAt(HWND anchor,
                   IntentPropertyKind kind,
                   PCIDLIST_ABSOLUTE pidl,
                   ULONGLONG now) noexcept {
        if (!Ready() || !anchor || !ValidKind(kind))
            return false;
        wchar_t hash[65];
        if (!Hash(pidl, hash))
            return false;
        try {
            std::wstring prefix = Prefix(kind, hash);
            return ConsumePrefix(anchor, prefix.c_str(), prefix.size(), now);
        } catch (...) {
        }
        return false;
    }
    bool Consume(IntentPropertyKind kind,
                 PCIDLIST_ABSOLUTE pidl,
                 ULONGLONG now) noexcept {
        if (!Ready() || !pidl || !ValidKind(kind))
            return false;
        wchar_t hash[65];
        if (!Hash(pidl, hash))
            return false;
        try {
            std::wstring prefix = Prefix(kind, hash);
            Scan scan{this, prefix.c_str(), prefix.size(), now};
            EnumWindows(ConsumeWindow, reinterpret_cast<LPARAM>(&scan));
            return scan.consumed;
        } catch (...) {
            return false;
        }
    }
    void Cancel(IntentPropertyKind kind, ULONGLONG token) noexcept {
        if (!ready_.load(std::memory_order_acquire) || !token ||
            !ValidKind(kind))
            return;
        Cleanup cleanup{this, false, kind, token};
        EnumWindows(CleanupWindow, reinterpret_cast<LPARAM>(&cleanup));
    }
    void Close() noexcept {
        closing_.store(true, std::memory_order_release);
        if (!ready_.load(std::memory_order_acquire))
            return;
        Cleanup cleanup{this, true, IntentPropertyKind::Window, 0};
        EnumWindows(CleanupWindow, reinterpret_cast<LPARAM>(&cleanup));
    }
};
}  // namespace etr

namespace etr {
enum class DestinationKind { Unavailable, ShellAlias, ControlPanel, Folder };

constexpr wchar_t FoldShellAscii(wchar_t c) noexcept {
    return c >= L'A' && c <= L'Z' ? c + (L'a' - L'A') : c;
}
constexpr bool ShellPrefixEqual(std::wstring_view value,
                                std::wstring_view prefix) noexcept {
    if (value.size() < prefix.size())
        return false;
    for (size_t i = 0; i < prefix.size(); ++i)
        if (FoldShellAscii(value[i]) != FoldShellAscii(prefix[i]))
            return false;
    return true;
}
constexpr DestinationKind ClassifyShellDestination(
    std::wstring_view address) noexcept {
    if (address.empty())
        return DestinationKind::Unavailable;
    if (ShellPrefixEqual(address, L"shell:::{"))
        return DestinationKind::ShellAlias;
    // Interpret a namespace root, never a GUID embedded in a filesystem name.
    constexpr std::array roots = {
        std::wstring_view{L"::{26EE0668-A00A-44D7-9371-BEB064C98683}"},
        std::wstring_view{L"::{21EC2020-3AEA-1069-A2DD-08002B30309D}"},
        std::wstring_view{L"::{5399E694-6CE5-4D6C-8FCE-1D8870FDCBA0}"}};
    if (ShellPrefixEqual(address, L"::{")) {
        for (size_t offset = 0; offset < address.size();) {
            auto component = address.substr(offset);
            for (auto root : roots)
                if (ShellPrefixEqual(component, root) &&
                    (component.size() == root.size() ||
                     component[root.size()] == L'\\' ||
                     component[root.size()] == L'/'))
                    return DestinationKind::ControlPanel;
            size_t next = address.find_first_of(L"\\/", offset);
            if (next == address.npos)
                break;
            offset = next + 1;
        }
    }
    return DestinationKind::Folder;
}
}  // namespace etr

namespace etr {
using Microsoft::WRL::ComPtr;
struct ShellMemoryDeleter {
    void operator()(void* p) const noexcept { CoTaskMemFree(p); }
};
using OwnedPidl = std::unique_ptr<ITEMIDLIST, ShellMemoryDeleter>;
using OwnedShellText = std::unique_ptr<wchar_t, ShellMemoryDeleter>;
inline ComPtr<IShellBrowser> AcquireShellBrowser(IDispatch* dispatch) {
    ComPtr<IServiceProvider> services;
    ComPtr<IShellBrowser> browser;
    if (dispatch &&
        SUCCEEDED(dispatch->QueryInterface(IID_PPV_ARGS(&services))))
        services->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&browser));
    return browser;
}
struct FolderLocation {
    ComPtr<IShellBrowser> browser;
    HWND tab = nullptr;
    ComPtr<IShellView> view;
    OwnedPidl identity;
    std::wstring address;
};

// One apartment-local ShellWindows connection per routing request; navigation
// results remain fresh and are never cached across polling attempts.
class ShellTabCatalog {
    ComPtr<IShellWindows> windows_;
    ULONGLONG nextConnectAttempt_ = 0;
    const DWORD apartmentThread_ = GetCurrentThreadId();

    bool EnsureConnection() {
        if (GetCurrentThreadId() != apartmentThread_)
            return false;
        if (windows_)
            return true;
        if (GetTickCount64() < nextConnectAttempt_)
            return false;
        nextConnectAttempt_ = GetTickCount64() + 100;
        CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
                         IID_PPV_ARGS(&windows_));
        return windows_ != nullptr;
    }

    struct TabAccess {
        HWND frame, tab;
        ComPtr<IDispatch> dispatch;
        ComPtr<IShellBrowser> browser;
    };
    // Retain the resumed tab's COM binding for this STA request only.
    // Never cache its view or destination: navigation can change either.
    std::optional<TabAccess> boundSource_;
    template <class Visitor>
    void VisitTabs(Visitor visitor) {
        if (!EnsureConnection())
            return;
        long count = 0;
        if (FAILED(windows_->get_Count(&count))) {
            windows_.Reset();
            return;
        }
        for (long index = 0; index < count; ++index) {
            VARIANT key{};
            key.vt = VT_I4;
            key.lVal = index;
            ComPtr<IDispatch> dispatch;
            if (FAILED(windows_->Item(key, &dispatch)) || !dispatch)
                continue;
            TabAccess access{};
            access.dispatch = dispatch;
            access.browser = AcquireShellBrowser(dispatch.Get());
            if (!access.browser ||
                FAILED(access.browser->GetWindow(&access.tab)) ||
                !HasWindowClass(access.tab, L"ShellTabWindowClass"))
                continue;
            access.frame = GetAncestor(access.tab, GA_ROOT);
            if (!HasWindowClass(access.frame, L"CabinetWClass"))
                continue;
            if (visitor(access))
                return;
        }
    }

   private:
    static std::optional<FolderLocation> Inspect(const TabAccess& access) {
        FolderLocation result;
        result.browser = access.browser;
        result.tab = access.tab;
        ComPtr<IFolderView> folderView;
        ComPtr<IPersistFolder2> folder;
        if (FAILED(access.browser->QueryActiveShellView(&result.view)) ||
            !result.view || FAILED(result.view.As(&folderView)) ||
            FAILED(folderView->GetFolder(IID_PPV_ARGS(&folder))))
            return std::nullopt;
        PIDLIST_ABSOLUTE pidl = nullptr;
        HRESULT hr = folder->GetCurFolder(&pidl);
        result.identity.reset(pidl);
        if (FAILED(hr) || !result.identity)
            return std::nullopt;
        PWSTR text = nullptr;
        hr = SHGetNameFromIDList(result.identity.get(),
                                 SIGDN_DESKTOPABSOLUTEPARSING, &text);
        OwnedShellText ownedText(text);
        if (SUCCEEDED(hr) && ownedText && *ownedText)
            result.address = ownedText.get();
        return result;
    }

   public:
    ShellTabCatalog() { EnsureConnection(); }
    ShellTabCatalog(const ShellTabCatalog&) = delete;
    ShellTabCatalog& operator=(const ShellTabCatalog&) = delete;
    std::optional<TabAccess> FindTab(HWND wanted) {
        std::optional<TabAccess> result;
        VisitTabs([&](const TabAccess& access) {
            if (access.tab != wanted)
                return false;
            result = access;
            return true;
        });
        return result;
    }
    bool BindSource(HWND frame, HWND tab, ComPtr<IWebBrowser2>& browser) {
        auto access = FindTab(tab);
        if (!access || access->frame != frame) return false;
        (void)access->dispatch.As(&browser);
        boundSource_ = std::move(access);
        return true;
    }
    std::optional<FolderLocation> FindFolder(PCIDLIST_ABSOLUTE requested,
                                             HWND excluded = nullptr,
                                             HWND onlyFrame = nullptr) {
        std::optional<FolderLocation> result;
        if (!requested)
            return result;
        VisitTabs([&](const TabAccess& access) {
            if ((onlyFrame && access.frame != onlyFrame) ||
                !CanHostFrame(access.frame, excluded))
                return false;
            auto location = Inspect(access);
            if (!location || !ILIsEqual(location->identity.get(), requested) ||
                !CanHostFrame(access.frame, excluded))
                return false;
            result = std::move(location);
            return true;
        });
        return result;
    }
    std::optional<FolderLocation> ReadFrameDestination(HWND target) {
        // An explicit source lookup must accept a transparent staging window.
        if (!IsWindow(target))
            return std::nullopt;
        HWND frame = HasWindowClass(target, L"ShellTabWindowClass")
                         ? GetAncestor(target, GA_ROOT)
                         : target;
        if (!HasWindowClass(frame, L"CabinetWClass"))
            return std::nullopt;
        HWND wanted =
            target == frame
                ? FindWindowExW(frame, nullptr, L"ShellTabWindowClass", nullptr)
                : target;
        if (!wanted)
            return std::nullopt;
        if (boundSource_ && boundSource_->frame == frame) {
            HWND current = nullptr;
            if (GetCurrentThreadId() != apartmentThread_ ||
                boundSource_->tab != wanted ||
                FAILED(boundSource_->browser->GetWindow(&current)) ||
                current != wanted || GetAncestor(current, GA_ROOT) != frame)
                return std::nullopt;
            auto result = Inspect(*boundSource_);
            if (result && result->address.empty()) result.reset();
            return result;
        }
        std::optional<FolderLocation> result;
        VisitTabs([&](const TabAccess& access) {
            if (access.frame != frame || access.tab != wanted)
                return false;
            result = Inspect(access);
            if (result && result->address.empty())
                result.reset();
            return true;
        });
        return result;
    }
    HWND ChooseRoutingHost(HWND excluded, HWND preferred = nullptr,
                           const RouteOptions* policy = nullptr,
                           HMONITOR monitor = nullptr, int limit = 0) {
        if (excluded)
            excluded = GetAncestor(excluded, GA_ROOT);
        if (!preferred)
            preferred = GetAncestor(GetForegroundWindow(), GA_ROOT);
        if (policy && policy->firstWindow) preferred = nullptr;
        int bestRank = -1;
        HWND fallback = nullptr;
        std::unordered_set<HWND> inspected;
        VisitTabs([&](const TabAccess& access) {
            if (!CanHostFrame(access.frame, excluded) ||
                access.tab != FindWindowExW(access.frame, nullptr,
                                            L"ShellTabWindowClass", nullptr) ||
                !inspected.insert(access.frame).second)
                return false;
            if (limit && TabCount(access.frame) >= limit) return false;
            auto location = Inspect(access);
            if (!location || ClassifyShellDestination(location->address) !=
                                 DestinationKind::Folder ||
                !CanHostFrame(access.frame, excluded) ||
                FindWindowExW(access.frame, nullptr, L"ShellTabWindowClass",
                              nullptr) != access.tab)
                return false;
            const bool local = !monitor ||
                MonitorFromWindow(access.frame, MONITOR_DEFAULTTONEAREST) == monitor;
            const int rank = (local ? 2 : 0) +
                             (!preferred || access.frame == preferred ? 1 : 0);
            if (rank > bestRank) {
                fallback = access.frame;
                bestRank = rank;
            }
            return rank == 3;
        });
        return CanHostFrame(fallback, excluded) ? fallback : nullptr;
    }
};
}  // namespace etr

namespace etr {
inline bool IsShellWindowsServiceCommand(const wchar_t* command) {
    int count = 0;
    wchar_t** arguments = CommandLineToArgvW(command, &count);
    if (!arguments)
        return false;
    bool matches = false;
    if (count >= 3) {
        std::wstring_view library = arguments[1];
        size_t separator = library.find_last_of(L"\\/");
        if (separator != library.npos)
            library.remove_prefix(separator + 1);
        matches = _wcsicmp(library.data(),
                           L"shell32.dll,SHCreateLocalServerRunDll") == 0 &&
                  _wcsicmp(arguments[2],
                           L"{9BA05972-F6A8-11CF-A442-00A0C90A8F39}") == 0;
    }
    LocalFree(arguments);
    return matches;
}
}  // namespace etr

using Microsoft::WRL::ComPtr;

static bool SameFolder(IShellView* view, PCIDLIST_ABSOLUTE requested) {
    if (!view || !requested)
        return false;
    ComPtr<IFolderView> folderView;
    ComPtr<IPersistFolder2> folder;
    PIDLIST_ABSOLUTE raw = nullptr;
    if (FAILED(view->QueryInterface(IID_PPV_ARGS(&folderView))) ||
        FAILED(folderView->GetFolder(IID_PPV_ARGS(&folder))))
        return false;
    const HRESULT hr = folder->GetCurFolder(&raw);
    etr::OwnedPidl actual(raw);
    // PIDLs are the identity. Names and case-folded filesystem paths cannot
    // prove equality (including on case-sensitive filesystem directories).
    return SUCCEEDED(hr) && actual && ILIsEqual(actual.get(), requested);
}

namespace etr {
struct SelectionSnapshot {
    OwnedPidl parent;
    // IEnumIDList yields children relative to this exact parent view.
    std::vector<OwnedPidl> children;
};
}  // namespace etr

static bool ApplySelection(IShellView* view,
                           PCIDLIST_ABSOLUTE expected,
                           const etr::SelectionSnapshot& selection) {
    if (!view || !expected || !selection.parent ||
        !ILIsEqual(selection.parent.get(), expected) ||
        !SameFolder(view, expected))
        return false;
    for (size_t i = 0; i < selection.children.size(); ++i) {
        if (!selection.children[i])
            return false;
        UINT select = SVSI_SELECT | SVSI_ENSUREVISIBLE;
        if (i == 0)
            select |= SVSI_DESELECTOTHERS | SVSI_FOCUSED;
        if (FAILED(view->SelectItem(selection.children[i].get(), select)))
            return false;
    }
    return SameFolder(view, expected);
}

// Explorer supplies the private record on its own frame thread. Validate the
// known prefix and interface IID before using either.
struct ExplorerTabOrder : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetTabIdAtIndex(UINT index, GUID* id) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetTabIndex(const GUID* id,
                                                  UINT* index) = 0;
};
static const GUID kExplorerTabOrderIID = {
    0x9f8df3b4,
    0x87ae,
    0x4631,
    {0xa7, 0xb2, 0x92, 0x69, 0x51, 0x04, 0xcd, 0x1b}};
struct ExplorerTabPrefix {
    IUnknown* host;
    IUnknown* state;
    GUID id{};
};
static_assert(sizeof(ExplorerTabPrefix) == 32);
using FrameCommand_t = void (*)(void*, WPARAM, LPARAM);
using FrameTabOrder_t = HRESULT (*)(void*, UINT, IUnknown**);
using FrameBrowserTab_t = HRESULT (*)(const void*, GUID, void*);
static FrameCommand_t FrameCommand_Original;
static FrameTabOrder_t FrameTabOrder_Original;
static FrameBrowserTab_t FrameBrowserTab_Original;
static UINT g_activateTabCommand;
static std::atomic<bool> g_directActivationBroken{false};

static bool SelectTabOnFrameThread(void* frameObject, HWND wanted) {
    if (g_directActivationBroken || !FrameCommand_Original ||
        !FrameTabOrder_Original || !FrameBrowserTab_Original ||
        !IsWindow(wanted))
        return false;
    const HWND frame = GetAncestor(wanted, GA_ROOT);
    if (!etr::CanHostFrame(frame))
        return false;
    DWORD process = 0;
    const DWORD thread = GetWindowThreadProcessId(frame, &process);
    if (process != GetCurrentProcessId() || thread != GetCurrentThreadId() ||
        !etr::HasWindowClass(wanted, L"ShellTabWindowClass"))
        return false;
    const size_t count = etr::TabCount(frame);
    ComPtr<IUnknown> unverifiedOrder;
    if (FAILED(FrameTabOrder_Original(frameObject, 0xA221, &unverifiedOrder)) ||
        !unverifiedOrder)
        return false;
    ComPtr<ExplorerTabOrder> order;
    if (FAILED(unverifiedOrder->QueryInterface(
            kExplorerTabOrderIID,
            reinterpret_cast<void**>(order.GetAddressOf()))) ||
        !order) {
        if (!g_directActivationBroken.exchange(true))
            Wh_Log(
                L"Unsupported Explorer tab-order interface; disabling direct "
                L"activation");
        return false;
    }
    const ULONGLONG deadline = GetTickCount64() + 1000;
    for (size_t index = 0; index < count; ++index) {
        if (GetTickCount64() >= deadline)
            return false;
        GUID id{};
        if (FAILED(order->GetTabIdAtIndex(static_cast<UINT>(index), &id)))
            return false;
        // Headroom for record growth. An unexpected prefix must not cause
        // assumed COM pointers to be queried or released.
        alignas(16) std::array<BYTE, 256> record{};
        if (FAILED(FrameBrowserTab_Original(frameObject, id, record.data())))
            return false;
        ExplorerTabPrefix prefix{};
        memcpy(&prefix, record.data(), sizeof(prefix));
        if (!IsEqualGUID(prefix.id, id)) {
            if (!g_directActivationBroken.exchange(true))
                Wh_Log(
                    L"Unexpected Explorer tab-record layout; disabling direct "
                    L"activation");
            return false;
        }
        ComPtr<IUnknown> host, state;
        host.Attach(prefix.host);
        state.Attach(prefix.state);
        if (!host)
            return false;
        ComPtr<IOleWindow> window;
        HWND handle = nullptr;
        if (FAILED(host.As(&window)) || FAILED(window->GetWindow(&handle)))
            return false;
        if (handle != wanted)
            continue;
        // Revalidate immediately before changing selection. Never select an
        // unverified ordinal, even if a provider reentered the frame.
        GUID current{};
        if (GetTickCount64() >= deadline || !IsWindow(wanted) ||
            GetAncestor(wanted, GA_ROOT) != frame ||
            FAILED(
                order->GetTabIdAtIndex(static_cast<UINT>(index), &current)) ||
            !IsEqualGUID(id, current))
            return false;
        FrameCommand_Original(frameObject, 0xA221,
                              static_cast<LPARAM>(index + 1));
        return FindWindowExW(frame, nullptr, L"ShellTabWindowClass", nullptr) ==
               wanted;
    }
    return false;
}
// Only the private frame command can arm a substitution. In particular, a
// Ctrl+T sent to the same window before our command runs has no access to it.
static constexpr UINT kNewTabCommand = 0xA21B;
static UINT g_routeTabCommand;
struct DirectTabScope;
static thread_local DirectTabScope* g_directScope;
struct DirectTabScope {
    void* frameObject;
    PCIDLIST_ABSOLUTE folder;
    HWND window;
    DirectTabScope* previous;
    bool used = false;
    HRESULT result = E_PENDING;
    DirectTabScope(void* frame, PCIDLIST_ABSOLUTE item, HWND target = nullptr)
        : frameObject(frame), folder(item), window(target), previous(g_directScope) {
        g_directScope = this;
    }
    ~DirectTabScope() { g_directScope = previous; }
    DirectTabScope(const DirectTabScope&) = delete;
    DirectTabScope& operator=(const DirectTabScope&) = delete;
    bool Matches(void* object) const {
        if (object == frameObject) return true;
        // Different CExplorerFrame interfaces need not share a this pointer.
        // Never assume a private offset. With one frame on the dispatch
        // thread there is no sibling whose default tab we could redirect.
        if (!window || GetWindowThreadProcessId(window, nullptr) != GetCurrentThreadId())
            return false;
        HWND active = GetActiveWindow();
        if (active && active != window && etr::HasWindowClass(active, L"CabinetWClass"))
            return false;
        return EnumThreadWindows(GetCurrentThreadId(), [](HWND candidate, LPARAM param) -> BOOL {
            return candidate == reinterpret_cast<HWND>(param) ||
                   !etr::HasWindowClass(candidate, L"CabinetWClass");
        }, reinterpret_cast<LPARAM>(window)) != FALSE;
    }
};

// A single STA submits work. Ownership is transferred to the UI thread
// by numeric ID, never by accepting an address from a window message.
struct RoutedTab {
    ULONG_PTR id{};
    HWND frame{}, active{};
    DWORD thread{};
    ULONGLONG deadline{};
    etr::OwnedPidl target;
    std::vector<HWND> before;
    HWND created{};
    bool dispatched = false, ambiguous = false;
    std::atomic<unsigned> additions{0};
    std::atomic<bool> competingCommand{false};
    bool used = false;
    HRESULT result = E_PENDING;
    std::atomic<bool> done{false};
};
// A delayed child is eligible only after a real native dispatch. The
// originating command must not be sent a second time.
static bool AcceptTabDispatch(RoutedTab& request, std::vector<HWND>& before,
                              HWND& created, bool& direct) {
    if (!request.done.load(std::memory_order_acquire) || !request.dispatched ||
        request.ambiguous || (request.used && FAILED(request.result))) return false;
    created = request.created;
    direct = request.used;
    if (!created) request.before.swap(before);
    return true;
}
static std::mutex g_directMutex;
static std::shared_ptr<RoutedTab> g_waitingTab;
// Only one local creation can be pending on the routing STA. The weak
// reference never keeps a request, a PIDL or a window alive after timeout.
static std::weak_ptr<RoutedTab> g_observedTab;
static void NoteTabActivity(bool command) {
    std::lock_guard lock(g_directMutex);
    auto r = g_observedTab.lock();
    if (!r || r->thread != GetCurrentThreadId()) return;
    if (command) r->competingCommand = true;
    else ++r->additions;
}

static bool IsOnlyNewTab(HWND frame, HWND created, const std::vector<HWND>& before,
                         const RoutedTab* delayed) {
    // Mouse movement is unrelated to which tab Explorer created. Require
    // exactly one new active child and every original child still attached.
    if (!created || before.empty() ||
        std::find(before.begin(), before.end(), created) != before.end() ||
        etr::TabCount(frame) != static_cast<int>(before.size() + 1) ||
        FindWindowExW(frame, nullptr, L"ShellTabWindowClass", nullptr) != created)
        return false;
    for (HWND old : before)
        if (!IsWindow(old) || GetAncestor(old, GA_ROOT) != frame ||
            !etr::HasWindowClass(old, L"ShellTabWindowClass")) return false;
    // A local delayed dispatch can additionally distinguish a manual
    // Ctrl+T and multiple creations, even if another child already closed.
    return !delayed || (!delayed->competingCommand && delayed->additions <= 1);
}
static void HandleRoutedTab(void* self, ULONG_PTR id) {
    std::shared_ptr<RoutedTab> task;
    {
        std::lock_guard lock(g_directMutex);
        if (!g_waitingTab || g_waitingTab->id != id ||
            g_waitingTab->thread != GetCurrentThreadId()) return;
        task = std::move(g_waitingTab);
        g_observedTab = task;
    }
    auto& r = *task;
    if (GetTickCount64() < r.deadline && g_settings.mergeWindows &&
        etr::CanHostFrame(r.frame) && GetAncestor(r.active, GA_ROOT) == r.frame &&
        FindWindowExW(r.frame, nullptr, L"ShellTabWindowClass", nullptr) == r.active &&
        etr::TabCount(r.frame) == static_cast<int>(r.before.size())) {
        DirectTabScope scope(self, r.target.get(), r.frame);
        r.dispatched = true;
        FrameCommand_Original(self, kNewTabCommand, 0);
        r.used = scope.used;
        r.result = scope.result;
        // Only trust a unique new child created within this dispatch.
        for (HWND tab = nullptr; (tab = FindWindowExW(
                 r.frame, tab, L"ShellTabWindowClass", nullptr));) {
            if (std::find(r.before.begin(), r.before.end(), tab) != r.before.end())
                continue;
            if (r.created) { r.ambiguous = true; break; }
            r.created = tab;
        }
        Wh_Log(L"Routed tab direct=%d hr=%08lx created=%p", r.used, r.result, r.created);
    }
    r.done.store(true, std::memory_order_release);
}

static bool DefaultNewTabFolder(PCIDLIST_ABSOLUTE pidl) {
    if (!pidl) return true;
    PWSTR raw = nullptr;
    const HRESULT hr = SHGetNameFromIDList(pidl, SIGDN_DESKTOPABSOLUTEPARSING, &raw);
    // Accept only known default shell locations. An arbitrary folder may
    // belong to a nested open, even if it happens to be a configured start page.
    const bool replace = SUCCEEDED(hr) && raw &&
        (etr::IsHome(raw) ||
         EqualName(raw, L"::{20D04FE0-3AEA-1069-A2D8-08002B30309D}") ||
         EqualName(raw, L"shell:::{20D04FE0-3AEA-1069-A2D8-08002B30309D}"));
    CoTaskMemFree(raw);
    return replace;
}

static void FrameCommand_Hook(void* self, WPARAM command, LPARAM parameter) {
    // Nested commands (including a manual Ctrl+T) may pump on this very thread.
    struct RestoreScope {
        DirectTabScope* old;
        ~RestoreScope() { g_directScope = old; }
    } restore{g_directScope};
    g_directScope = nullptr;
    if (g_routeTabCommand && command == g_routeTabCommand) {
        HandleRoutedTab(self, static_cast<ULONG_PTR>(parameter));
        return;
    }
    if (g_activateTabCommand && command == g_activateTabCommand) {
        (void)SelectTabOnFrameThread(self, reinterpret_cast<HWND>(parameter));
        return;
    }
    // The router invokes the original function directly. Any other new-tab
    // command on this thread is independent, including a reentrant Ctrl+T.
    if (command == kNewTabCommand) NoteTabActivity(true);
    FrameCommand_Original(self, command, parameter);
}

static bool ActivateShellTab(HWND tab) {
    if (!IsWindow(tab))
        return false;
    const HWND frame = GetAncestor(tab, GA_ROOT);
    if (!etr::CanHostFrame(frame))
        return false;
    if (FindWindowExW(frame, nullptr, L"ShellTabWindowClass", nullptr) != tab) {
        if (!g_activateTabCommand)
            return false;
        DWORD_PTR ignored = 0;
        if (!SendMessageTimeoutW(frame, WM_COMMAND, g_activateTabCommand,
                                 reinterpret_cast<LPARAM>(tab),
                                 SMTO_ABORTIFHUNG, 1200, &ignored) ||
            !IsWindow(tab) || GetAncestor(tab, GA_ROOT) != frame ||
            FindWindowExW(frame, nullptr, L"ShellTabWindowClass", nullptr) !=
                tab)
            return false;
    }
    if (g_settings.focusWindow) {
        if (IsIconic(frame))
            ShowWindowAsync(frame, SW_RESTORE);
        SetForegroundWindow(frame);
    }
    return true;
}

namespace etr {
enum class FolderIntent { Ordinary, NewTab, NewWindow };
struct FolderCommand {
    FolderIntent intent = FolderIntent::Ordinary;
    bool foreground = false;
    bool tabSelectionPrepared = false;
    ULONGLONG revision = 0;
};
inline FolderCommand ClassifyFolderCommand(PCWSTR name,
                                           DWORD flags,
                                           bool initialized) {
    if (!initialized)
        return {};
    if ((name && _wcsicmp(name, L"opennewwindow") == 0) || (flags & 1))
        return {FolderIntent::NewWindow, false};
    if (name && _wcsicmp(name, L"opennewtab") == 0)
        return {FolderIntent::NewTab, true};
    return {};
}
template <typename T>
class ScopedValue {
    T& target_;
    T previous_;

   public:
    ScopedValue(T& target, T value) : target_(target), previous_(target) {
        target_ = value;
    }
    ~ScopedValue() { target_ = previous_; }
    ScopedValue(const ScopedValue&) = delete;
    ScopedValue& operator=(const ScopedValue&) = delete;
};
class FolderCommandRegistry {
    struct Record {
        FolderCommand command;
        ULONGLONG expires;
    };
    std::unordered_map<void*, Record> commands_;
    ULONGLONG nextRevision_ = 0;
    void Prune(ULONGLONG now) {
        std::erase_if(commands_, [=](const auto& item) {
            return now >= item.second.expires;
        });
    }

   public:
    void Set(void* identity, FolderCommand command, ULONGLONG now) {
        Prune(now);
        if (!identity)
            return;
        commands_.erase(identity);
        if (command.intent == FolderIntent::Ordinary)
            return;
        if (commands_.size() >= 256) {
            auto oldest =
                std::min_element(commands_.begin(), commands_.end(),
                                 [](const auto& a, const auto& b) {
                                     return a.second.expires < b.second.expires;
                                 });
            commands_.erase(oldest);
        }
        if (++nextRevision_ == 0)
            ++nextRevision_;
        command.revision = nextRevision_;
        command.tabSelectionPrepared = false;
        commands_.emplace(identity, Record{command, now + 10000});
    }
    FolderCommand Get(void* identity, ULONGLONG now) {
        Prune(now);
        auto found = commands_.find(identity);
        if (found == commands_.end())
            return {};
        return found->second.command;
    }
    bool SetPrepared(void* identity,
                     ULONGLONG revision,
                     bool prepared,
                     ULONGLONG now) {
        Prune(now);
        auto found = commands_.find(identity);
        if (found == commands_.end() ||
            found->second.command.revision != revision ||
            found->second.command.intent != FolderIntent::NewTab ||
            !found->second.command.foreground)
            return false;
        found->second.command.tabSelectionPrepared = prepared;
        return true;
    }
    bool MarkPrepared(void* identity, ULONGLONG revision, ULONGLONG now) {
        return SetPrepared(identity, revision, true, now);
    }
    void ClearPrepared(void* identity, ULONGLONG revision, ULONGLONG now) {
        (void)SetPrepared(identity, revision, false, now);
    }
    size_t Size() const noexcept { return commands_.size(); }
};
class PidlIntentRegistry {
    struct Request {
        OwnedPidl identity;
        ULONGLONG expires;
        ULONGLONG token;
    };
    std::vector<Request> requests_;
    ULONGLONG nextToken_ = 0;
    void Prune(ULONGLONG now) {
        std::erase_if(requests_, [=](const auto& request) {
            return now >= request.expires;
        });
    }

   public:
    ULONGLONG Add(PCIDLIST_ABSOLUTE pidl, ULONGLONG now) {
        Prune(now);
        if (!pidl)
            return 0;
        OwnedPidl identity(ILCloneFull(pidl));
        if (!identity)
            return 0;
        if (requests_.size() >= 128)
            requests_.erase(requests_.begin());
        if (++nextToken_ == 0)
            ++nextToken_;
        requests_.push_back({std::move(identity), now + 10000, nextToken_});
        return nextToken_;
    }
    bool Consume(PCIDLIST_ABSOLUTE pidl, ULONGLONG now) {
        Prune(now);
        if (!pidl)
            return false;
        for (auto i = requests_.begin(); i != requests_.end(); ++i) {
            if (ILIsEqual(i->identity.get(), pidl)) {
                requests_.erase(i);
                return true;
            }
        }
        return false;
    }
    void Cancel(ULONGLONG token) {
        std::erase_if(requests_, [=](const auto& request) {
            return request.token == token;
        });
    }
    size_t Size() const noexcept { return requests_.size(); }
};
}  // namespace etr
static thread_local bool g_foregroundNewTabCall = false;
static std::mutex g_explicitMutex;
static etr::FolderCommandRegistry g_folderVerbs;
static etr::PidlIntentRegistry g_explicitWindows, g_menuWindows;
static etr::PidlIntentRegistry g_explicitNewTabs;
using AddTabAtIndex_t = HRESULT (*)(void*, PCIDLIST_ABSOLUTE, int, int, GUID*);
static AddTabAtIndex_t AddTabAtIndex_Original;

static bool CanPublishFolderIntent(etr::IntentPropertyKind kind) noexcept {
    return kind != etr::IntentPropertyKind::Tab
               ? g_settings.mergeWindows.load()
               : g_settings.activateNewTabs.load() && AddTabAtIndex_Original;
}
static etr::IntentPropertyChannel g_intentProperties;
static HWND FastPrimary(HWND exclude);
static constexpr ULONGLONG kSharedIntent = ULONGLONG{1} << 63;

static etr::PidlIntentRegistry& LocalIntentRegistry(
    etr::IntentPropertyKind kind) {
    if (kind == etr::IntentPropertyKind::MenuWindow) return g_menuWindows;
    return kind == etr::IntentPropertyKind::Window ? g_explicitWindows
                                                   : g_explicitNewTabs;
}
static ULONGLONG RegisterFolderIntent(etr::IntentPropertyKind kind,
                                      PCIDLIST_ABSOLUTE pidl,
                                      ULONGLONG now) {
    if (!CanPublishFolderIntent(kind) || g_intentProperties.Closing())
        return 0;
    if (g_intentProperties.Ready()) {
        const auto token =
            g_intentProperties.Publish(FastPrimary(nullptr), kind, pidl, now);
        if (token && !(token & kSharedIntent))
            return token | kSharedIntent;
        if (token)
            g_intentProperties.Cancel(kind, token);
        static std::atomic<bool> warned{false};
        if (!warned.exchange(true))
            Wh_Log(
                L"Cross-process intent forwarding unavailable; using local "
                L"fallback");
    }
    std::lock_guard lock(g_explicitMutex);
    return LocalIntentRegistry(kind).Add(pidl, now);
}
static void CancelFolderIntent(etr::IntentPropertyKind kind, ULONGLONG token) {
    if (!token)
        return;
    if (token & kSharedIntent) {
        g_intentProperties.Cancel(kind, token & ~kSharedIntent);
        return;
    }
    std::lock_guard lock(g_explicitMutex);
    LocalIntentRegistry(kind).Cancel(token);
}
static bool ConsumeFolderIntent(etr::IntentPropertyKind kind,
                                PCIDLIST_ABSOLUTE pidl,
                                ULONGLONG now) {
    if (g_intentProperties.Ready() &&
        g_intentProperties.Consume(kind, pidl, now))
        return true;
    std::lock_guard lock(g_explicitMutex);
    return LocalIntentRegistry(kind).Consume(pidl, now);
}

static thread_local bool g_explicitWindowCall = false;
static thread_local bool g_explicitWindowCreated = false;

// Only a folder-menu invocation establishes foreground intent. Middle-click
// uses the same opennewtab verb and flags, but never enters this scope.
static thread_local bool g_foregroundTabCommand = false;
using InvokeFolderMenu_t = HRESULT (*)(void*,
                                       IContextMenu*,
                                       CMINVOKECOMMANDINFOEX*);
static InvokeFolderMenu_t InvokeFolderMenu_Original;
static HRESULT InvokeFolderMenu_Hook(void* self,
                                     IContextMenu* menu,
                                     CMINVOKECOMMANDINFOEX* request) {
    etr::ScopedValue invoking(g_foregroundTabCommand, true);
    return InvokeFolderMenu_Original(self, menu, request);
}

static void* CommandIdentity(void* self) {
    ComPtr<IUnknown> identity;
    if (!self || FAILED(reinterpret_cast<IUnknown*>(self)->QueryInterface(
                     IID_PPV_ARGS(&identity))))
        return nullptr;
    return identity.Get();
}
static void QueueFocus(HWND tab, bool guardInput = true);
static void ScheduleNewTab(HWND tab) {
    if (!g_settings.activateNewTabs || !g_foregroundNewTabCall)
        return;
    HWND frame = GetAncestor(tab, GA_ROOT);
    if (etr::TabCount(frame) < 2)
        return;
    QueueFocus(tab, false);
}
static bool ConsumeExplicitWindow(PCIDLIST_ABSOLUTE pidl) {
    const auto now = GetTickCount64();
    return ConsumeFolderIntent(etr::IntentPropertyKind::Window, pidl, now) ||
           ConsumeFolderIntent(etr::IntentPropertyKind::MenuWindow, pidl, now);
}

// ShellExecuteEx can run CExecuteFolder inside an application where this
// mod isn't loaded. Explorer still receives the launch flags and target.
// The two host classes have the same x64 ABI but separate original methods.
using HostShow_t = HRESULT (*)(void*, PCIDLIST_ABSOLUTE, DWORD, POINT, int,
                              HWND, IUnknown*, void*);
static HostShow_t CommonHostShow_Original;
static HostShow_t PrelaunchHostShow_Original;
static thread_local bool g_insideHostWindowRequest = false;

static bool HaveWindowReceiver() noexcept {
    return CommonHostShow_Original || PrelaunchHostShow_Original;
}

template <HostShow_t& Original>
static HRESULT HostShow_Hook(void* self, PCIDLIST_ABSOLUTE pidl, DWORD flags,
                             POINT point, int show, HWND owner, IUnknown* site,
                             void* handshake) {
    auto invoke = [&] {
        return Original(self, pidl, flags, point, show, owner, site, handshake);
    };
    // LaunchExplorerFlags bit 0 is the explicit separate-window request.
    // Don't leave an intent behind when there is no possible routing host.
    if (!(flags & 1u) || !pidl || !g_settings.mergeWindows ||
        g_insideHostWindowRequest || g_intentProperties.Closing() ||
        (g_settings.shiftOpensNewWindow && (GetAsyncKeyState(VK_SHIFT) & 0x8000)) ||
        !FastPrimary(nullptr))
        return invoke();

    etr::ScopedValue inside(g_insideHostWindowRequest, true);
    const bool outerExplicit = g_explicitWindowCall;
    etr::ScopedValue explicitCall(g_explicitWindowCall, true);
    const bool oldCreated = g_explicitWindowCreated;
    g_explicitWindowCreated = false;
    ULONGLONG token = 0;
    try {
        // Hand off exactly one matching menu request across the process
        // boundary. Other explicit opens of this same PIDL remain independent.
        const auto now = GetTickCount64();
        token = RegisterFolderIntent(etr::IntentPropertyKind::Window, pidl, now);
        if (token)
            ConsumeFolderIntent(etr::IntentPropertyKind::MenuWindow, pidl, now);
    } catch (...) {
        // No bookkeeping failure should prevent Explorer opening the folder.
    }
    const HRESULT hr = invoke();
    const bool created = g_explicitWindowCreated;
    g_explicitWindowCreated = oldCreated || (outerExplicit && created);
    if (FAILED(hr) || created)
        CancelFolderIntent(etr::IntentPropertyKind::Window, token);
    return hr;
}

using FolderInitialize_t = HRESULT (*)(void*, PCWSTR, IPropertyBag*);
using FolderExecute_t = HRESULT (*)(void*);
using FolderShow_t = HRESULT (*)(void*, PCIDLIST_ABSOLUTE, bool);
static FolderInitialize_t FolderInitialize_Original;
static FolderExecute_t FolderExecute_Original;
static FolderShow_t FolderShow_Original;
static HRESULT FolderInitialize_Hook(void* self,
                                     PCWSTR name,
                                     IPropertyBag* bag) {
    HRESULT hr = FolderInitialize_Original(self, name, bag);
    VARIANT flags{};
    if (bag)
        bag->Read(L"LaunchExplorerFlags", &flags, nullptr);
    DWORD value = flags.vt == VT_UI4  ? flags.ulVal
                  : flags.vt == VT_I4 ? flags.lVal
                                      : 0;
    void* identity = CommandIdentity(self);
    Wh_Log(L"Folder command flags=%lu vt=%d", value, flags.vt);
    VariantClear(&flags);
    auto command = etr::ClassifyFolderCommand(name, value, SUCCEEDED(hr));
    if (command.intent == etr::FolderIntent::NewTab)
        command.foreground = g_foregroundTabCommand;
    // Conservative suppression at both observed command boundaries. This
    // does not claim to identify every possible asynchronous background input.
    if (GetKeyState(VK_MBUTTON) & 0x8000)
        command.foreground = false;
    {
        std::lock_guard<std::mutex> lock(g_explicitMutex);
        g_folderVerbs.Set(identity, command, GetTickCount64());
    }
    return hr;
}
static HRESULT FolderShow_Hook(void* self, PCIDLIST_ABSOLUTE pidl, bool flag) {
    etr::FolderCommand command;
    void* identity = CommandIdentity(self);
    {
        std::lock_guard<std::mutex> lock(g_explicitMutex);
        // ShowFolder can arrive later or on another thread, and one command
        // can show several selected folders. Look up its canonical identity
        // without consuming it; Initialize overwrites and expiry bounds it.
        command = g_folderVerbs.Get(identity, GetTickCount64());
    }
    if (GetKeyState(VK_MBUTTON) & 0x8000)
        command.foreground = false;
    const bool separate = command.intent == etr::FolderIntent::NewWindow;
    const bool foregroundTab =
        command.intent == etr::FolderIntent::NewTab && command.foreground;
    ULONGLONG windowToken = 0, tabToken = 0;
    // Always cover the individual menu command, even on builds where only
    // one of the optional Explorer host methods is present.
    if (separate && !g_explicitWindowCall && FastPrimary(nullptr) &&
        (!g_settings.shiftOpensNewWindow || !(GetAsyncKeyState(VK_SHIFT) & 0x8000)))
        windowToken = RegisterFolderIntent(etr::IntentPropertyKind::MenuWindow,
                                           pidl, GetTickCount64());
    if (foregroundTab && !command.tabSelectionPrepared)
        tabToken = RegisterFolderIntent(etr::IntentPropertyKind::Tab, pidl,
                                        GetTickCount64());
    Wh_Log(L"ShowFolder self=%p identity=%p separate=%d flag=%d pidl=%p", self,
           identity, separate, flag, pidl);
    bool previous = g_explicitWindowCall,
         previousCreated = g_explicitWindowCreated;
    g_explicitWindowCall = previous || separate;
    g_explicitWindowCreated = false;
    HRESULT hr = FolderShow_Original(self, pidl, flag);
    if (g_explicitWindowCreated || FAILED(hr))
        CancelFolderIntent(etr::IntentPropertyKind::MenuWindow, windowToken);
    if (FAILED(hr))
        CancelFolderIntent(etr::IntentPropertyKind::Tab, tabToken);
    const bool createdSynchronously = g_explicitWindowCreated;
    g_explicitWindowCall = previous;
    // A nested explicit scope must report creation to the scope which owns
    // the pending request. A standalone call restores its caller's TLS.
    g_explicitWindowCreated =
        previousCreated || (previous && createdSynchronously);
    return hr;
}

static bool ReadFolderCommandSelection(
    void* self,
    std::vector<etr::OwnedPidl>& destinations) {
    destinations.clear();
    ComPtr<IObjectWithSelection> object;
    ComPtr<IShellItemArray> selection;
    DWORD count = 0;
    if (!self ||
        FAILED(reinterpret_cast<IUnknown*>(self)->QueryInterface(
            IID_PPV_ARGS(&object))) ||
        !object || FAILED(object->GetSelection(IID_PPV_ARGS(&selection))) ||
        !selection || FAILED(selection->GetCount(&count)) || count == 0)
        return false;
    try {
        destinations.reserve(count);
        for (DWORD i = 0; i < count; ++i) {
            ComPtr<IShellItem> item;
            if (FAILED(selection->GetItemAt(i, &item)) || !item) {
                destinations.clear();
                return false;
            }
            PIDLIST_ABSOLUTE pidl = nullptr;
            const HRESULT hr = SHGetIDListFromObject(item.Get(), &pidl);
            etr::OwnedPidl owned(pidl);
            if (FAILED(hr) || !owned) {
                destinations.clear();
                return false;
            }
            destinations.push_back(std::move(owned));
        }
    } catch (...) {
        destinations.clear();
        return false;
    }
    return true;
}

static HRESULT FolderExecute_Hook(void* self) {
    void* identity = CommandIdentity(self);
    etr::FolderCommand command;
    {
        std::lock_guard<std::mutex> lock(g_explicitMutex);
        command = g_folderVerbs.Get(identity, GetTickCount64());
    }
    std::vector<ULONGLONG> tokens;
    bool prepared = false;
    auto rollback = [&] {
        for (ULONGLONG token : tokens)
            CancelFolderIntent(etr::IntentPropertyKind::Tab, token);
        tokens.clear();
        if (prepared) {
            std::lock_guard<std::mutex> lock(g_explicitMutex);
            g_folderVerbs.ClearPrepared(identity, command.revision,
                                        GetTickCount64());
            prepared = false;
        }
    };
    if (command.intent == etr::FolderIntent::NewTab && command.foreground &&
        CanPublishFolderIntent(etr::IntentPropertyKind::Tab)) {
        std::vector<etr::OwnedPidl> destinations;
        if (ReadFolderCommandSelection(self, destinations)) {
            try {
                tokens.reserve(destinations.size());
                {
                    std::lock_guard<std::mutex> lock(g_explicitMutex);
                    prepared = g_folderVerbs.MarkPrepared(
                        identity, command.revision, GetTickCount64());
                }
                if (prepared) {
                    for (const auto& pidl : destinations) {
                        const ULONGLONG token =
                            RegisterFolderIntent(etr::IntentPropertyKind::Tab,
                                                 pidl.get(), GetTickCount64());
                        if (!token) {
                            rollback();
                            break;
                        }
                        tokens.push_back(token);
                    }
                }
            } catch (...) {
                rollback();
            }
        } else {
            std::lock_guard<std::mutex> lock(g_explicitMutex);
            g_folderVerbs.ClearPrepared(identity, command.revision,
                                        GetTickCount64());
        }
    }
    const HRESULT hr = FolderExecute_Original(self);
    if (FAILED(hr))
        rollback();
    return hr;
}

static HRESULT AddTabAtIndex_Hook(void* self,
                                  PCIDLIST_ABSOLUTE pidl,
                                  int entryPoint,
                                  int index,
                                  GUID* id) {
    NoteTabActivity(false);
    auto* route = g_directScope;
    if (route && route->Matches(self)) {
        // Disarm before any Shell call that could pump the message loop.
        g_directScope = nullptr;
        if (DefaultNewTabFolder(pidl)) {
            pidl = route->folder;
            route->used = true;
        }
    } else {
        route = nullptr;
    }
    // A routed tab must not claim a concurrent manual activation for the
    // same folder. Completion already handles the router's own activation.
    const bool foreground = !(route && route->used) &&
        ConsumeFolderIntent(etr::IntentPropertyKind::Tab, pidl, GetTickCount64());
    Wh_Log(L"AddTabAtIndex self=%p entryPoint=%d index=%d foreground=%d", self,
           entryPoint, index, foreground);
    // Scope also clears an outer foreground call during unrelated/reentrant
    // AddTabAtIndex operations. Never infer intent from the entry-point enum.
    etr::ScopedValue creating(g_foregroundNewTabCall, foreground);
    const HRESULT result = AddTabAtIndex_Original(self, pidl, entryPoint, index, id);
    if (route && route->used) route->result = result;
    return result;
}

namespace etr {

struct DeferredForeground {
    HWND previousWindow;
    DWORD inputTime;
    bool inputKnown;

    static DeferredForeground Capture() noexcept {
        LASTINPUTINFO input{sizeof(input), 0};
        const bool known = GetLastInputInfo(&input);
        return {GetForegroundWindow(), input.dwTime, known};
    }

    void Replay(HWND window) const noexcept {
        LASTINPUTINFO input{sizeof(input), 0};
        if (inputKnown && GetLastInputInfo(&input) && input.dwTime == inputTime &&
            GetForegroundWindow() == previousWindow && IsWindowVisible(window) &&
            !IsIconic(window))
            (void)SetForegroundWindow(window);
    }
};

struct DeferredFrameActivation {
    HHOOK hook = nullptr;
    std::optional<DeferredForeground> foreground;
};

// Creation and deferred ShowWindow calls have different semantics.
// A later explicit command (including SW_HIDE) always takes precedence.
struct InitialFrame {
    static constexpr DWORD mask = WS_EX_APPWINDOW | WS_EX_TOOLWINDOW;
    static constexpr DWORD creationMask = mask | WS_EX_LAYERED;
    DWORD originalBits = 0;
    int show = SW_HIDE;
    bool handled = false;

    void Prepare(DWORD& style, DWORD& ex, int x, int y) {
        originalBits = ex & creationMask;
        if (style & WS_VISIBLE) {
            show = SW_SHOWNOACTIVATE;
            if (style & WS_MAXIMIZE) show = SW_SHOWMAXIMIZED;
            else if (style & WS_MINIMIZE) show = SW_SHOWMINNOACTIVE;
            else if (x == CW_USEDEFAULT && y >= SW_HIDE && y <= SW_FORCEMINIMIZE)
                show = y;
            style &= ~WS_VISIBLE;
        }
        // Explorer may show the frame before CreateWindowExW returns.
        // Start layered so there is no opaque interval before Stage.
        ex = (ex & ~WS_EX_APPWINDOW) | WS_EX_TOOLWINDOW | WS_EX_LAYERED;
    }
};

// Owns presentation changes only while the window still carries this entry's
// token. All bookkeeping uses one mutex; every window API runs outside it.
class WindowPresentationStore final {
   public:
    static constexpr const wchar_t* PropertyName = kRedirectingProperty;
    static constexpr const wchar_t* ConstructionPropertyName =
        kConstructionShowProperty;

    WindowPresentationStore() = default;
    WindowPresentationStore(const WindowPresentationStore&) = delete;
    WindowPresentationStore& operator=(const WindowPresentationStore&) = delete;
    ~WindowPresentationStore() = default;

    [[nodiscard]] std::optional<ULONG_PTR> Stage(
        HWND window,
        std::vector<int>* deferredShows = nullptr,
        HANDLE constructionToken = nullptr,
        DeferredFrameActivation* activation = nullptr,
        InitialFrame* initial = nullptr) {
        if (!::IsWindow(window) ||
            ::GetPropW(window, PropertyName) != nullptr ||
            (constructionToken &&
             ::GetPropW(window, ConstructionPropertyName) !=
                 constructionToken)) {
            ::SetLastError(ERROR_INVALID_WINDOW_HANDLE);
            return std::nullopt;
        }
        const auto token = AllocateToken();
        if (!token) {
            ::SetLastError(ERROR_NOT_ENOUGH_MEMORY);
            return std::nullopt;
        }
        std::shared_ptr<Entry> entry;
        try {
            entry = std::make_shared<Entry>(window, *token);
        } catch (...) {
            ::SetLastError(ERROR_NOT_ENOUGH_MEMORY);
            return std::nullopt;
        }
        // Publish the identity and original presentation together. Hook
        // reentry can read these immutable fields as soon as we reserve it.
        entry->threadId = ::GetWindowThreadProcessId(window, &entry->processId);
        if (!entry->threadId || !ReadExStyle(window, entry->exStyle)) {
            ::SetLastError(LastErrorOr(ERROR_INVALID_WINDOW_HANDLE));
            return std::nullopt;
        }
        // Both fresh and resumed frames must be excluded from the taskbar.
        const LONG_PTR stagedStyle = (entry->exStyle & ~LONG_PTR(WS_EX_APPWINDOW)) |
                                     WS_EX_LAYERED | WS_EX_TOOLWINDOW;
        if (initial) {
            entry->exStyle = (entry->exStyle & ~static_cast<LONG_PTR>(InitialFrame::creationMask)) |
                             initial->originalBits;
            entry->initialShow = initial->show;
        }
        if ((entry->exStyle & WS_EX_LAYERED) &&
            !::GetLayeredWindowAttributes(window, &entry->colorKey,
                                          &entry->alpha,
                                          &entry->layeredFlags)) {
            ::SetLastError(LastErrorOr(ERROR_NOT_SUPPORTED));
            return std::nullopt;
        }
        std::shared_ptr<Entry> previous;
        DWORD error = ERROR_SUCCESS;
        try {
            {
                std::lock_guard lock(mutex_);
                if (stopping_) {
                    error = ERROR_OPERATION_ABORTED;
                } else if (const auto old = entries_.find(window);
                           old != entries_.end()) {
                    if (old->second->state != State::Staged &&
                        old->second->state != State::Closing) {
                        error = ERROR_BUSY;
                    } else {
                        previous = old->second;
                        previous->state = State::Operating;
                    }
                } else {
                    entries_.emplace(window, entry);
                    if (deferredShows)
                        entry->deferredShows.swap(*deferredShows);
                }
            }
            if (error) {
                ::SetLastError(error);
                return std::nullopt;
            }
            if (previous) {
                if (HasToken(*previous)) {
                    SetState(previous, State::Staged);
                    ::SetLastError(ERROR_ALREADY_EXISTS);
                    return std::nullopt;
                }
                Finish(previous);
                {
                    std::lock_guard lock(mutex_);
                    if (stopping_)
                        error = ERROR_OPERATION_ABORTED;
                    else if (!entries_.emplace(window, entry).second)
                        error = ERROR_BUSY;
                    else if (deferredShows)
                        entry->deferredShows.swap(*deferredShows);
                }
                if (error) {
                    ::SetLastError(error);
                    return std::nullopt;
                }
            }
        } catch (...) {
            ::SetLastError(ERROR_NOT_ENOUGH_MEMORY);
            return std::nullopt;
        }

        bool installed = false, touched = false;
        const auto fail = [&](DWORD failure) -> std::optional<ULONG_PTR> {
            if (installed && touched) {
                if (initial) initial->handled = true;
                (void)Restore(entry, true);
            } else {
                if (installed)
                    (void)RemoveOwnedProperty(*entry);
                if (deferredShows) {
                    std::lock_guard lock(mutex_);
                    deferredShows->swap(entry->deferredShows);
                }
                Finish(entry);
            }
            ::SetLastError(failure);
            return std::nullopt;
        };
        if (!SameWindow(*entry) ||
            ::GetPropW(window, PropertyName) != nullptr ||
            (constructionToken &&
             ::GetPropW(window, ConstructionPropertyName) != constructionToken))
            return fail(ERROR_INVALID_WINDOW_HANDLE);
        if (!::SetPropW(window, PropertyName, TokenHandle(entry->token)))
            return fail(LastErrorOr(ERROR_ACCESS_DENIED));
        installed = true;
        if (!HasToken(*entry))
            return fail(ERROR_INVALID_WINDOW_HANDLE);
        touched = true;
        if (!WriteExStyle(window, stagedStyle))
            return fail(LastErrorOr(ERROR_ACCESS_DENIED));
        if (!HasToken(*entry) ||
            !::SetLayeredWindowAttributes(window, 0, 0, LWA_ALPHA))
            return fail(LastErrorOr(ERROR_INVALID_WINDOW_HANDLE));
        if (!HasToken(*entry))
            return fail(ERROR_INVALID_WINDOW_HANDLE);
        if (activation) {
            entry->activation = *activation;
            *activation = {};
        }
        SetState(entry, State::Staged);
        return entry->token;
    }

    [[nodiscard]] bool RequestedDisplay(HWND window, ULONG_PTR token) const {
        const auto entry = Find(window, token);
        if (!entry || !HasToken(*entry)) return false;
        const bool visible = IsWindowVisible(window);
        std::lock_guard lock(mutex_);
        if (!entry->deferredShows.empty())
            return entry->deferredShows.back() != SW_HIDE;
        return entry->initialShow != SW_HIDE || visible || entry->activation.foreground.has_value();
    }

    static bool RestoreCreationStyle(HWND hwnd, DWORD original) {
        LONG_PTR current;
        if (!ReadExStyle(hwnd, current)) return false;
        if ((current & InitialFrame::creationMask) == original) return true;
        if (!WriteExStyle(hwnd, (current & ~static_cast<LONG_PTR>(InitialFrame::creationMask)) |
                                    original)) return false;
        return SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, SWP_FRAMECHANGED |
                            SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER);
    }

    [[nodiscard]] bool Owns(HWND window, ULONG_PTR token) const {
        const auto entry = Find(window, token);
        if (!entry)
            return false;
        {
            std::lock_guard lock(mutex_);
            if (entry->state == State::Staging || entry->state == State::Closing ||
                entry->state == State::Finished)
                return false;
        }
        return HasToken(*entry);
    }

    // Return true only after retaining the exact intercepted command. Keeping
    // the sequence preserves e.g. maximize followed by show-without-activation.
    [[nodiscard]] bool DeferShow(HWND window, int command, bool separate = false,
                                 bool skipReuse = false) {
        const auto entry = Find(window);
        if (!entry || !SameWindow(*entry))
            return false;
        const HANDLE property = ::GetPropW(window, PropertyName);
        std::lock_guard lock(mutex_);
        if (entry->state == State::Presenting ||
            entry->state == State::Finished ||
            (property != TokenHandle(entry->token) &&
             !(entry->state == State::Staging && property == nullptr)))
            return false;
        try {
            entry->deferredShows.push_back(command);
            if (command != SW_HIDE) {
                entry->separate |= separate;
                entry->skipReuse |= skipReuse;
            }
            return true;
        } catch (...) {
            // A request we cannot retain must reach the native API.
            return false;
        }
    }

    [[nodiscard]] bool DeferForeground(HWND window) {
        const auto entry = Find(window);
        if (!entry || !HasToken(*entry))
            return false;
        const auto request = DeferredForeground::Capture();
        std::lock_guard lock(mutex_);
        if (entry->state != State::Staged && entry->state != State::Operating)
            return false;
        // Repeated Shell requests are part of the same open operation.
        if (!entry->activation.foreground)
            entry->activation.foreground = request;
        return true;
    }

    [[nodiscard]] bool Reveal(HWND window, ULONG_PTR token) {
        const auto entry = Find(window, token);
        return entry && Begin(entry) && Restore(entry, true);
    }

    [[nodiscard]] bool Retire(HWND window, ULONG_PTR token) {
        const auto entry = Find(window, token);
        if (!entry || !Begin(entry, true))
            return false;
        if (!HasToken(*entry)) {
            Finish(entry);
            ::SetLastError(ERROR_INVALID_WINDOW_HANDLE);
            return false;
        }
        if (!::PostMessageW(window, WM_CLOSE, 0, 0)) {
            const DWORD error = LastErrorOr(ERROR_ACCESS_DENIED);
            (void)Restore(entry, true);
            ::SetLastError(error);
            return false;
        }
        // Posting is asynchronous. A closing window no longer belongs to
        // the routing request, but retain its identity until destruction.
        ReleaseActivationHook(*entry);
        const auto due = GetTickCount64() + 1500;
        {
            std::lock_guard lock(mutex_);
            entry->activation.foreground.reset();
            entry->closeBy = due;
            entry->state = State::Closing;
        }
        changed_.notify_all();
        return true;
    }

    // Called by the router worker. Never block another route waiting for WM_CLOSE.
    DWORD CheckClosures() {
        DWORD wait = INFINITE;
        for (;;) {
            std::shared_ptr<Entry> due;
            const auto now = GetTickCount64();
            {
                std::lock_guard lock(mutex_);
                for (const auto& pair : entries_) {
                    const auto& e = pair.second;
                    if (e->state != State::Closing) continue;
                    if (now >= e->closeBy) {
                        due = e;
                        due->state = State::Operating;
                        break;
                    }
                    wait = (std::min)(wait, static_cast<DWORD>(e->closeBy - now));
                }
            }
            if (!due) return wait;
            if (!HasToken(*due)) Finish(due);
            else {
                // A surviving frame must not remain transparent indefinitely.
                Wh_Log(L"Close pending too long; restoring source");
                (void)Restore(due, true);
            }
        }
    }

    // The owner stops/joins its worker before shutdown. Retry failed live
    // records on a later explicit sweep; the destructor never calls this.
    void RestoreAll() {
        {
            std::lock_guard lock(mutex_);
            if (restoreSweepActive_)
                return;
            restoreSweepActive_ = true;
            stopping_ = true;
        }
        struct EndSweep final {
            WindowPresentationStore& store;
            ~EndSweep() {
                std::lock_guard lock(store.mutex_);
                store.restoreSweepActive_ = false;
            }
        } endSweep{*this};
        // Tokens never repeat and stopping_ prevents insertion. Walking their
        // order needs neither a throwing snapshot allocation nor visit flags.
        ULONG_PTR lastVisited = 0;
        for (;;) {
            std::shared_ptr<Entry> entry;
            {
                std::unique_lock lock(mutex_);
                for (const auto& item : entries_) {
                    if (item.second->token > lastVisited &&
                        (!entry || item.second->token < entry->token))
                        entry = item.second;
                }
                if (!entry)
                    return;
                lastVisited = entry->token;
                changed_.wait(lock, [&] {
                    return entry->state == State::Staged || entry->state == State::Closing ||
                           entry->state == State::Finished;
                });
                if (entry->state == State::Finished)
                    continue;
                entry->state = State::Operating;
            }
            // Detach the callback even if restoring this window fails while
            // the mod is shutting down.
            ReleaseActivationHook(*entry);
            (void)Restore(entry, true);
        }
    }

    // A preloaded frame can acquire WS_VISIBLE before ShowWindow is called.
    // Keep our presentation lease, but do not keep a thread hook while idle.
    bool Park(HWND window, ULONG_PTR token) {
        auto entry = Find(window, token);
        if (!entry || !HasToken(*entry) || IsWindowVisible(window)) return false;
        {
            std::lock_guard lock(mutex_);
            if (entry->state != State::Staged || stopping_ ||
                entry->activation.foreground || entry->initialShow != SW_HIDE ||
                !entry->deferredShows.empty()) return false;
        }
        ReleaseActivationHook(*entry);
        return true;
    }
    bool SeparateRequested(HWND window, ULONG_PTR token, bool& skipReuse) const {
        auto entry = Find(window, token);
        std::lock_guard lock(mutex_);
        if (entry) skipReuse |= entry->skipReuse;
        return !entry || entry->separate;
    }
    [[nodiscard]] bool IsStaged(HWND window) const {
        const auto entry = Find(window);
        if (!entry)
            return ::GetPropW(window, PropertyName) != nullptr;
        const HANDLE property = ::GetPropW(window, PropertyName);
        std::lock_guard lock(mutex_);
        return entry->state != State::Presenting &&
               entry->state != State::Finished &&
               (property == TokenHandle(entry->token) || property != nullptr ||
                entry->state == State::Staging);
    }

    [[nodiscard]] static bool IsExplorerFrame(HWND window) noexcept {
        return HasWindowClass(window, L"CabinetWClass");
    }

   private:
    enum class State { Staging, Staged, Operating, Closing, Presenting, Finished };
    struct Entry final {
        Entry(HWND value, ULONG_PTR identity)
            : window(value), token(identity) {}
        const HWND window;
        const ULONG_PTR token;
        DWORD threadId{}, processId{};
        LONG_PTR exStyle{};
        int initialShow = SW_SHOWNOACTIVATE;
        ULONGLONG closeBy = 0;
        bool separate = false, skipReuse = false;
        COLORREF colorKey{};
        BYTE alpha{255};
        DWORD layeredFlags{};
        DeferredFrameActivation activation;
        State state{State::Staging};
        std::vector<int> deferredShows;
    };
    [[nodiscard]] static HANDLE TokenHandle(ULONG_PTR token) noexcept {
        return reinterpret_cast<HANDLE>(token);
    }
    [[nodiscard]] static std::optional<ULONG_PTR> AllocateToken() noexcept {
        static std::atomic<ULONG_PTR> next{1};
        ULONG_PTR value = next.load(std::memory_order_relaxed);
        while (value != (std::numeric_limits<ULONG_PTR>::max)()) {
            if (next.compare_exchange_weak(value, value + 1,
                                           std::memory_order_relaxed))
                return value;
        }
        return std::nullopt;
    }
    [[nodiscard]] static DWORD LastErrorOr(DWORD fallback) noexcept {
        const DWORD error = ::GetLastError();
        return error == ERROR_SUCCESS ? fallback : error;
    }
    [[nodiscard]] static bool ReadExStyle(HWND window,
                                          LONG_PTR& value) noexcept {
        const DWORD savedError = ::GetLastError();
        ::SetLastError(ERROR_SUCCESS);
        value = ::GetWindowLongPtrW(window, GWL_EXSTYLE);
        const DWORD error = ::GetLastError();
        if (value == 0 && error != ERROR_SUCCESS) {
            ::SetLastError(error);
            return false;
        }
        ::SetLastError(savedError);
        return true;
    }
    [[nodiscard]] static bool WriteExStyle(HWND window,
                                           LONG_PTR value) noexcept {
        const DWORD savedError = ::GetLastError();
        ::SetLastError(ERROR_SUCCESS);
        const LONG_PTR previous =
            ::SetWindowLongPtrW(window, GWL_EXSTYLE, value);
        const DWORD error = ::GetLastError();
        if (previous == 0 && error != ERROR_SUCCESS) {
            ::SetLastError(error);
            return false;
        }
        ::SetLastError(savedError);
        return true;
    }
    [[nodiscard]] static bool SameWindow(const Entry& entry) noexcept {
        DWORD process{};
        const DWORD thread = ::GetWindowThreadProcessId(entry.window, &process);
        return thread != 0 && thread == entry.threadId &&
               process == entry.processId;
    }
    [[nodiscard]] static bool HasToken(const Entry& entry) noexcept {
        return SameWindow(entry) && ::GetPropW(entry.window, PropertyName) ==
                                        TokenHandle(entry.token);
    }
    [[nodiscard]] static bool RemoveOwnedProperty(const Entry& entry) noexcept {
        return HasToken(entry) && ::RemovePropW(entry.window, PropertyName) ==
                                      TokenHandle(entry.token);
    }
    [[nodiscard]] std::shared_ptr<Entry> Find(HWND window) const {
        std::lock_guard lock(mutex_);
        const auto found = entries_.find(window);
        return found == entries_.end() ? std::shared_ptr<Entry>{}
                                       : found->second;
    }
    [[nodiscard]] std::shared_ptr<Entry> Find(HWND window,
                                              ULONG_PTR token) const {
        const auto entry = Find(window);
        return entry && entry->token == token ? entry
                                              : std::shared_ptr<Entry>{};
    }
    [[nodiscard]] bool Begin(const std::shared_ptr<Entry>& entry, bool retiring = false) {
        bool reserved = false;
        {
            std::lock_guard lock(mutex_);
            if (entry->state == State::Staged && !(retiring && entry->separate)) {
                entry->state = State::Operating;
                reserved = true;
            }
        }
        if (!reserved)
            ::SetLastError(ERROR_BUSY);
        return reserved;
    }
    void SetState(const std::shared_ptr<Entry>& entry, State state) {
        {
            std::lock_guard lock(mutex_);
            entry->state = state;
        }
        changed_.notify_all();
    }
    static void ReleaseActivationHook(Entry& entry) noexcept {
        const HHOOK hook = entry.activation.hook;
        entry.activation.hook = nullptr;
        if (hook)
            UnhookWindowsHookEx(hook);
    }
    void Finish(const std::shared_ptr<Entry>& entry) {
        {
            std::lock_guard lock(mutex_);
            entry->state = State::Finished;
            const auto found = entries_.find(entry->window);
            if (found != entries_.end() && found->second == entry)
                entries_.erase(found);
        }
        ReleaseActivationHook(*entry);
        changed_.notify_all();
    }
    [[nodiscard]] bool Restore(const std::shared_ptr<Entry>& entry, bool show) {
        if (!HasToken(*entry)) {
            Finish(entry);
            ::SetLastError(ERROR_INVALID_WINDOW_HANDLE);
            return false;
        }
        // Preserve unrelated style changes made while waiting for navigation.
        LONG_PTR liveStyle = 0;
        constexpr LONG_PTR owned = InitialFrame::mask | WS_EX_LAYERED;
        if (!ReadExStyle(entry->window, liveStyle) || !HasToken(*entry)) {
            SetState(entry, State::Staged);
            return false;
        }
        // Explorer can set WS_VISIBLE before ShowWindow. The shell must see
        // a fresh visibility transition with the original taskbar eligibility.
        // SetWindowPos bypasses our deferred ShowWindow hook during restoration.
        constexpr UINT position = SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                                  SWP_NOACTIVATE | SWP_NOOWNERZORDER;
        const bool transition = ((liveStyle ^ entry->exStyle) & InitialFrame::mask) &&
                                IsWindowVisible(entry->window);
        const bool hidden = transition &&
            ::SetWindowPos(entry->window, nullptr, 0, 0, 0, 0, position | SWP_HIDEWINDOW);
        auto failed = [&] {
            const DWORD error = LastErrorOr(ERROR_INVALID_WINDOW_HANDLE);
            if (hidden && HasToken(*entry))
                (void)::SetWindowPos(entry->window, nullptr, 0, 0, 0, 0,
                                     position | SWP_SHOWWINDOW);
            if (HasToken(*entry)) SetState(entry, State::Staged);
            else Finish(entry);
            ::SetLastError(error);
            return false;
        };
        // Hiding can re-enter Explorer and change unrelated style bits.
        if ((hidden && !ReadExStyle(entry->window, liveStyle)) || !HasToken(*entry) ||
            !WriteExStyle(entry->window, (liveStyle & ~owned) | (entry->exStyle & owned)))
            return failed();
        if (!HasToken(*entry)) {
            Finish(entry);
            ::SetLastError(ERROR_INVALID_WINDOW_HANDLE);
            return false;
        }
        if ((entry->exStyle & WS_EX_LAYERED) &&
            !::SetLayeredWindowAttributes(entry->window, entry->colorKey,
                                          entry->alpha, entry->layeredFlags))
            return failed();
        if (!HasToken(*entry)) {
            Finish(entry);
            ::SetLastError(ERROR_INVALID_WINDOW_HANDLE);
            return false;
        }
        if (!::SetWindowPos(entry->window, nullptr, 0, 0, 0, 0,
                            SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                                SWP_NOACTIVATE | SWP_FRAMECHANGED))
            return failed();
        std::vector<int> deferredShows;
        std::optional<DeferredForeground> foreground;
        {
            std::lock_guard lock(mutex_);
            entry->state = State::Presenting;
            deferredShows.swap(entry->deferredShows);
            foreground = entry->activation.foreground;
        }
        // A real show queued after the dormant check must not leave a
        // marker that would reroute an already-in-use window on a later show.
        auto clearMarker = [&] {
            if (GetPropW(entry->window, kAwaitShowProperty) == TokenHandle(entry->token) &&
                HasToken(*entry))
                RemovePropW(entry->window, kAwaitShowProperty);
        };
        if (show && std::any_of(deferredShows.begin(), deferredShows.end(),
                                [](int cmd) { return cmd != SW_HIDE; }))
            clearMarker();
        // Keep the identity property through redraw and the full replay. A
        // ShowWindow hook can reenter the store and must observe Presenting.
        if (HasToken(*entry)) {
            (void)::RedrawWindow(entry->window, nullptr, nullptr,
                                 RDW_INVALIDATE | RDW_FRAME | RDW_ALLCHILDREN);
            if (show) {
                if (deferredShows.empty()) {
                    if (entry->initialShow != SW_HIDE && HasToken(*entry))
                        (void)::ShowWindow(entry->window, entry->initialShow);
                    else if (hidden && HasToken(*entry))
                        (void)::ShowWindow(entry->window, SW_SHOWNA);
                } else if (!(hidden && deferredShows.back() == SW_HIDE)) {
                    // A final hide wins. Do not expose the window again just
                    // to hide it immediately after rebuilding the taskbar style.
                    for (int command : deferredShows) {
                        if (!HasToken(*entry))
                            break;
                        (void)::ShowWindow(entry->window, command);
                    }
                }
                if (foreground && HasToken(*entry))
                    foreground->Replay(entry->window);
            }
            if (IsWindowVisible(entry->window)) clearMarker();
            (void)RemoveOwnedProperty(*entry);
        }
        Finish(entry);
        return true;
    }

    mutable std::mutex mutex_;
    std::condition_variable changed_;
    std::unordered_map<HWND, std::shared_ptr<Entry>> entries_;
    bool stopping_{};
    bool restoreSweepActive_{};
};

}  // namespace etr

static etr::WindowPresentationStore g_presentations;
struct MergeRequest {
    HWND stagingFrame;
    HWND destinationHint;
    ULONGLONG deadline = 0;
    ULONG_PTR lease = 0;
    HMONITOR monitor = nullptr;
    bool skipReuse = false;
    bool resumed = false;
    bool yielded = false;
};

static std::atomic<bool> g_stop{false};
static HANDLE g_stopEvent = nullptr, g_wakeEvent = nullptr,
              g_readyEvent = nullptr, g_worker = nullptr;
static std::atomic<bool> g_workerReady{false};
static DWORD g_workerId = 0;
static std::mutex g_queueMutex;
static std::deque<MergeRequest*> g_redirectQueue;
struct FocusTask {
    HWND tab;
    ULONGLONG due;
    HWND foreground;
    HWND activeBefore;
    DWORD inputTime;
    bool guardInput;
};
static std::unordered_map<HWND, FocusTask> g_focusQueue;
static void ExecuteMergeRequest(MergeRequest*);
static void PumpFocus() {
    std::vector<FocusTask> ready;
    ULONGLONG now = GetTickCount64();
    {
        std::lock_guard<std::mutex> lock(g_queueMutex);
        for (auto i = g_focusQueue.begin(); i != g_focusQueue.end();) {
            if (!IsWindow(i->first) || !IsWindow(i->second.tab)) {
                i = g_focusQueue.erase(i);
                continue;
            }
            if (i->second.due <= now) {
                ready.push_back(i->second);
                i = g_focusQueue.erase(i);
            } else
                ++i;
        }
    }
    for (auto f : ready) {
        if (g_stop)
            break;
        if ((f.guardInput && !g_settings.activateShellLookups) ||
            (!f.guardInput && !g_settings.activateNewTabs))
            continue;
        if (f.guardInput) {
            auto opts = WorkerOptions();
            if (!opts->paths.empty() || opts->includeOnly || !opts->includeVirtualFolders) {
                etr::ShellTabCatalog catalog;
                auto loc = catalog.ReadFrameDestination(f.tab);
                if (!loc || !RouteAllowed(*opts, loc->address)) continue;
            }
        }
        const HWND current = GetForegroundWindow();
        const HWND frame = GetAncestor(f.tab, GA_ROOT);
        LASTINPUTINFO input{sizeof(input), 0};
        const bool inputChanged = f.guardInput && f.inputTime &&
                                  GetLastInputInfo(&input) &&
                                  input.dwTime != f.inputTime;
        const HWND active =
            FindWindowExW(frame, nullptr, L"ShellTabWindowClass", nullptr);
        const bool changedTab = inputChanged && current == frame &&
                                active != f.activeBefore && active != f.tab;
        if (!changedTab && (current == f.foreground || current == frame))
            ActivateShellTab(f.tab);
    }
}
static bool CooperativeWait(DWORD ms) {
    ULONGLONG until = GetTickCount64() + ms;
    do {
        if (g_stop)
            return false;
        PumpFocus();
        MSG message;
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        DWORD left = static_cast<DWORD>(std::min<ULONGLONG>(
            25, until > GetTickCount64() ? until - GetTickCount64() : 0));
        if (WaitForSingleObject(g_stopEvent, left) == WAIT_OBJECT_0)
            return false;
    } while (GetTickCount64() < until);
    return !g_stop;
}
// Only the router STA accesses this slot. No COM objects cross requests.
static std::unique_ptr<MergeRequest> g_spare;
// The router STA owns the hook and receives its out-of-context events.
class SpareWatch {
    HWINEVENTHOOK hook_ = nullptr;
    HWND frame_ = nullptr;
    static void CALLBACK OnEvent(HWINEVENTHOOK, DWORD event, HWND window,
                                 LONG object, LONG child, DWORD, DWORD) {
        if ((event == EVENT_OBJECT_SHOW || event == EVENT_OBJECT_DESTROY) &&
            object == OBJID_WINDOW && child == CHILDID_SELF && !g_stop &&
            g_spare && window == g_spare->stagingFrame && g_wakeEvent)
            SetEvent(g_wakeEvent);
    }
   public:
    SpareWatch() = default;
    SpareWatch(const SpareWatch&) = delete;
    SpareWatch& operator=(const SpareWatch&) = delete;
    ~SpareWatch() { Track(nullptr); }
    void Track(HWND frame) {
        if (frame == frame_) return;
        if (hook_) UnhookWinEvent(hook_);
        hook_ = nullptr;
        frame_ = frame;
        if (!frame) return;
        DWORD pid = 0;
        DWORD thread = GetWindowThreadProcessId(frame, &pid);
        if (thread && pid == GetCurrentProcessId())
            hook_ = SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_SHOW,
                nullptr, OnEvent, pid, thread, WINEVENT_OUTOFCONTEXT);
        Wh_Log(L"Spare visibility notifications enabled=%d", !!hook_);
    }
    DWORD Wait(DWORD other) const {
        return frame_ && !hook_ ? (std::min)(other, DWORD{500}) : other;
    }
};

static MergeRequest* PollSpare() {
    if (!g_spare) return nullptr;
    HWND frame = g_spare->stagingFrame;
    const auto token = g_spare->lease;
    if (!g_presentations.Owns(frame, token)) {
        g_spare.reset();
        (void)g_presentations.Reveal(frame, token);
        return nullptr;
    }
    if (g_settings.mergeWindows && !IsWindowVisible(frame) &&
        !g_presentations.RequestedDisplay(frame, token)) return nullptr;
    auto info = std::move(g_spare);
    // Preloading may happen while Ctrl+W is down. Only the actual show
    // request may opt out of reuse, not the creation of the idle frame.
    info->skipReuse = false;
    HWND target = FastPrimary(frame);
    if (!target || g_stop || !g_settings.mergeWindows ||
        g_presentations.SeparateRequested(frame, token, info->skipReuse)) {
        (void)g_presentations.Reveal(frame, token);
        return nullptr;
    }
    // Keep foreground changes in CompleteMerge, after explicit and filtered
    // destinations have been excluded and the target folder confirmed.
    info->destinationHint = target;
    info->resumed = true;
    info->deadline = GetTickCount64() + 8000;
    info->monitor = Options()->preferSameMonitor ?
        MonitorFromWindow(GetForegroundWindow(), MONITOR_DEFAULTTONULL) : nullptr;
    return info.release();
}
static DWORD WINAPI RouterWorker(void*) {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    g_workerReady = SUCCEEDED(hr);
    SetEvent(g_readyEvent);
    if (FAILED(hr))
        return 1;
    CoEnableCallCancellation(nullptr);
    SpareWatch watch;
    while (!g_stop) {
        DWORD closeWait = g_presentations.CheckClosures();
        // Subscribe before checking visibility to cover the installation race.
        watch.Track(g_spare ? g_spare->stagingFrame : nullptr);
        MergeRequest* next = PollSpare();
        if (!g_spare) watch.Track(nullptr);
        closeWait = watch.Wait(closeWait);
        bool focusPending = false;
        {
            std::lock_guard<std::mutex> lock(g_queueMutex);
            if (!next && !g_redirectQueue.empty()) {
                next = g_redirectQueue.front();
                g_redirectQueue.pop_front();
            }
            focusPending = !g_focusQueue.empty();
        }
        if (next) {
            if (!g_presentations.Owns(next->stagingFrame, next->lease)) {
                delete next;
                continue;
            }
            if (GetTickCount64() > next->deadline) {
                (void)g_presentations.Reveal(next->stagingFrame, next->lease);
                delete next;
            } else
                ExecuteMergeRequest(next);
            continue;
        }
        PumpFocus();
        HANDLE handles[] = {g_stopEvent, g_wakeEvent};
        if (MsgWaitForMultipleObjectsEx(2, handles,
                focusPending ? (std::min)(closeWait, DWORD{25}) : closeWait,
                QS_ALLINPUT, MWMO_INPUTAVAILABLE) == WAIT_OBJECT_0)
            break;
        MSG message;
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    watch.Track(nullptr);
    std::deque<MergeRequest*> pending;
    {
        std::lock_guard<std::mutex> lock(g_queueMutex);
        pending.swap(g_redirectQueue);
        g_focusQueue.clear();
    }
    for (auto* p : pending) {
        if (g_presentations.Owns(p->stagingFrame, p->lease))
            (void)g_presentations.Reveal(p->stagingFrame, p->lease);
        delete p;
    }
    CoDisableCallCancellation(nullptr);
    CoUninitialize();
    return 0;
}
static bool StartRouter() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_stopEvent && g_wakeEvent && g_readyEvent)
        g_worker =
            CreateThread(nullptr, 0, RouterWorker, nullptr, 0, &g_workerId);
    if (!g_worker)
        return false;
    WaitForSingleObject(g_readyEvent, INFINITE);
    return g_workerReady;
}
static void StopRouter() {
    {
        std::lock_guard<std::mutex> lock(g_queueMutex);
        g_stop = true;
    }
    if (g_stopEvent)
        SetEvent(g_stopEvent);
    if (g_worker) {
        CoCancelCall(g_workerId, 0);
        WaitForSingleObject(g_worker, INFINITE);
    }
    g_spare.reset(); // worker joined; RestoreAll also owns the spare lease
    g_presentations.RestoreAll();
    EnumWindows([](HWND window, LPARAM) -> BOOL {
        DWORD pid = 0;
        GetWindowThreadProcessId(window, &pid);
        if (pid == GetCurrentProcessId() && GetPropW(window, etr::kAwaitShowProperty))
            RemovePropW(window, etr::kAwaitShowProperty);
        return TRUE;
    }, 0);
}
static void CloseRouter() {
    if (g_worker)
        CloseHandle(g_worker);
    if (g_stopEvent)
        CloseHandle(g_stopEvent);
    if (g_wakeEvent)
        CloseHandle(g_wakeEvent);
    if (g_readyEvent)
        CloseHandle(g_readyEvent);
}
static void QueueRedirect(MergeRequest* info) {
    bool queued = false;
    {
        std::lock_guard<std::mutex> lock(g_queueMutex);
        if (!g_stop && g_redirectQueue.size() < 16) {
            info->deadline = GetTickCount64() + 8000;
            g_redirectQueue.push_back(info);
            queued = true;
            SetEvent(g_wakeEvent);
        }
    }
    if (!queued) {
        (void)g_presentations.Reveal(info->stagingFrame, info->lease);
        delete info;
    }
}
static HWND FastPrimary(HWND exclude) {
    const HWND preferred = GetAncestor(GetForegroundWindow(), GA_ROOT);
    if (etr::CanHostFrame(preferred, exclude))
        return preferred;
    struct Search {
        HWND exclude, result;
    } search{exclude, nullptr};
    EnumWindows(
        [](HWND window, LPARAM parameter) -> BOOL {
            auto* state = reinterpret_cast<Search*>(parameter);
            if (etr::CanHostFrame(window, state->exclude)) {
                state->result = window;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&search));
    return search.result;
}
static void QueueFocus(HWND tab, bool guardInput) {
    if (g_stop)
        return;
    HWND frame = GetAncestor(tab, GA_ROOT);
    LASTINPUTINFO input{sizeof(input), 0};
    const DWORD inputTime = GetLastInputInfo(&input) ? input.dwTime : 0;
    const HWND foreground = GetForegroundWindow();
    const HWND activeBefore =
        FindWindowExW(frame, nullptr, L"ShellTabWindowClass", nullptr);
    std::lock_guard<std::mutex> lock(g_queueMutex);
    if (!g_stop) {
        g_focusQueue[frame] = {tab,        GetTickCount64() + 120,
                               foreground, activeBefore,
                               inputTime,  guardInput};
        SetEvent(g_wakeEvent);
    }
}

namespace etr {
struct NavigationState {
    HANDLE event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    std::atomic<bool> live{true}, dirty{false}, quit{false};
    std::atomic<unsigned> revision{0};
    std::atomic<bool> pending{false}, completed{false}, failed{false};
    ~NavigationState() {
        if (event)
            CloseHandle(event);
    }
};

class BrowserEventSink final : public IDispatch {
    std::atomic<ULONG> references_{1};
    std::shared_ptr<NavigationState> state_;

   public:
    explicit BrowserEventSink(std::shared_ptr<NavigationState> state)
        : state_(std::move(state)) {}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (!out)
            return E_POINTER;
        *out = nullptr;
        if (iid != IID_IUnknown && iid != IID_IDispatch &&
            iid != DIID_DWebBrowserEvents2)
            return E_NOINTERFACE;
        *out = static_cast<IDispatch*>(this);
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++references_; }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG left = --references_;
        if (!left)
            delete this;
        return left;
    }
    HRESULT STDMETHODCALLTYPE GetTypeInfoCount(UINT* count) override {
        if (!count)
            return E_POINTER;
        *count = 0;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetTypeInfo(UINT, LCID, ITypeInfo**) override {
        return E_NOTIMPL;
    }
    HRESULT STDMETHODCALLTYPE
    GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) override {
        return E_NOTIMPL;
    }
    HRESULT STDMETHODCALLTYPE Invoke(DISPID id,
                                     REFIID,
                                     LCID,
                                     WORD,
                                     DISPPARAMS*,
                                     VARIANT*,
                                     EXCEPINFO*,
                                     UINT*) override {
        // No browser calls, request pointers, selection or unsubscribe from
        // this callback. The STA waiter verifies the actual PIDL afterwards.
        if (!state_->live.load())
            return S_OK;
        if (id == DISPID_BEFORENAVIGATE2) {
            state_->pending = true;
            state_->completed = false;
            ++state_->revision;
        } else if (id == DISPID_NAVIGATECOMPLETE2) {
            state_->pending = false;
            state_->completed = true;
            ++state_->revision;
        } else if (id == DISPID_NAVIGATEERROR) {
            state_->failed = true;
        }
        if (id == DISPID_NAVIGATECOMPLETE2 || id == DISPID_DOCUMENTCOMPLETE ||
            id == DISPID_NAVIGATEERROR || id == DISPID_ONQUIT) {
            if (id == DISPID_ONQUIT)
                state_->quit = true;
            state_->dirty = true;
            if (state_->event)
                SetEvent(state_->event);
        }
        return S_OK;
    }
};

class NavigationSubscription {
    ComPtr<IConnectionPoint> point_;
    ComPtr<BrowserEventSink> sink_;
    std::shared_ptr<NavigationState> state_;
    DWORD cookie_ = 0;

   public:
    NavigationSubscription() = default;
    NavigationSubscription(const NavigationSubscription&) = delete;
    NavigationSubscription& operator=(const NavigationSubscription&) = delete;
    ~NavigationSubscription() { Close(); }
    const std::shared_ptr<NavigationState>& State() const { return state_; }
    HRESULT Attach(IConnectionPoint* point) {
        Close();
        if (!point)
            return E_POINTER;
        state_ = std::make_shared<NavigationState>();
        if (!state_->event)
            return HRESULT_FROM_WIN32(GetLastError());
        sink_.Attach(new (std::nothrow) BrowserEventSink(state_));
        if (!sink_)
            return E_OUTOFMEMORY;
        point_ = point;
        const HRESULT hr = point_->Advise(sink_.Get(), &cookie_);
        if (FAILED(hr))
            Close();
        return hr;
    }
    HRESULT Open(IWebBrowser2* browser) {
        ComPtr<IConnectionPointContainer> container;
        ComPtr<IConnectionPoint> point;
        if (!browser)
            return E_POINTER;
        HRESULT hr = browser->QueryInterface(IID_PPV_ARGS(&container));
        if (SUCCEEDED(hr))
            hr =
                container->FindConnectionPoint(DIID_DWebBrowserEvents2, &point);
        return SUCCEEDED(hr) ? Attach(point.Get()) : hr;
    }
    void Close() {
        if (state_) {
            state_->live = false;
            state_->dirty = false;
        }
        if (point_ && cookie_) {
            const HRESULT hr = point_->Unadvise(cookie_);
            cookie_ = 0;
            if (FAILED(hr) && hr != CONNECT_E_NOCONNECTION) {
                Wh_Log(L"Navigation Unadvise failed hr=%08lx", hr);
                CoDisconnectObject(sink_.Get(), 0);
            }
        }
        point_.Reset();
        sink_.Reset();
        state_.reset();
    }
};

class NavigationCheckSchedule {
    ULONGLONG start_, deadline_;
    size_t next_ = 0;
    static constexpr ULONGLONG offsets_[] = {0,    100,  250, 500,
                                             1000, 2000, 3500};

   public:
    NavigationCheckSchedule(ULONGLONG start, ULONGLONG deadline)
        : start_(start), deadline_(deadline) {}
    bool ShouldInspect(ULONGLONG now, bool notice) {
        bool due = false;
        while (next_ < std::size(offsets_) && now >= start_ + offsets_[next_]) {
            ++next_;
            due = true;
        }
        return now < deadline_ && (notice || due);
    }
    DWORD NextWait(ULONGLONG now) const {
        ULONGLONG wake = deadline_;
        if (next_ < std::size(offsets_))
            wake = std::min(wake, start_ + offsets_[next_]);
        return static_cast<DWORD>(
            wake > now ? std::min<ULONGLONG>(25, wake - now) : 0);
    }
};

class OwnedVariant {
   public:
    VARIANT value{};
    ~OwnedVariant() { VariantClear(&value); }
    OwnedVariant() = default;
    OwnedVariant(const OwnedVariant&) = delete;
    OwnedVariant& operator=(const OwnedVariant&) = delete;
};
}  // namespace etr

static ComPtr<IWebBrowser2> BrowserForTab(
    etr::ShellTabCatalog& catalog,
    HWND wanted,
    ComPtr<IShellBrowser>* shell = nullptr) {
    auto access = catalog.FindTab(wanted);
    ComPtr<IWebBrowser2> browser;
    if (access) {
        access->dispatch.As(&browser);
        if (shell)
            *shell = access->browser;
    }
    return browser;
}

template <class Catalog>
static std::optional<etr::SelectionSnapshot>
CaptureSelection(Catalog& catalog, HWND frame, PCIDLIST_ABSOLUTE expected) {
    auto location = catalog.ReadFrameDestination(frame);
    if (!location || !expected ||
        !ILIsEqual(location->identity.get(), expected))
        return std::nullopt;
    ComPtr<IFolderView> folderView;
    ComPtr<IEnumIDList> items;
    if (FAILED(location->view.As(&folderView)))
        return std::nullopt;
    etr::SelectionSnapshot result;
    result.parent = std::move(location->identity);
    int selected = -1;
    if (folderView->ItemCount(SVGIO_SELECTION, &selected) == S_OK &&
        selected == 0) {
        // Explorer returns ERROR_NOT_FOUND from Items for an empty selection.
        // A verified zero count is a valid snapshot, not a routing failure.
        return SameFolder(location->view.Get(), expected)
                   ? std::optional<etr::SelectionSnapshot>(std::move(result))
                   : std::nullopt;
    }
    if (FAILED(folderView->Items(SVGIO_SELECTION, IID_PPV_ARGS(&items))) ||
        !items)
        return std::nullopt;
    for (;;) {
        PITEMID_CHILD raw = nullptr;
        ULONG fetched = 0;
        const HRESULT hr = items->Next(1, &raw, &fetched);
        etr::OwnedPidl child(raw);
        if (hr == S_FALSE && !fetched)
            break;
        if (FAILED(hr) || fetched != 1 || !child)
            return std::nullopt;
        result.children.push_back(std::move(child));
    }
    if (!SameFolder(location->view.Get(), expected))
        return std::nullopt;
    return result;
}

static HRESULT NavigateToPidl(IShellBrowser* shell, IWebBrowser2* browser,
                              PCIDLIST_ABSOLUTE folder) {
    if (!folder) return E_POINTER;
    if (shell) {
        HRESULT hr = shell->BrowseObject(folder, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
        if (SUCCEEDED(hr)) return hr;
        Wh_Log(L"BrowseObject failed (0x%08lx), trying Navigate2", hr);
    }
    if (!browser) return E_POINTER;
    etr::OwnedVariant target;
    target.value.vt = VT_ARRAY | VT_UI1;
    target.value.parray = SafeArrayCreateVector(VT_UI1, 0, ILGetSize(folder));
    if (!target.value.parray)
        return E_OUTOFMEMORY;
    void* data = nullptr;
    HRESULT hr = SafeArrayAccessData(target.value.parray, &data);
    if (FAILED(hr))
        return hr;
    memcpy(data, folder, ILGetSize(folder));
    hr = SafeArrayUnaccessData(target.value.parray);
    if (FAILED(hr))
        return hr;
    VARIANT empty{};
    return browser->Navigate2(&target.value, &empty, &empty, &empty, &empty);
}

static ComPtr<IShellView> WaitForNavigation(IShellBrowser* browser,
                                            PCIDLIST_ABSOLUTE expected,
                                            etr::NavigationSubscription& events,
                                            ULONGLONG deadline) {
    etr::NavigationCheckSchedule schedule(GetTickCount64(), deadline);
    const auto state = events.State();
    while (!g_stop && GetTickCount64() < deadline) {
        const bool notice = state && state->dirty.exchange(false);
        if (schedule.ShouldInspect(GetTickCount64(), notice)) {
            ComPtr<IShellView> view;
            if (browser && SUCCEEDED(browser->QueryActiveShellView(&view)) &&
                view && SameFolder(view.Get(), expected))
                return view;
        }
        if (state && state->quit)
            break;
        PumpFocus();
        HANDLE handles[3] = {g_stopEvent, g_wakeEvent,
                             state ? state->event : nullptr};
        const DWORD count = handles[2] ? 3 : 2;
        if (MsgWaitForMultipleObjectsEx(
                count, handles, schedule.NextWait(GetTickCount64()),
                QS_ALLINPUT, MWMO_INPUTAVAILABLE) == WAIT_OBJECT_0)
            break;
        MSG message;
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    // A provider with missing events may finish between the last scheduled
    // fallback and the deadline. Give that completion one final direct-view
    // check; this still performs no ShellWindows reenumeration.
    if (!g_stop && browser) {
        ComPtr<IShellView> view;
        if (SUCCEEDED(browser->QueryActiveShellView(&view)) && view &&
            SameFolder(view.Get(), expected))
            return view;
    }
    return nullptr;
}

static ComPtr<IShellView> ActiveFolderView(IShellBrowser* browser,
                                         HWND frame,
                                         HWND tab,
                                         PCIDLIST_ABSOLUTE folder) {
    ComPtr<IShellView> view;
    if (!frame || !browser || FAILED(browser->QueryActiveShellView(&view)) ||
        !SameFolder(view.Get(), folder) ||
        !etr::CanHostFrame(frame) ||
        FindWindowExW(frame, nullptr, L"ShellTabWindowClass", nullptr) != tab)
        return nullptr;
    return view;
}

// ShellWindows can publish a reused frame after newer frames. On the
// first miss, let one queued request run while registration finishes.
// No second launch, no new lease, and no extension of the overall deadline.
static bool YieldUnregistered(std::unique_ptr<MergeRequest>& request) {
    std::lock_guard lock(g_queueMutex);
    const auto now = GetTickCount64();
    // A slow ShellWindows lookup may already have spent most of the
    // original budget. Do not queue another full merge ahead of it then.
    if (!request || !request->resumed || request->yielded || g_stop ||
        g_redirectQueue.empty() || g_redirectQueue.size() >= 16 ||
        now >= request->deadline || request->deadline - now < 5000) return false;
    try {
        g_redirectQueue.insert(g_redirectQueue.begin() + 1, request.get());
    } catch (...) {
        return false;
    }
    request->yielded = true;
    request.release();
    return true;
}

// Only resumed frames can contain a previous navigation. Subscribe before
// sampling, and keep watching through target activation (which can pump COM).
class ResumedSource {
    HWND tab_ = nullptr;
    ComPtr<IWebBrowser2> browser_;
    etr::NavigationSubscription events_;
    unsigned accepted_ = 0;

    unsigned Revision() const {
        const auto& state = events_.State();
        return state ? state->revision.load() : 0;
    }
    bool Idle() const {
        VARIANT_BOOL busy = VARIANT_FALSE;
        if (browser_ && SUCCEEDED(browser_->get_Busy(&busy)) && busy)
            return false;
        const auto& state = events_.State();
        return !state || (!state->pending && !state->quit && !state->failed);
    }

   public:
    std::optional<etr::FolderLocation> Wait(etr::ShellTabCatalog& catalog,
                                             HWND source, ULONG_PTR token,
                                             ULONGLONG deadline,
                                             ULONGLONG overall = 0,
                                             std::unique_ptr<MergeRequest>* owner = nullptr) {
        tab_ = FindWindowExW(source, nullptr, L"ShellTabWindowClass", nullptr);
        if (!tab_ || etr::TabCount(source) != 1) return std::nullopt;
        bool bound = false;
        // If a valid first sample arrives just before the lookup cutoff,
        // finish only that sample's quiet interval within the original budget.
        auto settleBy = overall ? std::min(overall, deadline + 600) : deadline;
        const auto registrationLimit = overall > 2000 && overall - 2000 > deadline
            ? std::min(overall - 2000, deadline + 1000) : deadline;

        // Completion may have preceded Advise. Without an event require
        // repeated identical, idle samples across a bounded quiet interval.
        std::optional<etr::FolderLocation> previous;
        ULONGLONG since = 0;
        unsigned last = Revision();
        while (!g_stop && GetTickCount64() < (previous ? settleBy : deadline) &&
               g_presentations.Owns(source, token) &&
               g_presentations.RequestedDisplay(source, token)) {
            if (!bound) {
                bound = catalog.BindSource(source, tab_, browser_);
                if (!bound) {
                    if (owner && YieldUnregistered(*owner)) return std::nullopt;
                    // A miss is different from a pending navigation. Allow only
                    // registration to borrow time, still reserving two seconds
                    // for a stable view and routing. Never renew the lease.
                    if (deadline < registrationLimit) {
                        deadline = registrationLimit;
                        settleBy = std::min(overall, deadline + 600);
                    }
                }
                if (bound && browser_) (void)events_.Open(browser_.Get());
            }
            auto loc = bound ? catalog.ReadFrameDestination(source) : std::nullopt;
            if (loc && loc->tab != tab_) return std::nullopt;
            const auto& state = events_.State();
            if (state && (state->quit || state->failed)) return std::nullopt;
            if (!loc || !Idle()) {
                previous.reset();
            } else {
                const unsigned revision = Revision();
                const auto now = GetTickCount64();
                if (!previous || revision != last ||
                    !ILIsEqual(previous->identity.get(), loc->identity.get())) {
                    if (now >= deadline) return std::nullopt;
                    since = now;
                    last = revision;
                } else if (now >= settleBy) {
                    return std::nullopt;
                } else if (now - since >= (state && state->completed ? 80u : 400u)) {
                    accepted_ = revision;
                    return loc;
                }
                previous = std::move(loc);
            }
            const auto now = GetTickCount64();
            const auto cutoff = previous ? settleBy : deadline;
            if (now >= cutoff || !CooperativeWait(static_cast<DWORD>(
                    std::min<ULONGLONG>(80, cutoff - now)))) break;
        }
        return std::nullopt;
    }

    bool Matches(HWND source, PCIDLIST_ABSOLUTE folder,
                 etr::ShellTabCatalog& catalog) const {
        if (!tab_) return true;
        const auto current = catalog.ReadFrameDestination(source);
        return current && current->tab == tab_ &&
               ILIsEqual(current->identity.get(), folder) && Idle() &&
               Revision() == accepted_ && etr::TabCount(source) == 1 &&
               FindWindowExW(source, nullptr, L"ShellTabWindowClass", nullptr) == tab_;
    }
};

static void CompleteMerge(HWND source,
                          ULONG_PTR token,
                          HWND tab,
                          IShellBrowser* browser,
                          PCIDLIST_ABSOLUTE folder,
                          const etr::SelectionSnapshot& selection,
                          ULONGLONG deadline,
                          const ResumedSource* resumed = nullptr,
                          etr::ShellTabCatalog* catalog = nullptr) {
    if (g_stop || !g_presentations.Owns(source, token) || !browser ||
        !ActivateShellTab(tab))
        return;
    const HWND frame = GetAncestor(tab, GA_ROOT);
    // Activation can reenter Explorer. Check the current tab and PIDL before
    // discarding the only other window that might have the requested folder.
    auto view = ActiveFolderView(browser, frame, tab, folder);
    if (!view || (resumed && (!catalog || !resumed->Matches(source, folder, *catalog))) ||
        g_stop || !g_presentations.Retire(source, token))
        return;

    // Retire releases the presentation lease. Focus and selection failures
    // after this point must never cause the source window to reappear.
    LASTINPUTINFO initialInput{sizeof(initialInput), 0};
    const bool canRetry = GetLastInputInfo(&initialInput);
    const HWND initialForeground = GetForegroundWindow();
    const ULONGLONG retryUntil = std::min(deadline, GetTickCount64() + 400);
    bool focused = false;
    bool restored = selection.children.empty();
    for (;;) {
        if (g_stop)
            return;
        const bool foreground = g_settings.focusWindow && GetForegroundWindow() == frame;
        if (foreground && !focused)
            focused = SUCCEEDED(view->UIActivate(SVUIA_ACTIVATE_FOCUS));
        if (!restored)
            restored = ApplySelection(view.Get(), folder, selection);
        if (restored && (focused || !foreground))
            return;

        const ULONGLONG now = GetTickCount64();
        if (!canRetry || now >= retryUntil ||
            !CooperativeWait(static_cast<DWORD>(
                std::min<ULONGLONG>(50, retryUntil - now))))
            break;
        LASTINPUTINFO input{sizeof(input), 0};
        const HWND currentForeground = GetForegroundWindow();
        if (!GetLastInputInfo(&input) || input.dwTime != initialInput.dwTime ||
            (currentForeground != frame &&
             currentForeground != initialForeground))
            return;
        auto current = ActiveFolderView(browser, frame, tab, folder);
        if (!current)
            return;
        if (current.Get() != view.Get()) {
            focused = false;
            restored = selection.children.empty();
        }
        view = std::move(current);
    }
    Wh_Log(L"Merged Explorer tab presentation incomplete: focus=%d selection=%d",
           focused, restored);
}

// Called only by RouterWorker, whose STA owns every COM reference below.
// No nested CoInitializeEx/CoUninitialize and no thread-entry-point disguise.
static void ExecuteMergeRequest(MergeRequest* parameter) {
    std::unique_ptr<MergeRequest> info(parameter);
    const HWND source = info->stagingFrame;
    const ULONG_PTR token = info->lease;
    if (!g_presentations.Owns(source, token))
        return;
    struct RecoverPresentation {
        HWND source;
        ULONG_PTR token;
        bool parked = false;
        ~RecoverPresentation() {
            if (!parked && g_presentations.Owns(source, token))
                (void)g_presentations.Reveal(source, token);
        }
    } recovery{source, token};
    if (g_stop || !g_settings.mergeWindows)
        return;
    const ULONGLONG deadline =
        info->deadline ? info->deadline : GetTickCount64() + 8000;
    auto waitWithinDeadline = [&](DWORD delay) {
        const ULONGLONG now = GetTickCount64();
        return now < deadline && g_presentations.Owns(source, token) &&
               CooperativeWait(static_cast<DWORD>(
                   std::min<ULONGLONG>(delay, deadline - now)));
    };
    etr::ShellTabCatalog catalog;
    std::optional<etr::FolderLocation> destination;
    const ULONGLONG sourceDeadline =
        std::min(deadline, GetTickCount64() + 5000);
    const ULONGLONG spareDeadline = GetTickCount64() + 600;
    ResumedSource resumed;
    DWORD sourceDelay = 50;
    while (!g_stop && GetTickCount64() < sourceDeadline &&
           g_presentations.Owns(source, token)) {
        if (!g_presentations.RequestedDisplay(source, token)) {
            const auto now = GetTickCount64();
            if (now >= spareDeadline) {
                // A hidden explicit open may stay hidden past ticket expiry.
                // Resolve it now, while the target is known, and leave that
                // frame native. Its ticket cannot affect another open.
                auto hidden = catalog.ReadFrameDestination(source);
                if (!g_presentations.Owns(source, token)) return;
                if (hidden && ConsumeExplicitWindow(hidden->identity.get())) return;
                if (g_presentations.RequestedDisplay(source, token)) continue;
                if (!g_spare && !info->resumed && !g_stop &&
                    g_presentations.Park(source, token)) {
                    recovery.parked = true;
                    g_spare = std::move(info);
                    return;
                }
                // Other spares use the original first-show fallback.
                // Restore a preloaded frame promptly, but remember its first
                // real show. A command racing the timeout stays in this route.
                if (!IsWindowVisible(source) && g_presentations.Owns(source, token) &&
                    SetPropW(source, etr::kAwaitShowProperty, reinterpret_cast<HANDLE>(token))) {
                    if (!g_presentations.Owns(source, token) ||
                        g_presentations.RequestedDisplay(source, token)) {
                        if (GetPropW(source, etr::kAwaitShowProperty) == reinterpret_cast<HANDLE>(token))
                            RemovePropW(source, etr::kAwaitShowProperty);
                        continue;
                    }
                }
                return;
            }
            if (!waitWithinDeadline(static_cast<DWORD>(
                    (std::min)(spareDeadline - now, ULONGLONG{100})))) return;
            continue;
        }
        if (info->resumed) {
            destination = resumed.Wait(catalog, source, token, sourceDeadline, deadline, &info);
            if (!info) recovery.parked = true;
            if (!destination) return;
            break;
        }
        destination = catalog.ReadFrameDestination(source);
        if (destination) break;
        const auto now = GetTickCount64();
        if (now >= sourceDeadline ||
            !waitWithinDeadline(static_cast<DWORD>((std::min)(
                sourceDeadline - now, static_cast<ULONGLONG>(sourceDelay))))) return;
        sourceDelay = std::min<DWORD>(500, sourceDelay * 2);
    }
    const auto opts = WorkerOptions();
    auto eligible = [&](const auto& loc) {
        return loc && etr::ClassifyShellDestination(loc->address) ==
                          etr::DestinationKind::Folder &&
               !ConsumeExplicitWindow(loc->identity.get()) &&
               RouteAllowed(*opts, loc->address);
    };
    if (!eligible(destination)) {
        Wh_Log(L"Keeping source: unavailable, explicit or filtered");
        return;
    }
    etr::OwnedPidl folder = std::move(destination->identity);
    if (!waitWithinDeadline(10)) return;
    auto selection = CaptureSelection(catalog, source, folder.get());
    if (!selection) {
        auto fresh = catalog.ReadFrameDestination(source);
        if (!eligible(fresh) || !g_presentations.Owns(source, token)) return;
        if (info->resumed && !ILIsEqual(fresh->identity.get(), folder.get())) return;
        folder = std::move(fresh->identity);
        selection = CaptureSelection(catalog, source, folder.get());
        if (!selection) return;
    }
    auto activeRequest = [&] {
        return !g_stop && GetTickCount64() < deadline &&
               g_presentations.Owns(source, token) &&
               g_presentations.RequestedDisplay(source, token) &&
               !g_presentations.SeparateRequested(source, token, info->skipReuse);
    };
    auto finish = [&](HWND tab, IShellBrowser* shell) {
        if (!activeRequest()) return;
        // Explorer can populate a "Show in folder" selection after navigation.
        auto late = CaptureSelection(catalog, source, folder.get());
        if (!late) {
            auto current = catalog.ReadFrameDestination(source);
            if (!current || !ILIsEqual(current->identity.get(), folder.get())) return;
        } else if (!late->children.empty()) {
            selection = std::move(late);
        }
        if (activeRequest())
            CompleteMerge(source, token, tab, shell, folder.get(), *selection, deadline,
                          info->resumed ? &resumed : nullptr, &catalog);
    };
    auto choose = [&](int limit) {
        return catalog.ChooseRoutingHost(source, info->destinationHint, opts.get(),
                                         info->monitor, limit);
    };
    if (!activeRequest()) return;
    HWND primary = nullptr;
    if (g_settings.reuseTabs && !info->skipReuse) {
        if (!opts->deduplicateAcrossWindows) {
            primary = choose(0);
            if (!primary) return;
        }
        if (auto match = catalog.FindFolder(folder.get(), source, primary)) {
            finish(match->tab, match->browser.Get());
            return;
        }
    }
    if (!primary) primary = choose(0);
    if (!primary || !activeRequest()) return;

    if (opts->reuseHomeTab && etr::TabCount(primary) == 1) {
        LASTINPUTINFO beforeInput{sizeof(LASTINPUTINFO), 0};
        const bool knownInput = GetLastInputInfo(&beforeInput);
        auto home = catalog.ReadFrameDestination(primary);
        if (knownInput && home && etr::IsHome(home->address)) {
            auto idle = CaptureSelection(catalog, primary, home->identity.get());
            ComPtr<IShellBrowser> shell;
            auto browser = BrowserForTab(catalog, home->tab, &shell);
            if (idle && idle->children.empty() && browser && shell) {
                etr::NavigationSubscription events;
                (void)events.Open(browser.Get());
                LASTINPUTINFO input{sizeof(LASTINPUTINFO), 0};
                if (!ActiveFolderView(shell.Get(), primary, home->tab, home->identity.get()) ||
                    !GetLastInputInfo(&input) || input.dwTime != beforeInput.dwTime ||
                    etr::TabCount(primary) != 1 || !etr::CanHostFrame(primary, source) ||
                    !activeRequest() || !resumed.Matches(source, folder.get(), catalog)) return;
                if (SUCCEEDED(NavigateToPidl(shell.Get(), browser.Get(), folder.get()))) {
                    auto view = WaitForNavigation(shell.Get(), folder.get(), events,
                        std::min(deadline, GetTickCount64() + 4000));
                    events.Close();
                    if (view) finish(home->tab, shell.Get());
                    else Wh_Log(L"Home navigation timed out; retaining source");
                }
                // Never start a second navigation while one may still be pending.
                return;
            }
        }
    }
    {
        const int limit = opts->maxTabsPerWindow;
        if (!etr::CanHostFrame(primary, source) ||
            (limit && etr::TabCount(primary) >= limit)) {
            primary = choose(limit);
            if (!primary) return;
            if (!opts->deduplicateAcrossWindows && g_settings.reuseTabs && !info->skipReuse) {
                if (auto match = catalog.FindFolder(folder.get(), source, primary)) {
                    finish(match->tab, match->browser.Get());
                    return;
                }
            }
        }
        if (!activeRequest() || (limit && etr::TabCount(primary) >= limit)) return;
        std::vector<HWND> before;
        for (HWND tab = nullptr;
             (tab = FindWindowExW(primary, tab, L"ShellTabWindowClass",
                                  nullptr));)
            before.push_back(tab);
        HWND active =
            FindWindowExW(primary, nullptr, L"ShellTabWindowClass", nullptr);
        if (!active || !resumed.Matches(source, folder.get(), catalog) ||
            !activeRequest() || !etr::CanHostFrame(primary, source)) return;
        const ULONGLONG creationDeadline =
            std::min(deadline, GetTickCount64() + 3000);
        DWORD process = 0;
        const DWORD thread = GetWindowThreadProcessId(primary, &process);
        HWND created = nullptr;
        bool direct = false;
        std::shared_ptr<RoutedTab> delayed;
        if (process == GetCurrentProcessId() && thread && g_routeTabCommand &&
            FrameCommand_Original && AddTabAtIndex_Original) {
            static ULONG_PTR sequence = 0;  // Only the routing STA increments it.
            auto request = std::make_shared<RoutedTab>();
            request->id = ++sequence;
            request->frame = primary;
            request->active = active;
            request->thread = thread;
            request->deadline = creationDeadline;
            request->target.reset(ILCloneFull(folder.get()));
            request->before.swap(before);
            if (!request->target) return;
            {
                std::lock_guard lock(g_directMutex);
                if (g_stop || g_waitingTab) return;
                g_waitingTab = request;
            }
            if (PostMessageW(primary, WM_COMMAND, g_routeTabCommand, request->id)) {
                while (!request->done.load(std::memory_order_acquire) &&
                       GetTickCount64() < creationDeadline && activeRequest() &&
                       etr::CanHostFrame(primary, source) && waitWithinDeadline(25)) {}
            }
            {
                std::lock_guard lock(g_directMutex);
                if (g_waitingTab == request) g_waitingTab.reset();
            }
            if (!AcceptTabDispatch(*request, before, created, direct)) return;
            if (!created && !direct) delayed = std::move(request);
        } else if (!PostMessageW(active, WM_COMMAND, kNewTabCommand, 0)) {
            return;
        }
        ComPtr<IWebBrowser2> browser;
        ComPtr<IShellBrowser> shell;

        ULONGLONG nextBrowserProbe = 0;
        DWORD browserProbeDelay = 100;
        while (!g_stop && GetTickCount64() < creationDeadline &&
               etr::CanHostFrame(primary, source)) {
            if (!before.empty()) {
                // The native command may have returned before creating a tab.
                // Never guess between two new children or reuse a replaced tab.
                HWND candidate = nullptr;
                for (HWND tab = nullptr; (tab = FindWindowExW(
                         primary, tab, L"ShellTabWindowClass", nullptr));) {
                    if (std::find(before.begin(), before.end(), tab) != before.end()) continue;
                    if (candidate || (created && created != tab)) return;
                    candidate = tab;
                }
                if (created && !candidate) return;
                if (candidate && etr::TabCount(primary) !=
                                     static_cast<int>(before.size() + 1)) return;
                created = candidate;
            }
            if (created && GetTickCount64() >= nextBrowserProbe) {
                browser = BrowserForTab(catalog, created, &shell);
                if (browser && shell)
                    break;
                nextBrowserProbe = GetTickCount64() + browserProbeDelay;
                browserProbeDelay = std::min<DWORD>(500, browserProbeDelay * 2);
            }
            if (!waitWithinDeadline(50))
                return;
        }
        if (!browser || !shell || GetAncestor(created, GA_ROOT) != primary ||
            !etr::CanHostFrame(primary, source))
            return;
        etr::NavigationSubscription events;
        // Some Explorer builds expose no events. Missing events remain safe:
        // at most seven scheduled direct-view checks, without reenumeration.
        (void)events.Open(browser.Get());
        if (!activeRequest() || !resumed.Matches(source, folder.get(), catalog) ||
            (!before.empty() && !direct &&
             !IsOnlyNewTab(primary, created, before, delayed.get())) ||
            (!direct && FAILED(NavigateToPidl(shell.Get(), browser.Get(), folder.get())))) {
            Wh_Log(L"Navigation cancelled or rejected");
            return;
        }
        auto view =
            WaitForNavigation(shell.Get(), folder.get(), events,
                              std::min(deadline, GetTickCount64() + 4000));
        events.Close();
        if (!view || !g_presentations.Owns(source, token)) {
            Wh_Log(L"Navigation not confirmed; no duplicate retry");
            return;
        }

        finish(created, shell.Get());
    }
}

// Hook: CreateWindowExW

namespace etr {
enum class CreatedWindowRole { Other, ExplorerFrame, ExplorerTab };

inline CreatedWindowRole DescribeWindowClass(LPCWSTR name) noexcept {
    if (!name || IS_INTRESOURCE(name))
        return CreatedWindowRole::Other;
    const std::wstring_view value{name};
    if (value == L"CabinetWClass")
        return CreatedWindowRole::ExplorerFrame;
    if (value == L"ShellTabWindowClass")
        return CreatedWindowRole::ExplorerTab;
    return CreatedWindowRole::Other;
}

class ConstructionVisibilityScope {
   public:
    struct DeferredShows final {
        HWND window{};
        DWORD threadId{}, processId{};
        ULONG_PTR token{};
        std::vector<int> commands;

        [[nodiscard]] HANDLE Token() const noexcept {
            return reinterpret_cast<HANDLE>(token);
        }
        [[nodiscard]] bool Owns() const noexcept {
            DWORD process{};
            const DWORD thread = ::GetWindowThreadProcessId(window, &process);
            return thread != 0 && thread == threadId && process == processId &&
                   ::GetPropW(
                       window,
                       WindowPresentationStore::ConstructionPropertyName) ==
                       Token();
        }
        void Release() const noexcept {
            if (Owns())
                (void)::RemovePropW(
                    window, WindowPresentationStore::ConstructionPropertyName);
        }
        void Replay(decltype(&ShowWindow) show) {
            for (int command : commands) {
                if (!Owns())
                    break;
                (void)show(window, command);
            }
            commands.clear();
            Release();
        }
    };

   private:
    inline static thread_local ConstructionVisibilityScope* current_ = nullptr;
    inline static thread_local unsigned pending_ = 0;
    inline static std::atomic<ULONG_PTR> nextToken_{1};
    ConstructionVisibilityScope* previous_;
    bool active_;
    bool earlyLayer_;
    HWND frame_ = nullptr;
    DeferredFrameActivation activation_;
    std::unordered_map<HWND, DeferredShows> deferred_;

    static LRESULT CALLBACK GuardFrameActivation(int code,
                                                 WPARAM wParam,
                                                 LPARAM lParam) {
        const HWND window = reinterpret_cast<HWND>(wParam);
        if (!window)
            return CallNextHookEx(nullptr, code, wParam, lParam);
        if (code == HCBT_ACTIVATE && !g_stop.load() &&
            g_presentations.DeferForeground(window))
            return 1;
        if (code == HCBT_CREATEWND && current_) {
            // At the frame's own CBT notification Windows may not have
            // initialized layering yet. Retry as its children are built.
            for (auto* scope = current_; scope; scope = scope->previous_) {
                HWND frame = scope->frame_;
                if (!scope->active_ || !scope->earlyLayer_ || !frame || frame == window)
                    continue;
                constexpr LONG_PTR mask = WS_EX_TOOLWINDOW | WS_EX_LAYERED;
                if ((GetWindowLongPtrW(frame, GWL_EXSTYLE) & mask) != mask ||
                    GetWindowThreadProcessId(frame, nullptr) != GetCurrentThreadId())
                    continue;
                scope->earlyLayer_ = false;
                if (!SetLayeredWindowAttributes(frame, 0, 0, LWA_ALPHA))
                    scope->earlyLayer_ = true;
                break;
            }
        }
        if (code == HCBT_CREATEWND && current_ && current_->active_ &&
            !current_->frame_) {
            const auto* creation = reinterpret_cast<const CBT_CREATEWNDW*>(lParam);
            if (creation && creation->lpcs &&
                (DescribeWindowClass(creation->lpcs->lpszClass) ==
                     CreatedWindowRole::ExplorerFrame ||
                 WindowPresentationStore::IsExplorerFrame(window))) {
                current_->frame_ = window;
            }
        } else if (code == HCBT_ACTIVATE || code == HCBT_DESTROYWND) {
            for (auto* scope = current_; scope; scope = scope->previous_) {
                if (scope->frame_ != window)
                    continue;
                if (code == HCBT_DESTROYWND) {
                    scope->frame_ = nullptr;
                    scope->activation_.foreground.reset();
                } else if (scope->active_) {
                    if (!scope->activation_.foreground)
                        scope->activation_.foreground =
                            DeferredForeground::Capture();
                    return 1;
                }
                break;
            }
        }
        return CallNextHookEx(nullptr, code, wParam, lParam);
    }

   public:
    explicit ConstructionVisibilityScope(bool active, bool earlyLayer = false) noexcept
        : previous_(current_), active_(active), earlyLayer_(earlyLayer) {
        current_ = this;
        if (active_) {
            // Explorer can activate its new frame inside CreateWindowExW,
            // before we can defer showing it or mark it as staged.
            ++pending_;
            activation_.hook = SetWindowsHookExW(
                WH_CBT, GuardFrameActivation, nullptr, GetCurrentThreadId());
        }
    }
    ~ConstructionVisibilityScope() {
        if (active_)
            --pending_;
        if (activation_.hook)
            UnhookWindowsHookEx(activation_.hook);
        current_ = previous_;
    }
    static bool Pending() noexcept { return pending_ != 0; }
    [[nodiscard]] DeferredFrameActivation* ActivationFor(HWND window) noexcept {
        return frame_ == window ? &activation_ : nullptr;
    }
    static bool DeferShow(HWND window, int command) {
        auto* scope = current_;
        // A nested explicit/bypassed creation must not inherit suppression.
        if (!scope || !scope->active_)
            return false;
        auto existing = scope->deferred_.find(window);
        if (existing != scope->deferred_.end()) {
            if (existing->second.Owns()) {
                try {
                    existing->second.commands.push_back(command);
                    return true;
                } catch (...) {
                    return false;
                }
            }
            scope->deferred_.erase(existing);
        }
        if (::GetPropW(window,
                       WindowPresentationStore::ConstructionPropertyName))
            return false;
        DeferredShows record;
        record.window = window;
        record.threadId = ::GetWindowThreadProcessId(window, &record.processId);
        if (!record.threadId)
            return false;
        ULONG_PTR value = nextToken_.load(std::memory_order_relaxed);
        while (value != (std::numeric_limits<ULONG_PTR>::max)()) {
            if (nextToken_.compare_exchange_weak(value, value + 1,
                                                 std::memory_order_relaxed))
                break;
        }
        if (value == (std::numeric_limits<ULONG_PTR>::max)())
            return false;
        record.token = value;
        try {
            record.commands.push_back(command);
            auto [found, inserted] =
                scope->deferred_.emplace(window, std::move(record));
            if (!inserted)
                return false;
            if (!::SetPropW(window,
                            WindowPresentationStore::ConstructionPropertyName,
                            found->second.Token()) ||
                !found->second.Owns()) {
                found->second.Release();
                scope->deferred_.erase(found);
                return false;
            }
            return true;
        } catch (...) {
            return false;
        }
    }
    [[nodiscard]] DeferredShows* PendingFor(HWND window) {
        const auto found = deferred_.find(window);
        return found == deferred_.end() ? nullptr : &found->second;
    }
    void ReplayRemaining(decltype(&ShowWindow) show, HWND result) {
        if (active_) {
            active_ = false;
            --pending_;
        }
        // Calls concerning other windows during construction are delayed only
        // until its return, then replayed rather than discarded.
        for (auto& item : deferred_)
            item.second.Replay(show);
        deferred_.clear();
        if (result && frame_ == result && activation_.foreground) {
            activation_.foreground->Replay(result);
            activation_.foreground.reset();
        }
    }
    ConstructionVisibilityScope(const ConstructionVisibilityScope&) = delete;
    ConstructionVisibilityScope& operator=(const ConstructionVisibilityScope&) =
        delete;
};
}  // namespace etr

static decltype(&CreateWindowExW) g_nextWindowBuild = nullptr;
static decltype(&ShowWindow) g_nextVisibilityChange = nullptr;
static BOOL WINAPI RouteWindowVisibility(HWND window, int request);

static HWND WINAPI RouteWindowCreation(DWORD extendedStyle,
                                       LPCWSTR classIdentifier,
                                       LPCWSTR caption,
                                       DWORD style,
                                       int left,
                                       int top,
                                       int width,
                                       int height,
                                       HWND owner,
                                       HMENU menu,
                                       HINSTANCE module,
                                       LPVOID context) {
    const auto role = etr::DescribeWindowClass(classIdentifier);
    const bool explicitFrame =
        role == etr::CreatedWindowRole::ExplorerFrame && g_explicitWindowCall;
    const bool permitRouting = g_settings.mergeWindows &&
                               role == etr::CreatedWindowRole::ExplorerFrame &&
                               !g_stop.load() && !explicitFrame &&
                               (!g_settings.shiftOpensNewWindow ||
                                (GetAsyncKeyState(VK_SHIFT) & 0x8000) == 0);
    HWND destinationHint = permitRouting ? FastPrimary(nullptr) : nullptr;
    const bool skipReuse = destinationHint && g_settings.ctrlBypassDeduplicate &&
                           (GetAsyncKeyState(VK_CONTROL) & 0x8000);
    HMONITOR monitor = nullptr;
    if (destinationHint && Options()->preferSameMonitor)
        monitor = MonitorFromWindow(GetForegroundWindow(), MONITOR_DEFAULTTONULL);
    etr::InitialFrame initial;
    if (destinationHint) initial.Prepare(style, extendedStyle, left, top);
    etr::ConstructionVisibilityScope constructing(
        destinationHint != nullptr, destinationHint && !(initial.originalBits & WS_EX_LAYERED));
    HWND result =
        g_nextWindowBuild(extendedStyle, classIdentifier, caption, style, left,
                          top, width, height, owner, menu, module, context);
    const DWORD nativeError = GetLastError();
    if (result) {
        if (explicitFrame)
            g_explicitWindowCreated = true;
        if (role == etr::CreatedWindowRole::ExplorerTab && !g_stop.load())
            ScheduleNewTab(result);
        if (destinationHint) {
            auto* deferred = constructing.PendingFor(result);
            std::vector<int> noShows;
            auto lease =
                !g_stop.load() && (!deferred || deferred->Owns())
                    ? g_presentations.Stage(
                          result, deferred ? &deferred->commands : &noShows,
                          deferred ? deferred->Token() : nullptr,
                          constructing.ActivationFor(result), &initial)
                    : std::nullopt;
            if (lease) {
                if (deferred)
                    deferred->Release();
                // Disable scope capture before any native replay, including
                // synchronous ShowWindow calls from a native window callback.
                constructing.ReplayRemaining(g_nextVisibilityChange, result);
                auto* request = new (std::nothrow)
                    MergeRequest{result, destinationHint, 0, *lease, monitor, skipReuse};
                if (request)
                    QueueRedirect(request);
                else
                    (void)g_presentations.Reveal(result, *lease);
            } else if (!initial.handled && (!deferred || deferred->Owns()) &&
                       GetWindowThreadProcessId(result, nullptr) == GetCurrentThreadId() &&
                       etr::WindowPresentationStore::IsExplorerFrame(result)) {
                // An explicit show/hide already recorded by construction wins.
                if (!deferred && initial.show != SW_HIDE &&
                    !etr::ConstructionVisibilityScope::DeferShow(result, initial.show)) {
                    Wh_Log(L"Unable to defer fallback show");
                    g_nextVisibilityChange(result, initial.show);
                }
                if (!etr::WindowPresentationStore::RestoreCreationStyle(result, initial.originalBits))
                    Wh_Log(L"Failed to restore taskbar style (%lu)", GetLastError());
            }
        }
    }
    // Failure uses the same disabled-scope replay as success. Keep each
    // construction token through replay so a recycled HWND is never targeted.
    constructing.ReplayRemaining(g_nextVisibilityChange, result);
    SetLastError(nativeError);
    return result;
}

// Additional dormant frames use a passive first-show marker without a lease.
// The window property disappears on destruction, including HWND reuse.
static bool ResumeFirstShow(HWND window, int command) {
    if (command == SW_HIDE || !GetPropW(window, etr::kAwaitShowProperty))
        return false;
    DWORD pid = 0;
    if (!GetWindowThreadProcessId(window, &pid) || pid != GetCurrentProcessId() ||
        !RemovePropW(window, etr::kAwaitShowProperty))
        return false;
    // Prelaunch can make the frame visible just before its first ShowWindow.
    // The one-shot property, rather than WS_VISIBLE, identifies a spare.
    if (GetPropW(window, etr::kRedirectingProperty) ||
        !g_settings.mergeWindows || g_explicitWindowCall ||
        (g_settings.shiftOpensNewWindow && (GetAsyncKeyState(VK_SHIFT) & 0x8000))) {
        if (g_explicitWindowCall) g_explicitWindowCreated = true;
        return false;
    }
    HWND target = FastPrimary(window);
    if (!target) return false;
    std::vector<int> commands;
    try {
        commands.push_back(command);
    } catch (...) {
        return false;
    }
    auto lease = g_presentations.Stage(window, &commands);
    if (!lease) return commands.empty();  // Stage may have replayed the command.
    HMONITOR monitor = Options()->preferSameMonitor
        ? MonitorFromWindow(GetForegroundWindow(), MONITOR_DEFAULTTONULL) : nullptr;
    const bool skipReuse = g_settings.ctrlBypassDeduplicate &&
                           (GetAsyncKeyState(VK_CONTROL) & 0x8000);
    auto request = new (std::nothrow)
        MergeRequest{window, target, 0, *lease, monitor, skipReuse, true};
    if (request)
        QueueRedirect(request);
    else
        (void)g_presentations.Reveal(window, *lease);
    return true;
}

static BOOL WINAPI RouteWindowVisibility(HWND window, int request) {
    if (!g_stop.load() &&
        etr::WindowPresentationStore::IsExplorerFrame(window) &&
        (g_presentations.DeferShow(window, request,
             g_explicitWindowCall || (g_settings.shiftOpensNewWindow &&
                                      (GetAsyncKeyState(VK_SHIFT) & 0x8000)),
             g_settings.ctrlBypassDeduplicate && (GetAsyncKeyState(VK_CONTROL) & 0x8000)) ||
         etr::ConstructionVisibilityScope::DeferShow(window, request) ||
         ResumeFirstShow(window, request))) {
        if (request != SW_HIDE && g_explicitWindowCall) g_explicitWindowCreated = true;
        if (request != SW_HIDE && !g_stop && g_wakeEvent) SetEvent(g_wakeEvent);
        return TRUE;
    }
    return g_nextVisibilityChange(window, request);
}

// Mod lifecycle

using FindWindowSW_t = HRESULT(STDMETHODCALLTYPE*)(void*,
                                                   VARIANT*,
                                                   VARIANT*,
                                                   int,
                                                   LONG*,
                                                   int,
                                                   IDispatch**);
static FindWindowSW_t FindWindowSW_Original;
static HRESULT STDMETHODCALLTYPE FindWindowSW_Hook(void* self,
                                                   VARIANT* loc,
                                                   VARIANT* root,
                                                   int cls,
                                                   LONG* frame,
                                                   int options,
                                                   IDispatch** out) {
    HRESULT hr =
        FindWindowSW_Original(self, loc, root, cls, frame, options, out);
    Wh_Log(L"FindWindowSW cls=%d options=%d vt=%d hr=%08lx out=%d", cls,
           options, loc ? loc->vt : 0, hr, out && *out ? 1 : 0);
    if (g_settings.activateShellLookups && SUCCEEDED(hr) && hr != S_FALSE &&
        out && *out && cls != SWC_DESKTOP && (options & SWFO_NEEDDISPATCH) &&
        !(g_settings.shiftOpensNewWindow && (GetAsyncKeyState(VK_SHIFT) & 0x8000)) &&
        !(g_settings.ctrlBypassDeduplicate && (GetAsyncKeyState(VK_CONTROL) & 0x8000))) {
        auto browser = etr::AcquireShellBrowser(*out);
        HWND tab = nullptr;
        if (browser && SUCCEEDED(browser->GetWindow(&tab)) && tab) {
            // Return from the ShellWindows RPC before issuing frame commands;
            // the UI command can itself need a Shell/WinRT apartment callback.
            QueueFocus(tab);
            Wh_Log(L"Queued activation for tab=%p", tab);
        }
    }
    return hr;
}

static bool InstallExplorerFrameHooks(bool shellService) {
    if (!shellService) {
        HMODULE shell = LoadLibraryExW(L"shell32.dll", nullptr,
                                       LOAD_LIBRARY_SEARCH_SYSTEM32);
        WindhawkUtils::SYMBOL_HOOK shell32DllHooks[] = {
            {{L"private: long __cdecl CDefView::_InvokeContextMenu(struct "
              L"IContextMenu *,struct _CMINVOKECOMMANDINFOEX *)"},
             &InvokeFolderMenu_Original,
             InvokeFolderMenu_Hook,
             true},
        };
        if (!shell || !WindhawkUtils::HookSymbols(shell, shell32DllHooks,
                                                  std::size(shell32DllHooks)))
            return false;
        if (!InvokeFolderMenu_Original)
            Wh_Log(
                L"Folder-menu activation unavailable: exact menu symbol "
                L"not found");
    }

    HMODULE module = LoadLibraryExW(L"ExplorerFrame.dll", nullptr,
                                    LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        return false;
    }
    // ExplorerFrame.dll
    WindhawkUtils::SYMBOL_HOOK shellHooks[] = {
        {{L"public: virtual long __cdecl CSDWindows::FindWindowSW(struct "
          L"tagVARIANT *,struct tagVARIANT *,int,long *,int,struct IDispatch * "
          L"*)"},
         &FindWindowSW_Original,
         FindWindowSW_Hook},
        {{L"public: virtual long __cdecl CExecuteFolder::Initialize(unsigned "
          L"short const *,struct IPropertyBag *)"},
         &FolderInitialize_Original,
         FolderInitialize_Hook},
        {{L"protected: long __cdecl CExecuteFolder::ShowFolder(struct "
          L"_ITEMIDLIST_ABSOLUTE const *,bool)"},
         &FolderShow_Original,
         FolderShow_Hook},
        {{L"public: virtual long __cdecl CExecuteFolder::Execute(void)"},
         &FolderExecute_Original,
         FolderExecute_Hook,
         true},
        {{L"public: virtual long __cdecl CExplorerFrame::AddTabAtIndex(struct "
          L"_ITEMIDLIST_ABSOLUTE const *,enum NewTabEntryPoint,int,struct "
          L"_GUID *)"},
         &AddTabAtIndex_Original,
         AddTabAtIndex_Hook,
         true},
        {{L"private: void __cdecl CExplorerFrame::_OnCommand(unsigned "
          L"__int64,__int64)"},
         &FrameCommand_Original,
         FrameCommand_Hook,
         true},
        {{L"private: long __cdecl "
          L"CExplorerFrame::TryGetFileExplorerTabsExtensionHelpers("
          L"unsigned int,struct IFileExplorerTabsExtensionHelpers * *)"},
         &FrameTabOrder_Original,
         nullptr,
         true},
        {{L"private: long __cdecl "
          L"CExplorerFrame::GetBrowserTabFromId(struct _GUID,struct "
          L"FEBrowserTab &)const ",
          L"private: long __cdecl "
          L"CExplorerFrame::GetBrowserTabFromId(struct _GUID,struct "
          L"FEBrowserTab &)const",
          L"private: long __cdecl "
          L"CExplorerFrame::GetBrowserTabFromId(struct _GUID,struct "
          L"FEBrowserTab &) const"},
         &FrameBrowserTab_Original,
         nullptr,
         true},
        {{L"public: virtual long __cdecl CCommonExplorerHost::ShowWindow("
          L"struct _ITEMIDLIST_ABSOLUTE const *,enum LAUNCHEXPLORERFLAGS,"
          L"struct tagPOINT,int,struct HWND__ *,struct IUnknown *,"
          L"struct IBrowserThreadHandshake *)"},
         &CommonHostShow_Original,
         HostShow_Hook<CommonHostShow_Original>,
         true},
        {{L"public: virtual long __cdecl ExplorerHostWithPrelaunch::ShowWindow("
          L"struct _ITEMIDLIST_ABSOLUTE const *,enum LAUNCHEXPLORERFLAGS,"
          L"struct tagPOINT,int,struct HWND__ *,struct IUnknown *,"
          L"struct IBrowserThreadHandshake *)"},
         &PrelaunchHostShow_Original,
         HostShow_Hook<PrelaunchHostShow_Original>,
         true},
    };
    const size_t count = shellService ? 1 : std::size(shellHooks);
    if (!WindhawkUtils::HookSymbols(module, shellHooks, count))
        return false;
    if (!shellService && !HaveWindowReceiver())
        Wh_Log(L"Explorer host symbols unavailable, using folder-menu fallback");
    if (!shellService && (!FrameCommand_Original || !FrameTabOrder_Original ||
                          !FrameBrowserTab_Original))
        Wh_Log(
            L"Direct tab activation unavailable: exact frame symbols not "
            L"found");
    if (!shellService && !AddTabAtIndex_Original)
        Wh_Log(
            L"Explicit new-tab activation unavailable: exact AddTabAtIndex "
            L"symbol not found");
    return true;
}

BOOL Wh_ModInit() {
    g_routeTabCommand = RegisterWindowMessageW(L"ExplorerTabRouter.RouteTab.v1");
    g_activateTabCommand =
        RegisterWindowMessageW(L"ExplorerTabRouter.ActivateTab.v1");
    if (!g_activateTabCommand)
        return FALSE;
    LoadSettings();
    wchar_t image[MAX_PATH]{};
    GetModuleFileNameW(nullptr, image, static_cast<DWORD>(std::size(image)));
    const bool shellService =
        _wcsicmp(PathFindFileNameW(image), L"rundll32.exe") == 0;
    if (shellService) {
        if (!etr::IsShellWindowsServiceCommand(GetCommandLineW()))
            return FALSE;
        if (!InstallExplorerFrameHooks(true))
            return FALSE;
        if (!StartRouter()) {
            StopRouter();
            CloseRouter();
            return FALSE;
        }
        return TRUE;
    }
    if (!g_intentProperties.Initialize())
        Wh_Log(
            L"Cross-process intent channel initialization failed; local "
            L"fallback only");
    if (!InstallExplorerFrameHooks(false))
        return FALSE;
    if (!WindhawkUtils::SetFunctionHook(CreateWindowExW, RouteWindowCreation,
                                        &g_nextWindowBuild))
        return FALSE;
    if (!WindhawkUtils::SetFunctionHook(ShowWindow, RouteWindowVisibility,
                                        &g_nextVisibilityChange))
        return FALSE;
    if (!StartRouter()) {
        StopRouter();
        CloseRouter();
        return FALSE;
    }
    return TRUE;
}

void Wh_ModBeforeUninit() {
    StopRouter();
    g_intentProperties.Close();
}
void Wh_ModUninit() {
    CloseRouter();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (!g_stop && g_wakeEvent) SetEvent(g_wakeEvent);
}

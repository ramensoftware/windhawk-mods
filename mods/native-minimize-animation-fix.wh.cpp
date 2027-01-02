// ==WindhawkMod==
// @id              native-minimize-animation-fix
// @name            Native Minimize Animation Fix
// @name:zh-CN      原生最小化动画修复
// @description     Fixes incorrect native minimize animation destinations on the Windows 11 taskbar.
// @description:zh-CN 修复 Windows 11 任务栏的原生最小化动画落点。
// @version         0.2.8
// @author          TimePineapple
// @github          https://github.com/TimePineapple
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -lruntimeobject -lwindowsapp -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Native Minimize Animation Fix / 原生最小化动画修复

After opening about six or seven apps in Windows 11, minimize animations usually head toward the wrong place on the taskbar. This mod directs the animation to the visible window button or combined app button while keeping the native Windows animation.

Windows 11 打开约六七个程序后，窗口的最小化动画通常会飞向任务栏上的错误位置。这个 Mod 将动画导向当前可见的窗口按钮或应用组按钮，并保留 Windows 原生动画。

## Before and after / 修复前后

### Before / 修复前

![Before the fix / 修复前](https://raw.githubusercontent.com/TimePineapple/Native_Minimize_Animation_Fix/main/assets/before.preview.gif)

*Different windows minimize toward the same spot on the taskbar. / 不同窗口都飞向任务栏上的同一位置。*

### After / 修复后

![After the fix / 修复后](https://raw.githubusercontent.com/TimePineapple/Native_Minimize_Animation_Fix/main/assets/after.preview.gif)

*Each window minimizes toward its own button. / 每个窗口最小化都飞向自己的按钮。*

## English

### How it works

The mod looks for the visible button that matches the window handle (HWND). For combined buttons, it matches the native task group's AppID to the visible group button. It measures the current button and corrects the horizontal destination when the original rectangle is one pixel wide, centered outside the button, or wider than the button and encompasses it. Windows keeps its original coordinates when a unique visible button cannot be identified.

The mod changes only the destination rectangle. Windows still controls the timing, easing, scale and opacity of the minimize and restore animations.

### Compatibility

- **Tested only on** Windows 11 25H2 (build 26200.8655, x64) with the default taskbar and 100% scaling on the primary display. Other Windows versions have not been tested.
- **Centered taskbar (0.2.8)** — Verified at 100% scaling with Always combine, Never combine, and the automatic transition in When taskbar is full.
- **Tested setup (0.2.1)** — Never combine, primary display at 100% scaling, with Remove Taskbar Window Suffixes enabled. The mod matches window handles independently of titles.
- **Known limits** — Multiple monitors and higher scaling factors still need testing. A hidden or unavailable button can leave the original destination in place.

### Getting started

The mod detects the taskbar automatically when the layout updates or buttons appear or disappear. If the first minimize after enabling the mod still goes to the wrong spot, move the pointer over the taskbar button of a running app once. No configuration is required.

## 简体中文

### 工作原理

Mod 优先按窗口句柄（HWND）查找可见的独立按钮。按钮合并时，按 Windows 原生任务组的 AppID 匹配可见组按钮。Mod 实时测量按钮位置，在原始目标只有 1 像素宽、中心落在按钮外，或用过宽的矩形包住按钮时修正横向落点。无法唯一确认可见按钮时，沿用 Windows 原始坐标。

Mod 只改写目标矩形。最小化和还原动画的时长、曲线、缩放和透明度仍由 Windows 控制。

### 兼容性

- **测试环境** — 仅在 Windows 11 25H2（Build 26200.8655，x64）上测试过，使用默认任务栏，主屏缩放为 100%。其他 Windows 版本尚未验证。
- **居中任务栏（0.2.8）** — 在 100% 缩放下验证了「始终合并」「从不」以及「任务栏已满时」触发自动合并前后的落点。
- **实测环境（0.2.1）** — 任务栏按钮从不合并，主屏缩放 100%，已启用 Remove Taskbar Window Suffixes。窗口匹配使用 HWND，标题后缀变化不会影响这一匹配步骤。
- **已知限制** — 多屏和更高缩放比例仍待验证。按钮隐藏或暂时无法读取时，动画可能沿用原来的落点。

### 使用方法

任务栏布局更新或按钮出现、消失时，Mod 会自动识别任务栏。如果刚启用后第一次最小化仍飞向错误位置，将鼠标移过一个已打开程序的任务栏按钮即可。无需额外配置。

[Source code and test report / 源码与测试报告](https://github.com/TimePineapple/Native_Minimize_Animation_Fix)
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#define WH_WINRT_WINUI2
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <array>
#include <atomic>
#include <climits>
#include <cmath>
#include <cwchar>
#include <string>
#include <string_view>
#include <unordered_map>

namespace {
using namespace winrt::Windows::UI::Xaml;
using Automation::Peers::FrameworkElementAutomationPeer;
using Media::VisualTreeHelper;
using winrt::Windows::Foundation::Size;
static_assert(sizeof(POINTS) == 4 && sizeof(RECT) == 16);

using Measure = HRESULT(WINAPI*)(IUnknown*, Size, Size*);
using PointerEntered = HRESULT(WINAPI*)(IUnknown*, void*);
Measure originalMeasure;
Measure originalArrange;
PointerEntered originalPointerEntered;
std::atomic<bool> stopping;
enum class ViewState { Waiting, Installing, Registered, Ready, Failed };
std::atomic<ViewState> viewState{ViewState::Waiting};

// Keep a weak frame reference and measure each button on demand.
// 只保留任务栏框架的弱引用，每次请求都重新测量按钮。
// Cache identities only. Each hit re-reads the current geometry.
// 只缓存按钮身份，每次命中都重新读取当前坐标。
struct ButtonIndex {
    winrt::weak_ref<FrameworkElement> frame;
    std::unordered_map<HWND, winrt::weak_ref<FrameworkElement>> buttons;
    unsigned long long epoch = 0;
    unsigned count = 0;
};
std::atomic<unsigned long long> generation{1};

namespace muxc = winrt::Microsoft::UI::Xaml::Controls;
using Prepared = void(WINAPI*)(void*, const muxc::ItemsRepeater&,
                               const muxc::ItemsRepeaterElementPreparedEventArgs&);
using Clearing = void(WINAPI*)(void*, const muxc::ItemsRepeater&,
                               const muxc::ItemsRepeaterElementClearingEventArgs&);
using ItemChanged = void(WINAPI*)(void*, const void*);
Prepared originalPrepared;
Clearing originalClearing;

void CaptureIfMissing(IUnknown* source, bool fromChild) noexcept;
ItemChanged originalItemChanged;

void WINAPI ElementPrepared(void* frame, const muxc::ItemsRepeater& sender,
                            const muxc::ItemsRepeaterElementPreparedEventArgs& args) {
    ++generation;
    originalPrepared(frame, sender, args);
    CaptureIfMissing(static_cast<IUnknown*>(winrt::get_abi(sender)), true);
    ++generation;
}

void WINAPI ElementClearing(void* frame, const muxc::ItemsRepeater& sender,
                            const muxc::ItemsRepeaterElementClearingEventArgs& args) {
    ++generation;
    originalClearing(frame, sender, args);
    CaptureIfMissing(static_cast<IUnknown*>(winrt::get_abi(sender)), true);
    ++generation;
}

void WINAPI TaskItemChanged(void* model, const void* args) {
    ++generation;
    originalItemChanged(model, args);
    ++generation;
}

struct FrameSlot {
    ButtonIndex index;
    DWORD thread = 0;
    winrt::weak_ref<FrameworkElement> frame;
};
std::array<FrameSlot, 8> frames;
SRWLOCK framesLock = SRWLOCK_INIT;

void RememberFrame(IUnknown* source, bool fromChild) noexcept {
    if (stopping || !source) return;
    try {
        FrameworkElement frame{nullptr};
        if (FAILED(source->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                          winrt::put_abi(frame))) || !frame) return;
        for (int depth = 0; frame; ++depth) {
            if (winrt::get_class_name(frame) == L"Taskbar.TaskbarFrame") break;
            if (!fromChild || depth == 24) return;
            frame = VisualTreeHelper::GetParent(frame).try_as<FrameworkElement>();
        }
        if (!frame) return;
        auto weak = winrt::make_weak(frame);
        const DWORD thread = GetCurrentThreadId();
        if (!TryAcquireSRWLockExclusive(&framesLock)) return;
        for (auto& slot : frames) {
            if (!slot.thread || slot.thread == thread) {
                slot.thread = thread;
                std::swap(slot.frame, weak);
                break;
            }
        }
        ReleaseSRWLockExclusive(&framesLock);
    } catch (...) {
        // A frame can disappear during a layout pass.
        // 任务栏框架可能在布局更新时消失。
    }
}

HRESULT WINAPI MeasureFrame(IUnknown* source, Size size, Size* result) {
    ++generation;
    const HRESULT hr = originalMeasure(source, size, result);
    if (SUCCEEDED(hr)) RememberFrame(source, false);
    ++generation;
    return hr;
}

HRESULT WINAPI EnterButton(IUnknown* source, void* args) {
    const HRESULT hr = originalPointerEntered(source, args);
    if (SUCCEEDED(hr)) RememberFrame(source, true);
    return hr;
}

FrameworkElement CurrentFrame(ButtonIndex*& cache) {
    winrt::weak_ref<FrameworkElement> weak;
    const DWORD thread = GetCurrentThreadId();
    if (!TryAcquireSRWLockShared(&framesLock)) return nullptr;
    for (auto& slot : frames) {
        if (slot.thread == thread) {
            weak = slot.frame;
            if (originalPrepared && originalClearing && originalItemChanged) cache = &slot.index;
            break;
        }
    }
    ReleaseSRWLockShared(&framesLock);
    return weak.get();
}

// Use the live repeater or frame on its UI thread before the first pointer event.
// 首次鼠标移入前，用当前 UI 线程上的中继器或任务栏框架完成初始化。
void CaptureIfMissing(IUnknown* source, bool fromChild) noexcept {
    if (stopping || !source) return;
    try {
        ButtonIndex* cache = nullptr;
        auto frame = CurrentFrame(cache);
        if (frame && frame.IsLoaded() && frame.XamlRoot()) return;
        RememberFrame(source, fromChild);
        frame = CurrentFrame(cache);
        if (frame && frame.IsLoaded() && frame.XamlRoot()) {
            Wh_Log(L"MinRect frame ready source=%s thread=%lu",
                   fromChild ? L"repeater" : L"arrange", GetCurrentThreadId());
        }
    } catch (...) {
        // Layout may change while an element is being removed.
        // 移除元素时布局可能发生变化。
    }
}

HRESULT WINAPI ArrangeFrame(IUnknown* source, Size size, Size* result) {
    const HRESULT hr = originalArrange(source, size, result);
    if (SUCCEEDED(hr)) CaptureIfMissing(source, false);
    return hr;
}

struct Match {
    HWND window;
    unsigned count = 0;
    unsigned matches = 0;
    unsigned offscreen = 0;
    unsigned budget = 512;
    bool hit = false;
    bool grouped = false;
    RECT local{};
    RECT button{};
    POINT origin{};
    UINT dpi = 0;
};

bool Visible(const FrameworkElement& button) {
    return button && button.IsLoaded() && button.Visibility() == Visibility::Visible;
}

HWND ButtonWindow(const Automation::Peers::AutomationPeer& peer) {
    const auto id = peer.GetAutomationId();
    constexpr wchar_t prefix[] = L"Window: 0x";
    if (id.size() <= ARRAYSIZE(prefix) - 1 ||
        wcsncmp(id.c_str(), prefix, ARRAYSIZE(prefix) - 1) != 0) return nullptr;
    const wchar_t* digits = id.c_str() + ARRAYSIZE(prefix) - 1;
    wchar_t* end = nullptr;
    const auto value = wcstoull(digits, &end, 16);
    if (end != id.c_str() + id.size()) return nullptr;
    return reinterpret_cast<HWND>(value);
}

bool MeasureButton(const FrameworkElement& button, Match& match) {
    // Convert XAML DIPs to local physical pixels using the root's scale.
    // 用 XAML 根的缩放比例将设备无关像素换算为局部物理像素。
    auto root = button.XamlRoot();
    if (!root) return false;
    const double scale = root.RasterizationScale();
    if (!std::isfinite(scale) || scale <= 0) return false;
    const auto bounds = button.TransformToVisual(nullptr).TransformBounds(
        {0, 0, static_cast<float>(button.ActualWidth()), static_cast<float>(button.ActualHeight())});
    const double edges[] = {bounds.X * scale, bounds.Y * scale,
                            (bounds.X + bounds.Width) * scale, (bounds.Y + bounds.Height) * scale};
    for (double edge : edges) {
        if (!std::isfinite(edge) || edge < SHRT_MIN || edge > SHRT_MAX) return false;
    }
    match.local = {std::lround(edges[0]), std::lround(edges[1]),
                   std::lround(edges[2]), std::lround(edges[3])};
    return !IsRectEmpty(&match.local);
}

bool ReadButtons(const DependencyObject& node, Match& match, ButtonIndex* index,
                 std::wstring_view groupId = {}, unsigned depth = 0) {
    if (!node || !match.budget || depth > 32) return false;
    --match.budget;
    if (winrt::get_class_name(node) == L"Taskbar.TaskListButton") {
        auto button = node.try_as<FrameworkElement>();
        if (!Visible(button)) return true;
        ++match.count;
        auto peer = FrameworkElementAutomationPeer::FromElement(button);
        if (!peer) peer = FrameworkElementAutomationPeer::CreatePeerForElement(button);
        if (!peer) return false;
        const HWND window = groupId.empty() ? ButtonWindow(peer) : nullptr;
        if (index && window) {
            // An empty reference marks a duplicate HWND that requires a full scan.
            // 空弱引用标记重复的 HWND，查询该窗口时需要完整扫描。
            auto [entry, inserted] = index->buttons.try_emplace(window);
            if (inserted) {
                entry->second = winrt::make_weak(button);
            } else {
                entry->second = nullptr;
            }
        }
        const bool matchesId = groupId.empty() ? window == match.window :
                               std::wstring_view(peer.GetAutomationId()) == groupId;
        if (!matchesId) return true;
        // Offscreen peers can share an identity with the visible button.
        // 屏幕外元素可能与可见按钮共用同一个标识。
        if (peer.IsOffscreen()) {
            ++match.offscreen;
            return true;
        }
        return ++match.matches == 1 && MeasureButton(button, match);
    }
    const int count = VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; ++i) {
        if (!ReadButtons(VisualTreeHelper::GetChild(node, i), match, index, groupId, depth + 1))
            return false;
    }
    return true;
}

bool FindButton(const FrameworkElement& frame, Match& match, ButtonIndex* cache) {
    if (!cache) return ReadButtons(frame, match, nullptr);
    const auto epoch = generation.load();
    if (cache->epoch == epoch && cache->frame.get() == frame) {
        auto it = cache->buttons.find(match.window);
        if (it != cache->buttons.end()) {
            if (!it->second) {
                return ReadButtons(frame, match, nullptr) && generation.load() == epoch;
            }
            auto button = it->second.get();
            if (Visible(button) && button.XamlRoot() == frame.XamlRoot()) {
                auto peer = FrameworkElementAutomationPeer::FromElement(button);
                if (peer && ButtonWindow(peer) == match.window && !peer.IsOffscreen() &&
                    MeasureButton(button, match) && generation.load() == epoch) {
                    match.count = cache->count;
                    match.matches = 1;
                    match.hit = true;
                    return true;
                }
            }
        }
    }
    // Publish only complete scans from a stable layout with a unique visible match.
    // 仅在布局稳定、扫描完整且目标有唯一可见匹配时保存索引。
    cache->epoch = 0;
    ButtonIndex next;
    next.epoch = epoch;
    if (!ReadButtons(frame, match, &next)) return false;
    if (generation.load() != epoch) return false;
    if (match.matches == 1) {
        next.frame = winrt::make_weak(frame);
        next.count = match.count;
        *cache = std::move(next);
    }
    return true;
}

bool ToScreen(const RECT& local, const RECT& client, POINT origin,
              const RECT& tray, RECT& screen) {
    if (IsRectEmpty(&local) || local.left < client.left || local.top < client.top ||
        local.right > client.right || local.bottom > client.bottom) return false;
    const auto left = static_cast<long long>(origin.x) + local.left;
    const auto top = static_cast<long long>(origin.y) + local.top;
    const auto right = static_cast<long long>(origin.x) + local.right;
    const auto bottom = static_cast<long long>(origin.y) + local.bottom;
    if (left < SHRT_MIN || top < SHRT_MIN || right > SHRT_MAX || bottom > SHRT_MAX ||
        left < tray.left || top < tray.top || right > tray.right || bottom > tray.bottom) return false;
    screen = {static_cast<LONG>(left), static_cast<LONG>(top),
              static_cast<LONG>(right), static_cast<LONG>(bottom)};
    return true;
}

HWND FindOwningTray(HMONITOR monitor, bool grouped) {
    const DWORD thread = GetCurrentThreadId();
    HWND target = nullptr;
    bool ownsTray = false;
    for (const auto name : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
        HWND tray = nullptr;
        while ((tray = FindWindowExW(nullptr, tray, name, nullptr))) {
            if (GetWindowThreadProcessId(tray, nullptr) != thread) continue;
            // A group AppID can occur on both trays when they share a frame thread.
            // 两条任务栏共用框架线程时，可能同时显示同一个组 AppID。
            if (grouped && ownsTray) return nullptr;
            ownsTray = true;
            if (MonitorFromWindow(tray, MONITOR_DEFAULTTONULL) == monitor) {
                if (!grouped) return tray;
                target = tray;
            }
        }
    }
    return target;
}

bool OnTaskbar(Match& match, HMONITOR monitor) {
    if (!monitor || !IsWindow(match.window)) return false;
    const HWND tray = FindOwningTray(monitor, match.grouped);
    if (!tray) return false;
    constexpr auto bridge = L"Windows.UI.Composition.DesktopWindowContentBridge";
    const HWND island = FindWindowExW(tray, nullptr, bridge, nullptr);
    if (!island || FindWindowExW(tray, island, bridge, nullptr) ||
        GetWindowThreadProcessId(island, nullptr) != GetCurrentThreadId()) return false;
    RECT bounds{}, client{};
    if (!GetWindowRect(tray, &bounds) || !GetClientRect(island, &client) ||
        !ClientToScreen(island, &match.origin)) return false;
    match.dpi = GetDpiForWindow(tray);
    return match.dpi != 0 && ToScreen(match.local, client, match.origin, bounds, match.button) &&
           match.button.right - match.button.left >= MulDiv(16, match.dpi, 96);
}

bool NeedsHorizontalCorrection(const RECT& raw, const RECT& button) {
    if (IsRectEmpty(&raw) || IsRectEmpty(&button)) return false;
    const LONG centerTwice = raw.left + raw.right;
    return raw.right - raw.left == 1 || centerTwice < 2 * button.left ||
           centerTwice >= 2 * button.right ||
           (raw.left <= button.left && raw.right >= button.right &&
            raw.right - raw.left > button.right - button.left + 2);
}

const wchar_t* Resolve(Match& match, HMONITOR monitor, const RECT& raw, POINTS* output,
                       std::wstring_view groupId) noexcept {
    try {
        ButtonIndex* cache = nullptr;
        auto frame = CurrentFrame(cache);
        if (!frame || !frame.IsLoaded() || !frame.XamlRoot()) return L"no-frame";
        // A thread can host multiple trays. Only index a single-tray layout.
        // 同一个线程可能承载多个任务栏，只在单任务栏布局下使用索引。
        if (cache && FindWindowW(L"Shell_SecondaryTrayWnd", nullptr)) cache = nullptr;
        const auto epoch = generation.load();
        if (!FindButton(frame, match, cache)) return L"incomplete";
        if (!match.matches && !groupId.empty()) {
            // Scan the current layout so switching combine modes cannot reuse an old group button.
            // 扫描当前布局，切换合并模式后不会复用旧的组按钮。
            Match groupMatch{match.window};
            if (!ReadButtons(frame, groupMatch, nullptr, groupId) || generation.load() != epoch)
                return L"incomplete";
            groupMatch.grouped = groupMatch.matches == 1;
            groupMatch.offscreen += match.offscreen;
            match = groupMatch;
        }
        if (match.matches != 1) return match.offscreen ? L"offscreen-only" : L"no-window-id";
        if (!OnTaskbar(match, monitor)) return L"outside-tray";
        if (raw.top != match.button.top || raw.bottom != match.button.bottom)
            return L"vertical-mismatch";
        if (!NeedsHorizontalCorrection(raw, match.button)) return L"native";
        if (stopping) return L"native-fallback";
        const RECT& b = match.button;
        output[0] = {static_cast<SHORT>(b.left), static_cast<SHORT>(b.top)};
        output[1] = {static_cast<SHORT>(b.right), static_cast<SHORT>(b.bottom)};
        return L"corrected";
    } catch (...) {
        return L"xaml-error";
    }
}

using HandleMinRect = void(WINAPI*)(void*, HWND, POINTS*);
using GetMinRect = HRESULT(WINAPI*)(void*, void*, void*, RECT*);
using GetTaskGroupAppId = PCWSTR(WINAPI*)(void*);
GetTaskGroupAppId getTaskGroupAppId;
void* taskGroupVtable;
HandleMinRect originalHandle;
GetMinRect originalSingle;
GetMinRect originalMulti;
std::atomic<unsigned> sequence;

struct Query {
    unsigned id;
    unsigned count;
    HRESULT lastResult;
    bool groupObserved = false;
    void* group = nullptr;
    void* item = nullptr;
    std::wstring groupId;
};
thread_local Query* active;

void CaptureGroup(Query& query, void* group, void* item) noexcept {
    if (query.groupObserved) {
        if (query.group != group || query.item != item) query.groupId.clear();
        return;
    }
    query.groupObserved = true;
    query.group = group;
    query.item = item;
    if (!group || !item || !getTaskGroupAppId || !taskGroupVtable ||
        *static_cast<void* const*>(group) != taskGroupVtable) return;
    // Read only the known ITaskGroup implementation and copy its borrowed AppID here.
    // 只读取已知的 ITaskGroup 实现，并在这里复制它持有的 AppID。
    if (PCWSTR appId = getTaskGroupAppId(group); appId && *appId) {
        try {
            query.groupId = L"Appid: ";
            query.groupId += appId;
        } catch (...) {
            query.groupId.clear();
        }
    }
}

HRESULT ObserveList(GetMinRect original, const wchar_t* kind, void* list,
                    void* group, void* item, RECT* output) {
    const HRESULT result = original(list, group, item, output);
    if (active) {
        ++active->count;
        active->lastResult = result;
        if (result == S_OK && output) CaptureGroup(*active, group, item);
        const RECT rect = result == S_OK && output ? *output : RECT{};
        Wh_Log(L"MinRect #%u %s group=%p item=%p hr=%08lX rect=(%ld,%ld,%ld,%ld)",
               active->id, kind, group, item, static_cast<unsigned long>(result),
               rect.left, rect.top, rect.right, rect.bottom);
    }
    return result;
}

HRESULT WINAPI Single(void* list, void* group, void* item, RECT* output) {
    return ObserveList(originalSingle, L"single", list, group, item, output);
}

HRESULT WINAPI Multi(void* list, void* group, void* item, RECT* output) {
    return ObserveList(originalMulti, L"multi", list, group, item, output);
}

void WINAPI Handle(void* band, HWND window, POINTS* output) {
    if (active || !window || !output) {
        originalHandle(band, window, output);
        return;
    }
    Query query{++sequence, 0, E_FAIL};
    active = &query;
    originalHandle(band, window, output);
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    const auto monitor = MonitorFromWindow(window, MONITOR_DEFAULTTONULL);
    const RECT rect{output[0].x, output[0].y, output[1].x, output[1].y};
    const wchar_t* path = query.count == 0 ? L"unobserved" :
                          FAILED(query.lastResult) ? L"list-failed" : L"list-returned";
    Match match{window};
    const bool canResolve = viewState == ViewState::Ready && !stopping &&
                            query.count && query.lastResult == S_OK && pid;
    const wchar_t* action = canResolve
                               ? Resolve(match, monitor, rect, output, query.groupId) : L"native-fallback";
    active = nullptr;
    Wh_Log(L"MinRect #%u tick=%llu hwnd=%p pid=%lu monitor=%p windowDpi=%u calls=%u "
           L"raw=(%ld,%ld,%ld,%ld) final=(%d,%d,%d,%d) path=%s action=%s "
           L"buttons=%u offscreen=%u matches=%u trayDpi=%u button=(%ld,%ld,%ld,%ld) thread=%lu "
           L"local=(%ld,%ld,%ld,%ld) origin=(%ld,%ld) lookup=%s target=%s %s",
           query.id, GetTickCount64(), window, pid, monitor, GetDpiForWindow(window), query.count,
           rect.left, rect.top, rect.right, rect.bottom,
           output[0].x, output[0].y, output[1].x, output[1].y, path, action,
           match.count, match.offscreen, match.matches, match.dpi, match.button.left, match.button.top,
           match.button.right, match.button.bottom, GetCurrentThreadId(),
           match.local.left, match.local.top, match.local.right, match.local.bottom,
           match.origin.x, match.origin.y,
           match.hit ? L"index" : L"scan", match.grouped ? L"group" : L"window",
           wcscmp(action, L"corrected") == 0 ? L"Corrected / 已修正" : L"Native / 保留原值");
}

enum class ViewHookResult { Registered, SymbolsUnavailable, RegistrationFailed };

ViewHookResult HookTaskbarView(HMODULE view) {
    Measure measure = nullptr;
    Measure arrange = nullptr;
    PointerEntered pointerEntered = nullptr;
    Prepared prepared = nullptr;
    Clearing clearing = nullptr;
    ItemChanged itemChanged = nullptr;

    // Taskbar.View.dll, ExplorerExtensions.dll
    const WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
         &measure},
        {{LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarFrame::OnElementPrepared(struct winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater const &,struct winrt::Microsoft::UI::Xaml::Controls::ItemsRepeaterElementPreparedEventArgs const &))"},
         &prepared, nullptr, true},
        {{LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarFrame::OnElementClearing(struct winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater const &,struct winrt::Microsoft::UI::Xaml::Controls::ItemsRepeaterElementClearingEventArgs const &))"},
         &clearing, nullptr, true},
        {{LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListWindowViewModel::OnTaskItemPropertyChanged(struct winrt::WindowsUdk::UI::Shell::TaskItemPropertyChangedEventArgs const &))"},
         &itemChanged, nullptr, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::ArrangeOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
         &arrange, nullptr, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerEntered(void *))"},
         &pointerEntered},
    };
    if (!WindhawkUtils::HookSymbols(view, taskbarViewHooks,
                                   ARRAYSIZE(taskbarViewHooks)) ||
        !measure || !pointerEntered) {
        return ViewHookResult::SymbolsUnavailable;
    }

    // Resolve the complete set before queuing hooks so a missing symbol in the
    // fallback module leaves the primary module safe to try.
    // 先查齐必要符号再排队挂钩，备用模块缺符号时可安全检查主模块。
    using WindhawkUtils::SetFunctionHook;
    if (stopping || !SetFunctionHook(measure, MeasureFrame, &originalMeasure)) {
        return ViewHookResult::RegistrationFailed;
    }
    if (!SetFunctionHook(pointerEntered, EnterButton, &originalPointerEntered)) {
        // Replace the queued enable without reclaiming a trampoline that a
        // concurrent global hook update may already have made reachable.
        // 撤销排队的启用，保留全局挂钩更新可能已启用的跳板。
        if (viewState == ViewState::Installing &&
            !Wh_RemoveFunctionHook(reinterpret_cast<void*>(measure))) {
            Wh_Log(L"MinRect view hook rollback failed / 视图挂钩回滚失败");
        }
        return ViewHookResult::RegistrationFailed;
    }

    // The required hooks can operate without the optional capture or index hooks.
    // 可选的框架捕获和索引挂钩不可用时，必要挂钩仍可工作。
    auto registerOptional = [](auto target, auto hook, auto* original) {
        if (target && !SetFunctionHook(target, hook, original)) {
            *original = nullptr;
        }
    };
    registerOptional(prepared, ElementPrepared, &originalPrepared);
    registerOptional(clearing, ElementClearing, &originalClearing);
    registerOptional(itemChanged, TaskItemChanged, &originalItemChanged);
    registerOptional(arrange, ArrangeFrame, &originalArrange);
    return ViewHookResult::Registered;
}

using LoadLibraryExWFn = decltype(&LoadLibraryExW);
LoadLibraryExWFn originalLoadLibraryExW;
SRWLOCK viewInstallLock = SRWLOCK_INIT;

void MarkViewReady() {
    viewState = ViewState::Ready;
    Wh_Log(L"MinRect hooks ready / 任务栏挂钩已就绪, index=%d",
           originalPrepared && originalClearing && originalItemChanged ? 1 : 0);
}

void InstallLoadedView(HMODULE loaded) {
    if (stopping || viewState != ViewState::Waiting) return;

    HMODULE view = GetModuleHandleW(L"Taskbar.View.dll");
    // Some builds host the taskbar view in ExplorerExtensions.dll.
    // 部分版本把任务栏视图放在 ExplorerExtensions.dll。
    const bool fallback = !view;
    if (fallback) view = GetModuleHandleW(L"ExplorerExtensions.dll");
    if (!view || (loaded && loaded != view)) return;

    // The loader hook and Wh_ModAfterInit can see the same module concurrently.
    // 加载回调和初始化后的复查可能同时发现同一个模块。
    auto expected = ViewState::Waiting;
    if (!viewState.compare_exchange_strong(expected, ViewState::Installing)) return;

    AcquireSRWLockExclusive(&viewInstallLock);
    bool retryPrimary = false;
    if (!stopping) {
        const wchar_t* name = fallback ? L"ExplorerExtensions.dll" : L"Taskbar.View.dll";
        Wh_Log(L"MinRect installing view hooks / 正在安装视图挂钩: %s", name);
        const auto result = HookTaskbarView(view);
        if (result == ViewHookResult::SymbolsUnavailable) {
            Wh_Log(L"MinRect view symbols unavailable / 视图符号不可用: %s", name);
            retryPrimary = fallback;
            viewState = retryPrimary ? ViewState::Waiting : ViewState::Failed;
        } else if (result == ViewHookResult::RegistrationFailed) {
            Wh_Log(L"MinRect registering view hooks failed / 视图挂钩注册失败: %s", name);
            viewState = ViewState::Failed;
        } else if (!stopping && Wh_ApplyHookOperations()) {
            MarkViewReady();
        } else {
            Wh_Log(L"MinRect applying view hooks failed / 视图挂钩应用失败: %s", name);
            viewState = ViewState::Failed;
        }
    }
    ReleaseSRWLockExclusive(&viewInstallLock);

    // The primary module may have loaded while the fallback symbols were read.
    // 解析备用模块符号时，主模块可能已经加载。
    if (retryPrimary && !stopping) {
        if (HMODULE primary = GetModuleHandleW(L"Taskbar.View.dll")) {
            InstallLoadedView(primary);
        }
    }
}

HMODULE WINAPI LoadLibraryExWHook(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE loaded = originalLoadLibraryExW(name, file, flags);
    if (loaded && viewState == ViewState::Waiting) {
        const DWORD error = GetLastError();
        InstallLoadedView(loaded);
        SetLastError(error);
    }
    return loaded;
}
}  // namespace / 匿名命名空间

BOOL Wh_ModInit() {
    const auto module = LoadLibraryExW(L"Taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"MinRect failed to load Taskbar.dll / 无法加载 Taskbar.dll, error=%lu", GetLastError());
        return FALSE;
    }
    const WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(protected: void __cdecl CTaskBand::_HandleGetMinRect(struct HWND__ *,struct tagPOINTS *))"},
         &originalHandle, Handle},
        {{LR"(public: virtual long __cdecl CTaskListWnd::GetMinRect(struct ITaskGroup *,struct ITaskItem *,struct tagRECT *))"},
         &originalSingle, Single},
        {{LR"(public: virtual long __cdecl CTaskListWndMulti::GetMinRect(struct ITaskGroup *,struct ITaskItem *,struct tagRECT *))"},
         &originalMulti, Multi},
        {{LR"(public: virtual unsigned short const * __cdecl CTaskGroup::GetAppID(void))"},
         &getTaskGroupAppId, nullptr, true},
        {{LR"(const CTaskGroup::`vftable'{for `ITaskGroup'})"},
         &taskGroupVtable, nullptr, true},
    };
    if (!WindhawkUtils::HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"MinRect Taskbar.dll symbols or hooks failed / Taskbar.dll 符号解析或挂钩失败");
        return FALSE;
    }

    if (HMODULE view = GetModuleHandleW(L"Taskbar.View.dll")) {
        if (HookTaskbarView(view) != ViewHookResult::Registered) {
            Wh_Log(L"MinRect Taskbar.View.dll symbols or hooks failed / Taskbar.View.dll 符号解析或挂钩失败");
            return FALSE;
        }
        viewState = ViewState::Registered;
        return TRUE;
    }

    const auto kernelbase = GetModuleHandleW(L"kernelbase.dll");
    const auto loadLibrary = kernelbase ? reinterpret_cast<LoadLibraryExWFn>(
        GetProcAddress(kernelbase, "LoadLibraryExW")) : nullptr;
    if (!loadLibrary || !WindhawkUtils::SetFunctionHook(
                            loadLibrary, LoadLibraryExWHook, &originalLoadLibraryExW)) {
        Wh_Log(L"MinRect failed to hook LoadLibraryExW / 无法挂钩 LoadLibraryExW");
        return FALSE;
    }
    Wh_Log(L"MinRect waiting for taskbar view / 等待任务栏视图模块");
    return TRUE;
}

void Wh_ModAfterInit() {
    // Windhawk applies hooks registered in Wh_ModInit before this callback.
    // Windhawk 在此回调前应用 Wh_ModInit 中注册的挂钩。
    if (viewState == ViewState::Registered) {
        MarkViewReady();
    } else {
        InstallLoadedView(nullptr);
    }
}

void Wh_ModBeforeUninit() {
    stopping = true;
    // Wait for any in-flight symbol lookup or hook application to finish.
    // 等待正在进行的符号解析或挂钩应用结束。
    AcquireSRWLockExclusive(&viewInstallLock);
    ReleaseSRWLockExclusive(&viewInstallLock);
}


// ==WindhawkMod==
// @id              native-minimize-animation-fix
// @name            Native Minimize Animation Fix
// @name:zh-CN      原生最小化动画修复
// @description     Fixes incorrect minimize animation destinations on Windows 11 25H2 build 26200.8655.
// @description:zh-CN 修复 Windows 11 25H2 版本 26200.8655 的窗口最小化动画落点错误。
// @version         0.2.5
// @author          TimePineapple
// @github          https://github.com/TimePineapple
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lversion -ladvapi32 -lole32 -lruntimeobject -lwindowsapp -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Native Minimize Animation Fix / 原生最小化动画修复

With taskbar buttons set to **Never combine**, several windows can minimize toward the same button. This mod sends each window toward its own button while keeping the native Windows animation.

任务栏按钮设为**从不合并**时，多个窗口最小化时可能会飞向同一个按钮。这个 Mod 修正动画落点，让每个窗口飞向自己的按钮，同时保留 Windows 原生动画。

## Before and after / 修复前后

### Before / 修复前

![Before the fix / 修复前](https://raw.githubusercontent.com/TimePineapple/Native_Minimize_Animation_Fix/main/assets/before.preview.gif)

*Different windows minimize toward the same spot on the taskbar. / 不同窗口都飞向任务栏上的同一位置。*

### After / 修复后

![After the fix / 修复后](https://raw.githubusercontent.com/TimePineapple/Native_Minimize_Animation_Fix/main/assets/after.preview.gif)

*Each window minimizes toward its own button, even when two windows belong to the same app. / 即使两个窗口属于同一个应用，最小化时也会分别飞向各自的按钮。*

## English

### How it works

The mod looks up the visible taskbar button for the window handle (HWND) and measures its current position. It corrects a one-pixel-wide target, a target centered outside the button, or an oversized group rectangle. If the match is ambiguous, Windows keeps its original coordinates.

The mod changes only the destination rectangle. Windows still controls the timing, easing, scale and opacity of the minimize and restore animations.

### Compatibility

- **Supported system** — Windows 11 25H2 build 26200.8655 (x64), default taskbar.
- **Tested setup (0.2.1)** — Never combine, primary display at 100% scaling, with Remove Taskbar Window Suffixes enabled. The mod matches window handles independently of titles.
- **Known limits** — Multiple monitors and higher scaling factors still need testing. A hidden or unavailable button can leave the original destination in place.

### Getting started

The mod detects the taskbar automatically when the layout updates or buttons appear or disappear. If the first minimize after enabling the mod still goes to the wrong spot, move the pointer over the taskbar button of a running app once. No configuration is required.

## 简体中文

### 工作原理

Mod 根据窗口句柄（HWND）找到对应的可见按钮，实时测量按钮位置。当原始目标只有 1 像素宽、中心落在按钮外，或整个窗口组共用一个过宽的矩形时，Mod 会修正落点。无法唯一匹配时保留原始坐标。

Mod 只改写目标矩形。最小化和还原动画的时长、曲线、缩放和透明度仍由 Windows 控制。

### 兼容性

- **适用系统** — Windows 11 25H2 版本 26200.8655（x64），默认任务栏。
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
#include <cmath>
#include <cwchar>
#include <unordered_map>
#include <vector>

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
        if (fromChild) {
            for (int depth = 0; frame && depth < 24; ++depth) {
                if (winrt::get_class_name(frame) == L"Taskbar.TaskbarFrame") break;
                frame = VisualTreeHelper::GetParent(frame).try_as<FrameworkElement>();
            }
        }
        if (!frame || winrt::get_class_name(frame) != L"Taskbar.TaskbarFrame") return;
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

bool ReadButtons(const DependencyObject& node, Match& match, ButtonIndex* index, unsigned depth = 0) {
    if (!node || !match.budget || depth > 32) return false;
    --match.budget;
    if (winrt::get_class_name(node) == L"Taskbar.TaskListButton") {
        auto button = node.try_as<FrameworkElement>();
        if (!Visible(button)) return true;
        ++match.count;
        auto peer = FrameworkElementAutomationPeer::FromElement(button);
        if (!peer) peer = FrameworkElementAutomationPeer::CreatePeerForElement(button);
        if (!peer) return false;
        const HWND window = ButtonWindow(peer);
        if (!window) return true;
        if (index && !index->buttons.try_emplace(window, winrt::make_weak(button)).second) {
            // A duplicate invalidates the index, even for a different window.
            // 任何重复标识都会使索引失效，即使它属于其他窗口。
            index->epoch = 0;
        }
        if (window != match.window) return true;
        // An offscreen element can share the HWND of the visible button. Keep scanning.
        // 屏幕外元素可能与可见按钮共用同一 HWND，继续扫描。
        if (peer.IsOffscreen()) {
            ++match.offscreen;
            if (index) index->epoch = 0;
            return true;
        }
        return ++match.matches == 1 && MeasureButton(button, match);
    }
    const int count = VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; ++i) {
        if (!ReadButtons(VisualTreeHelper::GetChild(node, i), match, index, depth + 1)) return false;
    }
    return true;
}

bool FindButton(const FrameworkElement& frame, Match& match, ButtonIndex* cache) {
    if (!cache) return ReadButtons(frame, match, nullptr);
    const auto epoch = generation.load();
    if (cache->epoch == epoch && cache->frame.get() == frame) {
        auto it = cache->buttons.find(match.window);
        if (it != cache->buttons.end()) {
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
    // Publish only complete, unambiguous scans from a stable layout.
    // 仅在布局稳定、扫描完整且没有重复标识时保存索引。
    cache->epoch = 0;
    ButtonIndex next;
    next.epoch = epoch;
    if (!ReadButtons(frame, match, &next)) return false;
    if (generation.load() != epoch) return false;
    if (next.epoch && match.matches == 1) {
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

bool OnTaskbar(Match& match, HMONITOR monitor) {
    if (!monitor || !IsWindow(match.window)) return false;
    for (const auto name : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
        HWND tray = nullptr;
        while ((tray = FindWindowExW(nullptr, tray, name, nullptr))) {
            if (GetWindowThreadProcessId(tray, nullptr) != GetCurrentThreadId() ||
                MonitorFromWindow(tray, MONITOR_DEFAULTTONULL) != monitor) continue;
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
    }
    return false;
}

bool NeedsCorrection(const RECT& raw, const RECT& button) {
    if (IsRectEmpty(&raw) || IsRectEmpty(&button) || raw.top != button.top ||
        raw.bottom != button.bottom) return false;
    const LONG centerTwice = raw.left + raw.right;
    return raw.right - raw.left == 1 || centerTwice < 2 * button.left ||
           centerTwice >= 2 * button.right ||
           (raw.left <= button.left && raw.right >= button.right &&
            raw.right - raw.left > button.right - button.left + 2);
}

const wchar_t* Resolve(Match& match, HMONITOR monitor, const RECT& raw, POINTS* output) noexcept {
    try {
        ButtonIndex* cache = nullptr;
        auto frame = CurrentFrame(cache);
        if (!frame || !frame.IsLoaded() || !frame.XamlRoot()) return L"no-frame";
        // A thread can host multiple trays. Only index a single-tray layout.
        // 同一个线程可能承载多个任务栏，只在单任务栏布局下使用索引。
        if (cache && FindWindowW(L"Shell_SecondaryTrayWnd", nullptr)) cache = nullptr;
        if (!FindButton(frame, match, cache)) return L"incomplete";
        if (match.matches != 1) return match.offscreen ? L"offscreen-only" : L"no-window-id";
        if (!OnTaskbar(match, monitor)) return L"outside-tray";
        if (raw.top != match.button.top || raw.bottom != match.button.bottom)
            return L"vertical-mismatch";
        if (!NeedsCorrection(raw, match.button)) return L"native";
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
HandleMinRect originalHandle;
GetMinRect originalSingle;
GetMinRect originalMulti;
std::atomic<unsigned> sequence;

struct Query {
    unsigned id;
    unsigned count;
    HRESULT lastResult;
};
thread_local Query* active;

bool Supported(HMODULE module) {
    wchar_t path[MAX_PATH];
    const DWORD length = GetModuleFileNameW(module, path, ARRAYSIZE(path));
    if (!length || length >= ARRAYSIZE(path)) return false;
    const DWORD size = GetFileVersionInfoSizeW(path, nullptr);
    if (!size || size > 1024 * 1024) return false;
    std::vector<BYTE> info(size);
    VS_FIXEDFILEINFO* fixed = nullptr;
    UINT bytes = 0;
    if (!GetFileVersionInfoW(path, 0, size, info.data()) ||
        !VerQueryValueW(info.data(), L"\\", reinterpret_cast<void**>(&fixed), &bytes) ||
        bytes < sizeof(*fixed) || fixed->dwSignature != VS_FFI_SIGNATURE ||
        fixed->dwFileVersionMS != MAKELONG(0, 10) ||
        fixed->dwFileVersionLS != MAKELONG(8655, 26100)) return false;
    DWORD revision = 0, capacity = sizeof(DWORD);
    constexpr auto key = L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion";
    wchar_t number[16]{};
    DWORD chars = sizeof(number);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, key, L"CurrentBuild", RRF_RT_REG_SZ,
                     nullptr, number, &chars) != ERROR_SUCCESS ||
        RegGetValueW(HKEY_LOCAL_MACHINE, key, L"UBR", RRF_RT_REG_DWORD,
                     nullptr, &revision, &capacity) != ERROR_SUCCESS) return false;
    return wcscmp(number, L"26200") == 0 && revision == 8655;
}

HRESULT ObserveList(GetMinRect original, const wchar_t* kind, void* list,
                    void* group, void* item, RECT* output) {
    const HRESULT result = original(list, group, item, output);
    if (active) {
        ++active->count;
        active->lastResult = result;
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
    const wchar_t* action = query.count && query.lastResult == S_OK && pid && !stopping
                               ? Resolve(match, monitor, rect, output) : L"native-fallback";
    active = nullptr;
    Wh_Log(L"MinRect #%u tick=%llu hwnd=%p pid=%lu monitor=%p windowDpi=%u calls=%u "
           L"raw=(%ld,%ld,%ld,%ld) final=(%d,%d,%d,%d) path=%s action=%s "
           L"buttons=%u offscreen=%u matches=%u trayDpi=%u button=(%ld,%ld,%ld,%ld) thread=%lu "
           L"local=(%ld,%ld,%ld,%ld) origin=(%ld,%ld) lookup=%s %s",
           query.id, GetTickCount64(), window, pid, monitor, GetDpiForWindow(window), query.count,
           rect.left, rect.top, rect.right, rect.bottom,
           output[0].x, output[0].y, output[1].x, output[1].y, path, action,
           match.count, match.offscreen, match.matches, match.dpi, match.button.left, match.button.top,
           match.button.right, match.button.bottom, GetCurrentThreadId(),
           match.local.left, match.local.top, match.local.right, match.local.bottom,
           match.origin.x, match.origin.y,
           match.hit ? L"index" : L"scan",
           wcscmp(action, L"corrected") == 0 ? L"Corrected / 已修正" : L"Native / 保留原值");
}
}  // namespace / 匿名命名空间

BOOL Wh_ModInit() {
    const auto module = GetModuleHandleW(L"Taskbar.dll");
    const auto view = GetModuleHandleW(L"Taskbar.View.dll");
    if (!module || !view || !Supported(module)) {
        Wh_Log(L"MinRect unsupported build or missing taskbar module / 版本不支持或任务栏模块缺失");
        return FALSE;
    }
    const WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{L"?_HandleGetMinRect@CTaskBand@@IEAAXPEAUHWND__@@PEAUtagPOINTS@@@Z"},
         &originalHandle, Handle},
        {{L"?GetMinRect@CTaskListWnd@@UEAAJPEAUITaskGroup@@PEAUITaskItem@@PEAUtagRECT@@@Z"},
         &originalSingle, Single},
        {{L"?GetMinRect@CTaskListWndMulti@@UEAAJPEAUITaskGroup@@PEAUITaskItem@@PEAUtagRECT@@@Z"},
         &originalMulti, Multi},
    };
    WH_HOOK_SYMBOLS_OPTIONS options{};
    options.optionsSize = sizeof(options);
    options.noUndecoratedSymbols = TRUE;
    options.onlineCacheUrl = L"";
    const WindhawkUtils::SYMBOL_HOOK taskbarViewDllHooks[] = {
        {{L"?OnElementPrepared@TaskbarFrame@implementation@Taskbar@winrt@@AEAAXAEBUItemsRepeater@Controls@Xaml@UI@Microsoft@4@AEBUItemsRepeaterElementPreparedEventArgs@67894@@Z"},
         &originalPrepared, ElementPrepared, true},
        {{L"?OnElementClearing@TaskbarFrame@implementation@Taskbar@winrt@@AEAAXAEBUItemsRepeater@Controls@Xaml@UI@Microsoft@4@AEBUItemsRepeaterElementClearingEventArgs@67894@@Z"},
         &originalClearing, ElementClearing, true},
        {{L"?OnTaskItemPropertyChanged@TaskListWindowViewModel@implementation@Taskbar@winrt@@QEAAXAEBUTaskItemPropertyChangedEventArgs@Shell@UI@WindowsUdk@4@@Z"},
         &originalItemChanged, TaskItemChanged, true},
        {{L"?MeasureOverride@?$produce@UTaskbarFrame@implementation@Taskbar@winrt@@UIFrameworkElementOverrides@Xaml@UI@Windows@4@@impl@winrt@@UEAAHUSize@Foundation@Windows@3@PEAU4563@@Z"},
         &originalMeasure, MeasureFrame},
        {{L"?ArrangeOverride@?$produce@UTaskbarFrame@implementation@Taskbar@winrt@@UIFrameworkElementOverrides@Xaml@UI@Windows@4@@impl@winrt@@UEAAHUSize@Foundation@Windows@3@PEAU4563@@Z"},
         &originalArrange, ArrangeFrame, true},
        {{L"?OnPointerEntered@?$produce@UTaskListButton@implementation@Taskbar@winrt@@UIControlOverrides@Controls@Xaml@UI@Windows@4@@impl@winrt@@UEAAHPEAX@Z"},
         &originalPointerEntered, EnterButton},
    };
    if (!WindhawkUtils::HookSymbols(view, taskbarViewDllHooks, ARRAYSIZE(taskbarViewDllHooks), &options) ||
        !WindhawkUtils::HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks), &options)) {
        Wh_Log(L"MinRect required symbols unavailable / 缺少必要符号");
        return FALSE;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L"MinRect hooks ready / 任务栏挂钩已就绪, index=%d",
           originalPrepared && originalClearing && originalItemChanged ? 1 : 0);
}

void Wh_ModBeforeUninit() {
    stopping = true;
}


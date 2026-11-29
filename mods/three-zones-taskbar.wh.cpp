// ==WindhawkMod==
// @id              three-zones-taskbar
// @name            TriZone Taskbar
// @description     Split the Windows 11 taskbar into pinned apps, open windows, and a fixed System Info area. Works with Multirow.
// @version         0.3.2
// @author          DLOO
// @github          https://github.com/5t8nw7twyh-source
// @include         explorer.exe
// @architecture    amd64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lgdi32
// @license         GPL-3.0
// ==/WindhawkMod==

// Derived from Multirow taskbar for Windows 11 by Michael Maltsev (m417z).
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-multirow.wh.cpp
// Distributed under the GNU General Public License v3.0.

// ==WindhawkModReadme==
/*
# TriZone Taskbar

By DLOO

Keep your pinned apps in one place, give open windows room to spread out, and keep your system stats visible when the Windows 11 taskbar gets busy. TriZone Taskbar works with **Multirow taskbar for Windows 11** and the original **Taskbar System Info**.

## How the three zones work

| Zone | What goes there |
| --- | --- |
| **Left — Pinned apps** | A closed pinned app is a compact icon. When it opens, its button uses the same width as an open-window button in the middle zone. Multiple windows of a pinned app share one button; click it to choose a window. |
| **Middle — Other open windows** | Windows of unpinned apps get separate buttons while they fit. When space runs out, windows from the same app group together. Click a group to choose a window. |
| **Right — System Info** | A fixed 512 device-independent pixels (DIP) are reserved before the notification area. The optional System Info mod draws the stats. Turning it off hides the stats without moving or widening the window buttons. |

Drag the thin vertical divider to adjust how much space the pinned apps get. TriZone remembers where you leave it. The right-hand boundary is fixed.

![Pinned apps on the left of a thin vertical divider, with open windows on the right](https://raw.githubusercontent.com/5t8nw7twyh-source/windhawk-mods/13ee3eca67ed6d5c01d85681f4f05b77fdd2b8ef/trizone-taskbar-01-pinned-and-open.png)

*Left and middle zones on a real Windows 11 taskbar. Two window titles have been redacted.*

## Setup

1. Install and enable [Multirow taskbar for Windows 11](https://windhawk.net/mods/taskbar-multirow). Set the row count there; two rows are a good starting point.
2. Enable TriZone Taskbar. To adjust the left zone, drag the divider.
3. To show CPU, GPU, memory or other stats on the right, install the original [Taskbar System Info](https://windhawk.net/mods/taskbar-system-info). Set its display options in that mod, not in TriZone. It is not required for the three-zone layout.

![Test window buttons fill two rows in the middle zone](https://raw.githubusercontent.com/5t8nw7twyh-source/windhawk-mods/13ee3eca67ed6d5c01d85681f4f05b77fdd2b8ef/trizone-taskbar-02-multirow.png)

*Two rows in the middle zone, using test windows. Multirow controls how many rows are available.*

**System Info enabled**

![The final window button ends to the left of the CPU, GPU, memory and network stats](https://raw.githubusercontent.com/5t8nw7twyh-source/windhawk-mods/13ee3eca67ed6d5c01d85681f4f05b77fdd2b8ef/trizone-taskbar-03-system-info-on.png)

**System Info disabled**

![The final window button is in the same position; the stats area is empty](https://raw.githubusercontent.com/5t8nw7twyh-source/windhawk-mods/13ee3eca67ed6d5c01d85681f4f05b77fdd2b8ef/trizone-taskbar-04-system-info-off.png)

*These matching crops show that the right-hand space stays reserved with the widget on or off.*

## Compatibility

Designed for the primary horizontal taskbar on Windows 11. Tested on Windows 11 x64, build 26300.9974, with Multirow taskbar 1.2.1 and Taskbar System Info 1.9.0. Other Windows builds and ARM64 have not been verified. The fixed reservation takes up the same amount of space even on a narrower display.

## Credits

- Thank you to [Michael Maltsev (m417z)](https://github.com/m417z) for [Multirow taskbar for Windows 11](https://windhawk.net/mods/taskbar-multirow). TriZone builds on parts of its [source code](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-multirow.wh.cpp), and the original mod controls how many rows the taskbar uses.
- Thank you to [Yevhenii Starychenko](https://github.com/starychenko) for [Taskbar System Info](https://windhawk.net/mods/taskbar-system-info). His original mod supplies the system stats shown in TriZone's right zone; it is installed separately.

TriZone Taskbar is licensed under GPL-3.0.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- experimentalPinnedZones: true
  $name: Enable the three-zone layout
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <inspectable.h>
#include <winstring.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <functional>
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#undef GetCurrentTime
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>



#include <algorithm>
#include <cstddef>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace taskbar_zones {

inline constexpr int kLockedSystemInfoWidth = 512;

struct ZoneWidths {
    int pinned;
    int windows;
    int systemInfo;
};

inline std::optional<ZoneWidths> SplitZones(int available, int requestedPinned,
                                          int minPinned, int minWindows) {
    if (minPinned < 0 || minWindows < 0 || available < kLockedSystemInfoWidth ||
        minPinned > available - kLockedSystemInfoWidth ||
        minWindows > available - kLockedSystemInfoWidth - minPinned) {
        return std::nullopt;
    }
    const int usable = available - kLockedSystemInfoWidth;
    const int pinned = std::clamp(requestedPinned, minPinned, usable - minWindows);
    return ZoneWidths{pinned, usable - pinned, kLockedSystemInfoWidth};
}

struct Button {
    std::string appId;
    int width;
};

struct Slot {
    int x;
    int row;
    int width;
    std::vector<std::size_t> buttons;
    bool iconOnly = false;
};

struct ButtonLayout {
    std::vector<Slot> slots;
    std::vector<std::size_t> overflow;
    bool grouped = false;
};

// Inputs are in window-open order within each app. A launcher is not a
// window: it takes the pinned slot only until a window can take its place.
struct TaskEntry {
    std::string appId;
    bool appPinned;
    bool launcher;
};

enum class TaskZone { pinned, open, hiddenLauncher };

inline std::vector<TaskZone> RouteTasks(const std::vector<TaskEntry>& tasks) {
    std::unordered_map<std::string, bool> pinned, hasWindow;
    for (const auto& task : tasks) {
        pinned[task.appId] |= task.appPinned;
        hasWindow[task.appId] |= !task.launcher;
    }
    std::vector<TaskZone> zones;
    for (const auto& task : tasks) {
        if (!task.appId.empty() && task.launcher && hasWindow[task.appId])
            zones.push_back(TaskZone::hiddenLauncher);
        else
            zones.push_back((task.appId.empty() ? task.appPinned : pinned[task.appId])
                                ? TaskZone::pinned : TaskZone::open);
    }
    return zones;
}

namespace detail {

struct Candidate {
    int width;
    std::vector<std::size_t> buttons;
    bool iconOnly = false;
};

inline ButtonLayout FillRows(const std::vector<Candidate>& candidates, int width, int rows) {
    ButtonLayout layout;
    int row = 0;
    int x = 0;
    for (const auto& candidate : candidates) {
        if (candidate.width > 0 && candidate.width <= width) {
            if (row + 1 < rows && candidate.width > width - x) {
                ++row;
                x = 0;
            }
            if (candidate.width <= width - x) {
                layout.slots.push_back(
                    {x, row, candidate.width, candidate.buttons, candidate.iconOnly});
                x += candidate.width;
                continue;
            }
        }
        layout.overflow.insert(layout.overflow.end(), candidate.buttons.begin(),
                               candidate.buttons.end());
    }
    return layout;
}

}  // namespace detail

inline ButtonLayout ArrangePinned(const std::vector<Button>& buttons, int width, int rows) {
    std::unordered_map<std::string, std::size_t> byApp;
    std::vector<detail::Candidate> groups;
    for (std::size_t i = 0; i < buttons.size(); ++i) {
        const auto& button = buttons[i];
        if (!button.appId.empty()) {
            auto [slot, fresh] = byApp.try_emplace(button.appId, groups.size());
            if (!fresh) {
                groups[slot->second].buttons.push_back(i);
                continue;
            }
        }
        groups.push_back({button.width, {i}, true});
    }
    return detail::FillRows(groups, width, rows);
}

inline ButtonLayout ArrangeOpen(const std::vector<Button>& buttons, int width,
                               int rows, int compactGroupWidth = 80, int iconWidth = 44) {
    std::vector<detail::Candidate> separate;
    separate.reserve(buttons.size());
    for (std::size_t i = 0; i < buttons.size(); ++i) {
        separate.push_back({buttons[i].width, {i}});
    }
    auto layout = detail::FillRows(separate, width, rows);
    if (layout.overflow.empty()) {
        return layout;
    }

    std::unordered_map<std::string, std::size_t> groupByApp;
    std::vector<detail::Candidate> grouped;
    for (std::size_t i = 0; i < buttons.size(); ++i) {
        const auto& button = buttons[i];
        if (button.appId.empty() || button.width <= 0) {
            grouped.push_back(separate[i]);
            continue;
        }
        const auto [entry, first] = groupByApp.try_emplace(button.appId, grouped.size());
        if (first) {
            grouped.push_back(separate[i]);
        } else {
            auto& group = grouped[entry->second];
            group.width = std::max(group.width, button.width);
            group.buttons.push_back(i);
        }
    }
    if (grouped.size() == separate.size()) {
        return layout;
    }
    auto combined = detail::FillRows(grouped, width, rows);
    combined.grouped = true;
    if (combined.overflow.empty()) {
        return combined;
    }

    const int iconLimit = std::max(1, iconWidth);
    const int compactLimit = std::max(iconLimit, compactGroupWidth);
    for (auto& group : grouped) {
        if (group.buttons.size() > 1) {
            group.width = std::min(group.width, compactLimit);
        }
    }
    combined = detail::FillRows(grouped, width, rows);
    combined.grouped = true;

    // Retain the earlier groups' text whenever the later groups can free
    // enough space. An icon-only candidate still represents every window.
    for (auto it = grouped.rbegin();
         !combined.overflow.empty() && it != grouped.rend(); ++it) {
        if (it->buttons.size() > 1 && it->width > iconLimit) {
            it->width = iconLimit;
            it->iconOnly = true;
            combined = detail::FillRows(grouped, width, rows);
            combined.grouped = true;
        }
    }
    return combined;
}

}  // namespace taskbar_zones


using namespace winrt::Windows::UI::Xaml;

// A vertical taskbar lays items out in a single column instead of a single row.
// It's handled the same way with the axes swapped, so its columns are called
// rows here. The length of an element is its size along a row, and its
// thickness is its size across rows.

namespace taskbar_zones {

// Match the companion host: 500 DIPs plus 6 DIPs of clearance on each side.
constexpr int kSystemInfoReservation = kLockedSystemInfoWidth;

constexpr double AppRowWidth(double widthBeforeTray, int reservedWidth,
                             bool vertical) {
    return vertical ? widthBeforeTray : widthBeforeTray - reservedWidth;
}

}  // namespace taskbar_zones

struct {
    int rows = 1; // Accessed on the primary taskbar thread.
    std::atomic<bool> experimentalPinnedZones;
} g_settings;

std::atomic<bool> g_taskbarViewDllLoaded;
std::atomic<bool> g_unloading;

// Holds a flag for the duration of a scope, so that it's also cleared if the
// function it wraps throws.
class ScopedFlag {
   public:
    ScopedFlag(bool* flag) : m_flag(flag) { *m_flag = true; }
    ~ScopedFlag() { *m_flag = false; }

    ScopedFlag(const ScopedFlag&) = delete;
    ScopedFlag& operator=(const ScopedFlag&) = delete;

   private:
    bool* m_flag;
};


using GetObjectProperty = HRESULT(WINAPI*)(void*, void**);
using GetPinnedProperty = HRESULT(WINAPI*)(void*, bool*);

struct ViewModelAccess {
    void* appInterfaceVtable = nullptr;
    void* keyInterfaceVtable = nullptr;
    GetObjectProperty getKey = nullptr;
    GetObjectProperty getTaskGroup = nullptr;
};

ViewModelAccess g_groupModel;
ViewModelAccess g_windowModel;
GetPinnedProperty g_getNativeGroupPinned;
GetObjectProperty g_getButtonKey;
GetObjectProperty g_getWindowModelTaskItem;
GetObjectProperty g_getFrameItemsSource;
void* g_buttonInterfaceVtable;
void* g_frameInterfaceVtable;
void* g_windowModelInterfaceVtable;
constexpr GUID kNativeTaskGroupIid{
    0xa152e779, 0x93df, 0x5be2, {0xaf, 0x2c, 0xd3, 0x42, 0x45, 0x2b, 0x0c, 0xe0}};
constexpr GUID kNativeTaskItemIid{
    0xb081d9d6, 0x9b45, 0x5363, {0x8a, 0x4d, 0x85, 0x4a, 0xdd, 0x6a, 0xbe, 0x7e}};
using Inspectable = winrt::Windows::Foundation::IInspectable;
using WeakItem = winrt::weak_ref<Inspectable>;

struct TaskModel {
    std::string appId;
    WeakItem group;
    WeakItem window;
    bool groupModel;
};

thread_local std::unordered_map<std::wstring, TaskModel> g_taskModels;
thread_local std::unordered_map<std::string, unsigned long long> g_nativePinnedOrder;

// A XAML button is aggregated: its IUnknown isn't the interface on which
// Windows implements these properties. Identify the actual interface before
// calling the matching symbol, rather than applying a guessed object offset.
winrt::com_ptr<IInspectable> FindModelInterface(IInspectable* object, void* vtable) {
    if (!vtable) return {};
    ULONG count = 0;
    IID* ids = nullptr;
    if (FAILED(object->GetIids(&count, &ids))) return {};

    winrt::com_ptr<IInspectable> found;
    for (ULONG i = 0; i < count; ++i) {
        winrt::com_ptr<IInspectable> candidate;
        if (SUCCEEDED(object->QueryInterface(ids[i], candidate.put_void())) &&
            *reinterpret_cast<void**>(candidate.get()) == vtable) {
            found = std::move(candidate);
            break;
        }
    }
    CoTaskMemFree(ids);
    return found;
}

constexpr int kTaskGroupAppIdSlot = 6;
constexpr int kTaskGroupItemsSlot = 20;

HRESULT ReadTaskGroupProperty(IInspectable* group, int slot, void** value) {
    auto** vtable = *reinterpret_cast<void***>(group);
    return reinterpret_cast<GetObjectProperty>(vtable[slot])(group, value);
}

void RememberTaskModel(ViewModelAccess& access, void* self, HSTRING key,
                       bool groupModel) {
    if (!key || !access.getTaskGroup || !g_settings.experimentalPinnedZones ||
        g_unloading) return;

    auto app = FindModelInterface(static_cast<IInspectable*>(self),
                                  access.appInterfaceVtable);
    if (!app) return;
    winrt::Windows::Foundation::IInspectable group;
    if (FAILED(access.getTaskGroup(app.get(), winrt::put_abi(group))) || !group) {
        return;
    }
    winrt::com_ptr<IInspectable> groupInterface;
    if (FAILED(group.as<IInspectable>()->QueryInterface(
            kNativeTaskGroupIid, groupInterface.put_void()))) return;

    winrt::hstring appId;
    if (FAILED(ReadTaskGroupProperty(groupInterface.get(), kTaskGroupAppIdSlot,
                                     winrt::put_abi(appId))) || appId.empty()) {
        return;
    }
    Inspectable window;
    if (!groupModel && g_getWindowModelTaskItem) {
        auto windowModel = FindModelInterface(static_cast<IInspectable*>(self),
                                              g_windowModelInterfaceVtable);
        if (windowModel) {
            g_getWindowModelTaskItem(windowModel.get(), winrt::put_abi(window));
        }
    }
    UINT32 length = 0;
    const wchar_t* text = WindowsGetStringRawBuffer(key, &length);
    auto appIdText = winrt::to_string(appId);
    if (groupModel) {
        g_nativePinnedOrder.insert_or_assign(appIdText, wcstoull(text, nullptr, 10));
    }
    g_taskModels.insert_or_assign(
        std::wstring(text, length),
        TaskModel{std::move(appIdText), winrt::make_weak(group),
                  window ? winrt::make_weak(window) : WeakItem{}, groupModel});
}

void EnsureLayoutWatcher();

HRESULT WINAPI GroupModelGetKeyHook(void* self, void** value) {
    EnsureLayoutWatcher();
    HRESULT result = g_groupModel.getKey(self, value);
    if (SUCCEEDED(result)) RememberTaskModel(g_groupModel, self, static_cast<HSTRING>(*value), true);
    return result;
}

HRESULT WINAPI WindowModelGetKeyHook(void* self, void** value) {
    HRESULT result = g_windowModel.getKey(self, value);
    if (SUCCEEDED(result)) RememberTaskModel(g_windowModel, self, static_cast<HSTRING>(*value), false);
    return result;
}

bool RememberModelFromSource(const Inspectable& item, ViewModelAccess& access,
                             bool groupModel) {
    if (!item || !access.getKey) return false;
    auto keyOwner = FindModelInterface(item.as<IInspectable>().get(),
                                       access.keyInterfaceVtable);
    if (!keyOwner) return false;
    winrt::hstring key;
    if (FAILED(access.getKey(keyOwner.get(), winrt::put_abi(key))) || key.empty()) {
        return false;
    }
    RememberTaskModel(access, keyOwner.get(), static_cast<HSTRING>(winrt::get_abi(key)),
                      groupModel);
    return true;
}

void SeedTaskModels(const FrameworkElement& frame) {
    if (!frame || !g_getFrameItemsSource) return;
    auto frameInterface = FindModelInterface(frame.as<IInspectable>().get(),
                                             g_frameInterfaceVtable);
    Inspectable source;
    if (!frameInterface ||
        FAILED(g_getFrameItemsSource(frameInterface.get(), winrt::put_abi(source))) ||
        !source) return;

    // Existing buttons need not read their Key getter again on a hot reload.
    // Walk the native source once to account for those buttons too.
    auto remember = [](const Inspectable& model) {
        if (!RememberModelFromSource(model, g_groupModel, true)) {
            RememberModelFromSource(model, g_windowModel, false);
            return;
        }
        if (auto windows = model.try_as<
                winrt::Windows::Foundation::Collections::IIterable<Inspectable>>()) {
            for (const auto& window : windows) {
                RememberModelFromSource(window, g_windowModel, false);
            }
        }
    };
    if (auto items = source.try_as<
            winrt::Windows::Foundation::Collections::IIterable<Inspectable>>()) {
        for (const auto& model : items) remember(model);
    } else if (auto items = source.try_as<Interop::IBindableIterable>()) {
        auto iterator = items.First();
        while (iterator && iterator.HasCurrent()) {
            remember(iterator.Current());
            iterator.MoveNext();
        }
    }
}

winrt::hstring GetButtonKey(const FrameworkElement& element) {
    winrt::hstring key;
    if (g_getButtonKey) {
        auto object = element.as<IInspectable>();
        if (auto button = FindModelInterface(object.get(), g_buttonInterfaceVtable)) {
            g_getButtonKey(button.get(), winrt::put_abi(key));
        }
    }
    return key;
}

HWND GetTaskWindow(const WeakItem& item) {
    const auto object = item.get();
    winrt::com_ptr<IInspectable> taskItem;
    if (!object || FAILED(object.as<IInspectable>()->QueryInterface(
                       kNativeTaskItemIid, taskItem.put_void()))) return nullptr;

    using GetWindowId = HRESULT(WINAPI*)(void*, UINT64*);
    auto** vtable = *reinterpret_cast<void***>(taskItem.get());
    UINT64 windowId = 0;
    if (FAILED(reinterpret_cast<GetWindowId>(vtable[8])(taskItem.get(), &windowId))) {
        return nullptr;
    }
    HWND hwnd = reinterpret_cast<HWND>(windowId);
    return IsWindow(hwnd) ? hwnd : nullptr;
}

using TaskListButtonInvoke = bool(WINAPI*)(void*, void const*, UINT64);
TaskListButtonInvoke g_invokeButtonOriginal;
// Indexed by the same model key that the binding gave the real XAML button.
thread_local std::unordered_map<std::wstring, std::vector<WeakItem>> g_centerGroups;
struct GroupTarget {
    std::wstring key;
    int row, x, width;
};
thread_local std::vector<GroupTarget> g_groupTargets;
bool ShowWindowGroup(const std::wstring& key, POINT anchor);
thread_local std::optional<std::vector<std::string>> g_pinnedOrder;
struct PinnedTarget {
    std::string appId;
    int row;
    float center;
    int width;
};
thread_local std::vector<PinnedTarget> g_pinnedTargets;

const std::vector<std::string>& PinnedOrder() {
    if (!g_pinnedOrder) {
        g_pinnedOrder.emplace();
        std::wstring list(32768, L'\0');
        list.resize(Wh_GetStringValue(L"pinnedOrder", list.data(), list.size()));
        std::size_t start = 0;
        while (start < list.size()) {
            const auto end = list.find(L'\n', start);
            g_pinnedOrder->push_back(winrt::to_string(list.substr(start, end - start)));
            if (end == std::wstring::npos) break;
            start = end + 1;
        }
    }
    return *g_pinnedOrder;
}

void MovePinnedApp(const std::string& appId, int row, float position,
                   const std::vector<PinnedTarget>& targets) {
    std::vector<std::string> order;
    for (const auto& target : targets) {
        if (target.appId != appId) order.push_back(target.appId);
    }
    auto insert = order.end();
    for (const auto& target : targets) {
        if (target.row != row || target.appId == appId) continue;
        auto entry = std::find(order.begin(), order.end(), target.appId);
        if (position < target.center) {
            insert = entry;
            break;
        }
        insert = std::next(entry);
    }
    order.insert(insert, appId);
    std::wstring serialized;
    for (const auto& id : order) {
        serialized += winrt::to_hstring(id);
        serialized += L'\n';
    }
    Wh_SetStringValue(L"pinnedOrder", serialized.c_str());
    g_pinnedOrder = std::move(order);
}

struct ZoneCursor {
    float x = 0;
    int row = 0;
};

struct ArrangementPass {
    ZoneCursor pinned;
    ZoneCursor open;
    float leadingControlsEnd = 0;
    bool planned = false;
    std::unordered_map<std::wstring, taskbar_zones::TaskZone> buttonZones;
    struct OpenSlot {
        int x, row, width;
        bool iconOnly;
        bool compact = false;
    };
    std::unordered_map<std::wstring, OpenSlot> openSlots;
    std::unordered_map<std::wstring, OpenSlot> pinnedSlots;
    bool useOpenSlots = false;
    bool usePinnedSlots = false;
};

thread_local ArrangementPass g_zonePass;
thread_local winrt::weak_ref<XamlRoot> g_seededTaskRoot;
struct ZoneVisual {
    winrt::weak_ref<FrameworkElement> button;
    Visibility labelVisibility = Visibility::Visible;
    winrt::weak_ref<FrameworkElement> label;
    Media::RectangleGeometry previousClip{nullptr};
    Media::RectangleGeometry clip{nullptr};
    std::optional<bool> hitTestVisible;
    std::optional<double> opacity;
    std::optional<bool> tabStop;
};
thread_local std::unordered_map<void*, ZoneVisual> g_zoneVisuals;
constexpr int kInitialPinnedZoneWidth = 520;
constexpr int kMinimumPinnedZoneWidth = 180;
constexpr int kMinimumOpenZoneWidth = 160;
constexpr int kDividerWidth = 8;
constexpr int kPinnedButtonWidth = 44;
constexpr wchar_t kDividerClass[] = L"Windhawk_TaskbarZones_PinnedDivider";
constexpr UINT kPinnedDrop = WM_APP + 11;
constexpr UINT kResizeStart = WM_APP + 12;
constexpr UINT kResizeMove = WM_APP + 13;
constexpr UINT kResizeEnd = WM_APP + 14;
constexpr UINT kOpenWindowGroup = WM_APP + 15;

thread_local struct {
    HWND hwnd = nullptr;
    HHOOK pinMouseHook = nullptr;
    float width = kInitialPinnedZoneWidth;
    float availableWidth = 0;
    float minimumWidth = kMinimumPinnedZoneWidth;
    int anchorScreenX = 0;
    float anchorWidth = 0;
    bool dragging = false;
    bool dividerPointerDown = false;
    HWND precedingForeground = nullptr;
    POINT repeaterOrigin{};
    float scale = 1;
    float rowHeight = 1;
    POINT pinDragOrigin{};
    std::string draggedPin;
    std::string droppedPin;
    std::wstring clickedGroup;
    std::wstring groupToOpen;
    POINT groupOrigin{};
    winrt::weak_ref<FrameworkElement> repeater;
} g_divider;

HWND FindCurrentProcessTaskbarWnd();
XamlRoot GetTaskbarXamlRoot(HWND taskbar);

float PinnedBoundary(float availableWidth) {
    const float maximum = std::max(0.0f, availableWidth - kMinimumOpenZoneWidth);
    return std::clamp(g_divider.width, std::min(g_divider.minimumWidth, maximum),
                      maximum);
}

void RemovePinnedDivider() {
    if (g_divider.pinMouseHook) {
        UnhookWindowsHookEx(g_divider.pinMouseHook);
        g_divider.pinMouseHook = nullptr;
    }
    if (g_divider.hwnd) DestroyWindow(g_divider.hwnd);
    UnregisterClass(kDividerClass, GetModuleHandle(nullptr));
}

void DropPinnedButton(POINT point) {
    auto app = std::exchange(g_divider.droppedPin, {});
    if (app.empty() || !(g_divider.scale > 0) ||
        (GetAsyncKeyState(VK_ESCAPE) & 0x8000)) return;
    const float x = (point.x - g_divider.repeaterOrigin.x) / g_divider.scale;
    const float y = (point.y - g_divider.repeaterOrigin.y) / g_divider.scale;
    if (x < 0 || x >= PinnedBoundary(g_divider.availableWidth) - kDividerWidth / 2.0f ||
        y < 0 || y >= g_settings.rows * g_divider.rowHeight) return;

    const int row = static_cast<int>(y / g_divider.rowHeight);
    MovePinnedApp(app, row, x, g_pinnedTargets);
    if (auto repeater = g_divider.repeater.get()) {
        repeater.InvalidateMeasure();
        repeater.InvalidateArrange();
    }
}

LRESULT CALLBACK PinnedDragMouseHook(int code, WPARAM message, LPARAM lParam) {
    if (code == HC_ACTION && g_divider.hwnd && g_divider.scale > 0) {
        const auto& event = *reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
        if (message == WM_LBUTTONDOWN) {
            g_divider.draggedPin.clear();
            g_divider.clickedGroup.clear();
            RECT dividerBounds{};
            if (GetWindowRect(g_divider.hwnd, &dividerBounds) &&
                PtInRect(&dividerBounds, event.pt) &&
                WindowFromPoint(event.pt) == g_divider.hwnd) {
                g_divider.dividerPointerDown = true;
                PostMessage(g_divider.hwnd, kResizeStart, 0, event.pt.x);
                return 1;
            }
            const float x = (event.pt.x - g_divider.repeaterOrigin.x) / g_divider.scale;
            const float y = (event.pt.y - g_divider.repeaterOrigin.y) / g_divider.scale;
            if (y >= 0 && y < g_settings.rows * g_divider.rowHeight) {
                const int row = static_cast<int>(y / g_divider.rowHeight);
                HWND owner = GetWindow(g_divider.hwnd, GW_OWNER);
                RECT taskbar{};
                if (!IsWindowVisible(owner) || !GetWindowRect(owner, &taskbar) ||
                    !PtInRect(&taskbar, event.pt)) {
                    return CallNextHookEx(nullptr, code, message, lParam);
                }
                HWND hit = WindowFromPoint(event.pt);
                DWORD hitProcess = 0;
                GetWindowThreadProcessId(hit, &hitProcess);
                if (hitProcess != GetCurrentProcessId()) {
                    RECT top{};
                    if (GetWindowRect(GetAncestor(hit, GA_ROOT), &top) &&
                        top.top < taskbar.top && top.bottom >= taskbar.bottom) {
                        return CallNextHookEx(nullptr, code, message, lParam);
                    }
                }
                for (const auto& target : g_groupTargets) {
                    if (target.row == row && x >= target.x && x < target.x + target.width) {
                        g_divider.clickedGroup = target.key;
                        g_divider.groupOrigin = event.pt;
                        return 1;
                    }
                }
                for (const auto& target : g_pinnedTargets) {
                    if (target.row == row &&
                        std::abs(x - target.center) <= target.width / 2.0f) {
                        g_divider.draggedPin = target.appId;
                        g_divider.pinDragOrigin = event.pt;
                        break;
                    }
                }
            }
        } else if (g_divider.dividerPointerDown) {
            if (message == WM_MOUSEMOVE) {
                PostMessage(g_divider.hwnd, kResizeMove, 0, event.pt.x);
            }
            if (message == WM_LBUTTONUP) {
                g_divider.dividerPointerDown = false;
                PostMessage(g_divider.hwnd, kResizeEnd, 0, event.pt.x);
                return 1;
            }
        } else if (message == WM_LBUTTONUP && !g_divider.clickedGroup.empty()) {
            if (std::abs(event.pt.x - g_divider.groupOrigin.x) < GetSystemMetrics(SM_CXDRAG) &&
                std::abs(event.pt.y - g_divider.groupOrigin.y) < GetSystemMetrics(SM_CYDRAG)) {
                g_divider.groupToOpen = std::move(g_divider.clickedGroup);
                PostMessage(g_divider.hwnd, kOpenWindowGroup, event.pt.x, event.pt.y);
            }
            g_divider.clickedGroup.clear();
            return 1;
        } else if (message == WM_LBUTTONUP && !g_divider.draggedPin.empty()) {
            if (std::abs(event.pt.x - g_divider.pinDragOrigin.x) >= GetSystemMetrics(SM_CXDRAG) ||
                std::abs(event.pt.y - g_divider.pinDragOrigin.y) >= GetSystemMetrics(SM_CYDRAG)) {
                g_divider.droppedPin = std::move(g_divider.draggedPin);
                PostMessage(g_divider.hwnd, kPinnedDrop, event.pt.x, event.pt.y);
            }
            g_divider.draggedPin.clear();
        }
    }
    return CallNextHookEx(nullptr, code, message, lParam);
}

LRESULT CALLBACK PinnedDividerProc(HWND hwnd, UINT message,
                                  WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case kPinnedDrop:
            DropPinnedButton({static_cast<LONG>(wParam), static_cast<LONG>(lParam)});
            return 0;
        case kOpenWindowGroup:
            ShowWindowGroup(std::exchange(g_divider.groupToOpen, {}),
                            {static_cast<LONG>(wParam), static_cast<LONG>(lParam)});
            return 0;
        case WM_NCHITTEST:
            return HTCLIENT;
        case WM_MOUSEACTIVATE:
            g_divider.precedingForeground = GetForegroundWindow();
            return MA_ACTIVATE;
        case WM_SETCURSOR:
            SetCursor(LoadCursor(nullptr, IDC_SIZEWE));
            return TRUE;
        case kResizeStart:
        case WM_LBUTTONDOWN: {
            POINT cursor{};
            GetCursorPos(&cursor);
            g_divider.anchorScreenX = message == kResizeStart
                                         ? static_cast<LONG>(lParam) : cursor.x;
            g_divider.anchorWidth = PinnedBoundary(g_divider.availableWidth);
            g_divider.dragging = true;
            if (message == WM_LBUTTONDOWN) SetCapture(hwnd);
            return 0;
        }
        case kResizeMove:
        case kResizeEnd:
        case WM_MOUSEMOVE:
        case WM_LBUTTONUP:
            if (g_divider.dragging) {
                POINT cursor{};
                GetCursorPos(&cursor);
                if (message == kResizeMove) {
                    cursor.x = static_cast<LONG>(lParam);
                }
                const float scale = GetDpiForWindow(hwnd) / 96.0f;
                if (scale > 0 && message != kResizeEnd) {
                    const float before = PinnedBoundary(g_divider.availableWidth);
                    g_divider.width = g_divider.anchorWidth +
                        (cursor.x - g_divider.anchorScreenX) / scale;
                    g_divider.width = PinnedBoundary(g_divider.availableWidth);
                    if (g_divider.width != before) {
                        if (auto repeater = g_divider.repeater.get()) {
                            repeater.InvalidateMeasure();
                            repeater.InvalidateArrange();
                        }
                    }
                }
                if (message == WM_LBUTTONUP || message == kResizeEnd) {
                    g_divider.dragging = false;
                    if (GetCapture() == hwnd) ReleaseCapture();
                    if (g_divider.width != g_divider.anchorWidth) {
                        Wh_SetIntValue(L"pinnedZoneWidth",
                                       static_cast<int>(std::lround(g_divider.width)));
                    }
                    if (IsWindow(g_divider.precedingForeground) &&
                        GetForegroundWindow() == hwnd) {
                        SetForegroundWindow(g_divider.precedingForeground);
                    }
                }
            }
            return 0;
        case WM_CAPTURECHANGED:
            if (g_divider.dragging) {
                g_divider.dragging = false;
                g_divider.width = g_divider.anchorWidth;
                if (auto repeater = g_divider.repeater.get()) repeater.InvalidateMeasure();
            }
            return 0;
        case WM_NCDESTROY:
            g_divider.hwnd = nullptr;
            g_divider.repeater = {};
            g_divider.dragging = false;
            g_divider.dividerPointerDown = false;
            g_divider.draggedPin.clear();
            g_divider.droppedPin.clear();
            g_divider.clickedGroup.clear();
            g_divider.groupToOpen.clear();
            break;
    }
    return DefWindowProc(hwnd, message, wParam, lParam);
}

// Fully transparent layered-window pixels pass mouse events through. Keep
// the drag margins at alpha 1 while painting just the center column visibly.
bool DrawPinnedDivider(HWND hwnd, POINT origin, int width, int height) {
    if (width <= 0 || height <= 0) return false;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) return false;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    bool drawn = false;
    if (bitmap) {
        auto pixels = static_cast<DWORD*>(bits);
        std::fill_n(pixels, width * height, 0x01000000u);
        for (int y = 0; y < height; ++y)
            pixels[y * width + width / 2] = 0xA0787878u; // premultiplied gray
        auto previous = SelectObject(dc, bitmap);
        POINT source{};
        SIZE size{width, height};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        drawn = UpdateLayeredWindow(hwnd, nullptr, &origin, &size, dc, &source,
                                    0, &blend, ULW_ALPHA);
        SelectObject(dc, previous);
        DeleteObject(bitmap);
    }
    DeleteDC(dc);
    return drawn;
}

void UpdatePinnedDivider(FrameworkElement repeater, FrameworkElement root,
                         float availableWidth) {
    HWND taskbar = FindCurrentProcessTaskbarWnd();
    if (!taskbar || GetTaskbarXamlRoot(taskbar) != repeater.XamlRoot()) return;
    if (!g_settings.experimentalPinnedZones || g_unloading ||
        availableWidth < kMinimumPinnedZoneWidth + kMinimumOpenZoneWidth) {
        RemovePinnedDivider();
        return;
    }

    auto offset = repeater.TransformToVisual(root).TransformPoint({0, 0});
    const float scale = GetDpiForWindow(taskbar) / 96.0f;
    RECT client{};
    if (scale <= 0 || !GetClientRect(taskbar, &client)) return;

    if (!g_divider.hwnd) {
        HINSTANCE instance = GetModuleHandle(nullptr);
        WNDCLASS wc{};
        wc.lpfnWndProc = PinnedDividerProc;
        wc.hInstance = instance;
        wc.lpszClassName = kDividerClass;
        if (!RegisterClass(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
            return;
        }
        const int storedWidth = Wh_GetIntValue(L"pinnedZoneWidth", kInitialPinnedZoneWidth);
        g_divider.width = static_cast<float>(storedWidth);
        // A real owned window receives pointer events before the Explorer
        // XAML island; a child window is visually present but input goes to
        // the island instead.
        g_divider.hwnd = CreateWindowEx(WS_EX_TOOLWINDOW | WS_EX_LAYERED,
                                        kDividerClass, L"Resize pinned apps zone", WS_POPUP,
                                        0, 0, 0, 0, taskbar, nullptr,
                                        instance, nullptr);
        if (!g_divider.hwnd) return;
        HMODULE module;
        if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                   GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               reinterpret_cast<PCWSTR>(&PinnedDragMouseHook), &module)) {
            g_divider.pinMouseHook =
                SetWindowsHookExW(WH_MOUSE_LL, PinnedDragMouseHook, module, 0);
        }
    }

    g_divider.repeater = winrt::make_weak(repeater);
    g_divider.availableWidth = availableWidth;
    const auto edge = PinnedBoundary(availableWidth);
    const int x = static_cast<int>(std::lround((offset.X + edge - kDividerWidth / 2.0f) * scale));
    const int width = static_cast<int>(std::lround(kDividerWidth * scale));
    POINT screen{x, 0};
    if (!ClientToScreen(taskbar, &screen)) return;
    g_divider.scale = scale;
    g_divider.rowHeight = client.bottom / (g_settings.rows * scale);
    g_divider.repeaterOrigin = {static_cast<LONG>(std::lround(offset.X * scale)),
                                static_cast<LONG>(std::lround(offset.Y * scale))};
    ClientToScreen(taskbar, &g_divider.repeaterOrigin);
    RECT prior{};
    if (GetWindowRect(g_divider.hwnd, &prior) && prior.left == screen.x && prior.top == screen.y &&
        prior.right - prior.left == width && prior.bottom - prior.top == client.bottom && IsWindowVisible(g_divider.hwnd)) return;
    if (DrawPinnedDivider(g_divider.hwnd, screen, width, client.bottom))
        SetWindowPos(g_divider.hwnd, HWND_TOP, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

std::optional<winrt::Windows::Foundation::Rect> PlaceZoneButton(
    FrameworkElement element, winrt::Windows::Foundation::Rect rect,
    const std::wstring& buttonKey, float startButtonWidth, float availableWidth) {
    if (element.Name() != L"TaskListButton") {
        g_zonePass.leadingControlsEnd = std::max(g_zonePass.leadingControlsEnd,
                                                  rect.X + rect.Width);
        return std::nullopt;
    }
    if (!g_zonePass.planned ||
        availableWidth < kMinimumPinnedZoneWidth + kMinimumOpenZoneWidth)
        return std::nullopt;

    auto zone = g_zonePass.buttonZones.find(buttonKey);
    if (zone == g_zonePass.buttonZones.end()) return std::nullopt;
    if (zone->second == taskbar_zones::TaskZone::hiddenLauncher) {
        return winrt::Windows::Foundation::Rect{-10000, rect.Y, 0, 0};
    }
    bool pinned = zone->second == taskbar_zones::TaskZone::pinned;

    if (pinned && g_zonePass.usePinnedSlots) {
        const auto slot = g_zonePass.pinnedSlots.find(buttonKey);
        if (slot != g_zonePass.pinnedSlots.end()) {
            const auto& placement = slot->second;
            rect.X = std::max(startButtonWidth, g_zonePass.leadingControlsEnd) + placement.x;
            rect.Height /= g_settings.rows;
            rect.Y += rect.Height * placement.row;
            rect.Width = static_cast<float>(placement.width);
            return rect;
        }
        return winrt::Windows::Foundation::Rect{-10000, rect.Y, 0, 0};
    }
    if (!pinned && g_zonePass.useOpenSlots) {
        const auto slot = g_zonePass.openSlots.find(buttonKey);
        if (slot == g_zonePass.openSlots.end()) {
            return winrt::Windows::Foundation::Rect{-10000, rect.Y, 0, 0};
        }
        const auto& placement = slot->second;
        rect.X = PinnedBoundary(availableWidth) + kDividerWidth / 2.0f + placement.x;
        rect.Height /= g_settings.rows;
        rect.Y += rect.Height * placement.row;
        rect.Width = static_cast<float>(placement.width);
        return rect;
    }

    auto& cursor = pinned ? g_zonePass.pinned : g_zonePass.open;
    const float boundary = PinnedBoundary(availableWidth);
    const float start = pinned
                            ? std::max(startButtonWidth, g_zonePass.leadingControlsEnd)
                            : boundary + kDividerWidth / 2.0f;
    const float end = pinned ? boundary - kDividerWidth / 2.0f : availableWidth;
    cursor.x = std::max(cursor.x, start);
    if (cursor.x + rect.Width > end && cursor.row + 1 < g_settings.rows) {
        ++cursor.row;
        cursor.x = start;
    }
    if (cursor.x + rect.Width > end)
        return std::nullopt;

    rect.X = cursor.x;
    rect.Height /= g_settings.rows;
    rect.Y += rect.Height * cursor.row;
    cursor.x += rect.Width;
    return rect;
}


HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD dwProcessId;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
                dwProcessId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));

    return hTaskbarWnd;
}

FrameworkElement EnumChildElements(
    FrameworkElement element,
    std::function<bool(FrameworkElement)> enumCallback) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);

    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            Wh_Log(L"Failed to get child %d of %d", i + 1, childrenCount);
            continue;
        }

        if (enumCallback(child)) {
            return child;
        }
    }

    return nullptr;
}

void PlanTaskZones(const FrameworkElement& repeater, float availableWidth,
                   float startButtonWidth) {
    g_zonePass.planned = true;
    if (!g_getNativeGroupPinned || g_taskModels.empty() ||
        availableWidth < kMinimumPinnedZoneWidth + kMinimumOpenZoneWidth) return;

    struct VisibleTask {
        unsigned long long order;
        taskbar_zones::TaskEntry entry;
        int width;
        std::wstring key;
        WeakItem window;
        bool onScreen;
        bool groupModel;
    };
    std::vector<VisibleTask> tasks;
    std::unordered_map<std::wstring, std::size_t> tasksByKey;
    EnumChildElements(repeater, [&](FrameworkElement button) {
        if (button.Name() != L"TaskListButton") return false;

        std::wstring key(GetButtonKey(button));
        auto model = g_taskModels.find(key);
        if (model == g_taskModels.end()) return false;

        auto group = model->second.group.get();
        winrt::com_ptr<IInspectable> groupInterface;
        bool pinned = false;
        if (!group || FAILED(group.as<IInspectable>()->QueryInterface(
                          kNativeTaskGroupIid, groupInterface.put_void())) ||
            FAILED(g_getNativeGroupPinned(groupInterface.get(), &pinned))) {
            return false;
        }
        winrt::Windows::Foundation::Collections::IVectorView<
            winrt::Windows::Foundation::IInspectable> items;
        if (FAILED(ReadTaskGroupProperty(groupInterface.get(), kTaskGroupItemsSlot,
                                         winrt::put_abi(items)))) {
            return false;
        }
        const auto count = items ? items.Size() : 0;
        const bool launcher = model->second.groupModel && count == 0;
        auto window = model->second.window;
        if (model->second.groupModel) {
            if (count == 1) {
                if (auto item = items.GetAt(0)) window = winrt::make_weak(item);
            }
        } else {
            // A retired view can stay in the visual tree after it has lost its
            // window. Don't let it claim the first-window slot of a pinned app.
            const auto item = window.get();
            uint32_t index = 0;
            if (!items || !item || !items.IndexOf(item, index)) return false;
        }

        // Explorer keeps old visual copies of a button when it reuses its
        // model. Plan one slot per model key, favoring the current measurement.
        auto width = std::max(1, static_cast<int>(std::ceil(std::max(static_cast<double>(button.DesiredSize().Width), button.ActualWidth()))));
        const bool onScreen = button.ActualOffset().x >= 0 && button.ActualWidth() > 0;
        const auto [entry, inserted] = tasksByKey.try_emplace(key, tasks.size());
        if (inserted) {
            const auto order = wcstoull(key.c_str(), nullptr, 10);
            tasks.push_back({order, {model->second.appId, pinned, launcher},
                             width, std::move(key), std::move(window), onScreen,
                             model->second.groupModel});
        } else if (auto& task = tasks[entry->second]; onScreen && !task.onScreen) {
            task.width = width;
            task.onScreen = true;
        }
        return false;
    });
    std::stable_sort(tasks.begin(), tasks.end(),
                     [](const auto& a, const auto& b) { return a.order < b.order; });

    std::unordered_set<std::string> appsWithIndividualWindows;
    for (const auto& task : tasks) {
        if (!task.groupModel) appsWithIndividualWindows.insert(task.entry.appId);
    }
    std::vector<taskbar_zones::TaskEntry> entries;
    entries.reserve(tasks.size());
    for (const auto& task : tasks) {
        auto entry = task.entry;
        // The app-level view can linger through expansion. It must not
        // compete with its realized windows for the first-window slot.
        if (task.groupModel && appsWithIndividualWindows.contains(entry.appId)) {
            entry.launcher = true;
        }
        entries.push_back(std::move(entry));
    }
    const auto zones = taskbar_zones::RouteTasks(entries);
    std::vector<taskbar_zones::Button> openButtons;
    std::vector<const VisibleTask*> openTasks;
    std::vector<taskbar_zones::Button> pinnedButtons;
    std::vector<const VisibleTask*> pinnedTasks;
    for (std::size_t i = 0; i < tasks.size(); ++i) {
        g_zonePass.buttonZones.emplace(tasks[i].key, zones[i]);
        if (zones[i] == taskbar_zones::TaskZone::pinned) {
            pinnedTasks.push_back(&tasks[i]);
        } else if (zones[i] == taskbar_zones::TaskZone::open) {
            // If Windows hasn't realized an individual window, don't hide
            // its button behind a synthetic group we can't activate.
            const auto& appId = g_invokeButtonOriginal && GetTaskWindow(tasks[i].window)
                                    ? tasks[i].entry.appId : std::string{};
            openButtons.push_back({appId, tasks[i].width});
            openTasks.push_back(&tasks[i]);
        }
    }
    // Leave enough room in the configured rows even if button widths differ.
    const float pinnedStart = std::max(startButtonWidth, g_zonePass.leadingControlsEnd);
    const auto& pinnedOrder = PinnedOrder();
    const auto pinnedOrderRank = [&](const VisibleTask& task) {
        return std::find(pinnedOrder.begin(), pinnedOrder.end(), task.entry.appId);
    };
    const auto nativeOrder = [](const VisibleTask& task) {
        auto rank = g_nativePinnedOrder.find(task.entry.appId);
        return rank != g_nativePinnedOrder.end() ? rank->second : task.order;
    };
    std::stable_sort(pinnedTasks.begin(), pinnedTasks.end(), [&](const auto* a, const auto* b) {
        const auto aRank = pinnedOrderRank(*a);
        const auto bRank = pinnedOrderRank(*b);
        return aRank == bRank ? nativeOrder(*a) < nativeOrder(*b) : aRank < bRank;
    });
    for (const auto* task : pinnedTasks) {
        pinnedButtons.push_back(
            {task->entry.appId, task->entry.launcher ? std::min(task->width, kPinnedButtonWidth)
                                                     : task->width});
    }

    // Find the smallest row width that fits these ordered groups. Multiplying
    // the widest running button by the pin count over-reserves the center.
    int low = 0;
    int high = static_cast<int>(availableWidth);
    while (low < high) {
        const int mid = low + (high - low) / 2;
        if (taskbar_zones::ArrangePinned(pinnedButtons, mid, g_settings.rows).overflow.empty())
            high = mid;
        else
            low = mid + 1;
    }
    g_divider.minimumWidth = std::max(static_cast<float>(kMinimumPinnedZoneWidth),
                                      pinnedStart + low + kDividerWidth);
    const int pinnedWidth = static_cast<int>(std::floor(
        PinnedBoundary(availableWidth) - pinnedStart - kDividerWidth / 2.0f));
    const auto pinnedLayout = taskbar_zones::ArrangePinned(pinnedButtons, pinnedWidth, g_settings.rows);
    g_centerGroups.clear();
    g_groupTargets.clear();
    g_pinnedTargets.clear();
    if (pinnedLayout.overflow.empty()) {
        g_zonePass.usePinnedSlots = true;
        for (const auto& slot : pinnedLayout.slots) {
            const auto* task = pinnedTasks[slot.buttons.front()];
            g_zonePass.pinnedSlots.emplace(
                task->key, ArrangementPass::OpenSlot{
                    slot.x, slot.row, slot.width, task->entry.launcher, true});
            if (slot.buttons.size() > 1) {
                auto& group = g_centerGroups[task->key];
                for (auto index : slot.buttons) group.push_back(pinnedTasks[index]->window);
                g_groupTargets.push_back({task->key, slot.row, static_cast<int>(pinnedStart) + slot.x, slot.width});
            }
            g_pinnedTargets.push_back(
                {task->entry.appId, slot.row, pinnedStart + slot.x + slot.width / 2.0f,
                 slot.width});
        }
    }


    const int openWidth = static_cast<int>(std::floor(
        availableWidth - PinnedBoundary(availableWidth) - kDividerWidth / 2.0f));
    auto layout = taskbar_zones::ArrangeOpen(openButtons, openWidth, g_settings.rows);
    if (!layout.overflow.empty()) {
        // If even icon-only groups don't fit, use the last visible slot as
        // a window picker rather than sending buttons back through the
        // unzoned layout, where they can overlap the pinned apps.
        if (!g_invokeButtonOriginal || layout.slots.empty()) return;
        auto& last = layout.slots.back();
        std::vector<std::size_t> overflow = last.buttons;
        overflow.insert(overflow.end(), layout.overflow.begin(), layout.overflow.end());
        if (std::any_of(overflow.begin(), overflow.end(), [&](std::size_t i) {
                return !GetTaskWindow(openTasks[i]->window);
            })) return;
        last.buttons = std::move(overflow);
        last.width = std::min(last.width, 44);
        last.iconOnly = true;
    }
    g_zonePass.useOpenSlots = true;
    for (const auto& slot : layout.slots) {
        const auto* representative = openTasks[slot.buttons.front()];
        g_zonePass.openSlots.emplace(
            representative->key,
            ArrangementPass::OpenSlot{slot.x, slot.row, slot.width, slot.iconOnly,
                                      slot.width < representative->width});
        if (slot.buttons.size() > 1) {
            const int x = static_cast<int>(std::lround(PinnedBoundary(availableWidth))) +
                          kDividerWidth / 2 + slot.x;
            g_groupTargets.push_back({representative->key, slot.row, x, slot.width});
            auto& group = g_centerGroups[representative->key];
            for (const auto index : slot.buttons) {
                group.push_back(openTasks[index]->window);
            }
        }
    }
}

FrameworkElement FindChildByName(FrameworkElement element, PCWSTR name) {
    return EnumChildElements(element, [name](FrameworkElement child) {
        return child.Name() == name;
    });
}

FrameworkElement FindChildByClassName(FrameworkElement element,
                                      PCWSTR className) {
    return EnumChildElements(element, [className](FrameworkElement child) {
        return winrt::get_class_name(child) == className;
    });
}

// The root grid of the taskbar frame has a visual state for the side the
// taskbar is docked to. Builds without the vertical taskbar may not set a
// current state.
bool IsVerticalTaskbarFrame(FrameworkElement taskbarFrameElement) {
    auto rootGrid = FindChildByName(taskbarFrameElement, L"RootGrid");
    if (!rootGrid) {
        return false;
    }

    for (const auto& group :
         VisualStateManager::GetVisualStateGroups(rootGrid)) {
        if (group.Name() == L"DockingStates") {
            auto currentState = group.CurrentState();
            if (!currentState) {
                return false;
            }

            auto name = currentState.Name();
            return name == L"DockedLeft" || name == L"DockedRight";
        }
    }

    return false;
}

double GetElementLength(FrameworkElement element, bool vertical) {
    return vertical ? element.ActualHeight() : element.ActualWidth();
}

double GetElementThickness(FrameworkElement element, bool vertical) {
    return vertical ? element.ActualWidth() : element.ActualHeight();
}

// Lets a rect of a vertical taskbar be handled like a rect of a horizontal one,
// and the other way around.
winrt::Windows::Foundation::Rect SwapAxesIfVertical(
    winrt::Windows::Foundation::Rect rect,
    bool vertical) {
    return vertical ? winrt::Windows::Foundation::Rect{rect.Y, rect.X,
                                                       rect.Height, rect.Width}
                    : rect;
}

// The taskbar frame doesn't always have an explicit length, in which case the
// property is NaN and the laid out length has to be used.
double GetTaskbarFrameLength(FrameworkElement taskbarFrameElement,
                             bool vertical) {
    double length =
        vertical ? taskbarFrameElement.Height() : taskbarFrameElement.Width();
    return std::isnan(length) ? GetElementLength(taskbarFrameElement, vertical)
                              : length;
}

// On newer builds, the taskbar frame is the XAML root content, not its child.
FrameworkElement FindTaskbarFrame(FrameworkElement xamlRootContent) {
    if (winrt::get_class_name(xamlRootContent) == L"Taskbar.TaskbarFrame") {
        return xamlRootContent;
    }

    return FindChildByClassName(xamlRootContent, L"Taskbar.TaskbarFrame");
}

FrameworkElement FindTaskbarFrameRepeater(FrameworkElement xamlRootContent) {
    FrameworkElement child = xamlRootContent;
    if (child && (child = FindTaskbarFrame(child)) &&
        (child = FindChildByName(child, L"RootGrid")) &&
        (child = FindChildByName(child, L"TaskbarFrameRepeater"))) {
        return child;
    }

    return nullptr;
}

// On newer builds, the system tray is hosted in an item of the taskbar frame
// repeater.
bool IsSystemTrayItem(FrameworkElement item) {
    if (winrt::get_class_name(item) != L"Taskbar.TaskbarExtensionElement") {
        return false;
    }

    auto contentControl = item.try_as<Controls::ContentControl>();
    auto content = contentControl ? contentControl.Content() : nullptr;
    return content &&
           winrt::get_class_name(content) == L"SystemTray.SystemTrayFrame";
}

FrameworkElement FindSystemTrayItem(FrameworkElement taskbarFrameRepeater) {
    return EnumChildElements(taskbarFrameRepeater, IsSystemTrayItem);
}

// Unlike the actual size, the desired size includes the margin, which the
// layout keeps clear before the system tray item.
double GetSystemTrayItemLength(FrameworkElement systemTrayItem, bool vertical) {
    auto size = systemTrayItem.DesiredSize();
    return vertical ? size.Height : size.Width;
}

// The length a single row of items can span, i.e. the taskbar frame length
// without the part which is occupied by the system tray.
bool GetLengthWithoutExtent(FrameworkElement xamlRootContent,
                            bool vertical,
                            double* result) {
    auto taskbarFrameElement = FindTaskbarFrame(xamlRootContent);
    if (!taskbarFrameElement) {
        return false;
    }

    auto taskbarFrameRepeater = FindTaskbarFrameRepeater(xamlRootContent);
    double extent;
    if (auto systemTrayFrame = FindChildByClassName(
            xamlRootContent, L"SystemTray.SystemTrayFrame")) {
        extent = GetElementLength(systemTrayFrame, vertical);
    } else {
        auto systemTrayItem = taskbarFrameRepeater
                                  ? FindSystemTrayItem(taskbarFrameRepeater)
                                  : nullptr;
        if (!systemTrayItem) {
            return false;
        }

        extent = GetSystemTrayItemLength(systemTrayItem, vertical);
    }

    *result = taskbar_zones::AppRowWidth(
        GetTaskbarFrameLength(taskbarFrameElement, vertical) - extent,
        taskbar_zones::kSystemInfoReservation, vertical);
    return true;
}

// The root element of a taskbar item, e.g. the icon panel of a taskbar button.
FrameworkElement GetItemContent(FrameworkElement item) {
    if (Media::VisualTreeHelper::GetChildrenCount(item) == 0) {
        return nullptr;
    }

    return Media::VisualTreeHelper::GetChild(item, 0)
        .try_as<FrameworkElement>();
}

void RestoreZoneVisual(ZoneVisual& saved) {
    if (auto button = saved.button.get()) {
        if (saved.clip && button.Clip() == saved.clip) button.Clip(saved.previousClip);
        if (saved.opacity) button.Opacity(*saved.opacity);
        if (saved.hitTestVisible) button.IsHitTestVisible(*saved.hitTestVisible);
        if (saved.tabStop) {
            if (auto control = button.try_as<Controls::Control>()) {
                control.IsTabStop(*saved.tabStop);
            }
        }
    }
    if (auto label = saved.label.get()) label.Visibility(saved.labelVisibility);
}

void ApplyZoneVisual(const FrameworkElement& button,
                     const std::wstring& buttonKey,
                     winrt::Windows::Foundation::Rect rect) {
    const auto key = winrt::get_abi(button);
    const auto open = g_zonePass.openSlots.find(buttonKey);
    const auto pinned = g_zonePass.pinnedSlots.find(buttonKey);
    const ArrangementPass::OpenSlot* slot = open != g_zonePass.openSlots.end() ? &open->second
        : pinned != g_zonePass.pinnedSlots.end() ? &pinned->second : nullptr;
    const bool hidden = rect.Width == 0 && rect.X == -10000;
    const bool compact = slot && slot->compact;
    const bool iconOnly = slot && slot->iconOnly;
    if (!hidden && !compact && !iconOnly) {
        if (auto saved = g_zoneVisuals.find(key); saved != g_zoneVisuals.end()) {
            RestoreZoneVisual(saved->second);
            g_zoneVisuals.erase(saved);
        }
        return;
    }

    auto& saved = g_zoneVisuals[key];
    if (saved.button.get() != button) {
        saved = ZoneVisual{};
        saved.button = winrt::make_weak(button);
    }
    if (hidden) {
        if (!saved.opacity) {
            saved.opacity = button.Opacity();
            saved.hitTestVisible = button.IsHitTestVisible();
            if (auto control = button.try_as<Controls::Control>()) {
                saved.tabStop = control.IsTabStop();
                control.IsTabStop(false);
            }
        }
        if (button.Opacity() != 0) button.Opacity(0);
        if (button.IsHitTestVisible()) button.IsHitTestVisible(false);
    } else if (saved.opacity) {
        button.Opacity(*saved.opacity);
        button.IsHitTestVisible(*saved.hitTestVisible);
        if (auto control = button.try_as<Controls::Control>(); control && saved.tabStop) {
            control.IsTabStop(*saved.tabStop);
        }
        saved.opacity.reset();
        saved.hitTestVisible.reset();
        saved.tabStop.reset();
    }

    if (compact) {
        winrt::Windows::Foundation::Rect clipRect{0, 0, rect.Width, rect.Height};
        if (!saved.clip) {
            saved.previousClip = button.Clip();
            saved.clip = Media::RectangleGeometry();
        }
        if (saved.clip.Rect() != clipRect) saved.clip.Rect(clipRect);
        if (button.Clip() != saved.clip) button.Clip(saved.clip);
    } else if (saved.clip) {
        if (button.Clip() == saved.clip) button.Clip(saved.previousClip);
        saved.clip = nullptr;
        saved.previousClip = nullptr;
    }

    FrameworkElement label = nullptr;
    if (iconOnly) {
        if (auto content = GetItemContent(button)) {
            label = FindChildByName(content, L"LabelControl");
        }
    }
    if (auto previous = saved.label.get(); previous != label) {
        if (previous) previous.Visibility(saved.labelVisibility);
        saved.label = {};
        if (label) {
            saved.labelVisibility = label.Visibility();
            saved.label = winrt::make_weak(label);
        }
    }
    if (label && label.Visibility() != Visibility::Collapsed) {
        label.Visibility(Visibility::Collapsed);
    }
}

void* CTaskBand_ITaskListWndSite_vftable;

void* CSecondaryTaskBand_ITaskListWndSite_vftable;

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;

void* TaskbarHost_FrameHeight_Original;

using CSecondaryTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis,
                                                           void** result);
CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original;

using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;

XamlRoot XamlRootFromTaskbarHostSharedPtr(void* taskbarHostSharedPtr[2]) {
    if (!taskbarHostSharedPtr[0] && !taskbarHostSharedPtr[1]) {
        return nullptr;
    }

    size_t taskbarElementIUnknownOffset = 0x10;

#if defined(_M_X64)
    {
        // 48:83EC 28 | sub rsp,28
        // 48:83C1 48 | add rcx,48
        const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
        if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
            b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
            taskbarElementIUnknownOffset = b[7];
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#elif defined(_M_ARM64)
    {
        // 7f2303d5 pacibsp
        // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
        // fd030091 mov     fp, sp
        // 080c41f8 ldr     x8, [x0, #0x10]!
        const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
        if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
            p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
            taskbarElementIUnknownOffset = (p[3] >> 12) & 0xFF;
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#else
#error "Unsupported architecture"
#endif

    auto* taskbarElementIUnknown =
        *(IUnknown**)((BYTE*)taskbarHostSharedPtr[0] +
                      taskbarElementIUnknownOffset);

    FrameworkElement taskbarElement = nullptr;
    taskbarElementIUnknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(taskbarElement));

    auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;

    std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);

    return result;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    HWND hTaskSwWnd = (HWND)GetProp(hTaskbarWnd, L"TaskbandHWND");
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    if (!taskBand) return nullptr;
    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *(void**)taskBandForTaskListWndSite !=
                    CTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBandForTaskListWndSite = (void**)taskBandForTaskListWndSite + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                      taskbarHostSharedPtr);

    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

void ApplySettingsFromTaskbarThread();

void ApplySettings(HWND tray) {
    static const UINT message = RegisterWindowMessageW(L"Windhawk_Refresh_" WH_MOD_ID);
    const auto thread = GetWindowThreadProcessId(tray, nullptr);
    if (!thread || !message) return;
    if (thread == GetCurrentThreadId()) {
        ApplySettingsFromTaskbarThread();
        return;
    }
    const auto hook = SetWindowsHookExW(WH_CALLWNDPROC, [](int code, WPARAM w, LPARAM l) -> LRESULT {
        if (code == HC_ACTION && reinterpret_cast<const CWPSTRUCT*>(l)->message == message)
            ApplySettingsFromTaskbarThread();
        return CallNextHookEx(nullptr, code, w, l);
    }, nullptr, thread);
    if (hook) {
        SendMessageW(tray, message, 0, 0);
        UnhookWindowsHookEx(hook);
    }
}

// Multirow owns the native arrangement, margins and flyouts. Refine only the
// primary horizontal task buttons after XAML has finished the companion pass.
thread_local winrt::weak_ref<FrameworkElement> watchedRepeater;
thread_local winrt::event_token layoutToken{};
thread_local UINT_PTR refreshTimer;
thread_local UINT_PTR layoutTimer;
thread_local winrt::weak_ref<FrameworkElement> styledWidget;
thread_local Thickness widgetMargin{};
thread_local HorizontalAlignment widgetAlignment{};
thread_local double widgetMaxWidth;

void RestoreWidget() {
    if (auto w = styledWidget.get()) {
        w.HorizontalAlignment(widgetAlignment);
        w.MaxWidth(widgetMaxWidth);
        w.Margin(widgetMargin);
    }
    styledWidget = {};
}


struct ButtonOffset {
    winrt::weak_ref<FrameworkElement> owner;
    Media::Transform previous{nullptr};
    Media::TransformGroup group{nullptr};
    Media::TranslateTransform offset{nullptr};
    double maxWidth = 0;
};
thread_local std::unordered_map<void*, ButtonOffset> offsets;

void ResetOffset(ButtonOffset& state) {
    if (auto button = state.owner.get()) {
        if (button.RenderTransform() == state.group) button.RenderTransform(state.previous);
        button.MaxWidth(state.maxWidth);
    }
}

void OffsetButton(const FrameworkElement& button, double x, double y, double limit) {
    auto& state = offsets[winrt::get_abi(button)];
    if (state.owner.get() != button || button.RenderTransform() != state.group) {
        state.owner = winrt::make_weak(button);
        state.previous = button.RenderTransform();
        state.maxWidth = button.MaxWidth();
        state.group = Media::TransformGroup();
        if (state.previous) state.group.Children().Append(state.previous);
        state.offset = Media::TranslateTransform();
        state.group.Children().Append(state.offset);
        button.RenderTransform(state.group);
    }
    if (std::abs(state.offset.X() - x) > .1) state.offset.X(x);
    if (std::abs(state.offset.Y() - y) > .1) state.offset.Y(y);
    const auto maxWidth = std::min(state.maxWidth, limit);
    if (button.MaxWidth() != maxWidth) button.MaxWidth(maxWidth);
}
void RefineLayout(const FrameworkElement& repeater) {
    static thread_local bool busy;
    if (busy || g_unloading || !g_settings.experimentalPinnedZones) return;
    ScopedFlag guard(&busy);
    auto root = repeater.XamlRoot().Content().as<FrameworkElement>();
    auto frame = FindTaskbarFrame(root);
    if (!frame || IsVerticalTaskbarFrame(frame)) return;
    double width;
    if (!GetLengthWithoutExtent(root, false, &width) ||
        width < kMinimumPinnedZoneWidth + kMinimumOpenZoneWidth) return;
    auto panel = Media::VisualTreeHelper::GetParent(repeater).as<FrameworkElement>();
    if (auto widget = FindChildByName(panel, L"WindhawkTaskbarSystemInfo")) {
        if (styledWidget.get() != widget) {
            RestoreWidget();
            styledWidget = winrt::make_weak(widget);
            widgetMargin = widget.Margin();
            widgetMaxWidth = widget.MaxWidth();
            widgetAlignment = widget.HorizontalAlignment();
        }
        const double gap = 6;
        const Thickness margin{0, 0, GetTaskbarFrameLength(frame, false) - width -
                                         taskbar_zones::kSystemInfoReservation + gap, 0};
        if (widget.HorizontalAlignment() != HorizontalAlignment::Right)
            widget.HorizontalAlignment(HorizontalAlignment::Right);
        if (widget.MaxWidth() != taskbar_zones::kSystemInfoReservation - 2*gap)
            widget.MaxWidth(taskbar_zones::kSystemInfoReservation - 2*gap);
        if (widget.Margin() != margin) widget.Margin(margin);
    }
    auto origin = repeater.TransformToVisual(frame).TransformPoint({0,0});
    width -= origin.X;
    g_zonePass = {};
    EnumChildElements(repeater, [&](FrameworkElement e) {
        if (e.Name() != L"TaskListButton" && !IsSystemTrayItem(e) &&
            e.ActualWidth() > 0 && e.ActualOffset().x >= 0 &&
            e.ActualOffset().x < kMinimumPinnedZoneWidth)
            g_zonePass.leadingControlsEnd = std::max(g_zonePass.leadingControlsEnd,
                    static_cast<float>(e.ActualOffset().x + e.ActualWidth()));
        return false;
    });
    if (g_seededTaskRoot.get() != repeater.XamlRoot()) {
        SeedTaskModels(frame);
        g_seededTaskRoot = winrt::make_weak(repeater.XamlRoot());
    }
    PlanTaskZones(repeater, width, 0);
    if (g_zonePass.buttonZones.empty()) return;
    UpdatePinnedDivider(repeater, root, width);
    EnumChildElements(repeater, [&](FrameworkElement e) {
        if (e.Name() != L"TaskListButton") return false;
        auto key = std::wstring(GetButtonKey(e));
        auto current = Controls::Primitives::LayoutInformation::GetLayoutSlot(e);
        if (current.Width <= 0 || current.X < 0) return false;
        winrt::Windows::Foundation::Rect base{0, 0, static_cast<float>(e.DesiredSize().Width),
                                                static_cast<float>(repeater.ActualHeight())};
        if (auto target = PlaceZoneButton(e, base, key, 0, width)) {
            ApplyZoneVisual(e, key, *target);
            const double maxWidth = g_zonePass.pinnedSlots.contains(key) &&
                                    g_zonePass.pinnedSlots.at(key).iconOnly ? kPinnedButtonWidth :
                (g_zonePass.openSlots.contains(key) && g_zonePass.openSlots.at(key).compact
                    ? target->Width : std::numeric_limits<double>::infinity());
            OffsetButton(e, target->X - e.ActualOffset().x, target->Y - e.ActualOffset().y, maxWidth);
        }
        return false;
    });
    std::erase_if(offsets, [](const auto& p){return !p.second.owner.get();});
    std::erase_if(g_zoneVisuals, [](const auto& p){return !p.second.button.get();});
}

void RefreshCompanion() {
    DWORD rows = 2, size = sizeof(rows), disabled = 0;
    constexpr auto mod = LR"(SOFTWARE\Windhawk\Engine\Mods\taskbar-multirow)";
    if (RegGetValueW(HKEY_LOCAL_MACHINE, mod, L"Disabled", RRF_RT_REG_DWORD,
                     nullptr, &disabled, &size) == ERROR_SUCCESS && disabled) rows = 1;
    else RegGetValueW(HKEY_LOCAL_MACHINE, LR"(SOFTWARE\Windhawk\Engine\Mods\taskbar-multirow\Settings)",
                      L"rows", RRF_RT_REG_DWORD, nullptr, &rows, &size);
    g_settings.rows = static_cast<int>(std::max(1UL, rows));
    auto hwnd = FindCurrentProcessTaskbarWnd();
    auto xaml = hwnd ? GetTaskbarXamlRoot(hwnd) : nullptr;
    if (!xaml) return;
    auto repeater = FindTaskbarFrameRepeater(xaml.Content().as<FrameworkElement>());
    if (!repeater) return;
    if (watchedRepeater.get() != repeater) {
        if (auto previous = watchedRepeater.get()) previous.LayoutUpdated(layoutToken);
        watchedRepeater = winrt::make_weak(repeater);
        layoutToken = repeater.LayoutUpdated([](auto&&, auto&&) {
            // A second Arrange inside LayoutUpdated can cause a XAML layout
            // cycle. Coalesce notifications and update transforms after dispatch.
            if (!layoutTimer && !g_unloading) {
                layoutTimer = SetTimer(nullptr, 0, 30, [](HWND, UINT, UINT_PTR id, DWORD) {
                    KillTimer(nullptr, id);
                    layoutTimer = 0;
                    try {
                        if (auto element = watchedRepeater.get()) RefineLayout(element);
                    } catch (const winrt::hresult_error&) { /* Detached visual. */ }
                });
            }
        });
    }
    RefineLayout(repeater);
}

// On a cold Explorer start Wh_ModAfterInit can precede Shell_TrayWnd.
// The first group-model callback on its UI thread arms the same watcher.
void EnsureLayoutWatcher() {
    if (refreshTimer || g_unloading || !g_settings.experimentalPinnedZones) return;
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!tray || GetWindowThreadProcessId(tray, nullptr) != GetCurrentThreadId()) return;
    refreshTimer = SetTimer(nullptr, 0, 1000, [](HWND, UINT, UINT_PTR, DWORD) {
        try { RefreshCompanion(); } catch (const winrt::hresult_error&) {}
    });
}

void ApplySettingsFromTaskbarThread() {
    if (!g_unloading && g_settings.experimentalPinnedZones) {
        EnsureLayoutWatcher();
        try { RefreshCompanion(); } catch (const winrt::hresult_error&) {}
    } else {
        if (refreshTimer) KillTimer(nullptr, std::exchange(refreshTimer, 0));
        if (layoutTimer) KillTimer(nullptr, std::exchange(layoutTimer, 0));
        if (auto r = watchedRepeater.get()) {
            r.LayoutUpdated(layoutToken);
            r.InvalidateMeasure();
            r.InvalidateArrange();
        }
        for (auto& [key, offset] : offsets) ResetOffset(offset);
        offsets.clear();
        watchedRepeater = {};
        RestoreWidget();
        RemovePinnedDivider();
        for (auto& [key, visual] : g_zoneVisuals) RestoreZoneVisual(visual);
        g_zoneVisuals.clear();
    }
    // Touch a registry value to trigger a watcher for the settings.
    constexpr WCHAR kTempValueName[] = L"_temp_windhawk_" WH_MOD_ID;
    HKEY hSubKey;
    LONG result = RegOpenKeyEx(
        HKEY_CURRENT_USER,
        LR"(SOFTWARE\Microsoft\Windows\CurrentVersion\Explorer\Advanced)", 0,
        KEY_WRITE, &hSubKey);
    if (result == ERROR_SUCCESS) {
        if (RegSetValueEx(hSubKey, kTempValueName, 0, REG_SZ, (const BYTE*)L"",
                          sizeof(WCHAR)) != ERROR_SUCCESS) {
            Wh_Log(L"Failed to create temp value");
        } else if (RegDeleteValue(hSubKey, kTempValueName) != ERROR_SUCCESS) {
            Wh_Log(L"Failed to remove temp value");
        }

        RegCloseKey(hSubKey);
    } else {
        Wh_Log(L"Failed to open subkey: %d", result);
    }
}

FrameworkElement TaskListButtonElement(void* pThis) {
    FrameworkElement element = nullptr;
    ((IUnknown*)pThis + 3)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(element));
    return element;
}

bool ShowWindowGroup(const std::wstring& key, POINT anchor) {
    if (!g_settings.experimentalPinnedZones || g_unloading) return false;
    auto group = g_centerGroups.find(key);
    if (group == g_centerGroups.end()) return false;

    const auto members = group->second;
    std::vector<std::size_t> available;
    HMENU menu = CreatePopupMenu();
    if (!menu) return false;
    for (std::size_t i = 0; i < members.size(); ++i) {
        const HWND window = GetTaskWindow(members[i]);
        if (!window) continue;
        std::wstring label(512, L'\0');
        label.resize(GetWindowTextW(window, label.data(), static_cast<int>(label.size())));
        if (label.empty()) label = L"Window";
        for (std::size_t offset = 0;
             (offset = label.find_first_of(L"&\t", offset)) != std::wstring::npos;
             ++offset) {
            if (label[offset] == L'&') label.insert(++offset, 1, L'&');
            else label[offset] = L' ';
        }
        available.push_back(i);
        AppendMenuW(menu, MF_STRING, available.size(), label.c_str());
    }
    HWND taskbar = FindCurrentProcessTaskbarWnd();
    if (!taskbar || available.size() < 2) {
        DestroyMenu(menu);
        return false;
    }
    SetForegroundWindow(taskbar);
    const auto choice = TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_NONOTIFY |
                                               TPM_BOTTOMALIGN | TPM_LEFTALIGN,
                                         anchor.x, anchor.y, taskbar, nullptr);
    DestroyMenu(menu);
    PostMessage(taskbar, WM_NULL, 0, 0);
    if (choice > 0 && static_cast<std::size_t>(choice) <= available.size()) {
        if (HWND window = GetTaskWindow(members[available[choice - 1]])) {
            if (IsIconic(window)) ShowWindowAsync(window, SW_RESTORE);
            SetForegroundWindow(window);
        }
    }
    return true;
}

bool WINAPI TaskListButtonInvokeHook(void* self, void const* point, UINT64 key) {
    if (!g_centerGroups.empty() && g_settings.experimentalPinnedZones && !g_unloading) {
        if (auto element = TaskListButtonElement(self)) {
            POINT cursor{};
            GetCursorPos(&cursor);
            if (ShowWindowGroup(std::wstring(GetButtonKey(element)), cursor)) return true;
        }
    }
    return g_invokeButtonOriginal(self, point, key);
}

using RegGetValueW_t = decltype(&RegGetValueW);
RegGetValueW_t RegGetValueW_Original;
LONG WINAPI RegGetValueW_Hook(HKEY hkey,
                              LPCWSTR lpSubKey,
                              LPCWSTR lpValue,
                              DWORD dwFlags,
                              LPDWORD pdwType,
                              PVOID pvData,
                              LPDWORD pcbData) {
    LONG ret = RegGetValueW_Original(hkey, lpSubKey, lpValue, dwFlags, pdwType,
                                     pvData, pcbData);

    if (hkey == HKEY_CURRENT_USER && lpSubKey &&
        _wcsicmp(
            lpSubKey,
            LR"(SOFTWARE\Microsoft\Windows\CurrentVersion\Explorer\Advanced)") ==
            0 &&
        lpValue &&
        dwFlags == RRF_RT_REG_DWORD && pvData && pcbData &&
        *pcbData == sizeof(DWORD)) {
        const bool alignment = _wcsicmp(lpValue, L"TaskbarAl") == 0;
        const bool groupMode = g_settings.experimentalPinnedZones && g_invokeButtonOriginal &&
                               _wcsicmp(lpValue, L"TaskbarGlomLevel") == 0;
        if (!g_unloading && (alignment || groupMode)) {
            *(DWORD*)pvData = alignment ? 0 : 2;
            if (pdwType) *pdwType = REG_DWORD;
            return ERROR_SUCCESS;
        }
    }

    return ret;
}

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::WindowsUdk::UI::Shell::implementation::TaskGroup,struct winrt::WindowsUdk::UI::Shell::ITaskGroup>::get_IsPinned(bool *))"},
            &g_getNativeGroupPinned, nullptr, true,
        },
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CSecondaryTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
            &CSecondaryTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
    };

    if (!HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

bool HookTaskbarViewDllSymbols(HMODULE module) {
    // Taskbar.View.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] =  //
        {
            {
                {LR"(public: bool __cdecl winrt::Taskbar::implementation::TaskListButton::Invoke(struct winrt::Windows::UI::Input::PointerPoint const &,class std::optional<enum winrt::Windows::System::VirtualKey>))"},
                &g_invokeButtonOriginal, TaskListButtonInvokeHook, true,
            },
            {
                {LR"(const winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Taskbar::ITaskbarFrame>::`vftable')"},
                &g_frameInterfaceVtable, nullptr, true,
            },
            {
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Taskbar::ITaskbarFrame>::get_ItemsSource(void * *))"},
                &g_getFrameItemsSource, nullptr, true,
            },
            {
                {LR"(const winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListGroupViewModel,struct winrt::Taskbar::ITaskbarItemViewModel>::`vftable')"},
                &g_groupModel.keyInterfaceVtable, nullptr, true,
            },
            {
                {LR"(const winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListWindowViewModel,struct winrt::Taskbar::ITaskbarItemViewModel>::`vftable')"},
                &g_windowModel.keyInterfaceVtable, nullptr, true,
            },
            {
                {LR"(const winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListWindowViewModel,struct winrt::Taskbar::ITaskListWindowViewModel>::`vftable')"},
                &g_windowModelInterfaceVtable, nullptr, true,
            },
            {
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListWindowViewModel,struct winrt::Taskbar::ITaskListWindowViewModel>::get_TaskItem(void * *))"},
                &g_getWindowModelTaskItem, nullptr, true,
            },
            {
                {LR"(const winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListGroupViewModel,struct winrt::Taskbar::ITaskbarAppItemViewModel>::`vftable')"},
                &g_groupModel.appInterfaceVtable, nullptr, true,
            },
            {
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListGroupViewModel,struct winrt::Taskbar::ITaskbarAppItemViewModel>::get_TaskGroup(void * *))"},
                &g_groupModel.getTaskGroup, nullptr, true,
            },
            {
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListGroupViewModel,struct winrt::Taskbar::ITaskbarItemViewModel>::get_Key(void * *))"},
                &g_groupModel.getKey, GroupModelGetKeyHook, true,
            },
            {
                {LR"(const winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListWindowViewModel,struct winrt::Taskbar::ITaskbarAppItemViewModel>::`vftable')"},
                &g_windowModel.appInterfaceVtable, nullptr, true,
            },
            {
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListWindowViewModel,struct winrt::Taskbar::ITaskbarAppItemViewModel>::get_TaskGroup(void * *))"},
                &g_windowModel.getTaskGroup, nullptr, true,
            },
            {
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListWindowViewModel,struct winrt::Taskbar::ITaskbarItemViewModel>::get_Key(void * *))"},
                &g_windowModel.getKey, WindowModelGetKeyHook, true,
            },
            {
                {LR"(const winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Taskbar::ITaskbarButton>::`vftable')"},
                &g_buttonInterfaceVtable, nullptr, true,
            },
            {
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Taskbar::ITaskbarButton>::get_Key(void * *))"},
                &g_getButtonKey, nullptr, true,
            },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }

    return module;
}

void HandleLoadedModuleIfTaskbarView(HMODULE module, LPCWSTR lpLibFileName) {
    if (!g_taskbarViewDllLoaded && GetTaskbarViewModuleHandle() == module &&
        !g_taskbarViewDllLoaded.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        if (HookTaskbarViewDllSymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module) {
        HandleLoadedModuleIfTaskbarView(module, lpLibFileName);
    }

    return module;
}

void LoadSettings() {
    g_settings.experimentalPinnedZones = Wh_GetIntSetting(L"experimentalPinnedZones");
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    if (!HookTaskbarDllSymbols()) {
        return FALSE;
    }

    if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
        g_taskbarViewDllLoaded = true;
        if (!HookTaskbarViewDllSymbols(taskbarViewModule)) {
            return FALSE;
        }
    } else {
        Wh_Log(L"Taskbar view module not loaded yet");

        HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
        auto pKernelBaseLoadLibraryExW =
            (decltype(&LoadLibraryExW))GetProcAddress(kernelBaseModule,
                                                      "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                       LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
    auto pKernelBaseRegGetValueW = (decltype(&RegGetValueW))GetProcAddress(
        kernelBaseModule, "RegGetValueW");
    WindhawkUtils::SetFunctionHook(pKernelBaseRegGetValueW, RegGetValueW_Hook,
                                   &RegGetValueW_Original);

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (!g_taskbarViewDllLoaded) {
        if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
            if (!g_taskbarViewDllLoaded.exchange(true)) {
                Wh_Log(L"Got Taskbar.View.dll");

                if (HookTaskbarViewDllSymbols(taskbarViewModule)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd) {
        ApplySettings(hTaskbarWnd);
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");

    g_unloading = true;

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd) {
        ApplySettings(hTaskbarWnd);
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    LoadSettings();

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd) {
        ApplySettings(hTaskbarWnd);
    }
}

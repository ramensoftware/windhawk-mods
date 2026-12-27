// ==WindhawkMod==
// @id              vertical-taskbar-launcher-grid
// @name            Vertical Taskbar Multi-Column App Grid & Compact Tray
// @description     Multi-column grid for Start and pinned app launchers at the top of the vertical taskbar, 1-column clean stacked windows below, and compact tray icons
// @version         1.0.0
// @author          Makstuff
// @github          https://github.com/Makstuff
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lole32 -loleaut32 -lruntimeobject -lversion
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Vertical Taskbar Multi-Column App Grid & Compact Tray

Thanks to AI I finally put together my dream taskbar configuration. It has
multiple columns for app buttons at the top, one window stack and a compressed
tray area. Code is a vibecoded mess of course, but at least everything looks
perfect to me from the outside, drag and drop is fully working and it is
customizable by a set of options.

![Vertical Taskbar Multi-Column App Grid & Compact Tray](https://raw.githubusercontent.com/Makstuff/windhawk_vertical_taskbar/main/screenshot.png)

## Features

1. **Multi-Column Launcher Grid at the Top**: Places the **Start** button in the
   top-left cell `(row 0, col 0)`, followed by pinned app launcher buttons
   flowing across multiple columns (4 by default, configurable `1-8`). Text
   labels are hidden inside the grid so each icon is centered in its cell, with
   configurable outer top/bottom/left/right gaps while keeping edge and corner
   click hitboxes flush to the screen edges.
2. **1-Column Stacked Windows Below**: All open/running window buttons stay in
   a single full-width column directly below the launcher grid, keeping their
   window icons and titles while cleanly hiding the side running/progress
   indicator bars (configurable). The vertical space saved by the multi-column
   launcher grid is reclaimed so more open windows fit before overflow triggers.
3. **Compact System Tray Icons**: Packs vertical taskbar tray icons into 6
   columns per row by default (configurable `1-10`) with reduced vertical row
   spacing.

## Recommended pairing

* Works cleanly with **Disable grouping on the taskbar** (`taskbar-grouping`)
  set to **Pinned items remain in place** (`keepInPlace`), so pinned launcher
  icons remain in the multi-column grid while running windows appear in the
  1-column stack below.
* If you previously used **Taskbar tray icon spacing and grid**, disable it or
  set **Customize tray icons** to `false` in this mod to avoid conflicts.

## Notes

* Designed for Windows 11 builds with the **native vertical taskbar** (e.g.
  26H2 / build 26300+). Horizontal taskbars are left untouched.
* Disabling the mod restores all modified button panels, repeater margins, and
  tray icon spacing/columns.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- launcherColumns: 4
  $name: Launcher grid columns
  $description: >-
    Number of columns for the Start button and pinned app start buttons at the
    top of the vertical taskbar (1-8). Default is 4.
- launcherRowHeight: 38
  $name: Launcher grid row height
  $description: >-
    Height in pixels for each row in the launcher grid (24-80). Set to 0 to use
    the fallback compact row height (42 px). Default is 38.
- gridTopGap: 0
  $name: Launcher grid top gap
  $description: >-
    Visual outer space in pixels at the top edge of the launcher icon block
    (0-32). Icons move inward while click hitboxes remain flush to the top edge.
    Default is 0.
- gridBottomGap: 6
  $name: Launcher grid bottom gap
  $description: >-
    Vertical gap in pixels below the launcher grid, between the icon block and
    the 1-column stack of open windows below (0-32). Default is 6.
- gridLeftGap: 3
  $name: Launcher grid left gap
  $description: >-
    Visual outer space in pixels at the left edge of the launcher icon block
    (0-32). Icons move inward while click hitboxes remain flush to the left
    edge. Default is 3.
- gridRightGap: 6
  $name: Launcher grid right gap
  $description: >-
    Visual outer space in pixels at the right edge of the launcher icon block
    (0-32). Icons move inward while click hitboxes remain flush to the right
    edge. Default is 6.
- includeSystemButtonsInGrid: true
  $name: Include compact system buttons in grid
  $description: >-
    Include other compact top system icon buttons (such as Task View or an
    icon-only Search button) in the launcher grid right after Start.
- hideWindowIndicators: true
  $name: Hide window indicator & progress bars
  $description: >-
    Remove the small side running-state handle bars and app progress bars from
    taskbar buttons on the vertical taskbar.
- customizeTrayIcons: true
  $name: Customize tray icons
  $description: >-
    Arrange notification area (system tray) icons on the vertical taskbar into a
    compact multi-column grid with reduced spacing.
- trayIconsPerRow: 6
  $name: Tray icons per row
  $description: >-
    Target number of tray icons per row on the vertical taskbar (1-10).
    Default is 6.
- trayRowHeight: 26
  $name: Tray icon row height
  $description: >-
    Height in pixels of each tray icon row on the vertical taskbar (16-64).
    Windows 11 default is 44. Default is 26.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <functional>
#include <limits>
#include <list>
#include <optional>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

// The taskbar items are hosted in a WinUI 2 ItemsRepeater.
#define WH_WINRT_WINUI2
#include <winrt/Microsoft.UI.Xaml.Controls.h>

using namespace winrt::Windows::UI::Xaml;

struct Settings {
    std::atomic<int> launcherColumns{4};
    std::atomic<int> launcherRowHeight{38};
    std::atomic<int> gridTopGap{0};
    std::atomic<int> gridBottomGap{6};
    std::atomic<int> gridLeftGap{3};
    std::atomic<int> gridRightGap{6};
    std::atomic<bool> includeSystemButtonsInGrid{true};
    std::atomic<bool> hideWindowIndicators{true};
    std::atomic<bool> customizeTrayIcons{true};
    std::atomic<int> trayIconsPerRow{6};
    std::atomic<int> trayRowHeight{26};
};

Settings g_settings;

std::atomic<bool> g_taskbarViewDllLoaded{false};
std::atomic<bool> g_systemTrayModuleHooked{false};
std::atomic<bool> g_unloading{false};

class ScopedFlag {
   public:
    explicit ScopedFlag(bool* flag) : m_flag(flag) { *m_flag = true; }
    ~ScopedFlag() { *m_flag = false; }

    ScopedFlag(const ScopedFlag&) = delete;
    ScopedFlag& operator=(const ScopedFlag&) = delete;

   private:
    bool* m_flag;
};

// State stored strictly with weak_ref and [[clang::no_destroy]] so no strong
// WinRT UI references are ever released from global destructors at exit.

struct SavedColumnGridState {
    winrt::weak_ref<Controls::Grid> grid;
    bool savedCol0Width = false;
    GridLength col0Width{};
    bool savedCol1Width = false;
    GridLength col1Width{};
};

struct SavedGridItemState {
    winrt::weak_ref<FrameworkElement> item;
    bool addedCtrlBg = false;

    winrt::weak_ref<Controls::Grid> rootPanel;
    SavedColumnGridState rootGridState;
    bool addedRootBg = false;
    bool modifiedRootWidth = false;

    bool hasInnerGrid = false;
    bool checkedInnerGrid = false;
    SavedColumnGridState innerGridState;

    bool scannedLabels = false;
    std::vector<winrt::weak_ref<FrameworkElement>> collapsedLabels;
    std::vector<winrt::weak_ref<UIElement>> translatedChildren;
    float appliedVisualTx = 0.0f;
    float appliedVisualTy = 0.0f;
    bool modifiedInnerMaxHeight = false;
    bool modifiedDragDropProps = false;
    bool origCanDrag = false;
    bool origAllowDrop = false;

    bool savedItemBoxProps = false;
    Thickness origItemMargin{};
    Thickness origItemPadding{};
    double origItemMinWidth = 0.0;
    double origItemMinHeight = 0.0;

    bool savedRootBoxProps = false;
    Thickness origRootMargin{};
    Thickness origRootPadding{};
    double origRootHeight = std::numeric_limits<double>::quiet_NaN();
    double origRootMinWidth = 0.0;
    double origRootMinHeight = 0.0;
    bool pendingBoxNormalize = false;

    winrt::weak_ref<Controls::ToolTip> modifiedToolTip;
    Controls::Primitives::PlacementMode origToolTipPlacement{
        Controls::Primitives::PlacementMode::Top};
    bool hasOrigPlacementRect = false;
    winrt::Windows::Foundation::Rect origPlacementRect{};
    double origToolTipHorizOffset = 0.0;
    float toolTipExtraGap = 0.0f;
};

struct ClippedButtonIndicators {
    winrt::weak_ref<FrameworkElement> button{};
    winrt::weak_ref<UIElement> runningIndicator{};
    winrt::weak_ref<UIElement> progressIndicator{};
    void* implPtr = nullptr;
    bool hiddenComposition = false;
};

struct ArrangedItem {
    winrt::weak_ref<FrameworkElement> element;
    winrt::Windows::Foundation::Rect rect{};
    float layoutWidth = 0;
};

struct TaskbarState {
    winrt::weak_ref<XamlRoot> xamlRoot{};
    bool vertical = false;
    bool dockedRight = false;
    int marginChangesInARow = 0;
    bool startAligned = false;
    uint64_t startAlignSig = 0;
    int startAlignAttempts = 0;
};

struct RunningButtonState {
    winrt::weak_ref<FrameworkElement> element;
    bool running = false;
};

struct PlannedPlacement {
    winrt::weak_ref<FrameworkElement> element;
    winrt::Windows::Foundation::Rect rect{};
    bool isGridItem = false;
    bool isSystemTrayItem = false;
    bool isWidgetItem = false;
    int gridIndex = -1;
    int stackIndex = -1;
};

struct LayoutPassPlan {
    bool evaluated = false;
    bool active = false;
    bool changedMargin = false;
    TaskbarState* taskbarState = nullptr;
    float layoutWidth = 0;
    float layoutHeight = 0;
    float topOffset = 0;
    bool hasStartButton = false;
    float nativeGridItemHeight = 44.0f;
    float gridRowHeight = 42.0f;
    float gridBottomY = 0;
    int cols = 3;
    int gridItemCount = 0;
    int stackItemCount = 0;
    int draggableStackCount = 0;
    int draggedGridIndex = -1;
    int draggedStackIndex = -1;
    double visibleLength = 0;
    std::vector<float> colX;
    std::vector<float> colW;
    std::vector<float> hitX;
    std::vector<float> hitW;
    std::vector<float> stackSlotY;
    std::vector<float> stackSlotH;
    std::unordered_map<void*, PlannedPlacement> items;
    winrt::weak_ref<FrameworkElement> repeater{};
    winrt::weak_ref<FrameworkElement> startItem{};
    struct PeerSample {
        winrt::weak_ref<FrameworkElement> element{};
        float visX = 0.0f;
        float visY = 0.0f;
        float visW = 0.0f;
    };
    std::vector<PeerSample> peerSamples;
    float leftPad = 0.0f;
    float rightPad = 0.0f;

    void Reset() {
        evaluated = false;
        active = false;
        changedMargin = false;
        taskbarState = nullptr;
        layoutWidth = 0;
        layoutHeight = 0;
        topOffset = 0;
        hasStartButton = false;
        nativeGridItemHeight = 44.0f;
        gridRowHeight = 42.0f;
        gridBottomY = 0;
        cols = 3;
        gridItemCount = 0;
        stackItemCount = 0;
        draggableStackCount = 0;
        draggedGridIndex = -1;
        draggedStackIndex = -1;
        visibleLength = 0;
        colX.clear();
        colW.clear();
        hitX.clear();
        hitW.clear();
        stackSlotY.clear();
        stackSlotH.clear();
        items.clear();
        repeater = nullptr;
        startItem = nullptr;
        peerSamples.clear();
        leftPad = 0.0f;
        rightPad = 0.0f;
    }
};

struct DragItemInfo {
    bool isGrid = false;
    bool isWindow = false;
    int gridSlot = 0;
    float visualY = 0.0f;
    float visualH = 44.0f;
};

struct DragState {
    bool active = false;
    bool isGridItem = false;
    void* draggedElementAbi = nullptr;
    bool hasStartBoundsVirtualY = false;
    bool hasPointerPos = false;
    float startBoundsVirtualY = 0;
    float currentPointerVirtualY = 0;
    float currentPointerY = 0;
    float startButtonX = 0;
    float topOffset = 0;
    float leftPadding = 0;
    float rightPadding = 0;
    float gridRowHeight = 42.0f;
    float gridBottomY = 0;
    float maxWindowBottomY = 0;
    float layoutWidth = 160.0f;
    int cols = 3;
    int gridItemCount = 0;
    bool hasStartButton = false;
    int draggedGridSlot = -1;
    int lastPreviewTarget = -1;
    int draggedStackIdx = -1;
    int confirmedWindowTargetIdx = -1;
    bool hasLastWindowDragY = false;
    float lastWindowDragY = 0.0f;
    int lastWindowDirection = 0;
    struct WindowSlot {
        float y = 0.0f;
        float h = 44.0f;
    };
    std::vector<WindowSlot> windowSlots;
    std::vector<DragItemInfo> byRepeaterIndex;
};

using FrameworkElementLoadedEventRevoker = winrt::impl::event_revoker<
    IFrameworkElement,
    &winrt::impl::abi<IFrameworkElement>::type::remove_Loaded>;

[[clang::no_destroy]] std::unordered_map<void*, SavedGridItemState>
    g_modifiedItems;
[[clang::no_destroy]] std::unordered_map<void*, ClippedButtonIndicators>
    g_buttonIndicators;
[[clang::no_destroy]] std::unordered_map<void*, ArrangedItem> g_arrangedItems;
[[clang::no_destroy]] std::unordered_map<void*, TaskbarState> g_taskbarStates;
[[clang::no_destroy]] std::unordered_map<void*, RunningButtonState>
    g_lastRunningStates;
[[clang::no_destroy]] std::optional<
    std::list<FrameworkElementLoadedEventRevoker>>
    g_trayAutoRevokerList{std::in_place};

thread_local bool g_inArrangeOverride = false;
thread_local winrt::Windows::Foundation::Size g_layoutSize{};
thread_local LayoutPassPlan g_passPlan;
thread_local unsigned int g_arrangePassCounter = 0;

// Jump-list positioning (taskbar UI thread).
bool g_hasJumpListButtonBounds = false;
winrt::Windows::Foundation::Rect g_jumpListButtonBounds{};
bool g_inCTaskListWnd_ComputeJumpViewPosition = false;

// Drag-and-drop state (taskbar UI thread; only one drag occurs at a time).
DragState g_dragState;
bool g_inDropPlaceholderCalculation = false;
bool g_placingDropPosition = false;

// XAML helpers.
bool IsSameSlot(winrt::Windows::Foundation::Rect a,
                winrt::Windows::Foundation::Rect b) {
    return std::abs(a.X - b.X) < 1.0f && std::abs(a.Y - b.Y) < 1.0f &&
           std::abs(a.Width - b.Width) < 1.0f &&
           std::abs(a.Height - b.Height) < 1.0f;
}

FrameworkElement EnumChildElements(
    FrameworkElement const& element,
    std::function<bool(FrameworkElement const&)> const& enumCallback) {
    if (!element) {
        return nullptr;
    }

    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            continue;
        }

        if (enumCallback(child)) {
            return child;
        }
    }

    return nullptr;
}

FrameworkElement FindChildByName(FrameworkElement const& element, PCWSTR name) {
    return EnumChildElements(element, [name](FrameworkElement const& child) {
        return child.Name() == name;
    });
}

FrameworkElement FindChildByClassName(FrameworkElement const& element,
                                      PCWSTR className) {
    return EnumChildElements(
        element, [className](FrameworkElement const& child) {
            return winrt::get_class_name(child) == className;
        });
}

FrameworkElement FindParentByName(FrameworkElement const& element,
                                  PCWSTR name) {
    auto parent = element;
    while (true) {
        parent = Media::VisualTreeHelper::GetParent(parent)
                     .try_as<FrameworkElement>();
        if (!parent) {
            return nullptr;
        }

        if (parent.Name() == name) {
            return parent;
        }
    }
}

FrameworkElement FindParentByClassName(FrameworkElement const& element,
                                       PCWSTR className) {
    auto parent = element;
    while (true) {
        parent = Media::VisualTreeHelper::GetParent(parent)
                     .try_as<FrameworkElement>();
        if (!parent) {
            return nullptr;
        }

        if (winrt::get_class_name(parent) == className) {
            return parent;
        }
    }
}

bool IsChildOfElementByClassName(FrameworkElement const& element,
                                 PCWSTR className) {
    return !!FindParentByClassName(element, className);
}

template <typename T>
T FindDescendant(DependencyObject const& element) {
    if (!element) {
        return nullptr;
    }

    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i);
        if (auto result = child.try_as<T>()) {
            return result;
        }

        if (auto result = FindDescendant<T>(child)) {
            return result;
        }
    }

    return nullptr;
}

FrameworkElement FindDescendantByName(DependencyObject const& element,
                                      PCWSTR name) {
    if (!element) {
        return nullptr;
    }

    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i);
        auto childElement = child.try_as<FrameworkElement>();
        if (childElement && childElement.Name() == name) {
            return childElement;
        }

        if (auto result = FindDescendantByName(child, name)) {
            return result;
        }
    }

    return nullptr;
}

bool IsCurrentVisualState(FrameworkElement const& element,
                          PCWSTR groupName,
                          PCWSTR stateName) {
    if (!element) {
        return false;
    }

    for (const auto& group :
         VisualStateManager::GetVisualStateGroups(element)) {
        if (group.Name() == groupName) {
            auto currentState = group.CurrentState();
            return currentState && currentState.Name() == stateName;
        }
    }

    return false;
}

bool GetBoundsInXamlRoot(UIElement const& uiElement,
                         winrt::Windows::Foundation::Rect* bounds) {
    auto element = uiElement.try_as<FrameworkElement>();
    auto xamlRoot = element ? element.XamlRoot() : nullptr;
    auto xamlRootContent = xamlRoot ? xamlRoot.Content() : nullptr;
    if (!xamlRootContent) {
        return false;
    }

    *bounds = element.TransformToVisual(xamlRootContent)
                  .TransformBounds(winrt::Windows::Foundation::Rect{
                      0, 0, static_cast<float>(element.ActualWidth()),
                      static_cast<float>(element.ActualHeight())});
    return true;
}

// Taskbar discovery helpers.
HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD dwProcessId = 0;
            WCHAR className[32]{};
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

FrameworkElement FindTaskbarFrame(FrameworkElement const& xamlRootContent) {
    if (!xamlRootContent) {
        return nullptr;
    }

    if (winrt::get_class_name(xamlRootContent) == L"Taskbar.TaskbarFrame") {
        return xamlRootContent;
    }

    return FindChildByClassName(xamlRootContent, L"Taskbar.TaskbarFrame");
}

bool QueryTaskbarDocking(FrameworkElement const& taskbarFrameElement,
                         bool* outDockedRight) {
    if (outDockedRight) {
        *outDockedRight = false;
    }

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
            if (name == L"DockedRight") {
                if (outDockedRight) {
                    *outDockedRight = true;
                }
                return true;
            }
            return name == L"DockedLeft";
        }
    }

    return false;
}

FrameworkElement FindTaskbarFrameRepeater(
    FrameworkElement const& xamlRootContent) {
    FrameworkElement child = FindTaskbarFrame(xamlRootContent);
    if (child && (child = FindChildByName(child, L"RootGrid")) &&
        (child = FindChildByName(child, L"TaskbarFrameRepeater"))) {
        return child;
    }

    return nullptr;
}

FrameworkElement FindSystemTrayFrame(FrameworkElement const& xamlRootContent) {
    if (!xamlRootContent) {
        return nullptr;
    }

    if (winrt::get_class_name(xamlRootContent) != L"Taskbar.TaskbarFrame") {
        if (auto direct = FindChildByClassName(xamlRootContent,
                                               L"SystemTray.SystemTrayFrame")) {
            return direct;
        }
    }

    auto repeater = FindTaskbarFrameRepeater(xamlRootContent);
    if (!repeater) {
        return nullptr;
    }

    FrameworkElement systemTrayFrame = nullptr;
    EnumChildElements(repeater, [&systemTrayFrame](FrameworkElement const& it) {
        if (winrt::get_class_name(it) != L"Taskbar.TaskbarExtensionElement") {
            return false;
        }

        auto extensionElement = it.try_as<Controls::ContentControl>();
        auto content =
            extensionElement
                ? extensionElement.Content().try_as<FrameworkElement>()
                : nullptr;
        if (!content ||
            winrt::get_class_name(content) != L"SystemTray.SystemTrayFrame") {
            return false;
        }

        systemTrayFrame = content;
        return true;
    });

    return systemTrayFrame;
}

// Item classification.
bool IsShownItem(
    winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater const& repeater,
    FrameworkElement const& item) {
    if (!item || item.Visibility() != Visibility::Visible) {
        return false;
    }

    return !repeater || repeater.GetElementIndex(item) >= 0;
}

FrameworkElement GetExtensionElementContent(FrameworkElement const& item) {
    if (winrt::get_class_name(item) != L"Taskbar.TaskbarExtensionElement") {
        return nullptr;
    }

    auto contentControl = item.try_as<Controls::ContentControl>();
    return contentControl ? contentControl.Content().try_as<FrameworkElement>()
                          : nullptr;
}

bool IsStartButton(FrameworkElement const& item) {
    if (winrt::get_class_name(item) != L"Taskbar.ExperienceToggleButton") {
        return false;
    }

    return Automation::AutomationProperties::GetAutomationId(item) ==
           L"StartButton";
}

Controls::Grid FindSearchBoxRootPanel(FrameworkElement const& item) {
    auto content = GetExtensionElementContent(item);
    if (!content || winrt::get_class_name(content) !=
                        L"SearchUx.SearchUI.SearchButtonControl") {
        return nullptr;
    }

    FrameworkElement child = content;
    if ((child = FindChildByClassName(child, L"Windows.UI.Xaml.Controls.Grid")) &&
        (child = FindChildByClassName(child,
                                      L"SearchUx.SearchUI.SearchBoxButton")) &&
        (child = FindChildByName(child, L"SearchBoxButtonRootPanel"))) {
        return child.try_as<Controls::Grid>();
    }

    return nullptr;
}

bool IsOtherCompactSystemButton(FrameworkElement const& item) {
    auto className = winrt::get_class_name(item);
    if (className == L"Taskbar.ExperienceToggleButton") {
        auto id = Automation::AutomationProperties::GetAutomationId(item);
        return id != L"StartButton";
    }

    if (className == L"Taskbar.SearchBoxButton") {
        auto rootPanel =
            FindChildByName(item, L"ExperienceToggleButtonRootPanel");
        if (rootPanel && rootPanel.Margin() != Thickness{}) {
            return false;
        }
        return item.DesiredSize().Width <= 64.0f;
    }

    auto content = GetExtensionElementContent(item);
    if (!content) {
        return false;
    }

    auto contentClassName = winrt::get_class_name(content);
    if (contentClassName == L"ComposerTaskbarUX.SystemComposerEntryButton") {
        return true;
    }

    if (contentClassName == L"SearchUx.SearchUI.SearchButtonControl") {
        auto searchBoxPanel = FindSearchBoxRootPanel(item);
        if (searchBoxPanel && item.DesiredSize().Width > 64.0f) {
            return false;
        }
        return true;
    }

    return false;
}

bool IsTaskListButton(FrameworkElement const& item) {
    return winrt::get_class_name(item) == L"Taskbar.TaskListButton";
}

// Taskbar.View.dll symbol pointers used by helpers.
using TaskListButton_get_IsRunning_t = HRESULT(WINAPI*)(void* pThis,
                                                        bool* isRunning);
TaskListButton_get_IsRunning_t TaskListButton_get_IsRunning_Original = nullptr;

using TaskListButton_VoidMethod_t = void(WINAPI*)(void* pThis);
TaskListButton_VoidMethod_t TaskListButton_HideAllIndicators_Original = nullptr;
TaskListButton_VoidMethod_t TaskListButton_ShowAllIndicators_Original = nullptr;
TaskListButton_VoidMethod_t TaskListButton_InitializeRunningIndicator_Original =
    nullptr;
TaskListButton_VoidMethod_t TaskListButton_UpdateVisualStates_Original =
    nullptr;

FrameworkElement TaskListButtonElementFromImpl(void* pThis) {
    if (!pThis) {
        return nullptr;
    }

    FrameworkElement element = nullptr;
    reinterpret_cast<IUnknown*>(static_cast<void**>(pThis) + 3)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(element));
    return element;
}

void* TaskListButtonImplFromElement(FrameworkElement const& button) {
    if (!button || !IsTaskListButton(button)) {
        return nullptr;
    }

    auto unk = button.try_as<winrt::Windows::Foundation::IUnknown>();
    void* unkAbi = winrt::get_abi(unk);
    if (!unkAbi) {
        return nullptr;
    }

    void* candidate = static_cast<void**>(unkAbi) - 3;
    if (TaskListButtonElementFromImpl(candidate) == button) {
        return candidate;
    }
    return nullptr;
}

bool IsButtonRunning(FrameworkElement const& taskListButton) {
    if (!TaskListButton_get_IsRunning_Original) {
        return true;
    }

    bool running = true;
    HRESULT hr = TaskListButton_get_IsRunning_Original(
        winrt::get_abi(
            taskListButton.as<winrt::Windows::Foundation::IUnknown>()),
        &running);
    return SUCCEEDED(hr) ? running : true;
}

// Compact centered icon styling for 3-column grid buttons.
Controls::Grid GetItemRootPanel(FrameworkElement const& item) {
    if (!item) {
        return nullptr;
    }

    if (auto panel =
            FindChildByName(item, L"IconPanel").try_as<Controls::Grid>()) {
        return panel;
    }

    if (auto panel = FindChildByName(item, L"ExperienceToggleButtonRootPanel")
                         .try_as<Controls::Grid>()) {
        return panel;
    }

    if (Media::VisualTreeHelper::GetChildrenCount(item) > 0) {
        if (auto firstChild = Media::VisualTreeHelper::GetChild(item, 0)
                                  .try_as<Controls::Grid>()) {
            return firstChild;
        }
    }

    return nullptr;
}

float GetEffectiveGridRowHeight() {
    int configured = g_settings.launcherRowHeight.load();
    return configured > 0 ? static_cast<float>(configured) : 42.0f;
}

void RestoreColumnGridState(SavedColumnGridState& gs) {
    auto grid = gs.grid.get();
    if (!grid) {
        return;
    }

    grid.ClearValue(FrameworkElement::MaxWidthProperty());

    auto cols = grid.ColumnDefinitions();
    if (cols.Size() >= 1) {
        auto col0 = cols.GetAt(0);
        col0.ClearValue(Controls::ColumnDefinition::MinWidthProperty());
        col0.ClearValue(Controls::ColumnDefinition::MaxWidthProperty());
        if (gs.savedCol0Width) {
            col0.Width(gs.col0Width);
        }
    }
    if (cols.Size() >= 2) {
        auto col1 = cols.GetAt(1);
        col1.ClearValue(Controls::ColumnDefinition::MinWidthProperty());
        col1.ClearValue(Controls::ColumnDefinition::MaxWidthProperty());
        if (gs.savedCol1Width) {
            col1.Width(gs.col1Width);
        }
    }
}

void RestoreGridItemState(SavedGridItemState& state) {
    if (auto item = state.item.get()) {
        if (state.addedCtrlBg) {
            if (auto ctrl = item.try_as<Controls::Control>()) {
                ctrl.ClearValue(Controls::Control::BackgroundProperty());
            }
        }
        if (state.modifiedDragDropProps) {
            item.CanDrag(state.origCanDrag);
            item.AllowDrop(state.origAllowDrop);
        }
        if (state.savedItemBoxProps) {
            item.Margin(state.origItemMargin);
            item.MinWidth(state.origItemMinWidth);
            item.MinHeight(state.origItemMinHeight);
            if (auto ctrl = item.try_as<Controls::Control>()) {
                ctrl.Padding(state.origItemPadding);
            }
        }
    }

    if (auto rootPanel = state.rootPanel.get()) {
        RestoreColumnGridState(state.rootGridState);
        if (state.addedRootBg) {
            rootPanel.ClearValue(Controls::Panel::BackgroundProperty());
        }
        if (state.modifiedRootWidth) {
            rootPanel.ClearValue(FrameworkElement::WidthProperty());
        }
        if (state.savedRootBoxProps) {
            rootPanel.Margin(state.origRootMargin);
            rootPanel.Padding(state.origRootPadding);
            rootPanel.MinWidth(state.origRootMinWidth);
            rootPanel.MinHeight(state.origRootMinHeight);
            if (std::isnan(state.origRootHeight)) {
                rootPanel.ClearValue(FrameworkElement::HeightProperty());
            } else {
                rootPanel.Height(state.origRootHeight);
            }
        }
    }

    if (state.hasInnerGrid) {
        RestoreColumnGridState(state.innerGridState);
        if (state.modifiedInnerMaxHeight) {
            if (auto innerGrid = state.innerGridState.grid.get()) {
                innerGrid.ClearValue(FrameworkElement::MaxHeightProperty());
            }
        }
    }

    for (auto const& childWeak : state.translatedChildren) {
        if (auto child = childWeak.get()) {
            auto t = child.Translation();
            if (t.x != 0.0f || t.y != 0.0f) {
                t.x = 0.0f;
                t.y = 0.0f;
                child.Translation(t);
            }
        }
    }

    for (auto const& labelWeak : state.collapsedLabels) {
        if (auto label = labelWeak.get()) {
            label.ClearValue(UIElement::VisibilityProperty());
        }
    }

    if (auto toolTip = state.modifiedToolTip.get()) {
        toolTip.Placement(state.origToolTipPlacement);
        toolTip.HorizontalOffset(state.origToolTipHorizOffset);
        if (state.hasOrigPlacementRect) {
            toolTip.PlacementRect(state.origPlacementRect);
        } else {
            toolTip.PlacementRect(nullptr);
        }
    }
}

void RestoreItemPanelStyle(FrameworkElement const& item) {
    if (!item) {
        return;
    }

    void* itemAbi = winrt::get_abi(item);
    auto it = g_modifiedItems.find(itemAbi);
    if (it != g_modifiedItems.end()) {
        RestoreGridItemState(it->second);
        g_modifiedItems.erase(it);
    }
}

void RestoreAllModifiedPanels() {
    for (auto& [abi, state] : g_modifiedItems) {
        RestoreGridItemState(state);
    }
    g_modifiedItems.clear();
}

// Hides RunningIndicator and ProgressIndicator at the render/composition layer
// (Opacity=0 + ScaleTransform(0,0) + empty Clip) with zero Measure/Arrange
// invalidation or layout-cycle risk.
void ApplyHiddenIndicatorStyle(UIElement const& element) {
    if (!element) {
        return;
    }

    if (element.Opacity() != 0.0) {
        element.Opacity(0.0);
    }

    auto scale = element.RenderTransform().try_as<Media::ScaleTransform>();
    if (!scale || scale.ScaleX() != 0.0 || scale.ScaleY() != 0.0) {
        Media::ScaleTransform zeroScale;
        zeroScale.ScaleX(0.0);
        zeroScale.ScaleY(0.0);
        element.RenderTransform(zeroScale);
    }

    if (!element.Clip()) {
        Media::RectangleGeometry emptyClip;
        emptyClip.Rect(winrt::Windows::Foundation::Rect{0.0f, 0.0f, 0.0f, 0.0f});
        element.Clip(emptyClip);
    }
}

void RestoreClippedIndicatorState(ClippedButtonIndicators& entry) {
    auto restoreOne = [](UIElement const& el) {
        if (!el) {
            return;
        }
        el.ClearValue(UIElement::OpacityProperty());
        el.ClearValue(UIElement::RenderTransformProperty());
        el.ClearValue(UIElement::ClipProperty());
    };
    restoreOne(entry.runningIndicator.get());
    restoreOne(entry.progressIndicator.get());

    if (entry.button.get() && entry.implPtr) {
        if (TaskListButton_ShowAllIndicators_Original) {
            TaskListButton_ShowAllIndicators_Original(entry.implPtr);
        }
        if (TaskListButton_UpdateVisualStates_Original) {
            TaskListButton_UpdateVisualStates_Original(entry.implPtr);
        }
    }
}

void RestoreAllButtonIndicators() {
    for (auto& [abi, entry] : g_buttonIndicators) {
        RestoreClippedIndicatorState(entry);
    }
    g_buttonIndicators.clear();
}

UIElement FindProgressBarDescendant(DependencyObject const& element) {
    if (!element) {
        return nullptr;
    }

    int count = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i);
        if (auto ui = child.try_as<UIElement>()) {
            winrt::hstring cls = winrt::get_class_name(ui);
            std::wstring_view clsView = cls;
            if (clsView == L"Microsoft.UI.Xaml.Controls.ProgressBar" ||
                clsView == L"Windows.UI.Xaml.Controls.ProgressBar") {
                return ui;
            }
            if (auto fe = ui.try_as<FrameworkElement>()) {
                if (fe.Name() == L"ProgressIndicator") {
                    return ui;
                }
            }
        }
        if (auto found = FindProgressBarDescendant(child)) {
            return found;
        }
    }

    return nullptr;
}

void SyncTaskListButtonIndicators(FrameworkElement const& button,
                                  bool rescan,
                                  void* knownImpl = nullptr) {
    if (!button) {
        return;
    }

    void* abi = winrt::get_abi(button);
    if (g_unloading || !g_settings.hideWindowIndicators.load()) {
        auto it = g_buttonIndicators.find(abi);
        if (it != g_buttonIndicators.end()) {
            RestoreClippedIndicatorState(it->second);
            g_buttonIndicators.erase(it);
        }
        return;
    }

    auto [it, inserted] =
        g_buttonIndicators.emplace(abi, ClippedButtonIndicators{});
    ClippedButtonIndicators& entry = it->second;
    if (inserted || entry.button.get() != button) {
        entry = ClippedButtonIndicators{.button = winrt::make_weak(button)};
        rescan = true;
    }

    if (knownImpl) {
        entry.implPtr = knownImpl;
    } else if (!entry.implPtr) {
        entry.implPtr = TaskListButtonImplFromElement(button);
    }

    if (entry.implPtr && TaskListButton_HideAllIndicators_Original &&
        (rescan || !entry.hiddenComposition)) {
        TaskListButton_HideAllIndicators_Original(entry.implPtr);
        entry.hiddenComposition = true;
    }

    // In compiled XBF XAML (TaskbarResources), RunningIndicator (the sole
    // Shapes::Rectangle inside TaskListButton) and ProgressBar are wired via
    // x:ConnectionId and have empty runtime .Name(), so match by XAML type.
    UIElement ri = entry.runningIndicator.get();
    if (!ri && (rescan || IsButtonRunning(button))) {
        UIElement found = FindDescendant<Shapes::Rectangle>(button);
        if (!found) {
            found = FindDescendantByName(button, L"RunningIndicator");
        }
        if (found) {
            ri = found;
            entry.runningIndicator = winrt::make_weak(ri);
        }
    }

    UIElement pi = entry.progressIndicator.get();
    if (!pi && (rescan || IsButtonRunning(button))) {
        if (auto found = FindProgressBarDescendant(button)) {
            pi = found;
            entry.progressIndicator = winrt::make_weak(pi);
        }
    }

    ApplyHiddenIndicatorStyle(ri);
    ApplyHiddenIndicatorStyle(pi);
}

SavedColumnGridState CaptureColumnGridState(Controls::Grid const& grid) {
    SavedColumnGridState gs;
    gs.grid = winrt::make_weak(grid);

    auto cols = grid.ColumnDefinitions();
    if (cols.Size() >= 1) {
        gs.savedCol0Width = true;
        gs.col0Width = cols.GetAt(0).Width();
    }
    if (cols.Size() >= 2) {
        gs.savedCol1Width = true;
        gs.col1Width = cols.GetAt(1).Width();
    }
    return gs;
}

void NormalizeGridColumns(Controls::Grid const& grid, double iconColMax) {
    auto cols = grid.ColumnDefinitions();
    auto starLength =
        GridLengthHelper::FromValueAndType(1.0, GridUnitType::Star);

    if (cols.Size() >= 2) {
        auto col0 = cols.GetAt(0);
        auto col1 = cols.GetAt(1);

        if (col1.MaxWidth() != 0.0) {
            col1.MaxWidth(0.0);
        }

        if (col0.MaxWidth() != iconColMax) {
            col0.MaxWidth(iconColMax);
        }
        if (col0.Width().GridUnitType != starLength.GridUnitType ||
            col0.Width().Value != starLength.Value) {
            col0.Width(starLength);
        }
    } else if (cols.Size() == 1) {
        auto col0 = cols.GetAt(0);
        if (col0.MaxWidth() != iconColMax) {
            col0.MaxWidth(iconColMax);
        }
    }
}

Controls::Grid FindInnerContentGrid(Controls::Grid const& rootPanel) {
    int childCount = Media::VisualTreeHelper::GetChildrenCount(rootPanel);
    for (int i = 0; i < childCount; i++) {
        auto childGrid = Media::VisualTreeHelper::GetChild(rootPanel, i)
                             .try_as<Controls::Grid>();
        if (!childGrid) {
            continue;
        }

        auto name = childGrid.Name();
        std::wstring_view nameView = name;
        if (nameView.starts_with(L"Badge") ||
            nameView.starts_with(L"LargeTicker")) {
            continue;
        }

        if (nameView.empty() ||
            FindDescendantByName(childGrid, L"BackgroundElement") ||
            FindDescendantByName(childGrid, L"Icon")) {
            return childGrid;
        }
    }
    return nullptr;
}

// Cycle-safe grid styling: keeps rootPanel at full hitbox width (hitWidth)
// with a Transparent Background so outer edge padding remains 100% clickable,
// while constraining innerGrid to visualWidth and translating rootPanel's
// visual children inward by (visualTx, visualTy).
// Never modifies item/panel Width, Height, Margin, or Padding during layout.
void ApplyCompactGridItemStyle(FrameworkElement const& item,
                               double hitWidth,
                               double visualWidth,
                               float visualTx = 0.0f,
                               float visualTy = 0.0f,
                               double visualMaxHeight = 0.0) {
    if (!item || !(hitWidth > 0) || !(visualWidth > 0)) {
        return;
    }

    void* itemAbi = winrt::get_abi(item);
    auto [it, inserted] =
        g_modifiedItems.emplace(itemAbi, SavedGridItemState{});
    Controls::Grid rootPanel =
        (!inserted && it->second.item.get() == item)
            ? it->second.rootPanel.get()
            : nullptr;

    if (inserted || it->second.item.get() != item || !rootPanel) {
        rootPanel = GetItemRootPanel(item);
        SavedGridItemState fresh;
        fresh.item = winrt::make_weak(item);

        if (rootPanel) {
            fresh.rootPanel = winrt::make_weak(rootPanel);
            fresh.rootGridState = CaptureColumnGridState(rootPanel);

            fresh.checkedInnerGrid = true;
            if (auto innerGrid = FindInnerContentGrid(rootPanel)) {
                fresh.hasInnerGrid = true;
                fresh.innerGridState = CaptureColumnGridState(innerGrid);
            }
        }

        it->second = std::move(fresh);
    }

    SavedGridItemState& state = it->second;

    if (auto ctrl = item.try_as<Controls::Control>()) {
        if (!ctrl.Background()) {
            ctrl.Background(Media::SolidColorBrush(
                winrt::Windows::UI::Colors::Transparent()));
            state.addedCtrlBg = true;
        }
    }

    if (!rootPanel) {
        return;
    }

    if (!rootPanel.Background()) {
        rootPanel.Background(
            Media::SolidColorBrush(winrt::Windows::UI::Colors::Transparent()));
        state.addedRootBg = true;
    }

    if (std::isnan(rootPanel.MaxWidth()) ||
        std::abs(rootPanel.MaxWidth() - hitWidth) > 0.1) {
        rootPanel.MaxWidth(hitWidth);
    }

    if (!state.checkedInnerGrid) {
        state.checkedInnerGrid = true;
        if (auto innerGrid = FindInnerContentGrid(rootPanel)) {
            state.hasInnerGrid = true;
            state.innerGridState = CaptureColumnGridState(innerGrid);
        }
    }

    if (!state.scannedLabels) {
        auto trackAndCollapse = [&state](FrameworkElement const& label) {
            if (!label) {
                return;
            }

            void* labelAbi = winrt::get_abi(label);
            for (auto const& existingWeak : state.collapsedLabels) {
                if (auto existing = existingWeak.get()) {
                    if (winrt::get_abi(existing) == labelAbi) {
                        if (label.Visibility() != Visibility::Collapsed) {
                            label.Visibility(Visibility::Collapsed);
                        }
                        return;
                    }
                }
            }

            state.collapsedLabels.emplace_back(winrt::make_weak(label));
            if (label.Visibility() != Visibility::Collapsed) {
                label.Visibility(Visibility::Collapsed);
            }
        };

        auto scanLabelsInGrid = [&](Controls::Grid const& grid) {
            if (auto labelControl = FindChildByName(grid, L"LabelControl")) {
                trackAndCollapse(labelControl);
            }

            int childCount = Media::VisualTreeHelper::GetChildrenCount(grid);
            for (int i = 0; i < childCount; i++) {
                if (auto tb = Media::VisualTreeHelper::GetChild(grid, i)
                                  .try_as<Controls::TextBlock>()) {
                    if (Controls::Grid::GetColumn(tb) >= 1) {
                        trackAndCollapse(tb);
                    }
                }
            }
        };

        scanLabelsInGrid(rootPanel);
        if (state.hasInnerGrid) {
            if (auto innerGrid = state.innerGridState.grid.get()) {
                scanLabelsInGrid(innerGrid);
            }
        }
        state.scannedLabels = true;
    } else {
        for (auto const& labelWeak : state.collapsedLabels) {
            if (auto label = labelWeak.get()) {
                if (label.Visibility() != Visibility::Collapsed) {
                    label.Visibility(Visibility::Collapsed);
                }
            }
        }
    }

    auto pad = rootPanel.Padding();
    double rootIconColMax = std::max(0.0, hitWidth - pad.Left - pad.Right);
    NormalizeGridColumns(rootPanel, rootIconColMax);

    if (state.hasInnerGrid) {
        if (auto innerGrid = state.innerGridState.grid.get()) {
            if (std::isnan(innerGrid.MaxWidth()) ||
                std::abs(innerGrid.MaxWidth() - visualWidth) > 0.1) {
                innerGrid.MaxWidth(visualWidth);
            }
            if (visualMaxHeight > 0.0) {
                if (std::isnan(innerGrid.MaxHeight()) ||
                    std::abs(innerGrid.MaxHeight() - visualMaxHeight) > 0.1) {
                    innerGrid.MaxHeight(visualMaxHeight);
                }
                state.modifiedInnerMaxHeight = true;
            } else if (state.modifiedInnerMaxHeight) {
                innerGrid.ClearValue(FrameworkElement::MaxHeightProperty());
                state.modifiedInnerMaxHeight = false;
            }
            auto innerPad = innerGrid.Padding();
            double innerIconColMax =
                std::max(0.0, visualWidth - innerPad.Left - innerPad.Right);
            NormalizeGridColumns(innerGrid, innerIconColMax);
        }
    }

    // Shift visual children of rootPanel by (visualTx, visualTy) so icons move
    // inward while rootPanel's transparent hitbox stays flush with the edges.
    state.appliedVisualTx = visualTx;
    state.appliedVisualTy = visualTy;
    int rootChildCount = Media::VisualTreeHelper::GetChildrenCount(rootPanel);
    if (std::abs(visualTx) > 0.05f || std::abs(visualTy) > 0.05f ||
        !state.translatedChildren.empty()) {
        state.translatedChildren.clear();
        for (int i = 0; i < rootChildCount; i++) {
            if (auto child = Media::VisualTreeHelper::GetChild(rootPanel, i)
                                 .try_as<UIElement>()) {
                auto t = child.Translation();
                if (std::abs(t.x - visualTx) > 0.05f ||
                    std::abs(t.y - visualTy) > 0.05f) {
                    t.x = visualTx;
                    t.y = visualTy;
                    child.Translation(t);
                }
                if (std::abs(visualTx) > 0.05f || std::abs(visualTy) > 0.05f) {
                    state.translatedChildren.emplace_back(
                        winrt::make_weak(child));
                }
            }
        }
    }
}

void ApplyGridCellStyleForSlot(FrameworkElement const& item,
                               int row,
                               float topOffset,
                               float gridRowHeight,
                               float visX,
                               float visW,
                               float hitX,
                               float hitW) {
    float hitH = (row == 0) ? (gridRowHeight + topOffset) : gridRowHeight;
    float visOffX = visX - hitX;
    float visOffY = (row == 0) ? topOffset : 0.0f;
    float extraW = hitW - visW;
    float extraH = hitH - gridRowHeight;
    float visualTx = visOffX - extraW * 0.5f;
    float visualTy = visOffY - extraH * 0.5f;

    if (auto rp = GetItemRootPanel(item)) {
        if (auto inner = FindInnerContentGrid(rp)) {
            auto hAlign = inner.HorizontalAlignment();
            if (hAlign == HorizontalAlignment::Left) {
                visualTx = visOffX;
            } else if (hAlign == HorizontalAlignment::Right) {
                visualTx = visOffX - extraW;
            }
            auto vAlign = inner.VerticalAlignment();
            if (vAlign == VerticalAlignment::Top) {
                visualTy = visOffY;
            } else if (vAlign == VerticalAlignment::Bottom) {
                visualTy = visOffY - extraH;
            }
        }
    }

    ApplyCompactGridItemStyle(item, hitW, visW, visualTx, visualTy,
                              extraH > 0.5f ? gridRowHeight : 0.0);
}

void GetEffectiveGridHorizontalGaps(float layoutWidth,
                                    int cols,
                                    float* outLeft,
                                    float* outRight);

void NormalizeCompactExperienceButtonBox(FrameworkElement const& button,
                                         bool fromPaddingHook) {
    if (!button || g_unloading || g_inArrangeOverride) {
        return;
    }

    int cols = std::clamp(g_settings.launcherColumns.load(), 1, 8);
    if (cols <= 1) {
        return;
    }

    auto repeater =
        Media::VisualTreeHelper::GetParent(button).try_as<FrameworkElement>();
    if (!repeater || repeater.Name() != L"TaskbarFrameRepeater") {
        return;
    }

    auto xamlRoot = repeater.XamlRoot();
    if (!xamlRoot) {
        return;
    }

    double width = repeater.ActualWidth();
    float leftPad = 0.0f;
    float rightPad = 0.0f;
    if (width > 0) {
        GetEffectiveGridHorizontalGaps(static_cast<float>(width), cols,
                                       &leftPad, &rightPad);
    }
    double visColWidth =
        width > 0 ? std::max(1.0, (width - leftPad - rightPad) / cols) : 0.0;
    double hitWidth =
        IsStartButton(button) ? (visColWidth + leftPad) : visColWidth;

    // Ensure g_modifiedItems has an initialized entry for this button before
    // mutating its outer Margin / Padding / Height so RestoreGridItemState can
    // restore every stock value cleanly on unload.
    if (hitWidth > 0) {
        float curTx = 0.0f;
        float curTy = 0.0f;
        if (auto existIt = g_modifiedItems.find(winrt::get_abi(button));
            existIt != g_modifiedItems.end() &&
            existIt->second.item.get() == button) {
            curTx = existIt->second.appliedVisualTx;
            curTy = existIt->second.appliedVisualTy;
        }
        ApplyCompactGridItemStyle(button, hitWidth, visColWidth, curTx, curTy);
    }

    auto it = g_modifiedItems.find(winrt::get_abi(button));
    if (it == g_modifiedItems.end() || it->second.item.get() != button) {
        return;
    }

    SavedGridItemState& state = it->second;
    state.pendingBoxNormalize = false;

    if (!state.savedItemBoxProps || fromPaddingHook) {
        Thickness m = button.Margin();
        Thickness p{};
        if (auto ctrl = button.try_as<Controls::Control>()) {
            p = ctrl.Padding();
        }
        if (!state.savedItemBoxProps || m != Thickness{} || p != Thickness{}) {
            state.origItemMargin = m;
            state.origItemPadding = p;
            state.origItemMinWidth = button.MinWidth();
            state.origItemMinHeight = button.MinHeight();
            state.savedItemBoxProps = true;
        }
    }

    if (button.Margin() != Thickness{}) {
        button.Margin(Thickness{});
    }
    if (button.MinWidth() > 0.0) {
        button.MinWidth(0.0);
    }
    if (button.MinHeight() > 0.0) {
        button.MinHeight(0.0);
    }
    if (auto ctrl = button.try_as<Controls::Control>()) {
        if (ctrl.Padding() != Thickness{}) {
            ctrl.Padding(Thickness{});
        }
    }

    if (auto rootPanel = state.rootPanel.get()) {
        if (!state.savedRootBoxProps || fromPaddingHook) {
            Thickness rm = rootPanel.Margin();
            Thickness rp = rootPanel.Padding();
            double rh = rootPanel.Height();
            if (!state.savedRootBoxProps || rm != Thickness{} ||
                rp != Thickness{} || !std::isnan(rh)) {
                state.origRootMargin = rm;
                state.origRootPadding = rp;
                state.origRootHeight = rh;
                state.origRootMinWidth = rootPanel.MinWidth();
                state.origRootMinHeight = rootPanel.MinHeight();
                state.savedRootBoxProps = true;
            }
        }

        if (rootPanel.Margin() != Thickness{}) {
            rootPanel.Margin(Thickness{});
        }
        if (rootPanel.Padding() != Thickness{}) {
            rootPanel.Padding(Thickness{});
        }
        if (rootPanel.MinWidth() > 0.0) {
            rootPanel.MinWidth(0.0);
        }
        if (rootPanel.MinHeight() > 0.0) {
            rootPanel.MinHeight(0.0);
        }
        if (!std::isnan(rootPanel.Height())) {
            rootPanel.ClearValue(FrameworkElement::HeightProperty());
        }
        if (hitWidth > 0) {
            double curW = rootPanel.Width();
            if (std::isnan(curW) || std::abs(curW - hitWidth) > 0.1) {
                rootPanel.Width(hitWidth);
                state.modifiedRootWidth = true;
            }
        }
    }
}

FrameworkElement FindButtonIconByClass(DependencyObject const& element) {
    if (!element) {
        return nullptr;
    }

    int count = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i);
        if (auto fe = child.try_as<FrameworkElement>()) {
            if (fe.Visibility() != Visibility::Visible) {
                continue;
            }
            auto name = fe.Name();
            std::wstring_view nameView = name;
            if (nameView.starts_with(L"Badge") ||
                nameView.starts_with(L"LargeTicker") ||
                nameView.starts_with(L"Background") ||
                nameView.ends_with(L"RootPanel") || nameView == L"IconPanel") {
                if (nameView.starts_with(L"Badge") ||
                    nameView.starts_with(L"LargeTicker")) {
                    continue;
                }
            } else {
                winrt::hstring cls = winrt::get_class_name(fe);
                std::wstring_view clsView = cls;
                bool isIconClass =
                    clsView.ends_with(L"Icon") ||
                    clsView.ends_with(L"AnimatedVisualPlayer") ||
                    clsView == L"Windows.UI.Xaml.Controls.Image" ||
                    clsView == L"Windows.UI.Xaml.Controls.IconSourceElement" ||
                    clsView == L"Windows.UI.Xaml.Controls.Viewbox";
                if (isIconClass) {
                    double w = fe.ActualWidth();
                    double h = fe.ActualHeight();
                    if (w >= 10.0 && w <= 44.0 && h >= 10.0 && h <= 44.0) {
                        return fe;
                    }
                }
            }
        }

        if (auto found = FindButtonIconByClass(child)) {
            return found;
        }
    }
    return nullptr;
}

FrameworkElement FindButtonIconFallbackLeaf(DependencyObject const& element) {
    if (!element) {
        return nullptr;
    }

    int count = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i);
        if (auto fe = child.try_as<FrameworkElement>()) {
            if (fe.Visibility() != Visibility::Visible) {
                continue;
            }
            auto name = fe.Name();
            std::wstring_view nameView = name;
            if (nameView.starts_with(L"Badge") ||
                nameView.starts_with(L"LargeTicker") ||
                nameView.starts_with(L"Background")) {
                continue;
            }
            if (auto found = FindButtonIconFallbackLeaf(child)) {
                return found;
            }
            double w = fe.ActualWidth();
            double h = fe.ActualHeight();
            if (w >= 14.0 && w <= 36.0 && h >= 14.0 && h <= 36.0) {
                return fe;
            }
        }
    }
    return nullptr;
}

FrameworkElement FindButtonIconElement(FrameworkElement const& button) {
    if (!button) {
        return nullptr;
    }

    for (PCWSTR candidateName :
         {L"Icon", L"AnimatedIcon", L"StartIcon", L"AppIcon"}) {
        if (auto byName = FindDescendantByName(button, candidateName)) {
            if (byName.ActualWidth() >= 10.0 && byName.ActualHeight() >= 10.0) {
                return byName;
            }
        }
    }
    if (auto byClass = FindButtonIconByClass(button)) {
        return byClass;
    }
    if (auto rp = GetItemRootPanel(button)) {
        return FindButtonIconFallbackLeaf(rp);
    }
    return nullptr;
}

bool GetIconCenterInAncestor(FrameworkElement const& button,
                             FrameworkElement const& ancestor,
                             float* outCenterX,
                             float* outCenterY) {
    auto icon = FindButtonIconElement(button);
    if (!icon || !(icon.ActualWidth() > 0.0) || !(icon.ActualHeight() > 0.0)) {
        return false;
    }

    auto pt = icon.TransformToVisual(ancestor).TransformPoint(
        winrt::Windows::Foundation::Point{0.0f, 0.0f});
    *outCenterX = pt.X + static_cast<float>(icon.ActualWidth() * 0.5);
    *outCenterY = pt.Y + static_cast<float>(icon.ActualHeight() * 0.5);
    return true;
}

uint64_t ComputeStartAlignSignature(LayoutPassPlan const& plan) {
    auto q = [](float v) -> uint64_t {
        return static_cast<uint64_t>(std::max(0, static_cast<int>(std::lround(v * 2.0f)))) & 0xFFFFu;
    };
    return (q(plan.layoutWidth) << 48) |
           ((static_cast<uint64_t>(plan.cols) & 0xFFu) << 40) |
           (q(plan.gridRowHeight) << 28) |
           (q(plan.topOffset) << 18) |
           (q(plan.leftPad) << 9) |
           q(plan.rightPad);
}

void AlignStartButtonToPeers(LayoutPassPlan const& plan) {
    auto startItem = plan.startItem.get();
    if (!startItem || !plan.taskbarState || plan.colX.empty() ||
        plan.colW.empty()) {
        return;
    }

    uint64_t sig = ComputeStartAlignSignature(plan);
    if (plan.taskbarState->startAlignSig != sig) {
        plan.taskbarState->startAlignSig = sig;
        plan.taskbarState->startAligned = false;
        plan.taskbarState->startAlignAttempts = 0;
    }
    if (plan.taskbarState->startAligned) {
        return;
    }

    try {
        auto modIt = g_modifiedItems.find(winrt::get_abi(startItem));
        if (modIt == g_modifiedItems.end() ||
            modIt->second.item.get() != startItem ||
            modIt->second.pendingBoxNormalize) {
            return;
        }

        SavedGridItemState& state = modIt->second;
        auto rootPanel = state.rootPanel.get();
        if (!rootPanel) {
            return;
        }

        float startLocalX = 0.0f;
        float startLocalY = 0.0f;
        if (!GetIconCenterInAncestor(startItem, startItem, &startLocalX,
                                     &startLocalY)) {
            return;
        }

        // Static repeater coordinates of Start's icon center (ActualOffset is
        // the static XAML Arrange slot offset).
        float curStartRepX = startItem.ActualOffset().x + startLocalX;
        float curStartRepY = startItem.ActualOffset().y + startLocalY;

        // Measure the static internal #Icon center inside stationary peer
        // TaskListButtons (skipping any animating button) and take the median.
        std::vector<float> peerCx;
        std::vector<float> peerCy;
        peerCx.reserve(plan.peerSamples.size());
        peerCy.reserve(plan.peerSamples.size());

        for (auto const& sample : plan.peerSamples) {
            auto btn = sample.element.get();
            if (!btn) {
                continue;
            }
            auto bt = btn.Translation();
            if (std::abs(bt.x) > 0.25f || std::abs(bt.y) > 0.25f) {
                continue;
            }
            float bx = 0.0f;
            float by = 0.0f;
            if (!GetIconCenterInAncestor(btn, btn, &bx, &by)) {
                continue;
            }
            float cellOffsetX = (btn.ActualOffset().x + bx) - sample.visX;
            float cellOffsetY = (btn.ActualOffset().y + by) - sample.visY;
            if (cellOffsetX > 2.0f && cellOffsetX < sample.visW - 2.0f &&
                cellOffsetY > 2.0f && cellOffsetY < plan.gridRowHeight - 2.0f) {
                peerCx.push_back(cellOffsetX);
                peerCy.push_back(cellOffsetY);
            }
        }

        float medianPeerX = plan.colW[0] * 0.5f;
        float medianPeerY = plan.gridRowHeight * 0.5f;
        if (!peerCx.empty() && !peerCy.empty()) {
            std::sort(peerCx.begin(), peerCx.end());
            std::sort(peerCy.begin(), peerCy.end());
            medianPeerX = peerCx[peerCx.size() / 2];
            medianPeerY = peerCy[peerCy.size() / 2];
        } else if (!plan.peerSamples.empty()) {
            // Wait until at least one peer TaskListButton has realized its icon.
            return;
        }

        float targetRepX = plan.colX[0] + medianPeerX;
        float targetRepY = plan.topOffset + medianPeerY;
        float deltaX = targetRepX - curStartRepX;
        float deltaY = targetRepY - curStartRepY;

        if (std::abs(deltaX) > 0.4f || std::abs(deltaY) > 0.4f) {
            float newTx =
                std::clamp(state.appliedVisualTx + deltaX, -40.0f, 48.0f);
            float newTy =
                std::clamp(state.appliedVisualTy + deltaY, -40.0f, 48.0f);
            state.appliedVisualTx = newTx;
            state.appliedVisualTy = newTy;

            state.translatedChildren.clear();
            int rootChildCount =
                Media::VisualTreeHelper::GetChildrenCount(rootPanel);
            for (int i = 0; i < rootChildCount; i++) {
                if (auto child = Media::VisualTreeHelper::GetChild(rootPanel, i)
                                     .try_as<UIElement>()) {
                    auto t = child.Translation();
                    t.x = newTx;
                    t.y = newTy;
                    child.Translation(t);
                    if (std::abs(newTx) > 0.05f || std::abs(newTy) > 0.05f) {
                        state.translatedChildren.emplace_back(
                            winrt::make_weak(child));
                    }
                }
            }

            if (plan.taskbarState->startAlignAttempts < 3) {
                plan.taskbarState->startAlignAttempts++;
                if (auto rep = plan.repeater.get()) {
                    auto repWeak = winrt::make_weak(rep);
                    rep.Dispatcher().TryRunAsync(
                        winrt::Windows::UI::Core::CoreDispatcherPriority::Low,
                        [repWeak]() {
                            if (g_unloading) {
                                return;
                            }
                            if (auto r = repWeak.get()) {
                                g_arrangedItems.clear();
                                r.InvalidateArrange();
                            }
                        });
                }
                return;
            }
        }

        // Converged within 0.4 px: lock calibration for this layout signature
        // so clicking, opening, or dragging neighboring icons can never make
        // Start jiggle.
        plan.taskbarState->startAligned = true;
    } catch (...) {
    }
}

void PruneWeakCaches() {
    std::erase_if(g_modifiedItems,
                  [](auto const& kv) { return !kv.second.item.get(); });
    std::erase_if(g_buttonIndicators,
                  [](auto const& kv) { return !kv.second.button.get(); });
    std::erase_if(g_arrangedItems,
                  [](auto const& kv) { return !kv.second.element.get(); });
    std::erase_if(g_taskbarStates,
                  [](auto const& kv) { return !kv.second.xamlRoot.get(); });
    std::erase_if(g_lastRunningStates,
                  [](auto const& kv) { return !kv.second.element.get(); });
}

float GetEffectiveGridTopGap() {
    return static_cast<float>(std::clamp(g_settings.gridTopGap.load(), 0, 32));
}

void GetEffectiveGridHorizontalGaps(float layoutWidth,
                                    int cols,
                                    float* outLeft,
                                    float* outRight) {
    float left =
        static_cast<float>(std::clamp(g_settings.gridLeftGap.load(), 0, 32));
    float right =
        static_cast<float>(std::clamp(g_settings.gridRightGap.load(), 0, 32));
    if (cols <= 0) {
        *outLeft = 0.0f;
        *outRight = 0.0f;
        return;
    }
    float maxTotal =
        std::max(0.0f, layoutWidth - static_cast<float>(cols) * 16.0f);
    float sum = left + right;
    if (sum > maxTotal && sum > 0.0f) {
        float ratio = maxTotal / sum;
        left *= ratio;
        right *= ratio;
    }
    *outLeft = left;
    *outRight = right;
}

TaskbarState* GetTaskbarState(XamlRoot const& xamlRoot) {
    void* xamlRootAbi = winrt::get_abi(xamlRoot);
    auto [it, inserted] = g_taskbarStates.emplace(
        xamlRootAbi, TaskbarState{.xamlRoot = winrt::make_weak(xamlRoot)});
    if (!inserted && !it->second.xamlRoot.get()) {
        it->second = TaskbarState{.xamlRoot = winrt::make_weak(xamlRoot)};
    }

    auto xamlRootContent = xamlRoot.Content().try_as<FrameworkElement>();
    auto taskbarFrame =
        xamlRootContent ? FindTaskbarFrame(xamlRootContent) : nullptr;
    bool dockedRight = false;
    bool nowVertical =
        taskbarFrame && QueryTaskbarDocking(taskbarFrame, &dockedRight);
    it->second.dockedRight = dockedRight;

    if (it->second.vertical != nowVertical) {
        bool wasVertical = it->second.vertical;
        it->second.vertical = nowVertical;
        it->second.marginChangesInARow = 0;

        if (wasVertical && !nowVertical) {
            if (auto repeater = FindTaskbarFrameRepeater(xamlRootContent)) {
                auto margin = repeater.Margin();
                if (margin.Bottom != 0 || margin.Right != 0) {
                    margin.Bottom = 0;
                    margin.Right = 0;
                    repeater.Margin(margin);
                }
            }
            RestoreAllModifiedPanels();
            RestoreAllButtonIndicators();
            g_arrangedItems.clear();
        }
    }

    return &it->second;
}

// Hysteresis guard prevents XAML layout cycles when shortening the repeater.
constexpr int kMaxMarginChangesInARow = 10;
constexpr double kMinMarginChangeInARow = 0.5;

void UpdateTaskbarFrameRepeaterMargin(
    FrameworkElement const& taskbarFrameRepeater,
    TaskbarState* taskbarState,
    double desiredBottomMargin,
    bool forceUpdate = false) {
    if (desiredBottomMargin > 0 || std::isnan(desiredBottomMargin)) {
        desiredBottomMargin = 0;
    }

    auto margin = taskbarFrameRepeater.Margin();
    if (forceUpdate) {
        if (margin.Bottom != desiredBottomMargin) {
            margin.Bottom = desiredBottomMargin + 1.0;
            taskbarFrameRepeater.Margin(margin);
            margin.Bottom = desiredBottomMargin;
            taskbarFrameRepeater.Margin(margin);
        } else if (desiredBottomMargin == 0) {
            margin.Bottom = 0;
            taskbarFrameRepeater.Margin(margin);
        }
        if (taskbarState) {
            taskbarState->marginChangesInARow = 0;
        }
        return;
    }

    if (std::abs(margin.Bottom - desiredBottomMargin) < 0.05) {
        return;
    }

    int changesInARow =
        (g_inArrangeOverride && taskbarState) ? taskbarState->marginChangesInARow
                                              : 0;
    if (changesInARow > 0 &&
        (changesInARow >= kMaxMarginChangesInARow ||
         desiredBottomMargin - margin.Bottom < kMinMarginChangeInARow)) {
        return;
    }

    margin.Bottom = desiredBottomMargin;
    taskbarFrameRepeater.Margin(margin);

    if (g_inArrangeOverride) {
        g_passPlan.changedMargin = true;
    }
}

void ResetRepeaterMargin(FrameworkElement const& xamlRootContent) {
    if (auto repeater = FindTaskbarFrameRepeater(xamlRootContent)) {
        auto margin = repeater.Margin();
        if (margin.Bottom != 0) {
            margin.Bottom = 0;
            repeater.Margin(margin);
        }
    }
}

// Builds the 2-zone hybrid layout plan for the vertical taskbar repeater:
//   Zone 1 (top):    Start (row 0, col 0) + compact/non-running launchers in N columns.
//   Zone 2 (below):  Running window buttons + overflow in 1 full-width column.
//   Bottom pinned:   Widgets (optional) + SystemTray pinned to visible bottom.
bool BuildLayoutPassPlan(FrameworkElement const& taskbarFrameRepeater,
                         TaskbarState* taskbarState,
                         winrt::Windows::Foundation::Size size) {
    g_passPlan.active = false;
    g_passPlan.items.clear();
    g_passPlan.colX.clear();
    g_passPlan.colW.clear();
    g_passPlan.hitX.clear();
    g_passPlan.hitW.clear();
    g_passPlan.taskbarState = taskbarState;

    auto xamlRoot = taskbarFrameRepeater.XamlRoot();
    if (!xamlRoot) {
        return false;
    }

    auto xamlRootContent = xamlRoot.Content().try_as<FrameworkElement>();
    auto taskbarFrame =
        xamlRootContent ? FindTaskbarFrame(xamlRootContent) : nullptr;
    if (!taskbarFrame || !taskbarState || !taskbarState->vertical) {
        return false;
    }

    auto repeater =
        taskbarFrameRepeater
            .try_as<winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater>();
    if (!repeater) {
        return false;
    }

    float layoutWidth = size.Width > 0
                            ? size.Width
                            : static_cast<float>(taskbarFrame.ActualWidth());
    float layoutHeight = size.Height > 0
                             ? size.Height
                             : static_cast<float>(taskbarFrame.ActualHeight());
    if (!(layoutWidth > 0) || !(layoutHeight > 0)) {
        return false;
    }

    struct IndexedElement {
        int index;
        FrameworkElement element;
    };

    std::vector<IndexedElement> shown;
    int childCount =
        Media::VisualTreeHelper::GetChildrenCount(taskbarFrameRepeater);
    shown.reserve(childCount);
    for (int i = 0; i < childCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(taskbarFrameRepeater, i)
                         .try_as<FrameworkElement>();
        if (!child || !IsShownItem(repeater, child)) {
            continue;
        }
        shown.push_back({repeater.GetElementIndex(child), child});
    }

    std::sort(shown.begin(), shown.end(),
              [](IndexedElement const& a, IndexedElement const& b) {
                  return a.index < b.index;
              });

    enum class GridItemKind { Start, TaskButton, SystemButton };
    struct GridItemEntry {
        FrameworkElement element;
        GridItemKind kind;
    };

    std::vector<GridItemEntry> gridItems;
    std::vector<FrameworkElement> stackItems;
    FrameworkElement startItem = nullptr;
    FrameworkElement overflowItem = nullptr;
    FrameworkElement widgetItem = nullptr;
    FrameworkElement systemTrayItem = nullptr;

    gridItems.reserve(shown.size());
    stackItems.reserve(shown.size());

    bool includeSysButtons = g_settings.includeSystemButtonsInGrid.load();

    // Query winrt::get_class_name once per child (fast-pathing TaskListButton,
    // which accounts for ~90% of repeater children) instead of 5-7 times.
    for (auto const& entry : shown) {
        auto const& child = entry.element;
        winrt::hstring className = winrt::get_class_name(child);
        std::wstring_view cls = className;

        if (cls == L"Taskbar.TaskListButton") {
            SyncTaskListButtonIndicators(child, /*rescan=*/false);
            if (!IsButtonRunning(child)) {
                gridItems.push_back({child, GridItemKind::TaskButton});
            } else {
                stackItems.push_back(child);
            }
        } else if (cls == L"Taskbar.ExperienceToggleButton") {
            if (Automation::AutomationProperties::GetAutomationId(child) ==
                L"StartButton") {
                startItem = child;
            } else if (includeSysButtons) {
                gridItems.push_back({child, GridItemKind::SystemButton});
            } else {
                stackItems.push_back(child);
            }
        } else if (cls == L"Taskbar.TaskbarExtensionElement") {
            auto contentControl = child.try_as<Controls::ContentControl>();
            auto content =
                contentControl
                    ? contentControl.Content().try_as<FrameworkElement>()
                    : nullptr;
            std::wstring_view contentCls =
                content ? std::wstring_view(winrt::get_class_name(content))
                        : std::wstring_view{};
            if (contentCls == L"SystemTray.SystemTrayFrame") {
                systemTrayItem = child;
            } else if (includeSysButtons &&
                       (contentCls ==
                            L"ComposerTaskbarUX.SystemComposerEntryButton" ||
                        (contentCls ==
                             L"SearchUx.SearchUI.SearchButtonControl" &&
                         (!FindSearchBoxRootPanel(child) ||
                          child.DesiredSize().Width <= 64.0f)))) {
                gridItems.push_back({child, GridItemKind::SystemButton});
            } else {
                stackItems.push_back(child);
            }
        } else if (cls == L"Taskbar.AugmentedEntryPointButton") {
            widgetItem = child;
        } else if (cls == L"Taskbar.OverflowToggleButton" ||
                   child.Name() == L"OverflowButton") {
            overflowItem = child;
        } else if (includeSysButtons && cls == L"Taskbar.SearchBoxButton" &&
                   IsOtherCompactSystemButton(child)) {
            gridItems.push_back({child, GridItemKind::SystemButton});
        } else {
            stackItems.push_back(child);
        }
    }

    if (startItem) {
        gridItems.insert(gridItems.begin(),
                         {startItem, GridItemKind::Start});
    }

    int draggableStackCount = static_cast<int>(stackItems.size());
    if (overflowItem) {
        stackItems.push_back(overflowItem);
    }

    int cols = std::clamp(g_settings.launcherColumns.load(), 1, 8);
    if (cols <= 1 || gridItems.empty()) {
        // Restore panels and native margin if columns reduced to 1.
        for (auto const& entry : gridItems) {
            RestoreItemPanelStyle(entry.element);
        }
        for (auto const& item : stackItems) {
            RestoreItemPanelStyle(item);
        }
        UpdateTaskbarFrameRepeaterMargin(taskbarFrameRepeater, taskbarState,
                                         0.0);
        return false;
    }

    double scale = xamlRoot.RasterizationScale();
    if (!(scale > 0)) {
        scale = 1.0;
    }

    float topOffset = GetEffectiveGridTopGap();
    float leftPad = 0.0f;
    float rightPad = 0.0f;
    GetEffectiveGridHorizontalGaps(layoutWidth, cols, &leftPad, &rightPad);
    float usableWidth =
        std::max(static_cast<float>(cols), layoutWidth - leftPad - rightPad);

    g_passPlan.colX.resize(cols);
    g_passPlan.colW.resize(cols);
    g_passPlan.hitX.resize(cols);
    g_passPlan.hitW.resize(cols);
    for (int c = 0; c < cols; c++) {
        float x0 =
            leftPad + static_cast<float>(
                          std::round((usableWidth * c / cols) * scale) / scale);
        float x1 = (c == cols - 1)
                       ? (layoutWidth - rightPad)
                       : leftPad +
                             static_cast<float>(
                                 std::round((usableWidth * (c + 1) / cols) *
                                            scale) /
                                 scale);
        g_passPlan.colX[c] = x0;
        g_passPlan.colW[c] = std::max(1.0f, x1 - x0);

        // Edge columns absorb the outer side padding into their clickable
        // hitbox so clicking flush against the left/right edges still triggers.
        float hx0 = (c == 0) ? 0.0f : x0;
        float hx1 = (c == cols - 1) ? layoutWidth : x1;
        g_passPlan.hitX[c] = hx0;
        g_passPlan.hitW[c] = std::max(1.0f, hx1 - hx0);
    }

    // Normalize all grid cells to the same compact height (42 px by default)
    // so StartButton's stock top inset never inflates every row height.
    float gridRowHeight = GetEffectiveGridRowHeight();
    float nativeGridItemHeight = 44.0f;
    for (auto const& entry : gridItems) {
        if (entry.kind == GridItemKind::TaskButton) {
            float h = static_cast<float>(entry.element.DesiredSize().Height);
            if (h > 0) {
                nativeGridItemHeight = h;
                break;
            }
        }
    }

    // Collect stationary peer TaskListButtons so AlignStartButtonToPeers()
    // can calibrate StartButton once per layout signature.
    g_passPlan.repeater = winrt::make_weak(taskbarFrameRepeater);
    g_passPlan.startItem = startItem ? winrt::make_weak(startItem) : nullptr;
    g_passPlan.peerSamples.clear();
    g_passPlan.leftPad = leftPad;
    g_passPlan.rightPad = rightPad;

    double nativeGridSpan = 0.0;
    int draggedGridIndex = -1;
    for (size_t k = 0; k < gridItems.size(); k++) {
        auto const& item = gridItems[k].element;
        GridItemKind kind = gridItems[k].kind;
        void* itemAbi = winrt::get_abi(item);
        if (g_dragState.active && itemAbi == g_dragState.draggedElementAbi) {
            draggedGridIndex = static_cast<int>(k);
        }
        float itemDesiredH = static_cast<float>(item.DesiredSize().Height);
        nativeGridSpan +=
            itemDesiredH > 0 ? itemDesiredH : nativeGridItemHeight;

        int row = static_cast<int>(k) / cols;
        int col = static_cast<int>(k) % cols;
        float visX = g_passPlan.colX[col];
        float visW = g_passPlan.colW[col];
        float hitX = g_passPlan.hitX[col];
        float hitW = g_passPlan.hitW[col];
        float hitY = (row == 0) ? 0.0f : (topOffset + row * gridRowHeight);
        float hitH = (row == 0) ? (gridRowHeight + topOffset) : gridRowHeight;

        if (kind == GridItemKind::TaskButton &&
            g_passPlan.peerSamples.size() < 6) {
            g_passPlan.peerSamples.push_back(LayoutPassPlan::PeerSample{
                .element = winrt::make_weak(item),
                .visX = visX,
                .visY = topOffset + row * gridRowHeight,
                .visW = visW,
            });
        }

        if (kind == GridItemKind::Start) {
            float visualTx = 0.0f;
            float visualTy = 0.0f;
            if (auto modIt = g_modifiedItems.find(itemAbi);
                modIt != g_modifiedItems.end() &&
                modIt->second.item.get() == item) {
                visualTx = modIt->second.appliedVisualTx;
                visualTy = modIt->second.appliedVisualTy;
            }

            ApplyCompactGridItemStyle(item, hitW, visW, visualTx, visualTy);

            // Keep Start completely unresponsive to drag-and-drop so it stays
            // permanently anchored in the top-left corner.
            if (auto modIt = g_modifiedItems.find(itemAbi);
                modIt != g_modifiedItems.end() &&
                modIt->second.item.get() == item) {
                if (!modIt->second.modifiedDragDropProps) {
                    modIt->second.origCanDrag = item.CanDrag();
                    modIt->second.origAllowDrop = item.AllowDrop();
                    modIt->second.modifiedDragDropProps = true;
                }

                // If Start or ExperienceToggleButtonRootPanel still carries
                // Windows's vertical-taskbar Padding/Margin/Height (which
                // pushes the 24x24 Windows icon down and triggers a LayoutClip
                // that chops off its bottom), schedule a one-shot normalization
                // outside ArrangeOverride.
                bool needsBoxNorm = item.Margin() != Thickness{};
                if (auto ctrl = item.try_as<Controls::Control>();
                    ctrl && ctrl.Padding() != Thickness{}) {
                    needsBoxNorm = true;
                }
                if (auto rp = modIt->second.rootPanel.get()) {
                    if (rp.Margin() != Thickness{} ||
                        rp.Padding() != Thickness{} ||
                        !std::isnan(rp.Height())) {
                        needsBoxNorm = true;
                    }
                }
                if (needsBoxNorm && !modIt->second.pendingBoxNormalize) {
                    modIt->second.pendingBoxNormalize = true;
                    auto startWeak = winrt::make_weak(item);
                    auto repWeak = winrt::make_weak(taskbarFrameRepeater);
                    item.Dispatcher().TryRunAsync(
                        winrt::Windows::UI::Core::CoreDispatcherPriority::Normal,
                        [startWeak, repWeak]() {
                            if (g_unloading) {
                                return;
                            }
                            if (auto s = startWeak.get()) {
                                NormalizeCompactExperienceButtonBox(
                                    s, /*fromPaddingHook=*/false);
                                if (auto xr = s.XamlRoot()) {
                                    if (auto* ts = GetTaskbarState(xr)) {
                                        ts->startAligned = false;
                                        ts->startAlignAttempts = 0;
                                    }
                                }
                            }
                            if (auto r = repWeak.get()) {
                                g_arrangedItems.clear();
                                r.InvalidateMeasure();
                                r.InvalidateArrange();
                            }
                        });
                }
            }
            if (item.CanDrag()) {
                item.CanDrag(false);
            }
            if (item.AllowDrop()) {
                item.AllowDrop(false);
            }

            // Also cancel any residual outer Margin on Start directly in the
            // Arrange rect so Start's layout box always lands at {0, 0, hitW,
            // hitH} with zero clipping and zero bleed into Row 1.
            Thickness m = item.Margin();
            float arrangeX = hitX - static_cast<float>(m.Left);
            float arrangeY = hitY - static_cast<float>(m.Top);
            float arrangeW = hitW + static_cast<float>(m.Left + m.Right);
            float arrangeH = hitH + static_cast<float>(m.Top + m.Bottom);

            g_passPlan.items[itemAbi] = PlannedPlacement{
                .element = winrt::make_weak(item),
                .rect = {arrangeX, arrangeY, arrangeW, arrangeH},
                .isGridItem = true,
                .gridIndex = static_cast<int>(k),
            };
        } else {
            // Translate inner visual content inward so edge icons sit at
            // [visX, visX+visW] x [topOffset+row*rowH, ...] while the button's
            // transparent hitbox extends all the way to the outer edges.
            ApplyGridCellStyleForSlot(item, row, topOffset, gridRowHeight, visX,
                                      visW, hitX, hitW);

            g_passPlan.items[itemAbi] = PlannedPlacement{
                .element = winrt::make_weak(item),
                .rect = {hitX, hitY, hitW, hitH},
                .isGridItem = true,
                .gridIndex = static_cast<int>(k),
            };
        }
    }

    int gridItemCount = static_cast<int>(gridItems.size());
    int gridRows = (gridItemCount + cols - 1) / cols;
    float sectionGap = (!gridItems.empty() && !stackItems.empty())
                           ? static_cast<float>(
                                 std::max(0, g_settings.gridBottomGap.load()))
                           : 0.0f;
    float gridBottomY = topOffset + gridRows * gridRowHeight + sectionGap;

    float curStackY = gridBottomY;
    int draggedStackIndex = -1;
    g_passPlan.stackSlotY.clear();
    g_passPlan.stackSlotH.clear();
    g_passPlan.stackSlotY.reserve(stackItems.size());
    g_passPlan.stackSlotH.reserve(stackItems.size());
    for (size_t s = 0; s < stackItems.size(); s++) {
        auto const& item = stackItems[s];
        void* itemAbi = winrt::get_abi(item);
        if (g_dragState.active &&
            static_cast<int>(s) < draggableStackCount &&
            itemAbi == g_dragState.draggedElementAbi) {
            draggedStackIndex = static_cast<int>(s);
        }
        RestoreItemPanelStyle(item);
        float h = static_cast<float>(item.DesiredSize().Height);
        if (!(h > 0)) {
            h = gridRowHeight;
        }

        g_passPlan.stackSlotY.push_back(curStackY);
        g_passPlan.stackSlotH.push_back(h);
        g_passPlan.items[itemAbi] = PlannedPlacement{
            .element = winrt::make_weak(item),
            .rect = {0.0f, curStackY, layoutWidth, h},
            .stackIndex = static_cast<int>(s),
        };
        curStackY += h;
    }

    double savedHeight =
        std::max(0.0, nativeGridSpan - static_cast<double>(gridBottomY));
    UpdateTaskbarFrameRepeaterMargin(taskbarFrameRepeater, taskbarState,
                                     -savedHeight);

    double marginBottom = taskbarFrameRepeater.Margin().Bottom;
    double visibleLength = static_cast<double>(layoutHeight) + marginBottom;
    if (visibleLength <= 0) {
        double frameHeight = taskbarFrame.Height();
        visibleLength = std::isnan(frameHeight) ? taskbarFrame.ActualHeight()
                                                : frameHeight;
    }

    double trayBottomY = visibleLength;
    if (systemTrayItem) {
        float trayH = static_cast<float>(systemTrayItem.DesiredSize().Height);
        if (!(trayH > 0)) {
            trayH = static_cast<float>(systemTrayItem.ActualHeight());
        }
        float trayY = static_cast<float>(
            std::max(0.0, visibleLength - static_cast<double>(trayH)));
        trayBottomY = trayY;

        g_passPlan.items[winrt::get_abi(systemTrayItem)] = PlannedPlacement{
            .element = winrt::make_weak(systemTrayItem),
            .rect = {0.0f, trayY, layoutWidth, trayH},
            .isSystemTrayItem = true,
        };
    }

    if (widgetItem) {
        float widgetH = static_cast<float>(widgetItem.DesiredSize().Height);
        if (!(widgetH > 0)) {
            widgetH = static_cast<float>(widgetItem.ActualHeight());
        }
        float widgetY = static_cast<float>(
            std::max(0.0, trayBottomY - static_cast<double>(widgetH)));

        g_passPlan.items[winrt::get_abi(widgetItem)] = PlannedPlacement{
            .element = winrt::make_weak(widgetItem),
            .rect = {0.0f, widgetY, layoutWidth, widgetH},
            .isWidgetItem = true,
        };
    }

    g_passPlan.active = true;
    g_passPlan.layoutWidth = layoutWidth;
    g_passPlan.layoutHeight = layoutHeight;
    g_passPlan.topOffset = topOffset;
    g_passPlan.hasStartButton = (startItem != nullptr);
    g_passPlan.nativeGridItemHeight = nativeGridItemHeight;
    g_passPlan.gridRowHeight = gridRowHeight;
    g_passPlan.gridBottomY = gridBottomY;
    g_passPlan.cols = cols;
    g_passPlan.gridItemCount = gridItemCount;
    g_passPlan.stackItemCount = static_cast<int>(stackItems.size());
    g_passPlan.draggableStackCount = draggableStackCount;
    g_passPlan.draggedGridIndex = draggedGridIndex;
    g_passPlan.draggedStackIndex = draggedStackIndex;
    g_passPlan.visibleLength = visibleLength;

    return true;
}

// 2D grid <-> 1D virtual Y coordinate mapping for drag-and-drop reordering.
float MapArrangedRectToVirtualY(winrt::Windows::Foundation::Rect const& rect,
                                float topOffset,
                                float leftPadding,
                                float rightPadding,
                                float gridRowHeight,
                                float gridBottomY,
                                float layoutWidth,
                                int cols,
                                int gridItemCount) {
    if (cols <= 1 || gridItemCount <= 0 || !(gridRowHeight > 0)) {
        return rect.Y;
    }

    int gridRows = (gridItemCount + cols - 1) / cols;
    float gridRegionEnd = topOffset + gridRows * gridRowHeight;
    float usableWidth =
        std::max(1.0f, layoutWidth - leftPadding - rightPadding);
    float colStep = usableWidth / static_cast<float>(cols);

    if (rect.Y < gridRegionEnd - 1.0f && colStep > 0) {
        int row = std::clamp(
            static_cast<int>(std::lround((rect.Y - topOffset) / gridRowHeight)),
            0, std::max(0, gridRows - 1));
        int col = std::clamp(
            static_cast<int>(std::floor(
                (rect.X + rect.Width * 0.5f - leftPadding) / colStep)),
            0, cols - 1);
        int slot = row * cols + col;
        return topOffset + slot * gridRowHeight;
    }

    return topOffset + (gridRows * cols) * gridRowHeight + (rect.Y - gridBottomY);
}

float MapPointerToVirtualY(winrt::Windows::Foundation::Point const& pt,
                           DragState const& drag) {
    if (drag.cols <= 1 || drag.gridItemCount <= 0 || !(drag.gridRowHeight > 0)) {
        return pt.Y;
    }

    int gridRows = (drag.gridItemCount + drag.cols - 1) / drag.cols;
    float gridRegionEnd = drag.topOffset + gridRows * drag.gridRowHeight;
    float usableWidth = std::max(
        1.0f, drag.layoutWidth - drag.leftPadding - drag.rightPadding);
    float colStep = usableWidth / static_cast<float>(drag.cols);

    if (pt.Y < gridRegionEnd && colStep > 0) {
        int row = std::clamp(
            static_cast<int>(
                std::floor((pt.Y - drag.topOffset) / drag.gridRowHeight)),
            0, std::max(0, gridRows - 1));
        int col = std::clamp(
            static_cast<int>(std::floor((pt.X - drag.leftPadding) / colStep)),
            0, drag.cols - 1);
        int slot = row * drag.cols + col;
        if (drag.hasStartButton && slot == 0) {
            slot = 1;
        }
        return drag.topOffset + slot * drag.gridRowHeight;
    }

    return drag.topOffset + (gridRows * drag.cols) * drag.gridRowHeight +
           (pt.Y - drag.gridBottomY);
}

// ============================================================================
// Taskbar.View.dll hooks
// ============================================================================

using IUIElement_Arrange_t =
    HRESULT(WINAPI*)(void* pThis, winrt::Windows::Foundation::Rect rect);
IUIElement_Arrange_t IUIElement_Arrange_Original = nullptr;

HRESULT WINAPI IUIElement_Arrange_Hook(void* pThis,
                                       winrt::Windows::Foundation::Rect rect) {
    auto original = [=] { return IUIElement_Arrange_Original(pThis, rect); };

    if (!g_inArrangeOverride || g_unloading ||
        (g_passPlan.evaluated && !g_passPlan.active)) {
        return original();
    }

    try {
        FrameworkElement element = nullptr;
        reinterpret_cast<IUnknown*>(pThis)->QueryInterface(
            winrt::guid_of<FrameworkElement>(), winrt::put_abi(element));
        if (!element) {
            return original();
        }

        void* elementAbi = winrt::get_abi(element);

        // Evaluate TaskbarState and build the layout pass plan once per
        // ArrangeOverride pass on the first child of TaskbarFrameRepeater.
        if (!g_passPlan.evaluated) {
            auto parent = Media::VisualTreeHelper::GetParent(element)
                              .try_as<FrameworkElement>();
            if (!parent || parent.Name() != L"TaskbarFrameRepeater") {
                return original();
            }

            g_passPlan.evaluated = true;
            auto xamlRoot = parent.XamlRoot();
            TaskbarState* taskbarState =
                xamlRoot ? GetTaskbarState(xamlRoot) : nullptr;
            if (!taskbarState || !taskbarState->vertical) {
                return original();
            }

            BuildLayoutPassPlan(parent, taskbarState, g_layoutSize);
            if (!g_passPlan.active) {
                return original();
            }
        }

        auto planIt = g_passPlan.items.find(elementAbi);
        if (planIt == g_passPlan.items.end()) {
            return original();
        }

        if (!g_dragState.active) {
            if (auto it = g_arrangedItems.find(elementAbi);
                it != g_arrangedItems.end() &&
                IsSameSlot(it->second.rect, rect) &&
                std::abs(it->second.layoutWidth - g_layoutSize.Width) < 0.5f) {
                return original();
            }
        }

        PlannedPlacement const& planned = planIt->second;
        winrt::Windows::Foundation::Rect newRect = planned.rect;

        if (planned.isSystemTrayItem) {
            float trayY = std::min(
                rect.Y,
                static_cast<float>(g_passPlan.visibleLength - rect.Height));
            newRect = winrt::Windows::Foundation::Rect{
                0.0f, std::max(0.0f, trayY), g_passPlan.layoutWidth,
                rect.Height > 0 ? rect.Height : planned.rect.Height};
        } else if (planned.isGridItem && g_dragState.active &&
                   g_dragState.isGridItem && g_passPlan.cols > 1 &&
                   g_passPlan.gridItemCount > 0 &&
                   g_passPlan.draggedGridIndex >= 0) {
            // Keep StartButton anchored in cell (0,0) with its alignment.
            if (g_passPlan.hasStartButton && planned.gridIndex == 0) {
                newRect = planned.rect;
            } else {
                // Shift non-dragged grid items cleanly within [0 .. gridItemCount-1]
                // to open the target cell under the cursor without ever leaking
                // into the 1-column running windows area.
                int minSlot = g_passPlan.hasStartButton ? 1 : 0;
                int maxSlot = std::max(minSlot, g_passPlan.gridItemCount - 1);
                int targetSlot =
                    g_dragState.hasPointerPos
                        ? std::clamp(
                              static_cast<int>(std::lround(
                                  (g_dragState.currentPointerVirtualY -
                                   g_passPlan.topOffset) /
                                  g_passPlan.gridRowHeight)),
                              minSlot, maxSlot)
                        : g_passPlan.draggedGridIndex;

                int k = planned.gridIndex;
                if (k == g_passPlan.draggedGridIndex) {
                    newRect = planned.rect;
                } else {
                    int s = k;
                    if (g_passPlan.draggedGridIndex < targetSlot &&
                        k > g_passPlan.draggedGridIndex && k <= targetSlot) {
                        s = k - 1;
                    } else if (g_passPlan.draggedGridIndex > targetSlot &&
                               k >= targetSlot &&
                               k < g_passPlan.draggedGridIndex) {
                        s = k + 1;
                    }
                    s = std::clamp(s, minSlot, maxSlot);

                    int row = s / g_passPlan.cols;
                    int col = s % g_passPlan.cols;
                    float shiftY =
                        (row == 0)
                            ? 0.0f
                            : (g_passPlan.topOffset +
                               row * g_passPlan.gridRowHeight);
                    float shiftH =
                        (row == 0)
                            ? (g_passPlan.gridRowHeight + g_passPlan.topOffset)
                            : g_passPlan.gridRowHeight;
                    ApplyGridCellStyleForSlot(
                        element, row, g_passPlan.topOffset,
                        g_passPlan.gridRowHeight, g_passPlan.colX[col],
                        g_passPlan.colW[col], g_passPlan.hitX[col],
                        g_passPlan.hitW[col]);
                    newRect = winrt::Windows::Foundation::Rect{
                        g_passPlan.hitX[col], shiftY, g_passPlan.hitW[col],
                        shiftH};
                }
            }
        } else if (planned.stackIndex >= 0 &&
                   planned.stackIndex < g_passPlan.draggableStackCount &&
                   g_dragState.active && !g_dragState.isGridItem &&
                   g_passPlan.draggedStackIndex >= 0 &&
                   g_passPlan.draggableStackCount > 0) {
            int targetIdx =
                (g_dragState.confirmedWindowTargetIdx >= 0)
                    ? std::clamp(g_dragState.confirmedWindowTargetIdx, 0,
                                 g_passPlan.draggableStackCount - 1)
                    : g_passPlan.draggedStackIndex;

            int k = planned.stackIndex;
            if (k == g_passPlan.draggedStackIndex) {
                newRect = planned.rect;
            } else {
                int s = k;
                if (g_passPlan.draggedStackIndex < targetIdx &&
                    k > g_passPlan.draggedStackIndex && k <= targetIdx) {
                    s = k - 1;
                } else if (g_passPlan.draggedStackIndex > targetIdx &&
                           k >= targetIdx && k < g_passPlan.draggedStackIndex) {
                    s = k + 1;
                }
                s = std::clamp(s, 0, g_passPlan.draggableStackCount - 1);

                newRect = winrt::Windows::Foundation::Rect{
                    0.0f, g_passPlan.stackSlotY[s], g_passPlan.layoutWidth,
                    rect.Height > 0 ? rect.Height : planned.rect.Height};
            }
        }

        if (!IsSameSlot(newRect, rect)) {
            g_arrangedItems[elementAbi] =
                ArrangedItem{winrt::make_weak(element), newRect,
                             g_passPlan.layoutWidth};
        } else {
            g_arrangedItems.erase(elementAbi);
        }

        return IUIElement_Arrange_Original(pThis, newRect);
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"IUIElement_Arrange_Hook error %08X",
               static_cast<unsigned>(hr));
        return original();
    }
}

using TaskbarCollapsibleLayout_ArrangeOverride_t =
    HRESULT(WINAPI*)(void* pThis,
                     void* context,
                     winrt::Windows::Foundation::Size size,
                     winrt::Windows::Foundation::Size* resultSize);
TaskbarCollapsibleLayout_ArrangeOverride_t
    TaskbarCollapsibleLayout_ArrangeOverride_Original = nullptr;

HRESULT WINAPI TaskbarCollapsibleLayout_ArrangeOverride_Hook(
    void* pThis,
    void* context,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    [[maybe_unused]] static bool hooked = [] {
        Shapes::Rectangle rectangle;
        IUIElement element = rectangle;

        void** vtable = *reinterpret_cast<void***>(winrt::get_abi(element));
        auto arrange = reinterpret_cast<IUIElement_Arrange_t>(vtable[92]);

        WindhawkUtils::SetFunctionHook(arrange, IUIElement_Arrange_Hook,
                                       &IUIElement_Arrange_Original);
        Wh_ApplyHookOperations();
        return true;
    }();

    if (g_inArrangeOverride) {
        return TaskbarCollapsibleLayout_ArrangeOverride_Original(
            pThis, context, size, resultSize);
    }

    ScopedFlag scopedFlag(&g_inArrangeOverride);
    g_layoutSize = size;
    g_passPlan.Reset();

    if ((++g_arrangePassCounter & 0x3Fu) == 0) {
        PruneWeakCaches();
    }

    HRESULT ret = TaskbarCollapsibleLayout_ArrangeOverride_Original(
        pThis, context, size, resultSize);

    if (g_passPlan.active && g_passPlan.hasStartButton && !g_dragState.active) {
        AlignStartButtonToPeers(g_passPlan);
    }

    if (g_passPlan.taskbarState) {
        int& changesInARow = g_passPlan.taskbarState->marginChangesInARow;
        changesInARow = g_passPlan.changedMargin ? changesInARow + 1 : 0;
    }

    g_passPlan.Reset();
    return ret;
}

// Refresh layout immediately whenever a TaskListButton flips between pinned
// (non-running) and running.
void WINAPI TaskListButton_UpdateVisualStates_Hook(void* pThis) {
    TaskListButton_UpdateVisualStates_Original(pThis);

    if (g_unloading || !TaskListButton_get_IsRunning_Original) {
        return;
    }

    try {
        auto button = TaskListButtonElementFromImpl(pThis);
        if (!button) {
            return;
        }

        auto parent =
            Media::VisualTreeHelper::GetParent(button).try_as<FrameworkElement>();
        if (!parent || parent.Name() != L"TaskbarFrameRepeater") {
            return;
        }

        auto xamlRoot = parent.XamlRoot();
        if (!xamlRoot || !GetTaskbarState(xamlRoot)->vertical) {
            return;
        }

        SyncTaskListButtonIndicators(button, /*rescan=*/true, pThis);

        bool running = IsButtonRunning(button);
        auto [it, inserted] = g_lastRunningStates.emplace(
            pThis, RunningButtonState{winrt::make_weak(button), running});
        if (!inserted && it->second.element.get() == button &&
            it->second.running == running) {
            return;
        }

        it->second = RunningButtonState{winrt::make_weak(button), running};

        if (running) {
            RestoreItemPanelStyle(button);
        } else {
            int cols = std::clamp(g_settings.launcherColumns.load(), 1, 8);
            double width = parent.ActualWidth();
            if (cols > 1 && width > 0) {
                float leftPad = 0.0f;
                float rightPad = 0.0f;
                GetEffectiveGridHorizontalGaps(static_cast<float>(width), cols,
                                               &leftPad, &rightPad);
                double visW =
                    std::max(1.0, (width - leftPad - rightPad) / cols);
                ApplyCompactGridItemStyle(button, visW, visW);
            }
        }

        parent.InvalidateMeasure();
        parent.InvalidateArrange();
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"TaskListButton_UpdateVisualStates_Hook error %08X",
               static_cast<unsigned>(hr));
    }
}

void SyncIndicatorsForTaskListButtonImpl(void* pThis) {
    if (g_unloading || !g_settings.hideWindowIndicators.load()) {
        return;
    }

    try {
        auto button = TaskListButtonElementFromImpl(pThis);
        if (!button) {
            return;
        }

        auto parent =
            Media::VisualTreeHelper::GetParent(button).try_as<FrameworkElement>();
        if (!parent || parent.Name() != L"TaskbarFrameRepeater") {
            return;
        }

        auto xamlRoot = parent.XamlRoot();
        if (!xamlRoot || !GetTaskbarState(xamlRoot)->vertical) {
            return;
        }

        SyncTaskListButtonIndicators(button, /*rescan=*/true, pThis);
    } catch (...) {
    }
}

void WINAPI TaskListButton_InitializeRunningIndicator_Hook(void* pThis) {
    TaskListButton_InitializeRunningIndicator_Original(pThis);
    SyncIndicatorsForTaskListButtonImpl(pThis);
}

void WINAPI TaskListButton_ShowAllIndicators_Hook(void* pThis) {
    if (!g_unloading && g_settings.hideWindowIndicators.load()) {
        try {
            auto button = TaskListButtonElementFromImpl(pThis);
            if (button) {
                auto parent = Media::VisualTreeHelper::GetParent(button)
                                  .try_as<FrameworkElement>();
                if (parent && parent.Name() == L"TaskbarFrameRepeater") {
                    auto xamlRoot = parent.XamlRoot();
                    if (xamlRoot && GetTaskbarState(xamlRoot)->vertical) {
                        SyncTaskListButtonIndicators(button, /*rescan=*/true,
                                                     pThis);
                        return;
                    }
                }
            }
        } catch (...) {
        }
    }
    TaskListButton_ShowAllIndicators_Original(pThis);
}

using TaskListButton_UpdateDragAnimation_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateDragAnimation_t
    TaskListButton_UpdateDragAnimation_Original = nullptr;

void WINAPI TaskListButton_UpdateDragAnimation_Hook(void* pThis) {
    if (g_dragState.active && !g_unloading) {
        try {
            auto button = TaskListButtonElementFromImpl(pThis);
            if (button &&
                winrt::get_abi(button) != g_dragState.draggedElementAbi) {
                auto t = button.Translation();
                if (t.x != 0.0f || t.y != 0.0f) {
                    t.x = 0.0f;
                    t.y = 0.0f;
                    button.Translation(t);
                }
                return;
            }
        } catch (...) {
        }
    }
    TaskListButton_UpdateDragAnimation_Original(pThis);
}

using TaskListButton_UpdateRunningIndicatorSize_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateRunningIndicatorSize_t
    TaskListButton_UpdateRunningIndicatorSize_Original = nullptr;

void WINAPI TaskListButton_UpdateRunningIndicatorSize_Hook(void* pThis) {
    TaskListButton_UpdateRunningIndicatorSize_Original(pThis);
    SyncIndicatorsForTaskListButtonImpl(pThis);
}

using TaskListButton_UpdateProgressBar_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateProgressBar_t TaskListButton_UpdateProgressBar_Original =
    nullptr;

void WINAPI TaskListButton_UpdateProgressBar_Hook(void* pThis) {
    TaskListButton_UpdateProgressBar_Original(pThis);
    SyncIndicatorsForTaskListButtonImpl(pThis);
}

void HandleLoadedRunningIndicatorSender(
    winrt::Windows::Foundation::IInspectable const& sender) {
    if (g_unloading || !g_settings.hideWindowIndicators.load()) {
        return;
    }

    try {
        auto indicator = sender.try_as<FrameworkElement>();
        if (!indicator) {
            return;
        }

        auto xamlRoot = indicator.XamlRoot();
        if (!xamlRoot || !GetTaskbarState(xamlRoot)->vertical) {
            return;
        }

        if (auto button =
                FindParentByClassName(indicator, L"Taskbar.TaskListButton")) {
            SyncTaskListButtonIndicators(button, /*rescan=*/true);
        } else {
            ApplyHiddenIndicatorStyle(indicator);
        }
    } catch (...) {
    }
}

using TaskbarResources_OnRunningIndicatorLoaded_t =
    void(WINAPI*)(void* pThis,
                  winrt::Windows::Foundation::IInspectable const& sender,
                  void* args);
TaskbarResources_OnRunningIndicatorLoaded_t
    TaskbarResources_OnRunningIndicatorLoaded_Original = nullptr;

void WINAPI TaskbarResources_OnRunningIndicatorLoaded_Hook(
    void* pThis,
    winrt::Windows::Foundation::IInspectable const& sender,
    void* args) {
    TaskbarResources_OnRunningIndicatorLoaded_Original(pThis, sender, args);
    HandleLoadedRunningIndicatorSender(sender);
}

using TaskListButtonHandlers_HandleRunningIndicatorLoaded_t =
    void(WINAPI*)(winrt::Windows::Foundation::IInspectable const& sender,
                  void* args);
TaskListButtonHandlers_HandleRunningIndicatorLoaded_t
    TaskListButtonHandlers_HandleRunningIndicatorLoaded_Original = nullptr;

void WINAPI TaskListButtonHandlers_HandleRunningIndicatorLoaded_Hook(
    winrt::Windows::Foundation::IInspectable const& sender,
    void* args) {
    TaskListButtonHandlers_HandleRunningIndicatorLoaded_Original(sender, args);
    HandleLoadedRunningIndicatorSender(sender);
}

using ExperienceToggleButton_UpdateButtonPadding_t = void(WINAPI*)(void* pThis);
ExperienceToggleButton_UpdateButtonPadding_t
    ExperienceToggleButton_UpdateButtonPadding_Original = nullptr;

void WINAPI ExperienceToggleButton_UpdateButtonPadding_Hook(void* pThis) {
    ExperienceToggleButton_UpdateButtonPadding_Original(pThis);

    if (g_unloading) {
        return;
    }

    try {
        int cols = std::clamp(g_settings.launcherColumns.load(), 1, 8);
        if (cols <= 1) {
            return;
        }

        FrameworkElement button = nullptr;
        static_cast<IUnknown**>(pThis)[1]->QueryInterface(
            winrt::guid_of<FrameworkElement>(), winrt::put_abi(button));
        if (!button ||
            winrt::get_class_name(button) ==
                L"Taskbar.AugmentedEntryPointButton") {
            return;
        }

        auto parent =
            Media::VisualTreeHelper::GetParent(button).try_as<FrameworkElement>();
        if (!parent || parent.Name() != L"TaskbarFrameRepeater") {
            return;
        }

        auto xamlRoot = parent.XamlRoot();
        TaskbarState* taskbarState =
            xamlRoot ? GetTaskbarState(xamlRoot) : nullptr;
        if (!taskbarState || !taskbarState->vertical) {
            return;
        }

        if (!IsStartButton(button) &&
            !(g_settings.includeSystemButtonsInGrid.load() &&
              IsOtherCompactSystemButton(button))) {
            return;
        }

        NormalizeCompactExperienceButtonBox(button, /*fromPaddingHook=*/true);
        if (IsStartButton(button)) {
            taskbarState->startAligned = false;
            taskbarState->startAlignAttempts = 0;
        }
    } catch (...) {
    }
}

// Keep ExperienceToggleButtons (Start / Task View) compact on vertical taskbar.
using ExperienceToggleButton_TaskbarItemGroupingMode_t =
    void(WINAPI*)(void* pThis, int groupingMode);
ExperienceToggleButton_TaskbarItemGroupingMode_t
    ExperienceToggleButton_TaskbarItemGroupingMode_Original = nullptr;

void WINAPI ExperienceToggleButton_TaskbarItemGroupingMode_Hook(
    void* pThis,
    int groupingMode) {
    if (!g_unloading && g_settings.launcherColumns.load() > 1) {
        try {
            FrameworkElement button = nullptr;
            static_cast<IUnknown**>(pThis)[1]->QueryInterface(
                winrt::guid_of<FrameworkElement>(), winrt::put_abi(button));
            if (button) {
                auto xamlRoot = button.XamlRoot();
                bool isVertical =
                    xamlRoot && GetTaskbarState(xamlRoot)->vertical;
                if (isVertical &&
                    (IsStartButton(button) ||
                     g_settings.includeSystemButtonsInGrid.load())) {
                    // 0 = AlwaysCombine (compact icon-only on vertical taskbar)
                    groupingMode = 0;
                }
            }
        } catch (...) {
        }
    }

    ExperienceToggleButton_TaskbarItemGroupingMode_Original(pThis, groupingMode);
}

// Per-cell ToolTip placement for 3-column grid buttons.
// Native vertical Windows 11 sets ToolTip.PlacementRect across the entire
// taskbar width (160 px), placing hover text bubbles right outside the taskbar
// edge even when hovering column 0 or column 1. Narrow PlacementRect to the
// hovered button's actual grid cell so its text bubble opens right next to it.
bool FindToolTipAndOwner(DependencyObject const& current,
                         FrameworkElement* outOwner,
                         Controls::ToolTip* outToolTip) {
    if (!current) {
        return false;
    }

    if (auto fe = current.try_as<FrameworkElement>()) {
        if (auto ttObj = Controls::ToolTipService::GetToolTip(fe)) {
            if (auto tt = ttObj.try_as<Controls::ToolTip>()) {
                *outOwner = fe;
                *outToolTip = tt;
                return true;
            }
        }
    }

    int count = Media::VisualTreeHelper::GetChildrenCount(current);
    for (int i = 0; i < count; i++) {
        if (FindToolTipAndOwner(Media::VisualTreeHelper::GetChild(current, i),
                                outOwner, outToolTip)) {
            return true;
        }
    }

    return false;
}

void SyncGridButtonToolTipPlacement(FrameworkElement const& button) {
    if (!button || g_unloading) {
        return;
    }

    int cols = std::clamp(g_settings.launcherColumns.load(), 1, 8);
    if (cols <= 1) {
        return;
    }

    auto repeater =
        Media::VisualTreeHelper::GetParent(button).try_as<FrameworkElement>();
    if (!repeater || repeater.Name() != L"TaskbarFrameRepeater") {
        return;
    }

    auto xamlRoot = repeater.XamlRoot();
    TaskbarState* taskbarState = xamlRoot ? GetTaskbarState(xamlRoot) : nullptr;
    if (!taskbarState || !taskbarState->vertical) {
        return;
    }

    bool isStart = false;
    winrt::hstring className = winrt::get_class_name(button);
    std::wstring_view cls = className;
    if (cls == L"Taskbar.TaskListButton") {
        if (IsButtonRunning(button)) {
            return;
        }
    } else if (cls == L"Taskbar.ExperienceToggleButton") {
        isStart = Automation::AutomationProperties::GetAutomationId(button) ==
                  L"StartButton";
        if (!isStart && !g_settings.includeSystemButtonsInGrid.load()) {
            return;
        }
    } else if (!g_settings.includeSystemButtonsInGrid.load() ||
               !IsOtherCompactSystemButton(button)) {
        return;
    }

    double repeaterW = repeater.ActualWidth();
    double repeaterH = repeater.ActualHeight();
    if (!(repeaterW > 0)) {
        return;
    }

    FrameworkElement owner = nullptr;
    Controls::ToolTip toolTip = nullptr;
    if (!FindToolTipAndOwner(button, &owner, &toolTip) || !owner || !toolTip) {
        return;
    }

    FrameworkElement coordSpace =
        toolTip.PlacementTarget().try_as<FrameworkElement>();
    if (!coordSpace) {
        coordSpace = owner;
    }

    float extraGap = 0.0f;
    void* buttonAbi = winrt::get_abi(button);
    auto modIt = g_modifiedItems.find(buttonAbi);
    if (modIt != g_modifiedItems.end() && modIt->second.item.get() == button) {
        extraGap = modIt->second.toolTipExtraGap;
    }

    if (auto origRectRef = toolTip.PlacementRect()) {
        auto origRect = origRectRef.Value();
        // Capture stock Windows PlacementRect (and any built-in edge gap) when
        // Windows has just set a full-taskbar-width PlacementRect.
        if (origRect.Width >= static_cast<float>(repeaterW * 0.8)) {
            auto repBounds = repeater.TransformToVisual(coordSpace)
                                 .TransformBounds(winrt::Windows::Foundation::Rect{
                                     0.0f, 0.0f, static_cast<float>(repeaterW),
                                     static_cast<float>(repeaterH > 0 ? repeaterH
                                                                      : 42.0)});
            float rawGap = taskbarState->dockedRight
                               ? (repBounds.X - origRect.X)
                               : ((origRect.X + origRect.Width) -
                                  (repBounds.X + repBounds.Width));
            extraGap = std::clamp(rawGap, 0.0f, 16.0f);

            if (modIt != g_modifiedItems.end() &&
                modIt->second.item.get() == button) {
                if (!modIt->second.modifiedToolTip.get()) {
                    modIt->second.modifiedToolTip = winrt::make_weak(toolTip);
                    modIt->second.origToolTipPlacement = toolTip.Placement();
                    modIt->second.origToolTipHorizOffset =
                        toolTip.HorizontalOffset();
                }
                modIt->second.hasOrigPlacementRect = true;
                modIt->second.origPlacementRect = origRect;
                modIt->second.toolTipExtraGap = extraGap;
            }
        }
    }

    if (modIt != g_modifiedItems.end() && modIt->second.item.get() == button &&
        !modIt->second.modifiedToolTip.get()) {
        modIt->second.modifiedToolTip = winrt::make_weak(toolTip);
        modIt->second.origToolTipPlacement = toolTip.Placement();
        modIt->second.origToolTipHorizOffset = toolTip.HorizontalOffset();
    }

    if (std::abs(toolTip.HorizontalOffset()) > 0.05) {
        toolTip.HorizontalOffset(0.0);
    }

    float topPad = GetEffectiveGridTopGap();
    float leftPad = 0.0f;
    float rightPad = 0.0f;
    GetEffectiveGridHorizontalGaps(static_cast<float>(repeaterW), cols,
                                   &leftPad, &rightPad);
    float colW = static_cast<float>(
        std::max(1.0, (repeaterW - leftPad - rightPad) / cols));
    float rowH = GetEffectiveGridRowHeight();
    winrt::Windows::Foundation::Rect cellInRepeater{};
    if (isStart) {
        cellInRepeater = {leftPad, topPad, colW, rowH};
    } else if (auto arrIt = g_arrangedItems.find(buttonAbi);
               arrIt != g_arrangedItems.end()) {
        cellInRepeater = arrIt->second.rect;
    } else {
        float w = static_cast<float>(button.ActualWidth());
        cellInRepeater = {static_cast<float>(button.ActualOffset().x),
                          static_cast<float>(button.ActualOffset().y),
                          w > 0.0f ? w : colW, rowH};
    }

    auto localRect =
        repeater.TransformToVisual(coordSpace).TransformBounds(cellInRepeater);
    if (taskbarState->dockedRight) {
        localRect.X -= extraGap;
        localRect.Width += extraGap;
    } else {
        localRect.Width += extraGap;
    }

    auto desiredPlacement = taskbarState->dockedRight
                                ? Controls::Primitives::PlacementMode::Left
                                : Controls::Primitives::PlacementMode::Right;
    if (toolTip.Placement() != desiredPlacement) {
        toolTip.Placement(desiredPlacement);
    }
    toolTip.PlacementRect(localRect);
}

FrameworkElement ExperienceToggleButtonElementFromImpl(void* pThis) {
    if (!pThis) {
        return nullptr;
    }

    FrameworkElement button = nullptr;
    static_cast<IUnknown**>(pThis)[1]->QueryInterface(
        winrt::guid_of<FrameworkElement>(), winrt::put_abi(button));
    return button;
}

using TaskListButton_UpdateToolTipPlacementForHoverState_t =
    void(WINAPI*)(void* pThis);
TaskListButton_UpdateToolTipPlacementForHoverState_t
    TaskListButton_UpdateToolTipPlacementForHoverState_Original = nullptr;

void WINAPI TaskListButton_UpdateToolTipPlacementForHoverState_Hook(
    void* pThis) {
    TaskListButton_UpdateToolTipPlacementForHoverState_Original(pThis);
    if (!g_unloading) {
        try {
            SyncGridButtonToolTipPlacement(TaskListButtonElementFromImpl(pThis));
        } catch (...) {
        }
    }
}

using TaskListButton_AddToolTipContent_t = void(WINAPI*)(void* pThis);
TaskListButton_AddToolTipContent_t TaskListButton_AddToolTipContent_Original =
    nullptr;

void WINAPI TaskListButton_AddToolTipContent_Hook(void* pThis) {
    TaskListButton_AddToolTipContent_Original(pThis);
    if (!g_unloading) {
        try {
            SyncGridButtonToolTipPlacement(TaskListButtonElementFromImpl(pThis));
        } catch (...) {
        }
    }
}

using TaskListButton_OnPointerEntered_t = void(WINAPI*)(void* pThis,
                                                        void* args);
TaskListButton_OnPointerEntered_t TaskListButton_OnPointerEntered_Original =
    nullptr;

void WINAPI TaskListButton_OnPointerEntered_Hook(void* pThis, void* args) {
    TaskListButton_OnPointerEntered_Original(pThis, args);
    if (!g_unloading) {
        try {
            SyncGridButtonToolTipPlacement(TaskListButtonElementFromImpl(pThis));
        } catch (...) {
        }
    }
}

using ExperienceToggleButton_UpdateToolTipPlacementForHoverState_t =
    void(WINAPI*)(void* pThis, bool param1);
ExperienceToggleButton_UpdateToolTipPlacementForHoverState_t
    ExperienceToggleButton_UpdateToolTipPlacementForHoverState_Original =
        nullptr;

void WINAPI ExperienceToggleButton_UpdateToolTipPlacementForHoverState_Hook(
    void* pThis,
    bool param1) {
    ExperienceToggleButton_UpdateToolTipPlacementForHoverState_Original(pThis,
                                                                        param1);
    if (!g_unloading) {
        try {
            SyncGridButtonToolTipPlacement(
                ExperienceToggleButtonElementFromImpl(pThis));
        } catch (...) {
        }
    }
}

using ExperienceToggleButton_OnPointerEntered_t = void(WINAPI*)(void* pThis,
                                                                void* args);
ExperienceToggleButton_OnPointerEntered_t
    ExperienceToggleButton_OnPointerEntered_Original = nullptr;

void WINAPI ExperienceToggleButton_OnPointerEntered_Hook(void* pThis,
                                                         void* args) {
    ExperienceToggleButton_OnPointerEntered_Original(pThis, args);
    if (!g_unloading) {
        try {
            SyncGridButtonToolTipPlacement(
                ExperienceToggleButtonElementFromImpl(pThis));
        } catch (...) {
        }
    }
}

// Jump-list button bounds capture.
using TaskbarResources_OnTaskListButtonContextRequested_t =
    void(WINAPI*)(void* pThis, UIElement const& sender, void* args);
TaskbarResources_OnTaskListButtonContextRequested_t
    TaskbarResources_OnTaskListButtonContextRequested_Original = nullptr;

void WINAPI
TaskbarResources_OnTaskListButtonContextRequested_Hook(void* pThis,
                                                       UIElement const& sender,
                                                       void* args) {
    auto original = [=] {
        TaskbarResources_OnTaskListButtonContextRequested_Original(
            pThis, sender, args);
    };

    try {
        if (!GetBoundsInXamlRoot(sender, &g_jumpListButtonBounds)) {
            original();
            return;
        }
    } catch (...) {
        original();
        return;
    }

    ScopedFlag scopedFlag(&g_hasJumpListButtonBounds);
    original();
}

using TaskListButtonHandlers_HandleContextRequested_t =
    void(WINAPI*)(UIElement const& sender, void* args);
TaskListButtonHandlers_HandleContextRequested_t
    TaskListButtonHandlers_HandleContextRequested_Original = nullptr;

void WINAPI
TaskListButtonHandlers_HandleContextRequested_Hook(UIElement const& sender,
                                                   void* args) {
    auto original = [=] {
        TaskListButtonHandlers_HandleContextRequested_Original(sender, args);
    };

    try {
        if (!GetBoundsInXamlRoot(sender, &g_jumpListButtonBounds)) {
            original();
            return;
        }
    } catch (...) {
        original();
        return;
    }

    ScopedFlag scopedFlag(&g_hasJumpListButtonBounds);
    original();
}

// 2D drag-and-drop hooks.
thread_local void const* g_activeVirtualBoundsVector = nullptr;

using TaskListButton_OnDragStartedGesture_t =
    void(WINAPI*)(void* pThis, winrt::Windows::Foundation::Point point);
TaskListButton_OnDragStartedGesture_t
    TaskListButton_OnDragStartedGesture_Original = nullptr;

void WINAPI TaskListButton_OnDragStartedGesture_Hook(
    void* pThis,
    winrt::Windows::Foundation::Point point) {
    auto original = [=] {
        TaskListButton_OnDragStartedGesture_Original(pThis, point);
    };

    g_dragState = DragState{};

    if (g_unloading || g_settings.launcherColumns.load() <= 1) {
        original();
        return;
    }

    try {
        auto button = TaskListButtonElementFromImpl(pThis);
        auto repeater =
            button ? Media::VisualTreeHelper::GetParent(button)
                         .try_as<FrameworkElement>()
                   : nullptr;
        auto xamlRoot = repeater ? repeater.XamlRoot() : nullptr;
        if (!button || !repeater ||
            repeater.Name() != L"TaskbarFrameRepeater" || !xamlRoot ||
            !GetTaskbarState(xamlRoot)->vertical) {
            original();
            return;
        }

        int cols = std::clamp(g_settings.launcherColumns.load(), 1, 8);
        float layoutWidth = static_cast<float>(repeater.ActualWidth());
        float gridRowHeight = GetEffectiveGridRowHeight();

        struct IndexedChild {
            int index;
            FrameworkElement element;
        };

        std::vector<IndexedChild> shown;
        int count = Media::VisualTreeHelper::GetChildrenCount(repeater);
        auto ir =
            repeater.try_as<winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater>();
        shown.reserve(count);
        int maxIdx = -1;
        for (int i = 0; i < count; i++) {
            auto c = Media::VisualTreeHelper::GetChild(repeater, i)
                         .try_as<FrameworkElement>();
            if (!c || !IsShownItem(ir, c)) {
                continue;
            }
            int idx = ir ? ir.GetElementIndex(c) : i;
            if (idx >= 0) {
                shown.push_back({idx, c});
                maxIdx = std::max(maxIdx, idx);
            }
        }

        std::sort(shown.begin(), shown.end(),
                  [](IndexedChild const& a, IndexedChild const& b) {
                      return a.index < b.index;
                  });

        bool includeSys = g_settings.includeSystemButtonsInGrid.load();
        bool hasStart = false;
        for (auto const& entry : shown) {
            if (IsStartButton(entry.element)) {
                hasStart = true;
                break;
            }
        }

        int nextNonStartGridSlot = hasStart ? 1 : 0;
        int gridCount = hasStart ? 1 : 0;
        int draggedGridSlot = -1;
        int draggedStackIdx = -1;
        int nextStackIdx = 0;
        void* draggedAbi = winrt::get_abi(button);
        std::vector<DragItemInfo> byRepeaterIndex(
            static_cast<size_t>(std::max(0, maxIdx + 1)));

        for (auto const& entry : shown) {
            auto const& c = entry.element;
            winrt::hstring className = winrt::get_class_name(c);
            std::wstring_view cls = className;
            DragItemInfo info{};

            if (cls == L"Taskbar.TaskListButton") {
                if (!IsButtonRunning(c)) {
                    info.isGrid = true;
                    info.gridSlot = nextNonStartGridSlot++;
                    gridCount++;
                    if (winrt::get_abi(c) == draggedAbi) {
                        draggedGridSlot = info.gridSlot;
                    }
                } else {
                    info.isWindow = true;
                    info.visualY = static_cast<float>(c.ActualOffset().y);
                    float h = static_cast<float>(c.ActualHeight());
                    if (!(h > 0.0f)) {
                        h = static_cast<float>(c.DesiredSize().Height);
                    }
                    info.visualH = h > 0.0f ? h : 44.0f;
                    if (winrt::get_abi(c) == draggedAbi) {
                        draggedStackIdx = nextStackIdx;
                    }
                    nextStackIdx++;
                }
            } else if (cls == L"Taskbar.ExperienceToggleButton") {
                if (Automation::AutomationProperties::GetAutomationId(c) ==
                    L"StartButton") {
                    info.isGrid = true;
                    info.gridSlot = 0;
                } else if (includeSys) {
                    info.isGrid = true;
                    info.gridSlot = nextNonStartGridSlot++;
                    gridCount++;
                }
            } else if (includeSys && IsOtherCompactSystemButton(c)) {
                info.isGrid = true;
                info.gridSlot = nextNonStartGridSlot++;
                gridCount++;
            }

            if (entry.index >= 0 &&
                static_cast<size_t>(entry.index) < byRepeaterIndex.size()) {
                byRepeaterIndex[static_cast<size_t>(entry.index)] = info;
            }
        }

        float effectiveLayoutWidth = layoutWidth > 0 ? layoutWidth : 160.0f;
        float topPad = GetEffectiveGridTopGap();
        float leftPad = 0.0f;
        float rightPad = 0.0f;
        GetEffectiveGridHorizontalGaps(effectiveLayoutWidth, cols, &leftPad,
                                       &rightPad);
        int gridRows = (gridCount + cols - 1) / cols;
        float sectionGap =
            static_cast<float>(std::max(0, g_settings.gridBottomGap.load()));
        float gridBottomY = topPad + gridRows * gridRowHeight + sectionGap;

        // Recompute monotonic visualY for running windows directly from
        // gridBottomY so m_dragStartRect, GetDropPlaceholder, and
        // UpdateDragAnimation all share identical 1D window coordinates.
        float curWinY = gridBottomY;
        std::vector<DragState::WindowSlot> windowSlots;
        for (auto& info : byRepeaterIndex) {
            if (info.isWindow) {
                info.visualY = curWinY;
                windowSlots.push_back({info.visualY, info.visualH});
                curWinY += info.visualH;
            }
        }

        g_dragState.active = true;
        g_dragState.isGridItem =
            IsTaskListButton(button) && !IsButtonRunning(button);
        g_dragState.draggedElementAbi = draggedAbi;
        g_dragState.startButtonX = button.ActualOffset().x;
        g_dragState.topOffset = topPad;
        g_dragState.leftPadding = leftPad;
        g_dragState.rightPadding = rightPad;
        g_dragState.gridRowHeight = gridRowHeight;
        g_dragState.gridBottomY = gridBottomY;
        g_dragState.maxWindowBottomY = std::max(gridBottomY, curWinY);
        g_dragState.layoutWidth = effectiveLayoutWidth;
        g_dragState.cols = cols;
        g_dragState.gridItemCount = gridCount;
        g_dragState.hasStartButton = hasStart;
        g_dragState.draggedGridSlot = draggedGridSlot;
        g_dragState.lastPreviewTarget = -1;
        g_dragState.draggedStackIdx = draggedStackIdx;
        g_dragState.confirmedWindowTargetIdx = draggedStackIdx;
        g_dragState.hasLastWindowDragY = false;
        g_dragState.lastWindowDragY = 0.0f;
        g_dragState.lastWindowDirection = 0;
        g_dragState.windowSlots = std::move(windowSlots);
        if (draggedGridSlot >= 0) {
            g_dragState.hasStartBoundsVirtualY = true;
            g_dragState.startBoundsVirtualY =
                g_dragState.topOffset + draggedGridSlot * gridRowHeight;
        }
        g_dragState.hasPointerPos = false;
        g_dragState.byRepeaterIndex = std::move(byRepeaterIndex);
    } catch (...) {
        g_dragState = DragState{};
        original();
        return;
    }

    ScopedFlag scopedFlag(&g_inDropPlaceholderCalculation);
    original();
}

void FinishDragCleanup(void* pThis, bool wasActiveDrag, bool wasGridDrag) {
    if (!wasActiveDrag) {
        return;
    }

    try {
        if (auto button = TaskListButtonElementFromImpl(pThis)) {
            if (wasGridDrag) {
                auto t = button.Translation();
                if (t.x != 0.0f || t.y != 0.0f) {
                    t.x = 0.0f;
                    t.y = 0.0f;
                    button.Translation(t);
                }
            }

            // Force a clean post-drag Measure + Arrange pass so items that
            // moved into or out of Row 0 / edge columns re-measure at their new
            // hitbox sizes and never remain shifted or stacked.
            g_arrangedItems.clear();
            button.InvalidateMeasure();
            if (auto repeater = Media::VisualTreeHelper::GetParent(button)
                                    .try_as<FrameworkElement>()) {
                if (repeater.Name() == L"TaskbarFrameRepeater") {
                    repeater.InvalidateMeasure();
                    repeater.InvalidateArrange();
                }
            }
        }
    } catch (...) {
    }
}

using TaskListButton_OnDragCompletedGesture_t = void(WINAPI*)(void* pThis);
TaskListButton_OnDragCompletedGesture_t
    TaskListButton_OnDragCompletedGesture_Original = nullptr;

void WINAPI TaskListButton_OnDragCompletedGesture_Hook(void* pThis) {
    bool wasActiveDrag = g_dragState.active;
    bool wasGridDrag = wasActiveDrag && g_dragState.isGridItem;
    // Clear drag state BEFORE calling Original so any synchronous Arrange
    // triggered during drop arranges every item into its non-overlapping slot.
    g_dragState = DragState{};
    TaskListButton_OnDragCompletedGesture_Original(pThis);
    FinishDragCleanup(pThis, wasActiveDrag, wasGridDrag);
}

using TaskListButton_CompleteDrag_t = void(WINAPI*)(void* pThis);
TaskListButton_CompleteDrag_t TaskListButton_CompleteDrag_Original = nullptr;

void WINAPI TaskListButton_CompleteDrag_Hook(void* pThis) {
    bool wasActiveDrag = g_dragState.active;
    bool wasGridDrag = wasActiveDrag && g_dragState.isGridItem;
    g_dragState = DragState{};
    TaskListButton_CompleteDrag_Original(pThis);
    FinishDragCleanup(pThis, wasActiveDrag, wasGridDrag);
}

using TaskListButton_UpdateDrag_t =
    void(WINAPI*)(void* pThis, winrt::Windows::Foundation::Point point);
TaskListButton_UpdateDrag_t TaskListButton_UpdateDrag_Original = nullptr;

void WINAPI
TaskListButton_UpdateDrag_Hook(void* pThis,
                               winrt::Windows::Foundation::Point point) {
    if (!g_dragState.active || g_unloading) {
        TaskListButton_UpdateDrag_Original(pThis, point);
        return;
    }

    g_dragState.hasPointerPos = true;
    g_dragState.currentPointerY = point.Y;
    if (g_dragState.isGridItem) {
        g_dragState.currentPointerVirtualY =
            MapPointerToVirtualY(point, g_dragState);
    }

    {
        ScopedFlag scopedFlag(&g_inDropPlaceholderCalculation);
        TaskListButton_UpdateDrag_Original(pThis, point);
    }

    int previewTarget =
        g_dragState.isGridItem
            ? static_cast<int>(
                  std::lround((g_dragState.currentPointerVirtualY -
                               g_dragState.topOffset) /
                              g_dragState.gridRowHeight))
            : g_dragState.confirmedWindowTargetIdx;
    if (previewTarget != g_dragState.lastPreviewTarget) {
        g_dragState.lastPreviewTarget = previewTarget;
        try {
            if (auto button = TaskListButtonElementFromImpl(pThis)) {
                if (auto repeater = Media::VisualTreeHelper::GetParent(button)
                                        .try_as<FrameworkElement>()) {
                    if (repeater.Name() == L"TaskbarFrameRepeater") {
                        repeater.InvalidateArrange();
                    }
                }
            }
        } catch (...) {
        }
    }

    // Native vertical taskbar only animates Y translation during drag; also
    // update X translation so a dragged 3-column icon follows the cursor in 2D.
    if (g_dragState.isGridItem) {
        try {
            if (auto button = TaskListButtonElementFromImpl(pThis)) {
                float btnW = static_cast<float>(button.ActualWidth());
                if (btnW > 0) {
                    float minTx =
                        g_dragState.leftPadding - g_dragState.startButtonX;
                    float maxTx =
                        (g_dragState.layoutWidth - g_dragState.rightPadding) -
                        g_dragState.startButtonX - btnW;
                    float desiredTx = std::clamp(
                        point.X - g_dragState.startButtonX - btnW * 0.5f, minTx,
                        std::max(minTx, maxTx));
                    auto t = button.Translation();
                    t.x = desiredTx;
                    button.Translation(t);
                }
            }
        } catch (...) {
        }
    }
}

// Builds a strictly monotonic 1D bounds vector from DragState's exact
// ItemsRepeater-indexed table (since TaskbarCollapsibleLayout::m_itemBounds
// holds un-gridded 1-column 160x44 native rects rather than visual rects).
class VirtualBoundsVector {
   public:
    VirtualBoundsVector(void const* vector, DragState const& drag) {
        if (vector) {
            auto* elements =
                static_cast<winrt::Windows::Foundation::Rect const* const*>(
                    vector);
            if (elements[0] && elements[1] && elements[1] >= elements[0]) {
                m_bounds.assign(elements[0], elements[1]);
                auto const& table = drag.byRepeaterIndex;

                if (drag.isGridItem) {
                    float lastY = drag.topOffset;
                    for (size_t i = 0; i < m_bounds.size(); i++) {
                        auto& b = m_bounds[i];
                        DragItemInfo info =
                            i < table.size() ? table[i] : DragItemInfo{};
                        b.X = 0.0f;
                        b.Width = drag.layoutWidth;
                        if (info.isGrid) {
                            b.Y = std::max(
                                lastY,
                                drag.topOffset +
                                    info.gridSlot * drag.gridRowHeight);
                            b.Height = drag.gridRowHeight;
                            lastY = b.Y + b.Height;
                        } else {
                            b.Y = lastY;
                            b.Height = 0.0f;
                        }
                    }
                } else {
                    float curWindowY = drag.gridBottomY;
                    for (size_t i = 0; i < m_bounds.size(); i++) {
                        auto& b = m_bounds[i];
                        DragItemInfo info =
                            i < table.size() ? table[i] : DragItemInfo{};
                        b.X = 0.0f;
                        b.Width = drag.layoutWidth;
                        if (info.isWindow) {
                            b.Y = std::max(curWindowY, info.visualY);
                            b.Height =
                                info.visualH > 0.0f ? info.visualH : 44.0f;
                            curWindowY = b.Y + b.Height;
                        } else {
                            b.Y = curWindowY;
                            b.Height = 0.0f;
                        }
                    }
                }
            }
        }
        m_vector[0] = m_bounds.data();
        m_vector[1] = m_vector[2] = m_bounds.data() + m_bounds.size();
    }

    VirtualBoundsVector(const VirtualBoundsVector&) = delete;
    VirtualBoundsVector& operator=(const VirtualBoundsVector&) = delete;

    void* get() { return m_vector; }
    size_t size() const { return m_bounds.size(); }
    winrt::Windows::Foundation::Rect const& at(size_t i) const {
        return m_bounds[i];
    }

   private:
    std::vector<winrt::Windows::Foundation::Rect> m_bounds;
    winrt::Windows::Foundation::Rect* m_vector[3]{};
};

using TaskListDragOperation_GetDropPlaceholder_t =
    void*(WINAPI*)(void* pThis,
                   void* result,
                   void* itemBounds,
                   UINT64 itemRange,
                   winrt::Windows::Foundation::Rect dragBounds,
                   int rearrangeDirection,
                   void* groupBoundsCalculator,
                   bool param7);
TaskListDragOperation_GetDropPlaceholder_t
    TaskListDragOperation_GetDropPlaceholder_Original = nullptr;

void* WINAPI TaskListDragOperation_GetDropPlaceholder_Hook(
    void* pThis,
    void* result,
    void* itemBounds,
    UINT64 itemRange,
    winrt::Windows::Foundation::Rect dragBounds,
    int rearrangeDirection,
    void* groupBoundsCalculator,
    bool param7) {
    if (!g_inDropPlaceholderCalculation || !g_dragState.active) {
        return TaskListDragOperation_GetDropPlaceholder_Original(
            pThis, result, itemBounds, itemRange, dragBounds,
            rearrangeDirection, groupBoundsCalculator, param7);
    }

    float targetY = dragBounds.Y;
    if (g_dragState.isGridItem) {
        if (!g_dragState.hasStartBoundsVirtualY) {
            g_dragState.hasStartBoundsVirtualY = true;
            g_dragState.startBoundsVirtualY = MapArrangedRectToVirtualY(
                dragBounds, g_dragState.topOffset, g_dragState.leftPadding,
                g_dragState.rightPadding, g_dragState.gridRowHeight,
                g_dragState.gridBottomY, g_dragState.layoutWidth,
                g_dragState.cols, g_dragState.gridItemCount);
        }

        int minSlot = g_dragState.hasStartButton ? 1 : 0;
        float minGridVirtualY =
            g_dragState.topOffset + minSlot * g_dragState.gridRowHeight;
        float maxGridVirtualY =
            g_dragState.topOffset +
            std::max(minSlot, g_dragState.gridItemCount - 1) *
                g_dragState.gridRowHeight;
        targetY = g_dragState.hasPointerPos
                      ? std::clamp(g_dragState.currentPointerVirtualY,
                                   minGridVirtualY, maxGridVirtualY)
                      : g_dragState.startBoundsVirtualY;
        dragBounds.X = 0.0f;
        dragBounds.Width = g_dragState.layoutWidth;
        dragBounds.Y = targetY;
        dragBounds.Height = g_dragState.gridRowHeight;
    } else {
        float maxWinTop = std::max(
            g_dragState.gridBottomY,
            g_dragState.maxWindowBottomY -
                (dragBounds.Height > 0.0f ? dragBounds.Height : 44.0f));
        targetY = std::clamp(dragBounds.Y, g_dragState.gridBottomY, maxWinTop);
        dragBounds.X = 0.0f;
        dragBounds.Width = g_dragState.layoutWidth;
        dragBounds.Y = targetY;

        if (!g_dragState.hasLastWindowDragY) {
            g_dragState.hasLastWindowDragY = true;
            g_dragState.lastWindowDragY = targetY;
            g_dragState.lastWindowDirection = rearrangeDirection;
        } else if (targetY > g_dragState.lastWindowDragY + 0.5f) {
            g_dragState.lastWindowDragY = targetY;
            g_dragState.lastWindowDirection = 1;
            rearrangeDirection = 1;
        } else if (targetY < g_dragState.lastWindowDragY - 0.5f) {
            g_dragState.lastWindowDragY = targetY;
            g_dragState.lastWindowDirection = 0;
            rearrangeDirection = 0;
        } else {
            rearrangeDirection = g_dragState.lastWindowDirection;
        }
    }

    VirtualBoundsVector virtualItemBounds(itemBounds, g_dragState);

    // For 3-column grid drags, derive rearrangeDirection from the dragged
    // icon's true starting virtual Y (startBoundsVirtualY) so backward/leftward/
    // upward swaps never force forward direction (itemRange.first is always 0).
    // For 1-column running window drags, leave Windows' native value untouched.
    if (g_dragState.isGridItem && g_dragState.hasStartBoundsVirtualY) {
        if (targetY > g_dragState.startBoundsVirtualY + 0.5f) {
            rearrangeDirection = 1;
        } else if (targetY < g_dragState.startBoundsVirtualY - 0.5f) {
            rearrangeDirection = 0;
        } else {
            rearrangeDirection = 0;
        }
    }

    ScopedFlag scopedFlag(&g_placingDropPosition);

    struct ActiveBoundsGuard {
        void const* prev;
        explicit ActiveBoundsGuard(void const* next)
            : prev(g_activeVirtualBoundsVector) {
            g_activeVirtualBoundsVector = next;
        }
        ~ActiveBoundsGuard() { g_activeVirtualBoundsVector = prev; }
    } guard(virtualItemBounds.get());

    void* ret = TaskListDragOperation_GetDropPlaceholder_Original(
        pThis, result, virtualItemBounds.get(), itemRange, dragBounds,
        rearrangeDirection, groupBoundsCalculator, param7);

    if (!g_dragState.isGridItem && g_dragState.draggedStackIdx >= 0 &&
        !g_dragState.windowSlots.empty()) {
        int winCount = static_cast<int>(g_dragState.windowSlots.size());
        int d = std::clamp(g_dragState.draggedStackIdx, 0, winCount - 1);
        int computedTarget = d;
        if (rearrangeDirection == 0) {
            float top = dragBounds.Y;
            computedTarget = winCount - 1;
            for (int i = 0; i < winCount; i++) {
                if (i == d) {
                    continue;
                }
                float mid = g_dragState.windowSlots[i].y +
                            g_dragState.windowSlots[i].h * 0.5f;
                if (mid > top) {
                    computedTarget = (i > d) ? (i - 1) : i;
                    break;
                }
            }
        } else if (rearrangeDirection == 1) {
            float bottom = dragBounds.Y + dragBounds.Height;
            computedTarget = 0;
            for (int i = winCount - 1; i >= 0; i--) {
                if (i == d) {
                    continue;
                }
                float mid = g_dragState.windowSlots[i].y +
                            g_dragState.windowSlots[i].h * 0.5f;
                if (bottom > mid) {
                    computedTarget = ((i + 1) > d) ? i : (i + 1);
                    break;
                }
            }
        }
        // Cross-check directly against DropPlaceholder::targetGroupIndex (result+16)
        // vs TaskListDragOperation::m_draggedGroupIndex (pThis+8): if Windows
        // itself decided no-swap, force the preview to no-swap too.
        if (pThis && result) {
            uint32_t draggedGroupIdx = static_cast<uint32_t const*>(pThis)[2];
            uint32_t dropGroupIdx = static_cast<uint32_t const*>(result)[4];
            if (dropGroupIdx == draggedGroupIdx) {
                computedTarget = d;
            }
        }
        g_dragState.confirmedWindowTargetIdx =
            std::clamp(computedTarget, 0, winCount - 1);
    }

    return ret;
}

using GetOuterBounds_t = winrt::Windows::Foundation::Rect*(
    WINAPI*)(winrt::Windows::Foundation::Rect* result,
             void const* bounds,
             UINT64 range);
GetOuterBounds_t GetOuterBounds_Original = nullptr;

winrt::Windows::Foundation::Rect* WINAPI
GetOuterBounds_Hook(winrt::Windows::Foundation::Rect* result,
                    void const* bounds,
                    UINT64 range) {
    // For 1-column running window drags, virtualize GetOuterBounds across the
    // entire OnDragStartedGesture + UpdateDrag scope (so m_dragStartRect,
    // GetDropPlaceholder, and UpdateDragAnimation all see visual Y coordinates
    // instead of TaskbarCollapsibleLayout's un-shortened native Y coordinates).
    bool shouldVirtualize =
        g_dragState.active &&
        (g_dragState.isGridItem ? g_placingDropPosition
                                : g_inDropPlaceholderCalculation);
    if (!shouldVirtualize || bounds == g_activeVirtualBoundsVector) {
        return GetOuterBounds_Original(result, bounds, range);
    }

    VirtualBoundsVector virtualBounds(bounds, g_dragState);
    return GetOuterBounds_Original(result, virtualBounds.get(), range);
}

// ============================================================================
// SystemTray.dll hooks (compact >= 5 tray icons per row on vertical taskbar)
// ============================================================================

bool IsVerticalSystemTray(FrameworkElement const& systemTrayFrameGrid) {
    return IsCurrentVisualState(systemTrayFrameGrid, L"OrientationStates",
                                L"VerticalOrientation");
}

void ApplyNotifyIconViewStyleVertical(
    FrameworkElement const& notifyIconViewElement) {
    bool compact = !g_unloading && g_settings.customizeTrayIcons.load();
    int rowHeight = compact ? g_settings.trayRowHeight.load() : 40;

    notifyIconViewElement.MinHeight(rowHeight);
    if (compact) {
        notifyIconViewElement.MinWidth(0);
    } else {
        notifyIconViewElement.as<DependencyObject>().ClearValue(
            FrameworkElement::MinWidthProperty());
    }

    FrameworkElement child = notifyIconViewElement;
    if ((child = FindChildByName(child, L"ContainerGrid")) &&
        (child = FindChildByName(child, L"ContentPresenter")) &&
        (child = FindChildByName(child, L"ContentGrid"))) {
        EnumChildElements(child, [compact](FrameworkElement const& iconChild) {
            auto className = winrt::get_class_name(iconChild);
            if (className == L"SystemTray.TextIconContent" ||
                className == L"SystemTray.ImageIconContent") {
                if (auto containerGrid =
                        FindChildByName(iconChild, L"ContainerGrid")
                            .try_as<Controls::Grid>()) {
                    if (compact) {
                        containerGrid.Padding(Thickness{});
                    } else {
                        containerGrid.ClearValue(
                            Controls::Grid::PaddingProperty());
                    }
                }
            }
            return false;
        });
    }
}

void ApplyNotifyIconsWrapGridStyle(Controls::WrapGrid const& wrapGrid) {
    int itemHeight = (!g_unloading && g_settings.customizeTrayIcons.load())
                         ? g_settings.trayRowHeight.load()
                         : 44;
    wrapGrid.ItemHeight(itemHeight);
}

void ApplyNotifyIconsWrapGridStyleOfIcon(
    FrameworkElement const& notifyIconViewElement) {
    auto contentPresenter =
        Media::VisualTreeHelper::GetParent(notifyIconViewElement)
            .try_as<FrameworkElement>();
    if (!contentPresenter) {
        return;
    }

    if (auto wrapGrid = Media::VisualTreeHelper::GetParent(contentPresenter)
                            .try_as<Controls::WrapGrid>()) {
        ApplyNotifyIconsWrapGridStyle(wrapGrid);
    }
}

bool ApplyNotifyIconsWrapGridColumns(
    Controls::ItemsControl const& notificationAreaIcons) {
    auto wrapGrid =
        notificationAreaIcons.ItemsPanelRoot().try_as<Controls::WrapGrid>();
    auto systemTrayFrame = FindParentByClassName(notificationAreaIcons,
                                                 L"SystemTray.SystemTrayFrame");
    if (!wrapGrid || !systemTrayFrame) {
        return false;
    }

    double frameWidth = systemTrayFrame.Width();
    if (!(frameWidth > 0)) {
        frameWidth = systemTrayFrame.ActualWidth();
    }
    if (!(frameWidth > 0)) {
        return false;
    }

    bool compact = !g_unloading && g_settings.customizeTrayIcons.load();
    int maxColumns =
        compact ? std::clamp(g_settings.trayIconsPerRow.load(), 1,
                             std::max(1, static_cast<int>(frameWidth / 20.0)))
                : std::max(1, static_cast<int>(frameWidth / 48.0));

    int itemCount = static_cast<int>(notificationAreaIcons.Items().Size());
    int columns = std::clamp(itemCount, 1, maxColumns);

    double scale = 1.0;
    if (auto xamlRoot = wrapGrid.XamlRoot()) {
        scale = xamlRoot.RasterizationScale();
    }
    if (!(scale > 0)) {
        scale = 1.0;
    }

    double itemWidth =
        std::max(1.0, std::floor(frameWidth / columns * scale) / scale);

    wrapGrid.MaximumRowsOrColumns(columns);
    wrapGrid.ItemWidth(itemWidth);
    ApplyNotifyIconsWrapGridStyle(wrapGrid);

    return true;
}

bool ApplyNotifyIconsWrapGridEdgePadding(
    Controls::ItemsControl const& itemsControl,
    unsigned int itemCount) {
    auto wrapGrid = itemsControl.ItemsPanelRoot().try_as<Controls::WrapGrid>();
    auto systemTrayFrame =
        FindParentByClassName(itemsControl, L"SystemTray.SystemTrayFrame");
    if (!wrapGrid || !systemTrayFrame) {
        return false;
    }

    double frameWidth = systemTrayFrame.Width();
    if (!(frameWidth > 0)) {
        frameWidth = systemTrayFrame.ActualWidth();
    }
    double itemWidth = wrapGrid.ItemWidth();
    int maximumColumns = wrapGrid.MaximumRowsOrColumns();
    if (!(frameWidth > 0) || !(itemWidth > 0) || maximumColumns < 1) {
        return false;
    }

    constexpr double kInset = 4.0;
    unsigned int columns = static_cast<unsigned int>(maximumColumns);
    unsigned int rows = (itemCount + columns - 1) / columns;
    double leftover = std::max(frameWidth - itemWidth * columns, 0.0);

    for (unsigned int i = 0; i < itemCount; i++) {
        auto container = itemsControl.ContainerFromIndex(static_cast<int>(i));
        if (!container) {
            continue;
        }

        auto control = FindDescendant<Controls::Control>(container);
        if (!control) {
            continue;
        }

        unsigned int row = i / columns;
        unsigned int column = i % columns;
        unsigned int rowItemCount =
            row == rows - 1 ? itemCount - row * columns : columns;

        Thickness padding{};
        if (column == 0) {
            padding.Left = kInset;
        }
        if (column == rowItemCount - 1) {
            double rowLeftover = rowItemCount == columns ? leftover : 0.0;
            padding.Right = std::max(kInset - rowLeftover, 0.0);
        }

        control.Padding(padding);

        auto contentGrid = FindDescendantByName(control, L"ContentGrid");
        if (!contentGrid) {
            continue;
        }

        if (FindDescendantByName(control, L"BackgroundBorder")) {
            contentGrid.Margin(padding);
        } else {
            contentGrid.as<DependencyObject>().ClearValue(
                FrameworkElement::MarginProperty());
        }
    }

    return true;
}

bool ApplyNotifyIconsCompactLayoutPanel(
    FrameworkElement const& systemTrayFrameGrid,
    Controls::ItemsControl const& notificationAreaIcons) {
    if (!IsCurrentVisualState(systemTrayFrameGrid, L"LayoutStates",
                              L"VerticalCompactLayout")) {
        return false;
    }

    auto resources = Application::Current().Resources();
    auto compactPanel =
        resources
            .TryLookup(winrt::box_value(L"VerticalNotificationAreaIconsPanel"))
            .try_as<Controls::ItemsPanelTemplate>();
    auto detailedPanel =
        resources
            .TryLookup(winrt::box_value(L"DetailedNotificationAreaIconsPanel"))
            .try_as<Controls::ItemsPanelTemplate>();
    if (!compactPanel || !detailedPanel) {
        return false;
    }

    bool useGrid = !g_unloading && g_settings.customizeTrayIcons.load() &&
                   g_settings.trayIconsPerRow.load() > 1;
    bool hasDetailedPanel = notificationAreaIcons.ItemsPanel() == detailedPanel;
    if (useGrid == hasDetailedPanel) {
        return false;
    }

    notificationAreaIcons.ItemsPanel(useGrid ? detailedPanel : compactPanel);
    return true;
}

bool ApplyTrayStyle(XamlRoot const& xamlRoot) {
    auto xamlRootContent = xamlRoot.Content().try_as<FrameworkElement>();
    auto systemTrayFrame =
        xamlRootContent ? FindSystemTrayFrame(xamlRootContent) : nullptr;
    auto systemTrayFrameGrid =
        systemTrayFrame
            ? FindChildByName(systemTrayFrame, L"SystemTrayFrameGrid")
            : nullptr;
    if (!systemTrayFrameGrid || !IsVerticalSystemTray(systemTrayFrameGrid)) {
        return false;
    }

    auto notificationAreaIcons =
        FindChildByName(systemTrayFrameGrid, L"NotificationAreaIcons")
            .try_as<Controls::ItemsControl>();
    if (!notificationAreaIcons) {
        return false;
    }

    if (ApplyNotifyIconsCompactLayoutPanel(systemTrayFrameGrid,
                                           notificationAreaIcons)) {
        notificationAreaIcons.UpdateLayout();
    }

    FrameworkElement itemsPanel = notificationAreaIcons.ItemsPanelRoot();
    if (!itemsPanel) {
        FrameworkElement child = notificationAreaIcons;
        if ((child = FindChildByClassName(
                 child, L"Windows.UI.Xaml.Controls.ItemsPresenter")) &&
            (child = EnumChildElements(child, [](FrameworkElement const& c) {
                 return !!c.try_as<Controls::Panel>();
             }))) {
            itemsPanel = child;
        }
    }

    if (!itemsPanel) {
        return false;
    }

    EnumChildElements(itemsPanel, [](FrameworkElement const& child) {
        if (winrt::get_class_name(child) !=
            L"Windows.UI.Xaml.Controls.ContentPresenter") {
            return false;
        }

        if (auto notifyIconView = FindChildByName(child, L"NotifyItemIcon")) {
            ApplyNotifyIconViewStyleVertical(notifyIconView);
        }
        return false;
    });

    if (auto wrapGrid = itemsPanel.try_as<Controls::WrapGrid>()) {
        ApplyNotifyIconsWrapGridStyle(wrapGrid);
        if (ApplyNotifyIconsWrapGridColumns(notificationAreaIcons)) {
            ApplyNotifyIconsWrapGridEdgePadding(
                notificationAreaIcons, notificationAreaIcons.Items().Size());
        }
    }

    return true;
}

using IconView_IconView_t = void*(WINAPI*)(void* pThis);
IconView_IconView_t IconView_IconView_Original = nullptr;

void* WINAPI IconView_IconView_Hook(void* pThis) {
    void* ret = IconView_IconView_Original(pThis);

    if (g_unloading || !g_settings.customizeTrayIcons.load()) {
        return ret;
    }

    try {
        FrameworkElement iconView = nullptr;
        static_cast<IUnknown**>(pThis)[1]->QueryInterface(
            winrt::guid_of<FrameworkElement>(), winrt::put_abi(iconView));
        if (!iconView) {
            return ret;
        }

        g_trayAutoRevokerList->emplace_back();
        auto it = g_trayAutoRevokerList->end();
        --it;

        *it = iconView.Loaded(
            winrt::auto_revoke_t{},
            [it](winrt::Windows::Foundation::IInspectable const& sender,
                 RoutedEventArgs const&) {
                g_trayAutoRevokerList->erase(it);

                if (g_unloading || !g_settings.customizeTrayIcons.load()) {
                    return;
                }

                try {
                    auto view = sender.try_as<FrameworkElement>();
                    if (!view ||
                        winrt::get_class_name(view) !=
                            L"SystemTray.NotifyIconView" ||
                        IsChildOfElementByClassName(
                            view, L"SystemTray.NotificationAreaOverflow")) {
                        return;
                    }

                    auto systemTrayFrameGrid =
                        FindParentByName(view, L"SystemTrayFrameGrid");
                    if (!systemTrayFrameGrid ||
                        !IsVerticalSystemTray(systemTrayFrameGrid)) {
                        return;
                    }

                    ApplyNotifyIconViewStyleVertical(view);
                    ApplyNotifyIconsWrapGridStyleOfIcon(view);
                } catch (...) {
                }
            });
    } catch (...) {
    }

    return ret;
}

constexpr int kSystemTrayLayoutModeVerticalCompact = 1;

using NotifyIconView_ApplyLayoutMode_t = void(WINAPI*)(void* pThis,
                                                       int layoutMode);
NotifyIconView_ApplyLayoutMode_t NotifyIconView_ApplyLayoutMode_Original =
    nullptr;

void WINAPI NotifyIconView_ApplyLayoutMode_Hook(void* pThis, int layoutMode) {
    NotifyIconView_ApplyLayoutMode_Original(pThis, layoutMode);

    if (g_unloading || !g_settings.customizeTrayIcons.load() ||
        layoutMode != kSystemTrayLayoutModeVerticalCompact) {
        return;
    }

    try {
        FrameworkElement notifyIconView = nullptr;
        static_cast<IUnknown**>(pThis)[1]->QueryInterface(
            winrt::guid_of<FrameworkElement>(), winrt::put_abi(notifyIconView));
        if (!notifyIconView ||
            IsChildOfElementByClassName(
                notifyIconView, L"SystemTray.NotificationAreaOverflow")) {
            return;
        }

        ApplyNotifyIconViewStyleVertical(notifyIconView);

        if (g_settings.trayIconsPerRow.load() <= 1) {
            return;
        }

        auto notificationAreaIcons =
            FindParentByName(notifyIconView, L"NotificationAreaIcons")
                .try_as<Controls::ItemsControl>();
        if (!notificationAreaIcons ||
            notificationAreaIcons.ItemsPanelRoot()
                .try_as<Controls::WrapGrid>()) {
            return;
        }

        notificationAreaIcons.Dispatcher().TryRunAsync(
            winrt::Windows::UI::Core::CoreDispatcherPriority::Normal,
            [iconsWeak = winrt::make_weak(notificationAreaIcons)]() {
                auto icons = iconsWeak.get();
                if (!icons || g_unloading ||
                    !g_settings.customizeTrayIcons.load()) {
                    return;
                }

                try {
                    if (auto xamlRoot = icons.XamlRoot()) {
                        ApplyTrayStyle(xamlRoot);
                    }
                } catch (...) {
                }
            });
    } catch (...) {
    }
}

using SystemTrayFrame_UpdateNotificationAreaIconsLayout_t =
    void(WINAPI*)(void* pThis);
SystemTrayFrame_UpdateNotificationAreaIconsLayout_t
    SystemTrayFrame_UpdateNotificationAreaIconsLayout_Original = nullptr;

void WINAPI
SystemTrayFrame_UpdateNotificationAreaIconsLayout_Hook(void* pThis) {
    Controls::ItemsControl notificationAreaIcons = nullptr;

    if (!g_unloading && g_settings.customizeTrayIcons.load()) {
        try {
            FrameworkElement systemTrayFrame = nullptr;
            static_cast<IUnknown**>(pThis)[1]->QueryInterface(
                winrt::guid_of<FrameworkElement>(),
                winrt::put_abi(systemTrayFrame));
            auto systemTrayFrameGrid =
                systemTrayFrame
                    ? FindChildByName(systemTrayFrame, L"SystemTrayFrameGrid")
                    : nullptr;
            if (systemTrayFrameGrid &&
                IsVerticalSystemTray(systemTrayFrameGrid)) {
                notificationAreaIcons =
                    FindChildByName(systemTrayFrameGrid,
                                    L"NotificationAreaIcons")
                        .try_as<Controls::ItemsControl>();
                if (notificationAreaIcons) {
                    ApplyNotifyIconsCompactLayoutPanel(systemTrayFrameGrid,
                                                       notificationAreaIcons);
                }
            }
        } catch (...) {
        }
    }

    SystemTrayFrame_UpdateNotificationAreaIconsLayout_Original(pThis);

    if (g_unloading || !g_settings.customizeTrayIcons.load() ||
        !notificationAreaIcons) {
        return;
    }

    try {
        ApplyNotifyIconsWrapGridColumns(notificationAreaIcons);
    } catch (...) {
    }
}

using SystemTrayFrame_ApplyPositionAwareHorizontalPadding_t =
    void(WINAPI*)(void* itemsControl, unsigned int itemCount);
SystemTrayFrame_ApplyPositionAwareHorizontalPadding_t
    SystemTrayFrame_ApplyPositionAwareHorizontalPadding_Original = nullptr;

void WINAPI SystemTrayFrame_ApplyPositionAwareHorizontalPadding_Hook(
    void* itemsControl,
    unsigned int itemCount) {
    if (!g_unloading && g_settings.customizeTrayIcons.load()) {
        try {
            Controls::ItemsControl itemsControlObject = nullptr;
            winrt::copy_from_abi(itemsControlObject,
                                 *static_cast<void**>(itemsControl));
            if (itemsControlObject &&
                itemsControlObject.Name() == L"NotificationAreaIcons" &&
                ApplyNotifyIconsWrapGridEdgePadding(itemsControlObject,
                                                    itemCount)) {
                return;
            }
        } catch (...) {
        }
    }

    SystemTrayFrame_ApplyPositionAwareHorizontalPadding_Original(itemsControl,
                                                                 itemCount);
}

using SystemTrayFrame_ResetIconViewLocalPadding_t =
    void(WINAPI*)(void* itemsControl);
SystemTrayFrame_ResetIconViewLocalPadding_t
    SystemTrayFrame_ResetIconViewLocalPadding_Original = nullptr;

void WINAPI SystemTrayFrame_ResetIconViewLocalPadding_Hook(void* itemsControl) {
    if (!g_unloading && g_settings.customizeTrayIcons.load() &&
        g_settings.trayIconsPerRow.load() > 1) {
        try {
            Controls::ItemsControl itemsControlObject = nullptr;
            winrt::copy_from_abi(itemsControlObject,
                                 *static_cast<void**>(itemsControl));
            if (itemsControlObject &&
                itemsControlObject.Name() == L"NotificationAreaIcons" &&
                ApplyNotifyIconsWrapGridEdgePadding(
                    itemsControlObject, itemsControlObject.Items().Size())) {
                return;
            }
        } catch (...) {
        }
    }

    SystemTrayFrame_ResetIconViewLocalPadding_Original(itemsControl);
}

// ============================================================================
// taskbar.dll hooks (XamlRoot lookup & jump-list positioning)
// ============================================================================

void* CTaskBand_ITaskListWndSite_vftable = nullptr;
void* CSecondaryTaskBand_ITaskListWndSite_vftable = nullptr;

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;

using CSecondaryTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis,
                                                           void** result);
CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original =
    nullptr;

void* TaskbarHost_FrameHeight_Original = nullptr;

using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original = nullptr;

XamlRoot XamlRootFromTaskbarHostSharedPtr(void* taskbarHostSharedPtr[2]) {
    if (!taskbarHostSharedPtr[0] && !taskbarHostSharedPtr[1]) {
        return nullptr;
    }

    size_t taskbarElementIUnknownOffset = 0x10;
    {
        // 48:83EC 28 | sub rsp,28
        // 48:83C1 xx | add rcx,xx
        const BYTE* b = static_cast<const BYTE*>(TaskbarHost_FrameHeight_Original);
        if (b && b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
            b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
            taskbarElementIUnknownOffset = b[7];
        }
    }

    auto* taskbarElementIUnknown = *reinterpret_cast<IUnknown**>(
        static_cast<BYTE*>(taskbarHostSharedPtr[0]) +
        taskbarElementIUnknownOffset);

    FrameworkElement taskbarElement = nullptr;
    if (taskbarElementIUnknown) {
        taskbarElementIUnknown->QueryInterface(
            winrt::guid_of<FrameworkElement>(), winrt::put_abi(taskbarElement));
    }

    auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;

    std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
    return result;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    HWND hTaskSwWnd =
        reinterpret_cast<HWND>(GetProp(hTaskbarWnd, L"TaskbandHWND"));
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtr(hTaskSwWnd, 0));
    if (!taskBand) {
        return nullptr;
    }

    void* site = taskBand;
    for (int i = 0;
         *static_cast<void**>(site) != CTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }
        site = static_cast<void**>(site) + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(site, taskbarHostSharedPtr);
    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

XamlRoot GetSecondaryTaskbarXamlRoot(HWND hSecondaryTaskbarWnd) {
    if (!CSecondaryTaskBand_ITaskListWndSite_vftable ||
        !CSecondaryTaskBand_GetTaskbarHost_Original) {
        return nullptr;
    }

    HWND hTaskSwWnd =
        FindWindowEx(hSecondaryTaskbarWnd, nullptr, L"WorkerW", nullptr);
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtr(hTaskSwWnd, 0));
    if (!taskBand) {
        return nullptr;
    }

    void* site = taskBand;
    for (int i = 0; *static_cast<void**>(site) !=
                    CSecondaryTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }
        site = static_cast<void**>(site) + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CSecondaryTaskBand_GetTaskbarHost_Original(site, taskbarHostSharedPtr);
    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

XamlRoot GetTaskbarXamlRootOfWindow(HWND hWnd) {
    HWND hTaskbarWnd = GetAncestor(hWnd, GA_ROOT);
    WCHAR className[32]{};
    if (!hTaskbarWnd ||
        !GetClassName(hTaskbarWnd, className, ARRAYSIZE(className))) {
        return nullptr;
    }

    if (_wcsicmp(className, L"Shell_TrayWnd") == 0) {
        return GetTaskbarXamlRoot(hTaskbarWnd);
    }
    if (_wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0) {
        return GetSecondaryTaskbarXamlRoot(hTaskbarWnd);
    }
    return nullptr;
}

using CTaskListWnd_ComputeJumpViewPosition_t =
    HRESULT(WINAPI*)(void* pThis,
                     void* taskBtnGroup,
                     int param2,
                     winrt::Windows::Foundation::Point* point,
                     HorizontalAlignment* horizontalAlignment,
                     VerticalAlignment* verticalAlignment);
CTaskListWnd_ComputeJumpViewPosition_t
    CTaskListWnd_ComputeJumpViewPosition_Original = nullptr;

HRESULT WINAPI CTaskListWnd_ComputeJumpViewPosition_Hook(
    void* pThis,
    void* taskBtnGroup,
    int param2,
    winrt::Windows::Foundation::Point* point,
    HorizontalAlignment* horizontalAlignment,
    VerticalAlignment* verticalAlignment) {
    ScopedFlag scopedFlag(&g_inCTaskListWnd_ComputeJumpViewPosition);
    return CTaskListWnd_ComputeJumpViewPosition_Original(
        pThis, taskBtnGroup, param2, point, horizontalAlignment,
        verticalAlignment);
}

using ToRawPixelsInDesktopCoordinates_t = RECT(
    WINAPI*)(winrt::Windows::Foundation::Rect const& rect, UINT dpi, HWND hWnd);
ToRawPixelsInDesktopCoordinates_t ToRawPixelsInDesktopCoordinates_Original =
    nullptr;

RECT WINAPI ToRawPixelsInDesktopCoordinates_Hook(
    winrt::Windows::Foundation::Rect const& rect,
    UINT dpi,
    HWND hWnd) {
    winrt::Windows::Foundation::Rect newRect = rect;

    if (!g_unloading && g_inCTaskListWnd_ComputeJumpViewPosition &&
        g_hasJumpListButtonBounds) {
        try {
            auto xamlRoot = GetTaskbarXamlRootOfWindow(hWnd);
            if (xamlRoot && GetTaskbarState(xamlRoot)->vertical) {
                newRect.Y = g_jumpListButtonBounds.Y;
                newRect.Height = g_jumpListButtonBounds.Height;
            }
        } catch (...) {
        }
    }

    return ToRawPixelsInDesktopCoordinates_Original(newRect, dpi, hWnd);
}

// ============================================================================
// Thread marshaling, settings & lifecycle
// ============================================================================

using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam) {
    static const UINT runFromWindowThreadMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct PARAM {
        RunFromWindowThreadProc_t proc;
        void* procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == runFromWindowThreadMsg) {
                    auto* param = reinterpret_cast<PARAM*>(cwp->lParam);
                    param->proc(param->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    PARAM param{proc, procParam};
    SendMessage(hWnd, runFromWindowThreadMsg, 0,
                reinterpret_cast<LPARAM>(&param));
    UnhookWindowsHookEx(hook);
    return true;
}

void LoadSettings() {
    g_settings.launcherColumns =
        std::clamp(Wh_GetIntSetting(L"launcherColumns"), 1, 8);

    int rowHeight = Wh_GetIntSetting(L"launcherRowHeight");
    g_settings.launcherRowHeight =
        rowHeight > 0 ? std::clamp(rowHeight, 24, 80) : 0;

    g_settings.gridTopGap =
        std::clamp(Wh_GetIntSetting(L"gridTopGap"), 0, 32);
    g_settings.gridBottomGap =
        std::clamp(Wh_GetIntSetting(L"gridBottomGap"), 0, 32);
    g_settings.gridLeftGap =
        std::clamp(Wh_GetIntSetting(L"gridLeftGap"), 0, 32);
    g_settings.gridRightGap =
        std::clamp(Wh_GetIntSetting(L"gridRightGap"), 0, 32);

    g_settings.includeSystemButtonsInGrid =
        Wh_GetIntSetting(L"includeSystemButtonsInGrid") != 0;
    g_settings.hideWindowIndicators =
        Wh_GetIntSetting(L"hideWindowIndicators") != 0;

    g_settings.customizeTrayIcons =
        Wh_GetIntSetting(L"customizeTrayIcons") != 0;
    g_settings.trayIconsPerRow =
        std::clamp(Wh_GetIntSetting(L"trayIconsPerRow"), 1, 10);
    g_settings.trayRowHeight =
        std::clamp(Wh_GetIntSetting(L"trayRowHeight"), 16, 64);
}

void TouchExplorerAdvancedSetting() {
    constexpr WCHAR kTempValueName[] = L"_temp_windhawk_" WH_MOD_ID;
    HKEY hSubKey = nullptr;
    if (RegOpenKeyEx(
            HKEY_CURRENT_USER,
            LR"(SOFTWARE\Microsoft\Windows\CurrentVersion\Explorer\Advanced)",
            0, KEY_WRITE, &hSubKey) == ERROR_SUCCESS) {
        RegSetValueEx(hSubKey, kTempValueName, 0, REG_SZ,
                      reinterpret_cast<const BYTE*>(L""), sizeof(WCHAR));
        RegDeleteValue(hSubKey, kTempValueName);
        RegCloseKey(hSubKey);
    }
}

void ApplySettings() {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        return;
    }

    struct ApplyParam {
        winrt::Windows::UI::Core::CoreDispatcher dispatcher{nullptr};
    } param;

    RunFromWindowThread(
        hTaskbarWnd,
        [](void* pParam) {
            auto& out = *static_cast<ApplyParam*>(pParam);
            g_trayAutoRevokerList->clear();

            EnumThreadWindows(
                GetCurrentThreadId(),
                [](HWND hWnd, LPARAM lParam) -> BOOL {
                    auto& outParam = *reinterpret_cast<ApplyParam*>(lParam);
                    WCHAR szClassName[32]{};
                    if (!GetClassName(hWnd, szClassName,
                                      ARRAYSIZE(szClassName))) {
                        return TRUE;
                    }

                    try {
                        XamlRoot xamlRoot = nullptr;
                        if (_wcsicmp(szClassName, L"Shell_TrayWnd") == 0) {
                            xamlRoot = GetTaskbarXamlRoot(hWnd);
                        } else if (_wcsicmp(szClassName,
                                           L"Shell_SecondaryTrayWnd") == 0) {
                            xamlRoot = GetSecondaryTaskbarXamlRoot(hWnd);
                        } else {
                            return TRUE;
                        }

                        if (!xamlRoot) {
                            return TRUE;
                        }

                        if (g_unloading && !outParam.dispatcher) {
                            if (auto content = xamlRoot.Content()) {
                                outParam.dispatcher = content.Dispatcher();
                            }
                        }

                        auto xamlRootContent =
                            xamlRoot.Content().try_as<FrameworkElement>();
                        if (!xamlRootContent) {
                            return TRUE;
                        }

                        if (g_unloading) {
                            ResetRepeaterMargin(xamlRootContent);
                        }

                        if (auto repeater =
                                FindTaskbarFrameRepeater(xamlRootContent)) {
                            if (!g_unloading) {
                                if (auto tf = FindTaskbarFrame(xamlRootContent);
                                    tf && QueryTaskbarDocking(tf, nullptr)) {
                                    int n = Media::VisualTreeHelper::
                                        GetChildrenCount(repeater);
                                    for (int i = 0; i < n; i++) {
                                        auto c = Media::VisualTreeHelper::
                                                     GetChild(repeater, i)
                                                         .try_as<
                                                             FrameworkElement>();
                                        if (c && IsStartButton(c)) {
                                            NormalizeCompactExperienceButtonBox(
                                                c, /*fromPaddingHook=*/false);
                                        }
                                    }
                                }
                            }
                            repeater.InvalidateMeasure();
                            repeater.InvalidateArrange();
                        }

                        ApplyTrayStyle(xamlRoot);
                    } catch (...) {
                        HRESULT hr = winrt::to_hresult();
                        Wh_Log(L"ApplySettings error %08X",
                               static_cast<unsigned>(hr));
                    }

                    return TRUE;
                },
                reinterpret_cast<LPARAM>(&out));

            if (g_unloading) {
                RestoreAllModifiedPanels();
                RestoreAllButtonIndicators();
                g_arrangedItems.clear();
                g_lastRunningStates.clear();
                g_taskbarStates.clear();
            } else {
                if (!g_settings.hideWindowIndicators.load()) {
                    RestoreAllButtonIndicators();
                } else {
                    g_buttonIndicators.clear();
                }
                PruneWeakCaches();
                for (auto& [_, state] : g_taskbarStates) {
                    state.startAligned = false;
                    state.startAlignAttempts = 0;
                }
                // Force a fresh layout pass even for panels whose margins did
                // not change.
                g_arrangedItems.clear();
            }

            TouchExplorerAdvancedSetting();
        },
        &param);

    // Flush queued Normal-priority callbacks during unload before the DLL exits.
    if (g_unloading && param.dispatcher) {
        try {
            param.dispatcher
                .TryRunAsync(
                    winrt::Windows::UI::Core::CoreDispatcherPriority::Low,
                    [] {})
                .get();
        } catch (...) {
        }
    }
}

// ============================================================================
// Symbol hooking & module discovery
// ============================================================================

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CSecondaryTaskBand_ITaskListWndSite_vftable,
            nullptr,
            true,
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
            nullptr,
            true,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
        {
            {LR"(protected: long __cdecl CTaskListWnd::_ComputeJumpViewPosition(struct ITaskBtnGroup *,int,struct Windows::Foundation::Point &,enum Windows::UI::Xaml::HorizontalAlignment &,enum Windows::UI::Xaml::VerticalAlignment &)const )"},
            &CTaskListWnd_ComputeJumpViewPosition_Original,
            CTaskListWnd_ComputeJumpViewPosition_Hook,
            true,
        },
        {
            {LR"(struct tagRECT __cdecl ToRawPixelsInDesktopCoordinates(struct winrt::Windows::Foundation::Rect const &,unsigned int,struct HWND__ *))"},
            &ToRawPixelsInDesktopCoordinates_Original,
            ToRawPixelsInDesktopCoordinates_Hook,
            true,
        },
    };

    return WindhawkUtils::HookSymbols(module, taskbarDllHooks,
                                      ARRAYSIZE(taskbarDllHooks));
}

bool HookTaskbarViewDllSymbols(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK taskbarViewDllHooks[] = {
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayout,struct winrt::Microsoft::UI::Xaml::Controls::IVirtualizingLayoutOverrides>::ArrangeOverride(void *,struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &TaskbarCollapsibleLayout_ArrangeOverride_Original,
            TaskbarCollapsibleLayout_ArrangeOverride_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Taskbar::ITaskListButton>::get_IsRunning(bool *))"},
            &TaskListButton_get_IsRunning_Original,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"},
            &TaskListButton_UpdateVisualStates_Original,
            TaskListButton_UpdateVisualStates_Hook,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateRunningIndicatorSize(void))"},
            &TaskListButton_UpdateRunningIndicatorSize_Original,
            TaskListButton_UpdateRunningIndicatorSize_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateProgressBar(void))"},
            &TaskListButton_UpdateProgressBar_Original,
            TaskListButton_UpdateProgressBar_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::HideAllIndicators(void))"},
            &TaskListButton_HideAllIndicators_Original,
            nullptr,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::ShowAllIndicators(void))"},
            &TaskListButton_ShowAllIndicators_Original,
            TaskListButton_ShowAllIndicators_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::InitializeRunningIndicator(void))"},
            &TaskListButton_InitializeRunningIndicator_Original,
            TaskListButton_InitializeRunningIndicator_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateDragAnimation(void))"},
            &TaskListButton_UpdateDragAnimation_Original,
            TaskListButton_UpdateDragAnimation_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskbarResources::OnRunningIndicatorLoaded(struct winrt::Windows::Foundation::IInspectable const &,struct winrt::Windows::UI::Xaml::RoutedEventArgs const &))"},
            &TaskbarResources_OnRunningIndicatorLoaded_Original,
            TaskbarResources_OnRunningIndicatorLoaded_Hook,
            true,
        },
        {
            {LR"(public: static void __cdecl winrt::Taskbar::implementation::TaskListButtonHandlers::HandleRunningIndicatorLoaded(struct winrt::Windows::Foundation::IInspectable const &,struct winrt::Windows::UI::Xaml::RoutedEventArgs const &))"},
            &TaskListButtonHandlers_HandleRunningIndicatorLoaded_Original,
            TaskListButtonHandlers_HandleRunningIndicatorLoaded_Hook,
            true,
        },
        {
            {LR"(protected: virtual void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::UpdateButtonPadding(void))"},
            &ExperienceToggleButton_UpdateButtonPadding_Original,
            ExperienceToggleButton_UpdateButtonPadding_Hook,
            true,
        },
        {
            {LR"(public: virtual void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::TaskbarItemGroupingMode(enum winrt::WindowsUdk::UI::Shell::TaskbarItemGroupingMode))"},
            &ExperienceToggleButton_TaskbarItemGroupingMode_Original,
            ExperienceToggleButton_TaskbarItemGroupingMode_Hook,
            true,
        },
        {
            {
                LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateToolTipPlacementForHoverState(void))",
                LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateToolTipPlacementForHoverState(void))",
                LR"(protected: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateToolTipPlacementForHoverState(void))",
            },
            &TaskListButton_UpdateToolTipPlacementForHoverState_Original,
            TaskListButton_UpdateToolTipPlacementForHoverState_Hook,
            true,
        },
        {
            {
                LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListButton::AddToolTipContent(void))",
                LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::AddToolTipContent(void))",
                LR"(protected: void __cdecl winrt::Taskbar::implementation::TaskListButton::AddToolTipContent(void))",
            },
            &TaskListButton_AddToolTipContent_Original,
            TaskListButton_AddToolTipContent_Hook,
            true,
        },
        {
            {
                LR"(public: virtual void __cdecl winrt::Taskbar::implementation::TaskListButton::OnPointerEntered(struct winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const &))",
                LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListButton::OnPointerEntered(struct winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const &))",
            },
            &TaskListButton_OnPointerEntered_Original,
            TaskListButton_OnPointerEntered_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::UpdateToolTipPlacementForHoverState(bool))"},
            &ExperienceToggleButton_UpdateToolTipPlacementForHoverState_Original,
            ExperienceToggleButton_UpdateToolTipPlacementForHoverState_Hook,
            true,
        },
        {
            {LR"(public: virtual void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::OnPointerEntered(struct winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const &))"},
            &ExperienceToggleButton_OnPointerEntered_Original,
            ExperienceToggleButton_OnPointerEntered_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskbarResources::OnTaskListButtonContextRequested(struct winrt::Windows::UI::Xaml::UIElement const &,struct winrt::Windows::UI::Xaml::Input::ContextRequestedEventArgs const &))"},
            &TaskbarResources_OnTaskListButtonContextRequested_Original,
            TaskbarResources_OnTaskListButtonContextRequested_Hook,
            true,
        },
        {
            {LR"(public: static void __cdecl winrt::Taskbar::implementation::TaskListButtonHandlers::HandleContextRequested(struct winrt::Windows::UI::Xaml::UIElement const &,struct winrt::Windows::UI::Xaml::Input::ContextRequestedEventArgs const &))"},
            &TaskListButtonHandlers_HandleContextRequested_Original,
            TaskListButtonHandlers_HandleContextRequested_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::OnDragStartedGesture(struct winrt::Windows::Foundation::Point))"},
            &TaskListButton_OnDragStartedGesture_Original,
            TaskListButton_OnDragStartedGesture_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::OnDragCompletedGesture(void))"},
            &TaskListButton_OnDragCompletedGesture_Original,
            TaskListButton_OnDragCompletedGesture_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::CompleteDrag(void))"},
            &TaskListButton_CompleteDrag_Original,
            TaskListButton_CompleteDrag_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateDrag(struct winrt::Windows::Foundation::Point))"},
            &TaskListButton_UpdateDrag_Original,
            TaskListButton_UpdateDrag_Hook,
            true,
        },
        {
            {
                LR"(public: struct winrt::Taskbar::implementation::DropPlaceholder __cdecl winrt::Taskbar::implementation::TaskListDragOperation::GetDropPlaceholder(class std::vector<struct winrt::Windows::Foundation::Rect,class std::allocator<struct winrt::Windows::Foundation::Rect> > const &,struct std::pair<unsigned int,unsigned int>,struct winrt::Windows::Foundation::Rect,enum winrt::Taskbar::implementation::RearrangeDirection,struct winrt::Taskbar::implementation::GroupBoundsCalculator const *,bool))",
                LR"(public: struct winrt::Taskbar::implementation::DropPlaceholder __cdecl winrt::Taskbar::implementation::TaskListDragOperation::GetDropPlaceholder(class std::vector<struct winrt::Windows::Foundation::Rect,class std::allocator<struct winrt::Windows::Foundation::Rect> > const &,struct std::pair<unsigned int,unsigned int>,struct winrt::Windows::Foundation::Rect,enum winrt::Taskbar::implementation::RearrangeDirection,struct winrt::Taskbar::implementation::GroupBoundsCalculator const *))",
            },
            &TaskListDragOperation_GetDropPlaceholder_Original,
            TaskListDragOperation_GetDropPlaceholder_Hook,
            true,
        },
        {
            {LR"(struct winrt::Windows::Foundation::Rect __cdecl GetOuterBounds(class std::vector<struct winrt::Windows::Foundation::Rect,class std::allocator<struct winrt::Windows::Foundation::Rect> > const &,struct std::pair<unsigned int,unsigned int>))"},
            &GetOuterBounds_Original,
            GetOuterBounds_Hook,
            true,
        },
    };

    if (!WindhawkUtils::HookSymbols(module, taskbarViewDllHooks,
                                    ARRAYSIZE(taskbarViewDllHooks))) {
        Wh_Log(L"HookTaskbarViewDllSymbols failed");
        return false;
    }

    return true;
}

bool HookSystemTraySymbols(HMODULE module) {
    WindhawkUtils::SYMBOL_HOOK systemTrayDllHooks[] = {
        {
            {LR"(public: __cdecl winrt::SystemTray::implementation::IconView::IconView(void))"},
            &IconView_IconView_Original,
            IconView_IconView_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::NotifyIconView::ApplyLayoutMode(enum winrt::SystemTray::SystemTrayLayoutMode))"},
            &NotifyIconView_ApplyLayoutMode_Original,
            NotifyIconView_ApplyLayoutMode_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTrayFrame::UpdateNotificationAreaIconsLayout(void))"},
            &SystemTrayFrame_UpdateNotificationAreaIconsLayout_Original,
            SystemTrayFrame_UpdateNotificationAreaIconsLayout_Hook,
            true,
        },
        {
            {LR"(private: static void __cdecl winrt::SystemTray::implementation::SystemTrayFrame::ApplyPositionAwareHorizontalPadding(struct winrt::Windows::UI::Xaml::Controls::ItemsControl const &,unsigned int))"},
            &SystemTrayFrame_ApplyPositionAwareHorizontalPadding_Original,
            SystemTrayFrame_ApplyPositionAwareHorizontalPadding_Hook,
            true,
        },
        {
            {LR"(private: static void __cdecl winrt::SystemTray::implementation::SystemTrayFrame::ResetIconViewLocalPadding(struct winrt::Windows::UI::Xaml::Controls::ItemsControl const &))"},
            &SystemTrayFrame_ResetIconViewLocalPadding_Original,
            SystemTrayFrame_ResetIconViewLocalPadding_Hook,
            true,
        },
    };

    if (!WindhawkUtils::HookSymbols(module, systemTrayDllHooks,
                                    ARRAYSIZE(systemTrayDllHooks))) {
        Wh_Log(L"HookSystemTraySymbols failed");
        return false;
    }

    return true;
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule, UINT* puPtrLen) {
    void* pFixedFileInfo = nullptr;
    UINT uPtrLen = 0;

    HRSRC hResource =
        FindResource(hModule, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    if (hResource) {
        HGLOBAL hGlobal = LoadResource(hModule, hResource);
        if (hGlobal) {
            void* pData = LockResource(hGlobal);
            if (pData) {
                if (!VerQueryValue(pData, L"\\", &pFixedFileInfo, &uPtrLen) ||
                    uPtrLen == 0) {
                    pFixedFileInfo = nullptr;
                    uPtrLen = 0;
                }
            }
        }
    }

    if (puPtrLen) {
        *puPtrLen = uPtrLen;
    }

    return static_cast<VS_FIXEDFILEINFO*>(pFixedFileInfo);
}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }
    return module;
}

HMODULE GetSystemTrayModuleHandle() {
    HMODULE module = GetModuleHandle(L"SystemTray.dll");
    if (!module) {
        module = GetModuleHandle(L"Taskbar.View.dll");
        if (module) {
            // Starting with Taskbar.View.dll 2604.8002.200.6000, SystemTray
            // types moved out into SystemTray.dll.
            VS_FIXEDFILEINFO* info = GetModuleVersionInfo(module, nullptr);
            WORD major = info ? HIWORD(info->dwFileVersionMS) : 0;
            if (!major || major >= 2604) {
                module = nullptr;
            }
        }
    }
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }
    return module;
}

void TryHookLoadedModules(HMODULE module) {
    bool applied = false;

    if (!g_taskbarViewDllLoaded && GetTaskbarViewModuleHandle() == module &&
        !g_taskbarViewDllLoaded.exchange(true)) {
        if (HookTaskbarViewDllSymbols(module)) {
            applied = true;
        }
    }

    if (!g_systemTrayModuleHooked && GetSystemTrayModuleHandle() == module &&
        !g_systemTrayModuleHooked.exchange(true)) {
        if (HookSystemTraySymbols(module)) {
            applied = true;
        }
    }

    if (applied) {
        Wh_ApplyHookOperations();
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module) {
        TryHookLoadedModules(module);
    }
    return module;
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
    }

    if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
        g_systemTrayModuleHooked = true;
        HookSystemTraySymbols(systemTrayModule);
    }

    if (!g_taskbarViewDllLoaded || !g_systemTrayModuleHooked) {
        HMODULE kernelBase = GetModuleHandle(L"kernelbase.dll");
        auto pLoadLibraryExW =
            kernelBase ? reinterpret_cast<LoadLibraryExW_t>(
                             GetProcAddress(kernelBase, "LoadLibraryExW"))
                       : nullptr;
        if (pLoadLibraryExW) {
            WindhawkUtils::SetFunctionHook(pLoadLibraryExW,
                                           LoadLibraryExW_Hook,
                                           &LoadLibraryExW_Original);
        }
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (!g_taskbarViewDllLoaded) {
        if (HMODULE module = GetTaskbarViewModuleHandle()) {
            TryHookLoadedModules(module);
        }
    }
    if (!g_systemTrayModuleHooked) {
        if (HMODULE module = GetSystemTrayModuleHandle()) {
            TryHookLoadedModules(module);
        }
    }

    ApplySettings();
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");

    g_unloading = true;
    ApplySettings();
}

void Wh_ModUninit() {
    Wh_Log(L">");
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    LoadSettings();
    ApplySettings();
}

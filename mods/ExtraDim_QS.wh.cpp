// ==WindhawkMod==
// @id              quick-settings-extra-dim
// @name            Extra Dim in Quick Settings
// @description     Adds a display dimming slider and an on/off button below the volume slider.
// @version         1.0
// @author          DoubleCrunch
// @github          https://github.com/Double-Crunch
// @include         ShellHost.exe
// @architecture    x86-64
// @license         MIT
// @compilerOptions -lgdi32 -lole32 -loleaut32 -lruntimeobject -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
Open Quick Settings with Win+A. The Extra Dim slider is below the Windows
sliders, with a power toggle on its right. The toggle starts off. While
it's on, the slider sets the opacity of a click-through black layer on
each connected display. The maximum is 90%. Turning it off removes the
layers and keeps the slider position for the current ShellHost session.

Targets the Windows 11 25H2 Quick Settings layout hosted by ShellHost.exe.
An overlay can only dim content that Windows composites beneath it.

Inspired by Extra Dim by DpakB. The Control Center discovery technique is
documented by the Windows 11 Control Center Buttons project.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Media.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <string_view>
#include <vector>

namespace {
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;
using winrt::Windows::Foundation::IInspectable;
using winrt::Windows::Foundation::IReference;

constexpr wchar_t kOverlayClass[] = L"Windhawk.QuickSettingsExtraDim.Overlay";
constexpr wchar_t kControllerClass[] = L"Windhawk.QuickSettingsExtraDim.Controller";
constexpr UINT kDetach = WM_APP + 1;
constexpr int kMaxDim = 90;
constexpr double kRowHeight = 40;

HINSTANCE g_instance;
std::atomic<HWND> g_controller;
std::atomic<bool> g_unloading;
bool g_dimEnabled;
int g_dimLevel = 35;

struct Overlay {
    HWND window;
    RECT bounds;
};

// All windows and XAML objects are released explicitly on their owner thread.
[[clang::no_destroy]] std::vector<Overlay> g_overlays;

struct Placement {
    FrameworkElement element;
    int row;
    int span;
    int appliedRow;
    int appliedSpan;
};

struct Injection {
    Grid host{nullptr};
    Grid controls{nullptr};
    RowDefinition row{nullptr};
    Primitives::ToggleButton toggle{nullptr};
    Primitives::RangeBase::ValueChanged_revoker valueChanged;
    Primitives::ButtonBase::Click_revoker toggleClicked;
    std::vector<Placement> placements;
};

[[clang::no_destroy]] Injection g_panel;

struct ScopedMonitorDpi {
    DPI_AWARENESS_CONTEXT previous =
        SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    ~ScopedMonitorDpi() {
        if (previous) {
            SetThreadDpiAwarenessContext(previous);
        }
    }
};

LRESULT CALLBACK OverlayProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

void RemoveOverlays() {
    for (const auto& layer : g_overlays) {
        DestroyWindow(layer.window);
    }
    g_overlays.clear();
}

BOOL CALLBACK CollectMonitor(HMONITOR, HDC, RECT* rect, LPARAM data) {
    if (rect->right <= rect->left || rect->bottom <= rect->top) {
        return TRUE;
    }
    try {
        reinterpret_cast<std::vector<RECT>*>(data)->push_back(*rect);
        return TRUE;
    } catch (...) {
        return FALSE;
    }
}

bool ApplyDim() {
    if (!g_dimEnabled || g_dimLevel == 0) {
        RemoveOverlays();
        return true;
    }

    ScopedMonitorDpi dpi;
    std::vector<RECT> monitors;
    if (!EnumDisplayMonitors(nullptr, nullptr, CollectMonitor,
                             reinterpret_cast<LPARAM>(&monitors)) ||
        monitors.empty()) {
        return false;
    }

    const bool sameLayout = monitors.size() == g_overlays.size() &&
        std::equal(monitors.begin(), monitors.end(), g_overlays.begin(),
                   [](const RECT& rect, const Overlay& layer) {
                       return EqualRect(&rect, &layer.bounds) != FALSE;
                   });
    const BYTE alpha = static_cast<BYTE>((g_dimLevel * 255 + 50) / 100);

    if (!sameLayout) {
        RemoveOverlays();
        g_overlays.reserve(monitors.size());
        for (const auto& rect : monitors) {
            HWND layer = CreateWindowExW(
                WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE |
                    WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
                kOverlayClass, L"", WS_POPUP, rect.left, rect.top,
                rect.right - rect.left, rect.bottom - rect.top,
                nullptr, nullptr, g_instance, nullptr);
            if (!layer) {
                Wh_Log(L"Creating an Extra Dim overlay failed: %lu", GetLastError());
                return false;
            }
            g_overlays.push_back({layer, rect});
        }
    }

    for (const auto& layer : g_overlays) {
        // Set opacity before a newly created window is made visible.
        if (!SetLayeredWindowAttributes(layer.window, 0, alpha, LWA_ALPHA) ||
            (!sameLayout && !SetWindowPos(layer.window, HWND_TOPMOST, 0, 0, 0, 0,
                           SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW))) {
            Wh_Log(L"Showing an Extra Dim overlay failed: %lu", GetLastError());
            return false;
        }
    }
    return true;
}

void RefreshDim() {
    try {
        if (ApplyDim()) {
            return;
        }
    } catch (...) {
        Wh_Log(L"Updating the Extra Dim overlays failed");
    }
    RemoveOverlays();
    g_dimEnabled = false;
    if (g_panel.toggle) {
        g_panel.toggle.IsChecked(winrt::box_value(false).as<IReference<bool>>());
    }
}

FrameworkElement FindNamed(const DependencyObject& root, PCWSTR name, int depth) {
    if (auto element = root.try_as<FrameworkElement>(); element && element.Name() == name) {
        return element;
    }
    if (depth == 0) {
        return nullptr;
    }
    const int children = Media::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < children; ++i) {
        if (auto result = FindNamed(Media::VisualTreeHelper::GetChild(root, i), name, depth - 1)) {
            return result;
        }
    }
    return nullptr;
}

void RemovePanel() {
    g_panel.valueChanged.revoke();
    g_panel.toggleClicked.revoke();

    if (g_panel.host) {
        auto children = g_panel.host.Children();
        uint32_t index = 0;
        if (g_panel.controls && children.IndexOf(g_panel.controls, index)) {
            children.RemoveAt(index);
        }
        for (const auto& placement : g_panel.placements) {
            if (Grid::GetRow(placement.element) == placement.appliedRow) {
                Grid::SetRow(placement.element, placement.row);
            }
            if (Grid::GetRowSpan(placement.element) == placement.appliedSpan) {
                Grid::SetRowSpan(placement.element, placement.span);
            }
        }

        auto rows = g_panel.host.RowDefinitions();
        for (uint32_t i = 0; i < rows.Size(); ++i) {
            if (rows.GetAt(i) == g_panel.row) {
                rows.RemoveAt(i);
                break;
            }
        }
    }
    g_panel = {};
}

FontIcon MakeIcon(PCWSTR glyph) {
    FontIcon icon;
    icon.FontFamily(Media::FontFamily(L"Segoe Fluent Icons"));
    icon.FontSize(16);
    icon.Glyph(glyph);
    return icon;
}

Grid BuildControls() {
    Grid controls;
    controls.Name(L"WindhawkQuickSettingsExtraDim");
    controls.Height(kRowHeight);
    controls.Margin(Thickness{12, 0, 12, 3});

    for (const auto& width : {GridLength{32, GridUnitType::Pixel},
                              GridLength{1, GridUnitType::Star},
                              GridLength{36, GridUnitType::Pixel}}) {
        ColumnDefinition column;
        column.Width(width);
        controls.ColumnDefinitions().Append(column);
    }

    auto icon = MakeIcon(L"\uE706");
    icon.VerticalAlignment(VerticalAlignment::Center);
    controls.Children().Append(icon);

    Slider level;
    level.Minimum(0);
    level.Maximum(kMaxDim);
    level.StepFrequency(1);
    level.SmallChange(1);
    level.LargeChange(5);
    level.Value(g_dimLevel);
    level.Margin(Thickness{0, 0, 8, 0});
    level.VerticalAlignment(VerticalAlignment::Center);
    Automation::AutomationProperties::SetName(level, L"Extra dim level");
    Grid::SetColumn(level, 1);
    controls.Children().Append(level);

    Primitives::ToggleButton toggle;
    toggle.Width(36);
    toggle.Height(32);
    toggle.Padding(Thickness{0, 0, 0, 0});
    toggle.VerticalAlignment(VerticalAlignment::Center);
    toggle.Content(MakeIcon(L"\uE7E8"));
    toggle.IsChecked(winrt::box_value(g_dimEnabled).as<IReference<bool>>());
    Automation::AutomationProperties::SetName(toggle, L"Extra dim");
    ToolTipService::SetToolTip(toggle, winrt::box_value(L"Toggle extra dim"));
    Grid::SetColumn(toggle, 2);
    controls.Children().Append(toggle);

    g_panel.toggle = toggle;
    g_panel.valueChanged = level.ValueChanged(winrt::auto_revoke,
        [](const IInspectable&, const Primitives::RangeBaseValueChangedEventArgs& args) {
            if (!g_unloading.load()) {
                g_dimLevel = std::clamp(static_cast<int>(std::lround(args.NewValue())), 0, kMaxDim);
                if (g_dimEnabled) {
                    RefreshDim();
                }
            }
        });
    g_panel.toggleClicked = toggle.Click(winrt::auto_revoke,
        [](const IInspectable& sender, const RoutedEventArgs&) {
            if (!g_unloading.load()) {
                const auto checked = sender.as<Primitives::ToggleButton>().IsChecked();
                g_dimEnabled = checked && checked.Value();
                RefreshDim();
            }
        });
    return controls;
}

bool AttachPanel(const FrameworkElement& view) {
    auto host = FindNamed(view, L"L1Grid", 8).try_as<Grid>();
    if (!host) {
        return false;
    }
    if (g_panel.host == host) {
        return true;
    }
    auto children = host.Children();
    FrameworkElement sliders{nullptr};
    for (const auto& child : children) {
        auto element = child.try_as<FrameworkElement>();
        if (element && element.Name() == L"SlidersGroup") {
            sliders = element;
            break;
        }
    }
    if (!sliders) {
        return false;
    }

    auto rows = host.RowDefinitions();
    const int levelRow = Grid::GetRow(sliders);
    const int insertAt = levelRow + Grid::GetRowSpan(sliders);
    if (levelRow < 0 || static_cast<uint32_t>(levelRow) >= rows.Size() ||
        insertAt <= levelRow || static_cast<uint32_t>(insertAt) > rows.Size()) {
        return false;
    }

    RemovePanel();
    g_panel.host = host;
    try {
        g_panel.controls = BuildControls();
        g_panel.row = RowDefinition();
        g_panel.row.Height(GridLength{1, GridUnitType::Auto});

        for (const auto& child : children) {
            auto element = child.try_as<FrameworkElement>();
            if (!element) {
                continue;
            }
            const int row = Grid::GetRow(element);
            const int span = Grid::GetRowSpan(element);
            int newRow = row;
            int newSpan = span;
            if (row >= insertAt) {
                ++newRow;
            } else if (row + span > insertAt ||
                       (row < levelRow && row + span == insertAt &&
                        element.try_as<Border>())) {
                ++newSpan;
            }
            if (row != newRow || span != newSpan) {
                g_panel.placements.push_back({element, row, span, newRow, newSpan});
            }
        }

        rows.InsertAt(insertAt, g_panel.row);
        for (const auto& placement : g_panel.placements) {
            if (placement.row != placement.appliedRow) {
                Grid::SetRow(placement.element, placement.appliedRow);
            }
            if (placement.span != placement.appliedSpan) {
                Grid::SetRowSpan(placement.element, placement.appliedSpan);
            }
        }
        Grid::SetRow(g_panel.controls, insertAt);
        Grid::SetColumn(g_panel.controls, Grid::GetColumn(sliders));
        Grid::SetColumnSpan(g_panel.controls, Grid::GetColumnSpan(sliders));
        children.Append(g_panel.controls);
    } catch (...) {
        RemovePanel();
        throw;
    }
    Wh_Log(L"Added Extra Dim below the Quick Settings sliders");
    return true;
}

LRESULT CALLBACK ControllerProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == kDetach) {
        DestroyWindow(hwnd);
        return 0;
    }
    if (message == WM_DESTROY && g_controller.load() == hwnd) {
        g_dimEnabled = false;
        RemoveOverlays();
        try {
            RemovePanel();
        } catch (...) {
            Wh_Log(L"Removing the Extra Dim row failed: 0x%08X",
                   static_cast<unsigned>(winrt::to_hresult()));
        }
        g_controller.store(nullptr);
        return 0;
    }
    if (message == WM_DISPLAYCHANGE && g_dimEnabled && !g_unloading.load()) {
        try {
            RefreshDim();
        } catch (...) {
            g_dimEnabled = false;
            RemoveOverlays();
            Wh_Log(L"Refreshing Extra Dim after a display change failed");
        }
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

bool EnsureController() {
    if (const HWND hwnd = g_controller.load()) {
        return GetWindowThreadProcessId(hwnd, nullptr) == GetCurrentThreadId();
    }
    HWND hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                                kControllerClass, L"", WS_POPUP, 0, 0, 0, 0,
                                nullptr, nullptr, g_instance, nullptr);
    if (!hwnd) {
        Wh_Log(L"Creating the Extra Dim controller failed: %lu", GetLastError());
        return false;
    }
    HWND expected = nullptr;
    if (!g_controller.compare_exchange_strong(expected, hwnd)) {
        DestroyWindow(hwnd);
        return GetWindowThreadProcessId(expected, nullptr) == GetCurrentThreadId();
    }
    if (g_unloading.load()) {
        DestroyWindow(hwnd);
        return false;
    }
    return true;
}

using GotFocus = HRESULT(WINAPI*)(void*, void*);
GotFocus g_originalGotFocus;
std::atomic<bool> g_hookAttempted;

HRESULT WINAPI ControlCenterGotFocus(void* self, void* args) {
    const HRESULT result = g_originalGotFocus(self, args);
    if (FAILED(result) || g_unloading.load()) {
        return result;
    }
    try {
        FrameworkElement view{nullptr};
        if (SUCCEEDED(static_cast<::IUnknown*>(self)->QueryInterface(
                winrt::guid_of<FrameworkElement>(), winrt::put_abi(view))) &&
            view && EnsureController()) {
            AttachPanel(view);
        }
    } catch (...) {
        Wh_Log(L"Adding the Extra Dim row failed: 0x%08X",
               static_cast<unsigned>(winrt::to_hresult()));
    }
    return result;
}

bool HookControlCenter(HMODULE module, bool applyNow) {
    if (g_unloading.load() || g_hookAttempted.exchange(true)) {
        return true;
    }
    const WindhawkUtils::SYMBOL_HOOK hooks[]{
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::ControlCenter::implementation::ControlCenterView,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnGotFocus(void *))"},
            &g_originalGotFocus,
            ControlCenterGotFocus,
        },
    };
    if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks)) ||
        (applyNow && !Wh_ApplyHookOperations())) {
        Wh_Log(L"The Quick Settings focus hook could not be installed on this Windows build");
        return false;
    }
    return true;
}

using LoadLibraryExWFn = decltype(&LoadLibraryExW);
LoadLibraryExWFn g_originalLoadLibraryExW;

HMODULE WINAPI LoadLibraryExW_Hook(PCWSTR path, HANDLE file, DWORD flags) {
    const HMODULE module = g_originalLoadLibraryExW(path, file, flags);
    if (module && path && !g_hookAttempted.load() && !g_unloading.load()) {
        std::wstring_view name(path);
        if (const auto slash = name.find_last_of(L"\\/"); slash != std::wstring_view::npos) {
            name.remove_prefix(slash + 1);
        }
        if (_wcsicmp(name.data(), L"ControlCenter.dll") == 0 ||
            _wcsicmp(name.data(), L"ControlCenter") == 0) {
            if (const HMODULE loaded = GetModuleHandleW(L"ControlCenter.dll")) {
                HookControlCenter(loaded, true);
            }
        }
    }
    return module;
}

void UnregisterWindows() {
    UnregisterClassW(kControllerClass, g_instance);
    UnregisterClassW(kOverlayClass, g_instance);
}

}  // namespace

BOOL Wh_ModInit() {
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<PCWSTR>(&OverlayProc), &g_instance)) {
        return FALSE;
    }

    WNDCLASSW overlay{};
    overlay.lpfnWndProc = OverlayProc;
    overlay.hInstance = g_instance;
    overlay.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    overlay.lpszClassName = kOverlayClass;

    WNDCLASSW controller{};
    controller.lpfnWndProc = ControllerProc;
    controller.hInstance = g_instance;
    controller.lpszClassName = kControllerClass;
    if (!RegisterClassW(&overlay) || !RegisterClassW(&controller)) {
        UnregisterWindows();
        return FALSE;
    }

    bool hooked = false;
    if (const HMODULE loaded = GetModuleHandleW(L"ControlCenter.dll")) {
        hooked = HookControlCenter(loaded, false);
    } else if (const HMODULE kernel = GetModuleHandleW(L"kernelbase.dll")) {
        const auto target =
            reinterpret_cast<LoadLibraryExWFn>(GetProcAddress(kernel, "LoadLibraryExW"));
        if (target) {
            hooked = WindhawkUtils::SetFunctionHook(
                target, LoadLibraryExW_Hook, &g_originalLoadLibraryExW);
        }
    }
    if (!hooked) {
        UnregisterWindows();
    }
    return hooked;
}

void Wh_ModAfterInit() {
    if (!g_hookAttempted.load()) {
        if (const HMODULE loaded = GetModuleHandleW(L"ControlCenter.dll")) {
            HookControlCenter(loaded, true);
        }
    }
}

void Wh_ModBeforeUninit() {
    g_unloading.store(true);
}

void Wh_ModUninit() {
    if (const HWND hwnd = g_controller.load()) {
        SendMessageW(hwnd, kDetach, 0, 0);
    }
    UnregisterWindows();
}
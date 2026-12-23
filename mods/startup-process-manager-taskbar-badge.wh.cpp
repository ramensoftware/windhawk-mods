// ==WindhawkMod==
// @id              startup-process-manager-taskbar-badge
// @name            Startup Process Manager — Taskbar Badge
// @description     Companion Windows 11 taskbar badge for Startup Process Manager. Displays live running process count and total RAM beside the clock with a native WinUI 3 right-click menu.
// @description:vi-VN Thanh trạng thái Taskbar Windows 11 đi kèm Startup Process Manager. Hiển thị số tiến trình đang chạy và tổng RAM ngay cạnh đồng hồ kèm menu chuột phải chuẩn WinUI 3.
// @version         2.0.1
// @author          caotu2005
// @github          https://github.com/caotu2005
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Startup Process Manager — Taskbar Badge

Companion Windows 11 Explorer mod for **Startup Process Manager** (`startup-process-manager`).

## What it does
- Injects a native WinUI 3 status badge directly into the Windows 11 taskbar (`SystemTrayFrameGrid`) right beside the clock, automatically shifting system tray icons with zero overlap.
- Reads live running process count, total RAM, and per-process details from Startup Process Manager's shared memory (`Local\WindhawkStartupManager_IPC_v2`) without running any managed child processes inside `explorer.exe`.
- **Left-click**: Opens or focuses the Startup Process Manager window.
- **Right-click**: Opens a native WinUI 3 flyout listing every running process, its RAM usage, and localhost port (click a process with a port to open it in your browser, or click **Open Manager**).

## Requirements
- Install and enable **Startup Process Manager** (`startup-process-manager` v2.0.1+) alongside this mod.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hideWhenIdle: false
  $name: Hide badge when no processes are running
  $name:vi-VN: Ẩn thanh trạng thái khi không có tiến trình nào đang chạy
  $description: When enabled, the taskbar badge only appears while at least one managed process is active.
  $description:vi-VN: Khi bật, thanh trạng thái chỉ hiện trên Taskbar lúc có ít nhất 1 tiến trình đang chạy.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <shellapi.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <string>

using std::max;
using std::min;

namespace wf    = winrt::Windows::Foundation;
namespace wuc   = winrt::Windows::UI::Core;
namespace wut   = winrt::Windows::UI::Text;
namespace wux   = winrt::Windows::UI::Xaml;
namespace wuxc  = winrt::Windows::UI::Xaml::Controls;
namespace wuxcp = winrt::Windows::UI::Xaml::Controls::Primitives;
namespace wuxi  = winrt::Windows::UI::Xaml::Input;
namespace wuxm  = winrt::Windows::UI::Xaml::Media;
namespace wuxs  = winrt::Windows::UI::Xaml::Shapes;

namespace {

constexpr PCWSTR kIpcMappingName          = L"Local\\WindhawkStartupManager_IPC_v2";
constexpr PCWSTR kTaskbarBadgeElementName = L"WindhawkStartupManagerTaskbarBadge";
constexpr UINT   WM_APP_OPEN_UI           = WM_APP + 102;
constexpr int    kMaxSharedRunningItems   = 16;

#pragma pack(push, 8)
struct SharedRunningItem {
    wchar_t name[96];
    double  ramMb;
    int32_t port;
    int32_t reserved;
};

struct SharedManagerState {
    uint32_t          version;
    uint32_t          managerPid;
    uint64_t          managerMsgHwnd;
    int32_t           runningCount;
    int32_t           totalCount;
    double            totalRamMb;
    int32_t           autoStartOn;
    int32_t           itemCount;
    SharedRunningItem items[kMaxSharedRunningItems];
};
#pragma pack(pop)

std::atomic<bool> g_shuttingDown{false};
std::atomic<bool> g_hideWhenIdle{false};
std::atomic<bool> g_badgeAttached{false};
std::atomic<bool> g_taskbarViewHooked{false};

// Use [[clang::no_destroy]] so WinRT smart pointers never run destructors during Explorer exit.
[[clang::no_destroy]] wuxc::Border         g_badgeRoot{nullptr};
[[clang::no_destroy]] wuxs::Ellipse        g_badgeDot{nullptr};
[[clang::no_destroy]] wuxc::TextBlock      g_badgeText{nullptr};
[[clang::no_destroy]] wuxc::Panel          g_parentPanel{nullptr};
[[clang::no_destroy]] wuc::CoreDispatcher  g_dispatcher{nullptr};
[[clang::no_destroy]] wux::DispatcherTimer g_timer{nullptr};

int  g_insertedGridCol = -1;
bool g_isHovered       = false;
bool g_loggedFirstSync = false;

bool IsVietnameseUi() {
    static const bool isVi = (PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_VIETNAMESE);
    return isVi;
}

const wchar_t* Loc(const wchar_t* en, const wchar_t* vi) {
    return IsVietnameseUi() ? vi : en;
}

SharedManagerState ReadSharedState() {
    SharedManagerState st{};
    HANDLE hMap = OpenFileMappingW(FILE_MAP_READ, FALSE, kIpcMappingName);
    if (!hMap) return st;

    const void* view = MapViewOfFile(hMap, FILE_MAP_READ, 0, 0, sizeof(SharedManagerState));
    if (view) {
        memcpy(&st, view, sizeof(SharedManagerState));
        UnmapViewOfFile(view);
    }
    CloseHandle(hMap);
    return st;
}

bool IsManagerAlive(const SharedManagerState& st) {
    if (st.version != 2 || st.managerMsgHwnd == 0) return false;
    HWND hMsg = reinterpret_cast<HWND>(static_cast<uintptr_t>(st.managerMsgHwnd));
    return hMsg != nullptr && IsWindow(hMsg) != FALSE;
}

void OpenManagerFromTaskbarClick() {
    SharedManagerState st = ReadSharedState();
    if (!IsManagerAlive(st)) return;
    HWND hMsg = reinterpret_cast<HWND>(static_cast<uintptr_t>(st.managerMsgHwnd));
    PostMessageW(hMsg, WM_APP_OPEN_UI, 0, 0);
}

void OpenLocalhostPort(int port) {
    if (port <= 0 || port > 65535) return;
    wchar_t url[64];
    swprintf(url, 64, L"http://localhost:%d", port);
    ShellExecuteW(nullptr, L"open", url, nullptr, nullptr, SW_SHOWNORMAL);
}

void UpdateBadgeVisualStyle() {
    if (!g_badgeRoot || !g_badgeText) return;
    try {
        bool isLight = (g_badgeRoot.ActualTheme() == wux::ElementTheme::Light);
        if (isLight) {
            g_badgeRoot.Background(wuxm::SolidColorBrush(
                g_isHovered
                    ? winrt::Windows::UI::Color{245, 255, 255, 255}
                    : winrt::Windows::UI::Color{215, 240, 242, 247}));
            g_badgeRoot.BorderBrush(wuxm::SolidColorBrush(
                g_isHovered
                    ? winrt::Windows::UI::Color{70, 0, 0, 0}
                    : winrt::Windows::UI::Color{38, 0, 0, 0}));
            g_badgeText.Foreground(wuxm::SolidColorBrush(
                winrt::Windows::UI::Color{255, 24, 24, 28}));
        } else {
            g_badgeRoot.Background(wuxm::SolidColorBrush(
                g_isHovered
                    ? winrt::Windows::UI::Color{235, 62, 60, 84}
                    : winrt::Windows::UI::Color{210, 46, 44, 66}));
            g_badgeRoot.BorderBrush(wuxm::SolidColorBrush(
                g_isHovered
                    ? winrt::Windows::UI::Color{95, 255, 255, 255}
                    : winrt::Windows::UI::Color{42, 255, 255, 255}));
            g_badgeText.Foreground(wuxm::SolidColorBrush(
                winrt::Windows::UI::Color{255, 246, 246, 250}));
        }
    } catch (...) {
    }
}

void RefreshBadgeOnUiThread() {
    if (g_shuttingDown.load() || !g_badgeRoot || !g_badgeText || !g_badgeDot) return;
    try {
        SharedManagerState st = ReadSharedState();
        bool alive = IsManagerAlive(st);
        bool hideIdle = g_hideWhenIdle.load();

        if (!g_loggedFirstSync) {
            g_loggedFirstSync = true;
            Wh_Log(L"First badge sync: alive=%d version=%u running=%d total=%d ram=%.1f",
                   alive ? 1 : 0, st.version, st.runningCount, st.totalCount, st.totalRamMb);
        }

        if (!alive || (hideIdle && st.runningCount <= 0)) {
            g_badgeRoot.Visibility(wux::Visibility::Collapsed);
            return;
        }

        g_badgeRoot.Visibility(wux::Visibility::Visible);

        if (st.runningCount > 0) {
            g_badgeDot.Fill(wuxm::SolidColorBrush(winrt::Windows::UI::Color{255, 108, 203, 95}));

            wchar_t ramBuf[32] = {};
            if (st.totalRamMb >= 1024.0) {
                swprintf(ramBuf, 32, L"%.2f GB", st.totalRamMb / 1024.0);
            } else if (st.totalRamMb >= 100.0) {
                swprintf(ramBuf, 32, L"%.0f MB", st.totalRamMb);
            } else {
                swprintf(ramBuf, 32, L"%.1f MB", st.totalRamMb);
            }

            wchar_t label[96] = {};
            swprintf(label, 96,
                     Loc(L"%d running \x2022 %s", L"%d tiến trình \x2022 %s"),
                     st.runningCount, ramBuf);
            g_badgeText.Text(label);

            wchar_t tip[192] = {};
            swprintf(tip, 192,
                     Loc(L"Startup Process Manager: %d / %d active \x2022 %.1f MB RAM\nLeft-click to open Manager \x2022 Right-click for running list",
                         L"Startup Process Manager: %d / %d đang chạy \x2022 %.1f MB RAM\nNhấp trái để mở quản lý \x2022 Nhấp phải để xem chi tiết tiến trình"),
                     st.runningCount, st.totalCount, st.totalRamMb);
            wuxc::ToolTipService::SetToolTip(g_badgeRoot, winrt::box_value(tip));
        } else {
            g_badgeDot.Fill(wuxm::SolidColorBrush(winrt::Windows::UI::Color{255, 150, 150, 162}));
            g_badgeText.Text(Loc(L"0 running", L"0 tiến trình"));

            wchar_t tip[192] = {};
            swprintf(tip, 192,
                     Loc(L"Startup Process Manager: 0 / %d active\nLeft-click to open Manager \x2022 Right-click for quick menu",
                         L"Startup Process Manager: 0 / %d đang chạy\nNhấp trái để mở quản lý \x2022 Nhấp phải để mở menu nhanh"),
                     st.totalCount);
            wuxc::ToolTipService::SetToolTip(g_badgeRoot, winrt::box_value(tip));
        }

        UpdateBadgeVisualStyle();
    } catch (...) {
    }
}

void ShowBadgeRightClickFlyout() {
    if (g_shuttingDown.load() || !g_badgeRoot) return;
    try {
        SharedManagerState st = ReadSharedState();
        wuxc::MenuFlyout flyout;
        flyout.Placement(wuxcp::FlyoutPlacementMode::Top);

        int32_t count = min(st.itemCount, static_cast<int32_t>(kMaxSharedRunningItems));
        for (int32_t i = 0; i < count; ++i) {
            const auto& it = st.items[i];
            wchar_t rBuf[32] = {};
            if (it.ramMb >= 1024.0) {
                swprintf(rBuf, 32, L"%.2f GB", it.ramMb / 1024.0);
            } else {
                swprintf(rBuf, 32, L"%.1f MB", it.ramMb);
            }

            wchar_t rowText[180] = {};
            if (it.port > 0) {
                swprintf(rowText, 180, L"%s  \x2022  %s  (:%d)", it.name, rBuf, it.port);
            } else {
                swprintf(rowText, 180, L"%s  \x2022  %s", it.name, rBuf);
            }

            wuxc::MenuFlyoutItem item;
            item.Text(rowText);

            wuxc::FontIcon ic;
            ic.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
            ic.Glyph(L"\xE756");
            ic.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::Color{255, 108, 203, 95}));
            item.Icon(ic);

            int itemPort = it.port;
            item.Click([itemPort](auto const&, auto const&) {
                if (g_shuttingDown.load()) return;
                if (itemPort > 0) {
                    OpenLocalhostPort(itemPort);
                } else {
                    OpenManagerFromTaskbarClick();
                }
            });
            flyout.Items().Append(item);
        }

        if (count == 0) {
            wuxc::MenuFlyoutItem emptyItem;
            emptyItem.Text(Loc(L"No running processes", L"Không có tiến trình nào đang chạy"));
            emptyItem.IsEnabled(false);
            flyout.Items().Append(emptyItem);
        }

        wuxc::MenuFlyoutSeparator sep;
        flyout.Items().Append(sep);

        wuxc::MenuFlyoutItem openItem;
        openItem.Text(Loc(L"Open Manager", L"Mở cửa sổ quản lý"));
        wuxc::FontIcon openIc;
        openIc.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
        openIc.Glyph(L"\xE7F4");
        openItem.Icon(openIc);
        openItem.Click([](auto const&, auto const&) {
            if (!g_shuttingDown.load()) OpenManagerFromTaskbarClick();
        });
        flyout.Items().Append(openItem);

        wuxcp::FlyoutShowOptions showOpts;
        showOpts.Placement(wuxcp::FlyoutPlacementMode::Top);
        float badgeW = static_cast<float>(g_badgeRoot.ActualWidth());
        // Lift anchor above the 48px taskbar top edge so the flyout never overlaps the taskbar
        showOpts.Position(wf::Point{ badgeW > 0.0f ? badgeW * 0.5f : 60.0f, -18.0f });
        flyout.ShowAt(g_badgeRoot, showOpts);
    } catch (...) {
        OpenManagerFromTaskbarClick();
    }
}

void RemoveBadgeOnUiThread() {
    try {
        if (g_timer) {
            g_timer.Stop();
            g_timer = nullptr;
        }
        if (g_parentPanel && g_badgeRoot) {
            auto children = g_parentPanel.Children();
            uint32_t idx = 0;
            if (children.IndexOf(g_badgeRoot, idx)) {
                children.RemoveAt(idx);
            }
            if (g_insertedGridCol >= 0) {
                if (auto grid = g_parentPanel.try_as<wuxc::Grid>()) {
                    uint32_t n = children.Size();
                    for (uint32_t i = 0; i < n; ++i) {
                        if (auto fe = children.GetAt(i).try_as<wux::FrameworkElement>()) {
                            int col = wuxc::Grid::GetColumn(fe);
                            if (col > g_insertedGridCol) {
                                wuxc::Grid::SetColumn(fe, col - 1);
                            }
                        }
                    }
                    auto colDefs = grid.ColumnDefinitions();
                    if (static_cast<uint32_t>(g_insertedGridCol) < colDefs.Size()) {
                        colDefs.RemoveAt(static_cast<uint32_t>(g_insertedGridCol));
                    }
                }
            }
        }
    } catch (...) {
    }
    g_insertedGridCol = -1;
    g_badgeRoot       = nullptr;
    g_badgeDot        = nullptr;
    g_badgeText       = nullptr;
    g_parentPanel     = nullptr;
    g_dispatcher      = nullptr;
    g_badgeAttached.store(false);
}

wux::FrameworkElement FindDescendantByName(const wux::DependencyObject& root, PCWSTR targetName, int maxDepth = 14) {
    if (!root || maxDepth <= 0) return nullptr;
    if (auto fe = root.try_as<wux::FrameworkElement>()) {
        if (fe.Name() == targetName) return fe;
    }
    int count = wuxm::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; ++i) {
        auto child = wuxm::VisualTreeHelper::GetChild(root, i);
        if (auto found = FindDescendantByName(child, targetName, maxDepth - 1)) {
            return found;
        }
    }
    return nullptr;
}

bool SubtreeContainsClass(const wux::DependencyObject& root, PCWSTR classSubstr, int maxDepth = 10) {
    if (!root || maxDepth <= 0) return false;
    auto cls = winrt::get_class_name(root);
    if (wcsstr(cls.c_str(), classSubstr) != nullptr) return true;
    int count = wuxm::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; ++i) {
        if (SubtreeContainsClass(wuxm::VisualTreeHelper::GetChild(root, i), classSubstr, maxDepth - 1)) {
            return true;
        }
    }
    return false;
}

void InjectBadgeIntoTrayPanel(const wuxc::Panel& trayPanel, const wux::FrameworkElement& clockBranchChild) {
    if (g_shuttingDown.load() || g_badgeAttached.load() || !trayPanel) return;

    try {
        auto children = trayPanel.Children();
        for (uint32_t i = 0; i < children.Size(); ++i) {
            if (auto fe = children.GetAt(i).try_as<wux::FrameworkElement>()) {
                if (fe.Name() == kTaskbarBadgeElementName) {
                    return;
                }
            }
        }

        // Resolve the clock child if not provided
        wux::FrameworkElement anchorChild = clockBranchChild;
        if (!anchorChild) {
            for (uint32_t i = 0; i < children.Size(); ++i) {
                auto elem = children.GetAt(i);
                auto fe = elem.try_as<wux::FrameworkElement>();
                if (!fe) continue;
                auto nm = fe.Name();
                if (nm == L"NotificationCenterButton" ||
                    SubtreeContainsClass(elem, L"DateTimeIconContent", 8)) {
                    anchorChild = fe;
                    break;
                }
            }
        }

        // Build native WinUI 3 pill
        wuxc::Border pill;
        pill.Name(kTaskbarBadgeElementName);
        pill.CornerRadius(wux::CornerRadius{6, 6, 6, 6});
        pill.BorderThickness(wux::Thickness{1, 1, 1, 1});
        pill.Height(30.0);
        pill.Margin(wux::Thickness{4, 0, 6, 0});
        pill.Padding(wux::Thickness{11, 0, 11, 0});
        pill.VerticalAlignment(wux::VerticalAlignment::Center);
        pill.Visibility(wux::Visibility::Collapsed);

        wuxc::StackPanel sp;
        sp.Orientation(wuxc::Orientation::Horizontal);
        sp.Spacing(7.0);
        sp.VerticalAlignment(wux::VerticalAlignment::Center);

        wuxs::Ellipse dot;
        dot.Width(8.0);
        dot.Height(8.0);
        dot.VerticalAlignment(wux::VerticalAlignment::Center);
        dot.Fill(wuxm::SolidColorBrush(winrt::Windows::UI::Color{255, 108, 203, 95}));

        wuxc::TextBlock txt;
        txt.FontSize(12.0);
        txt.FontWeight(wut::FontWeights::SemiBold());
        txt.VerticalAlignment(wux::VerticalAlignment::Center);
        txt.Text(Loc(L"0 running", L"0 tiến trình"));

        sp.Children().Append(dot);
        sp.Children().Append(txt);
        pill.Child(sp);

        pill.PointerEntered([](auto const&, auto const&) {
            g_isHovered = true;
            UpdateBadgeVisualStyle();
        });
        pill.PointerExited([](auto const&, auto const&) {
            g_isHovered = false;
            UpdateBadgeVisualStyle();
        });
        pill.ActualThemeChanged([](auto const&, auto const&) {
            UpdateBadgeVisualStyle();
        });
        pill.Tapped([](auto const&, wuxi::TappedRoutedEventArgs const& args) {
            args.Handled(true);
            if (!g_shuttingDown.load()) OpenManagerFromTaskbarClick();
        });
        pill.RightTapped([](auto const&, wuxi::RightTappedRoutedEventArgs const& args) {
            args.Handled(true);
            ShowBadgeRightClickFlyout();
        });

        int insertedCol = -1;
        if (auto grid = trayPanel.try_as<wuxc::Grid>()) {
            int clockCol = anchorChild ? wuxc::Grid::GetColumn(anchorChild) : static_cast<int>(grid.ColumnDefinitions().Size());
            auto colDefs = grid.ColumnDefinitions();
            if (clockCol >= 0 && static_cast<uint32_t>(clockCol) <= colDefs.Size()) {
                wuxc::ColumnDefinition newCol;
                newCol.Width(wux::GridLengthHelper::Auto());
                colDefs.InsertAt(static_cast<uint32_t>(clockCol), newCol);

                for (uint32_t i = 0; i < children.Size(); ++i) {
                    if (auto fe = children.GetAt(i).try_as<wux::FrameworkElement>()) {
                        int col = wuxc::Grid::GetColumn(fe);
                        if (col >= clockCol) {
                            wuxc::Grid::SetColumn(fe, col + 1);
                        }
                    }
                }
                wuxc::Grid::SetColumn(pill, clockCol);
                children.Append(pill);
                insertedCol = clockCol;
            } else {
                children.Append(pill);
            }
        } else {
            uint32_t clockIdx = 0;
            if (anchorChild && children.IndexOf(anchorChild, clockIdx)) {
                children.InsertAt(clockIdx, pill);
            } else {
                children.Append(pill);
            }
        }

        g_parentPanel     = trayPanel;
        g_badgeRoot       = pill;
        g_badgeDot        = dot;
        g_badgeText       = txt;
        g_insertedGridCol = insertedCol;
        g_dispatcher      = pill.Dispatcher();
        g_badgeAttached.store(true);

        Wh_Log(L"Taskbar badge attached into SystemTrayFrameGrid (gridCol=%d)", insertedCol);

        wux::DispatcherTimer timer;
        timer.Interval(std::chrono::seconds(2));
        timer.Tick([](auto const&, auto const&) {
            RefreshBadgeOnUiThread();
        });
        timer.Start();
        g_timer = timer;

        RefreshBadgeOnUiThread();
    } catch (...) {
    }
}

void TryAttachFromSystemTrayFrame(void* pThis) {
    if (g_shuttingDown.load() || g_badgeAttached.load() || !pThis) return;
    try {
        wux::FrameworkElement frameElem{nullptr};
        HRESULT hr = reinterpret_cast<IUnknown*>(pThis)->QueryInterface(
            winrt::guid_of<wux::FrameworkElement>(),
            winrt::put_abi(frameElem));
        if (FAILED(hr) || !frameElem) return;

        auto gridFe = FindDescendantByName(frameElem, L"SystemTrayFrameGrid", 24);
        if (!gridFe) return;

        if (auto panel = gridFe.try_as<wuxc::Panel>()) {
            InjectBadgeIntoTrayPanel(panel, nullptr);
        }
    } catch (...) {
    }
}

void TryAttachFromClockElement(void* pThis) {
    if (g_shuttingDown.load() || g_badgeAttached.load() || !pThis) return;
    try {
        wux::FrameworkElement clockElem{nullptr};
        HRESULT hr = reinterpret_cast<IUnknown*>(pThis)->QueryInterface(
            winrt::guid_of<wux::FrameworkElement>(),
            winrt::put_abi(clockElem));
        if (FAILED(hr) || !clockElem) return;

        wux::DependencyObject cur = clockElem;
        for (int depth = 0; depth < 40 && cur; ++depth) {
            auto parent = wuxm::VisualTreeHelper::GetParent(cur);
            if (!parent) break;
            if (auto feParent = parent.try_as<wux::FrameworkElement>()) {
                if (feParent.Name() == L"SystemTrayFrameGrid") {
                    if (auto panel = feParent.try_as<wuxc::Panel>()) {
                        InjectBadgeIntoTrayPanel(panel, cur.try_as<wux::FrameworkElement>());
                    }
                    break;
                }
            }
            cur = parent;
        }
    } catch (...) {
    }
}

// ============================================================================
// Taskbar.View.dll Hooks (Architecture-Independent: works on x64 & ARM64)
// ============================================================================
using SystemTrayFrame_MeasureOverride_t = HRESULT(WINAPI*)(void* pThis, wf::Size availableSize, wf::Size* resultSize);
SystemTrayFrame_MeasureOverride_t SystemTrayFrame_MeasureOverride_Original = nullptr;

HRESULT WINAPI SystemTrayFrame_MeasureOverride_Hook(void* pThis, wf::Size availableSize, wf::Size* resultSize) {
    HRESULT ret = SystemTrayFrame_MeasureOverride_Original(pThis, availableSize, resultSize);
    if (!g_shuttingDown.load() && !g_badgeAttached.load()) {
        TryAttachFromSystemTrayFrame(pThis);
    }
    return ret;
}

using SystemTrayFrame_ArrangeOverride_t = HRESULT(WINAPI*)(void* pThis, wf::Size finalSize, wf::Size* resultSize);
SystemTrayFrame_ArrangeOverride_t SystemTrayFrame_ArrangeOverride_Original = nullptr;

HRESULT WINAPI SystemTrayFrame_ArrangeOverride_Hook(void* pThis, wf::Size finalSize, wf::Size* resultSize) {
    HRESULT ret = SystemTrayFrame_ArrangeOverride_Original(pThis, finalSize, resultSize);
    if (!g_shuttingDown.load() && !g_badgeAttached.load()) {
        TryAttachFromSystemTrayFrame(pThis);
    }
    return ret;
}

using DateTimeIconContent_OnApplyTemplate_t = HRESULT(WINAPI*)(void* pThis);
DateTimeIconContent_OnApplyTemplate_t DateTimeIconContent_OnApplyTemplate_Original = nullptr;

HRESULT WINAPI DateTimeIconContent_OnApplyTemplate_Hook(void* pThis) {
    HRESULT ret = DateTimeIconContent_OnApplyTemplate_Original(pThis);
    if (!g_shuttingDown.load() && !g_badgeAttached.load()) {
        TryAttachFromClockElement(pThis);
    }
    return ret;
}

bool HookTaskbarViewDllSymbols(HMODULE hModule, PCWSTR moduleLabel) {
    if (!hModule || g_taskbarViewHooked.exchange(true)) return true;

    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))",
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size * __ptr64) __ptr64)",
            },
            &SystemTrayFrame_MeasureOverride_Original,
            SystemTrayFrame_MeasureOverride_Hook,
            true,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::ArrangeOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))",
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::ArrangeOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size * __ptr64) __ptr64)",
            },
            &SystemTrayFrame_ArrangeOverride_Original,
            SystemTrayFrame_ArrangeOverride_Hook,
            true,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::DateTimeIconContent,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::OnApplyTemplate(void))",
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::DateTimeIconContent,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::OnApplyTemplate(void) __ptr64)",
                LR"(public: void __cdecl winrt::SystemTray::implementation::DateTimeIconContent::OnApplyTemplate(void))",
            },
            &DateTimeIconContent_OnApplyTemplate_Original,
            DateTimeIconContent_OnApplyTemplate_Hook,
            true,
        },
    };

    if (!WindhawkUtils::HookSymbols(hModule, hooks, ARRAYSIZE(hooks))) {
        g_taskbarViewHooked.store(false);
        return false;
    }

    Wh_Log(L"Hooked %s: Measure=%d Arrange=%d DateTime=%d",
           moduleLabel ? moduleLabel : L"(module)",
           SystemTrayFrame_MeasureOverride_Original != nullptr ? 1 : 0,
           SystemTrayFrame_ArrangeOverride_Original != nullptr ? 1 : 0,
           DateTimeIconContent_OnApplyTemplate_Original != nullptr ? 1 : 0);

    if (!SystemTrayFrame_MeasureOverride_Original &&
        !SystemTrayFrame_ArrangeOverride_Original &&
        !DateTimeIconContent_OnApplyTemplate_Original) {
        g_taskbarViewHooked.store(false);
        return false;
    }

    return true;
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    HMODULE hMod = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (hMod && lpLibFileName && !g_taskbarViewHooked.load()) {
        if (wcsstr(lpLibFileName, L"SystemTray.dll") != nullptr) {
            if (HookTaskbarViewDllSymbols(hMod, L"SystemTray.dll")) {
                Wh_ApplyHookOperations();
            }
        } else if (wcsstr(lpLibFileName, L"ExplorerExtensions.dll") != nullptr) {
            if (HookTaskbarViewDllSymbols(hMod, L"ExplorerExtensions.dll")) {
                Wh_ApplyHookOperations();
            }
        } else if (wcsstr(lpLibFileName, L"Taskbar.View.dll") != nullptr) {
            if (HookTaskbarViewDllSymbols(hMod, L"Taskbar.View.dll")) {
                Wh_ApplyHookOperations();
            }
        }
    }
    return hMod;
}

void LoadSettings() {
    g_hideWhenIdle.store(Wh_GetIntSetting(L"hideWhenIdle") != 0);
}

void NudgeWindowMeasure(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    RECT rc{};
    if (GetClientRect(hwnd, &rc) && rc.right > 0 && rc.bottom > 0) {
        PostMessageW(hwnd, WM_SIZE, SIZE_RESTORED, MAKELPARAM(rc.right, rc.bottom));
    }
}

void NudgeTaskbarLayout() {
    HWND hTaskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!hTaskbar) return;

    DWORD_PTR res = 0;
    SendMessageTimeoutW(
        hTaskbar, WM_SETTINGCHANGE, 0,
        reinterpret_cast<LPARAM>(L"TraySettings"),
        SMTO_ABORTIFHUNG | SMTO_NORMAL, 500, &res);

    // Trigger an immediate zero-resize MeasureOverride/ArrangeOverride pass on XAML Islands
    // so the badge attaches right away after compiling or toggling the mod without waiting.
    NudgeWindowMeasure(hTaskbar);

    HWND hTrayNotify = FindWindowExW(hTaskbar, nullptr, L"TrayNotifyWnd", nullptr);
    if (hTrayNotify) {
        NudgeWindowMeasure(hTrayNotify);
    }

    HWND hChild = nullptr;
    while ((hChild = FindWindowExW(hTaskbar, hChild, L"Windows.UI.Composition.DesktopWindowContentBridge", nullptr)) != nullptr) {
        NudgeWindowMeasure(hChild);
    }
}

} // namespace

BOOL Wh_ModInit() {
    g_shuttingDown.store(false);
    g_badgeAttached.store(false);
    g_taskbarViewHooked.store(false);
    g_loggedFirstSync = false;
    LoadSettings();

    bool hooked = false;
    // On Windows 11 26H2+ (Build 26300 / Taskbar.View.dll >= 2604), SystemTray lives in SystemTray.dll.
    const wchar_t* candidateDlls[] = {
        L"SystemTray.dll",
        L"ExplorerExtensions.dll",
        L"Taskbar.View.dll",
    };
    for (const wchar_t* dllName : candidateDlls) {
        if (HMODULE hMod = GetModuleHandleW(dllName)) {
            if (HookTaskbarViewDllSymbols(hMod, dllName)) {
                hooked = true;
                break;
            }
        }
    }
    if (!hooked) {
        Wh_SetFunctionHook(
            reinterpret_cast<void*>(LoadLibraryExW),
            reinterpret_cast<void*>(LoadLibraryExW_Hook),
            reinterpret_cast<void**>(&LoadLibraryExW_Original));
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_taskbarViewHooked.load() && !g_badgeAttached.load()) {
        NudgeTaskbarLayout();
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (g_dispatcher && g_badgeAttached.load()) {
        try {
            g_dispatcher.RunAsync(wuc::CoreDispatcherPriority::Normal, []() {
                RefreshBadgeOnUiThread();
            });
        } catch (...) {
        }
    }
}

void Wh_ModUninit() {
    g_shuttingDown.store(true);

    if (g_dispatcher && g_badgeAttached.load()) {
        HANDLE hDone = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        try {
            g_dispatcher.RunAsync(wuc::CoreDispatcherPriority::High, [hDone]() {
                RemoveBadgeOnUiThread();
                if (hDone) SetEvent(hDone);
            });
            if (hDone) {
                WaitForSingleObject(hDone, 1500);
            }
        } catch (...) {
        }
        if (hDone) CloseHandle(hDone);
    }
}
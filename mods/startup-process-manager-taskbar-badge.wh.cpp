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
#include <functional>
#include <optional>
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

// produce<> thunk: pThis is the IFrameworkElementOverrides interface pointer.
using DateTimeIconContent_OnApplyTemplate_t = HRESULT(WINAPI*)(void* pThis);
DateTimeIconContent_OnApplyTemplate_t DateTimeIconContent_OnApplyTemplate_Original = nullptr;

HRESULT WINAPI DateTimeIconContent_OnApplyTemplate_Hook(void* pThis) {
    HRESULT ret = DateTimeIconContent_OnApplyTemplate_Original(pThis);
    if (!g_shuttingDown.load() && !g_badgeAttached.load()) {
        TryAttachFromClockElement(pThis);
    }
    return ret;
}

// Implementation method: pThis is the C++ object; its IUnknown is the second pointer.
using DateTimeIconContentImpl_OnApplyTemplate_t = void(WINAPI*)(void* pThis);
DateTimeIconContentImpl_OnApplyTemplate_t DateTimeIconContentImpl_OnApplyTemplate_Original = nullptr;

void WINAPI DateTimeIconContentImpl_OnApplyTemplate_Hook(void* pThis) {
    DateTimeIconContentImpl_OnApplyTemplate_Original(pThis);
    if (!g_shuttingDown.load() && !g_badgeAttached.load() && pThis) {
        TryAttachFromClockElement(reinterpret_cast<IUnknown**>(pThis)[1]);
    }
}

bool HookTaskbarViewDllSymbols(HMODULE hModule, PCWSTR moduleLabel) {
    if (!hModule || g_taskbarViewHooked.exchange(true)) return true;

    // SystemTray.dll, ExplorerExtensions.dll, Taskbar.View.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))",
            },
            &SystemTrayFrame_MeasureOverride_Original,
            SystemTrayFrame_MeasureOverride_Hook,
            true,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::ArrangeOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))",
            },
            &SystemTrayFrame_ArrangeOverride_Original,
            SystemTrayFrame_ArrangeOverride_Hook,
            true,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::DateTimeIconContent,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::OnApplyTemplate(void))",
            },
            &DateTimeIconContent_OnApplyTemplate_Original,
            DateTimeIconContent_OnApplyTemplate_Hook,
            true,
        },
        {
            {
                LR"(public: void __cdecl winrt::SystemTray::implementation::DateTimeIconContent::OnApplyTemplate(void))",
            },
            &DateTimeIconContentImpl_OnApplyTemplate_Original,
            DateTimeIconContentImpl_OnApplyTemplate_Hook,
            true,
        },
    };

    if (!WindhawkUtils::HookSymbols(hModule, symbolHooks, ARRAYSIZE(symbolHooks))) {
        g_taskbarViewHooked.store(false);
        return false;
    }

    Wh_Log(L"Hooked %s: Measure=%d Arrange=%d DateTime=%d DateTimeImpl=%d",
           moduleLabel ? moduleLabel : L"(module)",
           SystemTrayFrame_MeasureOverride_Original != nullptr ? 1 : 0,
           SystemTrayFrame_ArrangeOverride_Original != nullptr ? 1 : 0,
           DateTimeIconContent_OnApplyTemplate_Original != nullptr ? 1 : 0,
           DateTimeIconContentImpl_OnApplyTemplate_Original != nullptr ? 1 : 0);

    if (!SystemTrayFrame_MeasureOverride_Original &&
        !SystemTrayFrame_ArrangeOverride_Original &&
        !DateTimeIconContent_OnApplyTemplate_Original &&
        !DateTimeIconContentImpl_OnApplyTemplate_Original) {
        g_taskbarViewHooked.store(false);
        return false;
    }

    return true;
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    HMODULE hMod = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (hMod && !g_taskbarViewHooked.load()) {
        const wchar_t* candidateDlls[] = {
            L"SystemTray.dll",
            L"ExplorerExtensions.dll",
            L"Taskbar.View.dll",
        };
        for (const wchar_t* dllName : candidateDlls) {
            if (hMod == GetModuleHandleW(dllName)) {
                if (HookTaskbarViewDllSymbols(hMod, dllName)) {
                    Wh_ApplyHookOperations();
                }
                break;
            }
        }
    }
    return hMod;
}

void LoadSettings() {
    g_hideWhenIdle.store(Wh_GetIntSetting(L"hideWhenIdle") != 0);
}

// ============================================================================
// Direct Taskbar XAML Root Attachment (official Windhawk pattern: works
// immediately on hot-reload without restarting explorer.exe, including Win11 26H2)
// ============================================================================
std::atomic<bool> g_taskbarDllHooked{false};

void* CTaskBand_ITaskListWndSite_vftable = nullptr;
using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;
void* TaskbarHost_FrameHeight_Original = nullptr;
using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original = nullptr;
using TrayUI_StartTaskbar_t = void(WINAPI*)(void* pThis);
TrayUI_StartTaskbar_t TrayUI_StartTaskbar_Original = nullptr;

// Only accessed on the taskbar UI thread; released in Wh_ModBeforeUninit.
[[clang::no_destroy]] std::optional<wux::FrameworkElement::LayoutUpdated_revoker> g_trayAddedRevoker;

HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD dwProcessId = 0;
            WCHAR className[32] = {};
            if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
                dwProcessId == GetCurrentProcessId() &&
                GetClassNameW(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));
    return hTaskbarWnd;
}

wux::FrameworkElement EnumChildElements(
    const wux::FrameworkElement& element,
    std::function<bool(wux::FrameworkElement)> enumCallback) {
    int childrenCount = wuxm::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < childrenCount; ++i) {
        auto child = wuxm::VisualTreeHelper::GetChild(element, i)
                         .try_as<wux::FrameworkElement>();
        if (!child) continue;
        if (enumCallback(child)) {
            return child;
        }
    }
    return nullptr;
}

wux::FrameworkElement FindChildByName(const wux::FrameworkElement& element, PCWSTR name) {
    return EnumChildElements(element, [name](wux::FrameworkElement child) {
        return child.Name() == name;
    });
}

wux::FrameworkElement FindChildByClassName(const wux::FrameworkElement& element, PCWSTR className) {
    return EnumChildElements(element, [className](wux::FrameworkElement child) {
        return winrt::get_class_name(child) == className;
    });
}

// On Win11 26H2+ (Build 26300), the XAML root content is Taskbar.TaskbarFrame
// and SystemTray.SystemTrayFrame is an item inside TaskbarFrameRepeater.
wux::FrameworkElement FindSystemTrayFrame(const wux::FrameworkElement& xamlRootContent) {
    if (!xamlRootContent) return nullptr;

    if (winrt::get_class_name(xamlRootContent) != L"Taskbar.TaskbarFrame") {
        return FindChildByClassName(xamlRootContent, L"SystemTray.SystemTrayFrame");
    }

    wux::FrameworkElement child = xamlRootContent;
    if (!(child = FindChildByName(child, L"RootGrid")) ||
        !(child = FindChildByName(child, L"TaskbarFrameRepeater"))) {
        return nullptr;
    }

    wux::FrameworkElement systemTrayFrame = nullptr;
    EnumChildElements(child, [&systemTrayFrame](wux::FrameworkElement item) {
        if (winrt::get_class_name(item) != L"Taskbar.TaskbarExtensionElement") {
            return false;
        }
        auto extensionElement = item.try_as<wuxc::ContentControl>();
        auto content = extensionElement
            ? extensionElement.Content().try_as<wux::FrameworkElement>()
            : nullptr;
        if (!content || winrt::get_class_name(content) != L"SystemTray.SystemTrayFrame") {
            return false;
        }
        systemTrayFrame = content;
        return true;
    });
    return systemTrayFrame;
}

wux::XamlRoot XamlRootFromTaskbarHostSharedPtr(void* taskbarHostSharedPtr[2]) {
    if (!taskbarHostSharedPtr[0] && !taskbarHostSharedPtr[1]) {
        return nullptr;
    }

    size_t taskbarElementIUnknownOffset = 0x10;
#if defined(_M_X64)
    {
        // 48:83EC 28 | sub rsp,28
        // 48:83C1 48 | add rcx,48
        const BYTE* b = reinterpret_cast<const BYTE*>(TaskbarHost_FrameHeight_Original);
        if (b && b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
            b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
            taskbarElementIUnknownOffset = b[7];
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight prologue");
        }
    }
#elif defined(_M_ARM64)
    {
        const DWORD* p = reinterpret_cast<const DWORD*>(TaskbarHost_FrameHeight_Original);
        if (p && p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
            p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
            taskbarElementIUnknownOffset = (p[3] >> 12) & 0xFF;
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight prologue");
        }
    }
#endif

    wux::XamlRoot result = nullptr;
    if (taskbarHostSharedPtr[0]) {
        auto* taskbarElementIUnknown = *reinterpret_cast<IUnknown**>(
            reinterpret_cast<BYTE*>(taskbarHostSharedPtr[0]) + taskbarElementIUnknownOffset);
        if (taskbarElementIUnknown) {
            wux::FrameworkElement taskbarElement = nullptr;
            if (SUCCEEDED(taskbarElementIUnknown->QueryInterface(
                    winrt::guid_of<wux::FrameworkElement>(),
                    winrt::put_abi(taskbarElement))) &&
                taskbarElement) {
                result = taskbarElement.XamlRoot();
            }
        }
    }

    if (taskbarHostSharedPtr[1] && std__Ref_count_base__Decref_Original) {
        std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
    }
    return result;
}

wux::XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    if (!g_taskbarDllHooked.load() || !hTaskbarWnd) return nullptr;

    HWND hTaskSwWnd = reinterpret_cast<HWND>(GetPropW(hTaskbarWnd, L"TaskbandHWND"));
    if (!hTaskSwWnd) return nullptr;

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtrW(hTaskSwWnd, 0));
    if (!taskBand) return nullptr;

    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *reinterpret_cast<void**>(taskBandForTaskListWndSite) != CTaskBand_ITaskListWndSite_vftable; ++i) {
        if (i == 20) return nullptr;
        taskBandForTaskListWndSite = reinterpret_cast<void**>(taskBandForTaskListWndSite) + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite, taskbarHostSharedPtr);
    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);

bool RunFromWindowThread(HWND hWnd, RunFromWindowThreadProc_t proc, void* procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        void* procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) return false;

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    auto* param = reinterpret_cast<RUN_FROM_WINDOW_THREAD_PARAM*>(cwp->lParam);
                    param->proc(param->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr,
        dwThreadId);
    if (!hook) return false;

    RUN_FROM_WINDOW_THREAD_PARAM param{proc, procParam};
    SendMessageW(hWnd, runFromWindowThreadRegisteredMsg, 0, reinterpret_cast<LPARAM>(&param));
    UnhookWindowsHookEx(hook);
    return true;
}

bool TryAttachFromXamlRoot(const wux::XamlRoot& xamlRoot) {
    if (g_shuttingDown.load() || g_badgeAttached.load() || !xamlRoot) return false;
    try {
        auto xamlRootContent = xamlRoot.Content().try_as<wux::FrameworkElement>();
        if (!xamlRootContent) return false;

        auto systemTrayFrame = FindSystemTrayFrame(xamlRootContent);
        if (!systemTrayFrame) {
            return false;
        }

        auto gridFe = FindDescendantByName(systemTrayFrame, L"SystemTrayFrameGrid", 24);
        if (!gridFe) {
            Wh_Log(L"SystemTrayFrame found, waiting for SystemTrayFrameGrid");
            return false;
        }

        if (auto panel = gridFe.try_as<wuxc::Panel>()) {
            InjectBadgeIntoTrayPanel(panel, nullptr);
            return g_badgeAttached.load();
        }
    } catch (...) {
    }
    return false;
}

void AttachWhenTrayAdded(const wux::XamlRoot& xamlRoot) {
    if (g_shuttingDown.load() || g_badgeAttached.load() || !xamlRoot) return;
    try {
        auto taskbarFrame = xamlRoot.Content().try_as<wux::FrameworkElement>();
        if (!taskbarFrame || winrt::get_class_name(taskbarFrame) != L"Taskbar.TaskbarFrame") {
            return;
        }
        g_trayAddedRevoker.reset();
        auto weakFrame = winrt::make_weak(taskbarFrame);
        g_trayAddedRevoker = taskbarFrame.LayoutUpdated(
            winrt::auto_revoke,
            [weakFrame](wf::IInspectable const&, wf::IInspectable const&) {
                if (g_shuttingDown.load() || g_badgeAttached.load()) {
                    g_trayAddedRevoker.reset();
                    return;
                }
                auto frame = weakFrame.get();
                if (!frame) {
                    g_trayAddedRevoker.reset();
                    return;
                }
                try {
                    if (TryAttachFromXamlRoot(frame.XamlRoot())) {
                        g_trayAddedRevoker.reset();
                    }
                } catch (...) {
                }
            });
    } catch (...) {
    }
}

void TryAttachFromTaskbarThread() {
    if (g_shuttingDown.load() || g_badgeAttached.load()) return;

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) return;

    wux::XamlRoot xamlRoot = GetTaskbarXamlRoot(hTaskbarWnd);
    if (!xamlRoot) {
        Wh_Log(L"GetTaskbarXamlRoot returned null (will wait for SystemTray hook)");
        return;
    }

    if (!TryAttachFromXamlRoot(xamlRoot)) {
        AttachWhenTrayAdded(xamlRoot);
    }
}

void WINAPI TrayUI_StartTaskbar_Hook(void* pThis) {
    TrayUI_StartTaskbar_Original(pThis);
    if (g_shuttingDown.load()) return;
    if (g_badgeAttached.load()) {
        // The taskbar was rebuilt; the old badge went away with the old tree.
        g_trayAddedRevoker.reset();
        RemoveBadgeOnUiThread();
    }
    TryAttachFromTaskbarThread();
}

bool HookTaskbarDllSymbols() {
    HMODULE module = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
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
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
        {
            {LR"(public: virtual void __cdecl TrayUI::StartTaskbar(void))"},
            &TrayUI_StartTaskbar_Original,
            TrayUI_StartTaskbar_Hook,
        },
    };

    if (!WindhawkUtils::HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"taskbar.dll HookSymbols failed (falling back to SystemTray hooks)");
        return false;
    }

    g_taskbarDllHooked.store(true);
    Wh_Log(L"Hooked taskbar.dll successfully");
    return true;
}

void NudgeWindowMeasure(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    RECT rc{};
    if (GetWindowRect(hwnd, &rc)) {
        int w = rc.right - rc.left;
        int h = rc.bottom - rc.top;
        if (w > 4 && h > 4) {
            constexpr UINT kFlags = SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS;
            SetWindowPos(hwnd, nullptr, 0, 0, w - 1, h, kFlags);
            SetWindowPos(hwnd, nullptr, 0, 0, w, h, kFlags);
        }
    }
}

BOOL CALLBACK NudgeBridgeChildProc(HWND hChild, LPARAM) {
    wchar_t cls[96] = {};
    if (GetClassNameW(hChild, cls, ARRAYSIZE(cls)) > 0) {
        if (wcscmp(cls, L"Windows.UI.Composition.DesktopWindowContentBridge") == 0 ||
            wcscmp(cls, L"TrayNotifyWnd") == 0) {
            NudgeWindowMeasure(hChild);
        }
    }
    return TRUE;
}

void NudgeTaskbarLayout() {
    HWND hTaskbar = FindCurrentProcessTaskbarWnd();
    if (!hTaskbar) return;
    EnumChildWindows(hTaskbar, NudgeBridgeChildProc, 0);
}

} // namespace

BOOL Wh_ModInit() {
    g_shuttingDown.store(false);
    g_badgeAttached.store(false);
    g_taskbarViewHooked.store(false);
    g_taskbarDllHooked.store(false);
    g_loggedFirstSync = false;
    LoadSettings();

    // Primary: hook taskbar.dll to attach immediately via TaskbarHost XamlRoot on hot-reload
    HookTaskbarDllSymbols();

    // Secondary fallback: hook SystemTray / Taskbar.View for builds with separate TrayNotifyWnd XAML island
    bool hooked = false;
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
        HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
        if (kernelBase) {
            auto pLoadLibraryExW = reinterpret_cast<decltype(&LoadLibraryExW)>(
                GetProcAddress(kernelBase, "LoadLibraryExW"));
            if (pLoadLibraryExW) {
                WindhawkUtils::SetFunctionHook(
                    pLoadLibraryExW, LoadLibraryExW_Hook, &LoadLibraryExW_Original);
            }
        }
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd && g_taskbarDllHooked.load()) {
        RunFromWindowThread(
            hTaskbarWnd,
            [](void*) {
                TryAttachFromTaskbarThread();
            },
            nullptr);
    }

    if (g_taskbarViewHooked.load() && !g_badgeAttached.load()) {
        NudgeTaskbarLayout();
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd && g_badgeAttached.load()) {
        RunFromWindowThread(
            hTaskbarWnd,
            [](void*) {
                RefreshBadgeOnUiThread();
            },
            nullptr);
    }
}

void Wh_ModBeforeUninit() {
    g_shuttingDown.store(true);

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd) {
        RunFromWindowThread(
            hTaskbarWnd,
            [](void*) {
                g_trayAddedRevoker.reset();
                RemoveBadgeOnUiThread();
            },
            nullptr);
    }
}

void Wh_ModUninit() {
    g_shuttingDown.store(true);
}

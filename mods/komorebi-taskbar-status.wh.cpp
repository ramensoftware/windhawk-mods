// ==WindhawkMod==
// @id              komorebi-taskbar-status
// @name            Komorebi Taskbar Status
// @description     Native Windows 11 taskbar widget for Komorebi workspaces, tiling layouts, and an interactive Acrylic layout picker modal
// @version         1.0.0
// @author          kennedcandido
// @github          https://github.com/kennedcandido
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Komorebi Taskbar Status

Brings live [Komorebi](https://github.com/LGUG2Z/komorebi) workspace indicators
and tiling layout controls **directly into the native Windows 11 taskbar** — no
third-party status bar or extra overlay window required.

Built with native Windows 11 XAML (`Taskbar.View.dll` / `taskbar.dll`) and
event-driven Win32 Named Pipes (`komorebic subscribe-pipe`), it blends naturally
with both stock Windows 11 and **Windows 11 Taskbar Styler** themes.

![Komorebi Taskbar Status on Windows 11 taskbar](https://i.imgur.com/mEuvgTA.png)

![Komorebi Taskbar Status Acrylic layout picker modal](https://i.imgur.com/pljNfqv.png)

## Highlights
- **Native Windows 11 Fluent Design:** Renders inside the taskbar's XAML tree
  with `Segoe UI Variable Text`, Fluent hover states, automatic light/dark mode,
  Windows accent color sync, and automatic sizing for compact or resized
  taskbars.
- **Taskbar Styler Theme Sync:** Automatically samples the taskbar's live
  surface tint, Acrylic opacity, and border stroke so the pill and layout modal
  match your active *Windows 11 Taskbar Styler* theme.
- **Interactive Acrylic Layout Picker Modal:** Click the layout badge (`BSP`,
  `Rows`, `Float`, `Monocle`, `Paused`, etc.) to open a floating Windows 11
  Acrylic modal above that monitor's pill with a 3×3 visual grid of all 9
  Komorebi layouts (`BSP`, `Columns`, `Rows`, `VerticalStack`,
  `HorizontalStack`, `Grid`, `Ultrawide`, `RightMain`, `Scrolling`) plus quick
  toggles for **Monocle**, **Float**, and **Pause / Resume**.
- **Per-Monitor Multi-Monitor Support:** Maps `Shell_TrayWnd` and every
  `Shell_SecondaryTrayWnd` directly to its own Komorebi monitor (`perMonitor`,
  `focusedMonitor`, or `primaryOnly`), switching workspaces and layouts on that
  monitor without stealing focus.
- **Flexible Positioning & Workspace Formats:**
  - Automatically clears the Windows System Tray (Wi-Fi, hidden icons, clock)
    when aligned to the right.
  - Supports **Names**, **Numbered**, **Minimal Dots**, and **Compact (`1/5`)**
    workspace formats.
  - Hides the workspace list automatically on single-workspace monitors while
    keeping the tiling layout badge visible (configurable).
- **Optional Monitor Focus Follows Mouse:** Disabled by default. When enabled,
  checks cursor position every 80 ms while connected to focus the Komorebi
  monitor under the cursor (including empty desktop areas and taskbars) so
  workspace hotkeys work without clicking first.
- **Event-Driven Updates:** Loads initial state via `komorebic state`, listens
  to real-time `komorebic subscribe-pipe` updates with burst coalescing, uses
  exponential backoff while Komorebi is offline, and runs CLI actions
  asynchronously off the UI thread.

## Notes on Placement
The widget overlays `Grid#RootGrid` without reserving taskbar space. On a stock
Windows 11 taskbar with centered icons, the default **Left** position may cover
the Widgets button (adjust **Horizontal offset** or switch to **Right** to sit
next to the System Tray).

## Requirements
- **Windows 11** (`x86-64`)
- **[Komorebi](https://github.com/LGUG2Z/komorebi)** running with
  `komorebic.exe` in your `PATH` (or configured under **Behavior & Komorebi**
  in mod settings)

## Tip for Windows 11 Taskbar Styler Users
The widget container is named `Border#KomorebiTaskbarStatusRoot` inside
`Grid#RootGrid`, allowing optional fine-tuning directly from custom Taskbar
Styler rules if desired.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- placement:
  - position: left
    $name: Taskbar position
    $description: Horizontal alignment of the Komorebi widget inside the taskbar
    $options:
    - left: Left
    - center: Center
    - right: Right
  - horizontalOffset: 12
    $name: Horizontal offset (px)
    $description: Margin from the aligned edge (when Right, automatically clears the System Tray; when Center, shifts right)
  - multiMonitorMode: perMonitor
    $name: Multi-monitor mode
    $description: Controls how the widget behaves across multiple monitors
    $options:
    - perMonitor: Per-monitor (each taskbar shows its own monitor)
    - focusedMonitor: Focused monitor (all taskbars mirror the active monitor)
    - primaryOnly: Primary monitor only
  $name: Position & Multi-Monitor
  $description: Where the widget sits on the taskbar and how it behaves across monitors

- display:
  - workspaceFormat: names
    $name: Workspace format
    $description: How workspaces are displayed
    $options:
    - names: Workspace names from Komorebi (fallback to numbers)
    - numbered: Numbered list (1 2 3 ...)
    - dots: Minimal dots (accent dot for active, subtle dots for others)
    - compact: Compact counter (e.g. 1/5)
    - hidden: Hidden
  - singleWorkspaceBehavior: hideWorkspaces
    $name: Single workspace behavior
    $description: What to display when a monitor has only 1 workspace
    $options:
    - hideWorkspaces: Hide workspace list, keep tiling layout
    - hideAll: Hide entire widget
    - alwaysShow: Always show workspaces and layout
  - hideEmptyWorkspaces: false
    $name: Hide empty inactive workspaces
    $description: Only display the active workspace and workspaces that contain windows
  - layoutFormat: full
    $name: Tiling layout format
    $description: How the current tiling mode is displayed
    $options:
    - full: Full name (e.g. BSP, VerticalStack, Monocle, Float)
    - abbreviated: Abbreviated (e.g. BSP, VSTK, MON, FLT)
    - hidden: Hidden
  - hideWhenDisconnected: false
    $name: Hide when Komorebi is not running
    $description: Hide the widget instead of showing an offline indicator when disconnected
  $name: Display & Workspaces
  $description: Configure how workspaces and tiling layouts are formatted

- appearance:
  - widgetStyle: pill
    $name: Visual style
    $description: Container style for the taskbar widget
    $options:
    - pill: Pill (rounded translucent background)
    - outlined: Outlined (subtle border only)
    - minimal: Minimal (transparent background)
  - syncTaskbarTheme: true
    $name: Sync with taskbar / Taskbar Styler theme
    $description: Inherit tint, Acrylic, and border colors from the Windows 11 taskbar (including Windows 11 Taskbar Styler themes)
  - accentColor: auto
    $name: Active workspace accent color
    $description: Use "auto" to follow Windows 11 accent color, or a hex color (#RRGGBB / #AARRGGBB)
  - fontSize: 12
    $name: Font size
    $description: Text size in pixels (recommended 11 to 14)
  $name: Appearance & Theme
  $description: Visual style, theme synchronization, colors, and typography

- behavior:
  - enableInteractivity: true
    $name: Enable click, modal & scroll interactivity
    $description: Click workspaces to focus, click layout to open the layout picker modal, scroll wheel to switch workspaces
  - monitorFocusFollowsMouse: false
    $name: Monitor focus follows mouse
    $description: Automatically focus the Komorebi monitor under the cursor when moving across monitors (including empty desktop and taskbar) so workspace shortcuts work without clicking first
  - komorebicPath: komorebic.exe
    $name: komorebic executable path
    $description: Executable name in PATH or full path to komorebic.exe
  $name: Behavior & Komorebi
  $description: Mouse interactions, automatic monitor focus, and Komorebi CLI path
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <unknwn.h>

#undef GetCurrentTime

#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwctype>
#include <limits>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

namespace {

using namespace winrt::Windows::Data::Json;
using namespace winrt::Windows::Foundation;
using namespace winrt::Windows::UI;
using namespace winrt::Windows::UI::Core;
using namespace winrt::Windows::UI::Text;
using namespace winrt::Windows::UI::ViewManagement;
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Controls::Primitives;
using namespace winrt::Windows::UI::Xaml::Input;
using namespace winrt::Windows::UI::Xaml::Media;

constexpr wchar_t kWidgetName[] = L"KomorebiTaskbarStatusRoot";

enum class MultiMonitorMode {
    PerMonitor,
    FocusedMonitor,
    PrimaryOnly,
};

enum class SingleWorkspaceBehavior {
    HideWorkspaces,
    HideAll,
    AlwaysShow,
};

enum class Position {
    Left,
    Center,
    Right,
};

enum class WorkspaceFormat {
    Names,
    Numbered,
    Dots,
    Compact,
    Hidden,
};

enum class LayoutFormat {
    Full,
    Abbreviated,
    Hidden,
};

enum class WidgetStyle {
    Pill,
    Outlined,
    Minimal,
};

struct ModSettings {
    MultiMonitorMode multiMonitorMode = MultiMonitorMode::PerMonitor;
    SingleWorkspaceBehavior singleWorkspaceBehavior = SingleWorkspaceBehavior::HideWorkspaces;
    bool hideEmptyWorkspaces = false;
    Position position = Position::Left;
    int horizontalOffset = 12;
    WorkspaceFormat workspaceFormat = WorkspaceFormat::Names;
    LayoutFormat layoutFormat = LayoutFormat::Full;
    WidgetStyle widgetStyle = WidgetStyle::Pill;
    bool useSystemAccent = true;
    Color accentColor{255, 0, 120, 212};
    bool syncTaskbarTheme = true;
    double fontSize = 12.0;
    bool enableInteractivity = true;
    bool monitorFocusFollowsMouse = false;
    bool hideWhenDisconnected = false;
    std::wstring komorebicPath = L"komorebic.exe";
};

struct WorkspaceInfo {
    std::wstring name;
    bool hasWindows = false;

    bool operator==(const WorkspaceInfo&) const = default;
};

struct MonitorState {
    uint64_t id = 0; // Matches Win32 HMONITOR value
    std::wstring name;
    int left = 0;
    int top = 0;
    int right = 0;
    int bottom = 0;
    bool hasRect = false;
    bool isMonocle = false;
    bool isFloating = false;
    int focusedWorkspaceIndex = 0;
    std::wstring layout = L"BSP";
    std::vector<WorkspaceInfo> workspaces;

    bool operator==(const MonitorState&) const = default;
};

struct KomorebiState {
    bool connected = false;
    bool isPaused = false;
    int focusedMonitorIndex = 0;
    std::vector<MonitorState> monitors;

    bool operator==(const KomorebiState&) const = default;
};

struct TaskbarThemePalette {
    bool isLight = false;
    bool syncedFromTaskbar = false;
    Color accent{255, 0, 120, 212};
    Color accentText{255, 255, 255, 255};
    Color textPrimary{255, 243, 243, 243};
    Color textSecondary{204, 243, 243, 243};
    Color textMuted{148, 243, 243, 243};
    Color pillBg{26, 255, 255, 255};
    Color pillStroke{36, 255, 255, 255};
    Color hoverBg{32, 255, 255, 255};
    Color divider{40, 255, 255, 255};
    Color occupiedDot{190, 243, 243, 243};
    Color modalTint{255, 28, 28, 32};
    double modalTintOpacity = 0.78;
    Color modalFallback{242, 28, 28, 32};
    Color modalStroke{42, 255, 255, 255};
    Color tileBg{14, 255, 255, 255};
    Color tileHoverBg{28, 255, 255, 255};
    Color tileBorder{22, 255, 255, 255};
    Color tileHoverBorder{56, 255, 255, 255};
    Color chipBg{20, 255, 255, 255};
    Color chipHoverBg{36, 255, 255, 255};
};

struct TaskbarWidgetInstance {
    void* frameIdentity = nullptr;
    void* rawThis = nullptr;
    HMONITOR hMonitor = nullptr;
    bool isPrimary = true;
    bool monitorResolved = false;
    bool paletteValid = false;
    TaskbarThemePalette cachedPalette;
    bool hasRendered = false;
    bool lastConnected = false;
    bool lastPaused = false;
    uint64_t lastSettingsGen = 0;
    std::optional<MonitorState> lastMonitorState;
    winrt::weak_ref<FrameworkElement> taskbarFrame;
    winrt::weak_ref<FrameworkElement> systemTrayFrame;
    winrt::weak_ref<Grid> rootGrid;
    winrt::weak_ref<Border> pillBorder;
    winrt::weak_ref<StackPanel> contentPanel;
    winrt::weak_ref<CoreDispatcher> dispatcher;
    winrt::weak_ref<Flyout> activeFlyout;
    bool flyoutOpen = false;
    ULONGLONG lastFlyoutClosedTick = 0;
    winrt::event_token flyoutClosingToken{};
    winrt::event_token flyoutClosedToken{};
    winrt::event_token wheelToken{};
    winrt::event_token enteredToken{};
    winrt::event_token loadedToken{};
    winrt::event_token themeChangedToken{};
    winrt::event_token sizeChangedToken{};
    winrt::event_token traySizeChangedToken{};
};

// Global state
std::mutex g_settingsMutex;
ModSettings g_settings;
std::atomic<uint64_t> g_settingsGen{1};

std::mutex g_stateMutex;
KomorebiState g_komorebiState;

std::mutex g_widgetsMutex;
std::vector<TaskbarWidgetInstance> g_widgets;

// Lock-free fast-path table of already-attached TaskbarFrame raw pointers
constexpr size_t kMaxFastFrames = 8;
std::array<std::atomic<void*>, kMaxFastFrames> g_knownFrameThis{};

std::atomic<bool> g_unloading{false};
std::atomic<bool> g_taskbarViewHooked{false};
std::atomic<bool> g_taskbarDllSymbolsReady{false};

HANDLE g_stopEvent = nullptr;
HANDLE g_settingsChangedEvent = nullptr;

// Avoid std::terminate() if explorer.exe exits without calling Wh_ModBeforeUninit
[[clang::no_destroy]] std::optional<std::thread> g_pipeThread;

// Win32 thread pool cleanup group for guaranteed callback drain on unload
TP_CALLBACK_ENVIRON g_tpEnv{};
PTP_CLEANUP_GROUP g_tpCleanupGroup = nullptr;
std::atomic<bool> g_tpInitialized{false};

// taskbar.dll symbols for deterministic HWND -> XamlRoot mapping
void* CTaskBand_ITaskListWndSite_vftable = nullptr;
void* CSecondaryTaskBand_ITaskListWndSite_vftable = nullptr;
using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;
void* TaskbarHost_FrameHeight_Original = nullptr;
using CSecondaryTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original = nullptr;
using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original = nullptr;

// Forward declarations
void ScheduleUiRefreshAll(bool forceRebuild = false);
void UpdateWidgetInstanceOnUiThread(void* frameIdentity, bool forceRebuild = false, bool refreshTheme = false);
void RemoveWidgetInstanceOnUiThread(TaskbarWidgetInstance& inst);
bool ParseKomorebiJsonLine(std::string_view utf8Line, KomorebiState& outState);
int ResolveMonitorIndex(const KomorebiState& state, HMONITOR hMonitor, MultiMonitorMode mode);
FrameworkElement FindChildByName(const DependencyObject& parent, std::wstring_view targetName);
FrameworkElement FindChildByClassName(const DependencyObject& parent, std::wstring_view targetClass);
bool IsDarkColor(Color c);

bool EqualsIgnoreCase(std::wstring_view a, std::wstring_view b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (size_t i = 0; i < a.size(); ++i) {
        if (std::towlower(a[i]) != std::towlower(b[i])) {
            return false;
        }
    }
    return true;
}

void RegisterKnownFrameThis(void* rawThis) {
    if (!rawThis) {
        return;
    }
    for (auto& slot : g_knownFrameThis) {
        if (slot.load(std::memory_order_relaxed) == rawThis) {
            return;
        }
    }
    for (auto& slot : g_knownFrameThis) {
        void* expected = nullptr;
        if (slot.compare_exchange_strong(expected, rawThis, std::memory_order_release, std::memory_order_relaxed)) {
            return;
        }
    }
}

void UnregisterKnownFrameThis(void* rawThis) {
    if (!rawThis) {
        return;
    }
    for (auto& slot : g_knownFrameThis) {
        if (slot.load(std::memory_order_relaxed) == rawThis) {
            slot.store(nullptr, std::memory_order_release);
        }
    }
}

void ClearAllKnownFrameThis() {
    for (auto& slot : g_knownFrameThis) {
        slot.store(nullptr, std::memory_order_release);
    }
}

bool IsKnownFrameThis(void* rawThis) {
    for (const auto& slot : g_knownFrameThis) {
        if (slot.load(std::memory_order_acquire) == rawThis) {
            return true;
        }
    }
    return false;
}

// -----------------------------------------------------------------------------
// Settings helpers
// -----------------------------------------------------------------------------

Color ParseHexColor(std::wstring_view hex, Color fallback) {
    if (!hex.empty() && hex.front() == L'#') {
        hex.remove_prefix(1);
    }

    auto parseByte = [](std::wstring_view s, uint8_t& out) -> bool {
        if (s.size() != 2) {
            return false;
        }
        uint8_t val = 0;
        for (wchar_t ch : s) {
            val <<= 4;
            if (ch >= L'0' && ch <= L'9') {
                val |= static_cast<uint8_t>(ch - L'0');
            } else if (ch >= L'a' && ch <= L'f') {
                val |= static_cast<uint8_t>(ch - L'a' + 10);
            } else if (ch >= L'A' && ch <= L'F') {
                val |= static_cast<uint8_t>(ch - L'A' + 10);
            } else {
                return false;
            }
        }
        out = val;
        return true;
    };

    uint8_t a = 255, r = 0, g = 0, b = 0;
    if (hex.size() == 6) {
        if (parseByte(hex.substr(0, 2), r) &&
            parseByte(hex.substr(2, 2), g) &&
            parseByte(hex.substr(4, 2), b)) {
            return Color{a, r, g, b};
        }
    } else if (hex.size() == 8) {
        if (parseByte(hex.substr(0, 2), a) &&
            parseByte(hex.substr(2, 2), r) &&
            parseByte(hex.substr(4, 2), g) &&
            parseByte(hex.substr(6, 2), b)) {
            return Color{a, r, g, b};
        }
    }
    return fallback;
}

void LoadSettings() {
    ModSettings next;

    // Position & Multi-Monitor
    auto posStr = WindhawkUtils::StringSetting::make(L"placement.position");
    if (std::wstring_view(posStr.get()) == L"center") {
        next.position = Position::Center;
    } else if (std::wstring_view(posStr.get()) == L"right") {
        next.position = Position::Right;
    } else {
        next.position = Position::Left;
    }

    next.horizontalOffset = std::clamp(Wh_GetIntSetting(L"placement.horizontalOffset"), 0, 2000);

    auto mmStr = WindhawkUtils::StringSetting::make(L"placement.multiMonitorMode");
    if (std::wstring_view(mmStr.get()) == L"focusedMonitor") {
        next.multiMonitorMode = MultiMonitorMode::FocusedMonitor;
    } else if (std::wstring_view(mmStr.get()) == L"primaryOnly") {
        next.multiMonitorMode = MultiMonitorMode::PrimaryOnly;
    } else {
        next.multiMonitorMode = MultiMonitorMode::PerMonitor;
    }

    // Display & Workspaces
    auto wsFmt = WindhawkUtils::StringSetting::make(L"display.workspaceFormat");
    if (std::wstring_view(wsFmt.get()) == L"numbered") {
        next.workspaceFormat = WorkspaceFormat::Numbered;
    } else if (std::wstring_view(wsFmt.get()) == L"dots") {
        next.workspaceFormat = WorkspaceFormat::Dots;
    } else if (std::wstring_view(wsFmt.get()) == L"compact") {
        next.workspaceFormat = WorkspaceFormat::Compact;
    } else if (std::wstring_view(wsFmt.get()) == L"hidden") {
        next.workspaceFormat = WorkspaceFormat::Hidden;
    } else {
        next.workspaceFormat = WorkspaceFormat::Names;
    }

    auto singleWsStr = WindhawkUtils::StringSetting::make(L"display.singleWorkspaceBehavior");
    if (std::wstring_view(singleWsStr.get()) == L"hideAll") {
        next.singleWorkspaceBehavior = SingleWorkspaceBehavior::HideAll;
    } else if (std::wstring_view(singleWsStr.get()) == L"alwaysShow") {
        next.singleWorkspaceBehavior = SingleWorkspaceBehavior::AlwaysShow;
    } else {
        next.singleWorkspaceBehavior = SingleWorkspaceBehavior::HideWorkspaces;
    }

    next.hideEmptyWorkspaces = Wh_GetIntSetting(L"display.hideEmptyWorkspaces") != 0;

    auto layoutFmt = WindhawkUtils::StringSetting::make(L"display.layoutFormat");
    if (std::wstring_view(layoutFmt.get()) == L"abbreviated") {
        next.layoutFormat = LayoutFormat::Abbreviated;
    } else if (std::wstring_view(layoutFmt.get()) == L"hidden") {
        next.layoutFormat = LayoutFormat::Hidden;
    } else {
        next.layoutFormat = LayoutFormat::Full;
    }

    next.hideWhenDisconnected = Wh_GetIntSetting(L"display.hideWhenDisconnected") != 0;

    // Appearance & Theme
    auto styleStr = WindhawkUtils::StringSetting::make(L"appearance.widgetStyle");
    if (std::wstring_view(styleStr.get()) == L"outlined") {
        next.widgetStyle = WidgetStyle::Outlined;
    } else if (std::wstring_view(styleStr.get()) == L"minimal") {
        next.widgetStyle = WidgetStyle::Minimal;
    } else {
        next.widgetStyle = WidgetStyle::Pill;
    }

    next.syncTaskbarTheme = Wh_GetIntSetting(L"appearance.syncTaskbarTheme") != 0;

    auto accentStr = WindhawkUtils::StringSetting::make(L"appearance.accentColor");
    std::wstring_view accentView(accentStr.get());
    if (accentView.empty() ||
        EqualsIgnoreCase(accentView, L"auto") ||
        EqualsIgnoreCase(accentView, L"system")) {
        next.useSystemAccent = true;
    } else {
        next.useSystemAccent = false;
        next.accentColor = ParseHexColor(accentView, Color{255, 0, 120, 212});
    }

    int fontSizeInt = Wh_GetIntSetting(L"appearance.fontSize");
    next.fontSize = static_cast<double>(std::clamp(fontSizeInt, 8, 24));

    // Behavior & Komorebi
    next.enableInteractivity = Wh_GetIntSetting(L"behavior.enableInteractivity") != 0;
    next.monitorFocusFollowsMouse = Wh_GetIntSetting(L"behavior.monitorFocusFollowsMouse") != 0;

    auto cliPath = WindhawkUtils::StringSetting::make(L"behavior.komorebicPath");
    std::wstring_view cliView(cliPath.get());
    std::wstring rawCli = cliView.empty() ? L"komorebic.exe" : std::wstring(cliView);

    // Resolve full executable path once to avoid repeated PATH lookups
    wchar_t resolvedPath[MAX_PATH]{};
    DWORD len = SearchPathW(nullptr, rawCli.c_str(), L".exe", ARRAYSIZE(resolvedPath), resolvedPath, nullptr);
    next.komorebicPath = (len > 0 && len < ARRAYSIZE(resolvedPath)) ? std::wstring(resolvedPath, len) : std::move(rawCli);

    {
        std::lock_guard lock(g_settingsMutex);
        g_settings = std::move(next);
    }
    g_settingsGen.fetch_add(1, std::memory_order_release);
    if (g_settingsChangedEvent) {
        SetEvent(g_settingsChangedEvent);
    }
}

ModSettings GetSettingsSnapshot() {
    std::lock_guard lock(g_settingsMutex);
    return g_settings;
}

KomorebiState GetKomorebiStateSnapshot() {
    std::lock_guard lock(g_stateMutex);
    return g_komorebiState;
}

// -----------------------------------------------------------------------------
// Komorebi CLI process launcher (shared helper + cancellable stdout capture)
// -----------------------------------------------------------------------------

bool LaunchKomorebicProcess(
    const std::wstring& args,
    HANDLE hStdOutWrite,
    PROCESS_INFORMATION& outPi) {
    ModSettings settings = GetSettingsSnapshot();

    std::wstring cmdLine = L"\"";
    cmdLine += settings.komorebicPath;
    cmdLine += L"\" ";
    cmdLine += args;

    std::vector<wchar_t> mutableCmd(cmdLine.begin(), cmdLine.end());
    mutableCmd.push_back(L'\0');

    bool hasAbsPath = settings.komorebicPath.find(L'\\') != std::wstring::npos ||
                      settings.komorebicPath.find(L'/') != std::wstring::npos;

    STARTUPINFOEXW siEx{};
    siEx.StartupInfo.cb = sizeof(STARTUPINFOEXW);
    siEx.StartupInfo.dwFlags = STARTF_USESHOWWINDOW;
    siEx.StartupInfo.wShowWindow = SW_HIDE;

    DWORD creationFlags = CREATE_NO_WINDOW;
    BOOL inheritHandles = FALSE;
    std::vector<BYTE> attrBuf;
    bool attrListInitialized = false;
    HANDLE handleToInherit = hStdOutWrite;

    if (hStdOutWrite != nullptr) {
        siEx.StartupInfo.dwFlags |= STARTF_USESTDHANDLES;
        siEx.StartupInfo.hStdOutput = hStdOutWrite;
        siEx.StartupInfo.hStdError = hStdOutWrite;
        siEx.StartupInfo.hStdInput = nullptr;

        // Restrict inheritance strictly to hStdOutWrite so no other explorer.exe handles leak
        SIZE_T attrSize = 0;
        InitializeProcThreadAttributeList(nullptr, 1, 0, &attrSize);
        if (attrSize == 0) {
            return false;
        }
        attrBuf.resize(attrSize);
        siEx.lpAttributeList = reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attrBuf.data());
        if (!InitializeProcThreadAttributeList(siEx.lpAttributeList, 1, 0, &attrSize)) {
            siEx.lpAttributeList = nullptr;
            return false;
        }
        attrListInitialized = true;
        if (!UpdateProcThreadAttribute(
                siEx.lpAttributeList,
                0,
                PROC_THREAD_ATTRIBUTE_HANDLE_LIST,
                &handleToInherit,
                sizeof(HANDLE),
                nullptr,
                nullptr)) {
            DeleteProcThreadAttributeList(siEx.lpAttributeList);
            siEx.lpAttributeList = nullptr;
            return false;
        }
        creationFlags |= EXTENDED_STARTUPINFO_PRESENT;
        inheritHandles = TRUE;
    }

    BOOL ok = CreateProcessW(
        hasAbsPath ? settings.komorebicPath.c_str() : nullptr,
        mutableCmd.data(),
        nullptr,
        nullptr,
        inheritHandles,
        creationFlags,
        nullptr,
        nullptr,
        &siEx.StartupInfo,
        &outPi);

    if (attrListInitialized) {
        DeleteProcThreadAttributeList(siEx.lpAttributeList);
    }

    if (!ok) {
        Wh_Log(L"CreateProcessW failed for '%s' (err=%lu)", cmdLine.c_str(), GetLastError());
        return false;
    }

    return true;
}

bool RunKomorebicCommand(const std::wstring& args, bool waitForExit, DWORD timeoutMs = 3000) {
    PROCESS_INFORMATION pi{};
    if (!LaunchKomorebicProcess(args, nullptr, pi)) {
        return false;
    }

    bool succeeded = true;
    if (waitForExit) {
        if (g_stopEvent) {
            HANDLE waitHandles[2] = {pi.hProcess, g_stopEvent};
            DWORD waitRes = WaitForMultipleObjects(2, waitHandles, FALSE, timeoutMs);
            if (waitRes == WAIT_OBJECT_0) {
                DWORD exitCode = 1;
                GetExitCodeProcess(pi.hProcess, &exitCode);
                succeeded = (exitCode == 0);
            } else {
                TerminateProcess(pi.hProcess, 1);
                succeeded = false;
            }
        } else {
            DWORD waitRes = WaitForSingleObject(pi.hProcess, timeoutMs);
            if (waitRes == WAIT_OBJECT_0) {
                DWORD exitCode = 1;
                GetExitCodeProcess(pi.hProcess, &exitCode);
                succeeded = (exitCode == 0);
            } else {
                TerminateProcess(pi.hProcess, 1);
                succeeded = false;
            }
        }
    }

    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return succeeded;
}

void CancelOverlappedAndWait(HANDLE hFile, OVERLAPPED& ov) {
    if (CancelIoEx(hFile, &ov) || GetLastError() != ERROR_NOT_FOUND) {
        DWORD ignored = 0;
        GetOverlappedResult(hFile, &ov, &ignored, TRUE);
    }
}

// Overlapped named pipe + PROC_THREAD_ATTRIBUTE_HANDLE_LIST so unloading never hangs
bool FetchInitialKomorebiState(KomorebiState& outState) {
    const std::wstring pipePath =
        L"\\\\.\\pipe\\windhawk-komorebi-state-" + std::to_wstring(GetCurrentProcessId()) +
        L"-" + std::to_wstring(GetTickCount64());

    HANDLE hReadPipe = CreateNamedPipeW(
        pipePath.c_str(),
        PIPE_ACCESS_INBOUND | FILE_FLAG_OVERLAPPED | FILE_FLAG_FIRST_PIPE_INSTANCE,
        PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT | PIPE_REJECT_REMOTE_CLIENTS,
        1,
        0,
        65536,
        0,
        nullptr);

    if (hReadPipe == INVALID_HANDLE_VALUE) {
        return false;
    }

    SECURITY_ATTRIBUTES sa{};
    sa.nLength = sizeof(sa);
    sa.bInheritHandle = TRUE;

    HANDLE hWritePipe = CreateFileW(
        pipePath.c_str(),
        GENERIC_WRITE,
        0,
        &sa,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        nullptr);

    if (hWritePipe == INVALID_HANDLE_VALUE) {
        CloseHandle(hReadPipe);
        return false;
    }

    PROCESS_INFORMATION pi{};
    bool launched = LaunchKomorebicProcess(L"state", hWritePipe, pi);

    // Close write handle in parent immediately so ReadFile receives EOF when child exits
    CloseHandle(hWritePipe);

    if (!launched) {
        CloseHandle(hReadPipe);
        return false;
    }

    HANDLE ioEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ioEvent) {
        TerminateProcess(pi.hProcess, 1);
        CloseHandle(hReadPipe);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        return false;
    }

    std::string output;
    output.reserve(32768);
    char buf[8192];
    const ULONGLONG deadline = GetTickCount64() + 3000;
    bool aborted = false;

    while (!g_unloading.load()) {
        ULONGLONG now = GetTickCount64();
        if (now >= deadline) {
            aborted = true;
            break;
        }
        DWORD remainingMs = static_cast<DWORD>(deadline - now);

        ResetEvent(ioEvent);
        OVERLAPPED ov{};
        ov.hEvent = ioEvent;

        DWORD bytesRead = 0;
        BOOL readOk = ReadFile(hReadPipe, buf, sizeof(buf), &bytesRead, &ov);
        if (!readOk) {
            DWORD err = GetLastError();
            if (err == ERROR_IO_PENDING) {
                HANDLE waitHandles[2] = {ioEvent, g_stopEvent};
                DWORD count = g_stopEvent ? 2 : 1;
                DWORD waitRes = WaitForMultipleObjects(count, waitHandles, FALSE, remainingMs);
                if (waitRes != WAIT_OBJECT_0) {
                    CancelOverlappedAndWait(hReadPipe, ov);
                    aborted = true;
                    break;
                }
                if (!GetOverlappedResult(hReadPipe, &ov, &bytesRead, FALSE)) {
                    break;
                }
            } else {
                break;
            }
        }

        if (bytesRead == 0) {
            break;
        }

        output.append(buf, bytesRead);
        if (output.size() > 2 * 1024 * 1024) {
            break;
        }
    }

    CloseHandle(ioEvent);
    CloseHandle(hReadPipe);

    if (aborted || g_unloading.load()) {
        TerminateProcess(pi.hProcess, 1);
    }
    WaitForSingleObject(pi.hProcess, 500);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);

    if (aborted || output.empty() || g_unloading.load()) {
        return false;
    }

    size_t bracePos = output.find('{');
    if (bracePos == std::string::npos) {
        return false;
    }

    return ParseKomorebiJsonLine(std::string_view(output).substr(bracePos), outState);
}

void RunKomorebicAsync(std::wstring args) {
    if (g_unloading.load() || !g_tpInitialized.load(std::memory_order_acquire)) {
        return;
    }
    auto* payload = new std::wstring(std::move(args));
    if (!TrySubmitThreadpoolCallback(
            [](PTP_CALLBACK_INSTANCE, PVOID ctx) {
                std::unique_ptr<std::wstring> cmd(static_cast<std::wstring*>(ctx));
                if (!g_unloading.load()) {
                    RunKomorebicCommand(*cmd, false);
                }
            },
            payload,
            &g_tpEnv)) {
        delete payload;
    }
}

void RunMonitorScopedToggleAsync(int monIndex, int focusedMonitorIndex, std::wstring toggleCmd) {
    if (g_unloading.load() || !g_tpInitialized.load(std::memory_order_acquire)) {
        return;
    }
    struct TogglePayload {
        int monIndex;
        int focusedMonitorIndex;
        std::wstring toggleCmd;
    };
    auto* payload = new TogglePayload{monIndex, focusedMonitorIndex, std::move(toggleCmd)};
    if (!TrySubmitThreadpoolCallback(
            [](PTP_CALLBACK_INSTANCE, PVOID ctx) {
                std::unique_ptr<TogglePayload> p(static_cast<TogglePayload*>(ctx));
                if (!g_unloading.load()) {
                    if (p->monIndex >= 0 && p->monIndex != p->focusedMonitorIndex) {
                        RunKomorebicCommand(L"focus-monitor " + std::to_wstring(p->monIndex), true, 1000);
                    }
                    if (!g_unloading.load()) {
                        RunKomorebicCommand(p->toggleCmd, false);
                    }
                }
            },
            payload,
            &g_tpEnv)) {
        delete payload;
    }
}

void RunLayoutSwitchAsync(int monIndex, int wsIndex, int focusedMonitorIndex, std::wstring cliVal, bool wasFloating) {
    if (g_unloading.load() || !g_tpInitialized.load(std::memory_order_acquire)) {
        return;
    }
    struct LayoutPayload {
        int monIndex;
        int wsIndex;
        int focusedMonitorIndex;
        std::wstring cliVal;
        bool wasFloating;
    };
    auto* payload = new LayoutPayload{monIndex, wsIndex, focusedMonitorIndex, std::move(cliVal), wasFloating};
    if (!TrySubmitThreadpoolCallback(
            [](PTP_CALLBACK_INSTANCE, PVOID ctx) {
                std::unique_ptr<LayoutPayload> p(static_cast<LayoutPayload*>(ctx));
                if (!g_unloading.load()) {
                    if (p->wasFloating) {
                        if (p->monIndex >= 0 && p->monIndex != p->focusedMonitorIndex) {
                            RunKomorebicCommand(L"focus-monitor " + std::to_wstring(p->monIndex), true, 1000);
                        }
                        if (!g_unloading.load()) {
                            RunKomorebicCommand(L"toggle-tiling", true, 1000);
                        }
                    }
                    if (!g_unloading.load()) {
                        std::wstring cmd = L"workspace-layout " +
                                           std::to_wstring(p->monIndex) + L" " +
                                           std::to_wstring(p->wsIndex) + L" " +
                                           p->cliVal;
                        RunKomorebicCommand(cmd, false);
                    }
                }
            },
            payload,
            &g_tpEnv)) {
        delete payload;
    }
}

// -----------------------------------------------------------------------------
// Komorebi JSON parser (WinRT native Windows.Data.Json, multi-monitor aware)
// -----------------------------------------------------------------------------

bool ParseKomorebiJsonLine(std::string_view utf8Line, KomorebiState& outState) {
    if (utf8Line.empty()) {
        return false;
    }

    try {
        JsonObject root = nullptr;
        if (!JsonObject::TryParse(winrt::to_hstring(utf8Line), root) || !root) {
            return false;
        }

        JsonObject stateObj = root;
        if (root.HasKey(L"state")) {
            auto val = root.GetNamedValue(L"state");
            if (val && val.ValueType() == JsonValueType::Object) {
                stateObj = val.GetObject();
            }
        }

        if (!stateObj.HasKey(L"monitors")) {
            return false;
        }

        auto monitorsVal = stateObj.GetNamedValue(L"monitors");
        if (!monitorsVal || monitorsVal.ValueType() != JsonValueType::Object) {
            return false;
        }
        JsonObject monitorsObj = monitorsVal.GetObject();

        KomorebiState parsed;
        parsed.connected = true;

        if (stateObj.HasKey(L"is_paused")) {
            auto pausedVal = stateObj.GetNamedValue(L"is_paused");
            if (pausedVal && pausedVal.ValueType() == JsonValueType::Boolean) {
                parsed.isPaused = pausedVal.GetBoolean();
            }
        }

        JsonArray monitorElements = nullptr;
        if (monitorsObj.HasKey(L"elements")) {
            auto elemsVal = monitorsObj.GetNamedValue(L"elements");
            if (elemsVal && elemsVal.ValueType() == JsonValueType::Array) {
                monitorElements = elemsVal.GetArray();
            }
        }

        if (!monitorElements || monitorElements.Size() == 0) {
            outState = std::move(parsed);
            return true;
        }

        if (monitorsObj.HasKey(L"focused")) {
            auto focVal = monitorsObj.GetNamedValue(L"focused");
            if (focVal && focVal.ValueType() == JsonValueType::Number) {
                int idx = static_cast<int>(focVal.GetNumber());
                if (idx >= 0 && static_cast<uint32_t>(idx) < monitorElements.Size()) {
                    parsed.focusedMonitorIndex = idx;
                }
            }
        }

        uint32_t monCount = monitorElements.Size();
        parsed.monitors.reserve(monCount);

        for (uint32_t m = 0; m < monCount; ++m) {
            MonitorState monState;
            auto monitorVal = monitorElements.GetAt(m);
            if (!monitorVal || monitorVal.ValueType() != JsonValueType::Object) {
                parsed.monitors.push_back(std::move(monState));
                continue;
            }
            JsonObject monitorObj = monitorVal.GetObject();

            if (monitorObj.HasKey(L"id")) {
                auto idVal = monitorObj.GetNamedValue(L"id");
                if (idVal && idVal.ValueType() == JsonValueType::Number) {
                    monState.id = static_cast<uint64_t>(idVal.GetNumber());
                }
            }

            if (monitorObj.HasKey(L"name")) {
                auto nameVal = monitorObj.GetNamedValue(L"name");
                if (nameVal && nameVal.ValueType() == JsonValueType::String) {
                    monState.name = nameVal.GetString().c_str();
                }
            }

            if (monitorObj.HasKey(L"size")) {
                auto sizeVal = monitorObj.GetNamedValue(L"size");
                if (sizeVal && sizeVal.ValueType() == JsonValueType::Object) {
                    JsonObject sizeObj = sizeVal.GetObject();
                    if (sizeObj.HasKey(L"left") && sizeObj.HasKey(L"top") &&
                        sizeObj.HasKey(L"right") && sizeObj.HasKey(L"bottom")) {
                        monState.left = static_cast<int>(sizeObj.GetNamedNumber(L"left"));
                        monState.top = static_cast<int>(sizeObj.GetNamedNumber(L"top"));
                        monState.right = static_cast<int>(sizeObj.GetNamedNumber(L"right"));
                        monState.bottom = static_cast<int>(sizeObj.GetNamedNumber(L"bottom"));
                        monState.hasRect = true;
                    }
                }
            }

            if (monitorObj.HasKey(L"workspaces")) {
                auto workspacesVal = monitorObj.GetNamedValue(L"workspaces");
                if (workspacesVal && workspacesVal.ValueType() == JsonValueType::Object) {
                    JsonObject workspacesObj = workspacesVal.GetObject();

                    if (workspacesObj.HasKey(L"focused")) {
                        auto focWsVal = workspacesObj.GetNamedValue(L"focused");
                        if (focWsVal && focWsVal.ValueType() == JsonValueType::Number) {
                            monState.focusedWorkspaceIndex = static_cast<int>(focWsVal.GetNumber());
                        }
                    }

                    if (workspacesObj.HasKey(L"elements")) {
                        auto wsElemsVal = workspacesObj.GetNamedValue(L"elements");
                        if (wsElemsVal && wsElemsVal.ValueType() == JsonValueType::Array) {
                            JsonArray wsElements = wsElemsVal.GetArray();
                            uint32_t wsCount = wsElements.Size();
                            monState.workspaces.reserve(wsCount);

                            for (uint32_t i = 0; i < wsCount; ++i) {
                                WorkspaceInfo wsInfo;
                                auto wsItem = wsElements.GetAt(i);
                                if (wsItem && wsItem.ValueType() == JsonValueType::Object) {
                                    JsonObject wsObj = wsItem.GetObject();

                                    if (wsObj.HasKey(L"name")) {
                                        auto nameVal = wsObj.GetNamedValue(L"name");
                                        if (nameVal && nameVal.ValueType() == JsonValueType::String) {
                                            wsInfo.name = nameVal.GetString().c_str();
                                        }
                                    }

                                    // Detect occupied workspace
                                    if (wsObj.HasKey(L"containers")) {
                                        auto cVal = wsObj.GetNamedValue(L"containers");
                                        if (cVal && cVal.ValueType() == JsonValueType::Object) {
                                            JsonObject cObj = cVal.GetObject();
                                            if (cObj.HasKey(L"elements")) {
                                                auto ceVal = cObj.GetNamedValue(L"elements");
                                                if (ceVal && ceVal.ValueType() == JsonValueType::Array &&
                                                    ceVal.GetArray().Size() > 0) {
                                                    wsInfo.hasWindows = true;
                                                }
                                            }
                                        }
                                    }

                                    bool hasMonocle = false;
                                    if (wsObj.HasKey(L"monocle_container")) {
                                        auto mVal = wsObj.GetNamedValue(L"monocle_container");
                                        if (mVal && mVal.ValueType() == JsonValueType::Object) {
                                            hasMonocle = true;
                                            wsInfo.hasWindows = true;
                                        }
                                    }

                                    if (!wsInfo.hasWindows && wsObj.HasKey(L"floating_windows")) {
                                        auto fVal = wsObj.GetNamedValue(L"floating_windows");
                                        if (fVal && fVal.ValueType() == JsonValueType::Array &&
                                            fVal.GetArray().Size() > 0) {
                                            wsInfo.hasWindows = true;
                                        }
                                    }

                                    if (!wsInfo.hasWindows && wsObj.HasKey(L"maximized_window")) {
                                        auto maxVal = wsObj.GetNamedValue(L"maximized_window");
                                        if (maxVal && maxVal.ValueType() == JsonValueType::Object) {
                                            wsInfo.hasWindows = true;
                                        }
                                    }

                                    // Extract layout & tile flag for this monitor's focused workspace
                                    if (static_cast<int>(i) == monState.focusedWorkspaceIndex) {
                                        monState.isMonocle = hasMonocle;
                                        if (wsObj.HasKey(L"tile")) {
                                            auto tileVal = wsObj.GetNamedValue(L"tile");
                                            if (tileVal && tileVal.ValueType() == JsonValueType::Boolean) {
                                                monState.isFloating = !tileVal.GetBoolean();
                                            }
                                        }

                                        if (wsObj.HasKey(L"layout")) {
                                            auto lVal = wsObj.GetNamedValue(L"layout");
                                            if (lVal && lVal.ValueType() == JsonValueType::Object) {
                                                JsonObject lObj = lVal.GetObject();
                                                if (lObj.HasKey(L"Default")) {
                                                    auto dVal = lObj.GetNamedValue(L"Default");
                                                    if (dVal && dVal.ValueType() == JsonValueType::String) {
                                                        monState.layout = dVal.GetString().c_str();
                                                    }
                                                } else if (lObj.HasKey(L"Custom")) {
                                                    monState.layout = L"Custom";
                                                }
                                            } else if (lVal && lVal.ValueType() == JsonValueType::String) {
                                                monState.layout = lVal.GetString().c_str();
                                            }
                                        }

                                        if (monState.layout == L"Float") {
                                            monState.isFloating = true;
                                        }
                                    }
                                }

                                monState.workspaces.push_back(std::move(wsInfo));
                            }

                            if (monState.focusedWorkspaceIndex < 0 ||
                                static_cast<uint32_t>(monState.focusedWorkspaceIndex) >= wsCount) {
                                monState.focusedWorkspaceIndex = 0;
                            }
                        }
                    }
                }
            }

            parsed.monitors.push_back(std::move(monState));
        }

        outState = std::move(parsed);
        return true;
    } catch (const winrt::hresult_error& ex) {
        Wh_Log(L"JSON parse error: 0x%08X %s",
               static_cast<uint32_t>(ex.code()),
               ex.message().c_str());
        return false;
    } catch (...) {
        return false;
    }
}

void UpdateKomorebiState(KomorebiState newState) {
    bool changed = false;
    {
        std::lock_guard lock(g_stateMutex);
        if (!(g_komorebiState == newState)) {
            g_komorebiState = std::move(newState);
            changed = true;
        }
    }
    if (changed) {
        ScheduleUiRefreshAll();
    }
}

// -----------------------------------------------------------------------------
// Named Pipe IPC Thread (event-driven, overlapped I/O, exponential backoff)
// -----------------------------------------------------------------------------

bool WaitInterruptible(DWORD ms) {
    if (!g_stopEvent) {
        return false;
    }
    return WaitForSingleObject(g_stopEvent, ms) == WAIT_TIMEOUT;
}

// Lightweight zero-hook monitor focus-follows-mouse tracker (piggybacks on pipe wait loop)
void PollMonitorFocusFollowsMouse(POINT& lastCursorPt, HMONITOR& lastCursorMonitor, bool& initialized) {
    if (g_unloading.load()) {
        return;
    }
    if (!GetSettingsSnapshot().monitorFocusFollowsMouse) {
        initialized = false;
        return;
    }

    // Do not switch focus mid-drag while left/right mouse button is held
    if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0 ||
        (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0) {
        return;
    }

    POINT pt{};
    if (!GetCursorPos(&pt)) {
        return;
    }

    if (!initialized) {
        lastCursorPt = pt;
        lastCursorMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        initialized = true;
        return;
    }

    // Only react when the mouse actually moves (never fights keyboard monitor switching)
    if (pt.x == lastCursorPt.x && pt.y == lastCursorPt.y) {
        return;
    }
    lastCursorPt = pt;

    HMONITOR curMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    if (!curMon || curMon == lastCursorMonitor) {
        return;
    }
    lastCursorMonitor = curMon;

    KomorebiState state = GetKomorebiStateSnapshot();
    if (!state.connected || state.monitors.size() <= 1) {
        return;
    }

    int targetMonIdx = ResolveMonitorIndex(state, curMon, MultiMonitorMode::PerMonitor);
    if (targetMonIdx >= 0 && targetMonIdx != state.focusedMonitorIndex) {
        RunKomorebicAsync(L"focus-monitor " + std::to_wstring(targetMonIdx));
    }
}

void PipeThreadProc() {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    const std::wstring pipeShortName =
        L"windhawk-komorebi-taskbar-" + std::to_wstring(GetCurrentProcessId()) +
        L"-" + std::to_wstring(GetTickCount64());
    const std::wstring pipeFullPath = L"\\\\.\\pipe\\" + pipeShortName;

    Wh_Log(L"Komorebi pipe thread started (%s)", pipeFullPath.c_str());

    // Fetch current state of all monitors immediately instead of waiting for the first event
    KomorebiState initialState;
    if (FetchInitialKomorebiState(initialState)) {
        Wh_Log(L"Initial Komorebi state loaded (%zu monitors)", initialState.monitors.size());
        UpdateKomorebiState(std::move(initialState));
    }

    HANDLE ioEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ioEvent) {
        Wh_Log(L"Failed to create IO event (err=%lu)", GetLastError());
        winrt::uninit_apartment();
        return;
    }

    constexpr DWORD kInitialRetryMs = 2500;
    constexpr DWORD kMaxRetryMs = 60000;
    DWORD retryDelayMs = kInitialRetryMs;

    while (!g_unloading.load()) {
        HANDLE hPipe = CreateNamedPipeW(
            pipeFullPath.c_str(),
            PIPE_ACCESS_INBOUND | FILE_FLAG_OVERLAPPED | FILE_FLAG_FIRST_PIPE_INSTANCE,
            PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT | PIPE_REJECT_REMOTE_CLIENTS,
            1,
            0,
            65536,
            0,
            nullptr);

        if (hPipe == INVALID_HANDLE_VALUE) {
            Wh_Log(L"CreateNamedPipeW failed (err=%lu)", GetLastError());
            if (!WaitInterruptible(retryDelayMs)) {
                break;
            }
            retryDelayMs = std::min<DWORD>(retryDelayMs * 2, kMaxRetryMs);
            continue;
        }

        ResetEvent(ioEvent);
        OVERLAPPED ov{};
        ov.hEvent = ioEvent;

        BOOL connected = ConnectNamedPipe(hPipe, &ov);
        DWORD connectErr = connected ? ERROR_SUCCESS : GetLastError();
        bool pendingConnect = (connectErr == ERROR_IO_PENDING);

        if (!connected && connectErr != ERROR_IO_PENDING && connectErr != ERROR_PIPE_CONNECTED) {
            Wh_Log(L"ConnectNamedPipe failed (err=%lu)", connectErr);
            CloseHandle(hPipe);
            if (!WaitInterruptible(retryDelayMs)) {
                break;
            }
            retryDelayMs = std::min<DWORD>(retryDelayMs * 2, kMaxRetryMs);
            continue;
        }

        // Subscribe to Komorebi events targeting our pipe
        std::wstring subArgs = L"subscribe-pipe " + pipeShortName;
        if (!RunKomorebicCommand(subArgs, true, 3000)) {
            KomorebiState offline;
            offline.connected = false;
            UpdateKomorebiState(std::move(offline));

            if (pendingConnect) {
                CancelOverlappedAndWait(hPipe, ov);
            }
            CloseHandle(hPipe);

            if (!WaitInterruptible(retryDelayMs)) {
                break;
            }
            retryDelayMs = std::min<DWORD>(retryDelayMs * 2, kMaxRetryMs);
            continue;
        }

        // Wait for Komorebi to connect to the pipe
        if (pendingConnect) {
            HANDLE waitHandles[2] = {ioEvent, g_stopEvent};
            DWORD waitRes = WaitForMultipleObjects(2, waitHandles, FALSE, 5000);
            if (waitRes == WAIT_OBJECT_0 + 1) {
                CancelOverlappedAndWait(hPipe, ov);
                CloseHandle(hPipe);
                break;
            }
            if (waitRes != WAIT_OBJECT_0) {
                Wh_Log(L"Timed out waiting for Komorebi pipe connection");
                CancelOverlappedAndWait(hPipe, ov);
                CloseHandle(hPipe);
                if (!WaitInterruptible(retryDelayMs)) {
                    break;
                }
                retryDelayMs = std::min<DWORD>(retryDelayMs * 2, kMaxRetryMs);
                continue;
            }
            DWORD dummy = 0;
            if (!GetOverlappedResult(hPipe, &ov, &dummy, FALSE)) {
                CloseHandle(hPipe);
                if (!WaitInterruptible(retryDelayMs)) {
                    break;
                }
                retryDelayMs = std::min<DWORD>(retryDelayMs * 2, kMaxRetryMs);
                continue;
            }
        }

        retryDelayMs = kInitialRetryMs;
        Wh_Log(L"Connected to Komorebi event pipe");

        std::string lineBuffer;
        lineBuffer.reserve(65536);
        std::vector<char> readBuf(65536);

        POINT lastCursorPt{};
        HMONITOR lastCursorMonitor = nullptr;
        bool cursorTrackerInit = false;

        while (!g_unloading.load()) {
            ResetEvent(ioEvent);
            OVERLAPPED readOv{};
            readOv.hEvent = ioEvent;

            DWORD bytesRead = 0;
            BOOL readOk = ReadFile(
                hPipe,
                readBuf.data(),
                static_cast<DWORD>(readBuf.size()),
                &bytesRead,
                &readOv);

            if (!readOk) {
                DWORD err = GetLastError();
                if (err == ERROR_IO_PENDING) {
                    HANDLE waitHandles[3] = {ioEvent, g_stopEvent, g_settingsChangedEvent};
                    DWORD handleCount = g_settingsChangedEvent ? 3 : 2;
                    bool stopLoop = false;
                    while (!g_unloading.load()) {
                        DWORD waitMs = GetSettingsSnapshot().monitorFocusFollowsMouse ? 80 : INFINITE;
                        DWORD waitRes = WaitForMultipleObjects(handleCount, waitHandles, FALSE, waitMs);
                        if (waitRes == WAIT_OBJECT_0) {
                            break;
                        }
                        if (waitRes == WAIT_OBJECT_0 + 1) {
                            CancelOverlappedAndWait(hPipe, readOv);
                            stopLoop = true;
                            break;
                        }
                        if (waitRes == WAIT_OBJECT_0 + 2 || waitRes == WAIT_TIMEOUT) {
                            PollMonitorFocusFollowsMouse(lastCursorPt, lastCursorMonitor, cursorTrackerInit);
                            continue;
                        }
                        CancelOverlappedAndWait(hPipe, readOv);
                        stopLoop = true;
                        break;
                    }
                    if (stopLoop) {
                        break;
                    }
                    if (!GetOverlappedResult(hPipe, &readOv, &bytesRead, FALSE)) {
                        Wh_Log(L"Komorebi pipe disconnected (err=%lu)", GetLastError());
                        break;
                    }
                } else {
                    Wh_Log(L"ReadFile ended (err=%lu)", err);
                    break;
                }
            }

            if (bytesRead == 0) {
                break;
            }

            lineBuffer.append(readBuf.data(), bytesRead);

            // Coalesce bursts: every Komorebi event contains the full state snapshot,
            // so when multiple complete lines arrive together, only parse the latest one.
            size_t lastNl = lineBuffer.rfind('\n');
            if (lastNl != std::string::npos) {
                size_t lineStart = (lastNl > 0) ? lineBuffer.rfind('\n', lastNl - 1) : std::string::npos;
                lineStart = (lineStart == std::string::npos) ? 0 : (lineStart + 1);

                std::string_view latestLine(lineBuffer.data() + lineStart, lastNl - lineStart);
                if (!latestLine.empty() && latestLine.back() == '\r') {
                    latestLine.remove_suffix(1);
                }

                KomorebiState parsed;
                if (ParseKomorebiJsonLine(latestLine, parsed)) {
                    UpdateKomorebiState(std::move(parsed));
                }

                lineBuffer.erase(0, lastNl + 1);
            }

            // Guard against unbounded buffer growth on malformed data
            if (lineBuffer.size() > 1024 * 1024) {
                lineBuffer.clear();
            }
        }

        DisconnectNamedPipe(hPipe);
        CloseHandle(hPipe);

        if (g_unloading.load()) {
            RunKomorebicCommand(L"unsubscribe-pipe " + pipeShortName, false);
            break;
        }

        KomorebiState offline;
        offline.connected = false;
        UpdateKomorebiState(std::move(offline));

        if (!WaitInterruptible(retryDelayMs)) {
            break;
        }
        retryDelayMs = std::min<DWORD>(retryDelayMs * 2, kMaxRetryMs);
    }

    CloseHandle(ioEvent);
    winrt::uninit_apartment();
    Wh_Log(L"Komorebi pipe thread exited cleanly");
}

void StartPipeThread() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_settingsChangedEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent) {
        Wh_Log(L"Failed to create stop event");
        return;
    }
    g_pipeThread.emplace(PipeThreadProc);
}

void StopPipeThread() {
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_pipeThread) {
        if (g_pipeThread->joinable()) {
            g_pipeThread->join();
        }
        g_pipeThread.reset();
    }
}

// -----------------------------------------------------------------------------
// Layout label formatting & Monitor resolution
// -----------------------------------------------------------------------------

std::wstring FormatLayoutLabel(bool isPaused, const MonitorState& mon, LayoutFormat fmt) {
    if (isPaused) {
        return fmt == LayoutFormat::Abbreviated ? L"PAUSE" : L"Paused";
    }
    if (mon.isMonocle) {
        return fmt == LayoutFormat::Abbreviated ? L"MON" : L"Monocle";
    }
    if (mon.isFloating) {
        return fmt == LayoutFormat::Abbreviated ? L"FLT" : L"Float";
    }

    const std::wstring& raw = mon.layout;
    if (fmt == LayoutFormat::Full) {
        return raw.empty() ? L"BSP" : raw;
    }

    if (raw == L"BSP") return L"BSP";
    if (raw == L"Columns") return L"COL";
    if (raw == L"Rows") return L"ROW";
    if (raw == L"VerticalStack") return L"VSTK";
    if (raw == L"HorizontalStack") return L"HSTK";
    if (raw == L"UltrawideVerticalStack") return L"UWVS";
    if (raw == L"RightMainVerticalStack") return L"RMVS";
    if (raw == L"Grid") return L"GRID";
    if (raw == L"Scrolling") return L"SCRL";
    if (raw == L"Custom") return L"CUST";
    if (raw.size() > 4) return raw.substr(0, 4);
    return raw.empty() ? L"BSP" : raw;
}

int ResolveMonitorIndex(const KomorebiState& state, HMONITOR hMonitor, MultiMonitorMode mode) {
    if (state.monitors.empty()) {
        return -1;
    }

    if (mode == MultiMonitorMode::PerMonitor && hMonitor != nullptr) {
        // 1. Direct HMONITOR ID match
        uint64_t targetId = static_cast<uint64_t>(reinterpret_cast<uintptr_t>(hMonitor));
        for (size_t i = 0; i < state.monitors.size(); ++i) {
            if (state.monitors[i].id != 0 && state.monitors[i].id == targetId) {
                return static_cast<int>(i);
            }
        }

        // 2. Fallback: match by GDI device name (e.g. DISPLAY1) or screen coordinates
        MONITORINFOEXW mi{};
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(hMonitor, &mi)) {
            std::wstring_view devName(mi.szDevice);
            constexpr std::wstring_view kPrefix = L"\\\\.\\";
            if (devName.starts_with(kPrefix)) {
                devName.remove_prefix(kPrefix.size());
            }

            for (size_t i = 0; i < state.monitors.size(); ++i) {
                if (!state.monitors[i].name.empty() &&
                    EqualsIgnoreCase(state.monitors[i].name, devName)) {
                    return static_cast<int>(i);
                }
            }

            for (size_t i = 0; i < state.monitors.size(); ++i) {
                const auto& m = state.monitors[i];
                if (m.hasRect &&
                    m.left == mi.rcMonitor.left &&
                    m.top == mi.rcMonitor.top) {
                    return static_cast<int>(i);
                }
            }
        }
    }

    if (state.focusedMonitorIndex >= 0 &&
        static_cast<size_t>(state.focusedMonitorIndex) < state.monitors.size()) {
        return state.focusedMonitorIndex;
    }
    return 0;
}

// -----------------------------------------------------------------------------
// Deterministic taskbar.dll HWND -> XamlRoot & RunFromWindowThread
// (following ramensoftware/windhawk-mods taskbar-multirow pattern)
// -----------------------------------------------------------------------------

XamlRoot XamlRootFromTaskbarHostSharedPtr(void* taskbarHostSharedPtr[2]) {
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
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#elif defined(_M_ARM64)
    {
        // 7f2303d5 pacibsp
        // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
        // fd030091 mov     fp, sp
        // 080c41f8 ldr     x8, [x0, #0x10]!
        const DWORD* p = reinterpret_cast<const DWORD*>(TaskbarHost_FrameHeight_Original);
        if (p && p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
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
        *reinterpret_cast<::IUnknown**>(
            reinterpret_cast<BYTE*>(taskbarHostSharedPtr[0]) + taskbarElementIUnknownOffset);

    FrameworkElement taskbarElement = nullptr;
    if (taskbarElementIUnknown) {
        taskbarElementIUnknown->QueryInterface(
            winrt::guid_of<FrameworkElement>(),
            winrt::put_abi(taskbarElement));
    }

    XamlRoot result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;

    std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);

    return result;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    if (!g_taskbarDllSymbolsReady.load(std::memory_order_acquire)) {
        return nullptr;
    }

    HWND hTaskSwWnd = reinterpret_cast<HWND>(GetPropW(hTaskbarWnd, L"TaskbandHWND"));
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtrW(hTaskSwWnd, 0));
    if (!taskBand) {
        return nullptr;
    }

    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *reinterpret_cast<void**>(taskBandForTaskListWndSite) !=
                    CTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }
        taskBandForTaskListWndSite = reinterpret_cast<void**>(taskBandForTaskListWndSite) + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite, taskbarHostSharedPtr);

    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

XamlRoot GetSecondaryTaskbarXamlRoot(HWND hSecondaryTaskbarWnd) {
    if (!g_taskbarDllSymbolsReady.load(std::memory_order_acquire)) {
        return nullptr;
    }

    HWND hTaskSwWnd = FindWindowExW(hSecondaryTaskbarWnd, nullptr, L"WorkerW", nullptr);
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtrW(hTaskSwWnd, 0));
    if (!taskBand) {
        return nullptr;
    }

    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *reinterpret_cast<void**>(taskBandForTaskListWndSite) !=
                    CSecondaryTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }
        taskBandForTaskListWndSite = reinterpret_cast<void**>(taskBandForTaskListWndSite) + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CSecondaryTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite, taskbarHostSharedPtr);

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
    if (dwThreadId == 0) {
        return false;
    }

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
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param{proc, procParam};
    SendMessageW(hWnd, runFromWindowThreadRegisteredMsg, 0, reinterpret_cast<LPARAM>(&param));

    UnhookWindowsHookEx(hook);
    return true;
}

bool ResolveMonitorForXamlRootOnTaskbarThread(
    const XamlRoot& targetXamlRoot,
    HMONITOR& outMonitor,
    bool& outIsPrimary) {
    if (!targetXamlRoot || !g_taskbarDllSymbolsReady.load(std::memory_order_acquire)) {
        return false;
    }

    struct MatchCtx {
        void* targetAbi;
        HMONITOR hMonitor;
        bool isPrimary;
        bool found;
    } ctx{winrt::get_abi(targetXamlRoot), nullptr, false, false};

    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto* c = reinterpret_cast<MatchCtx*>(lParam);
            WCHAR szClassName[32];
            if (GetClassNameW(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
                return TRUE;
            }

            XamlRoot xr = nullptr;
            bool primary = false;
            if (_wcsicmp(szClassName, L"Shell_TrayWnd") == 0) {
                xr = GetTaskbarXamlRoot(hWnd);
                primary = true;
            } else if (_wcsicmp(szClassName, L"Shell_SecondaryTrayWnd") == 0) {
                xr = GetSecondaryTaskbarXamlRoot(hWnd);
                primary = false;
            } else {
                return TRUE;
            }

            if (xr && winrt::get_abi(xr) == c->targetAbi) {
                c->hMonitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
                c->isPrimary = primary;
                c->found = true;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));

    if (ctx.found) {
        outMonitor = ctx.hMonitor;
        outIsPrimary = ctx.isPrimary;
    }
    return ctx.found;
}

// -----------------------------------------------------------------------------
// Fluent Theme & Windows 11 Taskbar Styler Sync
// -----------------------------------------------------------------------------

Color ResolveAccentColor(const ModSettings& settings, bool isLightTheme) {
    if (!settings.useSystemAccent) {
        return settings.accentColor;
    }
    try {
        UISettings uiSettings;
        return uiSettings.GetColorValue(
            isLightTheme ? UIColorType::Accent : UIColorType::AccentLight2);
    } catch (...) {
        return Color{255, 0, 120, 212};
    }
}

bool ExtractBrushTone(const Brush& brush, Color& outColor, double& outOpacity, bool& isAcrylic) {
    if (!brush) {
        return false;
    }
    try {
        if (auto acrylic = brush.try_as<AcrylicBrush>()) {
            outColor = acrylic.TintColor();
            outOpacity = std::clamp(acrylic.TintOpacity(), 0.35, 0.92);
            isAcrylic = true;
            return true;
        }
        if (auto solid = brush.try_as<SolidColorBrush>()) {
            Color c = solid.Color();
            if (c.A > 0) {
                outColor = c;
                outOpacity = std::clamp(static_cast<double>(c.A) / 255.0, 0.45, 0.92);
                isAcrylic = false;
                return true;
            }
        }
    } catch (...) {
    }
    return false;
}

TaskbarThemePalette SampleTaskbarTheme(const Grid& rootGrid, const ModSettings& settings) {
    TaskbarThemePalette pal;
    pal.isLight = (rootGrid && rootGrid.ActualTheme() == ElementTheme::Light);

    bool hasBgTone = false;
    Color sampledBg{};
    double sampledOpacity = 0.78;
    bool sampledIsAcrylic = false;

    bool hasStrokeTone = false;
    Color sampledStroke{};

    if (settings.syncTaskbarTheme && rootGrid) {
        try {
            if (auto bgFe = FindChildByName(rootGrid, L"BackgroundFill")) {
                if (auto rect = bgFe.try_as<winrt::Windows::UI::Xaml::Shapes::Rectangle>()) {
                    hasBgTone = ExtractBrushTone(rect.Fill(), sampledBg, sampledOpacity, sampledIsAcrylic);
                } else if (auto border = bgFe.try_as<Border>()) {
                    hasBgTone = ExtractBrushTone(border.Background(), sampledBg, sampledOpacity, sampledIsAcrylic);
                }
            }
            if (!hasBgTone) {
                hasBgTone = ExtractBrushTone(rootGrid.Background(), sampledBg, sampledOpacity, sampledIsAcrylic);
            }

            if (auto strokeFe = FindChildByName(rootGrid, L"BackgroundStroke")) {
                double dummyOp = 0.0;
                bool dummyAcr = false;
                if (auto rect = strokeFe.try_as<winrt::Windows::UI::Xaml::Shapes::Rectangle>()) {
                    hasStrokeTone = ExtractBrushTone(rect.Fill(), sampledStroke, dummyOp, dummyAcr) ||
                                    ExtractBrushTone(rect.Stroke(), sampledStroke, dummyOp, dummyAcr);
                } else if (auto border = strokeFe.try_as<Border>()) {
                    hasStrokeTone = ExtractBrushTone(border.BorderBrush(), sampledStroke, dummyOp, dummyAcr) ||
                                    ExtractBrushTone(border.Background(), sampledStroke, dummyOp, dummyAcr);
                }
            }
            if (!hasStrokeTone) {
                double dummyOp = 0.0;
                bool dummyAcr = false;
                hasStrokeTone = ExtractBrushTone(rootGrid.BorderBrush(), sampledStroke, dummyOp, dummyAcr);
            }
        } catch (...) {
        }
    }

    if (hasBgTone && sampledOpacity >= 0.45) {
        pal.isLight = !IsDarkColor(sampledBg);
        pal.syncedFromTaskbar = true;
    }

    pal.accent = ResolveAccentColor(settings, pal.isLight);
    pal.accentText = IsDarkColor(pal.accent)
                         ? Color{255, 255, 255, 255}
                         : Color{255, 16, 16, 18};

    if (pal.isLight) {
        pal.textPrimary = Color{255, 24, 24, 27};
        pal.textSecondary = Color{200, 24, 24, 27};
        pal.textMuted = Color{135, 24, 24, 27};
        pal.pillBg = Color{18, 0, 0, 0};
        pal.pillStroke = Color{30, 0, 0, 0};
        pal.hoverBg = Color{24, 0, 0, 0};
        pal.divider = Color{36, 0, 0, 0};
        pal.occupiedDot = Color{165, 24, 24, 27};
        pal.modalTint = Color{255, 246, 246, 249};
        pal.modalTintOpacity = 0.84;
        pal.modalFallback = Color{244, 246, 246, 249};
        pal.modalStroke = Color{32, 0, 0, 0};
        pal.tileBg = Color{12, 0, 0, 0};
        pal.tileHoverBg = Color{24, 0, 0, 0};
        pal.tileBorder = Color{18, 0, 0, 0};
        pal.tileHoverBorder = Color{46, 0, 0, 0};
        pal.chipBg = Color{16, 0, 0, 0};
        pal.chipHoverBg = Color{30, 0, 0, 0};
    } else {
        pal.textPrimary = Color{255, 244, 244, 245};
        pal.textSecondary = Color{206, 244, 244, 245};
        pal.textMuted = Color{140, 244, 244, 245};
        pal.pillBg = Color{20, 255, 255, 255};
        pal.pillStroke = Color{34, 255, 255, 255};
        pal.hoverBg = Color{28, 255, 255, 255};
        pal.divider = Color{40, 255, 255, 255};
        pal.occupiedDot = Color{185, 244, 244, 245};
        pal.modalTint = Color{255, 26, 26, 30};
        pal.modalTintOpacity = 0.78;
        pal.modalFallback = Color{242, 26, 26, 30};
        pal.modalStroke = Color{38, 255, 255, 255};
        pal.tileBg = Color{13, 255, 255, 255};
        pal.tileHoverBg = Color{26, 255, 255, 255};
        pal.tileBorder = Color{20, 255, 255, 255};
        pal.tileHoverBorder = Color{52, 255, 255, 255};
        pal.chipBg = Color{18, 255, 255, 255};
        pal.chipHoverBg = Color{34, 255, 255, 255};
    }

    if (hasBgTone) {
        pal.modalTint = Color{255, sampledBg.R, sampledBg.G, sampledBg.B};
        pal.modalTintOpacity = std::clamp(sampledIsAcrylic ? sampledOpacity : 0.80, 0.55, 0.88);
        pal.modalFallback = Color{242, sampledBg.R, sampledBg.G, sampledBg.B};
        if (pal.isLight) {
            pal.pillBg = Color{28, sampledBg.R, sampledBg.G, sampledBg.B};
        } else {
            uint8_t r = static_cast<uint8_t>(std::min(255, static_cast<int>(sampledBg.R) + 28));
            uint8_t g = static_cast<uint8_t>(std::min(255, static_cast<int>(sampledBg.G) + 28));
            uint8_t b = static_cast<uint8_t>(std::min(255, static_cast<int>(sampledBg.B) + 28));
            pal.pillBg = Color{54, r, g, b};
        }
    }

    if (hasStrokeTone) {
        uint8_t strokeA = std::clamp<uint8_t>(sampledStroke.A, 32, 110);
        pal.pillStroke = Color{strokeA, sampledStroke.R, sampledStroke.G, sampledStroke.B};
        pal.modalStroke = Color{strokeA, sampledStroke.R, sampledStroke.G, sampledStroke.B};
    }

    return pal;
}

Brush CreateFluentModalBrush(const TaskbarThemePalette& pal) {
    try {
        AcrylicBrush acrylic;
        acrylic.BackgroundSource(AcrylicBackgroundSource::Backdrop);
        acrylic.TintColor(pal.modalTint);
        acrylic.TintOpacity(pal.modalTintOpacity);
        acrylic.FallbackColor(pal.modalFallback);
        return acrylic;
    } catch (...) {
        return SolidColorBrush(pal.modalFallback);
    }
}

void AttachFluentHover(
    const Border& target,
    Color restBg,
    Color hoverBg,
    bool hasBorderHover = false,
    Color restBorder = Color{0, 0, 0, 0},
    Color hoverBorder = Color{0, 0, 0, 0}) {
    auto weakTarget = winrt::make_weak(target);
    target.PointerEntered([weakTarget, hoverBg, hasBorderHover, hoverBorder](
                              const IInspectable&, const PointerRoutedEventArgs&) {
        if (auto b = weakTarget.get()) {
            try {
                b.Background(SolidColorBrush(hoverBg));
                if (hasBorderHover) {
                    b.BorderBrush(SolidColorBrush(hoverBorder));
                }
            } catch (...) {
            }
        }
    });
    target.PointerExited([weakTarget, restBg, hasBorderHover, restBorder](
                             const IInspectable&, const PointerRoutedEventArgs&) {
        if (auto b = weakTarget.get()) {
            try {
                b.Background(SolidColorBrush(restBg));
                if (hasBorderHover) {
                    b.BorderBrush(SolidColorBrush(restBorder));
                }
            } catch (...) {
            }
        }
    });
}

// -----------------------------------------------------------------------------
// Acrylic Layout Picker Modal (Native C++/WinRT XAML Flyout)
// -----------------------------------------------------------------------------

struct LayoutIconRect {
    double x;
    double y;
    double w;
    double h;
    double r;
    double opacity = 1.0;
};

struct LayoutOptionDef {
    const wchar_t* cliValue;
    const wchar_t* stateName;
    const wchar_t* displayLabel;
    std::vector<LayoutIconRect> rects;
};

const std::vector<LayoutOptionDef>& GetLayoutOptions() {
    static const std::vector<LayoutOptionDef> kOptions = {
        {L"bsp", L"BSP", L"BSP", {
            {2, 2, 11, 16, 1.5}, {15, 2, 11, 7, 1.5}, {15, 11, 11, 7, 1.5}
        }},
        {L"columns", L"Columns", L"Columns", {
            {2, 2, 6.5, 16, 1.5}, {10.75, 2, 6.5, 16, 1.5}, {19.5, 2, 6.5, 16, 1.5}
        }},
        {L"rows", L"Rows", L"Rows", {
            {2, 2, 24, 4.2, 1.2}, {2, 7.9, 24, 4.2, 1.2}, {2, 13.8, 24, 4.2, 1.2}
        }},
        {L"vertical-stack", L"VerticalStack", L"VerticalStack", {
            {2, 2, 14, 16, 1.5}, {18, 2, 8, 4.2, 1.2}, {18, 7.9, 8, 4.2, 1.2}, {18, 13.8, 8, 4.2, 1.2}
        }},
        {L"horizontal-stack", L"HorizontalStack", L"HorizontalStack", {
            {2, 2, 24, 9.5, 1.5}, {2, 13.5, 7, 4.5, 1.2}, {10.5, 13.5, 7, 4.5, 1.2}, {19, 13.5, 7, 4.5, 1.2}
        }},
        {L"grid", L"Grid", L"Grid", {
            {2, 2, 11, 7, 1.5}, {15, 2, 11, 7, 1.5}, {2, 11, 11, 7, 1.5}, {15, 11, 11, 7, 1.5}
        }},
        {L"ultrawide-vertical-stack", L"UltrawideVerticalStack", L"Ultrawide", {
            {2, 2, 5.5, 16, 1.2}, {9.25, 2, 9.5, 16, 1.5}, {20.5, 2, 5.5, 7, 1.2}, {20.5, 11, 5.5, 7, 1.2}
        }},
        {L"right-main-vertical-stack", L"RightMainVerticalStack", L"RightMain", {
            {2, 2, 8, 4.2, 1.2}, {2, 7.9, 8, 4.2, 1.2}, {2, 13.8, 8, 4.2, 1.2}, {12, 2, 14, 16, 1.5}
        }},
        {L"scrolling", L"Scrolling", L"Scrolling", {
            {2, 2, 10, 16, 1.5}, {14, 2, 10, 16, 1.5}, {25.5, 4, 2, 12, 1.0, 0.5}
        }},
    };
    return kOptions;
}

Canvas BuildWireframeIcon(const std::vector<LayoutIconRect>& rects, double width, double height, Color fillColor) {
    Canvas canvas;
    canvas.Width(width);
    canvas.Height(height);
    canvas.HorizontalAlignment(HorizontalAlignment::Center);
    canvas.VerticalAlignment(VerticalAlignment::Center);

    for (const auto& r : rects) {
        winrt::Windows::UI::Xaml::Shapes::Rectangle shape;
        shape.Width(r.w);
        shape.Height(r.h);
        shape.RadiusX(r.r);
        shape.RadiusY(r.r);
        shape.Fill(SolidColorBrush(fillColor));
        shape.Opacity(r.opacity);
        Canvas::SetLeft(shape, r.x);
        Canvas::SetTop(shape, r.y);
        canvas.Children().Append(shape);
    }

    return canvas;
}

void ShowIslandLayoutModalOnUiThread(
    void* frameIdentity,
    const FrameworkElement& anchor,
    const TaskbarThemePalette& pal,
    int monIndex,
    const ModSettings& settings,
    const KomorebiState& state) {
    if (g_unloading.load() || !anchor || monIndex < 0 ||
        static_cast<size_t>(monIndex) >= state.monitors.size()) {
        return;
    }

    const MonitorState& mon = state.monitors[monIndex];
    int wsIndex = mon.focusedWorkspaceIndex;

    // Toggle behavior (like Windows 11 Start Menu): extract any open flyout under the
    // lock and call Hide() AFTER releasing g_widgetsMutex (Hide() fires Closing synchronously).
    // Keep activeFlyout + tokens tracked until Closed (or RemoveWidgetInstanceOnUiThread)
    // so an unload during the close animation can still revoke handlers cleanly.
    Flyout toHide = nullptr;
    Flyout staleClosing = nullptr;
    winrt::event_token staleClosingTok{};
    winrt::event_token staleClosedTok{};
    bool closeOnly = false;
    {
        std::lock_guard lock(g_widgetsMutex);
        for (auto& w : g_widgets) {
            if (w.frameIdentity == frameIdentity) {
                if (w.flyoutOpen) {
                    w.flyoutOpen = false;
                    w.lastFlyoutClosedTick = GetTickCount64();
                    toHide = w.activeFlyout.get();
                    closeOnly = true;
                } else if (w.lastFlyoutClosedTick != 0 &&
                           (GetTickCount64() - w.lastFlyoutClosedTick) < 350) {
                    w.lastFlyoutClosedTick = 0;
                    closeOnly = true;
                } else if (auto prev = w.activeFlyout.get()) {
                    // Detach any previous flyout still finishing its close animation
                    staleClosing = prev;
                    staleClosingTok = w.flyoutClosingToken;
                    staleClosedTok = w.flyoutClosedToken;
                    w.activeFlyout = nullptr;
                    w.flyoutClosingToken = {};
                    w.flyoutClosedToken = {};
                }
                break;
            }
        }
    }
    if (toHide) {
        try {
            toHide.Hide();
        } catch (...) {
        }
    }
    if (closeOnly) {
        return;
    }
    if (staleClosing) {
        try {
            if (staleClosingTok.value != 0) {
                staleClosing.Closing(staleClosingTok);
            }
            if (staleClosedTok.value != 0) {
                staleClosing.Closed(staleClosedTok);
            }
            staleClosing.AreOpenCloseAnimationsEnabled(false);
            staleClosing.Hide();
            staleClosing.Content(nullptr);
        } catch (...) {
        }
    }

    Flyout flyout;
    flyout.ShouldConstrainToRootBounds(false);
    flyout.AreOpenCloseAnimationsEnabled(true);
    flyout.LightDismissOverlayMode(LightDismissOverlayMode::Off);

    switch (settings.position) {
        case Position::Left:
            flyout.Placement(FlyoutPlacementMode::TopEdgeAlignedLeft);
            break;
        case Position::Right:
            flyout.Placement(FlyoutPlacementMode::TopEdgeAlignedRight);
            break;
        case Position::Center:
        default:
            flyout.Placement(FlyoutPlacementMode::Top);
            break;
    }

    // Strip default FlyoutPresenter chrome and disable default shadow so bottom margin stays invisible
    try {
        Style presenterStyle(winrt::xaml_typename<FlyoutPresenter>());
        presenterStyle.Setters().Append(
            Setter(Control::PaddingProperty(), winrt::box_value(Thickness{0, 0, 0, 0})));
        presenterStyle.Setters().Append(
            Setter(Control::BackgroundProperty(), SolidColorBrush(Color{0, 0, 0, 0})));
        presenterStyle.Setters().Append(
            Setter(Control::BorderThicknessProperty(), winrt::box_value(Thickness{0, 0, 0, 0})));
        presenterStyle.Setters().Append(
            Setter(Control::CornerRadiusProperty(), winrt::box_value(CornerRadius{12, 12, 12, 12})));
        presenterStyle.Setters().Append(
            Setter(FrameworkElement::MinWidthProperty(), winrt::box_value(0.0)));
        presenterStyle.Setters().Append(
            Setter(FrameworkElement::MinHeightProperty(), winrt::box_value(0.0)));
        presenterStyle.Setters().Append(
            Setter(FlyoutPresenter::IsDefaultShadowEnabledProperty(), winrt::box_value(false)));
        flyout.FlyoutPresenterStyle(presenterStyle);
    } catch (...) {
    }

    const FontFamily fluentFont(L"Segoe UI Variable Text");
    Color activeTileBg = Color{58, pal.accent.R, pal.accent.G, pal.accent.B};
    Color activeTileHoverBg = Color{78, pal.accent.R, pal.accent.G, pal.accent.B};
    Color activeTileStroke = Color{185, pal.accent.R, pal.accent.G, pal.accent.B};
    Color activeIconColor = pal.isLight ? pal.accent : Color{255, 255, 255, 255};

    Border islandCard;
    islandCard.Width(336);
    islandCard.Background(CreateFluentModalBrush(pal));
    islandCard.BorderBrush(SolidColorBrush(pal.modalStroke));
    islandCard.BorderThickness(Thickness{1, 1, 1, 1});
    islandCard.CornerRadius(CornerRadius{12, 12, 12, 12});
    islandCard.Padding(Thickness{12, 10, 12, 12});
    islandCard.Margin(Thickness{0, 0, 0, 12});

    StackPanel rootStack;
    rootStack.Orientation(Orientation::Vertical);
    rootStack.Spacing(10);

    // 1. Top 3-column Fluent quick-action bar (Monocle, Float, Pause/Resume)
    Grid actionsGrid;
    actionsGrid.ColumnSpacing(6);
    for (int c = 0; c < 3; ++c) {
        ColumnDefinition cd;
        cd.Width(GridLength{1, GridUnitType::Star});
        actionsGrid.ColumnDefinitions().Append(cd);
    }

    auto makeActionButton = [&](int col,
                                const std::wstring& label,
                                const std::vector<LayoutIconRect>& iconRects,
                                bool isActive,
                                Color activeBg,
                                Color activeBorder,
                                Color activeFg,
                                auto onClick) {
        Color restBg = isActive ? activeBg : pal.chipBg;
        Color hoverBg = isActive
                            ? Color{static_cast<uint8_t>(std::min(255, static_cast<int>(activeBg.A) + 28)),
                                    activeBg.R, activeBg.G, activeBg.B}
                            : pal.chipHoverBg;
        Color restStroke = isActive ? activeBorder : pal.tileBorder;
        Color hoverStroke = isActive ? activeBorder : pal.tileHoverBorder;
        Color fg = isActive ? activeFg : pal.textSecondary;

        Border btn;
        btn.CornerRadius(CornerRadius{8, 8, 8, 8});
        btn.Padding(Thickness{8, 6, 8, 6});
        btn.Background(SolidColorBrush(restBg));
        btn.BorderBrush(SolidColorBrush(restStroke));
        btn.BorderThickness(Thickness{1, 1, 1, 1});

        StackPanel inner;
        inner.Orientation(Orientation::Horizontal);
        inner.Spacing(6);
        inner.HorizontalAlignment(HorizontalAlignment::Center);
        inner.VerticalAlignment(VerticalAlignment::Center);

        inner.Children().Append(BuildWireframeIcon(iconRects, 14, 14, fg));

        TextBlock tb;
        tb.Text(label);
        tb.FontFamily(fluentFont);
        tb.FontSize(11.5);
        tb.FontWeight(isActive ? FontWeight{600} : FontWeight{500});
        tb.Foreground(SolidColorBrush(fg));
        tb.VerticalAlignment(VerticalAlignment::Center);
        inner.Children().Append(tb);

        btn.Child(inner);
        AttachFluentHover(btn, restBg, hoverBg, true, restStroke, hoverStroke);

        btn.PointerPressed([onClick](const IInspectable&, const PointerRoutedEventArgs& args) {
            if (g_unloading.load()) {
                return;
            }
            try {
                if (args.GetCurrentPoint(nullptr).Properties().IsLeftButtonPressed()) {
                    args.Handled(true);
                    onClick();
                }
            } catch (...) {
            }
        });

        Grid::SetColumn(btn, col);
        actionsGrid.Children().Append(btn);
    };

    int focusedMonIdx = state.focusedMonitorIndex;
    auto weakFlyout = winrt::make_weak(flyout);

    makeActionButton(
        0,
        L"Monocle",
        {{1.5, 2.0, 11.0, 10.0, 1.8}},
        mon.isMonocle,
        Color{64, pal.accent.R, pal.accent.G, pal.accent.B},
        Color{180, pal.accent.R, pal.accent.G, pal.accent.B},
        pal.isLight ? pal.accent : Color{255, 255, 255, 255},
        [monIndex, focusedMonIdx, weakFlyout]() {
            RunMonitorScopedToggleAsync(monIndex, focusedMonIdx, L"toggle-monocle");
            if (auto f = weakFlyout.get()) {
                f.Hide();
            }
        });

    makeActionButton(
        1,
        L"Float",
        {{1.5, 4.5, 7.5, 7.5, 1.4, 0.55}, {5.0, 2.0, 7.5, 7.5, 1.4, 1.0}},
        mon.isFloating,
        Color{62, 168, 85, 247},
        Color{170, 168, 85, 247},
        pal.isLight ? Color{255, 126, 34, 206} : Color{255, 216, 180, 254},
        [monIndex, focusedMonIdx, weakFlyout]() {
            RunMonitorScopedToggleAsync(monIndex, focusedMonIdx, L"toggle-tiling");
            if (auto f = weakFlyout.get()) {
                f.Hide();
            }
        });

    makeActionButton(
        2,
        state.isPaused ? L"Resume" : L"Pause",
        state.isPaused
            ? std::vector<LayoutIconRect>{{3.0, 2.5, 8.0, 9.0, 2.0}}
            : std::vector<LayoutIconRect>{{3.0, 2.5, 3.0, 9.0, 1.0}, {8.0, 2.5, 3.0, 9.0, 1.0}},
        state.isPaused,
        Color{62, 245, 158, 11},
        Color{175, 245, 158, 11},
        pal.isLight ? Color{255, 180, 83, 9} : Color{255, 252, 211, 77},
        [weakFlyout]() {
            RunKomorebicAsync(L"toggle-pause");
            if (auto f = weakFlyout.get()) {
                f.Hide();
            }
        });

    rootStack.Children().Append(actionsGrid);

    // 2. Subtle horizontal divider
    Border sep;
    sep.Height(1);
    sep.Background(SolidColorBrush(pal.divider));
    rootStack.Children().Append(sep);

    // 3. 3x3 Visual Layout Grid
    Grid layoutGrid;
    layoutGrid.RowSpacing(6);
    layoutGrid.ColumnSpacing(6);
    for (int c = 0; c < 3; ++c) {
        ColumnDefinition cd;
        cd.Width(GridLength{1, GridUnitType::Star});
        layoutGrid.ColumnDefinitions().Append(cd);
    }
    for (int r = 0; r < 3; ++r) {
        RowDefinition rd;
        rd.Height(GridLength{0, GridUnitType::Auto});
        layoutGrid.RowDefinitions().Append(rd);
    }

    const auto& options = GetLayoutOptions();
    for (size_t idx = 0; idx < options.size(); ++idx) {
        const auto& opt = options[idx];
        bool isCurrent = !state.isPaused && !mon.isMonocle && !mon.isFloating &&
                         (_wcsicmp(mon.layout.c_str(), opt.stateName) == 0);

        Color restBg = isCurrent ? activeTileBg : pal.tileBg;
        Color hoverBg = isCurrent ? activeTileHoverBg : pal.tileHoverBg;
        Color restBorder = isCurrent ? activeTileStroke : pal.tileBorder;
        Color hoverBorder = isCurrent ? activeTileStroke : pal.tileHoverBorder;

        Border tile;
        tile.CornerRadius(CornerRadius{8, 8, 8, 8});
        tile.Padding(Thickness{4, 8, 4, 8});
        tile.Background(SolidColorBrush(restBg));
        tile.BorderBrush(SolidColorBrush(restBorder));
        tile.BorderThickness(Thickness{1, 1, 1, 1});

        StackPanel tileContent;
        tileContent.Orientation(Orientation::Vertical);
        tileContent.Spacing(5);
        tileContent.HorizontalAlignment(HorizontalAlignment::Center);

        tileContent.Children().Append(
            BuildWireframeIcon(opt.rects, 28, 20, isCurrent ? activeIconColor : pal.textSecondary));

        TextBlock lbl;
        lbl.Text(opt.displayLabel);
        lbl.FontFamily(fluentFont);
        lbl.FontSize(11);
        lbl.FontWeight(isCurrent ? FontWeight{600} : FontWeight{500});
        lbl.Foreground(SolidColorBrush(isCurrent ? pal.textPrimary : pal.textSecondary));
        lbl.HorizontalAlignment(HorizontalAlignment::Center);
        lbl.TextTrimming(TextTrimming::CharacterEllipsis);
        tileContent.Children().Append(lbl);

        tile.Child(tileContent);

        AttachFluentHover(tile, restBg, hoverBg, true, restBorder, hoverBorder);

        std::wstring cliVal = opt.cliValue;
        bool wasFloating = mon.isFloating;
        tile.PointerPressed(
            [monIndex, wsIndex, focusedMonIdx, cliVal, wasFloating, weakFlyout](
                const IInspectable&, const PointerRoutedEventArgs& args) {
                if (g_unloading.load()) {
                    return;
                }
                try {
                    if (args.GetCurrentPoint(nullptr).Properties().IsLeftButtonPressed()) {
                        args.Handled(true);
                        RunLayoutSwitchAsync(monIndex, wsIndex, focusedMonIdx, cliVal, wasFloating);
                        if (auto f = weakFlyout.get()) {
                            f.Hide();
                        }
                    }
                } catch (...) {
                }
            });

        Grid::SetRow(tile, static_cast<int32_t>(idx / 3));
        Grid::SetColumn(tile, static_cast<int32_t>(idx % 3));
        layoutGrid.Children().Append(tile);
    }

    rootStack.Children().Append(layoutGrid);
    islandCard.Child(rootStack);
    flyout.Content(islandCard);

    winrt::event_token closingTok = flyout.Closing(
        [frameIdentity](const FlyoutBase&, const FlyoutBaseClosingEventArgs&) {
            std::lock_guard lock(g_widgetsMutex);
            for (auto& w : g_widgets) {
                if (w.frameIdentity == frameIdentity) {
                    w.flyoutOpen = false;
                    w.lastFlyoutClosedTick = GetTickCount64();
                    break;
                }
            }
        });
    winrt::event_token closedTok = flyout.Closed(
        [frameIdentity](const IInspectable& sender, const IInspectable&) {
            std::lock_guard lock(g_widgetsMutex);
            for (auto& w : g_widgets) {
                if (w.frameIdentity == frameIdentity) {
                    // A newer picker may already be open; only forget this one.
                    auto current = w.activeFlyout.get();
                    if (current && current == sender) {
                        w.activeFlyout = nullptr;
                        w.flyoutClosingToken = {};
                        w.flyoutClosedToken = {};
                        w.lastFlyoutClosedTick = GetTickCount64();
                    }
                    break;
                }
            }
        });

    {
        std::lock_guard lock(g_widgetsMutex);
        for (auto& w : g_widgets) {
            if (w.frameIdentity == frameIdentity) {
                w.flyoutOpen = true;
                w.activeFlyout = winrt::make_weak(flyout);
                w.flyoutClosingToken = closingTok;
                w.flyoutClosedToken = closedTok;
                break;
            }
        }
    }

    try {
        flyout.ShowAt(anchor);
    } catch (const winrt::hresult_error& ex) {
        Wh_Log(L"Flyout ShowAt failed: 0x%08X %s",
               static_cast<uint32_t>(ex.code()),
               ex.message().c_str());
    } catch (...) {
    }
}

// -----------------------------------------------------------------------------
// XAML Visual Tree helpers & UI Rendering
// -----------------------------------------------------------------------------

FrameworkElement FindChildByName(const DependencyObject& parent, std::wstring_view targetName) {
    if (!parent) {
        return nullptr;
    }
    int32_t count = VisualTreeHelper::GetChildrenCount(parent);
    for (int32_t i = 0; i < count; ++i) {
        DependencyObject child = VisualTreeHelper::GetChild(parent, i);
        if (auto fe = child.try_as<FrameworkElement>()) {
            if (fe.Name() == targetName) {
                return fe;
            }
        }
        if (auto nested = FindChildByName(child, targetName)) {
            return nested;
        }
    }
    return nullptr;
}

FrameworkElement FindChildByClassName(const DependencyObject& parent, std::wstring_view targetClass) {
    if (!parent) {
        return nullptr;
    }
    int32_t count = VisualTreeHelper::GetChildrenCount(parent);
    for (int32_t i = 0; i < count; ++i) {
        DependencyObject child = VisualTreeHelper::GetChild(parent, i);
        if (auto fe = child.try_as<FrameworkElement>()) {
            try {
                if (winrt::get_class_name(fe) == targetClass) {
                    return fe;
                }
            } catch (...) {
            }
        }
        if (auto nested = FindChildByClassName(child, targetClass)) {
            return nested;
        }
    }
    return nullptr;
}

FrameworkElement FindSystemTrayElement(const FrameworkElement& taskbarFrame) {
    try {
        DependencyObject searchRoot = taskbarFrame;
        if (auto xamlRoot = taskbarFrame.XamlRoot()) {
            if (auto content = xamlRoot.Content()) {
                searchRoot = content;
            }
        }
        if (auto byClass = FindChildByClassName(searchRoot, L"SystemTray.SystemTrayFrame")) {
            return byClass;
        }
        if (auto byName = FindChildByName(searchRoot, L"SystemTrayFrame")) {
            return byName;
        }
    } catch (...) {
    }
    return nullptr;
}

void AttachSystemTrayWatcher(TaskbarWidgetInstance& inst, const FrameworkElement& trayFe) {
    if (!trayFe) {
        return;
    }
    void* frameIdentity = inst.frameIdentity;
    inst.systemTrayFrame = winrt::make_weak(trayFe);
    inst.traySizeChangedToken = trayFe.SizeChanged(
        [frameIdentity](const IInspectable&, const SizeChangedEventArgs&) {
            if (GetSettingsSnapshot().position == Position::Right) {
                UpdateWidgetInstanceOnUiThread(frameIdentity, true, false);
            }
        });
}

double GetWin32TrayNotifyWidthDips(HMONITOR hMonitor, bool isPrimary) {
    HWND hTaskbarWnd = nullptr;
    if (isPrimary) {
        hTaskbarWnd = FindWindowW(L"Shell_TrayWnd", nullptr);
    } else if (hMonitor) {
        HWND hSec = nullptr;
        while ((hSec = FindWindowExW(nullptr, hSec, L"Shell_SecondaryTrayWnd", nullptr)) != nullptr) {
            if (MonitorFromWindow(hSec, MONITOR_DEFAULTTONEAREST) == hMonitor) {
                hTaskbarWnd = hSec;
                break;
            }
        }
    }
    if (!hTaskbarWnd) {
        return 0.0;
    }

    HWND hTray = FindWindowExW(hTaskbarWnd, nullptr, L"TrayNotifyWnd", nullptr);
    if (!hTray) {
        hTray = FindWindowExW(hTaskbarWnd, nullptr, L"ClockButton", nullptr);
    }
    if (!hTray) {
        return 0.0;
    }

    RECT rc{};
    if (!GetWindowRect(hTray, &rc)) {
        return 0.0;
    }
    double scale = static_cast<double>(GetDpiForWindow(hTaskbarWnd)) / 96.0;
    if (scale <= 0.0) {
        scale = 1.0;
    }
    double w = static_cast<double>(rc.right - rc.left) / scale;
    return (w > 0.0 && w < 1200.0) ? w : 0.0;
}

bool IsDarkColor(Color c) {
    double luminance = (0.299 * c.R + 0.587 * c.G + 0.114 * c.B) / 255.0;
    return luminance < 0.55;
}

void ApplyWidgetContentsOnUiThread(
    void* frameIdentity,
    const Grid& rootGrid,
    const FrameworkElement& systemTrayFrame,
    const Border& pill,
    const StackPanel& panel,
    HMONITOR hMonitor,
    bool isPrimary,
    const TaskbarThemePalette& pal,
    const ModSettings& settings,
    const KomorebiState& state) {
    if (settings.multiMonitorMode == MultiMonitorMode::PrimaryOnly && !isPrimary) {
        pill.Visibility(Visibility::Collapsed);
        return;
    }

    if (!state.connected && settings.hideWhenDisconnected) {
        pill.Visibility(Visibility::Collapsed);
        return;
    }

    int targetMonitorIdx = ResolveMonitorIndex(state, hMonitor, settings.multiMonitorMode);
    const MonitorState* monPtr = (state.connected && targetMonitorIdx >= 0 &&
                                  static_cast<size_t>(targetMonitorIdx) < state.monitors.size())
                                     ? &state.monitors[targetMonitorIdx]
                                     : nullptr;

    bool hasSingleWorkspace = (monPtr && monPtr->workspaces.size() <= 1);
    if (state.connected && hasSingleWorkspace &&
        settings.singleWorkspaceBehavior == SingleWorkspaceBehavior::HideAll) {
        pill.Visibility(Visibility::Collapsed);
        return;
    }

    pill.Visibility(Visibility::Visible);

    // Alignment & horizontal offset (auto-clears Windows System Tray when aligned Right)
    switch (settings.position) {
        case Position::Left:
            pill.HorizontalAlignment(HorizontalAlignment::Left);
            pill.Margin(Thickness{static_cast<double>(settings.horizontalOffset), 0, 0, 0});
            break;
        case Position::Center:
            pill.HorizontalAlignment(HorizontalAlignment::Center);
            pill.Margin(Thickness{static_cast<double>(settings.horizontalOffset), 0, 0, 0});
            break;
        case Position::Right: {
            double trayWidth = 0.0;
            if (systemTrayFrame) {
                try {
                    double w = systemTrayFrame.ActualWidth();
                    if (w > 0.0 && w < 1200.0) {
                        trayWidth = w;
                    }
                } catch (...) {
                }
            }
            if (trayWidth <= 0.0) {
                trayWidth = GetWin32TrayNotifyWidthDips(hMonitor, isPrimary);
            }
            pill.HorizontalAlignment(HorizontalAlignment::Right);
            pill.Margin(Thickness{0, 0, trayWidth + static_cast<double>(settings.horizontalOffset), 0});
            break;
        }
    }

    const FontFamily fluentFont(L"Segoe UI Variable Text");

    double taskbarHeight = rootGrid.ActualHeight();
    bool isCompactTaskbar = (taskbarHeight > 0.0 && taskbarHeight <= 38.0);
    double effectiveFontSize = settings.fontSize;
    if (isCompactTaskbar) {
        double maxFitFont = std::max(9.0, taskbarHeight * 0.36);
        effectiveFontSize = std::min(settings.fontSize, maxFitFont);
        pill.MaxHeight(std::max(18.0, taskbarHeight - 4.0));
    } else {
        pill.MaxHeight(std::numeric_limits<double>::infinity());
    }

    double pillPadH = isCompactTaskbar ? 4.0 : 5.0;
    double pillPadV = isCompactTaskbar ? 1.0 : 2.5;
    double badgePadH = isCompactTaskbar ? 5.0 : 7.0;
    double badgePadV = isCompactTaskbar ? 0.5 : 1.5;
    double pillRadius = isCompactTaskbar ? 5.0 : 6.0;
    double badgeRadius = isCompactTaskbar ? 3.5 : 4.0;
    panel.Spacing(isCompactTaskbar ? 2.0 : 2.5);

    switch (settings.widgetStyle) {
        case WidgetStyle::Pill:
            pill.Background(SolidColorBrush(pal.pillBg));
            pill.BorderBrush(SolidColorBrush(pal.pillStroke));
            pill.BorderThickness(Thickness{1, 1, 1, 1});
            pill.CornerRadius(CornerRadius{pillRadius, pillRadius, pillRadius, pillRadius});
            pill.Padding(Thickness{pillPadH, pillPadV, pillPadH, pillPadV});
            break;
        case WidgetStyle::Outlined:
            pill.Background(SolidColorBrush(Color{1, 0, 0, 0})); // keeps hit-testing active
            pill.BorderBrush(SolidColorBrush(pal.pillStroke));
            pill.BorderThickness(Thickness{1, 1, 1, 1});
            pill.CornerRadius(CornerRadius{pillRadius, pillRadius, pillRadius, pillRadius});
            pill.Padding(Thickness{pillPadH, pillPadV, pillPadH, pillPadV});
            break;
        case WidgetStyle::Minimal:
            pill.Background(SolidColorBrush(Color{1, 0, 0, 0}));
            pill.BorderBrush(nullptr);
            pill.BorderThickness(Thickness{0, 0, 0, 0});
            pill.CornerRadius(CornerRadius{badgeRadius, badgeRadius, badgeRadius, badgeRadius});
            pill.Padding(Thickness{isCompactTaskbar ? 2.0 : 4.0, isCompactTaskbar ? 0.0 : 2.0,
                                   isCompactTaskbar ? 2.0 : 4.0, isCompactTaskbar ? 0.0 : 2.0});
            break;
    }

    panel.Children().Clear();

    if (!state.connected || !monPtr) {
        TextBlock offlineText;
        offlineText.Text(L"Komorebi");
        offlineText.FontFamily(fluentFont);
        offlineText.FontSize(effectiveFontSize);
        offlineText.Foreground(SolidColorBrush(pal.textMuted));
        offlineText.VerticalAlignment(VerticalAlignment::Center);
        offlineText.Margin(Thickness{4, 0, 4, 0});
        panel.Children().Append(offlineText);
        return;
    }

    const MonitorState& mon = *monPtr;
    bool suppressWorkspaces =
        hasSingleWorkspace &&
        settings.singleWorkspaceBehavior == SingleWorkspaceBehavior::HideWorkspaces;

    bool showedWorkspaces = false;

    // 1. Workspaces section
    if (!suppressWorkspaces &&
        settings.workspaceFormat != WorkspaceFormat::Hidden &&
        !mon.workspaces.empty()) {
        if (settings.workspaceFormat == WorkspaceFormat::Compact) {
            showedWorkspaces = true;
            std::wstring compactLabel =
                std::to_wstring(mon.focusedWorkspaceIndex + 1) + L"/" +
                std::to_wstring(mon.workspaces.size());

            Border badge;
            badge.Background(SolidColorBrush(pal.accent));
            badge.CornerRadius(CornerRadius{badgeRadius, badgeRadius, badgeRadius, badgeRadius});
            badge.Padding(Thickness{badgePadH, badgePadV, badgePadH, badgePadV});
            badge.VerticalAlignment(VerticalAlignment::Center);

            TextBlock tb;
            tb.Text(compactLabel);
            tb.FontFamily(fluentFont);
            tb.FontSize(effectiveFontSize);
            tb.FontWeight(FontWeight{600});
            tb.Foreground(SolidColorBrush(pal.accentText));
            tb.VerticalAlignment(VerticalAlignment::Center);
            badge.Child(tb);

            panel.Children().Append(badge);
        } else {
            for (size_t i = 0; i < mon.workspaces.size(); ++i) {
                const auto& ws = mon.workspaces[i];
                bool isActive = (static_cast<int>(i) == mon.focusedWorkspaceIndex);

                if (settings.hideEmptyWorkspaces && !isActive && !ws.hasWindows) {
                    continue;
                }

                showedWorkspaces = true;

                Border badge;
                badge.VerticalAlignment(VerticalAlignment::Center);

                if (settings.workspaceFormat == WorkspaceFormat::Dots) {
                    Color restBg{1, 0, 0, 0};
                    badge.CornerRadius(CornerRadius{badgeRadius, badgeRadius, badgeRadius, badgeRadius});
                    badge.Padding(Thickness{isCompactTaskbar ? 3.5 : 4.5, isCompactTaskbar ? 4.0 : 6.0,
                                            isCompactTaskbar ? 3.5 : 4.5, isCompactTaskbar ? 4.0 : 6.0});
                    badge.Background(SolidColorBrush(restBg));

                    Border dot;
                    double dotSize = isActive
                                         ? (isCompactTaskbar ? 6.0 : 7.0)
                                         : (isCompactTaskbar ? 4.5 : 5.5);
                    double dotR = dotSize * 0.5;
                    dot.Width(dotSize);
                    dot.Height(dotSize);
                    dot.CornerRadius(CornerRadius{dotR, dotR, dotR, dotR});
                    dot.HorizontalAlignment(HorizontalAlignment::Center);
                    dot.VerticalAlignment(VerticalAlignment::Center);
                    dot.Background(SolidColorBrush(
                        isActive ? pal.accent : (ws.hasWindows ? pal.occupiedDot : pal.textMuted)));
                    badge.Child(dot);

                    if (settings.enableInteractivity) {
                        AttachFluentHover(badge, restBg, pal.hoverBg);
                    }
                } else {
                    std::wstring label;
                    if (settings.workspaceFormat == WorkspaceFormat::Names && !ws.name.empty()) {
                        label = ws.name;
                    } else {
                        label = std::to_wstring(i + 1);
                    }

                    Color restBg = isActive ? pal.accent : Color{1, 0, 0, 0};
                    Color hoverBg = isActive
                                        ? Color{230, pal.accent.R, pal.accent.G, pal.accent.B}
                                        : pal.hoverBg;

                    badge.CornerRadius(CornerRadius{badgeRadius, badgeRadius, badgeRadius, badgeRadius});
                    badge.Padding(Thickness{badgePadH, badgePadV, badgePadH, badgePadV});
                    badge.Background(SolidColorBrush(restBg));

                    TextBlock tb;
                    tb.Text(label);
                    tb.FontFamily(fluentFont);
                    tb.FontSize(effectiveFontSize);
                    tb.FontWeight(isActive ? FontWeight{600} : FontWeight{500});
                    tb.Foreground(SolidColorBrush(
                        isActive ? pal.accentText : (ws.hasWindows ? pal.textPrimary : pal.textMuted)));
                    tb.HorizontalAlignment(HorizontalAlignment::Center);
                    tb.VerticalAlignment(VerticalAlignment::Center);
                    badge.Child(tb);

                    if (settings.enableInteractivity) {
                        AttachFluentHover(badge, restBg, hoverBg);
                    }
                }

                if (settings.enableInteractivity) {
                    int monIndex = targetMonitorIdx;
                    size_t wsIndex = i;
                    bool perMon = (settings.multiMonitorMode == MultiMonitorMode::PerMonitor);
                    badge.PointerPressed([monIndex, wsIndex, perMon](const IInspectable&, const PointerRoutedEventArgs& args) {
                        if (g_unloading.load()) {
                            return;
                        }
                        try {
                            auto pt = args.GetCurrentPoint(nullptr);
                            if (pt.Properties().IsLeftButtonPressed()) {
                                args.Handled(true);
                                std::wstring cmd;
                                if (perMon && monIndex >= 0) {
                                    cmd = L"focus-monitor-workspace " +
                                          std::to_wstring(monIndex) + L" " +
                                          std::to_wstring(wsIndex);
                                } else {
                                    cmd = L"focus-workspace " + std::to_wstring(wsIndex);
                                }
                                RunKomorebicAsync(std::move(cmd));
                            }
                        } catch (...) {
                        }
                    });
                }

                panel.Children().Append(badge);
            }
        }
    }

    // 2. Layout section (click opens Acrylic Layout Picker Modal)
    if (settings.layoutFormat != LayoutFormat::Hidden) {
        if (showedWorkspaces) {
            Border divider;
            divider.Width(1);
            divider.Height(std::max(8.0, effectiveFontSize - (isCompactTaskbar ? 1.0 : 0.0)));
            divider.Background(SolidColorBrush(pal.divider));
            divider.VerticalAlignment(VerticalAlignment::Center);
            divider.Margin(Thickness{isCompactTaskbar ? 2.0 : 3.0, 0, isCompactTaskbar ? 2.0 : 3.0, 0});
            panel.Children().Append(divider);
        }

        std::wstring layoutText = FormatLayoutLabel(state.isPaused, mon, settings.layoutFormat);

        Border layoutBadge;
        layoutBadge.CornerRadius(CornerRadius{badgeRadius, badgeRadius, badgeRadius, badgeRadius});
        layoutBadge.Padding(Thickness{badgePadH, badgePadV, badgePadH, badgePadV});
        layoutBadge.VerticalAlignment(VerticalAlignment::Center);

        Color layoutRestBg{1, 0, 0, 0};
        Color layoutTextColor = pal.textPrimary;
        if (state.isPaused) {
            layoutRestBg = Color{55, 245, 158, 11};
            layoutTextColor = pal.isLight ? Color{255, 160, 82, 0} : Color{255, 252, 211, 77};
        } else if (mon.isMonocle) {
            layoutRestBg = Color{52, pal.accent.R, pal.accent.G, pal.accent.B};
            layoutTextColor = pal.isLight ? pal.accent : Color{255, 255, 255, 255};
        } else if (mon.isFloating) {
            layoutRestBg = Color{55, 168, 85, 247};
            layoutTextColor = pal.isLight ? Color{255, 126, 34, 206} : Color{255, 216, 180, 254};
        }
        layoutBadge.Background(SolidColorBrush(layoutRestBg));

        TextBlock tb;
        tb.Text(layoutText);
        tb.FontFamily(fluentFont);
        tb.FontSize(effectiveFontSize);
        tb.FontWeight((state.isPaused || mon.isMonocle || mon.isFloating) ? FontWeight{600} : FontWeight{500});
        tb.Foreground(SolidColorBrush(layoutTextColor));
        tb.VerticalAlignment(VerticalAlignment::Center);
        layoutBadge.Child(tb);

        if (settings.enableInteractivity) {
            Color layoutHoverBg = (layoutRestBg.A > 10)
                                      ? Color{static_cast<uint8_t>(std::min(255, static_cast<int>(layoutRestBg.A) + 28)),
                                              layoutRestBg.R, layoutRestBg.G, layoutRestBg.B}
                                      : pal.hoverBg;
            AttachFluentHover(layoutBadge, layoutRestBg, layoutHoverBg);

            int monIndex = targetMonitorIdx;
            auto weakPill = winrt::make_weak(pill);
            auto weakRoot = winrt::make_weak(rootGrid);
            layoutBadge.PointerPressed(
                [frameIdentity, monIndex, weakPill, weakRoot](
                    const IInspectable&, const PointerRoutedEventArgs& args) {
                    if (g_unloading.load()) {
                        return;
                    }
                    try {
                        auto pt = args.GetCurrentPoint(nullptr);
                        if (pt.Properties().IsLeftButtonPressed()) {
                            args.Handled(true);
                            if (auto anchor = weakPill.get()) {
                                ModSettings curSettings = GetSettingsSnapshot();
                                KomorebiState curState = GetKomorebiStateSnapshot();
                                TaskbarThemePalette livePal =
                                    SampleTaskbarTheme(weakRoot.get(), curSettings);
                                ShowIslandLayoutModalOnUiThread(
                                    frameIdentity,
                                    anchor,
                                    livePal,
                                    monIndex,
                                    curSettings,
                                    curState);
                            }
                        }
                    } catch (...) {
                    }
                });
        }

        panel.Children().Append(layoutBadge);
    }

    if (panel.Children().Size() == 0) {
        pill.Visibility(Visibility::Collapsed);
    }
}

void RemoveWidgetInstanceOnUiThread(TaskbarWidgetInstance& inst) {
    UnregisterKnownFrameThis(inst.rawThis);

    try {
        if (auto flyout = inst.activeFlyout.get()) {
            if (inst.flyoutClosingToken.value != 0) {
                flyout.Closing(inst.flyoutClosingToken);
                inst.flyoutClosingToken = {};
            }
            if (inst.flyoutClosedToken.value != 0) {
                flyout.Closed(inst.flyoutClosedToken);
                inst.flyoutClosedToken = {};
            }
            flyout.AreOpenCloseAnimationsEnabled(false);
            flyout.Hide();
            flyout.Content(nullptr);
        }
        inst.flyoutOpen = false;
        inst.activeFlyout = nullptr;
    } catch (...) {
    }

    try {
        if (auto panel = inst.contentPanel.get()) {
            panel.Children().Clear();
        }
    } catch (...) {
    }

    try {
        if (auto pill = inst.pillBorder.get()) {
            if (inst.wheelToken.value != 0) {
                pill.PointerWheelChanged(inst.wheelToken);
                inst.wheelToken = {};
            }
            if (inst.enteredToken.value != 0) {
                pill.PointerEntered(inst.enteredToken);
                inst.enteredToken = {};
            }
            if (inst.loadedToken.value != 0) {
                pill.Loaded(inst.loadedToken);
                inst.loadedToken = {};
            }
            pill.Child(nullptr);
        }
    } catch (...) {
    }

    try {
        if (auto rootGrid = inst.rootGrid.get()) {
            if (inst.themeChangedToken.value != 0) {
                rootGrid.ActualThemeChanged(inst.themeChangedToken);
                inst.themeChangedToken = {};
            }
            if (inst.sizeChangedToken.value != 0) {
                rootGrid.SizeChanged(inst.sizeChangedToken);
                inst.sizeChangedToken = {};
            }
            if (auto pill = inst.pillBorder.get()) {
                uint32_t idx = 0;
                if (rootGrid.Children().IndexOf(pill, idx)) {
                    rootGrid.Children().RemoveAt(idx);
                }
            }
        }
    } catch (...) {
    }

    try {
        if (auto trayFe = inst.systemTrayFrame.get()) {
            if (inst.traySizeChangedToken.value != 0) {
                trayFe.SizeChanged(inst.traySizeChangedToken);
                inst.traySizeChangedToken = {};
            }
        }
    } catch (...) {
    }
}

void UpdateWidgetInstanceOnUiThread(void* frameIdentity, bool forceRebuild, bool refreshTheme) {
    if (g_unloading.load()) {
        return;
    }

    FrameworkElement taskbarFrame = nullptr;
    Grid rootGrid = nullptr;
    FrameworkElement systemTrayFrame = nullptr;
    Border pill = nullptr;
    StackPanel panel = nullptr;
    HMONITOR hMonitor = nullptr;
    bool isPrimary = true;
    bool monitorResolved = false;
    bool paletteValid = false;
    TaskbarThemePalette pal;
    bool hasRendered = false;
    bool lastConnected = false;
    bool lastPaused = false;
    uint64_t lastSettingsGen = 0;
    std::optional<MonitorState> lastMonState;
    std::optional<TaskbarWidgetInstance> deadToCleanup;

    {
        std::lock_guard lock(g_widgetsMutex);
        for (auto it = g_widgets.begin(); it != g_widgets.end(); ++it) {
            if (it->frameIdentity == frameIdentity) {
                taskbarFrame = it->taskbarFrame.get();
                rootGrid = it->rootGrid.get();
                systemTrayFrame = it->systemTrayFrame.get();
                pill = it->pillBorder.get();
                panel = it->contentPanel.get();
                hMonitor = it->hMonitor;
                isPrimary = it->isPrimary;
                monitorResolved = it->monitorResolved;
                paletteValid = it->paletteValid;
                pal = it->cachedPalette;
                hasRendered = it->hasRendered;
                lastConnected = it->lastConnected;
                lastPaused = it->lastPaused;
                lastSettingsGen = it->lastSettingsGen;
                lastMonState = it->lastMonitorState;
                if (!rootGrid || !pill || !panel) {
                    deadToCleanup = std::move(*it);
                    g_widgets.erase(it);
                }
                break;
            }
        }
    }

    if (deadToCleanup) {
        RemoveWidgetInstanceOnUiThread(*deadToCleanup);
        return;
    }

    if (!rootGrid || !pill || !panel) {
        return;
    }

    // Retry XamlRoot -> HMONITOR resolution if initial attach happened before host registration
    if (!monitorResolved && taskbarFrame) {
        try {
            HMONITOR resolvedMon = nullptr;
            bool resolvedPrimary = true;
            if (ResolveMonitorForXamlRootOnTaskbarThread(
                    taskbarFrame.XamlRoot(), resolvedMon, resolvedPrimary)) {
                hMonitor = resolvedMon;
                isPrimary = resolvedPrimary;
                monitorResolved = true;
                forceRebuild = true;
                std::lock_guard lock(g_widgetsMutex);
                for (auto& w : g_widgets) {
                    if (w.frameIdentity == frameIdentity) {
                        w.hMonitor = hMonitor;
                        w.isPrimary = isPrimary;
                        w.monitorResolved = true;
                        break;
                    }
                }
            }
        } catch (...) {
        }
    }

    try {
        ModSettings settings = GetSettingsSnapshot();
        uint64_t curSettingsGen = g_settingsGen.load(std::memory_order_acquire);
        KomorebiState state = GetKomorebiStateSnapshot();

        int targetIdx = ResolveMonitorIndex(state, hMonitor, settings.multiMonitorMode);
        std::optional<MonitorState> curMonState;
        if (state.connected && targetIdx >= 0 &&
            static_cast<size_t>(targetIdx) < state.monitors.size()) {
            curMonState = state.monitors[targetIdx];
        }

        if (!forceRebuild && !refreshTheme && hasRendered &&
            lastSettingsGen == curSettingsGen &&
            lastConnected == state.connected &&
            lastPaused == state.isPaused &&
            lastMonState == curMonState) {
            return;
        }

        if (!paletteValid || refreshTheme || lastSettingsGen != curSettingsGen) {
            pal = SampleTaskbarTheme(rootGrid, settings);
            paletteValid = true;
        }

        ApplyWidgetContentsOnUiThread(
            frameIdentity, rootGrid, systemTrayFrame, pill, panel, hMonitor, isPrimary, pal, settings, state);

        {
            std::lock_guard lock(g_widgetsMutex);
            for (auto& w : g_widgets) {
                if (w.frameIdentity == frameIdentity) {
                    w.cachedPalette = pal;
                    w.paletteValid = paletteValid;
                    w.hasRendered = true;
                    w.lastConnected = state.connected;
                    w.lastPaused = state.isPaused;
                    w.lastSettingsGen = curSettingsGen;
                    w.lastMonitorState = std::move(curMonState);
                    break;
                }
            }
        }
    } catch (const winrt::hresult_error& ex) {
        Wh_Log(L"UI update error: 0x%08X %s",
               static_cast<uint32_t>(ex.code()),
               ex.message().c_str());
    } catch (...) {
    }
}

void ScheduleUiRefreshAll(bool forceRebuild) {
    if (g_unloading.load()) {
        return;
    }

    struct DispatchTarget {
        void* frameIdentity;
        CoreDispatcher dispatcher;
    };

    std::vector<DispatchTarget> targets;
    {
        std::lock_guard lock(g_widgetsMutex);
        for (auto& w : g_widgets) {
            if (auto disp = w.dispatcher.get()) {
                targets.push_back({w.frameIdentity, disp});
            }
        }
    }

    for (const auto& t : targets) {
        try {
            void* id = t.frameIdentity;
            t.dispatcher.RunAsync(CoreDispatcherPriority::Normal, [id, forceRebuild]() {
                UpdateWidgetInstanceOnUiThread(id, forceRebuild, forceRebuild);
            });
        } catch (...) {
        }
    }
}

void UpdateWidgetMonitorFromCursor(void* frameIdentity) {
    POINT cursorPt{};
    if (!GetCursorPos(&cursorPt)) {
        return;
    }
    HMONITOR hMon = MonitorFromPoint(cursorPt, MONITOR_DEFAULTTONEAREST);
    if (!hMon) {
        return;
    }

    bool changed = false;
    {
        std::lock_guard lock(g_widgetsMutex);
        for (auto& w : g_widgets) {
            if (w.frameIdentity == frameIdentity) {
                if (w.hMonitor != hMon) {
                    w.hMonitor = hMon;
                    changed = true;
                }
                break;
            }
        }
    }

    if (changed) {
        UpdateWidgetInstanceOnUiThread(frameIdentity, true, false);
    }
}

void EnsureWidgetAttachedOnUiThread(
    void* rawThis,
    const FrameworkElement& taskbarFrame,
    HMONITOR knownMonitor = nullptr,
    std::optional<bool> knownIsPrimary = std::nullopt) {
    if (g_unloading.load() || !taskbarFrame) {
        return;
    }

    void* frameIdentity = winrt::get_abi(taskbarFrame);

    // Check if already tracked and still alive
    {
        std::lock_guard lock(g_widgetsMutex);
        for (auto& w : g_widgets) {
            if (w.frameIdentity == frameIdentity) {
                if (w.pillBorder.get()) {
                    if (rawThis && !w.rawThis) {
                        w.rawThis = rawThis;
                    }
                    if (knownMonitor && w.hMonitor != knownMonitor) {
                        w.hMonitor = knownMonitor;
                    }
                    if (knownIsPrimary.has_value()) {
                        w.isPrimary = *knownIsPrimary;
                    }
                    RegisterKnownFrameThis(w.rawThis);
                    return;
                }
                break;
            }
        }
    }

    // Locate Grid#RootGrid inside TaskbarFrame
    FrameworkElement rootFe = FindChildByName(taskbarFrame, L"RootGrid");
    if (!rootFe) {
        return;
    }
    Grid rootGrid = rootFe.try_as<Grid>();
    if (!rootGrid) {
        return;
    }

    // Remove any untracked leftover pill with our name before attaching fresh
    for (int32_t i = static_cast<int32_t>(rootGrid.Children().Size()) - 1; i >= 0; --i) {
        if (auto fe = rootGrid.Children().GetAt(static_cast<uint32_t>(i)).try_as<FrameworkElement>()) {
            if (fe.Name() == kWidgetName) {
                rootGrid.Children().RemoveAt(static_cast<uint32_t>(i));
            }
        }
    }

    // Determine exact HMONITOR and primary status via taskbar.dll XamlRoot matching
    HMONITOR hMonitor = knownMonitor;
    bool isPrimary = knownIsPrimary.value_or(true);
    bool monitorResolved = (knownMonitor != nullptr && knownIsPrimary.has_value());
    if (!monitorResolved) {
        try {
            HMONITOR resolvedMon = nullptr;
            bool resolvedPrimary = true;
            if (ResolveMonitorForXamlRootOnTaskbarThread(
                    taskbarFrame.XamlRoot(), resolvedMon, resolvedPrimary)) {
                hMonitor = resolvedMon;
                isPrimary = resolvedPrimary;
                monitorResolved = true;
            }
        } catch (...) {
        }
    }
    if (!hMonitor) {
        HWND hPrimary = FindWindowW(L"Shell_TrayWnd", nullptr);
        hMonitor = hPrimary ? MonitorFromWindow(hPrimary, MONITOR_DEFAULTTONEAREST) : nullptr;
    }

    Border pill;
    pill.Name(kWidgetName);
    pill.VerticalAlignment(VerticalAlignment::Center);
    Canvas::SetZIndex(pill, 100);

    uint32_t colCount = rootGrid.ColumnDefinitions().Size();
    if (colCount > 1) {
        Grid::SetColumnSpan(pill, static_cast<int32_t>(colCount));
    }

    StackPanel panel;
    panel.Orientation(Orientation::Horizontal);
    panel.Spacing(3);
    panel.VerticalAlignment(VerticalAlignment::Center);
    pill.Child(panel);

    FrameworkElement systemTrayFrame = FindSystemTrayElement(taskbarFrame);

    TaskbarWidgetInstance inst;
    inst.frameIdentity = frameIdentity;
    inst.rawThis = rawThis;
    inst.hMonitor = hMonitor;
    inst.isPrimary = isPrimary;
    inst.monitorResolved = monitorResolved;
    inst.taskbarFrame = winrt::make_weak(taskbarFrame);
    inst.rootGrid = winrt::make_weak(rootGrid);
    inst.pillBorder = winrt::make_weak(pill);
    inst.contentPanel = winrt::make_weak(panel);
    inst.dispatcher = winrt::make_weak(taskbarFrame.Dispatcher());
    AttachSystemTrayWatcher(inst, systemTrayFrame);

    // Re-check monitor & SystemTrayFrame once the full XAML tree is loaded
    inst.loadedToken = pill.Loaded(
        [frameIdentity](const IInspectable&, const RoutedEventArgs&) {
            if (g_unloading.load()) {
                return;
            }
            FrameworkElement frame = nullptr;
            {
                std::lock_guard lock(g_widgetsMutex);
                for (auto& w : g_widgets) {
                    if (w.frameIdentity == frameIdentity) {
                        frame = w.taskbarFrame.get();
                        break;
                    }
                }
            }
            if (!frame) {
                return;
            }

            HMONITOR nowMon = nullptr;
            bool nowPrimary = true;
            bool resolved = false;
            try {
                resolved = ResolveMonitorForXamlRootOnTaskbarThread(
                    frame.XamlRoot(), nowMon, nowPrimary);
            } catch (...) {
            }

            bool changed = false;
            {
                std::lock_guard lock(g_widgetsMutex);
                for (auto& w : g_widgets) {
                    if (w.frameIdentity == frameIdentity) {
                        if (!w.systemTrayFrame.get()) {
                            if (auto trayFe = FindSystemTrayElement(frame)) {
                                AttachSystemTrayWatcher(w, trayFe);
                                changed = true;
                            }
                        }
                        if (resolved) {
                            w.monitorResolved = true;
                            if (w.isPrimary != nowPrimary || (nowMon && w.hMonitor != nowMon)) {
                                w.isPrimary = nowPrimary;
                                if (nowMon) {
                                    w.hMonitor = nowMon;
                                }
                                changed = true;
                            }
                        }
                        break;
                    }
                }
            }
            if (changed) {
                UpdateWidgetInstanceOnUiThread(frameIdentity, true, true);
            }
        });

    inst.enteredToken = pill.PointerEntered(
        [frameIdentity](const IInspectable&, const PointerRoutedEventArgs&) {
            if (!g_unloading.load()) {
                UpdateWidgetMonitorFromCursor(frameIdentity);
            }
        });

    inst.wheelToken = pill.PointerWheelChanged(
        [frameIdentity](const IInspectable& sender, const PointerRoutedEventArgs& args) {
            if (g_unloading.load()) {
                return;
            }
            ModSettings settings = GetSettingsSnapshot();
            if (!settings.enableInteractivity) {
                return;
            }
            try {
                UpdateWidgetMonitorFromCursor(frameIdentity);
                auto elem = sender.try_as<UIElement>();
                int32_t delta = args.GetCurrentPoint(elem).Properties().MouseWheelDelta();
                if (delta != 0) {
                    args.Handled(true);

                    HMONITOR curMon = nullptr;
                    {
                        std::lock_guard lock(g_widgetsMutex);
                        for (const auto& w : g_widgets) {
                            if (w.frameIdentity == frameIdentity) {
                                curMon = w.hMonitor;
                                break;
                            }
                        }
                    }

                    KomorebiState state = GetKomorebiStateSnapshot();
                    int monIdx = ResolveMonitorIndex(state, curMon, settings.multiMonitorMode);
                    if (settings.multiMonitorMode == MultiMonitorMode::PerMonitor &&
                        monIdx >= 0 &&
                        static_cast<size_t>(monIdx) < state.monitors.size() &&
                        state.monitors[monIdx].workspaces.size() > 1) {
                        const auto& mon = state.monitors[monIdx];
                        int count = static_cast<int>(mon.workspaces.size());
                        int nextWs = (mon.focusedWorkspaceIndex + (delta > 0 ? -1 : 1) + count) % count;
                        std::wstring cmd = L"focus-monitor-workspace " +
                                           std::to_wstring(monIdx) + L" " +
                                           std::to_wstring(nextWs);
                        RunKomorebicAsync(std::move(cmd));
                    } else {
                        RunKomorebicAsync(
                            delta > 0 ? L"cycle-workspace previous" : L"cycle-workspace next");
                    }
                }
            } catch (...) {
            }
        });

    inst.themeChangedToken = rootGrid.ActualThemeChanged(
        [frameIdentity](const FrameworkElement&, const IInspectable&) {
            UpdateWidgetInstanceOnUiThread(frameIdentity, true, true);
        });

    inst.sizeChangedToken = rootGrid.SizeChanged(
        [frameIdentity](const IInspectable&, const SizeChangedEventArgs&) {
            UpdateWidgetInstanceOnUiThread(frameIdentity, true, false);
        });

    rootGrid.Children().Append(pill);

    ModSettings settings = GetSettingsSnapshot();
    uint64_t curSettingsGen = g_settingsGen.load(std::memory_order_acquire);
    KomorebiState state = GetKomorebiStateSnapshot();
    TaskbarThemePalette pal = SampleTaskbarTheme(rootGrid, settings);

    inst.cachedPalette = pal;
    inst.paletteValid = true;
    inst.hasRendered = true;
    inst.lastConnected = state.connected;
    inst.lastPaused = state.isPaused;
    inst.lastSettingsGen = curSettingsGen;
    int targetIdx = ResolveMonitorIndex(state, hMonitor, settings.multiMonitorMode);
    if (state.connected && targetIdx >= 0 &&
        static_cast<size_t>(targetIdx) < state.monitors.size()) {
        inst.lastMonitorState = state.monitors[targetIdx];
    }

    // Revoke any stale entry for the same frameIdentity before replacing
    std::optional<TaskbarWidgetInstance> staleEntry;
    {
        std::lock_guard lock(g_widgetsMutex);
        for (auto it = g_widgets.begin(); it != g_widgets.end(); ++it) {
            if (it->frameIdentity == frameIdentity) {
                staleEntry = std::move(*it);
                g_widgets.erase(it);
                break;
            }
        }
        g_widgets.push_back(std::move(inst));
    }
    if (staleEntry) {
        RemoveWidgetInstanceOnUiThread(*staleEntry);
    }

    RegisterKnownFrameThis(rawThis);

    ApplyWidgetContentsOnUiThread(
        frameIdentity, rootGrid, systemTrayFrame, pill, panel, hMonitor, isPrimary, pal, settings, state);

    Wh_Log(L"Attached Komorebi status pill to TaskbarFrame (%p, primary=%d, hMonitor=%p)",
           frameIdentity,
           isPrimary ? 1 : 0,
           hMonitor);
}

void AttachExistingTaskbarsFromTaskbarThread() {
    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND hWnd, LPARAM) -> BOOL {
            if (g_unloading.load()) {
                return FALSE;
            }

            WCHAR szClassName[32];
            if (GetClassNameW(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
                return TRUE;
            }

            XamlRoot xamlRoot = nullptr;
            bool isPrimary = false;
            if (_wcsicmp(szClassName, L"Shell_TrayWnd") == 0) {
                xamlRoot = GetTaskbarXamlRoot(hWnd);
                isPrimary = true;
            } else if (_wcsicmp(szClassName, L"Shell_SecondaryTrayWnd") == 0) {
                xamlRoot = GetSecondaryTaskbarXamlRoot(hWnd);
                isPrimary = false;
            } else {
                return TRUE;
            }

            if (!xamlRoot) {
                return TRUE;
            }

            try {
                auto content = xamlRoot.Content();
                if (!content) {
                    return TRUE;
                }
                FrameworkElement taskbarFrame = FindChildByClassName(content, L"Taskbar.TaskbarFrame");
                if (!taskbarFrame) {
                    taskbarFrame = content.try_as<FrameworkElement>();
                }
                if (taskbarFrame) {
                    HMONITOR hMon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
                    EnsureWidgetAttachedOnUiThread(nullptr, taskbarFrame, hMon, isPrimary);
                }
            } catch (...) {
            }

            return TRUE;
        },
        0);
}

void AttachExistingTaskbars() {
    if (!g_taskbarDllSymbolsReady.load(std::memory_order_acquire)) {
        return;
    }
    HWND hPrimary = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!hPrimary) {
        return;
    }
    RunFromWindowThread(
        hPrimary,
        [](void*) {
            AttachExistingTaskbarsFromTaskbarThread();
        },
        nullptr);
}

// -----------------------------------------------------------------------------
// Symbol Hooks (taskbar.dll & Taskbar.View.dll)
// -----------------------------------------------------------------------------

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

    if (!WindhawkUtils::HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"HookSymbols failed for taskbar.dll");
        return false;
    }

    g_taskbarDllSymbolsReady.store(true, std::memory_order_release);
    Wh_Log(L"Resolved taskbar.dll symbols successfully");
    return true;
}

using TaskbarFrame_MeasureOverride_t = int32_t(WINAPI*)(
    void* pThis,
    Size availableSize,
    Size* resultSize);
TaskbarFrame_MeasureOverride_t TaskbarFrame_MeasureOverride_Original = nullptr;

int32_t WINAPI TaskbarFrame_MeasureOverride_Hook(
    void* pThis,
    Size availableSize,
    Size* resultSize) {
    int32_t hr = TaskbarFrame_MeasureOverride_Original(pThis, availableSize, resultSize);

    // Lock-free ~2ns fast-path: skip COM QueryInterface & mutex once frame is attached
    if (!g_unloading.load(std::memory_order_relaxed) && pThis && !IsKnownFrameThis(pThis)) {
        try {
            FrameworkElement taskbarFrame = nullptr;
            HRESULT qiHr = static_cast<::IUnknown*>(pThis)->QueryInterface(
                winrt::guid_of<FrameworkElement>(),
                winrt::put_abi(taskbarFrame));
            if (SUCCEEDED(qiHr) && taskbarFrame) {
                EnsureWidgetAttachedOnUiThread(pThis, taskbarFrame);
            }
        } catch (...) {
        }
    }

    return hr;
}

bool HookTaskbarViewDllSymbols(HMODULE module) {
    if (g_taskbarViewHooked.exchange(true)) {
        return true;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarViewDllHooks[] = {
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &TaskbarFrame_MeasureOverride_Original,
            TaskbarFrame_MeasureOverride_Hook,
        },
    };

    if (!WindhawkUtils::HookSymbols(module, taskbarViewDllHooks, ARRAYSIZE(taskbarViewDllHooks))) {
        Wh_Log(L"HookSymbols failed for Taskbar.View.dll");
        g_taskbarViewHooked.store(false);
        return false;
    }

    Wh_Log(L"Hooked Taskbar.View.dll symbols successfully");
    return true;
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module && !g_taskbarViewHooked.load() && lpLibFileName) {
        std::wstring_view path(lpLibFileName);
        size_t slash = path.find_last_of(L"\\/");
        std::wstring_view fileName = (slash == std::wstring_view::npos) ? path : path.substr(slash + 1);
        if (EqualsIgnoreCase(fileName, L"Taskbar.View.dll")) {
            Wh_Log(L"Taskbar.View.dll loaded dynamically");
            if (HookTaskbarViewDllSymbols(module)) {
                Wh_ApplyHookOperations();
            }
        }
    }
    return module;
}

void CleanupAllWidgets() {
    ClearAllKnownFrameThis();
    std::vector<TaskbarWidgetInstance> toRemove;
    {
        std::lock_guard lock(g_widgetsMutex);
        toRemove.swap(g_widgets);
    }

    struct CleanupSync {
        TaskbarWidgetInstance inst;
        HANDLE doneEvent = nullptr;

        ~CleanupSync() {
            if (doneEvent) {
                CloseHandle(doneEvent);
            }
        }
    };

    // Queue at Low priority so removal runs strictly AFTER any Normal UI updates
    // that were queued before the pipe thread was joined, and wait until Completed.
    for (auto& inst : toRemove) {
        auto disp = inst.dispatcher.get();
        if (!disp) {
            continue;
        }

        auto sync = std::make_shared<CleanupSync>();
        sync->inst = std::move(inst);
        sync->doneEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!sync->doneEvent) {
            continue;
        }

        try {
            auto asyncAction = disp.RunAsync(CoreDispatcherPriority::Low, [sync]() {
                RemoveWidgetInstanceOnUiThread(sync->inst);
            });
            asyncAction.Completed([sync](const IAsyncAction&, AsyncStatus) {
                SetEvent(sync->doneEvent);
            });
            WaitForSingleObject(sync->doneEvent, INFINITE);
        } catch (...) {
        }
    }
}

bool IsShellProcess() {
    HWND shellWindow = GetShellWindow();
    DWORD pid = 0;
    // No shell window yet: this is the shell itself starting up.
    return !shellWindow ||
           (GetWindowThreadProcessId(shellWindow, &pid) && pid == GetCurrentProcessId());
}

} // namespace

// -----------------------------------------------------------------------------
// Windhawk Mod Lifecycle
// -----------------------------------------------------------------------------

BOOL Wh_ModInit() {
    if (!IsShellProcess()) {
        return FALSE;
    }

    Wh_Log(L"Initializing Komorebi Taskbar Status v" WH_MOD_VERSION);
    g_unloading.store(false);
    ClearAllKnownFrameThis();

    InitializeThreadpoolEnvironment(&g_tpEnv);
    g_tpCleanupGroup = CreateThreadpoolCleanupGroup();
    if (!g_tpCleanupGroup) {
        DestroyThreadpoolEnvironment(&g_tpEnv);
        Wh_Log(L"CreateThreadpoolCleanupGroup failed");
        return FALSE;
    }
    SetThreadpoolCallbackCleanupGroup(&g_tpEnv, g_tpCleanupGroup, nullptr);
    g_tpInitialized.store(true, std::memory_order_release);

    LoadSettings();

    // Resolve taskbar.dll symbols for deterministic HWND -> XamlRoot mapping
    HookTaskbarDllSymbols();

    if (HMODULE taskbarViewModule = GetModuleHandleW(L"Taskbar.View.dll")) {
        if (!HookTaskbarViewDllSymbols(taskbarViewModule)) {
            g_tpInitialized.store(false, std::memory_order_release);
            CloseThreadpoolCleanupGroup(g_tpCleanupGroup);
            DestroyThreadpoolEnvironment(&g_tpEnv);
            g_tpCleanupGroup = nullptr;
            return FALSE;
        }
    } else {
        Wh_Log(L"Taskbar.View.dll not loaded yet; hooking LoadLibraryExW");
        HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
        auto pLoadLibraryExW = kernelBase
                                   ? reinterpret_cast<LoadLibraryExW_t>(GetProcAddress(kernelBase, "LoadLibraryExW"))
                                   : &LoadLibraryExW;
        WindhawkUtils::SetFunctionHook(
            pLoadLibraryExW,
            LoadLibraryExW_Hook,
            &LoadLibraryExW_Original);
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L"Wh_ModAfterInit");
    StartPipeThread();
    AttachExistingTaskbars();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Wh_ModSettingsChanged");
    LoadSettings();
    ScheduleUiRefreshAll(true);
}

void Wh_ModBeforeUninit() {
    Wh_Log(L"Wh_ModBeforeUninit");
    g_unloading.store(true);
    StopPipeThread();
    CleanupAllWidgets();

    if (g_tpInitialized.exchange(false, std::memory_order_acq_rel)) {
        CloseThreadpoolCleanupGroupMembers(g_tpCleanupGroup, FALSE, nullptr);
        CloseThreadpoolCleanupGroup(g_tpCleanupGroup);
        DestroyThreadpoolEnvironment(&g_tpEnv);
        g_tpCleanupGroup = nullptr;
    }
}

void Wh_ModUninit() {
    Wh_Log(L"Wh_ModUninit");
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_settingsChangedEvent) {
        CloseHandle(g_settingsChangedEvent);
        g_settingsChangedEvent = nullptr;
    }
}

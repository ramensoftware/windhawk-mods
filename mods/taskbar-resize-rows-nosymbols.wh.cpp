// ==WindhawkMod==
// @id              taskbar-resize-rows-nosymbols
// @name            Taskbar Resize and Rows Without Symbols
// @description     A taller, multi row Windows 11 taskbar with a top edge you can drag. Uses XAML diagnostics and Win32 only, no PDB symbols.
// @version         0.1.35
// @author          Shaerif
// @github          https://github.com/Shaerif
// @license         GPL-3.0
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Resize and Rows Without Symbols

A rewrite of the draggable multirow taskbar idea that doesn't look up any
function by its debug symbol. It keeps working when Microsoft hasn't yet
published PDB files for a new taskbar build.

[Changelog](#changelog)

## How it works
- The taskbar UI is reached through XAML diagnostics, the same public
  interface the Windows 11 Taskbar Styler mod uses (code based on ExplorerTAP
  from TranslucentTB).
- The taskbar frame gets a new height. Explorer reads the frame height when it
  sizes the taskbar window, so the window follows.
- An invisible grip inside the top edge of the taskbar lets you drag the
  taskbar taller or shorter in whole rows. The row count is remembered. The
  grip draws nothing. The mouse cursor turns into a resize arrow over it. It
  only sits where the top edge has no button, Start, search box or
  notification area under it, so it can't take a click meant for one of them.
  If no free space is left on that edge, it's a 2 px line along the very top.
- "Wrap taskbar buttons into rows" is on by default. The taskbar buttons keep
  their size and flow into the rows, so a taller taskbar holds more apps. Rows
  fill from the top and from the left, and each row runs up to a small gap
  before the notification area. Start is as tall as the taskbar, with its icon
  in the middle, and the rows under the first one start to the right of it.
  A click anywhere on that tall Start button opens Start, and a right-click
  opens the Win+X menu. Show desktop is as tall as the taskbar too. The
  notification area icons fill the rows from the top left, so that area gets
  narrower and the button rows get longer. The icons and the clock keep the
  hover and click area they have at one row. Two settings change that part:
  the icons can stay on one line in the middle, and the icons and the clock
  can light up the full taskbar height. It's experimental.
- The Separate System Tray Icons mod adds its own sound, Bluetooth, network,
  Control Center and battery buttons next to the clock. This mod leaves those
  buttons on one line by default. If you set "Buttons from the Separate System
  Tray Icons mod" to "Fill the rows" (or to "Same as the notification area
  icons" while the icons fill the rows), it stacks them into the rows, in the
  same order. When the notification area icons fill the rows as well, the
  arrow for hidden icons, the icons, the language indicator and those buttons
  share one grid with the clock on the right. A wide item like the battery
  with its percentage takes two places. The grid also uses the rows that are
  free above and below the clock, so it gets narrower again. The clock doesn't
  move or change size. A setting turns the use of those free rows off.

## Limits
- The drag grip is for the primary taskbar, and only while it's horizontal.
  Secondary taskbars can follow the height, but I didn't test that.
- With the wrap option off, the taskbar buttons, the search box and the
  highlight behind the active button stretch to the full height of a taller
  taskbar. Windows draws them that way, the mod doesn't change them.
- Don't run this mod together with Windows 11 Taskbar Styler or other tools
  that use XAML diagnostics in explorer.exe, such as TranslucentTB and
  ExplorerBlurMica. Use one of them at a time. With Styler 1.11.2 on build
  29712, Styler asked at each explorer start whether to block this mod, and
  the taskbar stayed hidden until that question was answered. The mod uses
  XAML diagnostics because they reach the taskbar's XAML without debug
  symbols, and working without symbols is the reason this mod exists.

## Taskbar Styler dialog
- This mod uses XAML diagnostics. Only one XAML diagnostics consumer can be
  active per process.
- If Windhawk Taskbar Styler is on and its setting "XAML diagnostics consumer
  handling" is Alert (the default), it shows a dialog when this mod connects.
- Tested with Taskbar Styler 1.11.2 on build 29712: the dialog asked whether
  to block this mod. After the answer No, both mods loaded and the rows
  worked. I didn't check the Styler's own styling.
- Going by the Styler's source code, the answer Yes, or the Block setting,
  means this mod never connects, so its taskbar features don't apply. I
  haven't tried that.
- The Styler also has an Allow setting. I haven't tried it, and the Styler
  readme warns that it might break the Styler styling.
- Use one XAML diagnostics tool at a time.

## How it differs from similar mods
- Taskbar height and icon size (taskbar-icon-size) sets a fixed taskbar
  height and icon size. Multirow taskbar for Windows 11 (taskbar-multirow)
  spans the task list over a fixed number of rows and leaves the height to
  the first mod. Both find taskbar functions through debug symbols, so on a
  new Windows build they wait until Microsoft publishes the PDB files.
- This mod needs no symbols. It changes the height and the rows from the
  XAML tree, so it keeps working on a build that has no symbols yet.
- The top edge of the taskbar has a drag grip. You drag it to add or remove
  rows, and the mod remembers the count. The other two mods only take a
  number in their settings.
- The whole Start column under a tall Start button opens Start on a click
  and the Win+X menu on a right-click, not only the icon in its middle.

## Credits
Three projects shaped this mod.

- andkon wrote Draggable, All-in-One Multirow Taskbar & Systray for Windows 11,
  under GPL-3.0. That mod is the behavior reference: a taskbar you drag taller
  in whole rows, with buttons and tray icons that wrap into the rows. This mod
  takes no code from it. The two share only Windows API boilerplate and helpers
  that both took from m417z's mods, such as the helper that runs code on the
  taskbar thread. Links: https://github.com/andkondev and https://andkon.dev/
- m417z wrote Windows 11 Taskbar Styler, under GPL-3.0. The XAML diagnostics
  code in this mod, the part that reaches the taskbar's XAML tree without
  symbols, is adapted from it. The message that makes explorer re-read the
  taskbar height and the ABM_QUERYPOS fix for secondary taskbars follow m417z's
  Taskbar height and icon size mod. Links: https://github.com/m417z and
  https://m417z.com/
- The Styler's XAML diagnostics code is itself based on ExplorerTAP from the
  TranslucentTB project, under GPL-3.0, so that's where this part began. Link:
  https://github.com/TranslucentTB/TranslucentTB/tree/develop/ExplorerTAP

Because it adapts GPL-3.0 code, this mod is GPL-3.0.

## Changelog
- v0.1.35: The Widgets button is no longer packed like a task button. The rows
  keep clear of it. Not tried with Widgets on.
- v0.1.34: The readme now says only what was tested with the Styler.
- v0.1.33: Rows should stay centered when a Widgets button is listed before
  Start at the left edge of a centered taskbar. Not tried with Widgets on.
- v0.1.32: The buttons from the Separate System Tray Icons mod stay on one
  line by default, pick "Fill the rows" to stack them. The log counts the
  layout changes. The readme reports the Taskbar Styler test.
- v0.1.31: Button rows are centered on a centered taskbar, in the middle of
  the taskbar instead of at the left edge.
- v0.1.30: The readme describes the Taskbar Styler dialog and the Allow
  setting that avoids it.
- v0.1.29: The shared notification area layout is worked out only from sizes it
  can't change itself, so it settles. Replacing the icon panel is covered by
  the same pause as the margins.
- v0.1.28: A Changelog link at the top of this page jumps to this list.
- v0.1.27: With the Separate System Tray Icons mod on, a notification area
  layout that doesn't settle now pauses for a few seconds. Before, it could end
  explorer over and over.
- v0.1.26: The shared grid goes on above and below the clock, in the rows the
  clock doesn't reach into. A new setting turns this off.
- v0.1.25: With the Separate System Tray Icons mod on and everything filling
  the rows, the notification area is packed into one grid with no empty
  columns, so it gets much narrower.
- v0.1.24: The buttons added by the Separate System Tray Icons mod stack into
  the rows, so they take less width. Left and Right still walk them in their
  one line order. A new setting can keep them on one line. With that mod on,
  Right from the last notification icon no longer drops the keyboard focus out
  of the taskbar.
- v0.1.23: Turning the mod off can no longer hang if a leftover grip window
  won't close. Small code cleanups.
- v0.1.22: The drag grip window is made and closed on the taskbar's own
  thread. The mod waits for its background threads before it unloads. The
  debug log file setting is gone, the mod writes to the Windhawk log only.
- v0.1.21: The notification area icons fill the rows again, and they and the
  clock keep their one row highlight instead of a full height one like Show
  desktop. Two new settings bring back the 0.1.20 look.
- v0.1.20: The button list no longer flips between two widths 8 times a
  second when many windows are open.
- v0.1.19: The grip only uses hit areas that a second measurement 250 ms
  later confirms, so it doesn't cover the clock for 1.5 s after a window
  opens or closes.
- v0.1.18: Start, the notification area and Show desktop fill the taskbar
  height. Rows end 8 px before the notification area.
- v0.1.17: The Start column is taken only from a Start item that has a width.
- v0.1.16: A layout where Start is 0 or 1 px wide no longer reaches the grip.
- v0.1.15: The taskbar is measured again 1.5 and 5 seconds after a reload,
  so the grip doesn't keep a half-built layout.
- v0.1.14: On a top taskbar the bottom grip never covers the Start column.
- v0.1.13: On a top taskbar the bottom grip stays off the last row's buttons.
- v0.1.12: A right-click in the Start column opens the Win+X menu.
- v0.1.11: The grip stays hidden until the first taskbar layout has settled.
- v0.1.10: Rows fill from the top again. The whole Start column opens Start,
  and the grip only covers free parts of the top edge.
- v0.1.9: On build 29712 Start stays in the corner and the notification area
  stays whole.
- v0.1.8: Explorer no longer crashes when the mod is turned off and on again
  after Task View or Alt+Tab was open.
- v0.1.7: First public build. Buttons wrap into rows by default, and the grip
  stays visible when the taskbar window has focus.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- RowHeight: 48
  $name: Row height
  $description: Height of one taskbar row in pixels at 100% scaling. Windows uses 48.
- Rows: 1
  $name: Rows
  $description: The row count to start with. A drag on the top edge sets the count and the mod remembers it. A new value here replaces the dragged one while the mod is on.
- MinRows: 1
  $name: Minimum rows
- MaxRows: 4
  $name: Maximum rows
- IconSize: 0
  $name: Taskbar button icon size
  $description: Icon size in pixels at 100% scaling. 0 keeps the Windows size.
- MultirowLayout: true
  $name: Wrap taskbar buttons into rows (experimental)
  $description: Moves taskbar buttons that don't fit on the first row to the rows below. Start and Show desktop then fill the full taskbar height. With it off, a taller taskbar stretches the buttons instead.
- TrayIconLayout: wrap
  $name: Notification area icons on a taller taskbar
  $description: How the icons next to the clock use two or more rows. With "Fill the rows" they stack into the rows, so the notification area gets narrower and the button rows get longer.
  $options:
  - wrap: Fill the rows
  - line: One line in the middle
- SeparateTrayIconsLayout: line
  $name: Buttons from the Separate System Tray Icons mod
  $description: Where that mod's sound, Bluetooth, network, Control Center and battery buttons go on a taskbar with two or more rows. They stay on one line unless you pick "Fill the rows". Stacked buttons keep the one row hover and click area. Nothing changes while that mod is off.
  $options:
  - line: One line in the middle (default)
  - wrap: Fill the rows
  - auto: Same as the notification area icons
- FillAroundClock: true
  $name: Use the rows above and below the clock
  $description: With the shared grid of the Separate System Tray Icons mod, icons also go into the rows that are free above and below the clock and notification bell, so the notification area gets narrower. The clock keeps its place and size. A row counts as free when the clock doesn't reach into it, which takes 3 rows or more and the icon size highlight.
- TrayHighlight: icon
  $name: Notification area highlight
  $description: How tall the hover and click area of the notification area icons and the clock is on a taller taskbar. Show desktop always fills the full height.
  $options:
  - icon: Icon size, like one row
  - full: Full taskbar height
- EdgeResizeEnabled: true
  $name: Drag the top edge to resize
- EdgeResizeGripPixels: 8
  $name: Grip height
  $description: Height of the drag area at the top edge, in pixels at 100% scaling.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <Unknwn.h>
#include <combaseapi.h>
#include <ocidl.h>
#include <shellapi.h>
#include <windowsx.h>
#include <xamlom.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <deque>
#include <limits>
#include <mutex>
#include <string>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;

////////////////////////////////////////////////////////////////////////////////
// Settings and shared state

// LoadSettings writes these on the Windhawk thread while the grip window and
// the XAML threads read them, so each field is atomic.
struct {
    std::atomic<int> rowHeight;
    std::atomic<int> rows;
    std::atomic<int> minRows;
    std::atomic<int> maxRows;
    std::atomic<int> iconSize;
    std::atomic<bool> multirowLayout;
    // Notification area at more than one row: icons fill the rows (true) or
    // stay on one line, and the icons and clock are one row tall (false) or
    // as tall as the taskbar.
    std::atomic<bool> trayWrap;
    // The same choice for the buttons of the Separate System Tray Icons mod.
    std::atomic<bool> trayExtraWrap;
    // The shared grid also uses the free rows above and below the clock.
    std::atomic<bool> fillAroundClock;
    std::atomic<bool> trayFullHighlight;
    std::atomic<bool> edgeResizeEnabled;
    std::atomic<int> edgeResizeGripPixels;
} g_settings;

std::atomic<int> g_effectiveRows{1};
std::atomic<bool> g_unloading{false};
std::atomic<bool> g_tapInjected{false};

constexpr double kDefaultFrameHeight = 48.0;

int ClampInt(int value, int low, int high) {
    if (high < low) {
        high = low;
    }
    return std::min(std::max(value, low), high);
}

void LoadSettings() {
    g_settings.rowHeight = ClampInt(Wh_GetIntSetting(L"RowHeight"), 24, 200);
    g_settings.minRows = ClampInt(Wh_GetIntSetting(L"MinRows"), 1, 10);
    g_settings.maxRows =
        ClampInt(Wh_GetIntSetting(L"MaxRows"), g_settings.minRows, 10);
    g_settings.rows = ClampInt(Wh_GetIntSetting(L"Rows"), g_settings.minRows,
                               g_settings.maxRows);
    g_settings.iconSize = ClampInt(Wh_GetIntSetting(L"IconSize"), 0, 128);
    g_settings.multirowLayout = Wh_GetIntSetting(L"MultirowLayout") != 0;
    g_settings.trayWrap =
        wcscmp(WindhawkUtils::StringSetting::make(L"TrayIconLayout"),
               L"line") != 0;
    {
        // "line" is the default, also for a value that isn't there. "auto"
        // follows TrayIconLayout.
        auto extra =
            WindhawkUtils::StringSetting::make(L"SeparateTrayIconsLayout");
        g_settings.trayExtraWrap =
            wcscmp(extra, L"wrap") == 0 ||
            (wcscmp(extra, L"auto") == 0 && g_settings.trayWrap);
    }
    g_settings.fillAroundClock = Wh_GetIntSetting(L"FillAroundClock") != 0;
    g_settings.trayFullHighlight =
        wcscmp(WindhawkUtils::StringSetting::make(L"TrayHighlight"),
               L"full") == 0;
    g_settings.edgeResizeEnabled = Wh_GetIntSetting(L"EdgeResizeEnabled") != 0;
    g_settings.edgeResizeGripPixels =
        ClampInt(Wh_GetIntSetting(L"EdgeResizeGripPixels"), 2, 32);

    int rows = g_settings.rows.load();
    int dragged = Wh_GetIntValue(L"EdgeResizeRows", 0);
    if (dragged > 0) {
        rows = dragged;
    }
    g_effectiveRows =
        ClampInt(rows, g_settings.minRows, g_settings.maxRows);
}

double TargetFrameHeight() {
    return static_cast<double>(g_effectiveRows.load() * g_settings.rowHeight);
}

bool IsResizeActive() {
    return !g_unloading &&
           TargetFrameHeight() != kDefaultFrameHeight;
}

HMODULE GetCurrentModuleHandle() {
    HMODULE module;
    if (!GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           L"", &module)) {
        return nullptr;
    }
    return module;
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

HWND GetTaskbarUiWnd() {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        return nullptr;
    }
    return FindWindowEx(hTaskbarWnd, nullptr,
                        L"Windows.UI.Composition.DesktopWindowContentBridge",
                        nullptr);
}

// True on a thread that runs the XAML of a taskbar: the thread of the
// DesktopWindowContentBridge child of Shell_TrayWnd or of a
// Shell_SecondaryTrayWnd in this process.
bool IsTaskbarXamlThread() {
    struct Param {
        DWORD threadId;
        bool found;
    } param{GetCurrentThreadId(), false};
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto& param = *reinterpret_cast<Param*>(lParam);
            DWORD processId = 0;
            WCHAR className[32];
            if (!GetWindowThreadProcessId(hWnd, &processId) ||
                processId != GetCurrentProcessId() ||
                !GetClassName(hWnd, className, ARRAYSIZE(className)) ||
                (_wcsicmp(className, L"Shell_TrayWnd") != 0 &&
                 _wcsicmp(className, L"Shell_SecondaryTrayWnd") != 0)) {
                return TRUE;
            }
            HWND hBridge = FindWindowEx(
                hWnd, nullptr,
                L"Windows.UI.Composition.DesktopWindowContentBridge", nullptr);
            if (hBridge &&
                GetWindowThreadProcessId(hBridge, nullptr) == param.threadId) {
                param.found = true;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&param));
    return param.found;
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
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
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    RUN_FROM_WINDOW_THREAD_PARAM* param =
                        (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);

    UnhookWindowsHookEx(hook);
    return true;
}

// Asks explorer to size the taskbar again. This is the message the
// Taskbar height and icon size mod sends for the same purpose. Posted, so it
// never runs inside a XAML layout pass.
void RequestTaskbarRecalc(bool force = false) {
    static std::atomic<ULONGLONG> lastTick{0};
    ULONGLONG now = GetTickCount64();
    if (!force && now - lastTick.load() < 200) {
        return;
    }
    lastTick = now;

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd) {
        PostMessage(hTaskbarWnd, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE,
                    0);
    }
}

bool IsTaskbarHorizontal(HWND hTaskbarWnd) {
    RECT rect{};
    if (!hTaskbarWnd || !GetWindowRect(hTaskbarWnd, &rect)) {
        return false;
    }
    return (rect.right - rect.left) > (rect.bottom - rect.top);
}

////////////////////////////////////////////////////////////////////////////////
// XAML element tracking. Everything in this section runs on the UI thread that
// owns the element, which is the thread XAML diagnostics reports it on.

enum class ElementKind {
    Frame,     // Taskbar.TaskbarFrame
    Inner,     // fixed height parts inside the frame
    Repeater,  // TaskbarFrameRepeater, the taskbar button list
    Icon,      // TaskListButton > IconPanel > Icon
    TrayHost,  // NotificationAreaIcons, the notification area icon list
    TrayItems, // the ItemsControl that holds the notification area icons
};

struct SavedValue {
    wux::DependencyProperty property{nullptr};
    wf::IInspectable localValue{nullptr};
};

struct TrackedElement {
    InstanceHandle handle = 0;
    ElementKind kind = ElementKind::Inner;
    winrt::weak_ref<wux::FrameworkElement> element;
    std::vector<SavedValue> saved;
    int64_t heightToken = 0;
    int64_t maxHeightToken = 0;
    winrt::event_token layoutUpdatedToken{};
    // TrayItems only: keeps Left and Right in icon order while the icons
    // fill the rows.
    winrt::event_token previewKeyToken{};
    winrt::event_token gettingFocusToken{};
    // TrayItems only: the tray row that has the key and focus handlers for
    // the stacked buttons of the Separate System Tray Icons mod.
    winrt::weak_ref<wux::FrameworkElement> extraRow;
    winrt::event_token extraKeyToken{};
    winrt::event_token extraFocusToken{};
    // Repeater and TrayItems.
    double baseWidth = 0;
    double baseFrameWidth = 0;
    bool rowsApplied = false;
    // Inner only: a notification area parent, sized only while the taskbar
    // has more than one row.
    bool trayParent = false;
    // TrayItems only: columns and item height of the WrapGrid that was set,
    // 0 while the icons keep Windows' own one line panel.
    int trayRows = 0;
    double trayItemHeight = 0;
};

// A button the rows layout changed: moved into its row, given a one row
// height, or both.
struct RowTransform {
    winrt::weak_ref<wux::UIElement> element;
    wuxm::TranslateTransform transform{nullptr};
    // The button got one row of height from the mod. The values it had
    // before are put back when the rows go.
    bool heightSet = false;
    wf::IInspectable savedHeight{nullptr};
    wf::IInspectable savedAlignment{nullptr};
};

// A deque keeps references valid when tracking adds entries during a pass.
thread_local std::deque<TrackedElement> g_tracked;
thread_local std::vector<RowTransform> g_rowTransforms;
thread_local bool g_selfSetting = false;
thread_local bool g_inArrangeRows = false;
// For the log: what started the current rows pass.
thread_local PCWSTR g_passReason = L"layout";
// The last logged rows pass stop and button rows summary. Logs repeat only
// when they change.
thread_local std::wstring g_lastPassStop;
thread_local std::wstring g_lastRowsSummary;

std::mutex g_threadsMutex;
std::vector<DWORD> g_trackedThreads;

void RememberCurrentThread() {
    DWORD threadId = GetCurrentThreadId();
    std::lock_guard<std::mutex> lock(g_threadsMutex);
    if (std::find(g_trackedThreads.begin(), g_trackedThreads.end(),
                  threadId) == g_trackedThreads.end()) {
        g_trackedThreads.push_back(threadId);
    }
}

TrackedElement* FindTracked(InstanceHandle handle) {
    for (auto& entry : g_tracked) {
        if (entry.handle == handle) {
            return &entry;
        }
    }
    return nullptr;
}

TrackedElement* FindTrackedByElement(wux::FrameworkElement const& element) {
    for (auto& entry : g_tracked) {
        auto tracked = entry.element.get();
        if (tracked && tracked == element) {
            return &entry;
        }
    }
    return nullptr;
}

std::wstring ClassNameOf(wf::IInspectable const& object) {
    try {
        return std::wstring(winrt::get_class_name(object));
    } catch (...) {
        return L"";
    }
}

bool IsInsideTaskbarFrame(wux::DependencyObject element) {
    for (int depth = 0; element && depth < 16; depth++) {
        element = wuxm::VisualTreeHelper::GetParent(element);
        if (element && ClassNameOf(element) == L"Taskbar.TaskbarFrame") {
            return true;
        }
    }
    return false;
}

bool IsBinding(wf::IInspectable const& value) {
    if (!value) {
        return false;
    }
    std::wstring name = ClassNameOf(value);
    return name.find(L"BindingExpression") != std::wstring::npos;
}

// Saves the local value the first time the mod is about to change a property,
// so that the exact original can be put back on unload. A property that holds a
// binding is never touched.
bool SaveOnce(TrackedElement& entry,
              wux::FrameworkElement const& element,
              wux::DependencyProperty const& property) {
    for (auto& saved : entry.saved) {
        if (saved.property == property) {
            return !IsBinding(saved.localValue);
        }
    }
    SavedValue saved;
    saved.property = property;
    saved.localValue = element.ReadLocalValue(property);
    bool ok = !IsBinding(saved.localValue);
    entry.saved.push_back(std::move(saved));
    return ok;
}

void UpdateSaved(TrackedElement& entry,
                 wux::FrameworkElement const& element,
                 wux::DependencyProperty const& property) {
    for (auto& saved : entry.saved) {
        if (saved.property == property) {
            saved.localValue = element.ReadLocalValue(property);
            return;
        }
    }
}

void RestoreSaved(TrackedElement& entry, wux::FrameworkElement const& element) {
    g_selfSetting = true;
    for (auto& saved : entry.saved) {
        try {
            if (IsBinding(saved.localValue)) {
                continue;
            }
            if (!saved.localValue ||
                saved.localValue == wux::DependencyProperty::UnsetValue()) {
                element.ClearValue(saved.property);
            } else {
                element.SetValue(saved.property, saved.localValue);
            }
        } catch (...) {
            Wh_Log(L"Restore error %08X", winrt::to_hresult());
        }
    }
    g_selfSetting = false;
    entry.saved.clear();
}

void SetDoubleIfDifferent(wux::FrameworkElement const& element,
                          wux::DependencyProperty const& property,
                          double value) {
    auto current = winrt::unbox_value_or<double>(element.GetValue(property),
                                                 std::nan(""));
    if (current == value) {
        return;
    }
    g_selfSetting = true;
    element.SetValue(property, winrt::box_value(value));
    g_selfSetting = false;
}

// What the grip window needs to know about the primary taskbar layout. The
// XAML thread writes it, the grip window reads it. Units are XAML pixels
// (100% scaling) relative to the taskbar window.
struct HitAreas {
    bool valid = false;
    double frameX = 0;
    double frameY = 0;
    double frameWidth = 0;
    // Spans of the top row that no button, Start, search box or notification
    // area covers. The drag grip only goes there.
    std::vector<std::pair<double, double>> gaps;
    // The same for the last row. On a top taskbar the grip sits on the
    // bottom edge, next to the last row, so it only goes there.
    std::vector<std::pair<double, double>> lastGaps;
    // The empty part of the Start column under the Start button, when the
    // taskbar has more than one row. A click there opens Start.
    bool startZone = false;
    double startLeft = 0;
    double startRight = 0;
    double startTop = 0;
    double startBottom = 0;
};
std::mutex g_hitAreasMutex;
HitAreas g_hitAreas;
std::atomic<ULONG> g_hitAreasVersion{0};

// Free space kept between the last button of a row and the notification area.
constexpr double kTrayGap = 8;

// With more than one row the notification area, the clock and Show desktop
// fill the whole taskbar height. The icons don't wrap, so the notification
// area keeps the width it has at one row.
bool TrayFullHeightOn() {
    return !g_unloading && g_effectiveRows > 1 &&
           TargetFrameHeight() != kDefaultFrameHeight;
}

void ApplyHeight(TrackedElement& entry) {
    auto element = entry.element.get();
    if (!element) {
        return;
    }

    double target = TargetFrameHeight();
    auto heightProperty = wux::FrameworkElement::HeightProperty();
    auto maxHeightProperty = wux::FrameworkElement::MaxHeightProperty();

    if (!IsResizeActive() || (entry.trayParent && !TrayFullHeightOn())) {
        RestoreSaved(entry, element);
        return;
    }

    // The frame always gets the height, it's what explorer reads back. Inner
    // parts only get it when Windows gave them a fixed height.
    bool setHeight = entry.kind == ElementKind::Frame ||
                     !std::isnan(element.Height());
    if (setHeight && SaveOnce(entry, element, heightProperty)) {
        SetDoubleIfDifferent(element, heightProperty, target);
    }
    if (element.MaxHeight() < target &&
        SaveOnce(entry, element, maxHeightProperty)) {
        SetDoubleIfDifferent(element, maxHeightProperty,
                             std::numeric_limits<double>::infinity());
    }
}

void ApplyIcon(TrackedElement& entry) {
    auto element = entry.element.get();
    if (!element) {
        return;
    }
    if (g_unloading || g_settings.iconSize <= 0) {
        RestoreSaved(entry, element);
        return;
    }
    double size = g_settings.iconSize;
    auto widthProperty = wux::FrameworkElement::WidthProperty();
    auto heightProperty = wux::FrameworkElement::HeightProperty();
    if (SaveOnce(entry, element, widthProperty)) {
        SetDoubleIfDifferent(element, widthProperty, size);
    }
    if (SaveOnce(entry, element, heightProperty)) {
        SetDoubleIfDifferent(element, heightProperty, size);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Phase 2: rows. The button list keeps its own layout. It's given room for all
// rows side by side (a negative right margin, as the old mod did) and the
// buttons past the first row width are then moved down with a render transform.
// A render transform doesn't change layout, so this can't start a layout loop.

RowTransform* FindRowTransform(wux::UIElement const& element) {
    for (auto& item : g_rowTransforms) {
        auto tracked = item.element.get();
        if (tracked && tracked == element) {
            return &item;
        }
    }
    return nullptr;
}

RowTransform* AddRowItem(wux::UIElement const& element) {
    if (RowTransform* item = FindRowTransform(element)) {
        return item;
    }
    RowTransform created;
    created.element = winrt::make_weak(element);
    g_rowTransforms.push_back(std::move(created));
    return &g_rowTransforms.back();
}

bool HasLocalValue(wux::DependencyObject const& element,
                   wux::DependencyProperty const& property) {
    auto local = element.ReadLocalValue(property);
    return local && local != wux::DependencyProperty::UnsetValue();
}

void PutBackLocalValue(wux::DependencyObject const& element,
                       wux::DependencyProperty const& property,
                       wf::IInspectable const& saved) {
    if (!saved || saved == wux::DependencyProperty::UnsetValue()) {
        element.ClearValue(property);
    } else {
        element.SetValue(property, saved);
    }
}

void SetRowOffset(wux::UIElement const& element, double dx, double dy) {
    RowTransform* item = FindRowTransform(element);
    if (!item || !item->transform) {
        if (dx == 0 && dy == 0) {
            return;
        }
        // The getter returns a default transform for every element, so only
        // a local value means Windows set its own transform here. Leave that
        // alone.
        if (HasLocalValue(element, wux::UIElement::RenderTransformProperty())) {
            return;
        }
        item = AddRowItem(element);
        item->transform = wuxm::TranslateTransform();
        element.RenderTransform(item->transform);
    } else if (element.RenderTransform() != item->transform) {
        return;
    }
    if (item->transform.X() != dx) {
        item->transform.X(dx);
    }
    if (item->transform.Y() != dy) {
        item->transform.Y(dy);
    }
}

// The button list is as tall as the taskbar, so Start and the notification
// area can fill the whole height. Every other button keeps one row.
void SetOneRowHeight(wux::FrameworkElement const& element, double rowHeight) {
    RowTransform* item = FindRowTransform(element);
    if (!item || !item->heightSet) {
        auto height =
            element.ReadLocalValue(wux::FrameworkElement::HeightProperty());
        auto alignment = element.ReadLocalValue(
            wux::FrameworkElement::VerticalAlignmentProperty());
        // A bound value is Windows' own and stays as it is.
        if (IsBinding(height) || IsBinding(alignment)) {
            return;
        }
        item = AddRowItem(element);
        item->heightSet = true;
        item->savedHeight = height;
        item->savedAlignment = alignment;
    }
    if (element.Height() != rowHeight) {
        element.Height(rowHeight);
    }
    if (element.VerticalAlignment() != wux::VerticalAlignment::Top) {
        element.VerticalAlignment(wux::VerticalAlignment::Top);
    }
}

void ClearOneRowHeight(wux::FrameworkElement const& element) {
    RowTransform* item = FindRowTransform(element);
    if (item && item->heightSet) {
        PutBackLocalValue(element, wux::FrameworkElement::HeightProperty(),
                          item->savedHeight);
        PutBackLocalValue(element,
                          wux::FrameworkElement::VerticalAlignmentProperty(),
                          item->savedAlignment);
        item->heightSet = false;
        item->savedHeight = nullptr;
        item->savedAlignment = nullptr;
    }
}

void ClearRowTransforms() {
    for (auto& item : g_rowTransforms) {
        try {
            auto element = item.element.get();
            if (!element) {
                continue;
            }
            if (item.transform &&
                element.RenderTransform() == item.transform) {
                element.ClearValue(wux::UIElement::RenderTransformProperty());
            }
            if (item.heightSet) {
                PutBackLocalValue(element,
                                  wux::FrameworkElement::HeightProperty(),
                                  item.savedHeight);
                PutBackLocalValue(
                    element, wux::FrameworkElement::VerticalAlignmentProperty(),
                    item.savedAlignment);
            }
        } catch (...) {
        }
    }
    std::exchange(g_rowTransforms, {});
}

void UndoRows(TrackedElement& entry) {
    ClearRowTransforms();
    if (entry.rowsApplied) {
        if (auto element = entry.element.get()) {
            RestoreSaved(entry, element);
        }
        entry.rowsApplied = false;
    }
    entry.baseWidth = 0;
    entry.baseFrameWidth = 0;
}

wux::FrameworkElement FindFrameAncestor(wux::DependencyObject element) {
    for (int depth = 0; element && depth < 16; depth++) {
        element = wuxm::VisualTreeHelper::GetParent(element);
        if (element && ClassNameOf(element) == L"Taskbar.TaskbarFrame") {
            return element.try_as<wux::FrameworkElement>();
        }
    }
    return nullptr;
}

// The notification area is a sibling of the taskbar frame in the same XAML
// root on current builds.
wux::FrameworkElement FindTrayFrameNear(wux::FrameworkElement const& frame) {
    auto parent = wuxm::VisualTreeHelper::GetParent(frame);
    if (!parent) {
        return nullptr;
    }
    int count = wuxm::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(parent, i);
        if (ClassNameOf(child) == L"SystemTray.SystemTrayFrame") {
            return child.try_as<wux::FrameworkElement>();
        }
    }
    return nullptr;
}

void ApplyTrayRows(TrackedElement& entry);

// On some builds (seen on 29712) the notification area is an item of the
// button list instead of a sibling of it. Returns its SystemTrayFrame when the
// list item holds it.
wux::FrameworkElement FindTrayFrameInItem(wux::FrameworkElement const& item) {
    if (ClassNameOf(item) != L"Taskbar.TaskbarExtensionElement") {
        return nullptr;
    }
    std::vector<std::pair<wux::DependencyObject, int>> queue;
    queue.emplace_back(item, 0);
    for (size_t i = 0; i < queue.size(); i++) {
        auto node = queue[i].first;
        int depth = queue[i].second;
        int count = wuxm::VisualTreeHelper::GetChildrenCount(node);
        for (int c = 0; c < count; c++) {
            auto child = wuxm::VisualTreeHelper::GetChild(node, c);
            if (ClassNameOf(child) == L"SystemTray.SystemTrayFrame") {
                return child.try_as<wux::FrameworkElement>();
            }
            if (depth < 3) {
                queue.emplace_back(child, depth + 1);
            }
        }
    }
    return nullptr;
}

bool IsStartButton(wux::FrameworkElement const& element) {
    try {
        if (wux::Automation::AutomationProperties::GetAutomationId(element) ==
            L"StartButton") {
            return true;
        }
    } catch (...) {
    }
    return false;
}

// The Widgets (weather) button is an item of the button list too.
bool IsWidgetsButton(wux::FrameworkElement const& element) {
    return ClassNameOf(element) == L"Taskbar.AugmentedEntryPointButton";
}

// True on the thread that runs the XAML of the primary taskbar. Only that
// taskbar has a grip. Looked up again every two seconds.
bool IsPrimaryTaskbarThread() {
    static thread_local ULONGLONG checkedAt = 0;
    static thread_local bool result = false;
    ULONGLONG now = GetTickCount64();
    if (checkedAt && now - checkedAt < 2000) {
        return result;
    }
    checkedAt = now;
    result = false;
    if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) {
        // On build 29712 the content bridge leaves Shell_TrayWnd once Start
        // has been opened. The XAML runs on the taskbar window thread there.
        HWND hBridge = FindWindowEx(
            hTaskbarWnd, nullptr,
            L"Windows.UI.Composition.DesktopWindowContentBridge", nullptr);
        result = GetWindowThreadProcessId(hBridge ? hBridge : hTaskbarWnd,
                                          nullptr) == GetCurrentThreadId();
    }
    return result;
}

// Hands the grip window the free parts of the top row and the empty part of
// the Start column. trayFrame is the notification area when it's an item of
// the button list, otherwise it's looked up next to the frame.
void PublishHitAreas(wux::FrameworkElement const& repeater,
                     wux::FrameworkElement const& frame,
                     wux::FrameworkElement trayFrame) {
    if (!IsPrimaryTaskbarThread()) {
        return;
    }
    HitAreas areas;
    std::wstring startItems;
    try {
        auto origin = frame.TransformToVisual(nullptr).TransformPoint({0, 0});
        areas.frameX = origin.X;
        areas.frameY = origin.Y;
        areas.frameWidth = frame.ActualWidth();
        double frameHeight = frame.ActualHeight();
        double rowHeight = g_settings.rowHeight;

        std::vector<std::pair<double, double>> used;
        std::vector<std::pair<double, double>> usedLast;
        auto addUsed = [&](wux::FrameworkElement const& element) {
            double width = element.ActualWidth();
            double height = element.ActualHeight();
            if (!(width > 0) || !(height > 0)) {
                return;
            }
            auto pos = element.TransformToVisual(frame).TransformPoint({0, 0});
            // Only what reaches into the top row or the last row matters for
            // the grip.
            if (pos.Y < rowHeight / 2 && pos.Y + height > 0) {
                used.emplace_back(pos.X, pos.X + width);
            }
            if (pos.Y + height > frameHeight - rowHeight / 2 &&
                pos.Y < frameHeight) {
                usedLast.emplace_back(pos.X, pos.X + width);
            }
        };

        bool startSeen = false;
        std::pair<double, double> startSpan{0, 0};
        int count = wuxm::VisualTreeHelper::GetChildrenCount(repeater);
        for (int i = 0; i < count; i++) {
            auto child = wuxm::VisualTreeHelper::GetChild(repeater, i)
                             .try_as<wux::FrameworkElement>();
            if (!child || child.Visibility() != wux::Visibility::Visible) {
                continue;
            }
            addUsed(child);
            if (IsStartButton(child)) {
                auto pos =
                    child.TransformToVisual(frame).TransformPoint({0, 0});
                WCHAR item[96];
                _snwprintf(item, ARRAYSIZE(item) - 1, L" [%.0f,%.0f %.0fx%.0f]",
                           pos.X, pos.Y, child.ActualWidth(),
                           child.ActualHeight());
                item[ARRAYSIZE(item) - 1] = L'\0';
                startItems += item;
            }
            // Right after a reload Start can report a width of 0 or 1 for a
            // moment. That layout isn't finished, so it doesn't count.
            if (!startSeen && IsStartButton(child) &&
                child.ActualWidth() >= 8) {
                startSeen = true;
                auto pos =
                    child.TransformToVisual(frame).TransformPoint({0, 0});
                startSpan = {pos.X, pos.X + child.ActualWidth()};
            }
            // After a reload the list can hold a stale Start item with no
            // width next to the real one. Only a Start item with a width
            // marks the Start column.
            if (!areas.startZone && IsStartButton(child) &&
                child.ActualWidth() >= 8) {
                auto pos =
                    child.TransformToVisual(frame).TransformPoint({0, 0});
                double bottom = pos.Y + child.ActualHeight();
                if (pos.Y < rowHeight / 2 && frameHeight - bottom >= 4) {
                    areas.startZone = true;
                    areas.startLeft = pos.X;
                    areas.startRight = pos.X + child.ActualWidth();
                    areas.startTop = bottom;
                    areas.startBottom = frameHeight;
                }
            }
        }
        // Right after explorer starts the list is filled in steps, and
        // Start can be missing from it for a moment. A layout without Start
        // would put a grip gap over the Start button, so it isn't handed on.
        if (!startSeen) {
            Wh_Log(L"Hit areas skipped (%s): no Start with a width,"
                   L" Start items%s, %d children",
                   g_passReason, startItems.c_str(), count);
            return;
        }
        if (!trayFrame) {
            trayFrame = FindTrayFrameNear(frame);
        }
        if (trayFrame) {
            auto trayPos =
                trayFrame.TransformToVisual(frame).TransformPoint({0, 0});
            startItems += L", tray " + std::to_wstring(lround(trayPos.X)) +
                          L"+" + std::to_wstring(lround(trayFrame.ActualWidth()));
        }
        if (trayFrame) {
            addUsed(trayFrame);
        }
        // The Start column reaches the last row and belongs to Start, also
        // in the moments when Start isn't in its usual place.
        usedLast.push_back(startSpan);

        auto findGaps = [&](std::vector<std::pair<double, double>>& spans,
                            std::vector<std::pair<double, double>>& gaps) {
            std::sort(spans.begin(), spans.end());
            double x = 0;
            for (auto const& span : spans) {
                if (span.first - x >= 4) {
                    gaps.emplace_back(x, std::min(span.first,
                                                  areas.frameWidth));
                }
                x = std::max(x, span.second);
                if (x >= areas.frameWidth) {
                    break;
                }
            }
            if (areas.frameWidth - x >= 4) {
                gaps.emplace_back(x, areas.frameWidth);
            }
        };
        findGaps(used, areas.gaps);
        findGaps(usedLast, areas.lastGaps);
        areas.valid = areas.frameWidth > 0;
    } catch (...) {
        return;
    }

    std::lock_guard<std::mutex> lock(g_hitAreasMutex);
    auto same = [](HitAreas const& a, HitAreas const& b) {
        auto close = [](double p, double q) { return std::fabs(p - q) < 0.5; };
        if (a.valid != b.valid || a.startZone != b.startZone ||
            a.gaps.size() != b.gaps.size() ||
            a.lastGaps.size() != b.lastGaps.size() || !close(a.frameX, b.frameX) ||
            !close(a.frameY, b.frameY) || !close(a.frameWidth, b.frameWidth) ||
            !close(a.startLeft, b.startLeft) ||
            !close(a.startRight, b.startRight) ||
            !close(a.startTop, b.startTop) ||
            !close(a.startBottom, b.startBottom)) {
            return false;
        }
        for (size_t i = 0; i < a.gaps.size(); i++) {
            if (!close(a.gaps[i].first, b.gaps[i].first) ||
                !close(a.gaps[i].second, b.gaps[i].second)) {
                return false;
            }
        }
        for (size_t i = 0; i < a.lastGaps.size(); i++) {
            if (!close(a.lastGaps[i].first, b.lastGaps[i].first) ||
                !close(a.lastGaps[i].second, b.lastGaps[i].second)) {
                return false;
            }
        }
        return true;
    };
    if (!same(g_hitAreas, areas)) {
        Wh_Log(L"Hit areas v%u (%s): frame %.0f at %.0f,%.0f, Start"
               L" items%s, %zu top gaps",
               g_hitAreasVersion.load() + 1, g_passReason,
               areas.frameWidth, areas.frameX, areas.frameY,
               startItems.c_str(), areas.gaps.size());
        g_hitAreas = std::move(areas);
        g_hitAreasVersion++;
    }
}

// Logged only when the text differs from the last one, since layout passes
// repeat often.
void LogPassStop(PCWSTR text) {
    if (g_lastPassStop != text) {
        g_lastPassStop = text;
        Wh_Log(L"Rows pass (%s) stopped: %s", g_passReason, text);
    }
}

void ArrangeRows(TrackedElement& entry) {
    auto repeater = entry.element.get();
    if (!repeater) {
        return;
    }

    auto frame = FindFrameAncestor(repeater);

    int rows = g_effectiveRows;
    if (g_unloading || !g_settings.multirowLayout || rows <= 1) {
        UndoRows(entry);
        if (frame && !g_unloading) {
            PublishHitAreas(repeater, frame, nullptr);
        }
        return;
    }

    if (!frame) {
        return;
    }

    double frameWidth = frame.ActualWidth();
    if (entry.baseWidth > 0 && std::fabs(frameWidth - entry.baseFrameWidth) > 1) {
        // The taskbar changed width. Measure the one row width again from the
        // original margin on the next pass.
        LogPassStop(L"taskbar width changed");
        UndoRows(entry);
        return;
    }

    auto marginProperty = wux::FrameworkElement::MarginProperty();
    if (entry.baseWidth <= 0) {
        wf::Rect slot =
            wux::Controls::Primitives::LayoutInformation::GetLayoutSlot(
                repeater);
        wux::Thickness margin = repeater.Margin();
        double width = slot.Width - margin.Left - margin.Right;
        if (!(width > 50)) {
            LogPassStop(L"button list has no width yet");
            return;
        }
        entry.baseWidth = width;
        entry.baseFrameWidth = frameWidth;
    }

    // The button list spans the whole frame and the notification area is
    // drawn over its right part. A row ends where the notification area
    // starts, less a small gap, as the old mod's "width without extent"
    // did. The notification area can change width, so this is read on every
    // pass.
    double rowWidth = entry.baseWidth;
    if (auto trayFrame = FindTrayFrameNear(frame)) {
        try {
            double trayLeft =
                trayFrame.TransformToVisual(frame).TransformPoint({0, 0}).X;
            double repeaterLeft =
                repeater.TransformToVisual(frame).TransformPoint({0, 0}).X;
            double width = trayLeft - repeaterLeft - kTrayGap;
            if (width > 50 && width < rowWidth) {
                rowWidth = width;
            }
        } catch (...) {
        }
    }

    double rowHeight = g_settings.rowHeight;
    if (!SaveOnce(entry, repeater, marginProperty) ||
        !SaveOnce(entry, repeater, wux::FrameworkElement::HeightProperty()) ||
        !SaveOnce(entry, repeater,
                  wux::FrameworkElement::VerticalAlignmentProperty())) {
        return;
    }
    entry.rowsApplied = true;

    // The list is as tall as the taskbar. The buttons get one row each
    // below, Start and a notification area inside the list keep the full
    // height.
    double fullHeight = rows * rowHeight;
    g_selfSetting = true;
    if (repeater.Height() != fullHeight) {
        repeater.Height(fullHeight);
    }
    if (repeater.VerticalAlignment() != wux::VerticalAlignment::Top) {
        repeater.VerticalAlignment(wux::VerticalAlignment::Top);
    }
    g_selfSetting = false;

    struct Item {
        wux::FrameworkElement element{nullptr};
        wf::Rect slot;
    };
    std::vector<Item> items;
    Item trayItem;
    wux::FrameworkElement trayFrame{nullptr};
    Item widgets;
    int count = wuxm::VisualTreeHelper::GetChildrenCount(repeater);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(repeater, i)
                         .try_as<wux::FrameworkElement>();
        if (!child || child.Visibility() != wux::Visibility::Visible) {
            continue;
        }
        wf::Rect slot =
            wux::Controls::Primitives::LayoutInformation::GetLayoutSlot(child);
        // Recycled buttons are parked far outside the list.
        if (slot.Width <= 0 || slot.X < -1000) {
            SetRowOffset(child, 0, 0);
            continue;
        }
        if (!trayFrame) {
            if (auto tray = FindTrayFrameInItem(child)) {
                trayFrame = tray;
                trayItem = {child, slot};
                continue;
            }
        }
        // The Widgets card is taller than a row. It isn't packed, and the
        // rows keep clear of it below.
        if (IsWidgetsButton(child)) {
            g_selfSetting = true;
            ClearOneRowHeight(child);
            g_selfSetting = false;
            widgets = {child, slot};
            continue;
        }
        items.push_back({child, slot});
    }

    // A notification area inside the list isn't a button. It keeps the right
    // end of the taskbar at full height, and the rows end where it starts.
    // Without this it was packed in after the last button and its taller
    // frame stuck out above the taskbar, which hid the clock.
    // Windows packs the free space of the list into a margin before it, so
    // its slot is wider than it looks. The rows end a small gap before the
    // notification area itself, and Windows is told the first row is that
    // much shorter.
    double firstRowExtra = 0;
    if (trayFrame) {
        try {
            double repeaterLeft =
                repeater.TransformToVisual(frame).TransformPoint({0, 0}).X;
            double trayTop =
                trayFrame.TransformToVisual(trayItem.element)
                    .TransformPoint({0, 0})
                    .Y;
            double right = frameWidth - repeaterLeft;
            // The first row, with Start and the first buttons.
            SetRowOffset(trayItem.element,
                         right - (trayItem.slot.X + trayItem.slot.Width),
                         -trayTop);
            double windowsWidth = right - trayFrame.ActualWidth();
            double width = windowsWidth - kTrayGap;
            if (width > 50 && width < rowWidth) {
                rowWidth = width;
                firstRowExtra = width - windowsWidth;
            }
        } catch (...) {
        }
    }

    std::sort(items.begin(), items.end(), [](Item const& a, Item const& b) {
        return a.slot.X < b.slot.X;
    });

    // Windows places Start at the left edge in left mode and at the start of
    // its centered button group in centered mode. That slot start is only
    // used to tell the two modes apart, because the list is widened below and
    // Windows centers the group in the wider list, so the slot start moves
    // with the list width. The centered start comes from the taskbar width
    // and the width of the packed block instead, neither of which our row
    // offsets or the list margin change.
    bool centered = !items.empty() && items[0].slot.X > 0.5;

    // Widgets sits at the left edge of a centered taskbar, so the rows start
    // after it. On a left aligned taskbar it sits before the notification
    // area, so the rows end before it. It's moved there sideways, since the
    // place Windows gives it in the widened list isn't relied on.
    double widgetsLeft = 0;
    double widgetsWidth = 0;
    if (widgets.element) {
        double reserved = centered ? widgets.slot.X + widgets.slot.Width
                                   : widgets.slot.Width;
        if (reserved > 0 && reserved < rowWidth / 2) {
            rowWidth -= reserved;
            widgetsWidth = reserved;
            if (centered) {
                widgetsLeft = reserved;
                SetRowOffset(widgets.element, 0, 0);
            } else {
                SetRowOffset(widgets.element, rowWidth - widgets.slot.X, 0);
            }
        } else {
            SetRowOffset(widgets.element, 0, 0);
        }
    }

    // Rows fill from the top, Start first. The rows under the first one start
    // after the Start button, so the Start column holds nothing but Start and
    // a click anywhere in it can open Start (the grip window does that part).
    double indent = 0;
    if (!items.empty() && IsStartButton(items[0].element) &&
        items[0].slot.Width < rowWidth / 2) {
        indent = items[0].slot.Width;
    }

    // Start fills its whole column, from the top edge to the bottom edge.
    // The other buttons are one row high, at the top of their slot.
    g_selfSetting = true;
    for (size_t i = 0; i < items.size(); i++) {
        if (i == 0 && indent > 0) {
            ClearOneRowHeight(items[i].element);
        } else {
            SetOneRowHeight(items[i].element, rowHeight);
        }
    }
    g_selfSetting = false;

    double x = 0;
    int row = 0;
    // Space left empty at the end of each full row, because the next button
    // didn't fit there.
    double rowEndGaps = 0;
    // Right end of the widest row, which is the width of the packed block.
    double blockWidth = 0;
    struct Placement {
        wux::FrameworkElement element{nullptr};
        double x;
        double slotX;
        int row;
    };
    std::vector<Placement> placed;
    std::vector<int> perRow(rows + 1, 0);
    for (auto& item : items) {
        double width = item.slot.Width;
        double rowStart = row == 0 ? 0 : indent;
        if (x > rowStart && x + width > rowWidth + 0.5) {
            if (row + 1 < rows) {
                rowEndGaps += rowWidth - x;
            }
            row++;
            x = indent;
        }
        if (row >= rows) {
            // More buttons than rows can hold, leave the rest where Windows
            // put them.
            SetRowOffset(item.element, 0, 0);
            perRow[rows]++;
            continue;
        }
        placed.push_back({item.element, x, item.slot.X, row});
        perRow[row]++;
        x += width;
        blockWidth = std::max(blockWidth, x);
    }

    // On a centered taskbar the block sits in the middle of the taskbar, as
    // the one row group did. It stays clear of the left edge of the list and
    // of the notification area.
    double blockStart = 0;
    if (centered) {
        try {
            double repeaterLeft =
                repeater.TransformToVisual(frame).TransformPoint({0, 0}).X;
            blockStart = (frameWidth - blockWidth) / 2 - repeaterLeft;
            blockStart =
                std::min(blockStart, widgetsLeft + rowWidth - blockWidth);
            blockStart = std::max(blockStart, widgetsLeft);
        } catch (...) {
            blockStart = widgetsLeft;
        }
    }
    for (auto const& p : placed) {
        SetRowOffset(p.element, blockStart + p.x - p.slotX,
                     p.row * rowHeight);
    }

    // The button list is made exactly as wide as the rows can hold, so Windows
    // itself shrinks or collapses the buttons that don't fit and no button
    // lands past the screen edge. Buttons can change width with the
    // space they get, so the changes per second are capped to rule out a
    // layout loop.
    // Windows keeps the part of the list under the notification area free,
    // so the list gets the extra rows on top of its one row width.
    double extraWidth =
        (rows - 1) * (rowWidth - indent) - rowEndGaps + firstRowExtra;
    double wantedRight = std::min(0.0, -extraWidth);
    wux::Thickness margin = repeater.Margin();
    // A wider list lets Windows widen some buttons, and then one of them may
    // no longer fit its row, which asks for a narrower list again. Seen with
    // 40 windows at 3 rows: the two layouts took turns until the pause below
    // stopped on the one with a button past the screen edge. While every
    // button fits and none was added, the list doesn't grow by less than one
    // button, since that can't make room for another button anyway.
    static thread_local size_t lastItemCount = 0;
    double widest = 0;
    for (auto const& item : items) {
        widest = std::max(widest, static_cast<double>(item.slot.Width));
    }
    bool smallGrowth = wantedRight < margin.Right &&
                       margin.Right - wantedRight <= widest &&
                       perRow[rows] == 0 && items.size() == lastItemCount;
    lastItemCount = items.size();
    // When a button was left over at some list width, the list gets
    // narrower and Windows moves a button to its overflow menu. The buttons
    // left then fit with room to spare, which asks for the wider list again,
    // where Windows shows the button and it's left over once more (seen with
    // 50 windows at 2 rows, 8 changes a second). So the width where a button
    // was left over isn't asked for again while the same buttons are shown
    // and the row count stays. A window that opens or closes changes the
    // button count and ends that.
    static thread_local double leftOverMargin = 0;
    static thread_local size_t leftOverItems = 0;
    static thread_local int leftOverRows = 0;
    if (perRow[rows] > 0) {
        leftOverMargin = margin.Right;
        leftOverItems = 0;
        leftOverRows = rows;
    } else if (leftOverMargin != 0 && leftOverItems == 0) {
        leftOverItems = items.size();
    }
    bool backToLeftOver = leftOverMargin != 0 && leftOverRows == rows &&
                          items.size() == leftOverItems &&
                          wantedRight <= leftOverMargin + 0.5;
    if (leftOverMargin != 0 && (leftOverRows != rows ||
                                (leftOverItems != 0 &&
                                 items.size() != leftOverItems))) {
        leftOverMargin = 0;
    }
    if (std::fabs(margin.Right - wantedRight) > 1 && !smallGrowth &&
        !backToLeftOver) {
        static thread_local ULONGLONG windowStart = 0;
        static thread_local int changes = 0;
        ULONGLONG now = GetTickCount64();
        if (now - windowStart > 1000) {
            windowStart = now;
            changes = 0;
        }
        if (changes < 8) {
            changes++;
            Wh_Log(L"List margin %.0f -> %.0f: row width %.0f, end gaps"
                   L" %.0f, first row extra %.0f, %zu items, widest %.0f,"
                   L" first slot x %.0f, left over %d",
                   margin.Right, wantedRight, rowWidth, rowEndGaps,
                   firstRowExtra, items.size(), widest,
                   items.empty() ? 0.0 : items[0].slot.X, perRow[rows]);
            margin.Right = wantedRight;
            g_selfSetting = true;
            repeater.Margin(margin);
            g_selfSetting = false;
        } else if (changes == 8) {
            changes++;
            Wh_Log(L"Button list width changes paused for a second");
        }
    }

    // Logged only when the result changes, LayoutUpdated runs often.
    std::wstring summary = L"Button rows " + std::to_wstring(rows) +
                           L", row width " +
                           std::to_wstring(static_cast<int>(rowWidth)) +
                           L", buttons per row";
    for (int i = 0; i <= rows; i++) {
        summary += (i == rows ? L", left over " : L" ") +
                   std::to_wstring(perRow[i]);
    }
    if (widgetsWidth > 0) {
        summary += L", kept for Widgets " +
                   std::to_wstring(static_cast<int>(widgetsWidth));
    }
    if (summary != g_lastRowsSummary) {
        g_lastRowsSummary = summary;
        Wh_Log(L"%s", summary.c_str());
    }

    PublishHitAreas(repeater, frame, trayFrame);
}

////////////////////////////////////////////////////////////////////////////////
// Notification area height. With more than one row the parents of the icon
// list that Windows gave a one row height get the full taskbar height, so the
// icons, the clock and Show desktop are centered in it and their hover areas
// fill it. The icons keep one line, so the area keeps its width.

void TrackElement(InstanceHandle handle,
                  wux::FrameworkElement const& element,
                  ElementKind kind);

// Elements found by walking the tree have no diagnostics handle. The object
// address is unique while the element lives, and the top bit keeps it apart
// from real handles.
InstanceHandle PseudoHandle(wux::FrameworkElement const& element) {
    return static_cast<InstanceHandle>(
               reinterpret_cast<uintptr_t>(winrt::get_abi(element))) |
           (1ull << 63);
}

wux::FrameworkElement FindItemsControl(wux::FrameworkElement const& host) {
    if (host.try_as<wuxc::ItemsControl>()) {
        return host;
    }
    std::vector<std::pair<wux::DependencyObject, int>> queue;
    queue.emplace_back(host, 0);
    for (size_t i = 0; i < queue.size(); i++) {
        auto node = queue[i].first;
        int depth = queue[i].second;
        if (depth >= 6) {
            continue;
        }
        int count = wuxm::VisualTreeHelper::GetChildrenCount(node);
        for (int c = 0; c < count; c++) {
            auto child = wuxm::VisualTreeHelper::GetChild(node, c);
            if (child.try_as<wuxc::ItemsControl>()) {
                if (auto element = child.try_as<wux::FrameworkElement>()) {
                    return element;
                }
            }
            queue.emplace_back(child, depth + 1);
        }
    }
    return nullptr;
}

// Parents of the icon list that Windows gave a fixed one row height get the
// full taskbar height, otherwise the second row would be cut off.
void TrackTrayAncestors(wux::FrameworkElement const& element) {
    double target = TargetFrameHeight();
    wux::DependencyObject node = element;
    for (int depth = 0; node && depth < 12; depth++) {
        node = wuxm::VisualTreeHelper::GetParent(node);
        auto parent = node ? node.try_as<wux::FrameworkElement>() : nullptr;
        if (!parent) {
            break;
        }
        std::wstring className = ClassNameOf(parent);
        bool fixedHeight =
            !std::isnan(parent.Height()) && parent.Height() < target;
        if (fixedHeight || parent.MaxHeight() < target) {
            InstanceHandle handle = PseudoHandle(parent);
            if (!FindTracked(handle)) {
                Wh_Log(L"Tray parent %s #%s height %.1f max %.1f gets %.1f",
                       className.c_str(), std::wstring(parent.Name()).c_str(),
                       parent.Height(), parent.MaxHeight(), target);
                TrackElement(handle, parent, ElementKind::Inner);
                if (TrackedElement* added = FindTracked(handle)) {
                    added->trayParent = true;
                }
            }
        }
        if (className == L"SystemTray.SystemTrayFrame") {
            break;
        }
    }
}

// Items of the notification area (the chevron, the icon list, the quick
// settings buttons, the clock) that the mod made one row tall and centred, so
// their hover and press background keeps the stock shape on a taller taskbar.
struct TraySlot {
    winrt::weak_ref<wux::FrameworkElement> element;
    wf::IInspectable savedHeight{nullptr};
    wf::IInspectable savedAlignment{nullptr};
};
thread_local std::vector<TraySlot> g_traySlots;

TraySlot* FindTraySlot(wux::FrameworkElement const& element) {
    for (auto& slot : g_traySlots) {
        auto tracked = slot.element.get();
        if (tracked && tracked == element) {
            return &slot;
        }
    }
    return nullptr;
}

void SetTraySlot(wux::FrameworkElement const& element, double height) {
    if (!FindTraySlot(element)) {
        auto savedHeight =
            element.ReadLocalValue(wux::FrameworkElement::HeightProperty());
        auto savedAlignment = element.ReadLocalValue(
            wux::FrameworkElement::VerticalAlignmentProperty());
        // A bound value is Windows' own and stays as it is.
        if (IsBinding(savedHeight) || IsBinding(savedAlignment)) {
            return;
        }
        TraySlot slot;
        slot.element = winrt::make_weak(element);
        slot.savedHeight = savedHeight;
        slot.savedAlignment = savedAlignment;
        g_traySlots.push_back(std::move(slot));
    }
    g_selfSetting = true;
    if (element.Height() != height) {
        element.Height(height);
    }
    if (element.VerticalAlignment() != wux::VerticalAlignment::Center) {
        element.VerticalAlignment(wux::VerticalAlignment::Center);
    }
    g_selfSetting = false;
}

void ClearTraySlot(wux::FrameworkElement const& element) {
    for (auto it = g_traySlots.begin(); it != g_traySlots.end(); ++it) {
        auto tracked = it->element.get();
        if (tracked && tracked == element) {
            g_selfSetting = true;
            PutBackLocalValue(element, wux::FrameworkElement::HeightProperty(),
                              it->savedHeight);
            PutBackLocalValue(
                element, wux::FrameworkElement::VerticalAlignmentProperty(),
                it->savedAlignment);
            g_selfSetting = false;
            g_traySlots.erase(it);
            return;
        }
    }
}

void ClearAllTraySlots() {
    g_selfSetting = true;
    for (auto& slot : g_traySlots) {
        try {
            if (auto element = slot.element.get()) {
                PutBackLocalValue(element,
                                  wux::FrameworkElement::HeightProperty(),
                                  slot.savedHeight);
                PutBackLocalValue(
                    element, wux::FrameworkElement::VerticalAlignmentProperty(),
                    slot.savedAlignment);
            }
        } catch (...) {
        }
    }
    g_selfSetting = false;
    std::exchange(g_traySlots, {});
}

// The width of one icon as Windows laid it out on one line, and how many
// icons are shown.
double MeasureTrayItemWidth(wuxc::ItemsControl const& itemsControl,
                            int* shown = nullptr) {
    if (shown) {
        *shown = 0;
    }
    auto panel = itemsControl.ItemsPanelRoot();
    if (!panel) {
        return 0;
    }
    double width = 0;
    int count = wuxm::VisualTreeHelper::GetChildrenCount(panel);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(panel, i)
                         .try_as<wux::FrameworkElement>();
        if (child && child.Visibility() == wux::Visibility::Visible) {
            width = std::max(width, child.ActualWidth());
            if (shown) {
                (*shown)++;
            }
        }
    }
    return width;
}

// A WrapGrid that fills the rows left to right, row by row, the same way the
// button rows fill, so the icons keep the order they have on one line.
// Centred, so a short grid lines up with the clock and the quick settings
// icons, which sit in the middle of the taskbar.
wuxc::ItemsPanelTemplate LoadWrapGridTemplate(int columns,
                                              int itemWidth,
                                              int itemHeight) {
    WCHAR xaml[512];
    _snwprintf(xaml, ARRAYSIZE(xaml) - 1,
               L"<ItemsPanelTemplate "
               L"xmlns=\"http://schemas.microsoft.com/winfx/2006/xaml/"
               L"presentation\"><WrapGrid Orientation=\"Horizontal\" "
               L"MaximumRowsOrColumns=\"%d\" ItemWidth=\"%d\" "
               L"ItemHeight=\"%d\" VerticalAlignment=\"Center\"/>"
               L"</ItemsPanelTemplate>",
               columns, itemWidth, itemHeight);
    xaml[ARRAYSIZE(xaml) - 1] = L'\0';
    try {
        return wux::Markup::XamlReader::Load(xaml)
            .as<wuxc::ItemsPanelTemplate>();
    } catch (...) {
        Wh_Log(L"WrapGrid template failed %08X", winrt::to_hresult());
        return nullptr;
    }
}

// The horizontal StackPanel inside SystemTrayFrame that holds the chevron,
// the icon list, the quick settings buttons, the clock and Show desktop.
wux::FrameworkElement FindTrayItemsRow(wux::FrameworkElement const& iconList) {
    wux::DependencyObject node = iconList;
    for (int depth = 0; node && depth < 4; depth++) {
        node = wuxm::VisualTreeHelper::GetParent(node);
        auto parent = node ? node.try_as<wux::FrameworkElement>() : nullptr;
        if (parent && parent.Name() == L"SystemTrayFrameGrid") {
            return parent;
        }
    }
    return nullptr;
}

// The buttons of the Separate System Tray Icons mod (Asteski). That mod puts
// them straight into the tray row, next to the clock, and finds them again by
// this name prefix when it updates or removes them. So they stay where they
// are, and the mod only changes their margins to stack them.
bool IsSeparateTrayButton(wux::FrameworkElement const& element) {
    std::wstring_view name = element.Name();
    return name.starts_with(L"SeparateQuickSettingsXaml");
}

// A stacked button, with the margin it had before and the one the mod set.
struct StackedButton {
    winrt::weak_ref<wux::FrameworkElement> element;
    wf::IInspectable savedMargin{nullptr};
    wux::Thickness base{};
    wux::Thickness applied{};
    // The width the layout was worked out from, 0 for icons.
    double width = 0;
    int rebases = 0;
};
thread_local std::vector<StackedButton> g_stackedButtons;
// The notification area icons and those buttons share one grid.
thread_local bool g_trayGrid;

// Margins that change again on every layout pass end explorer with XAML's
// layout cycle error. Tray changes need a few changing passes a second, so past
// this many the margins are left as they are for a while and layout settles.
constexpr int kMaxStackChangesPerSecond = 30;
constexpr ULONGLONG kStackPauseMs = 5000;
thread_local ULONGLONG g_stackWindowStart;
thread_local int g_stackChanges;
thread_local ULONGLONG g_stackPausedUntil;
// For testers: the counted changes since the last log line.
thread_local ULONGLONG g_stackLogStart;
thread_local int g_stackLogged;

bool StackingPaused() {
    return GetTickCount64() < g_stackPausedUntil;
}

// Counts a pass that changed margins.
void CountStackChange() {
    ULONGLONG now = GetTickCount64();
    g_stackLogged++;
    if (now - g_stackLogStart >= 1000) {
        g_stackLogStart = now;
        Wh_Log(L"Notification area layout changes counted: %d", g_stackLogged);
        g_stackLogged = 0;
    }
    if (now - g_stackWindowStart >= 1000) {
        g_stackWindowStart = now;
        g_stackChanges = 0;
    }
    if (++g_stackChanges >= kMaxStackChangesPerSecond) {
        g_stackChanges = 0;
        g_stackPausedUntil = now + kStackPauseMs;
        Wh_Log(L"The notification area layout doesn't settle, leaving it as it"
               L" is for %d seconds",
               static_cast<int>(kStackPauseMs / 1000));
    }
}

StackedButton* FindStackedButton(wux::FrameworkElement const& element) {
    for (auto& button : g_stackedButtons) {
        auto tracked = button.element.get();
        if (tracked && tracked == element) {
            return &button;
        }
    }
    return nullptr;
}

bool SameThickness(wux::Thickness const& a, wux::Thickness const& b) {
    return std::abs(a.Left - b.Left) < 0.01 && std::abs(a.Top - b.Top) < 0.01 &&
           std::abs(a.Right - b.Right) < 0.01 &&
           std::abs(a.Bottom - b.Bottom) < 0.01;
}

void PutBackStackedButton(StackedButton const& button) {
    try {
        auto element = button.element.get();
        // A margin someone else set since then is newer, it stays.
        if (element && SameThickness(element.Margin(), button.applied)) {
            g_selfSetting = true;
            PutBackLocalValue(element, wux::FrameworkElement::MarginProperty(),
                              button.savedMargin);
        }
    } catch (...) {
    }
    g_selfSetting = false;
}

void ClearStackedButtons() {
    g_trayGrid = false;
    if (g_stackedButtons.empty()) {
        return;
    }
    for (auto const& button : g_stackedButtons) {
        PutBackStackedButton(button);
    }
    Wh_Log(L"Separate tray buttons back on one line");
    std::exchange(g_stackedButtons, {});
}

// The shown buttons of the other mod in tray order. Empty when there are none,
// or when something else with a width sits between them.
std::vector<wux::FrameworkElement> FindSeparateTrayButtons(
    wux::FrameworkElement const& itemsRow) {
    std::vector<wux::FrameworkElement> buttons;
    bool gap = false;
    int count = wuxm::VisualTreeHelper::GetChildrenCount(itemsRow);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(itemsRow, i)
                         .try_as<wux::FrameworkElement>();
        if (!child || child.Visibility() != wux::Visibility::Visible) {
            continue;
        }
        if (IsSeparateTrayButton(child)) {
            if (gap) {
                return {};
            }
            buttons.push_back(child);
        } else if (!buttons.empty() && child.ActualWidth() > 0) {
            gap = true;
        }
    }
    return buttons;
}

// The layout is worked out only from values the mod's own margins can't
// change, so it settles. Two things could still move them. Rounding at scales
// like 150% can shift a size or a position by under a DIP, so differences that
// small are ignored. And another mod can set a margin of its own on the same
// element (Separate System Tray Icons does with its icon padding). Its margin
// is taken as the element's own, but only a few times for one element, so a
// margin that keeps changing can't keep changing the layout.
constexpr int kMaxRebases = 3;
constexpr double kWidthSlack = 1.0;
constexpr double kMarginSlack = 0.75;

bool NearThickness(wux::Thickness const& a, wux::Thickness const& b) {
    return std::abs(a.Left - b.Left) < kMarginSlack &&
           std::abs(a.Top - b.Top) < kMarginSlack &&
           std::abs(a.Right - b.Right) < kMarginSlack &&
           std::abs(a.Bottom - b.Bottom) < kMarginSlack;
}

// The element's width, as it was last used unless it really changed.
double NaturalWidth(wux::FrameworkElement const& element) {
    double width = element.ActualWidth();
    StackedButton* known = FindStackedButton(element);
    if (known && known->width > 0 &&
        std::abs(width - known->width) <= kWidthSlack) {
        return known->width;
    }
    return width;
}

void RememberWidth(wux::FrameworkElement const& element, double width) {
    if (StackedButton* known = FindStackedButton(element)) {
        known->width = width;
    }
}

// The margin the element had before the mod changed it. False for a bound
// margin, which is Windows' own and stays as it is.
bool GetBaseMargin(wux::FrameworkElement const& element, wux::Thickness& base) {
    base = element.Margin();
    if (StackedButton* known = FindStackedButton(element)) {
        if (SameThickness(base, known->applied) ||
            known->rebases >= kMaxRebases) {
            base = known->base;
        }
        return true;
    }
    return !IsBinding(
        element.ReadLocalValue(wux::FrameworkElement::MarginProperty()));
}

// Sets a stacking margin and remembers what to put back. Returns true when the
// margin changed.
bool SetStackedMargin(wux::FrameworkElement const& element,
                      wux::Thickness const& base,
                      wux::Thickness const& margin) {
    StackedButton* known = FindStackedButton(element);
    bool added = !known;
    if (added) {
        StackedButton button;
        button.element = winrt::make_weak(element);
        button.savedMargin =
            element.ReadLocalValue(wux::FrameworkElement::MarginProperty());
        button.applied = element.Margin();
        button.base = base;
        g_stackedButtons.push_back(std::move(button));
        known = &g_stackedButtons.back();
    } else if (!SameThickness(element.Margin(), known->applied)) {
        // Someone else set a margin of their own, that's the one to restore
        // from now on.
        known->savedMargin =
            element.ReadLocalValue(wux::FrameworkElement::MarginProperty());
    }
    else if (NearThickness(margin, known->applied)) {
        return false;
    }
    if (!added && !SameThickness(base, known->base) &&
        ++known->rebases == kMaxRebases) {
        Wh_Log(L"The margin of %s keeps changing, keeping the layout as it is",
               std::wstring(element.Name()).c_str());
    }
    known->base = base;
    known->applied = margin;
    if (SameThickness(element.Margin(), margin)) {
        return false;
    }
    g_selfSetting = true;
    element.Margin(margin);
    g_selfSetting = false;
    return true;
}

// Puts back the stacked elements that aren't in the list anymore.
void ForgetOtherStacked(std::vector<wux::FrameworkElement> const& keep) {
    for (auto it = g_stackedButtons.begin(); it != g_stackedButtons.end();) {
        auto element = it->element.get();
        if (element &&
            std::find(keep.begin(), keep.end(), element) != keep.end()) {
            ++it;
            continue;
        }
        PutBackStackedButton(*it);
        it = g_stackedButtons.erase(it);
    }
}

// Stacks the buttons row by row from the top left, in as few columns as the
// rows allow, each column as wide as its widest button. Every button but the
// last takes no width in the tray row and is moved to its column by its left
// margin, the last one takes the width of the whole block. The top and bottom
// margins move a button up or down from the middle line. Margins are real
// layout, so the hover and click area move with the button. Returns false when
// the buttons stay on one line.
bool StackSeparateTrayButtons(wux::FrameworkElement const& itemsRow) {
    std::vector<wux::FrameworkElement> buttons;
    if (TrayFullHeightOn() && g_settings.multirowLayout &&
        g_settings.trayExtraWrap) {
        buttons = FindSeparateTrayButtons(itemsRow);
    }
    if (buttons.size() < 2) {
        ClearStackedButtons();
        return false;
    }
    if (StackingPaused()) {
        return !g_stackedButtons.empty();
    }

    ForgetOtherStacked(buttons);

    std::vector<wux::Thickness> bases;
    std::vector<double> widths;
    for (auto const& element : buttons) {
        wux::Thickness base{};
        if (!GetBaseMargin(element, base)) {
            ClearStackedButtons();
            return false;
        }
        if (!(element.ActualWidth() > 0)) {
            // Not laid out yet, LayoutUpdated calls this again.
            return !g_stackedButtons.empty();
        }
        bases.push_back(base);
        widths.push_back(NaturalWidth(element) + base.Left + base.Right);
    }

    int rows = g_effectiveRows;
    int total = static_cast<int>(buttons.size());
    int columns = (total + rows - 1) / rows;
    int usedRows = (total + columns - 1) / columns;
    std::vector<double> columnWidths(columns, 0);
    for (int i = 0; i < total; i++) {
        columnWidths[i % columns] = std::max(columnWidths[i % columns],
                                             widths[i]);
    }
    std::vector<double> columnLefts(columns, 0);
    for (int c = 1; c < columns; c++) {
        columnLefts[c] = columnLefts[c - 1] + columnWidths[c - 1];
    }
    double blockWidth = columnLefts[columns - 1] + columnWidths[columns - 1];
    double rowHeight = g_settings.rowHeight;

    bool changed = false;
    for (int i = 0; i < total; i++) {
        auto const& element = buttons[i];
        wux::Thickness const& base = bases[i];
        int column = i % columns;
        double left = std::floor(columnLefts[column] +
                                 (columnWidths[column] - widths[i]) / 2) +
                      base.Left;
        double down = (i / columns - (usedRows - 1) / 2.0) * rowHeight;
        double slotWidth = i == total - 1 ? blockWidth : 0;
        double width = widths[i] - base.Left - base.Right;
        wux::Thickness margin{left, base.Top + down, slotWidth - width - left,
                              base.Bottom - down};
        changed |= SetStackedMargin(element, base, margin);
        RememberWidth(element, width);
    }
    if (changed) {
        CountStackChange();
    }
    static thread_local int lastShape = 0;
    int shape = total * 10000 + columns * 100 + usedRows;
    if (changed && shape != lastShape) {
        lastShape = shape;
        Wh_Log(L"Separate tray buttons stacked: %d buttons in %d columns and"
               L" %d rows, %.0f wide",
               total, columns, usedRows, blockWidth);
    }
    return true;
}

// One thing in the shared grid: an item of the tray row, or one notification
// area icon. It takes span cells of one row.
struct GridItem {
    wux::FrameworkElement element{nullptr};
    bool icon = false;
    int span = 1;
    int row = 0;
    int column = 0;
};

// The shape of the shared grid: columns left of the clock, and the columns
// that go on over the clock in the rows it leaves free.
struct GridShape {
    int columns = 0;
    int extra = 0;
    std::vector<bool> freeRows;
};

// Puts the items in order, each in the first free run of cells that holds it,
// row by row from the top left, so a narrow item can fill a hole before a wide
// one. A free row is longer by the columns over the clock. Sets the fewest
// columns left of the clock that take all the items.
void PackGrid(std::vector<GridItem>& items, int rows, GridShape& shape) {
    int cells = 0;
    int widest = 1;
    for (auto const& item : items) {
        cells += item.span;
        widest = std::max(widest, item.span);
    }
    int first = shape.extra > 0 ? 0
                                : std::max(widest, (cells + rows - 1) / rows);
    for (int columns = first;; columns++) {
        int stride = columns + shape.extra;
        std::vector<bool> used(rows * stride);
        bool fits = true;
        for (auto& item : items) {
            bool placed = false;
            for (int cell = 0; cell < rows * stride && !placed; cell++) {
                int length = columns + (shape.extra > 0 &&
                                                shape.freeRows[cell / stride]
                                            ? shape.extra
                                            : 0);
                if (cell % stride + item.span > length) {
                    continue;
                }
                auto start = used.begin() + cell;
                if (std::find(start, start + item.span, true) !=
                    start + item.span) {
                    continue;
                }
                std::fill(start, start + item.span, true);
                item.row = cell / stride;
                item.column = cell % stride;
                placed = true;
            }
            if (!placed) {
                fits = false;
                break;
            }
        }
        if (fits || columns >= cells) {
            shape.columns = columns;
            return;
        }
    }
}

// The places above and below the clock and notification bell button: how many
// columns fit over it, and which rows it doesn't reach into. The button is
// centred and one row tall unless the full height highlight is on, so with 3
// rows or more the outer rows are free. Nothing is moved or resized.
void FindRoomAroundClock(wux::FrameworkElement const& itemsRow,
                         wux::FrameworkElement const& clock,
                         int rows,
                         double cellWidth,
                         GridShape& shape) {
    if (!g_settings.fillAroundClock || !clock ||
        clock.Visibility() != wux::Visibility::Visible ||
        !(clock.ActualWidth() > 0) || !(clock.ActualHeight() > 0)) {
        return;
    }
    wux::Thickness margin = clock.Margin();
    int extra = static_cast<int>(
        std::floor((margin.Left + clock.ActualWidth() + 0.5) / cellWidth));
    if (extra < 1) {
        return;
    }
    double rowHeight = g_settings.rowHeight;
    double top = clock.TransformToVisual(itemsRow).TransformPoint({0, 0}).Y -
                 (itemsRow.ActualHeight() - rows * rowHeight) / 2;
    double bottom = top + clock.ActualHeight();
    std::vector<bool> freeRows(rows);
    bool any = false;
    for (int r = 0; r < rows; r++) {
        freeRows[r] = (r + 1) * rowHeight <= top + 0.5 ||
                      r * rowHeight >= bottom - 0.5;
        any = any || freeRows[r];
    }
    if (any) {
        shape.extra = extra;
        shape.freeRows = std::move(freeRows);
    }
}

// Lists everything left of the clock in tray order: the chevron, each
// notification area icon, the language and other system items, and the buttons
// of the Separate System Tray Icons mod. Only with that mod on and both it and
// the icons filling two or more rows. False when there's no shared grid.
bool PlanTrayGrid(wux::FrameworkElement const& iconList,
                  double cellWidth,
                  std::vector<GridItem>& items,
                  GridShape& shape) {
    items.clear();
    shape = {};
    int rows = g_effectiveRows;
    if (rows < 2 || cellWidth <= 0 || !TrayFullHeightOn() ||
        !g_settings.multirowLayout || !g_settings.trayWrap ||
        !g_settings.trayExtraWrap) {
        return false;
    }
    auto itemsRow = FindTrayItemsRow(iconList);
    if (!itemsRow) {
        return false;
    }
    bool otherMod = false;
    bool list = false;
    wux::FrameworkElement clock{nullptr};
    int count = wuxm::VisualTreeHelper::GetChildrenCount(itemsRow);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(itemsRow, i)
                         .try_as<wux::FrameworkElement>();
        if (!child) {
            continue;
        }
        auto name = child.Name();
        // The clock and Show desktop stay on the right.
        if (name == L"NotificationCenterButton" || name == L"ShowDesktopStack") {
            if (name == L"NotificationCenterButton") {
                clock = child;
            }
            break;
        }
        if (child.Visibility() != wux::Visibility::Visible) {
            continue;
        }
        if (child == iconList) {
            auto itemsControl = iconList.try_as<wuxc::ItemsControl>();
            auto panel =
                itemsControl ? itemsControl.ItemsPanelRoot() : nullptr;
            if (!panel) {
                return false;
            }
            int icons = wuxm::VisualTreeHelper::GetChildrenCount(panel);
            for (int k = 0; k < icons; k++) {
                auto icon = wuxm::VisualTreeHelper::GetChild(panel, k)
                                .try_as<wux::FrameworkElement>();
                if (icon && icon.Visibility() == wux::Visibility::Visible) {
                    items.push_back({icon, true});
                }
            }
            list = true;
            continue;
        }
        if (!(child.ActualWidth() > 0)) {
            continue;
        }
        wux::Thickness base{};
        if (!GetBaseMargin(child, base)) {
            return false;
        }
        otherMod = otherMod || IsSeparateTrayButton(child);
        double width = NaturalWidth(child) + base.Left + base.Right;
        // 2 spare pixels, so rounding doesn't cost a cell.
        int span = std::max(
            1, static_cast<int>(std::ceil((width - 2) / cellWidth)));
        items.push_back({child, false, span});
    }
    // The last item of the tray row carries the width of the grid.
    if (!otherMod || !list || items.empty() || items.back().icon) {
        return false;
    }
    FindRoomAroundClock(itemsRow, clock, rows, cellWidth, shape);
    PackGrid(items, rows, shape);
    return true;
}

// The columns of the icon list's own grid.
int ListColumns(GridShape const& shape) {
    return std::max(1, shape.columns + shape.extra);
}

// Moves everything into its cell. Items of the tray row, the icon list among
// them, take no width, and the last one takes the width of the whole grid. The
// icons move out of their place in the list the same way. Cells past the
// columns left of the clock land above or below the clock. Only margins change,
// so hover and click areas move along. Returns false when there's no shared
// grid.
bool ApplyTrayGrid(wux::FrameworkElement const& iconList, double cellWidth) {
    std::vector<GridItem> items;
    GridShape shape;
    bool planned = PlanTrayGrid(iconList, cellWidth, items, shape);
    auto itemsControl = iconList.try_as<wuxc::ItemsControl>();
    auto panel = itemsControl ? itemsControl.ItemsPanelRoot() : nullptr;
    wux::Thickness listBase{};
    if (!planned || !panel || !GetBaseMargin(iconList, listBase)) {
        return false;
    }
    if (StackingPaused()) {
        return true;
    }
    // A new icon panel has no places for its icons until it's arranged, and
    // offsets worked out before that are far off. LayoutUpdated calls this
    // again.
    for (auto const& item : items) {
        if (!item.icon) {
            continue;
        }
        auto slot =
            wuxc::Primitives::LayoutInformation::GetLayoutSlot(item.element);
        if (slot.Width <= 0 && slot.Height <= 0) {
            return true;
        }
    }
    std::vector<wux::FrameworkElement> keep{iconList};
    std::vector<wux::Thickness> bases;
    int usedRows = 1;
    for (auto const& item : items) {
        wux::Thickness base{};
        if (!GetBaseMargin(item.element, base)) {
            return false;
        }
        bases.push_back(base);
        keep.push_back(item.element);
        usedRows = std::max(usedRows, item.row + 1);
    }
    ForgetOtherStacked(keep);

    int rows = g_effectiveRows;
    double rowHeight = g_settings.rowHeight;
    // The width the grid takes in the tray row, and the width of the icon
    // list, which also covers the columns over the clock.
    double gridWidth = shape.columns * cellWidth;
    double listWidth = ListColumns(shape) * cellWidth;
    // The rows above and below the clock only line up with the grid when the
    // grid keeps all the rows.
    if (shape.extra > 0) {
        usedRows = rows;
    }
    // The icon list is as tall as all the rows.
    double top = (rows - usedRows) * rowHeight / 2;
    auto panelOrigin = panel.TransformToVisual(iconList).TransformPoint({0, 0});
    bool changed = SetStackedMargin(
        iconList, listBase,
        {listBase.Left, listBase.Top, -listWidth - listBase.Left,
         listBase.Bottom});
    int icons = 0;
    for (size_t i = 0; i < items.size(); i++) {
        GridItem const& item = items[i];
        wux::Thickness const& base = bases[i];
        if (item.icon) {
            auto slot = wuxc::Primitives::LayoutInformation::GetLayoutSlot(
                item.element);
            double dx = item.column * cellWidth - (panelOrigin.X + slot.X);
            double dy =
                top + item.row * rowHeight - (panelOrigin.Y + slot.Y);
            changed |= SetStackedMargin(item.element, base,
                                        {base.Left + dx, base.Top + dy,
                                         base.Right - dx, base.Bottom - dy});
            icons++;
            continue;
        }
        double width = NaturalWidth(item.element);
        double left = std::floor(
                          item.column * cellWidth +
                          (item.span * cellWidth - width - base.Left -
                           base.Right) /
                              2) +
                      base.Left;
        double down = (item.row - (usedRows - 1) / 2.0) * rowHeight;
        double slotWidth = i == items.size() - 1 ? gridWidth : 0;
        changed |= SetStackedMargin(item.element, base,
                                    {left, base.Top + down,
                                     slotWidth - width - left,
                                     base.Bottom - down});
        RememberWidth(item.element, width);
    }
    g_trayGrid = true;
    if (changed) {
        CountStackChange();
    }
    static thread_local int lastShape = 0;
    int logged = static_cast<int>(items.size()) * 10000 + shape.columns * 100 +
                 shape.extra * 20 + usedRows;
    if (changed && logged != lastShape) {
        lastShape = logged;
        Wh_Log(L"Notification area packed: %d icons and %d other items in %d"
               L" columns and %d rows, %.0f wide, %d columns over the clock",
               icons, static_cast<int>(items.size()) - icons, shape.columns,
               usedRows, gridWidth, shape.extra);
    }
    return true;
}

void UpdateStackKeys(wux::FrameworkElement const& iconList,
                     wux::FrameworkElement const& itemsRow,
                     bool stacked);

// Every item of the notification area but Show desktop gets one row of
// height, centred, unless the full height highlight is on. With the icons
// filling the rows the icon list sizes itself. Stacked items are always one
// row tall. iconWidth is the width of one notification area icon when they
// fill the rows, 0 otherwise.
void ApplyTraySlots(wux::FrameworkElement const& iconList, double iconWidth) {
    auto itemsRow = FindTrayItemsRow(iconList);
    if (!itemsRow) {
        return;
    }
    double rowHeight = g_settings.rowHeight;
    bool oneRow = !g_settings.trayFullHighlight;
    bool wrap = iconWidth > 0;
    bool stacked = wrap && ApplyTrayGrid(iconList, iconWidth);
    if (!stacked) {
        // The shared grid is gone, so is the icon list's part in it.
        if (g_trayGrid) {
            ClearStackedButtons();
        }
        stacked = StackSeparateTrayButtons(itemsRow);
    }
    UpdateStackKeys(iconList, itemsRow, stacked);
    int count = wuxm::VisualTreeHelper::GetChildrenCount(itemsRow);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(itemsRow, i)
                         .try_as<wux::FrameworkElement>();
        if (!child) {
            continue;
        }
        bool keep = child.Name() == L"ShowDesktopStack" ||
                    (wrap && child == iconList);
        if (!keep && (oneRow || (stacked && FindStackedButton(child)))) {
            SetTraySlot(child, rowHeight);
        } else {
            ClearTraySlot(child);
        }
    }
}

// The first control in an icon that can take keyboard focus.
wuxc::Control FindFocusableIn(wux::DependencyObject const& node, int depth) {
    if (auto control = node.try_as<wuxc::Control>()) {
        if (control.IsEnabled() && control.IsTabStop() &&
            control.Visibility() == wux::Visibility::Visible) {
            return control;
        }
    }
    if (depth > 8) {
        return nullptr;
    }
    int count = wuxm::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; i++) {
        if (auto found = FindFocusableIn(
                wuxm::VisualTreeHelper::GetChild(node, i), depth + 1)) {
            return found;
        }
    }
    return nullptr;
}

// Moves the focus out of a block of stacked items with XAML's own directional
// move, started from the middle line at the edge of the block, with the block
// left out. The quick settings button needs a move that comes with a direction
// to put the focus on its first part and walk its parts in order. The search
// stays inside the item of the tray row next to the block, or a full height
// Show desktop can win it. edgeItem is the item of the tray row at the end of
// the block that the move leaves through.
void MoveFocusPast(wux::UIElement const& root,
                   wux::FrameworkElement const& itemsRow,
                   wux::DependencyObject const& edgeItem,
                   wf::Rect const& block,
                   bool next,
                   wux::Input::KeyRoutedEventArgs const& args) {
    wux::Input::FindNextElementOptions options;
    options.SearchRoot(root);
    options.ExclusionRect(block);
    float hintX = next ? block.X + block.Width - 1 : block.X;
    options.HintRect({hintX, block.Y + block.Height / 2 - 1, 1, 2});
    auto direction = next ? wux::Input::FocusNavigationDirection::Right
                          : wux::Input::FocusNavigationDirection::Left;
    if (itemsRow) {
        int rowCount = wuxm::VisualTreeHelper::GetChildrenCount(itemsRow);
        int at = -1;
        for (int i = 0; i < rowCount; i++) {
            if (wuxm::VisualTreeHelper::GetChild(itemsRow, i) == edgeItem) {
                at = i;
                break;
            }
        }
        for (int i = at + (next ? 1 : -1); at >= 0 && i >= 0 && i < rowCount;
             i += next ? 1 : -1) {
            auto sibling = wuxm::VisualTreeHelper::GetChild(itemsRow, i)
                               .try_as<wux::FrameworkElement>();
            if (!sibling || sibling.Visibility() != wux::Visibility::Visible ||
                !(sibling.ActualWidth() > 0) || !FindFocusableIn(sibling, 0)) {
                continue;
            }
            if (IsSeparateTrayButton(sibling)) {
                // The buttons of the Separate System Tray Icons mod have no
                // parts to search, and a search inside one drops the focus
                // out of the taskbar. The button takes the focus itself.
                if (auto control = FindFocusableIn(sibling, 0)) {
                    if (control.Focus(wux::FocusState::Keyboard)) {
                        args.Handled(true);
                    }
                }
            } else {
                options.SearchRoot(sibling);
                if (wux::Input::FocusManager::TryMoveFocus(direction,
                                                           options)) {
                    args.Handled(true);
                }
            }
            break;
        }
    }
    if (!args.Handled()) {
        options.SearchRoot(root);
        if (wux::Input::FocusManager::TryMoveFocus(direction, options)) {
            args.Handled(true);
        }
    }
}

// With the icons in a grid, XAML moves the focus by position, so Right from
// the first icon of a column jumped past the icons under it. Left and Right
// move to the previous and next icon instead, as on one line. Past either
// end, the focus leaves the list from the middle line, where the quick
// settings and the clock sit.
void OnTrayIconsPreviewKeyDown(wux::FrameworkElement const& iconList,
                               wux::Input::KeyRoutedEventArgs const& args) {
    auto key = args.Key();
    bool next = key == winrt::Windows::System::VirtualKey::Right;
    if (g_trayGrid ||
        (!next && key != winrt::Windows::System::VirtualKey::Left)) {
        return;
    }
    TrackedElement* entry = nullptr;
    for (auto& tracked : g_tracked) {
        if (tracked.kind == ElementKind::TrayItems &&
            tracked.element.get() == iconList) {
            entry = &tracked;
            break;
        }
    }
    auto itemsControl = iconList.try_as<wuxc::ItemsControl>();
    if (!entry || entry->trayRows == 0 || !itemsControl) {
        return;
    }
    auto panel = itemsControl.ItemsPanelRoot();
    auto source = args.OriginalSource().try_as<wux::DependencyObject>();
    if (!panel || !source) {
        return;
    }
    // The icon that holds the focus is the child of the panel above it.
    wux::DependencyObject item = source;
    for (int depth = 0; item && depth < 12; depth++) {
        auto parent = wuxm::VisualTreeHelper::GetParent(item);
        if (parent == panel) {
            break;
        }
        item = parent;
    }
    if (!item || wuxm::VisualTreeHelper::GetParent(item) != panel) {
        return;
    }
    int count = wuxm::VisualTreeHelper::GetChildrenCount(panel);
    int index = -1;
    for (int i = 0; i < count; i++) {
        if (wuxm::VisualTreeHelper::GetChild(panel, i) == item) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        return;
    }
    auto focusIn = [&](wux::DependencyObject const& parent, int from) {
        int total = wuxm::VisualTreeHelper::GetChildrenCount(parent);
        for (int i = from; i >= 0 && i < total; i += next ? 1 : -1) {
            auto child = wuxm::VisualTreeHelper::GetChild(parent, i)
                             .try_as<wux::UIElement>();
            if (!child || child.Visibility() != wux::Visibility::Visible) {
                continue;
            }
            if (auto control = FindFocusableIn(child, 0)) {
                if (control.Focus(wux::FocusState::Keyboard)) {
                    args.Handled(true);
                }
                return true;
            }
        }
        return false;
    };
    if (focusIn(panel, index + (next ? 1 : -1))) {
        Wh_Log(L"Tray key %s from icon %d of %d: next icon",
               next ? L"Right" : L"Left", index, count);
        return;
    }
    // Past the last or first icon.
    auto root = iconList.XamlRoot() ? iconList.XamlRoot().Content() : nullptr;
    auto itemsRow = FindTrayItemsRow(iconList);
    if (!root) {
        return;
    }
    auto origin = iconList.TransformToVisual(root).TransformPoint({0, 0});
    wf::Rect list{origin.X, origin.Y,
                  static_cast<float>(iconList.ActualWidth()),
                  static_cast<float>(iconList.ActualHeight())};
    MoveFocusPast(root, itemsRow, iconList, list, next, args);
    Wh_Log(L"Tray key %s from icon %d of %d: out of the list %s",
           next ? L"Right" : L"Left", index, count,
           args.Handled() ? L"moved" : L"left to Windows");
}

// Coming into the stacked icons from the right with Left, Windows picks the
// icon by position, which is the middle row. As on one line, the focus goes
// to the last icon instead, and to the first one coming from the left.
void OnTrayIconsGettingFocus(wux::FrameworkElement const& iconList,
                             wux::Input::GettingFocusEventArgs const& args) {
    auto direction = args.Direction();
    bool fromRight = direction == wux::Input::FocusNavigationDirection::Left;
    if (g_trayGrid ||
        (!fromRight &&
         direction != wux::Input::FocusNavigationDirection::Right)) {
        return;
    }
    TrackedElement* entry = nullptr;
    for (auto& tracked : g_tracked) {
        if (tracked.kind == ElementKind::TrayItems &&
            tracked.element.get() == iconList) {
            entry = &tracked;
            break;
        }
    }
    auto itemsControl = iconList.try_as<wuxc::ItemsControl>();
    if (!entry || entry->trayRows == 0 || !itemsControl) {
        return;
    }
    // Only a move that comes from outside the list.
    for (auto node = args.OldFocusedElement(); node;
         node = wuxm::VisualTreeHelper::GetParent(node)) {
        if (node == iconList) {
            return;
        }
    }
    auto panel = itemsControl.ItemsPanelRoot();
    if (!panel) {
        return;
    }
    int count = wuxm::VisualTreeHelper::GetChildrenCount(panel);
    for (int k = 0; k < count; k++) {
        int i = fromRight ? count - 1 - k : k;
        auto child = wuxm::VisualTreeHelper::GetChild(panel, i)
                         .try_as<wux::UIElement>();
        if (!child || child.Visibility() != wux::Visibility::Visible) {
            continue;
        }
        if (auto control = FindFocusableIn(child, 0)) {
            if (control != args.NewFocusedElement()) {
                args.TrySetNewFocusedElement(control);
            }
            return;
        }
    }
}

// The item of the tray row that holds the element, when it's a stacked button.
wux::FrameworkElement StackedButtonAbove(wux::FrameworkElement const& itemsRow,
                                         wux::DependencyObject node) {
    for (int depth = 0; node && depth < 12; depth++) {
        auto parent = wuxm::VisualTreeHelper::GetParent(node);
        if (parent == itemsRow) {
            auto element = node.try_as<wux::FrameworkElement>();
            return element && FindStackedButton(element) ? element : nullptr;
        }
        node = parent;
    }
    return nullptr;
}

// The controls under the node that hold no other control.
void CollectFocusable(wux::DependencyObject const& node,
                      std::vector<wuxc::Control>& found,
                      int depth) {
    size_t before = found.size();
    int count = wuxm::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; depth < 12 && i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(node, i);
        auto element = child.try_as<wux::UIElement>();
        if (element && element.Visibility() == wux::Visibility::Visible) {
            CollectFocusable(child, found, depth + 1);
        }
    }
    if (found.size() != before) {
        return;
    }
    if (auto control = node.try_as<wuxc::Control>()) {
        if (control.IsEnabled() && control.IsTabStop()) {
            found.push_back(control);
        }
    }
}

// Everything in the shared grid that takes the focus, in one line order.
std::vector<wuxc::Control> TrayGridControls(
    wux::FrameworkElement const& itemsRow) {
    std::vector<wuxc::Control> controls;
    int count = wuxm::VisualTreeHelper::GetChildrenCount(itemsRow);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(itemsRow, i)
                         .try_as<wux::FrameworkElement>();
        if (!child || !FindStackedButton(child) ||
            child.Visibility() != wux::Visibility::Visible) {
            continue;
        }
        auto itemsControl = child.try_as<wuxc::ItemsControl>();
        if (itemsControl && child.Name() == L"NotificationAreaIcons") {
            auto panel = itemsControl.ItemsPanelRoot();
            int icons =
                panel ? wuxm::VisualTreeHelper::GetChildrenCount(panel) : 0;
            for (int k = 0; k < icons; k++) {
                auto icon = wuxm::VisualTreeHelper::GetChild(panel, k)
                                .try_as<wux::UIElement>();
                if (icon && icon.Visibility() == wux::Visibility::Visible) {
                    if (auto control = FindFocusableIn(icon, 0)) {
                        controls.push_back(control);
                    }
                }
            }
        } else if (IsSeparateTrayButton(child)) {
            if (auto control = FindFocusableIn(child, 0)) {
                controls.push_back(control);
            }
        } else {
            CollectFocusable(child, controls, 0);
        }
    }
    return controls;
}

// Left and Right in the shared grid, in the one line order.
void OnTrayGridKeyDown(wux::FrameworkElement const& itemsRow,
                       wux::Input::KeyRoutedEventArgs const& args) {
    bool next = args.Key() == winrt::Windows::System::VirtualKey::Right;
    auto controls = TrayGridControls(itemsRow);
    int count = static_cast<int>(controls.size());
    int index = -1;
    auto node = args.OriginalSource().try_as<wux::DependencyObject>();
    for (int depth = 0; index < 0 && node && node != itemsRow && depth < 12;
         depth++) {
        for (int i = 0; i < count; i++) {
            if (controls[i].as<wux::DependencyObject>() == node) {
                index = i;
                break;
            }
        }
        node = wuxm::VisualTreeHelper::GetParent(node);
    }
    if (index < 0) {
        return;
    }
    for (int i = index + (next ? 1 : -1); i >= 0 && i < count;
         i += next ? 1 : -1) {
        if (controls[i].Focus(wux::FocusState::Keyboard)) {
            args.Handled(true);
            Wh_Log(L"Tray key %s from grid item %d of %d: next item",
                   next ? L"Right" : L"Left", index, count);
            return;
        }
    }
    auto root = itemsRow.XamlRoot() ? itemsRow.XamlRoot().Content() : nullptr;
    if (!root) {
        return;
    }
    float left = 0, top = 0, right = 0, bottom = 0;
    for (int i = 0; i < count; i++) {
        auto origin = controls[i].TransformToVisual(root).TransformPoint({0, 0});
        float x = origin.X + static_cast<float>(controls[i].ActualWidth());
        float y = origin.Y + static_cast<float>(controls[i].ActualHeight());
        left = i ? std::min(left, origin.X) : origin.X;
        top = i ? std::min(top, origin.Y) : origin.Y;
        right = i ? std::max(right, x) : x;
        bottom = i ? std::max(bottom, y) : y;
    }
    // The item of the tray row at the end of the grid the focus leaves from.
    wux::DependencyObject edge = controls[index];
    int rowCount = wuxm::VisualTreeHelper::GetChildrenCount(itemsRow);
    for (int k = 0; k < rowCount; k++) {
        auto child = wuxm::VisualTreeHelper::GetChild(
                         itemsRow, next ? rowCount - 1 - k : k)
                         .try_as<wux::FrameworkElement>();
        if (child && FindStackedButton(child)) {
            edge = child;
            break;
        }
    }
    // Places over the clock would put the clock inside the block that the
    // search leaves out, so the block ends where the clock starts.
    int rowChildren = wuxm::VisualTreeHelper::GetChildrenCount(itemsRow);
    for (int k = 0; k < rowChildren; k++) {
        auto child = wuxm::VisualTreeHelper::GetChild(itemsRow, k)
                         .try_as<wux::FrameworkElement>();
        if (!child || child.Name() != L"NotificationCenterButton" ||
            !(child.ActualWidth() > 0)) {
            continue;
        }
        float clockX = child.TransformToVisual(root).TransformPoint({0, 0}).X;
        if (right > clockX + 0.5f) {
            right = clockX;
            left = std::min(left, right - 1);
        }
        break;
    }
    MoveFocusPast(root, itemsRow, edge, {left, top, right - left, bottom - top},
                  next, args);
    Wh_Log(L"Tray key %s from grid item %d of %d: out of the grid %s",
           next ? L"Right" : L"Left", index, count,
           args.Handled() ? L"moved" : L"left to Windows");
}

// Left and Right on the stacked buttons of the other mod, in their one line
// order, the same way as on the stacked icons.
void OnStackedButtonKeyDown(wux::FrameworkElement const& itemsRow,
                            wux::Input::KeyRoutedEventArgs const& args) {
    auto key = args.Key();
    bool next = key == winrt::Windows::System::VirtualKey::Right;
    if (!next && key != winrt::Windows::System::VirtualKey::Left) {
        return;
    }
    if (g_trayGrid) {
        OnTrayGridKeyDown(itemsRow, args);
        return;
    }
    auto source = args.OriginalSource().try_as<wux::DependencyObject>();
    auto current = source ? StackedButtonAbove(itemsRow, source) : nullptr;
    if (!current) {
        return;
    }
    auto buttons = FindSeparateTrayButtons(itemsRow);
    auto found = std::find(buttons.begin(), buttons.end(), current);
    if (found == buttons.end()) {
        return;
    }
    int count = static_cast<int>(buttons.size());
    int index = static_cast<int>(found - buttons.begin());
    for (int i = index + (next ? 1 : -1); i >= 0 && i < count;
         i += next ? 1 : -1) {
        if (auto control = FindFocusableIn(buttons[i], 0)) {
            if (control.Focus(wux::FocusState::Keyboard)) {
                args.Handled(true);
            }
            Wh_Log(L"Tray key %s from stacked button %d of %d: next button",
                   next ? L"Right" : L"Left", index, count);
            return;
        }
    }
    auto root = itemsRow.XamlRoot() ? itemsRow.XamlRoot().Content() : nullptr;
    if (!root) {
        return;
    }
    float left = 0, top = 0, right = 0, bottom = 0;
    for (int i = 0; i < count; i++) {
        auto origin = buttons[i].TransformToVisual(root).TransformPoint({0, 0});
        float x = origin.X + static_cast<float>(buttons[i].ActualWidth());
        float y = origin.Y + static_cast<float>(buttons[i].ActualHeight());
        left = i ? std::min(left, origin.X) : origin.X;
        top = i ? std::min(top, origin.Y) : origin.Y;
        right = i ? std::max(right, x) : x;
        bottom = i ? std::max(bottom, y) : y;
    }
    wf::Rect block{left, top, right - left, bottom - top};
    MoveFocusPast(root, itemsRow, next ? buttons.back() : buttons.front(),
                  block, next, args);
    Wh_Log(L"Tray key %s from stacked button %d of %d: out of the buttons %s",
           next ? L"Right" : L"Left", index, count,
           args.Handled() ? L"moved" : L"left to Windows");
}

// The place in the tray row of the item that holds the element, or -1.
int TrayRowPlace(wux::FrameworkElement const& itemsRow,
                 wux::DependencyObject node) {
    for (int depth = 0; node && depth < 12; depth++) {
        auto parent = wuxm::VisualTreeHelper::GetParent(node);
        if (parent == itemsRow) {
            int count = wuxm::VisualTreeHelper::GetChildrenCount(itemsRow);
            for (int i = 0; i < count; i++) {
                if (wuxm::VisualTreeHelper::GetChild(itemsRow, i) == node) {
                    return i;
                }
            }
            return -1;
        }
        node = parent;
    }
    return -1;
}

// Coming into the stacked buttons with Left lands on the last one and with
// Right on the first one, as on one line. A move by position that jumps over
// them, like Left from the clock to the notification area icons, lands on them
// too.
void OnStackedButtonsGettingFocus(wux::FrameworkElement const& itemsRow,
                                  wux::Input::GettingFocusEventArgs const& args) {
    auto direction = args.Direction();
    bool fromRight = direction == wux::Input::FocusNavigationDirection::Left;
    if (!fromRight &&
        direction != wux::Input::FocusNavigationDirection::Right) {
        return;
    }
    auto target = args.NewFocusedElement();
    auto old = args.OldFocusedElement();
    // A move inside the buttons keeps its target.
    if (!target || (old && StackedButtonAbove(itemsRow, old))) {
        return;
    }
    // The items of the tray row that are stacked, in tray order.
    std::vector<wux::FrameworkElement> buttons;
    if (g_trayGrid) {
        int rowCount = wuxm::VisualTreeHelper::GetChildrenCount(itemsRow);
        for (int i = 0; i < rowCount; i++) {
            auto child = wuxm::VisualTreeHelper::GetChild(itemsRow, i)
                             .try_as<wux::FrameworkElement>();
            if (child && FindStackedButton(child)) {
                buttons.push_back(child);
            }
        }
    } else {
        buttons = FindSeparateTrayButtons(itemsRow);
    }
    if (buttons.empty()) {
        return;
    }
    if (!StackedButtonAbove(itemsRow, target)) {
        int first = TrayRowPlace(itemsRow, buttons.front());
        int last = TrayRowPlace(itemsRow, buttons.back());
        int from = old ? TrayRowPlace(itemsRow, old) : -1;
        int to = TrayRowPlace(itemsRow, target);
        bool jumped = from >= 0 && to >= 0 &&
                      (fromRight ? from > last && to < first
                                 : from < first && to > last);
        if (!jumped) {
            return;
        }
    }
    std::vector<wuxc::Control> controls;
    if (g_trayGrid) {
        controls = TrayGridControls(itemsRow);
    } else {
        for (auto const& button : buttons) {
            if (auto control = FindFocusableIn(button, 0)) {
                controls.push_back(control);
            }
        }
    }
    int count = static_cast<int>(controls.size());
    for (int k = 0; k < count; k++) {
        if (auto control = controls[fromRight ? count - 1 - k : k]) {
            if (control != target) {
                args.TrySetNewFocusedElement(control);
            }
            return;
        }
    }
}

void DetachStackKeys(TrackedElement& entry) {
    try {
        if (auto row = entry.extraRow.get()) {
            if (entry.extraKeyToken) {
                row.PreviewKeyDown(entry.extraKeyToken);
            }
            if (entry.extraFocusToken) {
                row.GettingFocus(entry.extraFocusToken);
            }
        }
    } catch (...) {
        Wh_Log(L"Untrack error %08X", winrt::to_hresult());
    }
    entry.extraRow = nullptr;
    entry.extraKeyToken = {};
    entry.extraFocusToken = {};
}

// The tray row gets the key and focus handlers while buttons are stacked.
void UpdateStackKeys(wux::FrameworkElement const& iconList,
                     wux::FrameworkElement const& itemsRow,
                     bool stacked) {
    TrackedElement* entry = nullptr;
    for (auto& tracked : g_tracked) {
        if (tracked.kind == ElementKind::TrayItems &&
            tracked.element.get() == iconList) {
            entry = &tracked;
            break;
        }
    }
    if (!entry) {
        return;
    }
    if (!stacked || (entry->extraKeyToken && entry->extraRow.get() != itemsRow)) {
        DetachStackKeys(*entry);
    }
    if (!stacked || entry->extraKeyToken) {
        return;
    }
    entry->extraRow = winrt::make_weak(itemsRow);
    entry->extraKeyToken = itemsRow.PreviewKeyDown(
        [](wf::IInspectable const& sender,
           wux::Input::KeyRoutedEventArgs const& args) {
            if (g_unloading) {
                return;
            }
            try {
                if (auto row = sender.try_as<wux::FrameworkElement>()) {
                    OnStackedButtonKeyDown(row, args);
                }
            } catch (...) {
                Wh_Log(L"Tray key error %08X", winrt::to_hresult());
            }
        });
    entry->extraFocusToken = itemsRow.GettingFocus(
        [](wux::UIElement const& sender,
           wux::Input::GettingFocusEventArgs const& args) {
            if (g_unloading) {
                return;
            }
            try {
                if (auto row = sender.try_as<wux::FrameworkElement>()) {
                    OnStackedButtonsGettingFocus(row, args);
                }
            } catch (...) {
                Wh_Log(L"Tray focus error %08X", winrt::to_hresult());
            }
        });
}

void UndoTrayIconRows(TrackedElement& entry,
                      wux::FrameworkElement const& element) {
    if (entry.trayRows != 0) {
        RestoreSaved(entry, element);
        entry.trayRows = 0;
        entry.trayItemHeight = 0;
        entry.baseWidth = 0;
        Wh_Log(L"Tray icons back on one line");
    }
}

void ApplyTrayRows(TrackedElement& entry) {
    auto element = entry.element.get();
    if (!element) {
        return;
    }
    // The parents go back to their own height through ApplyHeight.
    if (!TrayFullHeightOn()) {
        if (entry.rowsApplied) {
            UndoTrayIconRows(entry, element);
            DetachStackKeys(entry);
            ClearStackedButtons();
            ClearAllTraySlots();
            entry.rowsApplied = false;
        }
        return;
    }
    if (!entry.rowsApplied) {
        entry.rowsApplied = true;
        Wh_Log(L"Notification area gets the full taskbar height");
    }
    TrackTrayAncestors(element);

    int rows = g_effectiveRows;
    double itemHeight = g_settings.rowHeight;
    auto itemsControl = element.try_as<wuxc::ItemsControl>();
    int shown = 0;
    // Like the button rows, the icons only wrap with the rows layout on.
    bool wrap =
        g_settings.trayWrap && g_settings.multirowLayout && itemsControl;
    if (wrap && entry.baseWidth <= 0) {
        // Not known before the first layout pass, LayoutUpdated calls this
        // again.
        double width = MeasureTrayItemWidth(itemsControl);
        if (width > 4) {
            entry.baseWidth = width;
        } else {
            wrap = false;
        }
    }
    if (!wrap) {
        UndoTrayIconRows(entry, element);
        ApplyTraySlots(element, 0);
        return;
    }
    // As few columns as the rows allow, so 5 icons on 4 rows take two
    // columns and three rows.
    if (entry.trayRows != 0 && !itemsControl.ItemsPanelRoot()) {
        // The new grid isn't built yet, LayoutUpdated calls this again.
        return;
    }
    MeasureTrayItemWidth(itemsControl, &shown);
    int columns = shown > 0 ? (shown + rows - 1) / rows : 1;
    // With the other mod's buttons in the same grid, it sets the columns.
    double iconWidth = std::ceil(entry.baseWidth);
    std::vector<GridItem> gridItems;
    GridShape shape;
    if (PlanTrayGrid(element, iconWidth, gridItems, shape)) {
        columns = ListColumns(shape);
    }

    // The icon list fills the rows itself, so it can't keep a one row slot.
    ClearTraySlot(element);
    if (!SaveOnce(entry, element, wuxc::ItemsControl::ItemsPanelProperty()) ||
        !SaveOnce(entry, element, wux::FrameworkElement::HeightProperty()) ||
        !SaveOnce(entry, element,
                  wux::FrameworkElement::VerticalAlignmentProperty())) {
        ApplyTraySlots(element, 0);
        return;
    }
    // Replacing the panel rebuilds every icon, so it counts as a layout change
    // too and waits while the layout is paused.
    if ((entry.trayRows != columns || entry.trayItemHeight != itemHeight) &&
        (entry.trayRows == 0 || !StackingPaused())) {
        auto itemsPanel = LoadWrapGridTemplate(
            columns, static_cast<int>(iconWidth),
            static_cast<int>(itemHeight));
        if (!itemsPanel) {
            ApplyTraySlots(element, 0);
            return;
        }
        g_selfSetting = true;
        itemsControl.ItemsPanel(itemsPanel);
        g_selfSetting = false;
        entry.trayRows = columns;
        entry.trayItemHeight = itemHeight;
        CountStackChange();
        Wh_Log(L"Tray icons in %d columns (%d icons, %d rows), icon slot"
               L" %.0fx%.0f",
               columns, shown, rows, entry.baseWidth, itemHeight);
    }
    g_selfSetting = true;
    SetDoubleIfDifferent(element, wux::FrameworkElement::HeightProperty(),
                         rows * itemHeight);
    if (element.VerticalAlignment() != wux::VerticalAlignment::Center) {
        element.VerticalAlignment(wux::VerticalAlignment::Center);
    }
    g_selfSetting = false;
    ApplyTraySlots(element, iconWidth);
}

void ApplyTrayHost(TrackedElement& entry) {
    if (!TrayFullHeightOn()) {
        return;
    }
    auto host = entry.element.get();
    if (!host) {
        return;
    }
    auto items = FindItemsControl(host);
    if (!items) {
        return;
    }
    InstanceHandle handle = PseudoHandle(items);
    if (!FindTracked(handle)) {
        Wh_Log(L"Tray icon list found: %s #%s", ClassNameOf(items).c_str(),
               std::wstring(items.Name()).c_str());
        TrackElement(handle, items, ElementKind::TrayItems);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Tracking and callbacks

void OnTrackedPropertyChanged(wux::DependencyObject const& sender,
                              wux::DependencyProperty const& property) {
    if (g_selfSetting || g_unloading) {
        return;
    }
    try {
        auto element = sender.try_as<wux::FrameworkElement>();
        if (!element) {
            return;
        }
        TrackedElement* entry = FindTrackedByElement(element);
        if (!entry) {
            return;
        }
        // Windows set a new value. Remember it as the value to restore, then
        // put the mod's value back.
        UpdateSaved(*entry, element, property);
        ApplyHeight(*entry);
    } catch (...) {
        Wh_Log(L"Property callback error %08X", winrt::to_hresult());
    }
}

void TrackElement(InstanceHandle handle,
                  wux::FrameworkElement const& element,
                  ElementKind kind) {
    if (FindTracked(handle)) {
        return;
    }

    RememberCurrentThread();

    TrackedElement entry;
    entry.handle = handle;
    entry.kind = kind;
    entry.element = winrt::make_weak(element);

    if (kind == ElementKind::Frame || kind == ElementKind::Inner) {
        auto callback = wux::DependencyPropertyChangedCallback(
            &OnTrackedPropertyChanged);
        entry.heightToken = element.RegisterPropertyChangedCallback(
            wux::FrameworkElement::HeightProperty(), callback);
        entry.maxHeightToken = element.RegisterPropertyChangedCallback(
            wux::FrameworkElement::MaxHeightProperty(), callback);
    } else if (kind == ElementKind::Repeater) {
        entry.layoutUpdatedToken = element.LayoutUpdated(
            [handle](wf::IInspectable const&, wf::IInspectable const&) {
                if (g_unloading || g_inArrangeRows) {
                    return;
                }
                g_inArrangeRows = true;
                try {
                    if (TrackedElement* tracked = FindTracked(handle)) {
                        ArrangeRows(*tracked);
                    }
                } catch (...) {
                    Wh_Log(L"Rows error %08X", winrt::to_hresult());
                }
                g_selfSetting = false;
                g_inArrangeRows = false;
            });
    } else if (kind == ElementKind::TrayItems) {
        entry.previewKeyToken = element.PreviewKeyDown(
            [](wf::IInspectable const& sender,
               wux::Input::KeyRoutedEventArgs const& args) {
                if (g_unloading) {
                    return;
                }
                try {
                    if (auto list = sender.try_as<wux::FrameworkElement>()) {
                        OnTrayIconsPreviewKeyDown(list, args);
                    }
                } catch (...) {
                    Wh_Log(L"Tray key error %08X", winrt::to_hresult());
                }
            });
        entry.gettingFocusToken = element.GettingFocus(
            [](wux::UIElement const& sender,
               wux::Input::GettingFocusEventArgs const& args) {
                if (g_unloading) {
                    return;
                }
                try {
                    if (auto list = sender.try_as<wux::FrameworkElement>()) {
                        OnTrayIconsGettingFocus(list, args);
                    }
                } catch (...) {
                    Wh_Log(L"Tray focus error %08X", winrt::to_hresult());
                }
            });
        entry.layoutUpdatedToken = element.LayoutUpdated(
            [handle](wf::IInspectable const&, wf::IInspectable const&) {
                if (g_unloading || g_inArrangeRows) {
                    return;
                }
                g_inArrangeRows = true;
                try {
                    if (TrackedElement* tracked = FindTracked(handle)) {
                        ApplyTrayRows(*tracked);
                    }
                } catch (...) {
                    Wh_Log(L"Tray rows error %08X", winrt::to_hresult());
                }
                g_selfSetting = false;
                g_inArrangeRows = false;
            });
    }

    g_tracked.push_back(std::move(entry));
    TrackedElement& added = g_tracked.back();

    if (kind == ElementKind::Frame || kind == ElementKind::Inner) {
        ApplyHeight(added);
        if (kind == ElementKind::Frame) {
            RequestTaskbarRecalc();
        }
    } else if (kind == ElementKind::Icon) {
        ApplyIcon(added);
    } else if (kind == ElementKind::TrayHost) {
        ApplyTrayHost(added);
    } else if (kind == ElementKind::TrayItems) {
        ApplyTrayRows(added);
    }
}

void UntrackEntry(TrackedElement& entry, bool restore) {
    // The tray row can outlive the icon list, so its handlers go first.
    DetachStackKeys(entry);
    auto element = entry.element.get();
    if (!element) {
        return;
    }
    try {
        if (entry.heightToken) {
            element.UnregisterPropertyChangedCallback(
                wux::FrameworkElement::HeightProperty(), entry.heightToken);
        }
        if (entry.maxHeightToken) {
            element.UnregisterPropertyChangedCallback(
                wux::FrameworkElement::MaxHeightProperty(),
                entry.maxHeightToken);
        }
        if (entry.layoutUpdatedToken) {
            element.LayoutUpdated(entry.layoutUpdatedToken);
        }
        if (entry.previewKeyToken) {
            element.PreviewKeyDown(entry.previewKeyToken);
        }
        if (entry.gettingFocusToken) {
            element.GettingFocus(entry.gettingFocusToken);
        }
    } catch (...) {
        Wh_Log(L"Untrack error %08X", winrt::to_hresult());
    }
    entry.heightToken = 0;
    entry.maxHeightToken = 0;
    entry.layoutUpdatedToken = {};
    entry.previewKeyToken = {};
    entry.gettingFocusToken = {};
    if (restore) {
        if (entry.kind == ElementKind::Repeater) {
            UndoRows(entry);
        }
        RestoreSaved(entry, element);
        entry.rowsApplied = false;
    }
}

void ForgetHandle(InstanceHandle handle) {
    for (auto it = g_tracked.begin(); it != g_tracked.end(); ++it) {
        if (it->handle == handle) {
            UntrackEntry(*it, /*restore=*/false);
            if (it->kind == ElementKind::Repeater) {
                ClearRowTransforms();
            } else if (it->kind == ElementKind::TrayItems) {
                ClearStackedButtons();
            }
            g_tracked.erase(it);
            return;
        }
    }
}

// Tray parents are keyed by their object address, and a new element can get
// that address once the old one is gone. So an entry whose element went away
// lets go of its callbacks and of that address, and a new element at the
// same address is tracked again. The entry itself stays in g_tracked until
// the mod unloads, because a caller further up the stack may hold a
// reference into the deque, and erasing from its middle would break it.
void PruneExpiredTrayParents() {
    for (auto& entry : g_tracked) {
        if (entry.trayParent && !entry.element.get()) {
            try {
                UntrackEntry(entry, /*restore=*/false);
            } catch (...) {
            }
            entry.trayParent = false;
            entry.handle = 0;
        }
    }
}

// Measures the button list again and hands the grip fresh hit areas. A
// layout pass can report a list that is still being built (after a reload,
// say), and nothing may lay it out again for a long time.
void WINAPI RepublishForCurrentThread(PVOID) {
    PruneExpiredTrayParents();
    g_passReason = L"re-measure";
    try {
        for (size_t i = 0; i < g_tracked.size(); i++) {
            if (g_tracked[i].kind == ElementKind::Repeater) {
                ArrangeRows(g_tracked[i]);
            }
        }
    } catch (...) {
        Wh_Log(L"Republish error %08X", winrt::to_hresult());
    }
    g_passReason = L"layout";
}

// Re-applies the current settings to everything tracked on this thread.
void WINAPI ApplyAllForCurrentThread(PVOID) {
    try {
        for (auto& entry : g_tracked) {
            switch (entry.kind) {
                case ElementKind::Frame:
                case ElementKind::Inner:
                    ApplyHeight(entry);
                    break;
                case ElementKind::Icon:
                    ApplyIcon(entry);
                    break;
                case ElementKind::Repeater:
                    if (auto element = entry.element.get()) {
                        element.InvalidateMeasure();
                    }
                    break;
                case ElementKind::TrayHost:
                case ElementKind::TrayItems:
                    break;
            }
        }
        // TrayHost can add new entries, so the tray goes in a second pass
        // by index.
        for (size_t i = 0; i < g_tracked.size(); i++) {
            if (g_tracked[i].kind == ElementKind::TrayHost) {
                ApplyTrayHost(g_tracked[i]);
            } else if (g_tracked[i].kind == ElementKind::TrayItems) {
                ApplyTrayRows(g_tracked[i]);
            }
        }
    } catch (...) {
        Wh_Log(L"Apply error %08X", winrt::to_hresult());
    }
}

void WINAPI RestoreAllForCurrentThread(PVOID) {
    for (auto& entry : g_tracked) {
        try {
            UntrackEntry(entry, /*restore=*/true);
        } catch (...) {
            Wh_Log(L"Restore error %08X", winrt::to_hresult());
        }
    }
    ClearRowTransforms();
    ClearStackedButtons();
    ClearAllTraySlots();
    // std::exchange frees the memory too, clear() would keep it.
    std::exchange(g_tracked, {});
    std::exchange(g_lastPassStop, {});
    std::exchange(g_lastRowsSummary, {});
}

// Classifies an element reported by XAML diagnostics.
void OnElementAdded(InstanceHandle handle,
                    wux::FrameworkElement const& element,
                    PCWSTR type) {
    std::wstring_view typeName = type ? type : L"";
    if (typeName == L"Taskbar.TaskbarFrame") {
        TrackElement(handle, element, ElementKind::Frame);
        return;
    }

    std::wstring name(element.Name());
    if (name == L"NotificationAreaIcons") {
        TrackElement(handle, element, ElementKind::TrayHost);
        return;
    }

    bool innerCandidate = name == L"RootGrid" ||
                          name == L"BackgroundControl" ||
                          name == L"BackgroundFill" ||
                          typeName == L"Taskbar.TaskbarBackground";
    bool repeaterCandidate = name == L"TaskbarFrameRepeater";
    bool iconCandidate = name == L"Icon";
    if (!innerCandidate && !repeaterCandidate && !iconCandidate) {
        return;
    }

    if (iconCandidate) {
        auto parent = wuxm::VisualTreeHelper::GetParent(element)
                          .try_as<wux::FrameworkElement>();
        if (!parent || parent.Name() != L"IconPanel" ||
            !IsInsideTaskbarFrame(element)) {
            return;
        }
        TrackElement(handle, element, ElementKind::Icon);
        return;
    }

    if (!IsInsideTaskbarFrame(element)) {
        return;
    }

    TrackElement(handle, element,
                 repeaterCandidate ? ElementKind::Repeater
                                   : ElementKind::Inner);
}

////////////////////////////////////////////////////////////////////////////////
// XAML diagnostics. Adapted from Windows 11 Taskbar Styler, which is based on
// ExplorerTAP from TranslucentTB. No symbols are involved: the entry point is
// the exported InitializeXamlDiagnosticsEx function of Windows.UI.Xaml.dll.

// See the Styler for the full story: the composition diagnostics corrupt the
// heap when several UI threads add visuals, so they're reported as disabled
// while AdviseVisualTreeChange reads the setting.
thread_local bool g_reportCompositionDiagAsDisabled;

// XamlDiagnostics implements this interface too, xamlom.h doesn't declare it.
// UnregisterInstance closes the runtime object the diagnostics cache for a
// handle. Same declaration as in the Styler.
static constexpr GUID IID_IXamlDiagnosticsTestHooks = {
    0x735941a2,
    0x3ee3,
    0x495a,
    {0x8d, 0xa9, 0x97, 0x26, 0x27, 0x00, 0x30, 0x75}};

struct IXamlDiagnosticsTestHooks : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE
    UnregisterInstance(InstanceHandle handle) = 0;
    virtual HRESULT STDMETHODCALLTYPE
    TryGetDispatcherQueueForObject(InstanceHandle handle,
                                   void** dispatcherQueue) = 0;
};

class VisualTreeWatcher
    : public winrt::implements<VisualTreeWatcher,
                               IVisualTreeServiceCallback2,
                               winrt::non_agile> {
   public:
    VisualTreeWatcher(winrt::com_ptr<IUnknown> site);
    void UnadviseVisualTreeChange();
    std::vector<DWORD> GetCallbackThreadIds();
    winrt::com_ptr<IXamlDiagnosticsTestHooks> TestHooks() {
        return m_testHooks;
    }

   private:
    void RecordCallbackThread();

    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(
        ParentChildRelation relation,
        VisualElement element,
        VisualMutationType mutationType) override;
    HRESULT STDMETHODCALLTYPE
    OnElementStateChanged(InstanceHandle element,
                          VisualElementState elementState,
                          LPCWSTR context) noexcept override;

    winrt::com_ptr<IXamlDiagnostics> m_xamlDiagnostics = nullptr;
    winrt::com_ptr<IXamlDiagnosticsTestHooks> m_testHooks = nullptr;

    // Every thread XAML called the watcher on. Task View, Alt+Tab and Snap
    // run XAML on threads of their own, so there can be more than the taskbar.
    std::mutex m_callbackThreadIdsMutex;
    std::vector<DWORD> m_callbackThreadIds;
};

// Read by the UI threads while the thread that injects or unloads the mod
// replaces it.
[[clang::no_destroy]] winrt::com_ptr<VisualTreeWatcher> g_visualTreeWatcher;
SRWLOCK g_visualTreeWatcherLock = SRWLOCK_INIT;

// Hands back the previous watcher, so that it's unadvised and released outside
// the lock. Both can wait on the UI threads.
winrt::com_ptr<VisualTreeWatcher> ExchangeVisualTreeWatcher(
    winrt::com_ptr<VisualTreeWatcher> watcher) {
    AcquireSRWLockExclusive(&g_visualTreeWatcherLock);
    std::swap(g_visualTreeWatcher, watcher);
    ReleaseSRWLockExclusive(&g_visualTreeWatcherLock);
    return watcher;
}

winrt::com_ptr<VisualTreeWatcher> GetVisualTreeWatcher() {
    AcquireSRWLockShared(&g_visualTreeWatcherLock);
    auto watcher = g_visualTreeWatcher;
    ReleaseSRWLockShared(&g_visualTreeWatcherLock);
    return watcher;
}

// The diagnostics keep a runtime object for every element they report, and so
// hold it, until UnregisterInstance is called for its handle. The Styler hands
// every reference back, this does the same. Without it the references stayed
// behind when the mod was turned off, also those of the Task View and Alt+Tab
// threads, and the next AdviseVisualTreeChange (the mod turned on again, or
// Windhawk reloading its mods) crashed explorer in Windows.UI.Xaml.dll with
// 0xc000027b. Start, the taskbar and the open windows went away with it.
//
// Reports arrive from inside XAML's own tree walks, and a release there would
// re-enter the diagnostics while the tree changes. So the handles are queued
// per thread and released from a one-shot dispatcher timer once the reports
// stop for kDiagReleaseDelayMs. Handles of elements the mod tracks are kept
// until the mod unloads.
constexpr ULONGLONG kDiagReleaseDelayMs = 500;
thread_local std::vector<InstanceHandle> g_diagReleasePending;
thread_local std::vector<InstanceHandle> g_diagReleaseHeld;
thread_local winrt::Windows::System::DispatcherQueueTimer g_diagReleaseTimer{
    nullptr};
thread_local winrt::event_token g_diagReleaseTimerToken{};
thread_local ULONGLONG g_diagReleaseLastQueueTick = 0;

TrackedElement* FindTracked(InstanceHandle handle);

void FlushDiagReleases(IXamlDiagnosticsTestHooks* testHooks, bool final) {
    auto pending = std::exchange(g_diagReleasePending, {});
    // Held handles go through the check again, so an element the mod stopped
    // tracking (it left the tree) is released too.
    pending.insert(pending.end(), g_diagReleaseHeld.begin(),
                   g_diagReleaseHeld.end());
    std::exchange(g_diagReleaseHeld, {});
    std::sort(pending.begin(), pending.end());
    pending.erase(std::unique(pending.begin(), pending.end()), pending.end());
    for (InstanceHandle handle : pending) {
        if (!final && FindTracked(handle)) {
            if (std::find(g_diagReleaseHeld.begin(), g_diagReleaseHeld.end(),
                          handle) == g_diagReleaseHeld.end()) {
                g_diagReleaseHeld.push_back(handle);
            }
            continue;
        }
        if (testHooks) {
            testHooks->UnregisterInstance(handle);
        }
    }
}

void ArmDiagReleaseTimer(ULONGLONG delay);

void OnDiagReleaseTimer() {
    if (g_unloading) {
        return;
    }
    ULONGLONG elapsed = GetTickCount64() - g_diagReleaseLastQueueTick;
    if (elapsed < kDiagReleaseDelayMs) {
        ArmDiagReleaseTimer(kDiagReleaseDelayMs - elapsed);
        return;
    }
    if (auto watcher = GetVisualTreeWatcher()) {
        FlushDiagReleases(watcher->TestHooks().get(), /*final=*/false);
    }
}

void ArmDiagReleaseTimer(ULONGLONG delay) {
    try {
        if (!g_diagReleaseTimer) {
            auto queue =
                winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
            if (!queue) {
                // Releasing from inside a report isn't safe, so without a
                // dispatcher the references are kept until the mod unloads.
                return;
            }
            g_diagReleaseTimer = queue.CreateTimer();
            g_diagReleaseTimer.IsRepeating(false);
            g_diagReleaseTimerToken = g_diagReleaseTimer.Tick(
                [](winrt::Windows::System::DispatcherQueueTimer const&,
                   wf::IInspectable const&) { OnDiagReleaseTimer(); });
        }
        g_diagReleaseTimer.Interval(std::chrono::milliseconds{delay});
        g_diagReleaseTimer.Start();
    } catch (...) {
        Wh_Log(L"Release timer error %08X", winrt::to_hresult());
    }
}

void QueueDiagRelease(InstanceHandle handle) {
    if (!handle) {
        return;
    }
    g_diagReleasePending.push_back(handle);
    g_diagReleaseLastQueueTick = GetTickCount64();
    if (g_diagReleaseTimer && g_diagReleaseTimer.IsRunning()) {
        return;
    }
    ArmDiagReleaseTimer(kDiagReleaseDelayMs);
}

// Runs on each thread the watcher was called on, after the unadvise: stops the
// timer, so it can't call into the unloaded module, and hands back every
// reference that's left, the held ones too.
void WINAPI FinalDiagReleaseForCurrentThread(PVOID testHooks) {
    if (g_diagReleaseTimer) {
        try {
            g_diagReleaseTimer.Stop();
            g_diagReleaseTimer.Tick(g_diagReleaseTimerToken);
        } catch (...) {
        }
        g_diagReleaseTimer = nullptr;
        g_diagReleaseTimerToken = {};
    }
    FlushDiagReleases(static_cast<IXamlDiagnosticsTestHooks*>(testHooks),
                      /*final=*/true);
}

// The threads that call AdviseVisualTreeChange. Wh_ModUninit waits for each
// one and closes its handle, so none is left running in the unloaded module.
std::mutex g_adviseThreadsMutex;
std::vector<HANDLE> g_adviseThreads;

VisualTreeWatcher::VisualTreeWatcher(winrt::com_ptr<IUnknown> site)
    : m_xamlDiagnostics(site.as<IXamlDiagnostics>()) {
    HRESULT hooksResult = m_xamlDiagnostics->QueryInterface(
        IID_IXamlDiagnosticsTestHooks, m_testHooks.put_void());
    if (FAILED(hooksResult)) {
        Wh_Log(L"IXamlDiagnosticsTestHooks unavailable %08X, element "
               L"references are kept",
               hooksResult);
    }
    // Calling AdviseVisualTreeChange from this thread can hang, the Styler
    // calls it from a new thread for that reason. The thread holds a
    // reference from before it starts, so a quick failure can't release the
    // watcher before the reference is taken.
    AddRef();
    HANDLE thread = CreateThread(
        nullptr, 0,
        [](LPVOID lpParam) -> DWORD {
            auto watcher = reinterpret_cast<VisualTreeWatcher*>(lpParam);
            auto service =
                watcher->m_xamlDiagnostics.as<IVisualTreeService3>();
            g_reportCompositionDiagAsDisabled = true;
            HRESULT hr = service->AdviseVisualTreeChange(watcher);
            g_reportCompositionDiagAsDisabled = false;
            watcher->Release();
            if (FAILED(hr)) {
                Wh_Log(L"AdviseVisualTreeChange failed %08X", hr);
            }
            return 0;
        },
        this, 0, nullptr);
    if (thread) {
        std::lock_guard<std::mutex> lock(g_adviseThreadsMutex);
        g_adviseThreads.push_back(thread);
    } else {
        Wh_Log(L"Advise thread creation failed %u", GetLastError());
        Release();
    }
}

// Waits for every advise thread and closes its handle. The wait keeps
// answering messages sent to the calling thread.
void JoinAdviseThreads() {
    std::vector<HANDLE> threads;
    {
        std::lock_guard<std::mutex> lock(g_adviseThreadsMutex);
        threads = std::exchange(g_adviseThreads, {});
    }
    for (HANDLE thread : threads) {
        for (;;) {
            DWORD result = MsgWaitForMultipleObjects(1, &thread, FALSE,
                                                     INFINITE, QS_SENDMESSAGE);
            if (result == WAIT_OBJECT_0 + 1) {
                MSG msg;
                PeekMessage(&msg, nullptr, 0, 0, PM_NOREMOVE);
                continue;
            }
            if (result != WAIT_OBJECT_0) {
                WaitForSingleObject(thread, INFINITE);
            }
            break;
        }
        CloseHandle(thread);
    }
}

void VisualTreeWatcher::UnadviseVisualTreeChange() {
    HRESULT hr = m_xamlDiagnostics.as<IVisualTreeService3>()
                     ->UnadviseVisualTreeChange(this);
    if (FAILED(hr)) {
        Wh_Log(L"UnadviseVisualTreeChange failed %08X", hr);
    }
}

std::vector<DWORD> VisualTreeWatcher::GetCallbackThreadIds() {
    std::lock_guard<std::mutex> lock(m_callbackThreadIdsMutex);
    return m_callbackThreadIds;
}

void VisualTreeWatcher::RecordCallbackThread() {
    DWORD threadId = GetCurrentThreadId();
    std::lock_guard<std::mutex> lock(m_callbackThreadIdsMutex);
    if (std::find(m_callbackThreadIds.begin(), m_callbackThreadIds.end(),
                  threadId) == m_callbackThreadIds.end()) {
        m_callbackThreadIds.push_back(threadId);
    }
}

HRESULT VisualTreeWatcher::OnVisualTreeChange(ParentChildRelation relation,
                                              VisualElement element,
                                              VisualMutationType mutationType)
try {
    RecordCallbackThread();

    if (g_unloading) {
        return S_OK;
    }

    // Every reported element on every thread, see QueueDiagRelease.
    if (mutationType == Add) {
        QueueDiagRelease(element.Handle);
        QueueDiagRelease(relation.Parent);
    } else if (mutationType == Remove) {
        QueueDiagRelease(element.Handle);
    }

    if (mutationType == Add) {
        // Cheap filter on the type and name before any runtime object work.
        std::wstring_view type = element.Type ? element.Type : L"";
        std::wstring_view name = element.Name ? element.Name : L"";
        bool interesting = type == L"Taskbar.TaskbarFrame" ||
                           type == L"Taskbar.TaskbarBackground" ||
                           name == L"RootGrid" ||
                           name == L"BackgroundControl" ||
                           name == L"BackgroundFill" ||
                           name == L"TaskbarFrameRepeater" ||
                           name == L"NotificationAreaIcons" ||
                           (name == L"Icon" && g_settings.iconSize > 0);
        if (!interesting) {
            return S_OK;
        }

        // Task View, Alt+Tab and Snap run XAML on threads of their own and
        // have elements named RootGrid or Icon too. The mod leaves those
        // threads alone, as the Styler skips threads it didn't set up.
        if (!IsTaskbarXamlThread()) {
            return S_OK;
        }

        wf::IInspectable inspectable;
        winrt::check_hresult(m_xamlDiagnostics->GetIInspectableFromHandle(
            element.Handle,
            reinterpret_cast<::IInspectable**>(winrt::put_abi(inspectable))));
        if (auto frameworkElement =
                inspectable.try_as<wux::FrameworkElement>()) {
            OnElementAdded(element.Handle, frameworkElement, element.Type);
        }
    } else if (mutationType == Remove) {
        ForgetHandle(element.Handle);
    }

    return S_OK;
} catch (...) {
    Wh_Log(L"OnVisualTreeChange error %08X", winrt::to_hresult());
    // Returning an error stops further reports, always return success.
    return S_OK;
}

HRESULT VisualTreeWatcher::OnElementStateChanged(InstanceHandle,
                                                 VisualElementState,
                                                 LPCWSTR) noexcept {
    return S_OK;
}

// {6E1B3C52-8F0D-4B7A-9C21-5D3E7A4F9B10}, unique to this mod so it can't
// collide with the Styler's TAP.
static constexpr CLSID CLSID_TaskbarRowsTAP = {
    0x6e1b3c52,
    0x8f0d,
    0x4b7a,
    {0x9c, 0x21, 0x5d, 0x3e, 0x7a, 0x4f, 0x9b, 0x10}};

class TaskbarRowsTAP : public winrt::implements<TaskbarRowsTAP,
                                                IObjectWithSite,
                                                winrt::non_agile> {
   public:
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* pUnkSite) override try {
        // Only one watcher at a time.
        if (auto previous = ExchangeVisualTreeWatcher(nullptr)) {
            previous->UnadviseVisualTreeChange();
        }
        site.copy_from(pUnkSite);
        if (site) {
            // InitializeXamlDiagnosticsEx loaded this dll once more.
            FreeLibrary(GetCurrentModuleHandle());
            ExchangeVisualTreeWatcher(
                winrt::make_self<VisualTreeWatcher>(site));
        }
        return S_OK;
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE GetSite(REFIID riid,
                                      void** ppvSite) noexcept override {
        return site.as(riid, ppvSite);
    }

   private:
    winrt::com_ptr<IUnknown> site;
};

template <class T>
struct SimpleFactory
    : winrt::implements<SimpleFactory<T>, IClassFactory, winrt::non_agile> {
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* pUnkOuter,
                                             REFIID riid,
                                             void** ppvObject) override try {
        if (pUnkOuter) {
            return CLASS_E_NOAGGREGATION;
        }
        *ppvObject = nullptr;
        return winrt::make<T>().as(riid, ppvObject);
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE LockServer(BOOL) noexcept override {
        return S_OK;
    }
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"

__declspec(dllexport) _Use_decl_annotations_ STDAPI
    DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID* ppv) try {
    if (rclsid == CLSID_TaskbarRowsTAP) {
        *ppv = nullptr;
        return winrt::make<SimpleFactory<TaskbarRowsTAP>>().as(riid, ppv);
    }
    return CLASS_E_CLASSNOTAVAILABLE;
} catch (...) {
    return winrt::to_hresult();
}

__declspec(dllexport) _Use_decl_annotations_ STDAPI DllCanUnloadNow() {
    return winrt::get_module_lock() ? S_FALSE : S_OK;
}

#pragma clang diagnostic pop

using PFN_INITIALIZE_XAML_DIAGNOSTICS_EX =
    decltype(&InitializeXamlDiagnosticsEx);

HRESULT InjectTAP() noexcept {
    HMODULE module = GetCurrentModuleHandle();
    if (!module) {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    WCHAR location[MAX_PATH];
    switch (GetModuleFileName(module, location, ARRAYSIZE(location))) {
        case 0:
        case ARRAYSIZE(location):
            return HRESULT_FROM_WIN32(GetLastError());
    }

    HMODULE wux = LoadLibraryEx(L"Windows.UI.Xaml.dll", nullptr,
                                LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!wux) {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    auto ixde = reinterpret_cast<PFN_INITIALIZE_XAML_DIAGNOSTICS_EX>(
        GetProcAddress(wux, "InitializeXamlDiagnosticsEx"));
    if (!ixde) {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    // Each XAML thread has its own connection name, try them in turn. Same
    // approach as the Styler and ExplorerTAP.
    HRESULT hr = E_FAIL;
    for (int i = 0; i < 10000; i++) {
        WCHAR connectionName[256];
        wsprintf(connectionName, L"VisualDiagConnection%d", i + 1);
        hr = ixde(connectionName, GetCurrentProcessId(), L"", location,
                  CLSID_TaskbarRowsTAP, nullptr);
        if (hr != HRESULT_FROM_WIN32(ERROR_NOT_FOUND)) {
            break;
        }
    }
    return hr;
}

void InjectTAPOnce() {
    if (g_tapInjected.exchange(true)) {
        return;
    }
    HRESULT hr = InjectTAP();
    if (FAILED(hr)) {
        Wh_Log(L"InjectTAP failed %08X", hr);
        // Leave the flag set: a failing injection isn't retried in a loop.
    }
}

////////////////////////////////////////////////////////////////////////////////
// Running work on every UI thread that holds tracked elements.

HWND FindAnyWindowOfThread(DWORD threadId) {
    HWND found = nullptr;
    EnumThreadWindows(
        threadId,
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            *reinterpret_cast<HWND*>(lParam) = hWnd;
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&found));
    return found;
}

void RunOnTrackedThreads(RunFromWindowThreadProc_t proc) {
    std::vector<DWORD> threads;
    {
        std::lock_guard<std::mutex> lock(g_threadsMutex);
        threads = g_trackedThreads;
    }
    // The unload pass is the last chance to unregister the XAML callbacks of a
    // thread, so it tries a few times. Other passes try once and move on.
    int attempts = g_unloading ? 3 : 1;
    for (DWORD threadId : threads) {
        bool reached = false;
        for (int attempt = 0; attempt < attempts && !reached; attempt++) {
            if (attempt > 0) {
                Sleep(100);
            }
            HWND hWnd = FindAnyWindowOfThread(threadId);
            reached = hWnd && RunFromWindowThread(hWnd, proc, nullptr);
        }
        if (!reached) {
            // In the unload pass this leaves the callbacks of that thread
            // registered, and XAML objects can only be touched from their own
            // thread, so nothing more can be done from here. While the code
            // is still loaded each callback returns at once because
            // g_unloading is set. If the thread is gone, so are the
            // elements. A thread that stays alive with no window and raises
            // one of these events after the unload is the case left open.
            Wh_Log(L"Can't reach UI thread %u", threadId);
        }
    }
}

void ApplyRowsEverywhere(bool forceRecalc = false) {
    // The grip window calls this. Once unloading has started it must not
    // block on a taskbar thread, because Wh_ModBeforeUninit is waiting for it.
    if (g_unloading) {
        return;
    }
    RunOnTrackedThreads(ApplyAllForCurrentThread);
    RequestTaskbarRecalc(forceRecalc);
}

////////////////////////////////////////////////////////////////////////////////
// Phase 3: the drag grip. An invisible window over the taskbar, cut down by a
// window region to two kinds of area:
// - thin strips inside the edge that faces the desktop, only where that edge
//   has no button, Start, search box or notification area under it. Dragging
//   a strip changes the row count in whole rows.
// - the empty part of the Start column under the Start button, when the
//   taskbar has more than one row. A click there opens Start.
// It never draws anything: alpha 1 on a black background, set once when the
// window is created. The taskbar owns it, so it always stays above the
// taskbar. All coordinates are physical pixels.

// Alpha 1 keeps the window invisible but still lets it take mouse input.
// Alpha 0 would make it click-through.
constexpr BYTE kGripAlpha = 1;
// The grip only shows after the taskbar has kept the same place, fully on
// screen, for this long. The auto-hide slide never shows it for a moment.
constexpr ULONGLONG kGripSettleMs = 300;
// Something else (explorer or another mod) can raise the taskbar above the
// grip. The grip raises itself back at most this often, so the two never
// fight on every tick.
constexpr ULONGLONG kGripRaiseGapMs = 1000;
constexpr UINT kGripTimerMs = 100;
// New hit areas are measured a second time this much later, and up to this
// many times while each measurement differs from the one before.
constexpr ULONGLONG kConfirmDelayMs = 250;
constexpr int kConfirmTries = 8;
// How long a new grip window waits for the first hit areas from the XAML
// thread before it uses a grip across the whole top edge.
constexpr ULONGLONG kGripFirstAreasWaitMs = 5000;

// The grip window. It lives on the taskbar thread, and the fields below that
// say "taskbar thread only" are used only from its window procedure there.
std::atomic<HWND> g_gripWnd{nullptr};
// The taskbar window that owns g_gripWnd.
std::atomic<HWND> g_gripOwnerWnd{nullptr};
bool g_dragging;
int g_dragStartY;
int g_dragStartRows;
bool g_dragTaskbarAtBottom;
bool g_gripHover;
// Taskbar thread only. When the current grip window was made.
ULONGLONG g_gripCreatedTick;
// Taskbar thread only. Set when a grip window is made, so its first layout is
// measured again even when no new one comes.
bool g_recheckForNewWindow;
// Taskbar thread only. The Start area of the window region, in window
// coordinates, empty when there is none. g_startPress is set while the left
// button went down there, g_startWasOpen when Start was open at that moment.
RECT g_startRect;
bool g_startPress;
bool g_startWasOpen;
// Taskbar thread only. Set while the right button went down on the window.
bool g_rightPress;
// Taskbar thread only. While GetTickCount64 is below this, the grip stays hidden
// so a right-click it passed on reaches the taskbar under it.
ULONGLONG g_gripPassUntil;
// The region last applied: hit areas version, window size and DPI.
ULONG g_regionVersion = ~0UL;
// Taskbar thread only. The newest hit areas version that a second measurement
// a moment later gave again. Only such a version becomes a region.
ULONG g_confirmedVersion = ~0UL;
SIZE g_regionSize;
UINT g_regionDpi;

struct TaskbarPlacement {
    HWND hWnd = nullptr;
    RECT rect{};
    RECT monitorRect{};
    bool atBottom = true;
    UINT dpi = 96;
};

bool GetTaskbarPlacement(TaskbarPlacement* placement) {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd || !IsWindowVisible(hTaskbarWnd) ||
        !IsTaskbarHorizontal(hTaskbarWnd)) {
        return false;
    }
    RECT rect{};
    GetWindowRect(hTaskbarWnd, &rect);
    MONITORINFO monitorInfo{sizeof(monitorInfo)};
    HMONITOR monitor = MonitorFromWindow(hTaskbarWnd, MONITOR_DEFAULTTONEAREST);
    if (!GetMonitorInfo(monitor, &monitorInfo)) {
        return false;
    }
    placement->hWnd = hTaskbarWnd;
    placement->rect = rect;
    placement->monitorRect = monitorInfo.rcMonitor;
    placement->atBottom =
        rect.bottom >= monitorInfo.rcMonitor.bottom - 1 ||
        rect.top > (monitorInfo.rcMonitor.top + monitorInfo.rcMonitor.bottom) / 2;
    placement->dpi = GetDpiForWindow(hTaskbarWnd);
    if (!placement->dpi) {
        placement->dpi = 96;
    }
    return true;
}

bool IsFullscreenWindowOnTaskbarMonitor(HWND hTaskbarWnd) {
    HWND foreground = GetForegroundWindow();
    // With auto-hide the work area is the whole screen, so a maximized window
    // covers the monitor too. That isn't a full screen app.
    if (!foreground || foreground == hTaskbarWnd || IsZoomed(foreground)) {
        return false;
    }
    WCHAR className[32]{};
    if (GetClassName(foreground, className, ARRAYSIZE(className)) &&
        (_wcsicmp(className, L"Progman") == 0 ||
         _wcsicmp(className, L"WorkerW") == 0 ||
         // Start, Search and other shell flyouts. They cover the monitor
         // while the taskbar stays on screen.
         _wcsicmp(className, L"Windows.UI.Core.CoreWindow") == 0)) {
        return false;
    }
    // The taskbar's own XAML host window and its thumbnail popups cover the
    // monitor when the taskbar has focus (after Win+D, say). They live in the
    // taskbar process. A File Explorer window lives there too, so the class
    // is checked as well and a full screen folder window still hides the grip.
    DWORD foregroundPid = 0;
    DWORD taskbarPid = 0;
    GetWindowThreadProcessId(foreground, &foregroundPid);
    GetWindowThreadProcessId(hTaskbarWnd, &taskbarPid);
    if (foregroundPid && foregroundPid == taskbarPid &&
        (_wcsicmp(className, L"XamlExplorerHostIslandWindow") == 0 ||
         _wcsicmp(className, L"Xaml_WindowedPopupClass") == 0)) {
        return false;
    }
    MONITORINFO monitorInfo{sizeof(monitorInfo)};
    if (!GetMonitorInfo(MonitorFromWindow(hTaskbarWnd, MONITOR_DEFAULTTONEAREST),
                        &monitorInfo)) {
        return false;
    }
    RECT rect{};
    if (!GetWindowRect(foreground, &rect)) {
        return false;
    }
    return rect.left <= monitorInfo.rcMonitor.left &&
           rect.top <= monitorInfo.rcMonitor.top &&
           rect.right >= monitorInfo.rcMonitor.right &&
           rect.bottom >= monitorInfo.rcMonitor.bottom;
}

bool IsTaskbarAutoHide(HWND hTaskbarWnd) {
    APPBARDATA abd{sizeof(abd)};
    abd.hWnd = hTaskbarWnd;
    return (SHAppBarMessage(ABM_GETSTATE, &abd) & ABS_AUTOHIDE) != 0;
}

// Only the grip window procedure calls this. The state is logged when it changes, so the
// timer doesn't flood the log.
void SetGripState(HWND hGripWnd, bool shown, PCWSTR reason) {
    static int lastShown = -1;
    static PCWSTR lastReason = nullptr;
    if (lastShown != static_cast<int>(shown) || lastReason != reason) {
        lastShown = shown;
        lastReason = reason;
        Wh_Log(L"Grip %s: %s", shown ? L"shown" : L"hidden", reason);
    }
    if (!shown && IsWindowVisible(hGripWnd)) {
        ShowWindow(hGripWnd, SW_HIDE);
    }
}

// True when the grip is above the taskbar in the z-order.
bool IsGripAboveTaskbar(HWND hGripWnd, HWND hTaskbarWnd) {
    for (HWND hWnd = GetWindow(hGripWnd, GW_HWNDNEXT); hWnd;
         hWnd = GetWindow(hWnd, GW_HWNDNEXT)) {
        if (hWnd == hTaskbarWnd) {
            return true;
        }
    }
    return false;
}

// Builds the window region from the hit areas the XAML thread published, when
// they, the taskbar size or the DPI changed. Returns false when the region is
// empty.
bool ApplyGripRegion(HWND hGripWnd, TaskbarPlacement const& placement) {
    static bool regionEmpty = true;
    RECT const& r = placement.rect;
    SIZE size{r.right - r.left, r.bottom - r.top};
    ULONG version = g_hitAreasVersion;
    if (version == g_regionVersion && size.cx == g_regionSize.cx &&
        size.cy == g_regionSize.cy && placement.dpi == g_regionDpi) {
        return !regionEmpty;
    }
    // A layout pass can report buttons half way to their place, and it can
    // run while buttons move and leave hit areas that the next measurement
    // doesn't give again (seen after a click opened or closed a window: a
    // grip over the clock for 1.5 s). So new hit areas only count once the
    // timer measured them a second time and got the same. That goes for the
    // first region of a window too: until it's built the window stays
    // hidden, so it never covers Start or a button with a half built layout.
    bool first = g_regionVersion == ~0UL;
    ULONGLONG now = GetTickCount64();
    if (version != g_regionVersion && version != g_confirmedVersion) {
        return first ? false : !regionEmpty;
    }
    HitAreas areas;
    {
        std::lock_guard<std::mutex> lock(g_hitAreasMutex);
        areas = g_hitAreas;
    }
    // Before the XAML thread has published anything the window waits, up to
    // kGripFirstAreasWaitMs after it was made. Only then does it fall back to
    // a grip across the whole edge, for layouts the mod can't read.
    if (first && !areas.valid &&
        now - g_gripCreatedTick < kGripFirstAreasWaitMs) {
        return false;
    }

    double scale = placement.dpi / 96.0;
    auto px = [scale](double value) {
        return static_cast<int>(std::lround(value * scale));
    };
    HRGN region = CreateRectRgn(0, 0, 0, 0);
    if (!region) {
        return !regionEmpty;
    }
    bool empty = true;
    auto add = [&](int left, int top, int right, int bottom) {
        left = std::max(left, 0);
        top = std::max(top, 0);
        right = std::min(right, static_cast<int>(size.cx));
        bottom = std::min(bottom, static_cast<int>(size.cy));
        if (right <= left || bottom <= top) {
            return;
        }
        if (HRGN part = CreateRectRgn(left, top, right, bottom)) {
            CombineRgn(region, region, part, RGN_OR);
            DeleteObject(part);
            empty = false;
        }
    };

    std::wstring summary;
    if (g_settings.edgeResizeEnabled) {
        int grip = MulDiv(g_settings.edgeResizeGripPixels, placement.dpi, 96);
        int top = placement.atBottom ? 0 : size.cy - grip;
        // The edge that faces the desktop is next to the first row on a
        // bottom taskbar and next to the last row on a top taskbar.
        if (!areas.valid) {
            add(0, top, size.cx, top + grip);
            summary = L"grip full width";
        } else {
            int total = 0;
            for (auto const& gap :
                 placement.atBottom ? areas.gaps : areas.lastGaps) {
                int left = px(areas.frameX + gap.first);
                int right = px(areas.frameX + gap.second);
                add(left, top, right, top + grip);
                total += std::max(0, right - left);
                summary += L" " + std::to_wstring(left) + L"-" +
                           std::to_wstring(right);
            }
            // No free space left on the edge: keep a 2 px line so the
            // taskbar can still be resized.
            if (total < MulDiv(16, placement.dpi, 96)) {
                int thin = std::max(1, MulDiv(2, placement.dpi, 96));
                if (placement.atBottom) {
                    add(0, 0, size.cx, thin);
                } else {
                    add(0, size.cy - thin, size.cx, size.cy);
                }
                summary += L" plus a full width 2 px line";
            }
            summary = L"grip over gaps" + summary;
        }
    }

    SetRectEmpty(&g_startRect);
    if (areas.valid && areas.startZone) {
        RECT start{px(areas.frameX + areas.startLeft),
                   px(areas.frameY + areas.startTop),
                   px(areas.frameX + areas.startRight),
                   px(areas.frameY + areas.startBottom)};
        add(start.left, start.top, start.right, start.bottom);
        RECT bounds{0, 0, size.cx, size.cy};
        IntersectRect(&g_startRect, &start, &bounds);
        summary += L", Start area " + std::to_wstring(g_startRect.left) + L"," +
                   std::to_wstring(g_startRect.top) + L"," +
                   std::to_wstring(g_startRect.right) + L"," +
                   std::to_wstring(g_startRect.bottom);
    }

    // The system owns the region after this call.
    SetWindowRgn(hGripWnd, region, TRUE);
    g_regionVersion = version;
    g_regionSize = size;
    g_regionDpi = placement.dpi;
    regionEmpty = empty;
    Wh_Log(L"Grip region for %dx%d: %s", size.cx, size.cy,
           empty ? L"empty" : summary.c_str());
    return !empty;
}

// True when Start (or Search, which hosts Start on some builds) is the
// foreground window.
bool IsStartForeground() {
    HWND foreground = GetForegroundWindow();
    DWORD processId = 0;
    if (!foreground || !GetWindowThreadProcessId(foreground, &processId)) {
        return false;
    }
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return false;
    }
    WCHAR path[MAX_PATH];
    DWORD length = ARRAYSIZE(path);
    bool result = false;
    if (QueryFullProcessImageName(process, 0, path, &length)) {
        PCWSTR name = wcsrchr(path, L'\\');
        name = name ? name + 1 : path;
        result = _wcsicmp(name, L"StartMenuExperienceHost.exe") == 0 ||
                 _wcsicmp(name, L"SearchHost.exe") == 0;
    }
    CloseHandle(process);
    return result;
}

void UpdateGripWindowPosition(HWND hGripWnd) {
    if (g_unloading ||
        (!g_settings.edgeResizeEnabled && !g_settings.multirowLayout)) {
        SetGripState(hGripWnd, false, L"disabled");
        return;
    }
    TaskbarPlacement placement;
    if (!GetTaskbarPlacement(&placement)) {
        SetGripState(hGripWnd, false, L"no visible horizontal taskbar");
        return;
    }
    // A full screen window must stay that way for kGripSettleMs before the
    // grip hides, so a short focus change doesn't hide and show it.
    static ULONGLONG fullscreenSince = 0;
    if (IsFullscreenWindowOnTaskbarMonitor(placement.hWnd)) {
        ULONGLONG now = GetTickCount64();
        if (!fullscreenSince) {
            fullscreenSince = now;
        }
        if (now - fullscreenSince >= kGripSettleMs) {
            SetGripState(hGripWnd, false, L"full screen window");
        }
        return;
    }
    fullscreenSince = 0;

    // An auto-hidden taskbar leaves a 2 px strip on screen that explorer uses
    // to bring it back. The grip mustn't cover that strip, so it only shows
    // while the whole taskbar is on screen. A slide out hides it once.
    RECT& r = placement.rect;
    static RECT settleRect{};
    static ULONGLONG settleSince = 0;
    RECT visible{};
    if (!IntersectRect(&visible, &r, &placement.monitorRect) ||
        visible.bottom - visible.top < r.bottom - r.top - 1) {
        SetRectEmpty(&settleRect);
        SetGripState(hGripWnd, false,
                     IsTaskbarAutoHide(placement.hWnd)
                         ? L"auto-hide, taskbar not fully shown"
                         : L"taskbar not fully on screen");
        return;
    }

    // The taskbar is fully on screen. It must keep the same place for
    // kGripSettleMs before the grip shows or moves, so the end of a slide or
    // a height change never shows, hides or moves it on every frame. A grip
    // that's already shown stays put meanwhile.
    ULONGLONG now = GetTickCount64();
    if (!EqualRect(&settleRect, &r)) {
        settleRect = r;
        settleSince = now;
    }
    if (now - settleSince < kGripSettleMs) {
        return;
    }

    // The window covers the whole taskbar and its region leaves only the grip
    // strips and the Start area. SetWindowPos only runs when something
    // changed: the place, the visibility, or the z-order against the taskbar.
    // Raising is rate limited.
    if (!ApplyGripRegion(hGripWnd, placement)) {
        SetGripState(hGripWnd, false, L"nothing to cover");
        return;
    }
    RECT wanted = r;
    RECT current{};
    GetWindowRect(hGripWnd, &current);
    bool samePlace = EqualRect(&current, &wanted) != FALSE;
    bool shown = IsWindowVisible(hGripWnd) != FALSE;
    bool above = IsGripAboveTaskbar(hGripWnd, placement.hWnd);
    static ULONGLONG lastRaise = 0;
    bool raise = !shown || (!above && now - lastRaise >= kGripRaiseGapMs);
    if (!samePlace || raise) {
        UINT flags = SWP_NOACTIVATE;
        if (samePlace) {
            flags |= SWP_NOMOVE | SWP_NOSIZE;
        }
        if (!shown) {
            flags |= SWP_SHOWWINDOW;
        }
        if (raise) {
            lastRaise = now;
        } else {
            flags |= SWP_NOZORDER;
        }
        SetWindowPos(hGripWnd, HWND_TOPMOST, wanted.left, wanted.top,
                     wanted.right - wanted.left, wanted.bottom - wanted.top,
                     flags);
        Wh_Log(L"Grip placed at %d,%d,%d,%d (moved %d, was hidden %d, "
               L"raised %d)",
               wanted.left, wanted.top, wanted.right, wanted.bottom,
               !samePlace, !shown, raise && shown);
    }
    SetGripState(hGripWnd, true, L"taskbar on screen");
}

void FinishDrag(HWND hWnd, PCWSTR reason) {
    if (!g_dragging) {
        return;
    }
    g_dragging = false;
    if (GetCapture() == hWnd) {
        ReleaseCapture();
    }
    int rows = g_effectiveRows.load();
    Wh_Log(L"Drag end (%s), rows %d, was %d", reason, rows, g_dragStartRows);
    Wh_SetIntValue(L"EdgeResizeRows", rows);
    // Once more without the throttle, so the last row change during the drag
    // always reaches the XAML height and explorer.
    ApplyRowsEverywhere(/*forceRecalc=*/true);
    UpdateGripWindowPosition(hWnd);
}

LRESULT CALLBACK GripWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            SetTimer(hWnd, 1, kGripTimerMs, nullptr);
            return 0;

        case WM_TIMER: {
            ULONGLONG now = GetTickCount64();
            // New hit areas are measured again kConfirmDelayMs later. When
            // that gives the same, they're confirmed and the grip may use
            // them. When not, the new result waits for its own check, up to
            // kConfirmTries times. A new layout, or a new grip window, is
            // also measured again 1.5 and 5 seconds later.
            static ULONG seenVersion = ~0UL;
            static ULONGLONG confirmAt = 0;
            static int confirmTries = 0;
            static ULONGLONG recheckAt[2]{};
            if (g_hitAreasVersion != seenVersion || g_recheckForNewWindow) {
                g_recheckForNewWindow = false;
                seenVersion = g_hitAreasVersion;
                confirmAt = now + kConfirmDelayMs;
                confirmTries = 0;
                recheckAt[0] = now + 1500;
                recheckAt[1] = now + 5000;
            }
            if (confirmAt && now >= confirmAt && !g_dragging && !g_unloading) {
                RunOnTrackedThreads(RepublishForCurrentThread);
                ULONG measured = g_hitAreasVersion;
                if (measured == seenVersion || ++confirmTries >= kConfirmTries) {
                    g_confirmedVersion = measured;
                    seenVersion = measured;
                    confirmAt = 0;
                } else {
                    seenVersion = measured;
                    confirmAt = now + kConfirmDelayMs;
                }
            }
            for (auto& at : recheckAt) {
                if (at && now >= at && !g_dragging && !g_unloading) {
                    at = 0;
                    RunOnTrackedThreads(RepublishForCurrentThread);
                    if (g_hitAreasVersion != seenVersion) {
                        seenVersion = g_hitAreasVersion;
                        confirmAt = now + kConfirmDelayMs;
                        confirmTries = 0;
                    }
                }
            }
            if (!g_dragging && now >= g_gripPassUntil) {
                UpdateGripWindowPosition(hWnd);
            }
            return 0;
        }

        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_SETCURSOR: {
            POINT pt{};
            GetCursorPos(&pt);
            ScreenToClient(hWnd, &pt);
            bool start = PtInRect(&g_startRect, pt) && !g_dragging;
            SetCursor(LoadCursor(nullptr, start ? IDC_ARROW : IDC_SIZENS));
            return TRUE;
        }

        case WM_LBUTTONDOWN: {
            POINT client{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (PtInRect(&g_startRect, client)) {
                // Start opens on the button release, as it does on the Start
                // button. A click while Start is open only closes it, and the
                // click itself already did that.
                g_startPress = true;
                g_startWasOpen = IsStartForeground();
                SetCapture(hWnd);
                return 0;
            }
            POINT pt{};
            GetCursorPos(&pt);
            TaskbarPlacement placement;
            if (!GetTaskbarPlacement(&placement)) {
                Wh_Log(L"Mouse down at %d,%d ignored, no taskbar", pt.x, pt.y);
                return 0;
            }
            g_dragging = true;
            g_dragStartY = pt.y;
            g_dragStartRows = g_effectiveRows;
            g_dragTaskbarAtBottom = placement.atBottom;
            SetCapture(hWnd);
            Wh_Log(L"Drag start at %d,%d, rows %d, taskbar %d..%d, dpi %u",
                   pt.x, pt.y, g_dragStartRows, placement.rect.top,
                   placement.rect.bottom, placement.dpi);
            return 0;
        }

        case WM_MOUSEMOVE: {
            if (g_startPress) {
                return 0;
            }
            if (!g_dragging) {
                // Proves the grip gets mouse input. Logged once per hover.
                if (!g_gripHover) {
                    g_gripHover = true;
                    TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hWnd, 0};
                    TrackMouseEvent(&tme);
                    Wh_Log(L"Mouse entered the grip at %d,%d",
                           GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
                }
                return 0;
            }
            TaskbarPlacement placement;
            if (!GetTaskbarPlacement(&placement)) {
                return 0;
            }
            POINT pt{};
            GetCursorPos(&pt);
            // Cursor and taskbar positions are both physical pixels, so the
            // row height is scaled by the taskbar DPI as well.
            int delta = g_dragTaskbarAtBottom ? g_dragStartY - pt.y
                                              : pt.y - g_dragStartY;
            int rowPixels = MulDiv(g_settings.rowHeight, placement.dpi, 96);
            if (rowPixels <= 0) {
                return 0;
            }
            int steps = static_cast<int>(
                std::lround(static_cast<double>(delta) / rowPixels));
            int rows = ClampInt(g_dragStartRows + steps, g_settings.minRows,
                                g_settings.maxRows);
            Wh_Log(L"Drag move y %d, delta %d px, row %d px, rows %d", pt.y,
                   delta, rowPixels, rows);
            if (rows != g_effectiveRows) {
                g_effectiveRows = rows;
                Wh_Log(L"Rows changed to %d, height %d", rows,
                       static_cast<int>(TargetFrameHeight()));
                ApplyRowsEverywhere();
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            g_gripHover = false;
            return 0;

        case WM_RBUTTONDOWN:
            if (!g_dragging && !g_startPress) {
                g_rightPress = true;
                SetCapture(hWnd);
            }
            return 0;

        case WM_RBUTTONUP: {
            if (!g_rightPress) {
                return 0;
            }
            g_rightPress = false;
            if (GetCapture() == hWnd) {
                ReleaseCapture();
            }
            POINT client{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            RECT clientRect{};
            GetClientRect(hWnd, &clientRect);
            if (!PtInRect(&clientRect, client)) {
                return 0;
            }
            if (PtInRect(&g_startRect, client)) {
                // The Start column acts as the Start button, so a right-click
                // there opens Start's own menu, as on the Start button.
                Wh_Log(L"Right-click under Start at %d,%d, opening the Win+X "
                       L"menu",
                       client.x, client.y);
                INPUT inputs[4]{};
                for (auto& input : inputs) {
                    input.type = INPUT_KEYBOARD;
                }
                inputs[0].ki.wVk = VK_LWIN;
                inputs[1].ki.wVk = 'X';
                inputs[2].ki.wVk = 'X';
                inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;
                inputs[3].ki.wVk = VK_LWIN;
                inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;
                SendInput(ARRAYSIZE(inputs), inputs, sizeof(INPUT));
                return 0;
            }
            // A grip strip covers empty taskbar, where a right-click gives the
            // taskbar menu. The grip steps aside and the click is sent again,
            // so the taskbar gets it at the same spot.
            Wh_Log(L"Right-click on the grip at %d,%d, passed to the taskbar",
                   client.x, client.y);
            g_gripPassUntil = GetTickCount64() + 700;
            SetGripState(hWnd, false, L"passing a right-click on");
            INPUT inputs[2]{};
            inputs[0].type = INPUT_MOUSE;
            inputs[0].mi.dwFlags = MOUSEEVENTF_RIGHTDOWN;
            inputs[1].type = INPUT_MOUSE;
            inputs[1].mi.dwFlags = MOUSEEVENTF_RIGHTUP;
            SendInput(ARRAYSIZE(inputs), inputs, sizeof(INPUT));
            return 0;
        }

        case WM_LBUTTONUP:
            if (g_startPress) {
                g_startPress = false;
                if (GetCapture() == hWnd) {
                    ReleaseCapture();
                }
                POINT client{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                bool inside = PtInRect(&g_startRect, client) != FALSE;
                Wh_Log(L"Click under Start at %d,%d, inside %d, Start was "
                       L"open %d",
                       client.x, client.y, inside, g_startWasOpen);
                if (inside && !g_startWasOpen) {
                    // SC_TASKLIST sent to the taskbar opens Start.
                    if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) {
                        PostMessage(hTaskbarWnd, WM_SYSCOMMAND, SC_TASKLIST,
                                    0);
                    }
                }
                return 0;
            }
            Wh_Log(L"Mouse up");
            FinishDrag(hWnd, L"button up");
            return 0;

        case WM_CAPTURECHANGED:
            if (g_startPress && reinterpret_cast<HWND>(lParam) != hWnd) {
                g_startPress = false;
            }
            if (g_rightPress && reinterpret_cast<HWND>(lParam) != hWnd) {
                g_rightPress = false;
            }
            if (g_dragging && reinterpret_cast<HWND>(lParam) != hWnd) {
                FinishDrag(hWnd, L"capture lost");
            }
            return 0;

        case WM_CLOSE:
            DestroyWindow(hWnd);
            return 0;

        case WM_DESTROY: {
            KillTimer(hWnd, 1);
            g_dragging = false;
            g_startPress = false;
            g_rightPress = false;
            HWND expected = hWnd;
            if (g_gripWnd.compare_exchange_strong(expected, nullptr)) {
                g_gripOwnerWnd = nullptr;
            }
            Wh_Log(L"Grip window destroyed");
            return 0;
        }
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

// The grip window class. Registered once, unregistered in Wh_ModUninit.
constexpr WCHAR kGripClassName[] = L"WindhawkTaskbarRowsGrip";
std::mutex g_gripClassMutex;
bool g_gripClassRegistered = false;

bool RegisterGripClass() {
    std::lock_guard<std::mutex> lock(g_gripClassMutex);
    if (g_gripClassRegistered) {
        return true;
    }
    WNDCLASS wc{};
    wc.lpfnWndProc = GripWndProc;
    wc.hInstance = GetCurrentModuleHandle();
    wc.hCursor = LoadCursor(nullptr, IDC_SIZENS);
    // A stock brush, never deleted. At alpha 1 it leaves no visible mark.
    wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    wc.lpszClassName = kGripClassName;
    if (!RegisterClass(&wc)) {
        Wh_Log(L"Grip class registration failed %u", GetLastError());
        return false;
    }
    g_gripClassRegistered = true;
    return true;
}

void UnregisterGripClass() {
    std::lock_guard<std::mutex> lock(g_gripClassMutex);
    if (!g_gripClassRegistered) {
        return;
    }
    if (!UnregisterClass(kGripClassName, GetCurrentModuleHandle())) {
        Wh_Log(L"Grip class unregistration failed %u", GetLastError());
    }
    g_gripClassRegistered = false;
}

// The grip window also holds the Start area, so it runs when either feature
// is on.
bool NeedGripWindow() {
    return g_settings.edgeResizeEnabled || g_settings.multirowLayout;
}

// Runs on the thread of the taskbar window given as the parameter. The
// taskbar owns the grip window. An owned window always stays above its owner,
// so the taskbar can't cover it. On build 29712 the taskbar goes above every
// other topmost window once Start has been opened. Made on the owner's own
// thread, the grip shares its message queue and doesn't tie two threads'
// input together. The window goes away with its owner when explorer makes a
// new taskbar window, and the CreateWindowExW hook then makes a new grip.
void WINAPI CreateGripForCurrentThread(PVOID param) {
    HWND hTaskbarWnd = static_cast<HWND>(param);
    if (g_unloading || !NeedGripWindow() || !IsWindow(hTaskbarWnd)) {
        return;
    }
    if (HWND existing = g_gripWnd) {
        if (IsWindow(existing) && g_gripOwnerWnd == hTaskbarWnd) {
            return;
        }
        // A grip left from an older taskbar window. It's closed on its own
        // thread.
        if (IsWindow(existing)) {
            if (GetWindowThreadProcessId(existing, nullptr) ==
                GetCurrentThreadId()) {
                DestroyWindow(existing);
            } else {
                PostMessage(existing, WM_CLOSE, 0, 0);
            }
        }
    }
    if (!RegisterGripClass()) {
        return;
    }

    // Same coordinate space as the taskbar window and GetCursorPos. The
    // window keeps this awareness, and Windows switches to it whenever the
    // window procedure runs.
    DPI_AWARENESS_CONTEXT previousContext = SetThreadDpiAwarenessContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HWND hWnd = CreateWindowEx(
        WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_LAYERED,
        kGripClassName, L"", WS_POPUP, 0, 0, 1, 1, hTaskbarWnd, nullptr,
        GetCurrentModuleHandle(), nullptr);
    if (!hWnd) {
        if (previousContext) {
            SetThreadDpiAwarenessContext(previousContext);
        }
        Wh_Log(L"Grip window creation failed %u", GetLastError());
        return;
    }

    // Set once here and never changed afterwards.
    SetLayeredWindowAttributes(hWnd, 0, kGripAlpha, LWA_ALPHA);
    Wh_Log(L"Grip window created on the taskbar thread %u",
           GetCurrentThreadId());
    g_regionVersion = ~0UL;
    g_gripCreatedTick = GetTickCount64();
    g_recheckForNewWindow = true;
    g_gripOwnerWnd = hTaskbarWnd;
    g_gripWnd = hWnd;
    UpdateGripWindowPosition(hWnd);
    if (previousContext) {
        SetThreadDpiAwarenessContext(previousContext);
    }
}

// Runs on the thread of the grip window.
void WINAPI DestroyGripForCurrentThread(PVOID) {
    HWND hWnd = g_gripWnd;
    if (hWnd && IsWindow(hWnd) &&
        GetWindowThreadProcessId(hWnd, nullptr) == GetCurrentThreadId()) {
        DestroyWindow(hWnd);
    }
}

// Makes the grip on the taskbar thread. A process without a taskbar window
// gets none here. If the taskbar comes later (the mod can load before it at
// sign in), the CreateWindowExW hook makes the grip then.
void StartGrip() {
    if (g_unloading || !NeedGripWindow()) {
        return;
    }
    if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) {
        RunFromWindowThread(hTaskbarWnd, CreateGripForCurrentThread,
                            hTaskbarWnd);
    }
}

// Destroys the grip on its own thread and returns after it's gone. Its timer
// goes with it, so no code of the mod runs on that thread afterwards.
void StopGrip() {
    HWND hWnd = g_gripWnd;
    if (!hWnd) {
        return;
    }
    if (!IsWindow(hWnd) ||
        !RunFromWindowThread(hWnd, DestroyGripForCurrentThread, nullptr)) {
        Wh_Log(L"Grip window already gone");
    }
    g_gripWnd = nullptr;
    g_gripOwnerWnd = nullptr;
}

// Runs on the thread of the window given as the parameter.
void WINAPI DestroyWindowForCurrentThread(PVOID param) {
    DestroyWindow(static_cast<HWND>(param));
}

// The last check at unload: any grip window of this process that is still
// there (one made by the CreateWindowExW hook while the mod was being turned
// off, say) is destroyed on its own thread before the class goes away.
// The windows are listed first and each one is tried once, so a window that
// can't be destroyed is logged and skipped instead of being found again.
void DestroyLeftoverGripWindows() {
    std::vector<HWND> leftovers;
    HWND hWnd = nullptr;
    while ((hWnd = FindWindowEx(nullptr, hWnd, kGripClassName, nullptr))) {
        DWORD processId = 0;
        GetWindowThreadProcessId(hWnd, &processId);
        if (processId == GetCurrentProcessId()) {
            leftovers.push_back(hWnd);
        }
    }
    for (HWND leftover : leftovers) {
        Wh_Log(L"Destroying a leftover grip window");
        if (!RunFromWindowThread(leftover, DestroyWindowForCurrentThread,
                                 leftover) ||
            IsWindow(leftover)) {
            Wh_Log(L"A leftover grip window could not be destroyed");
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// Function hooks. All of them are exported Windows functions found with
// GetProcAddress, none needs a symbol.

using RegOpenKeyExW_t = decltype(&RegOpenKeyExW);
RegOpenKeyExW_t RegOpenKeyExW_Original;
LSTATUS WINAPI RegOpenKeyExW_Hook(HKEY hKey,
                                  LPCWSTR lpSubKey,
                                  DWORD ulOptions,
                                  REGSAM samDesired,
                                  PHKEY phkResult) {
    LSTATUS result = RegOpenKeyExW_Original(hKey, lpSubKey, ulOptions,
                                            samDesired, phkResult);
    if (result == ERROR_SUCCESS || !g_reportCompositionDiagAsDisabled ||
        hKey != HKEY_LOCAL_MACHINE || !lpSubKey ||
        _wcsicmp(lpSubKey, L"Software\\Microsoft\\XAML\\Debug") != 0) {
        return result;
    }
    // Read only: hand out a key that exists so the value query below is made.
    return RegOpenKeyExW_Original(HKEY_LOCAL_MACHINE, L"Software\\Microsoft",
                                  ulOptions, samDesired, phkResult);
}

using RegQueryValueExW_t = decltype(&RegQueryValueExW);
RegQueryValueExW_t RegQueryValueExW_Original;
LSTATUS WINAPI RegQueryValueExW_Hook(HKEY hKey,
                                     LPCWSTR lpValueName,
                                     LPDWORD lpReserved,
                                     LPDWORD lpType,
                                     LPBYTE lpData,
                                     LPDWORD lpcbData) {
    if (!g_reportCompositionDiagAsDisabled || !lpValueName ||
        _wcsicmp(lpValueName, L"DisableCompositionDiag") != 0) {
        return RegQueryValueExW_Original(hKey, lpValueName, lpReserved, lpType,
                                         lpData, lpcbData);
    }
    if (lpType) {
        *lpType = REG_DWORD;
    }
    if (lpData && (!lpcbData || *lpcbData < sizeof(DWORD))) {
        if (lpcbData) {
            *lpcbData = sizeof(DWORD);
        }
        return ERROR_MORE_DATA;
    }
    if (lpData) {
        *reinterpret_cast<DWORD*>(lpData) = 1;
    }
    if (lpcbData) {
        *lpcbData = sizeof(DWORD);
    }
    return ERROR_SUCCESS;
}

// Secondary taskbars are placed with ABM_QUERYPOS. The Taskbar height and icon
// size mod adjusts the same call.
using SHAppBarMessage_t = decltype(&SHAppBarMessage);
SHAppBarMessage_t SHAppBarMessage_Original;
UINT_PTR WINAPI SHAppBarMessage_Hook(DWORD dwMessage, PAPPBARDATA pData) {
    UINT_PTR ret = SHAppBarMessage_Original(dwMessage, pData);
    if (dwMessage != ABM_QUERYPOS || !ret || !pData || !IsResizeActive()) {
        return ret;
    }
    WCHAR className[32];
    if (!GetClassName(pData->hWnd, className, ARRAYSIZE(className)) ||
        _wcsicmp(className, L"Shell_SecondaryTrayWnd") != 0) {
        return ret;
    }
    UINT dpi = GetDpiForWindow(pData->hWnd);
    if (!dpi) {
        return ret;
    }
    int height = MulDiv(static_cast<int>(TargetFrameHeight()), dpi, 96);
    if (pData->uEdge == ABE_BOTTOM) {
        pData->rc.top = pData->rc.bottom - height;
    } else if (pData->uEdge == ABE_TOP) {
        pData->rc.bottom = pData->rc.top + height;
    }
    return ret;
}

// After an explorer restart the taskbar is created after the mod loads. The
// XAML island of the taskbar is the DesktopWindowContentBridge child of
// Shell_TrayWnd. Same trigger the Styler uses. A new Shell_TrayWnd also gets
// its grip window here, on its own thread.
using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle,
                                 LPCWSTR lpClassName,
                                 LPCWSTR lpWindowName,
                                 DWORD dwStyle,
                                 int X,
                                 int Y,
                                 int nWidth,
                                 int nHeight,
                                 HWND hWndParent,
                                 HMENU hMenu,
                                 HINSTANCE hInstance,
                                 PVOID lpParam) {
    HWND hWnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                         dwStyle, X, Y, nWidth, nHeight,
                                         hWndParent, hMenu, hInstance, lpParam);
    if (!hWnd || g_unloading) {
        return hWnd;
    }
    WCHAR className[64];
    if (!hWndParent) {
        if (GetClassName(hWnd, className, ARRAYSIZE(className)) &&
            _wcsicmp(className, L"Shell_TrayWnd") == 0) {
            Wh_Log(L"Taskbar window created, making the grip");
            CreateGripForCurrentThread(hWnd);
        }
        return hWnd;
    }
    if (g_tapInjected) {
        return hWnd;
    }
    if (GetClassName(hWnd, className, ARRAYSIZE(className)) &&
        _wcsicmp(className,
                 L"Windows.UI.Composition.DesktopWindowContentBridge") == 0 &&
        GetClassName(hWndParent, className, ARRAYSIZE(className)) &&
        _wcsicmp(className, L"Shell_TrayWnd") == 0) {
        Wh_Log(L"Taskbar XAML island created, connecting");
        InjectTAPOnce();
    }
    return hWnd;
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk entry points

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    // Each hook is optional. If one can't be set, the part that needs it stays
    // off and the mod still loads.

    if (!WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                        &CreateWindowExW_Original)) {
        Wh_Log(L"CreateWindowExW hook failed");
    }

    HMODULE kernelBase = GetModuleHandle(L"kernelbase.dll");
    if (kernelBase) {
        auto pRegOpenKeyExW =
            (RegOpenKeyExW_t)GetProcAddress(kernelBase, "RegOpenKeyExW");
        auto pRegQueryValueExW =
            (RegQueryValueExW_t)GetProcAddress(kernelBase, "RegQueryValueExW");
        if (pRegOpenKeyExW && pRegQueryValueExW) {
            WindhawkUtils::SetFunctionHook(pRegOpenKeyExW, RegOpenKeyExW_Hook,
                                           &RegOpenKeyExW_Original);
            WindhawkUtils::SetFunctionHook(pRegQueryValueExW,
                                           RegQueryValueExW_Hook,
                                           &RegQueryValueExW_Original);
        }
    }

    HMODULE shell32 =
        LoadLibraryEx(L"shell32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (shell32) {
        auto pSHAppBarMessage =
            (SHAppBarMessage_t)GetProcAddress(shell32, "SHAppBarMessage");
        if (pSHAppBarMessage) {
            WindhawkUtils::SetFunctionHook(pSHAppBarMessage,
                                           SHAppBarMessage_Hook,
                                           &SHAppBarMessage_Original);
        }
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");
    Wh_Log(L"Loaded " WH_MOD_VERSION L": rows %d (effective %d), multirow %d, row height %d",
           g_settings.rows.load(), g_effectiveRows.load(),
           g_settings.multirowLayout.load(), g_settings.rowHeight.load());

    if (GetTaskbarUiWnd()) {
        Wh_Log(L"Taskbar XAML island found, connecting");
        InjectTAPOnce();
    }

    StartGrip();
}

// Any window of the thread. EnumThreadWindows doesn't report message-only
// windows, so those are looked through when it finds none.
HWND FindAnyWindowOrMessageWindowOfThread(DWORD threadId) {
    if (HWND hWnd = FindAnyWindowOfThread(threadId)) {
        return hWnd;
    }
    HWND hWnd = nullptr;
    while ((hWnd = FindWindowEx(HWND_MESSAGE, hWnd, nullptr, nullptr))) {
        if (GetWindowThreadProcessId(hWnd, nullptr) == threadId) {
            return hWnd;
        }
    }
    return nullptr;
}

// Same order as the Styler. XAML calls the watcher without holding a
// reference, so a thread it called can still be inside a call after the
// unadvise. A thread that has processed a message sent after the unadvise is
// past any such call. The watcher can hold the last reference to the
// diagnostics, so it's released only after that.
void ReleaseUnadvisedVisualTreeWatcher(
    winrt::com_ptr<VisualTreeWatcher> watcher) {
    if (!watcher) {
        return;
    }
    for (DWORD threadId : watcher->GetCallbackThreadIds()) {
        if (threadId == GetCurrentThreadId()) {
            continue;
        }
        HWND hWnd = FindAnyWindowOrMessageWindowOfThread(threadId);
        // The id may have been reused by a thread of another process.
        DWORD processId = 0;
        if (!hWnd || !GetWindowThreadProcessId(hWnd, &processId) ||
            processId != GetCurrentProcessId()) {
            Wh_Log(L"No window to wait on for thread %u", threadId);
            continue;
        }
        SendMessageTimeout(hWnd, WM_NULL, 0, 0, SMTO_ABORTIFHUNG, 5000,
                           nullptr);
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");
    g_unloading = true;
    StopGrip();
}

void Wh_ModUninit() {
    Wh_Log(L">");

    g_unloading = true;
    StopGrip();

    // An advise that is still running must end before the unadvise.
    JoinAdviseThreads();

    auto unadvisedWatcher = ExchangeVisualTreeWatcher(nullptr);
    if (unadvisedWatcher) {
        unadvisedWatcher->UnadviseVisualTreeChange();
    }

    RunOnTrackedThreads(RestoreAllForCurrentThread);

    // Hands back the diagnostics' element references on every thread the
    // watcher was called on, before the watcher and with it the diagnostics
    // are released.
    if (unadvisedWatcher) {
        auto testHooks = unadvisedWatcher->TestHooks();
        for (DWORD threadId : unadvisedWatcher->GetCallbackThreadIds()) {
            HWND hWnd = FindAnyWindowOrMessageWindowOfThread(threadId);
            DWORD processId = 0;
            if (!hWnd || !GetWindowThreadProcessId(hWnd, &processId) ||
                processId != GetCurrentProcessId()) {
                continue;
            }
            RunFromWindowThread(hWnd, FinalDiagReleaseForCurrentThread,
                                testHooks.get());
        }
    }

    ReleaseUnadvisedVisualTreeWatcher(std::move(unadvisedWatcher));

    DestroyLeftoverGripWindows();
    UnregisterGripClass();

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd) {
        PostMessage(hTaskbarWnd, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE,
                    0);
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    int oldRowsSetting = g_settings.rows;
    LoadSettings();
    if (g_settings.rows != oldRowsSetting) {
        // A new Rows value in the settings wins over the dragged one.
        g_effectiveRows = g_settings.rows.load();
        Wh_SetIntValue(L"EdgeResizeRows", 0);
    }

    Wh_Log(L"Settings: rows %d (effective %d), multirow %d, row height %d,"
           L" tray wrap %d, tray full highlight %d",
           g_settings.rows.load(), g_effectiveRows.load(),
           g_settings.multirowLayout.load(), g_settings.rowHeight.load(),
           g_settings.trayWrap.load(), g_settings.trayFullHighlight.load());

    // The grip size or the grip switch may have changed, so the grip window
    // builds its region again.
    g_hitAreasVersion++;
    if (NeedGripWindow()) {
        StartGrip();
    } else {
        StopGrip();
    }

    ApplyRowsEverywhere(/*forceRecalc=*/true);
}
